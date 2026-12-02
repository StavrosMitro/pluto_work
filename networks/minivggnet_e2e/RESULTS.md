> **Σημείωση 2026-12-02:** το περιεχόμενο ισχύει, αλλά οι διαδρομές άλλαξαν με την αναδιοργάνωση (δες [README](../../README.md) και `.restructure/moves_20261202.tsv`).

# End-to-end MiniVGGNet, batch 32: Spike results

FPGA flavor, code comparison and timeout estimate: [FPGA_BUILD.md](FPGA_BUILD.md).

Spike "cycles" are retired instructions of the Spike ISA simulator: a sanity measure, **not** an Ara estimate. Board cycles are the isolated measurements of the selected kernel (same scope as its harness).
Verdict: rel-L2 of every tensor against the host fp32 scalar reference (`ref/ref_step.c`); PASS <= 1e-3, WARN <= 1e-2.

## nchw_L2_V1024

loss 6.0775356 (reference 6.0775342); 23 tensors compared, worst rel-L2 7.20e-06; Spike total fwd 50.0 M, bwd 104.8 M (of which glue ops 0.4 M), prep (not in totals) 37.34 M. `E2E_RESULT PASS (0 tensors FAIL)`

| slot | layout | kernel | tiling | board | source | isolated board Mcycles | Spike Minstr | note |
|---|---|---|---|---|---|---|---|---|
| conv1_1.fwd | NCHW | untiled(same unroll) | untiled | PASS | `experiments/untiled_comparison_20261118/dense_sources/39/kernel.c` | 11.33 | 2.24 |  |
| bn1,bn2.fwd | NCHW | v1024_m8 | tiled | NUMERICAL_FAIL | `operators/minivggnet/batchnorm/training_20261118/bn1_bn2/unrolls/v1024_m8/kernel.c` | 21.40 | 0.27 | board numerical FAIL |
| conv1_2.fwd | NCHW | g_m1_k8_p2_c1_sl (N32) | tiled | PASS | `experiments/untiled_comparison_20261118/dense_sources/2009/kernel.c` | 96.25 | 21.84 |  |
| pool1.fwd | NCHW | unroll_m1_out_y15 | tiled | PASS | `operators/minivggnet/maxpool/forward/pool1/NCHW/unrolls/unroll_m1_out_y15/kernel.c` | 10.21 | 0.38 |  |
| conv2_1.fwd | FLAT | untiled(same unroll) | untiled | PASS | `experiments/untiled_comparison_20261118/dense_sources/57/kernel.c` | 64.26 | 7.66 |  |
| bn3,bn4.fwd | NCHW | untiled(same unroll) | untiled | NUMERICAL_FAIL | `experiments/untiled_comparison_20261118/sources/bn3_bn4_NCHW_training_forward/L2_V1024/kernel.c` | 11.13 | 0.46 | board numerical FAIL |
| conv2_2.fwd | FLAT | g_m2_k8_c2_r3_s3_sl (N32) | tiled | PASS | `experiments/untiled_comparison_20261118/dense_sources/2019/kernel.c` | 103.24 | 14.79 |  |
| pool2.fwd | NCHW | simple | tiled | PASS | `operators/minivggnet/maxpool/forward/pool2/NCHW/simple.c` | 5.90 | 0.53 |  |
| fc1.fwd | NC | v1024_m4_ui3_uvp2_uj2_db | tiled | PASS | `fc/minivggnet/fc1/fwd/unrolls/v1024_m4_ui3_uvp2_uj2_db/rvv.c` | 18.50 | 1.61 |  |
| bn5.fwd | NC | v1024_m8 | tiled | NUMERICAL_FAIL | `operators/minivggnet/batchnorm/full_20261118/bn5_NC_forward/unrolls/v1024_m8/kernel.c` | 1.23 | 0.05 | board numerical FAIL |
| fc2.fwd | NC | m4_ui6_uvp1_uj2_db | tiled | PASS | `fc/minivggnet/fc2/fwd/unrolls/m4_ui6_uvp1_uj2_db/rvv.c` | 0.55 | 0.05 |  |
| softmax_ce | NC | simple.c | tiled | PASS | `operators/minivggnet/softmax/simple.c` | 0.69 | 0.01 |  |
| fc2.dW | NC | m2_uk14_uvi1_up2_db | tiled | PASS | `fc/minivggnet/fc2/dweights/unrolls/m2_uk14_uvi1_up2_db/rvv.c` | 0.52 | 0.08 |  |
| fc2.dIn | NC | e2e_fc_dinput_standin (plain RVV, non-transposed, e32; function of common/e2e_helpers.h) |  | none | `networks/minivggnet_e2e/common/e2e_helpers.h` |  | 0.08 | **STAND-IN (Spike only)**: no fc2 dInput kernel exists (G2); stand-in = simple RVV loop written for the e2e, NOT a measured/Pluto kernel and not the vggnet fc_op_backward |
| bn5.bwd | NC | simple | tiled | NUMERICAL_FAIL | `operators/minivggnet/batchnorm/full_20261118/bn5_NC_backward_full/simple.c` | 1.52 | 0.04 | board numerical FAIL |
| fc1.dIn | NC | m4_ui6_uvk1_uj2_db | tiled | PASS | `fc/minivggnet/fc1/dinput_relu/nontransposed/unrolls/m4_ui6_uvk1_uj2_db.c` | 72.53 | 1.78 |  |
| fc1.dW | NC | untiled(same unroll) | untiled | PASS | `experiments/untiled_comparison_20261118/dense_sources/145/kernel.c` | 20.98 | 1.48 |  |
| pool2.bwd | NCHW | simple | tiled | PASS | `operators/minivggnet/maxpool/backward/pool2/NCHW/simple.c` | 4.16 | 0.59 |  |
| bn3,bn4.bwd | NCHW | v1024_m4 | tiled | NUMERICAL_FAIL | `operators/minivggnet/batchnorm/full_20261118/bn3_bn4_NCHW_backward_full/unrolls/v1024_m4/kernel.c` | 19.34 | 0.61 | board numerical FAIL |
| conv2_2.dIn | FLAT | c_n1c4k1_m4_sl | tiled | PASS | `conv/minivggnet/conv2_2/dInput/FLAT/implementations/n32_exhaustive/n32_fp32/c_n1c4k1_m4_sl/rvv.c` | 109.27 | 10.63 |  |
| conv2_2.dW | NCHW | direct_gather_tiled:v1024_m2_uk13_uvd1_upq2_db_gather | tiled | PASS | `conv/minivggnet/conv2_2/dWeights/NCHW/implementations/direct_gather/n32_fp32/unrolls/v1024_m2_uk13_uvd1_upq2_db_gather/rvv.c` | 200.41 | 21.85 |  |
| conv2_1.dIn | FLAT | v1024_m4_un1_uk6_ur3_us3_uvt1_sp | tiled | PASS | `experiments/tilemind/minivgg_double_buffer_20261112/conv2_1_flat_dinput/unrolls/v1024_m4_un1_uk6_ur3_us3_uvt1_sp/rvv.c` | 65.79 | 5.34 |  |
| conv2_1.dW | FLAT | untiled(same unroll) | untiled | PASS | `experiments/untiled_comparison_20261118/dense_sources/54/kernel.c` | 97.31 | 11.40 |  |
| pool1.bwd | NCHW | simple | tiled | PASS | `operators/minivggnet/maxpool/backward/pool1/NCHW/simple.c` | 7.54 | 0.58 |  |
| bn1,bn2.bwd | NCHW | v1024_m4 | tiled | NUMERICAL_FAIL | `operators/minivggnet/batchnorm/full_20261118/bn1_bn2_NCHW_backward_full/unrolls/v1024_m4/kernel.c` | 38.25 | 0.80 | board numerical FAIL |
| conv1_2.dIn | NCHW | c_n1c8h3k1_m1_sl | tiled | PASS | `conv/minivggnet/conv1_2/dInput/NCHW/implementations/n32_exhaustive/n32_fp32/c_n1c8h3k1_m1_sl/rvv.c` | 95.87 | 18.88 |  |
| conv1_2.dW | NCHW | k4c2r1s3_n1_m1_sl | tiled | FAIL | `conv/minivggnet/conv1_2/dWeights/NCHW/implementations/rvv_unrolled/n32_fp32/k4c2r1s3_n1_m1_sl/rvv.c` | 178.31 | 27.71 | board numerical FAIL; PASS alternative NCHW k3c1r3s3_n1_m1_sl 222.81 M |
| conv1_1.dW | NCHW | v1024_m1_uk10_uc1_ur1_us2_uvw1_uph2_sp | tiled | PASS | `experiments/tilemind/minivgg_double_buffer_20261112/conv1_1_nchw_dweights/unrolls/v1024_m1_uk10_uc1_ur1_us2_uvw1_uph2_sp/rvv.c` | 18.20 | 2.62 |  |

