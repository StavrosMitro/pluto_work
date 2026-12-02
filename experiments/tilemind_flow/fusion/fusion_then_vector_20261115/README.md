> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# NHWC conv1_2: πρώτα maxfusion, μετά vector order

2026-11-15. Δοκιμή FP32, batch 32, C=K=32, H=W=32, forward → ReLU → training spatial BN. Συγκρίνονται ο απλός κώδικας και ο ήδη tiled κώδικας του προηγούμενου πειράματος. Δεν έγιναν patches στα εργαλεία, RVV generation ή runs στο FPGA.

## Είσοδοι και προετοιμασία

- Απλός: [προηγούμενο forward+ReLU και προσθήκη BN](../../../conv/minivggnet/conv1_2/fwd_relu_bn/NHWC/pluto_fusion_20261115/from_vector_relu/input.c).
- Tiled: [προηγούμενο tiled forward+ReLU και προσθήκη BN](../tiling_before_bn_20261115/post_bn/input.c). Τα tiles είχαν επιλεγεί μέσω του υπάρχοντος flow: n=16,y=8,x=32,k=32,r=3. Πραγματική διαίρεση μόνο στα n,y.

Στο πρώτο πέρασμα αφαιρούνται μόνο τα παλιά `ivdep`/`vector always`. Το forward+ReLU του απλού input είχε ήδη περάσει από το προηγούμενο vector-order πείραμα· εδώ απενεργοποιούνται οι πρόσθετες vector optimizations του **νέου fusion περάσματος**. Στο δεύτερο πέρασμα εισάγεται το πραγματικό output του πρώτου σε νέο SCoP, με alpha-renaming των generated iterators. Δεν δίνουμε χειροκίνητο schedule, `.precut` ή `.fst`.

## Εντολές

Κοινά flags:

```text
--pet --lastwriter --noparallel --nounrolljam --debug
```

1. Fusion: `--maxfuse --notile --noprevector --nointratileopt`.
2. Vector pass χωρίς tiling: `--identity --notile --prevector --intratileopt`.
3. Χωριστή σύγκριση από το ίδιο fusion output: `--identity --tile --nodiamond-tile --prevector --intratileopt`, με 1048576 σε κάθε γραμμή του `tile.sizes`.

Το τρίτο ενεργοποιεί το tiled optimizer. Το 1048576 είναι envelope μεγαλύτερο από τα συγκεκριμένα domains, **δεν είναι cache tile που πρότεινε το TileMind**. Δεν παραμένουν envelope tile loops ή αριθμητική με αυτό το μέγεθος στο τελικό C. Στην tiled είσοδο παραμένουν τα προϋπάρχοντα πραγματικά N/Y tiles.

Το `--nointratileopt` δεν απαγορεύει αλλαγές σειράς/skewing από τον ίδιο τον fusion scheduler. Το `--identity` παραλείπει τη νέα κύρια αναζήτηση schedule, αλλά δεν εγγυάται διατήρηση του fusion κατά το postoptimization/code generation.

Ακριβείς εντολές, hashes εισόδου και logs: `command.json`, `provenance.json`, `pluto.log` σε κάθε directory. Αναπαραγωγή: `python3 -B experiments/fusion/fusion_then_vector_20261115/run.py fusion`, κατόπιν `vector_notile` και `vector_envelope`. `audit` επαναλαμβάνει μόνο τον έλεγχο προσβάσεων των envelope outputs. Όλα τα Pluto subprocesses έχουν όρια CPU60s/AS1GiB/core0.

## Αποτελέσματα

| Είσοδος | Πέρασμα | Pragmas | MAC με contiguous k pragma | Δομή fusion |
|---|---|---:|---|---|
| Απλή | maxfuse χωρίς vector optimizations | 0 | Όχι | Κοινό εξωτερικό k· ReLU και mean sum στο ίδιο pixel loop |
| Tiled | maxfuse χωρίς vector optimizations | 0 | Όχι | Κοινό εξωτερικό k· ReLU και mean sum σε χωριστά περάσματα |
| Απλή | identity/intratileopt, notile | 3 | Όχι | Παραμένει κοινό εξωτερικό k |
| Tiled | identity/intratileopt, notile | 4 | Όχι | Παραμένει κοινό εξωτερικό k |
| Απλή | identity/intratileopt, envelope tile | 14 | Ναι | Το κοινό εξωτερικό k διανέμεται στις φάσεις· περισσότερα χωριστά περάσματα |
| Tiled | identity/intratileopt, envelope tile | 14 | Ναι | Αντίστοιχη διανομή k· διατηρούνται τα N=16,Y=8 tiles του convolution |

