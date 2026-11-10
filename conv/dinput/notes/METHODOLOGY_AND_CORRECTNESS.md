> Ενημέρωση 27/10/2026: τα παλιά v1 artifacts και το χαλασμένο patch διαγράφηκαν κατόπιν εντολής. Οι αναφορές v1 παρακάτω είναι ιστορική περιγραφή της μεθοδολογίας, όχι τρέχουσα συλλογή. Τρέχοντα τεκμήρια: [RVV v2](fpga_v2/README.md), [cleanup](../CLEANUP_V1.md), [tiling comparison](../tiling_comparison_v2/RESULTS.md).

# dInput: μεθοδολογία παραγωγής kernels και τεκμηρίωση ορθότητας

**Νέα RVV συλλογή v2 — 27/10/2026:** η μεθοδολογία εφαρμόστηκε στα
διορθωμένα unskewed scalar tiles και επανυπολογίστηκαν τα unrolls:
3.640 main +69 controls =3.709 πηγές, όλα τα18 groups. Οι κανόνες βασικού
pool παρέμειναν ίδιοι· δεν αναπαράχθηκαν skewed controls. Τα νέα τεκμήρια
είναι στο [fpga_v2/README.md](fpga_v2/README.md), με6 host/12 Spike PASS
σε6 αντιπροσωπευτικά kernels. Η πλήρης Spike σάρωση αποκλείστηκε από τον
χρήστη. Οι παρακάτω ιστορικοί αριθμοί4473 αφορούν την παλιά v1 συλλογή, η οποία πλέον διαγράφηκε.

**Patch v2 διαθέσιμο — 27/10/2026:** ο ελλιπής footprint έλεγχος
διορθώθηκε σε [ξεχωριστό build](toolchain_v2/README.md), με στοχευμένη
επαλήθευση. Η παρούσα μεθοδολογία και τα παραγμένα4473 kernels παραμένουν
καταγραφή της v1 παραγωγής· δεν αναπαράχθηκαν με νέα tiles.

**Νεότερη διευκρίνιση — 27/10/2026:** η ιδιωτική διόρθωση του Pluto
παραλείπει untiled `r,s` από το footprint στις18 unskewed περιπτώσεις.
Η παρακάτω τεκμηρίωση ορθότητας δεν αποτελεί έλεγχο της cache εκτίμησης:
τα numerical PASS διατηρούνται, αλλά η επιλογή tile sizes χρειάζεται
επανεξέταση. [Ιστορικό διάγνωσης](../dweights/CACHE_MODEL_FOOTPRINT_AUDIT.md), χωρίς νέα kernel runs.

Καταγραφή: **27/10/2026**. Η παραγωγή ολοκληρώθηκε: **4.380 βασικές παραλλαγές +93 controls =4.473 RVV πηγές**. Η τελική πολιτική ελέγχων είναι **δειγματοληπτική**, σύμφωνα με την οδηγία του χρήστη. Το κείμενο περιγράφει όσα έγιναν· δεν προτείνει νέα μαζικά tests.

Η μεθοδολογία συνδυάζει μαθηματική αιτιολόγηση των μετασχηματισμών, περιορισμούς/ελέγχους στον generator και εκτελέσιμη επαλήθευση αντιπροσωπευτικών kernels. **Δεν αποτελεί τυπική επαλήθευση όλου του compiler/generator ούτε εξαντλητική απόδειξη για κάθε FP32 είσοδο.** Οι επιμέρους αλγεβρικές ταυτότητες και οι συνθήκες ορθότητας εξηγούνται παρακάτω· τα tests ελέγχουν συγκεκριμένες υλοποιήσεις τους.

```mermaid
flowchart LR
    F[Forward convolution definition] --> R[Independent int64 scatter reference]
    F --> S[Scalar dInput gather kernels]
    S --> P[Pluto scheduling and cache tiling]
    P --> U[Unroll and register blocking]
    U --> V[Explicit RVV lowering]
    V --> T[Host model and Spike samples]
    R --> T
    V --> A[Generated sources and manifest]
```

## 1. Ακριβής ορισμός του προβλήματος

Μελετάμε αποκλειστικά convolution **backward-data / dInput**, με kernel 3×3, stride1, padding1 και FP32. Τα batch samples είναι ανεξάρτητα. Δεν περιλαμβάνονται dWeights, dBias, backward ReLU/pooling ή batch normalization.