| tensor | rel-L2 | verdict |
|---|---|---|
| logits | 1.90e-06 | PASS |
| conv1.dW | 3.70e-06 | PASS |
| conv1.db | 4.90e-06 | PASS |
| conv2.dW | 3.80e-06 | PASS |
| conv2.db | 5.80e-06 | PASS |
| conv3.dW | 2.50e-06 | PASS |
| conv3.db | 3.60e-06 | PASS |
| conv4.dW | 2.50e-06 | PASS |
| conv4.db | 3.20e-06 | PASS |
| bn1.dg | 3.60e-06 | PASS |
| bn1.dbeta | 7.20e-06 | PASS |
| bn2.dg | 2.70e-06 | PASS |
| bn2.dbeta | 4.20e-06 | PASS |
| bn3.dg | 2.50e-06 | PASS |
| bn3.dbeta | 4.20e-06 | PASS |
| bn4.dg | 2.90e-06 | PASS |
| bn4.dbeta | 4.00e-06 | PASS |
| bn5.dg | 1.90e-06 | PASS |
| bn5.dbeta | 9.00e-07 | PASS |
| fc1.dW | 2.40e-06 | PASS |
| fc1.db | 4.10e-06 | PASS |
| fc2.dW | 2.00e-06 | PASS |
| fc2.db | 1.00e-06 | PASS |

| glue / other op | phase | Spike Minstr |
|---|---|---|
| init | prep | 29.501 |
| prep | prep | 1.077 |
| prep.masks | prep | 6.766 |
| relu1 | fwd | 0.037 |
| relu2 | fwd | 0.037 |
| drop1 | fwd | 0.010 |
| relu3 | fwd | 0.018 |
| relu4 | fwd | 0.018 |
| drop2 | fwd | 0.005 |
| relu5 | fwd | 0.001 |
| drop_fc | fwd | 0.001 |
| fc2.dW.in | bwd | 0.001 |
| fc2.db | bwd | 0.000 |
| drop_fc.bwd | bwd | 0.001 |
| fc1.dIn.in | bwd | 0.001 |
| fc1.dW.in | bwd | 0.005 |
| fc1.db | bwd | 0.000 |
| drop2.bwd | bwd | 0.005 |
| relu4.bwd | bwd | 0.027 |
| conv2_2.db | bwd | 0.025 |
| relu3.bwd | bwd | 0.027 |
| conv2_1.db | bwd | 0.025 |
| drop1.bwd | bwd | 0.010 |
| relu2.bwd | bwd | 0.053 |
| conv1_2.db | bwd | 0.034 |
| relu1.bwd | bwd | 0.053 |
| conv1_1.db | bwd | 0.034 |

## nhwc_L2_V1024

loss 6.0775356 (reference 6.0775342); 23 tensors compared, worst rel-L2 9.70e-06; Spike total fwd 49.4 M, bwd 44.5 M (of which glue ops 0.7 M), prep (not in totals) 42.41 M. `E2E_RESULT PASS (0 tensors FAIL)`

| slot | layout | kernel | tiling | board | source | isolated board Mcycles | Spike Minstr | note |
|---|---|---|---|---|---|---|---|---|
| conv1_1.fwd | NHWC | untiled(same unroll) | untiled | PASS | `experiments/untiled_comparison_20261118/dense_sources/48/kernel.c` | 11.88 | 2.44 |  |
| bn1,bn2.fwd | NHWC | simple(v1024_m1) | tiled | PASS | `operators/minivggnet/register_sweep_20261117/bn1_NHWC_training/v1024_m1/simple/simple.c` | 112.13 | 2.16 |  |
| conv1_2.fwd | NHWC | p_conv1_2_B32_p2q8_m1_db (N32) | tiled | PASS | `experiments/untiled_comparison_20261118/dense_sources/2014/kernel.c` | 90.93 | 21.63 |  |
| pool1.fwd | NHWC | simple | tiled | PASS | `operators/minivggnet/maxpool/forward/pool1/NHWC/simple.c` | 4.44 | 0.29 |  |
| conv2_1.fwd | NHWC | v1024_m2_un1_uh3_uw4_ur3_us3_upc2_uvk1_db | tiled | PASS | `experiments/tilemind/minivgg_double_buffer_20261112/conv2_1_nhwc_fwd/unrolls/v1024_m2_un1_uh3_uw4_ur3_us3_upc2_uvk1_db/rvv.c` | 41.97 | 5.80 |  |
| bn3,bn4.fwd | NHWC | simple(v1024_m1) | tiled | PASS | `operators/minivggnet/register_sweep_20261117/bn3_NHWC_training/v1024_m1/simple/simple.c` | 53.99 | 1.37 |  |
| conv2_2.fwd | NHWC | p_conv2_2_B64_p4q2_m2_db (N32) | tiled | PASS | `experiments/untiled_comparison_20261118/dense_sources/2029/kernel.c` | 82.06 | 13.46 |  |
| pool2.fwd | NHWC | unroll_m2_out_y7 | tiled | PASS | `operators/minivggnet/maxpool/forward/pool2/NHWC/unrolls/unroll_m2_out_y7/kernel.c` | 1.61 | 0.09 |  |
| fc1.fwd | NC | v1024_m4_ui3_uvp2_uj2_db | tiled | PASS | `fc/minivggnet/fc1/fwd/unrolls/v1024_m4_ui3_uvp2_uj2_db/rvv.c` | 18.50 | 1.61 |  |
| bn5.fwd | NC | v1024_m8 | tiled | NUMERICAL_FAIL | `operators/minivggnet/batchnorm/full_20261118/bn5_NC_forward/unrolls/v1024_m8/kernel.c` | 1.23 | 0.05 | board numerical FAIL |
| fc2.fwd | NC | m4_ui6_uvp1_uj2_db | tiled | PASS | `fc/minivggnet/fc2/fwd/unrolls/m4_ui6_uvp1_uj2_db/rvv.c` | 0.55 | 0.05 |  |
| softmax_ce | NC | simple.c | tiled | PASS | `operators/minivggnet/softmax/simple.c` | 0.69 | 0.01 |  |
| fc2.dW | NC | m2_uk14_uvi1_up2_db | tiled | PASS | `fc/minivggnet/fc2/dweights/unrolls/m2_uk14_uvi1_up2_db/rvv.c` | 0.52 | 0.08 |  |
| fc2.dIn | NC | e2e_fc_dinput_standin (plain RVV, non-transposed, e32; function of common/e2e_helpers.h) |  | none | `networks/minivggnet_e2e/common/e2e_helpers.h` |  | 0.08 | **STAND-IN (Spike only)**: no fc2 dInput kernel exists (G2); stand-in = simple RVV loop written for the e2e, NOT a measured/Pluto kernel and not the vggnet fc_op_backward |
| bn5.bwd | NC | simple | tiled | NUMERICAL_FAIL | `operators/minivggnet/batchnorm/full_20261118/bn5_NC_backward_full/simple.c` | 1.52 | 0.04 | board numerical FAIL |
| fc1.dIn | NC | m4_ui6_uvk1_uj2_db | tiled | PASS | `fc/minivggnet/fc1/dinput_relu/nontransposed/unrolls/m4_ui6_uvk1_uj2_db.c` | 72.53 | 1.78 |  |
| fc1.dW | NC | untiled(same unroll) | untiled | PASS | `experiments/untiled_comparison_20261118/dense_sources/145/kernel.c` | 20.98 | 1.48 |  |
| pool2.bwd | NHWC | m2_n3 | tiled | PASS | `operators/minivggnet/maxpool/backward/pool2/NHWC/unrolls/m2_n3/kernel.c` | 1.41 | 0.07 |  |
| bn3,bn4.bwd | NHWC | simple(v1024_m1) |  | none | `operators/minivggnet/register_sweep_20261117/bn3_NHWC_backward_full/v1024_m1/simple/simple.c` |  | 2.52 | **STAND-IN (Spike only)**: no BN NHWC backward completed on the board (TIMEOUT); Spike-only stand-in (G1) |
| conv2_2.dIn | NHWC | c_n1h3w4k1_m2_db | tiled | PASS | `conv/minivggnet/conv2_2/dInput/NHWC/implementations/n32_exhaustive/n32_fp32/c_n1h3w4k1_m2_db/rvv.c` | 83.78 | 8.05 |  |
| conv2_2.dW | NHWC | k1c5r1s3_n1_m2_ld | tiled | PASS | `conv/minivggnet/conv2_2/dWeights/NHWC/implementations/rvv_unrolled/n32_fp32/k1c5r1s3_n1_m2_ld/rvv.c` | 98.85 | 11.37 |  |
| conv2_1.dIn | NHWC | v1024_m1_un1_uh3_uw8_ur3_us3_upc2_uvk1_db | tiled | PASS | `experiments/tilemind/minivgg_double_buffer_20261112/conv2_1_nhwc_dinput/unrolls/v1024_m1_un1_uh3_uw8_ur3_us3_upc2_uvk1_db/rvv.c` | 47.04 | 10.53 |  |
| conv2_1.dW | NHWC | v1024_m2_ur3_us3_uc1_upw2_uvk1_db | tiled | PASS | `experiments/tilemind/minivgg_double_buffer_20261112/conv2_1_nhwc_dweights/unrolls/v1024_m2_ur3_us3_uc1_upw2_uvk1_db/rvv.c` | 42.59 | 6.07 |  |
| pool1.bwd | NHWC | simple | tiled | PASS | `operators/minivggnet/maxpool/backward/pool1/NHWC/simple.c` | 4.42 | 0.31 |  |
| bn1,bn2.bwd | NHWC | simple(v1024_m1) |  | none | `operators/minivggnet/register_sweep_20261117/bn1_NHWC_backward_full/v1024_m1/simple/simple.c` |  | 1.76 | **STAND-IN (Spike only)**: no BN NHWC backward completed on the board (TIMEOUT); Spike-only stand-in (G1) |
| conv1_2.dIn | NHWC | c_n1h3w8k1_m1_db | tiled | PASS | `conv/minivggnet/conv1_2/dInput/NHWC/implementations/n32_exhaustive/n32_fp32/c_n1h3w8k1_m1_db/rvv.c` | 95.04 | 0.00 |  |
| conv1_2.dW | NHWC | k1c8r1s3_n1_m1_ld | tiled | PASS | `conv/minivggnet/conv1_2/dWeights/NHWC/implementations/rvv_unrolled/n32_fp32/k1c8r1s3_n1_m1_ld/rvv.c` | 101.81 | 0.00 |  |
| conv1_1.dW | NHWC | v1024_m1_ur3_us3_uc3_upw2_uvk1_db | tiled | PASS | `experiments/tilemind/minivgg_double_buffer_20261112/conv1_1_nhwc_dweights/unrolls/v1024_m1_ur3_us3_uc3_upw2_uvk1_db/rvv.c` | 8.59 | 0.00 |  |

