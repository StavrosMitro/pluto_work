# Tile sizes με TileMind (χωρίς patches)

**2026-11-14, FC1:** νέο πλήρες forward/dWeights flow, vector tile512 από το εφικτό pool και15 επιλέξιμα VLEN/LMUL profiles ανά pass.
Το υπάρχον FC `unroll.py` επεκτάθηκε σε maximal row×SIMD-strip blocks με double buffering.
110 physical sources,132 architecture entries: όλες host/Spike PASS, δύο datasets και πλήρη outputs, όλα FPGA-ABI compiled.
Δεν έγινε FPGA εκτέλεση. [Report](../fc/minivggnet/fc1/TILEMIND.md).

**Τρέχουσα οργάνωση:**128 kernels αποδεδειγμένα κοινά για VLEN256–8192,
με φακέλους χωρίς `vXXX`, και4.446 dependent folders με αρχικό όνομα.
Διαγράφηκαν170 αντίγραφα κοινών kernels χωρίς αλλαγή RVV C. Πρόσθετα20
Spike checks με το ίδιο binary/kernel πέρασαν έωςVLEN4096. Ο Spike δεν
υποστηρίζει8192. Η συμβατότητα8192 των κοινών kernels ελέγχθηκε στατικά.
Εκκρεμεί διευκρίνιση αν το «agnostic σε όλες τις αρχιτεκτονικές» παρακάμπτει
τον αρχικό χρήσιμο-LMUL κανόνα· δεν δημιουργήθηκε FPGA run plan.

**Νέα παραγωγή μετά τις διευκρινίσεις:**4.744 maximal multi-axis/SIMD-strip
variants από18 MiniVGG cases, με αμετάβλητα cache tiles. Όλα compiled στον
coroni και69 full-output native/Spike δείγματα πέρασαν. Δεν εφαρμόστηκαν
minimum-register/coverage thresholds ή το runtime pass-count φίλτρο στην
παραγωγή. [Report](../conv/minivggnet/_shared/tilemind_suite/README.md) και
[clickable index](../results/tilemind/minivgg_conv1_1_conv2_1_n32/INDEX.md).

**Προηγούμενη εντολή:** διαγράφηκαν όλα τα generated unrolls του τελευταίου
conv1_1/conv2_1 flow, τοπικά και στον coroni, μαζί με τα παράγωγα RVV builds
και reports. Τα παρακάτω RVV counts/results είναι ιστορικά. Παραμένουν τα
scripts και τα 18 scalar tilings/checks. Το υπάρχον unroll script αλλάζει
έναν output άξονα· blocking σε πολλούς άξονες δεν υλοποιήθηκε ακόμη.

**2026-11-11:** ολοκληρώθηκαν 18 MiniVGGNet convolution cases (conv1_1/conv2_1,
forward/dInput/dWeights, NCHW/FLAT/NHWC, N=32), με tiled scalar C και νέα RVV
unroll scripts. 2.143 variants / 1.330 διαφορετικά sources, compilation και
στον coroni με 20 workers, full-output scalar checks 18/18 και representative
native/Spike checks 18/18. Δεν έγινε board run ή επιλογή ταχύτερου U με κύκλους.
[Report](../conv/minivggnet/_shared/tilemind_suite/README.md) ·
[Αρχεία](../results/tilemind/minivgg_conv1_1_conv2_1_n32/INDEX.md).
Η αναφορά παρακάτω ότι δεν έγινε RVV/Spike αφορά την παλιότερη εκτέλεση NHWC S2.

