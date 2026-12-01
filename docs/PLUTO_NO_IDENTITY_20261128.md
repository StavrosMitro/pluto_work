# Pluto χωρίς `--identity`: skew, band και `--determine-tile-size`

Γράφτηκε 2026-11-28. Stock Pluto `~/pluto`, `0.12.0-33-gdc46216`, χωρίς καμία αλλαγή. Όλα τα runs έγιναν τοπικά, ένα
κάθε φορά, με `ulimit -v 2097152` και χωρίς core dumps. **Δεν έγινε RVV, Spike ή board run.** Τίποτα εδώ δεν λέει
ότι κάποιο tiling είναι πιο γρήγορο.

Δεδομένα, scripts και όλα τα logs: [experiments/pluto_no_identity_20261128/](../experiments/pluto_no_identity_20261128/).
Οι πίνακες προκύπτουν από τα logs με το [summarize.py](../experiments/pluto_no_identity_20261128/scripts/summarize.py).

## Σύνοψη

- **Το skew το ελέγχει μόνο το `--identity`.** Σε 64 συνδυασμούς flags (conv1_1 fwd NCHW) και 576 runs (9 kernels του
  conv2_1), skew υπάρχει όταν λείπει το `--identity` και ποτέ όταν υπάρχει. Τα `--tile`/`--notile`, `--intratileopt`,
  `--prevector`, `--parallel` και `--diamond-tile` δεν αλλάζουν το schedule.
- **Χωρίς `--identity`, fwd/dInput NCHW και FLAT:** σε όλα τα layers (conv1_1, conv1_2, conv2_1, conv2_2) όλοι οι βρόχοι
  μπαίνουν σε μία band, με skew `2c+r, 6c+2r+s`. Το `--determine-tile-size` δεν κρασάρει σε κανέναν από 17 συνδυασμούς
  και δεν γράφει εκτός ορίων.
- **NHWC:** το αποτέλεσμα εξαρτάται από τη **σειρά της άθροισης στο source**. Με `r,s,c` (μορφή του probe του TileMind) το
  `c` μένει έξω από την band και το Pluto κρασάρει σε όλους τους συνδυασμούς. Εξαίρεση είναι το conv1_1, όπου C=3. Με
  `k,r,s` (μορφή των scalar του repo) η band πιάνει και τους 7 βρόχους και δεν κρασάρει ποτέ.
- **Με `--identity`** και `--determine-tile-size` κρασάρουν και τα 12 fwd/dInput kernels του conv1_1/conv2_1 (24/24).
- **dW:** κρασάρει και χωρίς `--identity`, γιατί τα `h,w` μένουν έξω από την band. Το `--coeff-bound` ≥ (W−1)·H το
  διορθώνει. Στο conv1_2 NCHW επιβεβαιώθηκε με 992.
- **Τα μεγέθη του μοντέλου**, όπου δεν κρασάρει, αγνοούν τα όρια των βρόχων: conv1_2 και conv2_2 παίρνουν τα ίδια tiles.
  Κόβουν τις skewed διαστάσεις της άθροισης με 32, άρα τα tiles είναι πλάγια. Ο vector άξονας παίρνει 512 μόνο με
  `--intratileopt`.
- **Skew μετά από το identity probe:** με `.precut` κρατιέται η σειρά του flow, μαζί με τον vector βρόχο στο τέλος, και
  η band πιάνει 7/7. Αν οι skewed διαστάσεις πάρουν μέγεθος ≥ του εύρους τους, τα tiles μένουν ορθογώνια.
- **Το skew δεν αλλάζει τη σειρά των αθροίσεων.** Τρεις skewed εκδοχές του conv2_1 fwd NCHW έδωσαν hash ίδιο με το scalar.
- **Το `--coeff-bound` λύνει όλα τα crashes χωρίς `--identity`** (§12): NHWC με 3·(C−1), dW με (W−1)·H, dW FLAT με T−1.
  Με μία μονάδα λιγότερη το Pluto κρασάρει ακόμα. Δεν αλλάζει τίποτα στα 19 kernels που ήδη δούλευαν: το `out.c` βγαίνει
  ίδιο byte προς byte. Με `--identity` δεν έχει κανένα αποτέλεσμα, και τα tiles που δίνει είναι πλάγια.

## 1. Ο κανόνας της band

