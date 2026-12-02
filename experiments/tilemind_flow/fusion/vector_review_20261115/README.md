> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# Forward, ReLU, training BN: fusion και vector loop order

2026-11-15. FP32, batch 32. Stock `/home/stavros/pluto/polycc`, χωρίς patch.
**Ολοκληρώθηκε ο έλεγχος, όχι η vectorization όλων των συνδυασμών:** forward+ReLU έχει σωστό vector axis σε όλες τις επτά περιπτώσεις. Με BN, FC1 και NHWC έχουν σωστό vector axis μετά το πρόσθετο πέρασμα. Τα δύο NCHW+BN παραμένουν εκκρεμή για MAC/ReLU vectorization.

## Τι ήταν λάθος στην προηγούμενη εκτίμηση

Το προηγούμενο `--maxfuse --notile --prevector` έδωσε αριθμητικά σωστό forward+ReLU, αλλά **κανένα vector pragma**. Είχε bias → εσωτερική reduction → ReLU για ένα scalar output κάθε φορά. Ο ανεξάρτητος output άξονας παρέμενε έξω από τη reduction. Το `--prevector` δεν εγγυάται ότι ο scheduler θα τον φέρει μέσα.

Η πρώτη προσθήκη BN χρησιμοποίησε αυτό το αποτέλεσμα, χωρίς να έχει ολοκληρωθεί η προετοιμασία της σειράς για vectorization. Αυτό διορθώθηκε ως διαδικασία και ελέγχθηκε χωριστά.

## Η σταδιακή διαδικασία που ελέγχθηκε

1. Forward + ReLU σε ένα SCoP, stock `--maxfuse --notile --prevector`.
2. Το πραγματικό παραγόμενο C περνά ξανά από stock Pluto με:

   ```text
   --pet --lastwriter --tile --identity --intratileopt --prevector
   --noparallel --nodiamond-tile --nounrolljam --debug
   ```

   Το `tile.sizes` δίνει envelope 1048576 σε κάθε θέση. Είναι μεγαλύτερο από τα domains αυτών των συγκεκριμένων δοκιμών: ενεργοποιεί το stock intra-tile permutation, αλλά δεν εισάγει πραγματικό cache blocking. Ελέγχθηκε ότι στο τελικό function body δεν παραμένει ο αριθμός αυτός ή floor/ceil tile arithmetic. Δεν είναι επιλογή tiles από LLC/TileMind ούτε γενικός κανόνας για άλλα domains.
3. Στο **ήδη αναδιατεταγμένο output του βήματος 2** προστίθεται FP32 training BN. Αυτή είναι η είσοδος `from_vector_relu/input.c`.
4. Νέο stock `--maxfuse --notile --prevector --lastwriter`, έξοδος `from_vector_relu/out.c`.
5. Ελέγχεται ξανά το αποτέλεσμα για vector order. Το δεύτερο maxfusion **δεν διατηρεί υποχρεωτικά** την προηγούμενη σειρά. Γίνεται το ίδιο πέρασμα του βήματος 2, έξοδος `from_vector_relu/vectorization/out.c`.

Δεν προστέθηκε κανένα pragma χειροκίνητα. Όλα τα `ivdep`/`vector always` στα outputs είναι του stock Pluto. Δεν γράφτηκε RVV, δεν έγινε unrolling ή μέτρηση στο FPGA.

## Forward + ReLU: πλήρης κάλυψη

Κάθε παρακάτω αρχείο έχει **3 πραγματικά vector pragmas**: bias, MAC, ReLU. Ελέγχθηκαν οι προσβάσεις του MAC/ReLU: contiguous ή invariant ως προς τον vector iterator.

