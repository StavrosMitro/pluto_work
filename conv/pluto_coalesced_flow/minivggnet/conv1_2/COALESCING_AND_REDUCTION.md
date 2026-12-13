# conv1_2 — Μελέτη loop coalescing και reduction tiles

Ίδια διαδικασία με το [conv2_2](../conv2_2/COALESCING_AND_REDUCTION.md), με C=32, K=32, έξοδο 32×32, batch 32 και FP32. Η μελέτη καλύπτει **267 εκτελέσεις Pluto για τα 11 kernels**: το αρχικό scalar του `pluto_flow` και όλες τις συνενώσεις γειτονικών διαστάσεων εξόδου και reduction. Οι εντολές του Pluto είναι ίδιες με του conv2_2 για κάθε κελί (`--determine-tile-size --cache-size=2097152 --data-element-size=4`, χωρίς `tile.sizes`, `--identity` ή `--nointratileopt`). Το μοντέλο περασμάτων και αποτυπώματος είναι το ίδιο· αλλάζουν μόνο οι διαστάσεις και τα padded strides (34, 1156, 1158). Το γενικευμένο script ξαναβγάζει ακριβώς τον πίνακα του conv2_2 (255/255 γραμμές και `tiled.c` ίδια).

## Κανόνας επιλογής

Όπως στο conv2_2: ανάμεσα στις δοκιμές με αποτύπωμα MAC tile έως **2 MiB** που κρατούν χωριστό τον `t` στο FLAT, τον `w` στο NCHW και τον `k` στο NHWC (και τον `c` στο packed dInput/NHWC), επιλέγεται το μικρότερο πλήθος reduction περασμάτων ανά output tile· σε ισοπαλία λιγότερα output tiles και μετά μικρότερο αποτύπωμα. Όταν το μοτίβο του conv2_2 πετυχαίνει το ελάχιστο πλήθος περασμάτων, κρατιέται αυτό, ακόμη κι αν χάνει στο επόμενο κριτήριο (output tiles). Η επιλογή έχει λοιπόν πάντα τα **ελάχιστα περάσματα**, αλλά όχι πάντα τα λιγότερα output tiles: η στήλη «Output tiles έναντι βέλτιστου» δείχνει αν είναι το βέλτιστο του πλήρους κανόνα, ισοπαλία ή περισσότερα. Ο κανόνας εφαρμοσμένος στο conv2_2 δίνει και τις 11 επιλογές του. [Επιλογή](../../investigation/selected_conv1_2.tsv) · [Πλήρης πίνακας](../../investigation/conv1_2_kernel_coalescing.tsv)

## Σύγκριση ανά kernel