| tensor | rel-L2 | verdict |
|---|---|---|
| logits | 2.50e-06 | PASS |
| conv1.dW | 5.50e-06 | PASS |
| conv1.db | 6.00e-06 | PASS |
| conv2.dW | 5.00e-06 | PASS |
| conv2.db | 6.30e-06 | PASS |
| conv3.dW | 4.50e-06 | PASS |
| conv3.db | 6.70e-06 | PASS |
| conv4.dW | 4.60e-06 | PASS |
| conv4.db | 5.50e-06 | PASS |
| bn1.dg | 4.80e-06 | PASS |
| bn1.dbeta | 6.70e-06 | PASS |
| bn2.dg | 3.80e-06 | PASS |
| bn2.dbeta | 6.10e-06 | PASS |
| bn3.dg | 4.00e-06 | PASS |
| bn3.dbeta | 6.00e-06 | PASS |
| bn4.dg | 5.30e-06 | PASS |
| bn4.dbeta | 7.50e-06 | PASS |
| bn5.dg | 2.40e-06 | PASS |
| bn5.dbeta | 1.10e-06 | PASS |
| fc1.dW | 4.70e-06 | PASS |
| fc1.db | 9.70e-06 | PASS |
| fc2.dW | 2.70e-06 | PASS |
| fc2.db | 1.20e-06 | PASS |

| glue / other op | phase | Spike Minstr |
|---|---|---|
| init | prep | 31.095 |
| prep | prep | 0.618 |
| prep.masks | prep | 10.698 |
| relu1 | fwd | 0.037 |
| bn1.in | fwd | 0.033 |
| bn1.out | fwd | 0.066 |
| relu2 | fwd | 0.037 |
| bn2.in | fwd | 0.033 |
| bn2.out | fwd | 0.066 |
| drop1 | fwd | 0.010 |
| relu3 | fwd | 0.018 |
| bn3.in | fwd | 0.016 |
| bn3.out | fwd | 0.033 |
| relu4 | fwd | 0.018 |
| bn4.in | fwd | 0.016 |
| bn4.out | fwd | 0.033 |
| drop2 | fwd | 0.005 |
| relu5 | fwd | 0.001 |
| drop_fc | fwd | 0.001 |
| fc2.dW.in | bwd | 0.001 |
| fc2.db | bwd | 0.000 |
| drop_fc.bwd | bwd | 0.001 |
| fc1.dIn.in | bwd | 0.001 |
| fc1.dW.in | bwd | 0.005 |
| fc1.db | bwd | 0.000 |
| drop2.bwd | bwd | 0.005 |
| bn4.bwd.in | bwd | 0.033 |
| bn4.bwd.out | bwd | 0.016 |
| relu4.bwd | bwd | 0.027 |
| conv2_2.db | bwd | 0.041 |
| bn3.bwd.in | bwd | 0.033 |
| bn3.bwd.out | bwd | 0.016 |
| relu3.bwd | bwd | 0.027 |
| conv2_1.db | bwd | 0.041 |
| drop1.bwd | bwd | 0.010 |
| bn2.bwd.in | bwd | 0.066 |

## mix_L2_V1024

loss 6.0775356 (reference 6.0775342); 23 tensors compared, worst rel-L2 6.80e-06; Spike total fwd 47.2 M, bwd 90.1 M (of which glue ops 0.6 M), prep (not in totals) 42.29 M. `E2E_RESULT PASS (0 tensors FAIL)`

