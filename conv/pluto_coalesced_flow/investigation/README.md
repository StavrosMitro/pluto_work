# Διερεύνηση coalescing και reduction tiles

## Audit 2026-12-10

- [selected_schedules.json](selected_schedules.json): το παγωμένο Pluto schedule των 41 ενεργών επιλογών. Προέρχεται από το `pluto.log.txt` της αρχειοθετημένης δοκιμής· στα conv2_2 `fwd/NCHW`, `fwd/NHWC`, `dInput/NCHW` και `fwd_fused_conv_relu/NHWC`, που δεν έχουν log, από την επανεκτέλεση της καταγεγραμμένης εντολής, με `tiled.c` byte-for-byte ίδιο με το αρχειοθετημένο. Δημιουργία και έλεγχος: `scripts/freeze_schedules.py [--check]`.
- [selection_confirmed.tsv](selection_confirmed.tsv) (`scripts/confirm_selection.py`):
  - Τα περάσματα, τα output tiles και το αποτύπωμα ξαναϋπολογίστηκαν από τα ενεργά `schedule.json`· και οι 41 επιλογές έχουν τα ελάχιστα περάσματα και χωρούν στα 2 MiB.
  - Στα output tiles: 19 είναι το βέλτιστο, 21 ισοβαθμούν και μία έχει περισσότερα (conv1_1 `fwd/NCHW`: 32 έναντι 4 του baseline, που έχει επίσης 1 πέρασμα). Το μοτίβο του conv2_2 κρατιέται εκεί επειδή φτάνει τα ελάχιστα περάσματα.
  - Η στήλη `study_trial_tiled_c` ξεχωρίζει το byte-for-byte ίδιο `tiled.c` (40 κελιά) από το ίδιο σώμα Pluto (conv2_2 `dInput/NHWC`, όπου ο πρόλογος έχει το RVV packing).
- [validation_audit/](validation_audit): logs των τοπικών ελέγχων (`scripts/run_audit_checks.sh`, `test_generate_unrolls.py`, `lint_rvv.py`, επανεκτέλεση Pluto).

## conv2_1, conv1_2, conv1_1 (2026-12-10)

Η μελέτη του conv2_2 επαναλήφθηκε στα άλλα τρία convolution layers με το γενικευμένο [study_layer.py](scripts/study_layer.py) (ίδιες δοκιμές και εντολές Pluto, ίδιο μοντέλο περασμάτων και αποτυπώματος, μόνο οι διαστάσεις αλλάζουν). Με `--layer conv2_2` ξαναβγάζει τον πίνακα του conv2_2: 255/255 γραμμές baseline και συνενώσεων ίδιες, μαζί με τα `tiled.c`, και οι 16 packed δοκιμές του dInput/NHWC ([regression](conv2_2_regression_20261210.tsv)). Το [select_layer.py](scripts/select_layer.py) εφαρμόζει τον κανόνα επιλογής του conv2_2 και, εφαρμοσμένο στο conv2_2, δίνει και τις 11 επιλογές του.

| Layer | Δοκιμές | Επιλογή | Ανάλυση |
| --- | ---: | --- | --- |
| conv2_1 | [πίνακας](conv2_1_kernel_coalescing.tsv) | [selected_conv2_1.tsv](selected_conv2_1.tsv) | [COALESCING_AND_REDUCTION](../minivggnet/conv2_1/COALESCING_AND_REDUCTION.md) |
| conv1_2 | [πίνακας](conv1_2_kernel_coalescing.tsv) | [selected_conv1_2.tsv](selected_conv1_2.tsv) | [COALESCING_AND_REDUCTION](../minivggnet/conv1_2/COALESCING_AND_REDUCTION.md) |
| conv1_1 | [πίνακας](conv1_1_kernel_coalescing.tsv) | [selected_conv1_1.tsv](selected_conv1_1.tsv) | [COALESCING_AND_REDUCTION](../minivggnet/conv1_1/COALESCING_AND_REDUCTION.md) |

Έλεγχοι ανά layer (host, cross-compile, Spike): [validation_layers](validation_layers). Οι δοκιμές κάθε layer: `trials/<layer>_kernel_coalescing/`.

## conv2_2

