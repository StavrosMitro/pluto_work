# Direct gather dWeights — κατάσταση

**Η FPGA σάρωση ολοκληρώθηκε: 172/172 runs, 86 PASS και 86 TIMEOUT.**
Δεν καταγράφηκαν NUMERICAL_FAIL ή TRAP. Τα timeouts είναι whole-executable
8s και δεν αποδεικνύουν από μόνα τους συγκεκριμένη αιτία ή gather hang.
Στο πλάνο προστέθηκε το νέο L4_V4096/LLC2MiB/FP32 bitstream: 172 hardware
runs με 155 unique images. Τα 17 επιπλέον VLEN4096 slots είναι ξεχωριστά
από τα L2_V4096 runs και διατηρούν τα αρχικά αποτελέσματα/IDs.
Η [αναφορά ετοιμότητας](fpga_single_sweep/READINESS.md) καταγράφει155 τελικά
FPGA ELF/runtime audits και155 πραγματικά checks των measurement drivers στον
Spike. Τα τρέχοντα hardware αποτελέσματα είναι στο
[board_runs/RESULTS.md](fpga_single_sweep/board_runs/RESULTS.md).
Η εκτέλεση ακολουθεί τη νεότερη FC πολιτική 8s/executable, χωρίς retry,
reprogram μετά από πέντε συνεχόμενα timeouts.

## Νεότερο: tiled gather unrolls

Ο [unroll_gather.py](unroll_gather.py) προσαρμόζει τον FC1 generator με
άμεσο gather, budget `(rows*strips+3)*LMUL<=32` και πραγματικά Pluto cache loops.
Παρήχθησαν 5/45/45/60 variants για conv1_1/conv1_2/conv2_1/conv2_2 αντίστοιχα.
Και οι 155 πέρασαν FPGA+Spike ABI compilation και full-output native checks,
δύο datasets. Πέρασαν 17 πραγματικά Spike checks: 5/4/4/4 ανά layer.
Οι μικροί maximality/boundary έλεγχοι πέρασαν επίσης.
Τα scalar flows και των τεσσάρων layers πέρασαν indexed/affine/tiled native checks.
Οδηγίες και ακριβές scope στο [UNROLL.md](UNROLL.md).
Το μεταγενέστερο measurement στάδιο ολοκλήρωσε τα τελικά binaries και την
πλήρη Spike κάλυψη των τελικών drivers· τα hardware runs βρίσκονται παραπάνω.
Οι παλαιότερες σημειώσεις για το αρχικό m1 prototype παρακάτω είναι ιστορικές.

Η generic scalar αφετηρία ολοκληρώθηκε στα [scalar.c](scalar.c) /
[scalar.h](scalar.h): geometry validation, precomputed byte offsets,
indexed dWeights και ισοδύναμη affine περιγραφή. Τα πλήρη scalar checks
πέρασαν για τα τέσσερα layers και πρόσθετα stride/dilation/1x1 fixtures,
δύο datasets ανά περίπτωση. Οδηγίες στο [SCALAR.md](SCALAR.md).

Ο [κοινός kernel](direct_gather.c) υπολογίζει dWeights με άμεσο
vluxei32.v από padded X και dense NCHW dY. Δεν παράγονται im2col B ή packed A.
Το LUT offsets προϋπολογίζεται ανά γεωμετρία, ενώ ο caller δίνει padded X.
Υπάρχουν wrappers για conv1_1, conv1_2, conv2_1 και conv2_2.

## Απόφαση για vectorized κατασκευή offsets

Η ενεργή μελέτη εξετάζει μόνο VLEN512/1024/2048/4096, όχι VLEN256.
Στα ενεργά VLEN το 3×3 pattern των 9 uint32 byte offsets χωρά σε e32,m1
με VL=9. Μπορεί να χρησιμοποιηθεί η vectorized προσέγγιση του χρήστη:
σταθερό patch pattern και vector addition του base offset ανά θέση/κανάλι,
χωρίς cache tiling της κατασκευής του LUT. Η κατασκευή γίνεται μία φορά
ανά γεωμετρία και ο πίνακας επαναχρησιμοποιείται στα training steps.