| Kernel | Δοκιμές | Reduction άξονες | Αρχικό | Επιλογή | Περάσματα (ελάχιστα) | Output tiles | Output tiles έναντι βέλτιστου | Αποτύπωμα MAC (KiB) | Εσωτερικός | Μοτίβο conv2_2 | RVV lowering | Register blocks |
| --- | ---: | --- | ---: | --- | ---: | ---: | --- | ---: | --- | --- | --- | ---: |
| `fwd/NHWC` | 17 | `r,s,c` | 35 | [`nh_w_k__rsc`](fwd/NHWC/tiled.c) | **1** (ναι) | 32 | ισοπαλία | 308,5 | `k` | ίδιο | όπως conv2_2 | 44 |
| `fwd/NCHW` | 33 | `c,r,s` | 9 | [`nk_h_w__crs`](fwd/NCHW/tiled.c) | **1** (ναι) | 32 | ισοπαλία | 308,5 | `w` | ίδιο | όπως conv2_2 | 64 |
| `fwd/FLAT` | 17 | `c,r,s` | 9 | [`baseline`](fwd/FLAT/tiled.c) | **9** (ναι) | 6 | ισοπαλία | 1 518,9 | `t` | ίδιο | όπως conv2_2 (αρχικό schedule, emitters του pluto_flow) | 224 |
| `dInput/NHWC` | 17 | `r,s,k` | 1 | [`nh_w_c__rs_k`](dInput/NHWC/tiled.c) | **1** (ναι) | 32 | βέλτιστο | 308,5 | `c` | ίδιο | όπως conv2_2 | 44 |
| `dInput/NCHW` | 33 | `k,r,s` | 12 | [`nc_h_w__krs`](dInput/NCHW/tiled.c) | **1** (ναι) | 32 | ισοπαλία | 308,5 | `w` | ίδιο | όπως conv2_2 | 64 |
| `dInput/FLAT` | 17 | `k,r,s` | 12 | [`nc_t__k_r_s`](dInput/FLAT/tiled.c) | **1** (ναι) | 96 | ισοπαλία | 172,8 | `t` | ίδιο | νέο: strips μέσα σε t-tile 512 | 78 |
| `dWeights_pluto_order/NHWC` | 17 | `n,h,w` | 2048 | [`rs_c_k__nhw`](dWeights_pluto_order/NHWC/tiled.c) | **8** (ναι) | 1 | βέλτιστο | 1 126,0 | `k` | `rs_c_k__nh_w`: 11 περ., 887,8 KiB | νέο: z = 32·q + w (συνενωμένο n,h,w) | 40 |
| `dWeights_pluto_order/NCHW` | 33 | `n,h,w` | 4096 | [`kcr_s__n_h_w`](dWeights_pluto_order/NCHW/tiled.c) | **1** (ναι) | 96 | βέλτιστο | 1 845,4 | `s` | `kc_rs__n_h_w`: 1 περ., 4 753,1 KiB (>2 MiB) | νέο: p-tile 32 σε boxes (k,c,r) | 2 |
| `dWeights_reduction_NCHW` | 33 | `n,h,w` | 4096 | [`kcr_s__n_h_w`](dWeights_reduction_NCHW/tiled.c) | **1** (ναι) | 96 | βέλτιστο | 1 845,4 | `s` | `kc_rs__n_h_w`: 1 περ., 4 753,1 KiB (>2 MiB) | νέο: p-tile 32 σε boxes (k,c,r) | 50 |
| `dWeights_reduction_flat` | 17 | `n,t` | 4352 | [`kcr_s__n_t`](dWeights_reduction_flat/tiled.c) | **1** (ναι) | 96 | βέλτιστο | 1 856,4 | `s` | `kc_rs__n_t`: 1 περ., 4 769,1 KiB (>2 MiB) | νέο: p-tile 32 σε boxes (k,c,r) | 166 |
| `fwd_fused_conv_relu/NHWC` | 33 | `r,s,c` | 35 | [`nh_w_k__rsc__last`](fwd_fused_conv_relu/NHWC/tiled.c) | **1** (ναι) | 32 | ισοπαλία | 308,5 | `k` | ίδιο | όπως conv2_2 | 44 |

«Αρχικό» είναι τα περάσματα του scalar του `pluto_flow` με την ίδια εντολή. Τα `scalar.c` και `tiled.c` κάθε κελιού είναι αυτά της επιλεγμένης δοκιμής: το `tiled.c` είναι byte-for-byte το αρχειοθετημένο. Η επανεκτέλεση του Pluto στο κελί (`generate_tiled.py`, 2026-12-10) ξαναβγάζει byte-for-byte `tiled.c`, `schedule.json` και `tiled.pluto.cloog` (στο `pluto.log` αλλάζουν μόνο οι χρόνοι). Περάσματα, output tiles και αποτύπωμα ξαναϋπολογίστηκαν από τα ενεργά `schedule.json` ([selection_confirmed.tsv](../../investigation/selection_confirmed.tsv)).

## Πότε χωρά ολόκληρο το reduction

Αποτύπωμα του ίδιου output tile όταν εκτελεί ολόκληρο το reduction (μοντέλο μνήμης του MAC).

| Kernel | Περάσματα | Αποτύπωμα με πλήρες reduction (KiB) | Εντός 2 MiB |
| --- | ---: | ---: | --- |
| `fwd/NHWC` | 1 | 308,5 | Ναι |
| `fwd/NCHW` | 1 | 308,5 | Ναι |
| `fwd/FLAT` | 9 | 3 370,0 | Όχι |
| `dInput/NHWC` | 1 | 308,5 | Ναι |
| `dInput/NCHW` | 1 | 308,5 | Ναι |
| `dInput/FLAT` | 1 | 172,8 | Ναι |
| `dWeights_pluto_order/NHWC` | 8 | 8 756,0 | Όχι |
| `dWeights_pluto_order/NCHW` | 1 | 1 845,4 | Ναι |
| `dWeights_reduction_NCHW` | 1 | 1 845,4 | Ναι |
| `dWeights_reduction_flat` | 1 | 1 856,4 | Ναι |
| `fwd_fused_conv_relu/NHWC` | 1 | 308,5 | Ναι |

## Αποκλίσεις από το μοτίβο του conv2_2

