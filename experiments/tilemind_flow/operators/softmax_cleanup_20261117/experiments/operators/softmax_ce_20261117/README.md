# Stable Softmax + mean cross entropy + logits gradient

Ενεργή αντικατάσταση των παλιών softmax_original_forward/backward.
Δεν εκτελείται ξεχωριστό Softmax backward: το DX είναι ήδη d(mean loss)/d(logits).
Input I[32][100] είναι logits, labels[32] ακέραιες κλάσεις 0..99.
Outputs Y[32][100], DX[32][100], loss[0]. Finite FP32 logits με
αναπαραστάσιμες διαφορές/μέσο loss· units και batch θετικά.

- reference.c: ανεξάρτητη callable scalar υλοποίηση, γενικά units/batch.
- ../../../operators/minivggnet/softmax_ce_20261117/scalar.c: fixed-shape adapter.
- reordered.c → tiled.c → simple.c στην ίδια διαδρομή των operators.
- validation/: native bit-exact checks πριν το RVV, host-model tolerance.
- ../fpga_register_sweep_20261117/BUILT_softmax_ce_v2.json: 4 VLEN profiles,
  lp64d/lp64 machine audits και πραγματικό lp64 FPGA-object Spike PASS.
- ../fpga_register_sweep_20261117/board_softmax_ce_v2/: ενεργά raw FPGA αποτελέσματα.

Ανά sample: maximum → exp μία φορά στο Y → ordered sum → scalar 1/total
και scalar logf → vector multiplication για normalize → vector gradient scaling,
έπειτα scalar DX[label]-=1/32. Η τελευταία πράξη αποφεύγει vector index generation.
Loss: sum(logf(total)+(maximum-logit[label]))/32.
DX: (Y-one_hot(label))/32. Τα logits δεν περνούν πρώτα από άλλη Softmax.
Τα labels παραμένουν ακέραιοι δείκτες, χωρίς one-hot array ή vector index conversion.

Το normal Pluto/TileMind flow ανακάλυψε πρώτα τους άξονες, έπειτα επέλεξε
cache tiles 32×99 για maximum και 32×100 για τις άλλες τέσσερις φάσεις,
με cache budget 2 MiB. Οι πλήρεις διαστάσεις χωρούν· δεν επιβάλλουμε
μικρότερα tiles. Η σύνθεση έχει ένα κοινό sample loop. Scalar reciprocal,
loss accumulation και logf είναι έξω από τα vector-marked loops.

Η RVV χρησιμοποιεί assembly, ordered vfredosum και vfredmax για finite
inputs. Το exp είναι approximate FP32 Cephes. Για probabilities, gradient
και loss ο validator απαιτεί finite output και error <= 2e-6+2e-6*abs(ref).
Ελέγχονται επίσης sum(probabilities)≈1 και sum(gradient)≈0 ανά sample.
Native datasets: uniform, logits γύρω στο 1000, ακραίες διαφορές έως 2000.
Ανεξάρτητο double-precision finite-difference check: 21 συντεταγμένες,
μέγιστο gradient error 1.57e-8. Δεν μεταφέρουμε Spike PASS ως FPGA PASS.

Στην πραγματική FPGA kernel machine assembly και των τεσσάρων profiles
επιβεβαιώθηκε μία scalar fdiv.s site και καμία vector divide/sqrt εντολή.
Τα FPGA bitstreams δεν έχουν vector divide unit. Τα πρώτα board runs
(board_softmax_ce) έδωσαν TIMEOUT ακόμη και χωρίς vector divide.
Το phase diagnostic πέρασε MAX/EXP/SUM/INVERSE/LOG/NORMALIZE και σταμάτησε
στο vector gradient με index generation. Η v2 το αντικατέστησε με vector
scaling και scalar sparse label update. Οι native scalar/reordered/tiled
εκδοχές της v2 ελέγχθηκαν bit-exact έναντι του αρχικού CE reference.
Τα διαγνωστικά δεν είναι performance δεδομένα· διατηρούνται τα πρώτα raw logs.

Η v2 ολοκληρώθηκε **FPGA 5/5 PASS** σε L4_V512, L2_V1024, L4_V2048,
L2_V4096 και L4_V4096. Κάθε FPGA image ελέγχθηκε στο dataset0 με 6401
outputs. Οι τρεις αριθμητικές σειρές δεδομένων ελέγχθηκαν σε native/Spike.
Πηγές: board_softmax_ce_v2/g*/FINAL.json και
results/operators/softmax_ce_20261117/SUMMARY.json (από τη ρίζα του workspace).

Η παλιά συλλογή αφαιρέθηκε από το ενεργό candidates.json και το sweep.cases().
Οι πηγές/inputs που αναφέρονται από ιστορικά hashes διατηρούνται μόνο για
αναπαραγωγή των παλιών logs και για τις κοινές βιβλιοθήκες lowering.
Δεν επαναχρησιμοποιούμε παλιά Softmax timings για τη νέα υλοποίηση.
