# Forward kernels inside training vs standalone

[PNG](FORWARD_TRAINING_VS_STANDALONE.png) · [PDF](FORWARD_TRAINING_VS_STANDALONE.pdf) · [SVG](FORWARD_TRAINING_VS_STANDALONE.svg)

The initial measurements are the isolated FPGA harness, dataset 0. The training-context measurements
are the same kernel functions inside MiniVGGNet, round1, image 1 of batch 2, FP32, 50 MHz.
This uses a fixed image index throughout, not the fastest rerun. Machine code is identical in all 24 comparisons.

Only the conv1_2 and conv2_2 kernel calls are timed. Padding, compaction, weight packing and layout conversion
are outside this plotted metric. These are not complete network-forward or training-step cycle counts.
The full training step was compiled, but collection stopped after the forward report.

Three round1 runs have a layer VERIFY failure. Their timings are explicitly hatched and starred,
and should not be interpreted as validated end-to-end performance. See [the diagnosis](../../../../../networks/minivggnet/VERIFY_FAILURES.md).

| Architecture | Layout | Layer | Standalone cycles | Training kernel cycles | Change | VERIFY |
|---|---|---|---:|---:|---:|---|
| L2_V256 | Flat | conv1_2 | 3,477,463 | 3,597,285 | +3.45% | PASS |
| L2_V256 | NCHW | conv1_2 | 3,183,273 | 3,301,712 | +3.72% | PASS |
| L2_V256 | NHWC | conv1_2 | 3,135,784 | 3,198,758 | +2.01% | PASS |
| L2_V1024 | Flat | conv1_2 | 2,777,752 | 2,838,015 | +2.17% | PASS |
| L2_V1024 | NCHW | conv1_2 | 2,762,721 | 2,827,713 | +2.35% | PASS |
| L2_V1024 | NHWC | conv1_2 | 2,668,556 | 2,675,257 | +0.25% | FAIL |
| L4_V512 | Flat | conv1_2 | 1,761,198 | 1,832,488 | +4.05% | PASS |
| L4_V512 | NCHW | conv1_2 | 1,951,488 | 2,025,961 | +3.82% | PASS |
| L4_V512 | NHWC | conv1_2 | 1,792,206 | 1,883,116 | +5.07% | PASS |
| L4_V2048 | Flat | conv1_2 | 1,404,149 | 1,432,495 | +2.02% | PASS |
| L4_V2048 | NCHW | conv1_2 | 1,847,986 | 1,916,571 | +3.71% | FAIL |
| L4_V2048 | NHWC | conv1_2 | 1,846,100 | 1,943,646 | +5.28% | PASS |
| L2_V256 | Flat | conv2_2 | 3,921,598 | 4,063,953 | +3.63% | PASS |
| L2_V256 | NCHW | conv2_2 | 4,163,310 | 4,273,229 | +2.64% | FAIL |
| L2_V256 | NHWC | conv2_2 | 3,053,778 | 3,139,552 | +2.81% | PASS |
| L2_V1024 | Flat | conv2_2 | 3,006,164 | 3,041,545 | +1.18% | PASS |
| L2_V1024 | NCHW | conv2_2 | 3,753,807 | 3,822,370 | +1.83% | PASS |
| L2_V1024 | NHWC | conv2_2 | 2,480,898 | 2,531,182 | +2.03% | PASS |
| L4_V512 | Flat | conv2_2 | 2,061,318 | 2,127,419 | +3.21% | PASS |
| L4_V512 | NCHW | conv2_2 | 3,441,391 | 3,515,679 | +2.16% | PASS |
| L4_V512 | NHWC | conv2_2 | 1,554,737 | 1,612,777 | +3.73% | PASS |
| L4_V2048 | Flat | conv2_2 | 1,590,967 | 1,614,555 | +1.48% | PASS |
| L4_V2048 | NCHW | conv2_2 | 3,438,167 | 3,515,493 | +2.25% | PASS |
| L4_V2048 | NHWC | conv2_2 | 1,325,821 | 1,326,234 | +0.03% | PASS |

[Exact plotted CSV and preprocessing components](forward_training_vs_standalone.csv).
Reproduce: `python vggnet_fwd/plot_training_vs_standalone.py` from the repository root.
