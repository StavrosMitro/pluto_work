# Concrete schedule convergence examples

These are source-level dataflow comparisons. They do not establish identical full machine code, cache behavior or Ara cycles. The instruction study executes the unchanged kernels separately.

## NCHW: same per-output computation, different control code

New: `nchw/input_stationary/kernels/conv1_2/is_nchw_conv1_2_scheduled_channel_u1_m1_ld.c`.
Previous: `nchw/kernels_pluto/p_id_k1_p1_c32_u1_m1_ld.c` (an existing original-pool source; not part of the frozen 200-kernel timing selection).

For the new source substitute p=t1, k=t3, q=t8, c=t4, r=t5-2*t4, s=t6-2*t4-2*t5. The loop bounds give c=0..31, r=0..2, s=0..2. Both sources then perform, for each output vector:

1. Broadcast bias[k] into the accumulator.
2. Visit c, r, s in the same lexicographic order. Load I[c][p+r][q+s], scalar-load W[k][c][r][s], and vector fused multiply-add.
3. Store O[k][p][q] once after the entire reduction.

The old source explicitly expands the nine filter taps. The new source retains r/s loops at C source level. Outer order is p,k,q-strip in the new source and k,p,q-strip in the previous source. Thus they have the same output-stationary lifetime and arithmetic sequence per output, while unroll/control structure and traversal across independent outputs differ. A source-level OS match is not a claim of code identity.

## NCHWc output-channel SIMD: same accumulator lifetime and reduction order

New: `nchwc/input_stationary/output_vector/kernels/conv1_2_B16/is_nchwc_output_conv1_2_B16_scheduled_channel_u1_m1_db.c`.
Previous: `nchwc/scheduled/kernels/conv1_2_B16/p_sched_conv1_2_B16_abaseline_u1_m1_db.c`.

Both vectorize kk, load one actual channel-bias vector into the accumulator, traverse cb,r,s,cc, vector-load W[...][cc][kk], scalar-load I[...][cc], issue vfmacc.vf, and store the accumulator only after the full reduction. The new source uses v2 as the accumulator and v0 as the weight register; the previous uses v0 and v1. The new outer output order is p,q,kb,kk-strip, versus kb,p,q,kk-strip in the previous source. For B=C, kb has only one value, but exact compiler allocation/control-code equality is checked separately in the ELF fingerprints. A db label on a one-MAC source block does not prove that a useful prefetch was generated.

## NCHWc input-channel SIMD is still a different vector algorithm

The analogous `input_vector/...scheduled_channel_u1_m1_db.c` retains a scalar output over the complete reduction, so it is output stationary in lifetime. It nevertheless vectors cc, uses strided weights, vector products and ordered reduction. It cannot be described as the same vectorized kernel as kk-SIMD vfmacc.vf simply because both retain output.

## Exhaustive source-pool statement

All 168 complete-retention cases are recorded in `os_convergence.csv`:8 NCHW,104 kk-SIMD NCHWc,56 cc-SIMD NCHWc, all with Pluto ufactor1. Cross-checking the existing semantic model at VLEN256 finds exactly these168 with zero output reads and exactly one write per output element; there are no additional unrolled source cases with complete output retention hidden by the source label. This event model supports the lifetime classification, not a hardware memory-traffic measurement.

The other unrolled schedules may combine input reuse with partial output accumulation. They remain separate from these complete OS cases in `top6_by_stationarity.csv`. The later shortlisted load/store trace should compare these classes explicitly.

## Why this grid converges at ufactor1 but not at larger unrolls

The actual recorded scheduled/channel runs explain the transition. For NCHW conv1_2, ufactor1 uses tile sizes `[1,32,1,1,1,1]` over the discovered p,q,k,c,(2c+r),(6c+2r+s) band; ufactor2 changes the k tile to2 but keeps reduction tiles1. The unrolled k point is consequently inside the reduction tile loops and inputs are reused across k while partial outputs must survive between tiles in memory. The analogous NCHWc run grows kb or kk tiles while keeping reduction tiles1. This is a property of these generated schedules, not proof that input reuse and full output retention cannot coexist. A hybrid schedule retaining several output accumulators across the entire reduction is possible and is exactly why an unrolled OS kernel can also reuse inputs. The current study compares this finite generated grid; it is not an exhaustive search of arbitrary hybrid schedules.
