# operators

[Workspace](../README.md)

Ένας φάκελος ανά ροή (αναδιοργάνωση 2026-12-02). Η νέα ροή μόνο με Pluto (`--coeff-bound`) θα μπει δίπλα.

- [`handwritten/`](handwritten/): Χειρόγραφοι kernels χωρίς Pluto (softmax + cross entropy).
- [`tilemind_flow/`](tilemind_flow/): Pluto + TileMind: tiles από TileMind, register blocking/RVV από τα δικά μας scripts (conv1_1/conv2_1, dW direct_gather/packed, fc, operators, fused).
- [`pluto_coalesced_flow/`](pluto_coalesced_flow/README.md) με ReLU, BatchNorm και MaxPool, μαζί με τη μετατροπή layout στο πρώτο pooling.

Κάθε κελί `<layer>/<pass>/<layout>/`: `README.md`, `measurements.csv`, `rvv/` (μόνο μετρημένοι kernels), `scalar/`, `pluto/`, `harness/`, `history/`.

[Πίνακας: σε ποια ροή είναι κάθε layer/pass/layout](LAYERS.md)