- `dWeights_pluto_order/NHWC`: το `rs_c_k__nh_w` δίνει 11 περάσματα έναντι 8 (887,8 KiB). Επιλέγεται το `rs_c_k__nhw` (8 περάσματα, 1 126,0 KiB).
- `dWeights_pluto_order/NCHW`: το `kc_rs__n_h_w` ξεπερνά τα 2 MiB (4 753,1 KiB). Επιλέγεται το `kcr_s__n_h_w` (1 περάσματα, 1 845,4 KiB).
- `dWeights_reduction_NCHW`: το `kc_rs__n_h_w` ξεπερνά τα 2 MiB (4 753,1 KiB). Επιλέγεται το `kcr_s__n_h_w` (1 περάσματα, 1 845,4 KiB).
- `dWeights_reduction_flat`: το `kc_rs__n_t` ξεπερνά τα 2 MiB (4 769,1 KiB). Επιλέγεται το `kcr_s__n_t` (1 περάσματα, 1 856,4 KiB).

## RVV lowering

Το `generate_unrolls.py` είναι το ίδιο αρχείο σε όλα τα layers (οι διαστάσεις προκύπτουν από το όνομα του καταλόγου). Από τους emitters του `pluto_flow` χρησιμοποιεί μόνο τη βασική κλάση, τον υπολογισμό των μέγιστων blocks και, στο `fwd/FLAT`, τους αρχικούς emitters. Τα νέα lowerings:

- **p-tile σε boxes**: όταν το p-tile του Pluto δεν κρατά ολόκληρες ομάδες καναλιών ενός `k` (C % πλάτος ≠ 0) ή όταν το `p` συνενώνει και τον `r`, κάθε tile χωρίζεται σε ορθογώνια boxes στο `(k,c[,r])`. Τα boxes επαναλαμβάνονται ανά φάση `p_tile mod M` και κάθε box περνά από τα ίδια register blocks. Κάθε έξοδος εκτελεί όλο το reduction μέσα σε ένα box, άρα η σειρά των όρων της δεν αλλάζει.
- **t-tile στο FLAT dInput**: τα vector strips μένουν μέσα στο `[t_tile, min(t_tile + πλάτος, T))`, για τον μηδενισμό και για τον MAC.
- **συνενωμένο `n,h,w` στο dWeights NHWC**: η συντεταγμένη reduction είναι `z = a·q + w` με `q = 32·n + h`· `a = 31` για το skew του Pluto (μοτίβο conv2_2) και `a = 32` όταν το scalar συνενώνει `n,h,w`.

## Έλεγχος schedule (audit 2026-12-10)

Ο `generate_unrolls.py` ελέγχει κάθε κελί πριν γράψει `simple.c`, `rvv/` ή `measurements.csv`:

- το `schedule.json` έχει μη κενό `After tiling` με τα statements του κελιού, είναι ίδιο με το `pluto.log` της ίδιας εκτέλεσης και ίδιο, όρο προς όρο, με το παγωμένο schedule της επιλογής ([selected_schedules.json](../../investigation/selected_schedules.json): το `pluto.log` της αρχειοθετημένης δοκιμής)· το `tiled.c` είναι byte-for-byte το αρχειοθετημένο·
- τα πλάτη και η σειρά των ενεργών tile loops του init (S1), του MAC (S2) και του epilogue (S3, fused) είναι αυτά που υποστηρίζει το lowering· το `fwd/FLAT` ελέγχεται απέναντι στα tiles που έχουν οι αρχικοί emitters του `pluto_flow` (bias `k/8`, MAC `k/16`, `t/512`, ζώνη `c, 2c+r, 6c+2r+s`)·
- το lowering ξαναπαίζεται σε Python: τα t-tiles του FLAT dInput και τα boxes των p-tiles καλύπτουν κάθε tile του Pluto ακριβώς, χωρίς επικαλύψεις και χωρίς έξοδο σε άλλο tile.

Σε ασύμβατο schedule σταματά με `ScheduleError`, που ονομάζει layer, κελί, statement και συντεταγμένη. Στοχευμένα tests: **93/93** (κενό `After tiling`, αλλαγμένο πλάτος, αλλαγμένη σειρά ενεργών loops, ασύμβατο split, `pluto.log`, `tiled.c`, split του vector ή του reduction άξονα, boxes και t-tiles· και ειδικά για το `fwd/FLAT`).

## RVV emitters (audit 2026-12-10)

