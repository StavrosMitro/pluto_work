# Batch-only Pluto scalar schedules

Batch size selected by a Python logical footprint formula; Pluto applies manual tile.sizes. All other dimensions are complete. No compiler modification or automatic Pluto size-selection claim.

| Layout | Layer | N | TN | Bound bytes | Sample |
|---|---|---:|---:|---:|---|
| nchw | conv1_2 | 16 | 7 | 1990144 | PASS |
| nchw | conv1_2 | 32 | 7 | 1990144 | not_sampled |
| nchw | conv1_2 | 64 | 7 | 1990144 | not_sampled |
| nchw | conv2_2 | 16 | 13 | 2077696 | not_sampled |
| nchw | conv2_2 | 32 | 13 | 2077696 | PASS |
| nchw | conv2_2 | 64 | 13 | 2077696 | not_sampled |
| flat | conv1_2 | 16 | 7 | 2049280 | not_sampled |
| flat | conv1_2 | 32 | 7 | 2049280 | not_sampled |
| flat | conv1_2 | 64 | 7 | 2049280 | PASS |
| flat | conv2_2 | 16 | 12 | 2033664 | not_sampled |
| flat | conv2_2 | 32 | 12 | 2033664 | not_sampled |
| flat | conv2_2 | 64 | 12 | 2033664 | not_sampled |

NHWC (RSCK dW): stock Pluto, `output_stationary/nhwc_*`, every output checked; see [../NHWC_PLUTO.md](../NHWC_PLUTO.md) (dweights/produce_nhwc.py).
