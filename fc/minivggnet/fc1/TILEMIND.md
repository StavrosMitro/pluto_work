# FC1 MiniVGGNet: Pluto → TileMind → Pluto → RVV unrolls

**Νεότερη κατάσταση:** [ολοκληρώθηκε το build των τελικών FPGA measurement binaries και ο worker](../fpga_single_sweep/READINESS.md). Η παρακάτω αναφορά καταγράφει το προγενέστερο στάδιο παραγωγής kernels/offline checks. Η σάρωση στο FPGA δεν έχει ξεκινήσει.

2026-11-14. Forward και dWeights, batch32, input4096, output512, FP32.

> Μεταγενέστερη κοινή επέκταση για [FC2](../fc2/TILEMIND.md): υποστηρίζονται πλέον element tails και `--layer fc2`, με παραμετρικό validation driver. Επαληθεύτηκε ότι όλα τα προηγούμενα FC1 RVV/host C και τα native reference byte streams παραμένουν ίδια.

**Έτοιμα:** πραγματικά stock-Pluto tilings και 110 διαφορετικά RVV sources, με 132 αντιστοιχίσεις στα τέσσερα bitstreams. Όλες οι 132 αντιστοιχίσεις πέρασαν host και Spike, με δύο datasets και έλεγχο όλων των outputs. Όλα τα sources μεταγλωττίστηκαν και με το FPGA ABI. **Δεν έγινε FPGA run ή μέτρηση χρόνων. Δεν κατασκευάστηκαν νέα FPGA measurement executables.**

## 1. Αρχεία για άμεσο έλεγχο

| Pass | Retained Pluto C πριν από cache tiling | Τελικό tiled C | Όλα τα RVV unrolls |
|---|---|---|---|
| Forward | [scheduled.c](fwd/flow/probe/scheduled.c) | [out.c](fwd/flow/scalar/tiles_32_512_512/out.c) | [55 kernels](fwd/unrolls/INDEX.md) |
| dWeights | [scheduled.c](dweights/flow/probe/scheduled.c) | [out.c](dweights/flow/scalar/tiles_512_32_512/out.c) | [55 kernels](dweights/unrolls/INDEX.md) |

Παραδείγματα με row blocking×4, SIMD-strip unroll×7, LMUL1, VLEN2048:

- [Forward: `v2048_m1_ui4_uvp7_uj2_db/rvv.c`](fwd/unrolls/v2048_m1_ui4_uvp7_uj2_db/rvv.c)
- [dWeights: `v2048_m1_uk4_uvi7_up2_db/rvv.c`](dweights/unrolls/v2048_m1_uk4_uvi7_up2_db/rvv.c)
- [Agnostic forward, row×30, ένα strip](fwd/unrolls/m1_ui30_uvp1_uj2_db/rvv.c)

Το τροποποιημένο υπάρχον script είναι το [unroll.py](../_shared/unroll.py). Η [πλήρης λίστα 132 αντιστοιχίσεων](run_plan.csv) δείχνει ποιο source αντιστοιχεί σε κάθε bitstream. Το [run_plan.json](run_plan.json) περιλαμβάνει και hashes, factors και validation status. Η λίστα περιγράφει συμβατούς υποψηφίους, όχι ήδη ολοκληρωμένες FPGA μετρήσεις.

## 2. Τι υπολογίζεται

Χρησιμοποιήθηκαν τα υπάρχοντα inputs, χωρίς αλλαγή του μαθηματικού kernel:

- [Forward reference](fwd/reference/pluto_fc_forward_input.c): `c[n][p] = bias[p] + Σj a[n][j]*b[j][p]`.
- [dWeights reference](dweights/reference/pluto_fc_dweights_input.c): `d_weights[k][p] = Σn input[n][k]*d_output[n][p]`.

Τα forward weights και το dW έχουν layout `[in][out] = [4096][512]`: **8.388.608 bytes =8MiB**. Ο contiguous vector άξονας είναι ο output-channel άξονας 512 στοιχείων. Το dWeights διαβάζει το input ως `input[n][k]`, χωρίς να κατασκευάζει transpose buffer.

