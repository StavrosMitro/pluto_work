> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# Pluto cheatsheet — για convolutions σε Ara (RVV)

Ισχύει για το Pluto στο `~/pluto` (commit `dc46216`, pet 0.11.7, LLVM 14).
Στήλη **Πηγή** στους πίνακες: `τρέξιμο` = το είδαμε να δουλεύει εδώ,
`κώδικας` = διαβασμένο στον πηγαίο κώδικα, `-h` = μόνο από το κείμενο βοήθειας.

---

## 1. Σε μία ματιά

- Το Pluto παίρνει **scalar C** και βγάζει **scalar C** με άλλη σειρά βρόχων, tiling και unroll.
- **Δεν** βγάζει vector εντολές και **δεν** ξέρει τίποτα για το Ara (VLEN, LMUL, lanes, latencies).
- Σου δίνει τη **δομή των βρόχων**. Το RVV kernel το γράφεις εσύ από αυτή.
- Η βασική εντολή που χρησιμοποιείς πάντα:

```bash
~/pluto/polycc input.c --pet --noparallel --nounrolljam --debug -o out.c > out.log 2>&1
```

> **Προσοχή στα defaults.** Σε αυτή την έκδοση το tiling, το OpenMP και το
> unroll-jam (×8) είναι **ενεργά** αν δεν τα κλείσεις. Το `-h` γράφει λάθος ότι
> τα `--tile` και `--parallel` είναι κλειστά. Χωρίς `--nounrolljam` το conv μπορεί
> να ξεδιπλωθεί σε 5 βρόχους ×8 (το είδαμε με `--ufactor=2` στο NCHW FLOW 1), που
> είναι 37.449 αντίγραφα της εντολής και γεμίζει τη μνήμη.

---

## 2. Πού είναι τα πάντα

| Τι | Πού |
|---|---|
| Το Pluto | `~/pluto/polycc` |
| Φάκελος εργασίας | `~/pluto_work/conv/` |
| Είσοδοι | `pluto_conv_nchw_input.c`, `pluto_conv_nchw_rsc_input.c`, `pluto_conv_flat_input.c`, `pluto_conv_nchwc_input.c` |
| Script (preprocess + probe + έλεγχος) | `~/pluto_work/conv/probe.sh` |
| Πειράματα | `~/pluto_work/conv/work_*/` (ένας φάκελος ανά πείραμα) |
| Πλήρες `-h` | `~/pluto_work/conv/polycc_help.txt` |

**Ένας φάκελος ανά πείραμα.** Το polycc αφήνει κρυφά αρχεία εκεί που τρέχει
(`.srcfilename`, `.outfilename`, `.head`, `.tail`, ...) και διαβάζει το
`tile.sizes` από εκεί. Διαδρομές **χωρίς κενά**.

---

## 3. Η είσοδος: τι δέχεται το Pluto

| Κανόνας | Γιατί |
|---|---|
| `#pragma scop` ... `#pragma endscop` γύρω από τους βρόχους | Μόνο αυτό το κομμάτι μετασχηματίζεται |
| Όρια βρόχων = σταθεροί αριθμοί | Πεδία struct ή μεταβλητές runtime δεν είναι affine |
| Πολυδιάστατοι πίνακες `I[c][y][x]` | Flat δείκτης `c*H*W + ...` = γινόμενο, όχι affine |
| Μία εντολή `O[..] += I[..] * W[..]` | Scalar `sum` δένει όλες τις επαναλήψεις μεταξύ τους |
| Pre-padded input, χωρίς `if` | Τα `if` για το padding σπάνε τον κώδικα σε άκρα/εσωτερικό |
| Το bias εκτός SCoP | Απλούστερο· στο kernel είναι η αρχικοποίηση του accumulator |
| Καμία inline asm, καμία κλήση συνάρτησης | Το pet δεν βλέπει μέσα |
| **Όχι βρόχος μίας επανάληψης** (π.χ. batch με N=1) | Το Pluto καταρρέει: `Can't associate domain iterator...` |
| Το layout = η σειρά των δεικτών | Το Pluto **δεν** αλλάζει layout· άλλο layout = άλλο αρχείο |
| Η σειρά του αθροίσματος (c,r,s) = όπως τη γράφεις | Ο scheduler δεν την αλλάζει· άλλη σειρά = άλλο αρχείο |

