> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# MiniVGGNet: forward fusion, vectorization, tiling και register blocking

**Για παράδοση σε νέο agent διάβασε πρώτα το [αναλυτικό handoff της 2026-11-16](FUSION_HANDOFF_20261116.md).** Συγκεντρώνει τις αποφάσεις και όλα τα πειράματα μέχρι BN/pooling, διακρίνει ιστορικές εγγραφές από σημερινά verified sources και περιέχει νέο source-hash audit. Το παρόν παραμένει το θεματικό/χρονικό report με τις λεπτομέρειες των προηγούμενων σταδίων.

Κατάσταση στις 2026-11-16. Ενιαία καταγραφή της συζήτησης και των πειραμάτων για **forward → ReLU → training batch normalization**, με διάκριση ανάμεσα σε επαληθευμένα αποτελέσματα, συμπεράσματα από τον κώδικα και εκκρεμή υλοποίηση.

**Νεότερη δοκιμή pooling στο conv2_2:** ενιαίο maxfuse conv+ReLU+BN+pool για NCHW/FLAT, ενώ στο NHWC μόνο BN+pool μετά από ανεξάρτητο conv+ReLU. Η επανεισαγωγή των προηγούμενων generated bodies έφτασε τα όρια CPU χωρίς C. Με canonical scalar input και συμπαγές pooling παράχθηκαν **3/3 outputs με native bitwise/bounds PASS**, μαζί με ακριβή argmax/ties. Το FLAT κάνει pooling σε odd y/x μέσα στο normalization· NCHW/NHWC δίνουν delayed κοινό spatial schedule. Διατηρούνται Y stores/reads· κανένα output δεν έχει pooling pragma ή έτοιμο RVV lowering. [Τελικά C και πλήρης αναφορά](../experiments/fusion/pooling_20261116/README.md).

**Τρεις συγκεντρωμένες scalar εκδοχές NHWC conv2_2:** ενιαίο maxfuse, ανεξάρτητο maxfuse conv+ReLU και BN στο ίδιο αρχείο, και ενιαίο typedfuse. Τα δύο ενιαία C είναι ακριβή αντίγραφα των προηγούμενων ελεγμένων outputs. Η νέα χωριστή σύνθεση πέρασε native bitwise/bounds checks σε τρία datasets στον coroni. Δεν εφαρμόστηκε επιπλέον vector-order πέρασμα, tiling ή RVV generation. [Τρία C, διαφορές και validation provenance](../conv/minivggnet/conv2_2/fwd_relu_bn/NHWC/fusion_versions_20261115/README.md).

**Κοινό διαγνωστικό TK=16 στο NHWC conv1_2, χωρίς TileMind:** χωριστοί kb loops σε convolution/ReLU και BN συγχωνεύονται αυτόματα από maxfuse, αλλά μαζί συγχωνεύεται εξωτερικά και το k: `kb → k → φάσεις`. Δεν αποκτά MAC channel pragma. Το επόμενο notile vector pass διατηρεί αυτή τη δομή· το envelope pass επιλέγει το block coordinate για μετακίνηση και καταλήγει σε k-outer C χωρίς pragmas. **Blocked input + τρία outputs: 4/4 native bitwise/bounds PASS.** Το ίδιο TK δεν αρκεί για το επιθυμητό `kb → φάσεις → ... → k`. [Αναφορά, input και outputs](../experiments/fusion/shared_channel_tile_20261115/README.md).

**Ξεχωριστό fusion και vector-order πέρασμα, απλός και tiled NHWC conv1_2:** maxfuse με `--noprevector --nointratileopt` κρατά κοινό εξωτερικό k. Το επόμενο `--identity --notile --intratileopt --prevector` δεν φέρνει το k εσωτερικά στον MAC. Με envelope `--tile` ο MAC/ReLU/BN αποκτούν contiguous k pragmas, αλλά διανέμεται το κοινό εξωτερικό k και χωρίζονται περισσότερο οι φάσεις. Τα προϋπάρχοντα N=16,Y=8 tiles διατηρούνται στην tiled εκδοχή. **6/6 νέα native bitwise PASS με bounds checks, όχι FPGA/RVV.** Άρα δεν επαληθεύτηκε ταυτόχρονη διατήρηση του αρχικού maxfusion και του επιθυμητού NHWC vector order. [Αναφορά και έξι C outputs](../experiments/fusion/fusion_then_vector_20261115/README.md).

**Νεότερο πείραμα σειράς σταδίων:** στο NHWC conv1_2 δοκιμάστηκε πραγματικά fused scalar forward+ReLU → υπάρχον Pluto/TileMind/Pluto flow → προσθήκη BN → maxfuse. TileMind Optimal: n=16,y=8,x=32,k=32,r=3, footprint 1.781.888 bytes πριν από το BN. Η τελική fusion διατηρεί N/Y tile bounds αλλά μετακινεί πάλι το k εξωτερικά και δεν δίνει contiguous channel-vectorized MAC. **4/4 νέα native PASS**. Δεν έχει επαληθευτεί LLC footprint του τελικού BN schedule. [Αναφορά, κανονικοποίηση και κώδικες](../experiments/fusion/tiling_before_bn_20261115/README.md).

**Νεότερη σύγκριση NHWC πρώτων fusion outputs:** smart παράγει C και στα δύο layers, αλλά χωρίς MAC/ReLU pragmas· typed παράγει μόνο το conv2_2, με ReLU στο k αλλά MAC χωρίς pragma και normalization σε strided x· hybrid αποτυγχάνει και στα δύο με DFP assertion. Τα τρία παραγόμενα C πέρασαν native/bounds checks. Δεν έγινε δεύτερο Pluto πέρασμα. [Αναφορά NHWC](../experiments/fusion/nhwc_policy_20261115/README.md).

**Τελική κατεύθυνση μετά τη σύγκριση:** κρατάμε ως βάση το αυτόματο **maxfuse**, διορθώνουμε στοχευμένα τη θέση του spatial output axis στη convolution και **δεν απαιτούμε scalar loop fission της ReLU από το BN mean sum**. Ο χειρισμός της κοινής ReLU/reduction μεταφέρεται στο μελλοντικό RVV vectorization. Τα .precut/.fst παρακάτω παραμένουν ελεγμένα πειράματα σύγκρισης, όχι η επιλεγμένη τελική αντικατάσταση του maxfuse. Η ελάχιστα προσαρμοσμένη έκδοση και το fused RVV lowering **δεν έχουν ακόμη παραχθεί/ελεγχθεί**. Βλ. την ενότητα 3Β.

**Νεότερο guided NCHW αποτέλεσμα:** στο conv1_2, stock maxfuse με δικό μας ρητό `.precut` schedule κρατά κοινό εξωτερικό k και κοινά n,y για forward/ReLU/mean sum, με contiguous width pragmas για MAC/ReLU/normalization. Ελεγχόμενο `.fst` τεσσάρων ομάδων δίνει επίσης σωστά width pragmas, αλλά χωρίζει το BN. **2/2 νέα native PASS με bounds sanitizer.** Πρόκειται για καθοδήγηση schedule/grouping, όχι αυτόματη ανακάλυψη ή έτοιμο RVV kernel. [Αναφορά και κώδικες](../experiments/fusion/nchw_guided_20261115/README.md).

**Νεότερη σύγκριση πολιτικών:** στα direct FLAT+BN, `smartfuse` και `nofuse` δίνουν πλέον innermost stream MAC axis και stock pragma και στα δύο layers, με λιγότερο fusion. Οι αντίστοιχες παρατηρήσεις περί εκκρεμούς MAC παρακάτω αφορούν το `maxfuse` baseline. Βλ. [σύγκριση πολιτικών και 8/8 νέα PASS](../experiments/fusion/fusion_policy_20261115/README.md). Δεν έχει επιλεγεί νικητής από FPGA μετρήσεις.