| Layer | dX shape | dY shape | Original weights |
|---|---|---|---|
| conv1_2 | N×32×32×32 | N×32×32×32 | 32×32×3×3 |
| conv2_2 | N×64×16×16 | N×64×16×16 | 64×64×3×3 |

Εξετάζουμε N=16,32,64. Χρησιμοποιούμε `c` για channel του dX και `k` για channel του dY: το `k` είναι εδώ reduction loop. Τα σύμβολα C και K έχουν διαφορετικό ρόλο, παρότι στα συγκεκριμένα layers έχουν ίσες τιμές.

Για τον forward cross-correlation:

\[
Y[n,k,u,v]=\sum_{c,r,s}X[n,c,u+r-1,v+s-1]F[k,c,r,s].
\]

Από την παράγωγο ως προς X προκύπτει:

\[
dX[n,c,h,w]=\sum_{k,r,s}dY[n,k,h-r+1,w-s+1]F[k,c,r,s],
\]

με τις εκτός ορίων θέσεις dY ίσες με μηδέν. Θέτοντας r'=2-r και s'=2-s, παίρνουμε τον gather υπολογισμό των kernels:

\[
dX[n,c,h,w]=\sum_{k,r',s'}I[n,k,h+r',w+s']W[c,k,r',s'],
\]

όπου `I` είναι το dY με ένα στοιχείο zero-padding ανά πλευρά και

```text
W[c,k,r,s] = F[k,c,2-r,2-s]
O = dX
```

**Αιτιολόγηση:** η αντικατάσταση r↔2-r, s↔2-s είναι αμφιμονοσήμαντη στα εννέα taps. Επομένως το gather και το ανεξάρτητο scatter reference προσθέτουν τις ίδιες συνεισφορές. Το packing/padding γίνεται έξω από τον kernel. Δεν υπάρχει forward bias στο dInput.

Πηγές: [NCHW](conv_nchw.c), [NHWC](conv_nhwc.c), [scatter reference](check.c).

## 2. Layouts: αλλάζει η αναπαράσταση, διατηρούνται οι έγκυρες συνεισφορές

| Layout | Input I | Backward weights W | Output O | SIMD axis |
|---|---|---|---|---|
| NCHW | [n][k][h][w] | [c][k][r][s] | [n][c][h][w] | width w |
| NHWC | [n][h][w][k] | [r][s][k][c] | [n][h][w][c] | output channels c |
| Flat | [n][k][t] | [c][k][r][s] | [n][c][t] | physical spatial stream t |

Η μετάβαση NCHW↔NHWC είναι αλλαγή αντιστοίχισης λογικών δεικτών σε διευθύνσεις. Η ίδια λογική τετράδα (n,c,h,w) πρέπει να δίνει το ίδιο αποτέλεσμα. Στο NHWC χρησιμοποιείται η πλήρης-channel κατεύθυνση του προηγούμενου NCHWc, χωρίς ξεχωριστό channel block B στον πίνακα.

Στο Flat θέτουμε **χειροκίνητα πριν από το Pluto** `WP=Q+2` και `t=h*WP+w`. Παράγουμε P×WP θέσεις ανά channel, από τις οποίες οι δύο τελευταίες κάθε γραμμής είναι garbage outputs. Για μια έγκυρη θέση:

```text
input offset = t + r*WP + s = (h+r)*WP + (w+s)
```

Άρα ο λογικός υπολογισμός της έγκυρης εξόδου είναι ίδιος με NCHW. Τα garbage outputs δεν χρησιμοποιούνται ως dX ούτε συμμετέχουν στη σύγκριση έγκυρων εξόδων. Το επιπλέον αριθμητικό έργο είναι 6,25% /12,5% για conv1_2 /conv2_2· δεν είναι πρόβλεψη ισόποσης καθυστέρησης.

Διατίθενται και μηδενίζονται δύο πρόσθετα input guards. Πράγματι, ο μέγιστος scalar offset του stream είναι:

```text
(P*WP-1) + 2*WP + 2 = (P+2)*WP+1 = INPUT_STORAGE-1
```

με `INPUT_STORAGE=(P+2)*WP+2`. Έτσι καλύπτεται και η τελευταία garbage θέση. Τα παραγόμενα Flat kernels κρατούν αυτήν τη φυσική αναπαράσταση· **δεν έχει προστεθεί output compaction σε πυκνό P×Q buffer**.

