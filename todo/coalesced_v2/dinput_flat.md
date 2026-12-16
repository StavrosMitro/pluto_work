# dInput/FLAT

Κελιά: conv1_2, conv2_1, conv2_2.

## Αλλαγή: μόνο η 1

Ο μηδενισμός γίνεται στους registers, στο πρώτο reduction tile. Τα υπόλοιπα (tiling, unrolls, taps) μένουν όπως στο v1.

## Runs: 6 (top-1) ή 18 (top-3)

Ο νικητής του v1 είναι `m2_up15_uv1_sc` σε όλα τα κελιά. Τα top-3 απέχουν ≤ 4.3% από αυτόν. Λίστα: [runs/top3_dinput_flat_dw_nhwc.tsv](runs/top3_dinput_flat_dw_nhwc.tsv), όπου rank 1 σημαίνει top-1.

## Τι περιμένουμε

Εκτίμηση ×1.02–1.05.

## Σύγκριση

| Baseline | Κάλυψη |
|---|---|
| pluto_flow | όλα τα κελιά |
| TileMind | conv2_1 (v1: 1.04–1.06 του TileMind) |
| batch tiling | conv1_2, conv2_2 |

Με το batch tiling η σύγκριση γίνεται μόνο kernel με kernel ([comparison.md](comparison.md)).
