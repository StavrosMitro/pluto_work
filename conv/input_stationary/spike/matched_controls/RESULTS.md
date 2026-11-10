# Matched scheduling and code-generation controls

These controls are additional diagnostics. They do not replace the accepted8,138-source corpus or its measured baseline. They cover conv1_2, LMUL1 and B16 for NCHWc, one integer dataset, VLEN256/4096. The full primary sweep includes both layers.

## Does an input-stationary source become unrolled output stationary?

Yes, with appropriate scheduling/tiling. Keeping the same output tile while expanding reduction tiles to cover the complete reduction produces full output retention with actual unroll P=4 in all three tested vector paths. NCHW and output-channel SIMD NCHWc then have an unrolled OS accumulator lifetime. Input-channel SIMD NCHWc also retains its scalar outputs, but its product/reduction arithmetic remains different from the previous output-channel SIMD/FMA kernels.

| Source path | Profile | Pluto ufactor | Actual P unroll | Generated retention |
|---|---|---:|---:|---|
| nchw | channel | 2 | 1 | partial-update schedule; no proven cross-loop input retention |
| nchw | spatial | 4 | 4 | output-stationary convergence |
| nchwc_output | channel | 2 | 1 | contains input reuse across output loops |
| nchwc_output | spatial | 4 | 4 | output-stationary convergence |
| nchwc_input | channel | 2 | 1 | contains input reuse across output loops |
| nchwc_input | spatial | 4 | 4 | output-stationary convergence |

All 12 original matched-control kernel/VLEN checks passed the independent exact integer reference. The spatial controls converge; full reduction tiles alone did not make the channel-u2 controls converge in this lowering. The original corpus's168 complete-OS cases remain allufactor1; the new controls demonstrate the effect of changing reduction tiles.

This is a dataflow/lifetime equivalence statement, not a claim of identical machine code. Previous unrolled OS kernels also reuse inputs across their unrolled output-channel block, so local input reuse and output retention can coexist.

## Equal dataflow can still expose code-generation differences

The generic lowering reissues weight operands for each MAC in an unrolled spatial block. The isolated postpasses below keep the arithmetic and reduction order while explicitly reusing W:

- NCHW: capture a repeated scalar W value once per straight-line MAC block.
- NCHWc output SIMD: share equal vector weights across the already reserved weight registers.
- NCHWc input SIMD: for the homogeneous-weight spatial block, retain W in v0 and use the already reserved v1 for products. This requires no additional vector group.

| Path | VLEN | Body instructions before → after | Load bytes before → after | Store bytes before → after |
|---|---:|---:|---:|---:|
| nchwc_output | 256 | 5,828,577 → 4,943,841 | 42,978,536 → 14,666,984 | 238,096 → 238,096 |
| nchwc_output | 4096 | 2,931,169 → 2,488,801 | 40,406,248 → 12,094,696 | 225,808 → 225,808 |
| nchw | 256 | 4,269,253 → 3,384,517 | 42,500,392 → 38,961,448 | 131,464 → 131,464 |
| nchw | 4096 | 1,069,765 → 848,581 | 38,939,944 → 38,055,208 | 131,464 → 131,464 |
| nchwc_input | 256 | 16,449,449 → 13,939,637 | 79,929,512 → 51,370,152 | 1,192,376 → 416,216 |
| nchwc_input | 4096 | 9,027,497 → 7,672,757 | 79,929,512 → 51,173,544 | 1,192,376 → 416,216 |

All transformed controls passed the same exact reference and were profiled with the validated Spike histogram and actual-VL counters. Counts include compiler-generated scalar/stack memory instructions. Vector byte counts are architectural active-element payload, not cache-line or AXI traffic. No FPGA speedup follows from these numbers.

A separate read-only input-memory-operand control produced no instruction or byte change in this compiler setup; it is retained as negative evidence rather than presented as a fix.

Lowering metrics in the postpass metadata are inherited baseline budgets/statements. The postpass source and actual dynamic profiles are authoritative for its loads/prefetch behavior. These controls are not promoted to FPGA images or the primary top-six shortlist. A production weight-reuse change needs validation across the changed source pool.
