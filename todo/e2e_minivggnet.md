# End-to-end MiniVGGNet, batch 32: NCHW / NHWC / MIX σε L2_V1024 και L4_V2048

Κατάσταση 2026-11-18 (βράδυ): **σε εξέλιξη**. Αποφάσεις Α1–Α6 κλειστές (§11).

| Βήμα §9 | Κατάσταση |
|---|---|
| 1 `select_kernels.py` → `selection.json` + `selection.csv` | **ΟΛΟΚΛΗΡΩΘΗΚΕ.** 6 δίκτυα × 28 slots, κάθε επιλογή με πραγματικό `.c`, sha256 και απόδειξη (recorded sha256 / rebuild-compare). Fallbacks: 0, MISSING: 0, Spike-only stand-ins: 12 (6× fc2 dIn, 6× BN NHWC bwd). Το αρχείο λέγεται `select_kernels.py` γιατί το `select.py` σκιάζει το stdlib `select` |
| 3 σκελετός (vggnet RVV, batch 32) | Έγινε ως baseline: Spike VLEN1024 fwd 208 M, bwd 1685 M, 89 s wall (`src/` με `E2E_OP`, `build.sh base`). Ο Spike τρέχει ~20 M εντολές/s |
| 4 reference | **ΟΛΟΚΛΗΡΩΘΗΚΕ** `ref/ref_step.c` (native, hash init/masks, canonical NCHW) → `ref.bin` (fp32), `ref_double.bin`, `ref_stats.bin` (norms + 256 samples ανά tensor για E2E_CHECK_ALL). Το verdict γίνεται έναντι του **fp32** reference: με double reference το BN backward (κακή κατάσταση) δίνει rel-L2 έως 2.8 % στα πρώτα layers ακόμη και για καθαρό fp32 κώδικα (fp32 ref vs double ref = ίδια νούμερα με το δίκτυο) |
| 5 έκδοση **NCHW** | **ΟΛΟΚΛΗΡΩΘΗΚΕ για L2_V1024 και L4_V2048.** Spike: 23/23 gradients PASS (rel-L2 ≤ 5e-6 έναντι fp32 ref), loss 6.07753 (ref 6.07753). L2: fwd 58.4 M, bwd 127.3 M, 150 s wall. L4: fwd 34.6 M, bwd 85.7 M, 98 s. Slots: dense_sources, tilemind_prepared drivers, tools/fpga dinput/dweights_total, operators, fc, softmax (κάθε glue = το measurement harness του kernel). fc2 dIn = Spike-only stand-in |
| 6–8 MIX, NHWC | **ΟΛΟΚΛΗΡΩΘΗΚΑΝ και τα 4 δίκτυα** (nhwc/mix × L2/L4): 23/23 PASS το καθένα. Στο NHWC το BN NHWC (simple, μετρημένο fwd + Spike-only stand-in bwd) κυριαρχεί: L2 NHWC fwd 61.7 M, bwd 61.9 M· L4 NHWC fwd 57.3 M, bwd 62.2 M. G1 (νέο BN NHWC) **δεν** γράφτηκε (δεν ζητήθηκε νέο kernel) |
| 6b διορθώσεις glue (2026-11-19) | **ΟΛΟΚΛΗΡΩΘΗΚΑΝ.** (α) dropout: masks στο `prep.masks` (εκτός συνόλων), μέσα στο step μόνο RVV πολλαπλασιασμός· (β) bias gradients RVV: NCHW reduction ανά k πάνω στο HW για κάθε n, NHWC vector πάνω στο k, FC vector πάνω στο j· (γ) fc2 dIn stand-in = απλό RVV non-transposed e32 loop (`e2e_fc_dinput_standin`), η ετικέτα στο RESULTS/results.csv διορθώθηκε (δεν είναι vggnet fc_layer.c). Glue ανά δίκτυο πριν→μετά: 30–34 M → 0.3–0.9 M εντολές Spike (πίνακας στο `RESULTS.md`). Και τα 6 ξανατρέχτηκαν: 23/23 PASS. Τα 6 Spike ELFs μένουν στο `build/bin` |
| 10 FPGA flavor (μόνο build) | **ΟΛΟΚΛΗΡΩΘΗΚΕ** `FLAVORS=fpga ./build.sh <net>` για τα 6. Flags ανά slot από τα build scripts των suites (`-O3 -fno-fast-math -ffp-contract=off`, `-fno-unroll-loops` dense/BN/pool, `-fno-math-errno` BN). Έλεγχοι: χωρίς double, χωρίς int64↔float, image end 0x4AE06188…0x4D28C508 < 0x4E000000 (NHWC: margin 13.5 MiB), .bss καθαρίζεται με vector stores, done flag 0x5FFFF020 στο τέλος του main. `compare_code.py`: 9–12 από 28 slots IDENTICAL έναντι του μετρημένου ELF ανά δίκτυο (τα υπόλοιπα: pooling simple/pool2 DIFFERENT 82–122 εντολές, conv1_1/conv2_1 fwd 1 εντολή ή άλλο frame, ή δεν βρέθηκε ELF/ο ELF δεν έχει συγκρίσιμη συνάρτηση). Λεπτομέρειες `networks/minivggnet_e2e/FPGA_BUILD.md` |
| 10b εκτίμηση timeout board | κύκλοι kernels 0.75–1.37 G (50 MHz): προτεινόμενο timeout **60 s (L2) / 40 s (L4)** για NCHW, ίδια τάξη για NHWC/MIX. Στο board τα NCHW L2/L4 μπορούν να πάνε (μετά έλεγχο του fc2 dIn μόνου του)· τα NHWC και MIX **όχι** όσο το BN NHWC bwd είναι το stand-in που έκανε TIMEOUT |
| 9 report | **ΟΛΟΚΛΗΡΩΘΗΚΕ** `networks/minivggnet_e2e/report.py` → `RESULTS.md`, `results.csv` (6 δίκτυα × slots × ops: kernel, layout, source, board κύκλοι, Spike εντολές, rel-L2, stand-ins) |

Πρόχειρη επιλογή (παλιά): [select_draft.py](../networks/minivggnet_e2e/select_draft.py) →
[selection_draft.csv](../networks/minivggnet_e2e/selection_draft.csv) (§4).