Μια ομάδα διαδοχικών βρόχων, από τον πιο εξωτερικό, γίνεται tile μαζί μόνο αν κάθε εξάρτηση έχει απόσταση ≥ 0 σε κάθε
βρόχο της ομάδας. Οι εξαρτήσεις ενός conv είναι οι διαδοχικές ενημερώσεις του ίδιου στοιχείου εξόδου.

Παράδειγμα fwd NCHW, σειρά `n,k,h,w,c,r,s`, `O[n][k][h][w] += I[n][c][h+r][w+s] * W[k][c][r][s]`:

| Βρόχος | Απόσταση | Στην band |
|---|---|---|
| n, k, h, w | 0 | ναι |
| c | ≥ 0, πρώτος βρόχος της άθροισης | ναι |
| r | από `(c, r=2)` σε `(c+1, r=0)`: −2 | **όχι, η band σταματά** |
| s | από `(r, s=2)` σε `(r+1, s=0)`: −2 | όχι |

Χωρίς skew, η band είναι **οι parallel βρόχοι + ο πρώτος βρόχος της άθροισης**. Η band πρέπει να είναι συνεχόμενη. Ένας
βρόχος με απόσταση 0 που βρίσκεται μετά τον δεύτερο βρόχο της άθροισης μένει κι αυτός έξω. Αυτό συμβαίνει στον vector
βρόχο του flow, που μπαίνει στο τέλος.

Το skew `2c+r` αντισταθμίζει το −2: `2·(+1) + (−2) = 0`. Το ίδιο κάνει το `6c+2r+s` για το `s`. Τότε η band συνεχίζει
μέχρι κάτω.

## 2. Ποια flags βγάζουν skew

Βασικά flags: `--pet --nounrolljam`, και ένα από `--identity` / τίποτα, `--tile` / `--notile`, `--intratileopt` /
`--nointratileopt`, `--prevector` / `--noprevector`, `--noparallel` / `--parallel`, `--nodiamond-tile` /
`--diamond-tile`. Σύνολο 64 συνδυασμοί.

| Σύνολο | Runs | Με `--identity` | Χωρίς `--identity` |
|---|---|---|---|
| conv1_1 fwd NCHW | 64 | 32/32 χωρίς skew | 32/32 με skew `2c+r, 6c+2r+s` |
| conv2_1, 9 kernels (fwd/dInput/dW × 3 layouts) | 576 | 288/288 χωρίς skew | skew σε όλα, εκτός dW FLAT (§3) |

Κανένα από τα υπόλοιπα 5 flags δεν άλλαξε το schedule. Κάθε kernel έδωσε ακριβώς 2 schedules. Κανένα από τα 640 runs
δεν έκανε abort, αλλά κανένα δεν είχε `--determine-tile-size`.

Επιπλέον, χωρίς `--identity`, στο conv1_1 fwd NCHW με `--tile --intratileopt --prevector --noparallel --nodiamond-tile`:

| Επιπλέον flag | Schedule | Band |
|---|---|---|
| — | n,k,h,w,c,2c+r,6c+2r+s | 7 |
| `--coeff-bound=1` | n,k,h,w,c,r,s (χωρίς skew) | 5 |
| `--coeff-bound=2` | n,k,h,w,c,2c+r,s | 6 |
| `--maxfuse`, `--nofuse`, `--rar`, `--lastwriter`, `--nodepbound` | ίδιο με το πρώτο | 7 |

Το `--coeff-bound=1` είναι ο μόνος άλλος τρόπος να μη γίνει skew. Σε αντίθεση με το `--identity`, αφήνει το Pluto να
αλλάξει τη σειρά και να κάνει fusion.

## 3. Το όριο των συντελεστών

