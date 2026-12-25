#!/usr/bin/env python
"""Draw the two benchmark plates shown in the README.

    python benchmarks/make_figures.py                 # writes docs/fig1_*.png and docs/fig2_*.png
    python benchmarks/make_figures.py --sync          # also refreshes the embedded release table

Nothing is typed in by hand. Numbers come from three places:

* final_scorecard.json   FISSURE results of this release (next to this script)
* baselines_dev.json     Leiden, Louvain, PhenoGraph and HDBSCAN on the same inputs
* the release table      this release against the previous one, run by run. The full table is read
                         when it is found (--release-table); otherwise the part the plates use is
                         taken from RELEASE_TABLE below. If both exist they must agree.

Each panel title is a statement about the data, so each is checked with claim() before it is drawn:
if new numbers make a title untrue the script stops instead of drawing it.
"""
import argparse
import json
import os
import pprint
import re
from decimal import ROUND_HALF_UP, Decimal

import matplotlib as mpl

mpl.use("Agg")
import matplotlib.pyplot as plt
import numpy as np
from matplotlib.lines import Line2D
from matplotlib.patches import Rectangle

HERE = os.path.dirname(os.path.abspath(__file__))

# One colour per meaning, distinguishable with colour-vision deficiency and paired with a marker shape.
NAVY, GOLD, GOLD_INK, TEAL, PLUM = "#2E3B8E", "#E6A020", "#8F5A00", "#0F7D72", "#94559F"
GREY, LIGHT, INK, SOFT, CRIMSON, BAND = "#7A7A7A", "#D5D8DE", "#222222", "#555555", "#B8322A", "#F3F4F7"
HARDWARE = {"l4": ("L4 GPU", NAVY, "o"), "h100": ("H100 GPU", TEAL, "D"), "cpu": ("8-core CPU", PLUM, "s")}

mpl.rcParams.update({
    "font.family": "sans-serif", "font.sans-serif": ["Helvetica", "Arial", "Liberation Sans", "DejaVu Sans"],
    "font.size": 7, "axes.labelsize": 7.2, "xtick.labelsize": 6.8, "ytick.labelsize": 6.8,
    "axes.linewidth": 0.7, "axes.edgecolor": "#2A2A2A", "axes.labelcolor": INK, "text.color": INK,
    "xtick.color": INK, "ytick.color": INK, "xtick.major.size": 2.8, "ytick.major.size": 2.8,
    "xtick.major.width": 0.7, "ytick.major.width": 0.7, "axes.spines.top": False, "axes.spines.right": False,
    "legend.frameon": False, "figure.facecolor": "white", "savefig.facecolor": "white",
})

# BEGIN RELEASE TABLE (written by --sync)
RELEASE_TABLE = {'version': '0.15.0',
 'previous': '0.14.0',
 'wall_s': {'atlas_1M_32': {'cpu': [26.4095, 26.1527, 0.8842, 1.1032],
                            'l4': [23.984, 21.705, 1.0918, 1.1186],
                            'h100': [10.0524, 9.6517, 0.9592, 1.124]},
            'davie_57k': {'cpu': [9.4131, 11.2006, 0.8073, 0.8712]},
            'denoised_dup_gene_8776x2000_f32': {'cpu': [11.3538, 11.6353, 0.896, 1.0288]},
            'fmnist_70k': {'cpu': [2.6324, 2.791, 0.9014, 1.0011], 'l4': [5.1743, 3.2763, 1.4519, 1.7851]},
            'gauss_1M_32': {'cpu': [12.4224, 12.2519, 0.9834, 1.0404],
                            'l4': [5.547, 4.5805, 1.1499, 1.2543],
                            'h100': [2.2849, 1.8779, 1.1503, 1.2928]},
            'gauss_1M_50': {'cpu': [16.5674, 16.5724, 0.9227, 1.0691], 'l4': [6.8977, 5.5188, 1.231, 1.268]},
            'gauss_200k_50': {'cpu': [5.8423, 5.68, 0.9816, 1.056], 'l4': [4.6875, 4.279, 1.0637, 1.1248]},
            'gauss_68k_1152': {'cpu': [27.2934, 29.3947, 0.8911, 0.9655],
                               'l4': [17.3126, 18.9747, 0.8877, 0.9445],
                               'h100': [7.5827, 7.9483, 0.9206, 0.9999]},
            'heart_60k': {'cpu': [3.9063, 3.8562, 0.9738, 1.0497], 'l4': [6.9881, 3.3622, 1.9877, 2.1818]},
            'hydra_22k': {'cpu': [0.7124, 1.2244, 0.5088, 0.6486], 'l4': [1.1696, 1.5323, 0.7554, 0.7717]},
            'immune_33k': {'cpu': [1.4701, 1.4359, 0.9685, 1.0639], 'l4': [1.7866, 1.6833, 1.0157, 1.1178]},
            'lowrank_8000x2000_r50_f64': {'cpu': [2.6438, 2.8114, 0.8577, 1.0081]},
            'mnist_70k': {'cpu': [3.0091, 2.9158, 0.9487, 1.1776],
                          'l4': [2.899, 2.7884, 1.0223, 1.0549],
                          'h100': [1.2963, 1.32, 0.8889, 1.0571]},
            'nmf20_3005x2000_f32': {'cpu': [3.0862, 3.2605, 0.8416, 1.0814]},
            'packer_89k': {'cpu': [11.6009, 12.5251, 0.848, 0.9913],
                           'l4': [24.7624, 9.5454, 2.5171, 2.6813],
                           'h100': [7.677, 3.9186, 1.8573, 2.0517]},
            'pbmc68k_50': {'cpu': [2.8705, 2.8699, 0.9293, 1.0773],
                           'l4': [2.7409, 2.5739, 1.0245, 1.0908],
                           'h100': [1.3464, 1.2499, 1.0527, 1.1107]},
            'varied_scale_3000x2000_r50_f32': {'cpu': [3.164, 3.1944, 0.9325, 1.0609]},
            'wide_20k_2000_554const_11dep': {'cpu': [9.1936, 9.6402, 0.9128, 0.9994]},
            'gastrulation_full': {'cpu': [8.6764, 7.8476, 0.9943, 1.3024]},
            'hierarchical_tree_30k': {'cpu': [2.2768, 2.2235, 0.9658, 1.1031],
                                      'l4': [2.0682, 2.0148, 1.0079, 1.0445]},
            'multiscale_imbalanced_40k': {'cpu': [1.7361, 1.6711, 0.9415, 1.1698],
                                          'l4': [1.7195, 1.6751, 0.9862, 1.0533]},
            'null_smooth_traj_10k': {'cpu': [0.2987, 0.2935, 0.8621, 1.2255], 'l4': [0.3147, 0.3086, 1.0077, 1.0381]},
            'zeisel': {'cpu': [0.1741, 0.1582, 0.9512, 1.2657]},
            'atlas_10M_32': {'h100': [33.9716, 29.7826, 1.1252, 1.1586]},
            'nested_10M': {'h100': [46.0727, 41.5407, 1.0242, 1.1895]},
            'null_iso_gauss_10k': {'l4': [0.4651, 0.4425, 1.0247, 1.0803], 'cpu': [0.4072, 0.4007, 0.8407, 1.2072]},
            'null_aniso_gauss_10k': {'l4': [0.4239, 0.4037, 1.0388, 1.0646], 'cpu': [0.3927, 0.3659, 0.9571, 1.234]},
            'null_student_t_10k': {'l4': [0.5506, 0.5141, 1.0327, 1.0974], 'cpu': [0.5443, 0.5121, 0.9547, 1.2044]},
            'null_swiss_roll_3d_15k': {'l4': [1.1057, 1.02, 1.072, 1.0925], 'cpu': [0.8598, 0.8272, 0.9192, 1.143]},
            'null_uniform_sheet_10k': {'l4': [0.4688, 0.4291, 1.0742, 1.1127],
                                       'cpu': [0.4612, 0.4429, 0.9409, 1.1234]},
            'rare_extreme_50k': {'l4': [1.5536, 1.3727, 1.0975, 1.1609], 'cpu': [1.961, 2.0015, 0.9217, 1.0173]},
            'human_pancreas': {'l4': [0.649, 0.6664, 0.9385, 1.0285], 'cpu': [0.5672, 0.5422, 0.83, 1.3236]},
            'human_lung': {'l4': [3.0043, 2.088, 1.4332, 1.4454], 'cpu': [1.6217, 1.5641, 0.9277, 1.1632]},
            'pbmc3k': {'l4': [0.0785, 0.0812, 0.8783, 1.0688], 'cpu': [0.123, 0.0997, 1.0194, 1.4036]},
            'paul15': {'l4': [0.0968, 0.0987, 0.9378, 1.0123], 'cpu': [0.122, 0.1205, 0.845, 1.2607]}},
 'peak_mib': {'atlas_1M_32': {'cpu': [481.2, 484.1], 'l4': [682.7, 673.8], 'h100': [696.1, 693.9]},
              'davie_57k': {'cpu': [191.7, 192.3]},
              'denoised_dup_gene_8776x2000_f32': {'cpu': [478.4, 479.9]},
              'fmnist_70k': {'cpu': [241.9, 242.1], 'l4': [429.5, 430.1]},
              'gauss_1M_32': {'cpu': [434.2, 435.1], 'l4': [519.3, 558.6], 'h100': [535.6, 575.6]},
              'gauss_1M_50': {'cpu': [640.5, 641.2], 'l4': [639.8, 664.0]},
              'gauss_200k_50': {'cpu': [251.6, 253.8], 'l4': [436.1, 438.0]},
              'gauss_68k_1152': {'cpu': [964.2, 965.6], 'l4': [964.4, 965.3], 'h100': [964.8, 965.4]},
              'heart_60k': {'cpu': [201.1, 201.8]},
              'hydra_22k': {'cpu': [118.6, 119.1]},
              'immune_33k': {'cpu': [143.8, 144.5], 'l4': [336.1, 337.7]},
              'lowrank_8000x2000_r50_f64': {'cpu': [338.0, 347.9]},
              'mnist_70k': {'cpu': [238.5, 239.3], 'l4': [423.5, 423.7], 'h100': [443.3, 446.4]},
              'nmf20_3005x2000_f32': {'cpu': [305.6, 306.1]},
              'packer_89k': {'cpu': [235.2, 235.0], 'l4': [423.6, 425.4], 'h100': [443.6, 444.3]},
              'pbmc68k_50': {'cpu': [228.8, 228.6], 'l4': [415.4, 415.2], 'h100': [435.3, 435.7]},
              'varied_scale_3000x2000_r50_f32': {'cpu': [300.8, 300.8]},
              'wide_20k_2000_554const_11dep': {'cpu': [543.9, 544.5]},
              'gastrulation_full': {'cpu': [214.7, 214.1]},
              'hierarchical_tree_30k': {'cpu': [98.8, 97.8], 'l4': [293.7, 293.5]},
              'multiscale_imbalanced_40k': {'cpu': [126.4, 127.5], 'l4': [305.5, 306.7]},
              'null_smooth_traj_10k': {'cpu': [90.5, 91.4], 'l4': [280.7, 281.8]},
              'zeisel': {'cpu': [73.6, 74.2]},
              'atlas_10M_32': {'h100': [2509.8, 2510.3]},
              'nested_10M': {'h100': [2448.2, 2393.2]}},
 'single': {'null.depth.pure_cd14_mono_30_log1p_u_fp': [1.0, 0.0],
            'null.depth.pure_cd14_mono_30_log1p_s_fp': [0.0, 0.0],
            'null.depth.pure_cd14_mono_30_raw_pca50_fp': [12.0, 0.0],
            'null.depth.pure_cd14_mono_30_binary_pca50_fp': [29.0, 11.0],
            'null.depth.other_4_pure_facs_240_fp': [0.0, 0.0],
            'null.depth.pearson_10k_60_fp': [0.0, 0.0],
            'null.structureless.discrete_onehot_expanded_72_fp': [0.0, 0.0],
            'null.structureless.discrete_multi_onehot_144_fp': [74.0, 41.0],
            'null.structureless.discrete_kofn_full_432_fp': [35.0, 5.0],
            'expanded.unseen_oof_27_fp': [3.0, 2.0],
            'zheng_facs_rare_0p5pct.rare_f1': [0.9652, 0.9652],
            'zheng_facs_rare_0p2pct.rare_f1': [0.273, 0.273],
            'ood_5pair_auroc': [0.785, 0.785],
            'packed_predict.mix_500k_20k.ood_auroc': [0.9314, 0.9314]}}
