# FC1 του MiniVGGNet: forward και dWeights στο Pluto

Layer: fc1 του «full» variant του vggnet (`-DC2_CHANNELS=64 -DFC1_LAYER=512`): **4096 → 512, batch 32, fp32**.
Τα inputs είναι αντίγραφα του πραγματικού κώδικα. Τα αρχεία του vggnet, αμετάβλητα, είναι στο `vggnet_src/`.

| Input | Από | Πράξη |
|---|---|---|
| [pluto_fc_forward_input.c](pluto_fc_forward_input.c) | `matrix.c`, `matrix_multiply_eps` | `c[32][512] += a[32][4096] · b[4096][512]`. Το bias μπαίνει στην αρχικοποίηση του `c`, και στο RVV με `vmv`/`vfmv`. |
| [pluto_fc_dweights_input.c](pluto_fc_dweights_input.c) | `fc_layer.c`, `fc_op_backward_full` | `dW[4096][512] += inputᵀ[4096][32] · d_output[32][512]`, απλό άθροισμα χωρίς το `if` του threshold. |

## Runs: αυτόματο tiling, μία έκδοση με pet και μία με rar (2026-11-06)

Κοινά flags: `--noparallel --tile --determine-tile-size --cache-size=2097152 --data-element-size=4 --nounrolljam`.
Η «pet» έκδοση προσθέτει `--pet`. Η «rar» έκδοση προσθέτει `--rar` χωρίς `--pet` (frontend clan), γιατί με `--pet` το
`--rar` αγνοείται. Κάθε φάκελος έχει `input.c`, `command.txt`, `out.c` και `out.log`. Όλα τα checksums ταιριάζουν.

| Φάκελος | Εξαρτήσεις | Scheduler | Tiles (σειρά hyperplanes) | Τελική nest | Χωράει στο LLC; |
|---|---:|---|---|---|---|
| `fwd_auto_pet` | 3 | `(i, p, j)` | 32, 512, 1024 | `j/1024 → i → j → p` | **όχι**: tile του W 2 MiB, 11 lines/set |
| `fwd_auto_rar` | 6 | `(i, p, j)` | 32, 512, 1024 | ίδια με pet | **όχι** |
| `dw_auto_pet` | 3 | `(k, i, p)` | 32, 512, 960 | `k/32 → k → p → i` | ναι: το dW στους registers, γράφεται μία φορά |
| `dw_auto_rar` | 6 | `(p, i, k)` | 32, 32, 15888 | `i/32 → p → k → i` | **όχι**: tile 32 στηλών του dW, 35 lines/set |

i/p = batch, j/k = 4096, p/i = 512 έξοδος. Το «Χωράει» είναι υπολογισμός lines ανά set: LLC 2 MiB, 8 ways, πίνακες
δηλωμένοι ο ένας μετά τον άλλον. Δεν είναι μέτρηση.

- **Forward:** pet και rar δίνουν το ίδιο. Το μοντέλο του Pluto γεμίζει όλη την cache με το tile του W (1024 γραμμές =
  2 MiB) και δεν λογαριάζει τα `a`, `c` ούτε την associativity. Το μέγιστο που χωράει είναι 640 γραμμές (8/8 ways).
  Με 512 μένει ένα way ελεύθερο και το tile διαιρεί το 4096: tile.sizes `32 512 512`.
- **dW pet:** output stationary, κάθε στοιχείο του dW γράφεται μία φορά. Το tile στο `k` απλώς τυλίγει το `k`.
- **dW rar:** το batch πάει έξω από τις γραμμές του dW, οπότε κάθε στοιχείο διαβάζεται και γράφεται 32 φορές.
  Ως tile διαλέγει 32 **στήλες** του dW: 512 KiB σε κομμάτια των 128 B που απέχουν 2 KiB. Πέφτουν στο 1/16 των sets,
  με 32 lines ανά set, ενώ υπάρχουν 8 ways. Το vector loop έχει επίσης το πολύ 32 στοιχεία.

## Πότε pet, πότε rar

