# Πώς δουλεύει ο νέος κώδικας

Η επέκταση της 2026-11-11 για MiniVGGNet και unrolled RVV τεκμηριώνεται στο
[minivgg/README.md](../../conv/minivggnet/_shared/tilemind_suite/README.md). Περιλαμβάνει και τη ρητή επιλογή spatial
reduction axis για NCHW/FLAT dWeights· δεν πρόκειται για Pluto vector pragma.
Το [blocking.py](../../conv/minivggnet/_shared/tilemind_suite/blocking.py) απαριθμεί όλους τους maximal συνδυασμούς
ανεξάρτητων output axes και SIMD-strip factors με όριο32 registers και χρήσιμο
LMUL. Δεν εφαρμόζει28-register/75%-coverage thresholds ή pass-count dedup.

Αυτή είναι η πρώτη έκδοση του δικού μας frontend. Το Pluto παραμένει υπεύθυνο
για schedule/fusion και για την παραγωγή tiled C. Ο αμετάβλητος TileMind solver
παραμένει υπεύθυνος για την επιλογή tile sizes μέσα στην οικογένεια διαιρετών.
Ο δικός μας κώδικας περιγράφει το kernel, τους περιορισμούς και το κριτήριο.

## Πρώτη φάση: `probe.py`

Για την τρέχουσα δοκιμή χρησιμοποιείται `--tile --identity --intratileopt
--prevector`. Το `probe.py` εντοπίζει τη band σε βοηθητική κλήση και γράφει τα
πλήρη extents στο `tile.sizes`. Στην κύρια κλήση κάθε tile axis έχει ένα μόνο
tile, ενώ το intratile optimization επιλέγει εσωτερική σειρά/vector axis.
Τα εξωτερικά tile loops εξαφανίζονται από το τελικό C στα υποστηριζόμενα cases.
Το script ελέγχει τους πραγματικούς iterators και τα ranges, όχι μόνο το log.

Κρατά το αυθεντικό `scheduled.c` και το διορθωμένο `normalized_input.c`, με το
ίδιο vector pragma. Το `probe.json` συνδέει π.χ. το generated `t19` με το αρχικό
`k`. Το `band_probe/` επαναξιολογεί την tilable band στο νέο C, με identity και
χωρίς νέο intratile reorder. Αυτή η band θα δοθεί στον TileMind.

Το root `tile.sizes` περιέχει μόνο τα πλήρη probe μεγέθη. Η τελική απόφαση του
solver είναι διαφορετικό αρχείο, στον φάκελο της επίλυσης. Δεν εφαρμόζεται
automatic fusion σε αυτή τη φάση, αφού το identity παραλείπει τον κύριο scheduler.

## 0. `input_parser.py`: προσαρμογή του δικού μας C στην upstream είσοδο

Η `normalize_source` χρησιμοποιεί AST για να αποτιμήσει σταθερές ακέραιες
εκφράσεις και να παράγει χωριστό `normalized_input.c`. Δεν κάνει source-level
αντικαταστάσεις μέσα στο TileMind. Υποστηρίζει σταθερά `+`, `-`, `*` και unary
signs στα bounds/shapes/subscripts, με έλεγχο εύρους int32. Δεν μαντεύει τιμές
για runtime expressions. Τα macros χρειάζονται προηγουμένως preprocessing.
Δεν αλλάζει loop order, statement order ή τη σημασία του SCoP.

Με `pluto_output=True` διορθώνει το πραγματικό παραγόμενο C. Αναγνωρίζει τη
συνάρτηση με το vector pragma, επιλύει literal `lbv/ubv` μέσα στις κεφαλές των
loops και αφαιρεί μόνο τις αντίστοιχες άχρηστες αναθέσεις. Άγνωστα/dynamic bounds
και bound temporaries που διαβάζονται αλλού απορρίπτονται. Επαναφέρει τα SCoP
markers γύρω από το marked nest, κρατώντας αρχικοποιήσεις εκτός. Μεταφέρει τις
δηλώσεις generated iterators στα `for`, για να μην συγκρούονται με νέες δηλώσεις
του επόμενου Pluto pass. Διατηρεί τα Pluto helper macros και το vector pragma.

Η `analyze_upstream` εισάγει το pinned αυθεντικό `benchmark_preprocess.py` και
καλεί συγκεκριμένες συναρτήσεις του, χωρίς `main` ή αλλαγή σε globals/functions:
`extract_computation_code`, `analyze_loop_structure`, `analyze_array_accesses`.
Τα κόστη είναι 1.0 για την ανάλυση· δεν εκτελούνται host probes. Τα αποτελέσματα
ελέγχονται απέναντι στα στατικά bounds, statements και arrays που διαβάστηκαν
από το C. Διατηρούνται το log και η σύνοψη στο μοντέλο.

