# conv2_2 — Μελέτη loop coalescing και reduction tiles

Η μελέτη καλύπτει **278 εκτελέσεις Pluto για τα 11 kernels** του `conv2_2`, με batch 32 και FP32. Για κάθε κελί επανεκτελέστηκε το αρχικό scalar του `pluto_flow`, το ενεργό scalar του `pluto_coalesced_flow` και οι συνενώσεις γειτονικών διαστάσεων εξόδου και reduction. Η συνένωση αντικαθιστά τους αντίστοιχους βρόχους με έναν δείκτη mixed radix και διατηρεί τη διάταξη των στοιχείων στη μνήμη. Το NHWC κρατά χωριστό το `k`. Στο `dInput/NHWC` οι δοκιμές coalescing χρησιμοποιούν rotation 180° των taps πριν από το SCoP, με βάρη RSCK. Στο fused forward δοκιμάζεται η ReLU σε χωριστό βρόχο και μετά τον τελευταίο όρο του MAC.

Για κάθε κελί χρησιμοποιούνται τα αποθηκευμένα flags του ενεργού flow, με `--determine-tile-size`, cache budget **2 MiB** και στοιχεία 4 bytes. Οι εντολές αντιστοιχούν στα flags του αρχικού `pluto_flow`, με ενεργό `--intratileopt` στα δύο horizontal `dWeights_reduction`. Η εντολή είναι ίδια για το baseline και τις συνενώσεις κάθε κελιού. Οι παλιότερες μετρήσεις των horizontal schedules με διαφορετικά flags βρίσκονται στον ιστορικό πίνακα. [Ιστορική διερεύνηση](../../investigation/README.md)

## Τι μετρήθηκε

- **Reduction περάσματα ανά output tile** είναι οι διαφορετικοί συνδυασμοί των tile δεικτών που επισκέπτονται οι όροι του ίδιου reduction. Ο υπολογισμός εφαρμόζει τα affine tile expressions του Pluto σε όλους τους πραγματικούς όρους. Για παράδειγμα, το `q/8` για `q=0…575` δίνει 72 περάσματα. Για skewed συντεταγμένες χρησιμοποιείται ο συνδυασμός όλων των tile δεικτών του reduction.
- **Αποτύπωμα MAC tile** είναι τα μοναδικά FP32 bytes των δύο operands και του accumulator σε ένα tile. Καταγράφεται επίσης το αποτύπωμα όταν το ίδιο output tile εκτελεί ολόκληρο το reduction. Αυτό δείχνει πότε το πλήρες reduction χωρά θεωρητικά στο budget. Η εκτίμηση αφορά τις προσπελάσεις του MAC. Η προετοιμασία, η έξοδος της ReLU και η κίνηση σε cache lines του Ara μετρώνται χωριστά.
- **Vector pragma στο MAC** σημαίνει ότι ο εσωτερικός βρόχος που εκτελεί το `+=` έχει `#pragma vector always`. Στα horizontal dWeights το pragma αφορά ανεξάρτητα βάρη εξόδου, όταν υπάρχει. Το RVV horizontal reduction χρησιμοποιεί lanes στον χωρικό άξονα `w` ή `t`.

## Σύγκριση ανά kernel

