# Δοκιμές scalar μορφών για Pluto maximal fusion

Η αρχική scalar.c από το train.c παραμένει ανέπαφη. Δεν έγινε RVV ή TileMind tiling.
Κάθε input και πραγματική έξοδος Pluto ελέγχθηκε bit-exact απέναντι στην αρχική συνάρτηση, για ξεχωριστά logits/labels/gradient buffers.

60 περιπτώσεις ανά έλεγχο: batch 1/2/3/32 × classes 1/7/16/31/100 × 3 datasets.
Τα 12 extreme cases όπου το αρχικό loss γίνεται infinity διατηρούν ακριβώς την ίδια συμπεριφορά. Δεν διορθώθηκε ο τύπος του loss ούτε άλλαξε η ακολουθία των exp/divisions.

| Μορφή | Input vs αρχικό | Έξοδος Pluto vs αρχικό |
|---|---|---|
| local_scalar | PASS | NUMERICAL_FAIL |
| local_scalar_export | PASS | PASS |
| local_array | PASS | NUMERICAL_FAIL |
| global_scalar | PASS | PASS |
| argument_scratch | PASS | PASS |
| argument_probability_temp | PASS | PASS |
| argument_restrict | PASS | PASS |
| argument_maximum_in_scop | PASS | PASS |

## Μορφή για συζήτηση

[preferred/input.c](preferred/input.c) → [πραγματικό preferred/fused.c](preferred/fused.c).
[Αριθμητικοί έλεγχοι](preferred/CHECKS.json): 60/60 bit-exact για input και output.

Τα preferred/input.c και preferred/fused.c έχουν μορφοποιηθεί με clang-format.
Τα ακατέργαστα αρχεία και τα αρχικά hashes διατηρούνται στο preferred/raw/.
Το preferred/FORMAT.json επιβεβαιώνει ίδιο C AST πριν/μετά, σταθερή
μορφοποίηση σε δεύτερο πέρασμα και επανάληψη των 60 αριθμητικών ελέγχων.

Η δημόσια cross_entropy_loss κρατά την αρχική υπογραφή και το batch loop. Καλεί μικρό sample helper, στον οποίο περνά δείκτες για το sample και το label ως scalar παράμετρο. Έτσι δεν υπάρχει p*units μέσα στο SCoP.
Τα maximum/esum/sample loss αποθηκεύονται σε τρία τοπικά float[1] στον caller και περνούν ως arguments στο helper. Δεν προστέθηκαν global I/Y/DX arrays. Ο PET δεν μπορεί πλέον να διαγράψει τους αναγκαίους υπολογισμούς ως τοπικά dead temporaries.
Το maximum γράφτηκε με strict > ternary μέσα στο SCoP. Οι expf, διαιρέσεις, logf, batch normalization του loss και gradient παραμένουν όπως στο train.c.

Το --maxfuse δεν συγχωνεύει αυθαίρετα τις reductions: maximum → sum → gradient παραμένουν τρεις διαδοχικοί βρόχοι. Το sum πρέπει να ολοκληρωθεί πριν χρησιμοποιηθεί ο denominator. Το Pluto μεταφέρει το sample loss μετά τον gradient, νόμιμα για τα διακριτά buffers του ελέγχου.

Δεν εγκαταστάθηκε καμία δοκιμή ως νέα ενεργή scalar. Το input/output και τα ακριβή commands/logs μένουν σε κάθε υποφάκελο για κοινή ανασκόπηση.