## 0. Στόχος

- Ολόκληρο το MiniVGGNet full (C1=32, C2=64, FC1=512, CIFAR-100, 100 κλάσεις), FP32, **batch 32**,
  **ένα forward και ένα backward** (loss και όλα τα gradients παραμέτρων), μέσα στο pluto workspace.
- **3 εκδόσεις:** όλο NCHW · όλο NHWC · **MIX**: block 1 (conv1_1, conv1_2, bn1, bn2) σε NCHW,
  αλλαγή layout μέσα στο pool1 (NCHW → NHWC), block 2, pool2 και FC σε NHWC.
- Στην έκδοση NCHW κάθε conv slot παίρνει **NCHW ή FLAT**, όποιο έχει μετρηθεί ταχύτερο
  (μαζί με padding/compaction). Το FLAT είναι μόνο αποθήκευση του NCHW με padded γραμμές· το δίκτυο
  κρατά πυκνό NCHW και η glue κάνει padding/compaction.
- FC dInput: **non-transposed**.
- **2 bitstreams:** `L2_V1024` (2 lanes, VLEN 1024, AXI64, γραμμή LLC 64 B) και `L4_V2048`
  (4 lanes, VLEN 2048, AXI128, γραμμή 128 B). Bitstreams:
  `artifacts/conv/fpga/bitstreams/cheshire_top_xilinx_L2_V1024_…_20261014` και `…_L4_V2048_…_20261015`.
- Σε κάθε slot μπαίνει το **καλύτερο tiling+unroll που ολοκληρώθηκε στο board αυτού του bitstream**:
  όχι TIMEOUT/TRAP. Τα numerical fails επιτρέπονται.
- **6 δίκτυα** = 3 εκδόσεις × 2 bitstreams. Τώρα τρέχουν μόνο στον **Spike**, για λειτουργική
  επιβεβαίωση: VLEN 1024 για τα L2, VLEN 2048 για τα L4, επειδή τα `vXXXX_*` kernels εξαρτώνται από το VLEN.
  Τα ίδια sources/flags θα χτιστούν αργότερα για το FPGA.

## 1. Πράξεις του βήματος

Σειρά από `~/ara/apps/vggnet` (`main.c` forward, `kernel/train.c` `backward_alexnet`).
Shapes ανά εικόνα, ×32.

| # | Forward | Shape | Υλοποίηση |
|---|---|---|---|
| F1 | conv1_1 | 3→32, 32×32 | kernel slot |
| F2 | ReLU1, BN1 (training) | 32×32×32 | ReLU: glue (vggnet RVV) · BN: slot |
| F3 | conv1_2 | 32→32, 32×32 | slot |
| F4 | ReLU2, BN2 | 32×32×32 | glue + slot |
| F5 | pool1 2×2/2 (+ indices) | →32×16×16 | slot (στο MIX: NCHW→NHWC kernel) |
| F6 | dropout1 | | glue |
| F7 | conv2_1 | 32→64, 16×16 | slot |
| F8 | ReLU3, BN3 | 64×16×16 | glue + slot |
| F9 | conv2_2 | 64→64, 16×16 | slot |
| F10 | ReLU4, BN4 | | glue + slot |
| F11 | pool2 (+ indices) | →64×8×8 | slot |
| F12 | dropout2, flatten 4096 | | glue (flatten χωρίς αντιγραφή) |
| F13 | fc1 4096→512 | | slot |
| F14 | ReLU5, BN5 (NC), dropout_fc | | glue + slot + glue |
| F15 | fc2 512→100 | | slot |
| F16 | softmax + cross entropy (loss + dlogits) | 32×100 | slot (`operators/minivggnet/softmax/simple.c`) |

| # | Backward | Υλοποίηση |
|---|---|---|
| B1 | fc2 dW, db, dIn | dW: slot · db: glue · **dIn: δεν υπάρχει kernel (κενό G2)** |
| B2 | dropout_fc bwd, BN5 bwd full | glue + slot |
| B3 | ReLU5 bwd + fc1 dIn | **ένα** slot: `fc1/dinput_relu/nontransposed`, γράφει και το dZ |
| B4 | fc1 dW (από dZ), db | slot + glue |
| B5 | dropout2 bwd, pool2 bwd | glue + slot |
| B6 | BN4 bwd, ReLU4 bwd, conv2_2 dW/db/dIn | slots + glue |
| B7 | BN3 bwd, ReLU3 bwd, conv2_1 dW/db/dIn | slots + glue |
| B8 | dropout1 bwd, pool1 bwd | glue + slot (στο MIX: NHWC→NCHW kernel) |
| B9 | BN2 bwd, ReLU2 bwd, conv1_2 dW/db/dIn | slots + glue |
| B10 | BN1 bwd, ReLU1 bwd, conv1_1 dW/db | slots + glue · **το dIn του conv1_1 παραλείπεται** (Α1) |

Glue = κώδικας που δεν έχει δικό του μετρημένο kernel: ReLU, dropout και flatten από το
vggnet RVV, bias gradients (G3), padding/compaction, πακετάρισμα βαρών και αλλαγές layout
για τον έλεγχο. Δεν χρησιμοποιείται fusion (το θέμα fusion είναι σε παύση). Η μόνη εξαίρεση
είναι το fc1 dIn+ReLU5, γιατί έτσι μετρήθηκε.

## 2. Layout ανά έκδοση

| Tensor | NCHW | NHWC | MIX |
|---|---|---|---|
| εικόνα, act/grad block 1 (32×32×32) | NCHW | NHWC | NCHW |
| έξοδος pool1, dropout1, block 2 | NCHW | NHWC | **NHWC** |
| έξοδος pool2, flatten | NCHW (c,h,w) | NHWC (h,w,c) | NHWC (h,w,c) |
| βάρη conv (master) | `[k][c][r][s]` | `[r][s][c][k]` (RSCK, όπως fwd/dW NHWC) | ανά block |
| γραμμές βαρών fc1 | όπως vggnet | μετάθεση (c,h,w)→(h,w,c), μία φορά, εκτός χρόνου | όπως NHWC |

