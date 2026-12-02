> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# FLAT forward → ReLU → spatial training BN, σταδιακά

2026-11-15, FP32, batch 32, conv1_2 και conv2_2. Stock Pluto χωρίς patch. Δεν έγινε FPGA/Spike run, RVV generation ή unrolling.

**Η άμεση προσθήκη BN στο ελεγμένο forward+ReLU είναι αριθμητικά σωστή, αλλά το νέο maxfusion δεν διατηρεί τον ζητούμενο εσωτερικό vector άξονα της convolution. Η ReLU παραμένει σε ανεξάρτητο vector loop.**

## Άμεση διαδοχή: forward+ReLU, μετά BN

Αφετηρία είναι τα ήδη ελεγμένα `fwd_relu/FLAT/pluto_fusion_20261115/vectorization/out.c`, με 3 stock pragmas για bias/MAC/ReLU. Δεν ξαναγράφτηκε ο forward κώδικας από template. Τα πραγματικά προηγούμενα statements διατηρήθηκαν, με alpha-renaming των προσωρινών μεταβλητών και αφαίρεση παλιών pragmas ώστε να υπολογιστούν ξανά.

Προστέθηκε spatial BN που διαβάζει `R[n][k][y*(H+2)+x]`, με `x<H`, `y<H`. Τα guards δεν μπαίνουν σε mean/variance. Το normalization γράφει κατευθείαν dense `Xnorm[n][k][y][x]` και `Y[n][k][y][x]`: δεν χρειάζεται ενδιάμεσος dense D πίνακας σε αυτή την εκδοχή.

| Layer | Stream / έγκυρα pixels ανά εικόνα και κανάλι | Πλήθος για τα στατιστικά | Fusion-only output | Μετά το vector-order pass |
|---|---|---|---|---|
| conv1_2 | 1088 / 1024 | 32×1024 = 32768 | [out.c](../../../conv/minivggnet/conv1_2/fwd_relu_bn/FLAT/pluto_staged_20261115/03_bn_direct/out.c) | [out.c](../../../conv/minivggnet/conv1_2/fwd_relu_bn/FLAT/pluto_staged_20261115/03_bn_direct/vectorization/out.c) |
| conv2_2 | 288 / 256 | 32×256 = 8192 | [out.c](../../../conv/minivggnet/conv2_2/fwd_relu_bn/FLAT/pluto_staged_20261115/03_bn_direct/out.c) | [out.c](../../../conv/minivggnet/conv2_2/fwd_relu_bn/FLAT/pluto_staged_20261115/03_bn_direct/vectorization/out.c) |

Το fusion έγινε με `--pet --lastwriter --maxfuse --notile --prevector --noparallel --nounrolljam --debug`. Ακολούθησε το ήδη χρησιμοποιούμενο stock πέρασμα `--tile --identity --intratileopt --prevector --nodiamond-tile`, με single-domain envelope 1048576 στο tile.sizes. Δεν επιλέχθηκαν cache tiles από LLC/TileMind.

**Και τα δύο layers έδωσαν την ίδια βασική δομή:**

1. Κοινό εξωτερικό channel loop k.
2. Για κάθε n: vector bias pass, convolution, vector ReLU pass, χωριστό mean-sum pass πάνω στα έγκυρα pixels.
3. Mean scaling και EMA mean.
4. Variance pass και scaling.
5. Normalization με vector width loop και dense stores, και EMA variance.

Κάθε τελικό output έχει **4 pragmas**: bias, ReLU, normalization για n=0 και normalization για n>0. Το τελευταίο split είναι peeling/scheduling, όχι unrolling. Mean και variance δεν έχουν vector pragma.

Η convolution έχει stream loop ανάμεσα σε reduction loops, με μία reduction εσωτερικότερα. Δεν προέκυψε ο ζητούμενος innermost stream vector loop ή MAC pragma. Το επιπλέον vector-order pass **δεν το αποκατέστησε** σε αυτές τις δύο δοκιμές.

Η ReLU εδώ **δεν συγχωνεύτηκε στο ίδιο loop με το BN sum**, επομένως παραμένει ανεξάρτητη και παίρνει pragma. Αυτό διαφέρει από το προηγούμενο NCHW αποτέλεσμα. Δεν επιβεβαιώνεται ο ισχυρισμός ότι FLAT και NCHW θα δώσουν αναγκαστικά το ίδιο fusion.

