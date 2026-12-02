> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# Πλάνο πειραμάτων: Conv → ReLU → training Spatial BN → Max Pool στο Ara

Ημερομηνία: **2026-11-16**. Workspace: `/home/stavros/pluto_work`.

**Νεότερη εντολή και υλοποίηση:** H1=`Conv+ReLU+BN+Pool`, H2=`Conv+ReLU | BN+Pool`, H3=`Conv+ReLU | BN | Pool`, H4=`Conv+ReLU+BN | Pool`, για FLAT/NCHW/NHWC. Στο conv2_2 παράχθηκαν και επαληθεύτηκαν οι 12 scalar, οι 12 tiled και πλέον οι 12 simple RVV περιπτώσεις (πραγματικό Spike). MAC interchange μόνο σε FLAT/NCHW, χωρίς χειροκίνητο NHWC reordering ή TK diagnostic. Στο NHWC το simple RVV χρησιμοποιεί ordered c reduction· το inner output k παραμένει εκκρεμές. Βλ. [κώδικες και πραγματικά αποτελέσματα](../experiments/fusion/four_variants_20261116/README.md) και [assembly-only RVV flow](../experiments/fusion/four_variants_20261116/ASM_README.md). Το υπόλοιπο έγγραφο διατηρεί το ευρύτερο αρχικό σχέδιο πειραμάτων· δεν δηλώνει FPGA performance αποτελέσματα.

Το κείμενο είναι **σχέδιο νέων πειραμάτων**, όχι αναφορά νέων performance αποτελεσμάτων. Για τη σύνταξή του έγιναν αναγνώσεις πηγών και επανέλεγχος hashes. Δεν εκτελέστηκαν Pluto, TileMind, compiler, native numerical checks, Spike, Verilator ή FPGA. Δεν άλλαξαν παλιοί generators, kernels ή run plans.

**Κρίσιμη εκκρεμότητα:** δεν υπάρχει ακόμη επαληθευμένος συνδυασμός πλήρους Conv/ReLU/BN/Pool fusion και όλων των ζητούμενων vector axes. Η δυνατότητα scalar fusion έχει αποδειχθεί σε συγκεκριμένα cases· η διατήρηση vector order από αυτόματο Pluto δεν έχει λυθεί. Ακόμη και ο διαχωρισμός `CR | BP` δεν εγγυάται inner k στο NHWC: το σημερινό scalar BN+pool output έχει outer k. Το πρώτο νέο πείραμα πρέπει να λύσει και να ελέγξει αυτό το schedule πριν προχωρήσει σε RVV/FPGA tuning.

## 1. Ποια κατάσταση επιβεβαιώθηκε

Διαβάστηκαν το [handoff](FUSION_HANDOFF_20261116.md), τα σχετικά experiment reports, οι canonical pooling κώδικες, ο postoptimizer του εγκατεστημένου Pluto και οι πραγματικοί network kernels/consumers.

Ο νέος [έλεγχος ταυτότητας](../results/fusion/plan_review_20261116/READ_ONLY_AUDIT.json) επανυπολόγισε τα hashes των εγγραφών του handoff:

| Έλεγχος | Σημερινό αποτέλεσμα | Όριο ερμηνείας |
|---|---|---|
| 18 παλιά reports | 18 αμετάβλητα | Δεν είναι νέες αριθμητικές εκτελέσεις |
| 125 source references | 123 MATCH, 2 HASH_MISMATCH | Περιλαμβάνουν inputs, επικαλύψεις και γνωστά αποτυχημένα diagnostics |
| Δύο παλιά NHWC input PASS | Τα σημερινά hashes εξακολουθούν να διαφέρουν | Χρήση των matching natural-NHWC records του vector review |

Τα δύο mismatches είναι τα original `pluto_fusion_20261115/input.c` των conv1_2/conv2_2 NHWC στο παλιό channel-outer report. Δεν μεταφέρουμε εκείνα τα PASS στα σημερινά inputs. Τα ακριβή παλιά/σημερινά hashes βρίσκονται στο νέο audit και στην §19.3 του handoff.

Αποτελέσματα που καθορίζουν το πλάνο:

| Παρατήρηση από τα διαθέσιμα artifacts | Συνέπεια για τα επόμενα πειράματα |
|---|---|
| Υπάρχει scalar fusion Conv/ReLU/BN και BN/Pool | Δεν χρειάζεται επανάληψη όλης της αναζήτησης flags |
| Τα νεότερα 3 pooling outputs έχουν ιστορικό matching native PASS | Είναι βάσεις ορθότητας και schedule, όχι RVV baselines |
| NCHW/FLAT MAC δεν έχουν πάντα τον ζητούμενο inner x/t | Χρειάζεται περιορισμένη νόμιμη διόρθωση ή schedule guidance |
| NHWC maxfuse συχνά κάνει `k → φάσεις` | Χρειάζεται δοκιμή `kb → φάσεις → … → ki` |
| Το απλό κοινό TK=16 έκανε `kb → k → φάσεις` | Δεν επαναλαμβάνουμε το ίδιο πείραμα χωρίς νέο περιορισμό |
| Το envelope pass μπορεί να δώσει inner k αλλά να αλλάξει fusion | Δεν θεωρείται διατήρηση του αρχικού schedule |
| Τα μεγάλα generated inputs με pooling έφτασαν resource limits | Εκκίνηση από canonical scalar descriptions |
| Υπάρχει πραγματικό guard-loss bug στο FLAT compaction roundtrip | Προτιμάται direct valid-pixel BN, με bounds checks |

Οι σημερινές pooling έξοδοι είναι κάτω από `conv/minivggnet/conv2_2/fwd_relu_bn_pool/{NCHW,FLAT,NHWC}/pluto_fusion_20261116/canonical/out.c`. Στο NHWC το νέο fusion αφορά μόνο BN+pool, μετά από χωριστό Conv+ReLU. Στα NCHW/FLAT αφορά όλο το block. Όλες εξακολουθούν να χρησιμοποιούν intermediate memory.

### Υπάρχουν ήδη FP32 RVV primitives στο δίκτυο

Ο σημερινός network κώδικας έχει:

- [ReLU](../networks/minivggnet/src/kernel/activation_layer.c): e32/m8 vector ReLU και backward που διαβάζει το raw convolution input της ReLU.
- [Spatial BN](../networks/minivggnet/src/kernel/batchnorm_layer.c): e32/m8 spatial loads, `vfredusum`, normalization, και e32/m4 running-stat updates.
- [Max pool](../networks/minivggnet/src/kernel/maxpooling_layer.c): e32/m4, τέσσερα stride-2 loads ανά παράθυρο, max και argmax.

Αυτά είναι χρήσιμοι υποψήφιοι primitives/reference implementations. **Δεν επιβεβαιώθηκε εδώ η ορθότητα ή η απόδοσή τους σε νέο measurement executable.** Το υπάρχον BN αλλάζει reduction grouping ανά εικόνα/strip και χρησιμοποιεί FMA στα EMA updates. Δεν είναι αυτομάτως bitwise ίδιο με το strict scalar oracle των fusion experiments. Οι inline-assembly constraints/clobbers πρέπει επίσης να ελεγχθούν στο νέο compiled artifact.

Άρα δεν ξεκινάμε από μηδενική γνώση RVV, αλλά απαιτείται νέος fused lowering και ενιαία αριθμητική πολιτική.