| Kernel | Δοκιμές | Reduction άξονες | Baseline | Ενεργό flow | Λιγότερα περάσματα | Output tiles υποψηφίου | Αποτύπωμα MAC | Εσωτερικός βρόχος με pragma |
| --- | ---: | --- | ---: | ---: | --- | ---: | ---: | --- |
| `fwd/NHWC` | 18 | `r,s,c` | 71 | 1 | **1** [ενεργό](../../investigation/trials/conv2_2_kernel_coalescing/active/fwd/NHWC/tiled.c) | 16 | 434,0 KiB | `k` |
| `fwd/NCHW` | 34 | `c,r,s` | 18 | 1 | **1** [ενεργό](../../investigation/trials/conv2_2_kernel_coalescing/active/fwd/NCHW/tiled.c) | 64 | 185,0 KiB | `w` |
| `fwd/FLAT` | 18 | `c,r,s` | 18 | 18 | **18** [αρχικό](fwd/FLAT/tiled.c) | 4 | 854,9 KiB | `t` |
| `dInput/NHWC` | 18 + 16 packed | `r,s,k` | 2 | 1 | **1** [ενεργό packed](dInput/NHWC/tiled.c)¹ | 16 | 434,0 KiB | `c` |
| `dInput/NCHW` | 34 | `k,r,s` | 24 | 1 | **1** [ενεργό](../../investigation/trials/conv2_2_kernel_coalescing/active/dInput/NCHW/tiled.c) | 64 | 185,0 KiB | `w` |
| `dInput/FLAT` | 18 | `k,r,s` | 24 | 1 | **1** [`nc_t__k_r_s`](dInput/FLAT/tiled.c) | 64 | 189,5 KiB | `t` |
| `dWeights_pluto_order/NHWC` | 18 | `n,h,w` | 512 | 3 | **3** [`rs_c_k__nh_w`](dWeights_pluto_order/NHWC/tiled.c) | 1 | 2 011,5 KiB | `k` |
| `dWeights_pluto_order/NCHW` | 34 | `n,h,w` | 1024 | 1 | **1** [`kc_rs__n_h_w`](dWeights_pluto_order/NCHW/tiled.c) | 128 | 1 329,1 KiB | `x` |
| `dWeights_reduction_NCHW` | 34 | `n,h,w` | 1024 | 1 | **1** [`kc_rs__n_h_w`](dWeights_reduction_NCHW/tiled.c) | 128 | 1 329,1 KiB | `x` |
| `dWeights_reduction_flat` | 18 | `n,t` | 1152 | 1 | **1** [`kc_rs__n_t`](dWeights_reduction_flat/tiled.c) | 128 | 1 341,1 KiB | `x` |
| `fwd_fused_conv_relu/NHWC` | 34 | `r,s,c` | 71 | 1 | **1** [ενεργό](../../investigation/trials/conv2_2_kernel_coalescing/active/fwd_fused_conv_relu/NHWC/tiled.c) | 16 | 434,0 KiB | `k` |

¹ Το ενεργό `dInput/NHWC/tiled.c` είναι byte-for-byte το αρχειοθετημένο `trials/dinput_nhwc_rvv_packing/active`. Με τη δοκιμή `nh_w_c__rs_k` της μελέτης packed (`dinput_nhwc_packed_flow.tsv`) έχει **ίδιο σώμα Pluto** (ίδιος κώδικας από τις δηλώσεις `t1…` και μετά) αλλά όχι ίδιο πλήρες αρχείο: ο πρόλογος του ενεργού περιέχει το RVV packing RSCK → RSKC του `scalar.c`. Όλα τα υπόλοιπα κελιά έχουν `tiled.c` byte-for-byte ίδιο με την αρχειοθετημένη δοκιμή τους.

Η στήλη «Λιγότερα περάσματα» επιλέγει ανά κελί το μικρότερο πλήθος reduction tiles με αποτύπωμα MAC έως 2 MiB. Για την επιλογή κρατάμε χωριστό τον `t` στο FLAT, τον `w` στο NCHW και τον `k` στο NHWC. Σε ισοπαλία προτιμώνται λιγότερα output tiles και έπειτα μικρότερο αποτύπωμα. Η θέση του vector pragma και η τοποθέτηση της ReLU αξιολογούνται ξεχωριστά.

