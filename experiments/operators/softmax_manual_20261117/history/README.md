# Softmax + cross entropy από το vggnet/kernel/train.c

Το [scalar.c](scalar.c) περιέχει αυτούσια τη `cross_entropy_loss` από
`/home/stavros/vggnet/kernel/train.c:221`, με μόνο το απαραίτητο include math.h.
Το [reference.c](reference.c) είναι το ίδιο αντίγραφο για αναφορά.
Το provenance.json καταγράφει source path, γραμμή και SHA256.

Δεν υπάρχουν global I/Y/DX arrays, fixed batch/units, reciprocal rewrite,
πρόσθετο output πιθανοτήτων ή χειροκίνητη σύνθεση φάσεων.
Διατηρούνται ακριβώς η υπογραφή, τα expf, η διαίρεση, το loss και το gradient
της πραγματικής συνάρτησης. Δεν αλλάξαμε το αρχικό train.c.

Δεν υπάρχει ακόμη reordered.c, tiled.c ή RVV για αυτή τη συνάρτηση.
Το προηγούμενο adapter αποσύρθηκε σε ιστορικό snapshot εκτός operators.

**Νεότερες δοκιμές maxfuse:** στο [fusion_trials/](fusion_trials/README.md)
βρέθηκαν μορφές που δέχεται το Pluto και δίνουν bit-exact αποτέλεσμα σε 60
περιπτώσεις. Η προτεινόμενη μορφή είναι χωριστά στο
[preferred/input.c](fusion_trials/preferred/input.c), με πραγματική έξοδο
[preferred/fused.c](fusion_trials/preferred/fused.c). Δεν αντικατέστησε την
αυτούσια scalar ούτε αποτελεί RVV υλοποίηση.

Το υπάρχον probe δοκιμάστηκε στο flow/input.c, που προσθέτει μόνο SCoP
pragmas γύρω από το αρχικό batch loop. Απέτυχε με:
`Expected a constant integer bound`.
Ο τρέχων frontend απαιτεί σταθερά loop bounds· δεν υποστηρίζει αυτούσια
την παραμετρική αυτή συνάρτηση. Το flow/probe_status.json κρατά την ακριβή
εντολή και έξοδο. Δεν παρουσιάζουμε χειροκίνητα αλλαγμένο C ως έξοδο Pluto.

Επόμενο βήμα: συμφωνούμε και υλοποιούμε την προσαρμογή εισόδου του flow
για την πραγματική συνάρτηση, χωρίς αλλαγή των υπολογισμών. Έπειτα tiling
και χειροκίνητο RVV μαζί με τον χρήστη.
