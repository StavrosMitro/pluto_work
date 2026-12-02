> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# Pooling και Softmax: loop reordering → axis discovery → tiling

> Ιστορικό report προηγούμενης revision. Για τη σημερινή διαδικασία, τα χειρόγραφα simple και τις εντολές validation/FPGA, βλ. [τον τρέχοντα οδηγό](OPERATORS_PLUTO_TILEMIND_RVV_FPGA_FLOW.md). Τα παρακάτω αποτελέσματα αφορούν εκείνη τη revision.

## Αποτέλεσμα

Εφαρμόστηκε η διαδικασία των κανονικών layers, όπως καταγράφεται στο
[TileMind REPORT §5](../tools/tilemind/REPORT.md) και
[FC1 TILEMIND §3](../fc/minivggnet/fc1/TILEMIND.md).
Η επιλογή της σειράς/vector άξονα προηγείται της επιλογής cache tiles.

Καλύπτονται Pool1/Pool2 forward/backward σε NCHW/NHWC και Softmax
forward/generic backward/CE backward NC32×100, full MiniVGGNet batch32.
**11/11 πραγματικό Spike VLEN512 PASS**, τρία datasets· **22/22 ABI
compilations/machine audits PASS**. Δεν έγινε FPGA run ή μέτρηση κύκλων.

[Ευρετήριο όλων των κωδίκων](../operators/minivggnet/pool_softmax_reordered_20261117/README.md)
· [Άξονες πριν από τα cache tiles](../results/operators/pool_softmax_reorder_20261117/AXES.json)
· [Tiling decisions](../results/operators/pool_softmax_reorder_20261117/TILING.json)
· [Τελικό SUMMARY](../results/operators/pool_softmax_reorder_20261117/SUMMARY.json).

Οι **36 BN εκδοχές παρέμειναν αμετάβλητες**. Ελέγχθηκαν 216 SHA256 των
scalar/fused/tiled/simple/host/provenance αρχείων τους έναντι του manifest
[BN_UNCHANGED.json](../experiments/operators/pool_softmax_reorder_20261117/BN_UNCHANGED.json).
Η προηγούμενη Pooling/Softmax συλλογή διατηρείται ως ιστορική βάση.

## Πρώτα το πραγματικό reordering

Για τα parallel nests χρησιμοποιήθηκε το υπάρχον `tools/tilemind/probe.py`:

```text
--pet --tile --identity --intratileopt --prevector
--noparallel --nodiamond-tile --nounrolljam --debug
```

Το discovery βρίσκει την band και το full-extent pass βάζει ένα πλήρες
tile ανά band axis. Το `scheduled.c` παραμένει effectively untiled ως προς
την cache, διατηρώντας τη σειρά και τα πραγματικά pragmas του Pluto.
Η normalization κρατά τα loop ranges και τον marker. Η επόμενη band
ανακαλύπτεται πάνω στο νέο retained C, όχι στην παλιά σειρά.

| Kernel | Point-loop order πριν | Μετά το automatic reorder | Πραγματικό Pluto SIMD axis |
|---|---|---|---|
| Pool1/Pool2 NCHW forward/backward | n,c,y,x | n,c,y,x | x |
| Pool1/Pool2 NHWC forward/backward | n,c,y,x | n,y,x,c | c |
| Softmax exp/normalize | n,i | n,i | i, classes100 |
| Generic Softmax τελικό DX | n,i | n,i | i, classes100 |
| CE backward | n,i | n,i | i, classes100 |
| Softmax max/sum/dot | n,i ή n,j | n,i ή n,j | **κανένα parallel pragma** |

Η αμετάβλητη σειρά στα NCHW/Softmax elementwise nests είναι αποτέλεσμα
του εκτελεσμένου probe, όχι παράλειψη του βήματος. Στο NHWC pooling το
Pluto μεταφέρει πραγματικά το contiguous channel axis innermost.

Παράδειγμα **πριν από cache tiling**:
[Pool2 NHWC reordered.c](../operators/minivggnet/pool_softmax_reordered_20261117/pool2/NHWC/forward/reordered.c).
Το raw full-extent output βρίσκεται στο
[probe_v2/scheduled.c](../operators/minivggnet/pool_softmax_reordered_20261117/pool2/NHWC/forward/phases/pool/probe_v2/scheduled.c).
Ο προτεινόμενος loop έχει πραγματικά `#pragma ivdep` και `#pragma vector always`.

## Τι σημαίνει η ανάλυση ανά φάση της Softmax