Macros των αρχείων μας (στο `gcc -E -P`):

| Macro | Σημαίνει | Default |
|---|---|---|
| `-DN=` | Batch (με 1 δεν γράφεται βρόχος) | 1 |
| `-DC=`, `-DK=` | Κανάλια εισόδου / εξόδου | 32, 32 |
| `-DP=`, `-DQ=` | Ύψος / πλάτος εξόδου | 32, 32 |
| `-DFLOW=` | Σειρά βρόχων 0–3 (περιγραφή στην κορυφή κάθε αρχείου) | 0 (flat: 2) |
| `-DB=` | Μέγεθος block (μόνο NCHWc) | 8 |
| `-DCOMPACT=1` | Flat χωρίς θέσεις-σκουπίδια | 0 |

---

## 4. Εντολές

### Με το script

```bash
cd ~/pluto_work/conv
./probe.sh nchw                                   # nchw | nchw_rsc | flat | nchwc
EXTRA="-DB=8" TAG=_b8 ./probe.sh nchwc
SHAPE="-DN=1 -DC=32 -DK=64 -DP=16 -DQ=16" TAG=_conv3 ./probe.sh nchw
FLOWS="1 2" ./probe.sh nchw
```

### Με το χέρι

```bash
cd ~/pluto_work/conv && mkdir -p work_x && cd work_x
gcc -E -P -DN=1 -DC=32 -DK=32 -DP=32 -DQ=32 -DFLOW=1 ../pluto_conv_nchw_input.c -o input.c
P=~/pluto/polycc
```

| Θέλω να δω... | Εντολή |
|---|---|
| Τι σειρά προτείνει το Pluto | `$P input.c --pet --noparallel --notile --nounrolljam --debug -o auto.c > auto.log 2>&1` |
| Το ίδιο, μετρώντας και το reuse των I, W | πρόσθεσε `--rar` |
| Τη δική μου σειρά (FLOW), με tiling | `$P input.c --pet --noparallel --identity --tile --nounrolljam --nointratileopt --debug -o tiled.c > tiled.log 2>&1` |
| Τι μοιράζεται μέσα σε ένα block | `--ufactor=2` αντί για `--nounrolljam` (όχι μεγαλύτερο, βλ. §8) |

Δοκιμασμένα εδώ: ο τρόπος με `--identity` (όλες οι οικογένειες) και το
`--ufactor=2` (NCHW FLOW 1). Ο αυτόματος τρόπος (χωρίς `--identity`) και το
`--rar` **δεν έχουν τρέξει ακόμα** σε αυτά τα αρχεία.

### Έλεγχος ορθότητας

Τα αρχεία μας είναι πλήρη προγράμματα και τυπώνουν checksum:

```bash
gcc -w input.c -o in.bin && ./in.bin
gcc -w out.c   -o out.bin && ./out.bin     # πρέπει να είναι ίδιο
```

Το checksum ελέγχει ότι προστίθενται οι **σωστοί όροι**, όχι η **σειρά** τους
(οι τιμές είναι μικροί ακέραιοι). Για fp16 θέλει ξεχωριστή σύγκριση με ανοχή.

### Προστασία από εκτέλεση που ξεφεύγει

```bash
( ulimit -v 3000000; timeout 300 $P input.c ... )   # όριο ~3 GB και 5 λεπτά
ps -o pid,rss,etime,comm -C pluto,cc1               # ποιος τρώει μνήμη
pkill -f tool/pluto                                  # σταμάτημα
```

---

## 5. Πώς διαβάζεις το log (`--debug`)