Τα pragmas είναι output του Pluto, όχι χειροκίνητες προσθήκες ή απόδειξη έκδοσης πραγματικών RVV εντολών. Δεν παρουσιάζονται αυτοί οι κώδικες ως έτοιμοι RVV kernels ή ως βέλτιστο scheduling.

## Αριθμητικός έλεγχος της άμεσης εκδοχής

**6/6 native programs PASS στον coroni:** input, fusion-only output και vector-pass output κάθε layer, με 3 datasets ανά πρόγραμμα. [Πλήρη αποτελέσματα](../../../results/fusion/flat_staged_bn_direct_20261115/CHECKS.json).

Ελέγχθηκαν bitwise όλα τα raw O και ReLU R, συμπεριλαμβανομένων των guards, καθώς και όλα τα έγκυρα Xnorm/Y, mean, variance και EMA running statistics. Η αναφορά forward είναι ανεξάρτητη· το BN oracle αθροίζει FP32 με σειρά n,y,x πάνω στα ήδη ελεγμένα έγκυρα στοιχεία του R.

Τα datasets περιλαμβάνουν αρνητικά partial sums, θετικά/αρνητικά/μηδενικά outputs και zero/nonzero variances. Στα datasets 0/1 ελέγχεται επιπλέον ότι ο λανθασμένος μέσος όρος ολόκληρου του stream διαφέρει από τον σωστό σε τουλάχιστον ένα κανάλι: τα tests μπορούν πράγματι να ανιχνεύσουν ένταξη των guards στα στατιστικά.

Native flags: `-O2 -fno-fast-math -ffp-contract=off -fno-tree-vectorize -fno-unroll-loops -fsanitize=bounds -fno-sanitize-recover=bounds`. Δεν αναφέρθηκε παραβίαση ορίων στην άμεση εκδοχή. Όλα τα source hashes των reports επαληθεύτηκαν τοπικά. Δεν πρόκειται για γενική απόδειξη FP ισοδυναμίας για οποιαδήποτε είσοδο/NaN/Inf.

## Η ξεχωριστή δοκιμή με compaction πριν από το BN απέτυχε

Δοκιμάστηκε πρώτα `forward+ReLU → πρόσθεση dense compaction → επανείσοδος πραγματικού output στο Pluto → BN`.

- `01_compaction/input.c` και το πρώτο `01_compaction/out.c`: **PASS και στα δύο layers**, 3 datasets με bounds sanitizer. Το πρώτο maxfusion δεν έβαλε vector pragmas.
- Στο πρώτο output, ο κοινός stream loop είχε συνθήκη `if (t % (H+2) <= H-1)` γύρω από την εγγραφή στο dense D.
- Μετά την επανείσοδο αυτού του C στο stock Pluto, η συνθήκη χάθηκε. Το νέο output γράφει π.χ. `D[n][k][t/34][t%34]` για όλα τα t μέχρι 1085. Για t=32 δίνει column=32 σε πίνακα με δηλωμένο πλάτος 32.
- Ο bounds sanitizer επιβεβαίωσε `index 32 out of bounds for type float[32]` στο conv1_2 και `index 16 out of bounds for type float[16]` στο conv2_2.
- Τα BN inputs που βασίστηκαν σε εκείνο το output κληρονόμησαν το σφάλμα. Τα σχετικά επιπλέον pragmas **δεν είναι έγκυρη επιτυχία του flow**.
- Η προσπάθεια maxfusion του conv2_2 πάνω σε αυτή την προβληματική είσοδο τερματίστηκε περίπου στα 60 CPU s, με ~95 MiB RSS, χωρίς out.c. Δεν αυξήθηκαν τα όρια.

[Αποτελέσματα αυτής της αποτυχημένης διαδρομής](../../../results/fusion/flat_staged_bn_20261115/CHECKS.json): **4/10 PASS, 6/10 αποτυχίες bounds sanitizer**. Δεν είναι έξι αποδεδειγμένες αριθμητικές αστοχίες που ολοκλήρωσαν validation· οι έλεγχοι σταμάτησαν στην παραβίαση ορίων.

