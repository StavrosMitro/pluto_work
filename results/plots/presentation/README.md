# MiniVGGNet: σετ παρουσίασης ανά block

Σελίδα: [index.html](index.html) (artifact: https://claude.ai/artifact/G1oBJPp3z6oNakgGnAaVkw).
Όλες οι μετρήσεις, layer ανά layer: ../layer_comparison (https://claude.ai/artifact/3fWwyt9DV6z24k5k3S7Zjm).

```
python3 tools/plots/plot_presentation.py    # -> P*.png / P*.pdf + index.html
```

| Figure | Ερώτηση |
|---|---|
| P00_time_per_layer | Πού πάει ο χρόνος (δίκτυο NHWC, ανά layer, fwd / dIn / dW) |
| P01_networks | NCHW vs MIX vs NHWC, ανά block |
| P10 / P20 _blockN_total | Block 1 / 2: σύνολο ανά έκδοση, ανά είδος op |
| P11 / P21 _blockN_ops | Block 1 / 2: ποιο layout κερδίζει σε κάθε op |
| P12 / P22 _dW_methods | conv1_2 / conv2_2 dW: όλοι οι αλγόριθμοι |
| P30_fc | FC1 / FC2 / BN5 / softmax, W vs Wᵀ στο dInput |
| P40_unroll_spread | Πόσο μετράει η επιλογή unroll / LMUL |
| P41_tiling_NCHW, P41_tiling_NHWC | tiled vs untiled (ίδιο unroll), NCHW + FLAT και NHWC χωριστά |
| P42_scaling | 2× lanes + 2× VLEN, ανά op, ανά block και όλο το βήμα |
| P43_efficiency | % της FMA peak (4 FLOP/κύκλο/lane, υπόθεση) |
| P44_memory | working set ανά kernel έναντι LLC 2 MiB |
| P45_lmul (+ πίνακας, `lmul_unrolls.csv`) | L2·1024 / L4·2048: ποιο LMUL και ποιο unroll νικάει ανά layer · op · layout |
| P46_nchw_dW | NCHW dW: όλες οι υλοποιήσεις ανά layer (L2·1024, L4·2048) |
| P47_nchw_dW_packed_gather | 3 packed im2col + GEMM και 2 direct gather (gather_comparison/COMPARISON.md, 5 bitstreams) |
| P48_nchw_dW_packing_vs_tiling | conv1_2 / conv2_2: packing (κατακόρυφη απόσταση) και cache tiling (κλίση) χωριστά |
| P49_nchw_dW_packed_vs_gather | καλύτερο packed ÷ καλύτερο gather ανά layer και bitstream |
| P50_nchw_dW_reduction_vs_im2col | NCHW spatial reduction (direct) vs καλύτερο im2col + GEMM, L2·1024 / L4·2048 |
| P51_nchw_dW_gather_nchw_flat | NCHW dW: gather vs NCHW direct vs FLAT direct (fastest PASS), L2·1024 / L4·2048 |
| P52_dW_best_nchw_vs_nhwc | καλύτερο από gather / NCHW / FLAT ανά layer έναντι NHWC, και άθροισμα των 4 conv |
| P53_fc_tiling | FC1 / FC2 fwd και dW: tiled vs untiled (ίδιο unroll), L2·1024 / L2·4096 / L4·2048 |

Κανόνες: δίκτυα / blocks / ops από `networks/minivggnet_e2e/selection_draft.csv` (L2_V1024, L4_V2048).
Τα bn1/bn2 και bn3/bn4 μετράνε ×2. Στα NHWC κομμάτια το BN παίρνει τον χρόνο του NCHW BN (G1).
Το conv1_1 dIn δεν μετράει (Α1). Το fc2 dIn λείπει από όλες τις εκδόσεις (G2).
Αθροίσματα απομονωμένων kernels, όχι χρόνος δικτύου. Τα υπόλοιπα figures (unroll, tiling, scaling, efficiency)
διαβάζουν το `../layer_comparison/measurements.csv`.