Πηγές: [Flat kernel](flat/conv_flat.c), [Flat representation](flat/README.md), [Flat checker](flat/check_flat.c).

## 3. Pluto: scheduling και automatic cache tiling

Ξεκινήσαμε από scalar kernels και τρέξαμε δύο πολιτικές schedule για κάθε layout/layer/batch:

- `skew`: ελεύθερο affine scheduling.
- `noskew`: `--identity --nodiamond-tile`, με intra-tile optimization ενεργό.

Κοινές επιλογές: `--tile --determine-tile-size --cache-size=2097152 --data-element-size=4 --ufactor=1 --nounrolljam --noparallel`, με `--pet` και διαγνωστικά logs. Δεν δόθηκαν χειροκίνητα `tile.sizes`. Το `--rar` δεν χρησιμοποιήθηκε. Τα unroll experiments έγιναν σε επόμενο βήμα.

Για το identity/automatic-tiling crash χρησιμοποιήθηκε **ιδιωτικό patched Pluto build**, χωρίς αλλαγή του εγκατεστημένου εργαλείου. Το patch περιορίζει προσπελάσεις του cache model στο σωστό band και περιλαμβάνει χειρισμό πολυωνύμου με μηδενικό leading coefficient. Δεν πρέπει να περιγράφεται ως απλό rebuild ή ως upstream-εγκεκριμένο εργαλείο. Οι 12 προηγούμενες skewed NCHW/NHWC πηγές παρέμειναν byte-identical με το stock output. Λεπτομέρειες: [patch notes](toolchain/PATCH_NOTES.md).

**Γιατί το tiling διατηρεί το πεδίο υπολογισμού:** κάθε δείκτης i αντιστοιχίζεται μοναδικά σε tile `floor(i/T)` και θέση μέσα στο tile. Το τελευταίο tile περιορίζεται στο πραγματικό άνω όριο. Επομένως τα tiles αποτελούν διαμέριση του αρχικού πεδίου, εφόσον διατηρούνται οι εξαρτήσεις και τα όρια. Το Pluto εφαρμόζει dependence-based scheduling· εμείς ελέγξαμε αριθμητικά τις πραγματικές εξόδους του, αντί να θεωρήσουμε ότι η επιτυχής εκτέλεση του compiler αρκεί.

Στο skewed schedule εμφανίζονται `k, u=2k+r, v=6k+2r+s`. Η απεικόνιση αντιστρέφεται με `r=u-2k`, `s=v-2k-2u` και έχει determinant1. Η αντιστρεψιμότητα εξηγεί τη διατήρηση των integer points· η νομιμότητα του schedule απαιτεί επιπλέον σωστές εξαρτήσεις και μετασχηματισμένα όρια/guards.

Το batch tile που επέλεξε το μοντέλο είναι32: ένα αποτελεσματικό tile για N16/N32 και δύο για N64. Το32 είναι heuristic του μοντέλου, όχι απόδειξη ότι χρησιμοποιήθηκε ακριβώς ο υπόλοιπος χώρος της cache. Αντίστοιχα, το vector-coordinate tile512 **δεν σημαίνει hardware VL=512**. Το μοντέλο 2 MiB δεν αποδεικνύει πραγματικό cache residency ή βέλτιστη επίδοση.

Τεκμήρια: [36 scalar cases](paired/RESULTS.md), [πραγματικά tiles](paired/TILING_COMPARISON.md), metadata/logs ανά περίπτωση.

## 4. Unrolling και register blocking

Πρώτα εξετάσαμε το πραγματικό Pluto unrolling. Το εργαλείο δίνει έναν συνολικό `ufactor`, όχι αυθαίρετα διαφορετικό factor σε κάθε loop. Οι 204 work profiles κατέγραψαν ποια σώματα εκτελούνται και πόσο έργο καλύπτουν· **δεν ήταν 204 αριθμητικά tests**. Το αρχικό catalogue 2.138.400 συνδυασμών ήταν περιγραφή παραμέτρων, όχι αντίστοιχος αριθμός compiled kernels.

Έπειτα εφαρμόσαμε custom AST unrolling **μόνο στις unskewed πηγές**:

| Layout | Output loops για unroll-and-jam / ανεξάρτητους accumulators |
|---|---|
| NCHW | n,c,h |
| NHWC | n,h,w |
| Flat | n,c |

Τα reduction loops k,r,s ανοίγουν διαδοχικά, χωρίς να προσθέτουν από μόνα τους ανεξάρτητους output accumulators. Στην κύρια οικογένεια εκτίθενται όλα τα taps r,s=0,1,2. Τα slides προκύπτουν από spatial γειτνίαση· δεν απαιτούν πλήρες channel unroll.

**Συνθήκες ορθότητας:** το unrolling αντικαθιστά U διαδοχικές επαναλήψεις με U αντίγραφα και κρατά cleanup loop για το υπόλοιπο. Το unroll-and-jam συνενώνει control loops μόνο για ανεξάρτητες εξόδους. Ο generator απορρίπτει output jam όταν ο αντίστοιχος iterator επηρεάζει εσωτερικά bounds/guards ή όταν τα control skeletons διαφέρουν. Δεν γίνεται custom unrolling των skewed reductions.

Πηγές: [custom AST pass](custom_rvv.py), [Pluto unroll study](unroll_study/README.md).

## 5. RVV lowering και δυναμικό strip mining

Το κύριο βελτιωμένο lowering είναι το [rvv_schedule.py](rvv_schedule.py), που χρησιμοποιεί AST βοηθήματα του `custom_rvv.py`. Δεν βασίζεται στο να αφήσουμε απλώς τον C compiler να αποφασίσει vectorization. Παράγει explicit RVV inline assembly· ο cross compiler μεταγλωττίζει το scalar control/addressing και τις δηλωμένες vector εντολές.

Πριν αφαιρεθεί ένα scalar SIMD loop, ελέγχονται οι affine προσπελάσεις: ο iterator πρέπει να αλλάζει κατά1 το συνεχόμενο τελευταίο index της εξόδου και του vector operand, και να μην αλλάζει τους υπόλοιπους indices. Τα inputs/weights είναι read-only και τα outputs διαφορετικών lanes ανεξάρτητα. Συνεπώς **δεν γίνεται horizontal reduction μεταξύ lanes**: κάθε lane υπολογίζει διαφορετικό output.

Τα πραγματικά cache όρια διατηρούνται. Στον γνωστό SIMD άξονα εισάγουμε:

```text
x = lower_bound
while x <= upper_bound:
    AVL = upper_bound - x + 1
    vl = vsetvli(AVL, e32, LMUL)
    compute outputs x ... x+vl-1
    x += vl
```

**Γιατί καλύπτεται ακριβώς ο άξονας:** κάθε βήμα χρησιμοποιεί το επιστρεφόμενο θετικό vl, χωρίς να υπερβαίνει τα υπόλοιπα στοιχεία. Το επόμενο strip αρχίζει ακριβώς μετά το προηγούμενο. Δεν υπάρχουν επικαλύψεις ή κενά, και το τελευταίο strip περιορίζεται από το πραγματικό υπόλοιπο. Δεν απαιτείται νέο scalar tile16, ούτε σταθερό SIMD μήκος.

Χρησιμοποιούνται `vle32.v`, `vse32.v`, `vfmacc.vf` και, όπου εφαρμόζεται, `vfslide1down.vf`. Στο NCHW/Flat είναι vector το input και scalar το weight. Στο NHWC είναι vector τα weights κατά c και scalar το input, που επαναχρησιμοποιείται σε output positions.

## 6. Accumulators, loads, slides και double buffering

### Αρχικοποίηση και partial outputs

Ο scalar ορισμός ξεκινά O=0. Το βελτιωμένο RVV δεν μηδενίζει πρώτα όλον τον O στη μνήμη για να τον ξαναφορτώσει: αρχικοποιεί τους accumulators με `vmv.v.i ...,0` στην πρώτη reduction περιοχή. Σε επόμενα reduction tiles φορτώνει το ήδη υπολογισμένο partial O.

Παράδειγμα: στο NCHW conv2_2 το K64 χωρίζεται σε36+28. Η πρώτη περιοχή ξεκινά από0, η δεύτερη συνεχίζει από το αποθηκευμένο partial. Ούτε επιτρέπεται δεύτερο μηδέν ούτε ανάγνωση μη αρχικοποιημένου O. Τα first-region guards προκύπτουν από τους πραγματικά εξωτερικούς reduction iterators του schedule.

