# Σύγκριση maxfuse, smartfuse και nofuse στο direct FLAT+BN

2026-11-15. MiniVGGNet conv1_2/conv2_2, FLAT FP32, batch 32, forward → ReLU → training spatial BN. Stock Pluto, χωρίς patches ή FPGA runs.

**Το smartfuse και το nofuse έδωσαν τον ζητούμενο innermost stream axis και MAC pragma και στα δύο layers. Το maxfuse baseline δεν τον είχε. Το κέρδος στη σειρά των loops συνοδεύεται από χωριστά περάσματα convolution/ReLU/BN. Δεν έχει μετρηθεί ποια πολιτική είναι ταχύτερη.**

## Τι αλλάζει στις πολιτικές

| Πολιτική | Συμπεριφορά στον συγκεκριμένο stock κώδικα |
|---|---|
| maxfuse | Αναβάλλει τον διαχωρισμό και χρησιμοποιεί conservative cuts όταν χρειάζεται. Επιδιώκει περισσότερο fusion, χωρίς εγγύηση βέλτιστου κόστους ή innermost vector axis. |
| smartfuse | Default heuristic. Μπορεί να κάνει αρχικό cut ανάμεσα σε SCCs διαφορετικής dimensionality πριν αρχίσει η αναζήτηση hyperplanes. Στη συνέχεια μπορεί να χωρίσει πιο επιθετικά από το maxfuse. |
| nofuse | Χωρίζει διαφορετικές SCCs του dependence graph. Δεν σημαίνει ότι μπορεί να διασπάσει αυθαίρετα μια ομάδα με κυκλικές εξαρτήσεις, ούτε ότι ένα statement δεν μπορεί να αναδιαταχθεί/vectorize. |

Επαληθεύτηκαν στον τοπικό upstream κώδικα: `/home/stavros/pluto/lib/pluto.c:1579` (αρχικό smart cut), `:1702` (nofuse), `:1754` (επιλογή fallback cut), `:592` (cut_smart), `:628` (cut_conservative).

Τα `--maxfuse`, `--smartfuse`, `--nofuse` θέτουν την ίδια option. Η αναγραφή π.χ. `--maxfuse --smartfuse` επιλέγει την τελευταία, όχι σύνθεση των δύο. Διαφορετικές πολιτικές ανά πέρασμα είναι εφικτές, αλλά το νεότερο scheduling δεν εγγυάται διατήρηση του προηγούμενου fusion.

Υπάρχουν επίσης `--typedfuse` και `--hybridfuse`: το help τα περιγράφει ως fusion με προστασία parallelism και typed outer/max inner fusion αντίστοιχα. Απαιτούν DFP και GLPK/Gurobi υποστήριξη. Το τρέχον `config.h` έχει και GLPK και GUROBI undefined, επομένως δεν δοκιμάστηκαν ως υποστηριζόμενες εναλλακτικές αυτού του build. Δεν έγινε rebuild ή patch.

## Ελεγχόμενη σύγκριση

Για κάθε layer αντιγράφηκε **byte-identical** το ελεγμένο `03_bn_direct/input.c`. Αλλάξαμε μόνο `--maxfuse` σε `--smartfuse` ή `--nofuse`, κρατώντας PET, lastwriter, notile, prevector, noparallel και nounrolljam. Το maxfuse baseline και τα επιτυχή numerical reports υπήρχαν ήδη και δεν ξαναεκτελέστηκαν.

Ακολούθησε για κάθε νέα έξοδο το ίδιο identity/full-envelope vector-order πέρασμα. Δεν επιλέχθηκαν πραγματικά cache tiles. Τα νέα MAC pragmas υπήρχαν ήδη στο πρώτο smartfuse/nofuse output· δεν χρειάστηκε το πρόσθετο πέρασμα για να εμφανιστούν.

Και στα δύο layers:

| Πολιτική | Top-level for nests στο fusion output | Συνολικά vector pragmas | MAC vector loop | ReLU vector loop | BN mean/variance reductions |
|---|---:|---:|---|---|---|
| maxfuse baseline | 1 | 4 | Όχι | Ναι | Χωρίς pragma |
| smartfuse | 11 | 9 | Ναι, stream t innermost | Ναι | Χωρίς pragma |
| nofuse | 14 | 12 | Ναι, stream t innermost | Ναι | Χωρίς pragma |

Τα top-level nests είναι μέτρηση της δομής C, όχι αριθμός πραγματικών DRAM passes ή χρόνος εκτέλεσης. Το πλήθος pragmas δεν είναι βαθμολογία απόδοσης.

Με smartfuse η convolution έχει σειρά σχηματικά `n → k → c → r → s → t`, με affine r/s coordinates που διατηρούνται από την προηγούμενη είσοδο. Το t είναι contiguous stream axis για το O/I και τα βάρη είναι invariant ως προς αυτόν. Bias, convolution, ReLU και mean sum έχουν χωριστά top-level nests, αντί για κοινό εξωτερικό channel pipeline όπως στο maxfuse baseline.

