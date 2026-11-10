# dW work log

## 2026-10-27 — scalar Pluto tiling

- User authorized starting Pluto tiling for NCHW/Flat/NHWC, conv1_2/conv2_2.
  Existing scope keeps FP32, cache 2 MiB and batches 16/32/64.
- Inspected dInput production/paired tiling workflow and private build record.
  Reused recorded binary; no tool rebuild, installed-tool edit or Ara edit.
- Added prepare.py: exact commands, source/tool hashes, isolated case folders,
  two shared heavy-process slots, child memory limits and group timeout cleanup.
- Pilot free NCHW conv1_2 N16 generated and independent native check PASS.
- Full 36-case generation PASS; reused pilot, checked five more configurations.
- Inspected schedules/out.c: NCHW/Flat choose s as innermost, NHWC chooses c;
  free NCHW/NHWC introduce batch/row skewing in a subset of shapes.
- Added two targeted checks of that newly observed skewed class: both PASS.
  Total eight unique sampled configurations, one dataset each, full dW arrays.
- Recorded TILING_OBSERVATIONS.md, full tile CSV/JSON/logs. No RVV lowering,
  Spike, FPGA, unroll sweep or performance measurements in this step.

Exact stage events and timestamps are in events.jsonl. Earlier experiment and
gather review documents remain the plan for later steps.

## 2026-10-27 — user question about --nointratileopt

- Inspected local heuristic, intra-tile pass and vector-hint generation.
- Reused default NCHW conv1_2 N16 and generated three isolated flags probes:
  --noprevector, --nointratileopt, both. No new numerical/performance checks.
- noprevector only removes hints; nointratileopt restores w innermost here,
  but changes automatic tiles and does not generate reduction SIMD.
- Results in diagnostics/vector_options/README.md and summary.json.
  Original 36 artifacts untouched. Other source orders/.precut and reduction
  privatization are discussed alternatives, not implemented kernels.

## 2026-10-27 — selected reduction / OS scalar profiles

- User excluded diamond tiling, deferred im2col to the end, and selected
  NCHW/Flat identity+nointratileopt and free NHWC output-stationary direction.
- Added prepare_dataflows.py; extended prepare.one with optional profile flags,
  output root, sample selection and driver provenance. Original36 artifacts
  preserved and not regenerated. No toolchain build or changes outside conv.
- Generated18/18 new scalar bases, FP32/cache2 MiB, N16/32/64, both layers.
  Verified innermost w/t/c and unchanged reduction point-loop order structurally.
- Four new native sampled checks PASS, no sanitizer findings. Per-case flags,
  tool/source hashes and exact commands retained under dataflows/.
- Flat zero G columns make overcomputation contribute zero even to horizontal
  sums: no subtraction needed. Existing independent checker confirms the
  scalar scheme. Work overhead6.25%/12.5%; no performance measurements.
- Recorded DATAFLOW_LOWERING.md: VV lane partials for NCHW/Flat, VF independent
  output accumulators for NHWC, cache-tile combine, strip-loop lifting, tail
  preservation and reassociation requirements. RVV implementation remains next.

## 2026-10-27 — user spotted absent Flat tile loops

- Confirmed Flat conv1_2 N64 out.c has no effective blocking. Model sizes
  k32,c47,r47,s47,n94 cover the entire original finite dimensions; t is not
  tiled. Codegen removes the resulting single-iteration tile loops.
- This holds for all three Flat conv1_2 batches. Flat conv2_2 instead has
  effective K/C splits. Generation success must not be described as proof
  of nontrivial or useful cache blocking.
- Added analyze_effective_tiles.py and report fields; corrected result/docs.
  No kernels changed, regenerated or tested during this read-only audit.

## 2026-10-27 — batch footprint source audit

- User asked why batch94 was selected despite batch-dependent I and dO.
- Found n is counted, but full t1088 sweep is excluded from footprint in the
  current partial-band model. Existing private crash patch skips descendants
  outside band; it did not implement full descendant-span cache accounting.
- Recorded exact Flat tile union: K32,C32,N64 spans17.582 MiB, whereas the
  reuse polynomial at root47 predicts~1.99 MiB. Current automatic sizes
  are not validated cache-capacity choices; scalar numerical PASS unchanged.
- Also recorded per-k,c active data for N64~0.548MiB: total tensor size alone
  does not imply batch must split. Correct selection depends on reuse scope.
