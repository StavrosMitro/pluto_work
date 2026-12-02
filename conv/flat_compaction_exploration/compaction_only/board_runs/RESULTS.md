# Compaction-only FPGA results

16/16 runs PASS; 32/32 datasets PASS; no timeouts or traps. Mean of the two datasets, not repeated-run statistics.

| Bitstream | Pass | Layer | Data0 cycles | Data1 cycles | Mean cycles | Ratio to whole-layer separate |
|---|---|---|---:|---:|---:|---:|
| L4_V512 | fwd | conv1_2 | 49,272 | 49,179 | 49,225.5 | 2.60% |
| L4_V512 | fwd | conv2_2 | 40,182 | 40,095 | 40,138.5 | 1.86% |
| L4_V512 | dinput | conv1_2 | 4,455,384 | 4,457,225 | 4,456,304.5 | 6.47% |
| L4_V512 | dinput | conv2_2 | 2,749,077 | 2,743,202 | 2,746,139.5 | 3.69% |
| L2_V1024 | fwd | conv1_2 | 63,532 | 63,388 | 63,460.0 | 2.16% |
| L2_V1024 | fwd | conv2_2 | 47,383 | 47,264 | 47,323.5 | 1.52% |
| L2_V1024 | dinput | conv1_2 | 5,852,188 | 5,846,406 | 5,849,297.0 | 5.55% |
| L2_V1024 | dinput | conv2_2 | 4,471,102 | 4,476,749 | 4,473,925.5 | 4.09% |
| L4_V2048 | fwd | conv1_2 | 49,272 | 49,223 | 49,247.5 | 3.20% |
| L4_V2048 | fwd | conv2_2 | 40,174 | 40,095 | 40,134.5 | 2.37% |
| L4_V2048 | dinput | conv1_2 | 4,454,218 | 4,451,443 | 4,452,830.5 | 7.78% |
| L4_V2048 | dinput | conv2_2 | 2,751,739 | 2,751,419 | 2,751,579.0 | 4.62% |
| L2_V4096 | fwd | conv1_2 | 63,793 | 63,744 | 63,768.5 | 2.29% |
| L2_V4096 | fwd | conv2_2 | 47,386 | 47,264 | 47,325.0 | 1.61% |
| L2_V4096 | dinput | conv1_2 | 5,839,667 | 5,847,523 | 5,843,595.0 | 5.84% |
| L2_V4096 | dinput | conv2_2 | 4,475,564 | 4,476,770 | 4,476,167.0 | 4.42% |

The compaction-only interval follows the real padding/compute producer and includes timing-boundary fence cost. The original whole-layer timings remain unchanged. The ratio is contextual, not an exact additive share or a measured end-to-end saving: the additional fence serializes the boundary. Forward N=1; dInput N=32. Only vectorized compaction was tested.

The first 15 outputs were recovered from MD5-verified captures without rerunning their kernels. The final run completed on recovery. A shared fetch-helper path change interrupted host bookkeeping after run 15; this was not a hardware failure.

[Raw dataset CSV](measurements.csv) · [Summary CSV](summary.csv) · [State](status.json)
