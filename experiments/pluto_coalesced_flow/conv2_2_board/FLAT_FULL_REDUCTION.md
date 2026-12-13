# Reduction tiles στο fwd/FLAT

Στα `conv2_2` και `conv1_2` συγκρίνουμε την αρχική επιλογή του `pluto_coalesced_flow` με ένα MAC tile που καλύπτει όλο το `(c,r,s)`. Στα `conv2_1` και `conv1_1` κρατάμε μόνο την εκδοχή με πλήρες reduction, καθώς χωρά στα 2 MiB. Όλες οι εκδοχές χρησιμοποιούν batch 32, FP32 και `t` ως RVV άξονα. Το αποτύπωμα είναι τα διαφορετικά bytes του MAC tile στο μοντέλο επιλογής, σε MiB.

| Layer | Μετρήσεις προς σύγκριση, περάσματα / MiB | Νέα εκτέλεση |
| --- | --- | --- |
| `conv2_2` | 18 / 0,83 και 1 / 3,14 | Ένα πέρασμα |
| `conv2_1` | 1 / 1,85 | Ένα πέρασμα |
| `conv1_2` | 9 / 1,48 και 1 / 3,29 | Ένα πέρασμα |
| `conv1_1` | 1 / 1,21 | Χρήση της υπάρχουσας μέτρησης |

Οι νέες εκδοχές διατηρούν το σχήμα των αρχικών output tiles με 16 κανάλια. Στο `conv2_1` η νέα μέτρηση με ένα πέρασμα είναι η επιλογή για τη σύγκριση. Τα παλιότερα αποτελέσματα με 9 περάσματα είναι ιστορικά.

Η δεύτερη εκδοχή συνενώνει τους δείκτες του reduction σε `q = 9*c + 3*r + s`. Ο εξωτερικός βρόχος των blocks του `k` ορίζει ποια κανάλια βλέπει κάθε SCoP. Ο Pluto χρησιμοποιεί `--determine-tile-size` με τα flags της ενεργής επιλογής και δίνει πλάτος 512 στον `t` και tile που καλύπτει όλο το `q`. Η αρχικοποίηση με bias παραμένει χωριστή. Το RVV lowering αναπτύσσει το `q` σε `c,r,s` και κρατά το block της εξόδου σε vector registers μέχρι το τελευταίο MAC. Τα δύο cases χρησιμοποιούν τα ίδια padding, compaction, harness και μετρικές.

Για αναπαραγωγή από τη ρίζα του workspace.

```bash
output=$(mktemp -d)
for layer in conv1_2 conv2_2 conv2_1; do
    python3 -B experiments/pluto_coalesced_flow/conv2_2_board/prepare_flat_full_reduction.py \
        --layer "$layer" --out "$output/src/flat_full_reduction"
done
```

Ο [runner](run_flat_full_reduction.py) χρησιμοποιεί τον υπάρχοντα FPGA worker και τη συνήθη επιλογή maximal register blocks στα `L2_V1024` και `L4_V2048`. Η ένωση των 40 καλύτερων συμβατών variants από κάθε bitstream επαναμετριέται στα `L2_V2048` και `L4_V4096`. Οι νέες μετρήσεις γράφονται χωριστά κάτω από `runs/flat_full_reduction/`. Ο runner περιμένει το lock της ενεργής διαδικασίας και χρησιμοποιεί το ίδιο όριο 10 GB με προσωρινά binaries ανά run.