Το host model καταγράφει written outputs και απορρίπτει partial loads πριν από προηγούμενο store. Ελέγχει επίσης συνολικά ότι `zero_elements=output_elements` και `output_write_elements-output_read_elements=output_elements`. Οι συνολικοί μετρητές είναι χρήσιμες διασταυρώσεις· μόνοι τους δεν αποδεικνύουν σωστή κάλυψη κάθε index. Γι' αυτό συνδυάζονται με τη λογική των guards και full elementwise reference comparison.

### Διατήρηση της σειράς των MACs ανά output

Ο scheduler ομαδοποιεί ίδιους vector operands για reuse και μετακινεί ανεξάρτητες πράξεις άλλων outputs. Κατασκευάζει εξαρτήσεις ανά output και ελέγχει ότι η ακολουθία των ζευγών `(input reference, weight reference)` για κάθε output είναι ίδια πριν και μετά το scheduling. Αν η ομαδοποίηση δεν επιτρέπεται, χρησιμοποιεί συντηρητικό fallback.

Αυτό τεκμηριώνει ότι **το δικό μας operand scheduling δεν αναδιατάσσει το reduction ενός output ως προς την είσοδο του lowerer**. Δεν είναι από μόνο του απόδειξη bitwise ισότητας με κάθε προγενέστερο scalar schedule ή με unfused FP32 arithmetic.

### Slides και «2+1»

Για ένα συνεχόμενο vector input:

```text
V0 = [x0, x1, ..., x(vl-1)]
V1 = [x1, x2, ..., xvl]
V2 = [x2, x3, ..., x(vl+1)]
```

Τα V1/V2 μπορούν να προκύψουν με slide και εισαγωγή του σωστού τελευταίου scalar. Ο generator επιτρέπει το slide μόνο αν οι affine indices αποδεικνύουν γειτνίαση κατά1 στην τελευταία διάσταση, με ίδιες τις υπόλοιπες. Το tail scalar αντιστοιχεί στη θέση `&shifted_reference + vl - 1`, ώστε να ισχύει και όταν vl=1.

Το NCHW/Flat χρησιμοποιεί τέσσερα προσωρινά vector groups για τρέχον input, shifted operands και prefetch επόμενης ομάδας. Το πλήρες 3×3 εκθέτει το spatial «2+1». Η ορθότητα έγκειται στην ίδια ακολουθία τιμών και MACs· η καλύτερη επικάλυψη loads/FMA είναι υπόθεση επίδοσης που μένει να μετρηθεί.

### NHWC double buffering

Δύο weight groups εναλλάσσονται: αρχίζει η χρήση του τρέχοντος, προφορτώνεται το επόμενο και ολοκληρώνεται η τρέχουσα χρήση πριν επαναχρησιμοποιηθεί ο buffer. Prefetch γίνεται μόνο όταν υπάρχει επόμενο operand. Έτσι καλύπτονται και odd streams3/9 taps χωρίς ανάγνωση μετά το τέλος. Το NHWC DB δεν είναι spatial input sliding.

### Register budget

Αν A είναι οι accumulator groups, T οι προσωρινές ομάδες και m το LMUL:

```text
physical vector registers = (A + T) * m <= 32
T = 1 for ld, 4 for sl, 2 for db
```

Οι ομάδες ευθυγραμμίζονται στο LMUL και δεν επικαλύπτονται. Η scalar operand cache περιορίζεται σε16 τιμές στον ξεχωριστό FP register bank. Το στατικό vector budget δεν αποδεικνύει ότι ο compiler δεν θα κάνει scalar FP spills· γι' αυτό επιθεωρήθηκε assembly **δειγματοληπτικά**, όπως ζητήθηκε.

## 7. Τελικοί κανόνες επιλογής και reuse μεταξύ batch sizes

Εφαρμόστηκαν πλήρες r/s3×3, 28–32 physical vector registers μαζί με temporaries, χρήσιμο LMUL ανά architecture, Un∈{1,2}, Uk∈{1,2,3,4,8} και τουλάχιστον75% του έργου στο κύριο output block με βάση τα πραγματικά cache chunks. Οι Uk εξετάζονται **από κοινού** με τα output blocks. Δεν περιορίσαμε τους output factors σε δυνάμεις του δύο.

