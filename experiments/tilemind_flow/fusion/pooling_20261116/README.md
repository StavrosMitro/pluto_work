> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# Maxfusion με max pooling: NCHW, FLAT και NHWC

2026-11-16. MiniVGGNet **conv2_2**, FP32, batch32, C=K=64,H=W=16. Pooling **2×2/stride2**, output 8×8. Σειρά **forward → ReLU → training spatial BN → max pool**. Stock Pluto, χωρίς patches, TileMind, tiling, RVV generation ή FPGA runs.

## Τελικοί κώδικες

| Layout | Scope του νέου fusion | Επιτυχές τελικό C | Αποτέλεσμα |
|---|---|---|---|
| NCHW | Ολόκληρο conv+ReLU+BN+pool | [canonical/out.c](../../../conv/minivggnet/conv2_2/fwd_relu_bn_pool/NCHW/pluto_fusion_20261116/canonical/out.c) | Κοινό εξωτερικό k· pooling και normalization μοιράζονται υποπεριοχή spatial loops· 0 vector pragmas |
| FLAT | Ολόκληρο conv+ReLU+BN+pool | [canonical/out.c](../../../conv/minivggnet/conv2_2/fwd_relu_bn_pool/FLAT/pluto_fusion_20261116/canonical/out.c) | Κοινό k· pooling μέσα στο normalization με guards για odd y,x· 2 pragmas μόνο σε bias/ReLU |
| NHWC | Μόνο BN+pool, μετά από ανεξάρτητο conv+ReLU | [canonical/out.c](../../../conv/minivggnet/conv2_2/fwd_relu_bn_pool/NHWC/pluto_fusion_20261116/canonical/out.c) | Το conv+ReLU body διατηρείται· το BN+pool γίνεται channel-outer fused pipeline· 0 vector pragmas |

**3/3 τελικά outputs native PASS**, από τρία datasets το καθένα, μαζί με πλήρη argmax και bounds validation. Δεν πρόκειται για έτοιμα RVV measurement kernels.

Κοινό entry: `void forward_relu_bn_pool(void)`. Διατηρούνται O/R/Xnorm/Y, και προστίθενται float `P` και int `PoolIdx`. Το `PoolIdx` αποθηκεύει 0..3 = row0/col0, row0/col1, row1/col0, row1/col1. Τα P/PoolIdx είναι `[32][64][8][8]` για NCHW/FLAT και `[32][8][8][64]` για NHWC.

## Τι δοκιμάστηκε και γιατί άλλαξε η είσοδος

1. **Πραγματικά προηγούμενα generated outputs.** Στο NCHW/FLAT τυλίχθηκε σε νέο SCoP το ήδη fused conv+ReLU+BN output και προστέθηκε pooling. Στο NHWC διατηρήθηκε το προηγούμενο ανεξάρτητο conv+ReLU και προστέθηκε pooling μόνο στο αρχικό BN SCoP. Pooling με οκτώ διαδοχικές αναθέσεις maximum/argmax. **Και τα τρία Pluto passes έφτασαν CPU180s χωρίς C.** Οι είσοδοι πέρασαν native validation.
2. **Συμπαγές pooling στα NCHW/FLAT generated bodies.** Δύο τελικές pure αναθέσεις ανά παράθυρο, αντί οκτώ ενημερώσεων. Αριθμητικά ελεγμένες είσοδοι, αλλά και οι δύο μετατροπές έφτασαν CPU180s χωρίς C.
3. **Ίδιο αρχικό NHWC BN+pool input με το εγκατεστημένο Pluto/GLPK και explicit `--glpk --maxfuse`.** Έφτασε CPU60s χωρίς C. Δεν ήταν typed/hybrid δοκιμή.
4. **Canonical scalar input και συμπαγές pooling.** Για NCHW/FLAT γράφτηκε ο ίδιος πλήρης υπολογισμός χωρίς τα skewed reduction coordinates και το boundary peeling των προηγούμενων outputs. Το BN τμήμα επαναχρησιμοποιήθηκε από την αντίστοιχη προηγούμενη scalar είσοδο. Για NHWC παρέμεινε το ίδιο BN input, με το συμπαγές pooling. Τα τρία canonical inputs πέρασαν πλήρεις native ελέγχους. **Αυτή η διαδρομή παρήγαγε και τα τρία επιτυχή outputs.**