| Γραμμή | Τι λέει |
|---|---|
| `T(S1): (1, k, 1, oj, ...)` | Η σειρά των βρόχων. Τα `0`/`1` είναι σταθερές, όχι βρόχοι |
| `loop types (...)` | `loop` / `scalar` για κάθε θέση |
| `[pluto_tile] Outermost tilable bands` + `(t4, t5, ...)` | Ποιες θέσεις του `T(S1)` γίνονται tile |
| `[Pluto] After tiling:` | Η σειρά με τους βρόχους των tiles (`k/32`, ...) μπροστά |
| `[Pluto] After intra-tile optimize` | Η σειρά αφού ο vector βρόχος πήγε στο εσωτερικό |
| `[pluto-intra-tile-opt] Score for loop` | Το score κάθε υποψήφιου vector βρόχου |
| `Unroll jam candidates` / `No unroll jam loop candidates found` | Τι ξεδιπλώθηκε |
| `Cost for loop: X` | Αρνητικό = ο βρόχος απορρίφθηκε για unroll |

Τα `tNN` είναι θέσεις στο **τελευταίο** `T(S1)` που τυπώθηκε. Όταν μπερδεύεσαι,
κοίτα το ίδιο το `.c`: εκεί φαίνεται ποιος βρόχος είναι ποιος.

---

## 6. Το αρχείο `tile.sizes`

- Αρχείο στον φάκελο όπου τρέχεις το polycc. **Μόνο αριθμοί**, ένας ανά γραμμή, χωρίς σχόλια.
- Ένας αριθμός για κάθε **βρόχο του band**, με τη σειρά του band (όχι της εισόδου).
- Αν λείπει: όλα τα tiles είναι **32**.
- Αριθμός ≥ μέγεθος του βρόχου = «μη σπάσεις αυτόν τον βρόχο».
- Γίνεται tile **μόνο το εξωτερικό permutable band**.

Τα bands που μετρήσαμε στο pilot (C=K=P=Q=32, `--identity --tile`):

| Οικογένεια | FLOW 0 | FLOW 1 | FLOW 2 | FLOW 3 |
|---|---|---|---|---|
| NCHW (c→r→s) | k,c,oj,oi | k,oj,oi,c | k,c | c,oj,oi |
| NCHW (r→s→c) | k,r | k,oj,oi,r | k,r | c,oj,oi,k |
| FLAT | k,c,t | k,t,c | k,c | c,t |
| NCHWc B=8,16 | kb,cb,oj,oi | kb,oj,oi,cb | kb,cb | cb,oj,oi |
| NCHWc B=32 | oj,oi,r | = FLOW 0 | cc,oj,oi,kk | = FLOW 0 |

Κανόνας: το band σταματάει ακριβώς πριν από τον **δεύτερο** βρόχο του αθροίσματος.

```bash
printf '4096\n4096\n8\n4096\n' > tile.sizes   # band k,oj,oi,c: σπάει μόνο το oi σε κομμάτια των 8
```

---

## 7. Όλα τα flags

### 7.1 Αυτά που χρησιμοποιείς

