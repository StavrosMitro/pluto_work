> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# Εφαρμοσμένο tiling και ανάγνωση των παλιών RVV kernels

2026-11-16. Scope: conv2_2, N32,C=K64,H=W16, training BN, pool2×2/stride2.

**Νεότερο στάδιο:** το simple RVV lowering ολοκληρώθηκε με 12/12 matching
πραγματικά Spike PASS. Οι κώδικες, άξονες και έλεγχοι βρίσκονται στο
[ενεργό assembly-only flow](../experiments/fusion/four_variants_20261116/ASM_README.md).
Η παρακάτω ανάγνωση αφορά το προηγούμενο snapshot πριν από αυτή την υλοποίηση.

Η παρούσα ενημέρωση προηγήθηκε του νέου RVV lowering. Έγινε ανάγνωση των πραγματικών tile.sizes, schedules, μοντέλων και subscripts. Δεν εκτελέστηκε νέο numerical test ή FPGA run. Η προηγούμενη επιβεβαίωση 12/12 scalar και 12/12 tiled παραμένει στα matching reports.

## Ποιος επέλεξε και ποιος εφάρμοσε τα tiles

Τα μεγέθη επιλέχθηκαν από τον αμετάβλητο TileMind solver με το δικό μας LLC byte model (2.097.152 bytes, reserve0). Το stock Pluto εφάρμοσε τα tile.sizes στο retained schedule μέσω .precut. Δεν έγινε νέα αυτόματη αναζήτηση fusion/vector axis. Το μοντέλο είναι συντηρητική capacity εκτίμηση με objective tile count του schedule envelope, όχι cycles.

## Πραγματικό blocking ανά ομάδα

| Ομάδα | NCHW | FLAT | NHWC |
|---|---|---|---|
| CRBP, H1 | K32 και mixed coordinate2 | K32 και mixed coordinate2 | K32 και mixed coordinate2 |
| CR, H2/H3 | N8· K64,H16,W16 full | N8· K64,stream288 full | N4· H16,W16,K64 full |
| BP, H2 | K4· δεύτερη coordinate full94 | K4· δεύτερη coordinate full94 | K4· δεύτερη coordinate full94 |
| B, H3 | K8· δεύτερη coordinate full94 | K8· δεύτερη coordinate full94 | K8· δεύτερη coordinate full94 |
| CRB, H4 | K32 και mixed coordinate2 | K32 και mixed coordinate2 | K32 και mixed coordinate2 |
| P, H3/H4 | pooled x4 από8 | pooled x4 από8 | pooled y4 από8 |

Στο standalone P οι υπόλοιποι άξονες είναι full: N32,K64,pooled y8,pooled x8, ανάλογα με το layout. Δεν υπάρχει spatial/batch split στο BN/BP της H2/H3· μόνο channel blocking.

## Γιατί το [32,2] δεν είναι γενικά TK32×TN2

Η πρώτη coordinate είναι σταθερά το output channel k. Η δεύτερη, με envelope0..93, μοιράζεται από διαφορετικούς source iterators μεταξύ φάσεων/peeled περιοχών. Στο κύριο Conv είναι batch n, στη variance shifted batch n, σε ορισμένα normalization τμήματα του πρώτου image είναι x ή y και αργότερα ξανά shifted n. Στο NHWC υπάρχουν και peeled MAC segments όπου αντιστοιχεί σε affine kernel-column coordinate.

Επομένως το2 δημιουργεί blocks μήκους2 στη συγκεκριμένη schedule coordinate. Δεν αλλάζει τον BN πληθυσμό: mean/variance εξακολουθούν να καλύπτουν8192 valid samples ανά κανάλι. Οι scalar phase coordinates παραμένουν σωστά διακριτές.

Συγκεκριμένο παράδειγμα από NCHW/H1/tiled.c: το batch του Conv είναι t7=2*t4..2*t4+1 και το κανάλι t5=32*t2..32*t2+31. Στο πρώτο image normalization το t7-30 αντιστοιχεί σε x ή y και κόβεται επίσης ανά2. Στα επόμενα images το t7-62 αντιστοιχεί σε batch. Αυτό φαίνεται στα πραγματικά subscripts, όχι μόνο στα ονόματα των generated iterators.