Κρατήθηκαν93 controls: μικρά baselines, loads, πραγματικό Pluto skewed unroll, Un4 και ορισμένα full-channel unrolls. Στο NCHW conv2_2 δεν προστέθηκε factor64 ως full-channel control, αφού το reduction tile36 δεν θα επέτρεπε την εκτέλεση τέτοιου main block.

Οι περιορισμοί Un/Uk, η πληρότητα των registers και το75% είναι **ερευνητικές heuristics για το μέγεθος της σάρωσης**, όχι αποδείξεις ότι τα αποκλεισμένα kernels είναι αργότερα. Οι κανόνες ορθότητας είναι διαφορετικοί: σωστά bounds, πλήρης κάλυψη, νόμιμες εξαρτήσεις και ίδια operands.

Για οικονομία παραγωγής, το [pool_emit.py](pool_emit.py) αντικαθιστά επαναλαμβανόμενα AST deep copies με single-pass substitution. Το [pool_batch.py](pool_batch.py) επαναχρησιμοποιεί ολοκληρωμένα N16 custom σώματα για N32/N64 μόνο όταν συμφωνούν τα schedules, τα automatic tile bands και οι μη-batch διαστάσεις:

- N32: αλλάζουν το batch extent και τα point-loop bounds.
- N64: κρατούνται δύο εξωτερικά batch tiles32, με απόλυτους batch indices0…31 και32…63.
- Οι SIMD axes, τα άλλα cache tiles, τα unroll factors και τα MAC/load/slide σώματα διατηρούνται.

Τα δύο batch tiles είναι ξένα μεταξύ τους και καλύπτουν ακριβώς0…63. Η υλοποίηση αντιπαραβλήθηκε με24 υπάρχουσες scalar/RVV πηγές και έδωσε ίδιο C αγνοώντας formatting, χωρίς νέα runs. Το reuse εφαρμόστηκε σε1.876 τελικές πηγές. Η ταχύτερη AST substitution είχε επίσης συγκριθεί με11 ήδη ελεγμένα παραδείγματα με byte-identical C.

Τεκμήρια: [κανόνες](fpga/SWEEP_RULES.md), [generation-time snapshot](fpga/production/policy_snapshot.md), [batch reuse comparisons](fpga/production/batch_reuse_examples.json), [generator comparisons](fpga/production/generator_equivalence.json).

## 8. Η ανεξάρτητη reference και η επιλογή dataset

Δεν συγκρίναμε μόνο δύο kernels που προήλθαν από τον ίδιο generator. Η reference χρησιμοποιεί original weights `F[k,c,r,s]`, χωρίς το backward packing/flip του kernel, και κάνει scatter από κάθε dY προς το αντίστοιχο dX. Το kernel κάνει gather από padded dY με flipped weights. Οι δύο διαφορετικές διαδρομές συνδέονται με την εξίσωση της ενότητας1.

Το dataset έχει μη σταθερές τιμές που εξαρτώνται από batch/channel/spatial/tap indices. Πριν από το kernel ο O γεμίζει με poison1234567. Συγκρίνεται **κάθε έγκυρο στοιχείο dX**, όχι μόνο checksum. Ελέγχονται όλα τα samples της κάθε δοκιμαζόμενης περίπτωσης, καθώς και padding/bounds/garbage writes όπου εφαρμόζεται.

Η reference αθροίζει σε int64. Οι δοκιμαστικές τιμές είναι ακέραιες και ακριβώς αναπαραστάσιμες σε FP32:

```text
|dY| <= 35, |F| <= 6
maximum reduction terms = 64*3*3 = 576
absolute sum of term magnitudes <= 576*35*6 = 120960 < 2^24
```

Άρα τα γινόμενα και τα ενδιάμεσα αθροίσματα του συγκεκριμένου dataset παραμένουν ακριβή FP32 integers. Έτσι η exact comparison με int64 reference είναι κατάλληλη για να αποκαλύψει λάθη δεικτών, χαμένα taps, όρια, batch offsets και αρχικοποίηση, χωρίς να συγχέεται με σφάλμα στρογγυλοποίησης.