**Συνέχεια με NCHW πρώτα:** ελέγχθηκαν typed/hybrid και smart στα ίδια NCHW inputs. Τα typed/hybrid αποτυγχάνουν στο conv1_2· στο conv2_2 τα πρώτα outputs περνούν native checks αλλά αποτυγχάνει το επόμενο tiling pass. Το smart δίνει contiguous MAC width axis, αλλά μετά το vector pass η fused ReLU+mean χρησιμοποιεί strided channel axis. Δεν έχει ολοκληρωθεί το επιθυμητό width-vectorized pipeline. [Αναλυτική αναφορά και 6 νέα native PASS](../experiments/fusion/nchw_policy_20261115/README.md).

## 1. Πεδίο και βασικές αποφάσεις

- Layers: **FC1, conv1_2, conv2_2**. Οι συγκεκριμένες fusion δοκιμές δεν αφορούν FC2 ή conv1_1/conv2_1.
- FP32, batch **32**. Convolution stride 1, kernel 3×3, pad 1, με ήδη padded input.
- Layouts convolution: NCHW, NHWC, FLAT. Στο FC1 χρησιμοποιείται matrix `[batch][feature]`.
- Η σειρά που εξετάζουμε είναι **forward → ReLU → BN**, σύμφωνα με τη συγκεκριμένη συνδεσμολογία του project. Δεν ανταλλάξαμε ReLU και BN: αυτή η ανταλλαγή αλλάζει τη συνάρτηση.
- Θέλουμε stock Pluto, προτίμηση σε `--maxfuse`, χωρίς patches στα εργαλεία. Τα νέα scripts παράγουν/προσαρμόζουν εισόδους και ελέγχουν outputs.
- Οι έως τώρα δοκιμές είναι **scalar C transformations και native verification**. Δεν έχουν παραχθεί fused RVV unrolls, measurement binaries ή FPGA αποτελέσματα για αυτές τις εκδοχές.
- Το tiling της LLC και το register blocking είναι διαφορετικά στάδια. Δεν αλλάζουμε cache tiles απλώς για να χωρέσει ένα unroll.

## 2. Τι σημαίνει κάθε στάδιο

| Έννοια | Τι επιτυγχάνει | Τι δεν αποδεικνύει από μόνη της |
|---|---|---|
| Fusion | Statements μοιράζονται εξωτερικούς βρόχους και εκτελούνται πιο κοντά | Ότι όλες οι φάσεις έγιναν ένα εσωτερικό loop ή ότι αφαιρέθηκαν οι ενδιάμεσοι πίνακες |
| Vector loop order | Ο επιθυμητός ανεξάρτητος άξονας βρίσκεται εσωτερικά | Ότι εκδόθηκαν RVV εντολές |
| Vector pragma | Το Pluto σημείωσε έναν loop ως vectorizable | Ότι vectorized ο MAC, ότι έχει contiguous accesses ή ότι ο compiler αξιοποίησε την υπόδειξη |
| Cache tiling | Περιορίζει το working set σύμφωνα με το byte budget | Ότι οι accumulators μένουν σε vector registers |
| RVV register blocking/unroll | Κατανέμει accumulators/temporaries στα 32 architectural vector registers, με το επιλεγμένο LMUL | Ότι το συνολικό fused working set χωρά στην LLC |

Στα παραγόμενα C διατηρούνται χωριστά:

- `O`: preactivation μετά από bias και ολοκληρωμένη reduction.
- `R`: ReLU output και είσοδος του BN.
- `Xnorm`: normalized τιμές που αποθηκεύονται για το backward contract.
- `Y`: τελικό BN output.

Δεν έχει εφαρμοστεί memory-lifetime optimization που να συγχωνεύει ή να καταργεί αυτούς τους buffers. Η μελλοντική εφαρμογή ReLU πάνω στους ολοκληρωμένους RVV accumulators ως epilogue είναι στόχος, όχι ήδη υλοποιημένο χαρακτηριστικό των scalar prototypes.

## 3. Η σταδιακή διαδικασία που συζητήσαμε και δοκιμάσαμε

1. Forward και ReLU στο ίδιο SCoP, με σωστή εξάρτηση ώστε η ReLU να ακολουθεί ολόκληρη τη reduction.
2. Stock Pluto maxfusion.
3. Έλεγχος και προετοιμασία της σειράς για vectorization του forward+ReLU.
4. Προσθήκη BN στο **πραγματικό παραγόμενο output** του προηγούμενου σταδίου.
5. Νέο maxfusion και νέος έλεγχος της σειράς, των pragmas και της αριθμητικής.
6. Αφού οριστικοποιηθούν schedule και buffers: footprint, TileMind/cache tiles, stock Pluto tiling, και στη συνέχεια RVV generation/unrolling.

Το πρώτο maxfusion χρησιμοποίησε:

```text
--pet --maxfuse --notile --prevector --noparallel --nounrolljam --debug
```

Στις νεότερες BN/FLAT δοκιμές προστέθηκε και `--lastwriter`. Η ακριβής εντολή κάθε εκτέλεσης υπάρχει στο αντίστοιχο `command.json`.

Το πρόσθετο πέρασμα για vector order χρησιμοποίησε:

```text
--pet --lastwriter --tile --identity --intratileopt --prevector
--noparallel --nodiamond-tile --nounrolljam --debug
```

Στο `tile.sizes` δόθηκε envelope **1048576**, μεγαλύτερο από τα συγκεκριμένα domains. Έτσι ενεργοποιήθηκε το stock intra-tile optimization χωρίς πραγματικό cache blocking σε αυτές τις δοκιμές. **Δεν επιλέχθηκαν αυτά τα μεγέθη από TileMind/LLC.** Δεν αποτελούν γενική ρύθμιση για οποιοδήποτε kernel.

Το `--identity` παραλείπει την κύρια αναζήτηση affine scheduling, αλλά το `--intratileopt` εξακολουθεί να επιτρέπει αναδιάταξη. Το `--maxfuse` σε επόμενο πέρασμα **δεν κλειδώνει τη σειρά** που βρέθηκε νωρίτερα: μπορεί να την αλλάξει ξανά. Ούτε το `--prevector` εγγυάται από μόνο του σωστό εσωτερικό vector axis.

Υπάρχουν affine/skewed reduction coordinates στα fusion outputs. Δεν έχουμε ακόμη επαληθεύσει ότι ο υπάρχων TileMind adapter και οι RVV unroll parsers δέχονται αυτούς τους fused, πολυφασικούς κώδικες. Δεν παρουσιάζεται αυτή η συμβατότητα ως λυμένη.

## 3Α. Το πρόβλημα του maxfuse και τι ακριβώς διορθώσαμε με .precut

### Η σωστή και η ανακριβής διατύπωση

**Σωστή διατύπωση:** το αυτόματο maxfuse μας έδωσε χρήσιμο κοινό εξωτερικό fusion, αλλά όχι τον επιθυμητό εσωτερικό vector axis για όλες τις φάσεις. Με το .precut διατηρήσαμε την επιθυμητή ιδέα του channel pipeline, δηλώσαμε εμείς τη σειρά των loops και τον διαχωρισμό/συνδυασμό φάσεων, και το stock Pluto παρήγαγε C με τα επιθυμητά width pragmas.

**Δεν έγινε:** να αντιγράψουμε ακριβώς και μόνο το fusion του maxfuse σε ένα αρχείο, αφήνοντας μετά το Pluto να βρει αυτόματα τη σωστή σειρά για vectorization. Η σειρά των εσωτερικών loops περιλαμβανόταν ρητά στη δική μας καθοδήγηση. Επιπλέον, άλλαξε μέρος του fusion/fission σε σχέση με το αρχικό output.