Η νέα μελέτη του `conv2_2` συγκρίνει κάθε kernel με τα ίδια flags ανά κελί και περιλαμβάνει πίνακα με τα reduction περάσματα, τα output tiles και το vector pragma στο MAC. [Ανάλυση conv2_2](../minivggnet/conv2_2/COALESCING_AND_REDUCTION.md) · [Πίνακας νέων δοκιμών](conv2_2_kernel_coalescing.tsv)

Οι πρόσθετες δοκιμές packed RSKC για το `dInput/NHWC` χρησιμοποιούν την ίδια εντολή Pluto και κρατούν χωριστό το `k`. Η επιλογή `nh_w_c__rs_k` δίνει ένα reduction πέρασμα, 434 KiB και pragma στον `c`. [Packed δοκιμές](dinput_nhwc_packed_flow.tsv)

Ο κατάλογος [trials](trials) κρατά τα διαθέσιμα `scalar.c` και `tiled.c` για τις δοκιμές coalescing στο Pluto flow, τα πειράματα στο `conv2_2` και το fusion μέχρι το MaxPool. Κάθε αλλαγή διάταξης δεικτών έχει δικό της υποκατάλογο, ακόμη και όταν το Pluto έδωσε ίδιο κώδικα. Οι αποτυχημένες δοκιμές έχουν το διαθέσιμο diagnostic log. Στο `hybrid_mean`, το `tiled_pluto.c` είναι το άμεσο output του Pluto και το `tiled.c` είναι η παραλλαγή με την αλλαγή μετά την παραγωγή.

Το [commands.tsv](commands.tsv) συνδέει κάθε δοκιμή με τον κατάλογο εκτέλεσης, την ακριβή εντολή όταν είχε καταγραφεί, τα αρχεία C και τον κωδικό εξόδου ή τον αριθμητικό έλεγχο όταν υπήρχε. Για τις αρχικές χειροκίνητες διαγνώσεις, το `command_source` δηλώνει ποιες εντολές ανασυντέθηκαν και σε ποιες η επανεκτέλεση έδωσε το ίδιο C byte προς byte. Τα παλαιότερα scripts είναι στιγμιότυπα των αρχικών εκτελέσεων. [Scripts](scripts)

- [Αρχική σύγκριση 74 kernels](flow_comparison.tsv)
- [Σύγκριση 324 convolution schedules](convolution_candidates.tsv)
- [Reduction passes, μέγιστο αποτύπωμα και πλήρες reduction ανά output tile](convolution_reduction_tiles.tsv)
- [Επιλογές και αρχεία C του conv2_2](selected_conv2_2.tsv)

## Πόσα reduction περάσματα μένουν στο conv2_2

Κάθε γραμμή δείχνει περάσματα ανά output tile. Το αποτύπωμα είναι το μέγιστο πλήθος διαφορετικών FP32 bytes που προσπελαύνει ένα MAC tile στο μοντέλο. Η εκτίμηση αφορά τις εισόδους του MAC και την έξοδο συσσώρευσης. Η χωριστή προετοιμασία, η έξοδος ReLU και η κίνηση σε cache lines του FPGA χρειάζονται δική τους μέτρηση.

| Κελί | Αρχικά | Νέο flow | Μέγιστο αποτύπωμα |
| --- | ---: | ---: | ---: |
| `fwd/NHWC` | 71 | 1 | 434,0 KiB |
| `fwd/NCHW` | 18 | 1 | 185,0 KiB |
| `fwd/FLAT` | 18 | 72 | 39,4 KiB |
| `fwd_fused_conv_relu/NHWC` | 71 | 1 | 434,0 KiB |
| `dInput/NHWC` | 2 | 1 | 434,0 KiB |
| `dInput/NCHW` | 24 | 1 | 185,0 KiB |
| `dInput/FLAT` | 24 | 72 | 39,4 KiB |
| `dWeights_pluto_order/NHWC` | 512 | 4 | 1.304,0 KiB |
| `dWeights_pluto_order/NCHW` | 1.024 | 4 | 976,0 KiB |
| `dWeights_reduction_NCHW` | 342 | 94 | 54,1 KiB |
| `dWeights_reduction_flat` | 115 | 105 | 53,4 KiB |

