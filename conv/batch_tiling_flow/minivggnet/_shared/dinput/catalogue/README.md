# Current dInput catalogue

Generated 3480/3480 sources; compiled 0; selected parameters 3480.

Sources: `../vectorized/<group>/<kernel>/` and `../unrolled/<group>/<kernel>/`. Each has readable scalar.c and rvv.c. Policy: [SWEEP_RULES.md](SWEEP_RULES.md). Sampled correctness evidence is in ../validation/. Compiled artifacts can be rebuilt explicitly; source-only cleanup does not imply a compiled PASS. No FPGA runs.

| Group | Sources | Compiled | Rejected | Compiled duplicates | Selected |
|---|---:|---:|---:|---:|---:|
| flat_conv1_2_n16 | 72 | 0 | 0 | 0 | 72 |
| flat_conv1_2_n32 | 72 | 0 | 0 | 0 | 72 |
| flat_conv1_2_n64 | 67 | 0 | 0 | 0 | 67 |
| flat_conv2_2_n16 | 88 | 0 | 0 | 0 | 88 |
| flat_conv2_2_n32 | 88 | 0 | 0 | 0 | 88 |
| flat_conv2_2_n64 | 88 | 0 | 0 | 0 | 88 |
| nchw_conv1_2_n16 | 282 | 0 | 0 | 0 | 282 |
| nchw_conv1_2_n32 | 282 | 0 | 0 | 0 | 282 |
| nchw_conv1_2_n64 | 262 | 0 | 0 | 0 | 262 |
| nchw_conv2_2_n16 | 212 | 0 | 0 | 0 | 212 |
| nchw_conv2_2_n32 | 223 | 0 | 0 | 0 | 223 |
| nchw_conv2_2_n64 | 223 | 0 | 0 | 0 | 223 |
| nhwc_conv1_2_n16 | 294 | 0 | 0 | 0 | 294 |
| nhwc_conv1_2_n32 | 294 | 0 | 0 | 0 | 294 |
| nhwc_conv1_2_n64 | 254 | 0 | 0 | 0 | 254 |
| nhwc_conv2_2_n16 | 219 | 0 | 0 | 0 | 219 |
| nhwc_conv2_2_n32 | 230 | 0 | 0 | 0 | 230 |
| nhwc_conv2_2_n64 | 230 | 0 | 0 | 0 | 230 |
