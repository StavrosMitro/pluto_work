# Corrected power-of-two split measurements

Two modes for each of the same 16 architecture/kernel combinations (no V256/V8192):
- full: unchanged promoted split binary, 2 datasets, padding + compute + dense output.
- store_only: 1 synthetic dataset, no padding or convolution MACs; vector loads
  initialize each accumulator from FC_STREAM, then execute the same split-store
  code with the same strip bounds, unrolls and LMUL. Stream values vary across
  batch/channel/spatial position, including garbage columns. Full dense output
  is checked against its corresponding stream indices.

The store_only number includes synthetic accumulator loads, initialization
instructions and loop/strip-control overhead plus split stores and timing fences.
It is not the pure store instruction cost, nor an exact additive share of full
layer time: producer and cache behavior differ. Test data creation and output
poisoning are outside timing. The real full-layer binaries remain unchanged.

All FPGA sources and binaries are kept apart from the archived failing NP2
implementation and prior results. Each binary gets a reset/reload. PL is
reprogrammed at least every two binaries and after any failure. The full
executable watchdog is 20 seconds, including validation; FAIL/timeout never
becomes a valid cycle comparison. Per-dataset CSV includes the mode.

Prior separate compaction percentages are recorded in
../compaction_only/board_runs/RESULTS.md and summary.csv: approximately
1.52–3.20% of forward whole-layer cycles, and 3.69–7.78% for dInput. These
ratios use fenced standalone compaction and are contextual, not exact savings.

## Τελική σύγκριση επίδοσης και μνήμης

[Report separate/split και memory tradeoff](COMPACTION_TRADEOFF_REPORT.md) · [Πίνακας κύκλων/ποσοστών](COMPACTION_COMPARISON.csv).