| slot | layout | kernel | tiling | board | source | isolated board Mcycles | Spike Minstr | note |
|---|---|---|---|---|---|---|---|---|
| conv1_1.fwd | NCHW | untiled(same unroll) | untiled | PASS | `experiments/untiled_comparison_20261118/dense_sources/39/kernel.c` | 11.33 | 2.24 |  |
| bn1,bn2.fwd | NCHW | v1024_m8 | tiled | NUMERICAL_FAIL | `operators/minivggnet/batchnorm/training_20261118/bn1_bn2/unrolls/v1024_m8/kernel.c` | 21.40 | 0.27 | board numerical FAIL |
| conv1_2.fwd | NCHW | g_m1_k8_p2_c1_sl (N32) | tiled | PASS | `experiments/untiled_comparison_20261118/dense_sources/2009/kernel.c` | 96.25 | 21.84 |  |
| pool1.fwd | NCHW->NHWC | unroll_m1_out_x15 | tiled | PASS | `operators/minivggnet/maxpool/forward/pool1/NCHW_to_NHWC/unrolls/unroll_m1_out_x15/kernel.c` | 7.07 | 0.19 |  |
| conv2_1.fwd | NHWC | v1024_m2_un1_uh3_uw4_ur3_us3_upc2_uvk1_db | tiled | PASS | `experiments/tilemind/minivgg_double_buffer_20261112/conv2_1_nhwc_fwd/unrolls/v1024_m2_un1_uh3_uw4_ur3_us3_upc2_uvk1_db/rvv.c` | 41.97 | 5.80 |  |
| bn3,bn4.fwd | NHWC | simple(v1024_m1) | tiled | PASS | `operators/minivggnet/register_sweep_20261117/bn3_NHWC_training/v1024_m1/simple/simple.c` | 53.99 | 1.37 |  |
| conv2_2.fwd | NHWC | p_conv2_2_B64_p4q2_m2_db (N32) | tiled | PASS | `experiments/untiled_comparison_20261118/dense_sources/2029/kernel.c` | 82.06 | 13.46 |  |
| pool2.fwd | NHWC | unroll_m2_out_y7 | tiled | PASS | `operators/minivggnet/maxpool/forward/pool2/NHWC/unrolls/unroll_m2_out_y7/kernel.c` | 1.61 | 0.09 |  |
| fc1.fwd | NC | v1024_m4_ui3_uvp2_uj2_db | tiled | PASS | `fc/minivggnet/fc1/fwd/unrolls/v1024_m4_ui3_uvp2_uj2_db/rvv.c` | 18.50 | 1.61 |  |
| bn5.fwd | NC | v1024_m8 | tiled | NUMERICAL_FAIL | `operators/minivggnet/batchnorm/full_20261118/bn5_NC_forward/unrolls/v1024_m8/kernel.c` | 1.23 | 0.05 | board numerical FAIL |
| fc2.fwd | NC | m4_ui6_uvp1_uj2_db | tiled | PASS | `fc/minivggnet/fc2/fwd/unrolls/m4_ui6_uvp1_uj2_db/rvv.c` | 0.55 | 0.05 |  |
| softmax_ce | NC | simple.c | tiled | PASS | `operators/minivggnet/softmax/simple.c` | 0.69 | 0.01 |  |
| fc2.dW | NC | m2_uk14_uvi1_up2_db | tiled | PASS | `fc/minivggnet/fc2/dweights/unrolls/m2_uk14_uvi1_up2_db/rvv.c` | 0.52 | 0.08 |  |
| fc2.dIn | NC | e2e_fc_dinput_standin (plain RVV, non-transposed, e32; function of common/e2e_helpers.h) |  | none | `networks/minivggnet_e2e/common/e2e_helpers.h` |  | 0.08 | **STAND-IN (Spike only)**: no fc2 dInput kernel exists (G2); stand-in = simple RVV loop written for the e2e, NOT a measured/Pluto kernel and not the vggnet fc_op_backward |
| bn5.bwd | NC | simple | tiled | NUMERICAL_FAIL | `operators/minivggnet/batchnorm/full_20261118/bn5_NC_backward_full/simple.c` | 1.52 | 0.04 | board numerical FAIL |
| fc1.dIn | NC | m4_ui6_uvk1_uj2_db | tiled | PASS | `fc/minivggnet/fc1/dinput_relu/nontransposed/unrolls/m4_ui6_uvk1_uj2_db.c` | 72.53 | 1.78 |  |
| fc1.dW | NC | untiled(same unroll) | untiled | PASS | `experiments/untiled_comparison_20261118/dense_sources/145/kernel.c` | 20.98 | 1.48 |  |
| pool2.bwd | NHWC | m2_n3 | tiled | PASS | `operators/minivggnet/maxpool/backward/pool2/NHWC/unrolls/m2_n3/kernel.c` | 1.41 | 0.07 |  |
| bn3,bn4.bwd | NHWC | simple(v1024_m1) |  | none | `operators/minivggnet/register_sweep_20261117/bn3_NHWC_backward_full/v1024_m1/simple/simple.c` |  | 2.52 | **STAND-IN (Spike only)**: no BN NHWC backward completed on the board (TIMEOUT); Spike-only stand-in (G1) |
| conv2_2.dIn | NHWC | c_n1h3w4k1_m2_db | tiled | PASS | `conv/minivggnet/conv2_2/dInput/NHWC/implementations/n32_exhaustive/n32_fp32/c_n1h3w4k1_m2_db/rvv.c` | 83.78 | 8.05 |  |
| conv2_2.dW | NHWC | k1c5r1s3_n1_m2_ld | tiled | PASS | `conv/minivggnet/conv2_2/dWeights/NHWC/implementations/rvv_unrolled/n32_fp32/k1c5r1s3_n1_m2_ld/rvv.c` | 98.85 | 11.37 |  |
| conv2_1.dIn | NHWC | v1024_m1_un1_uh3_uw8_ur3_us3_upc2_uvk1_db | tiled | PASS | `experiments/tilemind/minivgg_double_buffer_20261112/conv2_1_nhwc_dinput/unrolls/v1024_m1_un1_uh3_uw8_ur3_us3_upc2_uvk1_db/rvv.c` | 47.04 | 10.53 |  |
| conv2_1.dW | NHWC | v1024_m2_ur3_us3_uc1_upw2_uvk1_db | tiled | PASS | `experiments/tilemind/minivgg_double_buffer_20261112/conv2_1_nhwc_dweights/unrolls/v1024_m2_ur3_us3_uc1_upw2_uvk1_db/rvv.c` | 42.59 | 6.07 |  |
| pool1.bwd | NHWC->NCHW | simple | tiled | PASS | `operators/minivggnet/maxpool/backward/pool1/NHWC_to_NCHW/simple.c` | 5.25 | 0.29 |  |
| bn1,bn2.bwd | NCHW | v1024_m4 | tiled | NUMERICAL_FAIL | `operators/minivggnet/batchnorm/full_20261118/bn1_bn2_NCHW_backward_full/unrolls/v1024_m4/kernel.c` | 38.25 | 0.80 | board numerical FAIL |
| conv1_2.dIn | NCHW | c_n1c8h3k1_m1_sl | tiled | PASS | `conv/minivggnet/conv1_2/dInput/NCHW/implementations/n32_exhaustive/n32_fp32/c_n1c8h3k1_m1_sl/rvv.c` | 95.87 | 18.88 |  |
| conv1_2.dW | NCHW | k4c2r1s3_n1_m1_sl | tiled | FAIL | `conv/minivggnet/conv1_2/dWeights/NCHW/implementations/rvv_unrolled/n32_fp32/k4c2r1s3_n1_m1_sl/rvv.c` | 178.31 | 27.71 | board numerical FAIL; PASS alternative NCHW k3c1r3s3_n1_m1_sl 222.81 M |
| conv1_1.dW | NCHW | v1024_m1_uk10_uc1_ur1_us2_uvw1_uph2_sp | tiled | PASS | `experiments/tilemind/minivgg_double_buffer_20261112/conv1_1_nchw_dweights/unrolls/v1024_m1_uk10_uc1_ur1_us2_uvw1_uph2_sp/rvv.c` | 18.20 | 0.00 |  |

| tensor | rel-L2 | verdict |
|---|---|---|
| logits | 2.40e-06 | PASS |
| conv1.dW | 4.30e-06 | PASS |
| conv1.db | 5.80e-06 | PASS |
| conv2.dW | 3.70e-06 | PASS |
| conv2.db | 6.80e-06 | PASS |
| conv3.dW | 3.00e-06 | PASS |
| conv3.db | 3.90e-06 | PASS |
| conv4.dW | 3.00e-06 | PASS |
| conv4.db | 2.50e-06 | PASS |
| bn1.dg | 4.90e-06 | PASS |
| bn1.dbeta | 5.70e-06 | PASS |
| bn2.dg | 2.20e-06 | PASS |
| bn2.dbeta | 4.90e-06 | PASS |
| bn3.dg | 3.90e-06 | PASS |
| bn3.dbeta | 3.80e-06 | PASS |
| bn4.dg | 3.20e-06 | PASS |
| bn4.dbeta | 4.50e-06 | PASS |
| bn5.dg | 2.20e-06 | PASS |
| bn5.dbeta | 9.00e-07 | PASS |
| fc1.dW | 3.20e-06 | PASS |
| fc1.db | 5.00e-06 | PASS |
| fc2.dW | 2.60e-06 | PASS |
| fc2.db | 1.00e-06 | PASS |

| glue / other op | phase | Spike Minstr |
|---|---|---|
| init | prep | 30.990 |
| prep | prep | 0.600 |
| prep.masks | prep | 10.698 |
| relu1 | fwd | 0.037 |
| relu2 | fwd | 0.037 |
| drop1 | fwd | 0.010 |
| relu3 | fwd | 0.018 |
| bn3.in | fwd | 0.016 |
| bn3.out | fwd | 0.033 |
| relu4 | fwd | 0.018 |
| bn4.in | fwd | 0.016 |
| bn4.out | fwd | 0.033 |
| drop2 | fwd | 0.005 |
| relu5 | fwd | 0.001 |
| drop_fc | fwd | 0.001 |
| fc2.dW.in | bwd | 0.001 |
| fc2.db | bwd | 0.000 |
| drop_fc.bwd | bwd | 0.001 |
| fc1.dIn.in | bwd | 0.001 |
| fc1.dW.in | bwd | 0.005 |
| fc1.db | bwd | 0.000 |
| drop2.bwd | bwd | 0.005 |
| bn4.bwd.in | bwd | 0.033 |
| bn4.bwd.out | bwd | 0.016 |
| relu4.bwd | bwd | 0.027 |
| conv2_2.db | bwd | 0.041 |
| bn3.bwd.in | bwd | 0.033 |
| bn3.bwd.out | bwd | 0.016 |
| relu3.bwd | bwd | 0.027 |
| conv2_1.db | bwd | 0.041 |
| drop1.bwd | bwd | 0.010 |
| relu2.bwd | bwd | 0.053 |
| conv1_2.db | bwd | 0.034 |

## nchw_L4_V2048

loss 6.0775356 (reference 6.0775342); 23 tensors compared, worst rel-L2 7.20e-06; Spike total fwd 26.2 M, bwd 63.1 M (of which glue ops 0.2 M), prep (not in totals) 36.74 M. `E2E_RESULT PASS (0 tensors FAIL)`

