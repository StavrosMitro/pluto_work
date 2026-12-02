> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# dWeights στο board: αριθμητικά FAIL στους Flat/NCHW kernels με reduction

Ημερομηνία: 2026-11-04. Στιγμιότυπο του sweep [`fpga/dweights_n32_exhaustive`](../../experiments/fpga/dweights_n32_exhaustive/RUNNING.md)
στις 17:24: **91/618 runs, 57 PASS, 32 αριθμητικά FAIL, 2 TIMEOUT**, όλα στο L2_V1024 (2 lanes, VLEN 1024).
Το sweep συνεχίζει (άλλη συνεδρία). Για την ανάλυση δεν έγινε καμία πρόσβαση στο board.

## Περίληψη

- Αποτυγχάνουν **μόνο** οι direct Flat/NCHW kernels, που κάνουν reduction με `vfredusum.vs` και slides.
  NHWC (21/21) και im2col + GEMM (2/2) περνούν.
- Οι ίδιοι kernels **περνούν στον Spike** με VLEN 1024, και ο κώδικας είναι σύμφωνος με την προδιαγραφή του
  RVV. Η διαφορά είναι στο πώς εκτελεί ο Ara.
- Τα FAIL χωρίζονται σε **δύο ανεξάρτητες ομάδες**:
  - **A:** όταν το VL είναι μικρότερο από το VLMAX σε όλη τη συνάρτηση (NCHW conv2_2), αποτυγχάνουν
    **όλοι**: 11 FAIL + 2 TIMEOUT στους 13. Ύποπτο: το reduction (`vfredusum.vs`) με VL < VLMAX, δηλαδή
    χειρισμός των tail elements.
  - **B:** χωρίς κανένα tail element, αποτυγχάνει μόνο το pipeline με τους 4 input buffers (`sl_pipe`):
    16/26, κυρίως με Uk ≥ 2 ή LMUL = 2. Εδώ τα tail elements δεν μπορεί να φταίνε.
- Τα FAIL **δεν** προέρχονται από τις αλλαγές της 2026-11-04: τα NCHW `rvv.c` είναι byte-για-byte ίδια με
  τον αρχικό generator. Είναι η πρώτη φορά που αυτοί οι kernels τρέχουν σε hardware.

## Δεδομένα

Kernels του suite στο L2_V1024 (VLMAX = 32 floats σε m1, 64 σε m2, 128 σε m4).

| Layout | Layer | LMUL | Περίπτωση | Schedule | PASS | FAIL | TIMEOUT |
|---|---|---|---|---|---:|---:|---:|
| Flat | conv1_2 | m1 | πλήρη strips (1088 = 34·32) | sl | 4 | 0 | 0 |
| Flat | conv1_2 | m1 | πλήρη strips | sl_pipe | 3 | 5 | 0 |
| Flat | conv1_2 | m2 | πλήρη strips | sl | 4 | 1 | 0 |
| Flat | conv1_2 | m2 | πλήρη strips | sl_pipe | 0 | 2 | 0 |
| Flat | conv1_2 | m4 | μερικό τελευταίο strip | sl | 2 | 0 | 0 |
| Flat | conv2_2 | m1 | πλήρη strips (288 = 9·32) | sl | 4 | 1 | 0 |
| Flat | conv2_2 | m1 | πλήρη strips | sl_pipe | 4 | 4 | 0 |
| Flat | conv2_2 | m2 | μερικό τελευταίο strip | sl | 4 | 1 | 0 |
| Flat | conv2_2 | m2 | μερικό τελευταίο strip | sl_pipe | 0 | 2 | 0 |
| Flat | conv2_2 | m4 | μερικό τελευταίο strip | sl | 2 | 0 | 0 |
| NCHW | conv1_2 | m1 | VL = VLMAX (Q = 32) | sl | 4 | 0 | 0 |
| NCHW | conv1_2 | m1 | VL = VLMAX | sl_pipe | 3 | 5 | 0 |
| **NCHW** | **conv2_2** | m1 | **VL < VLMAX (Q = 16)** | sl | **0** | **3** | **2** |
| **NCHW** | **conv2_2** | m1 | **VL < VLMAX** | sl_pipe | **0** | **8** | 0 |

