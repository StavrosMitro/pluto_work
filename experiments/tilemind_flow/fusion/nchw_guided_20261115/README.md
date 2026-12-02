> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# NCHW conv1_2: maxfuse με .precut και επιλεκτικό .fst

2026-11-15. MiniVGGNet conv1_2, FP32 batch32, NCHW, C=K=32, H=W=32, 3×3 stride1 pad1. Forward → ReLU → training spatial BN.

**Μεταγενέστερη απόφαση:** κρατάμε ως βάση το αυτόματο maxfuse με στοχευμένο MAC interchange. Δεν υιοθετούμε ως απαίτηση το scalar fission ReLU/mean που έγινε στο παρόν .precut πείραμα· ο reduction χειρισμός μεταφέρεται στο RVV vectorization. Το παρόν report και τα C παραμένουν ως ιστορικό/επαληθευμένο πείραμα, όχι ως ήδη επιλεγμένος τελικός kernel. Βλ. ενότητα 3Β της [συγκεντρωτικής αναφοράς](../../../docs/FORWARD_FUSION.md).

**Και οι δύο δοκιμές παρήγαγαν αριθμητικά σωστό C με contiguous width MAC/ReLU pragmas. Η .precut εκδοχή κρατά κοινό εξωτερικό channel loop για όλο το pipeline και κοινά n,y για forward/ReLU/mean sum. Η .fst εκδοχή χωρίζει το πρόγραμμα σε τέσσερις εξωτερικές ομάδες.**

**Διευκρίνιση έναντι του αρχικού maxfuse:** δεν δηλώσαμε μόνο το ίδιο fusion ώστε το Pluto να βρει τη vector σειρά. Το .precut καθόρισε και τη σειρά MAC, συγχώνευσε bias/MAC/ReLU/mean μέσα στα κοινά n,y και χώρισε τη ReLU από το mean στο x loop. Η ιδέα του κοινού εξωτερικού k διατηρήθηκε, αλλά το τελικό fusion/fission δεν είναι πανομοιότυπο με το baseline. [Αναλυτική σύγκριση στην ενιαία αναφορά](../../../docs/FORWARD_FUSION.md).

## Ακριβές scope

Χρησιμοποιήθηκε το υπάρχον `/home/stavros/pluto/polycc`, χωρίς GLPK/DFP, χωρίς patches και χωρίς αλλαγή του input arithmetic. Αντιγράφηκε byte-identical η ήδη ελεγμένη [NCHW είσοδος](../../../conv/minivggnet/conv1_2/fwd_relu_bn/NCHW/pluto_fusion_20261115/from_vector_relu/input.c).

Έγινε **ένα Pluto invocation ανά εκδοχή**. Δεν ξαναπεράστηκε το fusion output από το Pluto. Δεν χρησιμοποιήθηκαν tiling, determine-tile-size, TileMind, RVV generation/unrolling ή FPGA execution.

| Εκδοχή | Output | Configuration | Πηγή καθοδήγησης |
|---|---|---|---|
| maxfuse + precut | [out.c](conv1_2/precut/out.c) | [.precut](conv1_2/precut/.precut) | Ρητές schedule coordinates ανά statement |
| maxfuse + fst | [out.c](conv1_2/fst/out.c) | [.fst](conv1_2/fst/.fst) | Τέσσερις ομάδες statements |

Η υποστήριξη των δύο configuration files είναι upstream, τεκμηριωμένη στο `/home/stavros/pluto/README.md:313` και υλοποιημένη στη `precut()` του `lib/pluto.c`. Τα logs και των δύο δοκιμών επιβεβαιώνουν `Forced custom fusion structure from .fst/.precut`.

## 1. Το schedule της .precut εκδοχής

Η επιθυμητή δομή δηλώθηκε ως:

```text
for k:
    αρχικοποίηση sum / sqsum
    for n:
        for y:
            vector x: bias seed
            for c, affine-r, affine-s:
                vector x: convolution MAC
            vector x: ReLU
            reduction x: mean sum
    mean scaling / running mean
    for n,y,x: variance sum
    variance scaling / running variance
    for n:
        inverse standard deviation
        for y:
            vector x: Xnorm και Y
```

Όλες οι φάσεις έχουν κοινό εξωτερικό **k**. Η παραγωγή forward, ReLU και BN mean accumulation μοιράζεται επιπλέον τα **n,y**. Το mean sum εκτελείται αφού παραχθεί η ReLU της συγκεκριμένης γραμμής, χωρίς να περιμένει να ολοκληρωθούν όλα τα channels ή όλος ο forward tensor.