Το forward ξεκινά από το bias, σύμφωνα με την υπάρχουσα FC απόφαση. Αυτό έχει διαφορετική σειρά στρογγυλοποίησης από zero-GEMM και bias-add στο τέλος για γενικά πραγματικά δεδομένα. Το dWeights είναι η plain dense gradient, χωρίς το threshold του αρχικού vggnet, χωρίς dBias, momentum/SGD update ή clipping. Δεν ενώθηκαν forward και dWeights σε ένα SCoP.

Τα δύο inputs έχουν από ένα MAC statement. Δεν υπάρχει εδώ πρόσθετο fusion διαφορετικών statements. Χρησιμοποιήθηκε η υπάρχουσα permutation/vector-probe διαδικασία· δεν προστέθηκε skewing ή δεύτερο επίπεδο cache tiling.

## 3. Η πραγματική ροή και ποιος κάνει τι

1. `gcc -E -P` στα υπάρχοντα reference inputs.
2. Το stock Pluto κάνει discovery και full-extent probe με `--tile --identity --intratileopt --prevector --nounrolljam`. Τα full-extent sizes κρατούν effectively untiled C και το vector pragma.
3. Ο parser διαβάζει αυτό το retained C. Η cache-tiling band ξαναβρίσκεται στη retained σειρά από νέο Pluto log, με `--nointratileopt` ώστε να διατηρηθεί το point-loop/vector order.
4. Ο δικός μας frontend παράγει `model.json` και `ilp_params.py` για LLC **2.097.152 bytes**, reserve fraction0. Χρησιμοποιείται το υφιστάμενο συντηρητικό byte-footprint μοντέλο, με όλα τα arrays στον κοινό budget constraint.
5. Ο αμετάβλητος TileMind λύνει το πρόβλημα και εκθέτει τα divisor domains. Ο δικός μας adapter απαριθμεί/φιλτράρει τους εφικτούς συνδυασμούς από αυτά τα domains για την επιλογή ανά VLEN/LMUL.
6. Το stock Pluto εφαρμόζει τα τελικά `tile.sizes` στην ίδια retained είσοδο. Ελέγχονται η band, οι εφαρμοσμένες tile coordinates και ο vector άξονας.
7. Το υπάρχον FC `unroll.py`, σε νέο `--flow` mode, διαβάζει **τα πραγματικά loops/bounds/statement του τελικού tiled C** και εφαρμόζει register blocking. Τα cache-tile loops και μεγέθη διατηρούνται.

Τα intermediate αρχεία, οι εντολές, τα logs και τα checksums παραμένουν στα δύο [flow directories](README.md). Τα τελικά tiling flags καταγράφονται στα αντίστοιχα `flow/scalar/.../result.json` και `command.json`.

### Upstream και δικός μας κώδικας

- TileMind: `~/TileMind`, commit `29eccd85ad47751124593f07d158099d15c035a4`. Επαληθεύτηκαν οι pinned SHA256 των frontend/solver scripts. Κανένα upstream patch.
- Pluto: `~/pluto`, commit `dc462163c8b4fc97d378a4d245d1a64741cb4111`. Δεν βρέθηκαν tracked αλλαγές στα `lib`, `src`, `polycc` στον έλεγχο της παρούσας εργασίας. Κανένα patch στην πολιτική tiling.
- Δικά μας: [frontend/flow](../../../tools/tilemind/README.md), footprint/objective/configuration και η επιλογή VLEN/LMUL· [FC unroll.py](../_shared/unroll.py), [offline checker](../_shared/check_tilemind.py), [full-output driver](../_shared/check_driver.c).
- Generated: `input.c`, Pluto C/logs, `ilp_params.py`, `tile.sizes`, RVV/host C, manifests και reports. Δεν είναι upstream αρχεία.

Η μόνη επέκταση του κοινού flow ήταν προαιρετικό `--vlens` για matrix subset. Χρησιμοποιήθηκε `--matrix --vlens 512 1024 2048 4096`. Το προϋπάρχον default των έξι VLENs διατηρήθηκε για παλιές εντολές, αλλά η νέα FC1 συλλογή δεν παράγει V256/V8192.