Το94 είναι ολόκληρο shifted schedule envelope, όχι batch94. Αντίστοιχα129/385/7 είναι full envelopes affine reduction coordinates, όχι αριθμός kernel taps.

## Ακριβή tile.sizes και αρχεία

| Layout | Group | tile.sizes | Μοντελοποιημένα bytes | Πραγματικό C |
|---|---|---|---:|---|
| NCHW | CRBP | `32,2` | 1601024 | [out.c](../conv/minivggnet/conv2_2/fwd_relu_bn_pool/four_variants_20261116/NCHW/groups/CRBP/tiling/attempt_04/pluto/out.c) |
| NCHW | CR | `8,64,16,64,129,385,16` | 1859840 | [out.c](../conv/minivggnet/conv2_2/fwd_relu_bn_pool/four_variants_20261116/NCHW/groups/CR/tiling/attempt_05/pluto/out.c) |
| NCHW | BP | `4,94` | 1105520 | [out.c](../conv/minivggnet/conv2_2/fwd_relu_bn_pool/four_variants_20261116/NCHW/groups/BP/tiling/attempt_04/pluto/out.c) |
| NCHW | B | `8,94` | 1821920 | [out.c](../conv/minivggnet/conv2_2/fwd_relu_bn_pool/four_variants_20261116/NCHW/groups/B/tiling/attempt_04/pluto/out.c) |
| NCHW | P | `32,64,8,4` | 1572864 | [out.c](../conv/minivggnet/conv2_2/fwd_relu_bn_pool/four_variants_20261116/NCHW/groups/P/tiling/attempt_04/pluto/out.c) |
| NCHW | CRB | `32,2` | 1551872 | [out.c](../conv/minivggnet/conv2_2/fwd_relu_bn_pool/four_variants_20261116/NCHW/groups/CRB/tiling/attempt_04/pluto/out.c) |
| FLAT | CRBP | `32,2` | 1741312 | [out.c](../conv/minivggnet/conv2_2/fwd_relu_bn_pool/four_variants_20261116/FLAT/groups/CRBP/tiling/attempt_07/pluto/out.c) |
| FLAT | CR | `8,64,288,129` | 1995008 | [out.c](../conv/minivggnet/conv2_2/fwd_relu_bn_pool/four_variants_20261116/FLAT/groups/CR/tiling/attempt_04/pluto/out.c) |
| FLAT | BP | `4,94` | 1121904 | [out.c](../conv/minivggnet/conv2_2/fwd_relu_bn_pool/four_variants_20261116/FLAT/groups/BP/tiling/attempt_04/pluto/out.c) |
| FLAT | B | `8,94` | 1854688 | [out.c](../conv/minivggnet/conv2_2/fwd_relu_bn_pool/four_variants_20261116/FLAT/groups/B/tiling/attempt_04/pluto/out.c) |
| FLAT | P | `32,64,8,4` | 1572864 | [out.c](../conv/minivggnet/conv2_2/fwd_relu_bn_pool/four_variants_20261116/FLAT/groups/P/tiling/attempt_04/pluto/out.c) |
| FLAT | CRB | `32,2` | 1692160 | [out.c](../conv/minivggnet/conv2_2/fwd_relu_bn_pool/four_variants_20261116/FLAT/groups/CRB/tiling/attempt_04/pluto/out.c) |
| NHWC | CRBP | `32,2` | 1716736 | [out.c](../conv/minivggnet/conv2_2/fwd_relu_bn_pool/four_variants_20261116/NHWC/groups/CRBP/tiling/attempt_05/pluto/out.c) |
| NHWC | CR | `4,16,16,64,3,7` | 1151232 | [out.c](../conv/minivggnet/conv2_2/fwd_relu_bn_pool/four_variants_20261116/NHWC/groups/CR/tiling/attempt_04/pluto/out.c) |
| NHWC | BP | `4,94` | 1105520 | [out.c](../conv/minivggnet/conv2_2/fwd_relu_bn_pool/four_variants_20261116/NHWC/groups/BP/tiling/attempt_04/pluto/out.c) |
| NHWC | B | `8,94` | 1821920 | [out.c](../conv/minivggnet/conv2_2/fwd_relu_bn_pool/four_variants_20261116/NHWC/groups/B/tiling/attempt_04/pluto/out.c) |
| NHWC | P | `32,4,8,64` | 1572864 | [out.c](../conv/minivggnet/conv2_2/fwd_relu_bn_pool/four_variants_20261116/NHWC/groups/P/tiling/attempt_04/pluto/out.c) |
| NHWC | CRB | `32,2` | 1667584 | [out.c](../conv/minivggnet/conv2_2/fwd_relu_bn_pool/four_variants_20261116/NHWC/groups/CRB/tiling/attempt_05/pluto/out.c) |