Αυτό διορθώνει το γνωστό parsing πρόβλημα του `32*(32+2)`. Δεν αποδίδουμε στον
upstream parser την ανακάλυψη της γεωμετρίας των footprints: η συνάρτηση
`analyze_array_dimensions` κρατά ποια loop variables υπάρχουν σε ένα index και
τα πολλαπλασιάζει, χωρίς συντελεστές ή offsets. Η αντικατάσταση του 1088 από
literal δεν αρκεί για halo/stride accounting. Αυτός είναι ο χωριστός ρόλος του
παρακάτω δικού μας μοντέλου.

## 1. `kernel.py`: έλεγχοι και μοντέλο των προσβάσεων

Η `read_kernel` διαβάζει C με pycparser. Δεν αναγνωρίζει «conv» από το όνομα ούτε
αντικαθιστά άγνωστο kernel με GEMM. Διαβάζει τα loop bounds, τα FP32/32-bit-int array shapes,
τα statements και τα affine subscripts μέσα σε ένα explicit SCoP.
Υποστηρίζει και πολλά statements, όπως το fused `B=A+1; D=B*2`.
Τα arrays μπορούν να δηλώνονται και στις παραμέτρους συναρτήσεων, με στατικά
extents. Δεν συνάγεται shape από ένα σκέτο pointer. Τα integer arrays
χρησιμοποιούνται, για παράδειγμα, για τα argmax indices του max pooling.

Τα bounds πρέπει να είναι σταθεροί ακέραιοι μετά το preprocessing, τα loops να
είναι ορθογώνια από 0 με βήμα +1 και τα subscripts ακέραια affine. Προσβάσεις έξω από
τις δηλωμένες διαστάσεις, μη ορθογώνια domains, pointers/calls/side effects και
μη υποστηριζόμενες μορφές απορρίπτονται. Οι επαναλαμβανόμενοι iterator names
χρειάζονται τα ίδια domains σε όλα τα statements.

Η `byte_boxes` αντικαθιστά τα μήκη των tiled αξόνων με μεταβλητές tile sizes.
Τα υπόλοιπα loops συνεισφέρουν ολόκληρο το εύρος τους. Για subscript όπως
`2*x+r`, με spatial tile Tx και ολόκληρο reduction μήκους 3, το εύρος είναι
`2*(Tx-1)+3`. Το γινόμενο των spans επί 4 δίνει bytes για FP32 ή 32-bit int.

Ένας πίνακας μετριέται μία φορά, ακόμη και αν χρησιμοποιείται σε πολλά fused
statements. Προσβάσεις με τους ίδιους affine συντελεστές ενώνονται με βάση τα
offsets. Αν οι συντελεστές διαφέρουν, χρησιμοποιείται συντηρητικά ολόκληρη η
αντίστοιχη δηλωμένη διάσταση. Αυτό αποφεύγει λάθος υπόθεση για το tile anchor,
αλλά μπορεί να αποκλείσει χρήσιμα tiles. Δεν χρησιμοποιείται νέο ISL engine.

Τα footprints αφορούν τα arrays που αγγίζει το scalar SCoP. Δεν είναι misses,
traffic ή πρόβλεψη κύκλων. Δεν περιλαμβάνουν code/stack ούτε επιπλέον προσβάσεις
που μπορεί αργότερα να εισαγάγει ο RVV generator, π.χ. bias μέσα στο kernel.

Η χρήση του upstream footprint είναι ξεχωριστή πιθανή υλοποίηση. Στη νέα μικρή
δοκιμή `O[x] += I[2*x+r]*W[r]`, x=8 και r=3, οι πραγματικές μοναδικές FP32
προσβάσεις είναι 112 bytes. Η upstream ανάλυση με r non-tileable δίνει 68,
ενώ με r_tile=3 ως πλήρη παράγοντα δίνει 140 (συντηρητικό στο συγκεκριμένο case).
Το μικρό GEMM δίνει ακριβώς 104 bytes. Αποτελέσματα/τύποι/logs υπάρχουν στο
`runs/upstream_footprint_checks/`. Αυτή η δοκιμή δεν αποδεικνύει το μοντέλο για
όλα τα kernels. Το ενεργό frontend συνεχίζει να χρησιμοποιεί `byte_boxes`.

## 2. `frontend.py`: τι ζητάμε από τον TileMind

