> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# conv2_2: forward → ReLU → BN → max pooling

FP32, batch32, H=W=16,C=K=64, pooling2×2/stride2. Τρία scalar fusion outputs:

- [NCHW: ενιαίο maxfuse όλου του kernel](NCHW/pluto_fusion_20261116/canonical/out.c).
- [FLAT: ενιαίο maxfuse, BN μόνο σε valid stream pixels](FLAT/pluto_fusion_20261116/canonical/out.c).
- [NHWC: ανεξάρτητο conv+ReLU, maxfuse μόνο BN+pool](NHWC/pluto_fusion_20261116/canonical/out.c).

Κοινό entry: `forward_relu_bn_pool()`. Διατηρούνται όλα τα intermediate tensors και προστίθενται `P`/`PoolIdx`. Και τα τρία outputs πέρασαν native bitwise/bounds validation, τρία datasets, μαζί με pooling argmax/ties. Δεν υπάρχουν pooling vector pragmas ή RVV measurement binaries.

Τα επιτυχή outputs βρίσκονται στα `canonical/`: προέκυψαν από καθαρά scalar inputs και συμπαγές pooling, όχι από την αποτυχημένη επανεισαγωγή των προηγούμενων generated bodies. Οι αρχικές αποτυχημένες προσπάθειες διατηρούνται στα parent directories και δεν πρέπει να συγχέονται με τα τελικά canonical results.

[Πλήρης αναφορά, flags, controls και διαφορές fusion](../../../../experiments/fusion/pooling_20261116/README.md).
## Νεότερη συλλογή: τέσσερις εκδοχές και tiling

Οι H1–H4 για FLAT/NCHW/NHWC βρίσκονται στο
[four_variants_20261116](four_variants_20261116/README.md).
Και οι 12 scalar και οι 12 tiled περιπτώσεις έχουν matching native PASS.
Στα FLAT/NCHW έγινε μόνο η στοχευμένη αλλαγή MAC output-axis order· το NHWC
διατηρεί το stock-Pluto scalar body. Πλήρης τεκμηρίωση:
[experiment report](../../../../experiments/fusion/four_variants_20261116/README.md).

