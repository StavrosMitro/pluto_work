> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# MiniVGGNet BN / Pool / Softmax — tiling και simple RVV

> Ιστορικό report προηγούμενης revision. Για τη σημερινή διαδικασία, τα χειρόγραφα simple και τις εντολές validation/FPGA, βλ. [τον τρέχοντα οδηγό](OPERATORS_PLUTO_TILEMIND_RVV_FPGA_FLOW.md). Τα παρακάτω αποτελέσματα αφορούν εκείνη τη revision.

## Συμφωνημένο scope και αποτέλεσμα

**Full MiniVGGNet, batch32, C1=32/C2=64/FC1=512, CIFAR100.**
Forward και backward, NCHW/NHWC. Το fusion κάθε BN είναι εκείνο που διάλεξε
το πραγματικό stock Pluto για τις διαστάσεις της. Δεν επιβλήθηκε ίδιο fusion
στα BN1–BN5. Δεν εφαρμόστηκε overcomputation, padding ή register unrolling.

Παράχθηκαν **47 cases** και **31 byte-unique simple RVV programs**.
Όλα πέρασαν πραγματικό Spike VLEN512, τρία datasets. Πέρασαν επίσης
**62 ABI object compilations και 62 machine assembly audits**, χωρίς
compiler-generated vector instructions έξω από το inline assembly ή
whole-register vector spills. Δεν έγινε FPGA run ή μέτρηση κύκλων.

[Ευρετήριο όλων των κωδίκων](../operators/minivggnet/standalone_20261116/README.md)
· [Συγκεντρωτικό αποτέλεσμα](../results/operators/vggnet_20261116/SUMMARY.json)
· [Πραγματικά Spike checks](../results/operators/vggnet_20261116/rvv/CHECKS.json).

## Τι καλύπτεται

| Layer | Shape ανά batch | Modes | Layouts | Cases |
|---|---|---|---|---:|
| BN1, BN2 | 32 channels × 32×32 | training, inference, full backward, input-only backward | NCHW/NHWC | 16 |
| BN3, BN4 | 64 channels × 16×16 | ίδια 4 modes | NCHW/NHWC | 16 |
| BN5 | 512 units, spatial=1 | ίδια 4 modes | κοινό NC | 4 |
| Pool1 | 32 channels, 32×32 → 16×16 | forward/backward | NCHW/NHWC | 4 |
| Pool2 | 64 channels, 16×16 → 8×8 | forward/backward | NCHW/NHWC | 4 |
| Softmax | 32×100 | stable forward, generic backward, CE backward | NC | 3 |

Στα spatial=1 tensors της BN5 το NCHW και το NHWC έχουν το ίδιο φυσικό
storage `[n][c]`. Υπάρχει μία κοινή NC υλοποίηση αντί για δύο όμοια αντίγραφα.
BN1/BN2 και BN3/BN4 έχουν χωριστές εγγραφές στο ευρετήριο. Compilation και
Spike dedup γίνονται μόνο για ακριβώς ίδια C bytes, με aliases στο report.

Τα `~/vggnet` και `~/ara/apps/vggnet` παρέμειναν αμετάβλητα. Τα paths/hashes
των πηγών βρίσκονται στο [UPSTREAM.json](../experiments/operators/vggnet_20261116/UPSTREAM.json).
Το σημερινό Makefile default του scalar repository είναι alpha/batch64·
χρησιμοποιήθηκαν οι full/batch32 διαστάσεις που επέλεξε ρητά ο χρήστης.

## Πραγματικό flow

1. Οι `op->` pointers γίνονται διακριτά shaped FP32 arrays και οι διαστάσεις
   σταθεροποιούνται για το συγκεκριμένο layer. Οι αριθμητικές πράξεις και η
   ανά-channel n/y/x σειρά των reductions διατηρούνται.
2. Κάθε BN περνά από **stock Pluto scheduling/max-fusion**, με
   `--pet --lastwriter --maxfuse --notile --prevector --noparallel --nounrolljam --debug`.
   Κρατούνται input/output, πραγματικό log και command. Δεν γίνεται tool patch.
3. Το πραγματικό fused αποτέλεσμα περνά στο υπάρχον **TileMind/Pluto tiling
   flow**, με LLC budget **2.097.152 bytes**, reserve=0. Το `.precut`
   διατηρεί το schedule του προηγούμενου βήματος. Οι εφαρμοσμένες tile
   coordinates και το τελικό point schedule επαληθεύονται από τον adapter.