# END RELEASE TABLE


# ------------------------------------------------------------------ what the plates show
METHODS = [("FISSURE", None), ("Leiden\n(default)", "leiden_res_1.0"), ("Leiden\n(res. 0.2)", "leiden_res_0.2"),
           ("Louvain", "louvain"), ("Pheno-\nGraph", "phenograph"), ("HDBSCAN", "hdbscan_15")]
RESOLUTIONS = ["0.2", "0.5", "1.0", "2.0", "5.0"]

STRUCTURELESS = [("null_iso_gauss_10k", "Round Gaussian"), ("null_aniso_gauss_10k", "Stretched Gaussian"),
                 ("null_student_t_10k", "Heavy-tailed cloud"), ("null_swiss_roll_3d_15k", "Swiss roll"),
                 ("null_smooth_traj_10k", "Smooth trajectory"), ("null_uniform_sheet_10k", "Curved sheet"),
                 ("null_1M_32d", "Gaussian, 1M points")]

# (row label, runs, metric names). The number of runs is part of each metric name, so a wrong count fails to look up.
FALSE_SPLITS = [
    ("Cell counts that differ only in depth", None, ()),
    ("Monocytes, log counts", 30, ("null.depth.pure_cd14_mono_{n}_log1p_u_fp",)),
    ("Monocytes, log counts, scaled", 30, ("null.depth.pure_cd14_mono_{n}_log1p_s_fp",)),
    ("Monocytes, raw counts", 30, ("null.depth.pure_cd14_mono_{n}_raw_pca50_fp",)),
    ("Monocytes, on/off counts", 30, ("null.depth.pure_cd14_mono_{n}_binary_pca50_fp",)),
    ("Four other blood cell types", 240, ("null.depth.other_4_pure_facs_{n}_fp",)),
    ("Pearson residuals, 10k cells", 60, ("null.depth.pearson_10k_{n}_fp",)),
    ("Random tables of 0s and 1s", None, ()),
    ("One categorical column", 72, ("null.structureless.discrete_onehot_expanded_{n}_fp",)),
    ("Several categorical columns", 144, ("null.structureless.discrete_multi_onehot_{n}_fp",)),
    ("Fixed number of 1s per row", 432, ("null.structureless.discrete_kofn_full_{n}_fp",)),
    ("Skewed clouds, 70k\u2013400k points", None, ()),
    ("Nine skewed or heavy-tailed shapes", 27, ("expanded.unseen_oof_{n}_fp",)),
]

LABELLED = [("mnist_70k", "Handwritten digits", False), ("fmnist_70k", "Clothing images", False),
            ("heart_60k", "Human heart", False), ("immune_33k", "Human immune", False), ("hydra_22k", "Hydra", False),
            ("human_lung", "Human lung", True), ("human_pancreas", "Human pancreas", True),
            ("paul15", "Blood progenitors", True), ("pbmc3k", "Blood cells", True)]