Το smartfuse διατηρεί κάποια χρήσιμα ζεύγη: sum/sqsum initialization, mean scaling με EMA mean, Xnorm με Y normalization. Το nofuse τα χωρίζει επίσης, γι' αυτό έχει περισσότερα nests/pragmas. Δεν αφαιρέθηκαν ενδιάμεσοι πίνακες και δεν υλοποιήθηκε register-resident RVV epilogue.

## Sources προς επιθεώρηση

| Layer | Smartfuse | Nofuse |
|---|---|---|
| conv1_2 | [out.c](conv1_2/smartfuse/out.c), [μετά το vector pass](conv1_2/smartfuse/vectorization/out.c) | [out.c](conv1_2/nofuse/out.c), [μετά το vector pass](conv1_2/nofuse/vectorization/out.c) |
| conv2_2 | [out.c](conv2_2/smartfuse/out.c), [μετά το vector pass](conv2_2/smartfuse/vectorization/out.c) | [out.c](conv2_2/nofuse/out.c), [μετά το vector pass](conv2_2/nofuse/vectorization/out.c) |

Δίπλα τους υπάρχουν input.c, command.json, pluto.log, resources.log, AUDIT.json και provenance.json. Ο [run.py](run.py) χρησιμοποιεί τον ήδη υπάρχοντα helper/loop auditor, χωρίς αλλαγή του default maxfuse της προηγούμενης διαδρομής. Τα input hashes καταγράφονται στο [cases.json](cases.json).

## Verification

**8/8 νέα native programs PASS στον coroni:** fusion-only και vector-pass output των τεσσάρων layer/policy cases, με **3 datasets ανά πρόγραμμα** και bounds sanitizer. Δεν επαναλήφθηκε ο έλεγχος των byte-identical inputs.

Ελέγχθηκαν όλα τα raw O και ReLU R, όλα τα έγκυρα Xnorm/Y και mean/variance/EMA, με τον ίδιο ανεξάρτητο forward oracle και FP32 BN oracle της προηγούμενης direct FLAT δοκιμής. Ελέγχεται επίσης ότι τα datasets 0/1 διακρίνουν το σωστό valid-pixel mean από τον λανθασμένο μέσο όρο του stream μαζί με guards.

Flags: `-O2 -fno-fast-math -ffp-contract=off -fno-tree-vectorize -fno-unroll-loops -fsanitize=bounds -fno-sanitize-recover=bounds`. [Πλήρη native reports](../../../results/fusion/fusion_policy_20261115/CHECKS.json). Επαληθεύτηκαν τοπικά και τα οκτώ source hashes.

Ο κοινός checker απέκτησε επιλογές `--cases` και `--sources`, ώστε να επαναχρησιμοποιηθεί με τις νέες περιπτώσεις αντί να γραφτεί δεύτερη reference:

```sh
python3 experiments/fusion/fusion_policy_20261115/run.py
# Στον coroni, μετά τη μεταφορά των sources:
python experiments/fusion/flat_staged_bn_20261115/check.py --cases experiments/fusion/fusion_policy_20261115/cases.json --sources out.c vectorization/out.c --out-dir artifacts/fusion/fusion_policy_20261115 --jobs 8
```

## Τι κρατάμε και τι εκκρεμεί

Το smartfuse είναι χρήσιμη εναλλακτική για το συγκεκριμένο FLAT+BN: επιτυγχάνει τον επιθυμητό vector axis με stock επιλογή. **Δεν επιλέχθηκε ως καθολικός νικητής ή νέο default του flow.** Το κόστος των επιπλέον χωριστών περασμάτων και η απώλεια locality πρέπει να συγκριθούν με το κέρδος της vectorization σε πραγματική RVV υλοποίηση.

Δεν δοκιμάστηκαν εδώ NCHW/NHWC/FC1 με τις νέες πολιτικές, δεν δημιουργήθηκαν RVV unrolls και δεν έγινε Spike/FPGA μέτρηση. Mean/variance παραμένουν reductions που χρειάζονται μελλοντικό RVV lowering. Πολλά χωριστά nests σημαίνουν επίσης ότι δεν θεωρούμε αυτόματα έτοιμο το ενιαίο TileMind footprint/adapter για αυτή τη μορφή.

Η επιλογή μπορεί τελικά να είναι επιλεκτικό fusion ανά ομάδα φάσεων. Η απλή αλλαγή της global πολιτικής δεν εγγυάται ταυτόχρονα διατήρηση του βαθύτερου forward+ReLU fusion και vectorization όλων των φάσεων. Το προτιμότερο tradeoff παραμένει προς υλοποίηση/μέτρηση.

[Ενιαία αναφορά forward fusion](../../../docs/FORWARD_FUSION.md).