Κανόνες:
- **Indices του pooling:** int32 0..3 μέσα στο παράθυρο, αυστηρό `>`, στο layout της εξόδου
  ([maxpool/forward/README](../operators/minivggnet/maxpool/forward/README.md)). Τα fwd/bwd
  kernels του workspace αντικαθιστούν μαζί το pooling του vggnet, ώστε να χρησιμοποιούν την ίδια σύμβαση.
  Στο MIX: fwd `pool1/NCHW_to_NHWC` (indices NHWC), bwd `pool1/NHWC_to_NCHW`.
- **Dropout masks:** παράγονται από hash του λογικού δείκτη (n,c,h,w) ή (n,j). Έτσι η μάσκα
  είναι ίδια σε όλα τα layouts και στο reference. Αποθηκεύονται στο layout του tensor.
- **Augmentation off** (`AUGMENT=0`), He-uniform init με seed 1, ώστε το reference να είναι ντετερμινιστικό.
- Η εικόνα φορτώνεται απευθείας σε NCHW ή NHWC, εκτός χρόνου (`data.c` διαβάζει HWC).
- Το flatten δεν αντιγράφει δεδομένα· το fc1 διαβάζει τον buffer του pool2/dropout2.

## 3. Κανόνας επιλογής

Σ1. Υποψήφιοι για ένα (slot, layout, bitstream) είναι μόνο kernels που **ολοκληρώθηκαν στο board αυτού
   του bitstream**: `PASS`, `NUMERICAL_FAIL` ή `FAIL` αριθμητικό. Όχι TIMEOUT/TRAP/INCOMPLETE. Kernel
   που δεν έτρεξε ποτέ σε αυτό το bitstream δεν είναι επιλέξιμος· αν δεν υπάρχει άλλος, το slot είναι **κενό**.
Σ2. Κριτήριο: λιγότεροι κύκλοι για batch 32, με το scope του suite. Για conv και dIn/dW αυτό σημαίνει
   padding + kernel + compaction σε ένα διάστημα (κανόνας 2026-11-02). Έτσι το NCHW και το FLAT
   συγκρίνονται απευθείας.
Σ3. Untiled (ίδιο unroll, χωρίς cache tiling, `untiled_comparison_20261118`) αντικαθιστά το tiled μόνο αν
   είναι ταχύτερο κατά **>1%**. Οι μετρήσεις είναι μονές. Σημειώνεται **U** στους πίνακες.
Σ4. conv1_2/conv2_2 fwd: κρατάμε τους per-image νικητές, αλλά με τη μέτρηση **N=32 μίας κλήσης**
   (`untiled_comparison_20261118/dense_sources/<id>`, `changes: []`, ίδιος κώδικας). Τα per-image × 32
   από το `vggnet_fwd` χρησιμοποιούνται μόνο όπου δεν υπάρχει N=32 μέτρηση. Αυτό συμβαίνει μόνο για
   σύγκριση με layouts που δεν επιλέγονται.
Σ5. Το im2col+GEMM αποκλείεται, γιατί δεν είναι Pluto tiling+unroll. Το `n32_exhaustive_v2` (hoisted dIn)
   επίσης αποκλείεται, γιατί δεν έχει μετρηθεί στο board.
Σ6. Για κάθε επιλογή με αριθμητικό FAIL στο board καταγράφεται και η ταχύτερη PASS εναλλακτική
   (στήλη `pass_alternative` του CSV).

Πηγές που διαβάζει το `select_draft.py`:

| Τι | Πηγή |
|---|---|
| conv1_1/conv2_1 fwd/dIn/dW, pool fwd/bwd, BN NCHW/NC, fc1/fc2 fwd/dW, NCHW dW gather/packed | `experiments/untiled_comparison_20261118/SELECTION.json` (= `inventory.py` πάνω σε `conv/flat_correction/{next_stages,single_sweep,group_sweep,…}`, `experiments/operators/*/MEASUREMENTS.json`, `fc/minivggnet/fpga_single_sweep`, `_shared/dweights/*/fpga_single_sweep`) |
| untiled δίδυμοι | `experiments/untiled_comparison_20261118/COMPARISONS.json`, `LEGACY_PLAN.json` |
| conv1_2/conv2_2 dIn, dW | `results/conv/fpga/{dinput,dweights}_n32_exhaustive/measurements_total.csv` |
| conv1_2/conv2_2 fwd per image | `results/conv/vggnet_fwd/results/network_fwd.csv` (pad+kernel+compaction στο δίκτυο) |
| fc1 dIn+ReLU5 | `results/fc/fc1_dinput_relu_fpga/measurements.csv` (μόνο `nontransposed`) |
| BN NHWC | `experiments/operators/fpga_register_sweep_20261117/board_simple/measurements.csv` |
| softmax+CE | `experiments/operators/softmax_manual_20261117/FPGA_RESULTS.md` |

## 4. Πρόχειρη επιλογή

Κύκλοι σε εκατομμύρια για batch 32, όπως μετρήθηκαν **απομονωμένα** στο board. Δεν είναι πρόβλεψη του
χρόνου μέσα στο δίκτυο. **U** = untiled (Σ3) · † = αριθμητικό FAIL στο board με χιλιάδες λάθος στοιχεία
(sl_pipe dW, [NUMERICAL_FAILURES](../experiments/fpga/dweights_n32_exhaustive/NUMERICAL_FAILURES.md)),
PASS στον Spike · ‡ = NUMERICAL_FAIL στρογγυλοποίησης (BN: 1–2 ULP) ή VERIFY FAIL μέσα στο `vggnet_fwd` ·
⚠ = προσωρινό (G1) · **ΚΕΝΟ** = δεν υπάρχει επιλέξιμος kernel. Τα αθροίσματα μετρούν τα bn1/bn2 και bn3/bn4 δύο φορές.

#### L2_V1024

