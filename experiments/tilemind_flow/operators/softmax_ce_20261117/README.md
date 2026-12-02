> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# Αφετηρία: η πραγματική cross_entropy_loss του train.c

Ενεργός κώδικας: [operators/minivggnet/softmax/scalar.c](../../../operators/minivggnet/softmax/scalar.c).
Το flow.py prepare εξάγει μηχανικά και αυτούσια τη συνάρτηση από
/home/stavros/vggnet/kernel/train.c. Δεν συνθέτει διαφορετικό scalar kernel.
Το source/train.c είναι το πλήρες snapshot προέλευσης. Δεν τροποποιείται
το αρχείο στο vggnet.

Το probe προσθέτει μόνο SCoP pragmas σε ξεχωριστό input και καλεί το
υπάρχον tools/tilemind/probe.py. Το παρόν frontend απορρίπτει τα παραμετρικά
loop bounds. Δεν έχει παραχθεί tiled ή RVV για την αυτούσια συνάρτηση.

Τα παλιά reference/validator/gradient-check και phase-adapter scripts,
μαζί με το προηγούμενο operators/minivggnet/softmax, διατηρούνται στο
../softmax_cleanup_20261117/superseded_adapter/ για ιστορικό.
Τα παλιά validation/ και results/operators/softmax_ce_20261117 αναφέρονται
σε εκείνον τον adapter. Δεν είναι validation της αυτούσιας train.c συνάρτησης.
Δεν χρησιμοποιείται automatic RVV generator ή host model.