## 4. Επιλεγμένα cache tiles

| Pass | Original band axes | Sizes στην ίδια σειρά | Vector tile | Footprint | Cache tiles |
|---|---|---|---:|---:|---:|
| Forward | `(i,j,p)` | `(32,512,512)` | 512 | 1.179.648 bytes | 8 |
| dWeights | `(k,p,i)` | `(512,32,512)` | 512 | 1.179.648 bytes | 8 |

Προσοχή στα ονόματα: στο dWeights reference το `p` είναι batch/reduction32, ενώ το `i` είναι ο contiguous output-channel vector άξονας 512. Το matrix model χρησιμοποιεί και generated names, π.χ. `t7,t9,t11`, τα οποία αντιστοιχίζονται στα original axes στο `probe.json`.

Και τα δύο προβλήματα είχαν **744 εφικτούς συνδυασμούς** από τους upstream divisor domains. Το solver αποτέλεσμα ήταν Optimal και συμφώνησε με την ανεξάρτητη απαρίθμηση του adapter για το ελάχιστο πλήθος cache tiles.

Στο forward υπάρχει πραγματικό reduction tiling:

```c
for (t2=0; t2<=7; t2++)
  for (t4=0; t4<=31; t4++)
    for (t5=512*t2; t5<=512*t2+511; t5++)
      for (t6=0; t6<=511; t6++)
        c[t4][t6] += b[t5][t6] * a[t4][t5];
```

Στο dWeights κόβονται οι 4096 rows της dW σε οκτώ blocks:

```c
for (t1=0; t1<=7; t1++)
  for (t4=512*t1; t4<=512*t1+511; t4++)
    for (t5=0; t5<=31; t5++)
      for (t6=0; t6<=511; t6++)
        d_weights[t4][t6] += d_output[t5][t6] * input[t5][t4];
```

Τα snippets αποτυπώνουν τη δομή· τα πλήρη Pluto αρχεία με pragma/bounds βρίσκονται στους συνδέσμους της πρώτης ενότητας. Ο vector tile άξονας ανήκει στην band, αλλά επιλέχθηκε ολόκληρος 512, οπότε το αντίστοιχο εξωτερικό tile loop μίας επανάληψης αφαιρείται από τον generated κώδικα.

### Γιατί το footprint είναι 1,125MiB αντί για 2MiB

Forward:

```text
a tile = 32×512×4  =    65.536 bytes
b tile = 512×512×4 = 1.048.576 bytes
c tile = 32×512×4  =    65.536 bytes
σύνολο              1.179.648 bytes =1,125MiB
```

Στο dWeights έχουμε ισοδύναμα dW tile1MiB και δύο input tiles των 64KiB. Αυτά είναι τα footprints του byte μοντέλου, όχι μέτρηση πραγματικών LLC misses ή DRAM traffic. Η κύρια affine πράξη δεν περιλαμβάνει το βοηθητικό bias array στο footprint· παραμένει διαφορά μοντέλου από το πλήρες runtime working set.

Με vector tile512, το επόμενο επιτρεπτό μεγαλύτερο reduction/row tile1024 θα έδινε **2.293.760 bytes =2,1875MiB**, πάνω από το budget. Η οικογένεια υποψηφίων παραμένει διαιρέτες. Το μοντέλο/selection δεν βελτιστοποιεί το ποσοστό πληρότητας της cache και δεν ισχυριζόμαστε τέλεια performance-optimal tiles.

## 5. Η σημείωση για vector length που ενσωματώθηκε

Το ιστορικό forward αποτέλεσμα `(32,2048,128)` περιόριζε το vector tile σε 128 στοιχεία. Στο VLEN1024/m8 το VLMAX είναι 256, άρα δεν μπορούσε να αξιοποιηθεί ολόκληρο το group. Δεν αντιγράφουμε αυτό το ένα scalar tiling σε όλες τις αρχιτεκτονικές και μετά περιορίζουμε εκ των υστέρων το RVV.

