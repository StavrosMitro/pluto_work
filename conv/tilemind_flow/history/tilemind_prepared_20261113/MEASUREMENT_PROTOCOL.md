# Πρωτόκολλο προετοιμασμένων μετρήσεων — 2026-11-13

> Ιστορικό snapshot της προετοιμασίας με έως4 kernels ανά binary. Η νεότερη
> απόφαση είναι ένας kernel ανά executable και επαναμέτρηση των παλιών θέσεων2–3–4.
> Δείτε το [ισχύον αναλυτικό πρωτόκολλο14/11](../../docs/conv/FAIR_MEASUREMENTS.md).

Η παράδοση αφορά προετοιμασία εκτός FPGA. Δεν έγινε programming, reset, loading ή εκτέλεση στο board. Τα `fpga_executed=false` και `fpga_pass=false` παραμένουν στα manifests. Το ότι έγινε link δεν αποτελεί hardware PASS.

## Περιπτώσεις και ουρές

| Suite | Layers | Περιπτώσεις | Εκτελέσεις kernels | Binaries |
|---|---|---:|---:|---:|
| [Νέα](README.md) | conv1_1, conv2_1 | 18 | 3808 | 982 |
| [Παλιοί νικητές, κοινό total](../tilemind_prepared_20261113_baselines/README.md) | conv1_2, conv2_2 | 18 | 72 | 72 |

Κάθε layer έχει FLAT/NCHW/NHWC × forward/dInput/dWeights, FP32, logical batch32. Μόνο `L4_V512`, `L2_V1024`, `L4_V2048`, `L2_V4096`.

Στη νέα ουρά περιλαμβάνονται3804 εγγραφές του έτοιμου pool και4 εγγραφές του μειωμένου unroll από το spill pilot. Το αρχικό unroll διατηρείται για σύγκριση. Δεν εφαρμόστηκε φίλτρο75% κάλυψης ή ελάχιστων28 registers. Οι εγγραφές/LMUL/VLEN αντιγράφονται από το υπάρχον `run_plan.json`· δεν γίνεται νέα επιλογή tiling ή unroll στον driver. Το ίδιο VLEN-agnostic source μπορεί να έχει εγγραφή σε διαφορετικό bitstream: αυτές είναι διαφορετικές αρχιτεκτονικές μετρήσεις.

Τα `images.json` και `runs.csv` αποτελούν την πλήρη ουρά. Κάθε ID εμφανίζεται σε ένα μόνο προγραμματισμένο binary του suite. Τυχόν `custom_*` selections χρησιμοποιούνται αντί της αρχικής ομαδοποίησης, χωρίς να προστεθούν δεύτερη φορά τα ίδια IDs. Τα IDs χρειάζονται πάντα και το όνομα suite.

## Τι χρεώνεται στο total

Το διάστημα είναι ένα ενιαίο fenced cycle interval:

```c
begin = cycles();
prepare();
run_case();
dense_output();
elapsed = cycles() - begin;
```

Η `cycles()` εκτελεί `fence` πριν από την ανάγνωση του CSR cycle. Δεν υπάρχουν εσωτερικά component timers στον κοινό driver.

| Pass | Είσοδοι στο όριο του layer | Μέσα στο total | Έξοδος |
|---|---|---|---|
| Forward | Dense activations, native weights, bias | Zero/padding, convolution, FLAT compaction όπου απαιτείται | Dense Y |
| dInput | Dense dO, αρχικά forward weights | Zero/padding, rotation180° και transpose καναλιών μία φορά ανά batch, convolution, FLAT compaction όπου απαιτείται | Dense dX |
| dWeights | Dense activations και dO | Zero/padding, επιπλέον FLAT dO packing/zero guard, kernel· επιπλέον im2col/GEMM packing/combine μόνο στις αντίστοιχες παλιές εκδόσεις | Native-layout dW |

Στα NCHW/NHWC dWeights το dO αρχικοποιείται απευθείας στο native buffer: δεν προστίθεται τεχνητό αντίγραφο για να μοιάζει με το FLAT. Το FLAT forward/dInput χρησιμοποιεί ξεχωριστό dense buffer και vectorized row compaction. Δεν χρησιμοποιεί την πειραματική split-store έκδοση με τα καταγεγραμμένα timeouts. Τα NCHW/NHWC παράγουν απευθείας dense output, εκτός από την αναγκαία εξαγωγή του παλιού N1 adapter.

Για τους παλιούς forward kernels N1, ένα total καλύπτει32 πραγματικές κλήσεις και32 προετοιμασίες/εξαγωγές εικόνας. Δεν υπολογίζεται ως32×ιστορικός χρόνος. Το κόστος του adapter χρεώνεται και επισημαίνεται· δεν ισοδυναμεί με εγγενές N32 register/cache blocking.

Η αρχικοποίηση του dataset και των αρχικών βαρών, το poison για validation, ο έλεγχος reference και τα logs γίνονται εκτός του total, ξανά πριν από κάθε kernel. Το padding, η δημιουργία των rotated weights και η παραγωγή dense output παραμένουν μέσα, όπως ζητήθηκε. Δεν γίνεται ReLU/pooling ή μετατροπή layout μεταξύ layers. Άρα τα totals αφορούν αυτά τα όρια layer, όχι ολόκληρο δίκτυο.

## Layouts και διαστάσεις

| Layout | Activations/dense output | Forward weights / dW | Prepared dInput weights |
|---|---|---|---|
| NCHW | NCHW | KCRS | CKRS ως προς τα αρχικά C/K, rotated180° |
| FLAT | NC με flattened padded stream εσωτερικά· dense NCHW στην έξοδο | KCRS | CKRS ως προς τα αρχικά C/K, rotated180° |
| NHWC | NHWC | RSCK | RSKC ως προς τα αρχικά C/K, rotated180° |

