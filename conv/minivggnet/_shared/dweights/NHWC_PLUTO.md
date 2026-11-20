# NHWC dW μέσω Pluto (RSCK)

Πηγή: [conv_nhwc.c](conv_nhwc.c), `O[r][s][c][k] += I[n][h+r][w+s][c]*G[n][h][w][k]`:
το dW γράφεται στη διάταξη βαρών του forward NHWC (`W[r][s][c][k]`).
Παράγεται από το [produce_nhwc.py](produce_nhwc.py). LLC 2097152 bytes, float32, χωρίς unroll-jam.
Μόνο το αυθεντικό Pluto (`~/pluto`), χωρίς patch. Ένα crash καταγράφεται ως αποτέλεσμα.

Κοινά flags: `--pet` `--noparallel` `--ufactor=1` `--nounrolljam`.

## Μόνο loop ordering

Flags: `--notile` `--intratileopt`. Φάκελος: [order_scalar/](../../../dweights/order_scalar).

| Kernel | Τελικό schedule | Tiles: μέγεθος → πλήθος | Εσωτερικό | Skew | Έλεγχος |
|---|---|---|---|---|---|
| nhwc_conv1_2_n16 | `(k, r, s, c, n, h, w)` | — | w | όχι | PASS |
| nhwc_conv2_2_n16 | `(k, r, s, c, n, 15n+h, w)` | — | w | ναι | PASS |
| nhwc_conv1_2_n32 | `(k, r, s, c, n, h, w)` | — | w | όχι | PASS |
| nhwc_conv2_2_n32 | `(k, r, s, c, n, 15n+h, w)` | — | w | ναι | PASS |
| nhwc_conv1_2_n64 | `(k, r, s, c, n, 31n+h, w)` | — | w | ναι | PASS |
| nhwc_conv2_2_n64 | `(k, r, s, c, n, 15n+h, w)` | — | w | ναι | PASS |

## Batch-only tiling (manual tile.sizes)

Flags: `--identity` `--tile` `--intratileopt` `--nodiamond-tile`. Φάκελος: [batch_only/output_stationary/](../../../dweights/batch_only/output_stationary).

| Kernel | Τελικό schedule | Tiles: μέγεθος → πλήθος | Εσωτερικό | Skew | Έλεγχος |
|---|---|---|---|---|---|
| nhwc_conv1_2_n16 | `(1, k/32, zT8, r/3, zT10, s/3, zT12, c/32, zT14, n/7, 1, r, 1, s, 1, c, 1, n, 1, h, 1, w, k, 0)` | k/32→1, r/3→1, s/3→1, c/32→1, n/7→3 | k | όχι | PASS |
| nhwc_conv2_2_n16 | `(1, k/64, zT8, r/3, zT10, s/3, zT12, c/64, zT14, n/13, 1, r, 1, s, 1, c, 1, n, 1, h, 1, w, k, 0)` | k/64→1, r/3→1, s/3→1, c/64→1, n/13→2 | k | όχι | PASS |
| nhwc_conv1_2_n32 | `(1, k/32, zT8, r/3, zT10, s/3, zT12, c/32, zT14, n/7, 1, r, 1, s, 1, c, 1, n, 1, h, 1, w, k, 0)` | k/32→1, r/3→1, s/3→1, c/32→1, n/7→5 | k | όχι | PASS |
| nhwc_conv2_2_n32 | `(1, k/64, zT8, r/3, zT10, s/3, zT12, c/64, zT14, n/13, 1, r, 1, s, 1, c, 1, n, 1, h, 1, w, k, 0)` | k/64→1, r/3→1, s/3→1, c/64→1, n/13→3 | k | όχι | PASS |
| nhwc_conv1_2_n64 | `(1, k/32, zT8, r/3, zT10, s/3, zT12, c/32, zT14, n/7, 1, r, 1, s, 1, c, 1, n, 1, h, 1, w, k, 0)` | k/32→1, r/3→1, s/3→1, c/32→1, n/7→10 | k | όχι | PASS |
| nhwc_conv2_2_n64 | `(1, k/64, zT8, r/3, zT10, s/3, zT12, c/64, zT14, n/13, 1, r, 1, s, 1, c, 1, n, 1, h, 1, w, k, 0)` | k/64→1, r/3→1, s/3→1, c/64→1, n/13→5 | k | όχι | PASS |

TN: το μέγιστο batch tile ώστε I + G + dW ≤ LLC (λογικό footprint, [batch_tiling.py](../../../../tools/conv/batch_tiling.py)).
Οι άλλοι άξονες μένουν ολόκληροι.

## Αυτόματο tiling του Pluto (free scheduler)

Flags: `--tile` `--determine-tile-size` `--cache-size=2097152` `--data-element-size=4` `--intratileopt` `--nodiamond-tile`. Φάκελος: [auto_tiled/](../../../dweights/auto_tiled).

| Kernel | Τελικό schedule | Tiles: μέγεθος → πλήθος | Εσωτερικό | Skew | Έλεγχος |
|---|---|---|---|---|---|
| nhwc_conv1_2_n16 | **crash**: `double free or corruption (out)` ([pluto.log](../../../../results/conv/dweights/auto_tiled/nhwc_conv1_2_n16/pluto.log)) | — | — | — | δεν έτρεξε |
| nhwc_conv2_2_n16 | **crash**: `free(): invalid next size (fast)` ([pluto.log](../../../../results/conv/dweights/auto_tiled/nhwc_conv2_2_n16/pluto.log)) | — | — | — | δεν έτρεξε |
| nhwc_conv1_2_n32 | **crash**: `double free or corruption (out)` ([pluto.log](../../../../results/conv/dweights/auto_tiled/nhwc_conv1_2_n32/pluto.log)) | — | — | — | δεν έτρεξε |
| nhwc_conv2_2_n32 | **crash**: `free(): invalid next size (fast)` ([pluto.log](../../../../results/conv/dweights/auto_tiled/nhwc_conv2_2_n32/pluto.log)) | — | — | — | δεν έτρεξε |
| nhwc_conv1_2_n64 | **crash**: `free(): invalid next size (fast)` ([pluto.log](../../../../results/conv/dweights/auto_tiled/nhwc_conv1_2_n64/pluto.log)) | — | — | — | δεν έτρεξε |
| nhwc_conv2_2_n64 | **crash**: `free(): invalid next size (fast)` ([pluto.log](../../../../results/conv/dweights/auto_tiled/nhwc_conv2_2_n64/pluto.log)) | — | — | — | δεν έτρεξε |

Ο έλεγχος είναι ο ανεξάρτητος checker του dW ([check.c](check.c)), μέσω του `WEIGHT_GRAD` του [dweights.h](dweights.h). Δεν έγινε πρόσβαση στο FPGA.