Η ίδια απώλεια guard παρατηρήθηκε στο παραγόμενο C και με `--identity --notile --nointratileopt --noprevector`, χωρίς νέα αναζήτηση scheduling: [μικρή ελεγχόμενη επανείσοδος του πραγματικού output](diagnostics/identity_roundtrip/). Δεν έγινε ανεξάρτητο runtime check αυτής της πρόσθετης διαγνωστικής εξόδου· η παραβίαση της αντίστοιχης vector-pass εξόδου επιβεβαιώθηκε με sanitizer.

Αυτό τεκμηριώνει πρόβλημα της συγκεκριμένης επανεισαγωγής/generated-C extraction/code-generation διαδρομής πριν από το BN. **Δεν έχει απομονωθεί αν η ακριβής αιτία είναι στο PET, στην αναπαράσταση ή στο code generation του Pluto.** Δεν είναι απόδειξη ότι το compaction ως αλγόριθμος είναι λανθασμένο ή ότι προϋπάρχοντα FPGA kernels έχουν αυτό το σφάλμα.

Οι φάκελοι `01_compaction/vectorization` και `02_bn` κρατήθηκαν μόνο ως diagnostics. Δεν προορίζονται για εκτέλεση/μέτρηση. Η εκδοχή προς επιθεώρηση είναι η `03_bn_direct`, με το εκκρεμές θέμα του MAC vector loop όπως περιγράφεται παραπάνω.

## Κώδικας του πειράματος

- [run.py](run.py): δημιουργία σταδίων, πραγματικά stock-Pluto commands, provenance/source hashes και audit ανά loop/statement. `--direct` παράγει την άμεση προσθήκη BN χωρίς ενδιάμεσο D.
- [check.py](check.py): native numerical/bounds checks, έως 30 jobs. Η άμεση εκδοχή ελέγχθηκε με 6 jobs.
- [cases_direct.json](cases_direct.json): οι δύο άμεσες δοκιμές.
- [cases.json](cases.json): η αρχική διαδρομή compaction και η αποτυχημένη συνέχεια, για τεκμηρίωση.

Οι φάκελοι κάθε stage περιέχουν input.c, out.c όπου παράχθηκε, command.json, pluto.log, resources.log, AUDIT.json και provenance.json. Δεν τροποποιήθηκαν υπάρχοντα forward/RVV kernels, το stock Pluto ή τα FPGA run plans.

## Εντοπισμός της αιτίας που δεν μετακινείται ο MAC vector axis

Ελέγχθηκε επιπλέον το vectorization/pluto.log και το stock lib/post_transform.c. Και στα δύο direct FLAT layers ο stream loop του MAC S4 αναγνωρίζεται ως parallel υποψήφιος (t13 στο δεύτερο πέρασμα), με score 18. Τα width loops του normalization S12/S13 και S16/S17 παίρνουν score 64.

Η make_parallel_loop_innermost επιλέγει έναν best loop για την εξεταζόμενη outer band μέσω get_best_vectorizable_loop. Το πρώτο normalization loop με score 64 κερδίζει· είναι ήδη innermost. Το if απαιτεί best_loop && !pluto_loop_is_innermost(best_loop,...), οπότε δεν γίνεται μετακίνηση και δεν δοκιμάζεται δεύτερος υποψήφιος για το convolution statement. Βλ. vectorization/pluto.log περίπου γραμμές 209–226 και /home/stavros/pluto/lib/post_transform.c:399–440, με τη βαθμολογία στις γραμμές 232–263.

Άρα δεν πρόκειται μόνο για αδυναμία να αποδειχθεί parallel ο stream axis: ο optimizer τον αναγνωρίζει ως parallel. Η συγκεκριμένη heuristic προτιμά ήδη innermost normalization loop και αφήνει μία εσωτερική reduction κάτω από τον MAC stream loop. Τα scores είναι heuristic, όχι μετρημένοι κύκλοι ή hardware cost.

Σχηματικά, η convolution έγινε c → r → t → s. Η ζητούμενη σειρά c → r → s → t διατηρεί τη σειρά των reduction πράξεων ανά output t και είναι νόμιμη για αυτές τις συγκεκριμένες ανεξάρτητες προσβάσεις. Δεν κατασκευάστηκε ούτε μετρήθηκε νέα χειροκίνητη εκδοχή εδώ. Το BN mean/variance εξακολουθεί να χρειάζεται reductions, αλλά δεν επιβάλλει τη συγκεκριμένη κακή σειρά του MAC.