**Επαναληψιμότητα:** ο Flat conv1_2 `k4c2r1s3` (sl_pipe) έδωσε 2935, 2936 και 2935 λάθος στοιχεία από τα 9.216,
μία φορά στο sweep και δύο σε απομονωμένα runs με reprogramming
([diagnostics/isolated_20261104_165300](../../results/conv/fpga/dweights_n32_exhaustive/diagnostics/isolated_20261104_165300/latest.json)).
Το ίδιο binary περνά στον Spike με VLEN 1024
([diagnostics/20261104_164944](../../results/conv/fpga/dweights_n32_exhaustive/diagnostics/20261104_164944/spike_v1024.json)).

## Τι αποκλείεται

| Υπόθεση | Γιατί αποκλείεται |
|---|---|
| Οι σημερινές αλλαγές του generator | Τα NCHW `rvv.c` δεν άλλαξαν και αποτυγχάνουν περισσότερο από τα Flat |
| Reprogramming ή φόρτωση του binary | Ίδιο αποτέλεσμα σε απομονωμένα runs με reprogramming σε κάθε binary |
| Λάθος σημασιολογία του κώδικα | Περνά στον Spike: έλεγχος όλου του dW με ακέραια αναφορά |
| Στρογγυλοποίηση από τη σειρά του reduction | X ∈ [−4, 4], dO ∈ [−5, 5]: κάθε μερικό άθροισμα είναι ακέραιος με \|τιμή\| ≤ 32·32·32·20 = 655.360 < 2²⁴, άρα ακριβής σε float για οποιαδήποτε σειρά. Τα λάθος στοιχεία είναι 30–40% |
| Ο compiler | Δεν προσθέτει vector εντολές και δεν υπάρχουν vector/FP spills ([PLACEMENT_AUDIT.md](PLACEMENT_AUDIT.md)) |
| Παράβαση της προδιαγραφής | `tu` όπου χρειάζεται, register groups ευθυγραμμισμένα στο LMUL, καμία μη επιτρεπτή επικάλυψη (το in-place `vfslide1down` επιτρέπεται) |
| Γενικό WAR hazard | Το compact `sl` γράφει και διαβάζει τον ίδιο register σε απόσταση 1 εντολής και περνά σχεδόν πάντα. Η ελάχιστη απόσταση WAR δεν ξεχωρίζει PASS από FAIL |

## Ομάδα A: tail lanes και reduction

Στο NCHW conv2_2 το VL είναι 16 σε όλη τη συνάρτηση, ενώ το VLMAX είναι 32. Οι lanes 16–31 κάθε register είναι
tail lanes. Ο μηδενισμός, τα FMAs, τα slides και το `vfredusum.vs` τρέχουν όλα με VL = 16 και `tu`.

- Στο Flat με μερικό τελευταίο strip το VL είναι επίσης μικρότερο από το VLMAX, αλλά μόνο σε αυτό το strip:
  FMAs και slides με VL < VLMAX, ενώ το reduction τρέχει με το πλήρες VL. Αυτοί οι kernels **περνούν** σχεδόν
  όλοι (10/12 sl).
- Το NCHW conv2_2 του **dInput** έχει επίσης VL < VLMAX και περνά στο board. Χρησιμοποιεί `ta` και δεν έχει
  reduction.

Άρα τα FMAs, τα slides και τα loads με VL < VLMAX δουλεύουν. **Ύποπτο είναι το `vfredusum.vs` με VL < VLMAX**:
για παράδειγμα, να αθροίζει ή να διαβάζει και τις tail lanes, που δεν έχουν μηδενιστεί. Δεύτερος ύποπτος είναι
ο χειρισμός του `tu`. Τα 2 TIMEOUT (κόλλημα του hardware, kernels με 30 accumulators) είναι στην ίδια ομάδα.

## Ομάδα B: pipeline με 4 input buffers (sl_pipe)

Χωρίς tail lanes, αποτυγχάνει το sl_pipe όταν Uk ≥ 2 σε m1 ή σε οποιοδήποτε m2. Με Uk = 1 σε m1 περνά
(Flat/NCHW conv1_2: `k1c3r3s3`, `k1c4r2s3`, `k1c8r1s3`). Απόσπασμα από τον αποτυχημένο Flat conv1_2
`k2c1r3s3` (m1, buffers v18–v21, G στους v22–v23):

```
vle32.v v18                 γραμμή 0
vfmacc.vv v0, v18, v22
vfslide1down.vf v19, v18
vfslide1down.vf v20, v19
vle32.v v21                 early load της γραμμής 1
vfmacc.vv v1, v18, v23      2ο FMA που διαβάζει τον v18 (Uk = 2)
vfmacc.vv v6/v7,  v19, …
vfmacc.vv v12/v13, v20, …
vfmacc.vv v2, v21, v22      γραμμή 1
vfslide1down.vf v18, v21    ξαναγράφει τον v18
vfslide1down.vf v19, v18    ξαναγράφει τον v19
vle32.v v20                 ξαναγράφει τον v20 (early load της γραμμής 2)
```

