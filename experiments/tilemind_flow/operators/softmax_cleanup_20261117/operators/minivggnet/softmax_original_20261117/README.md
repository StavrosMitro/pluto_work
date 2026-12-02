> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../../../../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# Softmax: η αρχική συνάρτηση του χρήστη

**Ιστορική συλλογή, εκτός ενεργού sweep.** Αντικαταστάθηκε από τη
[stable Softmax + CE](../../../experiments/operators/softmax_ce_20261117/README.md).
Οι πηγές διατηρούνται για τα παλιά raw αποτελέσματα και τα hashes τους.

Ανεξάρτητο reference: `experiments/operators/softmax_original_20261117/reference.c`.
Το forward διατηρεί δύο υπολογισμούς exp και δεν αφαιρεί maximum. Το backward διατηρεί ακριβώς τον αλγόριθμο που δόθηκε, μαζί με το μη μηδενικό αρχικό DX. Δεν έχει batch loop: αλλάζει μόνο τα πρώτα 100 στοιχεία.

Οι scalar/reordered/tiled εκδοχές ελέγχθηκαν bit-exact σε τρία datasets έναντι του αρχικού reference. Το RVV forward χρησιμοποιεί την FP32 προσέγγιση Cephes από το Ara, με tolerance 2e-6 absolute + 2e-6 relative, σε finite inputs/sums. Δεν πιστοποιείται ως ακριβές double-exp ή ως ισοδύναμο στα overflow/NaN όρια. Το RVV backward ελέγχθηκε bit-exact, μαζί με τα υπόλοιπα 3100 στοιχεία που πρέπει να μείνουν αμετάβλητα.

Επαλήθευση αυτής της ιστορικής έκδοσης: πραγματικό Spike VLEN512, δύο ABI builds ανά kernel, vector assembly μόνο εντός inline asm, χωρίς whole-register spills. Τα masked branch arithmetic sites του backward ελέγχθηκαν και στην παραγόμενη machine assembly.

Οι νεότερες simple εκδοχές ανά VLEN και τα register-blocked unrolls βρίσκονται στο `operators/minivggnet/register_sweep_20261117`. Τα FPGA αποτελέσματα εκεί καταγράφονται χωριστά από τα Spike checks.

| Kernel | Scalar | Reordered | Tiled | Αρχικό simple RVV |
|---|---|---|---|---|
| forward | [forward/scalar.c](forward/scalar.c) | [reordered](forward/reordered.c) | [tiled](forward/tiled.c) | [simple.c](forward/simple.c) |
| backward | [backward/scalar.c](backward/scalar.c) | [reordered](backward/reordered.c) | [tiled](backward/tiled.c) | [simple.c](backward/simple.c) |
