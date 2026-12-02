> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# Handoff: Pluto fusion, ReLU, training BN, pooling και RVV στον Ara

Ημερομηνία παράδοσης: **2026-11-16**. Workspace: **`/home/stavros/pluto_work`**.

Το παρόν απευθύνεται σε νέο agent χωρίς ιστορικό συνομιλίας. Περιγράφει τον στόχο, τις αποφάσεις του χρήστη, τα πραγματικά πειράματα, τα αρχεία που πρέπει να διαβάσει, την ισχύ των αποδείξεων και τα επόμενα βήματα. Είναι η συγκεντρωτική παράδοση· τα επιμέρους reports και logs παραμένουν οι πηγές για τις ακριβείς εκτελέσεις.

**Στην προετοιμασία αυτού του handoff έγιναν αναγνώσεις αρχείων, καταγραφή git state και SHA256 διασταύρωση παλιών reports με τα σημερινά C. Δεν επανεκτελέστηκαν Pluto, TileMind, native kernels, Spike, Verilator ή FPGA.**

## 0. Πρώτη ανάγνωση για τον επόμενο agent

Αν πρέπει να ξεκινήσεις γρήγορα:

1. Διάβασε τις ενότητες 1–5 για το συμβόλαιο του έργου και την τρέχουσα κατάσταση.
2. Δες τα **τρία συγκεντρωμένα NHWC conv2_2 BN versions** στην ενότητα 11.
3. Δες τα **τρία τελικά pooling outputs** στην ενότητα 12. Είναι τα νεότερα παραδείγματα πραγματικού fusion, όχι RVV kernels.
4. Διάβασε τις ενότητες 13–17 πριν προτείνεις vectorization, χειροκίνητο interchange ή νέο tiling.
5. Ακολούθησε το validation/provenance πρωτόκολλο των ενοτήτων 19–21. Τα παλιά PASS δεν αρκούν χωρίς ταίριασμα hash.
6. Για επόμενη υλοποίηση χρησιμοποίησε την ενότητα 23. Η τελευταία εντολή του χρήστη εδώ ήταν **να γραφτεί αυτό το report**, όχι να εκτελεστεί νέο πείραμα ή board sweep.

### Η ουσία της κατάστασης

- Έχουμε αρκετές **αριθμητικά ελεγμένες scalar C μετατροπές** forward→ReLU→training BN, και πλέον BN→max pooling.
- Δεν έχουμε ακόμη ολοκληρωμένο **fused RVV lowering**, fused unroll generator, register allocation ή FPGA measurement binaries γι’ αυτές τις μετατροπές.
- Το stock Pluto μπορεί να δώσει χρήσιμο fusion, αλλά δεν επιλέγει σταθερά τον επιθυμητό contiguous vector άξονα σε όλες τις φάσεις.
- Τα `#pragma vector always` είναι υποδείξεις του Pluto. Δεν αποδεικνύουν RVV instructions, register residency, αποφυγή spills ή ταχύτερο Ara kernel.
- Το μέγιστο fusion και η επιθυμητή εσωτερική σειρά loops είναι διαφορετικοί στόχοι. Πολλά πειράματα πετυχαίνουν μέρος του ενός εις βάρος του άλλου.
- Για NCHW/FLAT ο χρήστης δέχθηκε ως κατεύθυνση το στοχευμένο MAC interchange και δικό μας RVV reduction handling. Δεν έχει υλοποιηθεί ως ολοκληρωμένος νέος generator.
- Για NHWC εξετάστηκαν και χωριστές φάσεις, επειδή το κοινό εξωτερικό k του maxfuse δυσκολεύει το εσωτερικό channel vectorization.
- Με pooling προέκυψαν **3/3 νέα ελεγμένα outputs** από canonical scalar inputs. Η επανεισαγωγή των προηγούμενων generated bodies δεν ολοκληρώθηκε στα συγκεκριμένα resource limits.
- Δεν υπάρχει μετρημένη επιτάχυνση αυτών των fusions. Δεν έχει επιλεγεί νικητής από FPGA measurements.

## 1. Στόχος και δεσμεύσεις του χρήστη

### 1.1 Τι θέλουμε να πετύχουμε

Να μελετήσουμε και τελικά να υλοποιήσουμε forward fusion του MiniVGGNet για Ara/RVV, διατηρώντας:

- σωστή αριθμητική και τη σειρά του δικτύου,
- όσο γίνεται χρήσιμο κοινό scheduling/locality μεταξύ φάσεων,
- κατάλληλο output vector axis για κάθε layout,
- συμβατότητα με μελλοντικά LLC tiles και register blocking,
- ελάχιστο δικό μας κώδικα και **χωρίς patches στα εργαλεία**.

Η γενική επιθυμητή ροή του project είναι:

```text
scalar kernel / fused SCoP
    ↓ stock Pluto: scheduling / επιλεγμένο fusion
σταθεροποίηση και έλεγχος schedule / vector axis
    ↓ δικός μας adapter → unchanged TileMind solver
LLC tile sizes για τις πραγματικά tilable coordinates
    ↓ stock Pluto + tile.sizes + identity/nounrolljam
tiled scalar C
    ↓ δικό μας RVV lowering / register blocking / unrolling
RVV source → validation → δίκαια measurement binaries → FPGA measurements
```

Αυτή είναι κατεύθυνση. **Δεν έχει ολοκληρωθεί end-to-end για το πλήρες fused BN/pooling πρόγραμμα.** Έγιναν και πειράματα διαφορετικής σειράς σταδίων, τα οποία περιγράφονται παρακάτω.

### 1.2 Αποφάσεις που δεν πρέπει να αγνοηθούν

- Δεν χρησιμοποιούμε το παλιό Pluto automatic-tiling patch ως λύση. Ο στόχος είναι αλλαγή/επιλογή μοντέλου χωρίς patch του Pluto.
- Δεν θέλουμε patches στο TileMind: θα απαιτούσαν επιπλέον αιτιολόγηση και συντήρηση.
- Το tiling εφαρμόζεται από **stock Pluto μέσω `tile.sizes`**, όχι από τον TileMind solver.
- Η cache μοντελοποιείται σε **LLC bytes**. Sets/lines/associativity είναι εκτός του συμφωνημένου μοντέλου.
- Δεν αλλάζουμε cache tiles απλώς για να χωρέσουμε ένα register unroll.
- Δεν προσθέτουμε pragma σε loop με reduction και το ονομάζουμε ανεξάρτητο SIMD loop.
- Δεν καταργούμε απαιτούμενους backward buffers χωρίς έλεγχο των καταναλωτών τους.
- Δεν θεωρούμε ότι ένα schedule που πέτυχε σε ένα layer/layout γενικεύεται αυτόματα σε όλα.
- Ο χρήστης θέλει πραγματικά στοιχεία, όχι καθησυχαστικές γενικεύσεις. Όταν υπάρχει ουσιαστική ασάφεια πρέπει να ερωτάται.
- Δεν ξεκινάμε FPGA run επειδή ένας scalar host checker πέρασε. Η παρούσα fusion εργασία δεν περιλαμβάνει άδεια για νέα board sweep.

### 1.3 Τι είναι εκτός αυτής της παράδοσης

Υπάρχουν στο repository πολλά παλαιότερα convolution/FC RVV kernels, dInput/dWeights sweeps, update kernels, board workers και θέματα FLAT split/slides. Δεν προκύπτει από την ύπαρξή τους ότι τα **νέα fused prototypes** έχουν αντίστοιχους έτοιμους drivers ή μετρήσεις. Μην αντικαταστήσεις παλιά measurement kernels/run plans με τα παρόντα C.

Οι παλιές χαμένες scratch υλοποιήσεις `s2_flow.py`, `s2_dinput.py`, `review_model.py` και τα χαμένα runs δεν είναι απαιτούμενα artifacts του fusion handoff. Δεν αναζητήθηκαν/ανακατασκευάστηκαν εδώ.

## 2. Πειραματικό πεδίο, διαστάσεις και layout

| Περίπτωση | Batch | Input channels/features | Output channels/features | Spatial |
|---|---:|---:|---:|---|
| conv1_2 | 32 | 32 | 32 | 32×32 output, 3×3 stride1 pad1 |
| conv2_2 | 32 | 64 | 64 | 16×16 output, 3×3 stride1 pad1 |
| FC1 | 32 | 4096 | 512 | matrix, BN spatial size=1 |
| Standalone BN1/BN2 probe | 32 | 32 channels | 32 channels | S=1024 |

Αυτά τα fusion experiments δεν αφορούν conv1_1/conv2_1/FC2. Τα νεότερα pooling experiments έγιναν **μόνο στο conv2_2**.

### 2.1 Οι φυσικές προσβάσεις

| Layout | Activations/output | Convolution weights | Επιθυμητός contiguous vector axis |
|---|---|---|---|
| NCHW | `[n][k][y][x]` | `[k][c][r][s]` | output width x |
| NHWC | `[n][y][x][k]` | `[r][s][c][k]`, RSCK | output channel k |
| FLAT | `[n][k][t]`, row pitch H+2 στα συγκεκριμένα square layers | `[k][c][r][s]` | stream t, με προσοχή σε guards |
| FC1 | `[n][p]`, W `[j][p]` | matrix `[4096][512]` | output feature p |

Όταν λέμε εσωτερικό vector axis εννοούμε τη διάσταση που θα καλύπτει κάθε RVV instruction, όχι τον μελλοντικό strip loop που προχωρά κατά VL.

### 2.2 FLAT stream και valid pixels

| Layer | Stream R/O ανά n,k | Valid pixels | Πλήθος δειγμάτων για BN ανά k |
|---|---:|---:|---:|
| conv1_2 | 32×34=1088 | 1024 | 32×1024=32768 |
| conv2_2 | 16×18=288 | 256 | 32×256=8192 |

Οι δύο overcomputed/guard θέσεις ανά γραμμή δεν είναι κανονικά spatial pixels. Δεν συμμετέχουν σε mean/variance ή pooling. Στη direct BN εκδοχή χρησιμοποιείται `R[n][k][y*(H+2)+x]` με `x<W`, και γράφονται dense Xnorm/Y.

### 2.3 Η σειρά του μοντέλου

Στο συγκεκριμένο project η σειρά είναι **convolution → ReLU → BN → max pool** στα σχετικά blocks. Επαληθεύεται στο [main.c](../networks/minivggnet/src/main.c), στις κλήσεις γύρω από conv2/BN2/pool1 και conv4/BN4/pool2.

Δεν πρέπει να αντικατασταθεί με τη συχνή αλλά διαφορετική σειρά convolution→BN→ReLU. Στο FC1 η BN5 είναι matrix/feature BN, με reduction μόνο στο batch, όχι spatial BN εικόνας.

## 3. Εργαλεία, provenance και δικός μας κώδικας

### 3.1 Upstream εργαλεία

| Εργαλείο | Path | Κατάσταση που επαληθεύτηκε για το handoff |
|---|---|---|
| Pluto default build | `/home/stavros/pluto/polycc` | Git HEAD `dc462163c8b4fc97d378a4d245d1a64741cb4111` |
| Pluto GLPK build | `/home/stavros/pluto_glpk/polycc` | Ίδιο Git HEAD, ξεχωριστό GLPK-enabled build |
| TileMind | `/home/stavros/TileMind` | Git HEAD `29eccd85ad47751124593f07d158099d15c035a4`, clean `git status --short` |
| TileMind Python | `/home/stavros/.venvs/tilemind/bin/python` | Περιβάλλον της υπάρχουσας ενσωμάτωσης |

Τα Pluto superprojects δεν δείχνουν tracked δικές μας αλλαγές στα παραπάνω sources. Το git status όμως αναφέρει untracked περιεχόμενο στα submodules cloog-isl/isl/openscop/pet/polylib και `build.log` στο GLPK build. **Δεν δηλώνουμε ότι ελέγχθηκαν όλα τα nested repositories ως απολύτως pristine.** Τα ακριβή git statuses καταγράφηκαν στο audit JSON της ενότητας 19.

Στα παρόντα fusion πειράματα δεν εφαρμόστηκε tool patch. Η αλλαγή policy, τα `.fst`/`.precut`, τα adapter configs και η χρήση διαφορετικού ήδη εγκατεστημένου solver/build δεν είναι patches.

### 3.2 Τι κάνει ο δικός μας κώδικας

- Προετοιμάζει shaped scalar arrays/SCoPs από τις πράξεις του χρήστη ή πραγματικά προηγούμενα outputs.
- Κάνει alpha-renaming των generated iterators για ασφαλή επανεισαγωγή.
- Αφαιρεί παλιές vector υποδείξεις πριν από νέα scheduling passes.
- Σε συγκεκριμένα diagnostics κανονικοποιεί affine lower bounds ή γράφει ισοδύναμο canonical scalar input.
- Καλεί τα upstream executables με καταγεγραμμένα flags και resource limits.
- Δημιουργεί ελεγχόμενο `.fst`/`.precut` όπου αυτό δηλώνεται ρητά.
- Ελέγχει loop/access placement, αριθμητική, bounds και source hashes.

Τα `input.c`, `ilp_params.py`, configs, metadata, AUDIT/CHECKS/provenance και reports είναι δικά μας artifacts. Τα πραγματικά `out.c` παράγονται από stock Pluto, εκτός από τις ρητά δηλωμένες **συνθέσεις δύο ανεξάρτητων outputs** στο ίδιο function. Αυτές οι συνθέσεις δεν παρουσιάζονται ως ένα ενιαίο Pluto invocation.

### 3.3 TileMind interface, μόνο όσο αφορά το fusion

