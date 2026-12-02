> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# FC1 maxfuse: dWeights + momentum-SGD update

Scope: `fc/minivggnet/fc1/dWeights_update/implementations/dwu_maxfuse/unrolled`, all six architectures, FP32,
batch 32, 4096 inputs, 512 outputs, double buffering only. The standard
variant stores dW as well as updating weights and momentum; `FC_NO_DW_STORE`
is not enabled. This is the untiled per-element fused version.

There are 52 generated kernels and 302 eligible measurements, using the
existing 100% VL utilization rule:

| Bitstream | Measurements |
|---|---:|
| L2_V256 | 52 |
| L4_V512 | 52 |
| L2_V1024 | 52 |
| L4_V2048 | 52 |
| L2_V4096 | 50 |
| L4_V8192 | 44 |

The original generated kernels are compiled unchanged. The shared FC harness
is built with KIND_DW=2, NV=512. It restores weights/momentum before each
variant and checks dW, momentum and weights exactly against its FMA-aware
reference. Initialization and checks are outside the kernel timing interval.
The existing Spike VLEN4096 log has 52/52 PASS. The VLEN1024 log is incomplete
(22 PASS rows); it is not treated as a completed validation run.

Progress stores are outside timing. The same per-kernel 10-second watchdog as
the initial FC sweep is used; initialization, poisoning and validation have
separate 60-second phase limits. After a kernel timeout the board is reset,
partial results are preserved and execution resumes with the next variant
after fresh PL programming. A trap or an initialization/check timeout stops
the worker for inspection. Each architecture starts with fresh PL programming.

The detached worker owns the shared FPGA controller lock. Live state is in
`status.json`; source/binary hashes in `images.json`; results in
`measurements.csv`; logs in `worker.log` and the per-architecture folders.
The exact selected rows are copied to `run_list.csv` before building.
No measurements from the earlier unfused FC sweep are reused.
