# Prepared input-stationary variants

These are preparation and correctness results. No FPGA timing has been collected.

| Path | Layer / channel block | Kernels | IS loop-reuse proof | Complete OS convergence |
|---|---|---:|---:|---:|
| nchw | conv1_2 | 457 | 250 | 4 |
| nchw | conv2_2 | 337 | 258 | 4 |
| nchwc_input | conv1_2_B16 | 719 | 463 | 8 |
| nchwc_input | conv1_2_B32 | 784 | 528 | 8 |
| nchwc_input | conv1_2_B8 | 630 | 374 | 8 |
| nchwc_input | conv2_2_B16 | 463 | 335 | 8 |
| nchwc_input | conv2_2_B32 | 591 | 463 | 8 |
| nchwc_input | conv2_2_B64 | 784 | 656 | 8 |
| nchwc_input | conv2_2_B8 | 374 | 246 | 8 |
| nchwc_output | conv1_2_B16 | 524 | 295 | 16 |
| nchwc_output | conv1_2_B32 | 419 | 198 | 16 |
| nchwc_output | conv1_2_B8 | 541 | 312 | 16 |
| nchwc_output | conv2_2_B16 | 285 | 184 | 16 |
| nchwc_output | conv2_2_B32 | 508 | 407 | 16 |
| nchwc_output | conv2_2_B64 | 411 | 318 | 16 |
| nchwc_output | conv2_2_B8 | 311 | 210 | 8 |

All 8138 source hashes passed VLEN models [128, 256, 512, 1024, 8192], two integer datasets, exact elementwise comparison, exact MAC count, and initialized-output assertions.
4972 eligible kernels were built in 40 isolated FPGA images with one dataset, no double instructions, and stack 0x5FF00000. They have not been deployed.
3166 fully validated sources are retained but omitted from FPGA images because their LMUL never increases VL on any of the six available bitstreams; see fpga_exclusions.json.

See `kernels.csv` for real unroll offsets and register budgets; `semantic_traffic.csv` for scalar/vector memory operations in the generated schedule.
Equal traffic signatures do not prove equal code or equal FPGA cycles. Exact-source duplicates are listed separately in `exclusions.json`.

Scalar FP stack operations are audited in `binary_audit.json`; these are compiler-generated loads/stores and can negate input retention. No performance claim follows from a source-level reuse proof.