Χρησιμοποιείται η υπάρχουσα `matrix.py` επιλογή από όλο το εφικτό candidate pool, ανά VLEN/LMUL. Η σειρά προτίμησης είναι:

1. Μέγιστο μέσο ενεργό vector μήκος `T / ceil(T/VLMAX)`.
2. Ελάχιστο πλήθος cache tiles.
3. Μεγαλύτερο vector tile και deterministic tie-breaking στα υπόλοιπα sizes.

Αυτό είναι δική μας πολιτική επιλογής πάνω στους upstream domains, όχι νέα objective του stock TileMind. Εδώ επέλεξε vector tile512 σε όλα τα profiles. Δεν επιβλήθηκε χειροκίνητο `Tp=512` ως νέο cache-tile patch.

| Bitstream | m1 VLMAX | m2 VLMAX | m4 VLMAX | m8 VLMAX / κατάσταση |
|---|---:|---:|---:|---|
| L4_V512 | 16 | 32 | 64 | 128, επιλέξιμο |
| L2_V1024 | 32 | 64 | 128 | 256, επιλέξιμο |
| L4_V2048 | 64 | 128 | 256 | 512, επιλέξιμο |
| L2_V4096 | 128 | 256 | 512 | 1024, παραλείπεται: m4 καλύπτει ήδη 512 |

Έτσι έχουμε 15 selected profiles ανά pass και ένα skip. Σε κάθε επιλεγμένο profile η 512-στοιχείων vector tile αποτελείται από ακέραιο αριθμό full SIMD strips. Δεν υπάρχει element tail σε αυτά τα συγκεκριμένα tiles/VLEN/LMUL. Η strip-unroll cleanup είναι διαφορετικό ζήτημα και χειρίζεται κανονικά.

Το unrolling δεν ξαναλύνει ή αλλάζει τα cache tiles. Η matrix επιλογή προηγείται και το τελικό RVV καταγράφει από ποιο scalar source/hash προήλθε.

## 6. Τι άλλαξε στο υπάρχον unrolling script

Το [unroll.py](../_shared/unroll.py) διατηρεί το παλιό positional CLI για ιστορικά runs και προσθέτει:

```text
unroll.py --flow <verified-flow-dir> --operation fwd|dweights --out-dir <new-directory>
```

### Register blocking σε δύο άξονες

- Forward: unroll batch/output rows `i` και πολλών SIMD strips του `p`.
- dWeights: unroll dW/output rows `k` και πολλών SIMD strips του vector `i`.
- Η reduction εκτελείται με σταθερό double-buffer pipeline×2: `j×2` για forward και batch `p×2` για dWeights. Δεν αντιμετωπίζεται ως ανεξάρτητος αυξανόμενος register-block άξονας, επειδή επαναχρησιμοποιούνται δύο operand buffers.

Για row factor `R` και strip factor `S`:

```text
accumulator groups = R×S
shared operand groups =2
physical vector registers = (R×S +2)×LMUL ≤32
```

Οι δύο operand groups επαναχρησιμοποιούνται ανά unrolled strip, αντί να δεσμεύονται δύο νέα groups για κάθε strip. Η σειρά είναι `vle → πρώτο MAC → επόμενο vle → υπόλοιπα MAC`, όπως στο παλιό double-buffer FC script.

Οι διαδοχικές matrix rows του FC έχουν ανεξάρτητα δεδομένα. Δεν υπάρχει εδώ το spatial overlap του FLAT3×3 convolution που επιτρέπει αντικατάσταση σχετικών loads με slides.

Παράγονται όλοι οι componentwise-maximal εφικτοί συνδυασμοί `R,S`. Δεν εφαρμόζονται ελάχιστα 28 registers,75% κάλυψη ή πρόσθετο ceil/pass-count φίλτρο. Π.χ. στο VLEN1024/m1 ο συνδυασμός row1×strip16 χρησιμοποιεί 18 registers αλλά είναι maximal: row2×strip16 δεν χωρά, και δεν υπάρχουν περισσότερα από 16 strips στο vector tile.