Η ακόλουθη σύγκριση αφορά ειδικά το **NCHW conv1_2 forward+ReLU+training BN**. Δεν ταυτίζεται με την προηγούμενη FLAT διάγνωση της heuristic.

### Το αρχικό maxfuse output

Στο [αυτόματο maxfuse C](../conv/minivggnet/conv1_2/fwd_relu_bn/NCHW/pluto_fusion_20261115/from_vector_relu/out.c), όλες οι φάσεις βρίσκονται μέσα σε κοινό εξωτερικό k. Αυτό ήταν χρήσιμο: δεν περιμένει να παραχθούν όλα τα κανάλια πριν ξεκινήσει τα στατιστικά του πρώτου.

Σχηματικά όμως η δομή ήταν:

```text
for k:
    initialize sum/sqsum
    for n,y,x: bias
    for n,y,c,x,affine_r,affine_s: MAC
    for n,y,x:
        ReLU
        mean sum
    complete mean
    for n,y,x: variance sum
    complete variance
    normalization / EMA
```

Δύο διαφορετικά ζητήματα εμποδίζουν τον επιθυμητό vector χειρισμό:

1. Ο MAC έχει reductions εσωτερικότερα από το x. Για το συγκεκριμένο statement το x υπολογίζει ανεξάρτητα outputs, αλλά η αυτόματη επιλογή δεν το έκανε innermost και δεν έβαλε MAC pragma.
2. Το ίδιο x loop της ReLU περιέχει και `bn_sum[k] += R[...]`. Αυτός ο συνδυασμός έχει reduction εξάρτηση και δεν πρέπει απλώς να σημειωθεί με ivdep ως ανεξάρτητος width loop.

Το ότι δεν πήραμε τη ζητούμενη σειρά δεν σημαίνει ότι η convolution απαγορεύεται να vectorize ή ότι όλο το BN πρέπει υποχρεωτικά να μείνει έξω από τον κοινό channel loop. Επίσης δεν έχει αποδειχθεί ότι το αρχικό maxfuse output είναι καθολικά μέγιστο fusion ή βέλτιστο scheduling.

### Το .precut output: τι κρατήσαμε και τι αλλάξαμε

Στο [guided C](../experiments/fusion/nchw_guided_20261115/conv1_2/precut/out.c) κρατήσαμε το κοινό k, αλλά ζητήσαμε επιπλέον:

```text
for k:
    initialize sum/sqsum
    for n:
        for y:
            vector x: bias
            for c,affine_r,affine_s:
                vector x: MAC
            vector x: ReLU
            reduction x: mean sum
    complete mean
    for n,y,x: variance sum
    complete variance / EMA
    for n:
        invstd
        for y:
            vector x: Xnorm και Y
```

| Χαρακτηριστικό | Αυτόματο maxfuse | Η δοκιμή με .precut |
|---|---|---|
| Κοινό εξωτερικό k όλων των φάσεων | Ναι | Διατηρείται |
| Bias/MAC/ReLU/mean μέσα στα ίδια n,y | Όχι, διαφορετικά περάσματα μέσα στο k | Ναι, ολοκληρώνονται ανά γραμμή |
| Σειρά MAC reductions/output | c → x → affine_r → affine_s | c → affine_r → affine_s → x |
| ReLU και mean στο ίδιο x loop | Ναι | Χωρίστηκαν σε δύο x loops |
| MAC/ReLU width pragmas | Όχι | Ναι, από το Pluto |
| Normalization width pragma | Ναι | Ναι |
| BN mean/variance ως RVV reductions | Δεν υλοποιήθηκαν | Δεν υλοποιήθηκαν |

Άρα δεν κάναμε μόνο interchange στον MAC. Κάναμε και περισσότερο κοινό n,y fusion για τις πρώτες φάσεις, καθώς και fission της ReLU από το mean sum, ώστε να μη χαθεί η ανεξαρτησία του ReLU width loop.

Το [δικό μας script](../experiments/fusion/nchw_guided_20261115/run.py) παράγει 11 schedule coordinates για κάθε ένα από τα 14 statements. Είναι ρητός σκελετός schedule· δεν είναι νέα αυτόματη heuristic. Το [.precut](../experiments/fusion/nchw_guided_20261115/conv1_2/precut/.precut) μεταφέρει αυτή την καθοδήγηση μέσω upstream interface. Χρησιμοποιήθηκαν `--maxfuse --notile --prevector --nointratileopt --nounrolljam`, ώστε να μη γίνει νέα intra-tile επιλογή πάνω στη δηλωμένη σειρά. Το Pluto παρήγαγε το C και τα pragmas, τα οποία δεν γράφτηκαν χειροκίνητα.

### Οι εναλλακτικές που ελέγχθηκαν

| Δοκιμή | Τι μάθαμε |
|---|---|
| Maxfuse χωρίς καθοδήγηση | Χρήσιμο κοινό εξωτερικό fusion, αλλά όχι επιθυμητό width MAC/ReLU στα συγκεκριμένα NCHW+BN outputs |
| Smartfuse | Λιγότερο fusion. Στο NCHW ο MAC γίνεται width-vectorizable, αλλά η fused ReLU+mean μπορεί να επιλέξει strided channel axis· στο direct FLAT διατηρείται ξεχωριστή vector ReLU |
| Nofuse, direct FLAT | Δίνει MAC/ReLU vector loops, αλλά με περισσότερα χωριστά περάσματα |
| Typed/hybrid στο GLPK build | Conv1_2: DFP assertion. Conv2_2: αριθμητικά σωστά πρώτα outputs με width MAC/ReLU, αλλά BN σε χωριστές ομάδες. Η αποτυχία του μεταγενέστερου probe δεν ακυρώνει τα σωστά πρώτα outputs |
| .fst τεσσάρων ομάδων στο conv1_2 | Καθορίσαμε μόνο grouping. Το Pluto βρήκε width MAC/ReLU, αλλά το BN παραμένει μετά το forward σε χωριστές ομάδες |
| .precut στο conv1_2 | Εμείς καθορίσαμε fusion/order. Παράγεται το κοινό channel pipeline με width MAC/ReLU/normalization pragmas |

Η επιτυχής .precut δοκιμή αποδεικνύει ότι μπορούμε να εκφράσουμε και να παραγάγουμε αυτή τη δομή χωρίς patch. **Δεν αποδεικνύει ότι το stock maxfuse θα τη βρει αυτόματα, ότι αρκεί να δηλώσουμε μόνο ομάδες fusion, ή ότι η λύση είναι η ταχύτερη στον Ara.**

Οι δύο guided έξοδοι `.precut`/`.fst` πέρασαν 2/2 native προγράμματα, με τρία datasets ανά πρόγραμμα, bounds sanitizer και πλήρη έλεγχο forward/ReLU/Xnorm/Y/mean/variance/EMA. [Reports](../results/fusion/nchw_guided_20261115/CHECKS.json). Δεν ξανατρέξαμε tests ή benchmarks για την παρούσα διευκρίνιση· καταγράφουμε τα ήδη ολοκληρωμένα αποτελέσματα. Η γενίκευση του guided schedule σε άλλα layers/layouts, το TileMind footprint και το RVV lowering παραμένουν επόμενα βήματα.

## 3Β. Πού καταλήξαμε: maxfuse ως βάση, reduction handling στο vectorization

### Απόφαση μετά τα πειράματα

Το χαρακτηριστικό που θέλουμε να κρατήσουμε είναι το κοινό εξωτερικό channel fusion του maxfuse. Δεν απαιτούμε από το Pluto να εμφανίσει ανεξάρτητο width pragma σε κάθε scalar loop που περιέχει reduction. Ειδικά το κοινό ReLU+mean loop είναι νόμιμο και χρήσιμο fusion, παρότι δεν είναι ανεξάρτητο ως προς x.