**Το όριο αυτής της επιλογής:** αποφεύγει σκόπιμα τις διαφορές rounding. Δεν δοκιμάζει γενικές μη ακέραιες τιμές, cancellation/extreme values ή ειδικές περιπτώσεις NaN/Inf. Το fused RVV FMA μπορεί να διαφέρει αριθμητικά από ξεχωριστό scalar multiply/add σε γενικά FP32 δεδομένα. Το παρόν δεν ισχυρίζεται bitwise ισότητα όλων αυτών των περιπτώσεων.

## 9. Τι ελέγχθηκε στην πράξη

| Στάδιο | Πραγματικό αποτέλεσμα | Τι τεκμηριώνει |
|---|---|---|
| Scalar Pluto matrix | 36/36 PASS | Και οι δύο policies, τρία layouts, δύο layers, N16/32/64 συμφωνούν με την ανεξάρτητη reference στο dataset |
| Βελτιωμένος host RVV model | 108/108 PASS | Επιλεγμένα kernels, bounds/lifetime/traffic, VL7 και επιλεγμένα VL1 edges |
| Βελτιωμένα RVV στο Spike | 24 kernels ×2 VLEN =48/48 PASS | Οι πραγματικές RVV εντολές του δείγματος συμφωνούν με τη reference σε VLEN256/4096 |
| Νέο τελικό joint Uk8 δείγμα | 6/6 host +12/12 Spike PASS | Εκπροσώπηση όλων των layouts/layers και batches16/32/64 με νέο reduction unroll |
| Παραγωγή με τελικούς κανόνες | 4.473/4.473 sources | Τα ζητούμενα configurations παράχθηκαν με τους στατικούς περιορισμούς του generator |
| Διαθέσιμο assembly | 965 objects, όλα audit PASS | Δεν βρέθηκαν double instructions, οι ελεγχόμενες vector/FP stack spill patterns ή παράνομες vector groups στα διαθέσιμα objects |

Οι965 audits περιλαμβάνουν κυρίως την προηγούμενη μαζική φάση πριν ζητηθεί δειγματοληψία. Η τελική διαδικασία έχει σχέδιο **24 αντιπροσωπευτικών assembly cases**, επαναχρησιμοποιεί ολοκληρωμένους ελέγχους και δεν επαναλαμβάνει όλα τα numeric/Spike runs. Οι μη μεταγλωττισμένες πηγές σημειώνονται `not_sampled`. Δεν ισχυριζόμαστε ότι όλα τα4.473 kernels εκτελέστηκαν ή ότι έγινε πλήρες binary deduplication.

Το host model ελέγχει τη σημασιολογία των vector primitives με C helpers. Το Spike εκτελεί τις πραγματικές cross-compiled RVV εντολές και ελέγχει αποτελέσματα/traps. Είναι συμπληρωματικά: κανένα από τα δύο δεν αντικαθιστά το άλλο. Τα έξι τελικά παραγόμενα σώματα του νέου δείγματος αντιστοιχίστηκαν στις ήδη δοκιμασμένες πηγές, χωρίς επανάληψη εκτέλεσης.

Τεκμήρια:

- [Scalar validation](paired/validation.json).
- [Host RVV model](quality/host_summary.json), [optimized Spike](quality/spike/summary.json).
- [Νέο host δείγμα](fpga/production_validation/host_summary.json), [νέο Spike δείγμα](fpga/production_validation/summary.json).
- [Σύνδεση τελικών πηγών με ελεγμένα σώματα](fpga/production/representative_source_identity.json).
- [Production summary](fpga/production/summary.json), [sample plan](fpga/production/audit_sample.json).

## 10. Πώς συνδέονται τα βήματα σε επιχείρημα ορθότητας

Η αλυσίδα είναι η εξής:

1. Η παράγωγος και η αλλαγή μεταβλητών ορίζουν τις απαιτούμενες συνεισφορές.
2. Η αντιστοίχιση layout και το Flat offset identity διατηρούν τις τιμές των έγκυρων λογικών στοιχείων.
3. Το tiling και τα main/cleanup loops πρέπει να αποτελούν ακριβή διαμέριση του πεδίου, με σεβασμό στις εξαρτήσεις.
4. Τα vector lanes αντιστοιχούν σε ανεξάρτητα outputs, και τα δυναμικά strips καλύπτουν ακριβώς τον άξονα.
5. Accumulator lifetime, operand identities και σειρά MACs ανά output διατηρούν τις σωστές συνεισφορές κατά το lowering.
6. Η ανεξάρτητη reference ελέγχει το τελικό αποτέλεσμα των εκτελούμενων παραδειγμάτων, ενώ το Spike ελέγχει και την πραγματική ISA υλοποίησή τους.
7. Manifests, source/tool hashes και snapshots συνδέουν τα αποτελέσματα με συγκεκριμένες πηγές και παραμέτρους, ώστε να μην αποδίδουμε PASS σε άλλο kernel.