- CACHE_MODEL_FOOTPRINT_AUDIT.md and dataflows/footprint_audit.json contain
  evidence/calculations. No kernel runs, compiler edits or rebuild performed.

- Attribution clarified on the user's next question: original stock crash is
  upstream, while the explicit footprint skip guard was OUR private change.
  The current missing t accounting is an incomplete local workaround, not a
  demonstrated equivalent stock behavior. Updated toolchain future-PR notes
  to flag incomplete repair; no further compiler modifications or builds.

## 2026-10-27 — user requested patch repair; v2 completed

- Built separate dinput/toolchain_v2 with full original-domain affine access
  relations and conservative shared-window box capacity checks. Legacy model
  now supplies only a seed; oversized candidates are automatically scaled and
  checked. Original installed/private-v1 binaries preserved.
- Final four finite-enumeration fixtures, explicit impossible-budget rejection,
  five independent footprint formulas, seven scalar generations and six native
  numerical samples PASS. No Spike/FPGA/RVV-pool regeneration.
- dW Flat conv1_2 N64 now accounts for full t1088: old18,436,096B candidate
  shrinks to1,975,832B, K8/C11/N23. New checked out.c retained under
  dinput/toolchain_v2/validation/dw_flat/. Bound is referenced elements, not
  physical cache-line residency or performance prediction.
- Future dW generators default to v2 and versioned output folders; old sources
  remain v1. Scalar/4473-RVV-pool migration is not silently performed.

## 2026-10-27 — requested unskewed scalar regeneration

- Ran corrected v2 for both operations, both layers, all three layouts and
  N16/32/64:18 dInput +18 dWeights scalar sources completed.
- identity/nodiamond in every case. dW NCHW/Flat disable intratileopt;
  dW NHWC and dInput retain point-loop permutation without skewing.
- Eight selected native numerical samples PASS (4 per operation), one bounded
  integer dataset each, full independent output reference and UBSan/bounds.
- Static audit: all36 pre/final schedules have no mixed coordinates; all36
  bounds<=2MiB agree with independent convolution formulas; all have effective
  tile splits. Audit executes no kernels and verifies retained hashes.
- Saved exact generation sources as snapshots. Drivers now preserve future
  versions by content hash. Outputs in dinput/paired_v2/noskew/ and
  dweights/dataflows_v2/{reduction,output_stationary}/; older outputs untouched.
- No RVV pool regeneration, Spike or FPGA runs. See UNSKEWED_TILING_V2.md.

- 2026-10-27: User-requested v1 deletion COMPLETE (21881 files,1418050711 bytes); broken builder/patch/build and old generated pools removed. Current v2 builder self-contained, producer/selector detached. See ../CLEANUP_V1.md and ../tiling_comparison_v2/RESULTS.md: dInput18/18 different, dWeights8/18 different,10same. Post-cleanup static audits only; no new Spike/FPGA/numerical runs.

## Batch-only implementation completed (user request after vector-axis review)

- Computed maximal batch tiles with full other axes; Pluto manual tiling, no new build.36 scalar outputs/8 selected numerical PASS. Three stock-Pluto controls byte-identical.
- dInput:5122 sources,5055 main+67controls,8 object audits,4host/8Spike PASS, full Flat m8/VLMAX1024 covered. Static full-source audit PASS.
- dW:126 direct RVV sources,6host/6Spike PASS;36 im2col/GEMM wrappers,3native model/5Spike PASS; supplied FC32/FP16-only16-row kernels copied with provenance.12 distinct dW/GEMM object audits PASS.
- Final report ../BATCH_ONLY_IMPLEMENTATIONS.md and ../BACKWARD_IMPLEMENTATION_STATUS.json; all source generation finished. No FPGA runs, no full-pool numerical validation claim.

## Slides preferred, user clarified2slides+1load for3 taps

- Updated active/future selection; redundant spatial ld candidates removed wherever current sl implementation fits.1708 generated dirs removed after hash checks. See ../slide_policy_changes/.
- Active dInput3480 (3425main+55controls), all1929sl sources satisfy exact2:1 slides/input-vector-loads. Active dW60, including33s3_sl; one new selected conv2_2 sliding host/object sample PASS.
- NHWC and current Flat-m8 register fallbacks retain ld; no competing spatial m1/m2/m4 ld. Numerical bodies unchanged, existing Spike evidence retained without repeat runs. Audits/catalogues/status refreshed.