## 2. Τι ακριβώς βελτιστοποιούμε

Στόχος: ελάχιστο **total cycles για το ίδιο training block**, με σωστά outputs, backward state, statistics και όλες τις αναγκαίες προετοιμασίες.

Οι παρακάτω ιδιότητες μετρώνται χωριστά:

1. Κοινό schedule/loop prefix μεταξύ φάσεων.
2. Vector axis και τύπος accesses ανά φάση.
3. Εξάλειψη πραγματικών loads/stores μέσω registers.
4. Locality των ενδιάμεσων δεδομένων στην LLC.
5. Register pressure, spills, unroll και συνολική απόδοση.

Το `--maxfuse` είναι scheduling heuristic. Δεν βελτιστοποιεί αυτομάτως όλη αυτή την πεντάδα ούτε παράγει τον δικό μας RVV backend. Το pragma count δεν είναι metric επιτυχίας.

Η ανάγνωση του εγκατεστημένου `pluto/lib/post_transform.c` επιβεβαιώνει ότι το συγκεκριμένο postoptimization επιλέγει έναν καλύτερο parallel loop για μετακίνηση εσωτερικά. Αν αυτός είναι ήδη innermost, δεν ακολουθεί υποχρεωτικά νέα προσπάθεια για τον MAC. Για non-innermost bands η σχετική διαδρομή απαιτεί tiled levels. Αυτό εξηγεί συγκεκριμένες παλιές παρατηρήσεις, χωρίς να αποδεικνύει γενικό bug ή καθολική αδυναμία.

## 3. Οι εξαρτήσεις του training BN ορίζουν το εφικτό fusion

Η πραγματική σειρά στο [main.c](../networks/minivggnet/src/main.c) είναι:

```text
Conv → ReLU → training Spatial BN → MaxPool(2×2, stride 2)
```

Για κάθε output channel k:

```text
A: όλα τα ολοκληρωμένα Conv/ReLU values και mean accumulation
   ↓ πλήρης πληθυσμός M=N*H*W ανά k
B: mean και running mean
   ↓
C: δεύτερο πέρασμα R για sum((R-mean)^2), variance και running variance
   ↓
D: normalization → Xnorm → gamma/beta → Y → pooling/argmax
```

Η variance δεν χρησιμοποιεί partial mean. Το normalization δεν χρησιμοποιεί partial variance. Ένα n/y/x tile δεν είναι ανεξάρτητο BN batch. Η κανονικοποίηση ανά tile θα άλλαζε το μοντέλο.

Μπορούμε όμως να ολοκληρώνουμε αυτή την αλυσίδα για ένα κανάλι ή μία ομάδα ανεξάρτητων καναλιών πριν από τις υπόλοιπες ομάδες. Δεν χρειάζεται καθολικό barrier όλων των K καναλιών.

Με τον σημερινό two-pass variance algorithm, τα R πρέπει να παραμείνουν διαθέσιμα για επόμενα περάσματα ή να επανυπολογιστούν. Το πλήρες fusion δεν μπορεί να γίνει ένα απλό one-pass στοιχειακό pipeline χωρίς αποθήκευση/recomputation ή αλλαγή αλγορίθμου.

Το χρήσιμο register fusion βρίσκεται κυρίως:

- Στο Conv epilogue: ολοκληρωμένος accumulator → raw O store → ReLU → R store → προαιρετικό mean accumulation.
- Στο BN epilogue: R load → Xnorm και απαιτούμενο Xnorm store → Y → pool/argmax από τα φρέσκα values.

Δεν αντιμεταθέτουμε BN/ReLU ή training BN/Pool. Η πιθανή αλγεβρική επιλογή max/min πριν από affine normalization, με ήδη υπολογισμένα πλήρη statistics, είναι διαφορετικό μελλοντικό πείραμα: αλλάζει tie/rounding ζητήματα και δεν μπαίνει στην αρχική σύγκριση.

Το παρόν αφορά **training**, όπως τα fusion artifacts. Σε inference με παγωμένα statistics δεν υπάρχουν τα mean/variance barriers και χρειάζεται χωριστό πλάνο/benchmark. Ακόμη και εκεί, BN μετά από ReLU δεν διπλώνεται γενικά στα Conv weights χωρίς αλλαγή της συνάρτησης.

## 4. Όλες οι διαδοχικές κατατμήσεις των τεσσάρων πράξεων

Συμβολισμός: C=Conv, R=ReLU, B=training Spatial BN, P=MaxPool. Το `|` δηλώνει όριο ανεξάρτητων φάσεων/kernel bodies. Δεν σημαίνει διαφορετικό executable για κάθε πράξη. Με τρία δυαδικά όρια υπάρχουν **8 διαδοχικές κατατμήσεις** χωρίς αλλαγή σειράς.

| Σχήμα | Τι ελέγχει | Προτεραιότητα |
|---|---|---|
| `C | R | B | P` | Πλήρως χωριστό, αλλά σωστά vectorized baseline | E0, απαραίτητο |
| `CR | B | P` | Καθαρό όφελος Conv/ReLU epilogue | E1, απαραίτητο |
| `C | RB | P` | ReLU μαζί με BN mean, ενώ O/R διατηρούνται | Δεύτερη σειρά, αν το CR epilogue παρουσιάσει regression |
| `C | R | BP` | Καθαρό όφελος normalization/pool χωρίς CR | Παράγεται και από την αφαίρεση του CR από το E2, αν χρειάζεται interaction check |
| `CRB | P` | Channel/block pipeline χωρίς pooling fusion | E3, διαγνωστικός ανταγωνιστής |
| `CR | BP` | Ανεξάρτητο Conv tuning, fused normalization/pool | E2, πρώτος βασικός υποψήφιος |
| `C | RBP` | ReLU/mean και norm/pool μαζί, χωριστή convolution | Δεύτερη σειρά, αν το CR epilogue χάνει ή χρειάζεται έλεγχος αλληλεπίδρασης |
| `CRBP` | Πλήρες channel/block pipeline και register epilogues | E4, κύριος ανταγωνιστής |

Οι τρεις χαμηλότερης προτεραιότητας κατατμήσεις είναι νόμιμες και αναγνωρισμένες, αλλά δεν δικαιολογούν εξαρχής πλήρες FPGA tuning. Η ReLU πάνω σε έτοιμο Conv accumulator είναι φυσικά φθηνή. Θα τις υλοποιήσουμε αν οι μετρήσεις διαψεύσουν αυτή την υπόθεση ή αν χρειαστεί πλήρης factorial έλεγχος των τριών ορίων.

Το B δεν είναι αδιαίρετο: ξεχωρίζουμε mean, variance, normalization/EMA. Επομένως το E4 πρέπει να έχει πρόσθετα labels για το αν ενώνει πραγματικά Conv/ReLU με mean και normalization με pool. Ένα κοινό outer loop χωρίς αυτές τις δύο επαναχρησιμοποιήσεις δεν είναι η ίδια υλοποίηση.

## 5. Οι πέντε κύριοι υποψήφιοι

### Εστιασμένη NHWC σύγκριση μετά τη διευκρίνιση του χρήστη

Οι τρεις κύριες NHWC εκδοχές είναι οι εξής· ο γενικός πίνακας E0–E4 παρακάτω παραμένει χάρτης της ευρύτερης διερεύνησης:

