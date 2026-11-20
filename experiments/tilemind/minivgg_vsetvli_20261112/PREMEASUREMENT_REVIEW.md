# Έλεγχος πριν τις μετρήσεις — 12 Νοεμβρίου 2026

Νέα χωριστή παραγωγή για conv1_1/conv2_1, N=32, FP32, NCHW/FLAT/NHWC,
forward/dInput/dWeights. Bitstreams: L4_V512, L2_V1024, L4_V2048, L2_V4096.
Δεν εκτελέστηκε τίποτα στο board ή στον Verilator σε αυτό το βήμα.

Νεότερη διόρθωση: [40 kernels πλέον με compact slides](COMPACT_SLIDES.md).
Οι 50 αρχικοί έλεγχοι παρακάτω αφορούν την προηγούμενη αναγέννηση·
το ενεργό σύνολο έχει πλέον 58 native και 58 Spike checks μετά την αντικατάσταση.

## Τι επαληθεύτηκε

- 18 περιπτώσεις, 2914 αρχιτεκτονικές καταχωρίσεις,
  2812 folders, 2507 διαφορετικά RVV C sources.
  Αυτά είναι στοιχεία παραγωγής, όχι αριθμός τελικών board runs.
- Μεταγλώττιση όλων των διαφορετικών RVV sources στον coroni με LLVM και RVV flags
  καταγεγραμμένα στα validation/result.json και compile_context.json.
- 50 native μοντέλα έναντι ανεξάρτητων convolution/adjoint τύπων και
  50 πραγματικοί RVV έλεγχοι στον Spike: όλοι PASS, όλα τα outputs
  κάθε δείγματος. Δειγματοληπτική αριθμητική επαλήθευση, όχι εξαντλητική όλων των kernels.
- Ίδιοι unroll factors, modes, LMUL, scalar source SHA256 και tile.sizes με το
  προηγούμενο manifest. Το cache tiling δεν άλλαξε για χάρη του unroll.
- Τα hashes RVV/host συμφωνούν με τα manifests και τα reports.
  Όλα τα δηλωμένα peak register budgets χωρούν σε 32 vector registers.
- Σάρωση όλων των παραγόμενων sources: κανένα vsetvli μέσα σε for(v_origin...).
  Η ουρά έχει χωριστή φάση. Στο spatial dWeights επαναφέρεται το initialized
  VL πριν από το horizontal reduction. Τα σχετικά αριθμητικά δείγματα πέρασαν.
- Τα footprint estimates του αποθηκευμένου μοντέλου για τα επιλεγμένα tiles
  χωρούν στα 2.097.152 bytes. Δεν πρόκειται για μέτρηση κίνησης ή εγγύηση residency.

[Αναλυτικοί έλεγχοι και flagged kernels](source_audit.json).
[Σύνοψη παραγωγής](regeneration_summary.json).
[Ακριβές snapshot των δικών μας scripts](generation_sources/).
Τα stock Pluto/TileMind δεν τροποποιήθηκαν από αυτή την εργασία.

## Tiling ανά περίπτωση

| Case | Cache band | Tile sizes | Εκτιμώμενα bytes |
|---|---|---|---:|
| conv1_1_flat_dinput | n, k, c | 32, 3, 8 | 1604448 |
| conv1_1_flat_dweights | k, c, r, s, n | 32, 3, 3, 3, 8 | 1228736 |
| conv1_1_flat_fwd | n, k, c | 32, 8, 3 | 1559648 |
| conv1_1_nchw_dinput | n, k, h, c | 32, 3, 32, 8 | 1577824 |
| conv1_1_nchw_dweights | k, c, r, s, n | 32, 3, 3, 3, 8 | 1163008 |
| conv1_1_nchw_fwd | n, k, h, c | 32, 32, 8, 3 | 1182592 |
| conv1_1_nhwc_dinput | n, h, w, r | 32, 32, 8, 3 | 1494400 |
| conv1_1_nhwc_dweights | r, s, c, n | 3, 3, 3, 8 | 1163008 |
| conv1_1_nhwc_fwd | n, h, w, r | 32, 32, 8, 3 | 1182592 |
| conv2_1_flat_dinput | n, k, c | 16, 32, 64 | 1998848 |
| conv2_1_flat_dweights | k, c, r, s, n | 64, 32, 3, 3, 16 | 1921024 |
| conv2_1_flat_fwd | n, k, c | 16, 64, 32 | 1921024 |
| conv2_1_nchw_dinput | n, k, h, c | 32, 32, 8, 64 | 2072576 |
| conv2_1_nchw_dweights | k, c, r, s, n | 64, 32, 3, 3, 16 | 1785856 |
| conv2_1_nchw_fwd | n, k, h, c | 32, 64, 8, 32 | 1859584 |
| conv2_1_nhwc_dinput | n, h, w, r | 32, 16, 8, 3 | 2072576 |
| conv2_1_nhwc_dweights | r, s, c, n | 3, 3, 32, 16 | 1785856 |
| conv2_1_nhwc_fwd | n, h, w, r | 32, 16, 8, 3 | 1859584 |