4. Η simple vectorization διαβάζει το **τελικό tiled C**. Δεν παράγει
   διαφορετικό untiled αλγόριθμο και δεν αλλάζει τη σειρά των point loops.
   Παράγει e32/m1 assembly με full strips και tail, χωρίς output unrolling.
5. Native checks → δύο ABI compilations/machine audits → πραγματικό Spike.

Για Pool/Softmax δεν προστέθηκε διαφορετικό cross-operator fusion:
περνούν ως αυτοτελή multi-phase kernels στο ίδιο tiling flow.
Η BN είναι standalone· δεν ενώνεται με Conv, ReLU ή Pool στο παρόν πείραμα.

## Τι fusion προέκυψε στις BN

Η training mean, η variance και το normalization παραμένουν διαφορετικές
φάσεις εξαιτίας των data dependencies. Το κοινό εξωτερικό channel loop και
οι συμβατές pointwise/reduction ομάδες εξαρτώνται από το shape.

- **BN1/BN2 forward:** κοινό channel schedule, ordered mean/variance και
  κοινό spatial loop για Xnorm/affine output.
- **BN1/BN2 full backward:** το stock Pluto διατηρεί χωριστές περιοχές για
  DXnorm, DB, DG, S2 και S1. Αυτό είναι το πραγματικό output που κρατήθηκε.
- **BN3/BN4 full backward:** το κύριο σώμα ενώνει DXnorm, DB, DG, S2 και S1
  στην ίδια επίσκεψη του input, με peeled boundary περιοχές. Το τελικό DX
  ακολουθεί όταν ολοκληρωθούν τα statistics.
- **BN5:** ξεχωριστό schedule για spatial=1. Οι shifted/peeled coordinates
  διαφέρουν από εκείνες των spatial BN.
- **Input-only backward:** δεν υπολογίζει ούτε αλλάζει DG/DB. Οι απαιτούμενες
  S1/S2 και DXnorm περιοχές ακολουθούν την αντίστοιχη Pluto επιλογή.

Η προσωρινή δοκιμή επιβολής κοινού explicit fusion δεν είναι ενεργή.
Επαληθεύεται ότι κάθε ενεργό `fused.c` έχει το ίδιο SHA256 με το αντίστοιχο
`pluto_maxfuse.c`. Η ακριβής γεωμετρία πριν/μετά το tiling είναι στο
[FUSION_GEOMETRY.json](../results/operators/vggnet_20261116/FUSION_GEOMETRY.json).

## Πραγματικά cache tiles

Οι παρακάτω τιμές είναι τα `tile.sizes` στην ανακαλυφθείσα schedule band.
Δεν είναι register blocks. Στα mixed/shifted schedules δεν αντιστοιχούν όλες
οι θέσεις σε έναν ενιαίο λογικό n/c/y/x άξονα.

| Shape/mode | NCHW tiles | NHWC tiles |
|---|---|---|
| BN1/2 training | 4, 32 | 4, 32 |
| BN1/2 inference | 8, 32, 16, 32 | 8, 32, 16, 32 |
| BN1/2 backward full/input | 8, 8 | 8, 8 |
| BN3/4 training | 4, 78 | 4, 78 |
| BN3/4 inference | 64, 4, 32, 16 | 32, 16, 8, 32 |
| BN3/4 backward full/input | 8, 63 | 8, 63 |
| BN5 training / inference / backward | 512,94 / 512,32 / 512,63 | κοινό NC |
| Pool1 forward / backward | 32,16,8,16 / 4,32,16,16 | ίδια |
| Pool2 forward / backward | 32,64,8,4 / 32,64,8,2 | ίδια |
| Softmax forward / generic backward / CE backward | 32,100 | κοινό NC |

Οι τιμές **78, 94 και 63 δεν σημαίνουν μεγαλύτερο batch ή extra outputs**.
Είναι extents shifted schedule coordinates μεταξύ φάσεων. Η ακριβής
αντιστοίχιση βρίσκεται στα `coordinate_ranges` του model.json που δείχνει
το `tiling_report` κάθε provenance. Τα τρία datasets ελέγχουν τα πραγματικά
outputs στην αρχική γεωμετρία. Δεν υπάρχει επέκταση των output domains.

## Vectorization: τι διατηρήθηκε και τι δεν υπονοείται

Όλες οι vector πράξεις του `simple.c` είναι extended RVV assembly, με
explicit register clobbers και memory barriers. Το scalar control flow,
η channel finalization και το `sqrtf` παραμένουν C.