### Seeding και partial sums

- Forward: μόνο στο πρώτο reduction cache tile ξεκινά από bias. Γίνεται μία bias vector load ανά strip και `vmv.v.v` στα υπόλοιπα row accumulators του block. Στα επόμενα επτά reduction tiles φορτώνει τα προηγούμενα partial sums.
- dWeights: το output ξεκινά από μηδέν μέσα στα vector accumulators. Το batch reduction32 είναι ολόκληρο στο επιλεγμένο cache tile. Το script υποστηρίζει και σωστό partial reload όταν η reduction έχει περισσότερα tiles.
- Τα stores γίνονται μετά τη reduction του αντίστοιχου cache tile και register block, όχι ανά MAC.

Οι RVV/host ελεγκτές ξεκινούν το output από poison, όχι από έτοιμο bias/zero. Έτσι ελέγχθηκε ότι το seeding και το partial-sum handling γίνονται από τον generated kernel.

### VL setup, ουρές και clobbers

Υπάρχει **ένα `vsetvli` στην είσοδο κάθε generated kernel**, έξω από όλα τα strip/reduction/cache loops. Δεν χρειάζεται αλλαγή VL για element tail στα επιλεγμένα μεγέθη, επειδή όλα τα strips είναι πλήρη.

Τα row tails και τα υπόλοιπα SIMD strips μετά το full strip-unroll group παράγονται ως ξεχωριστά cleanup blocks, με το ίδιο VL. Π.χ.512 στοιχεία, VL64, strip×7: ένα block448 στοιχείων και cleanup ενός πλήρους strip64 στοιχείων. Το offset448 δεν είναι VL448.

Προστέθηκαν οι αντίστοιχοι vector-register clobbers για ολόκληρα LMUL groups, καθώς και memory clobbers στα loads/stores/setup. Οι φυσικές αρχές των grouped registers παραμένουν ευθυγραμμισμένες στο LMUL.

Το mode απαιτεί μία output-stationary point reduction, σταθερά trip counts και άρτιο reduction trip για pipeline×2. Στην αρχική FC1 έκδοση απαιτούνταν complete SIMD strips και τα δύο FC1 flows τα έχουν. Η μεταγενέστερη FC2 επέκταση πρόσθεσε χωριστή τελική element-tail φάση χωρίς αλλαγή των προηγούμενων FC1 generated sources. Δεν δηλώνεται γενικός parser για αυθαίρετα skewed/nonrectangular schedules.

### Ονόματα και VLEN dependence

Παράδειγμα forward: `v2048_m1_ui4_uvp7_uj2_db` σημαίνει VLEN2048, LMUL1, row `i×4`, vector-strip `p×7`, reduction pipeline `j×2`, double buffering.

Παράδειγμα dWeights: `v2048_m1_uk4_uvi7_up2_db` σημαίνει dW rows `k×4`, vector strips `i×7`, batch pipeline `p×2`.

Όταν strip factor=1, το script χρησιμοποιεί runtime VL με AVL ίσο στο vector-tile width. Το ίδιο source διατηρείται μία φορά, χωρίς `vXXX`, για τα συμβατά/επιλέξιμα bitstreams. Οι multi-strip εκδοχές περιέχουν offsets/full-strip cleanup της επιλεγμένης VLEN και διατηρούν `vXXX` στο όνομα. Η συμβατότητα ενός agnostic source δεν παρακάμπτει τον χρήσιμο-LMUL κανόνα του run plan.

## 7. Πόσοι κώδικες υπάρχουν

| Bitstream | Forward αντιστοιχίσεις | dWeights αντιστοιχίσεις | Σύνολο |
|---|---:|---:|---:|
| L4_V512 | 22 | 22 | 44 |
| L2_V1024 | 22 | 22 | 44 |
| L4_V2048 | 15 | 15 | 30 |
| L2_V4096 | 7 | 7 | 14 |
| **Σύνολο** | **66** | **66** | **132** |