| Slot | NCHW (NCHW ή FLAT) | NHWC | MIX |
|---|---|---|---|
| conv1_1 fwd | NCHW `v1024_m1_un1_uk30_uh1_ur3_us3_uvw1_sp **U**` 11.33 | NHWC `v1024_m1_un1_uh3_uw8_ur3_us3_upc2_uvk1_db **U**` 11.88 | NCHW `v1024_m1_un1_uk30_uh1_ur3_us3_uvw1_sp **U**` 11.33 |
| bn1, bn2 fwd (×2) | NCHW `v1024_m8` 21.40 ‡ | NHWC `simple(v1024_m1)` 112.13 ⚠ | NCHW `v1024_m8` 21.40 ‡ |
| conv1_2 fwd | NCHW `g_m1_k8_p2_c1_sl` 96.25 | NHWC `p_conv1_2_B32_p2q8_m1_db` 90.93 | NCHW `g_m1_k8_p2_c1_sl` 96.25 |
| pool1 fwd | NCHW `unroll_m1_out_y15` 10.21 | NHWC `simple` 4.44 | NCHW→NHWC `unroll_m1_out_x15` 7.07 |
| conv2_1 fwd | FLAT `v1024_m2_un1_uk7_ur3_us3_uvt2_sp **U**` 64.26 | NHWC `v1024_m2_un1_uh3_uw4_ur3_us3_upc2_uvk1_db` 41.97 | NHWC `v1024_m2_un1_uh3_uw4_ur3_us3_upc2_uvk1_db` 41.97 |
| bn3, bn4 fwd (×2) | NCHW `v1024_m4 **U**` 11.13 ‡ | NHWC `simple(v1024_m1)` 53.99 ⚠ | NHWC `simple(v1024_m1)` 53.99 ⚠ |
| conv2_2 fwd | FLAT `g_m2_k8_c2_r3_s3_sl` 103.24 | NHWC `p_conv2_2_B64_p4q2_m2_db` 82.06 | NHWC `p_conv2_2_B64_p4q2_m2_db` 82.06 |
| pool2 fwd | NCHW `simple` 5.90 | NHWC `unroll_m2_out_y7` 1.61 | NHWC `unroll_m2_out_y7` 1.61 |
| fc1 fwd | `v1024_m4_ui3_uvp2_uj2_db` 18.50 | `v1024_m4_ui3_uvp2_uj2_db` 18.50 | `v1024_m4_ui3_uvp2_uj2_db` 18.50 |
| bn5 fwd | `v1024_m8` 1.23 ‡ | `v1024_m8` 1.23 ‡ | `v1024_m8` 1.23 ‡ |
| fc2 fwd | `m4_ui6_uvp1_uj2_db` 0.55 | `m4_ui6_uvp1_uj2_db` 0.55 | `m4_ui6_uvp1_uj2_db` 0.55 |
| softmax+CE | `simple.c` 0.69 | `simple.c` 0.69 | `simple.c` 0.69 |
| fc2 dW | `m2_uk14_uvi1_up2_db` 0.52 | `m2_uk14_uvi1_up2_db` 0.52 | `m2_uk14_uvi1_up2_db` 0.52 |
| fc2 dIn | **ΚΕΝΟ** | **ΚΕΝΟ** | **ΚΕΝΟ** |
| bn5 bwd | `simple` 1.52 ‡ | `simple` 1.52 ‡ | `simple` 1.52 ‡ |
| fc1 dIn (+ReLU5 bwd) | `m4_ui6_uvk1_uj2_db` 72.53 | `m4_ui6_uvk1_uj2_db` 72.53 | `m4_ui6_uvk1_uj2_db` 72.53 |
| fc1 dW | `m4_uk6_uvi1_up2_db **U**` 20.98 | `m4_uk6_uvi1_up2_db **U**` 20.98 | `m4_uk6_uvi1_up2_db **U**` 20.98 |
| pool2 bwd | NCHW `simple` 4.16 | NHWC `m2_n3` 1.41 | NHWC `m2_n3` 1.41 |
| bn3, bn4 bwd (×2) | NCHW `v1024_m4` 19.34 ‡ | **ΚΕΝΟ** | **ΚΕΝΟ** |
| conv2_2 dIn | FLAT `c_n1c4k1_m4_sl` 109.27 | NHWC `c_n1h3w4k1_m2_db` 83.78 | NHWC `c_n1h3w4k1_m2_db` 83.78 |
| conv2_2 dW | NCHW `direct_gather_tiled:v1024_m2_uk13_uvd1_upq2_db_gather` 200.41 | NHWC `k1c5r1s3_n1_m2_ld` 98.85 | NHWC `k1c5r1s3_n1_m2_ld` 98.85 |
| conv2_1 dIn | FLAT `v1024_m4_un1_uk6_ur3_us3_uvt1_sp` 65.79 | NHWC `v1024_m1_un1_uh3_uw8_ur3_us3_upc2_uvk1_db` 47.04 | NHWC `v1024_m1_un1_uh3_uw8_ur3_us3_upc2_uvk1_db` 47.04 |
| conv2_1 dW | FLAT `v1024_m1_uk4_uc2_ur3_us1_uvt1_upn2_sp **U**` 97.31 | NHWC `v1024_m2_ur3_us3_uc1_upw2_uvk1_db` 42.59 | NHWC `v1024_m2_ur3_us3_uc1_upw2_uvk1_db` 42.59 |
| pool1 bwd | NCHW `simple` 7.54 | NHWC `simple` 4.42 | NHWC→NCHW `simple` 5.25 |
| bn1, bn2 bwd (×2) | NCHW `v1024_m4` 38.25 ‡ | **ΚΕΝΟ** | NCHW `v1024_m4` 38.25 ‡ |
| conv1_2 dIn | NCHW `c_n1c8h3k1_m1_sl` 95.87 | NHWC `c_n1h3w8k1_m1_db` 95.04 | NCHW `c_n1c8h3k1_m1_sl` 95.87 |
| conv1_2 dW | NCHW `k4c2r1s3_n1_m1_sl` 178.31 † | NHWC `k1c8r1s3_n1_m1_ld` 101.81 | NCHW `k4c2r1s3_n1_m1_sl` 178.31 † |
| conv1_1 dW | NCHW `v1024_m1_uk10_uc1_ur1_us2_uvw1_uph2_sp` 18.20 | NHWC `v1024_m1_ur3_us3_uc3_upw2_uvk1_db` 8.59 | NCHW `v1024_m1_uk10_uc1_ur1_us2_uvw1_uph2_sp` 18.20 |
| **Άθροισμα fwd (M)** | 377 | 586 | 412 |
| **Άθροισμα bwd (M, χωρίς τα κενά)** | 988 | 579 | 743 |