Ο επιλεγμένος upstream solver είναι `/home/stavros/TileMind/linear-algebra/blas/gemm/benchmark_ilp_auto.py`. Στις γραμμές 11–31 ελέγχει αν υπάρχει `ilp_params.py` στο cwd: αν υπάρχει, παραλείπει το upstream frontend και εισάγει τις παραμέτρους. Αυτό είναι υπαρκτή upstream δυνατότητα.

Η τρέχουσα ενσωμάτωση είναι στο [tools/tilemind](../tools/tilemind/README.md): `probe.py`, `input_parser.py`, `kernel.py`, `frontend.py`, `solve.py`, `flow.py`, `matrix.py`. Κάποια παλιά εσωτερικά κείμενα αναφέρουν ακόμη `tss/tilemind`; χρησιμοποίησε τα σημερινά πραγματικά paths.

Το LLC byte-box footprint του adapter είναι **δικό μας μοντέλο**, όχι κάτι που ο upstream solver συνάγει αυτόματα από το fused C. Το interface επιτρέπει να του δώσουμε μεταβλητές, constraint expressions και objective χωρίς patch. Δεν σημαίνει ότι κάθε generated πολυφασικό/skewed C γίνεται δεκτό από τον υπάρχοντα parser.

## 4. Απαραίτητες διακρίσεις

| Έννοια | Τι σημαίνει εδώ | Τι δεν αποδεικνύει |
|---|---|---|
| Fusion | Statements μοιράζονται τμήμα schedule/loops | Ότι αφαιρέθηκαν τα intermediate stores |
| Maxfuse | Ζητά το maximal fusion heuristic του tool | Καθολικά μέγιστο ή ταχύτερο schedule |
| Vector order | Ο επιθυμητός άξονας είναι κατάλληλα εσωτερικός | Ότι εκδόθηκε SIMD instruction |
| Vector pragma | Το Pluto σημείωσε loop ως vectorizable | Contiguous accesses ή πραγματικό RVV register allocation |
| Tiling | Δημιουργία πραγματικών blocks από tilable bands | Απλό offset loop, peeling ή μεγάλο envelope |
| Register blocking | Ζωντανοί accumulators/temporaries στους vector registers | Αυτόματη διατήρηση LLC footprint |
| Native PASS | Αριθμητική ισοδυναμία στα συγκεκριμένα host datasets | Απόδοση ή συμπεριφορά Ara/Spike/FPGA |
| Hash MATCH | Το σημερινό source είναι ίδιο με το ελεγμένο source | Νέα εκτέλεση του checker |

Ο κώδικας μπορεί να έχει περισσότερα pragmas και χειρότερο για τον στόχο μας vector axis. Χαρακτηριστικό παράδειγμα: pragma πάνω στο channel k ενός NCHW output, άρα strided accesses, αντί στο contiguous x.

Τα `t1,t2,...` είναι generated schedule coordinates, όχι σταθερά ονόματα logical axes. Η ερμηνεία γίνεται από πραγματικούς subscripts και loop bounds. Scalar phase coordinates μπορεί να εμφανίζονται στο log χωρίς αντίστοιχο `for`.

## 5. Συνοπτική εξέλιξη των δοκιμών

| Βήμα | Ερώτημα | Κύριο αποτέλεσμα |
|---|---|---|
| Standalone BN | Μπορεί να παραχθεί σωστό scalar BN+pragma; | Ναι για normalization, όχι αυτόματες vector reductions mean/variance |
| Forward+ReLU | Διατηρείται σωστός MAC/epilogue και vector axis; | 7 cases με σωστό axis μετά από πρόσθετο envelope pass |
| Προσθήκη BN | Αρκεί να προστεθεί μετά το ήδη vector-ordered forward; | Όχι· το νέο scheduling μπορεί να ξαναλλάξει τη σειρά |
| FLAT compaction roundtrip | Είναι ασφαλής η επανεισαγωγή generated guards; | Βρέθηκε πραγματική απώλεια guard και bounds failures |
| Smart/nofuse/typed/hybrid | Υπάρχει policy που λύνει συνολικά το πρόβλημα; | Διαφορετικά tradeoffs/αποτυχίες ανά layout και layer, όχι καθολική λύση |
| `.precut` / `.fst` | Μπορεί να καθοδηγηθεί stock Pluto; | Ναι, αλλά η καθοδήγηση είναι δική μας και αλλάζει fusion/order |
| Tiling πριν από BN | Κλειδώνουν τα tiles και ο vector axis; | Tile bounds διατηρούνται, το k ξαναβγαίνει εξωτερικά |
| Fusion πρώτα, vector pass μετά | Διατηρείται το maximal fusion; | notile δεν διορθώνει MAC· envelope φέρνει k μέσα αλλά διανέμει φάσεις |
| Κοινό TK=16 | Αρκεί το ίδιο channel tile conv/BN; | Συγχωνεύει kb **και** k· δεν λύνει μόνο του το desired order |
| Pooling | Γίνεται fusion στο τέλος του BN; | Ναι σε 3 canonical cases, με διαφορετικό spatial schedule ανά layout |

## 6. Standalone spatial BN: η βάση αναφοράς

Αρχεία: [training C](../batchnorm/minivggnet/bn1/fwd/pluto_fusion_20261115/training/out.c), [inference C](../batchnorm/minivggnet/bn1/fwd/pluto_fusion_20261115/inference/out.c), [αναλυτικό report](../batchnorm/minivggnet/bn1/fwd/pluto_fusion_20261115/README.md).

### 6.1 Προσαρμογή του αρχικού scalar κώδικα

Ο χρήστης έδωσε scalar BN με `op->` pointers και optional double accumulations. Το explicit double branch αφαιρέθηκε, και training/inference έγιναν χωριστά shaped SCoPs. Δεν χρησιμοποιήθηκε ως είσοδος η ήδη χειρόγραφη RVV υλοποίηση του network.

Η πρώτη προσπάθεια με private block-local scalars παρήγαγε exit0 αλλά ελλιπές/μη μεταγλωττίσιμο C: έλειπαν υπολογισμοί και εμφανίζονταν αδήλωτα ονόματα. Το exit0 δεν αντιμετωπίστηκε ως επιτυχία. Τα diagnostics παραμένουν στον αντίστοιχο φάκελο.

Η επιτυχημένη προσαρμογή κάνει τα εξαρτώμενα temporaries ρητούς πίνακες: sum, variance_sum και inv_std[n][c]. Τα diff expressions επαναλαμβάνονται αντί να εισαχθούν ως χαμένοι local scalars. Αυτό είναι workaround **στη δική μας είσοδο**, όχι patch του PET/Pluto.

### 6.2 Τι παρήγαγε

- Κοινό outer channel loop για training.
- Mean με αρχική σειρά batch→spatial, scaling και EMA mean.
- Variance με ολοκληρωμένη mean, scaling και EMA variance.
- Normalization/output με spatial vector pragmas και store του Xnorm για backward.
- Καμία αυτόματη μετατροπή των scalar statistics σε RVV partial vectors/horizontal reductions.
- Ο inv_std παραμένει ανά n,c· δεν έγινε αυτόματο hoisting σε μία πράξη ανά κανάλι.
- Shifted bounds batch31..62/63..93 είναι schedule offsets, όχι cache tiles.

**4/4 native programs PASS**, input/output training και inference, τρία datasets. Στο inference ελέγχθηκε και ότι τα training-only intermediates/statistics δεν αλλάζουν.

### 6.3 Μαθηματικό συμβόλαιο training

```text
M = batch * valid_spatial
mean[k] = sum(R[n,...,k]) / M
var[k]  = sum((R[n,...,k]-mean[k])²) / M
running_mean = (1-momentum)*old_running_mean + momentum*mean
running_var  = (1-momentum)*old_running_var + momentum*(var*M/(M-1))
Xnorm = (R-mean) / sqrt(var+epsilon)
Y = gamma*Xnorm + beta
```

Normalization χρησιμοποιεί biased batch variance· η running variance δέχεται Bessel correction. Momentum0.1, αρχικό EPSILON literal `0.00001`. Η αφαίρεση του double accumulation branch δεν σημαίνει ότι εξαφανίστηκαν όλες οι implicit C double promotions. Μην αλλάξεις σε `1e-5f` ή fused arithmetic και υποθέσεις bitwise ισοδυναμία χωρίς έλεγχο.

## 7. Forward + ReLU και σταδιακή προσθήκη BN

### 7.1 Forward+ReLU μόνο

[Cases](../experiments/fusion/minivggnet_forward_relu_20261115/cases.json): FC1 και conv1_2/conv2_2 × NCHW/NHWC/FLAT, σύνολο 7.

Το αρχικό maxfuse δεν έδωσε vector pragmas. Το πρόσθετο identity/intratileopt/full-envelope pass έδωσε 3 stock pragmas ανά case: bias, MAC και ReLU, με σωστό output axis. Τα αρχικά input/output έχουν [14/14 native PASS](../results/fusion/minivggnet_forward_relu_20261115/CHECKS.json), ενώ τα πρόσθετα vector outputs καταγράφονται στο vector-review report.

Representative paths:

- `conv/minivggnet/{conv1_2,conv2_2}/fwd_relu/{NCHW,NHWC,FLAT}/pluto_fusion_20261115/{out.c,vectorization/out.c}`.
- `fc/minivggnet/fc1/fwd_relu/pluto_fusion_20261115/{out.c,vectorization/out.c}`.

Η ReLU είναι SELECT `O>0 ? O : 0` μετά από **ολόκληρη** τη reduction. Δεν αντικαταστάθηκε με scalar multiply mask. Δεν εφαρμόζεται σε partial sums.

### 7.2 BN πάνω στο πραγματικό vector-ordered forward output

Το staged flow επαναχρησιμοποίησε πραγματικό προηγούμενο C, πρόσθεσε τα BN statements στο ίδιο SCoP και εκτέλεσε νέο maxfuse. Αυτό **μπορεί να ξαναλλάξει** το προηγούμενο vector order.

| Case | Μετά το επιπλέον vector-order pass |
|---|---|
| FC1 + BN5 | Feature-axis MAC/ReLU, 17 pragmas |
| conv1_2 NHWC | Channel-axis MAC/ReLU, 14 pragmas |
| conv2_2 NHWC | Channel-axis MAC/ReLU, 35 pragmas λόγω splitting/peeling |
| conv1_2/conv2_2 NCHW | Δεν αποκαταστάθηκε ο ζητούμενος width MAC/ReLU χειρισμός |
| conv1_2/conv2_2 direct FLAT | 4 pragmas, ReLU/normalization marked, MAC χωρίς επιθυμητό pragma |

Βασικός χάρτης: [cases_staged.json](../experiments/fusion/minivggnet_forward_relu_bn_20261115/cases_staged.json). Τα αντίστοιχα directories είναι `fwd_relu_bn/LAYOUT/pluto_fusion_20261115/from_vector_relu/`. Το direct FLAT ακολουθεί το διαφορετικό path της ενότητας 8.

### 7.3 Γιατί το BN αλλάζει το πρόβλημα

Στο NCHW/FLAT ένα spatial vector περιέχει στοιχεία του ίδιου καναλιού. Η ReLU είναι στοιχειακή, αλλά το `bn_sum[k] += R[...]` μέσα στον ίδιο loop είναι reduction. Το κοινό loop δεν γίνεται ανεξάρτητο με ένα pragma.

Αυτό δεν απαγορεύει τη vectorization της convolution ή το register-resident BN reduction. Εξηγεί γιατί η συγκεκριμένη scalar δομή δεν είναι απλός parallel width loop. Η variance περιμένει την ολοκληρωμένη mean και το normalization την ολοκληρωμένη variance του αντίστοιχου καναλιού.

Στο NHWC διαφορετικά vector lanes μπορούν να αντιστοιχούν σε διαφορετικά κανάλια και διαφορετικούς BN accumulators. Όμως το maximal channel pipeline συχνά βάζει το k εξωτερικά, απομακρύνοντάς το από την επιθυμητή contiguous innermost θέση.

### 7.4 Δεν γενικεύουμε από ένα layer

Παρατηρήθηκαν διαφορετικά phase cuts μεταξύ conv1_2 και conv2_2, διαφορετικό peeling και διαφορετική επιτυχία DFP policies. Επιβεβαιώθηκε ο conservative fallback μηχανισμός του scheduler, όχι η ακριβής inequality/tie που προκάλεσε κάθε διαφορά. Δεν προκύπτει ότι το ένα layer έχει μαθηματικά διαφορετικό BN ούτε ότι TileMind/VLEN επέλεξαν αυτά τα fusions.

## 8. FLAT compaction: έγκυρη διαδρομή και μη έγκυρα diagnostics

### 8.1 Το πραγματικό σφάλμα

Η αρχική compaction διαδρομή έγραψε dense `D[n][k][y][x]` από valid R positions. Τα πρώτα input/output πέρασαν native αριθμητική και bounds checks. Με την επανεισαγωγή του generated compaction C χάθηκε guard που απέκλειε τις stream guard στήλες.

Ο bounds sanitizer εντόπισε column index32 σε array width32 και index16 σε width16. Η συνέχεια BN κληρονόμησε το πρόβλημα. Η απώλεια guard παρατηρήθηκε και σε identity/no-tiling diagnostic. Δεν απομονώθηκε ο ακριβής υπεύθυνος ανάμεσα σε extraction/representation/code generation.

**Μη χρησιμοποιήσεις ως έτοιμα kernels** τα `01_compaction/vectorization` και `02_bn` του `pluto_staged_20261115`. Είναι σκόπιμα διατηρημένα αποτυχημένα diagnostics. Το [report](../experiments/fusion/flat_staged_bn_20261115/README.md) εξηγεί τα 4/10 PASS και 6 bounds failures.