Τα ordered sums χρησιμοποιούν **`vfredosum.vs`**, με το seed σε vector
register για όλη τη διαθέσιμη reduction περιοχή του tiled schedule και
αποθήκευση στο τέλος της περιοχής. Δεν επιλέχθηκαν τα unordered reductions
του χειρόγραφου Ara BN, επειδή θα άλλαζαν την FP32 σειρά άθροισης.
Οι τέσσερις backward reductions διατηρούν τέσσερα ανεξάρτητα seeds όταν
βρίσκονται στο ίδιο fused σώμα. Τα Xnorm/DXnorm vectors επαναχρησιμοποιούνται
όπου βρίσκονται στο ίδιο packet.

Τα full strips ζητούν έως16 lanes· το tail περιορίζεται στο πραγματικό
υπόλοιπο. Το configuration optimizer μεταφέρει ομοιόμορφα σταθερά configs
και αφαιρεί επαναλήψεις με προσοχή σε CFG/call barriers. Χρησιμοποιούνται
τα strict compiler flags του προηγούμενου simple audit:

```text
-fno-vectorize -fno-slp-vectorize
-mllvm -scalable-vectorization=off
-mllvm -riscv-v-vector-bits-min=0
-mno-implicit-float
-O2 -fno-fast-math -ffp-contract=off
```

**Το layout δεν εγγυάται ότι ο vector άξονας είναι contiguous.** Κρατήθηκε
το schedule του Pluto, όπως ζητήθηκε. Ενδεικτικά:

- Στο BN1/NCHW training normalization ο κύριος άξονας είναι x, stride4 bytes.
- Στο BN3/NCHW training το Pluto βάζει το n innermost στο κύριο normalization
  σώμα: το simple χρησιμοποιεί strided accesses **65.536 bytes**.
- Στο BN3/NHWC η ίδια batch vectorization παραμένει strided. Ορισμένες
  channel boundary περιοχές είναι contiguous λόγω του NHWC layout.
- Στο BN5 τα κύρια n-vectorized σημεία έχουν stride **2.048 bytes**.
- Στα pooling spatial loops το input έχει stride8 bytes στο NCHW και
  stride `8*C` στο NHWC. Τα αντίστοιχα output strides είναι 4 και `4*C`.

Κάθε actual leaf axis, array και byte stride καταγράφεται στο
`tiled_leaf_geometry` του provenance και στο FUSION_GEOMETRY. Οι strided
εκδοχές είναι επαληθευμένες βάσεις του stock schedule· δεν δηλώνονται
ως βέλτιστες ως προς τις επιδόσεις. Δεν έγινε σιωπηρό interchange ώστε να
φαίνεται ότι το Pluto διατήρησε διαφορετικό vector άξονα.

## Pooling semantics

Το forward ακολουθεί το scalar strict-`>` MAX, με scan x-outer/y-inner.
Το backward διατηρεί τη σειρά επιλογής της πρώτης μέγιστης τιμής, το
`+=` στον υπάρχοντα gradient buffer και το αρχικό sentinel `-1111111`.
Δεν μετατρέπεται σε overwrite ούτε μηδενίζεται ο gradient buffer κρυφά.

Για 2×2/stride2 οι τέσσερις υποψήφιοι προορισμοί είναι affine και τα
παράθυρα δεν επικαλύπτονται. Η RVV υλοποίηση χρησιμοποιεί **masked loads,
adds και stores** μόνο για τον επιλεγμένο προορισμό. Δεν αποθηκεύονται
dummy outputs και δεν προστίθεται μηδέν στους μη επιλεγμένους προορισμούς.
Η scalar προσαρμογή εκφράζει τα guarded updates με ternary expressions,
επειδή το αρχικό data-dependent `if` προκάλεσε PET assertion. Η αποτυχημένη
δοκιμή διατηρήθηκε στα diagnostics και δεν αποτελεί ενεργό kernel.

Η υλοποίηση του Ara χρησίμευσε ως αναφορά για τα strided accesses και τις
masks. Δεν προστέθηκε `max_indices` buffer, επειδή το scalar `~/vggnet`
κάνει rescan στο backward και το παρόν flow διατηρεί αυτή τη σύμβαση.

## Softmax και gradient

Το πραγματικό training head του `~/vggnet/kernel/train.c` χρησιμοποιεί
stable max-subtracted Softmax μέσα στο cross-entropy. Τα standalone
`softmax_op_forward/backward` του activation_layer.c δεν καλούνται από το
δίκτυο. Η παλιά backward διαβάζει μόνο ένα vector και δεν χρησιμοποιεί
τα Softmax probabilities ως γενικό Jacobian· δεν μεταφέρθηκε ως σωστή
γενική παράγωγος ούτε άλλαξε το αρχικό αρχείο.