| NHWC ID | Αντιστοίχιση | Όρια fusion |
|---|---|---|
| H1 | E4 | `Conv+ReLU+BN+Pool`, κοινό channel/group pipeline, με τα απαιτούμενα BN περάσματα |
| H2 | E2 | `Conv+ReLU | BN+Pool`, δύο ανεξάρτητες ομάδες |
| H3 | E1 | `Conv+ReLU | BN | Pool`, τρεις ανεξάρτητες ομάδες |
| H4 | E3 | `Conv+ReLU+BN | Pool`, τέταρτη επιλογή που προστέθηκε από τον χρήστη |

Και στις τρεις εκδοχές το Conv+ReLU είναι fused. Αρχικά κρατάμε ίδια αριθμητική, saved buffers και κοινές συγκρίσιμες ρυθμίσεις microkernels. Το E0 μπορεί να παραμείνει control· το E3 είναι προαιρετικό diagnostic και δεν απαιτείται στην πρώτη εστιασμένη NHWC τριάδα. Οι μεταγενέστεροι αριθμοί 15/72 περιγράφουν το ανώτατο ευρύτερο πλάνο, όχι απαίτηση να υλοποιηθούν όλοι οι υποψήφιοι πριν συγκριθεί αυτή η τριάδα.

Πρώτα ελέγχουμε αν κάθε grouping δίνει το ζητούμενο inner channel axis. Αρχική full-channel αναφορά: TK=K=64 στο conv2_2, χωρίς ενεργό διαχωρισμό output channels. Μετά δοκιμάζουμε TK32 και TK16 στο πλήρες pipeline, και εφαρμόζουμε αντίστοιχους ελέγχους όπου είναι χρήσιμο στις χωριστές ομάδες. Αν απαιτηθεί μικρότερο TK για να παραχθεί εξαρχής νόμιμο vector schedule, το δηλώνουμε ως επιπλέον μεταβλητή, αντί να αποδώσουμε όλη τη διαφορά στο fusion.

**TK = πλήθος output channels ανά block**, όχι πλήθος input channels, batch size ή vector length. Στο conv2_2 K64, TK16 δίνει τέσσερις ομάδες καναλιών: 0–15, 16–31, 32–47, 48–63. Κάθε output channel εξακολουθεί να υπολογίζει Conv από όλα τα C64 input channels και BN statistics από όλα τα N*H*W=8192 valid samples. Κάθε TK block μπορεί να χρειάζεται ένα ή περισσότερα RVV strips, ανάλογα με το actual VL. Οι μικρότερες ομάδες μπορεί να βελτιώσουν την locality αλλά να αυξήσουν Conv input rereads και strip/control κόστος.

### Ευρύτερος χάρτης E0–E4

Πρώτα παράγουμε μία σωστή RVV έκδοση ανά υποψήφιο, με κοινή αριθμητική, ίδια παρατηρήσιμα buffers και όσο γίνεται ίδια microkernels. Η αλλαγή του partition είναι η κύρια μεταβλητή. Δεν επιβαρύνουμε το baseline με scalar BN ή scalar pooling.

| ID | Υλοποίηση | Υπόθεση |
|---|---|---|
| E0 | `C | R | B | P`, ανεξάρτητες vector phases | Βάση συνολικού block |
| E1 | `CR | B | P`, ReLU πριν αποδεσμευτούν Conv accumulators | Γλιτώνουμε επανάγνωση O για ReLU |
| E2 | `CR | BP`, pool από φρέσκα normalized Y values, με Y stores αρχικά | Γλιτώνουμε την επανάγνωση Y από το pooling |
| E3 | `CRB | P`, mean στο Conv/ReLU epilogue και ολοκλήρωση BN ανά channel/group | Γλιτώνουμε χωριστό R-read για mean και βελτιώνουμε locality, με πιθανό Conv κόστος |
| E4 | `CRBP`, όπως E3 και register norm/pool epilogue | Συνδυασμός οφελών με κίνδυνο pressure/locality regressions |

Το E3 αξίζει: αν χάνει ήδη πριν ενταχθεί το pool, εντοπίζουμε το πρόβλημα στο Conv/BN schedule ή στο register pressure του mean. Αν το E3 κερδίζει αλλά το E4 χάνει, εξετάζουμε το pooling epilogue.

Αν το E4 κερδίσει το E2, κάνουμε μία επιπλέον αφαίρεση χαρακτηριστικού: **ίδιο channel-block schedule, mean σε χωριστό πέρασμα** έναντι mean στο Conv epilogue. Έτσι διαχωρίζουμε το όφελος cache locality από την αποφυγή του R-read και από το πρόσθετο register pressure. Η απλή διαφορά E4−E2 περιλαμβάνει και τους δύο παράγοντες.

Στο E2 δύο bodies εκτελούνται στο ίδιο block call και στο ίδιο timer. Στο E4 οι φάσεις μπορούν να επαναχρησιμοποιούν vector registers όταν ολοκληρωθεί η προηγούμενη φάση· δεν προσθέτουμε όλα τα temporaries σαν να ήταν ταυτόχρονα live.

### Αναλυτικό traffic model για τον έλεγχο της υπόθεσης

Έστω D=4*N*K*H*W bytes του dense FP32 tensor. Κρατάμε O, R, Xnorm, Y σε όλα τα E0–E4, και αποθηκεύουμε P/PoolIdx int32, από D/4 bytes το καθένα.

Αγνοώντας Conv input/weights, μικρά statistics, write-allocate, spills και FLAT guards, οι ελάχιστες λογικές προσβάσεις μεγάλων tensors είναι:

| Υποψήφιος | Λογικά bytes | Εξοικονόμηση από E0 |
|---|---:|---:|
| E0 | 9,5D | — |
| E1 | 8,5D | O read: D |
| E2 | 7,5D | O read + Y read: 2D |
| E3 | 7,5D | O read + R mean read: 2D |
| E4 | 6,5D | O read + R mean read + Y read: 3D |

Βάση E0: O write/read=2D, R write/τρεις αναγνώσεις mean-variance-norm=4D, Xnorm write=D, Y write/read=2D, P+PoolIdx writes=0,5D.

Τα παραπάνω είναι **μοντέλο λογικού traffic**, όχι μετρημένα DRAM bytes ή πρόβλεψη ισόποσου speedup. Το E4 πετυχαίνει το 6,5D μόνο αν ο RVV κώδικας αφαιρέσει πράγματι τις αντίστοιχες αναγνώσεις. Το scalar κοινό loop δεν αρκεί. Στο FLAT συνυπολογίζουμε χωριστά stream overcomputation και guard accesses.

Για conv2_2 D=2MiB: οι τρεις αναγνώσεις αντιστοιχούν σε έως 6MiB λιγότερες λογικές προσβάσεις. Για conv1_2 D=4MiB: έως 12MiB. Η επιτάχυνση μπορεί να είναι μικρή αν κυριαρχεί η convolution ή οι προσβάσεις εξυπηρετούνται ήδη από cache.

## 6. Στρατηγική ανά layout

### NCHW

