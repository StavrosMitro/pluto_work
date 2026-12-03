# conv

[Workspace](../README.md)

Ένας φάκελος ανά ροή (αναδιοργάνωση 2026-12-02). Η νέα ροή μόνο με Pluto (`--coeff-bound`) θα μπει δίπλα.

- [`batch_tiling_flow/`](batch_tiling_flow/): Batch tiling: κόβεται μόνο το batch, με μέγεθος από Python (closed form για 2 MiB), χειροκίνητο `tile.sizes` και Pluto με `--identity` (έτρεχε με το patched binary, που διαγράφηκε): dInput/dWeights conv1_2/conv2_2. Εδώ είναι και τα TSS (μοντέλο μεγεθών του patched Pluto) και τα fc v3.1.
- [`pluto_unroll_flow/`](pluto_unroll_flow/): Παλιός stock Pluto (`--identity`, `tile.sizes` ή unroll-jam) με generated/unrolled RVV: forward conv1_2/conv2_2 (NCHW, FLAT, NCHWc, NHWC), ResNet-18, παλιά fc runs.
- [`tilemind_flow/`](tilemind_flow/): Pluto + TileMind: tiles από TileMind, register blocking/RVV από τα δικά μας scripts (conv1_1/conv2_1, dW direct_gather/packed, fc, operators, fused).

Κοινά για όλες τις ροές:
- [`cache_order_probe_20261113/`](cache_order_probe_20261113/)
- [`flat_compaction_exploration/`](flat_compaction_exploration/)

Κάθε κελί `<layer>/<pass>/<layout>/`: `README.md`, `measurements.csv`, `rvv/` (μόνο μετρημένοι kernels), `scalar/`, `pluto/`, `harness/`, `history/`.

[Πίνακας: σε ποια ροή είναι κάθε layer/pass/layout](LAYERS.md)
