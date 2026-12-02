> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

**Ενεργή έκδοση: [assembly-only RVV και multidimensional register blocking](ASM_README.md).**
Οι παρακάτω αναφορές στο αρχικό simple RVV / U2/U4 περιγράφουν το ιστορικό intrinsic pilot.

# Τέσσερις fusion εκδοχές: scalar → TileMind → stock Pluto tiling

MiniVGGNet **conv2_2**, N32,C=K64,H=W16, FP32, training Spatial BN,
pool2×2/stride2. Ημερομηνία: 2026-11-16.

**Τελικό αποτέλεσμα: 12/12 scalar και 12/12 tiled περιπτώσεις PASS** στον
coroni, με τρία datasets, bitwise/bounds ελέγχους και ακριβές pool argmax.
Το πλήρες TileMind adapter test suite ολοκληρώθηκε με **36/36 PASS**.
**Νεότερο στάδιο:** παράχθηκαν 12 simple RVV kernels από τα τελικά tiled.c,
με 12/12 πραγματικά Spike PASS (VLEN512, 3 datasets), και H1/VLEN2048 σε
όλα τα layouts. Τα U2/U4 ολοκληρώθηκαν με **24/24 Spike PASS** (VLEN512, 3 datasets). Βλ. [RVV flow](RVV_README.md)
και [κώδικες](../../../conv/minivggnet/conv2_2/fwd_relu_bn_pool/four_variants_20261116/README.md).
Δεν έγινε FPGA run. Οι παρακάτω scalar/tiled μετρήσεις αφορούν το προηγούμενο στάδιο.

| ID | Ανεξάρτητες ομάδες scheduling |
|---|---|
| H1 | `[Conv → ReLU → BN → Pool]` |
| H2 | `[Conv → ReLU] | [BN → Pool]` |
| H3 | `[Conv → ReLU] | [BN] | [Pool]` |
| H4 | `[Conv → ReLU → BN] | [Pool]` |

Υπάρχουν **12 complete-block περιπτώσεις**, τέσσερις σε καθένα από τα
FLAT/NCHW/NHWC. Έξι διαφορετικά group bodies επαναχρησιμοποιούνται ανά layout,
άρα 18 group transformations, όχι 18 διαφορετικά complete-block kernels.
Οι χωριστές ομάδες συντίθενται σε ένα function με χωριστά C scopes. Δεν
ακολουθεί ενιαίο rescheduling που θα αναιρούσε τα επιλεγμένα boundaries.

## Παραδοτέα

Κεντρικός φάκελος:

`conv/minivggnet/conv2_2/fwd_relu_bn_pool/four_variants_20261116/`

Ανά `LAYOUT/H1` έως `LAYOUT/H4`:

- `input.c`: canonical πλήρης αριθμητικός υπολογισμός ελέγχου.
- `pluto.c`: σύνθεση των αμετάβλητων stock-Pluto group outputs.
- `scalar.c`: scalar εκδοχή πριν από tiling, με τη δηλωμένη MAC διόρθωση μόνο στα FLAT/NCHW.
- `tiled.c`: σύνθεση των τελικών tiled group outputs.
- `provenance.json`, `MAC_ACCESS_AUDIT.json`: hashes, προέλευση, numerical status και πραγματικά MAC strides.

Ανά `LAYOUT/groups/GROUP`:

- `input.c`, `out.c`, `ordered.c`, `command.json`, `pluto.log`, `resources.log`.
- `MAC_ORDER.json`: ακριβή before/after loops της στοχευμένης αλλαγής.
- `fusion_spec.json`, `TILING.json`: binding στο scalar source και στο flow result.
- `tiling/attempt_XX`: identity schedule extraction, `.precut` replay, TileMind model/config/result και εφαρμοσμένα stock-Pluto tiles.

Τα [cases.json](cases.json) και [TILING.json](TILING.json) συνδέουν τις πλήρεις
περιπτώσεις με τα κοινά group artifacts. Το τελικό numerical αποτέλεσμα
καταγράφεται στο [SUMMARY.json](../../../results/fusion/four_variants_20261116/SUMMARY.json).

## Τι άλλαξε χειροκίνητα

Στα **NCHW/FLAT** μεταφέρεται μόνο ο ανεξάρτητος output axis x/t εσωτερικά
στην υπάρχουσα MAC reduction chain. Όπου ο αρχικός loop περιέχει επίσης
bias seed ή ReLU/mean, αυτά διατηρούνται σε αντίστοιχους x/t loops πριν/μετά
την ολοκληρωμένη MAC. Οι c/r/s reductions διατηρούν την αρχική σειρά ανά
output. Το ReLU/mean body διατηρεί επίσης την αρχική σειρά συσσώρευσης.
Δεν προστίθεται pragma πάνω στη BN reduction ως δήθεν ανεξάρτητο SIMD loop.