Για NHWC: `Wback[r][s][k_orig][c_orig] = Wfwd[2-r][2-s][c_orig][k_orig]`. Οι παλιοί NHWC forward winners προέρχονται από full-block NCHWc όπου block=C=K: οι επιπλέον singleton διαστάσεις διατηρούν τα ίδια φυσικά bytes. Αυτό δεν γενικεύεται σε κάθε NCHWc block.

| Layer | N | C | K | H=W | Kernel / stride / padding |
|---|---:|---:|---:|---:|---|
| conv1_1 | 32 | 3 | 32 | 32 | 3×3 /1 /1 |
| conv2_1 | 32 | 32 | 64 | 16 | 3×3 /1 /1 |
| conv1_2 | 32 | 32 | 32 | 32 | 3×3 /1 /1 |
| conv2_2 | 32 | 64 | 64 | 16 | 3×3 /1 /1 |

Οι διαφορετικές διαστάσεις/layers έχουν διαφορετικό έργο. Οι ακατέργαστοι κύκλοι μεταξύ layers δεν απομονώνουν την επίδραση του tiling. Οι παλιοί νικητές επαναπροετοιμάζονται για κοινό πρωτόκολλο· οι ιστορικοί χρόνοι τους δεν εισάγονται ως νέα totals.

## Dataset, έλεγχοι και build

Κάθε προγραμματισμένη εκτέλεση έχει ένα deterministic dataset, χωρίς επαναλήψεις στον driver. Activations/dO: `(n*3+c*5+y*7+x*2+dataset*3)%11-5`. Αρχικά weights: `(k*3+c*5+r*7+s*11+dataset)%13-6`. Bias forward: `k%3-1`. Χρησιμοποιείται dataset0 σε όλους.

Για κάθε μία από τις36 περιπτώσεις δημιουργήθηκε dense reference από τη μαθηματική πράξη με τα αρχικά tensors. Διασταυρώθηκε byte προς byte με ανεξάρτητο υπάρχον scalar/adjoint checker. Το expected vector ενσωματώνεται στο binary. Μετά το total ελέγχονται όλα τα dense outputs με ακριβή ισότητα στο συγκεκριμένο ακέραιο dataset.

Στη νέα suite έγιναν72 host και72 Spike εκτελέσεις:4 επιλεγμένοι kernels ανά περίπτωση, Spike στο V512. Δεν δοκιμάστηκαν αριθμητικά και οι3808 εγγραφές. Στα παλιά baselines έγιναν72 Spike εκτελέσεις, καλύπτοντας και τις72 επιλεγμένες εγγραφές και τα τέσσερα VLEN. Όλα PASS. Δεν έγινε Verilator ή FPGA test σε αυτή την προετοιμασία.

Η επιλογή driver και build βασίστηκε στον FPGA-passed `conv/flat_correction/four_v2048/driver_four.c`. Οι νέοι drivers είναι προσαρμογές του, όχι ήδη μετρημένοι drivers. Το παλιό αποτυχημένο generic harness `conv/tilemind_board_20261112` παραμένει ανέπαφο και δεν επαναχρησιμοποιείται.

FPGA flags: `-O3 -fno-fast-math -ffp-contract=off`, `-march=rv64imafc_zve64f`, `-mabi=lp64`, με το fpga16 runtime/resource library της περασμένης έκδοσης. Spike: άλλο executable με `rv64gcv_zfh_zvfh`/`lp64d` και Spike runtime. Το Spike PASS δεν αποδεικνύει λειτουργία του FPGA binary.

Compiler SHA256: `f17666f0af4503d08c1426bf2f368b3f53a696d04e2524f1792f102fc91b5e03`. Τα manifests καταγράφουν source/driver/image/runtime hashes, flags και διευθύνσεις συμβόλων. Τα `SOURCE_HASHES.json` συμπληρώνουν το snapshot των δικών μας scripts και των παλιών adapters. Δεν τροποποιήθηκε upstream Pluto ή TileMind.

## Τι μένει στον χειριστή του FPGA

Το software ξαναρχικοποιεί κάθε kernel με την ίδια ακολουθία. Δεν ισχυριζόμαστε ότι αυτό δίνει cold LLC ή απολύτως ίδια hardware κατάσταση: δεν προστέθηκε cache flush/reset ανά kernel. Τα έως4 kernels μοιράζονται ένα executable και η θέση τους μπορεί να επηρεάζει την αρχική κατάσταση. Η πολιτική PL/reset/loading/verification και επαναλήψεων χρειάζεται να παραμείνει σταθερή μεταξύ suites και να καταγραφεί από τον χειριστή.

Πριν από μαζική μέτρηση χρειάζεται hardware επιβεβαίωση του νέου driver για κάθε pass/layout και έλεγχος επίδρασης της θέσης μέσα στην τετράδα, π.χ. ίδια IDs σε αντίστροφη σειρά. Δεν δηλώνεται ότι έγινε αυτός ο έλεγχος. Τα binaries και η δυνατότητα επιλογής1–4 kernels είναι έτοιμα.

Για κάθε αποτέλεσμα χρειάζονται suite/group/ID/kernel index, bitstream, binary hash, BEGIN/RESULT/CHECK logs και κατάσταση PASS/αριθμητικό FAIL/timeout/trap. Timeout ολόκληρου executable δεν αποδεικνύει στάση μέσα στον convolution kernel: μπορεί να αφορά initialization, padding, rotation, compaction ή validation. Χωρίς PC/πρόοδο δεν καταγράφεται εικασία ως αιτία.
