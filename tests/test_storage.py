"""An unavailable temporary directory must not break an otherwise valid fit."""
import errno
import os
import sys
import tempfile

import numpy as np
import pytest

import fissure

if fissure._BACKEND != "native":
    pytest.skip("compiled operations only", allow_module_level=True)

from fissure import Fissure
from fissure._native import _native as native


@pytest.mark.skipif(sys.platform != "linux" or not os.path.exists("/dev/full"), reason="uses the Linux full device")
@pytest.mark.parametrize("where", ["create", "reorder", "blocks"])
def test_insufficient_space_on_readonly_input(where, tmp_path, monkeypatch):
    rng = np.random.default_rng(131)
    x = rng.standard_normal((2387, 16)).astype(np.float32)
    path = tmp_path / "data.npy"
    np.save(path, x)
    raw = np.load(path, mmap_mode="r")
    monkeypatch.setattr(native.RowStore, "capacity", raw.nbytes // 2)
    assert native.RowStore.mapped(raw)
    expected = Fissure(device="cpu").fit(x)
    assert expected.stats_["n_candidates"] > 1
    files = []
    ordinary = tempfile.TemporaryFile

    def constrained():
        if where == "create":
            raise OSError(errno.ENOSPC, "No space for another file")
        if len(files) == int(where == "blocks"):
            handle = open("/dev/full", "r+b", buffering=0)
        else:
            handle = ordinary()
        files.append(handle)
        return handle

    monkeypatch.setattr(tempfile, "TemporaryFile", constrained)
    with pytest.warns(RuntimeWarning, match="temporary"):
        actual = Fissure(device="cpu").fit(raw)
    assert len(files) == {"create": 0, "reorder": 1, "blocks": 2}[where]
    assert all(f.closed for f in files)
    assert np.array_equal(x, raw)
    assert actual.stats_ == expected.stats_
    for name in ("labels_", "linkage_", "_candidate_joins", "_cand_margins_"):
        np.testing.assert_equal(getattr(actual, name), getattr(expected, name))
    for a, b in zip(actual.predict_proba(x[:11]), expected.predict_proba(x[:11])):
        np.testing.assert_equal(a, b)


@pytest.mark.skipif(sys.platform != "linux" or not os.path.exists("/dev/full"), reason="uses Linux device files")
@pytest.mark.parametrize("failure", ["in_order", "interleaved", "child", "truncated"])
def test_partition_store_failure(failure, tmp_path, monkeypatch):
    import gc
    import threading
    import warnings

    rng = np.random.default_rng(1711)
    n = 4096
    x = rng.standard_normal((4, n // 4, 8)).astype(np.float32)
    x[:, :, 0] += np.arange(len(x))[:, None] * 100.0
    if failure == "interleaved":
        x = x.transpose(1, 0, 2)
    x = np.ascontiguousarray(x.reshape(n, 8))
    path = tmp_path / "rows.npy"
    np.save(path, x)
    raw = np.load(path, mmap_mode="r")
    monkeypatch.setattr(native.RowStore, "capacity", raw.nbytes // 16)
    assert native.RowStore.mapped(raw)
    expected = Fissure(device="cpu").fit(x)
    assert expected.stats_["n_components"] == 4
    old = Fissure(device="cpu").fit(x[:300])
    original_labels = old.labels_.copy()
    files, failures, retried = [], [], []
    local = threading.local()
    new, setup = tempfile.TemporaryFile, native.RowStore.__init__

    def opened(store, source):
        local.child = len(source) < n
        try:
            setup(store, source)
        finally:
            local.child = False

    def create():
        fail = getattr(local, "child", False) if failure == "child" else len(files) == int(failure != "truncated")
        if fail:
            failures.append(len(files))
            obj = open("/dev/null" if failure == "truncated" else "/dev/full", "r+b", buffering=0)
        else:
            obj = new()
        files.append(obj)
        return obj

    def check_released(*args, **kwargs):
        retried.append([f.closed for f in files])

    monkeypatch.setattr(native.RowStore, "__init__", opened)
    monkeypatch.setattr(tempfile, "TemporaryFile", create)
    before = gc.isenabled()
    gc.disable()
    try:
        with warnings.catch_warnings():
            warnings.simplefilter("always")
            monkeypatch.setattr(warnings, "showwarning", check_released)
            if failure == "truncated":
                with pytest.raises((RuntimeError, MemoryError)):
                    old.fit(raw)
                np.testing.assert_equal(old.labels_, original_labels)
                assert not retried
            else:
                old.fit(raw)
                assert len(retried) == 1 and all(retried[0]), retried
                assert old.stats_ == expected.stats_
                for name in ("labels_", "linkage_", "_candidate_joins", "_cand_margins_"):
                    np.testing.assert_equal(getattr(old, name), getattr(expected, name))
    finally:
        if before:
            gc.enable()
    assert failures and all(f.closed for f in files)
    np.testing.assert_equal(x, raw)