### 8.2 Η valid direct BN διαδρομή

Τα mean/variance διαβάζουν απευθείας `R[n][k][y*(H+2)+x]`, μόνο valid x, και normalization γράφει dense Xnorm/Y. Δεν χρειάζεται ενδιάμεσο D.

- [conv1_2 direct BN](../conv/minivggnet/conv1_2/fwd_relu_bn/FLAT/pluto_staged_20261115/03_bn_direct/out.c).
- [conv2_2 direct BN](../conv/minivggnet/conv2_2/fwd_relu_bn/FLAT/pluto_staged_20261115/03_bn_direct/out.c).

Input/output/vector-output και στα δύο layers: [6/6 native PASS με bounds](../results/fusion/flat_staged_bn_direct_20261115/CHECKS.json).

Στον MAC η σειρά ήταν c→r→t→s αντί για c→r→s→t. Τα logs αναγνωρίζουν τον t ως parallel candidate, αλλά η heuristic επιλέγει normalization loop με καλύτερο score που είναι ήδη innermost, και δεν επιστρέφει μετά για να βελτιώσει τον MAC. Τα scores18/64 είναι heuristics του Pluto, όχι κύκλοι Ara.

### 8.3 Μονοπέραστο maxfuse με explicit compaction

[flat_full_max_20261115](../experiments/fusion/flat_full_max_20261115/README.md): ένα αρχικό SCoP με forward/ReLU/compaction/BN, χωρίς επανεισαγωγή generated compaction. Το conv1_2 παρήγαγε ελεγμένο C, με κοινό k και compaction+mean fusion, αλλά χωρίς επιθυμητό MAC axis. Το conv2_2 δεν ολοκλήρωσε στο CPU60s. Δύο inputs και ένα output: 3/3 native PASS με bounds.

Μην συγχέεις αυτό το έγκυρο conv1_2 output με τα invalid roundtrip diagnostics. Μην αποδίδεις το νέο πρόβλημα guard στα παλιά μετρημένα FLAT implementations χωρίς νέα στοιχεία.

## 9. Fusion policies: πραγματικά αποτελέσματα ανά layout

### 9.1 Σημασία των επιλογών

| Επιλογή | Χειρισμός |
|---|---|
| `--maxfuse` | Επιθετικό κοινό fusion μέσω του default scheduler |
| `--smartfuse` | Ενδιάμεση heuristic, μπορεί να διανείμει περισσότερο τις φάσεις |
| `--nofuse` | Διανομή ανά SCC· δεν σημαίνει ότι κάθε scalar statement έχει εντελώς ανεξάρτητο loop |
| `--typedfuse` | Άλλη DFP fusion/permutation διαδρομή, προστατεύει parallelism |
| `--hybridfuse` | Typed στο εξωτερικό και maxfuse στα εσωτερικά επίπεδα της αντίστοιχης framework διαδρομής |

**Typed και hybrid δεν είναι το ίδιο.** Απλώς χρησιμοποιούν κοινό DFP/GLPK route στα εγκατεστημένα builds. Το GLPK είναι LP/MIP solver, όχι fusion policy ή cache model. Το ότι εγκαταστάθηκε εκ των υστέρων δεν κάνει το default `~/pluto/polycc` να το χρησιμοποιεί αυτόματα.

Το DFP assertion είναι αποτυχία του tool transformation. Δεν είναι numerical FAIL του kernel και δεν εξηγείται ως «φταίει το floating point». Δεν έχει απομονωθεί γενικό fix και δεν εφαρμόστηκε patch.

Το ακριβές error των σχετικών logs είναι `framework-dfp.c:2792: find_permutable_dimensions_scc_based: Assertion '0' failed`. Στη σχετική upstream διαδρομή η κλήση `scale_shift_permutations` δεν έδωσε colored dimensions και ο κώδικας καταλήγει στο assert. Η παρατήρηση αυτής της συνθήκης δεν ισοδυναμεί με απομονωμένη root cause για κάθε input.

### 9.2 Direct FLAT+BN

| Policy | conv1_2 | conv2_2 | Fusion tradeoff |
|---|---|---|---|
| Max baseline | MAC χωρίς επιθυμητό t pragma | Ίδια βασική εικόνα | Κοινό channel pipeline |
| Smart | Innermost stream MAC/ReLU pragmas | Το ίδιο | Περισσότερα διανεμημένα nests |
| Nofuse | Innermost stream MAC/ReLU pragmas | Το ίδιο | Ακόμη περισσότερο fission |

Smart outputs έχουν 9 pragmas και περίπου11 top-level nests· nofuse12 pragmas και14 nests στα συγκεκριμένα cases. Τα fusion/vector outputs των δύο policies επί δύο layers έχουν [8/8 PASS](../results/fusion/fusion_policy_20261115/CHECKS.json), με bounds checks. Δεν αποδείχθηκε ταχύτερη εκτέλεση.

### 9.3 NCHW+BN

| Policy | conv1_2 πρώτο output | conv2_2 πρώτο output |
|---|---|---|
| Typed | DFP assertion, χωρίς C | C με MAC/ReLU width pragmas, 7 pragmas συνολικά |
| Hybrid | DFP assertion, χωρίς C | C με width MAC/ReLU, MAC splitting, 8 pragmas |
| Smart | Width MAC pragma, ReLU fused με mean χωρίς pragma | Ίδια βασική εικόνα |

Typed/hybrid conv2_2 outputs έχουν 2/2 native PASS. Το προαιρετικό επόμενο identity/envelope tiling pass απέτυχε με exit1 μετά από λίγα δευτερόλεπτα, όχι με resource timeout. **Η αιτία αυτού του δεύτερου failure παραμένει άγνωστη** και δεν ταυτίζεται αυθαίρετα με το conv1_2 DFP assertion.

Smart και στα δύο layers ολοκληρώνει και το δεύτερο vector pass: ο MAC μένει width-vectorizable, αλλά η fused ReLU+mean αποκτά pragma στο **strided channel k** του NCHW. Αυτό δεν είναι το επιθυμητό contiguous width vectorization. Τα τέσσερα outputs έχουν 4/4 native PASS.

[Αναφορά/paths NCHW policies](../experiments/fusion/nchw_policy_20261115/README.md). Η παλιά φράση της αναφοράς ότι `.fst/.precut` δεν δοκιμάστηκαν «εδώ» αφορά εκείνη τη φάση· δοκιμάστηκαν αργότερα στην ενότητα 10.

### 9.4 NHWC+BN — μόνο πρώτα fusion outputs

| Policy | conv1_2 | conv2_2 |
|---|---|---|
| Smart | C, χωρίς MAC/ReLU pragma | C, χωρίς MAC/ReLU pragma |
| Typed | DFP assertion, χωρίς C | C, σωστό k pragma στη ReLU, χωρίς MAC pragma |
| Hybrid | DFP assertion, χωρίς C | DFP assertion, χωρίς C |

Smart MAC: n,y,x,r,k,affine_s,c. ReLU fused με mean σε channel-outer spatial loops, χωρίς pragma. Normalization έχει σωστό innermost k. Συνολικά7 pragmas, αλλά όχι channel-vectorized convolution.

Typed conv2_2: k έξω από reductions στον MAC, ReLU με contiguous k pragma, χωριστές BN phases. Το normalization pragma είναι στο image-width x με σταθερό k, δηλαδή stride K floats. Συνολικά6 pragmas.

Τα τρία generated C έχουν [3/3 native PASS με bounds](../results/fusion/nhwc_policy_20261115/CHECKS.json). Δεν έγινε δεύτερο vector-order pass σε αυτή τη σύγκριση. [Report και links](../experiments/fusion/nhwc_policy_20261115/README.md).

## 10. Καθοδήγηση μέσω `.precut` και `.fst`

### 10.1 Upstream interface

Τεκμηρίωση: [Pluto README](/home/stavros/pluto/README.md:313). Τα config files πρέπει να υπάρχουν στο cwd της εκτέλεσης. Το `.fst` υπερισχύει αν υπάρχουν και τα δύο. Το `--nofuse` μπορεί να επιβάλει distribution παρά τα configs. Μην βάλεις σχόλια μέσα στα numeric config files: ο parser δεν τα υποστηρίζει γενικά.

- `.fst`: partition των statement IDs σε ομάδες. IDs0-based· η ένωση πρέπει να καλύπτει όλα τα statements χωρίς επαναλήψεις. Με maxfuse επιχειρεί fusion μέσα στις ομάδες, με διανομή ανάμεσα στις ομάδες.
- `.precut`: partial ή full affine transformation ανά statement, το οποίο το Pluto μπορεί να συμπληρώσει. Μπορεί να ορίσει και loop order, όχι μόνο fusion grouping.

Το configuration είναι δική μας καθοδήγηση μέσω upstream interface. Δεν αποδίδουμε το επιλεγμένο schedule ως αυτόματη ανακάλυψη του Pluto.

### 10.2 Το πραγματικό NCHW conv1_2 `.precut` πείραμα

[Output](../experiments/fusion/nchw_guided_20261115/conv1_2/precut/out.c), [config](../experiments/fusion/nchw_guided_20261115/conv1_2/precut/.precut), [report](../experiments/fusion/nchw_guided_20261115/README.md).

Δώσαμε 11 coordinates για καθένα από14 statements:

```text
k, channel_phase, n, sample_phase, y, row_phase,
c, affine_r, affine_s, x, operation_order
```

Το αποτέλεσμα κρατά κοινό εξωτερικό k και φέρνει MAC x innermost, με4 pragmas bias/MAC/ReLU/normalization. Αλλά **δεν έκανε μόνο αυτό**:

- Έβαλε bias/MAC/ReLU/mean μέσα σε κοινά n,y.
- Χώρισε ReLU και mean σε διαφορετικούς x loops.
- Διατήρησε το κοινό channel pipeline και τη σειρά reduction ανά output.

Δεν είναι ακριβές να πούμε «δώσαμε μόνο το fusion του maxfuse και το Pluto βρήκε μόνο του τη vector σειρά». Η σειρά περιλαμβανόταν ρητά στο δικό μας config και το fusion/fission άλλαξε.

### 10.3 Το `.fst` πείραμα

Οι ομάδες ήταν:

| Ομάδα | Statement IDs | Φάσεις |
|---|---|---|
| 1 | 0,1,2 | Bias, MAC, ReLU |
| 2 | 3,4,5,9 | Mean/init/scaling/running mean |
| 3 | 6,7,8,10 | Variance/init/scaling/running variance |
| 4 | 11,12,13 | Invstd, Xnorm, Y |

Έδωσε4 top-level nests και5 pragmas, με σωστά width MAC/ReLU/normalization. Δεν διατήρησε το κοινό εξωτερικό channel pipeline όλων των φάσεων. Το tile permission=1 στο αρχείο δεν σημαίνει ότι έγινε tiling: η εντολή ήταν `--notile`.

Και οι δύο guided outputs έχουν [2/2 native PASS](../results/fusion/nchw_guided_20261115/CHECKS.json), με bounds και access audit. Δεν υπάρχει αντίστοιχη γενίκευση/επαλήθευση του `.precut` για όλα τα άλλα cases.

### 10.4 Η απόφαση του χρήστη μετά τα guided πειράματα

Ως βασική κατεύθυνση κρατάμε αυτόματο maxfuse και ελάχιστη στοχευμένη διόρθωση MAC order. **Δεν απαιτούμε scalar fission της ReLU από το mean**: ο χρήστης δέχθηκε να αντιμετωπιστεί αυτή η reduction στο RVV στάδιο. Τα guided outputs παραμένουν χρήσιμοι μάρτυρες εφικτής δομής, όχι η ήδη υιοθετημένη τελική υλοποίηση.

Η ελάχιστα διορθωμένη maxfuse έκδοση και ο αντίστοιχος fused RVV generator δεν έχουν ακόμη υλοποιηθεί/ελεγχθεί. Μην παρουσιάσεις την παλιότερη guided έξοδο ως αυτήν την εκκρεμή εργασία.

## 11. Οι τρεις συγκεντρωμένες NHWC conv2_2 BN εκδοχές

Αυτό ήταν ρητό παραδοτέο του χρήστη, **μόνο για conv2_2**. Κεντρικό directory:

`conv/minivggnet/conv2_2/fwd_relu_bn/NHWC/fusion_versions_20261115/`

| Αρχείο | Περιεχόμενο | Validation/provenance |
|---|---|---|
| [maxfuse_all.c](../conv/minivggnet/conv2_2/fwd_relu_bn/NHWC/fusion_versions_20261115/maxfuse_all.c) | Ενιαίο maxfuse conv+ReLU+BN | Byte-identical αντίγραφο προηγούμενου ελεγμένου output |
| [maxfuse_separate.c](../conv/minivggnet/conv2_2/fwd_relu_bn/NHWC/fusion_versions_20261115/maxfuse_separate.c) | Ανεξάρτητο maxfuse conv+ReLU και ανεξάρτητο maxfuse BN, στο ίδιο function/αρχείο | Νέα σύνθεση, νέο native bitwise/bounds PASS |
| [typedfuse_all.c](../conv/minivggnet/conv2_2/fwd_relu_bn/NHWC/fusion_versions_20261115/typedfuse_all.c) | Ενιαίο typedfuse conv+ReLU+BN | Byte-identical αντίγραφο προηγούμενου ελεγμένου GLPK/DFP output |

Κοινό entry `forward_relu_bn()`. Οι global buffers έχουν ίδια ονόματα/διαστάσεις· είναι εναλλακτικά translation units, δεν συνδέονται όλα μαζί. Η δεύτερη έκδοση περιέχει δύο compound blocks ώστε οι generated local iterators να μη συγκρούονται.

