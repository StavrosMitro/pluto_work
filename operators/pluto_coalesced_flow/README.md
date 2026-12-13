# MiniVGGNet operators Pluto coalesced flow

Το flow περιλαμβάνει αυτόνομα ReLU, BatchNorm και MaxPool σε forward και backward. Τα χωρικά kernels καλύπτουν NCHW και NHWC. Για τα activations μετά το FC υπάρχουν NC εκδοχές ReLU και BatchNorm.

| Operator | Διάταξη | Επιλεγμένη συνένωση |
| --- | --- | --- |
| ReLU | NCHW, NHWC, NC | Συνέχεια σε έναν δείκτη της φυσικής διάταξης |
| BatchNorm | NHWC | `p = S*n + s`, με χωριστό vector axis το `c` |
| BatchNorm | NCHW, NC | Αρχικό schedule |
| MaxPool 1 | NCHW | `p = C*n + c`, με vector axis το `out_x` |
| MaxPool 1 και 2 | NHWC | `p = W*out_y + out_x`, με vector axis το `c` |
| MaxPool 1 με μετατροπή layout | NCHW → NHWC στο forward, NHWC → NCHW στο backward | Η ίδια συνένωση των χωρικών δεικτών της εξόδου |
| MaxPool 2 | NCHW | Αρχικό schedule με δύο tiles, 1,50 MiB ανά tile |

Η ReLU είναι elementwise. Το σύνολο των προσπελάσεων είναι συνεχόμενο και ο RVV κώδικας είναι ίδιος για NCHW και NHWC ίδιου μεγέθους. Η forward χρησιμοποιεί το `vfmax.vf` του υπάρχοντος fused lowering. Η backward περνά το gradient μόνο όταν η αποθηκευμένη είσοδος είναι θετική.

Στο NHWC BatchNorm το `p` προσπελαίνει άμεσα δείγματα. Ο Pluto δίνει sample tiles 496 στο forward και 680 στο backward. Το lowering κρατά τους accumulators των στατιστικών μέχρι το τέλος της αντίστοιχης φάσης, περνώντας διαδοχικά από τα sample tiles. Στο NCHW, ο Pluto σταμάτησε με assertion στον υπολογισμό των dependences για τη δοκιμή `(n,s)`. Η επιλεγμένη NCHW εκδοχή χρησιμοποιεί το ελεγμένο RVV lowering με χωρικές lanes και οριζόντιο reduction στον επίλογο.

Τα δέκα `simple.c` του BatchNorm έχουν χειροκίνητο lowering δεμένο με το hash του επιλεγμένου schedule. Στο NCHW οι συντελεστές φορτώνονται ανά κανάλι. Στο NHWC και NC το mean μένει σε vector register από τον υπολογισμό του μέχρι την εφαρμογή του affine, και στο backward τα `S1` και `S2` παραμένουν στα registers μετά το store. Τα outputs που ελέγχει το harness εξακολουθούν να γράφονται. Κάθε kernel έχει ένα `vsetvli`.

Οι έλεγχοι των χειροκίνητων baselines τρέχουν από τη ρίζα του workspace με `python3 -B experiments/pluto_coalesced_flow/nonconv/verify.py --batchnorm-baselines all`.

Κάθε MaxPool forward υπολογίζει και τους τέσσερις όρους του παραθύρου πριν γράψει τη μέγιστη τιμή και το argmax. Η σύγκριση είναι αυστηρή και κρατά την πρώτη θέση σε ισοπαλία. Η [μικτή εκδοχή του pool1](minivggnet/pool1/fwd/NCHW_to_NHWC/simple.c) διαβάζει NCHW και γράφει απευθείας NHWC τόσο για τις τιμές όσο και για τα indices. Το lowering προέρχεται από τον αρχικό operator και χρησιμοποιεί stride 2 για τις χωρικές προσπελάσεις NCHW ή stride επιπέδου για τις προσπελάσεις NCHW με lanes στα κανάλια.

[Δοκιμές Pluto](investigation/trials.tsv) · [Επιλεγμένα schedules](investigation/selected.json) · [Εντολές παραγωγής και ελέγχου](../../experiments/pluto_coalesced_flow/nonconv/README.md)

Τα [updates των BN1–BN5](../../experiments/pluto_coalesced_flow/nonconv/UPDATE.md) βρίσκονται στους ίδιους φακέλους με τα forward και backward. Τα BN1/BN2 και BN3/BN4 καλούν το κοινό kernel του ζευγαριού με τους πίνακες του αντίστοιχου layer.