Στο standalone NCHW CR τα64/129/385 στις reduction coordinates είναι fixed πριν από το solver. Στο FLAT CR τα288/129 είναι fixed mixed/reduction envelopes. Στο NHWC CR τα3/7 είναι full kernel-row/affine-column envelopes. Αυτές οι τιμές δεν δημιουργούν ενεργό partial blocking των αντίστοιχων extents.

[Hashes και mapping coordinates](../results/fusion/four_variants_20261116/TILING_AXIS_REVIEW.json).

## Παλιά vectorizations στο ~/ara/apps/vggnet

Διαβάστηκαν τα kernel/batchnorm_layer.c, maxpooling_layer.c, activation_layer.c και σχετικά convolution/FC τμήματα. BN, pooling, ReLU και FC είναι byte-identical με τα αντίγραφα στο networks/minivggnet/src/kernel. Το convolution_layer.c διαφέρει και δεν αντιμετωπίζεται ως ίδιο source. Δεν έγιναν αλλαγές στο ara tree.

Χρήσιμες δομές προς μεταφορά:

- BN: χωριστά mean/variance περάσματα, inverse standard deviation και normalization με αποθήκευση Xnorm. Τα spatial strips του NCHW είναι σωστό σημείο εκκίνησης.
- Pooling: τέσσερα stride-2 loads, μη καταστροφικά max temporaries και argmax priority P0>P2>P1>P3. Οι βάσεις m4 groups είναι ευθυγραμμισμένες.
- ReLU: contiguous strips με vfmax και πρόοδο κατά το actual VL.

Σημεία που απαιτούν έλεγχο πριν από επαναχρησιμοποίηση:

1. Inline assembly: πολλά loads/stores δεν έχουν memory operand ή memory clobber, και οι hard-coded vector registers δεν δηλώνονται ως clobbers. Πρόκειται για ελλιπή επικοινωνία με τον compiler· το volatile μόνο του δεν αρκεί. Δεν επιβεβαιώθηκε εδώ συγκεκριμένο miscompile. [GCC extended asm](https://gcc.gnu.org/onlinedocs/gcc/Extended-Asm.html).
2. BN αριθμητική: vfredusum και per-image sums αλλάζουν τη σειρά FP προσθέσεων έναντι του strict oracle. FMA στα EMA αλλάζει επίσης rounding. Αυτό δεν είναι από μόνο του λάθος BN, αλλά δεν επιτρέπεται να κληρονομηθεί bitwise PASS χωρίς νέα σύγκριση.
3. Στο convolution d_bias, η lane-wise partial sum v8 ενημερώνεται με ta και στο τέλος μειώνεται σε VLMAX. Αν το active VL είναι μικρότερο, τα tail lanes δεν είναι εγγυημένο ότι διατηρούνται. Χρειάζεται tu ή άλλη αποδεδειγμένη tail στρατηγική. Αυτή η παρατήρηση αφορά τον συγκεκριμένο d_bias κώδικα, όχι το scalar-seed vfredusum του BN. [RISC-V vector spec](https://docs.riscv.org/reference/isa/unpriv/v-st-ext).
4. Οι χωρικές NCHW προσβάσεις δεν μεταφέρονται αυτούσιες σε NHWC channel vectors. Τα pooling NaN/signed-zero cases και η υποστήριξη κάθε reduction στο συγκεκριμένο Ara build χρειάζονται ξεχωριστό έλεγχο.

Η ανάγνωση δείχνει χρήσιμες και λογικά συνεπείς vector δομές, όχι νέο γενικό correctness PASS των παλιών kernels. Το νέο lowering θα διατηρήσει τις επιβεβαιωμένες ιδέες, με ρητές compiler constraints και numerical tests.
