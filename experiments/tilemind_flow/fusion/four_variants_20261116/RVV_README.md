> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

**Ιστορικό intrinsic pilot — αντικαταστάθηκε από το [assembly-only flow](ASM_README.md).**

# Tiled fusion → simple RVV → output unrolling

Αφορά το ίδιο conv2_2 N32,C=K64,H=W16 και τις H1–H4 στα FLAT/NCHW/NHWC.
**Αποτέλεσμα:** 12/12 simple και 24/24 U2/U4 πραγματικά Spike PASS,
VLEN512 και 3 datasets. Επιπλέον simple H1 σε όλα τα layouts: VLEN2048 PASS.
Όλα πέρασαν και host model VLMAX17 / bounds oracle και τα δύο ABI compiles.
Δεν εντοπίστηκαν vector FMA ή whole-register vector spill instructions.
Τα 4 αριθμητικά regression tests πέρασαν. Δεν έγινε FPGA run.

Η βάση είναι **το τελικό tiled.c** κάθε περίπτωσης, με hash binding στο
ανεξάρτητο scalar numerical PASS. Τα input.c/pluto.c δεν χρησιμοποιούνται
ως υποκατάστατο της tiled βάσης.

## Κώδικες

Στο `conv/minivggnet/conv2_2/fwd_relu_bn_pool/four_variants_20261116/LAYOUT/Hx/rvv/`:

- `simple.c`: e32/m1 intrinsics, dynamic VL, χωρίς explicit unrolling.
- `fusion_rvv.h`: wrapper των πραγματικών RVV intrinsics και ξεχωριστό host μοντέλο.
- `simple.json`: αρχικό tiled hash, generator/header hashes, leaf loops, reductions,
  scalar fallbacks και validation binding.
- `u2.c`, `u4.c` και αντίστοιχα JSON: παράγονται από το gated `unroll.py`.

## Άξονες και αριθμητική

| Layout | Conv vector axis | Πρόσβαση | Output unroll axis |
|---|---|---|---|
| NCHW | x | contiguous I/O, broadcast W | y, ανεξάρτητες rows |
| FLAT | flattened spatial t | contiguous I/O, broadcast W | k, ανεξάρτητα channels |
| NHWC | input c reduction | contiguous I, strided W, scalar O seed | k, ανεξάρτητα channels |

Το NHWC διατηρεί το σημερινό Pluto order. Δεν μετατράπηκε σε inner output k.
Η παρουσία RVV instructions δεν αποτελεί απόδειξη ότι λύθηκε το πρόβλημα του
ιδανικού NHWC vector axis. Η convolution του NHWC χρησιμοποιεί vfredosum με
το προηγούμενο scalar O ως seed κάθε strip.

Το τοπικό Ara RTL περιέχει decode και ordered-reduction paths για VFREDOSUM
στο dispatcher, στο vmfpu και στο sldu. Τα paths/hashes καταγράφονται στο
[static RTL audit](../../../results/fusion/four_variants_20261116/RVV_ARA_SUPPORT.json).
Αυτός είναι έλεγχος πηγών· η αντιστοίχιση με το φορτωμένο bitstream και η
εκτέλεση στο πραγματικό FPGA παραμένουν για το hardware run.

Η BN mean/variance διατηρεί τη σειρά συσσώρευσης μέσω ordered reductions.
Τα multiply και add είναι χωριστά, με `-fno-fast-math -ffp-contract=off`.
Το scalar sqrtf/finalization παραμένει C, ώστε να διατηρηθεί και η υπάρχουσα
μετατροπή του double epsilon. Pool και argmax χρησιμοποιούν τις ίδιες
συγκρίσεις και προτεραιότητα ισοπαλίας P0>P2>P1>P3 του tiled source.

Στο FLAT/H1 οι odd-position pooling guards χρειάζονται ξεχωριστά step2
strips μετά την παραγωγή των Y του τρέχοντος strip. Οι διαιρέσεις των indices
ελέγχονται για σταθερό stride ανά residue class, χωρίς απώλεια των guards.

## Unrolling