- Conv: vector κατά x, διατήρηση reduction order c,r,s ανά output. Μετακινούμε μόνο τον ανεξάρτητο MAC output axis, με σωστό bias seed και τελικό epilogue.
- BN: vector κατά spatial θέσεις του ίδιου καναλιού. Ολόκληρο H*W ανά εικόνα είναι contiguous για τα στατιστικά, οπότε δεν χρειάζεται περιορισμός σε μία μικρή row.
- E3/E4: κοινό outer k ή μικρή ομάδα k, με πλήρη N*H*W statistics ανά k. Τα δεδομένα διαφορετικών n για σταθερό k δεν είναι συνολικά contiguous· τηρούνται τα batch strides.
- Pool: vector κατά pooled width. Κάθε lane αντιστοιχεί σε 2×2 window, όχι σε ένα αυθαίρετο input x.

Για την πρώτη υλοποίηση η ήδη ελεγμένη conv1_2 `.precut` δομή είναι μάρτυρας εφικτής σειράς. Δεν μεταφέρεται αυτούσια ως γενική λύση για conv2_2+pool. Η κατεύθυνση παραμένει minimal-change maxfuse/νόμιμη MAC διόρθωση, με explicit reduction lowering.

### NHWC

- Conv, BN και pool: vector κατά channels k/ki, με RSCK weights.
- Στο BN κάθε lane έχει ξεχωριστό channel statistic. Δεν γίνεται horizontal reduction μεταξύ διαφορετικών channels.
- E2: χωριστή βελτιστοποίηση Conv+ReLU και BN+pool, ώστε κάθε τμήμα να κρατά inner k. Είναι η πρώτη πρακτική κατεύθυνση.
- E3/E4: **νέο** guided `kb → phase → … → ki`. Το phase μπαίνει πριν από το local channel ki. Αποφεύγουμε το αποτυχημένο `kb → k → phase`.
- Μέσα σε κάθε phase γίνονται όσα channel strips απαιτούνται. Δεν επιβάλλουμε `TK=VL` ούτε δημιουργούμε διαφορετικό BN πληθυσμό ανά spatial tile.

Ενδεικτικός νόμιμος στόχος, όχι έτοιμο αποτέλεσμα:

```text
for kb:
    init mean accumulators για τα channels του block
    for n,y,x:
        Conv στα channels του block, πλήρεις c/r/s reductions
        ReLU, απαιτούμενα stores, mean accumulation
    finalize mean
    for n,y,x: variance accumulation, ki vector
    finalize variance, invstd, running statistics
    for n,py,px:
        normalize τα 4 spatial points, ki vector
        Xnorm/Y stores, pool value και argmax stores
```

Αν οι απαιτήσεις registers δεν επιτρέπουν όλα τα block statistics live, κρατάμε state ανά strip ή κάνουμε δηλωμένα spills σε μικρό statistics buffer. Το κόστος περιλαμβάνεται και η πραγματική δομή ελέγχεται.

### FLAT

- Conv: vector κατά stream t, διατήρηση των επιπλέον guard υπολογισμών όπου είναι το υπάρχον contract.
- Mean/variance: μόνο valid pixels, με `R[n][k][y*(W+2)+x]`, x<W. Δεν διαιρούμε με stream length.
- Normalization: valid stream reads και dense Xnorm/Y stores. Δεν απαιτείται ενδιάμεσο D compaction buffer.
- Pool: dense 2×2 geometry, με προσοχή στα row boundaries. Στο fused epilogue τα normalized values διατίθενται απευθείας χωρίς να διαβάζουμε Y.
- Bounds/sentinel tests απαιτούνται σε κάθε αλλαγή guards, row mapping ή deinterleaving.

Η άμεση BN διαδρομή είναι διαφορετική από το invalid compaction roundtrip. Δεν επιχειρούμε γενικό textual interchange των skewed/guarded outputs.

## 7. Οι 2–3 παραλλαγές που αξίζει να δοκιμάζονται

Οι παραλλαγές εξετάζονται διαδοχικά, όχι ως πλήρες γινόμενο όλων των knobs.

### Conv/ReLU: δύο epilogues και προαιρετικό τρίτο

| Παραλλαγή | Περιγραφή | Σκοπός |
|---|---|---|
| C0 | Vector Conv, χωριστή vector ReLU | E0 control |
| C1 | ReLU στους ολοκληρωμένους Conv accumulators, O/R stores | E1/E2 default |
| C2 | C1 και BN mean accumulation από το ίδιο R vector | E3/E4, έλεγχος pressure/traffic |

C1/C2 δεν εφαρμόζουν ReLU σε partial convolution sums. Δεν αλλάζουν την σειρά reductions ή εισάγουν FMA σιωπηλά. Αν ένα cache tile κόβει reduction dimensions, η ReLU και το C2 εκτελούνται μόνο μετά το τελευταίο reduction tile.

### BN: δύο βασικές αριθμητικές εκδοχές και μία προαιρετική

| Παραλλαγή | NCHW/FLAT | NHWC | Πότε |
|---|---|---|---|
| B0, διατήρηση order | `vfredosum` ανά strip με carried scalar seed και αρχική σειρά n/y/x | Channel-lane accumulators, ίδια σειρά n/y/x και πράξεων | Πρώτη ελεγμένη βάση |
| B1, partial vectors | Lane partial sums στα strips, τελική horizontal reduction | Channel accumulators, πιθανό μεγαλύτερο spatial unroll | Χωριστή numerical-policy οικογένεια όπου αλλάζει order |
| B2, πολλαπλοί ανεξάρτητοι accumulators | 2 accumulators, αρχικά· περισσότεροι μόνο με ένδειξη | 2 ανεξάρτητα spatial partial sums ανά channel | Μόνο αν B1 φαίνεται latency-limited και έχει register χώρο |

Το B0 πρέπει να κρατά τις FP32 πράξεις του oracle, συμπεριλαμβανομένων variance/EMA/epsilon promotions. Το ordered reduction μόνο του δεν εξασφαλίζει bitwise ορθότητα αν αλλάξει η σειρά των εισόδων, γίνει FMA ή προαθροιστούν strips/εικόνες.

