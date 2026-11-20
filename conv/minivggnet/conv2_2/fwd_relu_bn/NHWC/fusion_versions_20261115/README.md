# NHWC conv2_2: τρεις scalar εκδοχές fusion

Συγκέντρωση στις 2026-11-16. FP32, batch32, C=K=64,H=W=16, 3×3 stride1, με ήδη padded input. Όλες υλοποιούν **forward → ReLU → training spatial BN**, με ίδια buffers και αριθμητική. Weights layout RSCK: `W[r][s][c][k]`.

| Έκδοση | Αρχείο | Τι συγχωνεύεται |
|---|---|---|
| Ενιαίο maxfuse | [maxfuse_all.c](maxfuse_all.c) | Ολόκληρο forward/ReLU/BN σε ένα maxfusion scheduling πρόβλημα |
| Δύο ανεξάρτητα maxfuse | [maxfuse_separate.c](maxfuse_separate.c) | Πρώτα maxfuse μόνο conv+ReLU, μετά maxfuse μόνο BN· τα δύο πραγματικά outputs συντίθενται στο ίδιο function/αρχείο |
| Ενιαίο typedfuse | [typedfuse_all.c](typedfuse_all.c) | Ολόκληρο forward/ReLU/BN με typedfuse/DFP και explicit GLPK |

Κοινό entry: `void forward_relu_bn(void)`. Κάθε αρχείο είναι αυτοτελής εναλλακτική με τους ίδιους global buffers· δεν συνδέονται και τα τρία μαζί.

## Πώς προέκυψαν

Η ενιαία maxfuse και η typedfuse είναι **byte-identical αντίγραφα των προηγούμενων ελεγμένων Pluto outputs**, όχι νέες εκτελέσεις του ίδιου μετασχηματισμού. Οι αρχικές είσοδοί τους είναι byte-identical μεταξύ τους. Τα αρχικά source paths, hashes, εντολές και validation reports καταγράφονται στο [manifest.json](manifest.json).

Η χωριστή εκδοχή παράχθηκε τώρα από τα δύο τμήματα της ίδιας κοινής εισόδου. Αφαιρέθηκαν οι παλιές vector υποδείξεις πριν από extraction, ώστε να παραχθούν ξανά από το Pluto. Έγιναν δύο ανεξάρτητες κλήσεις του stock Pluto: **3 statements** για conv+ReLU και **11 statements** για BN. Τα πραγματικά παραγόμενα bodies μπήκαν σε δύο διαδοχικά compound blocks στο ίδιο function, για να μην συγκρούονται τα ονόματα των generated iterators. Δεν αλλάχθηκαν οι αριθμητικές εντολές ή η σειρά των loops μέσα στα bodies και δεν ακολούθησε νέο fusion που θα έσπαγε αυτόν τον διαχωρισμό.

Κοινά flags του maxfuse:

```text
--pet --lastwriter --maxfuse --notile --prevector
--noparallel --nounrolljam --debug
```

Η typedfuse χρησιμοποιεί την προηγούμενη εντολή `~/pluto_glpk/polycc`, με `--typedfuse --glpk` αντί του `--maxfuse`. Το `--intratileopt` μένει στην προεπιλογή του tool, όπως στις προηγούμενες συγκρινόμενες εκδοχές. Δεν εφαρμόστηκε πρόσθετο envelope/vector-order πέρασμα.

[Script παραγωγής/συγκέντρωσης και logs των δύο νέων Pluto κλήσεων](../../../../../../experiments/fusion/nhwc_conv2_2_versions_20261115/). Τα εργαλεία παραμένουν αμετάβλητα.

## Loop order και pragmas

| Έκδοση | MAC | ReLU | BN | Vector pragmas |
|---|---|---|---|---:|
| maxfuse_all | Κοινό εξωτερικό k, με εσωτερικές r/s/c reductions | Fused με mean sum μέσα στο channel pipeline | Μέσα στο ίδιο εξωτερικό k, με παραγόμενο boundary peeling | 0 |
| maxfuse_separate | Στο conv τμήμα: n,y,x,k,r,s′,c | Μέσα στο ίδιο n,y,x,k, μετά από ολόκληρη τη reduction | Χωριστό channel-outer maxfused BN τμήμα | 0 |
| typedfuse_all | k έξω από r/s/c, χωρίς pragma | Ξεχωριστό εσωτερικό k με contiguous pragma | Χωριστά BN περάσματα· normalization pragma στο x, άρα strided NHWC | 6 |

Το `s′=2*r+s` είναι affine reduction coordinate του Pluto, όχι διαφορετικό layout. Η παρουσία `--prevector` δεν εγγυάται ότι το Pluto θα εκδώσει pragma στον επιθυμητό άξονα. Τα `*.audit.json` καταγράφουν πραγματικούς loops/statements/pragmas· δεν αποτελούν γενική απόδειξη νομιμότητας floating-point μετασχηματισμών.

Αυτές είναι οι ζητούμενες **scalar fusion εκδοχές για επιθεώρηση**. Δεν εφαρμόστηκε χειροκίνητο interchange, tiling, TileMind, RVV unrolling ή compilation για FPGA. Δεν παρουσιάζονται ως ολοκληρωμένο channel-vectorized pipeline.

## Αριθμητική επαλήθευση

- `maxfuse_all.c`: κληρονομεί το προηγούμενο native bitwise PASS τριών datasets, με επαληθευμένο ίδιο SHA256.
- `typedfuse_all.c`: κληρονομεί το προηγούμενο native bitwise/bounds PASS τριών datasets, επίσης με ίδιο SHA256.
- `maxfuse_separate.c`: **νέο native PASS στον coroni**, τρία datasets, bitwise έλεγχος όλων των O/R/Xnorm/Y/mean/variance/running statistics και bounds sanitizer. Περιλαμβάνεται dataset που ανιχνεύει πρόωρη ReLU πάνω σε partial sums.

Στον νέο έλεγχο χρησιμοποιήθηκαν `-O2 -fno-fast-math -ffp-contract=off -fno-tree-vectorize -fno-unroll-loops -fsanitize=bounds -fno-sanitize-recover=bounds`. Initialization/reference/validation βρίσκονται στον native checker, όχι στα τρία kernels. Δεν έγινε FPGA run ή μέτρηση απόδοσης.

[Συγκεντρωτική αναφορά validation και provenance](../../../../../../results/fusion/nhwc_conv2_2_versions_20261115/CHECKS.json). Η διάκριση ανάμεσα στα δύο επαναχρησιμοποιημένα PASS και το νέο PASS διατηρείται και στο manifest.