TIMED = [
    ("Real data", [("mnist_70k", "Handwritten digits"), ("fmnist_70k", "Clothing images"), ("heart_60k", "Human heart"),
                   ("immune_33k", "Human immune"), ("hydra_22k", "Hydra"), ("human_lung", "Human lung"),
                   ("human_pancreas", "Human pancreas"), ("paul15", "Blood progenitors"), ("pbmc3k", "Blood cells"),
                   ("pbmc68k_50", "Blood cells, 68k"), ("packer_89k", "Worm embryo, 89k"), ("davie_57k", "Fly brain, 57k"),
                   ("gastrulation_full", "Mouse gastrulation"), ("zeisel", "Mouse cortex")]),
    ("Simulated, 200k points or more", [
        ("gauss_200k_50", "Gaussian, 200k \u00d7 50"), ("gauss_1M_32", "Gaussian, 1M \u00d7 32"),
        ("gauss_1M_50", "Gaussian, 1M \u00d7 50"), ("atlas_1M_32", "20 groups, 1M \u00d7 32"),
        ("atlas_10M_32", "20 groups, 10M \u00d7 32"), ("nested_10M", "24 nested groups, 10M \u00d7 32")]),
    ("Simulated, 10k to 50k points", [
        ("null_iso_gauss_10k", "Round Gaussian"), ("null_aniso_gauss_10k", "Stretched Gaussian"),
        ("null_student_t_10k", "Heavy-tailed cloud"), ("null_swiss_roll_3d_15k", "Swiss roll"),
        ("null_smooth_traj_10k", "Smooth trajectory"), ("null_uniform_sheet_10k", "Curved sheet"),
        ("rare_extreme_50k", "Five rare groups"), ("multiscale_imbalanced_40k", "Three levels, unequal"),
        ("hierarchical_tree_30k", "Three levels, nested")]),
    ("Wide tables, over 1,000 columns", [
        ("gauss_68k_1152", "Gaussian, 68k \u00d7 1,152"), ("wide_20k_2000_554const_11dep", "Rank-deficient, 20k \u00d7 2,000"),
        ("denoised_dup_gene_8776x2000_f32", "Repeated genes, 8.8k \u00d7 2,000"),
        ("lowrank_8000x2000_r50_f64", "Rank 50, 8k \u00d7 2,000"), ("nmf20_3005x2000_f32", "Rank 20, 3k \u00d7 2,000"),
        ("varied_scale_3000x2000_r50_f32", "Rank 50, 3k \u00d7 2,000")]),
]
# The same input under a second name in the release table.
ALIASES = {"null_1M_32": "gauss_1M_32", "null_1M_32d": "gauss_1M_32", "smooth_traj": "null_smooth_traj_10k",
           "hier_30k": "hierarchical_tree_30k", "multiscale_40k": "multiscale_imbalanced_40k",
           "atlas_1M_20cls_rare": "atlas_1M_32", "atlas_10M_20cls_rare": "atlas_10M_32", "nested_10M_24cls": "nested_10M"}
STREAM = "atlas_100M_50_stream"                         # one run of this release, table read from a file on disk

SPIKED = [("zheng_facs_rare_0p5pct.rare_f1", "Blood cells spiked at 0.5%"),
          ("zheng_facs_rare_0p2pct.rare_f1", "Blood cells spiked at 0.2%")]
STABLE = ["mnist_70k", "pbmc3k", "hydra_22k", "human_lung", "human_pancreas", "immune_33k", "heart_60k"]
SINGLE = ([m.format(n=n) for _, n, ms in FALSE_SPLITS for m in ms] + [k for k, _ in SPIKED]
          + ["ood_5pair_auroc", "packed_predict.mix_500k_20k.ood_auroc"])


# ------------------------------------------------------------------ numbers
def claim(ok, text):
    """A title must be true of the numbers drawn under it."""
    if not ok:
        raise SystemExit(f"This statement no longer holds, reword it: {text}")
    return text


def summarise(table):
    """The part of the release table the plates use, as plain rounded numbers.

    wall_s: previous mean, this release's mean, then the smallest and largest speed ratio any two runs give.
    peak_mib: previous and current mean peak host memory. single: previous and current value.
    """
    out = {"version": table["head_version"], "previous": table["base_version"], "wall_s": {}, "peak_mib": {}, "single": {}}
    hw = {"cpu8c": "cpu", "l4_gpu": "l4", "h100_gpu": "h100"}
    for m in table["metrics"]:
        a = re.fullmatch(r"native\.paired\.(\w+?)\.(\w+)\.(wall_s|vmhwm_mb)", m["name"])
        b = re.fullmatch(r"readme\.(?:real|null|res|hier)\.(\w+)\.(gpu|cpu)_wall_s", m["name"])
        if a and a[2].endswith("_predict"):
            continue
        if a and a[3] == "vmhwm_mb":
            out["peak_mib"].setdefault(ALIASES.get(a[2], a[2]), {})[hw[a[1]]] = [round(m["base"], 1), round(m["head"], 1)]
        elif a or b:
            key = a[2] if a else b[1]
            where = hw[a[1]] if a else "cpu" if b[2] == "cpu" else "h100" if key == "null_1M_32d" else "l4"
            old, new = m["base_runs"], m["head_runs"]
            row = [round(v, 4) for v in (np.mean(old), np.mean(new), min(old) / max(new), max(old) / min(new))]
            seen = out["wall_s"].setdefault(ALIASES.get(key, key), {}).setdefault(where, row)
            assert seen == row, f"{key}: two different timings on {where}"
    for key in SINGLE:
        hit = [m for m in table["metrics"] if m["name"] == key or m["name"].endswith("." + key)]
        assert len(hit) == 1, f"{key}: {len(hit)} matches in the release table"
        out["single"][key] = [round(hit[0]["base"], 4), round(hit[0]["head"], 4)]
    return json.loads(json.dumps(out))


def load(path_arg, sync):
    def read(name):
        with open(os.path.join(HERE, name)) as f:
            return json.load(f)
    score, base = read("final_scorecard.json"), read("baselines_dev.json")
    name = "v" + score["version"].replace(".", "") + "_bench.json"
    found = [p for p in ([path_arg] if path_arg else [os.path.join(HERE, name), os.path.join(HERE, "..", "..", name)])
             if os.path.exists(p)]
    table = RELEASE_TABLE
    if path_arg and not found:
        raise SystemExit(f"No release table at {path_arg}")
    if found:
        with open(found[0]) as f:
            table = summarise(json.load(f))
        if table != RELEASE_TABLE:
            if not sync:
                raise SystemExit("RELEASE_TABLE in this script is out of date; run again with --sync")
            text = open(__file__, encoding="utf-8").read()
            block = "RELEASE_TABLE = " + pprint.pformat(table, width=118, compact=True, sort_dicts=False)
            start, end = "# BEGIN RELEASE TABLE (written by --sync)\n", "\n# END RELEASE TABLE"
            i, j = text.index(start) + len(start), text.index(end)
            with open(__file__, "w", encoding="utf-8") as f:
                f.write(text[:i] + block + text[j:])
    if table["version"] != score["version"]:
        raise SystemExit("The release table and final_scorecard.json are from different versions")
    return score, base, table


def results(score, base, key):
    """(number of points, {method: result}) for one input, FISSURE under 'fissure_gpu' and 'fissure_cpu'."""
    if key in score["blind_holdout"]:
        return score["blind_holdout"][key]["N"], score["blind_holdout"][key]["methods"]
    m = dict(base[key]["methods"])
    m["fissure_gpu"], m["fissure_cpu"] = score["dev_fissure_gpu"][key], score["dev_fissure_cpu"][key]
    return base[key]["N"], m