Το Pluto ψάχνει κάθε γραμμή του schedule ως γραμμικό συνδυασμό των βρόχων, με συντελεστές από 0 έως ένα άνω όριο.
Προεπιλογή: η μεγαλύτερη σταθερά στα όρια των βρόχων μείον 1, μόνο όταν βγαίνει ≥ 10
([lib/framework.cpp:973-989](../../pluto/lib/framework.cpp#L973), [lib/program.cpp:719](../../pluto/lib/program.cpp#L719)).
Για `k < 64` η σταθερά είναι 63 και το όριο 62. Το `--moredebug` το τυπώνει: `Adding upper bound 30 for transformation coefficients`
στο conv1_2 dW.

Τα schedules χωρίς `--identity` (conv2_1, από το sweep του §2):

| conv2_1 | Όριο | Schedule | Band | Τι μένει έξω, και γιατί |
|---|---|---|---|---|
| fwd/dInput NCHW | 62 | n,k,h,w,c,2c+r,6c+2r+s | 7/7 | — |
| fwd/dInput FLAT | 286 | n,k,t,c,2c+r,6c+2r+s | 6/6 | — |
| fwd/dInput NHWC | 62 | n,k,h,w,r,2r+s,c | 6/7 | `c` (fwd 32, dInput 64): θέλει C−1 στο `s` και ≥ 3(C−1) στο `r`, δηλαδή 31/93 ή 63/189 |
| dW NCHW/NHWC | 62 | k,…,n,15n+h,w | 6/7 | `w` (16): θέλει ≥ 15·16 = 240 στο `n` |
| dW FLAT | 286 | k,c,r,s,n,t | 5/6 | `t` (288): θέλει 287 |

Γενικά, για άθροιση με διαδοχικούς βρόχους, ο συντελεστής που χρειάζεται μεγαλώνει με το εύρος των **εσωτερικών** βρόχων
της άθροισης. Αν οι μεγάλοι βρόχοι είναι πρώτοι, π.χ. `c,r,s` με `r,s`=3, αρκούν οι συντελεστές 2 και 6. Αν είναι
τελευταίοι, π.χ. `r,s,c` ή `n,h,w`, χρειάζονται συντελεστές της τάξης του εύρους τους.

## 4. `--determine-tile-size` χωρίς `--identity`

Flags σε κάθε run:

```
--pet --tile --determine-tile-size --cache-size=2097152 --data-element-size=4 --nounrolljam --debug
```

και ένας από 16 συνδυασμούς: `--intratileopt`/`--nointratileopt`, `--prevector`/`--noprevector`,
`--noparallel`/`--parallel`, `--nodiamond-tile`/`--diamond-tile`. Σε κάθε kernel προστέθηκε και ένα 17ο run:
`--intratileopt --prevector --noparallel --nodiamond-tile --lastwriter`. Defaults που δεν δόθηκαν: `--ufactor=8` και το όριο
συντελεστών του §3.

Inputs:
- conv1_1/conv2_1: τα `probe/input.c` των TileMind flows του repo.
- conv1_2/conv2_2: παράγονται από το [gen_conv1_2_conv2_2.py](../experiments/pluto_no_identity_20261128/scripts/gen_conv1_2_conv2_2.py),
  στην ίδια μορφή. Η ίδια γεννήτρια, με τις διαστάσεις του conv1_1/conv2_1, αναπαράγει τα 12 υπάρχοντα inputs ακριβώς.
  Διαστάσεις από το `~/vggnet/kernel/alexnet.h:119-121`: conv1_2 32→32, 32×32 και conv2_2 64→64, 16×16. Επειδή C=K, οι
  φωλιές του fwd και του dInput είναι ίδιες.
- NHWC του repo: `conv/minivggnet/{conv1_2,conv2_2}/dInput/NHWC/implementations/scalar/n32_fp32/input.c`.

| Kernel | conv1_1 | conv2_1 | conv1_2 | conv2_2 |
|---|---|---|---|---|
| fwd/dInput NCHW | ✓ 17/17, band 7/7 | ✓ | ✓ | ✓ |
| fwd/dInput FLAT | ✓ 17/17, band 6/6 | ✓ | ✓ | ✓ |
| fwd NHWC, άθροιση `r,s,c` | ✓ (C=3), band 7/7 | **✗ 17/17** | **✗ 17/17** | **✗ 17/17** |
| dInput NHWC, άθροιση `r,s,c` | **✗ 17/17** | **✗ 17/17** | **✗ 17/17** | **✗ 17/17** |
| dInput NHWC του repo, άθροιση `k,r,s` | — | — | ✓ 17/17, band 7/7 | ✓ 17/17, band 7/7 |

✓ = κανένα abort και καμία εγγραφή εκτός ορίων. Για την εγγραφή εκτός ορίων ελέγχθηκε ότι η μεγαλύτερη θέση στο
`Dimensional reuse of dimension d` του `--debug` είναι μικρότερη από τις διαστάσεις της band. ✗ = abort σε όλα τα runs με
`free(): invalid next size (fast)`, `double free or corruption (out)` ή `corrupted size vs. prev_size`. Σε όσα logs
πρόλαβαν να γραφτούν, φαίνεται εγγραφή στη θέση 6 με band 6.

Schedule του NHWC του repo: `(n, h, w, c, k, 2k+r, 6k+2r+s)`. Εδώ το `k` είναι το κανάλι της άθροισης. Οι δύο σειρές NHWC
δεν δίνουν bit-identical αποτέλεσμα **μεταξύ τους**, γιατί αθροίζουν με άλλη σειρά.

**Με `--identity`**, τα 12 fwd/dInput kernels του conv1_1/conv2_1, με `--intratileopt` ή `--nointratileopt`, κάνουν abort
24/24. Η band της fwd NCHW έχει 9 διαστάσεις (5 βρόχοι, 4 scalar), και το μοντέλο γράφει μέχρι τη θέση 12.

**Ο μηχανισμός:** το `get_dimensional_reuse` δεσμεύει `std::vector<float>` με μήκος το πλάτος της band, αλλά γράφει για
κάθε βρόχο κάτω από την αρχή της
([lib/tile_size_selection_model.cpp:487](../../pluto/lib/tile_size_selection_model.cpp#L487)). Η αναλυτική απόδειξη, με gdb,
είναι στο [tools/pluto_tss/README.md §2](../tools/pluto_tss/README.md#2-πρόβλημα-1-το-crash). Γιατί ένας βρόχος έξω κρασάρει
με band 6, ενώ στο dW Flat με band 5 περνά: πιθανότατα λόγω του χώρου που δίνει επιπλέον η glibc. 20 B γίνονται 24 B
χρήσιμα, οπότε η θέση 5 χωράει. Με band 6 (24 B), η θέση 6 πέφτει στον header της επόμενης δέσμευσης. Αυτό είναι συμπέρασμα,
όχι μέτρηση.

## 5. Τα μεγέθη που διαλέγει, όπου δεν κρασάρει

| | `--intratileopt` | `--nointratileopt` |
|---|---|---|
| conv1_2 και conv2_2, fwd/dInput NCHW | n/32, k/16, h/16, **w/512**, c/32, (2c+r)/32, (6c+2r+s)/32 | ίδιο, με **w/16** |
| conv1_2 και conv2_2, fwd/dInput FLAT | n/32, k/16, **t/512**, c/32, (2c+r)/32, (6c+2r+s)/32 | ίδιο, με **t/16** |
| conv1_2 και conv2_2, NHWC του repo | n/32, h/8, w/8, **c/512**, k/8, 8, 8 | n/32, h/16, w/16, c/16, k/32, 32, 32 |

- **Ίδια μεγέθη σε conv1_2 (32×32) και conv2_2 (16×16).** Το μοντέλο δεν λαμβάνει υπόψη τα όρια των βρόχων. Είναι το bug
  που καταγράφει το [tools/pluto_tss/README.md](../tools/pluto_tss/README.md) («κανένα όριο loop»).
- Το 512 στον vector άξονα το δίνει το μοντέλο, σε όποια διάσταση σημειώσει το intratileopt. Χωρίς intratileopt δεν
  σημειώνεται καμία.
- Οι skewed διαστάσεις κόβονται με 32. Το `2c+r` φτάνει μέχρι το 64, άρα τα tiles στον χώρο `c,r,s` είναι πλάγια.
- Όλα τα μεγέθη είναι πολλαπλάσια του 8, λόγω του default `--ufactor=8`. Αυτό γίνεται στο
  [lib/tile_size_selection_model.cpp:134-139](../../pluto/lib/tile_size_selection_model.cpp#L134). Στο conv1_2 dW, με
  `--coeff-bound=992`, το `--ufactor=1` έδωσε `c3,r3,n6` αντί για `c8,r8,n8`.
- Δεν ελέγχθηκαν ανά set/way.

## 6. dW

Αρχείο `pluto_conv_test/conv1_2_nchw_dweights.c` (N=C=K=32, H=W=32). Τα flags είναι του §4, χωρίς `--identity`.

| `--coeff-bound` | Schedule | Αποτέλεσμα |
|---|---|---|
| 30 (default) | k,c,r,s,n,h,w | abort |
| 31–512 | k,c,r,s,n,31n+h,w | abort |
| 992, 1024, 2048 | k,c,r,s,n,31n+h,992n+31h+w | OK, band 7/7 |

- Ο συντελεστής που χρειάζεται είναι (W−1)·H = 31·32 = 992. Για 16×16 ο τύπος δίνει 15·16 = 240. Αυτό επιβεβαιώθηκε στο
  conv2_1 dW (§12), όχι στο conv2_2.
- Το ίδιο αποτέλεσμα, χωρίς flag: ένας βοηθητικός βρόχος μέσα στο SCoP, `for(n=0;n<994;n++) Dm[n]=0.0f;`, ανεβάζει το
  default όριο στο 992. Με `n<993` κρασάρει.
- Με `--identity`, το `--coeff-bound` δεν έχει κανένα αποτέλεσμα. Το Pluto κρασάρει πάντα.
- Τα tiles είναι πλάγια, και το intratileopt βάζει στο εσωτερικό το `s` (3 επαναλήψεις), όχι το `w`.
- Με σκέτο `--tile`, χωρίς `--determine-tile-size`, δεν υπάρχει crash. Η band είναι `k,c,r,s,n` και τα tiles ορθογώνια.

## 7. Skew μετά το identity probe

Input: ο retained κώδικας του flow για το conv2_1 fwd NCHW (`probe/normalized_input.c`), σειρά `n,k,h,c,r,s,w`. Τα flags
είναι `--pet --noparallel --tile --prevector --nodiamond-tile --nounrolljam --debug`, με `tile.sizes`, χωρίς `--identity`
και χωρίς `--determine-tile-size`.

| | Επιπλέον | Schedule | Band | Πιο εσωτερικός | Hash του `O` |
|---|---|---|---|---|---|
| scalar | — | — | — | — | `8cecd0718f6d8c0d` |
| A1 | `--nointratileopt` | n,k,h,**w**,c,2c+r,6c+2r+s | 7/7 | 6c+2r+s (το `s`) | ίδιο |
| A2 | `--intratileopt` | n,k,h,w,c,2c+r,6c+2r+s | 7/7 | w, μέσα στο tile | ίδιο |
| B | `--nointratileopt` + `.precut` | n,k,h,c,2c+r,6c+2r+s,**w** | 7/7 | w | ίδιο |

- Χωρίς `--identity`, το Pluto αγνοεί τη σειρά του input (A1) και γυρίζει το `w` πριν από την άθροιση.
- Το B ορίζει το schedule με [.precut](../experiments/pluto_no_identity_20261128/scripts/precut_conv2_1_fwd_nchw_B) και
  `tile.sizes` = `8 16 8 16 1024 1024 8`. Οι skewed διαστάσεις δεν κόβονται. Ο κώδικας έχει tiles στα n, k, h, c και w,
  τα `r,s` ολόκληρα, το `w` στο εσωτερικό με `#pragma ivdep`. Τα tiles είναι ορθογώνια στις αρχικές συντεταγμένες, και το
  skew εμφανίζεται μόνο στους δείκτες.
- Έλεγχος: [harness](../experiments/pluto_no_identity_20261128/scripts/harness_conv2_1_fwd_nchw.c), ένα dataset, host
  `gcc -O2 -fno-fast-math -ffp-contract=off`.
- Στο dW ο vector βρόχος `w` είναι βρόχος της άθροισης και θα κοβόταν σε skewed συντεταγμένη. Με τους συντελεστές του Pluto
  (`992n+31h+w`) ένα tile 8 στο `w` γίνεται πλάγιο. Με `32n+h, 1024n+32h+w` τα όρια στο `w` θα έμεναν ευθείες. Αυτό το
  τελευταίο **δεν δοκιμάστηκε**.

## 8. Ο vector άξονας με `--identity`

Το `--identity` ορίζει μόνο το αρχικό schedule. Μετά το tiling, το `--intratileopt` (ενεργό από προεπιλογή,
[lib/program.cpp:842](../../pluto/lib/program.cpp#L842)) μετακινεί έναν βρόχο της band στο εσωτερικό του tile. Όταν
μένουν βρόχοι κάτω από την band, οι υποψήφιοι είναι μόνο οι parallel βρόχοι της band
([lib/post_transform.c:406](../../pluto/lib/post_transform.c#L406)). Το σκορ είναι
`2·s + 4·t + 8·v − 16·(χωρίς reuse)` ([lib/post_transform.c:251](../../pluto/lib/post_transform.c#L251)).

| Probe (conv1_1) | Υποψήφιοι | Σκορ | Επιλογή |
|---|---|---|---|
| fwd NCHW | n, k, h, w | −44, −44, −44, 18 | w |
| fwd NHWC | n, k, h, w | −44, 18, −44, −44 | k |
| dW NCHW | k, c, r, s | −44, −44, −44, 18 | s, γι' αυτό το flow δίνει ρητά `--reduction-axis w` |

Η band υπολογίζεται **πριν** από αυτή τη μετακίνηση. Στο probe ο vector βρόχος είναι λοιπόν μέσα στην band και πηγαίνει
στο εσωτερικό του tile. Στο δεύτερο pass, πάνω στον retained κώδικα, είναι ήδη τελευταίος και μένει έξω. Δοκιμή: conv1_1 fwd
NHWC, αρχική σειρά, `--identity --tile --intratileopt`, `tile.sizes` = `4 16 8 2 3`. Αποτέλεσμα: band `n,k,h,w,r`, το `k`
κόβεται σε δύο tiles των 16 και είναι ο πιο εσωτερικός βρόχος.

## 9. Σχέση με τα crashes που καταγράφουν τα docs

| Πού | Kernel | Schedule | Εξήγηση |
|---|---|---|---|
| `tools/pluto_tss/README.md:422-429` | dW NCHW conv1_2 | ελεύθερο και `--identity` | `h,w` έξω (§6) |
| ίδιο | dW NCHW conv2_2 | ελεύθερο | `w` έξω |
| ίδιο | dInput Flat, dInput NCHW, nhwc_s2 RSCK | `--identity` | ίδιος μηχανισμός με το §4 (με `--identity` πάντα μένουν βρόχοι κάτω από την band) |
| `conv/minivggnet/_shared/dweights/NHWC_PLUTO.md:45-50` | dW NHWC conv1_2/conv2_2, N16/32/64 | ελεύθερο | `h,w` έξω |
| `docs/conv/NEXT_STEPS_PROMPT.md:850-853` | dInput conv1_2 N16 NCHW/NHWC | `--identity` | §4 |
| `todo/tilemind.md:92` | layer4.0.conv1, dInput FLAT | δεν καταγράφεται | dInput FLAT: ταιριάζει με το `--identity`. layer4: NHWC με C=256 |

Όλα εξηγούνται από τον ίδιο μηχανισμό. Άσχετα με αυτόν είναι το assertion των βρόχων μίας επανάληψης
([docs/conv/PLUTO_COMMANDS.md](conv/PLUTO_COMMANDS.md), C7/C8), το DFP assertion
([FUSION_HANDOFF_20261116.md](FUSION_HANDOFF_20261116.md)) και τα όρια του PET στο softmax.

Η σειρά των αποφάσεων, από τα `docs/conv/NEXT_STEPS_PROMPT.md:848-855`,
`conv/minivggnet/_shared/dinput/notes/METHODOLOGY_AND_CORRECTNESS.md:115-117` και `todo/tilemind.md`:

1. Το dInput με ελεύθερο scheduling (skewed) και `--determine-tile-size` δούλεψε: 12 PASS.
2. Το skew αμφισβητήθηκε λόγω της δυσκολίας στο unroll. Με `--identity` το Pluto κρασάρει.
3. Φτιάχτηκε ιδιωτικό patched build, που αργότερα έγινε το v3.1 στο `tools/pluto_tss`.
4. Απόφαση: κανένα patch. Τα μεγέθη τα δίνει ο TileMind, μέσω adapter που υποστηρίζει μόνο ορθογώνια tiles χωρίς skew
   ([tools/tilemind/REPORT.md:340](../tools/tilemind/REPORT.md)).

Ο φάκελος `dinput/diagnostics/no_skew/` που αναφέρει το `NEXT_STEPS_PROMPT.md:853` δεν υπάρχει πια στο repo.

## 10. Τι δεν ελέγχθηκε

- Καμία εκτέλεση RVV, Spike ή board.
- Αριθμητικός έλεγχος μόνο στο conv2_1 fwd NCHW (A1, A2, B), με ένα dataset στον host. Τα υπόλοιπα runs ελέγχθηκαν μόνο ως
  προς abort, schedule και band.
- Τα tile sizes του μοντέλου δεν ελέγχθηκαν ανά set/way.
- Το dW των conv1_2/conv2_2 δεν μπήκε στα sweeps. Το `--coeff-bound=240` επιβεβαιώθηκε στο conv2_1 dW (16×16), όχι στο
  conv2_2. Η §12 έτρεξε με έναν μόνο συνδυασμό flags.
- Τα flags του abort στο layer4.0.conv1 δεν βρέθηκαν.
- Στο πρώτο sweep του §4 (conv1_1/conv2_1) δεν υπήρχε `stdbuf`. Σε 32 από τα 51 aborts το log κόπηκε πριν από τη band. Το
  exit code καταγράφηκε σε όλα.
- Η εξήγηση με τον επιπλέον χώρο της glibc (§4) είναι συμπέρασμα.

## 11. Αναπαραγωγή

```bash
cd /home/stavros/pluto_work/experiments/pluto_no_identity_20261128
mkdir -p /tmp/nid && tar -xJf runs.tar.xz -C /tmp/nid          # όλα τα runs: input.c, log, out.c, rc
python3 scripts/summarize.py /tmp/nid results_check             # ξαναβγάζει τα results/*.tsv από τα logs

# νέο sweep: το script διαβάζει τα inputs από <dir>/src και γράφει στο <dir>/runs
mkdir -p /tmp/nid_new/src && cp inputs/conv1_2_conv2_2/*.c /tmp/nid_new/src/
scripts/sweep_determine_free.sh /tmp/nid_new
```

| Αρχείο | Περιεχόμενο |
|---|---|
| `results/skewflags.tsv` | §2, conv1_1 fwd NCHW (64 + 8 runs) |
| `results/skewflags_c21.tsv` | §2–3, conv2_1 (576 + 63 runs) |
| `results/determine_free.tsv` | §4, conv1_1/conv2_1 (204 runs) |
| `results/determine_free_12_22.tsv` | §4–5, conv1_2/conv2_2 (204 runs) |
| `results/determine_free_repo_nhwc.tsv` | §4–5, NHWC του repo (34 runs) |
| `results/determine_identity.tsv` | §4, με `--identity` (24 runs) |
| `runs.tar.xz` | όλα τα runs, μαζί με §6–8 (`cb`, `dummy`, `skew_after`, `idtile`, `idscore`, `free`) |
| `results/coeff_fix.tsv`, `runs_coeff_fix.tar.xz` | §12 (71 runs). Αποσυμπιέζεται στον ίδιο φάκελο με το `runs.tar.xz` |

## 12. Το `--coeff-bound` στα kernels που κρασάρουν

Flags: αυτά του §4 με `--intratileopt --prevector --noparallel --nodiamond-tile`, και `--coeff-bound` = default, απαιτούμενο−1,
απαιτούμενο ή 2048. Script: [run_coeff_fix.sh](../experiments/pluto_no_identity_20261128/scripts/run_coeff_fix.sh).

| Kernels | Απαιτούμενο | default | −1 | απαιτούμενο | 2048 | Τελευταία γραμμή του schedule |
|---|---|---|---|---|---|---|
| NHWC, άθροιση `r,s,c` με c=32: conv1_1 dInput, conv2_1 fwd, conv1_2 fwd/dInput | 3·31 = 93 | ✗ | ✗ | ✓ | ✓ | `93r+31s+c` |
| NHWC, c=64: conv2_1 dInput, conv2_2 fwd/dInput | 3·63 = 189 | ✗ | ✗ | ✓ | ✓ | `189r+63s+c` |
| dW NCHW/NHWC conv1_1 (32×32) | 31·32 = 992 | ✗ | ✗ | ✓ | ✓ | `31n+h, 992n+31h+w` |
| dW NCHW/NHWC conv2_1 (16×16) | 15·16 = 240 | ✗ | ✗ | ✓ | ✓ | `15n+h, 240n+15h+w` |
| dW FLAT conv1_1 / conv2_1 | T−1 = 1087 / 287 | ✓ με εγγραφή εκτός ορίων | ίδιο | ✓ χωρίς | ✓ | `1087n+t` / `287n+t` |

✗ = abort. Στο dW FLAT το default δεν κρασάρει, αλλά γράφει στη θέση 5 με band 5. Είναι η περίπτωση UB του
`tools/pluto_tss/README.md:128`.

**Τι είναι ο μεγάλος συντελεστής:** η τελευταία γραμμή είναι οι βρόχοι της άθροισης «ισιωμένοι» σε έναν μετρητή. Π.χ.
`93r+31s+c` είναι η θέση του `(r,s,c)` στη σειρά της άθροισης. Αυξάνει πάντα κατά μήκος της άθροισης, οπότε μπορεί να
μπει στην band.

**Τα kernels που ήδη δούλευαν:** 19 kernels (fwd/dInput NCHW και FLAT των 4 layers, conv1_1 fwd NHWC, τα 2 NHWC του repo)
με `--coeff-bound=2048` βγάζουν `out.c` ίδιο byte προς byte. Το όριο αλλάζει κάτι μόνο εκεί όπου έμενε βρόχος έξω από την
band. Το `conv_nhwc_s2.c` του `pluto_conv_test` (C=256) άλλαξε με 992, ακριβώς επειδή εκεί το `c` ήταν έξω.

Τα μεγέθη με 2048:

| Kernel | Tiles |
|---|---|
| NHWC fwd/dInput | n/32, **k/512**, h/8, w/8, r/8, (2r+s)/8, (93r+31s+c)/8 |
| dW NCHW | k/32, c/8, r/8, **s/512**, n/8, (31n+h)/8, (992n+31h+w)/8 |
| dW NHWC | k/32, r/16, s/16, c/16, n/24, (31n+h)/24, (992n+31h+w)/24 |
| dW FLAT | k/32, c/8, r/8, **s/512**, n/8, (1087n+t)/8 |

Η «ισιωμένη» συντεταγμένη κόβεται με 8 ή 24. Οι συντελεστές 31, 93 και 15 δεν είναι πολλαπλάσια του 8, οπότε τα όρια των
tiles στο `c` (NHWC) ή στο `w` (dW) μετατοπίζονται ανάλογα με τα `r,s` ή το `h`. Τα tiles είναι πλάγια. Στο dW ο πιο
εσωτερικός βρόχος είναι το `s`, όχι το `w`.

**Σε τι βοηθά:**
- Χωρίς patch, το `--determine-tile-size` σταματά να κρασάρει σε όλα τα kernels χωρίς `--identity`, και το dW FLAT
  σταματά να γράφει εκτός ορίων. Μία τιμή, π.χ. 2048, καλύπτει όλα τα MiniVGG kernels.
- Ο vector άξονας του NHWC (`k`) μπαίνει στην band. Αν οι skewed διαστάσεις πάρουν μέγεθος ≥ του εύρους τους, όπως στη
  δοκιμή B του §7, τα tiles γίνονται ορθογώνια. Αυτό για το NHWC **δεν δοκιμάστηκε**.

**Πολύ μεγάλο όριο:** με `--coeff-bound=1000000` τα dW NCHW conv1_1, fwd NHWC conv2_2 και fwd NCHW conv2_2 βγάζουν
`out.c` ίδιο με το 2048, στον ίδιο χρόνο (1–3 s). Το ILP ελαχιστοποιεί τους συντελεστές, οπότε ένα όριο που περισσεύει δεν
χρησιμοποιείται.

**Γιατί υπάρχει όριο:** οι μεγάλοι συντελεστές υπάρχουν μόνο επειδή τα μεγέθη είναι αριθμοί. Στο conv1_1 dW NCHW με
συμβολικά `h < PH`, `w < PW` ([param_dw/](../experiments/pluto_no_identity_20261128/param_dw/), 2 παράμετροι), το
schedule μένει `(k,c,r,s,n,h,w)` με band 5, **ακόμα και με `--coeff-bound=1000000`**. Ο συντελεστής που χρειάζεται,
(PW−1)·PH, δεν είναι σταθερά. Το προεπιλεγμένο όριο (μεγαλύτερη σταθερά βρόχου μείον 1) αποκλείει ακριβώς συντελεστές
μεγέθους ίσου με το εύρος ενός βρόχου. Δηλαδή κάνει ένα πρόγραμμα με αριθμούς να συμπεριφέρεται όπως το αντίστοιχο με
σύμβολα, που είναι αυτό που περιγράφει το σχόλιο του Pluto για «shifts proportional to loop bounds»
([lib/framework.cpp:976-981](../../pluto/lib/framework.cpp#L976)). Το όριο είναι ένα για όλο το πρόγραμμα, οπότε επιτρέπει
το «ίσιωμα» μικρών βρόχων (`2c+r`, για `r` με εύρος 3) αλλά όχι μεγάλων. Το να μένουν βρόχοι κάτω από την band είναι
λοιπόν επιλογή του scheduler. Το bug είναι ότι το μοντέλο των tile sizes υποθέτει πως δεν μένει κανένας
([tools/pluto_tss/README.md §1](../tools/pluto_tss/README.md#1-τι-ήθελε-να-κάνει-το-μοντέλο)).

**Σε τι δεν βοηθά:**
- Με `--identity`, δηλαδή στο flow, δεν έχει κανένα αποτέλεσμα.
- Τα μεγέθη βγαίνουν ακόμα από το μοντέλο με τα γνωστά bugs (§5).
- Τα tiles είναι πλάγια, κάτι που ο adapter και τα RVV scripts δεν υποστηρίζουν.
- Στο dW ο vector βρόχος μένει το `s`.
