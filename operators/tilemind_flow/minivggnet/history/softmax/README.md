# Softmax + cross entropy

Δεν προέκυψε loop fusion από το Pluto. Οι φάκελοι των δοκιμών αφαιρέθηκαν.
Το simple.c είναι η χειρογραμμένη έκδοση που επανέφερε ο χρήστης.

- [scalar.c](scalar.c): αυτούσια cross_entropy_loss από το vggnet/kernel/train.c.
- [simple.c](simple.c): χειρογραμμένη RVV e32/m1 της ολόκληρης συνάρτησης,
  με batch loop, maximum, ordered sum, loss και gradient. Χωρίς generator,
  host model, unroll, fixed VLEN, vector divide ή vid.v.
  Όπως στις activations του ~/ara/apps/vggnet: μία συνάρτηση με τον scalar
  σκελετό και asm volatile απευθείας μέσα στα loops. Χωρίς chunk helpers,
  vector helper functions ή macros που κρύβουν την assembly.

Το vector exp είναι πιστή assembly μεταφορά της FP32 __exp_2xf32 του Ara,
με τις ίδιες FMA, σειρά πράξεων και μετατροπές βάσει frm. Παραμένει η
Cephes προσέγγιση των δημιουργών του Ara. Κάθε exp υπολογίζεται μία φορά.
Ο κώδικας κάνει strip-mining με vsetvli. Αποθηκεύει τα exp στο delta_preds
και αθροίζει με vfredosum. Έπειτα διαβάζει τις αποθηκευμένες τιμές για το
loss και το gradient. Δεν υπάρχουν slides ή διαδρομή που κρατά το τελευταίο
chunk σε register ανάμεσα στα loops.
Δεν υπάρχει δεύτερο vector ή scalar exp.
Οι vector διαιρέσεις έγιναν scalar reciprocal + multiplication.
Δεν απαιτείται άλλο backward ή επιπλέον buffer.
Η παρούσα έκδοση κρατά το -logf(probability). Παρατηρήθηκε ότι για logits
[0,-88], label1, το Ara exp δίνει μηδέν και το loss infinity, ενώ η scalar
libm δίνει 88. Το διαγνωστικό υπάρχει στα logs ως LOSS_RANGE_DIAGNOSTIC.
Εκκρεμεί η επιλογή του χρήστη για τη σταθερή έκφραση loss.
Οι έλεγχοι και τα ιστορικά logs βρίσκονται εκτός operators στο
experiments/operators/softmax_manual_20261117.

Έλεγχος: 192 cases ανά run, Spike VLEN512/1024/2048/4096, lp64d και lp64:
**8/8 PASS**, tolerance 2e-6 absolute + 2e-6 relative.
Το ιστορικό αποτέλεσμα για την παρούσα έκδοση είναι στο
experiments/operators/softmax_manual_20261117/history/CHECKS_before_register_path.json.

Επιπλέον, το exp ελέγχθηκε **bit-exact** απέναντι στην αυθεντική intrinsic
συνάρτηση: 18 μήκη, τυχαία/οριακά inputs, 5 rounding modes και ίδια fflags,
σε όλα τα παραπάνω VLEN/ABIs. Το bit-exact εδώ αφορά το Ara exp, όχι τη libm expf.

Για batch 32 και 100 classes, input + delta + labels + loss είναι 25.13 KiB
(25,732 bytes), κάτω από την LLC των 2 MiB. Δεν χρησιμοποιείται cache tiling.
Οι μετρήσεις πραγματικού FPGA βρίσκονται στο
[FPGA_RESULTS.md](../../../experiments/operators/softmax_manual_20261117/FPGA_RESULTS.md).
Μετρούν μία ολόκληρη κλήση cross_entropy_loss, με loss και gradient,
στο ίδιο binary και στις πέντε αρχιτεκτονικές, χωρίς warmup.
