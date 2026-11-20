# TileMind: frontend για Ara και χάρτης αρχείων

Τρέχουσα διαδικασία operators με αναλυτικές εντολές: [scalar → Pluto → TileMind → χειρόγραφο RVV → FPGA](../../docs/OPERATORS_PLUTO_TILEMIND_RVV_FPGA_FLOW.md).

Πρόταση για μελλοντική δοκιμή: [ξεχωριστό tiling scalar L1-D / κοινής LLC](L1D_LLC_TILING.md).

Max pooling forward batch32: [τρία layouts, LLC-only tiling με int32 argmax](../../operators/minivggnet/maxpool/forward/README.md).
Ο footprint parser δέχεται πλέον στατικά array extents σε παραμέτρους και 32-bit integer arrays.

Pooling/Softmax ενημέρωση2026-11-17: [normal reordering → axis → tiling flow](../../docs/POOL_SOFTMAX_REORDER_BEFORE_TILING_20261117.md).
Ο footprint parser αναγνωρίζει την καθαρή unary `expf` μέσω των array προσβάσεων του argument.
Το `probe.py --reduction-axis` εκθέτει την υπάρχουσα explicit custom-reduction API, χωρίς να δηλώνει Pluto SIMD pragma.
Τα stderr diagnostics του Pluto γράφονται χωριστά από το schedule log.

Οργάνωση: 2026-11-10. Το upstream εργαλείο, ο δικός μας κώδικας και τα παλιά
πειράματα έχουν διαφορετικές θέσεις.

Πλήρες report της σημερινής ροής, των αποφάσεων και της νέας εκτέλεσης:
[REPORT.md](REPORT.md).

FC1 ενημέρωση2026-11-14: [forward και dWeights, vector tile512 και νέο FC unroll mode](../../fc/minivggnet/fc1/TILEMIND.md).
FC2: [512→100 forward/dWeights, full cache extents και RVV element tails](../../fc/minivggnet/fc2/TILEMIND.md).
Το `flow.py --matrix` δέχεται πλέον προαιρετικό `--vlens 512 1024 2048 4096`.
Η παράλειψη του `--vlens` διατηρεί το παλιό default των έξι VLENs.

Νέα ολοκληρωμένη συλλογή (2026-11-11): [MiniVGGNet conv1_1/conv2_1](../../conv/minivggnet/_shared/tilemind_suite/README.md),
με 18 tiled convolution cases και νέα RVV unroll scripts για forward/dInput/dWeights,
NCHW/FLAT/NHWC, batch 32. Περιλαμβάνει links στα sources, native/Spike checks
και compilation reports από coroni.

Νέα επέκταση για [FC1 standalone update και fused dWeights + update](../../fc/minivggnet/fc1/UPDATE_FLOW.md): scalar C μόνο. Το προαιρετικό `flow.py --vector-axis i` διατηρεί την point σειρά με δηλωμένο parallel axis και ιδιωτικό parser marker· δεν αποδίδεται στο Pluto vector pragma. Non-common band axes με padded zero στα epilogue statements κρατιούνται ολόκληροι. Τα default paths και τα upstream εργαλεία δεν αλλάζουν.

## Αυθεντικό TileMind

Repository: `/home/stavros/TileMind`.

- Origin: `https://github.com/oshy516/TileMind.git`
- Commit: `29eccd85ad47751124593f07d158099d15c035a4` (detached HEAD).
- Δεν εφαρμόζεται κανένα δικό μας patch.
- Τα δύο scripts που χρησιμοποιούσαμε είναι στο
  `/home/stavros/TileMind/linear-algebra/blas/gemm/`:
  - `benchmark_preprocess.py`: upstream frontend.
  - `benchmark_ilp_auto.py`: upstream sequential solver.
- Το repository έχει και άλλες εκδοχές των scripts, ανά benchmark. Η παραπάνω
  εκδοχή GEMM είναι εκείνη με την οποία συγκρίθηκαν τα προηγούμενα πειράματα.