Η χωριστή εκδοχή παράχθηκε με δύο Pluto invocations, 3 conv/ReLU statements και11 BN statements. Τα bodies συντέθηκαν χωρίς αλλαγή στους εσωτερικούς τους loops/πράξεις. Δεν έγινε μεταγενέστερο ενιαίο scheduling που θα αναιρούσε τον διαχωρισμό.

| Έκδοση | MAC | ReLU | Normalization |
|---|---|---|---|
| maxfuse_all | Outer k, χωρίς pragma | Στο channel pipeline μαζί με mean | Χωρίς pragma στην παρούσα conv2_2 έξοδο |
| maxfuse_separate | n,y,x,k,r,s′,c | Μετά τη reduction μέσα στο ίδιο n,y,x,k | Χωριστό channel-outer BN, χωρίς pragma |
| typedfuse_all | k έξω από reductions, χωρίς pragma | Contiguous inner k pragma | Strided x pragma, όχι contiguous k |

Pragma counts: 0,0,6 αντίστοιχα. Δεν εφαρμόστηκε επιπλέον envelope/vector pass για να εμφανιστούν πιο ευνοϊκά αποτελέσματα.

Πηγές: [README](../conv/minivggnet/conv2_2/fwd_relu_bn/NHWC/fusion_versions_20261115/README.md), [manifest](../conv/minivggnet/conv2_2/fwd_relu_bn/NHWC/fusion_versions_20261115/manifest.json), [συγκεντρωτικό validation](../results/fusion/nhwc_conv2_2_versions_20261115/CHECKS.json), [generator/logs](../experiments/fusion/nhwc_conv2_2_versions_20261115/README.md).

Η ημερομηνία του directory είναι20261115 επειδή η εργασία ξεκίνησε τότε· η ολοκλήρωση/τεκμηρίωση έγινε20261116. Αυτό δεν σημαίνει διαφορετικό dataset ή layer.

## 12. Νεότερο αποτέλεσμα: fusion με max pooling

### 12.1 Τι ζήτησε ο χρήστης και τι εκτελέστηκε

- **NCHW και FLAT:** νέο fusion για ολόκληρο forward+ReLU+training BN+pooling kernel.
- **NHWC:** conv+ReLU χωριστό, νέο maxfusion **μόνο του BN+pooling** που ακολουθεί.
- Ίδιο conv2_2 shape και στις τρεις περιπτώσεις: N32,C=K64,H=W16.
- Pool2×2/stride2, χωρίς αλλαγή της σειράς ReLU→BN→pool.
- Διατηρούνται όλα τα intermediates. Δεν αφαιρέθηκε το Y ούτε το Xnorm.

### 12.2 Τα τελικά outputs που πρέπει να ανοίξει ο νέος agent

| Layout | Τελικό αρχείο | Pragma κατάσταση |
|---|---|---|
| NCHW | [canonical/out.c](../conv/minivggnet/conv2_2/fwd_relu_bn_pool/NCHW/pluto_fusion_20261116/canonical/out.c) | 0 συνολικά |
| FLAT | [canonical/out.c](../conv/minivggnet/conv2_2/fwd_relu_bn_pool/FLAT/pluto_fusion_20261116/canonical/out.c) | 2 μόνο σε bias/ReLU· κανένα MAC/BN/pooling pragma |
| NHWC | [canonical/out.c](../conv/minivggnet/conv2_2/fwd_relu_bn_pool/NHWC/pluto_fusion_20261116/canonical/out.c) | 0 συνολικά |

Κοινό entry `forward_relu_bn_pool()`. Νέοι buffers:

| Layout | P | PoolIdx |
|---|---|---|
| NCHW/FLAT | float `[32][64][8][8]` | int `[32][64][8][8]` |
| NHWC | float `[32][8][8][64]` | int `[32][8][8][64]` |

Κάθε output περιλαμβάνει131072 pooled values και άλλους τόσους argmax indices. **3/3 outputs PASS**, τρία datasets, πλήρη bitwise/bounds checks στον coroni.

### 12.3 Γιατί υπάρχει `canonical/` κάτω από τα experiment directories

Η πρώτη δοκιμή επανεισήγαγε τα προηγούμενα generated fused bodies και πρόσθεσε pooling με8 αναθέσεις/window. Τα NCHW/FLAT είχαν29/25 extracted statements λόγω των προηγούμενων splits/peeling. Και τα τρία αρχικά passes έφτασαν CPU180s χωρίς C.

Η δεύτερη δοκιμή NCHW/FLAT κράτησε τα ίδια generated bodies αλλά μετέτρεψε το pooling σε δύο pure τελικές αναθέσεις, maximum και argmax. Και πάλι CPU180s χωρίς C. Ένας έλεγχος στο αρχικό NHWC input με ίδιο maxfuse και εγκατεστημένο GLPK build έφτασε CPU60s χωρίς C.

Η επιτυχής διαδρομή χρησιμοποίησε **καθαρή ισοδύναμη scalar περιγραφή πριν από το παλιό generated skew/peeling**, μαζί με το compact pooling:

- NCHW: natural n,k,y,x, reductions c,r,s και το προηγούμενο scalar BN.
- FLAT: natural n,k,t με πλήρη stream288, reductions c,r,s, direct valid-pixel BN.
- NHWC: ίδιο απλό BN input με compact pooling· conv+ReLU body αμετάβλητο σε χωριστό block.

Τα επιτυχή SCoPs έχουν16 statements για NCHW/FLAT και13 για NHWC BN+pool. Μετά το νέο maxfuse τα outputs μπορούν πάλι να περιέχουν skewed coordinates ή peeling· το canonical αφορά **την είσοδο**.

Δεν ισχυριζόμαστε ότι ολοκληρώθηκε η επανεισαγωγή των παλιών μεγάλων generated C. Αποδείχθηκε ότι παράγεται fusion για τον **ίδιο αριθμητικό υπολογισμό** από απλούστερη είσοδο.

### 12.4 Τι fusion έχει το NCHW

Όλες οι φάσεις μοιράζονται outer k. Mean/variance περιμένουν σωστά τα προηγούμενα στάδια. Στο normalization ο scheduler χωρίζει το domain και συνδυάζει pooling με την τελευταία περιοχή του spatial περάσματος.

Σχηματικά σε μία κοινή περιοχή:

```text
write Y[n][k][py+8][px+8]
produce P[n][k][py][px] from Y[n][k][2*py+dy][2*px+dx]
```

Είναι νόμιμο delayed schedule, αλλά ο pooled output δεν χρησιμοποιεί γενικά τέσσερις freshly normalized vectors της ίδιας iteration. Η κοινή loop φωλιά δεν ισοδυναμεί με register fusion τεσσάρων BN values απευθείας σε vmax. Τα Y stores/reads παραμένουν. Ο MAC επίσης δεν έχει λυμένο width vector order.

### 12.5 Τι fusion έχει το FLAT

Mean/variance διαβάζουν μόνο `R[n][k][18*y+x]`, x0..15. Xnorm/Y είναι dense16×16. Μέσα στο normalization, σε περιττά y και x, υπολογίζονται P/PoolIdx για το παράθυρο που ολοκληρώθηκε:

```text
normalize/store Y[n][k][y][x]
if y odd && x odd:
    pooled_y=(y-1)/2
    pooled_x=(x-1)/2
    maximum/argmax από τις τέσσερις θέσεις Y του παραθύρου
```

Οι parity guards διατηρούνται στον ελεγμένο κώδικα. Εδώ το spatial fusion είναι πιο άμεσο από το NCHW αποτέλεσμα. Παρ’ όλα αυτά δεν έγινε αυτόματη εξάλειψη μνήμης ή RVV lowering. Δεν υπάρχει intermediate D buffer· αυτό δεν σημαίνει ότι το παλιό explicit compaction roundtrip διορθώθηκε.

### 12.6 Τι fusion έχει το NHWC

Το πρώτο block είναι το παλιό ανεξάρτητο maxfused conv+ReLU, byte-for-byte ίδιο body. Το δεύτερο είναι το νέο BN+pool output. Στο δεύτερο υπάρχει outer k και delayed spatial fusion όπως στο NCHW. Δεν προέκυψε innermost k ή vector pragma. Μόνο το BN+pool πέρασε από τη νέα μετατροπή.

### 12.7 Pooling semantics και backward

Το υπάρχον [pooling source](../networks/minivggnet/src/kernel/maxpooling_layer.c) χρησιμοποιεί NCHW-like indexing και δεν αντιγράφηκε αυτούσιο για NHWC. Από εκεί επαληθεύτηκε το contract των indices:

```text
P0=(row0,col0), P1=(row0,col1), P2=(row1,col0), P3=(row1,col1)
```

Το scalar scan είναι x-outer/y-inner με strict `>`, άρα πρώτη μέγιστη τιμή με προτεραιότητα **P0 > P2 > P1 > P3**. Η compact περιγραφή διατηρεί αυτή την προτεραιότητα για τις πεπερασμένες FP32 τιμές που ελέγχθηκαν.

Μην αρχικοποιήσεις το pooling max στο0: μετά το BN μπορεί όλες οι τιμές ενός παραθύρου να είναι αρνητικές. Τα indices είναι μέρος της ορθότητας, επειδή χρησιμοποιούνται στο backward. Δεν αρκεί να συγκρίνεις μόνο το maximum σε tied windows.

### 12.8 Χρόνοι και αποτυχίες χωρίς παραπλανητικές ερμηνείες

Τελικοί host μετασχηματισμοί: περίπου43,37s NCHW,56,83s FLAT,5,44s NHWC. Στο FLAT η πρώτη canonical προσπάθεια είχε CPU60s failure και η ίδια είσοδος ολοκληρώθηκε στην επανάληψη με limit180s σε56,83s. Δεν προσδιορίστηκε γιατί διέφεραν οι δύο εκτελέσεις· δεν λέμε ότι το FLAT «χρειάζεται σίγουρα >60s».

Συνολικά υπάρχουν10 καταγεγραμμένες Pluto προσπάθειες και3 επιτυχημένα τελικά outputs. Οι αποτυχίες εδώ είναι όρια πόρων host transformation, όχι numerical FAILs, DFP assertions ή FPGA timeouts.

Πηγές: [πλήρες pooling report](../experiments/fusion/pooling_20261116/README.md), [attempt status/commands/hashes](../experiments/fusion/pooling_20261116/STATUS.json), [native checks](../results/fusion/pooling_20261116/CHECKS.json), [τελικός source index](../conv/minivggnet/conv2_2/fwd_relu_bn_pool/README.md).

## 13. Τι είδαμε αλλάζοντας τη σειρά tiling/fusion/vector passes

### 13.1 Πρώτα tiling του forward+ReLU, μετά BN fusion

[Experiment](../experiments/fusion/tiling_before_bn_20261115/README.md), NHWC conv1_2.

```text
actual scalar fused forward+ReLU
    → affine-lower-bound normalization
    → existing Pluto/TileMind/Pluto flow
    → append BN to actual tiled C
    → new maxfuse
```

Ο `normalize.py` κάνει ισοδύναμη αλλαγή μεταβλητών `old=affine_lower+new`, χωρίς interchange ή αλλαγή της σειράς επισκέψεων. Η κανονικοποίηση ελέγχθηκε αριθμητικά.

Το default adapter/probe απέτυχε επειδή μία fused schedule coordinate αντιστοιχούσε σε k στα bias/ReLU και σε r στον MAC. Το μήνυμα `Fused band needs one iterator per schedule coordinate` είναι περιορισμός του δικού μας adapter, όχι αποτυχία του upstream solver.

Η ολοκληρωμένη εκτέλεση χρησιμοποίησε explicit `--vector-axis a3` και δικό μας marker `#pragma tilemind vector`. **Ο marker δεν είναι αυτόματο Pluto `#pragma vector always`.**

TileMind result:

| Άξονας | Tile |
|---|---:|
| n | 16 |
| y | 8 |
| x | 32, full |
| k | 32, full |
| r | 3, full |

Τα s3 και c32 επίσης full. Πραγματικό blocking μόνο σε n/y:2×4 blocks. Το r είναι non-common coordinate και κρατήθηκε full για να μη θεωρηθεί ολοκληρωμένο το convolution πριν από τη ReLU.

Budget2.097.152 bytes, reserve fraction0, vector policy none. Byte-box footprint **1.781.888 bytes**, πριν από το BN: I696320,W36864,bias128,O524288,R524288. Objective της ενσωμάτωσης: minimum tile count8. Το upstream μήνυμα «8 cycles» είναι formatting του objective, **όχι μετρημένοι κύκλοι**.

Μετά την προσθήκη BN, το maxfuse κράτησε N/Y bounds αλλά έφερε k εξωτερικά και χώρισε διαφορετικά τις φάσεις. Δεν κλείδωσε η προηγούμενη locality/order και δεν προέκυψε channel MAC pragma. Τα4 native programs της διαδρομής πέρασαν.

Δεν υπολογίστηκε το τελικό BN footprint. Το ίδιο tile budget/footprint δεν μεταφέρεται ως επαληθευμένο στο τελικό fused BN.

### 13.2 Πρώτα maxfusion χωρίς vector optimizations, μετά vector order

[Experiment](../experiments/fusion/fusion_then_vector_20261115/README.md), plain και ήδη tiled NHWC conv1_2.

Πρώτο pass:

```text
--maxfuse --notile --noprevector --nointratileopt
```

Δεύτερο pass από πραγματικό output, με identity:

| Επιλογή | Παρατήρηση |
|---|---|
| `--notile --intratileopt --prevector` | Δεν μετακινεί το MAC k μέσα· παραμένει κοινό outer k |
| `--tile --intratileopt --prevector`, envelope1048576 | Δίνει contiguous k pragmas για MAC/ReLU/BN, αλλά διανέμει το κοινό k στις φάσεις και χάνεται μέρος του fusion |