Ανά pass υπάρχουν **55 physical RVV sources:4 VLEN-agnostic και 51 VLEN-dependent**. Συνολικά 110. Οι 132 αντιστοιχίσεις περιλαμβάνουν εκτέλεση των κοινών agnostic sources σε διαφορετικά bitstreams· δεν είναι 132 διαφορετικά C files.

Ελέγχθηκαν και τα actual FPGA function-text bytes, όχι μόνο διαφορετικά ονόματα συμβόλων: δεν βρέθηκε διπλό machine code μέσα στο ίδιο pass/bitstream. Δεν έγινε καθολικό scalar-spill performance audit και δεν απορρίφθηκαν kernels λόγω spills. Maximal vector blocking δεν αποδεικνύει τον ταχύτερο kernel· αυτό χρειάζεται FPGA μέτρηση.

## 8. Τι ελέγχθηκε

| Έλεγχος | Κάλυψη | Αποτέλεσμα |
|---|---|---|
| Matrix tests | Παλιά συμπεριφορά και subset τεσσάρων VLENs | 3/3 PASS |
| FC generator tests | Maximal budget, agnostic code, fail-closed element tail, numerical row/strip tails και partial reductions με bias/zero | 5/5 PASS |
| Πραγματικά tiled scalar C | Forward και dWeights,2 datasets, όλα τα outputs | 2/2 PASS |
| Host emulation των generated kernels | Όλες οι 132 architecture entries,2 datasets | 132/132 PASS |
| Πραγματικό RVV σε Spike | Όλες οι 132 architecture entries στα αντίστοιχα VLEN/LMUL,2 datasets | 132/132 PASS |
| FPGA-ABI compilation | Όλα τα 110 physical RVV sources | PASS |
| FPGA executable/run/cycles | Δεν έγινε | Δεν δηλώνεται board PASS |

Έλεγχος ανά dataset: **16.384 forward outputs** και **2.097.152 dWeights outputs**. Το [νέο check_driver.c](../_shared/check_driver.c) χρησιμοποιεί μη εκφυλισμένα, μικρά integer datasets που εξαρτώνται και από τους δύο δείκτες. Η αναφορά υπολογίζεται ανεξάρτητα με double accumulators και συγκρίνεται κάθε output, όχι μόνο checksum. Με αυτά τα δεδομένα η τελική ακέραιη τιμή αναπαρίσταται ακριβώς σε FP32.

Αυτό βελτιώνει τον έλεγχο των ιστορικών self-checks, των οποίων οι τύποι είχαν όρους όπως `i*7 %7` και `j*5 %5`, και το main επέστρεφε 0 μετά από εκτύπωση checksum. Δεν αλλάχθηκαν τα υπάρχοντα reference inputs· ο ισχυρότερος έλεγχος βρίσκεται σε νέο ανεξάρτητο harness.

Το Spike χρησιμοποιεί διαφορετικό executable/runtime/ABI από το FPGA. Τα Spike cycles δεν χρησιμοποιούνται ως FPGA performance measurements. Η FPGA compilation έγινε με `rv64imafc_zve64f`, `lp64`, strict `-O3 -fno-fast-math -ffp-contract=off`. Τα μεγάλα artifacts παραμένουν στον coroni.

### Reports

- [Συνοπτικό READY](../../../results/fc/tilemind_20261114/READY.json)
- [Scalar checks](../../../results/fc/tilemind_20261114/scalar.json)
- [Host checks](../../../results/fc/tilemind_20261114/host.json)
- [Spike checks](../../../results/fc/tilemind_20261114/spike.json)
- [Object hashes/flags](../../../results/fc/tilemind_20261114/objects.json)
- [Έλεγχος source hashes, μοναδικότητας, VL setup και αναπαραγωγής](OFFLINE_AUDIT.json)

