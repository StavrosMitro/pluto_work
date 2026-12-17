# FPGA convolution presentation plots

[All 12 main plots (PDF)](FPGA_PRESENTATION_PLOTS.pdf) · [NCHWc block-size appendix (7 pages)](NCHWC_BLOCK_SIZE_APPENDIX.pdf)

All labels are in English. FP32, dataset 0, hardware cycles; lower cycles are better. No new board runs were started.
Only PASS results with a valid reference are used. Packing and compaction are excluded. These are best measured kernels, not an exhaustive optimum.

## Definitions

- **Architecture:** lane count, VLEN in bits, and AXI width (64 bits for 2 lanes; 128 bits for 4 lanes).
- **Constant vector bytes per lane:** VLEN / (8 × lanes). The available pairs are 16, 64 and 256 bytes/lane.
- **Best-per-architecture scaling:** independently select the fastest measured kernel on each architecture. Both kernel and LMUL can change.
- **Fixed-kernel scaling:** select the fastest 2-lane kernel among those with PASS on both paired architectures, then hold its kernel, LMUL, mode and block size fixed.
  Two NCHWc pairs need this shared-kernel restriction because the unrestricted 2-lane winner becomes SKIP under the no-VL-gain policy on 4 lanes. They are marked †.
- Scaling is cycle(2 lanes) / cycle(4 lanes); the ideal reference is 2×. VLEN and AXI width also scale, so this is architecture scaling rather than an isolated lane-count effect.
- **Unroll comparison:** reselect the best configuration inside each LMUL and architecture. NCHWc main plots also optimize B; the appendix holds B fixed.
- **Pluto labels:** tile choices and --ufactor describe the recipe. A tile factor is not automatically an actual unroll factor; different bodies/tails can have different unrolling.
- Timeout, SKIP, and unselected configurations have no invented cycle values. Missing bars explain why.
- NCHWc uses the latest bias-copy measurements, including already collected single-buffer variants; remaining single-buffer variants were intentionally omitted.
- The new scheduler NCHWc kernels have no FPGA measurements and are excluded. Conv2_2 Flat/NCHW use the 100 recipes transferred from conv1_2.

## Plot files