- Τα configs και τα generated παραδείγματα που περιλαμβάνει το ίδιο το upstream
  repository είναι επίσης upstream αρχεία, όχι δικές μας ρυθμίσεις για Ara.

Το Python περιβάλλον βρίσκεται χωριστά στο `/home/stavros/.venvs/tilemind`.
Οι εξαρτήσεις καταγράφονται στο `requirements.txt` αυτού του φακέλου. Ο δικός μας
κώδικας χρησιμοποιεί pycparser/SymPy· ο upstream solver εισάγει NumPy/PuLP.

## Δικά μας αρχεία

Ο παρών φάκελος `/home/stavros/pluto_work/tss/tilemind/` είναι η θέση της
ενσωμάτωσης για Ara. Ο νέος κώδικας δεν εφαρμόζει patches και δεν αντιγράφει τον
upstream solver σε κάθε run.

| Αρχείο | Ρόλος |
|---|---|
| `probe.py` | Stock Pluto με πλήρη extents: κρατά ουσιαστικά untiled C με vector pragma |
| `input_parser.py` | Κανονικοποίηση δικού μας C και κλήση των αυθεντικών TileMind συναρτήσεων ανάλυσης |
| `kernel.py` | Έλεγχοι affine προσβάσεων και δικό μας συντηρητικό μοντέλο LLC bytes |
| `frontend.py` | Pluto schedule/band/vector axis → `model.json` και `ilp_params.py` |
| `solve.py` | Κλήση αμετάβλητου solver, έλεγχος απάντησης, παραγωγή `tile.sizes` |
| `flow.py` | Συνδέει probe → band-only TileMind → τελικό stock Pluto, με έλεγχο των εφαρμοσμένων sizes |
| `matrix.py` | Δική μας επιλογή tiles ανά VLEN/LMUL και pruning χωρίς κέρδος ενεργού vector length |
| `test_frontend.py` | Έλεγχοι footprint, περιορισμών, απορρίψεων και σύνδεσης με solver |
| `test_probe.py` | Έλεγχοι διατήρησης pragma/bounds/SCoP και αριθμητικής ορθότητας του νέου probe |
| `test_matrix.py` | Στοχευμένοι έλεγχοι retile/pruning ανά grouping και μέσου μήκους με ουρά |
| `CODEBASE.md` | Επεξήγηση του κώδικα, των δικών μας επιλογών και των ορίων |
| `upstream.json` | Upstream paths/commit/hashes |
| `runs/` | Παραγόμενα δικά μας configs/models/results, χωριστά ανά περίπτωση/LMUL |

Διάβασε πρώτα το [CODEBASE.md](CODEBASE.md). Τα παλιά `s2_flow.py`, `s2_dinput.py`
και `review_model.py` χάθηκαν· ο νέος κώδικας είναι νέα, περιορισμένη υλοποίηση,
με objective πλήθους tiles. Δεν ανακτά τη χαμένη traffic heuristic.

Ο solver ελέγχει αν υπάρχει το config στο working directory. Το `solve.py`
χρησιμοποιεί `runpy` από εκεί, ώστε να εισαχθεί **το δικό μας** `ilp_params.py`
και όχι το ομώνυμο upstream παράδειγμα. Επαληθεύει πρώτα τα upstream hashes.

## Parser εισόδου χωρίς αλλαγή στο TileMind

Το `input_parser.py` παράγει **αντίγραφο του δικού μας input**, όχι αλλαγμένο
TileMind script. Αποτιμά σταθερές ακέραιες εκφράσεις σε loop bounds, array shapes
και subscripts και μορφοποιεί τα loops σε χωριστές γραμμές. Για παράδειγμα,
`t < 32*(32+2)` γίνεται `t < 1088` και `r*(32+2)` γίνεται `r*34`.
Δεν αναδιατάσσει loops ή statements και δεν αλλάζει τα αρχικά αρχεία.