Το [generator snapshot](provenance/unroll_at_validation.py) διατηρεί την ακριβή έκδοση που καταγράφει το αρχικό validation READY. Ακολούθησαν help/docstring και η κοινή FC2 επέκταση. Η νεότερη έκδοση αναπαρήγαγε byte προς byte και τα264 προηγούμενα FC1 RVV/host outputs, ενώ επιβεβαιώθηκαν και τα ίδια reference δεδομένα με τον παραμετρικό driver. Τα αρχικά132-entry FC1 αποτελέσματα και hashes περιγράφουν το αρχικό snapshot· δεν ξαναγράφτηκαν ως νέες FPGA μετρήσεις.

Τα `rvv_validated=false` στα αρχικά `flow/result.json` περιγράφουν το προηγούμενο scalar-only στάδιο. Η μεταγενέστερη RVV επαλήθευση καταγράφεται στα `unrolls/manifest.json`, στα ανά-kernel metadata και στα παραπάνω validation reports. Δεν ξαναγράφουμε το ιστορικό του scalar σταδίου ως νέο board αποτέλεσμα.

## 9. Αναπαραγωγή

Από το root του workspace, για νέο flow directory:

```bash
/home/stavros/.venvs/tilemind/bin/python tools/tilemind/flow.py \
  --input fc/minivggnet/fc1/fwd/input.c \
  --function fc_forward_kernel \
  --out-dir experiments/tilemind/fc1_reproduce/fwd/flow \
  --matrix --vlens 512 1024 2048 4096
```

Αντίστοιχα για dWeights, input `.../dweights/input.c`, function `fc_dweights_kernel` και νέο output directory. Τα αρχικά preprocessed inputs παράχθηκαν με `gcc -E -P` από τα reference αρχεία της ενότητας 2.

Παραγωγή unrolls από το ήδη έτοιμο flow, σε νέο directory:

```bash
python3 fc/minivggnet/_shared/unroll.py \
  --flow fc/minivggnet/fc1/fwd/flow \
  --operation fwd --out-dir experiments/tilemind/fc1_reproduce/fwd/unrolls
```

Για dWeights αλλάζουν μόνο flow, operation και output directory. Το script αρνείται να γράψει πάνω σε υπάρχον output directory.

Offline validation στον coroni, από `/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project`:

```bash
/home/smitropoulos/pluto_work_runs/minivgg_register_blocks_v2_20261111/venv/bin/python \
  fc/minivggnet/_shared/check_tilemind.py \
  --out-dir artifacts/fc/fc1_tilemind_20261114 \
  --ara-root /home/smitropoulos/ara_alnet \
  --spike-runtime /home/smitropoulos/pluto_work_runs/minivgg_register_blocks_v2_20261111/runtime \
  --jobs 30
```

Οι 132 αντιστοιχίσεις ελέγχθηκαν παράλληλα, με όριο 30 child commands και memory limit ανά command. Τοπικά μεταφέρθηκαν μόνο sources, metadata και μικρά validation reports/logs. ELF, objects και references παραμένουν στο παραπάνω server output directory.

## 10. Όταν μετρηθούν στο FPGA

Ακολουθείται το [ισχύον πρωτόκολλο δίκαιων μετρήσεων](../../../docs/conv/FAIR_MEASUREMENTS.md): ένας kernel ανά executable, σωστό bitstream, κανονικό reset/load/verification και ίδιο PL μεταξύ επιτυχημένων runs του ίδιου bitstream.

Στο παρόν dense FC1 δεν απαιτούνται convolution padding, rotation ή FLAT compaction. Εφόσον οι είσοδοι είναι ήδη στα παραπάνω native matrix layouts, το total πρέπει να περιλαμβάνει τον generated FC kernel με bias/zero seeding και τις partial-sum loads/stores του. Αρχικοποίηση dataset, poison και validation μένουν εκτός χρόνου. Αν προστεθεί packing/transpose στο μέλλον, το κόστος του θα πρέπει να δηλωθεί και να χρεωθεί.

Η παρούσα εργασία παρέδωσε codes και offline validation, όχι νέες μετρήσεις ή νέο FPGA sweep. Δεν επιλέχθηκε performance winner και δεν τροποποιήθηκαν παλιά measured FC binaries/results.