Το script απαιτεί matching πραγματικό Spike PASS και για τις 12 simple
εκδόσεις. Unroll U2/U4 σε ανεξάρτητα output rows/channels, με cleanup loop.
Μόνο pure Conv MAC nests με ίδια, ανεξάρτητα bounds γίνονται jam.
Οι BN updates εκτελούνται με την αρχική σειρά ανά output. Δεν αλλάζουν cache
tile sizes, fusion groups ή vector axes. Το NHWC εξακολουθεί να μειώνει c.

Δεν πρόκειται ακόμη για accumulator hoisting σε όλη τη reduction chain.
Οι φορτώσεις/αποθηκεύσεις O παραμένουν στο MAC body, και ο compiler αποφασίζει
την κατανομή των registers. Η επίδραση στο FPGA πρέπει να μετρηθεί πριν
αποδοθεί όφελος στο unrolling ή στο fusion.

## Επαλήθευση και αναπαραγωγή

Το `rvv_validate.py prepare` κατασκευάζει standalone jobs, το `execute`
τρέχει στο coroni, χωρίς εξάρτηση από pycparser. Έλεγχοι:

1. Host semantic model με VLMAX=17, τρία datasets, full ανεξάρτητος oracle
   και bounds sanitizer. Αυτός ο έλεγχος **δεν εκτελεί RVV instructions**.
2. Πραγματικό RVV object compilation για Spike lp64d και FPGA lp64/Zve64f.
3. Assembly audit για ordered reductions, FMA και whole-register vector spills.
4. Πραγματικός Spike: byte-exact σύγκριση O/R/Xnorm/Y/P/PoolIdx και
   mean/variance/running statistics σε τρία datasets. Η αναφορά προέρχεται
   από το ήδη ανεξάρτητα ελεγμένο H3 tiled ανά layout, με matching hash.
   Τα μεγάλα expected.bin και binaries παραμένουν στο coroni.

```bash
python3 -B experiments/fusion/four_variants_20261116/vectorize.py
python3 -B experiments/fusion/four_variants_20261116/rvv_validate.py prepare
# Μεταφορά validation_rvv/ και rvv_validate.py στο αντίστοιχο remote experiment.
# Στο coroni:
python3 -u rvv_validate.py execute --jobs 6 --vlens 512 2048
# Αντιγραφή μόνο CHECKS.json/logs στα results/.../rvv, όχι μεγάλων binaries.

# Μετά το matching simple PASS, τοπικά:
python3 -B experiments/fusion/four_variants_20261116/unroll.py --factors 2 4
python3 -B experiments/fusion/four_variants_20261116/rvv_validate.py prepare --stage unroll
# Μεταφορά validation_unroll/ και του validator στο coroni, κατόπιν:
python3 -u rvv_validate.py execute --stage unroll --jobs 12 --vlens 512
# Αντιγραφή των reports στα results/.../unroll και τελικό hash binding:
python3 -B experiments/fusion/four_variants_20261116/rvv_finalize.py
python3 -B -m unittest discover -s experiments/fusion/four_variants_20261116 -p test_rvv.py -v
```

Ο εγκατεστημένος Spike χρειάζεται `--isa=rv64gcv_zfh` και το δικό του bin
στο PATH για το dtc. Ο compiler δέχεται επιπλέον zvfh, αλλά ο συγκεκριμένος
simulator δεν το δέχεται στο ISA string. Τα δύο startup failures κρατούνται
ως diagnostics, πριν από οποιαδήποτε numerical εκτέλεση.

Τα αποτελέσματα δεσμεύονται στα [RVV checks](../../../results/fusion/four_variants_20261116/rvv/CHECKS.json),
[unroll checks](../../../results/fusion/four_variants_20261116/unroll/CHECKS.json)
και [SUMMARY](../../../results/fusion/four_variants_20261116/SUMMARY.json).
Δεν έγινε FPGA execution ή cycle measurement. Οι Spike χρόνοι είναι χρόνοι
προσομοίωσης στο host, όχι εκτίμηση Ara cycles.