Στο **NHWC** δεν γίνεται τέτοια αλλαγή: `scalar.c` και `pluto.c` είναι
byte-identical ανά περίπτωση. Δεν διορθώθηκε ο MAC channel axis ούτε
προστέθηκε χειροκίνητο TK diagnostic.

Η αλλαγή γίνεται μέσω περιορισμένου AST adapter που απορρίπτει μη
υποστηριζόμενους/dependent/guarded MAC paths. Δεν είναι γενικός loop
interchanger. Το σύνολο των statements, των buffers και των υπολογισμών
του BN/pooling διατηρείται.

## Πώς εφαρμόστηκε το tiling

Το [flow.py](../../../tools/tilemind/flow.py) έχει νέο `--fusion-spec` mode.
Ο [fusion adapter](../../../tools/tilemind/fusion.py) διαβάζει το πραγματικό
scalar group, όχι ένα διαφορετικό Conv-only surrogate.

1. Alpha-renaming των παλιών generated locals, για αποφυγή collisions με
   τα νέα `t*` του Pluto. Δεν αλλάζει loop order ή αριθμητική.
   Στο FLAT/H1 επιπλέον οι pooling parity guards εκφράζονται ισοδύναμα ως
   `v=2*q+1` με bounded auxiliary iterator, ώστε να διατηρηθούν από το PET.
2. Untiled identity extraction για ακριβή καταγραφή του retained schedule.
3. Αναπαραγωγή **του ίδιου schedule** με το upstream `.precut` interface,
   ώστε να αποκατασταθούν οι scalar/loop hyperplane types.
   Οι μοναδικά προσδιορισμένες auxiliary quotient coordinates προστίθενται
   μετά την αρχική statement order όπου το extraction τις παραλείπει.
4. Discovery της πραγματικής outer tilable band, χωρίς intratile reordering.
5. Συντηρητικό LLC-byte μοντέλο για όλες τις προσπελαζόμενες float/int32 arrays.
6. Αμετάβλητος upstream TileMind solver και έλεγχος της λύσης του.
7. Stock Pluto με τις επιλεγμένες `tile.sizes` και το ίδιο `.precut`.
8. Έλεγχος point schedules και πραγματικών εφαρμοσμένων tile divisors.

Budget **2.097.152 bytes**, reserve **0**. Δεν χρησιμοποιείται cache-set ή
associativity μοντέλο. Τα footprints είναι συντηρητικές εκτιμήσεις
χωρητικότητας από projections των accesses, όχι μετρήσεις LLC misses/DRAM.
Για mixed/untiled/non-affine projections χρησιμοποιούνται ασφαλή bounds.
Το objective ελαχιστοποιεί το tile count του schedule envelope, όχι κύκλους.

Οι αμιγώς Conv reduction coordinates κρατιούνται full extent για διατήρηση
της arithmetic order και αντικαθίστανται ως σταθερές πριν από την αναζήτηση
του solver. Έτσι δεν δημιουργείται άσκοπο γινόμενο επιλογών για ήδη fixed
διαστάσεις. Τα fixed μεγέθη επανεισάγονται στα τελικά `tile.sizes`.
Μεγέθη όπως 129/385 ή 94 αφορούν generated/skewed/shifted schedule ranges,
όχι 129/385 kernel positions ή batch94.

Δεν έγινε RVV generation, LMUL/unroll search ή FPGA execution. Το
`--noprevector --nointratileopt` αποτρέπει νέο vector-axis optimization.
Το tiling προσθέτει block loops και μπορεί να αλλάζει το κοινό prefix στο
tile επίπεδο· τα point-loop orders των statements ελέγχονται ότι διατηρούνται.

## Numerical gates

Τα scalar programs ελέγχθηκαν **πριν** από το τελικό tiling. Τα τελικά tiled
programs ελέγχονται ξανά με τους ίδιους ανεξάρτητους forward/BN/pooling
oracles στον coroni. Ελέγχονται bitwise όλα τα O/R/Xnorm/Y, mean/variance/EMA,
όλες οι 131072 pooled τιμές και οι argmax indices σε τρία datasets, με bounds
sanitizer. Τα FLAT statistics χρησιμοποιούν μόνο τα valid pixels και τα tests
ελέγχουν guard-sensitive δεδομένα. Η pooling tie priority είναι P0>P2>P1>P3.