| Flag | Default | Τι κάνει | Τι σου δίνει | Πηγή |
|---|---|---|---|---|
| `--pet` | off (clan) | Διαβάζει την είσοδο με το pet | Απαραίτητο: τα αρχεία μας έχουν δοκιμαστεί μόνο έτσι | τρέξιμο |
| `-o αρχείο` | `<είσοδος>.pluto.c` | Όνομα εξόδου | | τρέξιμο |
| `--noparallel` | parallel **on** | Κλείνει το OpenMP | Έξοδο χωρίς `#include <omp.h>` / `#pragma omp` | τρέξιμο |
| `--parallel`, `--parallelize` | **on** | OpenMP στον εξωτερικό parallel βρόχο | Τίποτα για το Ara | τρέξιμο |
| `--identity` | off | Παραλείπει τον αυτόματο scheduler | Κρατάει τη δική σου σειρά βρόχων | τρέξιμο |
| `--tile` / `--notile` | **on** | Tiling του εξωτερικού band | Κομμάτια (strip-mining με τον βρόχο κομματιών έξω) | τρέξιμο |
| `--intratileopt` / `--nointratileopt` | on | Φέρνει τον «καλύτερο» βρόχο στο εσωτερικό | Σου δείχνει ποιος βρόχος είναι ο vector | τρέξιμο |
| `--prevector` / `--noprevector` | on | `#pragma ivdep` + `#pragma vector always` στον vector βρόχο | Σημάδι για τον vector βρόχο | τρέξιμο |
| `--unrolljam` / `--nounrolljam` | **on** | Unroll-and-jam | Δείχνει τι μοιράζεται σε ένα block· επικίνδυνο (§8) | τρέξιμο |
| `--ufactor=N` | 8 | Παράγοντας του unroll-jam | Ίδιος για όλους τους βρόχους | τρέξιμο |
| `--rar` | off | Ο scheduler μετράει και το reuse των πινάκων που μόνο διαβάζονται (I, W) | Πιθανά άλλα schedules (π.χ. skew `oj+r`) | κώδικας |
| `--debug` | off | Αναλυτικό log· κρατάει τα προσωρινά αρχεία | Bands, scores, υποψήφιοι | τρέξιμο |
| `--moredebug` | off | Ακόμα πιο αναλυτικό | Σπάνια χρειάζεται | -h |
| `--silent`, `-q` | off | Καμία έξοδος αν όλα πάνε καλά | | -h |
| `--indent`, `-i` | off | `clang-format` στην έξοδο (το κάνει το polycc, αν υπάρχει το `/usr/bin/clang-format`) | Πιο ευανάγνωστο `.c` | κώδικας |
| `--help`, `-h` / `--version`, `-v` | | | Το `-h` έχει λάθος defaults | τρέξιμο |

Το `--rar` επηρεάζει **μόνο** την επιλογή του scheduler. Με `--identity` δεν κάνει τίποτα.

### 7.2 Tiling

| Flag | Default | Τι κάνει | Για το Ara | Πηγή |
|---|---|---|---|---|
| `--second-level-tile` | off | Δεύτερο επίπεδο tiling (για L2). Οι λόγοι διαβάζονται μετά τα μεγέθη στο `tile.sizes`, default 8 | Όχι όσο το layer χωράει στην LLC | κώδικας |
| `--determine-tile-size` | off | Διαλέγει μεγέθη με μοντέλο cache | Ακατάλληλο: σταθερές 512/32 για x86 | κώδικας |
| `--cache-size=bytes` | 1048576 | Μέγεθος cache για το παραπάνω μοντέλο | Μόνο με `--determine-tile-size` | κώδικας |
| `--data-element-size=bytes` | 8 | Μέγεθος στοιχείου για το μοντέλο | 4 για float, 2 για fp16 | κώδικας |
| `--diamond-tile` / `--nodiamond-tile` | on (μόνο με tile) | Diamond tiling για stencils | Δεν αφορά conv | -h |
| `--full-diamond-tile` | off | Πλήρες diamond tiling | Δεν αφορά conv | -h |
| `--ft=N`, `--lt=N` | -1 | Πρώτο/τελευταίο επίπεδο για tiling | Δεν το έχω δοκιμάσει | κώδικας |

### 7.3 Παραλληλισμός (threads — δεν αφορούν το Ara)

| Flag | Default | Τι κάνει | Πηγή |
|---|---|---|---|
| `--innerpar` | off | Προτιμά εσωτερικό παραλληλισμό από wavefront | -h |
| `--multipar` | off | Όλοι οι βαθμοί παραλληλισμού (ανοίγει και το parallel) | κώδικας |
| `--forceparallel=<bitvec>` | 0 | Αναγκάζει βάθη να θεωρηθούν parallel | -h |
| `--per-cc-obj` | off | Ξεχωριστά όρια απόστασης ανά συνεκτική συνιστώσα | -h |

### 7.4 Fusion (μόνο όταν το SCoP έχει πάνω από μία εντολή)

Τα αρχεία μας έχουν μία εντολή, άρα δεν αλλάζουν τίποτα. Θα μετρήσουν αν βάλεις
bias ή ReLU μέσα στο SCoP.