**Δεν υιοθετούμε το fission της δοκιμαστικής .precut ως προϋπόθεση του fusion flow.** Στο scalar schedule κρατάμε:

```c
for (x ...) {
    R[n][k][y][x] = O[n][k][y][x] > 0 ? O[n][k][y][x] : 0;
    bn_sum[k] += R[n][k][y][x];
}
```

Η παραγωγή RVV θα χειριστεί τη ReLU και την άθροιση με την κατάλληλη reduction στρατηγική. Το ότι το scalar loop δεν παίρνει ivdep/vector pragma δεν σημαίνει ότι δεν μπορεί να υλοποιηθεί με vector instructions. Δεν θα το χαρακτηρίσουμε ανεξάρτητο loop με χειροκίνητο ivdep, αγνοώντας την εξάρτηση του sum.

Η μεταφορά της απόφασης στο RVV στάδιο δεν σημαίνει ότι έχει ήδη γραφτεί η υλοποίηση, ότι ο τρόπος accumulation έχει οριστικοποιηθεί ή ότι η vector reduction δεν θα αλλάξει τη σειρά rounding. Θα επιλεγεί και θα επαληθευτεί τότε η ordered/unordered ή άλλη κατάλληλη στρατηγική. Τυχόν διαχωρισμός που επιλεγεί στο lowering θα αξιολογηθεί εκεί, όχι ως υποχρεωτικό νέο scalar fusion schedule από τώρα.

### Τι κρατάμε ή αλλάζουμε ανά φάση

| Φάση στο NCHW maxfuse baseline | Τι παρήγαγε το Pluto | Τελική κατεύθυνση |
|---|---|---|
| Κοινός εξωτερικός channel k | Όλο το forward/BN pipeline μέσα στο ίδιο k | Κρατάμε αυτή τη δομή |
| Bias seed | Ανεξάρτητο width loop, stock pragma | Διατηρούμε την απαιτούμενη αρχικοποίηση πριν από τον MAC |
| Convolution MAC | Στο conv1_2 το x είναι έξω από εσωτερικές reductions: c,x,affine_r,affine_s | Στοχευμένο interchange προς c,affine_r,affine_s,x, με διατήρηση του υπόλοιπου baseline fusion |
| ReLU + mean accumulation | Ίδιο x loop, scalar sum ανά channel, χωρίς ανεξάρτητο width pragma | Διατηρούμε το κοινό scalar loop· ο vector/reduction χειρισμός γίνεται στο RVV στάδιο |
| Mean scaling / running mean | Scalar πράξεις ανά channel μετά την ολοκλήρωση του sum | Διατηρούμε σειρά/αριθμητική· δεν χρειάζεται fission του pipeline |
| Variance accumulation | Περάσματα n,y,x του ίδιου channel, με ολοκληρωμένη mean | Διατηρούμε τη σημασιολογία· vector loads/arithmetic/reduction θα υλοποιηθούν στο RVV στάδιο |
| Variance scaling / running variance | Scalar πράξεις, Bessel correction για running variance | Διατηρούμε τη σωστή εξάρτηση και τον estimator |
| Inverse std | Το σημερινό scalar sqrtf ανά n,k και προσωρινός πίνακας | Δεν θεωρούμε ότι βελτιστοποιήθηκε ή ότι έχει ήδη νέο RVV lowering |
| Xnorm και Y | Κοινό width loop με stock pragma | Διατηρούμε το κοινό normalization loop και το απαιτούμενο backward/output contract |

Ο πίνακας περιγράφει τη γνωστή NCHW baseline περίπτωση και τον στόχο. Δεν δηλώνει ότι όλες οι νέες φάσεις έχουν γίνει ήδη RVV ούτε ότι έχει παραχθεί νέα τελική scalar έκδοση με μόνο το interchange.

### Τι κρατάμε από τα υπόλοιπα πειράματα

- **Smart/nofuse:** σημεία σύγκρισης για περισσότερη διανομή φάσεων. Μπορούν να δώσουν MAC pragmas, αλλά αλλάζουν τη locality/fusion δομή. Στο NCHW smart το pragma της fused ReLU+mean μετά το probe αφορούσε strided k, όχι το επιθυμητό x.
- **Typed/hybrid:** το GLPK/DFP route ελέγχθηκε, με assertion στο conv1_2 και σωστά πρώτα conv2_2 outputs. Το BN όμως έμεινε σε χωριστές ομάδες. Δεν επιλέχθηκαν ως καθολική λύση του pipeline.
- **.fst:** αποδείχθηκε ότι το upstream grouping μπορεί να κρατήσει τέσσερις επιλεγμένες ομάδες και να δώσει σωστό width MAC/ReLU, αλλά διαχωρίζει το BN από το forward. Παραμένει ελεγχόμενη εναλλακτική, όχι η παρούσα τελική βάση.
- **.precut:** έδειξε ότι stock Pluto μπορεί να εκπέμψει κοινό k, row-level fusion και width pragmas, αλλά το συγκεκριμένο αποτέλεσμα περιείχε δικό μας ρητό schedule, επιπλέον n,y fusion και scalar fission ReLU/mean. Παραμένει μάρτυρας μιας εφικτής δομής και διαγνωστικό εργαλείο· δεν αποδίδουμε αυτό το schedule στην αυτόματη επιλογή του maxfuse.

### Επόμενα βήματα σύμφωνα με αυτή την απόφαση

1. Παραγωγή και έλεγχος της **ελάχιστα προσαρμοσμένης maxfuse έκδοσης**, αρχικά στο NCHW conv1_2: διόρθωση MAC order χωρίς υποχρεωτικό scalar fission ReLU/mean ή την πρόσθετη συγχώνευση n,y του πειραματικού .precut.
2. Επαλήθευση της αντίστοιχης δομής/παραμετρικής προσαρμογής στα υπόλοιπα NCHW layers πριν μεταφερθεί η προσέγγιση στο FLAT.
3. Μετά το αποδεκτό fusion/order, απευθείας είσοδος στον TileMind adapter για το τελικό footprint/tiles. Δεν απαιτείται ενδιάμεσο δεύτερο Pluto scheduling/vector-order probe. Η τελική εφαρμογή των cache tiles από stock Pluto παραμένει χωριστό αναγκαίο βήμα του συμφωνημένου flow.
4. RVV generation που περιλαμβάνει ReLU+mean και variance reductions, πραγματικά live ranges/register blocking, tails και normalization.

**Κατά την παρούσα ενημέρωση άλλαξε μόνο η τεκμηρίωση και η κατεύθυνση.** Τα παλιότερα generated C και τα numerical reports διατηρούνται αμετάβλητα ως αποδεικτικά των συγκεκριμένων πειραμάτων. Δεν έγινε νέο code generation, test ή FPGA run.

## 4. Forward + ReLU: τι επαληθεύτηκε

Τα αρχικά fusion-only outputs δεν είχαν κανένα vector pragma. Με το πρόσθετο vector-order πέρασμα, και οι **7 περιπτώσεις** έχουν σωστό εσωτερικό output axis και 3 stock pragmas: bias, MAC, ReLU.