Τα εσωτερικά x loops bias/MAC/ReLU/mean δεν συγχωνεύτηκαν όλα σε ένα: ο MAC έχει τις reductions του και το mean έχει scalar reduction εξάρτηση. Variance και normalization ακολουθούν την ολοκληρωμένη mean/variance του ίδιου channel. Δεν άλλαξε ο στατιστικός αλγόριθμος ή η σειρά n,y,x της FP32 accumulation ανά channel.

Το output έχει **4 stock vector pragmas**: bias, convolution MAC, ReLU και Xnorm/Y normalization. Τα mean/variance loops δεν έχουν pragma και δεν υλοποιήθηκαν νέες RVV reductions.

### Πόσο αυτόματη είναι αυτή η επιλογή

**Δεν ανακάλυψε μόνο του το Pluto αυτό το schedule.** Το δικό μας script παρήγαγε 11 schedule coordinates για καθένα από τα 14 statements:

```text
k, channel_phase, n, sample_phase, y, row_phase, c, affine_r, affine_s, x, operation_order
```

Οι άξονες που δεν υπάρχουν σε κάποιο statement αντικαθίστανται με scalar coordinates. Οι phase/order coordinates κρατούν τις απαραίτητες εξαρτήσεις. Οι διαστάσεις/όρια παραμένουν στο input.c· δεν κωδικοποιήθηκαν ως tile sizes. Οι αρχικές affine reduction coordinates διατηρούνται, ώστε να μη μεταβληθεί η σειρά προσθέσεων ανά output.

Άρα η δοκιμή χρησιμοποιεί ρητό σκελετό schedule μέσω upstream interface. Δεν αποδεικνύει νέο αυτόματο optimizer, ελάχιστο δυνατό configuration ή καθολικά μέγιστο/ταχύτερο fusion. Τα [STATEMENTS.json](conv1_2/precut/STATEMENTS.json) δείχνουν την αντιστοίχιση statement, αρχικών loop variables και δηλωμένων coordinates.

Κρατήθηκε `--maxfuse --notile --prevector --nounrolljam`, αλλά προστέθηκε **`--nointratileopt`** για να μην επανεπιλεγεί διαφορετική σειρά πάνω στο δηλωμένο schedule. Το prevector marking παρέμεινε ενεργό και τα pragmas παράχθηκαν από το Pluto. Δεν προστέθηκαν χειροκίνητα ούτε τροποποιήθηκε το παραγόμενο out.c.

Το CLooG προειδοποίησε για similar scattering functions: οι ανεξάρτητες αρχικοποιήσεις sum/sqsum έχουν τις ίδιες coordinates. Το παραγόμενο C τις εκτελεί πριν από τη χρήση τους και πέρασε τους αριθμητικούς/bounds ελέγχους. Δεν χρησιμοποιούμε αυτό ως γενική απόδειξη για οποιοδήποτε αυθαίρετο .precut.

## 2. Το grouping της .fst εκδοχής

Χρησιμοποιήθηκαν τέσσερις ομάδες, με **zero-based IDs** όπως απαιτεί το .fst:

| Ομάδα | IDs | Περιεχόμενο |
|---|---|---|
| 1 | 0,1,2 | Bias, MAC, ReLU |
| 2 | 3,4,5,9 | Mean initialization, accumulation, scaling, EMA mean |
| 3 | 6,7,8,10 | Variance initialization, accumulation, scaling, EMA variance |
| 4 | 11,12,13 | Inverse std, Xnorm, Y |

Η ένωση των ομάδων περιλαμβάνει ακριβώς μία φορά και τα 14 statements. Το πεδίο tile permission έχει τιμή 1, αλλά η εκτέλεση είναι `--notile`, οπότε δεν έγινε cache tiling.

Σε αυτή την εκδοχή δώσαμε μόνο grouping, όχι τη σειρά των loop axes. Το stock maxfuse/intra-tile heuristic έδωσε αυτόματα MAC/ReLU width pragmas για την πρώτη ομάδα. Το αποτέλεσμα έχει **4 top-level for nests**, ένα ανά ομάδα, αντί για τον ένα κοινό εξωτερικό k της precut εκδοχής.

Το output έχει 5 pragmas: bias, MAC, ReLU, invstd στον channel axis και Xnorm/Y στο width. Το επιπλέον pragma δεν σημαίνει καλύτερη απόδοση από τα 4 της precut εκδοχής.

Το forward/ReLU ολοκληρώνεται πριν από τις χωριστές BN ομάδες. Επομένως το .fst εδώ διορθώνει τη σειρά και περιορίζει το fission σε τέσσερις ομάδες, αλλά **δεν διατηρεί το forward+BN channel pipeline** της precut εκδοχής.