Χωρίς tiling, τα υπάρχοντα pragmas είναι σε x/batch με σταθερό k, άρα strided για τους αντίστοιχους NHWC πίνακες. Δεν είναι παράνομα μόνο επειδή είναι strided, αλλά δεν δίνουν το επιθυμητό contiguous channel vectorization. Στην απλή είσοδο η ReLU παραμένει μαζί με scalar mean reduction και δεν έχει pragma. Στην tiled η χωριστή ReLU αποκτά pragma στο x, επίσης strided.

Με το envelope, ο MAC γίνεται `n,y,x,r,s',c,k` στην απλή εκδοχή, με `s'=2*r+s`. Στην tiled εκδοχή προηγούνται τα N/Y tile loops. Ο άξονας k είναι ο εσωτερικότερος, με invariant input και unit-stride W/O. Όλα τα 14 pragma loops και στις δύο εκδοχές έχουν μόνο invariant ή unit-stride προσβάσεις, ελεγμένα από AST στο `ACCESS_AUDIT.json`.

Όμως η δομή δεν είναι πια `for k {όλες οι φάσεις}`. Έχουμε χωριστά bias, MAC, ReLU/mean, variance και normalization περάσματα. Στην απλή εκδοχή ReLU και mean μοιράζονται n,y,x, αλλά έχουν δύο διαφορετικά k loops. Αντίστοιχα Xnorm και Y διατηρούν κοινά spatial loops, με χωριστά k loops. Δεν είναι πλήρης απώλεια κάθε fusion, είναι απώλεια του κοινού εξωτερικού channel pipeline που εξετάζαμε.

**Συμπέρασμα του συγκεκριμένου πειράματος:** τα δύο περάσματα δεν αρκούν για να συνδυαστούν αυτόματα το αρχικό maxfusion και contiguous NHWC channel vectorization. Το απλό notile πέρασμα δεν μετακινεί τον MAC άξονα· το envelope πέρασμα τον μετακινεί, αλλά μεταβάλλει τη δομή fusion. Δεν προκύπτει ότι κάθε μελλοντικό schedule ή καθοδήγηση θα αποτύχει, ούτε ότι η αριθμητικά σωστή envelope εκδοχή θα είναι ταχύτερη στο Ara.

Η συμπεριφορά χωρίς tiling συμφωνεί με τον upstream κώδικα `~/pluto/lib/post_transform.c:444–454`: αν η εξεταζόμενη band δεν είναι innermost, η διαδρομή μετακίνησης παράλληλου loop εσωτερικά ενεργοποιείται μόνο όταν `num_tiled_levels > 0`. Στο envelope `pluto.log` καταγράφεται επιλογή του κοινού k ως loop προς μετακίνηση.

## Αρχεία για επιθεώρηση

| | Fusion output | Δεύτερο πέρασμα χωρίς tiling | Δεύτερο πέρασμα με envelope |
|---|---|---|---|
| Απλός | [C](plain/fusion/out.c) | [C](plain/vector_notile/out.c) | [C](plain/vector_envelope/out.c), [access audit](plain/vector_envelope/ACCESS_AUDIT.json) |
| Tiled | [C](tiled/fusion/out.c) | [C](tiled/vector_notile/out.c) | [C](tiled/vector_envelope/out.c), [access audit](tiled/vector_envelope/ACCESS_AUDIT.json) |

## Επαλήθευση και όρια

**6/6 outputs PASS**, από τρία datasets το καθένα, native GCC στον coroni, με `-O2 -fno-fast-math -ffp-contract=off -fno-tree-vectorize -fno-unroll-loops -fsanitize=bounds -fno-sanitize-recover=bounds`. Bitwise έλεγχος όλων των O/R/Xnorm/Y και mean/variance/running statistics. Περιλαμβάνεται dataset που ανιχνεύει πρόωρη ReLU πάνω σε partial sums. Ο checker επαναχρησιμοποιεί τα υπάρχοντα ανεξάρτητα forward και BN references, χωρίς αλλαγή στα references.

[Πλήρης αναφορά και hashes](../../../results/fusion/fusion_then_vector_20261115/CHECKS.json). Το `verify.py` εκτελέστηκε στον coroni με τέσσερα παράλληλα jobs. Μόνο μικρές αναφορές/logs ανακτήθηκαν στο laptop· native binaries μένουν στον server.

Δεν μετρήθηκε απόδοση, δεν ελέγχθηκε RVV lowering, ούτε επανυπολογίστηκε το LLC footprint μετά το BN. Τα native tests ελέγχουν την αριθμητική και bounds του scalar C· αγνοούν τα pragmas ως οδηγίες vectorization. Η καταλληλότητα προσβάσεων ελέγχθηκε χωριστά στο AST. Δεν υπάρχει απόδειξη output-stationary RVV register blocking από αυτά τα scalar outputs.