Έπειτα καλεί τις αυθεντικές `extract_computation_code`, `analyze_loop_structure`
και `analyze_array_accesses` με κανονικοποιημένα κόστη. Δεν καλεί το upstream
`main`, host cache detection ή microbenchmark και δεν τροποποιεί συναρτήσεις.
Ελέγχει ότι τα upstream loop sizes/statement count/arrays συμφωνούν με το C·
fallback μεγέθη όπως το 1000 δεν γίνονται αποδεκτά.

Αυτόνομη χρήση, από το project root, για ήδη preprocessed C:

```sh
~/.venvs/tilemind/bin/python -B tools/tilemind/input_parser.py \
  /path/to/input.c --out-dir tss/tilemind/runs/input_review
```

Παράγονται `normalized_input.c`, `upstream_frontend.json` και
`upstream_frontend.log`. Το `frontend.py` εκτελεί πλέον αυτό το βήμα αυτόματα.
Η διόρθωση της μορφής εισόδου δεν αντικαθιστά το μοντέλο LLC: η upstream
γεννήτρια footprint χρησιμοποιεί τα ονόματα iterators, χωρίς να διατηρεί
συντελεστές/offsets όπως στο `2*x+r`. Ο συντηρητικός υπολογισμός αυτής της
γεωμετρίας παραμένει δικός μας στο `kernel.py` και δηλώνεται ως τέτοιος.

Νέα δοκιμή επαναχρησιμοποίησης upstream footprint:
`runs/upstream_footprint_checks/results.json`. Στο μικρό stride-2 convolution,
το `tileable=False` για ολόκληρο reduction παράγει 68 bytes αντί των πραγματικών
112. Αν το reduction εμφανιστεί με tile ίσο με το πλήρες μήκος του, ο upstream
τύπος δίνει συντηρητικά 140 bytes. Στο μικρό GEMM δίνει ακριβώς 104.
Άρα εξετάζεται config-level αναπαράσταση των untiled loops ως πλήρων, σταθερών
παραγόντων και κοινός περιορισμός RO+RW στην LLC, χωρίς source patch.
Δεν έχει ακόμη αντικατασταθεί το ενεργό `kernel.py` από αυτό το μοντέλο ούτε
αποδειχθεί ότι ο παραπάνω συντηρητικός υπολογισμός ισχύει για κάθε fused kernel.

Για παραγόμενο Pluto C χρησιμοποιείται `--pluto-output`. Ο parser επιλύει
σταθερά `lbv/ubv` στις πραγματικές κεφαλές των loops, διατηρεί το vector pragma,
αφαιρεί τις πλέον άχρηστες αναθέσεις bounds και επαναφέρει το SCoP γύρω από το
ένα marked nest. Αρχικοποιήσεις πριν από το nest μένουν εκτός SCoP.
Οι generated iterators δηλώνονται μέσα στα `for`, ώστε να μην συγκρούονται με
τις δηλώσεις νέων iterators σε επόμενη κλήση του Pluto. Το `probe.py` καλεί αυτή
τη λειτουργία αυτόματα και κρατά επίσης το αυθεντικό `scheduled.c`.

## Τρέχουσα πρώτη φάση: πλήρη extents και διατήρηση του C

Το input πρέπει να έχει αναπτυγμένα macros, στατικά FP32 arrays και ένα explicit
SCoP. Από το project root:

```sh
~/.venvs/tilemind/bin/python -B tools/tilemind/probe.py \
  --input conv/resnet18/layer4_0_conv1/fwd/NHWC/pluto/tk128/input.c \
  --out-dir tss/tilemind/runs/nhwc_probe
```

Ο συνδυασμός είναι `--tile --identity --intratileopt --prevector`, μαζί με
`--pet --noparallel --nodiamond-tile --nounrolljam --debug`. Αρχικά γίνεται
διαγνωστική κλήση για να βρεθεί η band. Έπειτα γράφονται τα πλήρη extents στο
`tile.sizes`: π.χ. `512 7 7 3` για τη band `(k,oj,oi,r)` του NHWC.
Δεν χρησιμοποιούνται μονάδες. Επαληθεύεται ότι τα πραγματικά loops του τελικού
C αντιστοιχούν ένα προς ένα στα αρχικά loops και στα πλήρη ranges τους.