| Category | Plot | PNG | PDF | SVG |
|---|---|---|---|---|
| Best kernel by architecture | Best measured kernel by architecture — conv1_2 | [PNG](01_best_kernel_conv1_2.png) | [PDF](01_best_kernel_conv1_2.pdf) | [SVG](01_best_kernel_conv1_2.svg) |
| Best kernel by architecture | Best measured kernel by architecture — conv2_2 | [PNG](01_best_kernel_conv2_2.png) | [PDF](01_best_kernel_conv2_2.pdf) | [SVG](01_best_kernel_conv2_2.svg) |
| Scaling at constant vector bytes per lane | Best-per-architecture scaling — conv1_2 | [PNG](02_scaling_retuned_conv1_2.png) | [PDF](02_scaling_retuned_conv1_2.pdf) | [SVG](02_scaling_retuned_conv1_2.svg) |
| Scaling at constant vector bytes per lane | Best-per-architecture scaling — conv2_2 | [PNG](02_scaling_retuned_conv2_2.png) | [PDF](02_scaling_retuned_conv2_2.pdf) | [SVG](02_scaling_retuned_conv2_2.svg) |
| Scaling at constant vector bytes per lane | Fixed-kernel scaling (best shared kernel on 2 lanes) — conv1_2 | [PNG](02_scaling_fixed_conv1_2.png) | [PDF](02_scaling_fixed_conv1_2.pdf) | [SVG](02_scaling_fixed_conv1_2.svg) |
| Scaling at constant vector bytes per lane | Fixed-kernel scaling (best shared kernel on 2 lanes) — conv2_2 | [PNG](02_scaling_fixed_conv2_2.png) | [PDF](02_scaling_fixed_conv2_2.pdf) | [SVG](02_scaling_fixed_conv2_2.svg) |
| Best unroll configuration per LMUL | Best unroll configuration per LMUL — Flat — conv1_2 | [PNG](03_best_unroll_flat_conv1_2.png) | [PDF](03_best_unroll_flat_conv1_2.pdf) | [SVG](03_best_unroll_flat_conv1_2.svg) |
| Best unroll configuration per LMUL | Best unroll configuration per LMUL — NCHW — conv1_2 | [PNG](03_best_unroll_nchw_conv1_2.png) | [PDF](03_best_unroll_nchw_conv1_2.pdf) | [SVG](03_best_unroll_nchw_conv1_2.svg) |
| Best unroll configuration per LMUL | Best unroll configuration per LMUL — NCHWc — conv1_2 · best B may vary with LMUL | [PNG](03_best_unroll_nchwc_conv1_2.png) | [PDF](03_best_unroll_nchwc_conv1_2.pdf) | [SVG](03_best_unroll_nchwc_conv1_2.svg) |
| Best unroll configuration per LMUL | Best unroll configuration per LMUL — Flat — conv2_2 | [PNG](03_best_unroll_flat_conv2_2.png) | [PDF](03_best_unroll_flat_conv2_2.pdf) | [SVG](03_best_unroll_flat_conv2_2.svg) |
| Best unroll configuration per LMUL | Best unroll configuration per LMUL — NCHW — conv2_2 | [PNG](03_best_unroll_nchw_conv2_2.png) | [PDF](03_best_unroll_nchw_conv2_2.pdf) | [SVG](03_best_unroll_nchw_conv2_2.svg) |
| Best unroll configuration per LMUL | Best unroll configuration per LMUL — NCHWc — conv2_2 · best B may vary with LMUL | [PNG](03_best_unroll_nchwc_conv2_2.png) | [PDF](03_best_unroll_nchwc_conv2_2.pdf) | [SVG](03_best_unroll_nchwc_conv2_2.svg) |
| NCHWc block-size appendix | Best unroll configuration per LMUL — NCHWc — conv1_2 · B=8 | [PNG](03_best_unroll_nchwc_conv1_2_B8.png) | [PDF](03_best_unroll_nchwc_conv1_2_B8.pdf) | [SVG](03_best_unroll_nchwc_conv1_2_B8.svg) |
| NCHWc block-size appendix | Best unroll configuration per LMUL — NCHWc — conv1_2 · B=16 | [PNG](03_best_unroll_nchwc_conv1_2_B16.png) | [PDF](03_best_unroll_nchwc_conv1_2_B16.pdf) | [SVG](03_best_unroll_nchwc_conv1_2_B16.svg) |
| NCHWc block-size appendix | Best unroll configuration per LMUL — NCHWc — conv1_2 · B=32 | [PNG](03_best_unroll_nchwc_conv1_2_B32.png) | [PDF](03_best_unroll_nchwc_conv1_2_B32.pdf) | [SVG](03_best_unroll_nchwc_conv1_2_B32.svg) |
| NCHWc block-size appendix | Best unroll configuration per LMUL — NCHWc — conv2_2 · B=8 | [PNG](03_best_unroll_nchwc_conv2_2_B8.png) | [PDF](03_best_unroll_nchwc_conv2_2_B8.pdf) | [SVG](03_best_unroll_nchwc_conv2_2_B8.svg) |
| NCHWc block-size appendix | Best unroll configuration per LMUL — NCHWc — conv2_2 · B=16 | [PNG](03_best_unroll_nchwc_conv2_2_B16.png) | [PDF](03_best_unroll_nchwc_conv2_2_B16.pdf) | [SVG](03_best_unroll_nchwc_conv2_2_B16.svg) |
| NCHWc block-size appendix | Best unroll configuration per LMUL — NCHWc — conv2_2 · B=32 | [PNG](03_best_unroll_nchwc_conv2_2_B32.png) | [PDF](03_best_unroll_nchwc_conv2_2_B32.pdf) | [SVG](03_best_unroll_nchwc_conv2_2_B32.svg) |
| NCHWc block-size appendix | Best unroll configuration per LMUL — NCHWc — conv2_2 · B=64 | [PNG](03_best_unroll_nchwc_conv2_2_B64.png) | [PDF](03_best_unroll_nchwc_conv2_2_B64.pdf) | [SVG](03_best_unroll_nchwc_conv2_2_B64.svg) |

## Exact plotted data and provenance

- [36 architecture/layout/layer winners](best_kernel_by_architecture.csv)
- [Best configuration within each measured LMUL](best_unroll_per_lmul.csv)
- [36 scaling comparisons, chosen kernels and speedups](scaling_comparisons.csv)
- [Input hash, architecture definitions and figure inventory](manifest.json)