| Layer/layout | Vector axis | Παραγόμενο C μετά το vector-order πέρασμα |
|---|---|---|
| FC1 matrix | Feature p, 512 | [out.c](../fc/minivggnet/fc1/fwd_relu/pluto_fusion_20261115/vectorization/out.c) |
| conv1_2 NCHW | Width x, 32 | [out.c](../conv/minivggnet/conv1_2/fwd_relu/NCHW/pluto_fusion_20261115/vectorization/out.c) |
| conv2_2 NCHW | Width x, 16 | [out.c](../conv/minivggnet/conv2_2/fwd_relu/NCHW/pluto_fusion_20261115/vectorization/out.c) |
| conv1_2 NHWC | Output channel k, 32 | [out.c](../conv/minivggnet/conv1_2/fwd_relu/NHWC/pluto_fusion_20261115/vectorization/out.c) |
| conv2_2 NHWC | Output channel k, 64 | [out.c](../conv/minivggnet/conv2_2/fwd_relu/NHWC/pluto_fusion_20261115/vectorization/out.c) |
| conv1_2 FLAT | Stream t, 1088 | [out.c](../conv/minivggnet/conv1_2/fwd_relu/FLAT/pluto_fusion_20261115/vectorization/out.c) |
| conv2_2 FLAT | Stream t, 288 | [out.c](../conv/minivggnet/conv2_2/fwd_relu/FLAT/pluto_fusion_20261115/vectorization/out.c) |

Π.χ. στο FC1 η μορφή είναι `n → [vector bias(p); reduction j με vector p; vector ReLU(p)]`. Οι φάσεις μοιράζονται εξωτερικούς βρόχους αλλά παραμένουν χωριστά εσωτερικά vector loops. Δεν έχουμε ακόμη έναν register-resident RVV accumulator που αποθηκεύεται μόνο μετά τη ReLU.

[Αρχική αναφορά forward+ReLU](../experiments/fusion/minivggnet_forward_relu_20261115/README.md) · [Έλεγχος vector order](../experiments/fusion/vector_review_20261115/README.md).

## 5. Ποιο BN χρησιμοποιείται

### Training και inference

Στο training υπολογίζουμε, χωριστά ανά κανάλι/feature:

1. Mean πάνω σε batch και spatial θέσεις.
2. Variance από τετραγωνικές αποκλίσεις γύρω από την ολοκληρωμένη mean.
3. EMA running statistics, με Bessel correction για τη running variance.
4. Normalization με τη biased batch variance, αποθήκευση Xnorm και εφαρμογή gamma/beta.

Η variance περιμένει την mean και το normalization περιμένει τη variance. Δεν συγχωνεύονται όλα σε ένα μονοπέραστο στοιχειακό loop χωρίς αλλαγή αλγορίθμου. Η mean μπορεί να αρχίσει να συσσωρεύεται καθώς παράγονται τελικά ReLU outputs.

Στο inference χρησιμοποιούνται ήδη γνωστά running statistics. Είναι διαφορετική περίπτωση, χωρίς batch-statistics reductions, που μπορεί να γίνει στοιχειακό scale/shift epilogue. **Η παρούσα τριπλή fusion αξιολόγηση αφορά training BN.**

Η παλιά FP16 RVV υλοποίηση χρησιμεύει ως αναφορά για strip loops, reductions, loads/stores και normalization. Δεν μεταφέρθηκε ως έχει: εδώ τα δεδομένα/accumulators είναι FP32 και το μελλοντικό RVV lowering πρέπει να σχεδιαστεί για e32. Δεν υλοποιήθηκε νέο BN RVV kernel από εκείνον τον κώδικα.

### Layout και reduction axes

| Περίπτωση | Layout/access | Mean/variance ανά |
|---|---|---|
| NCHW convolution | `[n][k][y][x]` | Σταθερό k, reduction σε n,y,x |
| NHWC convolution | `[n][y][x][k]` | Σταθερό k, reduction σε n,y,x |
| FLAT convolution | `R[n][k][y*(H+2)+x]`, μόνο x<W | Σταθερό k, reduction στα έγκυρα n,y,x |
| FC1 / BN5 | `[n][p]`, spatial_size=1 | Σταθερό feature p, reduction μόνο σε n |

Ο μαθηματικός ορισμός του spatial BN δεν αλλάζει μεταξύ NCHW/NHWC. Αλλάζουν οι προσβάσεις, η φυσική συνέχεια της μνήμης και η κατάλληλη σειρά των loops. Στο NHWC οι activations είναι NHWC και τα convolution βάρη RSCK.

Η πρώτη NHWC BN είσοδος είχε σωστές προσβάσεις αλλά channel-outer traversal. Διορθώθηκε σε `n → y → x → k` για mean/variance και normalization. Κάθε κανάλι κρατά ανεξάρτητους accumulators και την ίδια σειρά FP32 προσθέσεων n,y,x. Η κύρια αναζήτηση scheduling μπορεί κατόπιν να αλλάξει αυτή τη σειρά.

Δεν υπάρχει `BN_ACC_DOUBLE` accumulation branch στα νέα prototypes. Διατηρήθηκαν momentum 0.1 και το αρχικό EPSILON literal `0.00001`. Το τελευταίο δεν συνεπάγεται αποκλειστικά FP32 τύπο σε κάθε scalar υποέκφραση. Ο πίνακας `invstd[n][k]` και ο υπολογισμός ανά (n,k) παραμένουν προς το παρόν, χωρίς νέα hoisting βελτιστοποίηση.

## 6. Κατάσταση forward + ReLU + BN ανά layout

Η ακόλουθη κατάσταση αφορά **scalar schedule/pragmas**, όχι έτοιμα RVV kernels.

| Layer/layout | Παρατήρηση μετά το πρόσθετο vector-order πέρασμα | Παραγόμενο C |
|---|---|---|
| FC1 matrix | MAC και ReLU έχουν feature vector axis, 17 pragmas συνολικά | [out.c](../fc/minivggnet/fc1/fwd_relu_bn/pluto_fusion_20261115/from_vector_relu/vectorization/out.c) |
| conv1_2 NHWC | MAC και ReLU έχουν channel vector axis, 14 pragmas | [out.c](../conv/minivggnet/conv1_2/fwd_relu_bn/NHWC/pluto_fusion_20261115/from_vector_relu/vectorization/out.c) |
| conv2_2 NHWC | MAC/ReLU έχουν channel vector loops, 35 pragmas λόγω splitting/peeling | [out.c](../conv/minivggnet/conv2_2/fwd_relu_bn/NHWC/pluto_fusion_20261115/from_vector_relu/vectorization/out.c) |
| conv1_2 NCHW | MAC και ReLU χωρίς τον ζητούμενο vector loop· pragmas άλλων φάσεων | [out.c](../conv/minivggnet/conv1_2/fwd_relu_bn/NCHW/pluto_fusion_20261115/from_vector_relu/vectorization/out.c) |
| conv2_2 NCHW | MAC και ReLU χωρίς τον ζητούμενο vector loop· pragmas άλλων φάσεων | [out.c](../conv/minivggnet/conv2_2/fwd_relu_bn/NCHW/pluto_fusion_20261115/from_vector_relu/vectorization/out.c) |
| conv1_2 FLAT, direct BN | ReLU και normalization με pragmas, MAC όχι, 4 pragmas συνολικά | [out.c](../conv/minivggnet/conv1_2/fwd_relu_bn/FLAT/pluto_staged_20261115/03_bn_direct/vectorization/out.c) |
| conv2_2 FLAT, direct BN | ReLU και normalization με pragmas, MAC όχι, 4 pragmas συνολικά | [out.c](../conv/minivggnet/conv2_2/fwd_relu_bn/FLAT/pluto_staged_20261115/03_bn_direct/vectorization/out.c) |

Η δοκιμή της σταδιακής σειράς πράγματι χρησιμοποίησε το ήδη vector-ordered forward+ReLU output ως BN input. Το νέο maxfusion άλλαξε πάλι τη σειρά. Δεν αποδείχθηκε ότι η σταδιακή προσθήκη αρκεί για να διατηρηθεί η vectorization.

### NCHW: φυσική reduction και επιλογή scheduling

