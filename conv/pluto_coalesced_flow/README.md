# Pluto flow με coalescing (conv2_2, conv2_1, conv1_2, conv1_1)

Το [conv2_2](minivggnet/conv2_2) περιέχει τα 11 κελιά του MiniVGGNet με batch 32 και FP32. Κάθε κελί έχει `scalar.c`, `tiled.c`, `schedule.json`, `simple.c`, `rvv/`, `harness/` και `measurements.csv`. Το `tiled.c` προέρχεται από τον Pluto στο `~/pluto` (commit `dc46216`). Οι εντολές χρησιμοποιούν `--determine-tile-size --cache-size=2097152 --data-element-size=4` και τα flags του αντίστοιχου `pluto_flow`. Στα δύο `dWeights_reduction`, η ρητή επιλογή ενεργού intratile optimization αντιστοιχεί στο `--intratileopt`.

Η σύγκριση ανά kernel καταγράφει τις συνενώσεις, τα reduction περάσματα και τον εσωτερικό βρόχο του MAC. [Ανάλυση conv2_2](minivggnet/conv2_2/COALESCING_AND_REDUCTION.md)

Τα [updates ανά convolution layer](../../experiments/pluto_coalesced_flow/nonconv/UPDATE.md) ενημερώνουν βάρη και bias με Momentum SGD.

Στα FLAT κελιά η τελική επιλογή κρατά χωριστό τον `t` και χρησιμοποιεί το μικρότερο μετρημένο πλήθος reduction περασμάτων με αποτύπωμα έως 2 MiB. Το `fwd/FLAT` ξαναχρησιμοποιεί το αρχικό schedule και τους αρχικούς RVV emitters. Τα `dInput/FLAT` και `dWeights_reduction_flat` έχουν ένα reduction πέρασμα ανά output tile. [Επιλογές FLAT](investigation/flat_selection.tsv)

## Vector-register output stationarity