| slot | layout | kernel | tiling | board | source | isolated board Mcycles | Spike Minstr | note |
|---|---|---|---|---|---|---|---|---|
| conv1_1.fwd | NCHW | untiled(same unroll) | untiled | PASS | `experiments/untiled_comparison_20261118/dense_sources/40/kernel.c` | 7.60 | 2.24 |  |
| bn1,bn2.fwd | NCHW | v2048_m4 | tiled | NUMERICAL_FAIL | `operators/minivggnet/batchnorm/training_20261118/bn1_bn2/unrolls/v2048_m4/kernel.c` | 19.18 | 0.27 | board numerical FAIL |
| conv1_2.fwd | FLAT | g_m2_k8_c2_r3_s3_sl (N32) | tiled | PASS | `experiments/untiled_comparison_20261118/dense_sources/2034/kernel.c` | 52.40 | 7.12 |  |
| pool1.fwd | NCHW | simple | tiled | PASS | `operators/minivggnet/maxpool/forward/pool1/NCHW/simple.c` | 8.10 | 0.60 |  |
| conv2_1.fwd | FLAT | v2048_m2_un1_uk7_ur3_us3_uvt2_sp | tiled | PASS | `experiments/tilemind/minivgg_double_buffer_20261112/conv2_1_flat_fwd/unrolls/v2048_m2_un1_uk7_ur3_us3_uvt2_sp/rvv.c` | 35.44 | 4.72 |  |
| bn3,bn4.fwd | NCHW | untiled(same unroll) | untiled | NUMERICAL_FAIL | `experiments/untiled_comparison_20261118/sources/bn3_bn4_NCHW_training_forward/L4_V2048/kernel.c` | 10.11 | 0.46 | board numerical FAIL |
| conv2_2.fwd | FLAT | g_m2_k8_c2_r3_s3_sl (N32) | tiled | PASS | `experiments/untiled_comparison_20261118/dense_sources/2049/kernel.c` | 55.59 | 9.23 |  |
| pool2.fwd | NCHW | simple | tiled | PASS | `operators/minivggnet/maxpool/forward/pool2/NCHW/simple.c` | 4.95 | 0.53 |  |
| fc1.fwd | NC | v2048_m4_ui3_uvp2_uj2_db | tiled | PASS | `fc/minivggnet/fc1/fwd/unrolls/v2048_m4_ui3_uvp2_uj2_db/rvv.c` | 9.27 | 0.82 |  |
| bn5.fwd | NC | v2048_m8 | tiled | NUMERICAL_FAIL | `operators/minivggnet/batchnorm/full_20261118/bn5_NC_forward/unrolls/v2048_m8/kernel.c` | 1.22 | 0.05 | board numerical FAIL |
| fc2.fwd | NC | m2_ui14_uvp1_uj2_db | tiled | PASS | `fc/minivggnet/fc2/fwd/unrolls/m2_ui14_uvp1_uj2_db/rvv.c` | 0.34 | 0.05 |  |
| softmax_ce | NC | simple.c | tiled | PASS | `operators/minivggnet/softmax/simple.c` | 0.65 | 0.01 |  |
| fc2.dW | NC | m2_uk14_uvi1_up2_db | tiled | PASS | `fc/minivggnet/fc2/dweights/unrolls/m2_uk14_uvi1_up2_db/rvv.c` | 0.25 | 0.04 |  |
| fc2.dIn | NC | e2e_fc_dinput_standin (plain RVV, non-transposed, e32; function of common/e2e_helpers.h) |  | none | `networks/minivggnet_e2e/common/e2e_helpers.h` |  | 0.04 | **STAND-IN (Spike only)**: no fc2 dInput kernel exists (G2); stand-in = simple RVV loop written for the e2e, NOT a measured/Pluto kernel and not the vggnet fc_op_backward |
| bn5.bwd | NC | simple | tiled | NUMERICAL_FAIL | `operators/minivggnet/batchnorm/full_20261118/bn5_NC_backward_full/simple.c` | 1.50 | 0.04 | board numerical FAIL |
| fc1.dIn | NC | m1_ui30_uvk1_uj2_db | tiled | PASS | `fc/minivggnet/fc1/dinput_relu/nontransposed/unrolls/m1_ui30_uvk1_uj2_db.c` | 48.54 | 4.14 |  |
| fc1.dW | NC | untiled(same unroll) | untiled | PASS | `experiments/untiled_comparison_20261118/dense_sources/146/kernel.c` | 10.30 | 0.75 |  |
| pool2.bwd | NCHW | simple | tiled | PASS | `operators/minivggnet/maxpool/backward/pool2/NCHW/simple.c` | 3.45 | 0.59 |  |
| bn3,bn4.bwd | NCHW | v2048_m4 | tiled | NUMERICAL_FAIL | `operators/minivggnet/batchnorm/full_20261118/bn3_bn4_NCHW_backward_full/unrolls/v2048_m4/kernel.c` | 18.24 | 0.20 | board numerical FAIL |
| conv2_2.dIn | FLAT | c_n3c4k1_m2_sl | tiled | PASS | `conv/minivggnet/conv2_2/dInput/FLAT/implementations/n32_exhaustive/n32_fp32/c_n3c4k1_m2_sl/rvv.c` | 59.55 | 8.44 |  |
| conv2_2.dW | FLAT | k4c2r1s3_n1_m1_sl | tiled | FAIL | `conv/minivggnet/conv2_2/dWeights/FLAT/implementations/rvv_unrolled/n32_fp32/k4c2r1s3_n1_m1_sl/rvv.c` | 111.64 | 16.15 | board numerical FAIL; PASS alternative NCHW packed_tiled:v2048 123.33 M |
| conv2_1.dIn | FLAT | v2048_m4_un1_uk6_ur3_us3_uvt1_sp | tiled | PASS | `experiments/tilemind/minivgg_double_buffer_20261112/conv2_1_flat_dinput/unrolls/v2048_m4_un1_uk6_ur3_us3_uvt1_sp/rvv.c` | 36.45 | 3.78 |  |
| conv2_1.dW | FLAT | untiled(same unroll) | untiled | PASS | `experiments/untiled_comparison_20261118/dense_sources/55/kernel.c` | 51.72 | 7.14 |  |
| pool1.bwd | NCHW | simple | tiled | PASS | `operators/minivggnet/maxpool/backward/pool1/NCHW/simple.c` | 5.48 | 0.58 |  |
| bn1,bn2.bwd | NCHW | v2048_m8 | tiled | NUMERICAL_FAIL | `operators/minivggnet/batchnorm/full_20261118/bn1_bn2_NCHW_backward_full/unrolls/v2048_m8/kernel.c` | 36.08 | 0.42 | board numerical FAIL |
| conv1_2.dIn | FLAT | c_n1c4k1_m4_sl | tiled | PASS | `conv/minivggnet/conv1_2/dInput/FLAT/implementations/n32_exhaustive/n32_fp32/c_n1c4k1_m4_sl/rvv.c` | 57.31 | 5.15 |  |
| conv1_2.dW | FLAT | k4c2r1s3_n1_m1_sl | tiled | FAIL | `conv/minivggnet/conv1_2/dWeights/FLAT/implementations/rvv_unrolled/n32_fp32/k4c2r1s3_n1_m1_sl/rvv.c` | 103.41 | 12.80 | board numerical FAIL; PASS alternative FLAT k4c1r2s3_n1_m1_sl 110.66 M |
| conv1_1.dW | NCHW | v2048_m1_uk10_uc1_ur1_us2_uvw1_uph2_sp | tiled | PASS | `experiments/tilemind/minivgg_double_buffer_20261112/conv1_1_nchw_dweights/unrolls/v2048_m1_uk10_uc1_ur1_us2_uvw1_uph2_sp/rvv.c` | 11.57 | 2.62 |  |

| tensor | rel-L2 | verdict |
|---|---|---|
| logits | 1.90e-06 | PASS |
| conv1.dW | 3.70e-06 | PASS |
| conv1.db | 4.80e-06 | PASS |
| conv2.dW | 3.80e-06 | PASS |
| conv2.db | 5.70e-06 | PASS |
| conv3.dW | 2.50e-06 | PASS |
| conv3.db | 3.60e-06 | PASS |
| conv4.dW | 2.60e-06 | PASS |
| conv4.db | 3.20e-06 | PASS |
| bn1.dg | 3.60e-06 | PASS |
| bn1.dbeta | 7.20e-06 | PASS |
| bn2.dg | 2.70e-06 | PASS |
| bn2.dbeta | 4.20e-06 | PASS |
| bn3.dg | 2.50e-06 | PASS |
| bn3.dbeta | 4.20e-06 | PASS |
| bn4.dg | 2.90e-06 | PASS |
| bn4.dbeta | 4.00e-06 | PASS |
| bn5.dg | 1.90e-06 | PASS |
| bn5.dbeta | 9.00e-07 | PASS |
| fc1.dW | 2.40e-06 | PASS |
| fc1.db | 4.10e-06 | PASS |
| fc2.dW | 2.00e-06 | PASS |
| fc2.db | 1.00e-06 | PASS |

| glue / other op | phase | Spike Minstr |
|---|---|---|
| init | prep | 29.501 |
| prep | prep | 0.468 |
| prep.masks | prep | 6.766 |
| relu1 | fwd | 0.018 |
| relu2 | fwd | 0.018 |
| drop1 | fwd | 0.005 |
| relu3 | fwd | 0.009 |
| relu4 | fwd | 0.009 |
| drop2 | fwd | 0.003 |
| relu5 | fwd | 0.000 |
| drop_fc | fwd | 0.000 |
| fc2.dW.in | bwd | 0.000 |
| fc2.db | bwd | 0.000 |
| drop_fc.bwd | bwd | 0.000 |
| fc1.dIn.in | bwd | 0.001 |
| fc1.dW.in | bwd | 0.002 |
| fc1.db | bwd | 0.000 |
| drop2.bwd | bwd | 0.003 |
| relu4.bwd | bwd | 0.013 |
| conv2_2.db | bwd | 0.025 |
| relu3.bwd | bwd | 0.013 |
| conv2_1.db | bwd | 0.025 |
| drop1.bwd | bwd | 0.005 |
| relu2.bwd | bwd | 0.027 |
| conv1_2.db | bwd | 0.020 |
| relu1.bwd | bwd | 0.027 |
| conv1_1.db | bwd | 0.020 |

## nhwc_L4_V2048

loss 6.0775356 (reference 6.0775342); 23 tensors compared, worst rel-L2 9.70e-06; Spike total fwd 45.0 M, bwd 44.8 M (of which glue ops 0.4 M), prep (not in totals) 42.34 M. `E2E_RESULT PASS (0 tensors FAIL)`