Ένα width vector περιέχει pixels του ίδιου καναλιού. Στο BN αυτά συνεισφέρουν στην ίδια mean/variance. Αν το Pluto συγχωνεύσει ReLU και `bn_sum[k] += ...` στον ίδιο width loop, αυτός ο loop έχει reduction εξάρτηση. Δεν γίνεται ανεξάρτητος απλώς με ένα `ivdep`.

Αυτό **δεν επιβάλλει να χάσουμε τη vectorization της ίδιας της convolution**. Είναι νόμιμη η δομή vectorized convolution/ReLU, μετά BN reductions, μετά vectorized normalization. Η συγκεκριμένη scheduler/heuristic δεν έδωσε αυτή τη δομή στις NCHW δοκιμές. Δεν αποδείχθηκε γενική αδυναμία του layout ή καθολική αποτυχία του stock Pluto.

### FLAT: εντοπισμένη επιλογή της heuristic

Στην άμεση FLAT δοκιμή η ReLU διατηρήθηκε χωριστά από το BN sum. Η convolution έγινε σχηματικά `c → r → t → s`, αντί για `c → r → s → t`. Η δεύτερη σειρά διατηρεί τη σειρά των reduction πράξεων ανά ανεξάρτητο output t και είναι νόμιμη για τις συγκεκριμένες προσβάσεις.

Στα logs και των δύο layers ο stream loop του MAC αναγνωρίζεται ως **parallel** υποψήφιος με score 18. Τα ήδη innermost normalization loops παίρνουν score 64. Η `make_parallel_loop_innermost` επιλέγει έναν best loop για την εξεταζόμενη outer band. Επειδή ο νικητής είναι ήδη innermost, δεν μετακινεί άλλον υποψήφιο για τη convolution.

Άρα εδώ εντοπίστηκε συγκεκριμένος περιορισμός της heuristic: δεν πρόκειται για απαγόρευση vectorization του MAC από το BN. Τα scores δεν είναι χρόνοι ή κόστος του Ara. Πηγές: [log](../conv/minivggnet/conv1_2/fwd_relu_bn/FLAT/pluto_staged_20261115/03_bn_direct/vectorization/pluto.log), stock `/home/stavros/pluto/lib/post_transform.c`, συναρτήσεις `get_best_vectorizable_loop` και `make_parallel_loop_innermost`. Η ακριβής διαδρομή περιγράφεται στην [αναφορά FLAT](../experiments/fusion/flat_staged_bn_20261115/README.md).

### Διαφορετικό fusion των conv1_2/conv2_2

Στα αρχικά NCHW BN logs, το phase cut εμφανίστηκε σε διαφορετικό βάθος: band level 1 για conv1_2, level 3 για conv2_2. Επαληθεύτηκε ο μηχανισμός fallback μέσω `cut_conservative`/`cut_scc_dim_based` στο stock `lib/pluto.c`. Δεν έχει απομονωθεί η συγκεκριμένη ILP inequality ή tie που έδωσε διαφορετικές αρχικές επιλογές. Δεν ήταν απόφαση LLC/VLEN/TileMind, ούτε απόδειξη ότι τα layers απαιτούν μαθηματικά διαφορετικό fusion.

## 7. Μπορούν να είναι vectorized και convolution και BN;

**Ναι, σε διαδοχικά κατάλληλα vector loops.**

| Φάση | Επιθυμητός χειρισμός |
|---|---|
| Convolution | Innermost output axis, ανεξάρτητοι vector accumulators |
| ReLU | Vector SELECT/αντίστοιχη πράξη στο ολοκληρωμένο αποτέλεσμα |
| BN mean | Vector loads και κατάλληλη reduction ανά κανάλι στο NCHW/FLAT |
| BN variance | Vector διαφορές/τετράγωνα και reduction ανά κανάλι στο NCHW/FLAT |
| Normalization | Vector arithmetic και stores στα έγκυρα pixels |

Στο NHWC/FC1 το vector μπορεί να περιέχει ανεξάρτητα channels/features, με ξεχωριστές mean/variance accumulations ανά στοιχείο. Στο NCHW/FLAT, ένα spatial vector συνεισφέρει σε μία κοινή channel statistic και χρειάζεται reduction.

Η ταυτόχρονη vectorization πολλών loops δεν απαιτεί να εκτελούνται όλες οι φάσεις ταυτόχρονα ή να κρατούν όλα τα registers τους συγχρόνως. Μία επιλογή «best loop» της heuristic δεν είναι περιορισμός του Ara.

Οι vector reductions mean/variance **δεν έχουν ακόμη υλοποιηθεί ως νέος RVV κώδικας**. Η επιλογή ordered/unordered accumulation επηρεάζει τη σειρά FP32 rounding και πρέπει να επαληθευτεί. Δεν υποσχόμαστε γενική bitwise ισοδυναμία μετά από reassociation των reductions.

## 8. FLAT guards, compaction και πραγματικό σφάλμα επανεισαγωγής

| Layer | Stream στοιχεία ανά εικόνα/κανάλι | Έγκυρα pixels | BN reduction πλήθος |
|---|---:|---:|---:|
| conv1_2 | 1088 | 1024 | 32768 |
| conv2_2 | 288 | 256 | 8192 |

Οι δύο επιπλέον θέσεις κάθε γραμμής δεν συμμετέχουν σε mean/variance. Η ReLU μπορεί να εφαρμοστεί σε όλο το stream, αλλά τα στατιστικά και το dense output αφορούν μόνο τα έγκυρα pixels.

Εξετάστηκαν δύο διαδρομές:

1. **Ενδιάμεσο dense compaction, μετά BN.** Το πρώτο compaction input/output πέρασε native αριθμητικούς και bounds ελέγχους και στα δύο layers. Μετά την επανεισαγωγή του generated C στο Pluto χάθηκε ο guard `t % (H+2) <= H-1`, με αποτέλεσμα stores εκτός του δηλωμένου dense πλάτους. Ο sanitizer επιβεβαίωσε indices 32/16 εκτός arrays πλάτους 32/16. Η συνέχεια BN κληρονόμησε το σφάλμα. Οι φάκελοι `01_compaction/vectorization` και `02_bn` είναι **αποτυχημένα diagnostics, όχι kernels προς μέτρηση**.
2. **Άμεσο BN πάνω στις έγκυρες θέσεις του stream.** Τα mean/variance διαβάζουν `R[n][k][y*(H+2)+x]` και το normalization γράφει dense Xnorm/Y. Δεν χρειάζεται ο ενδιάμεσος D buffer. Αυτή είναι η ελεγμένη εκδοχή `03_bn_direct`.

Η απώλεια guard παρατηρήθηκε σε παραγόμενο C ακόμη και με identity, χωρίς tiling/intra-tile optimization. Δεν έχει απομονωθεί ο υπεύθυνος υπομηχανισμός PET/representation/code generation. Δεν αποδεικνύει λάθος του compaction ως αλγορίθμου ή των παλιών μετρημένων FLAT kernels.

[Πλήρης διάγνωση, sources και reports](../experiments/fusion/flat_staged_bn_20261115/README.md).

## 9. Tilable bands μετά το fusion

Στις δύο direct FLAT+BN δοκιμές το fusion-only πέρασμα δεν έκανε tiling. Το επόμενο stock `--tile --identity` probe αναφέρει ίδια δομή bands και στα δύο layers.

Η outermost band είναι `(t2,t3,t4)` με όλα τα statements S1…S17:

| Schedule θέση | Ερμηνεία |
|---|---|
| t2 | Output channel k |
| t3 | Scalar phase dimension, όχι πραγματικό for |
| t4 | Batch n με offsets ανά φάση |

