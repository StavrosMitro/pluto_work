# Extended sampled review — 2026-11-11

No generated production sources, compiler flags, cache tiles, or generators were changed. This review adds 10 previously unvalidated variants to the earlier six samples. Every new host model passed full-output comparison with poisoned O under GCC `-O1 -g -fsanitize=address,undefined -fno-sanitize-recover=all`; AddressSanitizer leak detection was disabled because it is incompatible with sandbox tracing. No new Spike or board runs were performed.

Compiled assembly was inspected for all 10 additional variants using the production RVV flags in `validate.py`. Counts of assembly sites below are static, not dynamic execution counts.

## Collected findings

| ID | Kind | Status | Finding |
|---|---|---|---|
| F1 | Performance | Confirmed in source and assembly | Repeated equal-width vsetvli inside mixed-width strip groups. |
| F2 | Performance | Confirmed in source and assembly | Common scalar inputs are reloaded between strips; scalar bias is also repeatedly loaded when initializing planar output blocks. |
| F3 | Performance | Newly confirmed in assembly | Large output unrolls create scalar address spills/reloads in inner loops despite satisfying the vector-register budget. |
| F4 | Search coverage | Newly confirmed with an independent fixed-schedule enumeration | Compact slides and slide pipeline are not enumerated separately; automatic pipeline selection omits otherwise feasible maximal schedule variants. |

No numerical or out-of-bounds bug was demonstrated by these samples. The performance findings need cycle measurements to quantify their impact.

### F1 — repeated vector configuration

Original evidence: `conv1_1_flat_dweights/v4096_m1_uk1_uc1_ur1_us3_uvt9_sl/rvv.c`, lines 48–112. Additional reduction example: `conv2_1_flat_dweights/v1024_m2_uk1_uc1_ur2_us2_uvt3_sl/rvv.c`. The main group covers 192 elements and the remainder contains widths 64 and 32; full-width setups are repeated across regions. The output-SIMD Flat samples also emit repeated setups when mixed-width remainder groups run inside scalar reductions. Fixing F1 must preserve the transition back to full width on the next iteration and the full-width restore before a horizontal sum; source-line deduplication alone is unsafe.

### F2 — missed scalar reuse

The original NHWC dWeights assembly (`../2026-11-11/nhwc.s`) reloads the same I scalar at lines 450 and 506 for different SIMD strips. Additional evidence: `assembly/conv2_1_nchw_fwd.s`, around lines 310–350, repeatedly loads the same scalar bias address before initializing adjacent accumulators. These are real repeated flw instructions, not just repeated C expressions. Whether hoisting, vector-copy initialization, or a different MAC/strip order is best needs measurement.

### F3 — scalar register pressure

`conv1_1_nhwc_dinput/v512_m1_un3_uh3_uw3_ur3_us3_upc2_uvk1_db` uses 27 accumulators and two operand groups, within the vector budget. Nevertheless its compiled kernel allocates a 7904-byte stack frame: 496 bytes followed by 8192-784 bytes in the prologue. `assembly/conv1_1_nhwc_dinput.s:5921` contains a scalar address reload from the stack between vector FMAs in the innermost loop. There are 5335 compiler-annotated spill/reload sites across the entire function, including prologue/epilogue and cleanup bodies; this number is NOT the per-iteration overhead.

A second example, `conv1_1_nchw_fwd/v256_m1_un3_uk1_uh3_ur3_us3_uvw3_sl`, allocates 2224 stack bytes and has 1254 annotated spill/reload sites across the function. These are scalar address/integer spills; the vector budget does not model them. Keep this as a code-quality/performance issue, not a demonstrated numerical fault.

### F4 — separate access schedules are missing

`blocking.usage()` automatically enables the reduction slide pipeline when it fits; `enumerate_blocks()` runs one maximal search over this automatic choice. It does not separately enumerate fixed compact and fixed pipeline schedules. Thus the claim of completeness is valid only for that automatic policy, not for all maximal variants per access schedule.