| slot | layout | kernel | tiling | board | source | isolated board Mcycles | Spike Minstr | note |
|---|---|---|---|---|---|---|---|---|
| conv1_1.fwd | NHWC | untiled(same unroll) | untiled | PASS | `experiments/untiled_comparison_20261118/dense_sources/49/kernel.c` | 9.77 | 2.44 |  |
| bn1,bn2.fwd | NHWC | simple(v2048_m1) | tiled | PASS | `operators/minivggnet/register_sweep_20261117/bn1_NHWC_training/v2048_m1/simple/simple.c` | 109.33 | 2.16 |  |
| conv1_2.fwd | NHWC | p_conv1_2_B32_p2q8_m1_db (N32) | tiled | PASS | `experiments/untiled_comparison_20261118/dense_sources/2044/kernel.c` | 62.06 | 21.58 |  |
| pool1.fwd | NHWC | simple | tiled | PASS | `operators/minivggnet/maxpool/forward/pool1/NHWC/simple.c` | 3.35 | 0.29 |  |
| conv2_1.fwd | NHWC | v2048_m1_un1_uh3_uw8_ur3_us3_upc2_uvk1_db | tiled | PASS | `experiments/tilemind/minivgg_double_buffer_20261112/conv2_1_nhwc_fwd/unrolls/v2048_m1_un1_uh3_uw8_ur3_us3_upc2_uvk1_db/rvv.c` | 22.17 | 5.26 |  |
| bn3,bn4.fwd | NHWC | simple(v2048_m1) | tiled | PASS | `operators/minivggnet/register_sweep_20261117/bn3_NHWC_training/v2048_m1/simple/simple.c` | 50.45 | 1.37 |  |
| conv2_2.fwd | NHWC | p_conv2_2_B64_p2q8_m1_db (N32) | tiled | PASS | `experiments/untiled_comparison_20261118/dense_sources/2059/kernel.c` | 43.70 | 10.65 |  |
| pool2.fwd | NHWC | simple | tiled | PASS | `operators/minivggnet/maxpool/forward/pool2/NHWC/simple.c` | 1.02 | 0.07 |  |
| fc1.fwd | NC | v2048_m4_ui3_uvp2_uj2_db | tiled | PASS | `fc/minivggnet/fc1/fwd/unrolls/v2048_m4_ui3_uvp2_uj2_db/rvv.c` | 9.27 | 0.82 |  |
| bn5.fwd | NC | v2048_m8 | tiled | NUMERICAL_FAIL | `operators/minivggnet/batchnorm/full_20261118/bn5_NC_forward/unrolls/v2048_m8/kernel.c` | 1.22 | 0.05 | board numerical FAIL |
| fc2.fwd | NC | m2_ui14_uvp1_uj2_db | tiled | PASS | `fc/minivggnet/fc2/fwd/unrolls/m2_ui14_uvp1_uj2_db/rvv.c` | 0.34 | 0.05 |  |
| softmax_ce | NC | simple.c | tiled | PASS | `operators/minivggnet/softmax/simple.c` | 0.65 | 0.01 |  |
| fc2.dW | NC | m2_uk14_uvi1_up2_db | tiled | PASS | `fc/minivggnet/fc2/dweights/unrolls/m2_uk14_uvi1_up2_db/rvv.c` | 0.25 | 0.04 |  |
| fc2.dIn | NC | e2e_fc_dinput_standin (plain RVV, non-transposed, e32; function of common/e2e_helpers.h) |  | none | `networks/minivggnet_e2e/common/e2e_helpers.h` |  | 0.04 | **STAND-IN (Spike only)**: no fc2 dInput kernel exists (G2); stand-in = simple RVV loop written for the e2e, NOT a measured/Pluto kernel and not the vggnet fc_op_backward |
| bn5.bwd | NC | simple | tiled | NUMERICAL_FAIL | `operators/minivggnet/batchnorm/full_20261118/bn5_NC_backward_full/simple.c` | 1.50 | 0.04 | board numerical FAIL |
| fc1.dIn | NC | m1_ui30_uvk1_uj2_db | tiled | PASS | `fc/minivggnet/fc1/dinput_relu/nontransposed/unrolls/m1_ui30_uvk1_uj2_db.c` | 48.54 | 4.14 |  |
| fc1.dW | NC | untiled(same unroll) | untiled | PASS | `experiments/untiled_comparison_20261118/dense_sources/146/kernel.c` | 10.30 | 0.75 |  |
| pool2.bwd | NHWC | simple | tiled | PASS | `operators/minivggnet/maxpool/backward/pool2/NHWC/simple.c` | 0.90 | 0.09 |  |
| bn3,bn4.bwd | NHWC | simple(v2048_m1) |  | none | `operators/minivggnet/register_sweep_20261117/bn3_NHWC_backward_full/v2048_m1/simple/simple.c` |  | 2.52 | **STAND-IN (Spike only)**: no BN NHWC backward completed on the board (TIMEOUT); Spike-only stand-in (G1) |
| conv2_2.dIn | NHWC | c_n1h3w8k1_m1_db | tiled | PASS | `conv/minivggnet/conv2_2/dInput/NHWC/implementations/n32_exhaustive/n32_fp32/c_n1h3w8k1_m1_db/rvv.c` | 49.07 | 8.64 |  |
| conv2_2.dW | NHWC | k1c10r1s3_n1_m1_ld | tiled | PASS | `conv/minivggnet/conv2_2/dWeights/NHWC/implementations/rvv_unrolled/n32_fp32/k1c10r1s3_n1_m1_ld/rvv.c` | 50.47 | 10.53 |  |
| conv2_1.dIn | NHWC | v2048_m1_un1_uh3_uw8_ur3_us3_upc2_uvk1_db | tiled | PASS | `experiments/tilemind/minivgg_double_buffer_20261112/conv2_1_nhwc_dinput/unrolls/v2048_m1_un1_uh3_uw8_ur3_us3_upc2_uvk1_db/rvv.c` | 32.25 | 10.52 |  |
| conv2_1.dW | NHWC | v2048_m1_ur3_us3_uc3_upw2_uvk1_db | tiled | PASS | `experiments/tilemind/minivgg_double_buffer_20261112/conv2_1_nhwc_dweights/unrolls/v2048_m1_ur3_us3_uc3_upw2_uvk1_db/rvv.c` | 22.26 | 5.23 |  |
| pool1.bwd | NHWC | simple | tiled | PASS | `operators/minivggnet/maxpool/backward/pool1/NHWC/simple.c` | 3.02 | 0.31 |  |
| bn1,bn2.bwd | NHWC | simple(v2048_m1) |  | none | `operators/minivggnet/register_sweep_20261117/bn1_NHWC_backward_full/v2048_m1/simple/simple.c` |  | 1.76 | **STAND-IN (Spike only)**: no BN NHWC backward completed on the board (TIMEOUT); Spike-only stand-in (G1) |
| conv1_2.dIn | NHWC | c_n1h3w8k1_m1_db | tiled | PASS | `conv/minivggnet/conv1_2/dInput/NHWC/implementations/n32_exhaustive/n32_fp32/c_n1h3w8k1_m1_db/rvv.c` | 61.71 | 0.00 |  |
| conv1_2.dW | NHWC | k1c8r1s3_n1_m1_ld | tiled | PASS | `conv/minivggnet/conv1_2/dWeights/NHWC/implementations/rvv_unrolled/n32_fp32/k1c8r1s3_n1_m1_ld/rvv.c` | 62.99 | 0.00 |  |
| conv1_1.dW | NHWC | v2048_m1_ur3_us3_uc3_upw2_uvk1_db | tiled | PASS | `experiments/tilemind/minivgg_double_buffer_20261112/conv1_1_nhwc_dweights/unrolls/v2048_m1_ur3_us3_uc3_upw2_uvk1_db/rvv.c` | 5.80 | 0.00 |  |

| tensor | rel-L2 | verdict |
|---|---|---|
| logits | 2.50e-06 | PASS |
| conv1.dW | 5.50e-06 | PASS |
| conv1.db | 6.00e-06 | PASS |
| conv2.dW | 5.00e-06 | PASS |
| conv2.db | 6.30e-06 | PASS |
| conv3.dW | 4.50e-06 | PASS |
| conv3.db | 6.70e-06 | PASS |
| conv4.dW | 4.60e-06 | PASS |
| conv4.db | 5.50e-06 | PASS |
| bn1.dg | 4.80e-06 | PASS |
| bn1.dbeta | 6.70e-06 | PASS |
| bn2.dg | 3.80e-06 | PASS |
| bn2.dbeta | 6.10e-06 | PASS |
| bn3.dg | 4.00e-06 | PASS |
| bn3.dbeta | 6.00e-06 | PASS |
| bn4.dg | 5.30e-06 | PASS |
| bn4.dbeta | 7.50e-06 | PASS |
| bn5.dg | 2.40e-06 | PASS |
| bn5.dbeta | 1.10e-06 | PASS |
| fc1.dW | 4.70e-06 | PASS |
| fc1.db | 9.70e-06 | PASS |
| fc2.dW | 2.70e-06 | PASS |
| fc2.db | 1.20e-06 | PASS |