Παρέχονται:

1. **Stable forward:** max → exp → ordered sum → normalize, 32×100.
   Τα exp values αποθηκεύονται μία φορά και επαναχρησιμοποιούνται.
2. **Generic backward:** `DX = Y * (DY - sum(DY*Y))`, για arbitrary upstream
   gradient. Είναι νέος standalone ορισμός της σωστής γενικής παραγώγου.
3. **Cross-entropy backward:** `(Y-onehot)/batch32`, η gradient αριθμητική
   που χρησιμοποιεί το ενεργό training. Δεν επανυπολογίζει loss/log ή exp.
   Η one-hot μεταφορά αποτελεί explicit affine input του kernel.

Το exp είναι FP32 Cephes, βασισμένο στο `~/ara/apps/exp/kernel/exp.h` που
καλεί η Softmax του Ara, αποδοσμένο αποκλειστικά σε assembly. Η scalar/tiled
βάση χρησιμοποιεί `expf`. Για το vector forward ελέγχονται E, sum, max και
Y με **`abs_error <= 2e-6 + 2e-6*abs(reference)`**. Δεν δηλώνεται bitwise
ισότητα του polynomial με τη libm.

Στα backward χρησιμοποιούνται ακριβώς ίδια input bytes μεταξύ host/Spike.
Η πρώτη δοκιμή ανακατασκεύαζε Y με το target `expf` και εντόπισε διαφορές
της target libm από τη host libm. Αυτές δεν αποδόθηκαν στο gradient kernel·
τα inputs σταθεροποιήθηκαν με native snapshots και οι τελικοί έλεγχοι πέρασαν.
Το scalar log/loss δεν αποτελεί μέρος του standalone CE backward.

Το generic backward ελέγχθηκε επιπλέον έναντι ανεξάρτητου dense float64
Jacobian σε 96 rows των 100 classes: μέγιστο απόλυτο σφάλμα
**5,79e-9**, με όριο1e-6.
[Αποτέλεσμα](../results/operators/vggnet_20261116/SOFTMAX_JACOBIAN.json).

## Αποδείξεις και περιορισμοί

| Έλεγχος | Αποτέλεσμα |
|---|---:|
| Scalar native / αρχικές BN και Pool συναρτήσεις | 47/47 |
| Πραγματικό Pluto fused BN native | 36/36 |
| Tiled native | 47/47 |
| Χωριστό host model των vector πράξεων | 47/47 |
| Πραγματικό Spike VLEN512 | 31/31 μοναδικά C, καλύπτουν 47/47 cases |
| FPGA lp64/Zve64f + Spike lp64d objects | 62/62 |
| Machine assembly audits | 62/62 |

Τρία datasets ανά case: BN constant/zero variance, mixed fractional input
και μεγάλο mean με μικρές αποκλίσεις· pooling ties, mixed values, κάτω από
το sentinel και μη μηδενικό αρχικό DX· Softmax uniform, moderate και
extreme finite logits. Οι native έλεγχοι χρησιμοποιούν bounds sanitizer.
Οι inference checks περιλαμβάνουν την αμεταβλητότητα Xnorm/statistics και
τα input-only backward checks την αμεταβλητότητα DG/DB.

Το profile είναι **VLEN512/m1, minimum VLEN512**. Δεν εκτελέστηκε VLEN sweep,
FPGA image ή performance measurement. Τα object/ELF binaries μένουν στον
coroni, με hashes και commands στα reports. Τοπικά υπάρχουν τα δύο `.s`,
object disassemblies, logs και CHECK.json ανά μοναδικό source hash.

## Επόμενα FPGA πειράματα

Η παρούσα συλλογή είναι η βάση «stock per-shape fusion → cache tiling →
simple assembly». Πρώτα μετράμε αυτή τη βάση ανά layer/mode/layout.
Το πιο χρήσιμο επόμενο ελεγχόμενο πείραμα είναι δεύτερη εκδοχή που διατηρεί
contiguous SIMD στον pointwise normalization άξονα, ειδικά BN3/BN4/BN5 και
NHWC pooling, με ίδια αριθμητική και cache budget. Έτσι ξεχωρίζει το όφελος
του fusion από το κόστος των strided accesses. Δεν εφαρμόστηκε αυτή η
εναλλακτική αυτόματα και δεν υπάρχει προς το παρόν πρόταση για overcomputation.