- **pet:** frontend πάνω στο clang. Χρειάζεται όταν ο κώδικας έχει C που ο clan δεν διαβάζει: κλήσεις συναρτήσεων
  (`sqrtf`, `fabsf`), σύνθετες εκφράσεις και conditionals. Παράδειγμα: το fused BN.
- **rar:** για read-only πίνακες που ξαναχρησιμοποιούνται, κάτι που οι πραγματικές εξαρτήσεις δεν δείχνουν. Το Pluto
  μετρά όμως την απόσταση σε επαναλήψεις, όχι σε bytes, και βάζει έξω το μικρότερο loop (εδώ το batch). Θέλει απλό
  κώδικα (clan) και κοστίζει χρόνο και μνήμη (N6: χωρίς `--lastwriter` τελείωνε η μνήμη στο NCHW).
- Μαζί δεν γίνονται: με `--pet` το `--rar` αγνοείται.

Προηγούμενα runs (χειροκίνητο `tile.sizes`, χωρίς tiling, `--lastwriter`, batch 8192) σβήστηκαν. Τα συμπεράσματά τους
είναι στις σημειώσεις της συζήτησης: χωρίς tiling και τα δύο ίδια με το vggnet, `(i, j, p)` και `(k, p, i)`. Με batch
8192 και `--rar`, το forward βγαίνει `(j, i, p)`, δηλαδή weight stationary.

## Απλό vectorization (χωρίς unroll), 2026-11-06

[vectorize_simple.py](vectorize_simple.py) → `<run>/rvv_simple.c`. Τα loops του `out.c` μένουν όπως είναι. Το vector
loop γίνεται strip με `vsetvli` (m1) και τυλίγει το εσωτερικό scalar loop L. Ό,τι δεν εξαρτάται από το L μένει σε
register: στο forward και στο dW pet το άθροισμα (`v0`), στο dW rar το `d_output` (`v1`). Το άθροισμα ξεκινά από το
bias (forward) ή από 0 (dW) στον πρώτο όρο. Έλεγχος: [simple/](simple/) (`main.c`, `build_spike.sh`): ακέραια
δεδομένα, σύγκριση ανά στοιχείο.

| Kernel | Σώμα του L | Εντολές στο Spike V256 / V1024 / V4096 | Αποτέλεσμα |
|---|---|---|---|
| fwd_auto_pet | `vle b`, `vfmacc.vf` | 58,8 M / 14,7 M / 3,68 M | PASS ×3 |
| fwd_auto_rar | ίδιο με pet | ίδιο | PASS ×3 |
| dw_auto_pet | `vle d_output`, `vfmacc.vf` | 48,9 M / 12,5 M / 3,44 M | PASS ×3 |
| dw_auto_rar | `vle dW`, `vfmacc.vf`, `vse dW` | 67,1 M / 16,8 M / **16,8 M** | PASS ×3 |

Οι εντολές του Spike δεν είναι κύκλοι. Το dw rar σταματά να κερδίζει πάνω από V1024, γιατί το tile των 32 στηλών
κόβει το VL στα 32.

## Register blocking: όλα τα unrolls για m1/2/4/8 (2026-11-06)

[unroll.py](unroll.py) → `<run>/unrolled/u<U>_m<L>_<ld|db>.c`, `table.c`, `variants.csv`. Ίδια ανάγνωση του `out.c` με
το απλό vectorization. Το loop P, ακριβώς έξω από το εσωτερικό scalar loop L, γίνεται unroll-and-jam κατά U:

| Run | P (unroll) | L | Τι μένει στους registers |
|---|---|---|---|
| fwd pet/rar | `i` (batch) | `j` | U αθροίσματα `c[i+u][strip]`. Ένα `vle b[j]` → U `vfmacc` |
| dw pet | `k` (γραμμές dW) | `p` | U αθροίσματα `dW[k+u][strip]`. Ένα `vle d_output[p]` → U `vfmacc` |
| dw rar | `p` (batch) | `k` | U διανύσματα `d_output[p+u]`. `dW[k]` ένα load, U όροι, ένα store |