| glue / other op | phase | Spike Minstr |
|---|---|---|
| init | prep | 31.095 |
| prep | prep | 0.551 |
| prep.masks | prep | 10.698 |
| relu1 | fwd | 0.018 |
| bn1.in | fwd | 0.016 |
| bn1.out | fwd | 0.033 |
| relu2 | fwd | 0.018 |
| bn2.in | fwd | 0.016 |
| bn2.out | fwd | 0.033 |
| drop1 | fwd | 0.005 |
| relu3 | fwd | 0.009 |
| bn3.in | fwd | 0.008 |
| bn3.out | fwd | 0.016 |
| relu4 | fwd | 0.009 |
| bn4.in | fwd | 0.008 |
| bn4.out | fwd | 0.016 |
| drop2 | fwd | 0.003 |
| relu5 | fwd | 0.000 |
| drop_fc | fwd | 0.000 |
| fc2.dW.in | bwd | 0.000 |
| fc2.db | bwd | 0.000 |
| drop_fc.bwd | bwd | 0.000 |
| fc1.dIn.in | bwd | 0.001 |
| fc1.dW.in | bwd | 0.002 |
| fc1.db | bwd | 0.000 |
| drop2.bwd | bwd | 0.003 |
| bn4.bwd.in | bwd | 0.016 |
| bn4.bwd.out | bwd | 0.008 |
| relu4.bwd | bwd | 0.013 |
| conv2_2.db | bwd | 0.041 |
| bn3.bwd.in | bwd | 0.016 |
| bn3.bwd.out | bwd | 0.008 |
| relu3.bwd | bwd | 0.013 |
| conv2_1.db | bwd | 0.041 |
| drop1.bwd | bwd | 0.005 |
| bn2.bwd.in | bwd | 0.033 |

## mix_L4_V2048

loss 6.0775356 (reference 6.0775342); 23 tensors compared, worst rel-L2 6.40e-06; Spike total fwd 28.2 M, bwd 61.4 M (of which glue ops 0.3 M), prep (not in totals) 42.22 M. `E2E_RESULT PASS (0 tensors FAIL)`

| slot | layout | kernel | tiling | board | source | isolated board Mcycles | Spike Minstr | note |
|---|---|---|---|---|---|---|---|---|
| conv1_1.fwd | NCHW | untiled(same unroll) | untiled | PASS | `experiments/untiled_comparison_20261118/dense_sources/40/kernel.c` | 7.60 | 2.24 |  |
| bn1,bn2.fwd | NCHW | v2048_m4 | tiled | NUMERICAL_FAIL | `operators/minivggnet/batchnorm/training_20261118/bn1_bn2/unrolls/v2048_m4/kernel.c` | 19.18 | 0.27 | board numerical FAIL |
| conv1_2.fwd | FLAT | g_m2_k8_c2_r3_s3_sl (N32) | tiled | PASS | `experiments/untiled_comparison_20261118/dense_sources/2034/kernel.c` | 52.40 | 7.12 |  |
| pool1.fwd | NCHW->NHWC | unroll_m1_out_x15 | tiled | PASS | `operators/minivggnet/maxpool/forward/pool1/NCHW_to_NHWC/unrolls/unroll_m1_out_x15/kernel.c` | 5.94 | 0.19 |  |
| conv2_1.fwd | NHWC | v2048_m1_un1_uh3_uw8_ur3_us3_upc2_uvk1_db | tiled | PASS | `experiments/tilemind/minivgg_double_buffer_20261112/conv2_1_nhwc_fwd/unrolls/v2048_m1_un1_uh3_uw8_ur3_us3_upc2_uvk1_db/rvv.c` | 22.17 | 5.26 |  |
| bn3,bn4.fwd | NHWC | simple(v2048_m1) | tiled | PASS | `operators/minivggnet/register_sweep_20261117/bn3_NHWC_training/v2048_m1/simple/simple.c` | 50.45 | 1.37 |  |
| conv2_2.fwd | NHWC | p_conv2_2_B64_p2q8_m1_db (N32) | tiled | PASS | `experiments/untiled_comparison_20261118/dense_sources/2059/kernel.c` | 43.70 | 10.65 |  |
| pool2.fwd | NHWC | simple | tiled | PASS | `operators/minivggnet/maxpool/forward/pool2/NHWC/simple.c` | 1.02 | 0.07 |  |
| fc1.fwd | NC | v2048_m4_ui3_uvp2_uj2_db | tiled | PASS | `fc/minivggnet/fc1/fwd/unrolls/v2048_m4_ui3_uvp2_uj2_db/rvv.c` | 9.27 | 0.82 |  |
| bn5.fwd | NC | v2048_m8 | tiled | NUMERICAL_FAIL | `operators/minivggnet/batchnorm/full_20261118/bn5_NC_forward/unrolls/v2048_m8/kernel.c` | 1.22 | 0.05 | board numerical FAIL |
| fc2.fwd | NC | m2_ui14_uvp1_uj2_db | tiled | PASS | `fc/minivggnet/fc2/fwd/unrolls/m2_ui14_uvp1_uj2_db/rvv.c` | 0.34 | 0.05 |  |
| softmax_ce | NC | simple.c | tiled | PASS | `operators/minivggnet/softmax/simple.c` | 0.65 | 0.01 |  |
| fc2.dW | NC | m2_uk14_uvi1_up2_db | tiled | PASS | `fc/minivggnet/fc2/dweights/unrolls/m2_uk14_uvi1_up2_db/rvv.c` | 0.25 | 0.04 |  |
| fc2.dIn | NC | e2e_fc_dinput_standin (plain RVV, non-transposed, e32; function of common/e2e_helpers.h) |  | none | `networks/minivggnet_e2e/common/e2e_helpers.h` |  | 0.04 | **STAND-IN (Spike only)**: no fc2 dInput kernel exists (G2); stand-in = simple RVV loop written for the e2e, NOT a measured/Pluto kernel and not the vggnet fc_op_backward |
| bn5.bwd | NC | simple | tiled | NUMERICAL_FAIL | `operators/minivggnet/batchnorm/full_20261118/bn5_NC_backward_full/simple.c` | 1.50 | 0.04 | board numerical FAIL |
| fc1.dIn | NC | m1_ui30_uvk1_uj2_db | tiled | PASS | `fc/minivggnet/fc1/dinput_relu/nontransposed/unrolls/m1_ui30_uvk1_uj2_db.c` | 48.54 | 4.14 |  |
| fc1.dW | NC | untiled(same unroll) | untiled | PASS | `experiments/untiled_comparison_20261118/dense_sources/146/kernel.c` | 10.30 | 0.75 |  |
| pool2.bwd | NHWC | simple | tiled | PASS | `operators/minivggnet/maxpool/backward/pool2/NHWC/simple.c` | 0.90 | 0.09 |  |
| bn3,bn4.bwd | NHWC | simple(v2048_m1) |  | none | `operators/minivggnet/register_sweep_20261117/bn3_NHWC_backward_full/v2048_m1/simple/simple.c` |  | 2.52 | **STAND-IN (Spike only)**: no BN NHWC backward completed on the board (TIMEOUT); Spike-only stand-in (G1) |
| conv2_2.dIn | NHWC | c_n1h3w8k1_m1_db | tiled | PASS | `conv/minivggnet/conv2_2/dInput/NHWC/implementations/n32_exhaustive/n32_fp32/c_n1h3w8k1_m1_db/rvv.c` | 49.07 | 8.64 |  |
| conv2_2.dW | NHWC | k1c10r1s3_n1_m1_ld | tiled | PASS | `conv/minivggnet/conv2_2/dWeights/NHWC/implementations/rvv_unrolled/n32_fp32/k1c10r1s3_n1_m1_ld/rvv.c` | 50.47 | 10.53 |  |
| conv2_1.dIn | NHWC | v2048_m1_un1_uh3_uw8_ur3_us3_upc2_uvk1_db | tiled | PASS | `experiments/tilemind/minivgg_double_buffer_20261112/conv2_1_nhwc_dinput/unrolls/v2048_m1_un1_uh3_uw8_ur3_us3_upc2_uvk1_db/rvv.c` | 32.25 | 10.52 |  |
| conv2_1.dW | NHWC | v2048_m1_ur3_us3_uc3_upw2_uvk1_db | tiled | PASS | `experiments/tilemind/minivgg_double_buffer_20261112/conv2_1_nhwc_dweights/unrolls/v2048_m1_ur3_us3_uc3_upw2_uvk1_db/rvv.c` | 22.26 | 5.23 |  |
| pool1.bwd | NHWC->NCHW | simple | tiled | PASS | `operators/minivggnet/maxpool/backward/pool1/NHWC_to_NCHW/simple.c` | 4.06 | 0.29 |  |
| bn1,bn2.bwd | NCHW | v2048_m8 | tiled | NUMERICAL_FAIL | `operators/minivggnet/batchnorm/full_20261118/bn1_bn2_NCHW_backward_full/unrolls/v2048_m8/kernel.c` | 36.08 | 0.42 | board numerical FAIL |
| conv1_2.dIn | FLAT | c_n1c4k1_m4_sl | tiled | PASS | `conv/minivggnet/conv1_2/dInput/FLAT/implementations/n32_exhaustive/n32_fp32/c_n1c4k1_m4_sl/rvv.c` | 57.31 | 5.15 |  |
| conv1_2.dW | FLAT | k4c2r1s3_n1_m1_sl | tiled | FAIL | `conv/minivggnet/conv1_2/dWeights/FLAT/implementations/rvv_unrolled/n32_fp32/k4c2r1s3_n1_m1_sl/rvv.c` | 103.41 | 12.80 | board numerical FAIL; PASS alternative FLAT k4c1r2s3_n1_m1_sl 110.66 M |
| conv1_1.dW | NCHW | v2048_m1_uk10_uc1_ur1_us2_uvw1_uph2_sp | tiled | PASS | `experiments/tilemind/minivgg_double_buffer_20261112/conv1_1_nchw_dweights/unrolls/v2048_m1_uk10_uc1_ur1_us2_uvw1_uph2_sp/rvv.c` | 11.57 | 0.00 |  |