| Παραγόμενο αρχείο | Χρήση |
|---|---|
| `scheduled.c` | Αυθεντική, διατηρούμενη έξοδος Pluto, με `#pragma vector always` |
| `normalized_input.c` | Το ίδιο nest με επιλυμένα bounds και SCoP· είσοδος της επόμενης ανάλυσης |
| `probe.json` | Πλήρη probe sizes, loop order, vector axis, αντιστοίχιση generated/original ονομάτων και hashes |
| `discovery/` | Βοηθητική αρχική ανακάλυψη band, όχι κώδικας προς εκτέλεση |
| `band_probe/` | Νέα ανακάλυψη tilable band πάνω στο διατηρούμενο C, χωρίς πρόσθετο intratile reorder |

Το root `tile.sizes` αφορά μόνο το full-extent probe. Η τελική επιλογή του
TileMind γράφεται σε διαφορετικό run directory, όπως στο επόμενο παράδειγμα.
Το full-extent probe δεν αποτελεί έλεγχο ότι το σύνολο δεδομένων χωρά στην LLC.
Το `--identity` παραλείπει automatic scheduling/fusion: κρατά ήδη fused nests,
αλλά δεν ενώνει αρχικά χωριστά nests. Το automatic max fusion χωρίς skewing
παραμένει ξεχωριστή εκκρεμότητα.

Πραγματική σύγκριση έξι TileMind μεγεθών, upstream/script footprint και
Pluto/manual C: [runs/six_axis_comparison/README.md](../../results/tilemind/six_axis_comparison/README.md).
Με ολόκληρα reductions και τα δύο footprints επέλεξαν `7,7,3,3,256,128`.
Το `Tk=128` εφαρμόστηκε από stock Pluto όταν το τελικό input ήταν το αρχικό
`k,oj,oi,r,s,c`, με αντίστοιχη αναδιάταξη των τιμών σε `128,7,7,3,3,256`.
Στο αναδιατεταγμένο input `oj,oi,r,s,c,k`, το ίδιο αίτημα δεν έκοψε το k.
Οι native έλεγχοι πέρασαν. Το πείραμα έξι μεταβλητών δεν είναι η ενεργή ροή:
η παρακάτω ροή δίνει ελευθερία μόνο στους άξονες της πραγματικής Pluto band.

## Αυτόματη ροή μόνο για την band του Pluto

```sh
~/.venvs/tilemind/bin/python -B tools/tilemind/flow.py \
  --input conv/resnet18/layer4_0_conv1/fwd/NHWC/pluto/tk128/input.c \
  --out-dir tss/tilemind/runs/my_nhwc_flow
```

Το `flow.py` καλεί το υπάρχον `probe.py`, παίρνει το retained C και διαβάζει τη
band από το δικό του `band_probe/pluto.log`. Δεν χρησιμοποιεί την band της
αρχικής σειράς. Το config του TileMind έχει μεταβλητές **μόνο για αυτή τη band**.
Οι υπόλοιποι άξονες έχουν πλήρες μήκος μέσα στο footprint, χωρίς μεταβλητές ή
πρόσθετες ποινές κλειδώματος. Το `model.json` τους καταγράφει ως `untiled_extents`.
Αν δεν υπάρχει εφικτή επιλογή, η ροή σταματά χωρίς τελικό tiled C.