#### L4_V2048

| Slot | NCHW (NCHW ή FLAT) | NHWC | MIX |
|---|---|---|---|
| conv1_1 fwd | NCHW `v2048_m1_un1_uk30_uh1_ur3_us3_uvw1_sp **U**` 7.60 | NHWC `v2048_m1_un1_uh3_uw8_ur3_us3_upc2_uvk1_db **U**` 9.77 | NCHW `v2048_m1_un1_uk30_uh1_ur3_us3_uvw1_sp **U**` 7.60 |
| bn1, bn2 fwd (×2) | NCHW `v2048_m4` 19.18 ‡ | NHWC `simple(v2048_m1)` 109.33 ⚠ | NCHW `v2048_m4` 19.18 ‡ |
| conv1_2 fwd | FLAT `g_m2_k8_c2_r3_s3_sl` 52.40 | NHWC `p_conv1_2_B32_p2q8_m1_db` 62.06 | FLAT `g_m2_k8_c2_r3_s3_sl` 52.40 |
| pool1 fwd | NCHW `simple` 8.10 | NHWC `simple` 3.35 | NCHW→NHWC `unroll_m1_out_x15` 5.94 |
| conv2_1 fwd | FLAT `v2048_m2_un1_uk7_ur3_us3_uvt2_sp` 35.44 | NHWC `v2048_m1_un1_uh3_uw8_ur3_us3_upc2_uvk1_db` 22.17 | NHWC `v2048_m1_un1_uh3_uw8_ur3_us3_upc2_uvk1_db` 22.17 |
| bn3, bn4 fwd (×2) | NCHW `v2048_m2 **U**` 10.11 ‡ | NHWC `simple(v2048_m1)` 50.45 ⚠ | NHWC `simple(v2048_m1)` 50.45 ⚠ |
| conv2_2 fwd | FLAT `g_m2_k8_c2_r3_s3_sl` 55.59 | NHWC `p_conv2_2_B64_p2q8_m1_db` 43.70 | NHWC `p_conv2_2_B64_p2q8_m1_db` 43.70 |
| pool2 fwd | NCHW `simple` 4.95 | NHWC `simple` 1.02 | NHWC `simple` 1.02 |
| fc1 fwd | `v2048_m4_ui3_uvp2_uj2_db` 9.27 | `v2048_m4_ui3_uvp2_uj2_db` 9.27 | `v2048_m4_ui3_uvp2_uj2_db` 9.27 |
| bn5 fwd | `v2048_m8` 1.22 ‡ | `v2048_m8` 1.22 ‡ | `v2048_m8` 1.22 ‡ |
| fc2 fwd | `m2_ui14_uvp1_uj2_db` 0.34 | `m2_ui14_uvp1_uj2_db` 0.34 | `m2_ui14_uvp1_uj2_db` 0.34 |
| softmax+CE | `simple.c` 0.65 | `simple.c` 0.65 | `simple.c` 0.65 |
| fc2 dW | `m2_uk14_uvi1_up2_db` 0.25 | `m2_uk14_uvi1_up2_db` 0.25 | `m2_uk14_uvi1_up2_db` 0.25 |
| fc2 dIn | **ΚΕΝΟ** | **ΚΕΝΟ** | **ΚΕΝΟ** |
| bn5 bwd | `simple` 1.50 ‡ | `simple` 1.50 ‡ | `simple` 1.50 ‡ |
| fc1 dIn (+ReLU5 bwd) | `m1_ui30_uvk1_uj2_db` 48.54 | `m1_ui30_uvk1_uj2_db` 48.54 | `m1_ui30_uvk1_uj2_db` 48.54 |
| fc1 dW | `m4_uk6_uvi1_up2_db **U**` 10.30 | `m4_uk6_uvi1_up2_db **U**` 10.30 | `m4_uk6_uvi1_up2_db **U**` 10.30 |
| pool2 bwd | NCHW `simple` 3.45 | NHWC `simple` 0.90 | NHWC `simple` 0.90 |
| bn3, bn4 bwd (×2) | NCHW `v2048_m4` 18.24 ‡ | **ΚΕΝΟ** | **ΚΕΝΟ** |
| conv2_2 dIn | FLAT `c_n3c4k1_m2_sl` 59.55 | NHWC `c_n1h3w8k1_m1_db` 49.07 | NHWC `c_n1h3w8k1_m1_db` 49.07 |
| conv2_2 dW | FLAT `k4c2r1s3_n1_m1_sl` 111.64 † | NHWC `k1c10r1s3_n1_m1_ld` 50.47 | NHWC `k1c10r1s3_n1_m1_ld` 50.47 |
| conv2_1 dIn | FLAT `v2048_m4_un1_uk6_ur3_us3_uvt1_sp` 36.45 | NHWC `v2048_m1_un1_uh3_uw8_ur3_us3_upc2_uvk1_db` 32.25 | NHWC `v2048_m1_un1_uh3_uw8_ur3_us3_upc2_uvk1_db` 32.25 |
| conv2_1 dW | FLAT `v2048_m1_uk4_uc2_ur3_us1_uvt1_upn2_sp **U**` 51.72 | NHWC `v2048_m1_ur3_us3_uc3_upw2_uvk1_db` 22.26 | NHWC `v2048_m1_ur3_us3_uc3_upw2_uvk1_db` 22.26 |
| pool1 bwd | NCHW `simple` 5.48 | NHWC `simple` 3.02 | NHWC→NCHW `simple` 4.06 |
| bn1, bn2 bwd (×2) | NCHW `v2048_m8` 36.08 ‡ | **ΚΕΝΟ** | NCHW `v2048_m8` 36.08 ‡ |
| conv1_2 dIn | FLAT `c_n1c4k1_m4_sl` 57.31 | NHWC `c_n1h3w8k1_m1_db` 61.71 | FLAT `c_n1c4k1_m4_sl` 57.31 |
| conv1_2 dW | FLAT `k4c2r1s3_n1_m1_sl` 103.41 † | NHWC `k1c8r1s3_n1_m1_ld` 62.99 | FLAT `k4c2r1s3_n1_m1_sl` 103.41 † |
| conv1_1 dW | NCHW `v2048_m1_uk10_uc1_ur1_us2_uvw1_uph2_sp` 11.57 | NHWC `v2048_m1_ur3_us3_uc3_upw2_uvk1_db` 5.80 | NCHW `v2048_m1_uk10_uc1_ur1_us2_uvw1_uph2_sp` 11.57 |
| **Άθροισμα fwd (M)** | 234 | 473 | 284 |
| **Άθροισμα bwd (M, χωρίς τα κενά)** | 610 | 349 | 464 |