Η vectorized κατασκευή ενσωματώθηκε στο [offsets_rvv.c](offsets_rvv.c),
με σωστά asm clobbers/memory effects και ίδια API/capacity validation με
τον scalar builder. Το [check_offsets_rvv.c](check_offsets_rvv.c) πέρασε
πραγματικό Spike έλεγχο στα VLEN512/1024/2048/4096: κάθε offset των τεσσάρων
πλήρων γεωμετριών και πρόσθετη stride/dilation περίπτωση συμφωνεί ακριβώς
με τον scalar builder, με guards στα όρια του πίνακα.
Το 3×3 path χρησιμοποιεί vector pattern+base addition· άλλα filters και
host builds χρησιμοποιούν τη scalar fallback. Τα input strides πρέπει να
αντιστοιχούν στο πραγματικό padded buffer.
Μελλοντική επέκταση σε VLEN256: το e32,m1 έχει VLMAX=8, οπότε η παραγωγή
9 offsets χρειάζεται strip mining/cleanup βάσει του επιστρεφόμενου VL.
Αυτό είναι σημείωση μελλοντικής συμβατότητας και δεν επεκτείνει το τρέχον scope.

## Scalar είσοδοι για Pluto

Το [prepare_scalar_inputs.py](prepare_scalar_inputs.py) εξειδικεύει την
affine περιγραφή στα τέσσερα shapes, στους αντίστοιχους layer φακέλους
`n32_fp32/reference/input.c`, με `contract.json` και hash.
Η reduction (n,h,w) και οι στήλες (c,r,s) είναι αναπτυγμένες ώστε οι
προσπελάσεις του πραγματικού X να παραμένουν affine. Δεν δημιουργείται B.
Ο scalar caller μηδενίζει το dW πριν από το MAC SCoP· το τελικό RVV
lowering οφείλει να ενσωματώνει το seed στην πρώτη reduction tile.
Στο [FLOW.md](FLOW.md) καταγράφεται το νέο LUT-aware cache-only flow, που
ολοκληρώθηκε αρχικά για conv1_2 και conv2_2 και επεκτάθηκε στα άλλα δύο layers. Πραγματική band (k,n), αυτόματα
TileMind sizes (Tk,TN)=(16,4) και (64,8) αντίστοιχα, με όλα τα X/dY/dW/LUT
στο κοινό constraint. Το τελικό scalar C παράχθηκε και ελέγχθηκε ως προς
band, tile coordinates και point-loop order. Το νέο lowering ενώνει c,r,s
στο feature axis για gather, διατηρώντας αυτά τα cache tiles.

Τα `native_checks.json` των δύο flows καταγράφουν PASS για indexed,
affine και τελικό tiled scalar C: δύο datasets, όλα τα dWeights και έλεγχο
ότι οι είσοδοι μένουν αμετάβλητες. Ανεξάρτητος κλειστός τύπος επαλήθευσε
τα footprints και των 17/32 εφικτών candidates για conv1_2/conv2_2 αντίστοιχα.

Το prototype είναι FP32/N32, LMUL m1, χωρίς cache tiling ή unroll sweep.
Το νέο scalar flow μοντελοποιεί X, LUT και dense dY. Το επόμενο RVV lowering
πρέπει να συμπεριλάβει το index group στο register budget και να διαβάσει
τα πραγματικά tiled loops.

- Το host μοντέλο πέρασε σύγκριση όλων των dWeights με ανεξάρτητο oracle,
  δύο datasets για καθένα από τα τέσσερα πλήρη layer shapes.
- Το πραγματικό RVV πέρασε τους αντίστοιχους ελέγχους στον Spike με VLEN512.
- Σε μικρό συνθετικό shape πέρασε στον Spike με VLEN512/1024/2048/4096.
- Ο κοινός kernel και οι τέσσερις wrappers έγιναν compile για FPGA ABI.
- Δεν έχει εκτελεστεί στο FPGA.

Τα hashes και τα αποτελέσματα είναι στο [validation.json](validation.json).
Το αρχικό prototype παραμένει ως baseline. Η νέα tiled/unrolled συλλογή
περιγράφεται παραπάνω. Οι host έλεγχοι δεν αποτελούν hardware validation.

Η νέα ξεχωριστή packed έκδοση με cache tiling από το Pluto/TileMind flow είναι στο [../packed_tiled/STATUS.md](../packed_tiled/STATUS.md). Και τα δύο value packings χρεώνονται μέσα στο timed dWeights.
