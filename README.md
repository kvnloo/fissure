# FISSURE (v0.15.0)

**Zero-tuning, GPU-accelerated hierarchical clustering with calibrated null rejection.**

[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)
[![Python 3.10+](https://img.shields.io/badge/python-3.10+-blue.svg)](pyproject.toml)
[![PyPI](https://img.shields.io/pypi/v/fissure-cluster.svg)](https://pypi.org/project/fissure-cluster/)

FISSURE (`fissure-cluster`) replaces resolution-parameter clustering such as Leiden and Louvain. It returns a single cluster on homogeneous clouds, smooth trajectories, and skewed count nulls, recovers rare populations down to 0.05% of a dataset, and runs natively in C++20/CUDA with zero PyTorch or Numba required.

![FISSURE benchmark overview](docs/fig1_benchmark_overview.png)

*Figure 1: FISSURE v0.15.0 null calibration, rare-cell recovery, hierarchy consistency, and real-atlas accuracy against zero-tuning and swept incumbents.*

## Why FISSURE?

- **Zero tuning knobs:** No resolution parameter, neighborhood size `k`, or cluster count `K` to sweep.
- **Calibrated null rejection:** Returns `K = 1` across isotropic/anisotropic Gaussians, heavy-tailed distributions, smooth trajectories, 1M-cell clouds, 10k-cell Pearson-residual nulls (0/60), and published log1p/raw CD14 Poisson depth nulls (0/30 each).
- **Resolution-limit-free & hierarchical:** Separates 0.05%–0.5% rare populations alongside massive clusters without fragmenting giant clouds, while exposing exact multi-scale cuts via `cut(k)`.
- **Native speed & 100M-cell streaming:** Runs natively on CPU and NVIDIA GPU (0.14–0.44 GB VRAM above context), clustering 10M cells in 29.8–41.5 s on an H100 and 100M × 50 cells in 602.3 s at 8.58 GiB host RAM on one L4 GPU.

## How it works

FISSURE builds an adaptive reversible contact graph at local empty-ball scale, proposes candidate groups by spectral sweep, and greedily merges any pair whose diffusion separation fails an analytical likelihood and unimodal-spread test against a localized background.

The full mathematical derivation is in [METHOD.md](METHOD.md).

### What's new in v0.15.0

- **Strip-unit leaving & debiased longest-axis reach:** Uses the exact uniform-strip mixing ratio (π²/3 steps) across the parallel-conductor mouth plus a lazy longest-axis reach check, cutting `k-of-n` false splits 7.0× (35 → 5 of 432) and published multi-column one-hot 1.80× (74 → 41 of 144).
- **Clean count & depth nulls:** Published CD14 Poisson depth nulls drop to 0/30 across unscaled log1p, scaled log1p, and raw counts (binary drops 29 → 11 of 30), while 10k-cell analytic Pearson-residual count nulls stay 0/60.
- **100M single-L4 streaming & faster GPU diffusion:** Memory-mapped streaming clusters 100M × 50 cells (40 classes) on one L4 in 602.3 s at 8.58 GiB host RAM (single run; uses ~1× table size in `TMPDIR` with automatic fallback if disk space is tight), while resident GPU projection speeds up paired L4/H100 atlases up to 2.59× (median 1.06× L4, 1.09× H100, 1.01× CPU).
- **Sub-epsilon distant-island stability fix:** Drops kernel and affinity weights below float64 machine epsilon (where `1 + w == 1`) and eliminates `1 − 1` diagonal cancellation in the coarse preconditioner, curing rare positive-curvature crashes on real biological matrices with isolated sub-populations across CPU, CUDA, and Python fallback.
- **Stronger benchmark accuracy:** Across the 17 single-cell benchmarks, mean ARI (0.7536 → 0.7539), NMI (0.7940 → 0.7944), and macro-F1 (0.7691 → 0.7694) rise (14/17 unchanged; `duo_kumar` and `davie2018` improve; `mixology_sc_dropseq` moves 0.7556 → 0.7539), all 9 main atlases below match v0.14.0 (mean ARI 0.5334), and the 105-trial null battery stays 1/105.

## Installation

```bash
pip install fissure-cluster
```

Native prebuilt wheels ship for Linux x86_64/aarch64 and macOS x86_64/arm64 with only `numpy` and `scipy` required (GPU acceleration loads CUDA dynamically when present; source builds require a C++20 compiler, and `pip install "fissure-cluster[fallback]"` installs the pure-Python Numba reference engine).

## Quick start

```python
import numpy as np
from fissure import Fissure

X = np.random.default_rng(0).standard_normal((5000, 50)).astype(np.float32)
model = Fissure().fit(X)
print(model.n_clusters_)          # 1 on a homogeneous cloud

# Inductive assignment (vote matrix) and out-of-distribution novelty on unseen points
probs, novelty = model.predict_proba(X[:100])
labels = probs.argmax(axis=1)
```

Scanpy / AnnData wrapper:

```python
import fissure.tl as ftl
ftl.fissure(adata, use_rep="X_pca")  # writes adata.obs["fissure"]
```

## Benchmarks (zero tuning, paired L4 GPU and 8-core CPU; H100 for 10M)

Paired timing/RSS rows below run v0.14.0 and v0.15.0 side-by-side in alternating order on identical containers (3 repetitions per row, exact `VmHWM` host memory), except the 20M and 100M rows, which are single runs on one L4 GPU.

![FISSURE scaling and stability](docs/fig2_scaling_and_stability.png)

*Figure 2: FISSURE v0.15.0 GPU/CPU runtime and host-RAM scaling up to 100M cells, online inductive transfer, and subsample stability.*

### Native speed and host memory (v0.15.0 vs. v0.14.0, same-container paired)

| Benchmark | 8-core CPU wall (v0.14 → v0.15) | CPU peak RSS | L4 GPU wall (v0.14 → v0.15) | L4 host RSS | H100 GPU wall (v0.14 → v0.15) | H100 host RSS |
|---|---:|---:|---:|---:|---:|---:|
| PBMC 68k (68k × 50) | 2.87 → 2.87 s (1.00×) | 229 → 229 MB | 2.74 → 2.57 s (1.06×) | 415 → 415 MB | 1.35 → 1.25 s (1.08×) | 435 → 436 MB |
| MNIST (70k × 50) | 3.01 → 2.92 s (1.03×) | 238 → 239 MB | 2.90 → 2.79 s (1.04×) | 424 → 424 MB | 1.30 → 1.32 s (0.98×) | 443 → 446 MB |
| C. elegans packer (89k × 50) | 11.60 → 12.53 s (0.93×) | 235 → 235 MB | 24.76 → 9.55 s (2.59×) | 424 → 425 MB | 7.68 → 3.92 s (1.96×) | 444 → 444 MB |
| Human heart (60k × 50) | 3.91 → 3.86 s (1.01×) | 201 → 202 MB | 6.99 → 3.36 s (2.08×) | 391 → 392 MB | — | — |
| Gaussian 68k × 1,152 | 27.3 → 29.4 s (0.93×) | 964 → 966 MB | 17.3 → 19.0 s (0.91×) | 964 → 965 MB | 7.6 → 7.9 s (0.95×) | 965 → 965 MB |
| Wide 20.8k × 2,000 (rank-def.) | 9.2 → 9.6 s (0.95×) | 544 → 545 MB | — | — | — | — |
| NMF-20 3k × 2,000 (rank 20, f32) | 3.1 → 3.3 s (0.95×) | 306 → 306 MB | — | — | — | — |
| Varied-scale 3k × 2,000 (r50, f32) | 3.2 → 3.2 s (0.99×) | 301 → 301 MB | — | — | — | — |
| Duplicated-gene 8.8k × 2,000 (f32) | 11.4 → 11.6 s (0.98×) | 478 → 480 MB | — | — | — | — |
| Low-rank 8k × 2,000 (rank 50, f64) | 2.6 → 2.8 s (0.94×) | 338 → 348 MB | — | — | — | — |
| Null 1M × 32 | 12.42 → 12.25 s (1.01×) | 434 → 435 MB | 5.55 → 4.58 s (1.21×) | 519 → 559 MB | 2.28 → 1.88 s (1.22×) | 536 → 576 MB |
| Null 1M × 50 | 16.57 → 16.57 s (1.00×) | 641 → 641 MB | 6.90 → 5.52 s (1.25×) | 640 → 664 MB | — | — |
| Atlas 1M × 32 (20 classes) | 26.41 → 26.15 s (1.01×) | 481 → 484 MB | 23.98 → 21.70 s (1.11×) | 683 → 674 MB | 10.05 → 9.65 s (1.04×) | 696 → 694 MB |
| Atlas 10M × 32 (20 classes) | — | — | — | — | 34.0 → 29.8 s (1.14×) | 2510 → 2510 MB |
| Nested 10M × 32 (0.005% rare) | — | — | — | — | 46.1 → 41.5 s (1.11×) | 2448 → 2393 MB |
| Atlas 20M × 50 (40 classes, sep=18, mmap, 1 run) | — | — | 189.8 → 149.3 s (1.27×) | 5.54 → 1.88 GiB (2.95×) | — | — |
| Atlas 20M × 50 (40 classes, sep=3.5, mmap, 1 run) | — | — | 190.4 → 202.0 s (0.94×) | 5.52 → 1.90 GiB (2.91×) | — | — |
| Atlas 100M × 50 (40 classes, mmap, 1 run) | — | — | 602.3 s (ARI 1.000, K=40) | 8.58 GiB (~18.6 GiB temp) | — | — |

### Null calibration (ground truth K = 1)

| Dataset | FISSURE v0.15.0 (L4 GPU / 8c CPU) | Leiden (1.0) | Louvain | PhenoGraph | HDBSCAN |
|---|---:|---:|---:|---:|---:|
| Isotropic 50D Gaussian (10k) | **1** (0.44s / 0.40s) | 36 | 33 | 16 | 0 (100% noise) |
| Anisotropic 50D Gaussian (10k) | **1** (0.40s / 0.37s) | 10 | 8 | 9 | 0 (100% noise) |
| Heavy-tailed Student-t₄ 50D (10k) | **1** (0.51s / 0.51s) | 9 | 9 | 7 | 0 (100% noise) |
| 3D Swiss roll (15k) | **1** (1.02s / 0.83s) | 53 | 52 | 37 | 2 (8% noise) |
| Smooth trajectory (10k) | **1** (0.31s / 0.29s) | 10 | 10 | 10 | 3 (97% noise) |
| Curved uniform sheet (10k) | **1** (0.43s / 0.44s) | 12 | 10 | 12 | 4 (97% noise) |
| 1M-cell 32D Gaussian (1M) | **1** (1.88s H100, 0.31 GB VRAM, 576 MB host) | — | — | — | — |

On broader adversarial null checks, FISSURE v0.15.0 returns 0/60 false splits on 10k-cell analytic Pearson-residual count nulls, 0/30 across unscaled log1p, scaled log1p, and raw-count CD14 Poisson depth nulls (11/30 on binary counts), 0/240 across four other pure FACS cell types, and 0/80 across Zeisel 10× depth ramps.

On published structureless suites, it returns 15/15 heavy-tailed skewed nulls up to 200k rows, 0/60 ring/Cauchy/banana nulls, 2/27 skewed nulls on seeds 0+ and 1/27 on seeds 7700+, 0/24 64–100D skewed nulls, 0/48 line-density nulls, 0/40 small-N nulls, and 0/72 single-column one-hot nulls.

It also passes 0/15 shuffled PBMC 68k, 7/7 disconnected stacks, and 30/30 trachea ionocyte refits (shuffled Zeisel shows 7/15 false splits, unchanged from v0.14.0; see Known limitations).

### Resolution limit and 3-level hierarchy

| Benchmark | Metric | FISSURE v0.15.0 (L4 GPU / 8c CPU) | Leiden (res=1.0) | Leiden (res=0.2) | Louvain | HDBSCAN |
|---|---|---:|---:|---:|---:|---:|
| rare_extreme_50k (50k giant + five 0.05%–0.2% rare) | K / ARI / rare F1 / giant intact | **K=6, ARI 0.987, rF1 0.982, 100%** (1.37s / 2.00s) | K=11, ARI 0.006, rF1 0.939, 24% | K=6, ARI 0.990, rF1 0.986, 100% | K=13, ARI 0.004 | K=2, ARI -0.001 (71% noise) |
| multiscale_imbalanced_40k (200× imbalance, 3 levels) | Leaf / Mid / Super ARI | **1.000 / 1.000 / 1.000** (K=26, 1.68s / 1.67s) | 1.000 (flat) | 1.000 (flat) | 1.000 (flat) | 1.000 (0% noise) |
| hierarchical_tree_30k (3 → 12 → 60 nested) | Leaf / Mid / Super ARI | **1.000 / 1.000 / 1.000** (K=60, 2.01s / 2.22s) | 1.000 (flat) | 1.000 (flat) | 1.000 (flat) | 1.000 (0% noise) |

### Real high-dimensional and single-cell atlases

Datasets marked † were held out in v0.1.0 (candidates in later releases were evaluated on them before locking); accuracy numbers are read programmatically from [benchmarks/final_scorecard.json](benchmarks/final_scorecard.json).

| Dataset (N, true K) | FISSURE v0.15.0 (L4 GPU / 8c CPU) | Leiden (res=1.0) | Leiden sweep (0.2–5.0) ARI | Louvain | PhenoGraph | HDBSCAN |
|---|---:|---:|---:|---:|---:|---:|
| MNIST digits (70,000, 10) | K=10, ARI 0.918, NMI 0.905 (2.79s / 2.92s) | K=13, ARI 0.850, NMI 0.886 (10.97s) | 0.262–0.905 | ARI 0.785 | — | ARI 0.052 (83% noise) |
| Fashion-MNIST (70,000, 10) | K=9, ARI 0.468, NMI 0.665 (3.28s / 2.79s) | K=23, ARI 0.387, NMI 0.604 (10.31s) | 0.142–0.467 | ARI 0.412 | — | ARI 0.026 (35% noise) |
| Human immune (33,506, 16) | K=39, ARI 0.427, NMI 0.693, rF1 0.727 (1.68s / 1.44s) | K=39, ARI 0.282, NMI 0.639 (5.01s) | 0.168–0.386 | ARI 0.298 | ARI 0.318 (18.5s) | ARI 0.269 (36% noise) |
| Human heart (60,668, 66) | K=37, ARI 0.256, NMI 0.586, rF1 0.253 (3.36s / 3.86s) | K=43, ARI 0.081, NMI 0.563 (8.31s) | 0.039–0.252 | ARI 0.082 | — | ARI 0.577 (28% noise) |
| Hydra atlas (22,707, 38) | K=30, ARI 0.645, NMI 0.839, rF1 0.563 (1.53s / 1.22s) | K=37, ARI 0.611, NMI 0.823 (3.01s) | 0.367–0.617 | ARI 0.621 | ARI 0.611 (13.7s) | ARI 0.134 (52% noise) |
| Human pancreas † (16,382, 14) | K=26, ARI 0.435, NMI 0.704, rF1 0.420 (0.67s / 0.54s) | K=31, ARI 0.296, NMI 0.665 (3.17s) | 0.158–0.411 | ARI 0.316 | ARI 0.314 (9.4s) | ARI 0.111 (43% noise) |
| Human lung † (32,472, 17) | K=36, ARI 0.484, NMI 0.726, rF1 0.804 (2.09s / 1.56s) | K=41, ARI 0.427, NMI 0.734 (4.48s) | 0.224–0.484 | ARI 0.416 | ARI 0.387 (18.1s) | ARI 0.214 (40% noise) |
| PBMC 3k † (2,638, 8) | K=8, ARI 0.938, NMI 0.919, rF1 0.929 (0.08s / 0.10s) | K=8, ARI 0.928, NMI 0.901, rF1 0.929 (0.36s) | 0.141–0.928 | ARI 0.914 | ARI 0.937 (3.3s) | ARI 0.000 (100% noise) |
| Paul15 myeloid † (2,730, 19) | K=6, ARI 0.231, NMI 0.510, rF1 0.022 (0.10s / 0.12s) | K=10, ARI 0.365, NMI 0.577 (0.39s) | 0.169–0.365 | ARI 0.335 | ARI 0.340 (4.3s) | ARI 0.238 (24% noise) |

### Megascale (H100 / L4 GPU) and online prediction (L4 GPU, FISSURE v0.15.0)

| Task | Result | Time | Memory |
|---|---|---:|---:|
| 1,000,000 × 32, 20 disconnected classes incl. 0.05% rare | K = 20, ARI 1.000, rare F1 1.000; 3/3 runs bit-identical | 9.65 s | 0.25 GB VRAM |
| 10,000,000 × 32, 20 disconnected classes incl. 0.05% rare | K = 20, ARI 1.000, rare F1 1.000 | 29.78 s | 0.39 GB VRAM |
| 10,000,000 × 32, 20 disconnected organs w/ 24 nested subtypes (0.005% rare) | K = 23, macro-F1 0.961, rare F1 0.927 (85.2 s on L4) | 41.54 s | 0.33 GB VRAM |
| 100,000,000 × 50, 40 classes (memory-mapped L4 streaming, 1 run) | K = 40, ARI 1.000 | 602.3 s | 8.58 GiB host (~18.6 GiB temp) |
| `predict()` on MNIST, 11,211 unseen cells | 88,555 cells/s; test ARI 0.953; OOD AUROC 0.949 | 0.127 s | — |
| `predict()` on Hydra, 4,348 unseen cells | 44,439 cells/s; test ARI 0.578; OOD AUROC 0.964 | 0.098 s | — |

## Known limitations (v0.15.0)

- **Ultra-rare real spikes & closely related OOD pairs:** On real blood cells spiked at 0.2% (20 of 10,040 cells), rare-group F1 is 0.27 (vs. 0.97 at 0.5% and 0.76–0.88 on airway ionocytes/tuft/neuroendocrine cells); OOD novelty AUROC is 0.964 on Hydra and 0.949 on MNIST, and 0.785 averaged across five closely related blood-subtype pairs.
- **Small synthetic power trades:** The stricter strip-unit leaving law resolves 764 vs. 771 of 1,000 crossing 9D cones, 8 vs. 9 of 24 scaled-copy pairs, and 0.490 vs. 0.498 (n=150) / 0.707 vs. 0.723 (n=300) on fresh-PCA small-N subsamples.
- **Discrete, binary-count & shuffled-Zeisel nulls:** Binary CD14 counts drop 29 → 11/30, published multi-column one-hot 74 → 41/144, and sparse `k-of-n` 35 → 5/432; shuffled Zeisel count-PCA tables show 7/15 false splits (0/5 at 5k, 2/5 at 10k, 5/5 at 35k, unchanged from v0.14.0).
- **Temporary disk copy for memory-mapped streaming:** Streaming a read-only memory-mapped file writes a temporary canonical copy (~1× table size in `TMPDIR`, unlinked on exit) to keep host RSS around half the table size; if temp disk space is unavailable, FISSURE falls back automatically to direct reads, raising host RSS above the table size (e.g. 4.51 GiB vs. 1.82 GiB on a 3.73 GiB 20M table).
- **Minor wall-time and VRAM trades:** CPU wall times rise modestly on `davie_57k` (9.4 → 11.2 s), `packer_89k` (11.6 → 12.5 s), and `hydra_22k` (0.71 → 1.22 s CPU, 1.17 → 1.53 s L4), and 1,152D Gaussian rises ~9–11% (17.3 → 19.0 s L4, 27.3 → 29.4 s CPU). Resident GPU projection lifts 1M–10M peak VRAM above context from 0.15 GB to 0.31–0.44 GB.
- **Human heart subsample stability:** Full-dataset human heart ARI stays 0.256 while 99%-subsample median ARI stays 0.164 (0 collapses).
- **Open sensitive constants (7):** Seven dimensionless factors remain sensitive under 0.5×/2× sweeps: both `0.5 * rank` factors, merge factor `3`, innovation `0.5`, prior `0.25`, noise `0.5`, and the derived `π²/3` strip-unit factor (0.5× raises `k-of-n` 5 → 32/432; 2× drops cones 237 → 1/300).

<details>
<summary>Fixed internal constants and modeling choices</summary>

FISSURE exposes zero user-facing clustering hyperparameters, but its analytical score retains fixed internal dimensionless constants documented in [METHOD.md](METHOD.md).

Seven dimensionless factors (both `0.5 * rank` factors, merge factor `3`, innovation `0.5`, prior `0.25`, noise `0.5`, and `π²/3`) are sensitive under 0.5×/2× sweeps and remain open canonicalization targets.

</details>

## License and citation

Released under the [MIT License](LICENSE). See [CITATION.cff](CITATION.cff) for citation metadata.