Τα N16/Y8 tiles παραμένουν στην tiled εκδοχή. Κάθε envelope output έχει14 pragmas με invariant/unit-stride accesses, αλλά διαφορετική fusion δομή. **6/6 native outputs PASS** με bounds. Δεν τεκμηριώθηκε ο συνδυασμός «ίδιο αρχικό maxfusion και desired channel vectorization».

Το `--nointratileopt` στο πρώτο pass δεν απαγορεύει κάθε permutation/skew από τον βασικό fusion scheduler. Απενεργοποιεί το σχετικό postoptimization. Η plain είσοδος ήδη προερχόταν από παλιότερο vector-ordered forward+ReLU, με αφαιρεμένα τα παλιά pragmas πριν από το νέο fusion.

### 13.3 Κοινό channel tile conv/BN πριν από fusion

[Experiment](../experiments/fusion/shared_channel_tile_20261115/README.md), NHWC conv1_2, **χειροκίνητο diagnostic TK16**, χωρίς TileMind.

Το προηγούμενο TileMind TK32 ήταν ίσο με όλο το K32. Δεν δημιουργούσε ενεργό channel block. Γι’ αυτό δόθηκαν δύο πραγματικά blocks των16, με **χωριστούς kb loops ανά φάση**, χωρίς δικό μας κοινό outer kb να προδικάζει το fusion.

Το maxfuse ανακάλυψε κοινό kb, αλλά έφερε και το k εξωτερικά:

```text
actual:  kb → k → phases
desired: kb → phases, με innermost k ανά phase
```

Το notile vector pass δεν το άλλαξε. Το envelope pass επέλεξε το block coordinate για μετακίνηση, επειδή είχε καλύτερο heuristic score από το channel coordinate. Στο τελικό C το kb εμφανίζεται ως `floor(k/16)` scalar και μένει outer k, χωρίς pragmas.

**4/4 native C PASS**, input και3 outputs, με bounds. Η πρώτη CPU60s προσπάθεια κράτησε failure log· η ίδια είσοδος με μεγαλύτερο όριο ολοκληρώθηκε περίπου85s. Το κοινό TK ήταν σωστό αριθμητικά αλλά δεν αρκούσε για να περιορίσει το fusion μόνο στο kb. Δεν δοκιμάστηκε τελικά κάποια καθοδήγηση που να κλειδώνει το kb και να επιτρέπει inner k.

## 14. Bands, identity, intratile optimization και skewing

### 14.1 Untiled C δεν σημαίνει ότι δεν υπάρχουν bands

Μια permutable/tilable band είναι ιδιότητα του affine schedule και των dependences. Μπορεί να υπάρχει σε C χωρίς κανένα εμφανές block loop. Το `--tile` χρησιμοποιεί αυτή τη δομή· δεν δέχεται αυθαίρετο tile για οποιονδήποτε εσωτερικό loop επειδή ο χρήστης έδωσε αρκετές γραμμές στο `tile.sizes`.

Αν ο TileMind δώσει παραπάνω αριθμούς από τις coordinates που τελικά tiled το Pluto, δεν σημαίνει ότι εφαρμόστηκαν όλοι. Ο υπάρχων flow ελέγχει την πραγματική αντιστοίχιση αντί να υποθέτει «έξι loops άρα έξι εφαρμοσμένα tiles».

### 14.2 Συγκεκριμένη direct FLAT+BN band

Στα δύο direct FLAT+BN probes η outermost log band είναι `(t2,t3,t4)` με όλα τα statements. Οι ερμηνείες είναι k, scalar phase coordinate και shifted n. Οι πραγματικές tile-size entries αντιστοιχούν σε **k και n**, όχι στο stream t. Οι scalar coordinates δεν καταναλώνουν τιμή σαν πραγματικός loop.

Υπάρχουν και innermost bands, π.χ. MAC c/affine-r/t/affine-s, mean/variance y/affine-x, normalization y/x. Η εμφάνισή τους στο log δεν αποδεικνύει ότι το συγκεκριμένο first-level automatic `--tile` tiled και αυτές.

Αυτή είναι περιγραφή των συγκεκριμένων outputs, όχι νόμος για κάθε νέο fused input. Πηγές/logs στην ενότητα9 του [παλιότερου κεντρικού report](FORWARD_FUSION.md).

### 14.3 Τι κάνουν τα flags

| Flag | Τι κρατάμε ως σωστή ερμηνεία |
|---|---|
| `--identity` | Παραλείπει την κύρια affine scheduling αναζήτηση· δεν επιλέγει μόνο του νέα vector σειρά |
| `--intratileopt` | Επιτρέπει πρόσθετη αναδιάταξη για locality/vectorization, ακόμη και με identity |
| `--nointratileopt` | Απενεργοποιεί αυτό το postoptimization, όχι κάθε αλλαγή του fusion scheduler |
| `--prevector` | Ζητά vector marking, χωρίς εγγύηση axis ή pragma σε κάθε phase |
| `--noprevector` | Δεν ζητά το vector marking· δεν σημαίνει «απαγορεύεται permutation» |
| `--notile` | Δεν δημιουργεί cache tiles· δεν καταργεί την έννοια band |
| `--nounrolljam` | Αποτρέπει το Pluto unroll-and-jam· το RVV unrolling είναι άλλο στάδιο |

Δεν βρέθηκε/χρησιμοποιήθηκε flag που να απενεργοποιεί την band λογική και να tiled αυθαίρετα όλα τα for loops. Το identity δεν είναι τέτοιο flag.

### 14.4 Γιατί χρησιμοποιήθηκε envelope1048576

Ένα tile μεγαλύτερο από όλα τα συγκεκριμένα domains μπορεί να ενεργοποιήσει τον tiled optimizer και μετά να απλοποιηθεί, χωρίς ενεργούς envelope block loops. Αυτό είναι **διαγνωστικό τέχνασμα**, όχι πραγματικό LLC tiling και όχι TileMind απόφαση.

Στο [post_transform.c](/home/stavros/pluto/lib/post_transform.c:444), όταν μια band δεν είναι innermost, η εναλλακτική μετακίνησης parallel loop εσωτερικά εκτελείται μόνο αν `num_tiled_levels>0`. Αυτό εξηγεί συγκεκριμένες διαφορές notile/envelope.

Στο [make_parallel_loop_innermost](/home/stavros/pluto/lib/post_transform.c:406) επιλέγεται ένας best parallel loop. Αν αυτός είναι ήδη innermost, δεν υπάρχει αυτόματα δεύτερη προσπάθεια για άλλον MAC candidate. Αυτή η διαδρομή διαγνώστηκε στα direct FLAT cases.

### 14.5 Skewed indices δεν είναι απαραίτητα λάθος

Εκφράσεις όπως `2*c+r`, shifted batch ranges και floor/modulo αντιστοιχίσεις μπορεί να είναι νόμιμες schedule coordinates. Δεν τις ονομάζουμε tiles ούτε τις αντιγράφουμε ως logical axes χωρίς αποκωδικοποίηση. Μπορούν όμως να δυσκολέψουν τον υπάρχοντα parser ή την επανεισαγωγή στο tool· αυτό παρατηρήθηκε πρακτικά.

## 15. Τι σημαίνει «κάνουμε x/t χειροκίνητα innermost»

Η διατύπωση είναι σωστή **μόνο για τον MAC και με διατήρηση των εξαρτήσεων**.

Για τα συγκεκριμένα NCHW/FLAT statements υπάρχουν ανεξάρτητα outputs στον x/t και η στοχευμένη μεταφορά του output axis εσωτερικά από τις c,r,s reductions μπορεί να διατηρήσει τη reduction σειρά ανά output. Το generated iterator που αντιστοιχεί στο x/t πρέπει να εντοπίζεται από accesses, όχι από το όνομα t4/t6.

Δεν τραβάμε μέσα στη reduction όλο το compound body που περιέχει bias seed, ReLU ή BN sum. Αυτό μπορεί να ξαναμηδενίζει accumulators ή να εφαρμόζει ReLU σε partial sums.

Η ασφαλής λογική του lowering είναι:

```text
initialize / load accumulators
complete all required MAC reductions
ReLU on completed values
required raw/ReLU stores and/or BN accumulation
```

Για mean/variance εξακολουθεί να χρειάζεται vector reduction handling. Για pooling ο output axis είναι το **pooled πλάτος**, όχι ακριβώς η ίδια unit-stride input x/t loop. Απαιτείται mapping των τεσσάρων spatial θέσεων και των argmax.

Τα πρόσφατα pooling outputs περιέχουν guards/peeling και shared normalization loops. Δεν έχει αποδειχθεί ότι ένα γενικό textual loop swap σε αυτά είναι νόμιμο. Δεν έχει γραφτεί τέτοιος γενικός parser/interchanger ούτε ελεγχθεί νέος scalar output μόνο με την ελάχιστη αυτή αλλαγή.

## 16. Register-resident BN, output stationary και reorder πριν από fusion

### 16.1 Mean και variance

Μπορούμε να κρατάμε partial sums στους vector registers αντί για memory update σε κάθε input. Αυτό είναι επιθυμητό lowering, όχι κάτι που παράχθηκε ήδη από το Pluto.

- **NHWC/FC1:** lanes διαφορετικών channels/features. Κάθε lane κρατά ανεξάρτητο accumulator, ενώ διατρέχουμε n/y/x ή μόνο n αντίστοιχα. Δεν χρειάζεται horizontal reduction μεταξύ διαφορετικών channels.
- **NCHW/FLAT:** lanes spatial θέσεων του ίδιου channel. Μπορούμε να συσσωρεύουμε vector partial sums ανά strips και στο τέλος να κάνουμε horizontal reduction για το ένα statistic. Η σειρά FP32 προσθέσεων αλλάζει και θέλει αποδεκτή αριθμητική πολιτική/reference.

Η tail διαχείριση πρέπει να διατηρεί σωστά τα ήδη ενεργά partial sums. Δεν αρκεί να μικρύνει το VL και να υποτεθεί ότι tail-agnostic accumulator lanes κρατούν τις παλιές τιμές τους. Αυτό είναι απαίτηση σχεδίασης του μελλοντικού kernel, όχι υλοποιημένη διόρθωση.

Η variance χρησιμοποιεί ολοκληρωμένη mean. Το normalization χρησιμοποιεί ολοκληρωμένη variance. Το register residency δεν καταργεί αυτά τα περάσματα ή τις εξαρτήσεις. Μπορούμε να ολοκληρώνουμε ένα channel/group πριν από άλλα, όχι να χρησιμοποιούμε ημιτελή statistics.

### 16.2 Normalization

Είναι στοιχειακό pipeline, όχι reduction accumulator. Μπορούμε να κρατήσουμε τη φορτωμένη τιμή σε register μέσα από subtract/scale/gamma/beta και ενδεχομένως να τη δώσουμε στο pooling. Το Xnorm πρέπει να αποθηκευτεί για το backward contract.

Η κατάργηση dense Y επιτρέπεται μόνο μετά από consumer/lifetime έλεγχο και αντίστοιχο νέο validation. Δεν έγινε στα παρόντα outputs. Η διατήρηση ή μη του Y επηρεάζει και το συγκρίσιμο memory/timing scope.

### 16.3 Γιατί standalone Pluto δεν δίνει όλο αυτό έτοιμο

Το standalone NCHW BN ήδη έχει inner spatial reductions, αλλά ο Pluto output κρατά scalar `sum[c]+=...` και δεν δημιουργεί vfred/vector accumulators. Μόνο normalization/output αποκτούν pragma.

Το stock Pluto παράγει transformed C και υποδείξεις· δεν είναι ο δικός μας Ara/RVV inline-assembly backend. Δεν έχει γραφτεί νέο fused BN e32 lowering, ανεξάρτητα από το αν το BN fused με άλλο layer.

### 16.4 Αν κάνουμε πρώτα vector reordering και μετά BN fusion

Δεν αρκεί ως εγγύηση:

1. Το νέο scheduling μπορεί να αναιρέσει τη σειρά. Αυτό παρατηρήθηκε με forward+ReLU→BN και με NHWC BN+pool, όπου η input traversal είχε inner k αλλά το output outer k.
2. Στο NCHW/FLAT η reduction δεν παύει να είναι reduction επειδή έγινε innermost ο spatial axis.

Δεν εκτελέστηκε χωριστό ολοκληρωμένο standalone BN πείραμα που να αποδεικνύει γενικά «reorder πρώτα, fusion μετά, και output-stationary RVV». Τα σχετικά παραδείγματα είναι scalar counterexamples στην εγγύηση, όχι απόδειξη αδυναμίας κάθε εναλλακτικού schedule.

### 16.5 Register blocking και LMUL

Τα registers μπορούν να επαναχρησιμοποιούνται μεταξύ φάσεων. Δεν προσθέτουμε μηχανικά όλα τα BN temporaries στα convolution accumulators σαν να ήταν όλα ταυτόχρονα live. Αν όμως συσσωρεύουμε BN statistics ενώ υπάρχουν πολλοί ζωντανοί convolution accumulators, ή κρατάμε4 pooling values/argmax/double buffers, το register budget αλλάζει.

Δεν αποδείχθηκε ότι το παλιό unroll μένει ίδιο ούτε ότι υποχρεωτικά μικραίνει. Χρειάζονται πραγματικά live ranges, LMUL-aligned groups, masks, buffering, tails και έλεγχος assembly/spills υπό το όριο32 architectural vector registers. Δεν υπάρχει τέτοια ολοκληρωμένη allocation για τα νέα fused C.

