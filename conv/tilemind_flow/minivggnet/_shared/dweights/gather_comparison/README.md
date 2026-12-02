# Paired direct gather: cache-tiled versus untiled

The direct gather measured previously already had Pluto/TileMind cache tiling. This new case isolates removal of those outer cache tiles while preserving the register microkernel factors.

Per-layer untiled sources are under `minivggnet/<layer>/dWeights/NCHW/implementations/direct_gather_untiled/n32_fp32/`. Existing tiled sources remain unchanged under `direct_gather/`.

## Definitions

- **Cache-tiled gather:** the existing verified Pluto/TileMind scalar cache schedule, lowered by the existing FC-style gather emitter.
- **Untiled gather:** stock Pluto emits the same affine schedule with all cache-band widths set to full K and N32. No TileMind capacity selection is claimed for this baseline; its complete logical footprint may exceed2MiB.
- Both retain SIMD strip-mining, register row blocks, double buffering, tails and vluxei32 loads inside GEMM. Removing cache tiling does not remove register/SIMD blocking.
- No activation or dY packing is used by either. Geometry-only offsets are computed outside the timer in the common driver; the same padded input, native dY, output and LUT buffers are present in both.

## Controlled microkernel comparison

`generate.py` uses the unmodified direct_gather/unroll_gather.py emitter for both schedules. It first regenerates every selected existing tiled RVV source and requires byte-for-byte equality. Then it emits the full-extent version with the **same VLEN, LMUL, row unroll R and strip unroll S**. Cache-driven loop bounds and the resulting remainder handling are the differences. All(K,N) coordinates are independently checked by the shared lowering reader for exactly-once coverage.

For conv1_2/conv2_2, factors match the preceding matched packed/gather comparison. For conv1_1/conv2_1 they match the fastest prior numerical PASS candidate per architecture. This is a controlled cache-tiling comparison for these fixed factors, not a new exhaustive register-factor search.

`shared_microkernel_proof.json` pins both source hashes, factors and source regeneration evidence. conv2_1's historical im2col_gather paths in the retained model are relocated in memory to direct_gather only after identical source hashes are verified; the original retained model/files are not edited.

## Native and final-executable validation

All four layers and all selected VLEN/factor combinations are checked on two full-N32 random integer datasets against independent direct-convolution FP64 einsum. Both lowered schedules are checked, including output canaries and unchanged X/dY/LUT. Final FPGA/Spike ABI builds and every final measurement source additionally pass Spike numerical validation, runtime/timer/BSS auditing and a no-packed-workspace check.

## Measurement and queue

120 run slots:4 layers ×5 bitstreams ×2 methods ×3 independent reset/load executions. Within each layer/architecture the order is tiled/untiled, untiled/tiled, tiled/untiled. Same driver bytes, inputs, expected gradients, runtime and 60-second executable timeout. No warmup; no retry of kernel timeouts. The outer timer includes dense-X padding plus the complete gather dWeights call, including all seeds/reloads/tails/stores. Setup, validation and prints remain outside.

The plain background runner waits for the current packed_full_batch series to finish before taking the common FPGA lock. It then checks PS Linux, programs fresh PL initially, and uses the same pinned five bitstreams and SHA-verified local binary cache. No systemd or coroni connection is needed during measurement.

## Unified report

[All five methods](fpga_single_sweep/board_runs/COMPARISON.md):

1. Historical packed with TN1/TN2 batch blocking.
2. Historical packed with full-batch TN32, without batch blocking.
3. Flow cache-tiled packed.
4. Direct gather without cache tiling.
5. Cache-tiled direct gather, remeasured in the paired sequence.

The first two packed baselines exist for conv1_2/conv2_2; those columns are marked n/a for the other layers. New paired gather medians are used for both gather columns; they are not silently substituted with old8s sweep minima. Only numerical PASS records contribute. A full comparison requires3/3 PASS; censored groups and pending groups are distinguished.

[Task plan](fpga_single_sweep/task_plan.json) · [Runner state](fpga_single_sweep/runner_status.json) · [Board state](fpga_single_sweep/board_runs/status.json).