Το τελικό Pluto χρησιμοποιεί το ίδιο retained input και τα ίδια flags με το
band probe: `--tile --identity --nointratileopt --prevector --nounrolljam`, μαζί
με τα ίδια βοηθητικά flags. Η επιλογή loop order έχει ήδη γίνει στην πρώτη
φάση. Το τελικό pass ελέγχεται για ίδιο band/input schedule, σωστά εφαρμοσμένα
tile sizes, ίδια σειρά point coordinates και ίδιο marked vector axis.
Η σειρά των πραγματικών εξωτερικών tile loops μπορεί φυσικά να διαφέρει από
τη σειρά των untiled loops. Δεν γίνεται δεύτερη αναζήτηση loop order.

Για επαναχρησιμοποίηση υπάρχοντος probe, το `--probe-dir /path/to/probe`
αντικαθιστά το `--input`. Ελέγχονται το retained input hash και η ταύτισή του με
το input του band probe. Κάθε εκτέλεση χρειάζεται νέο `--out-dir`.

| Παραγόμενα | Ρόλος |
|---|---|
| `probe/` | Full-extent probe και νέα ανακάλυψη band· υπάρχει όταν δίνεται `--input` |
| `tilemind/model.json`, `ilp_params.py`, `tilemind.log` | Μοντέλο και αμετάβλητος upstream solver |
| `tilemind/tile.sizes` | Μόνο τα επιλεγμένα μεγέθη της band, με τη σωστή σειρά |
| `pluto/input.c`, `tile.sizes`, `out.c`, `pluto.log` | Τελική εφαρμογή από stock Pluto |
| `result.json` | Συγκεντρωμένο αποτέλεσμα και έλεγχος εφαρμογής sizes/vector axis |

Στο `runs/band_only_flow/nhwc_s2/` έγινε μία δοκιμή ολόκληρης της νέας ροής:
band `(oj,oi,r)` → sizes `(7,7,1)`, με ολόκληρα `(s,c,k)=(3,256,512)`.
Ο solver έδωσε Optimal και το δικό μας footprint είναι **1.872.896 bytes** για
budget **2.097.152 bytes**. Το Pluto εφάρμοσε ακριβώς τα τρία μεγέθη, κρατώντας
vector άξονα το k. Ο υπάρχων host checker πέρασε για όλα τα outputs
(`pluto/check.log`: checksum 97.0, reference 97.0).
Έγινε επίσης ένας στοχευμένος regression έλεγχος για την πλήρη συνεισφορά των
εκτός-band αξόνων. Δεν έγινε RVV/Spike ή board run. Το `flow.py` δεν μετατρέπει
το C σε RVV ούτε αλλάζει τους περιορισμούς του υπάρχοντος RVV generator.

Πρόσθετο πλήρες FC1 παράδειγμα με βάρη **8 MiB**:
[runs/fc1_band_only_2026-11-10/README.md](../../results/tilemind/fc1_band_only_2026-11-10/README.md).
Η ίδια ροή επέλεξε `(Ti,Tj,Tp)=(32,2048,128)` για band `(i,j,p)` και stock Pluto
παρήγαγε δύο j tiles και τέσσερα p tiles με αντίστοιχα point loops.
Footprint 1.327.104/2.097.152 bytes, Optimal, 16.384 outputs PASS στον host.
Δεν εκτελέστηκε RVV/Spike/board ούτε άλλαξε ο ενεργός κώδικας της ροής.

## Επιλογή ανά VLEN και LMUL

```sh
~/.venvs/tilemind/bin/python -B tools/tilemind/flow.py \
  --input /path/to/preprocessed_input.c \
  --out-dir tss/tilemind/runs/my_matrix --matrix
```

Το `--matrix` εξετάζει VLEN **256,512,1024,2048,4096,8192** και LMUL **1,2,4,8**.
Κρατά τους διαιρέτες που παρήγαγε το upstream (`candidate_domains.json`) και
όλους τους συνδυασμούς που περνούν το δικό μας config (`candidates.json`).
Το κοινό pool έχει vector policy `none`· δεν περιορίζεται σε μία λύση CBC ή
σε μία προηγούμενη ρύθμιση VLEN/LMUL. Ο upstream δεν διαθέτει API όλων των
λύσεων: η συλλογή/επιλογή είναι δικό μας βήμα, χωρίς source patch.