## Σύγκριση αποτελεσμάτων

| Κριτήριο | .precut | .fst |
|---|---|---|
| Κοινός εξωτερικός k όλων των φάσεων | Ναι | Όχι |
| Forward/ReLU/mean accumulation μέσα σε κοινά n,y | Ναι | Όχι, mean σε επόμενη ομάδα |
| Innermost contiguous width MAC | Ναι | Ναι |
| Contiguous width ReLU | Ναι | Ναι |
| Contiguous width Xnorm/Y | Ναι | Ναι |
| Αυτόματες RVV mean/variance reductions | Δεν υλοποιήθηκαν | Δεν υλοποιήθηκαν |
| Καθοδήγηση από δικό μας configuration | Ρητό schedule skeleton | Μόνο grouping |
| Πραγματικά LLC tiles / RVV unroll / FPGA timing | Δεν έγιναν | Δεν έγιναν |

Για τον στόχο κοινού εξωτερικού fusion **η precut εκδοχή είναι η πλησιέστερη ελεγμένη δομή που έχουμε μέχρι τώρα στο NCHW conv1_2**. Το .fst απαιτεί λιγότερη καθοδήγηση αλλά δίνει διαφορετικό tradeoff. Δεν έχει μετρηθεί ποιο είναι ταχύτερο, ούτε έχει επαληθευτεί ακόμη η γενίκευση σε conv2_2 ή άλλο layout.

## Έλεγχοι

**2/2 native programs PASS στον coroni**, το πρώτο/μοναδικό output κάθε configuration, με 3 datasets και bounds sanitizer. Για κάθε dataset ελέγχθηκαν **1.048.576 outputs**, όλα τα raw O/ReLU R, όλα τα Xnorm/Y, mean/variance και EMA running statistics.

Ο checker χρησιμοποιεί τον υπάρχοντα ανεξάρτητο forward oracle και scalar FP32 BN oracle. Περιλαμβάνει αρνητικά partial sums, θετικά/αρνητικά/μηδενικά outputs, μη μηδενικά running statistics και zero/nonzero variances. Flags: `-O2 -fno-fast-math -ffp-contract=off -fno-tree-vectorize -fno-unroll-loops -fsanitize=bounds -fno-sanitize-recover=bounds`.

[Πλήρες CHECKS.json](../../../results/fusion/nchw_guided_20261115/CHECKS.json). Επαληθεύτηκαν τοπικά και τα δύο source hashes.

Επιπλέον έγινε AST/access audit: τα marked MAC/ReLU και normalization accesses είναι contiguous ή invariant ως προς τον πραγματικό vector iterator. Τα [ACCESS_AUDIT.json της precut](conv1_2/precut/ACCESS_AUDIT.json) και [της fst](conv1_2/fst/ACCESS_AUDIT.json) καταγράφουν τους δείκτες και coefficients. Επαληθεύτηκε ένας top-level for nest στην precut έξοδο και τέσσερις στην fst.

Τα native checks δεν αποτελούν γενική απόδειξη bitwise FP ισοδυναμίας για οποιαδήποτε δεδομένα/NaN/Inf. Δεν υπάρχει ακόμη fused RVV kernel ή έλεγχος πραγματικών vector instructions/register allocation. Επίσης δεν μελετήθηκαν ακόμη οι τελικές cache bands/footprints μέσω TileMind για αυτή τη νέα μορφή.

## Αρχεία και αναπαραγωγή

- [run.py](run.py): αντιγράφει την ίδια ελεγμένη input.c, παράγει τα δύο upstream configuration files και εκτελεί ένα stock Pluto πέρασμα ανά περίπτωση.
- [cases.json](cases.json): metadata, input hashes, configuration και status.
- Ανά directory: input.c, out.c, command.json, pluto.log, resources.log, provenance.json, STATEMENTS.json, AUDIT.json, ACCESS_AUDIT.json και .precut ή .fst.

```sh
python3 experiments/fusion/nchw_guided_20261115/run.py
# Στον coroni, μετά τη μεταφορά των μικρών sources:
python experiments/fusion/minivggnet_forward_relu_bn_20261115/check.py --cases experiments/fusion/nchw_guided_20261115/cases.json --sources out.c --bounds --out-dir artifacts/fusion/nchw_guided_20261115 --jobs 2
```

Τα μεγάλα native binaries έμειναν στον coroni. Δεν τροποποιήθηκαν τα αρχικά layer inputs, τα upstream εργαλεία ή τα προηγούμενα FPGA kernels/plans.

[Συγκεντρωτική καταγραφή forward fusion](../../../docs/FORWARD_FUSION.md).