Τι φαίνεται ήδη από τους πίνακες:
- Στο **L4_V2048 το NCHW-classic αποκλείεται** σε τρία slots, επειδή όλα τα kernels του έκαναν TIMEOUT:
  conv2_1 fwd (34/34), conv2_1 dIn (34/34) και conv2_2 dIn (27/27). Εκεί η έκδοση NCHW χρησιμοποιεί FLAT,
  που είναι και ταχύτερο. Στα υπόλοιπα slots η επιλογή NCHW/FLAT προκύπτει από τις μετρήσεις.
- Το **forward της NHWC το κυριαρχεί το BN NHWC** (⚠): στο L2 είναι 2×112 + 2×54 = 332 από τα 586 M,
  ~5× το NCHW BN. Υπάρχει μόνο το simple του 2026-11-17, πριν από τη διόρθωση seed alignment. Χωρίς το
  G1 η σύγκριση NHWC/MIX με NCHW δεν είναι δίκαιη.
- Το backward της NCHW το κυριαρχούν τα conv dW. Οι επιλογές † κερδίζουν 7–20% έναντι των PASS εναλλακτικών:
  L2 conv1_2 dW NCHW `k3c1r3s3_n1_m1_sl` 222.81 · L4 conv1_2 dW FLAT `k4c1r2s3_n1_m1_sl` 110.66 ·
  L4 conv2_2 dW NCHW `packed_tiled` 123.33.
- Τα αθροίσματα δεν είναι ο χρόνος του δικτύου. Λείπουν το glue (ReLU, dropout, db), το G2 και τα κενά του BN,
  και τα kernels θα τρέξουν με άλλη κατάσταση cache από το απομονωμένο harness.

## 5. Κενά πριν/κατά την υλοποίηση

| # | Κενό | Πρόταση | Μπλοκάρει |
|---|---|---|---|
| G1 | **BN NHWC** fwd/bwd (bn1–bn4). Υπάρχει μόνο το `register_sweep_20261117` simple: fwd PASS αλλά αργό, bwd **TIMEOUT** και στα δύο bitstreams. Το NCHW του ίδιου sweep είχε την ίδια συμπεριφορά και το διόρθωσε το seed alignment | Μεταφορά των `batchnorm/training_20261118` και `full_20261118` (aligned seeds, ping-pong banks, ίδια ροή Pluto maxfuse → TileMind → simple → unrolls) σε NHWC. Στο NHWC τα κανάλια είναι συνεχόμενα: vector πάνω στο C (32 ή 64 ≤ VLMAX m1/m2) και κάθε lane αθροίζει το κανάλι του με τη σειρά των pixels, άρα χωρίς νέα partial sums. Unroll μόνο στη φάση normalization | NHWC fwd/bwd, MIX bwd (bn3/bn4) |
| G2 | **fc2 dIn** (non-transposed, 100→512): κανένα kernel | Ίδιος generator με `fc1/dinput_relu/nontransposed` (`generate_unrolls.py`) **χωρίς** ReLU, γιατί μετά το fc2 έρχεται dropout_fc. Tiles από TileMind, unrolls, Spike. Είναι 1.6 M MAC, αμελητέο | όλες |
| G3 | **db** των conv και των FC: τα dW kernels δεν υπολογίζουν bias | Glue reduction: NCHW ανά k πάνω σε n και συνεχόμενο HW · NHWC vector πάνω στο k · FC vector πάνω στο j. Χρονομετρείται ως χωριστό glue op | όλες |
| G4 | Source του `conv1_2` NCHW dW `k4c2r1s3_n1_m1_sl` (L2 NCHW/MIX): δεν υπάρχει στο `conv/tilemind_prepared_20261113_baseline_sources/conv1_2_nchw_dweights/` | **ΚΛΕΙΣΤΟ 2026-11-18:** source = `conv/minivggnet/conv1_2/dWeights/NCHW/implementations/rvv_unrolled/n32_fp32/k4c2r1s3_n1_m1_sl/rvv.c` (sha256 `6bda0233…4e994`). Απόδειξη: rebuild με τα `flags` του `images.json` (`image_id=nchw_conv1_2_n32_k4c2r1s3_n1_m1_sl`) δίνει διάλυση του `.text.dweight` (483 εντολές) ίδια με το `kernel.o` του μετρημένου build (`artifacts/conv/fpga/dweights_n32_exhaustive/build/nchw_conv1_2_n32/k4c2r1s3_n1_m1_sl`, `binary_md5` 09dee0d3…). Τα n16/n64 δίνουν διαφορετικό κώδικα | — |
| G5 | ReLU/dropout: δεν υπάρχει μετρημένο Pluto kernel | Χρήση του RVV του vggnet (`activation_layer.c`, `dropout_layer.c`), με δικό τους χρόνο ως glue | — |
| G6 | FLAT: το `split.c` (NP2 bug, `docs/conv/FLAT_SPLIT_NP2_BUG.md`) | Μόνο separate compaction, όπως στα μετρημένα totals | NCHW |

Μέχρι να κλείσουν τα G1/G2, για να τρέξουν **στον Spike** και τα 6 δίκτυα, προτείνω
**Spike-only αντικαταστάτες** με ρητή σήμανση (Α5): το simple NHWC BN bwd του register_sweep (TIMEOUT στο
board, άρα όχι για FPGA) και το fc2 dIn του vggnet (`fc_op_backward_*`). Δεν μπαίνουν στην τελική επιλογή.

## 6. Οργάνωση κώδικα: `networks/minivggnet_e2e/`

