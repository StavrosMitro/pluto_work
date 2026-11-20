# NHWC dInput filter-tap unroll experiment

Compare (Ur,Us)=(1,1), (1,3), (3,1) with the measured (3,3) baseline,
holding output block and LMUL fixed. FP32, batch=32, conv1_2/conv2_2,
one dataset, single-kernel binaries, ten-second program limit.

The selected 15 measured architecture/LMUL/layer cells require 45 new calls.
V8192 adds two transferred V4096 m1 blocks, each with a fresh full-tap
baseline and three variants: **53 total calls, 26 binaries, six bitstreams**.

- [Comparison table](COMPARISON.md)
- [Comparison CSV](../../../results/conv/fpga/dinput_nhwc_taps/tap_comparisons.csv)
- [Raw result report](RESULTS.md)
- [Coverage and missing cases](coverage.json)
- [Exact selection](selection.json)
- [Sampled Spike validation](validation.json)
- [Compiler loop-preservation checks](loop_preservation_checks.json)
- [Background phase, PID and log](background_process.json)
- [Generated sources and methodology](../../../conv/minivggnet/_shared/dinput/nhwc_tap_unroll/README.md)

An empty cycle value is not a timing. Until execution completes it can mean
pending; consult the coverage/raw report to distinguish pending and timeout.
The same double-buffer scheduler is used, but a one-tap body cannot prefetch
a second visible weight. Existing full-tap results and plots remain separate.