Η πολιτική του `matrix.py` προτιμά μεγαλύτερο μέσο ενεργό μήκος
`T/ceil(T/VLMAX)`, έπειτα λιγότερα cache tiles και έπειτα μεγαλύτερο vector tile.
Απορρίπτει μεγαλύτερο LMUL αν δεν αυξάνει αυτό το ενεργό μήκος έναντι ήδη
επιλεγμένου μικρότερου LMUL στο ίδιο VLEN. Το μέτρο αφορά στοιχεία ανά strip,
όχι αριθμό lanes ή συνολικό VRF occupancy. Register pressure/unroll factors
ελέγχονται αργότερα από το RVV script. Δεν είναι πρόβλεψη ταχύτητας.

Το `result.json` είναι manifest και των 24 αποφάσεων. Μόνο τα επιλεγμένα ζεύγη
έχουν `variants/v<VLEN>_m<LMUL>/out.c`, `tile.sizes`, `variant.json`. Για ίδια
tiles η έξοδος stock Pluto παράγεται μία φορά και αντιγράφεται, χωρίς αλλαγή,
στους αντίστοιχους φακέλους. Η ίδια scalar C μπορεί νόμιμα να αντιστοιχεί σε
πολλά VLEN/LMUL· το RVV στάδιο χρησιμοποιεί τα διαφορετικά variant metadata.

Πραγματική FC1 εκτέλεση:
[runs/fc1_vlen_lmul_matrix_2026-11-10/README.md](../../results/tilemind/fc1_vlen_lmul_matrix_2026-11-10/README.md).
744 εφικτοί συνδυασμοί, 21 επιλεγμένα ζεύγη και 3 skips, με tiles `(32,512,512)`
και Tp512 σε όλα. Ένας host έλεγχος στο μοναδικό scalar C πέρασε για 16.384
outputs και επιβεβαιώθηκε ίδια SHA256 σε όλες τις copies. Δεν έγινε RVV/Spike/board.

Πραγματική MiniVGGNet conv1_2 FLAT dInput εκτέλεση, N32/C32/K32/T1088:
[δείκτης όλων των αρχείων και 24 VLEN/LMUL variants](../../results/tilemind/minivgg_dinput_flat_n32_2026-11-10/README.md).
Τελική band `(n,c,k)`, tiles `(8,32,16)`, ολόκληρο vector t=1088,
footprint 1.725.440 bytes. Κρατήθηκαν και τα 24 ζεύγη με ίδιο scalar C και
πέρασε ένας host checker όλων των 1.114.112 outputs. Το τελικό pass παραμένει
`--nointratileopt` και δεν εκτελέστηκε RVV/Spike/board.

## Προετοιμασία TileMind πάνω στον διατηρούμενο κώδικα

Προεπιλεγμένο budget: **ολόκληρη η LLC**, 2.097.152 bytes για 2 MiB.
Το `--reserve-fraction` έχει πλέον default 0. Το παλιό 1/8 ήταν δικό μας
περιθώριο και δεν τεκμηριώνεται ως απαιτούμενο από τον Ara ή τον TileMind.
Τα παλιά generated runs διατηρούν τις παραμέτρους με τις οποίες έγιναν.
Η νέα προεπιλογή ελέγχθηκε στο `runs/full_llc_checks/`: 22 tests PASS και τέσσερα
νέα models/configs με budget 2.097.152 bytes. Τα νέα configs συνεχίζουν να
χρησιμοποιούν το υπάρχον δικό μας footprint, όχι το εναλλακτικό upstream μοντέλο.

Η band πρέπει να ξαναβρεθεί στη νέα σειρά. Δεν επαναχρησιμοποιούμε αυθαίρετα
την αρχική band αφού ο vector loop μετακινήθηκε στο εσωτερικό.

