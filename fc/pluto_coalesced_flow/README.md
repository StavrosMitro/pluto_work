# MiniVGGNet fully connected Pluto coalesced flow

Τα `fc1` και `fc2` έχουν forward, dWeights και dInput. Το `fc1` κρατά και το υπάρχον `fwd_fused_fc_relu`. Οι activations είναι πίνακες FC `[batch][features]`. Η προέλευση από NCHW ή NHWC αλλάζει την αντιστοίχιση των input features, την οποία πρέπει να μοιράζονται η είσοδος και τα βάρη. Ο ίδιος NC kernel λειτουργεί και στις δύο περιπτώσεις.

| Kernel | Αρχικά περάσματα | Ενεργά περάσματα | Μέγιστο ενεργό MAC tile |
| --- | ---: | ---: | ---: |
| `fc1/fwd/NC` | 4 | 1 | 1,51 MiB |
| `fc1/fwd_fused_fc_relu/NC` | 5 | 1 | 1,51 MiB |
| `fc1/dInput/W_packed` | 1 | 1 | 1,13 MiB |
| `fc1/dInput/NC_transposed` | 1 | 1 | 132 KiB |
| `fc1/dWeights/NC` | 1 | 1 | 132 KiB |
| Όλα τα ενεργά `fc2` | 1 | 1 | έως 277 KiB |

Στα δύο forward του `fc1`, ο εξωτερικός βρόχος περιορίζει κάθε SCoP σε 64 διαδοχικά κανάλια εξόδου. Διατηρούμε το `k` ως vector axis. Το μοντέλο Pluto χωρίζει ακόμη το reduction όταν περνάμε `--cache-size=2097152`. Η επιλεγμένη δοκιμή κρατά `--determine-tile-size` με προϋπολογισμό αναζήτησης 9 MiB. Ελέγχουμε χωριστά το αποτύπωμα των προσπελάσεων του MAC tile. Για τα 64 κανάλια και όλο το reduction των 4.096 όρων είναι 1.581.056 bytes, οπότε χωρά στα 2 MiB. Οι δοκιμές πλήρους συνένωσης των `n,k` καταγράφονται χωριστά.

Κάθε ενεργό MAC έχει πλήρες reduction σε registers και χρησιμοποιεί το RVV lowering του αρχικού flow με τα ελεγμένα tile όρια. Ο μηδενισμός ή το bias pass παραμένει ρητό. Το `W_packed` κάνει vector transpose σε χωριστό `prepare_weights()` και ο MAC χρησιμοποιεί unit-stride loads. Το `W_strided` παραμένει στις δοκιμές ως αρχική αναφορά. Το `NC_transposed` δέχεται και επιστρέφει gradients σε transposed διάταξη όπως στο αρχικό flow.

[Δοκιμές Pluto και αποτυπώματα](investigation/trials.tsv) · [Επιλεγμένα schedules](investigation/selected.json) · [Εντολές παραγωγής και ελέγχου](../../experiments/pluto_coalesced_flow/nonconv/README.md)

Τα [updates των FC1 και FC2](../../experiments/pluto_coalesced_flow/nonconv/UPDATE.md) καλύπτουν βάρη και bias με Momentum SGD.