Οι πραγματικές διαστάσεις που καταναλώνουν first-level τιμές από `tile.sizes` είναι **k και n**. Το stream t είναι εκτός αυτής της εξωτερικής band. Η scalar θέση δεν καταναλώνει τιμή, παρότι εμφανίζεται στη λίστα του log.

Υπάρχουν επίσης innermost tilable bands:

| Statements | Band του log | Πραγματικοί άξονες, χωρίς scalar θέσεις |
|---|---|---|
| S4: convolution | t6…t12 | c, affine r, stream t, affine s |
| S6: mean sum | t6…t8 | y, affine x |
| S9: variance sum | t6…t8 | y, affine x |
| S12–S13: πρώτο normalization | t4…t6 | y,x |
| S15–S17: υπόλοιπο normalization | t4…t8 | n,y,x |

Η αναφορά innermost band δεν σημαίνει ότι το συγκεκριμένο αυτόματο `--tile` εφαρμόζει επιπλέον cache tiles εκεί. Η δοκιμασμένη εκτέλεση χρησιμοποίησε την outermost band, με το τεράστιο envelope ώστε να μη μείνει πραγματικό cache blocking.

Πηγές: [conv1_2 log](../conv/minivggnet/conv1_2/fwd_relu_bn/FLAT/pluto_staged_20261115/03_bn_direct/vectorization/pluto.log), [conv2_2 log](../conv/minivggnet/conv2_2/fwd_relu_bn/FLAT/pluto_staged_20261115/03_bn_direct/vectorization/pluto.log), stock `lib/tile.c:26` για το διάβασμα του tile.sizes.

Αυτή είναι η αντιστοίχιση των συγκεκριμένων logs, όχι γενικός κανόνας ότι κάθε μελλοντικό fused schedule θα έχει την ίδια band.

## 10. Μνήμη, LLC footprint και επανυπολογισμός tiling

Το BN προσθέτει μεγάλους buffers Xnorm/Y και μικρούς πίνακες ανά κανάλι: mean, variance, gamma/beta, running statistics, sum/sqsum και το σημερινό invstd[n][k]. Προσθέτει επίσης περάσματα ανάγνωσης/εγγραφής. Δεν θεωρούμε δωρεάν τη μνήμη επειδή υπάρχει fusion.

Π.χ. στο conv1_2, ένας dense FP32 tensor `[32][32][32][32]` είναι **4 MiB**. Τα χωριστά Xnorm/Y προσθέτουν **8 MiB δεσμευμένης μνήμης**, πέρα από τους μικρούς πίνακες. Αυτό είναι συνολικό storage, όχι απαίτηση να βρίσκονται ολόκληρα τα tensors στην LLC.

Το LLC footprint χρειάζεται υπολογισμό για τα πραγματικά tiles και τις φάσεις τους. Δεν χρησιμοποιούνται υποχρεωτικά όλοι οι πίνακες συγχρόνως: η convolution, η variance και το normalization έχουν διαφορετικά ενεργά accesses. Το άθροισμα όλων των πλήρων buffers μπορεί να είναι υπερβολικά συντηρητικό ως capacity model. Το μοντέλο αυτό παραμένει εκτίμηση, όχι μέτρηση πραγματικών cache misses/DRAM traffic.

**Τα convolution-only tile sizes δεν θεωρούνται αυτομάτως επαληθευμένα για τον fused κώδικα.** Πρώτα σταθεροποιούμε schedule, lifetimes και buffers, έπειτα επανυπολογίζουμε το footprint και τα tiles με το συμφωνημένο LLC byte budget. Τα νέα tiles μπορεί να αλλάξουν· δεν είναι υποχρεωτικό να αλλάξουν σε κάθε περίπτωση.

Στις παρούσες fusion δοκιμές **δεν εκτελέστηκε TileMind για το πλήρες fused πρόγραμμα**. Δεν επιλέχθηκαν πραγματικά cache tiles ούτε μετρήθηκε LLC συμπεριφορά. Δεν έχει υλοποιηθεί ακόμη το μοντέλο των fused φάσεων στον adapter.

## 11. Vector registers, LMUL και unrolling

Το BN απαιτεί vector registers, αλλά δεν προστίθενται υποχρεωτικά όλοι πάνω στους ενεργούς convolution accumulators. Οι διαφορετικές φάσεις μπορούν να επαναχρησιμοποιούν τα ίδια architectural registers.

| Φάση | Ενδεικτικές ανάγκες, όχι τελικό register allocation |
|---|---|
| Mean στο NCHW/FLAT | Input vector και reduction state/seed |
| Variance στο NCHW/FLAT | Input/difference vector, ενδεχόμενα temporaries και reduction state |
| Normalization στο NCHW/FLAT | Vector δεδομένων που μπορεί να ενημερώνεται επιτόπου, scalar channel parameters, ενδεχόμενα temporaries |
| NHWC normalization/statistics | Vector groups για διαφορετικές channel παραμέτρους και accumulations |

Στο NCHW/FLAT, mean, gamma, beta και inverse standard deviation είναι scalar για το σταθερό channel: μπορούν να χρησιμοποιηθούν vector–scalar πράξεις. Δεν χρειάζεται ξεχωριστό vector register για κάθε τέτοια παράμετρο. Στο NHWC το vector περιέχει διαφορετικά channels, άρα αυτές οι παράμετροι φορτώνονται ως vectors.

Αν κρατήσουμε χωριστές φάσεις, είναι δυνατό να διατηρήσουμε το convolution blocking και να επιλέξουμε άλλο blocking για BN. Αν συνυπάρχουν convolution accumulators και BN temporaries ή double-buffered vectors, αυξάνεται η πίεση και ίσως αλλάξουν τα maximal blocks που χωρούν στο όριο των 32 registers, με το αντίστοιχο LMUL grouping.

Το BN δεν αποδεικνύεται ότι επιβάλλει μικρότερο convolution unroll. Ούτε έχει επαληθευτεί ότι τα παλιά maximal unrolls χωρούν σε έναν πραγματικά συγχωνευμένο RVV kernel. Ο τελικός υπολογισμός θα γίνει από τα live ranges, τις εντολές, το buffering και το LMUL του νέου generator.

Η ίδια διάκριση ισχύει για τη ReLU: μία στοιχειακή πράξη πάνω σε έτοιμους accumulators δεν προσθέτει υποχρεωτικά νέους accumulators, αλλά τα ακριβή mask/temp requirements εξαρτώνται από το lowering. Δεν έχει γίνει τελική allocation/assembly audit αυτών των fused RVV kernels, αφού δεν έχουν παραχθεί.

## 12. Τι ελέγχθηκε και τι παραμένει εκκρεμές

