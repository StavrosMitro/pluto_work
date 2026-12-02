> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# dInput — τρέχοντες κώδικες

| Στάδιο | Φάκελος | Περιεχόμενο |
|---|---|---|
| Scalar | [scalar/](scalar/README.md) | 18 αρχικά kernels πριν από tiling και τα3 γενικά templates. |
| Tiled scalar | [tiled_scalar/](tiled_scalar/README.md) | 18 τρέχοντα Pluto kernels, μόνο batch tiling για2 MiB. |
| Skewed scalar | [skewed_scalar/](skewed_scalar/README.md) | 6 kernels N32: αυτόματο tiling του stock Pluto για2 MiB, με skewing, χωρίς patch. |
| Vectorized | [vectorized/](vectorized/README.md) | 24 RVV βάσεις, χωρίς output blocking ή reduction-channel unroll. |
| Unrolled | [unrolled/](unrolled/README.md) | 3.456 παραλλαγές, με αναγνώσιμα scalar.c και rvv.c ανά kernel. |

Κάλυψη: NCHW/Flat/NHWC, conv1_2/conv2_2, batches16/32/64.
Για τις FPGA μετρήσεις batch=32 δες τα [διαγράμματα και τους πίνακες](../../../../results/conv/fpga/dinput_n32_single/plots/README.md).
Η στοχευμένη δοκιμή μερικού unroll των r,s στο NHWC βρίσκεται στο
[nhwc_tap_unroll/](nhwc_tap_unroll/README.md).
Η μεταφορά των καλύτερων unroll factors του forward βρίσκεται στο
[forward_unroll_transfer/](forward_unroll_transfer/README.md).
Στις spatial vectorized βάσεις εκτίθενται τα3×3 taps για slides, ενώ οι
output factors και το Uk παραμένουν1. Τα NCHW/NHWC κρατούν ένα vsetvli ανά
συνάρτηση· το Flat διατηρεί dynamic strip mining.

Οι παλιές συλλογές, τα ιστορικά αντίγραφα κώδικα και τα build artifacts αφαιρέθηκαν.
Οι εντολές των kernels, τα batch tiles και τα unrolls διατηρήθηκαν ακριβώς.

Απαραίτητα συνοδευτικά:

- [catalogue/](catalogue/README.md): factors, manifests και κανόνες παραγωγής.
- [validation/](../../../../results/conv/dinput/validation/README.md): independent checker και τα τρέχοντα αποτελέσματα ορθότητας.
- [toolchain/](../../../../toolchains/dinput/README.md): ο τρέχων ιδιωτικός Pluto και το patch του.
- [notes/](notes): σημειώσεις μεθοδολογίας και παρουσίασης.

Τα ενεργά scripts βρίσκονται εδώ: produce_batch_only.py, select_pool.py,
rvv_schedule.py, custom_rvv.py, pool_emit.py και produce_pool.py.
Το validate_batch_only.py κάνει δειγματοληπτικούς τοπικούς ελέγχους.
Για tiled scalar παραγωγή χρησιμοποιείται το ../batch_tiling.py.

[CLEANUP.json](CLEANUP.json): αποτυπώματα των διατηρημένων πηγών και καταγραφή αφαίρεσης.
Δεν έγινε πρόσβαση στο FPGA.