Η `read_schedule` διαβάζει από το Pluto debug log το αρχικό schedule κάθε
statement και την εξωτερική tilable band. Από το τελικό schedule και το
`#pragma vector always` στο C εντοπίζει τον υποψήφιο vector άξονα. Οι scalar
schedule coordinates δεν παίρνουν τιμή στο `tile.sizes`.

Η υλοποίηση υποστηρίζει permutations των αρχικών loops, μία κοινή band και
matching loop names/domains στα fused statements. Skewed/σύνθετες συντεταγμένες
ή πολλές bands απορρίπτονται. Το `flow.py` ελέγχει ξανά τον vector άξονα μετά
την τελική κλήση Pluto.

Η `prepare` συνδυάζει το schedule και τα footprints σε `model.json`. Το αρχείο
καταγράφει original axis names, ranges, shapes, footprints, budget, VLEN/LMUL,
policy, hashes των εισόδων και του frontend. Τα solver names είναι `d0_b0`,
`d1_b0`, ... με τη σειρά της band· η αντιστοίχιση παραμένει στο μοντέλο.
Το `untiled_extents` καταγράφει τους εκτός-band άξονες: δεν έχουν solver
variables, αλλά συνεισφέρουν πλήρη extents στο footprint.
Πλέον προηγείται αυτόματα η κανονικοποίηση και η upstream ανάλυση. Η έκδοση
του μοντέλου είναι 2 και καταγράφεται hash του `normalized_input.c`.

Η `parameters` γράφει το `ilp_params.py`:

- `L1_size = budget_bytes`: χρησιμοποιούμε την αριθμητική υποδοχή ως LLC budget.
- `read_only_constraint`: κοινό byte footprint όλων των arrays.
- `read_write_constraint = None`: δεν ενεργοποιείται ξεχωριστός L2 περιορισμός.
- Omit array-role declarations και κενό column-major metadata, ώστε να μην
  αλλάξει ο upstream solver τη στρατηγική ή την objective.
- Όλα τα `T_* = 1.0`: κανονικοποίηση, χωρίς host/Ara latency ισχυρισμούς.
- Objective: γινόμενο του πλήθους tiles των αξόνων. Η έκφραση δεν έχει παρενθέσεις,
  επειδή ο συγκεκριμένος upstream solver τις αφαιρεί πριν την αποτίμηση.

Οι περιορισμοί αποκλεισμού προστίθενται στο footprint με ποινή `budget+1` όταν
παραβιάζονται. Έτσι απορρίπτονται από τον υπάρχοντα numeric capacity constraint,
χωρίς patch. Υπάρχει και block-specific constraint ώστε να μη χρειάζεται ο
upstream term-filter να αναλύει τις δικές μας boolean εκφράσεις.

## 3. Οι ρητές επιλογές της πρώτης έκδοσης

- Default LLC: ολόκληρα τα 2 MiB, reserve fraction 0, άρα 2.097.152 bytes.
  Το παλιό 1/8 ήταν δικό μας προαιρετικό περιθώριο, όχι απαίτηση του Ara ή του
  εργαλείου. Παραμένει διαθέσιμο μόνο ως ρητή επιλογή. Δεν υπάρχουν lines/sets.
- Default vector policy `minimum`: T >= min(extent,VLMAX). Είναι δική μας
  πολιτική απόδοσης, όχι απαίτηση RVV ορθότητας. `none` αφαιρεί τον περιορισμό.
  `multiple` επιτρέπει πολλαπλάσια VLMAX ή ολόκληρο τον άξονα. Τελικές ουρές
  παραμένουν επιτρεπτές. VLMAX = VLEN_bits*LMUL/32.
- `--keep-whole`: ονομασμένοι άξονες της band παίρνουν ολόκληρο το extent.
  Χρησιμεύει π.χ. όταν ο RVV generator δεν υποστηρίζει reduction tiling.
  Εκτός band τα loops ήδη μετριούνται ολόκληρα.
- Μόνο upstream διαιρέτες. Το `768` για extent `1088` δεν προστίθεται.
- Objective: μόνο πλήθος tiles. Δεν ανακτήθηκε η χαμένη traffic heuristic.
  Ισοπαλίες επιτρέπονται· δεν προσφέρεται εγγύηση μοναδικής επιλογής.

Η `reference_optimum` απαριθμεί την ίδια οικογένεια για διαγνωστικό έλεγχο του
solver και για έγκαιρο infeasible. Δεν επιλέγει τα τελικά tiles. Το default
όριο είναι 100.000 συνδυασμοί, επειδή και ο upstream solver κατασκευάζει το
καρτεσιανό γινόμενο. Αν ξεπεραστεί, η προετοιμασία σταματά ρητά.