Ο στόχος του coalescing σε όλα τα convolution kernels είναι να μειώσει τα reduction περάσματα ανά output tile, με αποτύπωμα MAC tile έως 2 MiB. Όταν το RVV διανυσματοποιεί κατά μήκος της εξόδου, κάθε lane συσσωρεύει διαφορετικό στοιχείο. Αν το schedule έχει πολλά reduction tiles, κάθε accumulator μένει σε register για ένα πέρασμα. Στο τέλος του περάσματος ο MAC γράφει τις partial sums στον πίνακα εξόδου και τις ξαναφορτώνει στο επόμενο. Αυτή είναι **output stationarity σε επίπεδο reduction tile**. Η cache μπορεί να εξυπηρετήσει αυτές τις προσπελάσεις. [Αρχικό `dInput/NHWC` με δύο περάσματα](../pluto_flow/minivggnet/conv2_2/dInput/NHWC/rvv/m1_un1_uh3_uw10_uv1.c#L65)

Με **ένα reduction tile ανά output tile**, το RVV lowering επιτυγχάνει **vector-register output stationarity για το πλήρες reduction**. Για κάθε vector block εξόδου, ο MAC φορτώνει μία φορά την αρχική τιμή του accumulator, εκτελεί όλα τα `vfmacc` και γράφει μία φορά το τελικό άθροισμα. Αυτό ισχύει σε **26 από τα 41 κελιά**, μεταξύ άλλων στα `fwd`, `fwd_fused_conv_relu`, `dInput` και `dWeights_pluto_order/NCHW` με ένα πέρασμα. Στα **7 κελιά με πολλά περάσματα** το ίδιο RVV μοτίβο επαναλαμβάνεται ανά reduction tile. [Forward](minivggnet/conv2_2/fwd/NHWC/simple.c#L36) · [dInput](minivggnet/conv2_2/dInput/NHWC/simple.c#L81) · [dWeights NCHW](minivggnet/conv2_2/dWeights_pluto_order/NCHW/simple.c#L43) · [dWeights NHWC με πολλά περάσματα](minivggnet/conv2_2/dWeights_pluto_order/NHWC/simple.c#L33)

Στα **8 κελιά `dWeights_reduction_NCHW` και `dWeights_reduction_flat`** το ένα tile καλύπτει επίσης όλο το reduction. Εδώ οι lanes συσσωρεύουν διαφορετικούς όρους του ίδιου βάρους. Οι partial sums μένουν σε vector registers και συνδυάζονται με `vfredusum.vs` στον επίλογο, πριν από την τελική ενημέρωση του `dW`. [Horizontal NCHW](minivggnet/conv2_2/dWeights_reduction_NCHW/simple.c#L32) · [Horizontal FLAT](minivggnet/conv2_2/dWeights_reduction_flat/simple.c#L53)

| Kernel | conv2_2 | conv2_1 | conv1_2 | conv1_1 |
| --- | ---: | ---: | ---: | ---: |
| `fwd/NHWC` | 1 | 1 | 1 | 1 |
| `fwd/NCHW` | 1 | 1 | 1 | 1 |
| `fwd/FLAT` | 18 | 9 | 9 | 1 |
| `fwd_fused_conv_relu/NHWC` | 1 | 1 | 1 | 1 |
| `dInput/NHWC` | 1 | 1 | 1 | — |
| `dInput/NCHW` | 1 | 1 | 1 | — |
| `dInput/FLAT` | 1 | 1 | 1 | — |
| `dWeights_pluto_order/NHWC` | 3 | 2 | 8 | 8 |
| `dWeights_pluto_order/NCHW` | 1 | 1 | 1 | 1 |
| `dWeights_reduction_NCHW` | 1 | 1 | 1 | 1 |
| `dWeights_reduction_flat` | 1 | 1 | 1 | 1 |

Ο πίνακας δείχνει τα reduction περάσματα ανά output tile στα ενεργά coalesced schedules. Για σύγκριση, στο αρχικό `dInput` τα NCHW και FLAT είχαν 24 περάσματα στα `conv2_2` και `conv2_1` και 12 στο `conv1_2`. Το αρχικό NHWC είχε αντίστοιχα 2, 2 και 1. [Επαλήθευση των ενεργών schedules](investigation/selection_confirmed.tsv) · [Ανάλυση conv2_2](minivggnet/conv2_2/COALESCING_AND_REDUCTION.md) · [Ανάλυση conv2_1](minivggnet/conv2_1/COALESCING_AND_REDUCTION.md) · [Ανάλυση conv1_2](minivggnet/conv1_2/COALESCING_AND_REDUCTION.md)

## Άλλα layers (2026-12-10)

Τα [conv2_1](minivggnet/conv2_1) (11 κελιά), [conv1_2](minivggnet/conv1_2) (11) και [conv1_1](minivggnet/conv1_1) (8, χωρίς dInput) ακολουθούν την ίδια διαδικασία: μελέτη όλων των συνενώσεων με τις ίδιες εντολές Pluto, ίδιος κανόνας επιλογής (αποτύπωμα ≤ 2 MiB, λιγότερα reduction περάσματα), `tiled.c` από τον Pluto, harness του `pluto_flow` με τις αλλαγές του conv2_2, `simple.c` και register blocks από τον ίδιο generator. Οι `generate_tiled.py`, `generate_unrolls.py` και `verify.py` είναι ίδια αρχεία σε όλα τα layers· οι διαστάσεις προκύπτουν από το όνομα του καταλόγου. Από το audit της 2026-12-10 ο generator έχει δικούς του MAC emitters (βλ. παρακάτω). Από το `pluto_flow` κρατά μόνο τη βασική κλάση, τα μέγιστα register blocks και τους αρχικούς emitters του `fwd/FLAT`. Σε 7 κελιά των conv1_x το schedule του κανόνα χρειάστηκε νέο lowering (p-tiles σε boxes, t-tiles στο FLAT dInput) και σε 3 dWeights NHWC το συνενωμένο `n,h,w`. Ανάλυση ανά layer στο `COALESCING_AND_REDUCTION.md` του καταλόγου του. [Διερεύνηση](investigation/README.md)

## Audit 2026-12-10: schedule, RVV, builder

- **Αυστηρός έλεγχος schedule**: ο `generate_unrolls.py` ελέγχει σε κάθε κελί, και στο `fwd/FLAT`, το `schedule.json` απέναντι στο `pluto.log` και στο παγωμένο schedule της επιλογής ([selected_schedules.json](investigation/selected_schedules.json), [freeze_schedules.py](investigation/scripts/freeze_schedules.py)). Ελέγχει τα πλάτη και τη σειρά των ενεργών tile loops για init, MAC και epilogue. Ξαναπαίζει επίσης τα t-tiles και τα boxes των p-tiles. Σε ασύμβατο schedule σταματά πριν γράψει οτιδήποτε, με σφάλμα που ονομάζει layer, κελί, statement και συντεταγμένη. `--check-only` κάνει μόνο τους ελέγχους. Tests: [test_generate_unrolls.py](investigation/scripts/test_generate_unrolls.py).
- **RVV emitters**:
  - Οι διαιρέσεις, τα υπόλοιπα, τα min/max και οι σταθεροί pointers υπολογίζονται έξω από τον εσωτερικό MAC. Το reduction τρέχει σε nested βρόχους με την ίδια σειρά FMA ανά έξοδο.
  - Τα `db`/`sp`/`grouped_sp` κάνουν πραγματικό double buffering: αρχική φόρτωση, εναλλαγή groups, επίλογος.
  - Τα horizontal dWeights φορτώνουν κάθε tap αντί για `vfslide1down` υπό `tu`. Το `vfredusum.vs` μένει στον επίλογο.
  - Το `fwd/FLAT` κρατά τους αρχικούς emitters.
  - Στατικός έλεγχος και disassembly: [lint_rvv.py](investigation/scripts/lint_rvv.py).
- **Επιβεβαίωση επιλογής**: [confirm_selection.py](investigation/scripts/confirm_selection.py) → [selection_confirmed.tsv](investigation/selection_confirmed.tsv). Ξεχωρίζει τα ελάχιστα περάσματα από την ισοπαλία ή τη διαφορά στα output tiles, και το byte-for-byte ίδιο `tiled.c` από το ίδιο σώμα Pluto.
- **Builder/collector** ([experiments/pluto_coalesced_flow/conv2_2_board](../../experiments/pluto_coalesced_flow/conv2_2_board)): `--layer` για τα 4 layers. Το expected blob κρατιέται σε cache με κλειδί τα hashes του scalar, του harness, των headers, του dataset, των flags και των εργαλείων. Κάθε Spike verdict δένεται με τα hashes του source, του bundle, του harness και του expected, και με το VLEN. Ο collector μεταφέρει verdict μόνο σε board task με τα ίδια hashes. Tests: `test_build_collect.py`.
- Εντολές και logs: [investigation/validation_audit](investigation/validation_audit), [run_audit_checks.sh](investigation/scripts/run_audit_checks.sh).

## Harness: προετοιμασία dInput (2026-12-10)

Στο `harness/check.h` τα `prepare_dinput_weights` και `pad_dO_data` ήταν weak αναφορές που ελέγχονταν για 0. Στο FPGA οι διευθύνσεις τους διαβάζονται από το `.got`, που το linker script βάζει μετά το `.bss`, και η `main()` μηδενίζει το `[__bss_start, timer)` πριν τρέξει. Στον πιλότο του L2_V1024 το dInput/NHWC έδωσε `packing=0` με το packing μέσα στο `padding`. Τώρα είναι weak **ορισμοί** με την παλιά συμπεριφορά ως default (κανένα packing, `CHECK_PAD` για padding) και οι κλήσεις είναι άμεσες· τα RVV sources τους αντικαθιστούν. Στο Spike το RVV `simple.c` δίνει ξανά ξεχωριστό `packing`.

## Παραγωγή

Εκτέλεσε από τη ρίζα του project.

```bash
layer=conv/pluto_coalesced_flow/minivggnet/conv2_2
python3 -B "$layer/generate_tiled.py"
python3 -B "$layer/generate_unrolls.py"
```

Και οι δύο generators δέχονται `--cell dInput/NHWC` ή οποιοδήποτε άλλο κελί. Ο δεύτερος ελέγχει και διαβάζει τα όρια από το schedule του Pluto και κρατά την επιλογή register blocks του υπάρχοντος `pluto_flow`. Παράγει ένα `simple.c` και όλα τα maximal register blocks των υποστηριζόμενων schedules στους VLEN 512, 1024, 2048 και 4096. Τα CSV έχουν παραμέτρους LMUL, unroll factors, χρήση registers και κατάσταση μετρήσεων FPGA.

Το `generate_unrolls.py --simple-only --cell <κελί>` παράγει το βασικό `simple.c`. Για τα τρία επιλεγμένα dWeights NCHW/NHWC, αυτό είναι το σημείο παράδοσης για το επόμενο μοντέλο. [Κανόνες για το prompt του register blocking](minivggnet/conv2_2/RVV_UNROLL_PROMPT.md)

Στα output-stationary schedules οι vector accumulators φορτώνονται στην αρχή του MAC tile και γράφονται στο τέλος του. Στα horizontal reductions το `vfredusum.vs` συνδυάζει τις lanes στο τέλος του reduction tile. Τα groups χρησιμοποιούν έως 32 vector registers. Οι περιπτώσεις πλήρους και τελευταίου μικρού strip χρησιμοποιούν το αντίστοιχο VL.

## dInput NHWC

Το padding του `dO` και η προετοιμασία των βαρών προηγούνται της συνέλιξης. Το εξωτερικό `W` έχει διάταξη RSCK. Η προετοιμασία κάνει rotation 180° και packing σε μία διέλευση, με `W_RSKC[r][s][k][c] = W[2-r][2-s][c][k]`. Στο RVV path το packing χρησιμοποιεί `vle32.v` κατά μήκος του `k` και `vsse32.v` για το transpose στον packed πίνακα. Ο Pluto διαβάζει το packed access στο `scalar.c`. Οι lanes του MAC αντιστοιχούν στα συνεχόμενα `c` του packed πίνακα και φορτώνονται με `vle32.v`. Το harness χρονομετρά χωριστά το packing. [Σύγκριση scalar και RVV packing στο Spike](investigation/dinput_nhwc_rvv_packing.tsv)

Η επιλεγμένη συνένωση χρησιμοποιεί `p = 16*n + h` και `q = 3*r + s`, με χωριστούς `w,c,k`. Με την ίδια εντολή του `pluto_flow`, ο Pluto βάζει pragma στον εσωτερικό `c` και παράγει output tile `p=32, w=16, c=64`. Το tile έχει **ένα πέρασμα** για τους 576 όρους και αποτύπωμα **434 KiB**. Το RVV `simple.c` προκύπτει από το νέο tiled schedule και τρέχει το `q` ως nested βρόχους `r, s, k` μέσα στα ίδια όρια. [Scalar και packing](minivggnet/conv2_2/dInput/NHWC/scalar.c) · [Tiled MAC](minivggnet/conv2_2/dInput/NHWC/tiled.c#L64) · [RVV](minivggnet/conv2_2/dInput/NHWC/simple.c#L60)

## Έλεγχοι

```bash
work=$(mktemp -d)
python3 -B "$layer/verify.py" host --out "$work/host"
python3 -B "$layer/verify.py" compile --out "$work/compile"
python3 -B "$layer/verify.py" spike --coverage --out "$work/spike"
```

Ο host συγκρίνει κάθε `scalar.c` και `tiled.c` με την αρχική scalar αναφορά σε τρία datasets. Το cross-compile χρησιμοποιεί `rv64imafc_zve64f/lp64`. Το Spike ελέγχει κάθε `simple.c` σε τέσσερα VLEN και, με `--coverage`, τις παραλλαγές που περνούν κάθε κώδικα των emitters (modes × LMUL, block tails, strips, double-buffer επίλογοι, banks). Οι δύο horizontal reductions χρησιμοποιούν το όριο σφάλματος του αρχικού harness. Τα υπόλοιπα κελιά απαιτούν bitwise ισότητα. [Διερεύνηση, αρχεία C και εντολές](investigation/README.md)
