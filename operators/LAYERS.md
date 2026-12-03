# operators: πού είναι κάθε layer / pass / layout

[operators](INDEX.md) · αυτόματα από τα `measurements.csv` των κελιών (2026-12-02).

| Layer | Pass | Layout | Ροή (μετρήσεις) |
|---|---|---|---|
| bn1_bn2 | bwd | NCHW | [tilemind_flow](tilemind_flow/minivggnet/bn1_bn2/bwd/NCHW/) (25) |
| bn1_bn2 | bwd | NHWC | [tilemind_flow](tilemind_flow/minivggnet/bn1_bn2/bwd/NHWC/) (5) |
| bn1_bn2 | fwd | NCHW | [tilemind_flow](tilemind_flow/minivggnet/bn1_bn2/fwd/NCHW/) (25) |
| bn1_bn2 | fwd | NHWC | [tilemind_flow](tilemind_flow/minivggnet/bn1_bn2/fwd/NHWC/) (5) |
| bn3_bn4 | bwd | NCHW | [tilemind_flow](tilemind_flow/minivggnet/bn3_bn4/bwd/NCHW/) (20) |
| bn3_bn4 | bwd | NHWC | [tilemind_flow](tilemind_flow/minivggnet/bn3_bn4/bwd/NHWC/) (5) |
| bn3_bn4 | fwd | NCHW | [tilemind_flow](tilemind_flow/minivggnet/bn3_bn4/fwd/NCHW/) (20) |
| bn3_bn4 | fwd | NHWC | [tilemind_flow](tilemind_flow/minivggnet/bn3_bn4/fwd/NHWC/) (5) |
| bn5 | bwd | NC | [tilemind_flow](tilemind_flow/minivggnet/bn5/bwd/NC/) (9) |
| bn5 | fwd | NC | [tilemind_flow](tilemind_flow/minivggnet/bn5/fwd/NC/) (23) |
| pool1 | bwd | NCHW | [tilemind_flow](tilemind_flow/minivggnet/pool1/bwd/NCHW/) (40) |
| pool1 | bwd | NHWC | [tilemind_flow](tilemind_flow/minivggnet/pool1/bwd/NHWC/) (40) |
| pool1 | bwd | NHWC_to_NCHW | [tilemind_flow](tilemind_flow/minivggnet/pool1/bwd/NHWC_to_NCHW/) (40) |
| pool1 | fwd | NCHW | [tilemind_flow](tilemind_flow/minivggnet/pool1/fwd/NCHW/) (77) |
| pool1 | fwd | NCHW_to_NHWC | [tilemind_flow](tilemind_flow/minivggnet/pool1/fwd/NCHW_to_NHWC/) (77) |
| pool1 | fwd | NHWC | [tilemind_flow](tilemind_flow/minivggnet/pool1/fwd/NHWC/) (77) |
| pool2 | bwd | NCHW | [tilemind_flow](tilemind_flow/minivggnet/pool2/bwd/NCHW/) (40) |
| pool2 | bwd | NHWC | [tilemind_flow](tilemind_flow/minivggnet/pool2/bwd/NHWC/) (46) |
| pool2 | bwd | NHWC_to_NCHW | [tilemind_flow](tilemind_flow/minivggnet/pool2/bwd/NHWC_to_NCHW/) (46) |
| pool2 | fwd | NCHW | [tilemind_flow](tilemind_flow/minivggnet/pool2/fwd/NCHW/) (77) |
| pool2 | fwd | NCHW_to_NHWC | [tilemind_flow](tilemind_flow/minivggnet/pool2/fwd/NCHW_to_NHWC/) (95) |
| pool2 | fwd | NHWC | [tilemind_flow](tilemind_flow/minivggnet/pool2/fwd/NHWC/) (95) |
| softmax | bwd | NC | [tilemind_flow](tilemind_flow/minivggnet/softmax/bwd/NC/) (5) |
| softmax | fwd | NC | [handwritten](handwritten/minivggnet/softmax/fwd/NC/) (5) · [tilemind_flow](tilemind_flow/minivggnet/softmax/fwd/NC/) (5) |