| Flag | Τι κάνει | Πηγή |
|---|---|---|
| `--smartfuse` | Default: ευρετικό ανάμεσα στα δύο | -h |
| `--nofuse` | Καμία συγχώνευση βρόχων | -h |
| `--maxfuse` | Μέγιστη συγχώνευση | -h |
| `--typedfuse`, `--hybridfuse`, `--delayedcut` | Θέλουν build με GLPK ή Gurobi | κώδικας |

### 7.5 Ανάλυση εξαρτήσεων και επίλυση

| Flag | Default | Τι κάνει | Πηγή |
|---|---|---|---|
| `--isldep` | on | Εξαρτήσεις με isl | κώδικας |
| `--candldep` | off | Εξαρτήσεις με candl | -h |
| `--lastwriter` / `--nolastwriter` | off | Αφαιρεί μεταβατικές εξαρτήσεις (μόνο με isldep) | κώδικας |
| `--isldepaccesswise` / `--isldepstmtwise` | accesswise | Εξαρτήσεις ανά πρόσβαση ή ανά εντολή | κώδικας |
| `--isldepcoalesce` | off | Συγχώνευση εξαρτήσεων· κλειστό λόγω πιθανού bug (σχόλιο στον κώδικα) | κώδικας |
| `--islsolve` | on | ILP με isl | κώδικας |
| `--pipsolve` | off | ILP με PIP | -h |
| `--coeff-bound=N` | χωρίς όριο | Όριο στους συντελεστές των hyperplanes (περιορίζει το skew). Δεν το έχω δοκιμάσει | κώδικας |
| `--glpk`, `--gurobi`, `--lp`, `--dfp`, `--ilp`, `--lpcolor`, `--clusterscc` | | Υπάρχουν μόνο σε build με GLPK ή Gurobi | κώδικας |

### 7.6 Παραγωγή κώδικα και διάφορα

| Flag | Default | Τι κάνει | Πηγή |
|---|---|---|---|
| `--nocloogbacktrack` | backtrack on | Κλείνει το backtrack του CLooG | -h |
| `--cloogsh` | off | Απλό convex hull στο CLooG | -h |
| `--cloogf=N`, `--cloogl=N` | -1 | Πρώτο/τελευταίο επίπεδο βελτιστοποίησης του CLooG | κώδικας |
| `--codegen-context=N` | κανένα | «Οι παράμετροι είναι τουλάχιστον N». Άχρηστο με σταθερά μεγέθη | -h |
| `--iss` | off | Index set splitting | -h |
| `--readscop` | off | Είσοδος από αρχείο scoplib αντί για C | -h |
| `--bee` | off | Pragmas για Bee+Cl@k | -h |
| `--flic`, `--fast-lin-ind-check` | off | Γρήγορος έλεγχος γραμμικής ανεξαρτησίας | κώδικας |
| `--nodepbound`, `--scalpriv`, `--time` | off, off, on | Υπάρχουν στον κώδικα· δεν τα έχω εξετάσει | κώδικας |

---

## 8. Vectorization: τι βολεύει και τι όχι

### Τι βολεύει

| Τι | Πώς σε βοηθάει |
|---|---|
| Intra-tile optimization + prevector | Βρίσκει τον βρόχο που γίνεται vector και τον βάζει στο εσωτερικό με `ivdep` |
| Ο δείκτης του vector βρόχου στην **τελευταία** διάσταση του πίνακα | Συνεχόμενη μνήμη, άρα `vle`/`vse` |
| Πίνακας που δεν εξαρτάται από τον vector βρόχο | Scalar: `vfmacc.vf` |
| Parallel βρόχοι (k, oj, oi) | Μπορούν να γίνουν vector ή block· οι βρόχοι αθροίσματος (c, r, s) όχι |
| Tiling του vector βρόχου με tile = VLMAX | Strip-mining με τον βρόχο κομματιών **έξω** από το άθροισμα |
| `--identity` | Επιβάλλεις το dataflow που θέλεις· το Pluto κάνει τη μηχανική δουλειά |
| `--rar` | Αποκαλύπτει reuse του input που αλλιώς δεν μετράει |
| `--ufactor=2` μία φορά | Απογραφή: τι μοιράζεται ανάμεσα στα αντίγραφα ενός block |
| Flattened είσοδος (γραμμένη από σένα) | Μακρύ vector όταν η γραμμή είναι μικρότερη από το VLMAX |

