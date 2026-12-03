# conv: πού είναι κάθε layer / pass / layout

[conv](INDEX.md) · αυτόματα από τα `measurements.csv` των κελιών (2026-12-02).

| Layer | Pass | Layout | Ροή (μετρήσεις) |
|---|---|---|---|
| conv1_1 | dInput | FLAT | [tilemind_flow](tilemind_flow/minivggnet/conv1_1/dInput/FLAT/) (130) |
| conv1_1 | dInput | NCHW | [tilemind_flow](tilemind_flow/minivggnet/conv1_1/dInput/NCHW/) (63) |
| conv1_1 | dInput | NHWC | [tilemind_flow](tilemind_flow/minivggnet/conv1_1/dInput/NHWC/) (105) |
| conv1_1 | dWeights | FLAT | [tilemind_flow](tilemind_flow/minivggnet/conv1_1/dWeights/FLAT/) (435) |
| conv1_1 | dWeights | NCHW | [tilemind_flow](tilemind_flow/minivggnet/conv1_1/dWeights/NCHW/) (93) |
| conv1_1 | dWeights | NHWC | [tilemind_flow](tilemind_flow/minivggnet/conv1_1/dWeights/NHWC/) (3) |
| conv1_1 | fwd | FLAT | [tilemind_flow](tilemind_flow/minivggnet/conv1_1/fwd/FLAT/) (251) |
| conv1_1 | fwd | NCHW | [tilemind_flow](tilemind_flow/minivggnet/conv1_1/fwd/NCHW/) (102) |
| conv1_1 | fwd | NHWC | [tilemind_flow](tilemind_flow/minivggnet/conv1_1/fwd/NHWC/) (102) |
| conv1_2 | dInput | FLAT | [batch_tiling_flow](batch_tiling_flow/minivggnet/conv1_2/dInput/FLAT/) (78) |
| conv1_2 | dInput | NCHW | [batch_tiling_flow](batch_tiling_flow/minivggnet/conv1_2/dInput/NCHW/) (200) |
| conv1_2 | dInput | NHWC | [batch_tiling_flow](batch_tiling_flow/minivggnet/conv1_2/dInput/NHWC/) (211) |
| conv1_2 | dWeights | FLAT | [batch_tiling_flow](batch_tiling_flow/minivggnet/conv1_2/dWeights/FLAT/) (126) |
| conv1_2 | dWeights | NCHW | [batch_tiling_flow](batch_tiling_flow/minivggnet/conv1_2/dWeights/NCHW/) (94) · [tilemind_flow](tilemind_flow/minivggnet/conv1_2/dWeights/NCHW/) (69) |
| conv1_2 | dWeights | NHWC | [batch_tiling_flow](batch_tiling_flow/minivggnet/conv1_2/dWeights/NHWC/) (79) |
| conv1_2 | fwd | FLAT | [pluto_unroll_flow](pluto_unroll_flow/minivggnet/conv1_2/fwd/FLAT/) (1200) |
| conv1_2 | fwd | NCHW | [pluto_unroll_flow](pluto_unroll_flow/minivggnet/conv1_2/fwd/NCHW/) (1196) |
| conv1_2 | fwd | NCHWc | [pluto_unroll_flow](pluto_unroll_flow/minivggnet/conv1_2/fwd/NCHWc/) (84) |
| conv1_2 | fwd | NHWC | [pluto_unroll_flow](pluto_unroll_flow/minivggnet/conv1_2/fwd/NHWC/) (55) |
| conv2_1 | dInput | FLAT | [tilemind_flow](tilemind_flow/minivggnet/conv2_1/dInput/FLAT/) (145) |
| conv2_1 | dInput | NCHW | [tilemind_flow](tilemind_flow/minivggnet/conv2_1/dInput/NCHW/) (102) |
| conv2_1 | dInput | NHWC | [tilemind_flow](tilemind_flow/minivggnet/conv2_1/dInput/NHWC/) (102) |
| conv2_1 | dWeights | FLAT | [tilemind_flow](tilemind_flow/minivggnet/conv2_1/dWeights/FLAT/) (481) |
| conv2_1 | dWeights | NCHW | [tilemind_flow](tilemind_flow/minivggnet/conv2_1/dWeights/NCHW/) (193) |
| conv2_1 | dWeights | NHWC | [tilemind_flow](tilemind_flow/minivggnet/conv2_1/dWeights/NHWC/) (45) |
| conv2_1 | fwd | FLAT | [tilemind_flow](tilemind_flow/minivggnet/conv2_1/fwd/FLAT/) (212) |
| conv2_1 | fwd | NCHW | [tilemind_flow](tilemind_flow/minivggnet/conv2_1/fwd/NCHW/) (102) |
| conv2_1 | fwd | NHWC | [tilemind_flow](tilemind_flow/minivggnet/conv2_1/fwd/NHWC/) (138) |
| conv2_2 | dInput | FLAT | [batch_tiling_flow](batch_tiling_flow/minivggnet/conv2_2/dInput/FLAT/) (93) |
| conv2_2 | dInput | NCHW | [batch_tiling_flow](batch_tiling_flow/minivggnet/conv2_2/dInput/NCHW/) (180) |
| conv2_2 | dInput | NHWC | [batch_tiling_flow](batch_tiling_flow/minivggnet/conv2_2/dInput/NHWC/) (219) |
| conv2_2 | dWeights | FLAT | [batch_tiling_flow](batch_tiling_flow/minivggnet/conv2_2/dWeights/FLAT/) (130) |
| conv2_2 | dWeights | NCHW | [batch_tiling_flow](batch_tiling_flow/minivggnet/conv2_2/dWeights/NCHW/) (91) · [tilemind_flow](tilemind_flow/minivggnet/conv2_2/dWeights/NCHW/) (88) |
| conv2_2 | dWeights | NHWC | [batch_tiling_flow](batch_tiling_flow/minivggnet/conv2_2/dWeights/NHWC/) (98) |
| conv2_2 | fwd | FLAT | [pluto_unroll_flow](pluto_unroll_flow/minivggnet/conv2_2/fwd/FLAT/) (600) |
| conv2_2 | fwd | NCHW | [pluto_unroll_flow](pluto_unroll_flow/minivggnet/conv2_2/fwd/NCHW/) (600) |
| conv2_2 | fwd | NCHWc | [pluto_unroll_flow](pluto_unroll_flow/minivggnet/conv2_2/fwd/NCHWc/) (139) |
| conv2_2 | fwd | NHWC | [pluto_unroll_flow](pluto_unroll_flow/minivggnet/conv2_2/fwd/NHWC/) (55) |