Η παλιά FP16 BN RVV υλοποίηση που έδωσε ο χρήστης είναι αναφορά λογικής strips/reductions/loads/stores, όχι έτοιμη e32 λύση. Δεν μεταφέρθηκε αυτούσια ούτε δικαιολογεί το παλιό LMUL8 για κάθε νέο shape.

## 17. Ποιες πράξεις επιτρέπεται να ανταλλαχθούν

### 17.1 ReLU, training BN και max pool

| Ανταλλαγή | Κατάσταση |
|---|---|
| ReLU ↔ max pool | Ίδιες forward τιμές για συνήθεις finite τιμές και συμβατό padding |
| ReLU ↔ training BN | Όχι γενικά: αλλάζουν input statistics/τιμές |
| Training BN ↔ max pool | Όχι γενικά: αλλάζει ο πληθυσμός υπολογισμού statistics |

Η ισότητα `max(ReLU(x_i))=ReLU(max(x_i))` δεν επιτρέπει να μεταφέρουμε pooling πάνω από ένα BN που βρίσκεται ανάμεσά τους. Επίσης η ισοδυναμία **forward τιμών** δεν αποδεικνύει αυτόματα ίδιο argmax/backward σε tied/zero windows. Η ασφάλεια της αναδιάταξης για training θέλει έλεγχο ολόκληρου του backward contract. Δεν εφαρμόστηκε τέτοια αναδιάταξη.

Στο inference, BN είναι affine ανά channel με γνωστά statistics. Μπορεί να αντιμετατίθεται με max pool όταν το scale είναι μη αρνητικό, αλλά αυτό δεν μεταφέρεται στο training experiment. BN μετά από ReLU δεν διπλώνεται γενικά μέσα στα convolution weights χωρίς να περάσει την ReLU, κάτι που αλλάζει τη συνάρτηση.

### 17.2 Layout και επιθυμητό BN/pooling lowering

Στο NHWC η φυσική στρατηγική είναι τέσσερα channel vectors ανά2×2 παράθυρο και elementwise max/argmax. Στο NCHW/FLAT ο vector είναι κατά pooled width και χρειάζονται οι άρτιες/περιττές θέσεις δύο input rows.

Στο NCHW ο υπάρχων network pooling κώδικας χρησιμοποιεί strided loads. Contiguous loads με slides είναι εναλλακτική προς σχεδίαση/μέτρηση, όχι ήδη παραγόμενο fused kernel. **Slides μόνο τους δεν μετατρέπουν το input πλάτος σε dense output μισού πλάτους**· χρειάζεται σωστή επιλογή/deinterleaving/compaction των θέσεων.

Στο FLAT πρέπει να τηρούνται row boundaries και valid pixels. Τα mean/variance και pooling δεν επιτρέπεται να αντιμετωπίσουν όλο το padded stream σαν contiguous dense εικόνα χωρίς guards/mapping. Το νέο direct BN γράφει dense Y και αποφεύγει D· αυτό είναι διαφορετικό από το να έχει λυθεί ένας γενικός vector compaction αλγόριθμος.

## 18. LLC footprint, buffers και πραγματικό tiling του fused kernel

Η προσθήκη BN/pool αυξάνει storage και traffic. Fusion δεν σημαίνει αυτόματη εξάλειψη buffers ή επαρκή LLC locality.

| Tensor | Dense FP32 bytes στα συγκεκριμένα batch32 cases |
|---|---:|
| conv1_2 `[32][32][32][32]` | 4MiB ανά tensor |
| conv2_2 `[32][64][16][16]` | 2MiB ανά tensor |
| FC1 `[32][512]` | 64KiB ανά tensor |
| conv2_2 pooled P | 512KiB |
| conv2_2 PoolIdx, int32 | 512KiB |

Xnorm/Y προσθέτουν δύο μεγάλους dense tensors· υπάρχουν επίσης O/R και μικρά channel statistics/parameters. Αυτό είναι **συνολικό δεσμευμένο storage**, όχι απαίτηση να κατοικούν όλα τα πλήρη tensors συγχρόνως στην LLC.

Το footprint πρέπει να συνδεθεί με τα πραγματικά blocks και τις φάσεις/lifetimes. Το pooling διαβάζει άλλη γεωμετρία από τον MAC. Τα παλιά convolution-only sizes ή το footprint1.781.888 του pre-BN run δεν είναι αυτόματα σωστά για fused BN/pool.

Το ολοκληρωμένο pre-BN TileMind experiment χρησιμοποίησε **ολόκληρα2MiB**, reserve0. Το παλιό7/8 ήταν επιλογή συντηρητικού περιθωρίου προηγούμενων πειραμάτων, όχι hardware απαίτηση ούτε καθολικός κανόνας του TileMind. Μην το επαναφέρεις σιωπηρά ως δεδομένο.

Δεν έχει υλοποιηθεί/επαληθευτεί τελικό multi-phase fused BN/pooling model στον adapter. Δεν έγιναν TileMind matrix VLEN/LMUL sweeps για αυτά τα fusions, ούτε πραγματικές μετρήσεις LLC misses/DRAM traffic. Κάθε future footprint παραμένει μοντέλο ώσπου να μετρηθεί.

Η σύγκριση footprint με LLC bytes δεν εγγυάται την cache συμπεριφορά ή το performance. Το κέρδος fusion πρέπει τελικά να μετρηθεί με όλο το αναγκαίο preprocessing και output production μέσα στο συμφωνημένο scope.

## 19. Επαλήθευση: τι αποδεικνύουν τα στοιχεία και τι ελέγχθηκε τώρα

### 19.1 Τέσσερις κατηγορίες στοιχείων

1. **Πραγματικό σημερινό C/log/config:** διαβάστηκε ο κώδικας, τα subscripts, το pragma ή το συγκεκριμένο failure. Αποδεικνύει το περιεχόμενο αυτού του artifact.
2. **Προηγούμενο numerical report με σημερινό hash MATCH:** αποδεικνύει ότι ο προηγούμενος checker εκτέλεσε αυτό το ίδιο source. Δεν είναι νέα εκτέλεση ούτε απόδειξη για όλα τα inputs.
3. **Ιστορική εγγραφή με διαφορετικό σημερινό hash ή μη διαθέσιμο scratch artifact:** μένει ιστορική πληροφορία, χωρίς να αποδίδεται το PASS/FAIL στο σημερινό source.
4. **Μαθηματική/σχεδιαστική πρόταση:** π.χ. vector partial sums ή κατάργηση Y μετά από consumer analysis. Δεν είναι υλοποιημένο/μετρημένο αποτέλεσμα.

Τα τελευταία μηνύματα για output-stationary BN, reorder-before-fusion και χειροκίνητο x/t interchange ανήκουν κυρίως στην κατηγορία4, με συγκεκριμένα scalar παραδείγματα κατηγορίας1–2 ως τεκμηρίωση των περιορισμών.

### 19.2 Νέο evidence audit αυτού του handoff

[EVIDENCE_AUDIT.json](../results/fusion/handoff_20261116/EVIDENCE_AUDIT.json).

Ελέγχθηκαν **18 υπάρχοντα JSON reports και125 source references**. Τα123 ταιριάζουν στο σημερινό SHA256. Δύο παλιές NHWC input εγγραφές δεν ταιριάζουν επειδή το input αργότερα άλλαξε από channel-outer σε natural NHWC traversal. Δεν υπάρχουν unresolved source references στη συγκεκριμένη συλλογή.

Αυτός είναι αριθμός **εγγραφών που ελέγχθηκαν**, όχι μοναδικών kernels ή FPGA runs. Περιλαμβάνει inputs, outputs, επαναχρησιμοποιημένα ίδια bytes και τα έξι γνωστά bounds-failing diagnostics. Ένα hash MATCH σε FAIL source αποδεικνύει την ταυτότητα του αποτυχημένου artifact, όχι επιτυχία.

### 19.3 Οι δύο ιστορικές εγγραφές που δεν πρέπει να χρησιμοποιηθούν ως σημερινό input PASS

Report: `results/fusion/minivggnet_forward_relu_bn_nhwc_channel_outer_20261115/CHECKS.json`.

| Input | Παλαιό recorded SHA256 | Σημερινό SHA256 |
|---|---|---|
| conv1_2 NHWC original `pluto_fusion_20261115/input.c` | `59bee36203a4101cddd9e3c0e1e32280113584d875340c727435c00147bff2bf` | `3e5b3fa02616af9f2d8490a65be7a7595d107adcbeb0c29cbcc8e6ffcdae8c8d` |
| conv2_2 NHWC original `pluto_fusion_20261115/input.c` | `de0fb8daa56901c5b220917843e2715fe081070de0fd50658ba3165c403701bc` | `a24409ace882591d9f2398632395ff2571513461cb3107a5f31d7051fdcd3864` |

Δεν σημαίνει ότι τα παλιά tests ήταν λανθασμένα: αφορούν προηγούμενα inputs. Τα δύο output records του ίδιου παλιού report εξακολουθούν να ταιριάζουν. Για τα σημερινά natural-NHWC inputs χρησιμοποίησε τις matching εγγραφές του [vector_review report](../results/fusion/vector_review_20261115/CHECKS.json). Τα staged `from_vector_relu/input.c` και τα πρόσφατα παραδομένα NHWC versions/pooling outputs έχουν ανεξάρτητο matching provenance.

### 19.4 Κατάλογος native reports

Τα κλάσματα παρακάτω μετρούν programs/records κάθε report, όχι disjoint σύνολα. Δεν αθροίζονται ως unique kernel count.

| Report | Recorded αποτέλεσμα | Scope/σημερινή διασταύρωση |
|---|---|---|
| [Standalone BN](../batchnorm/minivggnet/bn1/fwd/pluto_fusion_20261115/CHECKS.json) | 4/4 PASS | Training/inference input/output, όλα matching |
| [Αρχικό forward+ReLU](../results/fusion/minivggnet_forward_relu_20261115/CHECKS.json) | 14/14 PASS | 7 cases input/output, όλα matching |
| [Αρχικό FC1/NCHW BN](../results/fusion/minivggnet_forward_relu_bn_20261115/CHECKS.json) | 6/6 PASS | FC1 και δύο NCHW cases, input/output, matching |
| [Παλιό NHWC channel-outer](../results/fusion/minivggnet_forward_relu_bn_nhwc_channel_outer_20261115/CHECKS.json) | 4/4 ιστορικό PASS | Δύο outputs matching, δύο inputs αργότερα τροποποιημένα |
| [Vector review](../results/fusion/vector_review_20261115/CHECKS.json) | 31/31 PASS | Vector outputs, natural NHWC/staged BN, matching |
| [FLAT compaction roundtrip](../results/fusion/flat_staged_bn_20261115/CHECKS.json) | 4/10 PASS, 6 FAIL | Οι6 αποτυχίες είναι bounds diagnostics, τα sources matching |
| [Direct FLAT+BN](../results/fusion/flat_staged_bn_direct_20261115/CHECKS.json) | 6/6 PASS | Input/output/vector-output δύο layers, matching |
| [FLAT smart/nofuse](../results/fusion/fusion_policy_20261115/CHECKS.json) | 8/8 PASS | Fusion/vector outputs, matching |
| [NCHW typed/hybrid](../results/fusion/nchw_policy_20261115/CHECKS.json) | 2/2 PASS | Μόνο τα επιτυχή πρώτα conv2_2 outputs, matching |
| [NCHW smart](../results/fusion/nchw_smart_20261115/CHECKS.json) | 4/4 PASS | Πρώτα/δεύτερα outputs δύο layers, matching |
| [Guided NCHW](../results/fusion/nchw_guided_20261115/CHECKS.json) | 2/2 PASS | `.precut` και `.fst`, matching |
| [FLAT full max+compaction](../results/fusion/flat_full_max_20261115/CHECKS.json) | 3/3 PASS | Δύο inputs, μόνο conv1_2 output, matching |
| [NHWC policies](../results/fusion/nhwc_policy_20261115/CHECKS.json) | 3/3 PASS | Δύο smart και ένα typed, matching |
| [Tiling πριν από BN](../results/fusion/tiling_before_bn_20261115/CHECKS.json) | 4/4 PASS | Normalized input/tiled C/BN input/output, matching |
| [Fusion μετά vector order, plain/tiled](../results/fusion/fusion_then_vector_20261115/CHECKS.json) | 6/6 PASS | Δύο fusion outputs και τέσσερα vector-pass outputs, matching |
| [Κοινό TK16](../results/fusion/shared_channel_tile_20261115/CHECKS.json) | 4/4 PASS | Ένα input καιτρία outputs, matching |
| [Τρεις NHWC versions](../results/fusion/nhwc_conv2_2_versions_20261115/CHECKS.json) | 3/3 verified | Δύο byte-identical reused PASS καιένα νέο native PASS |
| [Pooling](../results/fusion/pooling_20261116/CHECKS.json) | 11/11 PASS | 8 input controls και3 τελικά outputs, όλα matching |

### 19.5 Τι ελέγχουν οι references

- Όλα τα raw O και ReLU R, όχι μόνο το τελικό output.
- Στο FLAT περιλαμβάνονται και τα overcomputed R/O guards όπου αυτό είναι το contract, ενώ BN statistics χρησιμοποιούν μόνο valid pixels.
- Όλα τα Xnorm/Y και mean/variance/running statistics.
- Στο pooling: όλες οι P τιμές και οι PoolIdx indices. Ελέγχονται πραγματικά tied windows.
- Sign-sensitive datasets για να ανιχνεύεται ReLU σε partial sums, μη ομοιόμορφα δεδομένα και zero/constant-input cases.
- Στο standalone BN υπήρχε επιπλέον dataset με μεγάλο mean και μικρές αποκλίσεις.