```sh
~/.venvs/tilemind/bin/python -B tools/tilemind/frontend.py \
  --input tss/tilemind/runs/nhwc_probe/normalized_input.c \
  --pluto-log tss/tilemind/runs/nhwc_probe/band_probe/pluto.log \
  --pluto-output tss/tilemind/runs/nhwc_probe/band_probe/out.c \
  --out-dir tss/tilemind/runs/nhwc_tilemind_m1 \
  --vlen 1024 --lmul 1
```

Τα axis names του νέου μοντέλου είναι τα generated ονόματα του διατηρούμενου C.
Η αντιστοίχιση στα αρχικά ονόματα υπάρχει στο `probe.json`.
Όταν εξετάσουμε το παραγόμενο μοντέλο, ο solver καλείται:

```sh
~/.venvs/tilemind/bin/python -B tools/tilemind/solve.py \
  tss/tilemind/runs/nhwc_tilemind_m1
```

Το `tile.sizes` γράφεται μόνο μετά από Optimal, έλεγχο byte budget/policies και
συμφωνία με τη διαγνωστική απαρίθμηση. Για κάθε νέα ρύθμιση χρησιμοποιείται νέος
φάκελος, χωρίς overwrite. Το τελικό Pluto pass δεν εκτελείται από αυτά τα δύο
χαμηλότερου επιπέδου scripts· το εκτελεί πλέον το `flow.py`.
Το RVV script παραμένει επόμενο στάδιο.

Έλεγχοι της έκδοσης με full-extent probe: `runs/retained_code_checks/`.
Πέρασαν 21 tests, προετοιμασία τεσσάρων πραγματικών kernels από τον διατηρούμενο
κώδικα και native αριθμητικοί έλεγχοι αρχικού/κανονικοποιημένου C.
Τα `runs/parser_checks/` και `runs/frontend_checks/` διατηρούν τις προηγούμενες
εκδόσεις των ελέγχων και δεν είναι τα αποτελέσματα της τρέχουσας ροής.

Σημαντικό εύρημα: στο NHWC η νέα εξωτερική band είναι `(oj,oi,r)` μετά τη
μετακίνηση του `k` στο εσωτερικό. Άρα ο TileMind δεν μπορεί από αυτή την band
να επιλέξει k tile. Με το παλιό budget 7/8 της LLC η διαγνωστική απαρίθμηση
έδινε ελάχιστο 21 tiles αντί για 4 στην παλιά σειρά. Αυτοί είναι αριθμοί του
μοντέλου, όχι μετρήσεις απόδοσης. Το probe είναι έγκυρο ως προς C/vectorization,
αλλά η επίδραση της σειράς στην πραγματική απόδοση μένει προς αξιολόγηση.

Έλεγχος εγκατάστασης: `/tmp/tilemind_install_check_7dmfovst/` περιέχει νέο,
μικρό δικό μας config (`4×8`, budget 128 bytes), ακριβή εντολή και solver log.
Ο αμετάβλητος solver έδωσε Optimal, tiles `4,8`, objective `1`. Το `pip check`
πέρασε και το upstream git working tree παρέμεινε καθαρό. Πρόκειται για έλεγχο
εγκατάστασης/config import, όχι για ανακατασκευή του adapter ή έλεγχο Ara.

## Παλιές δοκιμές με patches — μόνο στο /tmp

Αρχείο πειραμάτων:
`/tmp/tilemind_patches_2026-11-10_tjfcrflj/demo_tilemind_dinput/`.

Μεταφέρθηκε ολόκληρος ο παλιός φάκελος για να μείνουν μαζί κώδικας και στοιχεία:

- `tilemind.patch`: τα δύο patches.
- `run.py`: παλιός adapter μαζί με την παραγωγή των patches.
- `runs_v1024/`: patched solver copies, δικά μας parameters, tiles, C και logs.
- `cache_config_tests/`: οι τρεις δοκιμές αφαίρεσης του LLC patch. Και οι τρεις
  διατηρούν το patch των vector υποψηφίων.