- **Μόνο db (double buffering):** το L ανά 2, με εναλλαγή δύο registers για το κοινό operand. Το ld (ένας register)
  βγήκε, γιατί δεν μας ενδιαφέρει (απόφαση 2026-11-06). Registers (U + 2) × LMUL ≤ 32. Γράφονται **όλα** τα U από 1 έως
  το μέγιστο: m1 30, m2 14, m4 6, m8 2, άρα **52 variants ανά run**, 208 συνολικά.
- Όταν το U δεν διαιρεί το 32, οι γραμμές που περισσεύουν γίνονται ένα block-ουρά με λιγότερους registers.
- Bias: ένα `vle` στο πρώτο πέρασμα και `vmv.v.v` στα υπόλοιπα αθροίσματα. Στα επόμενα tiles φορτώνεται το μερικό
  άθροισμα. Στο dW το άθροισμα ξεκινά από `vmv.v.i 0`.
- Έλεγχος: [unrolled_test/](unrolled_test/) (`main.c`, `build_spike.sh`), ένα binary ανά run. Το Spike τρέχει όλα τα
  variants. Στο FPGA τρέχει μόνο ό,τι έχει 100% VL (`-DNV` = 512, ή 32 για το dw rar). Η λίστα: [RUN_LIST.md](RUN_LIST.md).
- **Spike (db, 2026-11-06): 208 variants × V1024 και V4096 = 416/416 PASS**, χωρίς warnings (`unrolled_test/build/results.tsv`).
  Εντολές (όχι κύκλοι), V1024: forward από 10,5 M (u1 m1) σε 0,99 M (u2 m8), dW pet από 12,5 M σε 1,08 M, dW rar από
  12,6 M σε 6,4 M (u10 m1). Το dW rar δεν πέφτει παρακάτω, γιατί το VL μένει 32 και κάθε `k` κάνει load και store του dW.
  Το μεγαλύτερο LMUL μειώνει τις εντολές επειδή υπάρχουν λιγότερα strips. Τη σειρά θα τη δώσουν οι κύκλοι στο board.

## dW + update σε fusion (2026-11-06)

[pluto_fc_dweights_update_input.c](pluto_fc_dweights_update_input.c): το dW (S1) και το `sgd_step` του `train.c` για τα
βάρη του fc1 (S2: `v = 0.9v − lr(dW + wd·w)`, S3: clip στο [−1, 1], S4: `w += v`) σε ένα SCoP. Το fusion είναι νόμιμο:
το `fc_op_backward_full` κάνει πρώτα το dInput (διαβάζει το W) και μετά το dW, και μετά από αυτό κανείς δεν διαβάζει το
W του fc1 στο ίδιο βήμα. `--pet --notile --nounrolljam`. Τα checksums των dW, v, w ταιριάζουν και στα δύο.

| Φάκελος | Fusion | Σειρά |
|---|---|---|
| `dwu_smartfuse` | default | **χωρίς fusion:** dW `(k, p, i)` και μετά χωριστό loop του update `(k, i)`. Το smartfuse κόβει ανάμεσα σε SCCs διαφορετικών διαστάσεων (3D και 2D) |
| **`dwu_maxfuse`** | `--maxfuse` | **πλήρες fusion ανά στοιχείο:** `k → i → [p: dW += …] → S2, S3, S4`. Κάθε στοιχείο του dW ενημερώνει το w αμέσως μόλις τελειώσει το άθροισμά του |

Στο maxfuse το `p` είναι μέσα από το `i`, οπότε το Pluto δεν σημείωσε vector loop (`lbv`/`ubv`). Ο φυσικός άξονας
του vector είναι το `i`: parallel και συνεχές στα dW, v, w, `d_output`. Με strip στο `i` έξω από το `p`, το άθροισμα
μένει στον register και το update γίνεται στους registers.