Νέος φάκελος. Το `networks/minivggnet` (forward-only, batch 2) μένει ως έχει.

```text
networks/minivggnet_e2e/
  select.py            # τελική μορφή του select_draft.py → selection.json (source + sha256 ανά slot/έκδοση/bitstream)
  src/                 # αντίγραφο του networks/minivggnet/src (full weights, save/load no-op, μηδενισμός .bss)
    kernel/e2e_step.c  # forward και backward ως λίστα ops, με χρονομέτρηση ανά op
    kernel/e2e_ops.h   # interface με plain pointers (όπως pluto_fwd.h, χωρίς τα macros των dse.h)
  glue/                # ένα header ανά οικογένεια: conv_{nchw,flat,nhwc}_{fwd,dinput,dweights}.h,
                       # bn_{nchw,nhwc,nc}.h, pool_{nchw,nhwc,nchw2nhwc,nhwc2nchw}.h, fc_*.h, softmax.h, db.h
  ref/                 # native host reference → ref_<έκδοση>.bin
  make_nets.py         # selection.json → nets/<έκδοση>_<bitstream>/<slot>/{kernel.c byte-identical, glue.c, manifest.json}
  build.sh run_spike.sh report.py compare_code.py   # από το networks/minivggnet, με batch 32
```

**Συμβόλαιο κάθε slot** (`glue.c`), με βάση το harness της μέτρησής του (`measurement.c`/`driver.c` του
`dense_sources/<id>`, `conv/tilemind_prepared_20261113/cases/<case>/driver.c` και `contract.json`,
`fc/minivggnet/fpga_single_sweep`, τα drivers των operators):
1. `prep()`: εκτός χρόνου. Ό,τι ήταν εκτός του timed scope στη μέτρηση, π.χ. πακετάρισμα βαρών
   από το master layout στο layout του kernel.
2. `run()`: **ένα** χρονικό διάστημα (`fence; csrr cycle`). Περιέχει ακριβώς ό,τι ήταν μέσα στο timed scope
   της μέτρησης: padding, πακετάρισμα dO σε FLAT, όπου μετρήθηκε και weight rotation του dIn, kernel, compaction.
   Ούτε περισσότερο ούτε λιγότερο.
3. Οι globals του kernel δηλώνονται όπως στο harness του (ίδια διαστάσεις/τύποι), ώστε ο κώδικας μηχανής
   να μένει ίδιος. Συγκρούσεις ονομάτων (`I`, `W`, `O`, `F`, `bias`, …) λύνονται με rename ανά slot
   (`-include rename_<slot>.h`), όπως έκανε με τα `dse.h` το `make_nets.py` του `vggnet_fwd`. Έλεγχος με
   `compare_code.py` (normalize) έναντι του μετρημένου ELF.
4. Όπου η πυκνή έξοδος ενός kernel (π.χ. `O[32][K][P][Q]`) είναι ήδη ο tensor του δικτύου, το δίκτυο
   χρησιμοποιεί απευθείας αυτόν τον global ως buffer (alias), χωρίς αντιγραφή. Όπου δεν γίνεται, η αντιγραφή
   γίνεται εκτός χρόνου, όπως στο `vggnet_fwd`.
5. Το master των βαρών κρατιέται στο layout της έκδοσης (§2). Το dW kernel γράφει στο layout του και η
   μετατροπή προς master γίνεται στο `prep` του επόμενου βήματος, εκτός χρόνου.

**Χρονομέτρηση:** ένα διάστημα ανά op (slot ή glue), συνολικό forward και συνολικό backward. Το `prep`
χρονομετρείται χωριστά και αναφέρεται, αλλά δεν μπαίνει στα σύνολα. Στο τέλος τυπώνεται πίνακας ανά op
με τον μετρημένο απομονωμένο χρόνο από το `selection.json`. Στο FPGA χρησιμοποιείται το done flag
`0x5FFFF020`, όπως στο `pluto_fwd.h`.

**Μνήμη:** τα buffers του vggnet στο batch 32 είναι ≈ 96 MiB (εκτίμηση από τους στατικούς πίνακες του
`main.c`/`train.c`), συν τους globals των kernels. Το όριο του image είναι `0x40000000…0x4E000000`, δηλαδή
224 MiB, λόγω του staging window. Το `build.sh` ήδη το ελέγχει. Αν δεν χωρά: alias εξόδων (σημείο 4) και κοινό
overlay για τα padded inputs slots που δεν ζουν ταυτόχρονα.

## 7. Επαλήθευση (Spike)

1. **Reference:** native host build (`ref/`) του ίδιου βήματος με scalar κώδικα: τα scalar/oracle κάθε suite
   (`dense_sources/<id>/oracle.c`, `scalar.c` των operators, reference του FC) ή τα scalar paths του
   `~/vggnet`. Ίδιο init, ίδιες μάσκες (hash), `AUGMENT=0`, οι πρώτες 32 εικόνες του ενσωματωμένου υποσυνόλου
   (400 εικόνες). Γράφει loss, logits, όλα τα gradients παραμέτρων (dW, db, dγ, dβ) και, σε debug, τις
   ενδιάμεσες εξόδους, σε NCHW.
2. Το Spike build ενσωματώνει το `ref_<έκδοση>.bin` με `.incbin` (~9 MB). Μετά το βήμα και εκτός χρόνου,
   μετατρέπει κάθε tensor σε NCHW και τυπώνει rel-L2, max-abs και NaN.
   **PASS** ≤ 1e-3 · **WARN** ≤ 1e-2 · **FAIL** > 1e-2 ή NaN. Τα αριθμητικά fails επιτρέπονται, άρα το FAIL
   εδώ σημαίνει σφάλμα glue/layout, όχι στρογγυλοποίηση.
3. Με `-DE2E_CHECK_ALL` συγκρίνεται και η έξοδος κάθε op, για να βρεθεί πού χαλάει.
4. **Unit check ανά νέα οικογένεια glue** πριν από το πρώτο ολόκληρο δίκτυο: ένα slot ανά οικογένεια
   (π.χ. FLAT dW, NHWC dIn, pool NCHW→NHWC) στον Spike με το δικό του oracle. Κοστίζει λεπτά, ενώ ένα λάθος
   στο layout του glue θα κόστιζε ολόκληρο run δικτύου.