| Report | Αποτέλεσμα | Τι αφορά |
|---|---|---|
| [Αρχικό forward+ReLU](../results/fusion/minivggnet_forward_relu_20261115/CHECKS.json) | 14/14 native PASS | Input/output των 7 αρχικών fusion cases, 3 datasets |
| [Vector-order και σταδιακό BN](../results/fusion/vector_review_20261115/CHECKS.json) | 31/31 native PASS | Πρόσθετα vector outputs, natural NHWC και staged BN, 3 datasets ανά πρόγραμμα |
| [Direct FLAT+BN](../results/fusion/flat_staged_bn_direct_20261115/CHECKS.json) | 6/6 native PASS | Input/output/vector-output των 2 FLAT layers, 3 datasets με bounds sanitizer |
| [Πειραματικό FLAT compaction roundtrip](../results/fusion/flat_staged_bn_20261115/CHECKS.json) | 4/10 PASS, 6 bounds failures | Αποτυχημένη ενδιάμεση διαδρομή, όχι υποψήφιοι FPGA kernels |
| [Σύγκριση smartfuse/nofuse](../results/fusion/fusion_policy_20261115/CHECKS.json) | 8/8 native PASS | Fusion/vector outputs των 2 FLAT layers × 2 πολιτικές, 3 datasets με bounds sanitizer |
| [NCHW typed/hybrid outputs](../results/fusion/nchw_policy_20261115/CHECKS.json) | 2/2 native PASS | Τα πρώτα conv2_2 outputs· conv1_2 και επόμενα tiling passes απέτυχαν κατά τη μετατροπή |
| [NCHW smart outputs](../results/fusion/nchw_smart_20261115/CHECKS.json) | 4/4 native PASS | MAC στο x, αλλά τελική fused ReLU+mean στο strided k, 3 datasets με bounds sanitizer |
| [Guided NCHW conv1_2](../results/fusion/nchw_guided_20261115/CHECKS.json) | 2/2 native PASS | .precut schedule και .fst grouping, width MAC/ReLU/normalization, 3 datasets με bounds sanitizer |
| [NHWC smart/typed outputs](../results/fusion/nhwc_policy_20261115/CHECKS.json) | 3/3 native PASS | Μόνο πρώτες έξοδοι, χωρίς πλήρη επιθυμητή channel vectorization· τα υπόλοιπα τρία transformations απέτυχαν με DFP assertion |
| [Tiling πριν από BN, NHWC conv1_2](../results/fusion/tiling_before_bn_20261115/CHECKS.json) | 4/4 native PASS | Κανονικοποίηση, TileMind tiles και μεταγενέστερο BN fusion· δεν λύθηκε αυτόματα το τελικό channel vector order |

Οι έλεγχοι αφορούν προγράμματα/εκδοχές που μπορεί να επικαλύπτονται. Οι αριθμοί δεν είναι πλήθος μοναδικών kernels προς μέτρηση. Οι bounds failures σταμάτησαν πριν ολοκληρωθεί η αριθμητική επαλήθευση· δεν καταγράφονται ως ολοκληρωμένα dataset numerical FAILs.

Ελέγχθηκαν raw O, ReLU R και, όπου υπάρχουν, όλα τα Xnorm/Y, mean/variance και EMA. Χρησιμοποιήθηκαν FP32 strict native flags με απενεργοποιημένη compiler vectorization και FMA contraction, ώστε να ελεγχθεί η σημασιολογία των transformations. Τα επιτυχή bitwise tests δεν είναι γενική απόδειξη για αυθαίρετα FP δεδομένα ή NaN/Inf. Bounds sanitizer υπάρχει στις νέες FLAT δοκιμές, όχι αυτομάτως σε όλα τα παλιότερα reports.

**Εκκρεμότητες:**

1. Αποκατάσταση του MAC vector order για τις συγκεκριμένες NCHW/FLAT BN υλοποιήσεις, με όσο γίνεται λιγότερο δικό μας κώδικα και χωρίς tool patches.
2. Κατάλληλο fission ή explicit reduction handling όπου ReLU και BN sum έχουν κοινό spatial loop.
3. Διερεύνηση της απώλειας guard στο compaction roundtrip πριν επαναχρησιμοποιηθεί αυτή η διαδρομή.
4. Οριστικοποίηση buffers/lifetimes και επαλήθευση της δυνατότητας του TileMind adapter να χειριστεί το τελικό fused schedule και τις φάσεις του.
5. Πραγματικά LLC tile sizes από το τελικό footprint και εφαρμογή τους από stock Pluto στις επιλεγμένες bands.
6. RVV generation για convolution/ReLU και BN, vector reductions, διαχείριση tails και ακριβές register budget ανά LMUL/unroll/buffering.
7. Native/RVV/assembly validation και έπειτα προετοιμασία/μέτρηση με το κοινό [πρωτόκολλο δίκαιων μετρήσεων](conv/FAIR_MEASUREMENTS.md), με όλο το απαιτούμενο padding/compaction/BN εντός του συμφωνημένου timing scope.

Δεν έχει γίνει fused FPGA run, δεν υπάρχει μετρημένη επιτάχυνση του fusion και δεν έχει αποδειχθεί τελικό optimum. Το υποχρεωτικό normalization/production dense output δεν αφαιρείται τεχνητά από το κόστος σύγκρισης.

## 13. Χάρτης δικού μας κώδικα και reports

| Φάκελος | Περιεχόμενο |
|---|---|
| [minivggnet_forward_relu_20261115](../experiments/fusion/minivggnet_forward_relu_20261115/) | Generator/checker, inputs, metadata για τα 7 forward+ReLU cases |
| [minivggnet_forward_relu_bn_20261115](../experiments/fusion/minivggnet_forward_relu_bn_20261115/) | BN adapter/generator, scalar oracle, αρχικές και staged είσοδοι FC1/NCHW/NHWC |
| [vector_review_20261115](../experiments/fusion/vector_review_20261115/) | Δεύτερο stock-Pluto πέρασμα, loop/access audits και συγκεντρωτικοί native έλεγχοι |
| [flat_staged_bn_20261115](../experiments/fusion/flat_staged_bn_20261115/) | Direct FLAT+BN και αποτυχημένη πειραματική διαδρομή compaction, diagnostics και sanitizer checker |
| [fusion_policy_20261115](../experiments/fusion/fusion_policy_20261115/) | Ελεγχόμενη σύγκριση global smartfuse/nofuse στο direct FLAT+BN, με πραγματικά outputs και native checks |
| [nchw_policy_20261115](../experiments/fusion/nchw_policy_20261115/) | Ελεγχόμενη συνέχεια από NCHW χωρίς compaction: typed/hybrid/smart, failures και native checks |
| [nchw_guided_20261115](../experiments/fusion/nchw_guided_20261115/) | Maxfuse με ρητό .precut ή επιλεκτικό .fst, κοινό channel pipeline ή τέσσερις ομάδες αντίστοιχα |
| [nhwc_policy_20261115](../experiments/fusion/nhwc_policy_20261115/) | Πρώτα NHWC smart/typed/hybrid outputs, ακριβείς vector axes, DFP failures και native checks |
| [tiling_before_bn_20261115](../experiments/fusion/tiling_before_bn_20261115/) | Ελεγμένη σειρά forward+ReLU → Pluto/TileMind/Pluto → BN maxfusion, με καταγεγραμμένους περιορισμούς του adapter |

Το upstream εργαλείο είναι το `/home/stavros/pluto`. Τα `input.c` είναι είσοδοι που προετοιμάζουν τα δικά μας scripts από τις πράξεις ή από το πραγματικό προηγούμενο output. Τα `out.c` και τα vector pragmas παράγονται από stock Pluto. Τα AUDIT/CHECKS/provenance JSON και οι αναφορές είναι δικά μας παραδοτέα τεκμηρίωσης.

Τα υπάρχοντα measurement kernels/run plans δεν αντικαταστάθηκαν από αυτά τα prototypes. Οι κώδικες υπάρχουν για επιθεώρηση και ανάπτυξη του fusion flow, με την κατάσταση κάθε εκδοχής όπως καταγράφεται παραπάνω.

## Νεότερη δοκιμή: FLAT maxfuse με compaction στο ίδιο SCoP

[Αναφορά και κώδικες](../experiments/fusion/flat_full_max_20261115/README.md): conv1_2 παράγεται με κοινό k και fused compaction+mean, αλλά ο MAC χρειάζεται ακόμη innermost spatial axis. Conv2_2 δεν ολοκλήρωσε τη μετατροπή στο όριο 60 CPU s. Τα δύο inputs και το conv1_2 output πέρασαν 3/3 native προγράμματα με 3 datasets και bounds sanitizer. Ένα Pluto πέρασμα ανά layer, χωρίς επανεισαγωγή generated compaction ή FPGA run.