| Layer | Layout | Εσωτερικός vector άξονας | Παραγόμενο C |
|---|---|---|---|
| FC1 | matrix | output feature p, 512 | [out.c](../../../fc/minivggnet/fc1/fwd_relu/pluto_fusion_20261115/vectorization/out.c) |
| conv1_2 | NCHW | width x, 32 | [out.c](../../../conv/minivggnet/conv1_2/fwd_relu/NCHW/pluto_fusion_20261115/vectorization/out.c) |
| conv2_2 | NCHW | width x, 16 | [out.c](../../../conv/minivggnet/conv2_2/fwd_relu/NCHW/pluto_fusion_20261115/vectorization/out.c) |
| conv1_2 | NHWC | output channel k, 32 | [out.c](../../../conv/minivggnet/conv1_2/fwd_relu/NHWC/pluto_fusion_20261115/vectorization/out.c) |
| conv2_2 | NHWC | output channel k, 64 | [out.c](../../../conv/minivggnet/conv2_2/fwd_relu/NHWC/pluto_fusion_20261115/vectorization/out.c) |
| conv1_2 | FLAT | stream t, 1088 | [out.c](../../../conv/minivggnet/conv1_2/fwd_relu/FLAT/pluto_fusion_20261115/vectorization/out.c) |
| conv2_2 | FLAT | stream t, 288 | [out.c](../../../conv/minivggnet/conv2_2/fwd_relu/FLAT/pluto_fusion_20261115/vectorization/out.c) |

Η δομή είναι πλέον π.χ. στο FC1:

```c
for (n ...) {
  /* vector p */ O[n][p] = bias[p];
  for (j ...) {
    /* vector p */ O[n][p] += I[n][j] * W[j][p];
  }
  /* vector p */ R[n][p] = O[n][p] > 0 ? O[n][p] : 0;
}
```

Οι φάσεις μοιράζονται εξωτερικούς βρόχους, αλλά παραμένουν χωριστά εσωτερικά vector loops. Αυτό **δεν είναι ακόμη register-resident RVV epilogue**. Οι πίνακες O/R διατηρούνται και δεν υποσχόμαστε μία μόνο τελική εγγραφή. Στο FLAT διατηρούνται τα guard columns/overcomputation· δεν προστέθηκε compaction ή BN πάνω σε αυτά τα guards.

## Τι έδωσε η προσθήκη BN μετά από αυτό

| Layer/layout | Pragmas μετά το νέο maxfusion | MAC/ReLU vector loops τότε | Pragmas μετά το vector pass | MAC/ReLU vector loops τελικά | Τελικό C |
|---|---:|---:|---:|---:|---|
| FC1 matrix | 0 | 0 / 0 | 17 | 1 / 1 | [out.c](../../../fc/minivggnet/fc1/fwd_relu_bn/pluto_fusion_20261115/from_vector_relu/vectorization/out.c) |
| conv1_2 NCHW | 3 | 0 / 0 | 3 | 0 / 0 | [out.c — εκκρεμές](../../../conv/minivggnet/conv1_2/fwd_relu_bn/NCHW/pluto_fusion_20261115/from_vector_relu/vectorization/out.c) |
| conv2_2 NCHW | 0 | 0 / 0 | 3 | 0 / 0 | [out.c — εκκρεμές](../../../conv/minivggnet/conv2_2/fwd_relu_bn/NCHW/pluto_fusion_20261115/from_vector_relu/vectorization/out.c) |
| conv1_2 NHWC | 3 | 0 / 0 | 14 | 1 / 1 | [out.c](../../../conv/minivggnet/conv1_2/fwd_relu_bn/NHWC/pluto_fusion_20261115/from_vector_relu/vectorization/out.c) |
| conv2_2 NHWC | 0 | 0 / 0 | 35 | 6 / 4 | [out.c](../../../conv/minivggnet/conv2_2/fwd_relu_bn/NHWC/pluto_fusion_20261115/from_vector_relu/vectorization/out.c) |

Ο μεγαλύτερος αριθμός loops στο conv2_2 προκύπτει από boundary peeling/splitting, όχι από unroll generation. Τα 35 pragmas δεν σημαίνουν 35 διαφορετικούς vector axes ή καλύτερη επίδοση.

**Γιατί δυσκολεύεται το NCHW:** ο φυσικός contiguous άξονας είναι το width. Όταν η ReLU συγχωνευτεί με `bn_sum[k] += R[n][k][y][x]`, το ίδιο width loop περιέχει scalar reduction. Δεν είναι ανεξάρτητο loop και δεν πρέπει να πάρει απλώς `ivdep`. Η convolution από μόνη της εξακολουθεί να επιτρέπει width vectorization, όπως αποδεικνύει το forward+ReLU output· το συνολικό BN schedule και οι διαθέσιμες bands/η heuristic δεν έδωσαν την αντίστοιχη αναδιάταξη σε αυτή τη δοκιμή.