Χάρτης αρχείων: [tss/tilemind/](../tools/tilemind/README.md). Αξιολόγηση: 2026-11-09. Οργάνωση αρχείων: 2026-11-10.
Το αυθεντικό repository εγκαταστάθηκε στο `~/TileMind`, στο commit `29eccd85ad47751124593f07d158099d15c035a4`, χωρίς patches.
Ολόκληρο το παλιό demo, μαζί με `run.py`, `tilemind.patch`, patched solver copies και logs, μεταφέρθηκε στο
`/tmp/tilemind_patches_2026-11-10_tjfcrflj/demo_tilemind_dinput/`. Η μεταφορά ελέγχθηκε με hashes.
Τα runs χωρίς patch υπήρχαν μόνο στο scratchpad: `s2_flow.py`, `s2_dinput.py`, `review_model.py`. **Χάθηκαν με την επανεκκίνηση της 2026-11-10.** Τα αποτελέσματά τους σώζονται μόνο σε αυτό το αρχείο και στο memory.
Το ιστορικό `run.py` εφαρμόζει 2 patches· δεν αποτελεί τον νέο adapter.
Ο νέος adapter χωρίς patches υλοποιήθηκε στο `tools/tilemind{kernel.py,frontend.py,solve.py}`.
Το `input_parser.py` κανονικοποιεί αντίγραφο του δικού μας C και καλεί τις αυθεντικές
TileMind συναρτήσεις loop/access analysis, χωρίς host probes ή αλλαγές upstream.
Υποστηρίζει ορθογώνια affine kernels, permutation schedules και μία fused band,
με συντηρητικά byte footprints και objective πλήθους tiles. Δεν ανακτά τη χαμένη traffic heuristic.
Επεξήγηση: [CODEBASE.md](../tools/tilemind/CODEBASE.md).
Το νέο `flow.py` συνδέει retained C → πραγματική Pluto band από log → TileMind
με μεταβλητές μόνο για την band → stock Pluto με τα ίδια input/flags.
Οι εκτός-band άξονες συνεισφέρουν πλήρη extents στο LLC footprint.
Στο `runs/band_only_flow/nhwc_s2/` πέρασε μία πλήρης δοκιμή: `(oj,oi,r)=(7,7,1)`,
ολόκληρα `(s,c,k)=(3,256,512)`, footprint 1.872.896/2.097.152 bytes,
Optimal, επαλήθευση εφαρμογής των sizes/vector axis και αριθμητικός host checker.
Δεν έγινε RVV/Spike/board· οι παλιότεροι πίνακες παρακάτω είναι ιστορικά στοιχεία.
Νέα πρώτη φάση: `probe.py` με `--tile --identity --intratileopt --prevector` και πλήρη extents.
Κρατά `scheduled.c` και normalized C με το vector pragma και επιλυμένα lbv/ubv.
Η band ξαναβρίσκεται στη νέα σειρά. Το identity δεν παρέχει automatic max fusion.
Η προεπιλογή του byte budget άλλαξε σε ολόκληρη την LLC (2.097.152 bytes για 2 MiB),
με reserve fraction 0. Το προηγούμενο 7/8 παραμένει μόνο στα ιστορικά runs/ως ρητή επιλογή.
Δοκιμή upstream footprint χωρίς patch: μικρό conv 68 bytes όταν αγνοείται το untiled reduction,
140 με πλήρη reduction παράγοντα, έναντι 112 πραγματικών bytes· μικρό GEMM 104/104.
Η επαναχρησιμοποίηση αυτών των τύπων χρειάζεται επιπλέον έλεγχο· δεν έχει γίνει switch από το δικό μας footprint.
Απόφαση χρήστη: κανένα patch σε Pluto/TileMind. Pluto με `--maxfuse` για scheduling/fusion· χωριστά τελικά nests σε χωριστά αρχεία.

## Προέλευση

- **Upstream TileMind**, αμετάβλητο (ίδιο sha256):
  - παράγει τους υποψηφίους, μόνο διαιρέτες·
  - αποτιμά τους περιορισμούς και αποκλείει όσους συνδυασμούς τους παραβιάζουν·
  - αποτιμά την objective ανά συνδυασμό και λύνει με CBC.
- **Δικό μας:** footprints, budget, πολιτική vector, objective κίνησης, απαρίθμηση. «Χωρίς patch» δεν σημαίνει «χωρίς
  δικό μας μοντέλο».
- **Generated:** `ilp_params.py`, `tile.sizes`. Το `out.c` παράγεται από stock Pluto.

## Τι έχει ελεγχθεί

| Πείραμα | Solver = απαρίθμηση | Tiled C στον host | RVV/Spike | Board |
|---|---|---|---|---|
| dInput FLAT demo | ναι | 3 PASS | όχι | όχι |
| FC1 forward | 1 run | — | όχι | όχι |
| ResNet-18 stride-2 forward | 28/28 Optimal | **8** PASS | όχι | όχι |
| dInput layer4.0.conv1 (scatter) | 14 runs Optimal | 10 PASS | όχι | όχι |

Στο dInput layer4.0.conv1 οι σειρές `n,oj,oi,c,k,r,s` και `c,k,n,oj,oi,r,s` δεν έτρεξαν.

## Γνωστά όρια

