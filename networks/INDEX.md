# networks

[Workspace](../README.md)

Ένας φάκελος ανά ροή (αναδιοργάνωση 2026-12-02). Η νέα ροή μόνο με Pluto (`--coeff-bound`) θα μπει δίπλα.

- [`pluto_unroll_flow/`](pluto_unroll_flow/): Παλιός stock Pluto (`--identity`, `tile.sizes` ή unroll-jam) με generated/unrolled RVV: forward conv1_2/conv2_2 (NCHW, FLAT, NCHWc, NHWC), ResNet-18, παλιά fc runs.

Κοινά για όλες τις ροές:
- [`minivggnet_e2e/`](minivggnet_e2e/)