def fix(x, places):
    """Round half up on the value as written, so 0.4265 reads 0.427 here as in the README."""
    return f"{Decimal(repr(round(float(x), 9))).quantize(Decimal(1).scaleb(-places), rounding=ROUND_HALF_UP):,}"


def short(n):
    """2,638 -> 2.6k, 70,000 -> 70k, 10,000,000 -> 10M"""
    return f"{n / 1e6:.0f}M" if n >= 1e6 else f"{n / 1e3:.0f}k" if n >= 9950 else f"{n / 1e3:.1f}k"


# ------------------------------------------------------------------ drawing helpers
class Plate:
    """A page addressed in inches from its top left corner."""

    def __init__(self, width, height):
        self.w, self.h = width, height
        self.fig = plt.figure(figsize=(width, height))

    def ax(self, x, y, w, h, **kw):
        return self.fig.add_axes([x / self.w, 1 - (y + h) / self.h, w / self.w, h / self.h], **kw)

    def text(self, x, y, s, **kw):
        kw = {"va": "baseline", "fontsize": 6.8, **kw}
        return self.fig.text(x / self.w, 1 - y / self.h, s, **kw)

    def title(self, x, y, letter, s, sub=None):
        self.text(x, y, letter, fontsize=11.5, fontweight="bold", color="#111111")
        self.text(x + 0.19, y, s, fontsize=8.4)
        if sub:
            self.text(x + 0.19, y + 0.145, sub, color=SOFT)

    def save(self, path):
        self.fig.savefig(path, dpi=300)
        plt.close(self.fig)


def bare(ax):
    for s in ax.spines.values():
        s.set_visible(False)
    ax.tick_params(length=0)


def rows_axis(ax, n, labels, size=6.8):
    ax.set_ylim(n - 0.5, -0.5)
    ax.set_yticks(range(n), labels, fontsize=size)
    ax.spines["left"].set_visible(False)
    ax.tick_params(axis="y", length=0, pad=3)


def wilson(k, n, z=1.959964):
    p, d = k / n, 1 + z * z / n
    mid, half = (p + z * z / (2 * n)) / d, z * np.sqrt(p * (1 - p) / n + z * z / (4 * n * n)) / d
    return max(0.0, mid - half), min(1.0, mid + half)