Στο NHWC/FC1, διαφορετικά channels/features έχουν ανεξάρτητους BN accumulators. Μπορούν να επεξεργάζονται παράλληλα στον channel/feature άξονα, κρατώντας τη σειρά των προσθέσεων μέσα σε κάθε channel.

Τα NCHW pragmas αφορούν bias/invstd/normalization ή επιμέρους normalization loops, **όχι MAC/ReLU**. Επιπλέον το invstd στο batch με σταθερό channel είναι strided. Δεν αρκεί να μετράμε pragmas χωρίς να κοιτάμε σε ποια statements/προσβάσεις αντιστοιχούν.

Λογικά επόμενα βήματα για NCHW: ελεγχόμενο fission του BN mean από τη ReLU, ή ρητή RVV reduction με ξεχωριστή αριθμητική επαλήθευση. Unordered reductions μπορεί να αλλάξουν τη σειρά FP32 rounding. Δεν υλοποιήθηκαν εδώ, ούτε αποδείχθηκε ότι κανένας άλλος stock-Pluto συνδυασμός δεν μπορεί να πετύχει καλύτερο αποτέλεσμα.

## Η διόρθωση του NHWC input

Η παλιότερη BN είσοδος είχε σωστές NHWC array accesses, αλλά channel-outer traversal. Δεν ήταν λάθος στον ορισμό των στατιστικών, ήταν κακή αφετηρία για contiguous channel vectorization.

Τώρα τα mean/variance passes έχουν `n → y → x → k` με ανεξάρτητα `bn_sum[k]`, `bn_sqsum[k]`. Το normalization έχει επίσης `n → y → x → k`. Κάθε channel εξακολουθεί να αθροίζει με την ίδια σειρά `n,y,x`. Τα βάρη είναι RSCK, οι activations/results NHWC. Το FC1 έχει matrix BN πάνω στο batch, spatial_size=1.

Διατηρούνται O, R, Xnorm, Y, biased variance, EMA με Bessel correction. Δεν υπάρχει double-accumulation branch. Το αρχικό EPSILON literal `0.00001` διατηρείται· αυτό δεν σημαίνει ότι κάθε scalar υποέκφραση έχει αποκλειστικά FP32 τύπο. Το invstd παραμένει ανά `(n,k)` όπως πριν, χωρίς νέα hoisting βελτιστοποίηση.

Οι πρώτες channel-outer NHWC δοκιμές κρατήθηκαν ως diagnostics στο [nhwc_channel_outer_lastwriter](../minivggnet_forward_relu_bn_20261115/diagnostics/nhwc_channel_outer_lastwriter/), με [ξεχωριστά παλιά numeric checks](../../../results/fusion/minivggnet_forward_relu_bn_nhwc_channel_outer_20261115/CHECKS.json). Δεν είναι οι νέες εκδόσεις προς επιλογή.

## Γιατί τα δύο layers είχαν διαφορετικό fusion

Στα αρχικά NCHW logs του fusion+BN, το conv1_2 εισήγαγε phase cut στο band level 1, ενώ το conv2_2 στο level 3, μετά από περισσότερους κοινούς output-point axes. Βλ. τα `pluto.log` των αρχικών directories, όχι τα μεταγενέστερα vectorization logs.

Επαληθεύτηκε η αντίστοιχη διαδρομή στον stock πηγαίο κώδικα: `lib/pluto.c:1754` και `cut_conservative`/`cut_scc_dim_based` στο ίδιο αρχείο. Επίσης `tool/main.cpp:660` εκτελεί ξανά auto scheduling όταν δεν υπάρχει identity. Το `lib/post_transform.c:444` περιορίζει το πότε η intra-tile heuristic μπορεί να μετακινήσει loops, και το `tool/ast_transform.c:192` σημειώνει μόνο innermost parallel loops.

Αυτό εξηγεί τον μηχανισμό και το παρατηρημένο διαφορετικό βάθος fusion. Δεν εντοπίστηκε η μεμονωμένη ILP inequality ή tie που προκάλεσε τη διαφορετική αρχική επιλογή. Δεν αποδείχθηκε καθολικό optimum ούτε μαθηματική ανάγκη για το διαφορετικό fusion. LLC/VLEN/TileMind δεν συμμετείχαν σε αυτή την επιλογή.

## Επαλήθευση και όρια

