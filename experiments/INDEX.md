# experiments

[Workspace](../README.md)

Ένας φάκελος ανά ροή (αναδιοργάνωση 2026-12-02). Η νέα ροή μόνο με Pluto (`--coeff-bound`) θα μπει δίπλα.

- [`batch_tiling_flow/`](batch_tiling_flow/): Batch tiling: κόβεται μόνο το batch, με μέγεθος από Python (closed form για 2 MiB), χειροκίνητο `tile.sizes` και Pluto με `--identity` (έτρεχε με το patched binary, που διαγράφηκε): dInput/dWeights conv1_2/conv2_2. Εδώ είναι και τα TSS (μοντέλο μεγεθών του patched Pluto) και τα fc v3.1.
- [`pluto_unroll_flow/`](pluto_unroll_flow/): Παλιός stock Pluto (`--identity`, `tile.sizes` ή unroll-jam) με generated/unrolled RVV: forward conv1_2/conv2_2 (NCHW, FLAT, NCHWc, NHWC), ResNet-18, παλιά fc runs.
- [`tilemind_flow/`](tilemind_flow/): Pluto + TileMind: tiles από TileMind, register blocking/RVV από τα δικά μας scripts (conv1_1/conv2_1, dW direct_gather/packed, fc, operators, fused).

Κοινά για όλες τις ροές:
- [`cache_counters_20261119/`](cache_counters_20261119/)
- [`fpga/`](fpga/)
- [`input_stationary/`](input_stationary/)
- [`pluto_no_identity_20261128/`](pluto_no_identity_20261128/)
- [`untiled_comparison_20261118/`](untiled_comparison_20261118/)