Το score του intra-tile optimization (`lib/post_transform.c:253`):

```
score = 2·(προσβάσεις με stride 1..4) + 4·(αμετάβλητες) + 8·(vectorizable) − 16·(οι υπόλοιπες)
```

Vectorizable = parallel βρόχος όπου κάθε πρόσβαση είναι συνεχόμενη ή αμετάβλητη.

Τι διαλέγει ανά layout (υπολογισμένο από τον τύπο):

| Layout (I / W / O) | Vector βρόχος | Dataflow |
|---|---|---|
| NCHW / KCRS / NKHW | `oi` | Vector στο πλάτος, W scalar |
| NHWC / RSCK / NHWK | `k` | Vector στα κανάλια εξόδου, I scalar |
| NHWC / KRSC / NHWK | `c` (άθροισμα, χωρίς `ivdep`) | Vector στα κανάλια εισόδου + reduction |

### Τι δεν βολεύει

| Τι | Συνέπεια |
|---|---|
| Κανένα μοντέλο μηχανής | Δεν βρίσκει «το καλύτερο»· βγάζει υποψήφιους που μετράς εσύ |
| Δεν ενώνει βρόχους (coalescing), δεν βάζει masks/compress | Το flattening το γράφεις εσύ στην είσοδο |
| Δεν αλλάζει layout | Ένα αρχείο ανά layout |
| Δεν ξέρει slides, LMUL, registers | Όλα αυτά στο microkernel |
| Στο C το `O` γράφεται στη μνήμη σε κάθε εντολή | Το «μένει σε register» το κάνεις εσύ: load πριν το άθροισμα, store μετά |
| Ο scheduler κρατάει τη σειρά του αθροίσματος | Δεν σπάει ποτέ σε πολλούς accumulators (reassociation) |
| **Το unroll-jam αλλάζει τη σειρά του αθροίσματος** | Διαφορετικό στρογγύλεμα σε fp16 |
| **Το unroll-jam πιάνει όλους τους βρόχους με τον ίδιο παράγοντα** | Στο NCHW FLOW 1: k, oj, c, r, s, δηλαδή U⁵+U⁴+…+1 αντίγραφα |
| Όριο registers του unroll-jam = 32, ανά βρόχο | Δεν ξέρει το LMUL· για 3 πίνακες βγαίνει U ≤ 15 (υπολογισμός από τον τύπο, όχι μέτρηση) |
| Default tile 32 | Σπάει το άθροισμα όταν C > 32· κρύβει τα tiles όταν τα μεγέθη είναι ≤ 32 |
| Tile μόνο στο εξωτερικό band | Αν ο vector βρόχος είναι εκτός band, δεν σπάει με `tile.sizes` |
| Skewed schedules (πιθανά με `--rar`) | Όρια με `min`/`max`, δύσκολα για vectors |
| Θεωρεί «συνεχόμενο» και stride 2–4 (`SHORT_STRIDE 4`) | Σε RVV αυτό θέλει strided loads (`vlse`) |
| Τα pragmas είναι για icc/gcc | Ο clang τα αγνοεί· για clang: `#pragma clang loop vectorize(enable)` |

Αντίγραφα της εντολής με unroll-jam σε 5 βρόχους:

| U | 2 | 4 | 8 | 12 | 15 |
|---|---|---|---|---|---|
| Αντίγραφα | 63 | 1.365 | 37.449 | 271.453 | 813.616 |

Άρα: `--nounrolljam` παντού, `--ufactor=2` μόνο για απογραφή, και το πραγματικό
block ανά LMUL (π.χ. 4, 12, 15 κανάλια) μόνο στο microkernel.

---

## 9. Από την έξοδο του Pluto στο RVV kernel

Δεν μεταφράζεις γραμμή προς γραμμή. Συμπτύσσεις πρώτα.