Επιβεβαιώνουμε ότι οι απαιτούμενες εντολές υποστηρίζονται από τον συγκεκριμένο compiler, simulator και Ara build. Το `vfredosum` διατηρεί την element order, ενώ το `vfredusum` επιτρέπει άλλη reduction tree, σύμφωνα με την [RISC-V Vector specification](https://riscv.github.io/riscv-unified-db/manual/html/isa/isa_20240411/chapters/v-st-ext.html). Δεν προβλέπουμε την απόδοση από το mnemonic.

Σε B1/B2 με vector partial sums, το μικρότερο VL του tail δεν επιτρέπεται να καταστρέψει τα παλιά inactive accumulator lanes. Χρησιμοποιούμε τεκμηριωμένη tail-undisturbed/masking ή ξεχωριστό tail reduction. Δεν κάνουμε τελικό reduction σε μη αρχικοποιημένα lanes.

Για όλες τις εκδοχές υπολογίζουμε invstd μία φορά ανά channel όπου είναι αριθμητικά ασφαλές. Αν το debug contract απαιτεί `bn_invstd[n][k]`, παράγονται και οι αναγκαίες ίδιες αντιγραφές. Δεν αλλάζουμε τη σειρά normalization σε προϋπολογισμένο affine scale/shift στην αρχική σύγκριση.

Το υπάρχον network BN με `vfredusum`, per-image sums και FMA EMA μπορεί να γίνει πρόσθετη Bexisting αναφορά μετά από έλεγχο. Η διαφορά Bexisting→B0 δεν αποδίδεται σε fusion.

### Pooling και BN epilogue: δύο πρώτες εκδοχές, τρίτη όπου δικαιολογείται

| Παραλλαγή | Περιγραφή | Σύγκριση |
|---|---|---|
| P0 | Χωριστό vector pool που διαβάζει Y | E0/E1/E3 |
| P1 | Norm των 4 points, Xnorm/Y stores, pool από registers | E2/E4 με ακριβώς ίδιο storage contract |
| P2 | P1 χωρίς Y store | Μεταγενέστερο production πείραμα, μετά από consumer/backward audit |

Για NCHW/FLAT συγκρίνουμε δύο τρόπους σχηματισμού των 4 vectors:

1. Stride-2 loads για even/odd x των δύο rows: απλή βάση, κοντά στο σημερινό pool primitive.
2. Contiguous row loads και νόμιμο deinterleave/selection των even/odd lanes: πρόσθετες permutations, πιθανό όφελος load bandwidth.

Το δεύτερο δοκιμάζεται αφού δουλέψει το πρώτο. Slides χωρίς επιλογή/compaction δεν παράγουν dense pooled output. Segment load ως εναλλακτική εξετάζεται μόνο αν υποστηρίζεται στον συγκεκριμένο Ara και υπάρχει λόγος μετά τη μέτρηση.

Στο NHWC τα 4 points παρέχουν ήδη contiguous channel vectors. Υπολογίζουμε running max και index κατά την επεξεργασία τους, ώστε να μη διατηρούμε χωρίς ανάγκη όλα τα παλιά vectors live. Η σειρά επεξεργασίας/tie policy διατηρείται.

### Channel-block pipeline: έως τρεις τιμές, με LLC και VL έλεγχο

Πρώτο diagnostic set για NHWC conv2_2: **TK=16,32,64**. TK64 είναι η full-K περίπτωση ελέγχου. Το TK16 μόνο του έχει ήδη δοκιμαστεί χωρίς επιτυχία inner k· νέο πείραμα σημαίνει επιπλέον phase-before-ki guidance.

Για conv1_2 αντίστοιχα **TK=8,16,32**, επειδή το spatial working set ανά channel είναι τετραπλάσιο. Οι τιμές είναι αρχικοί schedule diagnostics και υποψήφιοι του μοντέλου, όχι τελικά TileMind cache tiles.

Το μελλοντικό LLC model και το πραγματικό generated band καθορίζουν ποιες τιμές θα κρατηθούν. Η δοκιμή μικρότερου TK έχει κόστος: ξαναδιάβασμα inputs ανά output-channel block, λιγότερο Conv reuse, μικρότερο VL/περισσότερα strips. Δεν υποθέτουμε ότι χωρητικότητα LLC συνεπάγεται ταχύτερο κώδικα.

## 8. Αριθμητική και backward contract

Πρώτη σύγκριση E0–E4 με κοινό strict contract:

- FP32 και αρχική σειρά Conv reduction ανά output.
- BN mean/variance order όπως η matching scalar αναφορά, χωρίς fast-math/reassociation/FMA προσθήκες.
- Biased batch variance για normalization, Bessel correction για running variance, momentum/epsilon όπως το reference.
- Παραγωγή raw O, R, Xnorm, Y, P, PoolIdx και όλων των παρατηρήσιμων statistics.
- Ακριβές PoolIdx 0..3, με priority **P0 > P2 > P1 > P3** σε ties.
- Αρχικοποίηση pool max από πραγματικό στοιχείο ή κατάλληλο αρνητικό sentinel, ποτέ από 0 μετά το BN.

Μετά κατασκευάζουμε, αν επιλεγεί, δεύτερη οικογένεια με επιτρεπόμενες reassociations/FMA, με το **ίδιο** numerical contract σε baseline και candidates. Καθορίζονται πριν την κατάταξη abs/rel/ULP όρια και συμπεριφορά σε μη πεπερασμένες τιμές. Δεν ρυθμίζονται εκ των υστέρων για να περάσει ένας ταχύτερος kernel.

Ακόμη και μικρό FP σφάλμα μπορεί να αλλάξει τον νικητή ενός near-tie window. Η tolerance στις P τιμές δεν αρκεί για ορθότητα training: ελέγχουμε τα indices και, όπου απαιτείται, τη διασπορά του gradient στο backward. Υποψήφιος που αλλάζει indices δεν περνά το αρχικό exact-index contract.

Consumer/lifetime στοιχεία από τη σημερινή πηγή:

- Το ReLU backward διαβάζει raw O μέσω `op->input`: δεν αφαιρείται στην πρώτη φάση.
- Το BN backward διαβάζει Xnorm/variance/gamma και gradients: διατηρούνται τα αναγκαία saved tensors/statistics.
- Το pool backward χρησιμοποιεί PoolIdx και gradients, όχι αναγκαστικά όλο το Y.
- Το forward `TRACE("bn2"/"bn4")` διαβάζει Y και το pooling έχει pointer στο Y. Άρα το Y δεν αφαιρείται με απλή υπόθεση ότι «δεν χρειάζεται backward».

Το P2 απαιτεί ρητή ενημέρωση consumers/debug mode, ξεχωριστό contract και end-to-end backward έλεγχο. Αρχικά συγκρίνουμε P0/P1 με Y διατηρημένο: έτσι το κέρδος από αποφυγή Y reload διαχωρίζεται από κατάργηση Y store.

## 9. LLC, TileMind, register budget και VL

Το schedule σταθεροποιείται πριν από το τελικό tiling. Διαφορετικό loop order ή buffer lifetime μπορεί να απαιτεί άλλο LLC model.

| Μέγεθος | conv1_2 | conv2_2 |
|---|---:|---:|
| N,C,K,H,W | 32,32,32,32,32 | 32,64,64,16,16 |
| Dense στοιχεία | 1.048.576 | 524.288 |
| D | 4MiB | 2MiB |
| Ένα channel R σε όλο το batch | 128KiB | 32KiB |
| Pool P | 1MiB | 512KiB |
| PoolIdx int32 | 1MiB | 512KiB |
| Valid-output Conv MACs | 301.989.888 | 301.989.888 |
| FLAT stream/valid ratio | 1088/1024=1,0625 | 288/256=1,125 |

Οι δύο convolutions έχουν ίδιο valid-output MAC count, αλλά διαφορετικά spatial/statistics working sets και διαφορετικό pooling width. Είναι χρήσιμο ζεύγος για έλεγχο γενίκευσης. Οι FLAT guard υπολογισμοί προστίθενται στην πραγματική εργασία και στον χρόνο.

Για conv2_2, R channel blocks TK16/32/64 είναι 0,5/1/2MiB μόνο για R. Για conv1_2, TK8/16/32 είναι 1/2/4MiB. Αυτά **δεν είναι** πλήρη footprints: προστίθενται inputs, weights, outputs και η ενεργή περιοχή κάθε φάσης.

Το phase-aware μοντέλο καταγράφει ανά φάση accesses, active byte boxes και δεδομένα που επιδιώκουμε να παραμείνουν για την επόμενη φάση. Η απλή `max(footprint_phase)` δεν εγγυάται cross-phase residency. Το άθροισμα όλων των πλήρων tensors επίσης δεν είναι υποχρεωτικά σωστή capacity απαίτηση. Η εκτίμηση και τα πραγματικά counters παραμένουν χωριστά.

Διαδικασία χωρίς tool patches:

1. Canonical SCoP και δηλωμένο partition.
2. Stock Pluto schedule, αυτόματο maxfuse ή ρητή `.fst/.precut` guidance όπου χρειάζεται.
3. Access/dependence/phase audit και σταθεροποίηση vector axes.
4. Δικός μας adapter με phase-aware LLC byte model → unchanged TileMind solver.
5. Stock Pluto `tile.sizes` στο πραγματικό band, με έλεγχο ποια entries εφαρμόστηκαν.
6. RVV lowering, register blocking και unrolling με χωριστά live ranges ανά φάση.

Το `.fst` ορίζει ομάδες statements· δεν εγγυάται inner axis ή κοινό outer kb. Το `.precut` μπορεί να ορίσει partial schedule. Χρησιμοποιούνται σε isolated cwd και οι statement IDs ανακατασκευάζονται από το συγκεκριμένο canonical SCoP. Δεν αντιγράφουμε παλιά IDs μετά από νέα statements/splits. Αυτές οι δυνατότητες είναι upstream, όπως τεκμηριώνει το [Pluto README](https://github.com/bondhugula/pluto/blob/master/README.md).

Το μοντέλο παραμένει σε LLC bytes, με ρητή πραγματική χωρητικότητα/επιλεγμένο budget και reserve. Δεν επαναφέρουμε αυθαίρετα sets/ways ή 7/8 reserve. Δεν αλλάζουμε cache tiles μόνο για να χωρέσει ένα unroll.

Για τον έλεγχο επίδρασης fusion χρησιμοποιούμε όπου είναι νόμιμο κοινά tiles/microkernels. Η τελική σύγκριση ταχύτερων υλοποιήσεων επιτρέπει διαφορετικά, δικαιολογημένα tiles ανά partition. Οι δύο συγκρίσεις αναφέρονται χωριστά, γιατί η δεύτερη περιλαμβάνει και tuning.

### LMUL και εκμετάλλευση VL

Για e32, `VLMAX=(VLEN/32)*LMUL`. Το actual VL περιορίζεται από το διαθέσιμο έργο/strip και τα runtime bounds.

- Αρχικά LMUL1/2 για τα νέα fused epilogues, εφόσον υποστηρίζονται και χωρούν οι απαιτούμενοι accumulators. LMUL4 ως τρίτος υποψήφιος όταν αυξάνει το χρήσιμο VL ή υπάρχει συγκεκριμένη ένδειξη οφέλους. Δεν μεταφέρουμε το υπάρχον m8 ως default για τετραπλό pool pipeline.
- BN spatial scans μπορούν να χρησιμοποιούν μεγαλύτερα strips από τα μικρά Conv/pool rows. Επιτρέπεται διαφορετικό LMUL ανά phase, με το κόστος αλλαγών `vtype` μέσα στο total.
- Στο NHWC conv2_2 το channel extent είναι 64. Στο NCHW pool το row extent είναι 8. Το ίδιο μεγάλο VLEN/LMUL μπορεί να έχει πολύ διαφορετική χρήση.
- Register audit ανά φάση: aligned LMUL groups, mask v0, accumulators, inputs, max/index, tail state, scalar pointers και τυχόν double buffers.
- Μετράμε actual VL distribution και χρήσιμα lanes από traces όπου υπάρχουν. Το `VL/VLMAX` περιγράφει κάλυψη register capacity, όχι μόνο του FPU utilization ή cycles.

Δεν αποκλείουμε μεγαλύτερο VLEN επειδή ένα μικρότερο είχε χαμηλή χρήση. Τα τέσσερα bitstreams της υπάρχουσας μελέτης ελέγχονται στο τελικό στάδιο.

## 10. Πειραματική σειρά με παραδοτέα και κριτήρια εξόδου

### Βήμα 0 — Πάγωμα της σύγκρισης

Πρώτο layer: **conv2_2**, N32,C=K64,H=W16, FP32, training BN και 2×2/stride2 pool. Τρία layouts με τα πραγματικά native input/weight contracts τους.

Παγώνουμε references/datasets, backward saved buffers, numerical family, timings και manifest. Προσθέτουμε SHA256 για source, checker/driver, configs, flags, compiler/runtime και binary. Το νέο audit είναι η αρχική πηγή ταυτότητας, όχι έλεγχος νέων kernels.

**Έξοδος:** σαφής E0 προδιαγραφή και candidate manifest, πριν από performance tuning.

### Βήμα 1 — Μικρός έλεγχος scheduling, πριν γραφτεί όλος ο backend

Προτεραιότητα νέων scalar probes:

1. NHWC `CR | BP`, με phase-specific inner k, χωρίς επανένωση των δύο bodies.
2. NCHW και direct FLAT maxfuse με περιορισμένη MAC order διόρθωση και δηλωμένα mean reductions.
3. NHWC guided `kb → phase → … → ki`, πρώτα TK32 και μετά TK16/64 μόνο αν περάσει το structural gate.
4. Νέα 2×2-window normalization traversal για άμεσο pool epilogue, με διατήρηση όλων των stores.

Ξεκινάμε με `--notile --nounrolljam` και ακριβώς καταγεγραμμένη πολιτική. Για ρητά καθορισμένη σειρά δεν αφήνουμε το intratile optimizer να την αλλάζει ανεξέλεγκτα. Τα pragmas παραμένουν διαγνωστικά.

CPU/wall/address-space όρια όπως στα προηγούμενα reports, με νέο directory ανά προσπάθεια. Ένα αποτυχημένο guided structure δεν οδηγεί αυτόματα σε αύξηση χρόνου ή δοκιμή όλων των policies. Καταγράφουμε το failure και συνεχίζουμε με τον επόμενο έγκυρο υποψήφιο.

**Έξοδος:** πραγματικό C, mappings logical axes, πλήρεις reductions πριν από epilogues και native/bounds PASS για κάθε νέο schedule. Εδώ αποκλείονται structural failures πριν ξοδευτεί χρόνος FPGA.

### Βήμα 2 — Κοινά RVV primitives και σωστό baseline

Πρώτα NCHW conv2_2: διαθέτει φυσικό spatial BN και ήδη αντίστοιχα network primitives. Μετά NHWC channel-lane BN και direct FLAT adapter.

Παράγουμε C0/C1, B0 και P0/P1 με μικρό, ρητό register budget. Ελέγχουμε tails, assembly/clobbers, linked binaries και Spike. Verilator στοχευμένα αν προκύψει ζήτημα Ara instructions/memory behavior. Δεν απαιτείται εξαντλητική προσομοίωση όλων των tuning variants πριν υπάρξει σωστή βάση.

**Έξοδος:** E0 και E2 σωστά σε πραγματικό RVV για τα τρία layouts. Κανένα performance claim από host pragmas ή scalar PASS.

### Βήμα 3 — Τα E1, E3, E4 με μία αλλαγή κάθε φορά

Προσθέτουμε ReLU epilogue, Conv/mean epilogue, τέλος ολοκληρωμένο block pipeline. Επαναχρησιμοποιούμε ίδια αριθμητική primitives και ίδια normalization/pool λογική.

Για κάθε candidate αποθηκεύουμε ποιες αναγνώσεις αφαιρέθηκαν στο πραγματικό assembly, ποιες φάσεις μοιράζονται prefix και ποιο register blocking άλλαξε.

Πριν από το FPGA screening ολοκληρώνουμε το phase-aware LLC model για τα επιλεγμένα schedules και εφαρμόζουμε τα επαληθευμένα stock Pluto tiles. Αν χρειαστεί η πρώτη RVV correctness έκδοση να είναι untiled, αυτή είναι prototype· οι τελικοί tiled candidates ξαναπερνούν RVV/assembly validation πριν μετρηθούν. Δεν μεταφέρουμε Conv-only tiles στο fused πρόγραμμα χωρίς νέο footprint/band έλεγχο.

**Έξοδος:** έως **5 E-candidates × 3 layouts = 15** σωστά complete-block RVV candidates για το πρώτο bitstream. Αν ένα E3/E4 δεν περνά το structural/numerical gate, καταγράφεται ως μη έτοιμο και δεν «αντικαθίσταται» από scalar εκδοχή στην κατάταξη.

### Βήμα 4 — Πρώτο FPGA screening

Αρχικό screening σε **L2_V1024**, ένα από τα υφιστάμενα bitstreams, ως μέση αφετηρία και όχι επειδή προβλέπεται νικητής. Χρησιμοποιούμε το διαθέσιμο επαληθευμένο bitstream και το υφιστάμενο controller locking, χωρίς παράλληλους board workers.

Πρώτα E0/E2 για να επιβεβαιωθεί το measurement contract, έπειτα E1/E3/E4. Κάθε executable περιέχει έναν υποψήφιο ολόκληρου block. Η χωριστή εκτέλεση C/R/B/P του E0 παραμένει μέσα στο ίδιο timed block.

Αρχική σάρωση: έως 15 complete-block timings. Οι δύο καλύτεροι ανά layout και το E0 παίρνουν 5 ανεξάρτητα reset/load repeats, με ίδια PL policy και interleaved σειρά. Κρατάμε όλες τις τιμές, median/min/max και τυχόν instability. Τα 5 repeats είναι πρόταση για τη νέα fusion μελέτη, όχι ισχυρισμός για τα παλιά singles.

**Έξοδος:** απόφαση αν το κέρδος έρχεται από CR, BP, mean locality ή αν το block fusion επιβραδύνει τη convolution.

### Βήμα 5 — Περιορισμένο tuning των επικρατέστερων

Μόνο στις 1–2 καλύτερες οικογένειες ανά layout:

- Έως 3 channel-block επιλογές, όπου υπάρχει block pipeline.
- Έως 2 pool load mappings για NCHW/FLAT.
- B0 έναντι B1 και προαιρετικό B2, αφού οριστεί η νέα numerical family.
- Μικρότερο valid register block έναντι μεγαλύτερου χωρίς spills· double buffering μόνο αν δείχνουν όφελος οι μετρήσεις.
- Εναλλακτικό phase LMUL όταν αυξάνει χρήσιμο strip ή μειώνει σημαντικά pressure.

Αλλάζουμε μία κατηγορία κάθε φορά και μετά μετράμε τον καλύτερο συνδυασμό. Οι απομονωμένες βελτιώσεις δεν θεωρούνται υποχρεωτικά αθροιστικές.

### Βήμα 6 — Γενίκευση

Οι δύο καλύτερες οικογένειες ανά layout και το E0 περνούν σε:

- conv1_2, όπου πλέον χρειάζεται νέα επαλήθευση pooling· τα παλιά pooling PASS αφορούν μόνο conv2_2.
- Τα τέσσερα bitstreams της μελέτης: L4_V512, L2_V1024, L4_V2048, L2_V4096.

Αρχικό ανώτατο πλάνο επέκτασης: 3 families × 3 layouts × 2 layers × 4 bitstreams = **72 case/architecture combinations**, που περιλαμβάνουν τις ήδη μετρημένες συμβατές περιπτώσεις. Δεν είναι 72 υποχρεωτικά νέα compilations ούτε περιλαμβάνει τα repeats. Δεν αποκλείεται μεγαλύτερο VLEN από προηγούμενη χαμηλή χρήση.

**Έξοδος:** νικητής ανά layer/layout/bitstream, και κανόνας επιλογής αν προκύπτει σταθερό μοτίβο. Δεν απαιτείται ένας καθολικός νικητής.

### Βήμα 7 — Production buffers και δίκτυο

Εφόσον δικαιολογείται από τα cycles, δοκιμάζουμε P2 χωρίς Y store και ενδεχόμενες άλλες lifetime αλλαγές. Ελέγχουμε forward, saved state, pool backward, BN backward και ReLU backward για κοινό deterministic upstream gradient.

Μετά ελέγχουμε το block μέσα στο πραγματικό δίκτυο, με dropout μετά το pool και την ίδια training λειτουργία. Τα layer benchmarks υποθέτουν ήδη native input layout· οποιαδήποτε πραγματική μετατροπή μεταξύ blocks πρέπει να συμπεριληφθεί σε end-to-end σύγκριση δικτύου.

## 11. Τι ακριβώς μετράμε

### Κύρια μέτρηση

```text
T_block = padding/required preparation
        + Conv + ReLU
        + mean + variance + invstd/EMA
        + normalization/Xnorm
        + pool + argmax
        + required dense production/transformations
```

Η αρχικοποίηση accumulators/statistics που χρειάζεται ο αλγόριθμος είναι μέσα στο timer. Dataset initialization, poison, reference checking, loading/logging μένουν έξω. Δεν προσθέτουμε άχρηστο FLAT compaction σε candidate που νόμιμα καταναλώνει valid stream positions απευθείας, αλλά διατηρούμε όλα τα απαιτούμενα παρατηρήσιμα outputs.

Η fusion μελέτη **επεκτείνει** το παλιό Conv-only timing scope ώστε να περιλαμβάνει R/B/P. Οι ιστορικοί Conv-only χρόνοι δεν μπαίνουν απευθείας στον παρονομαστή ως complete-block baseline.

`speedup(Ei)=T_E0/T_Ei`, στο ίδιο layer/layout/bitstream/dataset/contract.

### Διαγνωστικές μετρήσεις

| Μετρική | Γιατί χρειάζεται | Πώς διαβάζεται |
|---|---|---|
| T_Conv/CR | Μπορεί το μεγαλύτερο fusion να χαλάει τον κυρίαρχο MAC | Separate diagnostic build ή κατάλληλη instrumentation |
| T_mean, T_var | Reduction latency και κόστος reassociation | Με την ίδια numerical family |
| T_invstd/EMA | Εντοπισμός επαναλαμβανόμενου sqrt/div ή scalar bottleneck | Καταγραφή πραγματικού πλήθους υπολογισμών |
| T_norm/pool | Όφελος register epilogue και load mapping | P0/P1, ίδιο Y contract |
| T_prepare/dense | Αποφυγή τεχνητού πλεονεκτήματος από scope | Μέρος του total |
| Instret/vsetvli | Strip overhead/επιπλέον control | Μόνο αν είναι διαθέσιμα με αξιόπιστη ανάγνωση |
| Vector/scalar spills, code size | Εξήγηση regressions | Assembly audit και runtime στοιχεία όπου υπάρχουν |
| VL distribution/useful lanes | Αν ο axis/LMUL ταιριάζει στο shape | Trace/profiling build, όχι υπόθεση από pragma |
| LLC misses/refills, AXI/DRAM bytes, stalls | Έλεγχος locality/traffic υπόθεσης | Μόνο counters που όντως εκθέτει το bitstream |
| bad count, max error, index mismatches | Αποκλεισμός λανθασμένων speedups | Ανά ολοκληρωμένο run |

Counters που δεν υποστηρίζονται καταγράφονται ως μη διαθέσιμα. Δεν αλλάζουμε RTL/bitstream μόνο για το πρώτο screening. Το αναλυτικό traffic model δεν παρουσιάζεται ως hardware μέτρηση.

Οι λεπτομερείς phase timers έχουν overhead και μπορούν να αλλάξουν τη συμπεριφορά. Η κύρια κατάταξη προκύπτει από uninstrumented whole-block binary με έναν κοινό timer. Το άθροισμα diagnostic phase χρόνων δεν υποκαθιστά το T_block ούτε υποθέτει ανεξαρτησία όταν οι φάσεις είναι fused.

Μετράμε και το ποσοστό post-Conv χρόνου. Αν το Conv είναι p του baseline, το θεωρητικό όριο από δωρεάν υπόλοιπες φάσεις, με αμετάβλητο Conv, είναι `1/p`. Π.χ. p=0,95 δίνει έως 1,053×. Πρόκειται για υπό όρους Amdahl estimate, όχι πρόβλεψη της σημερινής επίδοσης. Fusion που αλλάζει Conv locality μπορεί να ξεπεράσει ή να χάσει αυτό το απλό σενάριο.

## 12. Validation και FPGA protocol

Για κάθε νέο scalar transformation:

- Matching source/checker hashes, sentinel initialization και ανεξάρτητο oracle.
- Sign-sensitive Conv cases που αποκαλύπτουν ReLU σε partial sums.
- Μη ομοιόμορφα και zero/constant BN cases, μεγάλο mean με μικρή variance, gamma θετικό/αρνητικό/μηδενικό.
- Αρνητικά pooling windows, tied/near-tied maxima και ακριβής priority P0/P2/P1/P3.
- Guard sentinels FLAT, row boundaries, διαφορετικά tail VL και μικρές diagnostic shapes όπου είναι εφικτό.
- Όλα τα O/R/Xnorm/Y/P/PoolIdx/statistics, όχι μόνο το τελικό P.

Για νέα RVV υλοποίηση προστίθενται assembly/register/clobber/tail audit και simulator correctness. Η πραγματική pool forward/backward tie διαδρομή ελέγχεται με μη ομοιόμορφο upstream gradient, ώστε λάθος index να μην καλύπτεται από ίσα gradients.

Στο FPGA διατηρούμε τις αποφάσεις του [FAIR_MEASUREMENTS.md](conv/FAIR_MEASUREMENTS.md): ένας complete-block candidate ανά executable, κανονικό reset/load πριν από κάθε εκτέλεση, ίδιο PL μεταξύ επιτυχημένων runs ίδιου bitstream, υπάρχον startup/exit flush και κοινός fence/cycle timer. Δεν εισάγουμε επιπλέον warm-up ή artificial cache flush μόνο για έναν υποψήφιο.

Η παλιά single-sweep policy είναι 8s για **ολόκληρο executable**, με fresh PL και ένα retry μετά από timeout. Πριν συνδεθεί ο νέος driver ελέγχουμε αν το μεγαλύτερο training block μαζί με validation χωρά σε αυτό το contract. Δεν αυξάνουμε σιωπηλά το όριο ούτε ερμηνεύουμε timeout ως numerical failure. Αν χρειαστεί διαφορετικό όριο, ορίζεται και καταγράφεται ενιαία για όλη τη νέα suite πριν από τη σύγκριση.

Κρατάμε χωριστά PASS, numerical failure, trap, timeout και infrastructure error, μαζί με source/binary/bitstream identity και raw logs. Το retry δεν σβήνει το αρχικό failure. Η εκτέλεση ακολουθεί το shared FPGA controller lock και δεν παρεμβάλλεται σε άλλον ενεργό worker.

## 13. Πότε αλλάζουμε κατεύθυνση

| Εύρημα | Επόμενη ενέργεια |
|---|---|
| E2 κερδίζει σταθερά και E4 χάνει σε T_Conv | Κρατάμε `CR | BP`, αποφεύγουμε το channel pipeline για εκείνη την περίπτωση |
| E3/E4 κερδίζουν και μειώνουν R traffic χωρίς MAC regression | Συνεχίζουμε channel/block fusion tuning |
| P1 μικρό όφελος και υψηλό permutation/pressure κόστος | Κρατάμε χωριστό pool ή απλούστερο stride-2 epilogue |
| Guided NHWC διατηρεί inner ki αλλά μικρό TK μειώνει VL/reuse | Αυξάνουμε TK όπου επιτρέπει το LLC model, συγκρίνουμε full K |
| BN dominates και ordered reductions είναι αργές | Ξεχωριστή B1/B2 numerical family με προκαθορισμένο contract |
| Κέρδος εντός run-to-run διασποράς | Δεν ανακηρύσσουμε νικητή· πρόσθετα interleaved repeats ή ισοπαλία |
| Η ReLU epilogue παρουσιάζει regression | Ενεργοποιούμε `C|RB|P`, `C|R|BP`, `C|RBP` για isolation |
| Scalar fusion απαιτεί συνεχώς μεγάλα generated roundtrips | Canonical inputs και περιορισμένη upstream schedule guidance |

Δεν χρειάζεται καθολικό optimum για να προχωρήσουμε. Χρειαζόμαστε μία επαληθευμένη καλή υλοποίηση ανά πραγματική περίπτωση και στοιχεία που εξηγούν πότε αξίζει κάθε fusion boundary.

## 14. Συγκεκριμένη αρχική λίστα εργασιών

1. Manifest conv2_2 για NCHW/NHWC/FLAT, με strict contract, αποθηκευμένα buffers και complete-block timer.
2. Επιθεώρηση/επαναχρησιμοποίηση των υπαρχόντων e32 ReLU/BN/pool primitives σε νέο isolated harness· καμία υπόθεση νέου PASS από την ύπαρξη source.
3. Σωστά B0/P0 και E0, μετά C1/P1 και E2, πρώτα NCHW, έπειτα NHWC/direct FLAT.
4. Μικρό NHWC `.precut` diagnostic για `kb → phase → … → ki`, αρχικά TK32, με canonical input και πλήρη scalar/bounds validation.
5. C2 και channel pipeline E3/E4 μόνο μετά από έλεγχο MAC order/register lifetimes· πραγματικό norm/pool register epilogue.
6. Phase-aware LLC adapter και stock Pluto tiles για τα σταθερά schedules, με επιβεβαιωμένη band mapping.
7. RVV correctness/assembly και 15 ή λιγότεροι έγκυροι complete-block candidates για L2_V1024 screening.
8. Περιορισμένο tuning, έπειτα conv1_2 και τα τέσσερα bitstreams· production Y elimination τελευταία.

Η εκτίμηση ότι το `Conv+ReLU | BN+Pool` είναι η καλύτερη πρώτη επένδυση είναι σχεδιαστική πρόταση. Το ενιαίο channel/block pipeline παραμένει ισχυρός υποψήφιος, κυρίως όταν βελτιώνει R locality χωρίς να περιορίζει τον φυσικό vector axis και το Conv reuse. Κανένα από τα δύο δεν έχει ακόμη αναδειχθεί νικητής στο FPGA.
