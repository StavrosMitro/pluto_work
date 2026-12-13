# Loop transformations και Pluto στη διπλωματική: θεωρία και δουλειά

Γράφτηκε 2026-12-12 από τα `.md` του repo (docs/, todo/, tools/, READMEs των ροών, experiments/, results/) και τις
σημειώσεις των προηγούμενων sessions. Είναι **σύνοψη**: για κάθε θέμα δίνεται το αρχείο με τις λεπτομέρειες.
Δεν έτρεξε τίποτα καινούργιο για αυτό το κείμενο. Η μόνη επεξεργασία ήταν το διάβασμα των
`results/pluto_flow/*/fpga_measurements.csv` για τον πίνακα της §8.4.

Σε κάθε αποτέλεσμα σημειώνεται από πού προκύπτει:
**[board]** = κύκλοι στο ZCU102, **[Spike]** = εντολές στον Spike (όχι κύκλοι), **[host]** = αριθμητικός έλεγχος στον
host, **[Pluto]** = ανάλυση της εξόδου/log του Pluto, **[ανάλυση]** = υπολογισμός από τύπους, **[εκτίμηση]** = με
υπόθεση που δεν έχει επιβεβαιωθεί.

---

## Περιεχόμενα

1. [Το πρόβλημα: MiniVGGNet σε Ara](#1-το-πρόβλημα-minivggnet-σε-ara)
2. [Θεωρία Α: το πολυεδρικό μοντέλο και ο Pluto](#2-θεωρία-α-το-πολυεδρικό-μοντέλο-και-ο-pluto)
3. [Θεωρία Β: μετασχηματισμοί που κάνουμε εμείς μετά τον Pluto](#3-θεωρία-β-μετασχηματισμοί-που-κάνουμε-εμείς-μετά-τον-pluto)
4. [Θεωρία Γ: cache tiling και επιλογή tile sizes](#4-θεωρία-γ-cache-tiling-και-επιλογή-tile-sizes)
5. [Θεωρία Δ: το backward pass ως loop nests](#5-θεωρία-δ-το-backward-pass-ως-loop-nests)
6. [Ο Pluto στην πράξη: όσα μάθαμε για το εργαλείο](#6-ο-pluto-στην-πράξη-όσα-μάθαμε-για-το-εργαλείο)
7. [Η δουλειά, ροή προς ροή](#7-η-δουλειά-ροή-προς-ροή)
8. [Τι δείχνουν οι μετρήσεις](#8-τι-δείχνουν-οι-μετρήσεις)
9. [Κανόνες μεθοδολογίας που αποφασίστηκαν](#9-κανόνες-μεθοδολογίας-που-αποφασίστηκαν)
10. [Ανοιχτά θέματα](#10-ανοιχτά-θέματα)
11. [Πρόταση για δομή κεφαλαίων](#11-πρόταση-για-δομή-κεφαλαίων)
12. [Βιβλιογραφία](#12-βιβλιογραφία)
13. [Χάρτης αρχείων](#13-χάρτης-αρχείων)

---

## 1. Το πρόβλημα: MiniVGGNet σε Ara

### 1.1 Τα layers

MiniVGGNet: CONV 32 → CONV 32 → POOL → CONV 64 → CONV 64 → POOL → FC 512 → FC (10 ή 100 κλάσεις· το E2E
χρησιμοποιεί CIFAR-100). Όλα τα conv είναι 3×3, stride 1, pad 1. FP32, batch 32 στις νεότερες ροές.

| Layer | C → K | P = Q | MACs / εικόνα | Χαρακτήρας |
|---|---|---|---:|---|
| conv1_1 | 3 → 32 | 32 | 0,88 M | πολύ μικρό C |
| conv1_2 | 32 → 32 | 32 | 9,44 M | μεγάλο σε χώρο (pilot layer) |
| conv2_1 | 32 → 64 | 16 | 4,72 M | |
| conv2_2 | 64 → 64 | 16 | 9,44 M | μεγάλο σε κανάλια |
| fc1 | 4096 → 512 | – | 2,1 M | βάρη 8 MiB, το μόνο που δεν χωράει στην LLC |
| fc2 | 512 → 10/100 | – | μικρό | |

Επιπλέον: max pooling (pool1, pool2), batch norm (bn1–bn5, training), ReLU, dropout, softmax.
Για κάθε conv μετράμε τρία passes: **fwd**, **dInput** (backward data) και **dWeights** (backward weights).

### 1.2 Το hardware

| Στοιχείο | Τιμή | Πηγή |
|---|---|---|
| Πλακέτα | ZCU102 στον coroni, CVA6 + Ara, bare-metal, M-mode, χωρίς μετάφραση διευθύνσεων | `docs/FPGA_ON_CORONI.md`, `tools/pluto_tss/README.md` §8 |
| Ρολόι | 50 MHz | σημειώσεις LLC probes |
| Bitstreams | `L<lanes>_V<VLEN>`: Οκτώβριος L2_V256, L2_V1024, L2_V4096, L4_V512, L4_V2048, L4_V8192· Δεκέμβριος L2_V1024, L4_V2048, L2_V4096, L2_V2048, L4_V4096 | |
| Vector registers | 32 × VLEN· με LMUL οι groups γίνονται 32/LMUL (m1 32, m2 16, m4 8, m8 4) | RVV 1.0 |
| VLMAX (FP32) | VLEN · LMUL / 32 | |
| LLC | 2 MiB, 8 ways, 256 KiB ανά way, γραμμή 64 B στα L2 (4096 sets) και 128 B στα L4 (2048 sets). Ψευδοτυχαία αντικατάσταση, write-back, write-allocate | `tools/pluto_tss/README.md` §8 |
| L1 του CVA6 | L1D 8 KiB write-through, L1I 4 KiB. **Τα vector loads/stores του Ara δεν περνάνε από την L1D**: η πρώτη cache που βρίσκουν είναι η LLC | ίδιο, `docs/conv/LAYOUT_AND_BLOCKING.md` §5 |
| Latencies (από τον χρήστη) | LLC hit 12, miss 32 κύκλοι· scalar load 11· FMA FP32 latency 4· unit-stride vector load lanes × 4 B/κύκλο | σημειώσεις sessions |
| Throughput FMA | **υπόθεση** 2 FP32 FMA/lane/κύκλο, όχι επιβεβαιωμένο | [εκτίμηση] |

Δύο συνέπειες για τους μετασχηματισμούς:

- Τα layers του MiniVGGNet (εκτός από το fc1) χωράνε πολλές φορές στην LLC. Το cache tiling έχει λοιπόν μικρό περιθώριο
  εδώ. Το register blocking και η επιλογή vector άξονα μετράνε πολύ περισσότερο ([ανάλυση], επιβεβαιωμένο [board] στην §8.3).
- Η επαναφόρτωση partial sums κοστίζει ένα ταξίδι στην LLC μέσω AXI, όχι ένα L1 hit όπως στους x86. Γι' αυτό η σειρά
  των loops που κρατά τους accumulators σε registers (output stationary) έχει μεγάλη σημασία.

---

## 2. Θεωρία Α: το πολυεδρικό μοντέλο και ο Pluto

### 2.1 Το convolution ως SCoP

Ένα SCoP (Static Control Part) είναι κομμάτι κώδικα με affine όρια βρόχων και affine δείκτες πινάκων. Το forward
conv με pre-padded input:

```c
for n, k, h, w:        O[n][k][h][w] = bias[k];                                   // S1
for n, k, h, w, c, r, s: O[n][k][h][w] += I[n][c][h+r][w+s] * W[k][c][r][s];      // S2
```

- **Iteration domain** του S2: το σύνολο των ακέραιων σημείων
  `{(n,k,h,w,c,r,s) : 0≤n<N, 0≤k<K, 0≤h<P, 0≤w<Q, 0≤c<C, 0≤r<3, 0≤s<3}`.
- **Access functions**: affine απεικονίσεις από το domain στους δείκτες κάθε πίνακα. Π.χ. για το `I`:
  `(n,k,h,w,c,r,s) ↦ (n, c, h+r, w+s)`.
- **Schedule** (μετασχηματισμός): μια affine απεικόνιση `θ_S(i) = T·i + t` που δίνει σε κάθε σημείο μια
  «χρονοσφραγίδα». Οι γραμμές του `T` λέγονται **hyperplanes**. Μια μετάθεση των γραμμών είναι interchange, μια
  γραμμή με πολλούς μη μηδενικούς συντελεστές είναι skew, μια σταθερή γραμμή (scalar dimension) χωρίζει statements
  (fission) ή τα βάζει στη σειρά.

Ο Pluto διαβάζει το C μέσω του **pet** (`--pet`), αναλύει εξαρτήσεις με το **isl**, βρίσκει schedule με ILP και
παράγει C με το **CLooG**. Ό,τι δεν είναι affine (κλήσεις συναρτήσεων με pointer, inline asm, όρια από struct,
flat δείκτες `c*H*W+...`) δεν γίνεται δεκτό ή χάνει πληροφορία (`docs/PLUTO_CHEATSHEET.md` §3).

### 2.2 Εξαρτήσεις και νομιμότητα

Δύο σημεία εξαρτώνται αν αγγίζουν το ίδιο στοιχείο και τουλάχιστον ένα γράφει (RAW, WAR, WAW· με `--rar` μετρώνται και
read-after-read ως πληροφορία reuse, όχι ως περιορισμός). Στο conv **οι μόνες εξαρτήσεις του S2 είναι οι διαδοχικές
ενημερώσεις του ίδιου `O[n][k][h][w]`**, δηλαδή η αλυσίδα της άθροισης πάνω στα `c, r, s`.

Ένα schedule είναι νόμιμο αν για κάθε εξάρτηση `s → t` ισχύει `θ(t) − θ(s) ≻ 0` λεξικογραφικά. Ο Pluto **δεν κάνει
reassociation**: η άθροιση θεωρείται εξάρτηση και η σειρά της (`c → r → s` όπως γράφτηκε) διατηρείται. Γι' αυτό τα
αποτελέσματα του Pluto βγαίνουν bitwise ίδια με το scalar, και γι' αυτό ο Pluto δεν σπάει ποτέ μια άθροιση σε πολλούς
accumulators. Το unroll-and-jam όμως αλλάζει τη σειρά της άθροισης (`docs/PLUTO_CHEATSHEET.md` §8).

### 2.3 Permutable band και ο κανόνας της band

Μια ομάδα διαδοχικών hyperplanes λέγεται **permutable band** αν κάθε εξάρτηση έχει απόσταση ≥ 0 σε **κάθε** hyperplane
της ομάδας. Τότε οι βρόχοι της μπορούν να αλλάξουν σειρά μεταξύ τους και να γίνουν **tile** μαζί (ορθογώνια tiles στις
συντεταγμένες του schedule).

Στο fwd NCHW, σειρά `n,k,h,w,c,r,s` (`docs/PLUTO_NO_IDENTITY_20261128.md` §1):

| Βρόχος | Απόσταση εξάρτησης | Στην band; |
|---|---|---|
| n, k, h, w | 0 | ναι |
| c | ≥ 0 (ο πρώτος βρόχος της άθροισης) | ναι |
| r | από `(c, r=2)` σε `(c+1, r=0)`: **−2** | **όχι, η band σταματά** |
| s | από `(r, s=2)` σε `(r+1, s=0)`: −2 | όχι |

**Κανόνας:** χωρίς skew, η band είναι οι parallel βρόχοι + ο πρώτος βρόχος της άθροισης. Σταματά ακριβώς πριν από τον
δεύτερο βρόχο της άθροισης. Αν ο vector βρόχος γραφτεί μετά (π.χ. `w` innermost), μένει κι αυτός έξω από την band και
δεν μπορεί να γίνει tile με `tile.sizes`. Το είδαμε σε όλα τα inputs του pilot: bands `k,c,oj,oi` / `k,oj,oi,c` /
`k,c` κ.λπ. (`docs/PLUTO_CHEATSHEET.md` §6).

### 2.4 Skewing: πώς ο Pluto βάζει όλη την άθροιση στην band

Το skew `2c + r` αντισταθμίζει το −2: `2·(+1) + (−2) = 0`. Το `6c + 2r + s`: `6 − 4 − 2 = 0`. Έτσι ο ελεύθερος
scheduler του Pluto βγάζει `(n, k, h, w, c, 2c+r, 6c+2r+s)` και όλοι οι βρόχοι μπαίνουν σε μία band.

- Ο μετασχηματισμός είναι unimodular (ορίζουσα 1): με `u = 2c+r`, `v = 6c+2r+s` αντιστρέφεται ως `r = u − 2c`,
  `s = v − 2u − 2c`, άρα κρατά τα ίδια ακέραια σημεία (`METHODOLOGY_AND_CORRECTNESS.md` §3).
- **Το skew δεν αλλάζει τη σειρά των αθροίσεων.** Τρεις skewed εκδοχές του conv2_1 fwd NCHW έδωσαν hash ίδιο με το
  scalar [host] (`PLUTO_NO_IDENTITY` §7).
- Γενικά, η τελευταία skewed συντεταγμένη είναι οι βρόχοι της άθροισης **«ισιωμένοι» σε έναν μετρητή**: π.χ.
  `93r + 31s + c` είναι η θέση του `(r,s,c)` στη σειρά της άθροισης όταν C = 32. Ο συντελεστής που χρειάζεται μεγαλώνει
  με το εύρος των **εσωτερικών** βρόχων της άθροισης: με `c,r,s` (μεγάλος βρόχος πρώτος) αρκούν 2 και 6· με `r,s,c` ή
  `n,h,w` χρειάζονται συντελεστές της τάξης του εύρους τους (C−1, 3(C−1), (W−1)·H).
- Μειονέκτημα: τα όρια των βρόχων γίνονται `max/min`, τα tiles στον χώρο `c,r,s` είναι **πλάγια (parallelogram)**,
  και το unroll-and-jam του CLooG δεν εφαρμόζεται σε βρόχους που εμφανίζονται στα όρια εσωτερικών βρόχων.

### 2.5 Ο αλγόριθμος του Pluto

(Γενική θεωρία, Bondhugula et al. PLDI'08· στοιχεία της υλοποίησης από τον κώδικα, όπως σημειώνεται.)

1. Βρίσκει hyperplanes ένα-ένα, από έξω προς τα μέσα. Για κάθε `φ` ζητά `φ(t) − φ(s) ≥ 0` για όλες τις εξαρτήσεις που
   δεν έχουν ικανοποιηθεί ακόμα (για να μείνει η band permutable).
2. Φράζει την απόσταση των εξαρτήσεων: `φ(t) − φ(s) ≤ u·n + w` και ελαχιστοποιεί λεξικογραφικά `(u, w, …, συντελεστές)`.
   Μικρή απόσταση σημαίνει καλή locality και λιγότερη επικοινωνία μεταξύ tiles. Οι περιορισμοί γραμμικοποιούνται με το
   λήμμα του Farkas. Επιπλέον, τα hyperplanes πρέπει να είναι γραμμικώς ανεξάρτητα.
3. Όταν δεν βρίσκεται άλλο hyperplane που κρατά την band permutable, κάνει **cut**: ικανοποιεί εξαρτήσεις με μια
   scalar διάσταση ή κλείνει την band, και ξεκινά νέα band.
4. Οι συντελεστές ψάχνονται από 0 έως ένα **άνω όριο**. Default: η μεγαλύτερη σταθερά στα όρια των βρόχων μείον 1, μόνο
   όταν βγαίνει ≥ 10 (`lib/framework.cpp:973-989`). Για βρόχους `< 64` το όριο είναι 62, για `< 32` είναι 30. Ο σκοπός
   (σχόλιο στον κώδικα) είναι να αποκλείονται «shifts ανάλογα με τα όρια των βρόχων», ώστε ένα πρόγραμμα με αριθμούς να
   συμπεριφέρεται όπως το αντίστοιχο με σύμβολα. Αυτό ακριβώς αφήνει βρόχους **κάτω από την band** όταν το «ίσιωμα»
   θέλει μεγάλο συντελεστή. Το `--coeff-bound=N` το αλλάζει (§6.3).
5. Μετά: tiling της band (§2.7), intra-tile optimization (§2.8), προαιρετικά unroll-and-jam (§2.9), code generation με
   CLooG.

### 2.6 Fusion και fission

Με πολλά statements (bias + MAC, conv + ReLU + BN + pool), ο Pluto αποφασίζει ποια μοιράζονται βρόχους.

| Flag | Συμπεριφορά (επαληθευμένη στο stock, `pluto-fusion-flags`, `docs/FUSION_HANDOFF_20261116.md` §9) |
|---|---|
| `--smartfuse` (default) | Κόβει πρώτα ανάμεσα σε SCCs διαφορετικής διάστασης (`cut_scc_dim_based`): το conv (7 βρόχοι) γίνεται χωριστό nest, τα 4D ops του epilogue ενώνονται μεταξύ τους |
| `--maxfuse` | Επιθετικό fusion: για inference (BN scale/shift, ReLU, pool 2×2, dropout) όλα κάτω από ένα `n,k,h,w`. Για training BN, το k εξωτερικό και όλο το pipeline του καναλιού μέσα |
| `--nofuse` | Διανομή ανά SCC· στα conv χωρίζει το bias από τον MAC (scalar διάσταση 0/1) |
| `--typedfuse`, `--hybridfuse`, `--delayedcut` | Θέλουν build με GLPK/Gurobi (`~/pluto_glpk`). Στο conv1_2 έδωσαν DFP assertion (`framework-dfp.c:2792`), στο conv2_2 σωστά outputs αλλά BN σε χωριστές ομάδες |
| `.precut` / `.fst` | Αρχεία στον φάκελο εκτέλεσης: το `.precut` δίνει έτοιμες τις πρώτες γραμμές του schedule ανά statement, το `.fst` μόνο ομάδες fusion |

Ο Pluto **δεν κάνει array contraction**: οι ενδιάμεσοι πίνακες μένουν (στο training χρειάζονται ούτως ή άλλως στο backward).

### 2.7 Tiling

Το tiling σπάει κάθε βρόχο της band σε **tile loop** (τα μπλοκ) και **point loop** (μέσα στο μπλοκ).

- Γίνεται tile **μόνο η εξωτερική permutable band**.
- Μεγέθη: από το `tile.sizes` (ένας αριθμός ανά γραμμή, με τη σειρά της band, χωρίς σχόλια) ή από το μοντέλο με
  `--determine-tile-size`. Χωρίς αρχείο: 32 παντού. Αριθμός ≥ εύρους = ο βρόχος δεν σπάει.
- Με `--determine-tile-size` το Pluto καλεί `find_tile_sizes` **αντί** για `read_tile_sizes`: δεν γίνεται να δώσεις
  μερικά μεγέθη με το χέρι και τα υπόλοιπα αυτόματα (`VECTOR_AXIS_CACHE_TILING.md`).
- Σε skewed band, τα tiles είναι ορθογώνια στις skewed συντεταγμένες, άρα πλάγια στις αρχικές.
- `--second-level-tile`: δεύτερο επίπεδο (μικρά μεγέθη και μετά λόγοι στο `tile.sizes`). Δεν χρησιμοποιήθηκε.
- Diamond tiling (`--diamond-tile`, on by default): για stencils με εξαρτήσεις στον χρόνο. Δεν αφορά το conv·
  κλείνουμε με `--nodiamond-tile`.

### 2.8 Intra-tile optimization και `--prevector`

Μετά το tiling, το `--intratileopt` (on by default) φέρνει στο εσωτερικό του tile τον «καλύτερο» βρόχο της band. Σκορ
(`lib/post_transform.c:251-253`):

```
score = 2·(προσβάσεις με stride 1..4) + 4·(αμετάβλητες) + 8·(vectorizable) − 16·(χωρίς reuse)
```

Vectorizable = parallel βρόχος όπου κάθε πρόσβαση είναι συνεχόμενη ή αμετάβλητη. Υποψήφιοι είναι μόνο οι parallel
βρόχοι της band. Το `--prevector` βάζει `#pragma ivdep` / `#pragma vector always` στον επιλεγμένο βρόχο. Αυτό είναι
**η υπόδειξη του Pluto για τον vector άξονα**· RVV δεν βγάζει ποτέ.

Τι διαλέγει ανά layout [Pluto]:

| Layout (I / W / O) | Vector βρόχος | Dataflow |
|---|---|---|
| NCHW / KCRS / NKHW | `w` (oi) | vector στο πλάτος, W scalar (`vfmacc.vf`) |
| NHWC / RSCK / NHWK | `k` | vector στα κανάλια εξόδου, I scalar |
| NHWC / KRSC / NHWK | `c` (άθροισμα, χωρίς ivdep) | vector στα κανάλια εισόδου + reduction |
| dW NCHW | `s` (σκορ 18 έναντι −44)· γι' αυτό η TileMind ροή δίνει ρητά `--reduction-axis w` | |

Προσοχή: θεωρεί «συνεχόμενο» και stride 2–4 (`SHORT_STRIDE 4`), ενώ στο RVV αυτό θέλει strided load (`vlse`).

### 2.9 Unroll-and-jam στον Pluto

Από τον κώδικα (`lib/polyloop.c`, `tool/ast_transform.c`, CLooG `clast.c`) και 220 μετρημένα runs
(`docs/conv/TILE_SIZES_AND_UNROLL.md`, `docs/conv/PLUTO_COMMANDS.md`):

- **Ένας factor U για όλους** τους υποψήφιους βρόχους. Δεν γίνεται «k κατά 8 και oj κατά 2».
- Υποψήφιοι: βρόχοι της εσωτερικής permutable band, όχι tile loops, όχι ο innermost, και κόστος
  `32 − (a·U − t·(U−1)) ≥ 0` (`a` = προσβάσεις στο σώμα, `t` = όσες δεν αλλάζουν με τον βρόχο). Στο conv `a=3, t=1`,
  άρα `31 − 2U ≥ 0`, **U ≤ 15** (μετρημένο: U = 16 απορρίπτεται). Ο όρος `t` εκφράζει reuse σε επίπεδο registers.
- Το CLooG κάνει unroll μόνο αν ο βρόχος δεν εμφανίζεται στα όρια εσωτερικών βρόχων. Με skew αποκλείονται τα `c, r`·
  γι' αυτό τα unroll πειράματα έγιναν με `--identity`.
- Με `--identity` το **tile size λειτουργεί ως διακόπτης**: tile 1 → ο βρόχος παίρνει U· tile 2 < U → το unrolled σώμα δεν
  τρέχει ποτέ (κλείνει)· tile `c` = 1 βάζει τα point loops με tile > 1 μέσα από το `c` (τα αθροίσματα ξαναφορτώνονται),
  tile `c` = 32 τα κρατά έξω. Στο NCHW (Uk, Up) ∈ {(U,1), (1,U), (U,U)}.
- Δεν βγαίνουν: U ≥ 16, διαφορετικός factor ανά βρόχο (π.χ. (8,2), που ήταν ο νικητής NCHW στον Spike), Uk = 2 μόνο του
  στο NCHW. Αυτά τα έγραψε το `gen_kernels.py --set missing`.
- Κίνδυνος: με 5 βρόχους υποψήφιους τα αντίγραφα είναι U⁵+…+1 (U=8: 37.449). Το default unroll-jam ×8 έβγαλε 40 MB C για
  το dW και πάγωσε το laptop δύο φορές. **Πάντα `--nounrolljam`.**

Απόφαση του χρήστη (2026-11-05): **καθόλου unroll-and-jam από τον Pluto**· το register blocking το κάνει δικό μας
script (§3.2).

### 2.10 Τι δεν κάνει ο Pluto

| Δεν κάνει | Ποιος το κάνει στη δουλειά μας |
|---|---|
| Vector εντολές, LMUL, VLEN, lanes, slides | οι δικοί μας RVV generators |
| Αλλαγή layout | ένα scalar input ανά layout· packing βαρών εκτός SCoP |
| Coalescing βρόχων, masks | γράφεται στο input (FLAT stream, coalesced flow) |
| Scalar replacement («ο accumulator μένει σε register») | ο generator: load πριν από την άθροιση, store μετά |
| Reassociation (πολλοί accumulators για μία άθροιση) | horizontal reduction στα dW reduction kernels |
| Μοντέλο μηχανής πέρα από ένα byte budget | δικά μας μοντέλα (§4) |

---

## 3. Θεωρία Β: μετασχηματισμοί που κάνουμε εμείς μετά τον Pluto

Η ροή σε όλες τις εκδοχές είναι: **scalar C → Pluto (schedule + cache tiles) → δικός μας generator (vectorization +
register blocking + pipelining) → RVV inline asm**. Ο generator διαβάζει τα όρια και τη σειρά από το `tiled.c` /
`schedule.json` του Pluto και δεν αλλάζει τη σειρά της άθροισης ανά έξοδο (bitwise ίδιο αποτέλεσμα, εκτός από τις
horizontal reductions).

### 3.1 Vectorization και strip-mining με `vsetvli`

- **Vector άξονας**: ο parallel βρόχος με συνεχόμενη μνήμη (NCHW: `w`, FLAT: `t`, NHWC: `k` στο fwd, `c` στο dInput).
  Τα operands που δεν εξαρτώνται από τον άξονα γίνονται scalar (`vfmacc.vf`).
- **Dynamic strip-mining**: `while (avl > 0) { vl = vsetvli(avl, e32, mL); …; avl -= vl; }`. Ένας kernel ανά (SEW,
  LMUL) τρέχει σωστά σε κάθε VLEN. Κανόνας 1 του PLAN: χρησιμοποιείς το `vl` που επιστρέφει το `vsetvli`.
- **Cache tile ≠ vector strip.** Το cache tile περιορίζει το working set, το strip προσαρμόζει την εκτέλεση στους
  registers. Ένα μικρό cache tile στον vector άξονα (π.χ. 348+348+348+44 στο FLAT dInput) κόβει το VL κάτω από το VLMAX
  ([Pluto], `VECTOR_AXIS_CACHE_TILING.md`). Κανόνας: κράτα ολόκληρο τον vector άξονα όπου γίνεται, αλλιώς tiles ≥ VLMAX
  ή πολλαπλάσια του.
- **Useful LMUL**: μεγαλύτερο LMUL μόνο αν αυξάνει το ενεργό VL. Στο NCHW το VL σταματά στο Q (32 ή 16), στο NHWC στο C.
  Αν ένα LMUL m ήδη δεν γεμίζει το VL, δεν δοκιμάζεται το 2m.

### 3.2 Register blocking (unroll-and-jam στο script)

Unroll-and-jam των **output** βρόχων ώστε κάθε φορτωμένο operand να τροφοδοτεί πολλούς accumulators.

| Layout | Βρόχοι για blocking | Κοινό operand |
|---|---|---|
| fwd NCHW | n, k, h (Un, Uk, Uh) | ένα input vector για όλα τα k |
| fwd FLAT | n, k (+ c ως Uc) | ένα input stream για όλα τα k |
| fwd NHWC | n, h, w | ένα weight vector για όλα τα pixels |
| dInput NCHW/FLAT/NHWC | n,c,h / n,c / n,h,w | |
| dW NCHW/FLAT (Pluto order) | k, c, r (s = 3 slides) | |
| dW NHWC | r, s, c (k SIMD) | |

Budget ([ανάλυση], `docs/conv/TILE_SIZES_AND_UNROLL.md` §6, `docs/conv/PRESENTATION_NOTES.md`):

```
loads:  (accumulators + 1) · LMUL ≤ 32
slides: (accumulators + 4) · LMUL ≤ 32     (4 input temporaries του παλιού FLAT slide pipeline)
```

| LMUL | max accumulators με loads | με slides |
|---:|---:|---:|
| 1 | 31 | 28 |
| 2 | 15 | 12 |
| 4 | 7 | 4 |
| 8 | 3 | 0 (καμία υλοποίηση) |

Κανόνες επιλογής: **componentwise-maximal blocks** (ένα block μένει μόνο αν καμία αύξηση ενός factor δεν χωράει ακόμα
στο tile και στους 32 registers)· ουρές με μικρότερα blocks· μόνο unrolls που αλλάζουν vector registers (Uk = 1 στο
dInput, Un = 1 στο dW, §9).

Ο **reuse** που δίνει κάθε block (`docs/PLUTO_CHEATSHEET.md` §9):

| Πίνακας | Δεν εξαρτάται από | Block εκεί σημαίνει |
|---|---|---|
| `O[k][oj][oi]` | c, r, s | output stationary: ο accumulator μένει σε register |
| `I[c][oj+r][oi+s]` | k | ένα input vector για πολλά κανάλια εξόδου |
| `W[k][c][r][s]` | oj, oi | ένα βάρος για πολλές θέσεις |

Στο NCHW το Up = 2 δίνει και χωρικό reuse: δύο γραμμές εξόδου χρειάζονται 4 γραμμές εισόδου αντί για 3+3.

### 3.3 Scalar replacement και output stationarity

Το C του Pluto γράφει `O` σε κάθε εντολή. Ο generator κάνει **register promotion**: φορτώνει (ή αρχικοποιεί με
`vfmv.v.f` από το bias) τον accumulator πριν από την άθροιση και τον γράφει μία φορά μετά.

- **Output stationarity σε επίπεδο reduction tile**: αν το schedule έχει πολλά reduction tiles ανά output tile, ο
  accumulator μένει σε register για ένα πέρασμα και γίνεται store/load ανάμεσα στα περάσματα.
- **Output stationarity για όλη την άθροιση**: με ένα reduction tile ανά output tile, ένα load (ή init) και ένα store
  ανά vector block εξόδου. Αυτός ήταν ο στόχος του coalesced flow (§7.13): 26 από τα 41 κελιά.

### 3.4 Reuse σε επίπεδο register με slides

Για μία γραμμή εισόδου, τα τρία οριζόντια taps `s = 0,1,2` είναι το ίδιο vector μετατοπισμένο κατά 1. Αντί για τρία
vector loads: **ένα load + δύο `vfslide1down.vf`**, που εισάγουν το επόμενο στοιχείο από scalar register.

- Μετρημένο κέρδος σε matched pairs: **1,34× έως 1,69×** [board] (`WINNER_INTERPRETATION.md`).
- Κανόνας του χρήστη (2026-10-30): όπου τα slides μπορούν να αντικαταστήσουν loads, ο άξονας των taps ξεδιπλώνεται
  πλήρως (Us = 3). Δεν προτείνονται ld παραλλαγές εκεί όπου χωράει sl.
- Εξαιρέσεις: FLAT m8 (δεν χωράει)· NHWC (τα taps είναι κατά `w`, όχι κατά τον vector άξονα).
- Stride 2: δεν σημαίνει «καθόλου slides». `s=0` και `s=2` είναι η ίδια (άρτια) φάση με slide 1· η περιττή φάση
  χρειάζεται δεύτερο load/deinterleave (`STRIDE2_SLIDING_NOTES.md`, μόνο θεωρία).
- Σχήματα των νεότερων generators (`SCHEDULED_UNROLLS.md`): `sc` (load και διαδοχικά in-place slides), `sp` (προφόρτωση
  της επόμενης γραμμής κατά τα FMA).

### 3.5 Software pipelining (double buffering)

Δύο operand groups εναλλάσσονται: το επόμενο operand φορτώνεται πριν από τα FMA του τρέχοντος, ώστε να επικαλύπτονται
μνήμη και FPU. Ονόματα: `db` (NHWC, dW), `sp`, `grouped_sp` (horizontal dW).

- NCHWc: σε 260 matched ζεύγη το db κέρδισε 249 φορές, διάμεσος ld/db = 1,1733 (~14,8% λιγότεροι κύκλοι) [board].
- Απόφαση χρήστη: **μόνο db παραλλαγές** στους νέους generators (`(U+2)·LMUL ≤ 32`)· όλα τα U που χωράνε.

### 3.6 Loop coalescing (flattening)

Η ένωση δύο ή περισσότερων γειτονικών βρόχων σε έναν δείκτη mixed radix, χωρίς αλλαγή της φυσικής διάταξης.

- **FLAT layout (stream)**: γράφεται στο input πριν από τον Pluto `t = h·(Q+2) + w`. Ένας μακρύς vector άξονας
  (1088 στο conv1_2, 288 στο conv2_2) αντί για γραμμή 32/16, με 2 θέσεις-σκουπίδια ανά γραμμή (6,25% / 12,5% έξτρα
  δουλειά) και compaction της εξόδου μετά. Είναι ο τρόπος να γεμίσει το VL σε μεγάλα VLEN όταν η γραμμή είναι μικρή.
- **Coalesced flow** (2026-12-10): συνένωση output βρόχων (π.χ. `p = 16n + h`) και reduction βρόχων (π.χ. `q = 3r + s`)
  στο scalar input. Αλλάζει το πολυώνυμο reuse του μοντέλου του Pluto και άρα τα tiles. Αποτέλεσμα: λιγότερα reduction
  περάσματα ανά output tile (fwd NHWC 71 → 1, dInput NCHW 24 → 1, dW NCHW 1024 → 1) [Pluto]. Σε ένα case το coalescing
  χειροτέρεψε τα πράγματα (fwd FLAT με `(n,k)`: 18 → 72), οπότε η επιλογή γίνεται ανά κελί με κανόνα (§7.13).
- Ο Pluto μόνος του δεν κάνει coalescing.

### 3.7 Loop-invariant code motion (hoisting)

Audit placements (2026-11-04, 2026-12-10): divisions, modulo, min/max, pointers γραμμής και βαρών βγαίνουν έξω από τον
εσωτερικό MAC. Στο dInput NHWC η σπατάλη κώδικα (spills, `mul`) ήταν διάμεσος 31%· διορθώθηκε με post-pass
`hoist_addresses.py` (168/231 kernels ξαναγράφτηκαν). Στο dW FLAT κάθε διεύθυνση ξαναϋπολογιζόταν με `mul` ανά strip·
διορθώθηκε με base pointer ανά γραμμή + immediate offsets.

### 3.8 Horizontal reductions

Στα dW με vector άξονα στον χώρο (`w` ή `t`), οι lanes συσσωρεύουν διαφορετικούς όρους του **ίδιου** βάρους. Οι partial
sums μένουν σε vector registers σε όλο το reduction tile και συνδυάζονται με `vfredusum.vs` στον επίλογο. Αλλάζει η σειρά
του αθροίσματος, άρα ο έλεγχος είναι με ανοχή `4e-6 × Σ|I × dO|`, όχι bitwise. Θέλει `tu` (tail undisturbed) για να
κρατηθούν οι lanes σε κοντό τελευταίο strip.

### 3.9 Data layout transformations

| Layout | I / W / O | Vector άξονας | Σημείωση |
|---|---|---|---|
| NCHW | `[n][c][h][w]` / `[k][c][r][s]` | `w` | VL ≤ Q |
| FLAT | `[n][c][t]`, `t = h(Q+2)+w` | `t` | μεγάλο VL, compaction |
| NCHWc | `[n][cb][h][w][B]` / `[kb][cb][r][s][B][B]` | `kk` (B κανάλια) | σειρά Georganas |
| NHWC | `[n][h][w][c]` / `[r][s][c][k]` (RSCK/HWIO) | `k` | **= NCHWc με B = C = K** |

- Με B = C = K τα `CB = KB = 1` και το NCHWc γίνεται NHWC. Στα plots λέγεται `NHWC (NCHWc, B=C=K)`.
- Packing βαρών εκτός SCoP: dInput `W_RSKC[r][s][k][c] = W[2-r][2-s][c][k]` (NHWC) και `W_KRSC` (NCHW/FLAT), ώστε να
  υπάρχουν unit-stride loads. Στο nhwc_s2 packing ανά k-tile `W[kt][r][s][c][kk]` για να μη συγκρούονται στα sets (§4.2).
- Το layout είναι διαφορετική απόφαση από τη σειρά των βρόχων και από το register blocking. Η ποινή του NCHWc με
  B < C προέρχεται από τη **σειρά** (`cb` έξω από τα pixels), όχι από το layout (`LAYOUT_AND_BLOCKING.md` §3).

### 3.10 Dataflows: output, input, weight stationary

Τρεις ανεξάρτητες επιλογές: φυσικό layout, vector άξονας, και ποιο δεδομένο μένει σε register (dataflow).

Για το pilot layer (C = K = P = Q = 32), [ανάλυση], `LAYOUT_AND_BLOCKING.md` §1:

| | Output stationary | Input stationary |
|---|---|---|
| stores O | K·P·Q = 32.768 | C·K·P·Q = 1.048.576 (32×) |
| loads O | 0 | (C−1)·K·P·Q |
| loads I με loads | 9·C·K·P·Q / Uk | ≈ 9·C·(P+2)(Q+2) |

Το IS έχει λιγότερες συνολικές προσβάσεις μόνο αν Uk < 5 (loads) ή Uk < 2 (slides). Ο liveness περιορισμός: ανάμεσα σε
δύο `c` είναι ζωντανά όλα τα K·P·Q αθροίσματα, ενώ οι registers χωράνε ≤ 32·VLEN/32 στοιχεία. Μέτρηση: §8.5.

---

## 4. Θεωρία Γ: cache tiling και επιλογή tile sizes

### 4.1 Working set και footprint

Footprint ενός tile = τα μοναδικά στοιχεία κάθε πίνακα που αγγίζει. Συντηρητικό όριο: affine **bounding box** ανά
πίνακα (π.χ. `I[c][h+r][w+s]` με tiles `Th, Tr` πιάνει `Th + Tr − 1` γραμμές). Οι βρόχοι **εκτός band** μπαίνουν με όλο
τους το εύρος (αυτό το ξεχνούσε το πρώτο patch και έβγαζε footprints 17,58 MiB).

### 4.2 Associativity: bytes δεν αρκούν

«Χωράει σε bytes» ≠ «χωράει στην cache». Με set index = `(διεύθυνση / L) mod S` και 8 ways, ένα tile χωράει μόνο αν σε
**κάθε set** πέφτουν ≤ 8 γραμμές του (στην πράξη ≤ 7 για περιθώριο). Παραδείγματα από τη δουλειά [ανάλυση]:

- **NHWC RSCK k-tile** (ResNet layer4.0.conv1): ένα k-tile είναι 9·C σειρές των TK·4 B με απόσταση 2 KiB· πέφτει σε
  TK/K των sets με 18 γραμμές/set (> 8 ways) για **κάθε** TK. Δεν χωράει ποτέ. Λύση: packing ανά tile (TK = 128: 5
  γραμμές/set).
- **dW `G[n][k][h][w]`**: το βήμα του `n` είναι 128 KiB = μισό way· όλα τα planes των `n` πέφτουν σε δύο ομάδες sets. Το
  `Tn` το περιορίζουν τα sets, όχι τα bytes.
- Τα αυτόματα μεγέθη του stock Pluto (`--coeff-bound=2048`) χωράνε σε 2 MiB στις 32/32 περιπτώσεις, αλλά σε ≤ 8 γραμμές/set
  μόνο στις 15/32.
- Η LLC αντικαθιστά ψευδοτυχαία: «χωράει» σημαίνει ότι οι γραμμές **μπορούν** να συνυπάρξουν, όχι ότι δεν θα βγουν.

Σχετική κλασική βιβλιογραφία: conflict misses σε blocked αλγορίθμους (Lam–Rothberg–Wolf), επιλογή tile με βάση την
οργάνωση της cache (Coleman–McKinley). Βλ. §12.

### 4.3 Το μοντέλο tile sizes του Pluto (`--determine-tile-size`)

Είναι το μοντέλο του ICS'21 (Narasimhan, Acharya, Baid, Bondhugula), απόγονος της διατριβής MSc της Kumudha KN
(IISc 2019, PolyMage) (`tools/pluto_tss/README.md` §1):

- όγκος tile = άθροισμα των footprints των accesses· `τ_d = γ_d · τ`, όπου `γ_d` (dimensional reuse) = πλήθος accesses
  με temporal reuse κατά τη διάσταση `d`· εξισώνεται με την cache και λύνεται ως προς `τ`.
- Σταθερές του Pluto: vector tile 512 (χωρίς `min` με το μήκος του βρόχου), 32 για parallel και wavefront, στρογγύλεμα στο
  `--ufactor` (8 ακόμα και με `--nounrolljam`). Default `--cache-size` 1 MiB, `--data-element-size` 8.
- Bugs που βρήκαμε [Pluto, κώδικας + gdb]: **B1** χάνεται ο παράγοντας ×32 του parallel loop· **B2** δεν χρησιμοποιούνται
  ποτέ τα όρια των βρόχων (conv1_2 και conv2_2 παίρνουν ίδια tiles)· **B3** βρόχοι κάτω από την band → σκουπίδια· **B4**
  κανόνες του `--parallel` και με `--noparallel`· **B5** μικρότερα.
- **Crash**: η `pluto_get_loops_under` επιστρέφει και βρόχους κάτω από την band, και το μοντέλο γράφει `dimReuse[depth]`
  σε `std::vector<float>(band->width)` (`tile_size_selection_model.cpp:487`, και read OOB στη γρ. 300). Με ASan: 34/34
  αποτυχημένα runs έχουν το ίδιο write.
- Όριο ακόμα και χωρίς bugs: μετράει bytes, όχι sets/ways.

### 4.4 Το δικό μας μοντέλο v3.1 (`tools/pluto_tss`)

Αυτόματη γεννήτρια `tile.sizes` για τον stock Pluto. Το `out.c` βγαίνει byte προς byte ίδιο με stock + `tile.sizes`
(14/14 cases με μία band).

- Κρατά την **οικογένεια** του Pluto: `T_d = clamp(round(γ_d · k / 8), 1, N_d)` με ένα `k` για όλη την band.
- Ελέγχει κάθε μέλος **ανά set**: bounding box ανά πίνακα με ISL, ακριβή offsets αρχής των tiles μέσα στη γραμμή, row-major
  layout από τις δηλώσεις, κάθε διαφορετική γραμμή μία φορά. Συνθήκη: `Σ_πίνακες (χειρότερο set) ≤ ways − reserve` (8 − 1).
- **Απόδειξη** ότι το μοντέλο δεν υποεκτιμά (υποθέσεις Υ1–Υ4: layout, alignment, set index, γεωμετρία).
- Ο έλεγχος **δεν είναι μονότονος** (π.χ. `A[i]`: T = 458736 περνά, 458751 όχι, 458752 περνά). Ορίζονται δύο μονότονα
  όρια, `NEC` (καλύτερο offset) και `SUF` (χειρότερο offset), με `SUF ⇒ EXACT ⇒ NEC`. Δυαδική αναζήτηση για `k_U`, `k_L`
  και ακριβής σάρωση ανάμεσα: **αποδεδειγμένα το μεγαλύτερο μέλος που περνά**.
- Έλεγχοι: 15 cases με μοντέλο = πραγματικό σε κάθε πίνακα· 13.520 συνθετικές συγκρίσεις με 0 υποεκτιμήσεις· 2.870
  συγκρίσεις με εξαντλητική αναζήτηση· η μέτρηση γραμμών απέναντι σε brute force σε 600.000 περιπτώσεις.
- Δύο κριτικές βρήκαν bugs (offset αρχής tile, διπλομέτρηση γραμμής) που διορθώθηκαν.
- Board: τα FC binaries με v3.1 tiles και `aligned(128)` χτίστηκαν, **δεν έτρεξαν**.

Αποτελέσματα (απόσπασμα του §7.1):

| Case | stock → πραγματικές γραμμές/set | v3.1 |
|---|---|---|
| FC fwd | 32,512,1024 → 11 | 32,512,512 (7) |
| FC dW rar | 32,32,15888 → 35 | 32,512,512 (7) |
| dW NCHW conv1_2 | crash | 4,4,3,3,8 (7) |
| dInput FLAT `--identity` | crash | 8,8,1088,16 (7) |
| nhwc_s2 RSCK | crash | **NO_FIT** (ακόμα και tile 1 θέλει 8) |

### 4.5 TileMind (ILP για tile sizes)

TileMind (github `oshy516/TileMind`, commit `29eccd8`) = ILP solver για tile sizes (CBC). Η ροή μας **χωρίς patch**
(`tools/tilemind/REPORT.md`):

```
scalar C → Pluto probe (--identity, full-extent tile.sizes, --intratileopt): σειρά + vector άξονας
        → normalized_input.c → νέο band probe
        → δικός μας adapter: footprints (bounding boxes), LLC budget 2 MiB, vector policy
        → αμετάβλητος TileMind solver → tile.sizes μόνο για την band
        → stock Pluto → tiled C → δικός μας RVV generator
```

- Τι είναι upstream: γέννηση υποψηφίων (**μόνο διαιρέτες** σε κάθε άξονα), αξιολόγηση constraint, objective, CBC. Τι
  είναι δικό μας: footprints, budget, vector policy, ευρετικό κίνησης, απαρίθμηση. «Χωρίς patch» ≠ «χωρίς μοντέλο».
- Objective του upstream: ελάχιστο πλήθος tiles. Όχι κίνηση DRAM, όχι χρόνος.
- Βρόχοι εκτός band «παγώνουν» με όλο τους το εύρος στο footprint.
- Με `--identity` ο vector βρόχος μένει εκτός band, άρα δεν γίνεται tile (NHWC `k`, FLAT `t`, NCHW `w`).
- Επιλογή ανά VLEN/LMUL (matrix): μέγιστο μέσο ενεργό μήκος, μετά λιγότερα tiles.
- Σε 84 ζεύγη conv του board: tiled/untiled διάμεσος **0,999** [board].

### 4.6 Batch-only tiling

Στο dInput/dW conv1_2/conv2_2 (N = 16/32/64): κόβεται μόνο το batch, με το μεγαλύτερο ακέραιο TN που κρατά το
συντηρητικό footprint ≤ 2 MiB (closed form σε Python), όλοι οι άλλοι άξονες ολόκληροι, `--identity` + χειροκίνητο
`tile.sizes`. TN: dInput NCHW/NHWC 7 (conv1_2) / 13 (conv2_2), FLAT 7 / 11. Τρία controls με τον stock Pluto και τα ίδια
μεγέθη βγάζουν byte-identical sources (`docs/conv/BATCH_ONLY_IMPLEMENTATIONS.md`).

### 4.7 Δεύτερο επίπεδο για την L1D (πρόταση, όχι υλοποίηση)

Τα vector loads παρακάμπτουν την L1D, τα scalar (π.χ. βάρη στο `vfmacc.vf`) όχι. Πρόταση: μεγάλο εξωτερικό tile για την
LLC και μικρό εσωτερικό για τα scalar operands που επαναχρησιμοποιούνται στην L1D (8 KiB), με `--second-level-tile`
(`tools/tilemind/L1D_LLC_TILING.md`). Δεν έχει δοκιμαστεί.

---

## 5. Θεωρία Δ: το backward pass ως loop nests

### 5.1 dInput (backward data)

Από τον forward cross-correlation `Y[n,k,u,v] = Σ_{c,r,s} X[n,c,u+r−1,v+s−1]·F[k,c,r,s]`:

```
dX[n,c,h,w] = Σ_{k,r,s} dY[n,k,h−r+1,w−s+1] · F[k,c,r,s]
            = Σ_{k,r',s'} dYpad[n,k,h+r',w+s'] · F[k,c,2−r',2−s']      (r' = 2−r, s' = 2−s)
```

Δηλαδή **gather** με περιστραμμένα κατά 180° βάρη: ίδια μορφή με το forward, με ρόλους `c ↔ k`. Το `k` είναι τώρα το
reduction. Το padding του dY και η περιστροφή/packing των βαρών γίνονται εκτός kernel
(`METHODOLOGY_AND_CORRECTNESS.md` §1). Ελέγχεται απέναντι σε ανεξάρτητο int64 scatter reference.

### 5.2 dWeights

```
dW[k,c,r,s] = Σ_{n,h,w} Xpad[n,c,h+r,w+s] · dY[n,k,h,w]
```

Τα `k,c,r,s` είναι έξοδοι, η άθροιση είναι πάνω στα `n,h,w` (μεγάλη: N·P·Q όροι). Δύο dataflows:

| Dataflow | Vector άξονας | Πώς |
|---|---|---|
| **Pluto order / output stationary** | NHWC: `k` (RSCK)· NCHW: `s` | ένα accumulator vector ανά ομάδα βαρών, άθροιση σε όλα τα n,h,w |
| **Spatial reduction** (NCHW, FLAT) | `w` ή `t` (ο χώρος) | lanes = διαφορετικοί όροι του ίδιου βάρους, `vfredusum` στο τέλος (§3.8) |
| im2col + GEMM (μόνο NCHW) | από τον FC GEMM | `dW[K,D] = A[K,L]·B[L,D]`, L = TN·P·Q, D = 9C· packing ορατό στη μέτρηση |

Συνέπεια για το Pluto: στο dW τα `h,w` μένουν κάτω από την band με τα default όρια (χρειάζεται συντελεστής (W−1)·H), άρα
το `--determine-tile-size` κρασάρει (§6.3).

### 5.3 Training BN, pooling, softmax

- Training BN: για κάθε κανάλι, mean/variance πάνω σε `n,h,w` (reductions), μετά normalization. Το `--maxfuse` βάζει όλο το
  pipeline του καναλιού κάτω από ένα εξωτερικό `k`.
- Pool NHWC: ο Pluto πράγματι μεταφέρει το `c` innermost· στο NCHW μένει `x`. Softmax max/sum/dot: κανένα parallel pragma.
- Το intra-BN loop fusion (fused.c) είναι το default BN· τα inter-operator fusions είναι χωριστά passes.

---

## 6. Ο Pluto στην πράξη: όσα μάθαμε για το εργαλείο

Έκδοση: `~/pluto`, 0.12.0-33-gdc46216, pet 0.11.7, LLVM 14. **Χωρίς καμία αλλαγή** (απόφαση χρήστη: κανένα ή ελάχιστα
patches).

### 6.1 Κρυφά defaults και παγίδες

| Παγίδα | Τι κάνουμε |
|---|---|
| Το `--help` λέει ότι tile, parallel είναι off· είναι **on**. On επίσης intratileopt, diamond-tile, prevector, unroll-and-jam ×8 | δίνουμε ρητά `--noparallel --nounrolljam --nodiamond-tile` |
| Βρόχος μίας επανάληψης (π.χ. N = 1, KB = 1) → abort (`Can't associate domain iterator`, `pluto_stmt_get_remapping`) | δεν γράφουμε τέτοιους βρόχους (`FOR_N`, `FOR_KB`) |
| `tile.sizes` με σχόλια | μόνο αριθμοί |
| Δύο πειράματα στον ίδιο φάκελο | ένας φάκελος ανά run (κρυφά αρχεία `.srcfilename`, `.head` …) |
| Πολλά statements: ο stock ξαναδιαβάζει το `tile.sizes` από την αρχή για κάθε band | ένα statement στο SCoP όπου χρειάζεται |
| `--rar` αγνοείται με `--pet`· χωρίς `--pet` θέλει `--lastwriter`, αλλιώς τελειώνει η μνήμη | |
| Τεράστια έξοδος με unroll-and-jam | `ulimit -v 2097152`, ένα run κάθε φορά |

### 6.2 Τι αλλάζει το schedule

- **Το skew το ελέγχει μόνο το `--identity`**: σε 640 runs (64 συνδυασμοί flags), skew υπάρχει όταν λείπει το
  `--identity` και ποτέ όταν υπάρχει. Τα `--tile`, `--intratileopt`, `--prevector`, `--parallel`, `--diamond-tile` δεν
  αλλάζουν το schedule. Άλλος τρόπος χωρίς skew: `--coeff-bound=1` (band 5).
- Χωρίς `--identity`, η σειρά του input σχεδόν δεν μετράει: κάθε FLOW καταλήγει output stationary· αλλάζει μόνο η σειρά
  των εξωτερικών parallel βρόχων (`PLUTO_COMMANDS.md` C1). Το blocking του Georganas ο scheduler το αναιρεί (C3).
- Στο NHWC η σειρά της άθροισης **στο source** μετράει: `r,s,c` αφήνει το `c` έξω από την band (crash με auto tiles),
  `k,r,s` (channel πρώτο) δίνει `(n,h,w,c,k,2k+r,6k+2r+s)` με 7/7 band.
- `--rar --lastwriter` στο NCHW: hyperplanes σε συντεταγμένες εισόδου (`oj+2c+r`), αλλά η σειρά μένει output stationary.

### 6.3 `--identity` έναντι ελεύθερου scheduler και `--coeff-bound`

| | `--identity` | ελεύθερο + `--coeff-bound=2048` |
|---|---|---|
| Σειρά | αυτή του input | του scheduler (skewed) |
| Band | σταματά πριν από τον 2ο reduction βρόχο | όλοι οι βρόχοι |
| `--determine-tile-size` | κρασάρει (24/24 fwd/dInput conv1_1/conv2_1) | δεν κρασάρει σε κανένα MiniVGG kernel |
| `--coeff-bound` | καμία επίδραση | λύνει κάθε crash στην ακριβή τιμή: NHWC 3(C−1), dW (W−1)·H, dW FLAT T−1 (μία μονάδα λιγότερη κρασάρει ακόμα) |
| Tiles | ορθογώνια | πλάγια στις skewed διαστάσεις |

Επιπλέον: τα 19 kernels που ήδη δούλευαν βγάζουν `out.c` byte προς byte ίδιο με 2048· με `1000000` ίδιο αποτέλεσμα (το
ILP ελαχιστοποιεί συντελεστές). Με συμβολικά όρια το schedule μένει χωρίς flattening ακόμα και με τεράστιο όριο. Ένας
dummy βρόχος `for(i=0;i<994;i++) Dm[i]=0;` μέσα στο SCoP ανεβάζει το default όριο στο 992 με ίδιο αποτέλεσμα.

**Απόφαση χρήστη 2026-12-01: όχι πια `--identity`, ούτε TileMind ή χειροκίνητα μεγέθη.** Νέα δουλειά: stock Pluto,
ελεύθερος scheduler, `--coeff-bound=2048`, `--determine-tile-size --cache-size=2097152 --data-element-size=4`.

### 6.4 Η εντολή της τρέχουσας ροής (pluto_flow)

```bash
~/pluto/polycc scalar.c --pet --tile --determine-tile-size --cache-size=2097152 --data-element-size=4 \
  --coeff-bound=2048 --nofuse --intratileopt --prevector --noparallel --nodiamond-tile --nounrolljam -o tiled.c
```

Για BN/pool `--maxfuse` αντί για `--nofuse` (οι RVV kernels ακολουθούν το fused schedule). Παράδειγμα schedule
(conv2_2 fwd):

| Κελί | MAC schedule | Tiles | Reduction περάσματα |
|---|---|---|---:|
| fwd NCHW | `n,k,h,w,c,2c+r,6c+2r+s` | 32,16,16,512,32,32,32 | 18 |
| fwd NHWC | `n,h,w,k,r,2r+s,189r+63s+c` | 32,8,8,512,8,8,8 | 71 |

Το bias μπαίνει σε χωριστή φάση (scalar διάσταση 0) πριν από τον MAC (1), οπότε ο πρώτος MAC φορτώνει το `O` με το bias.

---

## 7. Η δουλειά, ροή προς ροή

Από 2026-12-02 το repo έχει έναν φάκελο ανά ροή: `conv|fc|operators|results|experiments|networks/<flow>/`, και κελιά
`<layer>/<pass>/<layout>/{scalar, pluto, rvv, harness, measurements.csv}`. Πίνακας ροής ανά κελί: `conv/LAYERS.md`.

### 7.1 pluto_unroll_flow: forward conv1_2/conv2_2 (2026-10-12 … 10-22)

Ο Pluto ως **γεννήτρια unroll**: `--identity` + `tile.sizes` + `--ufactor=U`, με τα tile sizes ως διακόπτες (§2.9).
Translator `pluto2rvv.py` μετατρέπει κάθε έξοδο σε RVV· ό,τι δεν βγάζει ο Pluto το γράφει το `gen_kernels.py --set missing`.

| Βήμα | Stream/FLAT | Κλασικό NCHW | NCHWc |
|---|---|---|---|
| Runs Pluto (unroll map) | 79 | 141 | 105 (+C1–C8 πειράματα) |
| Kernels από Pluto | 397 | 695 | `p_conv*_B*` |
| Kernels από script | 71 | 223 | – |
| Έλεγχος | Spike VLEN 128–4096 fp32/fp16 | Spike | host |

Board (2026-10-15/16, 6 bitstreams, σε δόσεις): conv1_2 επιλογή 200 ανά layout: 2884 PASS, 0 αριθμητικά FAIL, 660 SKIP,
32 timeout (FLAT m8 loads σε L2_V4096/L4_V8192). conv2_2 FLAT/NCHW 100: 1200 PASS. NCHWc 28 ανά B, μετά μόνο db.
Ευρήματα στην §8.

Επίσης: ResNet-18 και παλιά FC runs (`--maxfuse` / auto tiles του stock).

### 7.2 Input stationary (2026-10-25/26)

8.138 νέες πηγές (NCHW spatial SIMD, NHWC output-channel SIMD, NHWC input-channel SIMD), όλες PASS στον Spike σε VLEN
256/4096. Οι 168 έγιναν τελικά OS από τον scheduler. Σύγκριση μόνο με τα αποδεδειγμένα IS: §8.5.
(`experiments/input_stationary/IS_CONCLUSIONS.md`)

### 7.3 batch_tiling_flow: dInput και dWeights conv1_2/conv2_2 (2026-10-26 … 11-04)

- **Skew έναντι noskew**: ελεύθερος scheduler με `--determine-tile-size` δούλεψε στο dInput (12 PASS)· το skew
  αμφισβητήθηκε λόγω δυσκολίας στο unroll· με `--identity` ο Pluto κρασάρει.
- **Ιδιωτικό patched Pluto** (crash guards + capacity check, v1 → v2): τα μεγέθη του (π.χ. dW conv1_2 k14,c10,n20) **δεν**
  είναι αυτά που θα έδινε ο Pluto μόνος (k32,c22,n44). Το v1 και τα 4.473 RVV του διαγράφηκαν (ελλιπές footprint).
- **Unskewed v2**: 36 scalar (18 dInput + 18 dW), όλα σε αρχικούς άξονες, footprints ≤ 2 MiB.
- **Batch-only** (§4.6): 3.480 dInput RVV, 60 + 3.240 dW RVV, 36 im2col/GEMM wrappers.
- **Εξαντλητικές σουίτες «exhaustive but smart»**: dInput 231 kernels / 981 runs· dW 139 kernels / 618 runs (NHWC άλλαξε
  σε RSCK, k-SIMD, όπως το forward).
- Μέτρηση: **ένας αριθμός ανά layer** = padding + kernel + compaction σε ένα διάστημα (το `fence` κάθε ανάγνωσης κύκλων
  χαλάει μετρήσεις ανά μέρος).
- Audits: placements, hoisting, rolled taps έναντι πλήρων (§8.6), timeouts m1 με 4 στοιχεία/lane.

### 7.4 Αυτόματο tiling με το μοντέλο v3.1 (2026-11-07)

§4.4. `tools/pluto_tss/README.md`, `todo/tss.md`. Μένουν aligned builds, `LINE=128` για L4, board.

### 7.5 Fusion conv → ReLU → BN → pool → dropout (2026-11-04/05, 11-15/16)

- Ένα αρχείο από τον πραγματικό κώδικα του vggnet (κανόνας χρήστη), bit-exact με vggnet.
- `--maxfuse --notile`: k εξωτερικό, όλο το κανάλι μέσα· polycc 312 s.
- Το maxfuse δεν βάζει τον MAC με `x` innermost ούτε pragma (`c,x,r',s'`), και η ReLU μοιράζεται βρόχο με το `bn_sum`.
- `.precut`: εμείς δίνουμε σειρά/ομάδες, ο stock Pluto παράγει κοινό `k`, row-level fusion και width pragmas (2/2 native
  PASS). `.fst`: σωστό MAC/ReLU αλλά BN χωριστά. Typed/hybrid: DFP assertion ή BN χωριστά.
- **Απόφαση**: βάση το maxfuse· οι reductions του BN λύνονται στο RVV στάδιο, όχι με fission στο scalar. RVV του fused
  block δεν ξεκίνησε. Σε παύση από 2026-11-05 (`todo/fusion.md`).
- Στα pluto_flow / coalesced υπάρχει κελί `fwd_fused_conv_relu`, αλλά ο χρήστης το άφησε εκτός sweeps.

### 7.6 Stride 2 NHWC με tiling στο k (ResNet-18 layer4.0.conv1, 2026-11-05)

Tiling **από τον Pluto** με `tile.sizes` (όχι kt γραμμένο στο input). Nest `k,oj,oi,r,s,c` με tile.sizes
`128 1 1 3 3 256` → `kT, oj, oi, r, s, c, vector k`. Packing ανά k-tile λόγω sets (§4.2). 204 Spike PASS, έτοιμο για board,
δεν έτρεξε. (`todo/nhwc_s2.md`)

### 7.7 tilemind_flow (2026-11-09 … 11-13)

§4.5. Εφαρμογή: conv1_1/conv2_1 όλα τα passes και layouts, dW direct_gather/packed, fc, operators, fused. 4.744
variants, 69 native/Spike δείγματα· μετρήθηκε στο board. Σύγκριση tiled/untiled με ίδιο register blocking: §8.3.

### 7.8 Operators και reordering πριν από το tiling (2026-11-17)

Pool1/Pool2 fwd/bwd σε NCHW/NHWC και Softmax: πρώτα επιλογή σειράς/vector άξονα από τον Pluto, μετά cache tiles. 11/11
Spike PASS. BN: register sweep, seed alignment.

### 7.9 E2E MiniVGGNet (2026-11-18/19)

`networks/minivggnet_e2e`: batch 32, ένα fwd + ένα bwd, NCHW / NHWC / MIX (block1 NCHW, pool1 αλλάζει σε NHWC), με τους
καλύτερους kernels που δεν έκαναν TIMEOUT. Spike: 23/23 gradients PASS (rel-L2 ≤ 1e-5). FPGA builds υπάρχουν, δεν έτρεξαν.
Κενά: BN NHWC, fc2 dInput.

### 7.10 Μετρητές cache (2026-11-18/19)

4 bitstreams με 6 μετρητές LLC (`PROBE_LLC`) και HPM του CVA6 (L1 misses). Σχέδιο έτοιμο (360 images), δεν έτρεξε.
(`todo/cache_counters.md`)

### 7.11 Pluto χωρίς `--identity` (2026-11-28 … 12-01)

§6.2–6.3. 640 + 204 + 204 + 34 + 71 runs, ASan σε 98 runs. Οδήγησε στην απόφαση της 2026-12-01.
(`docs/PLUTO_NO_IDENTITY_20261128.md`, `experiments/pluto_no_identity_20261128/`)

### 7.12 pluto_flow: stock Pluto σε όλα τα layers (2026-12-02 … 12-09)

- Κελιά ανά layer: `fwd/{NCHW,NHWC,FLAT}`, `dInput/{NCHW,NHWC,FLAT}`, `dWeights_pluto_order/{NCHW,NHWC}`,
  `dWeights_reduction_{NCHW,flat}`, `fwd_fused_conv_relu/NHWC` (όχι στο conv1_1 dInput).
- Generators: `generate_unrolls.py` (baseline register blocks), `generate_scheduled_unrolls.py` (sc/sp/db/grouped/grouped_sp),
  `generate_backward_unrolls.py`. Όρια και σειρά από το tiled.c· maximal blocks για VLEN 512–4096.
- **Fairness**: conv2_2 πρώτο, μετά conv2_1, conv1_2, conv1_1 με ίδιες εντολές Pluto, ίδιο harness, generators που
  αναπαράγουν τα αρχεία byte προς byte, ίδια βήματα sweep. Βρέθηκε μία διαφορά κανόνα (conv1_x φόρτωνε το `s_lo+2`
  αντί για δεύτερο slide) και διορθώθηκε (582 + 291 αρχεία).
- Board: L2_V1024, L4_V2048, L2_V4096 εξαντλητικά· L2_V2048, L4_V4096 με top-40 ανά bitstream. Ops (BN, pool) με την ίδια
  διαδικασία. fc1/fc2: 966/966 PASS.
- Hangs μόνο στο board (όχι bugs των kernels): grouped dW με `vfslide1down` υπό `tu`· pool fwd NCHW με back-to-back
  `vlse32` stride 8 B στα L4· not-started runs στα noprobes builds (reboot PS + retry).
- Σημείωση: στα dInput runs `packing_cycles = 0` γιατί το packing έτρεξε μέσα στο padding (weak refs στο `.got`), άρα
  μέσα στο total.

### 7.13 pluto_coalesced_flow (2026-12-10)

Στόχος: λιγότερα reduction περάσματα ανά output tile → output stationarity σε registers για όλη την άθροιση (§3.3, §3.6).

- 278 runs Pluto για τα 11 kernels του conv2_2· ίδια εντολή για baseline και συνενώσεις.
- Κανόνας επιλογής: footprint ≤ 2 MiB, λιγότερα περάσματα, μετά λιγότερα output tiles. Ο `t` (FLAT), `w` (NCHW), `k`
  (NHWC) μένουν χωριστοί.

| Kernel conv2_2 | Baseline | Coalesced | Συνένωση | Footprint MAC |
|---|---:|---:|---|---:|
| fwd NHWC | 71 | **1** | `(n,h)`, `(r,s,c)` | 434 KiB |
| fwd NCHW | 18 | **1** | `(n,k)`, `(c,r,s)` | 185 KiB |
| fwd FLAT | 18 | 18 | καμία (το `(c,r,s)` δίνει 1 με 4,94 MiB) | 855 KiB |
| dInput NHWC | 2 | **1** | `(n,h)`, `(r,s)` + packing RSKC | 434 KiB |
| dInput NCHW | 24 | **1** | `(n,c)`, `(k,r,s)` | 185 KiB |
| dInput FLAT | 24 | **1** | `(n,c)` | 190 KiB |
| dW Pluto order NHWC | 512 | 3 | `(r,s)`, `(n,h)` | 2.012 KiB |
| dW Pluto order NCHW | 1024 | **1** | `(k,c)`, `(r,s)` | 1.329 KiB |
| dW reduction NCHW | 1024 | **1** | `(k,c)`, `(r,s)` | 1.329 KiB |
| dW reduction FLAT | 1152 | **1** | `(k,c)`, `(r,s)` | 1.341 KiB |

- Τα 4 layers, 41 κελιά· ένα reduction tile σε 26/41.
- Audit: αυστηρός έλεγχος schedule (83/83 tests), δικοί του MAC emitters (hoisting, πραγματικό double buffering, horizontal
  dW χωρίς slide υπό `tu`), Spike `--coverage` όλων των code paths (132/132 στο conv2_2), lint 853 αρχεία.
- **Δεν έχει τρέξει στο board.**

---

## 8. Τι δείχνουν οι μετρήσεις

### 8.1 Layout και blocking (pluto_unroll_flow, per image)

- **B = C (NHWC) κερδίζει μικρότερο B** σε κάθε bitstream: 1,04× έως 4,82× [board]. Όταν K > VLMAX, το NHWC με strips
  είναι 2–17% ταχύτερο από B = VLMAX στο ίδιο LMUL [board]. Αιτία: το B σπάει και το C και προσθέτει load/store partial
  sums ανά `cb`.
- Το VL του NHWC ≤ C: στο conv1_2 (C = 32) το μεγάλο VLEN δεν βοηθάει και το FLAT είναι 1,39× ταχύτερο στο L4_V8192
  [board]. Στο conv2_2 το NHWC κερδίζει το FLAT (1,06–1,33×) και το NCHW είναι έως 2,6× πιο αργό [board].
- Οι καλύτεροι kernels φτάνουν **89–97%** του ιδανικού FPU [board + υπόθεση 2 FMA/lane/κύκλο]. Περιθώριο από layout ≤ ~10%.

### 8.2 Register blocking, slides, pipelining

- Slides έναντι loads: 1,34–1,69× [board].
- db έναντι ld: 249/260 ζεύγη, διάμεσος ~14,8% [board].
- Μεγαλύτερο LMUL δεν είναι πάντα καλύτερο: FLAT V512 m4/Uk4 1,35× ταχύτερο από m2/Uk8 (μισές FMA εντολές), αλλά NCHW
  V2048 m1/Uk8/Up2 κερδίζει γιατί το VL σταματά στο Q = 32 [board].
- Uk > 1 στο dInput: L1I 4 KiB, οι hot loops με Uk = 8 έγιναν 15–18 KB (έναντι 1,7–2,1 KB) με spills [στατική ανάλυση].
  Στο forward το Uc4 έχασε από το Uc2 σε 24/24 ζεύγη NCHW [board].
- Το Spike μετρά εντολές, όχι κύκλους, και ευνοεί από κατασκευή το μεγαλύτερο LMUL. Δεν κατατάσσει.

### 8.3 Cache tiling έναντι untiled

- Ίδιο register blocking, μόνο τα cache domains αλλάζουν (`experiments/untiled_comparison_20261118`): τα περισσότερα
  conv/pool/BN ζεύγη στο ±1–3%.
- Εκεί που το tiling βοηθά: conv1_1 dW NCHW **1,13–1,43×**, conv2_1 dW NHWC 1,03–1,11× [board].
- Εκεί που χαλάει: conv1_1 fwd NHWC 0,87–0,92×, conv1_1 dInput NHWC 0,93× (το untiled ταχύτερο) [board].
- Σε 84 ζεύγη: διάμεσος 0,999 [board].
- Εξήγηση [εκτίμηση με τις latencies]: ανάμεσα σε tiles που χωράνε στην LLC η διαφορά είναι ~1–2% του compute· οι
  latencies μετράνε κυρίως για το register blocking (π.χ. η ροή LLC → Ara πάει από 1,2 M σε 16,5 M όταν το block γίνεται
  μικρό).

### 8.4 pluto_flow: stock Pluto, batch 32 (board, total κύκλοι)

Καλύτερη μετρημένη παραλλαγή (PASS ή NUMERICAL_FAIL), από τα `results/pluto_flow/<layer>/fpga_measurements.csv`:

| Layer | Pass | FLAT | NCHW | NHWC | Bitstream |
|---|---|---:|---:|---:|---|
| conv2_2 | fwd | **77,4 M** | 245,1 M | 153,4 M | L4_V4096 |
| conv2_2 | dInput | 81,0 M | 217,4 M | **57,6 M** | L4_V4096 |
| conv1_2 | fwd | **77,2 M** | 147,5 M | 272,0 M | L4_V4096 |
| conv1_2 | dInput | 80,5 M | 143,0 M | **69,0 M** | L4_V4096 |
| conv2_2 | fwd | **137,4 M** | 289,3 M | 208,2 M | L2_V4096 |

Με την υπόθεση 2 FMA/lane/κύκλο, το ιδανικό για 32 × 9,44 M MACs είναι 37,7 M κύκλοι στα L4. Το καλύτερο FLAT fwd είναι
λοιπόν ~49% [εκτίμηση], ενώ οι per-image kernels του Οκτωβρίου έφταναν 89–97%. **Δεν είναι ελεγχόμενη σύγκριση**:
αλλάζουν N (1 έναντι 32), εύρος χρονομέτρησης (kernel έναντι padding + kernel + compaction) και generators. Δείχνει όμως
προς το ίδιο σημείο με τον πίνακα της §7.13: τα schedules του stock Pluto έχουν πολλά reduction περάσματα (18, 71) και
πλάγια tiles. Αυτό το ελέγχει ο coalesced flow, που περιμένει board.

### 8.5 Input stationary

Οι καλύτερες αποδεδειγμένες IS περιπτώσεις θέλουν **1,95–4,47× περισσότερες εντολές** από τα unrolled OS [Spike]. NCHW
παράδειγμα: −32× input reads, +288× output writes (32 κανάλια × 9 taps) και partial output reads [host model]. Τα
unrolled OS ήδη συνδυάζουν output retention με input reuse. Δεν είναι FPGA slowdown.

### 8.6 NHWC dInput και taps

Η απόδοση του NHWC dInput ακολουθεί τις scalar εντολές ανά FMA (r = −0,67…−0,95) [board + στατική ανάλυση]. Rolled taps
(r1s1) 1,26–1,71× του 32·forward έναντι 1,02–1,09× με πλήρη taps [board]. Στη σειρά `k→r→s` του dInput το πλήρες unroll
των taps είναι καλύτερο.

### 8.7 Συμπεράσματα σε μία γραμμή το καθένα

1. Στον Ara με LLC 2 MiB, το **register blocking + vector άξονας + slides/db** καθορίζουν την απόδοση· το cache tiling
   των MiniVGG layers αλλάζει λίγα.
2. Το layout μετράει μέσω του VL: NHWC όταν C ≥ VLMAX, FLAT όταν η χωρική διάσταση είναι μικρή και το VLEN μεγάλο.
3. Τα **reduction περάσματα** (πόσες φορές ξαναφορτώνονται partial sums) είναι το κρίσιμο μέγεθος ενός schedule· το
   coalescing τα κατεβάζει στο 1 στα περισσότερα κελιά.
4. Ο stock Pluto δίνει νόμιμα, bitwise σωστά schedules, αλλά το μοντέλο tile sizes μετρά bytes (όχι sets), αγνοεί τα όρια
   των βρόχων και κρασάρει όταν μένουν βρόχοι κάτω από την band.

---

## 9. Κανόνες μεθοδολογίας που αποφασίστηκαν

| Κανόνας | Από |
|---|---|
| Κανένα (ή ελάχιστα) patches σε Pluto/TileMind· adapters και config επιτρέπονται | 2026-11-09 |
| Tiling από τον Pluto (`tile.sizes` ή μοντέλο), ποτέ unroll-and-jam από τον Pluto· register blocking από δικό μας script | 2026-11-05 |
| Όχι `--identity`· `--coeff-bound=2048` + `--determine-tile-size`· όχι TileMind ή χειροκίνητα μεγέθη στη νέα δουλειά | 2026-12-01 |
| Μόνο db παραλλαγές, όλα τα U που χωράνε | 2026-11-06 |
| Us = 3 (slides) όπου τα slides αντικαθιστούν loads· όχι ld όπου χωράει sl | 2026-10-30 |
| dInput: μόνο unrolls που αλλάζουν vector registers (Uk = 1)· dW: Un = 1 | 2026-10-29 |
| Ένας αριθμός ανά layer (padding + kernel + compaction), όχι χρονομέτρηση ανά μέρος | 2026-11-02 |
| «Exhaustive but smart»: όχι runs που δεν μπορούν να ενημερώσουν (π.χ. 2m όταν m δεν γεμίζει VL) | 2026-11-02 |
| Fairness ανάμεσα σε layers: ίδιες εντολές, harness, generators, sweep· κάθε διαφορά κανόνα ρωτιέται | 2026-12-04 |
| Numerical FAIL σχεδιάζονται σαν PASS στα plots· οι πίνακες κρατούν την κατάσταση | 2026-11-19 |
| Spike: 5% δείγμα ανά κελί· σε audit `--coverage` όλων των code paths | 2026-12-10 |
| Board runs μόνο με ρητό «ναι» του χρήστη | 2026-12-10 |
| Labels: «Pluto model + our capacity check» για patched αποτελέσματα· «εκτίμηση» για αριθμούς μοντέλων | |

---

## 10. Ανοιχτά θέματα

| Θέμα | Αρχείο |
|---|---|
| pluto_coalesced_flow στο board (4 layers)· packing=0 στα dInput του pluto_flow | `todo/coalesced_layers.md` |
| Fusion: RVV του fused block, reductions BN (ordered ή όχι), conv2_2, V1/V2 buffers | `todo/fusion.md` |
| FC: flags (second-level-tile, dfp, rar+lastwriter, cache-size), script με unrolls | `todo/fc.md` |
| Stride 2 NHWC στο board | `todo/nhwc_s2.md` |
| v3.1: aligned builds, LINE=128, board | `todo/tss.md` |
| TileMind: execution selection, LMUL policy, board | `todo/tilemind.md` |
| E2E στο board· BN NHWC, fc2 dInput | `todo/e2e_minivggnet.md` |
| Μετρητές cache (LLC/L1) | `todo/cache_counters.md` |
| Sweep γραμμής LLC (32/64/128/256 B) | `todo/cache_line_sweep.md` |
| FLAT compaction και επαναμέτρηση | `todo/flat_remeasurement.md`, `docs/conv/FLAT_SPLIT_NP2_BUG.md` |
| Hangs: slide υπό `tu`· pool NCHW `vlse32` στα L4· noprobes not-started | σημειώσεις board |
| L1D δεύτερο επίπεδο tiling | `tools/tilemind/L1D_LLC_TILING.md` |
| Skewed tiles με `.precut` (ορθογώνια tiles στις αρχικές συντεταγμένες) για NHWC/dW | `PLUTO_NO_IDENTITY` §7, §12 |
| Channel blocking στο C για βαθιά layers / μεγάλο VLEN (ResNet conv4/5) | `docs/conv/LAYOUT_AND_BLOCKING.md` §6–7 |

---

## 11. Πρόταση για δομή κεφαλαίων

1. **Εισαγωγή**: DNN training σε vector επεξεργαστή, γιατί loop transformations.
2. **Υπόβαθρο**: RVV και Ara/CVA6 (§1.2)· convolution fwd/dInput/dW ως loop nests (§5)· layouts και dataflows (§3.9–3.10).
3. **Πολυεδρικό μοντέλο και Pluto** (§2): domain, εξαρτήσεις, schedule, band, skew, tiling, intra-tile, fusion,
   unroll-and-jam· τι δεν κάνει (§2.10).
4. **Μεθοδολογία**: ροή scalar → Pluto → generator → RVV (§3)· register blocking, slides, db, coalescing· πρωτόκολλο
   μέτρησης και fairness (§9).
5. **Επιλογή tile sizes** (§4): μοντέλο του Pluto και τα bugs του, v3.1 με αποδείξεις, TileMind, batch-only.
6. **Αποτελέσματα** (§8): layout/VL, register blocking, tiled έναντι untiled, stock Pluto έναντι coalesced, IS.
7. **Συζήτηση και περιορισμοί**: εκτιμήσεις έναντι μετρήσεων, hangs του board, 50 MHz.
8. **Συμπεράσματα και μελλοντική δουλειά** (§10).

---

## 12. Βιβλιογραφία

Τα 1–4 αναφέρονται ήδη στα docs του repo. Τα υπόλοιπα είναι η κλασική βιβλιογραφία των θεμάτων: **έλεγξε τα στοιχεία
(τίτλος, χρονιά, συνέδριο) πριν τα βάλεις στη διπλωματική.** Ακόμα και το Georganas γράφτηκε στο
`LAYOUT_AND_BLOCKING.md` από μνήμη.

1. U. Bondhugula, A. Hartono, J. Ramanujam, P. Sadayappan, *A Practical Automatic Polyhedral Parallelizer and Locality
   Optimizer*, PLDI 2008. (Pluto)
2. S. Narasimhan, A. Acharya, A. Baid, U. Bondhugula, *A practical tile size selection model for affine loop nests*,
   ICS 2021. (`--determine-tile-size`)
3. Kumudha K. N., διατριβή MSc, IISc, 2019 (μοντέλο tile sizes για PolyMage, §4.3).
4. E. Georganas et al., *Anatomy of High-Performance Deep Learning Convolutions on SIMD Architectures*, SC 2018.
   (NCHWc, register blocking)
5. P. Feautrier, *Some efficient solutions to the affine scheduling problem* (Part I/II), IJPP 1992.
6. M. Wolf, M. Lam, *A data locality optimizing algorithm*, PLDI 1991.
7. M. Lam, E. Rothberg, M. Wolf, *The cache performance and optimizations of blocked algorithms*, ASPLOS 1991.
   (conflict misses, §4.2)
8. S. Coleman, K. McKinley, *Tile size selection using cache organization and data layout*, PLDI 1995.
9. R. Allen, K. Kennedy, *Optimizing Compilers for Modern Architectures*, Morgan Kaufmann 2001. (interchange,
   unroll-and-jam, scalar replacement)
10. C. Polychronopoulos, *Loop coalescing: A compiler transformation for parallel machines*, ICPP 1987.
11. C. Bastoul, *Code generation in the polyhedral model is easier than you think*, PACT 2004. (CLooG)
12. S. Verdoolaege, *isl: An integer set library for the polyhedral model*, ICMS 2010· S. Verdoolaege, T. Grosser,
    *Polyhedral extraction tool*, IMPACT 2012. (pet)
13. V. Bandishti, I. Pananilath, U. Bondhugula, *Tiling stencil computations to maximize parallelism*, SC 2012.
    (diamond tiling)
14. K. Goto, R. van de Geijn, *Anatomy of high-performance matrix multiplication*, ACM TOMS 2008. (register/cache blocking
    GEMM)
15. Y.-H. Chen, J. Emer, V. Sze, *Eyeriss*, ISCA 2016. (ταξινομία OS/IS/WS dataflows)
16. M. Cavalcante, F. Schuiki, F. Zaruba, M. Schaffner, L. Benini, *Ara: A 1-GHz+ Scalable and Energy-Efficient RISC-V
    Vector Processor…*, IEEE TVLSI 2020· M. Perotti et al., *A "New Ara" for Vector Computing*, ASAP 2022.
17. F. Zaruba, L. Benini, *The Cost of Application-Class Processing… (CVA6/Ariane)*, IEEE TVLSI 2019.
18. RISC-V "V" Vector Extension, έκδοση 1.0.
19. TileMind: https://github.com/oshy516/TileMind (commit `29eccd8` στη δουλειά μας).
20. T. Grosser, A. Größlinger, C. Lengauer, *Polly: Performing polyhedral optimizations on a low-level intermediate
    representation*, PPL 2012. (δοκιμάστηκε, μόνο για GEMM)

---

## 13. Χάρτης αρχείων

| Θέμα | Αρχείο |
|---|---|
| Pluto: flags, defaults, έξοδος, vectorization | `docs/PLUTO_CHEATSHEET.md` (παλιό, ισχύει στα βασικά) |
| Pluto: όλες οι εντολές που έτρεξαν (stream, NCHW, NCHWc, C1–C8) | `docs/conv/PLUTO_COMMANDS.md` |
| Tile sizes ως διακόπτης unroll | `docs/conv/TILE_SIZES_AND_UNROLL.md`, `conv/pluto_unroll_flow/minivggnet/_shared/fwd/*/PLUTO_UNROLL_MAP.md` |
| Skew, band, `--coeff-bound`, `--determine-tile-size` | `docs/PLUTO_NO_IDENTITY_20261128.md` |
| Μοντέλο tile sizes: bugs, crash, v3.1, αποδείξεις | `tools/pluto_tss/README.md` |
| TileMind ροή | `tools/tilemind/REPORT.md`, `README.md`, `CODEBASE.md` |
| Layout, IS/OS, NHWC = NCHWc B=C, ResNet | `docs/conv/LAYOUT_AND_BLOCKING.md` |
| Σημειώσεις παρουσίασης (m8/slides, bias, stride 2) | `docs/conv/PRESENTATION_NOTES.md` |
| Αρχικό σχέδιο και ιστορικό Οκτωβρίου | `docs/conv/PLAN.md` |
| dInput: μεθοδολογία, μαθηματικά, ορθότητα | `conv/batch_tiling_flow/minivggnet/_shared/dinput/notes/METHODOLOGY_AND_CORRECTNESS.md` |
| Vector άξονας και cache tiling | `…/dinput/notes/VECTOR_AXIS_CACHE_TILING.md` |
| dW dataflows | `conv/batch_tiling_flow/minivggnet/_shared/dweights/DATAFLOW_LOWERING.md` |
| Batch-only | `docs/conv/BATCH_ONLY_IMPLEMENTATIONS.md`, `docs/conv/UNSKEWED_TILING_V2.md` |
| Fusion | `docs/FORWARD_FUSION.md`, `docs/FUSION_HANDOFF_20261116.md`, `todo/fusion.md` |
| pluto_flow: schedules και RVV | `conv/pluto_flow/minivggnet/conv2_2/{SCHEDULED_UNROLLS,BACKWARD_UNROLLS}.md`, `…/fwd/*/PLUTO_TILING_FUSION.md` |
| pluto_coalesced_flow | `conv/pluto_coalesced_flow/README.md`, `…/minivggnet/<layer>/COALESCING_AND_REDUCTION.md` |
| Input stationary | `experiments/input_stationary/IS_CONCLUSIONS.md` |
| Tiled έναντι untiled | `experiments/untiled_comparison_20261118/RESULTS.md` |
| Νικητές forward και ερμηνεία | `results/pluto_unroll_flow/conv/fpga/results/{WINNER_INTERPRETATION,TOP5_AND_COMPARISONS}.md` |
| Μετρήσεις pluto_flow | `results/pluto_flow/<layer>/fpga_measurements.csv`, `README.md` |
| Όλες οι μετρήσεις μαζί, plots | `results/plots/layer_comparison/` (`tools/plots/collect_measurements.py` → `plot_layers.py`) |
| Πρωτόκολλο μετρήσεων FPGA | `docs/conv/FAIR_MEASUREMENTS.md`, `docs/FPGA_ON_CORONI.md` |
| Τι μένει | `todo/README.md` |
