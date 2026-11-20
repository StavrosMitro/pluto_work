# MiniVGG conv1_1 / conv2_1 FPGA double-buffer sweep

Input plan: `experiments/tilemind/minivgg_double_buffer_20261112/run_plan.json`.
All 3808 specified kernel/architecture entries are retained, including the four
spill-reduced comparisons. No V256/V8192, additional coverage/ceil filtering,
minimum register count or spill exclusion is applied. Supplied source SHA256
values are verified before compilation. Production RVV sources stay unchanged;
only their exported `kernel` symbol is renamed at compile time for linking.

The 982 binaries each contain at most four kernels of the same case:
L4_V512: 313; L2_V1024: 245; L4_V2048: 222; L2_V4096: 202.
One deterministic integer-valued FP32 dataset per kernel, N=32 in every supplied
case, no repetitions. Dataset initialization and output poison/check are outside
timing. Independent native scalar references are computed and fully checked;
a sample of the new total driver is checked in Spike for each of the 18 cases
before its first FPGA group. Sample coverage is not a correctness claim for all
3808 variants; every completed FPGA kernel receives full dense-output validation.

Timing is one fenced interval, without intermediate fences:
- Forward: input padding + supplied kernel + dense output (Flat compaction).
  Weights/bias layout initialization is outside timing.
- dInput: dO padding + weight rotation/transpose into the required layout +
  supplied kernel + dense output (Flat compaction).
- dWeights: input padding and gradient packing + supplied kernel. dW is already
  dense in its native KCRS / RSCK layout; there is no output compaction.

Raw inputs use the native layout of each case. Thus NHWC is not additionally
charged for converting a canonical NCHW activation. All drivers use the same
input/weight formulas as the existing independently checked case harness.
Flat synthetic padding columns are excluded from the final dense-output check.
Only the mathematical dense output enters performance comparisons.

Every binary execution receives fresh PL programming, core reset/reload, full
loaded-image MD5 check, and cleared trap/progress/start-index words. Host commands
use split echo tokens to avoid premature completion from echoed UART commands.
Compressed packages and fetched result logs are MD5-verified. Staging is in the
reserved PSU DDR range, with Linux RAM overlap checked before use.

A progress watchdog allows 10 s for each timed total-layer kernel and 60 s for
initialization, poisoning or checking phases separately, sampled every second.
Counters/printf/checks are outside the timed interval. The watchdog is not a
hardware PC trace and does not establish a cause of a timeout.

Default pending clarification: after an interrupted group, record the timed-out
kernel and rerun the same binary from the next not-yet-attempted index with fresh
PL. Completed rows are not executed again. `SKIP_REMAINDER` requests the alternative
policy of marking remaining group rows NOT_REACHED. Such rows are not measured
kernel timeouts. `STOP` pauses after the current dose.

The detached worker holds the common FPGA controller lock throughout the sweep.
State: `status.json`; per-kernel measurements: `measurements.csv`; exact grouped
plan: `group_plan.json`; live worker log: `worker.log`; raw logs/metadata: `runs/`.
Per-image manifests preserve the supplied rows, driver/reference and binary hashes.
The first local preparation created status.json but did not touch the FPGA; the
actual first worker therefore starts with `--resume`.

This is a separate suite. No old kernel-only or previous-layer measurements are
reused. Resume only when authorized, with `python3 sweep.py --resume` after
checking the controller lock and any STOP file.