# ------------------------------------------------------------------ plate 1
def plate1(S, B, T, path):
    P = Plate(7.6, 8.62)
    old, new = "v" + T["previous"], "v" + T["version"]

    # A: structureless inputs
    P.title(0.08, 0.2, "A", claim(all(
        (S["megascale_gpu"] if k == "null_1M_32d" else S["dev_fissure_gpu"])[k]["k_pred"] == 1 for k, _ in STRUCTURELESS),
        "One cluster where there is no structure"), "Clusters reported; the right answer is 1")
    nr, nc = len(STRUCTURELESS), len(METHODS)
    ax = P.ax(1.17, 0.72, 2.6, 1.95)
    bare(ax); ax.set_xlim(0, nc); ax.set_ylim(nr, 0)
    ax.set_yticks(np.arange(nr) + 0.5, [r[1] for r in STRUCTURELESS])
    ax.set_xticks(np.arange(nc) + 0.5, [m[0] for m in METHODS], linespacing=1.15, fontsize=6.5)
    ax.xaxis.tick_top(); ax.tick_params(axis="x", pad=2)
    ax.get_xticklabels()[0].set(color=NAVY, fontweight="bold")
    for i, (key, _) in enumerate(STRUCTURELESS):
        for j, (_, m) in enumerate(METHODS):
            r = ((S["megascale_gpu"] if key == "null_1M_32d" else S["dev_fissure_gpu"])[key] if m is None
                 else B.get(key, {}).get("methods", {}).get(m))
            if r is None:
                face, txt, ink = "#FAFAFA", "\u2013", SOFT
            elif r.get("noise_frac", 0) >= 0.5:
                face, txt, ink = "#E3E5E9", f"{100 * r['noise_frac']:.0f}%", "#444444"
            elif r["k_pred"] == 1:
                face, txt, ink = NAVY, "1", "white"
            else:
                t = min(1.0, np.log10(r["k_pred"]) / np.log10(60))
                face = tuple(np.array([1.0, 0.95, 0.86]) * (1 - t) + np.array([0.90, 0.63, 0.13]) * t)
                txt, ink = str(r["k_pred"]), "#3A2500"
            ax.add_patch(Rectangle((j + 0.03, i + 0.05), 0.94, 0.90, fc=face, ec="none"))
            ax.text(j + 0.5, i + 0.52, txt, ha="center", va="center", fontsize=6.8 if "%" in txt else 7.4, color=ink)
    P.text(1.17, 2.82, "Navy: correct.  Grey %: points left unassigned.  \u2013: not run", color=SOFT)

    # B: false splits, previous release against this one
    vals = [(lab, n, [sum(T["single"][m.format(n=n)][v] for m in ms) for v in (0, 1)] if n else None)
            for lab, n, ms in FALSE_SPLITS]
    P.title(4.02, 0.2, "B", claim(all(v[1] <= v[0] for _, _, v in vals if v) and any(v[1] < v[0] for _, _, v in vals if v),
                                  "Fewer false splits on count and 0/1 tables"), "Runs that split data with nothing to find")
    ax = P.ax(5.68, 0.5, 1.06, 2.17)
    ax.set_xlim(-4, 104); ax.set_ylim(len(vals) - 0.35, -0.65)
    ax.spines["left"].set_visible(False); ax.set_yticks([])
    for i, (lab, n, v) in enumerate(vals):
        if n is None:
            ax.annotate(lab, (0, i), xycoords=("axes fraction", "data"), xytext=(-116, -1), textcoords="offset points",
                        fontsize=6.8, fontweight="bold", va="center", color="#444444", annotation_clip=False)
            continue
        ax.annotate(lab, (0, i), xycoords=("axes fraction", "data"), xytext=(-4, 0), textcoords="offset points",
                    fontsize=6.8, ha="right", va="center", annotation_clip=False)
        a, b = (100 * x / n for x in v)
        lo, hi = (100 * x for x in wilson(v[1], n))
        ax.plot([0, 100], [i, i], color="#ECEDF0", lw=0.6, zorder=0)
        ax.plot([lo, hi], [i, i], color=NAVY, lw=2.6, alpha=0.28, solid_capstyle="butt", zorder=1)
        if a != b:
            ax.annotate("", (b, i), (a, i), arrowprops=dict(arrowstyle="-", color=GREY, lw=0.8, shrinkA=2, shrinkB=2), zorder=2)
            ax.plot(a, i, "o", ms=4.6, mfc="white", mec=GREY, mew=0.9, zorder=3, clip_on=False)
        ax.plot(b, i, "o", ms=4.8, mfc=NAVY, mec="white", mew=0.5, zorder=4, clip_on=False)
        ax.annotate((f"{v[0]:.0f} \u2192 " if a != b else "") + f"{v[1]:.0f} of {n}", (1, i), xycoords=("axes fraction", "data"),
                    xytext=(5, 0), textcoords="offset points", fontsize=6.8, va="center_baseline", color=NAVY, annotation_clip=False)
    ax.set_xticks([0, 50, 100], ["0", "50", "100%"]); ax.tick_params(axis="x", pad=2)
    ax.legend(handles=[Line2D([], [], marker="o", ls="", ms=4.8, mfc=NAVY, mec="white", label=f"{new}"),
                       Line2D([], [], color=NAVY, lw=2.6, alpha=0.28, label="its 95% interval"),
                       Line2D([], [], marker="o", ls="", ms=4.6, mfc="white", mec=GREY, mew=0.9, label=f"{old}, where different")],
              loc="upper right", bbox_to_anchor=(1.72, -0.085), ncol=3, fontsize=6.8, handletextpad=0.4, columnspacing=1.2,
              handlelength=1.3, borderaxespad=0)

    # C: one big population beside five rare ones
    key = "rare_extreme_50k"
    n, R = results(S, B, key)
    F = R["fissure_gpu"]
    y0 = 3.32
    P.title(0.08, y0, "C", claim(F["giant_dom"] > 0.999 and F["rare_f1"] > 0.95 and R["leiden_res_1.0"]["giant_dom_frac"] < 0.5,
                                 "Rare groups found, big one intact"), f"{n:,} points: one big group, five of 0.05\u20130.2%")
    ax = P.ax(0.55, y0 + 0.3, 1.82, 1.6)
    path_ = [R[f"leiden_res_{r}"] for r in RESOLUTIONS]
    ax.plot([100 * r["giant_dom_frac"] for r in path_], [r["rare_f1"] for r in path_], "-", color=GOLD, lw=1.2, zorder=2)
    for r, res in zip(path_, RESOLUTIONS):
        x, y = 100 * r["giant_dom_frac"], r["rare_f1"]
        ax.plot(x, y, "o", ms=4.6, mfc=GOLD, mec="white", mew=0.5, zorder=6, clip_on=False)   # above FISSURE, so a tie shows
        ax.annotate(res.replace(".0", ""), (x, y), xytext=(0, -12 if res == "0.2" else -10), textcoords="offset points",
                    fontsize=6.8, color=GOLD_INK, ha="center")
    for m, mk, lab, off in (("louvain", "o", "Louvain", (-1, 6, "center")), ("hdbscan_15", "D", "HDBSCAN", (0, 7, "center"))):
        x, y = 100 * R[m]["giant_dom_frac"], R[m]["rare_f1"]
        ax.plot(x, y, mk, ms=4.2, mfc="white" if mk == "D" else GREY, mec=GREY, mew=0.9, zorder=3)
        ax.annotate(lab, (x, y), xytext=off[:2], textcoords="offset points", fontsize=6.8, color=SOFT, ha=off[2])
    ax.plot(100 * F["giant_dom"], F["rare_f1"], "o", ms=9.5, mfc=NAVY, mec="white", mew=0.7, zorder=5, clip_on=False)
    ax.annotate("FISSURE", (100 * F["giant_dom"], F["rare_f1"]), xytext=(5, 8), textcoords="offset points", fontsize=7.2, color=NAVY,
                fontweight="bold", ha="right", annotation_clip=False)
    ax.text(30, 0.66, "Leiden, by resolution", fontsize=6.8, color=GOLD_INK)
    ax.set_xlim(-3, 104); ax.set_ylim(0, 1.09)
    ax.set_xticks([0, 50, 100], ["0", "50", "100%"]); ax.set_yticks([0, 0.5, 1], ["0", "0.5", "1"])
    ax.set_xlabel("Big group kept in one cluster"); ax.set_ylabel("Rare-group F1", labelpad=2)

    # D: rare groups in simulated and real data
    X, M = S["external_validation"]["trachea_gse103354"], S["megascale_gpu"]
    rows = [("Simulated", None),
            ("0.05% of 1M points", M["atlas_1M_20cls_rare"]["rare_0.05pct_f1"]),
            ("0.05% of 10M points", M["atlas_10M_20cls_rare"]["rare_0.05pct_f1"]),
            ("Five groups in panel C", F["rare_f1"]),
            ("Real cells", None),
            (SPIKED[0][1], T["single"][SPIKED[0][0]][1]),
            ("Airway tuft cells", X["tuft_f1"]), ("Airway neuroendocrine", X["neuroendocrine_f1"]),
            ("Airway ionocytes", X["ionocyte_f1"]),
            (SPIKED[1][1], T["single"][SPIKED[1][0]][1])]
    f1 = [v for _, v in rows if v is not None]
    P.title(2.72, y0, "D", claim(all((v > 0.75) != (v < 0.5) for v in f1),
                                 f"Rare groups recovered in {sum(v > 0.75 for v in f1)} of {len(f1)} tests"),
            "F1 of the rare group; recovered: above 0.75")
    ax = P.ax(4.06, y0 + 0.3, 0.86, 1.6)
    rows_axis(ax, len(rows), [r[0] if r[1] is not None else "" for r in rows])
    for i, (lab, v) in enumerate(rows):
        if v is None:
            ax.annotate(lab, (0, i), xycoords=("axes fraction", "data"), xytext=(-86, -1), textcoords="offset points",
                        fontsize=6.8, fontweight="bold", va="center", color="#444444", annotation_clip=False)
            continue
        c = CRIMSON if v < 0.5 else NAVY
        ax.plot([0, v], [i, i], color=c, lw=1.6, alpha=0.35, solid_capstyle="butt")
        ax.plot(v, i, "o", ms=4.8, mfc=c, mec="white", mew=0.5, clip_on=False, zorder=3)
        ax.annotate(fix(v, 2), (1, i), xycoords=("axes fraction", "data"), xytext=(6, 0), textcoords="offset points",
                    fontsize=6.8, va="center_baseline", color=c, annotation_clip=False)
    ax.set_xlim(0, 1.03); ax.set_xticks([0, 0.5, 1], ["0", "0.5", "1"]); ax.set_xlabel("Rare-group F1")

    # E: three nested levels from one fit
    H = S["hierarchy_consistency"]
    sets = [("hierarchical_tree_30k", "Nested tree"), ("multiscale_imbalanced_40k", "Unequal group sizes")]
    levels = [("super", "Coarse", "#2E3B8E"), ("mid", "Middle", "#6573BE"), ("leaf", "Fine", "#A3ADDC")]
    P.title(5.34, y0, "E", claim(all(H[k][lv + "_ari"] == 1.0 for k, _ in sets for lv, _, _ in levels),
                                 "One fit, three exact levels"), "Each block is one group recovered")
    ax = P.ax(5.84, y0 + 0.3, 1.12, 1.33)
    bare(ax); ax.set_xticks([]); ax.set_xlim(0, 1); ax.set_ylim(8.05, -0.6)
    ticks, names, y = [], [], 0
    for k, lab in sets:
        ax.annotate(f"{lab}, {short(B[k]['N'])} points", (0, y), xytext=(-31, 0), textcoords="offset points", fontsize=6.8,
                    fontweight="bold", color="#444444", va="center", annotation_clip=False)
        for lv, nm, col in levels:
            y += 1
            g = H[k][lv + "_K"]
            gap = 0.0045
            for q in range(g):
                ax.add_patch(Rectangle((q / g + gap / 2, y - 0.36), 1 / g - gap, 0.72, fc=col, ec="none"))
            ticks.append(y); names.append(nm)
            ax.annotate(f"{g} groups", (1, y), xytext=(4, 0), textcoords="offset points", fontsize=6.8, va="center_baseline", color=NAVY,
                        annotation_clip=False)
        y += 1.25
    ax.set_yticks(ticks, names)
    flat = [B[k]["methods"][m]["ari"] for k, _ in sets for m in ("leiden_res_1.0", "louvain", "phenograph", "hdbscan_15")]
    note = claim(all(v == 1.0 for v in flat), "ARI is 1.000 at every level. Other methods\n"
                 "also match the fine level, but return only\none level per run.")
    for q, line in enumerate(note.split("\n")):
        P.text(5.42, y0 + 1.84 + 0.125 * q, line, color=SOFT)

    # F: nine labelled datasets
    y1 = 5.78
    data = [results(S, B, k) for k, _, _ in LABELLED]
    wins = sum(m["fissure_gpu"]["ari"] > m["leiden_res_1.0"]["ari"] for _, m in data)
    P.title(0.08, y1, "F", f"Agreement with labels beats default Leiden on {wins} of {len(data)} datasets")
    nrow = len(LABELLED) + 1
    blind = [i for i, r in enumerate(LABELLED) if r[2]]
    UP = 0.28                                         # FISSURE above the row's centre, other methods below it
    marks = {"louvain": ("o", GREY, 3.6), "phenograph": ("s", GREY, 3.4), "hdbscan_15": ("D", "white", 3.4)}
    for c, (met, lab) in enumerate((("ari", "Agreement with labels (ARI)"), ("nmi", "Shared information (NMI)"),
                                    ("rare_f1", "F1 of rare types (under 1% of cells)"))):
        ax = P.ax(1.47 + c * 2.03, y1 + 0.13, 1.88, 2.06)
        ax.axhspan(blind[0] - 0.5, blind[-1] + 0.45, color=BAND, lw=0, zorder=0)
        for i, (_, m) in enumerate(data):
            if met not in m["fissure_gpu"]:
                ax.text(0.5, i, "no rare classes", fontsize=6.8, color=SOFT, ha="center", va="center")
                continue
            sweep = [m[f"leiden_res_{r}"][met] for r in RESOLUTIONS]
            ax.plot([min(sweep), max(sweep)], [i] * 2, color=GOLD, lw=3, alpha=0.32, solid_capstyle="round", zorder=1)
            for name, (mk, face, ms) in marks.items():
                if name in m:
                    ax.plot(m[name][met], i + UP, mk, ms=ms, mfc=face, mec=GREY, mew=0.8, zorder=2, clip_on=False)
            ax.plot(m["leiden_res_1.0"][met], i, "o", ms=4.8, mfc=GOLD, mec="white", mew=0.5, zorder=3)
            ax.plot(m["fissure_gpu"][met], i - UP, "o", ms=5.6, mfc=NAVY, mec="white", mew=0.6, zorder=4)
        have = [m for _, m in data if met in m["fissure_gpu"]]
        i = nrow - 1
        ax.axhline(i - 0.55, color="#2A2A2A", lw=0.6)
        means = {name: np.mean([m[name][met] for m in have]) for name in ("fissure_gpu", "leiden_res_1.0", "louvain", "hdbscan_15")}
        for name in ("louvain", "hdbscan_15"):
            mk, face, ms = marks[name]
            ax.plot(means[name], i + UP, mk, ms=ms, mfc=face, mec=GREY, mew=0.8, zorder=2)
        ax.plot(means["leiden_res_1.0"], i, "o", ms=4.8, mfc=GOLD, mec="white", mew=0.5, zorder=3)
        ax.plot(means["fissure_gpu"], i - UP, "o", ms=5.6, mfc=NAVY, mec="white", mew=0.6, zorder=4)
        ax.annotate(fix(means["fissure_gpu"], 3), (means["fissure_gpu"], i - UP), xytext=(5, 0), textcoords="offset points",
                    fontsize=6.8, color=NAVY, fontweight="bold", va="center_baseline")
        ax.annotate(fix(means["leiden_res_1.0"], 3), (means["leiden_res_1.0"], i), xytext=(-5, -1), textcoords="offset points",
                    fontsize=6.8, color=GOLD_INK, va="center_baseline", ha="right")
        names = [f"{r[1]}, {short(d[0])}" for r, d in zip(LABELLED, data)] + ["Mean"]
        rows_axis(ax, nrow, names if c == 0 else [""] * nrow)
        if c == 0:
            ax.get_yticklabels()[-1].set_fontweight("bold")
        ax.set_xlim(-0.03, 1.03); ax.set_xticks([0, 0.5, 1], ["0", "0.5", "1"]); ax.set_xlabel(lab, labelpad=2)
        claim(means["fissure_gpu"] > means["leiden_res_1.0"], f"{lab}: the FISSURE mean label sits right of the Leiden one")
    noise = sorted(m["hdbscan_15"]["noise_frac"] for _, m in data)
    P.fig.legend(handles=[
        Line2D([], [], marker="o", ls="", ms=6, mfc=NAVY, mec="white", label="FISSURE (no settings)"),
        Line2D([], [], marker="o", ls="", ms=5, mfc=GOLD, mec="white", label="Leiden, default resolution 1"),
        Line2D([], [], color=GOLD, lw=3, alpha=0.32, label="Leiden, resolution 0.2 to 5"),
        Line2D([], [], marker="o", ls="", ms=3.6, mfc=GREY, mec=GREY, label="Louvain"),
        Line2D([], [], marker="s", ls="", ms=3.4, mfc=GREY, mec=GREY, label="PhenoGraph (6 of 9 run)"),
        Line2D([], [], marker="D", ls="", ms=3.4, mfc="white", mec=GREY, mew=0.8,
               label=f"HDBSCAN ({100 * noise[0]:.0f}\u2013{100 * noise[-1]:.0f}% of points unassigned)"),
        Rectangle((0, 0), 1, 1, fc="#E6E8ED", ec="none", label="held out in v0.1.0")],
        loc="lower left", bbox_to_anchor=(0.03, 0.004), ncol=4, fontsize=6.8, handletextpad=0.5, columnspacing=1.6,
        labelspacing=0.45, handlelength=1.5, borderaxespad=0)
    claim(sum("phenograph" in m for _, m in data) == 6, "PhenoGraph was run on 6 of the 9 datasets")
    P.save(path)
    return P.fig


