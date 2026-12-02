> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# Max pooling forward: real FPGA cycles

Status: **COMPLETE**, 492/492 runs. Outcomes: `{'PASS': 390, 'TIMEOUT': 102}`.

Batch32; full values + int32 local argmax. One call per image, finite varied dataset0, no warmup.
Initialization, checking and printing are outside the fenced cycle timer. Same dataset/timing scope for all variants.
Fresh reset/load and DDR binary verification for each image; normal startup/exit LLC flush. No cold-cache claim.
The initial all-feasible m1/scalar-assembly experiment is excluded. Active unrolls use the established maximal/useful-LMUL operator grouping rules and scalar C addresses.

## Best measured

| Case | Architecture | Simple cycles | Best cycles | Speedup | LMUL | Factors | Source |
|---|---|---:|---:|---:|---:|---|---|
| pool1_NCHW | L2_V1024 | 10309445 | 10209337 | 1.010× | 1 | `{'n': 1, 'c': 1, 'out_y': 15, 'v': 1}` | [C](../../../operators/minivggnet/maxpool/forward/pool1/NCHW/unrolls/unroll_m1_out_y15/kernel.c) |
| pool1_NCHW | L4_V2048 | 8100254 | 8100254 | 1.000× | 1 | `{}` | [C](../../../operators/minivggnet/maxpool/forward/pool1/NCHW/simple.c) |
| pool1_NCHW | L2_V4096 | 10330448 | 10231143 | 1.010× | 1 | `{'n': 1, 'c': 1, 'out_y': 15, 'v': 1}` | [C](../../../operators/minivggnet/maxpool/forward/pool1/NCHW/unrolls/unroll_m1_out_y15/kernel.c) |
| pool1_NCHW | L4_V4096 | 8090817 | 8090817 | 1.000× | 1 | `{}` | [C](../../../operators/minivggnet/maxpool/forward/pool1/NCHW/simple.c) |
| pool1_NCHW_to_NHWC | L2_V1024 | 7149659 | 7071017 | 1.011× | 1 | `{'n': 1, 'out_y': 1, 'out_x': 15, 'v': 1}` | [C](../../../operators/minivggnet/maxpool/forward/pool1/NCHW_to_NHWC/unrolls/unroll_m1_out_x15/kernel.c) |
| pool1_NCHW_to_NHWC | L4_V2048 | 6031353 | 5944727 | 1.015× | 1 | `{'n': 1, 'out_y': 1, 'out_x': 15, 'v': 1}` | [C](../../../operators/minivggnet/maxpool/forward/pool1/NCHW_to_NHWC/unrolls/unroll_m1_out_x15/kernel.c) |
| pool1_NCHW_to_NHWC | L2_V4096 | 7169856 | 7092257 | 1.011× | 1 | `{'n': 1, 'out_y': 1, 'out_x': 15, 'v': 1}` | [C](../../../operators/minivggnet/maxpool/forward/pool1/NCHW_to_NHWC/unrolls/unroll_m1_out_x15/kernel.c) |
| pool1_NCHW_to_NHWC | L4_V4096 | 6038384 | 5949176 | 1.015× | 1 | `{'n': 1, 'out_y': 1, 'out_x': 15, 'v': 1}` | [C](../../../operators/minivggnet/maxpool/forward/pool1/NCHW_to_NHWC/unrolls/unroll_m1_out_x15/kernel.c) |
| pool1_NHWC | L2_V1024 | 4440871 | 4440871 | 1.000× | 1 | `{}` | [C](../../../operators/minivggnet/maxpool/forward/pool1/NHWC/simple.c) |
| pool1_NHWC | L4_V2048 | 3345179 | 3345179 | 1.000× | 1 | `{}` | [C](../../../operators/minivggnet/maxpool/forward/pool1/NHWC/simple.c) |
| pool1_NHWC | L2_V4096 | 4434163 | 4434163 | 1.000× | 1 | `{}` | [C](../../../operators/minivggnet/maxpool/forward/pool1/NHWC/simple.c) |
| pool1_NHWC | L4_V4096 | 3348053 | 3348053 | 1.000× | 1 | `{}` | [C](../../../operators/minivggnet/maxpool/forward/pool1/NHWC/simple.c) |
| pool2_NCHW | L2_V1024 | 5901616 | 5901616 | 1.000× | 1 | `{}` | [C](../../../operators/minivggnet/maxpool/forward/pool2/NCHW/simple.c) |
| pool2_NCHW | L4_V2048 | 4951371 | 4951371 | 1.000× | 1 | `{}` | [C](../../../operators/minivggnet/maxpool/forward/pool2/NCHW/simple.c) |
| pool2_NCHW | L2_V4096 | 5898015 | 5898015 | 1.000× | 1 | `{}` | [C](../../../operators/minivggnet/maxpool/forward/pool2/NCHW/simple.c) |
| pool2_NCHW | L4_V4096 | 4944744 | 4944744 | 1.000× | 1 | `{}` | [C](../../../operators/minivggnet/maxpool/forward/pool2/NCHW/simple.c) |
| pool2_NCHW_to_NHWC | L2_V1024 | 3490028 | 3154635 | 1.106× | 2 | `{'n': 1, 'out_y': 1, 'out_x': 7, 'v': 1}` | [C](../../../operators/minivggnet/maxpool/forward/pool2/NCHW_to_NHWC/unrolls/unroll_m2_out_x7/kernel.c) |
| pool2_NCHW_to_NHWC | L4_V2048 | 2637985 | 2623636 | 1.005× | 1 | `{'n': 1, 'out_y': 1, 'out_x': 8, 'v': 1}` | [C](../../../operators/minivggnet/maxpool/forward/pool2/NCHW_to_NHWC/unrolls/unroll_m1_out_x8/kernel.c) |
| pool2_NCHW_to_NHWC | L2_V4096 | 3171756 | 3149305 | 1.007× | 1 | `{'n': 1, 'out_y': 1, 'out_x': 8, 'v': 1}` | [C](../../../operators/minivggnet/maxpool/forward/pool2/NCHW_to_NHWC/unrolls/unroll_m1_out_x8/kernel.c) |
| pool2_NCHW_to_NHWC | L4_V4096 | 2638543 | 2625877 | 1.005× | 1 | `{'n': 1, 'out_y': 1, 'out_x': 8, 'v': 1}` | [C](../../../operators/minivggnet/maxpool/forward/pool2/NCHW_to_NHWC/unrolls/unroll_m1_out_x8/kernel.c) |
| pool2_NHWC | L2_V1024 | 2097564 | 1607043 | 1.305× | 2 | `{'n': 1, 'out_y': 7, 'out_x': 1, 'v': 1}` | [C](../../../operators/minivggnet/maxpool/forward/pool2/NHWC/unrolls/unroll_m2_out_y7/kernel.c) |
| pool2_NHWC | L4_V2048 | 1024837 | 1024837 | 1.000× | 1 | `{}` | [C](../../../operators/minivggnet/maxpool/forward/pool2/NHWC/simple.c) |
| pool2_NHWC | L2_V4096 | 1526041 | 1526041 | 1.000× | 1 | `{}` | [C](../../../operators/minivggnet/maxpool/forward/pool2/NHWC/simple.c) |
| pool2_NHWC | L4_V4096 | 1028148 | 1028148 | 1.000× | 1 | `{}` | [C](../../../operators/minivggnet/maxpool/forward/pool2/NHWC/simple.c) |

[All measurements / provenance](MEASUREMENTS.json) · [Source catalogue](UNROLL_CATALOGUE.json) · [Clobber audit](CLOBBER_AUDIT.json)
[Simple raw results](board_simple/) · [Unroll raw results](board_grouped/)

A partial best is provisional. Non-PASS attempts do not contribute cycles to the ranking.