- [Scalar CHECKS](../../../results/fusion/four_variants_20261116/scalar/CHECKS.json)
- [Tiled CHECKS](../../../results/fusion/four_variants_20261116/tiled/CHECKS.json)

Οι παλιές NHWC channel-outer input εγγραφές με διαφορετικά hashes δεν
χρησιμοποιούνται ως σημερινό PASS. Τα νέα sources έχουν δικά τους numerical
checks και source/driver/binary hashes. Τα native binaries παραμένουν στον
server· τοπικά κρατούνται μικρά C/JSON/log artifacts.

## Αποτυχημένα diagnostics που διατηρήθηκαν

- Μία αρχική προετοιμασία split input έκοβε λάθος το Conv body· διορθώθηκε
  πριν από τα τελικά scalar checks. Τα artifacts βρίσκονται σε
  `groups/*/previous_preparation`.
- Η αρχική tiling σύνθεση είχε collisions παλιών/νέων generated locals και
  δεν μεταγλωττιζόταν. Τα 12 build failures βρίσκονται σε
  `results/fusion/four_variants_20261116/diagnostics/declaration_failure`.
- Αφαιρώντας μόνο τα duplicate declarations από ένα pre-fix NCHW/H1
  diagnostic, ο native checker επιβεβαίωσε πραγματικό BN mismatch:
  `FUSION_CHECK ... bad=0`, `BN_CHECK ... bad=172053` στο πρώτο dataset.
  Source, provenance και log: [diagnostics/identity_tiling](diagnostics/identity_tiling/).
  Το συγκεκριμένο `--identity` tiling είχε scalar phase coordinates
  χαρακτηρισμένες ως H_LOOP και εκτελούσε statistics πριν ολοκληρωθεί ο
  απαιτούμενος πληθυσμός. Η replay διαδρομή μέσω `.precut` διατηρεί το ίδιο
  schedule και επαναϋπολογίζει H_SCALAR/H_LOOP χωρίς tool patch.
- Υπήρξαν adapter gate failures για mixed coordinates, `/1` pretty-printing,
  υπερσυντηρητικά footprint bounds και υπερβολική solver enumeration.
  Διατηρούνται σε `tiling/attempt_*` και δεν παρουσιάζονται ως numerical PASS.
- Στο πρώτο typed FLAT/H1 tiled output διατηρήθηκαν σωστά Conv/BN αλλά
  χάθηκαν οι modulo guards του pooling: 8640 pooled/index mismatches στο
  πρώτο dataset. Το report διατηρείται σε
  `results/fusion/four_variants_20261116/diagnostics/parity_guard_failure`.
  Η τελική affine guard αναπαράσταση πέρασε νέο πλήρη native έλεγχο. Οι
  άλλες 11 περιπτώσεις διατηρούν τα matching PASS των ίδιων bytes.

Τα παραπάνω αφορούν τις συγκεκριμένες προσπάθειες. Δεν αποτελούν γενική
διάγνωση κάθε identity pass ή άλλων παλαιότερων kernels.

## Εντολές συνέχειας

```sh
# Τοπική scalar παραγωγή, με επαναχρησιμοποίηση των retained groups:
python3 -B experiments/fusion/four_variants_20261116/run.py --jobs 2

# Προετοιμασία self-contained native jobs για μεταφορά στον coroni:
python3 -B experiments/fusion/four_variants_20261116/validate.py prepare --stage scalar
# Στον coroni:
python3 -B experiments/fusion/four_variants_20261116/validate.py execute --stage scalar --jobs 12

# Αφού επιστρέψει το matching scalar CHECKS.json:
python3 -B experiments/fusion/four_variants_20261116/tile.py --jobs 2

python3 -B experiments/fusion/four_variants_20261116/validate.py prepare --stage tiled
# Στον coroni:
python3 -B experiments/fusion/four_variants_20261116/validate.py execute --stage tiled --jobs 12
# Αφού επιστρέψει το matching tiled CHECKS.json:
python3 -B experiments/fusion/four_variants_20261116/finalize.py
```

Το `tile.py` απαιτεί matching scalar validation και ελέγχει ότι η σημερινή
σύνθεση των groups είναι ίδια με το ελεγμένο scalar πρόγραμμα. Το
`finalize.py` απορρίπτει stale hashes ή non-PASS tiled outputs και ελέγχει
τον πραγματικό innermost output stride των MACs στα NCHW/FLAT.