Στα προηγούμενα FLAT forward και dInput schedules, η συνένωση batch/channel μαζί με τη συνένωση του reduction έδινε `q/8`. Η συνένωση μόνο του reduction δίνει ένα πέρασμα και περίπου 4,94 MiB αποτύπωμα. Η τελική επιλογή με χωριστό `t` δίνει **18** περάσματα στο `fwd/FLAT`, **1** στο `dInput/FLAT` και **1** στο horizontal dWeights. [Τελικές επιλογές FLAT](flat_selection.tsv) · [Πρόσθετες δοκιμές FLAT](conv2_2_flat_output_views.tsv)

Στα δύο horizontal dWeights, η συνένωση του reduction κρατά χωριστά τα `r,s`, ώστε ο υπάρχων grouped RVV emitter να μοιράζεται τις φορτώσεις και τα slides μεταξύ διαδοχικών taps. Με ενεργό intratile optimization ο Pluto επιλέγει `q/88`. Η παλαιότερη διαγνωστική εκτέλεση με `q/200` έδωσε 41 και 47 περάσματα. Η εναλλακτική `p_rs` έδωσε 4 περάσματα για NCHW και 5 για FLAT στις προηγούμενες δοκιμές. Η συνένωση των taps χρειάζεται διαφορετικό χειρισμό στο σημείο όπου το `s` γυρίζει στο μηδέν.

## Πού μπαίνει vector pragma

Στο αρχικό `dInput/NHWC` ο Pluto βαθμολόγησε ψηλότερα τον εσωτερικό `q` στην πράξη MAC. Ο `q` ενημερώνει διαδοχικά την ίδια τιμή `dI[p][w][c]`, επομένως το `--prevector` σημείωσε μόνο τον βρόχο μηδενισμού. Στο RSCK η αλλαγή του `c` διαβάζει τα βάρη με stride 64 floats, ενώ η αλλαγή του `k` διαβάζει διαδοχικές θέσεις.

Με rotated RSCK, συγκρίθηκαν οι 32 συνδυασμοί συνένωσης γειτονικών διαστάσεων εξόδου και reduction, με την εντολή του `pluto_flow`. Η προηγούμενη επιλογή `nh_wc__r_s_k` συνενώνει `n,h` και `w,c`, με χωριστούς `r,s,k` στο scalar. Ο Pluto δίνει pragma στον εσωτερικό δείκτη εξόδου `x`, ένα πέρασμα και 298 KiB. Οι επόμενοι αριθμοί περιγράφουν τη δοκιμή RSCK. Η ενεργή εκδοχή χρησιμοποιεί packed RSKC και τον πίνακα των 16 packed δοκιμών. [Σύγκριση RSCK](dinput_nhwc_rsck_coalescings.tsv) · [Προηγούμενο tiled.c RSCK](trials/dinput_nhwc_rsck_coalescings/nh_wc__r_s_k/dInput/NHWC/tiled.c) · [Packed δοκιμές](dinput_nhwc_packed_flow.tsv)

| Συνενώσεις εξόδου | Χωριστά `r,s,k` | `(r,s)` και `k` |
| --- | ---: | ---: |
| Χωριστά `n,h,w,c` | 2 | 2 |
| `(n,h)` | 2 | 2 |
| `(h,w)` | 2 | 2 |
| `(n,h,w)` | 2 | 2 |
| `(w,c)` | 1 | 1 |
| `(h,w,c)` | 1 | 72 |
| `(n,h)` και `(w,c)` | **1** | 72 |
| `(n,h,w,c)` | 1 | 72 |

Η συνένωση μόνο του `(w,c)` δίνει ένα πέρασμα και περίπου 2,55 MiB ανά tile. Η πλήρης συνένωση εξόδου με χωριστούς `r,s,k` δίνει ένα πέρασμα και περίπου 74,4 KiB, με 16.384 output tiles. Η παραλλαγή RSCK `nh_wc__r_s_k` δίνει 32 output tiles.

Στα horizontal dWeights, με `--intratileopt` ο Pluto έκανε εσωτερικό το `s`, πρόσθεσε pragma εκεί και επέλεξε `q/88`. Στο RVV στάδιο, οι lanes διατρέχουν τη χωρική διάσταση του reduction. [Δοκιμές με intratile optimization](trials/horizontal_with_intratileopt)