Και οι 11 επιλογές έχουν τα **ελάχιστα** reduction περάσματα (επανυπολογισμός από τα ενεργά `schedule.json`, 2026-12-10: [selection_confirmed.tsv](../../investigation/selection_confirmed.tsv)). Το επόμενο κριτήριο είναι χωριστό: στα output tiles η επιλογή είναι το μοναδικό βέλτιστο στα `dInput/NHWC` και στα τέσσερα dWeights, ενώ στα `fwd/NHWC`, `fwd/NCHW`, `fwd/FLAT`, `dInput/NCHW`, `dInput/FLAT` και `fwd_fused_conv_relu/NHWC` ισοβαθμεί με άλλες δοκιμές (ίδια περάσματα και ίδια output tiles). Σε κανένα κελί του conv2_2 δεν έχει περισσότερα output tiles από το βέλτιστο του κανόνα.

## Τι συνενώνεται ανά οικογένεια

### Forward και dInput NHWC

- Στο `fwd/NHWC`, η συνένωση `(n,h)` στην έξοδο και `(r,s,c)` στο reduction δίνει **71 → 1** πέρασμα, με τον `k` χωριστό και εσωτερικό. Στο `fwd_fused_conv_relu/NHWC` η ίδια συνένωση δίνει επίσης **71 → 1**, με pragma στον `k` και τη ReLU στον βρόχο καναλιών του τελευταίου MAC όταν εκφράζεται στο τέλος του reduction.
- Στο `dInput/NHWC`, ο αρχικός εσωτερικός βρόχος είναι `189r+63s+k` και ενημερώνει το ίδιο στοιχείο του `dI`. Η παραλλαγή με rotated RSCK και `(n,h),(w,c)` έδωσε ένα πέρασμα στα 298 KiB. Οι RVV lanes του `c` σε εκείνη τη διάταξη φόρτωναν βάρη με stride 256 bytes. Με packing **RSKC πριν από τον MAC**, ο Pluto επέλεξε ένα πέρασμα στα **434 KiB** για τη συνένωση `(n,h),(r,s)`, με χωριστούς `w,c,k` και pragma στον `c`. Το νέο `simple.c` ακολουθεί αυτό το `tiled.c` και κάνει unit-stride `vle32.v` από τον packed πίνακα. Το υπάρχον harness καταγράφει το packing χωριστά. [Δοκιμές packed NHWC](../../investigation/dinput_nhwc_packed_flow.tsv) · [Ενεργό tiled.c](dInput/NHWC/tiled.c#L64) · [Ενεργό simple.c](dInput/NHWC/simple.c)

### Forward και dInput NCHW / FLAT

- Στο `fwd/NCHW`, η συνένωση `(n,k)` στην έξοδο και `(c,r,s)` στο reduction δίνει **18 → 1**. Στο `dInput/NCHW` η αντίστοιχη συνένωση `(n,c)` και `(k,r,s)` δίνει **24 → 1**. Και στα δύο, ο συνεχόμενος `w` είναι εσωτερικός με pragma και το MAC tile έχει αποτύπωμα 185 KiB.
- Στο `fwd/FLAT`, ο `t` μένει χωριστός και εσωτερικός με pragma σε όλες τις παρακάτω δοκιμές. Με χωριστά `n,k`, το μοντέλο του Pluto δίνει tile size 32 στις reduction υπερεπιφάνειες και 18 περάσματα. Μόλις συνενωθούν τα `n,k` σε `p=64*n+k`, το πολυώνυμο επαναχρησιμοποίησης γίνεται σταθερό και ο solver επιστρέφει 0. Ο selector δίνει μέγεθος 8 στις reduction υπερεπιφάνειες και 72 περάσματα, είτε οι `c,r,s` είναι χωριστοί είτε έχουν συνενωθεί. Το πλήρες reduction για το output tile `p=32, t=288` υπολογίζεται σε 189,5 KiB. Τα debug replays έδωσαν ίδιο C με τις κανονικές εντολές. [Baseline debug log](../../investigation/trials/conv2_2_kernel_coalescing/baseline/fwd/FLAT/pluto.debug.log.txt) · [Debug log μόνο με συνένωση n,k](../../investigation/trials/conv2_2_kernel_coalescing/nk_t__c_r_s/fwd/FLAT/pluto.debug.log.txt)
- Στο `dInput/FLAT`, η συνένωση μόνο του `(n,c)`, με χωριστά `k,r,s`, δίνει **1 πέρασμα** με **189,5 KiB** και pragma στον `t`. Η συνένωση `(n,c)` και `(r,s)` με χωριστό `k` φτάνει επίσης το ένα πέρασμα. Το αρχικό δίνει 24 και η προηγούμενη εκδοχή με συνενωμένο ολόκληρο το reduction δίνει 72. [Ενεργό tiled.c](dInput/FLAT/tiled.c)

| Συνενώσεις στο `fwd/FLAT` με χωριστό `t` | Reduction περάσματα | Output tiles | Αποτύπωμα MAC |
| --- | ---: | ---: | ---: |
| Χωριστές διαστάσεις | 18 | 4 | 854,9 KiB |
| `(n,k)` | 72 | 64 | 41,0 KiB |
| `(n,k)` και `(c,r,s)` | 72 | 64 | 39,4 KiB |
| `(c,r,s)` | 1 | 1 | 4,94 MiB |

### Εφαρμογή των δύο κανόνων στο FLAT

Κρατάμε χωριστό τον `t`. Πρώτα ελέγχουμε αν το μέγιστο αποτύπωμα MAC χωρά σε **2.048 KiB** και έπειτα ελαχιστοποιούμε τα **reduction περάσματα ανά output tile**. Για ισοπαλία στα περάσματα χρησιμοποιούμε το πλήθος των output tiles. Ο RVV κώδικας χρησιμοποιεί τον `t` για τις lanes και στα τρία κελιά.

| Kernel | Ενεργή επιλογή | Output tiles | Προηγούμενα → επιλεγμένα περάσματα | Αποτύπωμα |
| --- | --- | ---: | ---: | ---: |
| `fwd/FLAT` | Χωριστά `n,k,t` και `c,r,s` | 4 | 72 → **18** | 854,9 KiB |
| `dInput/FLAT` | `p=64*n+c`, χωριστά `t,k,r,s` | 64 | 72 → **1** | 189,5 KiB |
| `dWeights_reduction_flat` | `p=64*k+c`, `x=3*r+s`, χωριστά `n,t` | 128 | 105 → **1** | 1.341,1 KiB |

Για το forward, το ένα πέρασμα που βγάζει ο Pluto με συνένωση μόνο του reduction απαιτεί 4,94 MiB. Τα **18 περάσματα** είναι το μικρότερο πλήθος που μετρήθηκε εντός 2 MiB. Σε 24 πρόσθετες δοκιμές για τα δύο FLAT convolution kernels άλλαξε η σειρά της συνένωσης batch/channel και η έκφραση του output index, με την ίδια φυσική σειρά στοιχείων. Στο forward έδωσαν 72 περάσματα και vector pragma στον συνενωμένο δείκτη εξόδου. [Πρόσθετες δοκιμές FLAT](../../investigation/conv2_2_flat_output_views.tsv) · [Πίνακας επιλεγμένων FLAT schedules](../../investigation/flat_selection.tsv)

Στο horizontal dWeights, το `x` του Pluto καλύπτει και τα εννέα taps. Το RVV στάδιο αποκωδικοποιεί τις συνενωμένες διαστάσεις εξόδου και διανυσματοποιεί τη χωρική reduction διάσταση `t` για κάθε `n`. Το `vfredusum.vs` εκτελείται μία φορά στο τέλος του reduction tile ανά έξοδο και accumulator bank. [Ενεργό tiled.c](dWeights_reduction_flat/tiled.c) · [Ενεργό simple.c](dWeights_reduction_flat/simple.c)

Πριν από το audit, οι τρεις ενεργές επιλογές πέρασαν **6 ελέγχους scalar/tiled στον host**, **455 μεταγλωττίσεις RVV** για τον στόχο του FPGA και **28 ελέγχους Spike** για `simple.c` και δείγματα από τα unrolls. [Host](../../investigation/validation_host.tsv) · [Cross-compile](../../investigation/validation_compile.tsv) · [Spike](../../investigation/validation_spike.tsv)

### dWeights

- Στο `dWeights_pluto_order/NHWC`, η ενεργή επιλογή συνενώνει `(r,s)` στην έξοδο και `(n,h)` στο reduction. Δίνει **3 περάσματα στα 2.011,5 KiB**, με χωριστό `k` και pragma στο MAC. Η προηγούμενη συνένωση `(s,c)` και `(n,h,w)` έδινε **4 περάσματα στα 1.304 KiB**. Το νέο RVV `simple.c` κρατά ένα load/store του accumulator για κάθε tile στο skewed `15*q+w`. [tiled.c](dWeights_pluto_order/NHWC/tiled.c) · [simple.c](dWeights_pluto_order/NHWC/simple.c)
- Στο `dWeights_pluto_order/NCHW`, η ενεργή συνένωση `(k,c)` και `(r,s)` στην έξοδο, με χωριστό το reduction `n,h,w`, δίνει **1 πέρασμα** και 128 output tiles. Το `simple.c` αποκωδικοποιεί τον `x=3*r+s` σε χωριστές γραμμές `r` και χρησιμοποιεί το `s` στις RVV lanes κάθε γραμμής. Η προηγούμενη συνένωση `(c,r)` και `(n,h,w)` έδινε **4 περάσματα** με 2 output tiles. Η δοκιμή με `(k,c,r)` και χωριστό `s` έδωσε επίσης ένα πέρασμα, με 384 output tiles. [tiled.c](dWeights_pluto_order/NCHW/tiled.c) · [simple.c](dWeights_pluto_order/NCHW/simple.c)
- Στα horizontal `dWeights_reduction_NCHW` και `dWeights_reduction_flat`, η αρχική επιλογή του coalesced flow έδωσε **94** και **105** περάσματα. Η συνένωση `(k,c)` και `(r,s)` στην έξοδο κατεβάζει και τα δύο σε **1**, με 128 output tiles και χωριστό τον χωρικό άξονα του reduction. Με χωριστά `r,s`, οι δοκιμές με τις λιγότερες επαναφορτώσεις partial sums δίνουν **4** στο NCHW και **5** στο FLAT. [NCHW με χωριστά taps και w](../../investigation/trials/conv2_2_kernel_coalescing/kc_r_s__n_h_w/dWeights_reduction_NCHW/tiled.c) · [FLAT με χωριστά taps και t](../../investigation/trials/conv2_2_kernel_coalescing/kc_r_s__n_t/dWeights_reduction_flat/tiled.c)

Το `generate_unrolls.py` παρήγαγε τα register blocks των ενεργών schedules· από το audit της 2026-12-10 με νέους MAC emitters και αυστηρό έλεγχο schedule (ενότητες παρακάτω). Στα τρία νέα dWeights παρήγαγε 74 NHWC Pluto-order blocks, 6 NCHW Pluto-order blocks και 18 horizontal NCHW blocks. Το `--simple-only` αναπαράγει τη βάση για handoff μαζί με το `tiled.c` και το `schedule.json`. [Prompt RVV](RVV_UNROLL_PROMPT.md) · [Έλεγχοι Spike](../../investigation/validation_spike.tsv)

## Πότε χωρά ολόκληρο το reduction

Ο παρακάτω υπολογισμός χρησιμοποιεί τα προηγούμενα schedules του coalesced flow. Κρατά το ίδιο output tile και ενώνει μόνο τα reduction tiles στο μοντέλο μνήμης. Στα δύο convolution FLAT kernels και στο horizontal NCHW, το πλήρες reduction χωρά θεωρητικά στο budget. Στα υπόλοιπα dWeights, ένα πέρασμα εντός του budget απαιτεί μικρότερο ή διαφορετικό output tile.

| Προηγούμενο kernel | Περάσματα | Αποτύπωμα με πλήρες reduction | Εντός 2 MiB |
| --- | ---: | ---: | --- |
| `fwd/FLAT` | 72 | 189,5 KiB | Ναι |
| `dInput/FLAT` | 72 | 189,5 KiB | Ναι |
| `dWeights_pluto_order/NHWC` | 4 | 4.784 KiB | Όχι |
| `dWeights_pluto_order/NCHW` | 4 | 3.688 KiB | Όχι |
| `dWeights_reduction_NCHW` | 94 | 2.023 KiB | Ναι |
| `dWeights_reduction_flat` | 105 | 2.157 KiB | Όχι |

## Αρχεία και επανεκτέλεση

Ο πλήρης πίνακας περιέχει τις συνενωμένες διαστάσεις, το αρχικό και τελικό tiled schedule, τα περάσματα, τα output tiles, το αποτύπωμα και τον σύνδεσμο προς κάθε `tiled.c`. Κάθε υποκατάλογος δοκιμής περιέχει το `scalar.c`, το παραγόμενο C και το log του Pluto. [Πλήρης πίνακας](../../investigation/conv2_2_kernel_coalescing.tsv) · [Πηγαία και αποτελέσματα](../../investigation/trials/conv2_2_kernel_coalescing) · [Εντολές](../../investigation/commands.tsv)

Στη μελέτη πέρασαν **30 έλεγχοι στον host** για τα baselines, τις ενεργές παραλλαγές και τους υποψηφίους. Κάθε έλεγχος συγκρίνει το παραγόμενο C με την αρχική scalar αναφορά σε τρία datasets. Τα horizontal dWeights χρησιμοποιούν την ανοχή του υπάρχοντος harness. Οι υπόλοιποι έλεγχοι είναι bitwise. [Αποτελέσματα ελέγχων](../../investigation/conv2_2_kernel_coalescing_checks.tsv)

```bash
study=conv/pluto_coalesced_flow/investigation/scripts
python3 -B "$study/study_conv2_2.py" --jobs 6
python3 -B "$study/check_conv2_2_study.py" --jobs 6
```

<!-- AUDIT -->
## Έλεγχος schedule (audit 2026-12-10)

Ο `generate_unrolls.py` ελέγχει κάθε κελί πριν γράψει `simple.c`, `rvv/` ή `measurements.csv`:

- το `schedule.json` έχει μη κενό `After tiling` με τα statements του κελιού, είναι ίδιο με το `pluto.log` της ίδιας εκτέλεσης και ίδιο, όρο προς όρο, με το παγωμένο schedule της επιλογής ([selected_schedules.json](../../investigation/selected_schedules.json): το `pluto.log` της αρχειοθετημένης δοκιμής)· το `tiled.c` είναι byte-for-byte το αρχειοθετημένο·
- τα πλάτη και η σειρά των ενεργών tile loops του init (S1), του MAC (S2) και του epilogue (S3, fused) είναι αυτά που υποστηρίζει το lowering· το `fwd/FLAT` ελέγχεται απέναντι στα tiles που έχουν οι αρχικοί emitters του `pluto_flow` (bias `k/8`, MAC `k/16`, `t/512`, ζώνη `c, 2c+r, 6c+2r+s`)·
- το lowering ξαναπαίζεται σε Python: τα t-tiles του FLAT dInput και τα boxes των p-tiles καλύπτουν κάθε tile του Pluto ακριβώς, χωρίς επικαλύψεις και χωρίς έξοδο σε άλλο tile.

Σε ασύμβατο schedule σταματά με `ScheduleError`, που ονομάζει layer, κελί, statement και συντεταγμένη. Στοχευμένα tests: **83/83** (κενό `After tiling`, αλλαγμένο πλάτος, αλλαγμένη σειρά ενεργών loops, ασύμβατο split, `pluto.log`, `tiled.c`, split του vector ή του reduction άξονα, boxes και t-tiles· και ειδικά για το `fwd/FLAT`).

## RVV emitters (audit 2026-12-10)

- **Hoisting**: οι αποκωδικοποιήσεις (`n = p / H`, `h = p % H`, `r = p / 3`, `s = p % 3`, κανάλι εξόδου, batch του p-tile) γίνονται μία φορά ανά register block ή tile· οι pointers γραμμής και βαρών μία φορά ανά γραμμή. Το reduction τρέχει σε nested βρόχους με τη σειρά του `q`, άρα κάθε έξοδος κρατά τους ίδιους όρους και την ίδια σειρά FMA. Στο dWeights NHWC τα `w_first/w_end` υπολογίζονται στην είσοδο κάθε γραμμής και τα `n, h` προχωρούν με μετρητές.
- **Double buffering** (`db`, `sp`, `grouped_sp`): αρχική φόρτωση πριν από τον βρόχο, φόρτωση του επόμενου operand στο ελεύθερο group πριν από τα FMA του τρέχοντος, βήμα 1 ή 2 όρων ώστε η εναλλαγή να είναι σταθερή, και επίλογος για το τελευταίο operand. Τα prefetch μένουν στο reduction του tile, στη γραμμή (NHWC, dW) ή στο ίδιο κανάλι εισόδου (planar `sp`) και στο ίδιο strip. Τα `plain`/`sc`/`grouped` έχουν ένα operand group.
- **Horizontal dWeights**: κάθε tap φορτώνεται με unit-stride load· δεν υπάρχει `vfslide1down` υπό `tu`. Το `vfredusum.vs` μένει στον επίλογο του tile, με seed και destination σε LMUL-aligned groups μετά τους accumulators.
- Το `fwd/FLAT` κρατά τους αρχικούς emitters του `pluto_flow` (byte-for-byte): στον MAC δεν έχουν `/` ή `%`, τα min/max είναι τα όρια γραμμής του skewed tile και το `sp` φορτώνει εκ των προτέρων μόνο μέσα σε μία γραμμή.

## Έλεγχοι (audit 2026-12-10)

- **Host**: 22/22 (`scalar.c` και `tiled.c` κάθε κελιού έναντι του αρχικού scalar, 3 datasets· bitwise, με την ανοχή `4e-6 × Σ|I × dO|` μόνο στα horizontal dWeights).
- **Cross-compile** `rv64imafc_zve64f/lp64`: 853/853 αρχεία.
- **Spike**: 132/132: κάθε `simple.c` σε VLEN 512/1024/2048/4096 (44) και 88 επιλογές (παραλλαγή, VLEN) που περνούν κάθε κώδικα των νέων emitters τουλάχιστον μία φορά: mode × LMUL, block tails, κοντά tiles, κύριο block, cleanup και partial tail των strips, βήματα και επίλογοι του double buffering, banks των horizontal ([coverage.tsv](../../investigation/validation_audit/spike/conv2_2/coverage.tsv)). Bitwise ισότητα στα output-stationary, η ανοχή του harness στα horizontal.
- **Στατικός έλεγχος** (`lint_rvv.py`): 853 αρχεία χωρίς πρόβλημα (`"memory"` σε κάθε load/store, clobbers όλων των registers του LMUL, κανένα `/`, `%`, min/max στους βρόχους του MAC εκτός από το `fwd/FLAT`)· disassembly 195 objects των horizontal: χωρίς `vfslide1down`, με `vfredusum.vs`.
- **Baseline images** (coalesced builder, coroni): 11 images (`simple` ανά κελί), Spike κάθε image σε 4 VLEN 44/44 με ίδια hashes πηγής, harness και expected· dry run του manifest: 44 board tasks, τίποτα δεν άγγιξε την πλακέτα ([coroni/](../../investigation/validation_audit/coroni/conv2_2/)).
- Δεν έγιναν μετρήσεις στην πλακέτα: η στήλη `fpga_status` των `measurements.csv` μένει `NOT_RUN`.
<!-- /AUDIT -->
