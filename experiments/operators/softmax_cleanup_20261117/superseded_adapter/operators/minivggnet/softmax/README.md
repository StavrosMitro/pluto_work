# Softmax + cross entropy — scalar βάση

Αυτός είναι ο μόνος ενεργός φάκελος Softmax στο operators/minivggnet.
Batch32 × 100 classes. Είσοδοι: logits I και ακέραια labels 0..99.
Έξοδοι: πιθανότητες Y, μέσο loss, gradient DX ως προς τα logits.
Δεν χρειάζεται επιπλέον Softmax backward.

- [reference.c](reference.c): callable scalar reference, γενικό batch/units.
- [scalar.c](scalar.c): fixed-shape scalar input του flow.
- [reordered.c](reordered.c): scalar μετά το Pluto axis discovery/reordering.
- [tiled.c](tiled.c): scalar μετά το Pluto+TileMind cache tiling — βάση για το χειροκίνητο vectorization.
- phases/: πραγματικά inputs, commands και outputs των Pluto/TileMind passes.
- provenance.json: τρέχουσες διαδρομές και hashes του scalar flow.

Δεν υπάρχει ενεργό RVV/simple.c ή host_model.c. Το RVV θα γραφτεί μαζί με
τον χρήστη πάνω στο tiled.c. Δεν ξεκινά αυτόματα generator ή FPGA run.
Οι υπάρχουσες scalar εκφράσεις και τα blocks διατηρούνται χωρίς περαιτέρω
χειροκίνητο καθάρισμα σε αυτό το βήμα.

Flow: [experiments/operators/softmax_ce_20261117](../../../experiments/operators/softmax_ce_20261117/README.md).
Οι προηγούμενες Softmax συλλογές αφαιρέθηκαν από τους operator φακέλους.
Ιστορικά snapshots/hashes: [softmax_cleanup_20261117](../../../experiments/operators/softmax_cleanup_20261117/README.md).
Τα παλιά FPGA PASS αφορούν τις αποσυρμένες RVV υλοποιήσεις, όχι μελλοντικό χειροκίνητο RVV.