- `probe/`, `input.c`, `upstream/`, `.venv`, αρχικό `README.md`.

Το `/tmp/tilemind_patches_2026-11-10_tjfcrflj/archive_manifest.json` καταγράφει
τις προηγούμενες/νέες διαδρομές και hashes όλων των αρχείων. Επαληθεύτηκε ότι
η μεταφορά διατήρησε 1.675 εγγραφές αρχείων και symlinks.
Το ιστορικό δεν είναι τρέχουσα εγκατάσταση: το παλιό `run.py` και το παλιό venv
περιέχουν παραδοχές για την προηγούμενη θέση τους. Το `/tmp` είναι προσωρινό,
όπως ζητήθηκε, και μπορεί να καθαριστεί σε επανεκκίνηση.

## Συμφωνημένη ροή

Τρέχουσα δοκιμή: ήδη ενιαίο nest → full-extent identity/intratileopt/prevector
probe → διατηρούμενο C → parser → νέο band probe → δικός μας adapter →
αμετάβλητος TileMind solver → `tile.sizes` → stock Pluto → δικό μας RVV script.
Χωριστά nests αξιολογούνται σε χωριστά αρχεία. Το αρχικό ζητούμενο automatic
max fusion παραμένει επιθυμητό, αλλά δεν το υλοποιεί η επιλογή `--identity`.

Δεν προτείνεται αλλαγή του μοντέλου automatic sizing του Pluto ή patch του
TileMind. Η οικογένεια υποψηφίων παραμένει εκείνη των upstream διαιρετών.
Ο adapter υποστηρίζει fused statements με συμβατά ορθογώνια domains και μία band.
Το `flow.py` εφαρμόζει τα sizes στο retained input και ελέγχει band, tile
coordinates, point-coordinate order και vector axis στην τελική κλήση.
Δεν αρκεί `--identity` στο αρχικό, μη μετασχηματισμένο input αν η πρώτη κλήση
άλλαξε τη σειρά. Η γενίκευση σε άλλα kernels και τα αντίστοιχα RVV scripts
παραμένουν επόμενα βήματα.
## Multi-phase Conv/ReLU/BN/Pool groups

The `flow.py --fusion-spec group.json` route tiles retained scalar fusion
groups without selecting another vector axis or rerunning fusion. The JSON
binds `source`, `source_sha256`, `function`, `layout` and `group`. This route
supports FP32 arrays, int32 argmax arrays, normalization calls and generated
guards. It requires one outer tilable band covering the group and verifies
the PET statement inventory against the C source.

The adapter models actual schedule coordinates, including coordinates with
different source iterators in peeled phases. Conservative array footprints
bound the union of affine coordinate projections; untiled or unsupported
projections use the full declared dimension. These are LLC-byte capacity
estimates, not measurements of DRAM traffic or guarantees of residency.
Pure Conv reduction coordinates are retained whole to preserve arithmetic
order. Their fixed sizes are substituted before passing the remaining
decisions to the unchanged TileMind solver. The final `tile.sizes` restores
all coordinates. An initial identity extraction records the retained order;
the same order is then replayed through upstream `.precut`, which restores
scalar/loop hyperplane types before stock Pluto tiling. Intratile reordering
is disabled. Existing generated locals are renamed to avoid collisions;
bounded odd-position pooling guards are represented by affine quotient
equalities when necessary. Point schedules and requested tile divisors are
checked, with redundant guard coordinates appended after the original order.

```sh
/home/stavros/.venvs/tilemind/bin/python -B tools/tilemind/flow.py \
  --fusion-spec path/to/group.json --out-dir path/to/new_flow \
  --cache-bytes 2097152 --max-combinations 1000000
```

The four-partition suite and its numerical gates are described in
[four_variants_20261116](../../experiments/fusion/four_variants_20261116/README.md).
No new vector pragmas, RVV lowering, LMUL search or FPGA runs are implied by
successful scalar tiling. The original permutation-only flow remains the
default for `--input` and `--probe-dir`.