Με Uk ≥ 2 ή m2, κάθε buffer διαβάζεται για περισσότερο χρόνο από `vfmacc.vv` που έχουν **δύο** vector
τελεστές, ενώ το early load και τα slides γράφουν παράλληλα τους υπόλοιπους buffers. Το dInput χρησιμοποιεί το
ίδιο pipeline με `vfmacc.vf` (ένας vector τελεστής) και περνά. Ύποπτο: χειρισμός εξαρτήσεων στον Ara για αυτό
το συγκεκριμένο μοτίβο: early load, slides και `vfmacc.vv`, όπου ο buffer είναι ο vs1.

## Διαγνωστικό σχέδιο

Τέσσερις παραλλαγές, αριθμητικά ισοδύναμες, που θα ελεγχθούν πρώτα στον Spike. Περίπου 10 runs μόνο στο
L2_V1024, λίγα λεπτά στο board.

| Δοκιμή | Kernel (σήμερα FAIL) | Αλλαγή | Αν περάσει, φταίει |
|---|---|---|---|
| A1 | NCHW conv2_2 `k7c1r1s3` sl | `ta` αντί για `tu` (στο NCHW το VL είναι σταθερό, οπότε τα tails δεν χρειάζονται) | ο χειρισμός του `tu` |
| A2 | ίδιος | μηδενισμός των accumulators με VL = VLMAX, reduction με VL = VLMAX (οι tail lanes μένουν 0) | το reduction με VL < VLMAX |
| B1 | Flat conv1_2 `k4c2r1s3` sl_pipe | αντιμετάθεση τελεστών: `vfmacc.vv acc, G, buf` (ο buffer ως vs2, όπως στο dInput) | η ανάγνωση του vs1 |
| B2 | ίδιος | early load μετά τα FMAs της γραμμής | η επικάλυψη του early load με τα FMAs |

Αν περάσει κάποια παραλλαγή, γίνεται αλλαγή του generator. Αν όχι, το sl_pipe και τα reductions με
VL < VLMAX βγαίνουν από το suite μέχρι να βρεθεί η αιτία.

## Επίπτωση στο sweep που τρέχει

- Τα **PASS είναι έγκυρα**: έχει ελεγχθεί όλο το dW, άρα οι κύκλοι τους μετρούν.
- Τα **FAIL δεν έχουν έγκυρους κύκλους**. Η σύγκριση μέσα στο Flat/NCHW είναι ελλιπής, γιατί ο καλύτερος
  kernel μπορεί να είναι ανάμεσα σε αυτούς που αποτυγχάνουν.
- Πρόβλεψη για τα 525 runs που απομένουν (από τη σημερινή εικόνα):

| Ομάδα | Runs | Αναμενόμενο |
|---|---:|---|
| A: NCHW με VL < VLMAX | 75 | όλα FAIL/TIMEOUT |
| B: sl_pipe χωρίς tails | 138 | ~60% FAIL |
| sl χωρίς tails ή Flat με μερικό strip | 148 | σχεδόν όλα PASS |
| NHWC, im2col | 164 | PASS |

Άρα περίπου 150–200 runs (~1 ώρα στο board) αναμένεται να μη δώσουν έγκυρο αποτέλεσμα.

## Αποφάσεις

1. Σταματάει ή συνεχίζει το τρέχον sweep (ή συνεχίζει μόνο για NHWC/im2col);
2. Ετοιμάζονται τοπικά οι παραλλαγές A1, A2, B1, B2 για το διαγνωστικό run, όταν το board είναι ελεύθερο;

## Αρχεία

- Μετρήσεις: [measurements_total.csv](../../results/conv/fpga/dweights_n32_exhaustive/measurements_total.csv),
  [NUMERICAL_FAILURES.json](../../experiments/fpga/dweights_n32_exhaustive/NUMERICAL_FAILURES.json).
- Πηγές kernels: `dweights/rvv_unrolled/<layout>_<layer>_n32/<kernel>/rvv.c`.
- Generator: [dweights/unroll_kernels.py](../../conv/minivggnet/_shared/dweights/unroll_kernels.py) (sl_pipe: `Emitter.chunk`, reduction:
  `Emitter.region`).
