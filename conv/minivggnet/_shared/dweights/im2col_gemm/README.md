# dWeights im2col + FC GEMM

36 wrappers: NCHW/Flat/NHWC × conv1_2/conv2_2 × N16/32/64 × e32/e16.
Source tensors and final gradients are FP32; e16 converts while packing and uses pure FP16 accumulation with FP32 cross-tile combination. Three native packing/GEMM-interface model checks and five actual RVV Spike checks PASS on representative kernels. No FPGA runs and no arbitrary-FP16 accuracy claim.

The copied 16-row GEMM kernels are from fc_layer32 and fc_layer16only, with original licence headers, source hashes and explicit memory effects. See kernel/gemm32.c, kernel/gemm16.c and their JSON provenance. Packed workspaces respect the2 MiB declared logical bound. Current K32/64 and positive even spatial reductions satisfy the copied microkernel's preconditions.

Read [the full implementation report](../../../../../docs/conv/BATCH_ONLY_IMPLEMENTATIONS.md), [all wrappers](summary.json), [sampled validation](../../../../../results/conv/backward_validation/gemm_summary.json) and [simulator indicators](../../../../../results/conv/backward_validation/measurements.csv). Packing, GEMM and combine phases have separate counters. Standalone entry: dweight(); source files own their storage. Multi-kernel measurement harness preparation remains a separate step.