## 4. `solve.py`: πού γίνεται η επιλογή

Ελέγχει ότι το config αντιστοιχεί στο μοντέλο και τα upstream scripts έχουν τα
pinned hashes. Καλεί τον αυθεντικό solver από το run directory με `runpy`.
Αυτό εξασφαλίζει ότι εισάγεται το δικό μας config αντί του upstream example.
Υπάρχουν timeout και όριο μνήμης 2 GiB.

Αποθηκεύει command/log και απαιτεί ακριβώς ένα Optimal block, χωρίς diagnostics
σφάλματος/fallback. Ελέγχει ξανά τα επιλεγμένα μεγέθη ως διαιρέτες, το byte
budget, τις policies και την objective απέναντι στη διαγνωστική απαρίθμηση.
Μόνο τότε γράφει `result.json` και `tile.sizes` με τη σειρά της band.

Η upstream ένδειξη «cycles» δεν χρησιμοποιείται ως χρόνος. Το result δηλώνει
ξεχωριστά ότι δεν παρήγαγε tiled C και δεν επικύρωσε RVV ή board execution.

## 5. `flow.py`: εφαρμογή μόνο στην band του τελικού input

Είσοδος είναι είτε το αρχικό C (`--input`) είτε ένας σωζόμενος φάκελος probe
(`--probe-dir`). Το `prepare_probe` του frontend επιλέγει αυτόματα το retained
C και το δικό του `band_probe` log/output και ελέγχει ότι το band probe ανέλυσε
ακριβώς αυτό το C. Το μοντέλο έχει μεταβλητές μόνο για την επιλεγμένη band.
Η αντιστοίχιση generated/original axes αποθηκεύεται στο `model.json`.

Μετά την επίλυση, το `flow.py` δίνει το ίδιο C και τα ίδια band-probe flags
στο stock Pluto, με το επιλεγμένο `tile.sizes`. Χρησιμοποιεί `--nointratileopt`
στην τελική κλήση, επειδή η σειρά έχει ήδη επιλεγεί από το full-extent probe.
Απαιτεί ίδιο αρχικό schedule/band, σωστές συντεταγμένες `axis/size` για κάθε
άξονα της band, ίδια σειρά point coordinates και ίδιο marked vector axis.
Οι εκτός-band άξονες παραμένουν ολόκληροι. Δεν υπάρχει patch ή χειροκίνητη
παραγωγή tiled C. Το RVV script είναι επόμενο, χωριστό στάδιο.

Μία πλήρης δοκιμή NHWC βρίσκεται στο `runs/band_only_flow/nhwc_s2/`:
band `(oj,oi,r)`, τρία sizes `(7,7,1)`, πλήρη `(s,c,k)=(3,256,512)`,
footprint 1.872.896 bytes και budget 2.097.152. Πέρασαν η επίλυση Optimal,
ο έλεγχος εφαρμογής των sizes και ο υπάρχων αριθμητικός checker του τελικού C
στον host. Δεν έγινε RVV/Spike ή board execution. Ένας στοχευμένος regression
έλεγχος καλύπτει τη συνεισφορά των εκτός-band αξόνων στο footprint.

## 6. `matrix.py`: επιλογή και pruning VLEN/LMUL

Το `flow.py --matrix` αναλύει μία φορά την είσοδο, εκτελεί μία φορά τον upstream
solver με ουδέτερη vector policy και κρατά το upstream `valid_tiles` από το
dictionary που επιστρέφει το `runpy`. Το `solve.py --export-candidates` γράφει
αυτά τα domains και όλους τους συνδυασμούς που περνούν τον κοινό δικό μας
capacity/policy filter (`frontend.feasible_candidates`). Δεν πρόκειται για
upstream API πολλαπλών λύσεων ούτε για patch.

Το `matrix.select` εξετάζει VLEN 256..8192 στα έξι συμφωνημένα μεγέθη και LMUL
1,2,4,8. Κατατάσσει τους υποψηφίους κατά μέσο ενεργό μήκος `T/ceil(T/VLMAX)`,
tile count, vector tile και deterministic σειρά λοιπών sizes. Κατόπιν κάνει
prune τα μεγαλύτερα LMUL που δεν προσφέρουν μεγαλύτερο ενεργό μήκος από κάποιο
μικρότερο επιλεγμένο grouping στο ίδιο VLEN. Καταγράφει χωριστά τη χρήση
χωρητικότητας του group· δεν χρησιμοποιεί τον αριθμό lanes ή συνολικό VRF
occupancy ως αυτό το μέτρο. Το register budget του unrolling παραμένει στο RVV script.