## 8. Build και Spike

- Flags/runtime/linker όπως στο `networks/minivggnet/build.sh`: FPGA = `tools/fpga/build_fpga.sh`, Spike =
  `dse/build_spike.sh`, kernels με `-DSEW=32 -O3`, `train.c` `-O0`. Defines:
  `-DALEXNET_BATCHSIZE=32 -DALEXNET_STATIC_MAX_BATCH=32 -DALEXNET_MAX_STEPS=1 -DSKIP_EVAL -DAUGMENT=0`,
  full widths, dropouts 0.25/0.25/0.5.
- Spike: `~/ara/install/riscv-isa-sim/bin/spike --isa=rv64gcv_zfh --varch=vlen:1024,elen:64` για τα `*_L2_V1024`,
  `vlen:2048` για τα `*_L4_V2048`. Ο υπολογιστής έχει 7 GB: έως 2 ταυτόχρονα, `ulimit -v 3000000`, `timeout`.
- Ο χρόνος ενός Spike run στο batch 32 είναι άγνωστος. Πρώτα τρέχει **μόνο** το `nchw_L2_V1024` με
  `-DE2E_STOP_AFTER=fwd` και μετριέται ο χρόνος. Ύστερα τρέχει ολόκληρο και μετά τα υπόλοιπα, ανά δύο.
- Ο κύκλος του Spike είναι μόνο για sanity, όχι εκτίμηση για τον Ara.

## 9. Σειρά εργασιών

| Βήμα | Τι | Τέλος όταν |
|---|---|---|
| 1 | `select.py` από το draft: αποφάσεις Α1–Α6, sources και sha256 για όλα τα slots (G4) | `selection.json` χωρίς άγνωστο source |
| 2 | G2 (fc2 dIn) και G3 (db) | Spike PASS στο oracle τους |
| 3 | Σκελετός `minivggnet_e2e` (src, `e2e_step.c`, χρονομέτρηση, masks, batch 32) με το **vggnet RVV** σε όλα τα ops | Spike: loss/gradients = reference (το ίδιο το vggnet) |
| 4 | `ref/` και σύγκριση μέσα στο binary | το βήμα 3 περνά τη σύγκριση |
| 5 | Έκδοση **NCHW**: glue NCHW/FLAT, unit checks, `make_nets`, Spike L2 και μετά L4 | 2 runs PASS/WARN, πίνακας ανά op |
| 6 | Έκδοση **MIX**: NHWC block 2, pool NCHW↔NHWC (bwd bn3/bn4 με Spike-only αντικαταστάτη μέχρι το G1) | 2 runs |
| 7 | G1: BN NHWC seed-aligned + unrolls, Spike | oracle PASS, VLEN 1024/2048 |
| 8 | Έκδοση **NHWC** και επανάληψη MIX με το G1 | 2 + 2 runs |
| 9 | `report.py`: 6 δίκτυα × ops, απομονωμένοι κύκλοι, ενημέρωση αυτού του αρχείου | — |

Το βήμα 3 υπάρχει για να ελεγχθούν ο σκελετός και η σύγκριση πριν μπει οποιοδήποτε kernel. Μετά τα slots
αντικαθίστανται ένα-ένα.

## 10. Αργότερα, στο FPGA

- Τα ίδια sources με FPGA flags. Για κάθε kernel, `compare_code.py` έναντι του μετρημένου ELF.
- `board.py` του `networks/minivggnet`: XON, polling μόνο στο sentinel/done flag, LLC flush πριν από
  το fetch, φρέσκο programming.
- Το timeout του board πρέπει να μεγαλώσει, γιατί το βήμα είναι ≈ 0.7–1.4 G κύκλοι συν το glue
  (§4, χωρίς τα κενά). Τα G1/G2 και κάθε Spike-only αντικαταστάτης ελέγχονται πρώτα μόνα τους στο board.
  Μόνο αν δεν κάνουν TIMEOUT μπαίνουν στην επιλογή.
- Γνωστό ρίσκο: η τοποθέτηση των arrays στο δίκτυο αλλάζει. Στο `flat_correction` το ίδιο kernel πέρασε
  με baseline placement και έκανε TIMEOUT όταν μετακινήθηκε (todo/flat_remeasurement.md). Ένα TIMEOUT μέσα
  στο δίκτυο ελέγχεται πρώτα με το απομονωμένο binary, πριν αλλάξει η επιλογή.

## 11. Αποφάσεις (κλειστές 2026-11-18, όλα τα προτεινόμενα defaults)

| # | Ερώτημα | Απόφαση |
|---|---|---|
| Α1 | dIn του conv1_1: το vggnet υπολογίζει το `d_image`, αλλά δεν το χρησιμοποιεί | **Παράλειψη.** Δεν τροφοδοτεί καμία παράμετρο, άρα τα gradients δεν αλλάζουν. Σημειώνεται στο report |
| Α2 | Untiled όταν είναι >1% ταχύτερο (Σ3) | **Ναι** |
| Α3 | Επιλογές † (sl_pipe dW με χιλιάδες λάθος στοιχεία στο board, PASS στον Spike) | **Κρατιούνται**, όπως ζητήθηκε. Οι PASS εναλλακτικές μένουν στο §4 και αναφέρονται στο report |
| Α4 | SGD update | **Εκτός** fwd/bwd, δεν τρέχει |
| Α5 | Spike-only αντικαταστάτες για G1/G2 ώστε να τρέξουν τώρα και τα 6 | **Ναι**, με ρητή σήμανση στο manifest και στο report. Δεν μπαίνουν στην τελική επιλογή ούτε πάνε στο FPGA |
| Α6 | Χρόνος: ένα διάστημα ανά op και σύνολα fwd/bwd, prep χωριστά | **Ναι** |

Επόμενο βήμα: §9 βήμα 1 (`select.py`, G4). Πριν από τα υπόλοιπα runs τρέχει μόνο το `nchw_L2_V1024` με
`-DE2E_STOP_AFTER=fwd` για τη μέτρηση του χρόνου Spike (§8).