Οι νεότεροι host checks χρησιμοποιούν strict flags, μεταξύ άλλων `-fno-fast-math`, `-ffp-contract=off`, `-fno-tree-vectorize`, και όπου δηλώνεται `-fsanitize=bounds -fno-sanitize-recover=bounds`. Δεν υποθέτουμε sanitizer σε κάθε παλιότερο report. Οι εντολές αποθηκεύονται στις εγγραφές/check logs.

Η απενεργοποίηση compiler vectorization σημαίνει ότι τα native PASS ελέγχουν τη scalar σημασιολογία, όχι την πραγματική εκτέλεση των pragmas ως RVV. Τα επιτυχή datasets δεν δίνουν γενική απόδειξη για arbitrary FP32, overflow, NaN, Inf ή signed-zero policies. Μελλοντική reassociation/FMA fusion χρειάζεται συμφωνημένη reference/tolerance πολιτική.

Τα περισσότερα παλιά reports καταγράφουν hash του kernel C και την compiler command, όχι πλήρες hash κάθε reference helper/driver/compiler binary. Το νέο audit επιβεβαιώνει source identity και την ύπαρξη των recorded αποτελεσμάτων· δεν ανακατασκευάζει όλα τα παλιά native executables ως bit-identical builds. Για νέα validation artifacts είναι χρήσιμο να καταγράφονται μαζί source, checker/driver, defines/flags και binary provenance.

### 19.6 Πραγματικά διαφορετικοί τύποι failure

| Παρατήρηση | Σωστή ταξινόμηση |
|---|---|
| DFP assertion, χωρίς C | Tool transformation failure |
| CPU limit, χωρίς C | Resource-bounded host transform που δεν ολοκληρώθηκε |
| Γρήγορο exit1 στο επόμενο tiling pass | Άγνωστη ακόμη αιτία του συγκεκριμένου tool failure |
| exit0 αλλά C δεν μεταγλωττίζεται/λείπουν πράξεις | Αποτυχημένο extraction/codegen artifact |
| Bounds sanitizer error | Πραγματική μη έγκυρη πρόσβαση του συγκεκριμένου generated C |
| Native numerical mismatch | Αριθμητικό FAIL, μόνο αν ολοκληρώθηκε σχετικός έλεγχος |
| Παλαιό recorded PASS με άλλο σημερινό hash | Ιστορικό validation άλλου source version |

Κανένα από τα παραπάνω δεν ονομάζεται αυθαίρετα FPGA timeout. Τα παλιά board timeout/reset θέματα άλλων kernels δεν διερευνήθηκαν με αυτά τα fusion experiments.

## 20. Χάρτης κώδικα, helpers και παραδοτέων

### 20.1 Κύρια έγγραφα

| Path | Χρήση |
|---|---|
| `docs/FUSION_HANDOFF_20261116.md` | Το παρόν self-contained handoff |
| [FORWARD_FUSION.md](FORWARD_FUSION.md) | Προϋπάρχον θεματικό/χρονικό report, χρήσιμο για επιπλέον λεπτομέρειες |
| `results/fusion/handoff_20261116/EVIDENCE_AUDIT.json` | Source-hash/versions audit που έγινε για την παράδοση |
| `conv/minivggnet/conv2_2/fwd_relu_bn/NHWC/fusion_versions_20261115/README.md` | Τα3 scalar NHWC variants χωρίς pooling |
| `conv/minivggnet/conv2_2/fwd_relu_bn_pool/README.md` | Τα3 νεότερα pooling variants |

Το παλιότερο κεντρικό report έχει ιστορικές φράσεις όπως «τελική κατεύθυνση» ή «δεν έγινε νέο code generation» μέσα σε παλιότερες ενότητες. Διαβάζονται με το scope/χρόνο της ενότητας. Το παρόν handoff και τα νεότερα επιμέρους reports υπερισχύουν ως συγκεντρωτική κατάσταση της2026-11-16.

### 20.2 Experiment folders

Όλα τα παρακάτω είναι κάτω από `experiments/fusion/`:

| Φάκελος | Κύρια χρήση |
|---|---|
| `minivggnet_forward_relu_20261115/` | Scalar forward+ReLU generator, 7 cases, ανεξάρτητος forward oracle |
| `minivggnet_forward_relu_bn_20261115/` | BN input adaptation, natural NHWC/staged cases, BN oracle |
| `vector_review_20261115/` | Full-envelope vector pass, affine access audits, συγκεντρωτικοί checks |
| `flat_staged_bn_20261115/` | Direct FLAT BN και αποτυχημένο compaction roundtrip· FLAT/guard oracle |
| `flat_full_max_20261115/` | Ένα SCoP forward+ReLU+explicit compaction+BN |
| `fusion_policy_20261115/` | Direct FLAT smart/nofuse comparisons |
| `nchw_policy_20261115/` | NCHW typed/hybrid/smart και failures επόμενου tiling pass |
| `nchw_guided_20261115/` | NCHW conv1_2 `.precut` και `.fst` |
| `nhwc_policy_20261115/` | NHWC smart/typed/hybrid, πρώτα outputs μόνο |
| `tiling_before_bn_20261115/` | Πραγματικά TileMind N/Y tiles πριν από νέο BN maxfusion |
| `fusion_then_vector_20261115/` | Plain/tiled fusion χωρίς vector opt, κατόπιν notile/envelope passes |
| `shared_channel_tile_20261115/` | Κοινό χειροκίνητο TK16 χωρίς TileMind |
| `nhwc_conv2_2_versions_20261115/` | Συγκέντρωση max/independent-max/typed versions |
| `pooling_20261116/` | Τελευταία3 layouts, controls, canonical probes, pooling/argmax oracle |

### 20.3 Helpers που επαναχρησιμοποιούνται

**`flat_staged_bn_20261115/run.py`:**

- `wrap(src,function,globals_,extra)` προσθέτει νέο SCoP γύρω από πραγματικό generated body, κάνει alpha-renaming και αφαιρεί stale vector pragmas. Δεν αποτελεί γενικό legality proof ούτε γενικό normalizer όλων των polyhedral C forms.
- `invoke(d,flags,pluto=None)` καλεί tool σε isolated directory, καταγράφει command/resources/logs και κάνει basic loop/statement audit. Το αρχικό helper έχει CPU60/AS1GiB· νεότερα scripts έχουν δικό τους μεγαλύτερο όριο.
- `audit()` εντοπίζει statements κάτω από loops και pragmas. Χειρίζεται γενικότερα floor/modulo ως C syntax αλλά **δεν αποδεικνύει** unit stride ή ορθότητα guards.
- `bn(k,h)` παράγει συγκεκριμένο scalar NCHW/D-based BN. Δεν το χρησιμοποιούμε αυτούσιο για NHWC ούτε για direct FLAT χωρίς σωστή αλλαγή accesses.

**`vector_review_20261115/prepare.py`:**

- `audit(source,layout)` αναλύει affine coefficients για innermost loops και epsilon-independent access stride checks.
- Είναι χρήσιμο για permutation-only outputs, όχι γενικός analyzer arbitrary modulo/guards.
- Ο αριθμός των pragmas και το unit-stride audit δεν αποδεικνύουν register residency, reduction legality για νέο hand-written code ή performance.

**References:**

- `minivggnet_forward_relu_20261115/check.py:harness` — πλήρης forward/ReLU oracle.
- `minivggnet_forward_relu_bn_20261115/check.py:harness` — BN για matrix/NCHW/NHWC.
- `flat_staged_bn_20261115/check.py:harness` — FLAT guards, optional D και valid-pixel BN.
- `pooling_20261116/check.py` — reuse των παραπάνω και ανεξάρτητο loop-based pooling/argmax oracle.
- `fusion_then_vector_20261115/verify.py` — native wrapper με optional case file/source list που επαναχρησιμοποιήθηκε και για τη χωριστή NHWC σύνθεση.

Μερικοί παλιοί checkers κάνουν assertion για ακριβή extracted statement count14 ή3. Μετά από επανεισαγωγή/peeling μπορεί να υπάρχουν περισσότερα statements. Μην πλαστογραφήσεις log για να περάσει το assertion: χρησιμοποίησε κατάλληλο harness/wrapper για το νέο scope και κατέγραψε την πραγματική extraction.

### 20.4 Εξωτερικός source κώδικας που διαβάστηκε

- `/home/stavros/pluto/README.md`, custom fusion interface.
- `/home/stavros/pluto/lib/post_transform.c`, best-loop/intratile optimization.
- `/home/stavros/pluto/lib/tile.c`, ανάγνωση tile sizes και bands.
- `/home/stavros/pluto/lib/framework-dfp.c`, assertion branch των typed/hybrid failures.
- `networks/minivggnet/src/main.c`, πραγματική σειρά network ops και buffers.
- `networks/minivggnet/src/kernel/maxpooling_layer.c`, index/tie/backward contract.
- `batchnorm/minivggnet/bn1/fwd/pluto_fusion_20261115/`, standalone BN artifacts.

## 21. Πρωτόκολλο εργασίας και αναπαραγωγής για τον επόμενο agent

### 21.1 Πριν από νέο πείραμα

1. Διάλεξε ένα σαφές layer/layout/phase scope και ποιο υπάρχον artifact είναι η βάση.
2. Διάβασε το συγκεκριμένο C, το provenance, command και matching numerical report. Μην ξεκινάς από filename ή από μία παλιά πρόταση συνομιλίας.
3. Κατέγραψε input SHA256 και tool build/flags.
4. Χρησιμοποίησε νέο directory για νέο πείραμα. Μην ξανατρέξεις το παλιό generator πάνω στα γνωστά artifacts απλώς για να τα επιθεωρήσεις.
5. Προσδιόρισε ποια υπόθεση ελέγχεται και ποια έξοδος θα την επιβεβαιώσει: κοινός loop, συγκεκριμένος axis, exact tile bounds, όχι μόνο αριθμός pragmas.

### 21.2 Pluto εκτέλεση

Τα `.fst/.precut` διαβάζονται από cwd. Ένα ξεχασμένο αρχείο μπορεί να αλλάξει σιωπηρά την πολιτική της σύγκρισης. Κράτησε καθαρό isolated experiment directory και αποθήκευσε την ακριβή εντολή.

Βάλε όρια CPU/address space/core size και εξωτερικό wall timeout. Κατέγραψε exit code, log και `/usr/bin/time -v` output. Το CPU limit δεν είναι ίδιο με wall clock ή FPGA watchdog. Μην αφήσεις παλιό `out.c` να παρουσιαστεί ως αποτέλεσμα νέας αποτυχημένης εκτέλεσης· οι νεότεροι helpers το διαγράφουν πριν από invocation.

Αν το tool επιστρέψει0, έλεγξε ότι το C υπάρχει, μεταγλωττίζεται και περιέχει όλες τις πράξεις. Το standalone BN diagnostic απέδειξε ότι exit0 δεν αρκεί.

### 21.3 Native validation

Για νέο C χρειάζονται κατάλληλα shaped references και αρχικοποίηση όλων των outputs σε sentinels. Ελέγχονται intermediates και τελικά outputs. Κράτησε guards/partial-sum/tie-sensitive datasets, όχι μόνο ένα θετικό constant input.

Βάλε bounds sanitizer όταν αλλάζουν domains, guards, compaction, modulo/floor ή pooled indexing. Τα datasets που δεν ολοκληρώθηκαν λόγω sanitizer δεν μετριούνται ως επιτυχημένα ή ως ολοκληρωμένα numerical mismatches.

Μην επαναλαμβάνεις άσκοπα tests ακριβώς ίδιων bytes. Για byte-identical packaging μπορείς να κληρονομήσεις το παλιό validation με explicit hash/provenance, όπως στα δύο από τα τρία NHWC variants. Η σύνθεση δύο bodies σε νέο πρόγραμμα ελέγχεται ως νέο source, όπως έγινε στη χωριστή έκδοση.

### 21.4 Coroni και τοπικοί πόροι

Ο χρήστης έχει ζητήσει οι πολλές ανεξάρτητες εργασίες να τρέχουν στον **coroni**, με έως30 threads όταν υπάρχει λόγος. Τα fusion checks χρησιμοποίησαν λίγα παράλληλα jobs επειδή τα cases ήταν λίγα. Υπήρξε πραγματική πίεση δίσκου στο laptop σε άλλες φάσεις του project.

Remote root που χρησιμοποιήθηκε:

```text
/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project
```

Μεταφέρθηκαν μόνο απαιτούμενα sources/checkers/metadata. Native binaries έμειναν στον server. Τοπικά ανακτήθηκαν JSON/logs, όχι μεγάλα builds. Μην υποθέσεις ότι υπάρχει λειτουργικό `~/pluto` στον coroni: στα παρόντα runs το Pluto εκτελέστηκε τοπικά, οι native checks κατά κανόνα στον server. Υπήρξαν και παλιότερες τοπικές native εκτελέσεις όταν ο server δεν ήταν διαθέσιμος, όπως τεκμηριώνουν τα reports.

Παράδειγμα της native εντολής που χρησιμοποιήθηκε για τα τελικά pooling outputs, ως αναφορά αναπαραγωγής και **όχι εντολή να ξανατρέξει τώρα**:

```sh
python3 -B experiments/fusion/pooling_20261116/check.py \
  --cases experiments/fusion/pooling_20261116/cases_canonical.json \
  --sources out.c --jobs 3 --out-dir results/fusion/NEW_CHECK_DIRECTORY
```

Τα paths μέσα στο harness πρέπει να δείχνουν στο σωστό remote root. Έλεγξε hashes και μετά την επιστροφή των reports.