- **Hoisting**: οι αποκωδικοποιήσεις (`n = p / H`, `h = p % H`, `r = p / 3`, `s = p % 3`, κανάλι εξόδου, batch του p-tile) γίνονται μία φορά ανά register block ή tile· οι pointers γραμμής και βαρών μία φορά ανά γραμμή. Το reduction τρέχει σε nested βρόχους με τη σειρά του `q`, άρα κάθε έξοδος κρατά τους ίδιους όρους και την ίδια σειρά FMA. Στο dWeights NHWC τα `w_first/w_end` υπολογίζονται στην είσοδο κάθε γραμμής και τα `n, h` προχωρούν με μετρητές.
- **Double buffering** (`db`, `sp`, `grouped_sp`): αρχική φόρτωση πριν από τον βρόχο, φόρτωση του επόμενου operand στο ελεύθερο group πριν από τα FMA του τρέχοντος, βήμα 1 ή 2 όρων ώστε η εναλλαγή να είναι σταθερή, και επίλογος για το τελευταίο operand. Τα prefetch μένουν στο reduction του tile, στη γραμμή (NHWC, dW) ή στο ίδιο κανάλι εισόδου (planar `sp`) και στο ίδιο strip. Τα `plain`/`sc`/`grouped` έχουν ένα operand group.
- **Horizontal dWeights**: κάθε tap φορτώνεται με unit-stride load· δεν υπάρχει `vfslide1down` υπό `tu`. Το `vfredusum.vs` μένει στον επίλογο του tile, με seed και destination σε LMUL-aligned groups μετά τους accumulators.
- Το `fwd/FLAT` κρατά τους αρχικούς emitters του `pluto_flow` (byte-for-byte): στον MAC δεν έχουν `/` ή `%`, τα min/max είναι τα όρια γραμμής του skewed tile και το `sp` φορτώνει εκ των προτέρων μόνο μέσα σε μία γραμμή.

## Έλεγχοι (audit 2026-12-10)

- **Host**: 22/22 (`scalar.c` και `tiled.c` κάθε κελιού έναντι του αρχικού scalar, 3 datasets· bitwise, με την ανοχή `4e-6 × Σ|I × dO|` μόνο στα horizontal dWeights).
- **Cross-compile** `rv64imafc_zve64f/lp64`: 831/831 αρχεία.
- **Spike**: 140/140: κάθε `simple.c` σε VLEN 512/1024/2048/4096 (44) και 96 επιλογές (παραλλαγή, VLEN) που περνούν κάθε κώδικα των νέων emitters τουλάχιστον μία φορά: mode × LMUL, block tails, κοντά tiles, κύριο block, cleanup και partial tail των strips, βήματα και επίλογοι του double buffering, banks των horizontal ([coverage.tsv](../../investigation/validation_audit/spike/conv1_2/coverage.tsv)). Bitwise ισότητα στα output-stationary, η ανοχή του harness στα horizontal.
- **Στατικός έλεγχος** (`lint_rvv.py`): 831 αρχεία χωρίς πρόβλημα (`"memory"` σε κάθε load/store, clobbers όλων των registers του LMUL, κανένα `/`, `%`, min/max στους βρόχους του MAC εκτός από το `fwd/FLAT`)· disassembly 218 objects των horizontal: χωρίς `vfslide1down`, με `vfredusum.vs`.
- **Baseline images** (coalesced builder, coroni): 11 images (`simple` ανά κελί), Spike κάθε image σε 4 VLEN 44/44 με ίδια hashes πηγής, harness και expected· dry run του manifest: 44 board tasks, τίποτα δεν άγγιξε την πλακέτα ([coroni/](../../investigation/validation_audit/coroni/conv1_2/)).
- Δεν έγιναν μετρήσεις στην πλακέτα: η στήλη `fpga_status` των `measurements.csv` μένει `NOT_RUN`.

## Αρχεία και επανεκτέλεση

```bash
inv=conv/pluto_coalesced_flow/investigation
layer=conv/pluto_coalesced_flow/minivggnet/conv1_2
python3 -B $inv/scripts/study_layer.py --layer conv1_2 --jobs 8   # δοκιμές Pluto + μοντέλο περασμάτων/αποτυπώματος
python3 -B $inv/scripts/select_layer.py --layer conv1_2           # κανόνας επιλογής -> selected_conv1_2.tsv
# scalar.c κάθε κελιού = trials/<layer>_kernel_coalescing/<selected>/<cell>/scalar.c
python3 -B $layer/generate_tiled.py                               # Pluto στο κελί -> tiled.c, schedule.json
python3 -B $inv/scripts/port_harness.py --layer conv1_2           # harness του pluto_flow με τις αλλαγές του conv2_2
python3 -B $layer/generate_unrolls.py                             # simple.c + register blocks
python3 -B $inv/scripts/freeze_schedules.py --check             # schedules/tiled.c = παγωμένη επιλογή
python3 -B $inv/scripts/confirm_selection.py                     # περάσματα, output tiles, 2 MiB
python3 -B $layer/generate_unrolls.py --check-only               # έλεγχος schedule χωρίς εγγραφή
python3 -B $inv/scripts/test_generate_unrolls.py                 # στοχευμένα tests (+ --legacy)
bash $inv/scripts/run_audit_checks.sh conv1_2                    # host, compile, Spike κάλυψης, lint
python3 -B $inv/scripts/report_layer.py --layer conv1_2           # αυτό το αρχείο
```