Independent enumeration for `conv2_1_nchw_dweights`, VLEN=256, LMUL=1, with the same dimensions and budget formulas gives:

| Fixed schedule | Maximal blocks | Absent as that schedule in current collection |
|---|---:|---:|
| Compact slides | 37 | 21 |
| Slide pipeline | 32 | 11 |

Current collection has 37 blocks for that profile: 16 compact and 21 pipeline. For example `Uk1/Uc2/Ur2/Us3/S2` fits both compact (27 registers) and pipeline (30 registers), but only the pipeline version is emitted. Conversely a fixed-pipeline maximal `Uk1/Uc2/Ur3/Us3/S1` is absent. If the intended experiment compares both schedules, enumerate maximality separately for each, and give them distinct names. This finding does not invalidate correctness or compilation of existing variants.

## Additional checks

All 240 current case/VLEN/LMUL profiles contain at least one strip-unroll=1 variant. There is no missing one-strip control at profile level; matched output factors may still be absent.

| Case | Additional variant | Checked outputs | Result |
|---|---|---:|---|
| conv1_1_flat_fwd | v8192_m1_un3_uk3_ur3_us3_uvt3_sl | 1114112 | PASS |
| conv2_1_flat_fwd | v2048_m1_un3_uk3_ur3_us3_uvt3_sl | 589824 | PASS |
| conv1_1_flat_dinput | v4096_m2_un2_uk2_ur3_us3_uvt3_sl | 104448 | PASS |
| conv2_1_flat_dinput | v2048_m1_un3_uk3_ur3_us3_uvt3_sl | 294912 | PASS |
| conv1_1_nchw_fwd | v256_m1_un3_uk1_uh3_ur3_us3_uvw3_sl | 1048576 | PASS |
| conv2_1_nchw_fwd | v512_m1_un3_uk3_uh3_ur3_us3_uvw1_sl | 524288 | PASS |
| conv1_1_nhwc_dinput | v512_m1_un3_uh3_uw3_ur3_us3_upc2_uvk1_db | 98304 | PASS |
| conv1_1_nhwc_dweights | v256_m1_ur1_us3_uc3_upw2_uvk3_db | 864 | PASS |
| conv2_1_flat_dweights | v1024_m2_uk1_uc1_ur2_us2_uvt3_sl | 18432 | PASS |
| conv2_1_nhwc_dinput | v256_m1_un3_uh1_uw3_ur3_us3_upc2_uvk3_db | 262144 | PASS |

Two further host checks used non-integer inputs (`xv/7.0f`, `wv/11.0f` where applicable), poisoned output, and TWO consecutive kernel calls. Reference products accumulate in double. The acceptance bound was `abs(error) <= 1e-3 + 1e-4*abs(reference)` per output; this is a test tolerance, not a proven error bound for arbitrary data.
- conv2_1_flat_dweights: CHECK outputs=18432 bad=0 max_error=0.00035584217, two calls, PASS within the stated tolerance.
- conv1_1_nhwc_dweights: CHECK outputs=864 bad=0 max_error=0.0869951495, two calls, PASS within the stated tolerance.

## Next correction order

1. Track the active VL instead of requesting it again for each equal-width strip; validate changes at loops, tails, and reduction boundaries.
2. If both schedules are in scope, enumerate compact/pipeline separately and name them distinctly before finalizing the execution selection.
3. Hoist common scalars or reorganize strip/MAC scheduling, then inspect assembly and scalar spills again.
4. Run matched one-strip/multi-strip and compact/pipeline board pilots with full-output checks; do not discard large-unroll variants purely from static spill counts.

Machine-readable results and selected assembly are saved alongside this review. Saved `checks/*/check.c` can be rebuilt with the GCC sanitizer flags above; execute with `ASAN_OPTIONS=detect_leaks=0`.