Δοκιμάστηκε **πρώτα ολόκληρη η Softmax** με automatic intratile optimization
και prevectorization. Τα outputs δεν αλλοιώθηκαν για να προστεθούν pragmas:

- [Whole forward](../operators/minivggnet/pool_softmax_reordered_20261117/softmax/NC/forward/whole_function_probe/out.c): δύο pragmas, στα exp και normalize.
- [Whole generic backward](../operators/minivggnet/pool_softmax_reordered_20261117/softmax/NC/backward/whole_function_probe/out.c): ένα pragma, στο τελικό DX.
- Το CE backward δίνει pragma στο elementwise gradient.

Το max/sum/dot δεν σημειώθηκε ως parallel SIMD από το Pluto. Το ίδιο
επιβεβαιώθηκε στα automatic full-extent probes των reductions. Τα αρχεία
τους κρατούν flags `--intratileopt --prevector` και **μηδέν vector pragmas**.

Για το tiling ο υπάρχων adapter μοντελοποιεί ένα marked nest ανά input.
Γι’ αυτό τα phase αρχεία είναι χωριστά **μόνο για την ανάλυση/επιλογή tiles**.
Το τελικό `reordered.c`, `tiled.c` και `simple.c` ανασυντίθενται ως **ένας
kernel με κοινό εξωτερικό batch loop**. Εκτελούνται max → exp → sum →
normalize για ένα sample, πριν προχωρήσει το επόμενο. Δεν προστέθηκαν
τέσσερα kernel launches ή αλλαγή της σειράς των reductions ανά sample.

Το batch extent όλων των phase models της Softmax παραμένει ολόκληρο32.
Κατά τη σύνθεση αφαιρούνται τα επαναλαμβανόμενα phase batch loops και
δένονται στον κοινό `operator_batch`. Αυτό ελέγχεται στο finalizer και
σε regression test, καθώς και αριθμητικά έναντι του αρχικού kernel.

Για τις reductions χρησιμοποιήθηκε, μετά το automatic probe, η υπάρχουσα
explicit-reduction δυνατότητα του κανονικού flow. Η δεύτερη διαδρομή
διατηρεί την ήδη παρατηρημένη σειρά και χρησιμοποιεί private
`#pragma tilemind reduction` για το custom RVV backend. **Δεν είναι
`#pragma vector always` και δεν αποδίδεται στο Pluto ως parallel SIMD proof.**
Το max κάνει 99 συγκρίσεις μετά το seed από class0· το j0..98 αντιστοιχεί
ακριβώς στα αρχικά classes1..99. Δεν προστέθηκε σύγκριση ή output padding.

## Έπειτα το tiling

Τα τελικά cache-tiling passes χρησιμοποιούν τα ίδια retained inputs και
band-probe flags:

```text
--pet --tile --identity --nointratileopt --prevector
--noparallel --nodiamond-tile --nounrolljam --debug
```

Ο υπάρχων αμετάβλητος TileMind solver επιλέγει divisor tiles με κοινό
LLC budget **2.097.152 bytes**, reserve0, target VLEN512/m1 και vector-policy
`minimum`. Το normal frontend ελέγχει την band, την εφαρμογή των sizes,
την point-loop σειρά και τη διατήρηση του marker/explicit reduction axis.
Δεν χρησιμοποιήθηκε το προηγούμενο `--fusion-spec --noprevector` path.

| Case | Band μετά το reorder | Cache tiles |
|---|---|---|
| Pool1 NCHW forward | n,c,y,x | 8,32,16,16 |
| Pool1 NCHW backward | n,c,y,x | 16,8,16,16 |
| Pool1 NHWC forward | n,y,x,c | 16,16,16,16 |
| Pool1 NHWC backward | n,y,x,c | 32,16,2,32 |
| Pool2 NCHW forward | n,c,y,x | 16,64,8,8 |
| Pool2 NCHW backward | n,c,y,x | 32,64,2,8 |
| Pool2 NHWC forward | n,y,x,c | 32,4,8,64 |
| Pool2 NHWC backward | n,y,x,c | 32,8,4,32 |
| Softmax maximum | n,j | 32,99 |
| Άλλες Softmax phases | n,i | 32,100 |

Τα Softmax phase working sets χωρούν ολόκληρα στον συγκεκριμένο budget.
Τα full extents είναι έγκυρη επιλογή του solver· δεν επιβλήθηκε τεχνητό
μικρότερο tiling για να εμφανιστούν εξωτερικοί cache loops.