## Padding, rotation και dense output

Ο ανεξάρτητος checker ετοιμάζει padded input και, στο dInput, rotated/transposed
βάρη πριν καλέσει kernel(). Αυτό επαληθεύει το αριθμητικό contract, αλλά δεν
είναι κοινός timed driver που μετρά την προετοιμασία.

Στο dInput πρέπει να μετρηθούν μαζί padding, rotation κατά 180°/transpose των
καναλιών των βαρών, computation και dense output, σύμφωνα με την επιλογή του
χρήστη. Η αρχικοποίηση δεδομένων και η επαλήθευση αποτελέσματος μένουν έξω.
Δεν πρέπει να συγκρίνουμε κάποιο layout με προετοιμασμένα βάρη με άλλο που τα
ετοιμάζει μέσα στο χρονόμετρο.

NCHW: vectorization στο πλάτος, χωρίς FLAT overcomputation/compaction.
NHWC: dense output ήδη στην παραγωγή του kernel.
FLAT forward/dInput: χρειάζεται dense output από τις έγκυρες στήλες κάθε row,
με το κόστος compaction μέσα στο total. Το ξεχωριστό vectorized compaction
είναι διαθέσιμη προσέγγιση από τα προηγούμενα πειράματα, αλλά εδώ δεν έχει
ενσωματωθεί/χρονομετρηθεί. Η split-store εκδοχή έχει ανεπίλυτα παλιότερα FPGA
timeouts· δεν εξάγεται συμπέρασμα για τα νέα kernels από τα Spike checks.
FLAT dWeights: δεν χρειάζεται output compaction· απαιτούνται μηδενικά στις
δύο επιπλέον στήλες του dY και στα input guard στοιχεία κατά την προετοιμασία.

## Τι απομένει πριν το board sweep

- Κοινός timed driver και run plan με τα παραπάνω όρια χρονομέτρησης.
  Η συλλογή που παραδίδεται είναι sources και correctness checks.
- Dedup ανά πραγματικό source/διαμόρφωση σε κάθε bitstream και εφαρμογή των
  κανόνων επιλογής για εκτέλεση. Τα folders δεν είναι έτοιμη λίστα runs.
- 85 αρχιτεκτονικές καταχωρίσεις έχουν strip factor μεγαλύτερο από τον
  αριθμό πλήρων strips μετά τον διαχωρισμό της μερικής ουράς. Διατηρήθηκαν οι
  προηγούμενοι factors για συγκρισιμότητα. Χρειάζεται επιλογή πριν εκτέλεση:
  δεν πρέπει να παρουσιάζονται ως εκτελεσμένο πλήρες unroll αυτού του factor.
- Εκκρεμεί διευκρίνιση για useful-LMUL filtering των agnostic kernels.
- Η παραγωγή διατηρεί την υπάρχουσα αυτόματη επιλογή compact/pipeline schedule·
  δεν αποτελεί νέα εξαντλητική απαρίθμηση και των δύο ως ανεξάρτητων schedules.
- Τα scalar spills/reloads είναι πιθανό κόστος απόδοσης ακόμη και όταν το
  VRF budget χωρά. Δεν μετρήθηκαν κύκλοι εδώ.
- Στο μελλοντικό sweep καταγράφουμε όλα τα timeouts. Timeout ολόκληρου
  executable δεν αποδεικνύει από μόνο του stall μέσα στον convolution kernel.

## Αναπαραγωγή

Στον coroni, root:
`/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project`.

Παραγωγή: `regenerate_vsetvli.py --generate --index --jobs 18 --out-dir experiments/tilemind/minivgg_vsetvli_20261112`.
Έλεγχοι: `validate.py --compile --native --spike --samples 3 --jobs 30 --case-jobs 6 --memory-mib 2048`
με το ίδιο out-dir, Ara root και runtime paths των reports. Επιλέχθηκαν έως 3
διαφορετικά δείγματα ανά case, συνολικά 50.

Απαιτήθηκε μόνο διόρθωση συμβατότητας Python3.8 στο δικό μας lib/workspace_paths.py:
ο έλεγχος membership στα parents αντικαθιστά το Path.is_relative_to, που λείπει
από την Python του server. Δεν αλλάζει τη λογική επίλυσης paths.
