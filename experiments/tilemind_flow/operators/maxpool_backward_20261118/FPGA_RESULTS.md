> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# Max pooling backward: real FPGA cycles

Status: **COMPLETE**, 252/252 runs. Outcomes: `{'PASS': 252}`.

Batch32; complete dense input gradient. One call per image, finite varied gradients/indices, no warmup.
Initialization, checking and printing are outside the fenced cycle timer. Same dataset/timing scope for all variants.
Fresh reset/load and DDR binary verification for each image; normal startup/exit LLC flush. No cold-cache claim.
Maximal useful-LMUL packets; four pending output vectors per window, shared grad/index buffers and aligned mask group. All scalar addresses are C. L4_V512 excluded.

## Best measured

| Case | Architecture | Simple cycles | Best cycles | Speedup | LMUL | Factors | Source |
|---|---|---:|---:|---:|---:|---|---|
| pool1_NCHW_backward | L2_V1024 | 7539480 | 7539480 | 1.000× | 1 | `{}` | [C](../../../operators/minivggnet/maxpool/backward/pool1/NCHW/simple.c) |
| pool1_NCHW_backward | L4_V2048 | 5483878 | 5483878 | 1.000× | 1 | `{}` | [C](../../../operators/minivggnet/maxpool/backward/pool1/NCHW/simple.c) |
| pool1_NCHW_backward | L2_V4096 | 7514968 | 7514968 | 1.000× | 1 | `{}` | [C](../../../operators/minivggnet/maxpool/backward/pool1/NCHW/simple.c) |
| pool1_NCHW_backward | L4_V4096 | 5476075 | 5476075 | 1.000× | 1 | `{}` | [C](../../../operators/minivggnet/maxpool/backward/pool1/NCHW/simple.c) |
| pool1_NHWC_backward | L2_V1024 | 4424210 | 4424210 | 1.000× | 1 | `{}` | [C](../../../operators/minivggnet/maxpool/backward/pool1/NHWC/simple.c) |
| pool1_NHWC_backward | L4_V2048 | 3017257 | 3017257 | 1.000× | 1 | `{}` | [C](../../../operators/minivggnet/maxpool/backward/pool1/NHWC/simple.c) |
| pool1_NHWC_backward | L2_V4096 | 4421774 | 4421774 | 1.000× | 1 | `{}` | [C](../../../operators/minivggnet/maxpool/backward/pool1/NHWC/simple.c) |
| pool1_NHWC_backward | L4_V4096 | 3031096 | 3031096 | 1.000× | 1 | `{}` | [C](../../../operators/minivggnet/maxpool/backward/pool1/NHWC/simple.c) |
| pool1_NHWC_to_NCHW_backward | L2_V1024 | 5248844 | 5248844 | 1.000× | 1 | `{}` | [C](../../../operators/minivggnet/maxpool/backward/pool1/NHWC_to_NCHW/simple.c) |
| pool1_NHWC_to_NCHW_backward | L4_V2048 | 4055702 | 4055702 | 1.000× | 1 | `{}` | [C](../../../operators/minivggnet/maxpool/backward/pool1/NHWC_to_NCHW/simple.c) |
| pool1_NHWC_to_NCHW_backward | L2_V4096 | 5258783 | 5258783 | 1.000× | 1 | `{}` | [C](../../../operators/minivggnet/maxpool/backward/pool1/NHWC_to_NCHW/simple.c) |
| pool1_NHWC_to_NCHW_backward | L4_V4096 | 4065793 | 4065793 | 1.000× | 1 | `{}` | [C](../../../operators/minivggnet/maxpool/backward/pool1/NHWC_to_NCHW/simple.c) |
| pool2_NCHW_backward | L2_V1024 | 4162325 | 4162325 | 1.000× | 1 | `{}` | [C](../../../operators/minivggnet/maxpool/backward/pool2/NCHW/simple.c) |
| pool2_NCHW_backward | L4_V2048 | 3450456 | 3450456 | 1.000× | 1 | `{}` | [C](../../../operators/minivggnet/maxpool/backward/pool2/NCHW/simple.c) |
| pool2_NCHW_backward | L2_V4096 | 4174451 | 4174451 | 1.000× | 1 | `{}` | [C](../../../operators/minivggnet/maxpool/backward/pool2/NCHW/simple.c) |
| pool2_NCHW_backward | L4_V4096 | 3463085 | 3463085 | 1.000× | 1 | `{}` | [C](../../../operators/minivggnet/maxpool/backward/pool2/NCHW/simple.c) |
| pool2_NHWC_backward | L2_V1024 | 1878099 | 1406648 | 1.335× | 2 | `{'n': 3, 'out_y': 1, 'out_x': 1, 'v': 1}` | [C](../../../operators/minivggnet/maxpool/backward/pool2/NHWC/unrolls/m2_n3/kernel.c) |
| pool2_NHWC_backward | L4_V2048 | 900125 | 900125 | 1.000× | 1 | `{}` | [C](../../../operators/minivggnet/maxpool/backward/pool2/NHWC/simple.c) |
| pool2_NHWC_backward | L2_V4096 | 1405243 | 1405243 | 1.000× | 1 | `{}` | [C](../../../operators/minivggnet/maxpool/backward/pool2/NHWC/simple.c) |
| pool2_NHWC_backward | L4_V4096 | 902046 | 902046 | 1.000× | 1 | `{}` | [C](../../../operators/minivggnet/maxpool/backward/pool2/NHWC/simple.c) |
| pool2_NHWC_to_NCHW_backward | L2_V1024 | 2324409 | 2314499 | 1.004× | 2 | `{'n': 1, 'out_y': 1, 'out_x': 3, 'v': 1}` | [C](../../../operators/minivggnet/maxpool/backward/pool2/NHWC_to_NCHW/unrolls/m2_out_x3/kernel.c) |
| pool2_NHWC_to_NCHW_backward | L4_V2048 | 1692929 | 1692929 | 1.000× | 1 | `{}` | [C](../../../operators/minivggnet/maxpool/backward/pool2/NHWC_to_NCHW/simple.c) |
| pool2_NHWC_to_NCHW_backward | L2_V4096 | 2087055 | 2087055 | 1.000× | 1 | `{}` | [C](../../../operators/minivggnet/maxpool/backward/pool2/NHWC_to_NCHW/simple.c) |
| pool2_NHWC_to_NCHW_backward | L4_V4096 | 1693744 | 1693744 | 1.000× | 1 | `{}` | [C](../../../operators/minivggnet/maxpool/backward/pool2/NHWC_to_NCHW/simple.c) |

[All measurements / provenance](MEASUREMENTS.json) · [Source catalogue](UNROLL_CATALOGUE.json) · [Clobber audit](CLOBBER_AUDIT.json)
[Raw results](board_runs/)

A partial best is provisional. Non-PASS attempts do not contribute cycles to the ranking.