- **Ροή χωρίς τίποτα δικό μας δεν δουλεύει στα kernels μας** (έλεγχος 2026-11-09):
  - **stock Pluto `--determine-tile-size`:**
    - κρασάρει (`Aborted`) στο conv του layer4.0.conv1 και στο dInput FLAT·
    - στο FC1 διαλέγει `j=1024`, δηλαδή βάρη 2 MiB, όσο όλη η LLC.
  - **TileMind χωρίς config:**
    - διαβάζει την cache του host μέσω `lscpu`·
    - το frontend του δεν διάβασε το conv·
    - το μοντέλο του είναι L1/L2 ανά ρόλο πίνακα.

- **Περιορισμένη οικογένεια μεγεθών:** χωρίς patch εξετάζονται μόνο διαιρέτες, σε κάθε άξονα. Το 768 στο 1088 δεν
  εξετάζεται ποτέ. Η ανάγκη επέκτασης κρίνεται ανά kernel με απαρίθμηση σε επεκταμένη οικογένεια, όχι με το αν το μήκος
  είναι δύναμη του 2. Στα 4 cases του `review_model.py` η επέκταση άλλαξε μόνο το πλήθος tiles, όχι την κίνηση στο μοντέλο.
- **Πολιτική vector:**
  - Α (`T ≥ VLMAX`): πρόταση ως hard constraint.
  - Β (πολλαπλάσιο του VLMAX ή ολόκληρο): πρόταση ως προτίμηση μετά την κίνηση.
  - Καμία από τις δύο δεν είναι απαίτηση ορθότητας.
- **Objective κίνησης:**
  - Είναι δική μας heuristic, και τα MiB που δίνει είναι εκτιμήσεις.
  - Το «κίνηση + tiles» είναι σταθμισμένο άθροισμα, όχι αυστηρό tie-break.
  - Οι πρώτες εκδοχές (dInput demo → `8,32,1088,16`, FC) είχαν λάθος για τα tile loops μίας επανάληψης. Με το
    διορθωμένο μοντέλο το dInput demo δίνει `4,32,1088,32`.
- **RVV generator:** το `pluto2rvv.py` απορρίπτει το `512,7,7,1` (γρ. 97) και αρχικοποιεί από το bias (γρ. 157). Αν κοπεί
  reduction χρειάζεται χειρισμός partial sums.

## Έρευνα για εργαλείο χωρίς patch και χωρίς frontend (2026-11-09)

- Δεν βρέθηκε έτοιμο εργαλείο που να διαβάζει τα kernels μας (conv και GEMM) με μέγεθος LLC και να δίνει tile sizes.
- **Polly (μέσα στο clang 14 του Ubuntu, `-mllvm -polly`, χωρίς plugin):**
  - Δουλεύει χωρίς patch και χωρίς frontend, αλλά **μόνο για GEMM** (FC1).
  - Default ρύθμιση: Kc = 512 και ολόκληρα τα i, p.
  - Το Kc εξαρτάται από την «L1» που θα του δοθεί: 96 (8 KiB), 384 (32 KiB), 128 (32 KiB με vreg 1024), ολόκληρο το j
    (L1 = LLC). Στο Ara η L1 δεν συμμετέχει στις vector προσβάσεις, οπότε η παράμετρος είναι αυθαίρετη.
- MLIR `affine-loop-tile` (`cache-size`): θέλει μετατροπή C→MLIR (Polygeist), το μοντέλο του είναι χονδρικό (ν-οστή ρίζα
  της υπέρβασης) και δεν ξέρει για vectors.
- Ερευνητικά μοντέλα: δεν επιβεβαιώθηκε δημόσιος κώδικας. Autotuners: θέλουν μετρήσεις στο board μέσα στον βρόχο.

## Τι μένει, με αυτή τη σειρά

1. Εξέταση και δοκιμή της νέας περιορισμένης υλοποίησης:
   - μεταφορά/επαλήθευση schedule μεταξύ των δύο κλήσεων Pluto και τελικού vector άξονα·
   - η σύνθετη traffic/lexicographic objective παραμένει μελλοντική επιλογή, όχι μέρος του νέου κώδικα·
   - διαγνωστική απαρίθμηση σε επεκταμένη οικογένεια μόνο αν χρειαστεί.
2. Διατήρηση των upstream διαιρετών χωρίς patch. Η διευρυμένη απαρίθμηση χρησιμεύει μόνο ως διαγνωστική σύγκριση.
3. FC1 από άκρη σε άκρη (Pluto, `unroll.py`, Spike) και σύγκριση με stock και v3.1 στο board (χρήστης).
4. `pluto2rvv.py`:
   - partial sums όταν κόβεται reduction·
   - άλλα shapes, χωρικά tiles, 1×1.
5. Τα lines/set μένουν εκτός θέματος (απόφαση χρήστη 2026-11-09).