# ------------------------------------------------------------------ plate 2
def plate2(S, B, T, path):
    P = Plate(7.6, 9.0)
    old, new = "v" + T["previous"], "v" + T["version"]
    W, PEAK, ONE = T["wall_s"], T["peak_mib"], T["single"]

    # A: every paired timing
    listed = [k for _, g in TIMED for k, _ in g]
    claim(sorted(listed) == sorted(W), "panel A shows every input that was timed in both releases")
    best = max((v[0] / v[1], k, h) for k, r in W.items() for h, v in r.items())
    P.title(0.08, 0.2, "A", claim(best[2] == "l4", f"GPU fits up to {fix(best[0], 1)}\u00d7 as fast as {old}"),
            "Speed ratio, same machine, 3 runs each; line: slowest to fastest pair of runs")
    slots = []
    for head, group in TIMED:
        slots.append((head, None))
        slots += [(lab, k) for k, lab in sorted(group, key=lambda g: -max(v[0] / v[1] for v in W[g[0]].values()))]
    sized = {k: short(results(S, B, k)[0]) for k, _, _ in LABELLED}
    ax = P.ax(1.72, 0.66, 2.02, 5.32)
    ax.set_xscale("log"); ax.set_xlim(0.5, 3.0); ax.set_ylim(len(slots) - 0.4, -0.6)
    ax.axvline(1, color="#2A2A2A", lw=0.7, zorder=1)
    for i, (lab, k) in enumerate(slots):
        if k is None:
            ax.annotate(lab, (0, i), xycoords=("axes fraction", "data"), xytext=(-113, -1), textcoords="offset points", fontsize=6.8,
                        fontweight="bold", va="center", color="#444444", annotation_clip=False)
            continue
        ax.annotate(lab + (f", {sized[k]}" if k in sized else ""), (0, i), xycoords=("axes fraction", "data"), xytext=(-5, 0),
                    textcoords="offset points", fontsize=6.8, ha="right", va="center", annotation_clip=False)
        ax.plot([0.5, 3], [i, i], color="#ECEDF0", lw=0.6, zorder=0)
        for h, dy in (("h100", -0.24), ("l4", 0.0), ("cpu", 0.24)):
            if h in W[k]:
                a, b, lo, hi = W[k][h]
                _, col, mk = HARDWARE[h]
                ax.plot([lo, hi], [i + dy] * 2, color=col, lw=0.9, alpha=0.55, zorder=2)
                ax.plot(a / b, i + dy, mk, ms={"o": 4.4, "D": 3.3, "s": 3.4}[mk], mfc=col, mec="white", mew=0.4, zorder=3)
        if k == best[1]:
            a, b = W[k][best[2]][:2]
            ax.annotate(f"{fix(a, 1)} \u2192 {fix(b, 1)} s", (1, i), xytext=(3, 0), textcoords="offset points", fontsize=6.8,
                        color=NAVY, va="center_baseline", bbox=dict(fc="white", ec="none", pad=0.5))
    worst = min((v[0] / v[1], k, h) for k, r in W.items() for h, v in r.items())
    i = [k for _, k in slots].index(worst[1])
    ax.annotate("{} \u2192 {} s".format(*(fix(v, 1) for v in W[worst[1]][worst[2]][:2])), (1, i), xytext=(3, 0),
                textcoords="offset points", fontsize=6.8, color=HARDWARE[worst[2]][1], va="center_baseline",
                bbox=dict(fc="white", ec="none", pad=0.5))
    ax.spines["left"].set_visible(False); ax.set_yticks([])
    ax.xaxis.set_major_locator(mpl.ticker.FixedLocator([0.5, 0.7, 1, 1.5, 2, 3])); ax.xaxis.set_minor_locator(mpl.ticker.NullLocator())
    ax.set_xticklabels(["0.5\u00d7", "0.7\u00d7", "1\u00d7", "1.5\u00d7", "2\u00d7", "3\u00d7"])
    ax.set_xlabel(f"Times as fast as {old} (log scale)")
    for x, s, ha in ((0.965, "slower", "right"), (1.035, "faster", "left")):
        ax.annotate(s, (x, 1), xycoords=("data", "axes fraction"), xytext=(0, 1), textcoords="offset points", fontsize=6.8, color=SOFT,
                    ha=ha, va="bottom", annotation_clip=False)
    med = {h: [v[h][0] / v[h][1] for v in W.values() if h in v] for h in HARDWARE}
    P.fig.legend(handles=[Line2D([], [], marker=mk, ls="", ms={"o": 4.4, "D": 3.4, "s": 3.6}[mk], mfc=col, mec="white", mew=0.4,
                                 label=f"{nm} {fix(np.median(med[h]), 2)}\u00d7") for h, (nm, col, mk) in HARDWARE.items()],
                 loc="center right", bbox_to_anchor=(3.74 / P.w, 1 - 6.42 / P.h), ncol=3, fontsize=6.8, handletextpad=0.3,
                 columnspacing=1.2, borderaxespad=0, handlelength=1.0)
    P.text(0.27, 6.445, "Median", fontweight="bold", color="#444444")

    # shared by B and C
    size = {k: results(S, B, k)[0] for k, _, _ in LABELLED}
    big = {"gauss_1M_32": S["megascale_gpu"]["null_1M_32d"]["N"], "gauss_1M_50": S["megascale_gpu"]["null_1M_32d"]["N"],
           "atlas_1M_32": S["megascale_gpu"]["atlas_1M_20cls_rare"]["N"], "atlas_10M_32": S["megascale_gpu"]["atlas_10M_20cls_rare"]["N"],
           "nested_10M": S["megascale_gpu"]["nested_10M_24cls"]["n_cells"]}
    x0, w = 4.55, 2.92
    disk = S["megascale_gpu"][STREAM]
    rows, wall, gib = disk["n_cells"], disk["gpu_s"], disk["host_rss_gb"]

    def sizes_axis(ax):
        ax.set_xscale("log"); ax.set_yscale("log"); ax.set_xlim(1.7e3, 2.6e8)
        ax.set_xticks([1e4, 1e5, 1e6, 1e7, 1e8], ["10k", "100k", "1M", "10M", "100M"]); ax.minorticks_off()

    def fissure(ax, table, f=lambda v: v):
        for h, (_, col, mk) in HARDWARE.items():
            for k, n in {**size, **big}.items():
                if h in table.get(k, {}):
                    ax.plot(n, f(table[k][h][1]), mk, ms={"o": 4.4, "D": 3.4, "s": 3.6}[mk], mfc=col, mec="white", mew=0.4, zorder=4)

    # B: seconds against size
    ten = sorted(W[k]["h100"][1] for k, n in big.items() if n == 10_000_000)
    P.title(4.0, 0.2, "B", claim(ten[-1] < 60 and wall < 660, "10M points in under a minute, 100M in ten"),
            "Seconds per fit; other methods were timed separately, on CPU")
    ax = P.ax(x0, 0.5, w, 2.35)
    sizes_axis(ax); ax.set_ylim(0.05, 4000)
    for m, mk, face, edge, ms in (("hdbscan_15", "D", "white", GREY, 3.2), ("phenograph", "s", LIGHT, GREY, 3.4), ("leiden_res_1.0", "o", GOLD, "white", 4.4)):
        pts = sorted((n, results(S, B, k)[1][m]["time_s"]) for k, n in size.items() if m in results(S, B, k)[1])
        ax.plot(*zip(*pts), mk, ms=ms, mfc=face, mec=edge, mew=0.8 if face != GOLD else 0.4, zorder=2)
    fissure(ax, W)
    ax.plot(rows, wall, "o", ms=5.6, mfc=NAVY, mec="white", mew=0.5, zorder=5)
    ax.plot([10_000_000] * len(ten), ten, "D", ms=5, mfc=TEAL, mec="white", mew=0.5, zorder=5)
    ax.annotate(" and ".join(fix(v, 1) for v in ten) + " s\none H100", (10_000_000, ten[0]), xytext=(0, -6), textcoords="offset points", fontsize=6.8, color=TEAL,
                ha="center", va="top", linespacing=1.15)
    ax.annotate(f"{fix(wall, 0)} s\none L4,\none run", (rows, wall), xytext=(0, -6), textcoords="offset points", fontsize=6.8, color=NAVY,
                ha="center", va="top", linespacing=1.15)
    ax.set_yticks([0.1, 1, 10, 100, 1000], ["0.1", "1", "10", "100", "1,000"])
    ax.set_ylabel("Seconds (log scale)", labelpad=2)
    ax.set_xlabel("Points clustered (log scale)", labelpad=2)
    keys = [Line2D([], [], marker=mk, ls="", ms=ms, mfc=f, mec=e, mew=0.6, label=lab) for mk, ms, f, e, lab in (
        ("o", 4.4, NAVY, "white", "FISSURE, L4 GPU"), ("D", 3.4, TEAL, "white", "FISSURE, H100 GPU"), ("s", 3.6, PLUM, "white", "FISSURE, 8-core CPU"),
        ("o", 4.4, GOLD, "white", "Leiden (default)"), ("s", 3.4, LIGHT, GREY, "PhenoGraph"), ("D", 3.2, "white", GREY, "HDBSCAN"))]
    ax.legend(handles=keys, loc="upper left", bbox_to_anchor=(0.0, 1.0), fontsize=6.8, handletextpad=0.3, labelspacing=0.28,
              borderaxespad=0.1, handlelength=1.2)

    # C: host memory against size
    top = 3.6
    per_row = disk["n_dims"] * 4 / 2 ** 30                # GiB for one row of 4-byte numbers
    P.title(4.0, top, "C", claim(gib < 0.5 * rows * per_row, "100M points in under half the table's own size"),
            "Peak host memory; tables of 50 columns or fewer")
    ax = P.ax(x0, top + 0.3, w, 2.08)
    sizes_axis(ax); ax.set_ylim(0.05, 60)
    xs = np.array([1.7e3, 2.6e8])
    ax.plot(xs, xs * per_row, "--", color=GREY, lw=0.8, zorder=1)
    ax.annotate(f"the table itself\n({disk['n_dims']} columns, 4 bytes each)", (9e5, 9e5 * per_row), xytext=(6, -4), textcoords="offset points",
                fontsize=6.8, color=SOFT, va="top", linespacing=1.15)
    fissure(ax, PEAK, lambda v: v / 1024)
    ax.plot(rows, gib, "o", ms=5.6, mfc=NAVY, mec="white", mew=0.5, zorder=5)
    ax.annotate(f"{fix(gib, 2)} GiB", (rows, gib), xytext=(0, -6), textcoords="offset points", fontsize=6.8, color=NAVY,
                ha="center", va="top")
    copy = disk["temp_disk_gb_approx"]
    claim(abs(copy / (rows * per_row) - 1) < 0.02, "the temporary copy on disk is about as large as the table")
    ax.annotate(f"~{fix(copy, 1)} GiB\ntemporary\ncopy on disk", (rows, gib), xytext=(0, -16), textcoords="offset points", fontsize=6.8,
                color=SOFT, ha="center", va="top", linespacing=1.15)
    ax.set_yticks([0.1, 1, 10], ["0.1", "1", "10"]); ax.set_ylabel("GiB (log scale)", labelpad=2)
    ax.set_xlabel("Points clustered (log scale)", labelpad=2)

    # D: assigning new points
    y0 = 6.95
    O = S["online_predict_and_ood"]
    names = {"mnist_70k": "Digits", "hydra_22k": "Hydra cells"}
    P.title(0.08, y0, "D", claim(all(v["test_ari"] >= v["train_ari"] - 0.01 for v in O.values()),
                                 "New points are placed about as well as fitted ones"))
    rows = [("Agreement with labels (ARI)", None, None)]
    rows += [(names[k], O[k]["train_ari"], O[k]["test_ari"]) for k in names]
    rows += [("Telling unseen classes apart (AUROC)", None, None)]
    rows += sorted([(names[k], None, O[k]["ood_auroc"]) for k in names]
                   + [("Simulated, 500k points", None, ONE["packed_predict.mix_500k_20k.ood_auroc"][1]),
                      ("Blood subtypes, mean of 5", None, ONE["ood_5pair_auroc"][1])], key=lambda r: -r[2])
    ax = P.ax(1.42, y0 + 0.12, 1.75, 1.32)
    rows_axis(ax, len(rows), [r[0] if r[2] is not None else "" for r in rows])
    ax.set_xlim(0, 1.03)
    for i, (lab, a, b) in enumerate(rows):
        if b is None:
            ax.annotate(lab, (0, i), xycoords=("axes fraction", "data"), xytext=(-84, -1), textcoords="offset points", fontsize=6.8,
                        fontweight="bold", va="center", color="#444444", annotation_clip=False)
            continue
        ax.plot([0, 1], [i, i], color="#ECEDF0", lw=0.6, zorder=0)
        if a is not None:
            ax.plot(a, i, "o", ms=5.4, mfc="white", mec=GREY, mew=0.9, zorder=2)
        ax.plot(b, i, "o", ms=4.8, mfc=NAVY, mec="white", mew=0.5, zorder=3)
        ax.annotate(f"{fix(a, 2)} \u2192 {fix(b, 2)}" if a is not None else fix(b, 2), (1, i), xycoords=("axes fraction", "data"), xytext=(5, 0),
                    textcoords="offset points", fontsize=6.8, va="center_baseline", color=NAVY, annotation_clip=False)
    k = [r[0] for r in rows].index("Telling unseen classes apart (AUROC)")
    ax.plot([0.5, 0.5], [k + 0.5, len(rows) - 0.5], "--", color=GREY, lw=0.8, zorder=1)
    ax.annotate("chance", (0.5, len(rows) - 1), xytext=(-3, 0), textcoords="offset points", fontsize=6.8, color=SOFT, va="center", ha="right")
    ax.set_xticks([0, 0.5, 1], ["0", "0.5", "1"]); ax.tick_params(axis="x", pad=2)
    speed = sorted(v["cells_per_s"] for v in O.values())
    P.text(0.27, y0 + 1.75, f"Open: fitted points; filled: new points. {speed[0] / 1e3:.0f}k\u2013{speed[1] / 1e3:.0f}k new points per second", color=SOFT)

    # E: leaving out 1% of the points
    Q = S["subsample_stability_99pct_10x"]
    full = {k: results(S, B, k)[1]["fissure_gpu"] for k in STABLE}
    drift = {k: Q[k]["median_ari"] - full[k]["ari"] for k in STABLE}
    calm = [k for k in STABLE if abs(drift[k]) < 0.01]
    P.title(4.0, y0, "E", claim(len(calm) == 6 and "heart_60k" not in calm, "Dropping 1% of points: six of seven within 0.01"))
    ax = P.ax(5.02, y0 + 0.12, 1.55, 1.32)
    label = {k: lab for k, lab, _ in LABELLED}
    rows_axis(ax, len(STABLE), [label[k] for k in STABLE])
    ax.set_xlim(0, 1.03)
    for i, k in enumerate(STABLE):
        a, b = full[k]["ari"], full[k]["ari"] + drift[k]
        col = NAVY if k in calm else CRIMSON
        ax.plot([0, 1], [i, i], color="#ECEDF0", lw=0.6, zorder=0)
        ax.plot([a, b], [i, i], color=col, lw=1, zorder=1)
        ax.plot(a, i, "o", ms=5.8, mfc="white", mec=GREY, mew=0.9, zorder=2)
        ax.plot(b, i, "o", ms=3.8, mfc=col, mec="white", mew=0.4, zorder=3)
        ax.annotate(f"{fix(a, 3)} \u2192 {fix(b, 3)}", (1, i), xycoords=("axes fraction", "data"), xytext=(5, 0), textcoords="offset points",
                    fontsize=6.8, va="center_baseline", color=col, annotation_clip=False)
    ax.set_xticks([0, 0.5, 1], ["0", "0.5", "1"]); ax.tick_params(axis="x", pad=2)
    ax.set_xlabel("Agreement with labels (ARI)", labelpad=2)
    P.text(4.19, y0 + 1.86, "Open: all points; filled: median of ten 99% subsamples", color=SOFT)
    same = [r["gpu_cpu_ari"] for r in S["dev_fissure_cpu"].values()]
    same += [r["methods"]["fissure_cpu"]["gpu_cpu_ari"] for r in S["blind_holdout"].values()]
    P.text(4.19, y0 + 1.99, claim(all(v == 1.0 for v in same), f"CPU and GPU give identical groups on all {len(same)} inputs compared"),
           color=SOFT)
    P.save(path)
    return P.fig


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--out", default=os.path.join(HERE, "..", "docs"), help="where the two PNG files go")
    ap.add_argument("--release-table", default=None, help="full release table (JSON); default: look beside this repository")
    ap.add_argument("--sync", action="store_true", help="rewrite RELEASE_TABLE in this script from the full table")
    a = ap.parse_args()
    data = load(a.release_table, a.sync)
    os.makedirs(a.out, exist_ok=True)
    return (plate1(*data, os.path.join(a.out, "fig1_benchmark_overview.png")),
            plate2(*data, os.path.join(a.out, "fig2_scaling_and_stability.png")))


if __name__ == "__main__":
    main()