**Με αυτόματο tiling** (`dwu_maxfuse_auto`: `--tile --determine-tile-size --cache-size=2097152 --data-element-size=4
--maxfuse`): χωρίς crash, checksums ίδια. Tiles `32, 512, 960`, άρα σε κάθε tile 32 γραμμών πρώτα το dW των 32 γραμμών
`(k, p, i)` με vector `i` 0..511, και μετά το update των ίδιων γραμμών. Το fusion γίνεται ανά tile, όχι ανά στοιχείο:
το tile του dW (64 KiB) γράφεται και ξαναδιαβάζεται από το LLC. Σε σχέση με το `dwu_maxfuse` (`--notile`), η κίνηση
προς τη DDR μένει ίδια, αλλά το update φορτώνει το dW από τη μνήμη αντί να το παίρνει από τον register.

**Generator μόνο για το fused:** [unroll_fused.py](unroll_fused.py) → `dwu_maxfuse/unrolled/` (52 variants, μόνο db).
Ελέγχει ότι το `out.c` έχει ακριβώς τη μορφή `k → i → [p: dW] → S2, S3, S4` και παίρνει από εκεί όρια, ονόματα και
σταθερές.

- Unroll του `k` κατά U: U αθροίσματα `dW[k+u][strip]` στους registers, που ξεκινούν από 0.
- Το `p` ανά 2, με δύο registers για το `d_output`.
- Μετά το `p`, οι δύο registers κρατούν το `v` και το `w` μιας γραμμής, και το update γίνεται με το μοτίβο του χρήστη:
  `vfmacc.vf acc, wd, w` (weight decay), `vfmul.vf v, v, momentum`, `vfnmsac.vf v, lr, acc`, `vfmax`/`vfmin` για το
  clip, `vfadd.vv w, w, v`, `vse v`, `vse w`.
- Το dW γράφεται πριν από το update. Το `-DFC_NO_DW_STORE` βγάζει αυτή την εγγραφή.
- Με FMA η στρογγυλοποίηση διαφέρει από το C του `sgd_step`. Ο έλεγχος (`unrolled_test`, `KIND_DW=2`) ακολουθεί τις
  ίδιες fused πράξεις (`fmaf`) και συγκρίνει dW, v, w ακριβώς.

## Επόμενο: το script (register blocking + RVV), χωρίς unroll από το Pluto

- **Forward:** `j/512 → i → j → p` (tile.sizes `32 512 512`). Unroll του `i` κατά Ub: ένα `vle` του W τροφοδοτεί Ub
  αθροίσματα.
- **dW:** `k → p → i` (το pet). Unroll του `k` κατά Uk: ένα `vle` του `d_output[p]` τροφοδοτεί Uk γραμμές του dW.

## Runs με τα tile sizes του μοντέλου v3.1 (2026-11-07)

Ίδια input και flags με τα auto runs, χωρίς το `--determine-tile-size`. Το `tile.sizes` βγαίνει από το
`~/pluto_work/tss/tools/tile_sizes.py` (log: `tile_sizes.log`) και τρέχει το stock Pluto. Το `out.c` είναι ίδιο byte
προς byte με του v3.1, και το checksum ίδιο με τα auto runs. Τα variants βγαίνουν από το `unroll.py` χωρίς αλλαγή.

| Φάκελος | Από | Tiles | Τελική nest | Lines/set (μοντέλο = πραγματικό) | Spike V1024 / V4096 |
|---|---|---|---|---|---|
| `fwd_v31_pet` | `fwd_auto_pet` | 32, 512, 512 | `j/512 → i → j → p` | 7 | 52/52 / 52/52 PASS |
| `dw_v31_pet` | `dw_auto_pet` | 512, 512, 32 | `k/512 → k → p → i` | 7 | 52/52 / 52/52 PASS |
| `dw_v31_rar` | `dw_auto_rar` | 32, 512, 512 | `k/512 → p → k → i` | 7 | 52/52 / 52/52 PASS |

- Στο dW rar το vector loop `i` μένει ολόκληρο, άρα `NV=512` αντί για 32.
- Τα lines/set ισχύουν με τους πίνακες σε αρχή line (128 B).

Τα board images (με `aligned(128)`), η σύγκριση με τα σημερινά και η λίστα runs είναι στο
`../conv/fpga/fc_v31/README.md`. Δεν έχουν τρέξει στο board.