Στο NCHW pooling ο SIMD output άξονας x έχει stride4 bytes και τα τέσσερα
input streams stride8. Στο NHWC ο c έχει stride4 bytes σε input/output/DX/DY.
Αυτό διορθώνει την προηγούμενη spatial SIMD βάση του NHWC με stride `8*C`.

## RVV μετά το νέο tiling

Η νέα lowering διαβάζει **το πραγματικό final tiled C και τους markers του**.
Vectorizes μόνο τα loops με `vector always` ή explicit `tilemind reduction`.
Τα unmarked loops μένουν scalar. Δεν διαλέγει αυθαίρετα τον τελευταίο C loop.
Οι vector πράξεις παραμένουν extended RVV assembly, χωρίς intrinsics ή
vector C types στον ενεργό κώδικα.

Οι Softmax sums/dot χρησιμοποιούν ordered `vfredosum.vs` με retained seed,
το maximum `vfredmax.vs` για τα finite logits των tests, και το exp το
προηγούμενο FP32 Cephes assembly. Το forward exp ελέγχεται με
`abs_error <= 2e-6 + 2e-6*abs(reference)`. Τα υπόλοιπα outputs ελέγχονται
bit προς bit με ίδια input bytes σε host και Spike.

Η pooling backward κρατά την αρχική tie priority, το sentinel και το
`+=` σε μη μηδενικό DX. Τα masked memory updates δεν γράφουν σε μη
επιλεγμένους προορισμούς. Δεν έγινε register unrolling ή overcomputation.

## Διορθώσεις του δικού μας adapter

- Ο footprint parser αναγνωρίζει πλέον την καθαρή unary `expf`, αναλύοντας
  τις πραγματικές array προσβάσεις του argument. Δεν δέχεται arbitrary
  function calls και δεν μοντελοποιεί το arithmetic cost του exp.
- Τα Pluto stderr logs γράφονται χωριστά. Στην πρώτη NHWC backward δοκιμή
  CLooG diagnostics είχαν παρεμβληθεί στη μέση της γραμμής T(S4), οδηγώντας
  τον parser σε λάθος διάγνωση κοινού vector coordinate. Η πραγματική
  έξοδος του Pluto ήδη είχε το σωστό c pragma.
- Εκτέθηκε στο `probe.py` CLI η υπάρχουσα explicit `--reduction-axis` API,
  με περιγραφή που ξεχωρίζει custom reduction από Pluto SIMD pragma.
- Η σύνθεση κρατά πλέον τα πραγματικά vector pragmas. Ο παλιός scalar AST
  helper τα αφαιρούσε. Υπάρχουν tests ότι παραμένουν οι markers, ότι τα
  unmarked loops μένουν scalar και ότι διατηρείται ένας Softmax sample loop.

Δεν τροποποιήθηκαν upstream Pluto/TileMind ή οι πηγές των vggnet/Ara.
Τα προηγούμενα `kernel.py` και `probe.py` διατηρήθηκαν στο `before_tools/`.
Η συνολική suite εργαλείων/workflow πέρασε **29/29 tests**:
[TESTS.json](../results/operators/pool_softmax_reorder_20261117/TESTS.json).

## Αριθμητικές και machine επαληθεύσεις

| Στάδιο | Αποτέλεσμα |
|---|---:|
| Original native | 11/11 |
| Scalar adapter native | 11/11 |
| Reordered, πριν cache tiling, native | 11/11 |
| Tiled native | 11/11 |
| Χωριστό vector host model | 11/11 |
| Πραγματικό Spike VLEN512 | 11/11 |
| Spike lp64d και FPGA lp64/Zve64f compilations | 22/22 |
| Machine assembly audits | 22/22 |

Τρία datasets ανά kernel, με bounds sanitizer στα native stages. Pooling:
ties/mixed/below-sentinel inputs και nonzero DX. Softmax: uniform/moderate/
extreme finite logits. Οι kernel objects που ελέγχθηκαν συνδέονται ακριβώς
στο Spike executable· hashes source, driver, expected bytes και objects
βρίσκονται στο [RVV CHECKS](../results/operators/pool_softmax_reorder_20261117/rvv/CHECKS.json).

Στα `.s` και των δύο ABIs δεν βρέθηκαν implicit compiler vector operations
έξω από inline assembly. Δεν υπάρχουν whole-register vector spills.
Το minimum profile παραμένει VLEN512/m1. Δεν έγινε FPGA execution,
architecture sweep, performance claim ή νέα παραγωγή unroll configurations.