Το `matrix.generate` παράγει stock Pluto scalar C ανά διαφορετικό tiling και
ένα ξεχωριστό `variants/v<VLEN>_m<LMUL>` με C/sizes/metadata ανά επιλεγμένο ζεύγος.
Ίδια tilings μοιράζονται μία παραγωγή Pluto και αντιγράφονται ως ίδια C.
Δεν παράγεται κώδικας για τα skipped ζεύγη. Όλες οι αποφάσεις βρίσκονται στο
root `result.json`, ώστε το μελλοντικό RVV στάδιο να καταναλώνει μόνο τα selected.

Η πραγματική δοκιμή FC1 είναι στο `runs/fc1_vlen_lmul_matrix_2026-11-10/`:
744 εφικτοί συνδυασμοί, 21 selected / 3 skipped, κοινά tiles `(32,512,512)`.
Ένας host checker στο μοναδικό scalar C πέρασε για 16.384 outputs. Δεν έγινε
RVV/Spike/board. Δύο μικροί στοχευμένοι έλεγχοι βρίσκονται στο `test_matrix.py`.

## 7. Προηγούμενοι έλεγχοι και εκκρεμότητες

Οι έλεγχοι εκτελούνται από το project root:

```sh
~/.venvs/tilemind/bin/python -B -m unittest discover \
  -s tools/tilemind -p 'test_*.py' -v
```

Περιλαμβάνουν σύγκριση stride-2 footprints με όλες τις πραγματικές προσβάσεις
μικρών tiles, συνένωση fused arrays, συντηρητική περίπτωση διαφορετικών affine
maps, config policies, απόρριψη unsupported/infeasible περιπτώσεων και μία μικρή
πραγματική επίλυση με τον αμετάβλητο upstream solver.

Η έκδοση με input parser περιλαμβάνει επιπλέον έλεγχο ότι ο αυθεντικός frontend
διαβάζει πλέον 1088, idempotence της κανονικοποίησης και ίδιο αριθμητικό έλεγχο
στο αρχικό/κανονικοποιημένο C. Τα logs και η προετοιμασία από τα σωζόμενα FLAT
dInput, FC1, NHWC stride-2 και fused Pluto artifacts καταγράφονται στο
`runs/parser_checks/validation.json`, μαζί με το `unit-tests.log`.
Στα παλιότερα parser checks δεν εκτελέστηκαν νέες επιλύσεις των μεγάλων kernels
ή τελική παραγωγή C με tiles του TileMind, RVV/Spike ή board.
Το παλιό patch-based demo παραμένει μόνο στο /tmp.

Η παραπάνω νέα δοκιμή καλύπτει τη μεταφορά του schedule, την εφαρμογή των sizes
και τον τελικό vector άξονα για το NHWC case. Δεν γενικεύεται σε όλα τα kernels
ούτε επικυρώνει τους αντίστοιχους RVV generators.

Οι έλεγχοι της νέας φάσης βρίσκονται στο `runs/retained_code_checks/` και στο
`test_probe.py`: διατήρηση pragma, literal bounds, αρχικοποιήσεις εκτός SCoP,
απόρριψη μη σταθερών bounds, πραγματικό stock Pluto full-extent probe και
native αριθμητικός έλεγχος πριν/μετά τον parser και μετά από νέο Pluto pass.
Πέρασαν 21 tests. Στα τέσσερα πραγματικά cases παράχθηκαν επίσης parameters από
τον διατηρούμενο κώδικα και πέρασαν native checks αρχικού/κανονικοποιημένου C.
Δεν εκτελέστηκε ο solver για αυτά τα τέσσερα νέα models ή RVV/Spike/board.

Η επανανακάλυψη της band έχει πρακτική σημασία: στο NHWC ο vector άξονας k
μένει ολόκληρος κάτω από την εξωτερική band `(oj,oi,r)`. Η διαγνωστική optimum
του πλήθους tiles με το παλιό budget 7/8 ήταν 21, ενώ για την αρχική σειρά ήταν 4. Η μετακίνηση για
vectorization μπορεί να περιορίσει το cache tiling· δεν είναι απόδειξη καλύτερης
ή χειρότερης πραγματικής ταχύτητας. Το τρέχον μοντέλο δεν κάνει κοινή αναζήτηση
loop order και cache tiles.