Οι παραπάνω συνθήκες δίνουν αναλυτική αιτιολόγηση των μετασχηματισμών. Οι assertions και οι εκτελέσεις παρέχουν τεκμήρια ότι ο κώδικάς μας τις υλοποιεί στα εξετασμένα παραδείγματα. **Δεν έχουμε μηχανικά αποδείξει ότι η συνολική υλοποίηση ικανοποιεί όλες τις συνθήκες για κάθε δυνατή περίπτωση.**

Η προέλευση ενός kernel από Pluto, το σωστό πλήθος MACs, ένα checksum, η απουσία trap ή η υψηλή πληρότητα registers δεν αρκούν μόνα τους για αριθμητική ορθότητα. Αντίστοιχα, τα hashes εξασφαλίζουν ταυτοποίηση τεκμηρίων, όχι μαθηματική ορθότητα.

Δεν έχουν γίνει FPGA runs ή μετρήσεις κύκλων του dInput. Τα Spike instruction counts δεν είναι Ara/FPGA cycles. Η παραγωγή δεν αποδεικνύει βέλτιστο tiling/unroll, ταχύτερο layout ή απουσία hardware-specific προβλημάτων.

## 11. Αρχεία και διατύπωση για παρουσίαση

| Ρόλος | Αρχείο |
|---|---|
| Scalar ορισμός | conv_nchw.c, conv_nhwc.c, flat/conv_flat.c |
| Ανεξάρτητη reference | check.c, flat/check_flat.c |
| Πραγματικά Pluto schedules/tiles | paired/*/*/out.c, metadata.json, pluto.log |
| AST unroll και SIMD αναγνώριση | custom_rvv.py |
| Operand scheduling, slides/DB, accumulator seeding | rvv_schedule.py |
| Επιλογή συνδυασμών | select_pool.py, fpga/SWEEP_RULES.md |
| Οικονομία παραγωγής | pool_emit.py, pool_batch.py |
| Παραγωγή και δειγματοληπτικό assembly audit | produce_pool.py |
| Τελικές πηγές | fpga/production/<group>/<name>/rvv.c |
| Κατάλογος και provenance | fpga/production/kernels.csv, selected.json, manifest.json, provenance.json |

Προτεινόμενη διατύπωση:

> Ξεκινήσαμε από τον μαθηματικό ορισμό του convolution backward-data και κατασκευάσαμε scalar gather kernels για τρία layouts. Το Pluto παρήγαγε schedules και automatic cache tiling για FP32 και cache2 MiB. Στη συνέχεια εφαρμόσαμε dependence-checked output unroll-and-jam και explicit RVV lowering με δυναμικό strip mining, reuse των operands και σωστή διαχείριση των partial outputs. Η ορθότητα τεκμηριώθηκε με ανεξάρτητη int64 scatter reference, πλήρη σύγκριση των εξόδων στις δοκιμαζόμενες περιπτώσεις, host vector model και δειγματοληπτική εκτέλεση πραγματικών RVV kernels στο Spike. Παράχθηκαν4.473 παραλλαγές· η αξιολόγηση επίδοσης στο FPGA εκκρεμεί. Τα αποτελέσματα είναι ισχυρή πειραματική επιβεβαίωση στο εξετασμένο πεδίο, όχι τυπική απόδειξη για κάθε FP32 input ή απόδειξη βέλτιστης επίδοσης.

## Συμπληρωματική επιθεώρηση παραγόμενου RVV

Το [code review οκτώ kernels](code_review/README.md) συγκρίνει τις πραγματικές C/assembly ακολουθίες με τα forward patterns και καταγράφει συγκεκριμένα main-body load/slide/FMA counts. Δεν προστέθηκαν νέα numeric ή Spike runs. Καταγράφεται επίσης integer address/stack overhead στα μεγάλα unrolls, που δεν καλύπτεται από το στατικό vector-register budget.