1. **Αγνόησε τους βρόχους για τα υπόλοιπα** (`for (;t<=..;t++)`). Διάβασε μόνο το πρώτο σώμα.
2. **Δώσε ονόματα**: σύγκρινε μία εντολή με την αρχική (`t9`=k, `t11`=oj, ...).
3. **Ρόλος κάθε βρόχου**: εσωτερικός με `ivdep` = vector· βήμα `+=U` = block· όρια `32*t` = tile.
4. **Το σώμα είναι καρτεσιανό γινόμενο**: γράψ' το ως έναν τύπο με offsets.
5. **Απογραφή**: πόσα διαφορετικά `O` (accumulators), `I` (διανύσματα εισόδου), `W` (scalars).
6. **Τι κερδίζεις από κάθε block**: ποιος πίνακας δεν εξαρτάται από αυτόν τον βρόχο.
7. **Βγάλε τα loads/stores έξω** μέχρι τον βρόχο από τον οποίο δεν εξαρτώνται.

Ποιος πίνακας δεν εξαρτάται από ποιον βρόχο:

| Πίνακας | Δεν εξαρτάται από | Block εκεί σημαίνει |
|---|---|---|
| `O[k][oj][oi]` | c, r, s | Output stationary: ο accumulator μένει σε register |
| `I[c][oj+r][oi+s]` | k | Ένα διάνυσμα εισόδου για πολλά κανάλια εξόδου |
| `W[k][c][r][s]` | oj, oi | Ένα βάρος για πολλές θέσεις εξόδου |

Χρήσιμα blocks για το kernel: **k** (UK κανάλια) και **oj** (UJ γραμμές). Τα r, s
τα ξεδιπλώνεις πλήρως (9 taps), το c μένει βρόχος. Όριο: **UK·UJ + 3 ≤ groups του LMUL**.

---

## 10. Το Ara σε αριθμούς

| Παράμετρος | Πού μπαίνει |
|---|---|
| VLEN, LMUL, SEW | VLMAX = VLEN·LMUL/SEW: το tile του vector βρόχου |
| Registers: 32 (m1), 16 (m2), 8 (m4), 4 (m8) groups | UK, UJ στο kernel |
| Lanes | **Πουθενά στο Pluto.** Θεωρητικά μια γεμάτη εντολή = VLEN/(64·lanes) κύκλοι FPU |
| LLC, DDR | Πουθενά, όσο το layer χωράει στην LLC |
| L1-D του CVA6 | Τα scalar βάρη (`flh`) περνάνε από εκεί: κράτα τα ανά block μέσα στο μέγεθός της |

Γραμμή ή flattened: όσο VLMAX ≤ πλάτος γραμμής, η λύση ανά γραμμή γεμίζει το
vector. Πάνω από αυτό θέλεις flattened (ή NCHWc όσο VLMAX ≤ κανάλια).

---

## 11. Παγίδες αυτής της έκδοσης

| Παγίδα | Τι κάνεις |
|---|---|
| Το `-h` λέει ότι `--tile` και `--parallel` είναι κλειστά· είναι ανοιχτά | `--notile`, `--noparallel` όταν δεν τα θες |
| Unroll-jam ×8 ενεργό από default | `--nounrolljam` πάντα |
| Βρόχος μίας επανάληψης = κατάρρευση | Μην τον γράφεις (τα αρχεία μας το κάνουν ήδη για N=1) |
| Default tile 32 = τα μεγέθη του pilot | Οι βρόχοι των tiles δεν φαίνονται στο `.c`· διάβασε το log ή δώσε `tile.sizes` |
| Σχόλια στο `tile.sizes` | Το χαλάνε· μόνο αριθμοί |
| Δύο πειράματα στον ίδιο φάκελο | Μπερδεύονται τα κρυφά αρχεία· ένας φάκελος το καθένα |
| Το checksum περνάει αλλά η σειρά του αθροίσματος άλλαξε | Αναμενόμενο με unroll-jam· για fp16 σύγκρινε με ανοχή |