### 21.5 Πριν από Spike/FPGA ή performance claim

Πρέπει να έχουν παραχθεί πραγματικός RVV source και linked measurement executables με σωστούς drivers. Χρειάζονται σωστά assembly/clobbers/register groups/VL tails, κατάλληλο reference και το κοινό [πρωτόκολλο δίκαιων μετρήσεων](conv/FAIR_MEASUREMENTS.md).

Το σύνολο padding, required transforms, compaction/dense output production και fused phases πρέπει να έχει συνεπές timing scope ανά σύγκριση. Δεν αφαιρούμε το κόστος κάποιας απαιτούμενης φάσης για να φανεί το fusion καλύτερο. Native check loops πολλών datasets δεν είναι αυτομάτως κατάλληλοι FPGA measurement drivers.

Στις παρούσες fusion εκδοχές αυτό το στάδιο **δεν υπάρχει ακόμη**. Δεν υπάρχει άδεια από το παρόν report για εκτέλεση στο board.

## 22. Ισχυρά συμπεράσματα, όρια και διορθώσεις παλιών διατυπώσεων

### 22.1 Τι στηρίζεται άμεσα στα στοιχεία

- Υπάρχουν σωστά scalar fused C για forward/ReLU/BN και για BN/pooling στα συγκεκριμένα cases.
- Το maxfuse μπορεί να ξαναλλάξει προηγούμενο vector order και να φέρει k εξωτερικά.
- Η NHWC smart/typed/hybrid σύγκριση έχει ακριβώς τις επιτυχίες/αποτυχίες του πίνακα9.4, όχι ό,τι συνέβη στο NCHW.
- Το `.precut` παράδειγμα δείχνει εφικτό width-vectorizable schedule μέσω δικής μας ρητής καθοδήγησης.
- Υπάρχει πραγματικό guard-loss/bounds bug στο συγκεκριμένο FLAT compaction roundtrip.
- Το κοινό TK16 έδωσε kb+k outer fusion και δεν έλυσε μόνο του το desired inner-k σχήμα.
- Με pooling η canonical αναπαράσταση ολοκλήρωσε μετασχηματισμούς που δεν ολοκλήρωσαν τα παλιά generated inputs στα δοκιμασμένα όρια.
- Τα τελικά τρία pooling outputs είναι αριθμητικά ελεγμένα με ακριβή argmax, όχι απλώς visual inspection.

### 22.2 Τι δεν έχει αποδειχθεί

- Καθολικά μέγιστο fusion, βέλτιστο schedule ή καλύτερη policy για όλα τα layers/layouts.
- Ότι το μεγαλύτερο pragma count σημαίνει καλύτερο vectorization/performance.
- Ότι το partial spatial fusion απέφυγε τις memory round trips ή κρατά όλα τα απαιτούμενα values σε registers.
- Ότι ένα πλήρες fused input γίνεται δεκτό από τον τρέχοντα TileMind adapter.
- Ότι τα παλιά cache tiles ή maximal register blocks παραμένουν σωστά/βέλτιστα μετά την προσθήκη BN/pool.
- Γενική bitwise FP32 ισοδυναμία μετά από vector reductions ή FMA/reassociation.
- Πραγματική συμπεριφορά/επιτάχυνση σε RVV/Spike/Verilator/FPGA για τα νέα fused prototypes.
- Ακριβής root cause του DFP assertion, του γρήγορου NCHW post-tiling exit1 ή του guard loss μέσα στο toolchain.
- Αδυναμία του stock Pluto να ολοκληρώσει τα resource-bounded failures με διαφορετικό input/όριο/config.

### 22.3 Φράσεις που δεν πρέπει να επαναληφθούν χωρίς διόρθωση

| Παραπλανητική φράση | Ακριβέστερη διατύπωση |
|---|---|
| «Identity διαλέγει loop order χωρίς skewing» | Identity παραλείπει τη βασική αναζήτηση· το intratileopt μπορεί να αλλάξει order |
| «Αφού δεν υπάρχουν tiles, δεν υπάρχουν bands» | Bands υπάρχουν ως ιδιότητα του schedule πριν από codegen tiling |
| «Όσους αριθμούς δώσουμε στο tile.sizes τόσοι loops tiled» | Εφαρμόζονται μόνο στις coordinates/bands που πράγματι επιλέγει το Pluto |
| «Με precut δώσαμε μόνο fusion, η vector σειρά ήταν αυτόματη» | Δόθηκε και ρητή σειρά, με πρόσθετο fusion/fission σε σχέση με baseline |
| «Typed/hybrid είναι το ίδιο» | Διαφορετικές policies, με κοινό DFP/solver route εδώ |
| «GLPK είναι αυτόματο cache tiling» | Είναι solver· άσχετο με το δικό μας LLC μοντέλο |
| «Το k tile ήταν32, άρα είχαμε channel blocking» | Στο conv1_2 K32, TK32 ήταν full extent, χωρίς πραγματικό partial block |
| «Αρκεί να μετακινήσουμε όλο το x/t loop» | Η ασφαλής μετακίνηση αφορά τον MAC, όχι αυθαίρετα seeds/ReLU/reductions/guards |
| «Το standalone BN vectorized πλήρως» | Pragmas μόνο στο normalization, όχι έτοιμο RVV mean/variance lowering |
| «Το pooling είναι fused, άρα δεν υπάρχει Y traffic» | Τα σημερινά C εξακολουθούν να γράφουν/διαβάζουν Y |
| «Native PASS σημαίνει έτοιμο board kernel» | Ελέγχθηκε scalar semantics· δεν υπάρχουν fused RVV measurement binaries |
| «Το report έχει PASS, άρα το σημερινό input είναι ελεγμένο» | Απαιτείται hash MATCH ή νέο validation, ειδικά στα δύο παλιά NHWC inputs |

### 22.4 Προηγούμενα automatic-TSS diagnostics

Στη συνομιλία υπήρξε και προσωρινή δοκιμή stock Pluto/GLPK automatic tiling για convolution, με καταγεγραμμένο τότε abort και χωρίς τέτοιο abort όταν αφαιρέθηκε το determine-tile-size. Το `/tmp` diagnostic δεν είναι διαθέσιμο στην τρέχουσα διασταύρωση. Δεν το χρησιμοποιούμε ως σημερινό αναπαραγώγιμο αποδεικτικό ούτε ως γενική κρίση για GLPK/DFP. Η απόφαση να αποφευχθεί η patched automatic-TSS λύση παραμένει απαίτηση του χρήστη, ανεξάρτητα από εκείνο το scratch test.

## 23. Λογικά επόμενα βήματα, χωρίς να ξαναγίνει όλη η διερεύνηση

Τα παρακάτω είναι προτάσεις συνέχειας, **όχι εργασίες που ολοκληρώθηκαν με αυτό το report**.

### 23.1 Πρώτα οριστικοποίηση του συγκεκριμένου baseline

Ο χρήστης ζήτησε τρεις NHWC versions για επιθεώρηση/σύγκριση και διαφορετικό pooling fusion scope ανά layout. Δεν επέλεξε τελικό FPGA νικητή. Μην αντικαταστήσεις αυτή την επιλογή με το δικό σου αγαπημένο policy.

Για minimal-change NCHW/FLAT χωρίς pooling, σημείο αναφοράς παραμένει το maxfuse baseline και ο έλεγχος μόνο του MAC interchange. Για τη νεότερη BN+pool εργασία τα ακριβή canonical conv2_2 outputs είναι η βάση επιθεώρησης. Αν το νέο ζητούμενο δεν ξεκαθαρίζει ποιο από αυτά ακολουθούμε, ρώτησε συγκεκριμένα αντί να ξεκινήσεις μεγάλο sweep.

### 23.2 Περιορισμένο scalar/vector-order βήμα

- Εντόπισε logical output axis από subscripts.
- Αν γίνει MAC interchange, διατήρησε seeds, πλήρη reduction και epilogue semantics.
- Μην επιβάλεις fission ReLU/mean ως νέα απαίτηση: ο χρήστης είχε δεχθεί explicit RVV reduction handling.
- Επαλήθευσε μία επιλεγμένη περίπτωση και το πραγματικό generated source, όχι μόνο parser metadata.
- Αν χρειαστεί καθοδήγηση `.precut/.fst`, δήλωσε πόσο schedule είναι δικό μας και τι άλλαξε σε σχέση με baseline.

Δεν χρειάζεται γενικός νέος compiler ή patch του Pluto για να διερευνηθεί μία δηλωμένη περίπτωση. Τα πειράματα αυτά δεν δικαιολογούν μαζικό textual rewriting arbitrary loops χωρίς συμβόλαιο και checks.

### 23.3 Σχεδίαση του RVV BN lowering

Χρειάζεται συμφωνημένη αριθμητική πολιτική για mean/variance: διατήρηση αρχικής order ή αποδεκτή reassociation/tolerance. Μετά:

- per-channel vector accumulators για NHWC/FC1,
- spatial partial vectors και τελική horizontal reduction για NCHW/FLAT,
- σωστή αρχικοποίηση accumulator και preservation tails,
- variance μετά από mean, normalization μετά από variance,
- Xnorm store, gamma/beta και invstd reuse όπου νόμιμο,
- register accounting μαζί με τον πραγματικό overlap των convolution/BN/pooling φάσεων.

Αποφυγή περιττών vsetvli, double buffering και τοποθέτηση loads/stores είναι σημαντικά στο project, αλλά χρειάζονται έλεγχο στο νέο assembly. Δεν κληρονομούνται αυτόματα από έναν παλιό FP16 κώδικα ή από μη fused unrolls.

### 23.4 Pooling lowering και memory lifetime

Για NHWC επιδίωξε channel vectors για τις4 spatial θέσεις. Για NCHW/FLAT σχεδίασε pooled-width mapping και σύγκρινε loads/slides μόνο όπου υπάρχει λόγος. Διατήρησε την tie policy των indices και δοκίμασε αρνητικά windows, zero/ties και tails.

Αν επιδιώξουμε άμεση χρήση freshly normalized values στους registers, μπορεί να χρειαστεί διαφορετικό spatial blocking από το delayed schedule των σημερινών NCHW/NHWC outputs. Αυτό είναι νέα μετατροπή, όχι απλή μετονομασία του υπάρχοντος C ως output-stationary.

Η αφαίρεση Y ή άλλου buffer έρχεται μετά από σαφή consumer/backward ανάλυση. Κάθε τέτοια αλλαγή χρειάζεται δικό της validation και συγκρίσιμο measurement scope.

### 23.5 Μετά schedule και buffers: TileMind/cache

Έλεγξε πρώτα αν ο υπάρχων parser δέχεται το επιλεγμένο fused source. Μην υποθέσεις ότι δέχεται όλο το `.precut`, τα pooled guards ή τα mixed schedule coordinates.

Αν απαιτείται μικρή είσοδος canonicalization, κράτησέ την στο δικό μας adapter και έλεγξε equivalence. Ο solver παραμένει αμετάβλητος. Σταθεροποίησε phase-aware byte footprint και band mapping, δώσε LLC budget ρητά και επιβεβαίωσε τα tiles στο πραγματικό Pluto output.

Το κοινό TK16 diagnostic δεν αποτελεί ήδη λύση για preserving kb/inner-k. Αν επανέλθει αυτή η κατεύθυνση χρειάζεται ρητό πείραμα περιορισμένης fusion/optimization μέσα στα channel blocks.

### 23.6 Μόνο στο τέλος hardware readiness

Κάθε νέο RVV kernel χρειάζεται ορθότητα, assembly/resource audit και τελικό single-kernel measurement executable με κατάλληλο reference/driver. Οι περίπλοκες reduction/tail/pooling πράξεις απαιτούν ουσιαστικό verification. Έπειτα εφαρμόζεται το υπάρχον fair-measurement πρωτόκολλο και ζητείται/λαμβάνεται σαφής εντολή για FPGA execution.

Δεν είναι αναγκαίο να επαναληφθούν όλες οι παλιές scalar δοκιμές για να γίνει αυτό. Τα matching sources/reports του παρόντος handoff είναι η βάση για στοχευμένη νέα εργασία.

## 24. Κείμενο για παράδοση σε νέο agent

```text
Διάβασε πρώτα:
/home/stavros/pluto_work/docs/FUSION_HANDOFF_20261116.md

Το workspace είναι /home/stavros/pluto_work. Μελετάμε stock-Pluto fusion
MiniVGGNet forward→ReLU→training BN και max pooling για Ara/RVV.
Υπάρχουν ελεγμένα scalar C και source hashes, όχι ακόμη fused RVV
generators ή FPGA measurement binaries. Μην αλλάξεις/patchάρεις Pluto
ή TileMind και μην ξεκινήσεις board runs από την ύπαρξη native PASS.

Δες ιδιαίτερα τα3 NHWC conv2_2 BN versions και τα3 canonical pooling
outputs. Στο NCHW/FLAT μένει RVV reduction/MAC-order lowering· στο NHWC
το maxfuse συχνά βγάζει το k εξωτερικά. Τα guards/argmax/backward buffers
είναι μέρος της ορθότητας. Δύο παλιά NHWC input PASS είναι ιστορικά με
άλλο σημερινό hash· οι τρέχοντες verified sources φαίνονται στο audit.

Μην ξανατρέξεις όλα τα πειράματα για να ανασυνθέσεις την κατάσταση.
Διάβασε το report και ακολούθησε το συγκεκριμένο νέο ζητούμενο που θα δοθεί.
```

Η παράδοση αυτή ολοκληρώνει την τεκμηρίωση. Δεν δηλώνει επιλογή τελικού performant kernel ούτε εξουσιοδότηση νέας εκτέλεσης.