Η τελευταία διαδρομή είναι **νέο ενιαίο fusion από ισοδύναμο scalar input**, όχι επιτυχής επανεισαγωγή του προηγούμενου μεγάλου generated C. Δεν πρέπει να παρουσιαστεί ως απόδειξη ότι το τελευταίο γίνεται δεκτό αποδοτικά από τον scheduler.

Τα επιτυχή SCoPs έχουν 16 statements για NCHW/FLAT και 13 για το NHWC BN+pool. Ο χρόνος Pluto ήταν περίπου **43,37s NCHW, 56,83s FLAT, 5,44s NHWC**. Το FLAT είχε προηγουμένως φτάσει CPU60s στην ίδια canonical είσοδο· στην επανάληψη με όριο CPU180s ολοκληρώθηκε σε 56,83s. Επομένως δεν τεκμηριώνεται ότι απαιτεί υποχρεωτικά περισσότερο από 60s· καταγράφονται οι δύο πραγματικές εκτελέσεις, χωρίς υπόθεση για την αιτία της διαφοράς.

Όλες οι προσπάθειες είχαν AS1GiB και core size0. Οι διακοπές είναι όρια πόρων της **host μετατροπής**, όχι FPGA timeouts, assertions ή αριθμητικά FAIL. Δεν συνιστούν απόδειξη αδυναμίας fusion.

## Ακριβή flags και αρχεία

```text
~/pluto/polycc input.c --pet --lastwriter --maxfuse --notile --prevector
--noparallel --nounrolljam --debug -o out.c
```

Το intratile optimization παραμένει στην προεπιλογή του tool· δεν έγινε πρόσθετο vector-order/envelope πέρασμα. Οι ακριβείς εντολές βρίσκονται στο `command.json` κάθε προσπάθειας.

- `run.py`, `cases.json`: πρώτες τρεις δοκιμές, στα layout directories `pluto_fusion_20261116/`. Το NHWC προς μετασχηματισμό τμήμα βρίσκεται στο `bn_pool/`.
- `compact_pool.py`, `cases_compact.json`: δεύτερες δοκιμές, στα `compact_pool/`.
- `glpk_probe.py`, `cases_glpk.json`: NHWC GLPK control, στο `glpk/bn_pool/`.
- `canonical_probe.py`, `cases_canonical.json`: επιτυχή τελικά cases, στα `canonical/`. Η πρώτη FLAT προσπάθεια διατηρείται στο `canonical_cpu60/`. Η επανάληψη χρησιμοποιεί byte-identical input και την ίδια εντολή, με CPU180s.
- Ανά προσπάθεια υπάρχουν input, command, resource/pluto logs και provenance. `FAILURE.json` σημαίνει αποτυχία παραγωγής C, όχι αριθμητικό FAIL. `out.c`/`AUDIT.json` υπάρχουν για τα επιτυχή canonical cases.

## Τι fusion πέτυχε πραγματικά

### NCHW

Το maxfuse κρατά κοινό εξωτερικό k για όλες τις φάσεις. Conv/ReLU/mean sum μοιράζονται spatial loops, ενώ variance ακολουθεί αφού ολοκληρωθεί το mean. Στο normalization ο scheduler χωρίζει το domain και εκτελεί pooling μέσα στην περιοχή των τελευταίων οκτώ γραμμών/στηλών του περάσματος.

Για παράδειγμα, στον κοινό εσωτερικό loop γράφεται `Y[n][k][py+8][px+8]` και παράγεται `P[n][k][py][px]` από τις θέσεις `(2*py+dy,2*px+dx)`. Είναι νόμιμο delayed schedule, επειδή οι απαιτούμενες τιμές έχουν ήδη παραχθεί, αλλά **δεν είναι αυτόματα 2×2 register blocking με τέσσερις freshly normalized τιμές**. Ο MAC δεν έχει innermost width axis ούτε vector pragma.

### FLAT

Η convolution διατηρεί stream288, συμπεριλαμβανομένων των guard στηλών. BN mean/variance διαβάζουν μόνο τις 16×16 έγκυρες θέσεις `R[n][k][18*y+x]`. Xnorm και Y είναι dense· δεν υπάρχει ξεχωριστός D/compaction πίνακας.

Μέσα στο normalization loop, όταν y και x είναι περιττοί, παράγονται maximum/argmax για το παράθυρο που μόλις ολοκληρώθηκε:

```text
normalize/store Y[n][k][y][x]
if y odd && x odd:
    pool[n][k][(y-1)/2][(x-1)/2] από τις τέσσερις θέσεις Y
```

Αυτό είναι πιο άμεσο spatial fusion από το NCHW αποτέλεσμα, αλλά ο scalar C εξακολουθεί να γράφει/διαβάζει Y. Τα guards παρέμειναν στον ελεγμένο τελικό C. Τα δύο pragmas είναι bias και ReLU stream loops, **όχι MAC, BN ή pooling vectorization**.

### NHWC

Το προηγούμενο conv+ReLU body αντιγράφεται αμετάβλητο σε πρώτο compound block. Μόνο το νέο BN+pool output μπαίνει στο δεύτερο block. Το BN+pool έχει κοινό εξωτερικό k και ανάλογο delayed spatial schedule με το NCHW. Δεν διατηρήθηκε εσωτερικό k για contiguous channel vectorization και δεν υπάρχουν pragmas. Δεν ζητήθηκε νέο fusion ανάμεσα στα δύο blocks.

## Pooling semantics και επαλήθευση

Η σειρά του δικτύου επαληθεύτηκε στο `networks/minivggnet/src/main.c`: conv → ReLU → BN → pool. Το pooling είναι 2×2/stride2, και το backward καταναλώνει αποθηκευμένα indices. Ο υπάρχων scalar tie contract που περιγράφεται στο `networks/minivggnet/src/kernel/maxpooling_layer.c` είναι strict `>` με προτεραιότητα **P0 > P2 > P1 > P3**. Η παραγωγή μας διατηρεί αυτή την προτεραιότητα για τις πεπερασμένες FP32 τιμές των ελέγχων. Δεν χρησιμοποιήθηκε όριο 0 για το pooling: μετά το BN μπορεί όλες οι τιμές ενός παραθύρου να είναι αρνητικές.

Ο `check.py` επαναχρησιμοποιεί τους ανεξάρτητους forward/BN references και προσθέτει pooling reference με γενικούς 2×2 loops, διαφορετικό από τις unrolled expressions της εισόδου. Ελέγχει bitwise **όλα** τα O/R/Xnorm/Y, mean/variance/running statistics, τις 131072 pooled τιμές και όλους τους argmax. Τα BN Y ελέγχονται πριν χρησιμοποιηθούν στο pooling oracle. Κάθε dataset απαιτεί πραγματικά tied windows, οπότε δεν ελέγχεται μόνο η τιμή του maximum.

Τρία datasets ανά C: sign-sensitive partial sums/πρόωρη ReLU, μη ομοιόμορφες τιμές και zero input. Τα FLAT tests απαιτούν επιπλέον guard-sensitive mean ώστε να ανιχνεύεται τυχόν συμμετοχή overcomputed στηλών στο BN.

Native GCC στον coroni με έως τρία jobs και:

```text
-O2 -fno-fast-math -ffp-contract=off -fno-tree-vectorize -fno-unroll-loops
-fsanitize=bounds -fno-sanitize-recover=bounds -Wno-unknown-pragmas
```

[Συγκεντρωτικά native checks και hashes](../../../results/fusion/pooling_20261116/CHECKS.json). Υπάρχουν 8 ελεγμένες είσοδοι/controls και **3 τελικά outputs**· αυτά δεν είναι 11 διαφορετικοί FPGA kernels. Native binaries μένουν στον coroni, τοπικά ανακτήθηκαν μόνο JSON/logs.

## Όρια του συμπεράσματος

Πετύχαμε αυτόματο scalar fusion και σωστή αριθμητική στα συγκεκριμένα datasets, όχι τέλειο schedule, επαρκές register allocation ή γενική απόδειξη για NaN/Inf/signed-zero semantics. Διατηρούνται τα intermediate stores και όλες οι BN φάσεις· δεν αφαιρέθηκε το Y ούτε εφαρμόστηκε algebraic folding του BN.

Η ανάγκη canonical input δείχνει πρακτική ευαισθησία στην αναπαράσταση, χωρίς να προσδιορίζει το ακριβές υποσύστημα που κόστισε χρόνο. Δεν αποδεικνύεται ότι τα generated inputs δεν θα ολοκληρώνονταν με μεγαλύτερο όριο. Δεν έγιναν LLC footprint modeling, cache tiling, RVV instructions ή μετρήσεις απόδοσης. Το επόμενο vectorization βήμα παραμένει ξεχωριστή εργασία.