| tensor | rel-L2 | verdict |
|---|---|---|
| logits | 2.40e-06 | PASS |
| conv1.dW | 4.30e-06 | PASS |
| conv1.db | 5.90e-06 | PASS |
| conv2.dW | 3.70e-06 | PASS |
| conv2.db | 6.40e-06 | PASS |
| conv3.dW | 3.00e-06 | PASS |
| conv3.db | 3.90e-06 | PASS |
| conv4.dW | 3.00e-06 | PASS |
| conv4.db | 2.50e-06 | PASS |
| bn1.dg | 4.90e-06 | PASS |
| bn1.dbeta | 5.70e-06 | PASS |
| bn2.dg | 2.20e-06 | PASS |
| bn2.dbeta | 4.90e-06 | PASS |
| bn3.dg | 3.90e-06 | PASS |
| bn3.dbeta | 3.80e-06 | PASS |
| bn4.dg | 3.20e-06 | PASS |
| bn4.dbeta | 4.50e-06 | PASS |
| bn5.dg | 2.20e-06 | PASS |
| bn5.dbeta | 9.00e-07 | PASS |
| fc1.dW | 3.20e-06 | PASS |
| fc1.db | 5.00e-06 | PASS |
| fc2.dW | 2.60e-06 | PASS |
| fc2.db | 1.00e-06 | PASS |

| glue / other op | phase | Spike Minstr |
|---|---|---|
| init | prep | 30.990 |
| prep | prep | 0.534 |
| prep.masks | prep | 10.698 |
| relu1 | fwd | 0.018 |
| relu2 | fwd | 0.018 |
| drop1 | fwd | 0.005 |
| relu3 | fwd | 0.009 |
| bn3.in | fwd | 0.008 |
| bn3.out | fwd | 0.016 |
| relu4 | fwd | 0.009 |
| bn4.in | fwd | 0.008 |
| bn4.out | fwd | 0.016 |
| drop2 | fwd | 0.003 |
| relu5 | fwd | 0.000 |
| drop_fc | fwd | 0.000 |
| fc2.dW.in | bwd | 0.000 |
| fc2.db | bwd | 0.000 |
| drop_fc.bwd | bwd | 0.000 |
| fc1.dIn.in | bwd | 0.001 |
| fc1.dW.in | bwd | 0.002 |
| fc1.db | bwd | 0.000 |
| drop2.bwd | bwd | 0.003 |
| bn4.bwd.in | bwd | 0.016 |
| bn4.bwd.out | bwd | 0.008 |
| relu4.bwd | bwd | 0.013 |
| conv2_2.db | bwd | 0.041 |
| bn3.bwd.in | bwd | 0.016 |
| bn3.bwd.out | bwd | 0.008 |
| relu3.bwd | bwd | 0.013 |
| conv2_1.db | bwd | 0.041 |
| drop1.bwd | bwd | 0.005 |
| relu2.bwd | bwd | 0.027 |
| conv1_2.db | bwd | 0.020 |

## Glue ανά δίκτυο: πριν και μετά τις διορθώσεις (dropout masks στο prep, RVV bias gradients, RVV fc2 dIn stand-in)

Spike εντολές σε M. "πριν" = οι logs της πρώτης έκδοσης (`build/logs/before/`): scalar dropout με παραγωγή μάσκας μέσα στο step, scalar bias gradients, scalar fc2 dIn.

| δίκτυο | κατηγορία | πριν | μετά |
|---|---|---|---|
| nchw_L2_V1024 | ReLU | 0.27 | 0.27 |
| nchw_L2_V1024 | bias gradients | 12.69 | 0.12 |
| nchw_L2_V1024 | copies in/out of kernel globals | 0.01 | 0.01 |
| nchw_L2_V1024 | dropout | 8.42 | 0.03 |
| nchw_L2_V1024 | fc2 dIn stand-in | 10.03 | 0.08 |
| **nchw_L2_V1024** | **glue σύνολο** | **31.41** | **0.51** |
| nchw_L2_V1024 | fwd σύνολο / bwd σύνολο | 58.4 / 127.3 | 50.0 / 104.8 |
| nchw_L2_V1024 | prep (εκτός συνόλων) | 1.08 | 37.34 |
| nhwc_L2_V1024 | ReLU | 0.22 | 0.16 |
| nhwc_L2_V1024 | bias gradients | 7.48 | 0.08 |
| nhwc_L2_V1024 | copies in/out of kernel globals | 0.50 | 0.47 |
| nhwc_L2_V1024 | dropout | 12.35 | 0.03 |
| nhwc_L2_V1024 | fc2 dIn stand-in | 10.03 | 0.08 |
| **nhwc_L2_V1024** | **glue σύνολο** | **30.58** | **0.82** |
| nhwc_L2_V1024 | fwd σύνολο / bwd σύνολο | 61.7 / 61.9 | 49.4 / 44.5 |
| nhwc_L2_V1024 | prep (εκτός συνόλων) | 0.62 | 42.41 |
| mix_L2_V1024 | ReLU | 0.27 | 0.22 |
| mix_L2_V1024 | bias gradients | 11.68 | 0.12 |
| mix_L2_V1024 | copies in/out of kernel globals | 0.20 | 0.20 |
| mix_L2_V1024 | dropout | 12.35 | 0.03 |
| mix_L2_V1024 | fc2 dIn stand-in | 10.03 | 0.08 |
| **mix_L2_V1024** | **glue σύνολο** | **34.54** | **0.65** |
| mix_L2_V1024 | fwd σύνολο / bwd σύνολο | 59.5 / 114.3 | 47.2 / 90.1 |
| mix_L2_V1024 | prep (εκτός συνόλων) | 0.60 | 42.29 |
| nchw_L4_V2048 | ReLU | 0.14 | 0.14 |
| nchw_L4_V2048 | bias gradients | 12.69 | 0.09 |
| nchw_L4_V2048 | copies in/out of kernel globals | 0.00 | 0.00 |
| nchw_L4_V2048 | dropout | 8.41 | 0.02 |
| nchw_L4_V2048 | fc2 dIn stand-in | 10.03 | 0.04 |
| **nchw_L4_V2048** | **glue σύνολο** | **31.27** | **0.29** |
| nchw_L4_V2048 | fwd σύνολο / bwd σύνολο | 34.6 / 85.7 | 26.2 / 63.1 |
| nchw_L4_V2048 | prep (εκτός συνόλων) | 0.47 | 36.74 |
| nhwc_L4_V2048 | ReLU | 0.11 | 0.08 |
| nhwc_L4_V2048 | bias gradients | 7.48 | 0.08 |
| nhwc_L4_V2048 | copies in/out of kernel globals | 0.25 | 0.23 |
| nhwc_L4_V2048 | dropout | 12.34 | 0.02 |
| nhwc_L4_V2048 | fc2 dIn stand-in | 10.03 | 0.04 |
| **nhwc_L4_V2048** | **glue σύνολο** | **30.21** | **0.45** |
| nhwc_L4_V2048 | fwd σύνολο / bwd σύνολο | 57.3 / 62.2 | 45.0 / 44.8 |
| nhwc_L4_V2048 | prep (εκτός συνόλων) | 0.55 | 42.34 |
| mix_L4_V2048 | ReLU | 0.14 | 0.11 |
| mix_L4_V2048 | bias gradients | 11.68 | 0.10 |
| mix_L4_V2048 | copies in/out of kernel globals | 0.10 | 0.10 |
| mix_L4_V2048 | dropout | 12.34 | 0.02 |
| mix_L4_V2048 | fc2 dIn stand-in | 10.03 | 0.04 |
| **mix_L4_V2048** | **glue σύνολο** | **34.29** | **0.37** |
| mix_L4_V2048 | fwd σύνολο / bwd σύνολο | 40.5 / 85.6 | 28.2 / 61.4 |
| mix_L4_V2048 | prep (εκτός συνόλων) | 0.53 | 42.22 |