**31/31 native programs PASS στον coroni, 3 datasets το καθένα:** 12 vector outputs της αρχικής αφετηρίας, 4 natural-NHWC input/output programs, 10 input/output programs με BN μετά το διορθωμένο forward+ReLU, 5 τελικά vector outputs αυτής της σταδιακής διαδικασίας. [CHECKS.json](../../../results/fusion/vector_review_20261115/CHECKS.json).

Ελέγχθηκαν όλα τα raw forward/ReLU outputs και, όπου υπάρχει BN, όλα τα Xnorm/Y, mean/variance και EMA. Οι native συγκρίσεις είναι bitwise, με ανεξάρτητο forward oracle και scalar FP32 BN oracle. Περιλαμβάνονται αρνητικά partial sums, positive/negative/zero outputs, μη μηδενικά running statistics και zero/nonzero variances. Επαληθεύτηκαν τοπικά και τα **31 source hashes** των reports.

Flags ελέγχου: `-O2 -fno-fast-math -ffp-contract=off -fno-tree-vectorize -fno-unroll-loops`. Η native vectorization είναι σκόπιμα απενεργοποιημένη: ελέγχουμε τη σημασιολογία του μετασχηματισμού, όχι την ποιότητα του compiler SIMD. Δεν πρόκειται για απόδειξη γενικής bitwise ισοδυναμίας για αυθαίρετα floating-point δεδομένα ή NaN/Inf.

Το pragma δεν ισοδυναμεί με RVV instruction generation. Το `sqrtf` παραμένει scalar-looking call στο C και χρειάζεται σωστό lowering στο μελλοντικό RVV στάδιο. Δεν έγιναν Spike/Verilator/FPGA tests, builds measurement binaries ή αλλαγές σε προηγούμενα board plans.

## Αρχεία και αναπαραγωγή

- [prepare.py](prepare.py): δεύτερο stock-Pluto πέρασμα και audit ανά innermost loop με access coefficients/contiguity.
- [check.py](check.py): native drivers/oracles, έως 30 παράλληλες εργασίες. Η συγκεκριμένη εκτέλεση χρησιμοποίησε 16.
- [generate.py του BN](../minivggnet_forward_relu_bn_20261115/generate.py): `--vector-forward` προσθέτει BN στο πραγματικό `fwd_relu/.../vectorization/out.c`· δεν ξαναχρησιμοποιεί το παλιό μη αναδιατεταγμένο output.
- [cases.json](cases.json): 7 forward+ReLU και 5 παλιότερης αφετηρίας BN vector passes, με audits. Διατηρούνται για σύγκριση, όχι ως πρόσθετοι FPGA run candidates.
- [cases_staged_vector.json](cases_staged_vector.json): τα 5 νεότερα αποτελέσματα με την επιθυμητή σταδιακή διαδικασία.
- [staged_audit.json](staged_audit.json): το ενδιάμεσο maxfusion, πριν διορθωθεί ξανά η vector σειρά.

```sh
python3 experiments/fusion/vector_review_20261115/prepare.py
python3 experiments/fusion/minivggnet_forward_relu_bn_20261115/generate.py --layout matrix NCHW NHWC --vector-forward --lastwriter
python3 experiments/fusion/vector_review_20261115/prepare.py --staged
# Μετά τη μεταφορά των μικρών source files στον coroni:
python experiments/fusion/vector_review_20261115/check.py --out-dir artifacts/fusion/vector_review_20261115 --jobs 16
```

Δεν χρειάζεται να επαναμετρηθούν διπλά sources: τα FC1 και conv2_2 NCHW τελικά vector outputs μεταξύ των δύο αφετηριών είναι byte-identical. Οι επιπλέον φάκελοι τεκμηριώνουν το ελεγχόμενο πείραμα· δεν αποτελούν run plan.

## Μεταγενέστερη δοκιμή FLAT+BN

[Σταδιακό FLAT forward+ReLU → spatial BN και έλεγχος compaction](../flat_staged_bn_20261115/README.md): direct εκδοχή 6/6 PASS με bounds sanitizer, ReLU vector loop διατηρείται, MAC vector loop παραμένει εκκρεμές. Στην ενδιάμεση επανεισαγωγή compaction βρέθηκε ξεχωριστή απώλεια guard/παραβίαση ορίων.
