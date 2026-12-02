> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

## LATEST — stride-2 NHWC Pluto tile.sizes pipeline READY (2026-11-05)

Read nhwc_s2/README.md, nhwc_s2/BOARD_RUNS.md and ../todo/nhwc_s2_prompt.md first.
User requires cache tiling ONLY from stock Pluto tile.sizes, always --nounrolljam;
register blocking/RVV are done by the new Python script. Scalar input has no
manual kt loop, one convolution statement, bias outside the SCoP.

ResNet-18 layer4.0.conv1: N1, C256, K512, input14x14/output7x7, stride2/pad1,
FP32, NHWC, k SIMD. Four Pluto runs TK128/64/32/512 with tile.sizes TK,1,1,3,3,256; all native full-output checks PASS.

User approved packed + RSCK comparison and deletion of rejected manual generated
outputs. Deleted630files/58,260,695bytes with inventory MANUAL_OUTPUT_CLEANUP.json.
Shared harness/reference/build scripts reused; current generators replaced.

112 sources in7groups,16/group. Spike21/21 binary-VLEN runs at256/1024/4096,
204 eligible kernel-VLEN PASS,0FAIL, two datasets and reference-table checks.
104 unique kernels numerically exercised;8 TK32/m8 variants skipped at all
these VLENs by the no-extra-VL rule. All112 compiled and fit register budgets.

7 full FPGA images +7 single-kernel smoke images (m1/ld/4x7), no D instructions
or whole-vector spills, stack5ff00000. Actual ELF set-footprint model: packed
TK128/64/32 max7/5/4 data lines per set; RSCK20, with64B/128B lines,8ways.
Model excludes code/stack; not a measured cache-hit or FPGA performance claim.

SD archive nhwc_s2/build/nhwc_s2_sd.tar.gz -> /conv/nhwc_s2/. Readiness manifest
nhwc_s2/build/READINESS.json. Board runs are done by the user; no new stride2
FPGA execution by the agent. Start with short images; padding/packing is outside
the current kernel timer. Stock ~/pluto and ~/ara remain unmodified.

## LATEST — slides-preferred 2+1 selection applied

User clarified: do not keep both ld and sliding variants when sliding is
available; specifically1 vector input load +2 slides for3 adjacent s taps,
with2 scalar fill elements. The separate dO/G vector load in dW is still needed.

Applied to current batch-only dInput and dW pools, and to future selectors.
Deleted1708 redundant generated kernel directories (1642 dInput+66 dW),
256612777 bytes, after verifying source/artifact hashes. Metadata history and
deletion inventory are under slide_policy_changes/; no duplicate source archive.

Current dInput3480=3425main+55controls, previously5122. All1929 sl sources
pass exact static slide_statements==2*I_load_statements.8 compiled audits and
existing4host/8Spike samples remain valid, all retained source bodies unchanged.
Current dW60 sources, previously126:33s3_sl,6Flat-m8 ld,21NHWC ld.
All33s3_sl sources have exactly1 input vector load +2slides; G load separate.
The newly selected NCHW conv2_2 m2_s3_sl sample passed host/object checks,
replacing the removed s1_ld sample.6 current host/object samples remain.
No additional Spike runs; all11 dW/GEMM retained Spike checks remain valid.

ld exceptions are current-implementation constraints: NHWC channel SIMD does
not use this spatial-slide pattern; current m8 register budgets cannot retain
the required sliding temporaries/accumulators. This is NOT a hardware proof
that every alternative compact m8 sliding algorithm is impossible. No
competing spatial ld variant remains for m1/m2/m4 in the active pools.
Older v2 comparison pools are historical, not the active selection.

Updated audits, catalogues, report/status, and dweights folder guide. No GEMM,
compiler, numerical arithmetic, FPGA/SD/JTAG or board-state changes.

## LATEST — batch-only dInput and initial dW implementations COMPLETE

User authorized batch-only unskewed dInput RVV, fixed-order dW, direct reduction
and im2col+GEMM using ~/ara/apps/fc_layer32 and the FP16 version. Work completed;
no remaining source generation/background work. Read BATCH_ONLY_IMPLEMENTATIONS.md
and BACKWARD_IMPLEMENTATION_STATUS.json before any earlier instructions below.
The previous instructions not to start dW have been superseded by this user request.

36 batch-only scalar bases (18 dInput+18 dW),8 sampled native PASS. Python chooses
maximal TN under full non-batch referenced-element bounds, Pluto applies manual
tile.sizes with identity. TN7 conv1_2; conv2_2 TN13 NCHW/NHWC, TN11 Flat.
No compiler rebuild or new patch. Three STOCK-Pluto manual controls produce
byte-identical sources, proving the sampled path does not depend on private
auto-resizing. Full SIMD axes retained, including Flat1088/288.

New dInput pool dinput/fpga_batch_only/:5122 sources=5055main+67controls,
8 available sampled object audits PASS, all5122 static source/provenance checks
PASS.4 host/8 Spike PASS at VLEN256/4096, including Flat m8/full1088/VLMAX1024.
Catalog production/kernels.csv and FINAL_AUDIT.json. Old v2 retained as baseline.
Original full spatial3x3/joint Uk/output/register/useful-LMUL rules reused.

Initial dW dweights/rvv_batch_only/:126 sources, baseline+s3 load/slide where
registers permit, useful LMULs. NCHW/Flat lane-private sums, tu tails, reduce full
initialized VLMAX once per output/batch tile. s3 shares G, sl uses one vector
input+two scalar fills/slides. NHWC retains channel accumulators across n/h/w,
vmv first tile and one prior-partial load later.6 host and6 Spike checks PASS.
This is not an exhaustive dW output/register-unroll sweep.

GEMM dweights/im2col_gemm/:36 wrappers and copied16-row FC GEMM kernels,
FP32 and pure FP16 accumulation. No ~/ara changes. Common inputs/final dW FP32;
e16 conversion is included in packing. A=dY[K,L],B=im2col(X)[L,C*9], no mean
scaling/bias/rotation. Packed workspaces under2MiB: e32 TN1/2, e16 TN2/3 for
conv1_2/conv2_2. Separate pack/GEMM/combine counters.3 native models and5 actual
Spike checks PASS; RVV packing uses unit/strided accesses, no gather-index table.

backward_validation/FINAL_AUDIT.json:36 scalar proofs,126 direct sources,
36 GEMM wrappers,11 direct/GEMM Spike checks and12 distinct object audits PASS
(no double instructions, vector spills or scalar FP stack spills in samples).
Total final-body Spike checks across new dInput/dW=19; numerical tests are
SAMPLED only. No full binary dedup or all-source spill/numeric claim. Simulator
indicators in backward_validation/measurements.csv are NOT FPGA cycles.

Setup issues resolved: native Clang14 lacks host _Float16, use GCC13 model;
old Spike recognizes rv64imafcv_zfh but not a named Zvfh option. Final RVV half
operations pass. Archived setup logs under backward_validation/setup_diagnostics/.
Completed numerical tests must not be repeated without new changes/concerns.

Channel/batch tradeoff recorded as a valid future experiment, not measured:
C16 can increase conv1_2 TN7→9 (dInput), or10 for NCHW dW/9 Flat dW, but
additional channel tiles can increase reloads. Current production is batch-only.

No FPGA/SD/JTAG actions, hardware measurements or external publication.
Each initial dW source owns storage and dweight entry; a future multi-kernel
FPGA harness needs symbol renaming/shared storage. This cleanup/implementation
did not prepare or launch that hardware measurement stage.

## LATEST — vector-axis cache tiling policy and feasibility (2026-10-28)

User asked to record the vector-axis protection rules, investigate whether Pluto
can size other loops automatically while excluding one, and inspect skewed cases.
Completed, not a production regeneration. Read dinput/VECTOR_AXIS_CACHE_TILING.md
and dinput/vector_axis_tiling_probe/{README.md,summary.json}.

Five scalar-only probes with existing v2 binary: --ft/--lt do not narrow the
bands here; tile.sizes is ignored with --determine-tile-size; per-level .precut
mask0 at spatial t still gives t/348. Manual tile.sizes N7,C32,t1088,K32 works
with only effective batch blocking; independent logical bound2049280 <=2097152,
not a numerical PASS or automatic selection. No new compiler build, numerical
convolution execution, Spike, FPGA, or RVV production. Existing v2 pools retained.

Documented next experiment: full vector axis and batch-only Flat tiling first;
if spatial tiling needed, target useful VLMAX multiples while enforcing capacity.
This is not a universal ban on cache tiling of a strip-mined axis. Dynamic
vsetvli and cache tiling are separate levels. Implementing hybrid auto/fixed
selection needs a wrapper or explicit private-selector extension; neither applied.

Skewed Flat conv1_2 (all N):512+512+64; unskewed N16:468+468+152,
N32/64:348+348+348+44. Skewed conv2_2 keeps full288 (selected512), while
unskewed is239+49. NCHW width and NHWC channel vector axes remain full under
both schedules. Mixed k/r/s skewing does not change pure spatial t in these cases.

## LATEST — defective v1 deleted; corrected tiling comparison complete (2026-10-27)

The user requested actual removal of the broken patch and everything generated
with that private build. Completed:21881 files,1,418,050,711 apparent bytes.
See CLEANUP_V1.md and cleanup_v1.json. The old dinput/toolchain/ and builder,
paired/, fpga/, unroll/quality studies and old dWeights outputs are deleted.
Earlier preservation instructions below are superseded by this explicit request.

Keep current dinput/{toolchain_v2,paired_v2,fpga_v2}, dweights/dataflows_v2,
and tiling_comparison_v2. Current builder/selector/producer are detached from
removed artifacts; shared RVV lowering helpers and historical source snapshots
remain necessary.623 valid independent exact-byte v2 copies retain honest
historical reuse metadata. Original stock-Pluto evidence and forward data remain.

New matched36-case comparison (scalar generation only): dInput18/18 tile maps
different; dWeights8/18 different,10/18 same. Actual skewing in26 cases, none in
the10 matching cases. Only --identity changes, diamond disabled, intra-tile
option held constant. See tiling_comparison_v2/RESULTS.md. The corrected footprint
check is a capacity condition, not a requirement for equal tiling geometry.

Post-deletion audits:36 scalar and3709 RVV sources retain valid hashes/provenance;
no new numerical/Spike/FPGA runs. User wants sampled checks only. Current RVV
sample evidence remains6 host/12 Spike PASS, not full-pool correctness coverage.
No dWeights RVV generation or new hardware sweep is authorized by this cleanup.

## LATEST — dInput RVV v2 migration COMPLETE (2026-10-27)

Completed3709 RVV sources:3640 main+69controls, all18 new scalar groups,
paired_v2/noskew provenance, N16/32/64, conv1_2/conv2_2, NCHW/Flat/NHWC.
Main rules same; new tile bounds change counts. Old4473 v1 sources preserved.
Current code: dinput/fpga_v2/production/<group>/<kernel>/rvv.c, scalar.c.gz,
result.json. Read fpga_v2/README.md and production/FINAL_AUDIT.json/catalogue CSVs.

Final static audit PASS for3709 source register/provenance checks.371 available
compiled audits PASS =13new compilations+358 reused existing object audits.
623 source cases reused only when new scalar bytes/factors/emitter/compiler
matched exactly. Old fixed-tile32 batch-rebasing shortcut DISABLED.
0 processing/audit rejects; no full binary dedup/spill/numeric claim for pool.

Six representative HOST checks and12Spike checks PASS on exact production
bodies, VLEN256/4096, one dataset. User clarified "δεν χρειάζεται να τα τρέξεις
όλα στο spike": ONLY these6kernels ran and no more Spike tests were launched.
Partial-output initialization/combine across new K57<64 NHWC tiles confirmed.
Samples also cover dynamic tails/new batch tiles. No FPGA runs.

Scripts select_pool_v2.py, produce_pool_v2.py, validate_production_v2.py,
audit_rvv_pool_v2.py. Source producer session70109 completed, no background
generation remains. Final audit is static/no executions. Do not rerun completed
tests. Task complete; await next user scope, do not start dW RVV/hardware sweeps.

## Previous — active dInput RVV v2 source production (2026-10-27)

User requested dInput vectorization. Then clarified "δεν χρειάζεται να τα
τρέξεις όλα στο spike". Reassured: ONLY6 new representative kernels×2VLEN
=12Spike checks ran, allPASS, already FINISHED;6host checksPASS. DO NOT
launch more Spike tests. They did not cancel SOURCE generation.

New selection fpga_v2/pool.json:3640main+69controls=3709, actual new scalar
tile coverage/useful LMUL recomputed. select_pool_v2.py, produce_pool_v2.py
drive all sources under fpga_v2/production/. Full generation active in unified
exec session70109, log dinput/produce_pool_v2.log, latest~1800/3709 with no
errors. Shared2heavy slots,4light source workers,2GiB limits. Continue to
completion. Old tile32 batch-rebase shortcut disabled.623 exact v1 copies
reuse BYTE-IDENTICAL corrected scalar sources/factors/emitter/compiler only.

validate_production_v2.py completed6host/12Spike, evidence under
fpga_v2/production_validation/summary.json. Six checked RVV bodies match exact
production files; partial K57<64 NHWC outputs correctly read/combine partial dX.
No emitter modifications were needed. spike_smoke.py optional baseline_source
and object_path select v2 input and reuse audited objects, defaults unchanged.

When generation ends, run dinput/audit_rvv_pool_v2.py (STATIC read-only audit,
no more kernel runs), which writes final JSON/CSV/catalogue and fpga_v2/README.
Update top docs/worklog and user with real completion counts/paths. Preserve
v1. Do not claim all3709 numerically tested/spill-audited/binary-unique.

## Previous — dInput/dWeights unskewed v2 scalar bases regenerated (2026-10-27)

Latest user requested rerunning Pluto for BOTH operations without skewing.
COMPLETE:36 scalar bases (18 dInput+18dW),3 layouts×2layers×N16/32/64,
FP32/cache2MiB. Allidentity/nodiamond. DI intra-tile permutation enabled;
DW NCHW/Flat no-intratileopt, DW NHWC identity+intratileopt (c innermost).
All36 pre/final schedules contain no skewed/mixed coordinates and have actual
tile splits. All36 logical bounds<=2MiB match independent formulas.
Eight representative native numerical checks PASS,4 per operation, one integer
dataset each; other28 numerical-not-sampled. No RVV, Spike or FPGA runs.

Read root UNSKEWED_TILING_V2.md and unskewed_tiling_v2.json. Static audit via
dinput/audit_unskewed_v2.py verifies coverage, no skew, source/artifact hashes,
independent footprints and existing check evidence; does not execute kernels.
Active scalar files:
 dinput/paired_v2/noskew/<layout>_<layer>_n<batch>/out.c
 dweights/dataflows_v2/reduction/<nchw|flat>_<layer>_n<batch>/out.c
 dweights/dataflows_v2/output_stationary/nhwc_<layer>_n<batch>/out.c
Exact generation-source snapshots retained. paired.py defaults to noskew and
sampled checks; --full-checks explicit. DW driver now uses identity for NHWC too.

Existing4473 RVV sources remain tied to OLD v1 scalar schedules; NOT migrated.
Next RVV/unroll work must use new tiles and recompute candidate coverage where
affected. User requested scalar regeneration only here; no autonomous bulk RVV
or hardware/im2col sweep. Existing passing checks need not be repeated absent
changes/new concerns.

## Previous — patch repair requested and completed: v2 ready (2026-10-27)

User requested "διορθωσε το patch". Implemented/built separate
dinput/toolchain_v2; stock and old toolchain binaries unchanged. Read its
README.md and validation/RESULTS.md. Full self-contained cache_model.patch adds
cache_footprint.h and model hook. Original polynomial is only a seed. New ISL
access-window analysis includes all untiled descendants/halos, signed indices,
cross-access unions and fixed outer prefixes; scales proposals automatically
and refuses unsupported/unbounded/over-capacity unit cases. Logical referenced-
element bound, NOT physical cache-line/associativity/performance guarantee.

Final validation PASS:4 finite-enumeration fixtures, impossible-budget reject,
7 real scalar generations,5 independent footprint formulas,6 native numerical
samples (3 layouts×dW/dInput) with UBSan/bounds. No new Spike/FPGA/full-pool runs.
Evidence in toolchain_v2/validation/summary.json, logs and out.c per case.
Stock/v1 binary hashes unchanged; patch --dry-run against original source PASS.
dw_flat now1,975,832B from18,436,096B seed; di_nchw now2,078,496B from4,133,120B.

build_pluto_v2.py is the new builder; old builder direct default explains legacy
status and requires--legacy for v1. New generators use v2/versioned outputs:
dweights/prepare.py ->pluto_v2; prepare_dataflows.py ->dataflows_v2;
dinput/paired.py ->paired_v2. Existing36/18 scalar artifacts and4473 RVV pool
remain v1, NOT regenerated. RVV emitter/pool source selection still points to
preserved old sources; migrating new cache tiles and candidate bounds is not
done. Do not silently describe old pool as using the fixed footprint model.
Samples are enough; do not repeat validation without changes/new concerns.

## Previous — dInput cache-patch impact clarified (2026-10-27)

Latest user asks if dInput is affected. Static audit completed:36 paired
cases inspected;18 noskew omit untiled r,s from footprint,18 skew have no
omitted nonconstant coordinates.12 skew NCHW/NHWC already byte-identical to
stock C. dInput w/t and n remain in band: this is not omission of the full
dW t1088 stream. Missing effects include3x3 W and input halos; no quantified
causal performance loss claimed. Whole-tile unions can exceed2MiB (e.g.
NCHW conv1_2 N32~3.942MiB, NHWC N16~4.293MiB), not measured live sets.

Evidence: dinput/cache_model_audit/{README.md,summary.json}, script
audit_cache_model.py, no new generation, compilation, Spike/FPGA or build.
Existing36 scalar numerical PASS and final6 host/12 Spike PASS unchanged.
Production4473=4380main noskew+75controls noskew+18controls skew. Cache tile
selection is not validated cache-fit inference; repair may affect unroll
bounds/eligibility and require targeted regeneration later. Preserve existing
artifacts as tested baselines; do not launch full retesting/sweeps from audit.

## Previous — selected dW scalar reduction / OS bases ready (2026-10-27)

CRITICAL latest question: why no batch split when I/dO depend on batch?
Attribution follow-up: stock Pluto has the original out-of-bounds crash; the
explicit skip-out-of-band guard is OUR change. Missing t span in the current
model is an incomplete local workaround, not a proven equivalent upstream
footprint bug. PATCH_NOTES/README now flag this combined patch as incomplete
and not ready for upstream submission without correct descendant accounting.
Source audit found incomplete footprint accounting for partial band: n is
counted but full inner t1088 extent is omitted by band guard in current private
crash patch. Patch did not solve full-span cache modeling. Flat K32/C32/N64
tile union17.582MiB vs polynomial~1.99MiB at root47. Automatic sizes are NOT
validated cache-fit selections, independent of scalar numerical PASS. One
active k,c pair overN64 only~0.548MiB, so tensor totals alone do not force TN.
Read dweights/CACHE_MODEL_FOOTPRINT_AUDIT.md. No tool edit/rebuild/kernel tests
performed for this explanation; next cache-model work must include omitted
inner spans and compare predicted footprint with actual access union.

Latest observation: user spotted absence of Flat conv1_2 tile loops, correctly.
All3 selected Flat conv1_2 cases have no effective blocking: k32,c47,r47,s47,
n94 cover K32,C32,R3,S3,N<=64; t is not tiled. Codegen removes trivial tile
loops. See dataflows/EFFECTIVE_TILING.md, generated by analyze_effective_tiles.py.
Reports corrected; no kernel regeneration/checks. Do not equate tiling-pass
execution with nontrivial/useful cache blocking or assume every output tiled.

Latest user steering: exclude diamond tiling, im2col at the end. NCHW/Flat
identity+nointratileopt, NHWC free/intratileopt for intended OS. Completed18
additional scalar bases under dweights/dataflows/, all nodiamond-tile, both
layers N16/32/64. Four sampled native checks PASS, one bounded integer dataset
each, full independent dW reference. Old36 paired artifacts remain separate.
No RVV lowering/Spike/FPGA or cycles. Tools not rebuilt/modified.

Read dweights/DATAFLOW_LOWERING.md and dataflows/RESULTS.md first.
NCHW finalw, auto k32,c22,r22,s22,n44; Flat finalt k32,c47,r47,s47,n94;
NHWC finalc, may retain n/h skew despite nodiamond-tile. prepare_dataflows.py
calls prepare.one with optional output/profile/sample/driver arguments.

Flat reduction is valid without subtraction: extra two G=dY columns per row
are initialized ZERO. Products from those overcomputed positions contribute0;
two trailing input guards allocated/initialized. Extra MACs6.25%/12.5%, no
measured speed claim. Include G preparation in future end-to-end costs.

RVV still next: NCHW/Flat vfmacc.vv lane partials and final horizontal reduction
per tile/output block; no per-FMA reductions, preserve inactive tail partials
and restore cap before reduction. NHWC vfmacc.vf scalarG/vectorX independent
dW channels, explicit accumulator retention/strip-loop lifting. N tiles combine
current dW, never reset. Old dInput unroll constraints not blindly applicable.
No exhaustive unroll/hardware sweep authorized merely by this preparation.

## Previous — dW first scalar tiling step completed (2026-10-27)

User authorized Pluto tiling for NCHW/Flat/NHWC dW conv1_2/conv2_2. Completed
36 versions:3 layouts×2 layers×N16/32/64×free/identity policies, FP32/cache2MiB.
Reused existing patched dinput/toolchain build; no rebuild/installed-tool or
~/ara changes. No manual tile sizes, unrolljam, RVV, Spike, FPGA or cycles.

Read dweights/TILING_OBSERVATIONS.md and dweights/pluto/RESULTS.md.
Later user asked about nointratileopt/alternative vectorizations: three
one-case probes in dweights/diagnostics/vector_options/README.md. noprevector
only removes hints (s still innermost); nointratileopt leaves w innermost
for identity NCHW conv1_2 N16 but auto tiles change to k32,c22,r22,s22,n44.
No automatic reduction SIMD is generated; no numerical tests added for probes.
Generation/source/tool provenance in per-case metadata. Six initial sampled
native checks PASS in pluto/summary.json, plus two newly observed skew-class
checks PASS in checks/summary.json; eight unique configurations total, one
bounded integer dataset each, full independent int64 scatter comparison.
Other28 cases generated but numerically not_sampled. User prefers sampling.

Identity tiles: NCHW/Flat k32,c7,r7,s512,n14; NHWC k32,r7,s7,c512,n14.
Free Flat always same. Free NCHW/NHWC conv1_2 N16/32 same; conv1_2 N64 and
allconv2_2 skew u=(P-1)n+h and use k32,c5,r5,s512,n10,u10 (NHWC r5,s5,c512).
NCHW/Flat innermosts length3, NHWC innermostc32/64. vector always pragma
is NOT RVV. Spatial SIMD + reduction will require distinct lowering/axis
selection, not blindly converting the innermost pragma.

prepare.py and check_skewed.py reproduce this step. No need to repeat checks
without changed kernels/new concerns. No automatic bulk unroll/RVV/hardware
sweep from current first-stage request. im2col/GEMM remain planned only.

## Previous — dW planning only, no measurements yet (2026-10-27)

Read `dweights/README.md`, `dweights/EXPERIMENT_PLAN.md` and
`dweights/IM2COL_REVIEW.md` before continuing. User asked to discuss dW steps
first; latest request consolidates candidate experiments and reviews supplied
FP16 gather im2col. Do NOT automatically start generation or a large sweep.
Scalar dW/checker drafts exist but have never run. No dW RVV or results exist.

Candidates: spatial reductions, narrow tap-SIMD OS control, NHWC channel-SIMD
OS, explicit per-image im2col + Ara-derived FP32 GEMM, panel im2col with same
GEMM; later implicit GEMM and scalar GEMM -> Pluto -> RVV. OS is not inherently
short-VL: distinguish SIMD axis. User prefers sampled correctness checks.

Requested ~/ara/apps/fmatmul/kernel/fmatmul.c is FP64 with local diagnostics;
FP32 port and initialize/accumulate API needed. Fixed row blocks/even reduction
restrictions; panel packing must honor dY row stride. Per-image GEMM avoids a
full-batch NCHW dY transpose. No ~/ara source edited.

Gather static findings: uint16 indices are BYTE offsets, fixed-base 64 KiB
range insufficient for padded conv1_2 FP16/both FP32 inputs. Original e16,m8
groups legal; u32 indices require lower FP16 LMUL, not e16,m8/EMUL16. Missing
inline-asm compiler contracts. Related conv_layer FP32 builder fails to fill
the ninth entry at VLEN256/e32,m1; this is static, not execution evidence.
Plan records cache/workspace arithmetic and separate end-to-end timing.

## Previous — rotation/packing across networks, dW still deferred (2026-10-27)

User returned to packing/rot and asked about ResNet18/MobileNet and whether
scalar-weight broadcast can win despite scalar cache misses. Recorded in
 dinput/ROTATION_PACKING_NETWORK_CASES.md
 dinput/analyze_network_weight_preparation.py
 weight_preparation_analysis/network_cases.{json,csv}.
No new kernels or measurements; theoretical calculations only, primary-source
architecture verification (ResNetpaper,officialTensorFlowMobileNetV1).

- Direct wins iff Tdirect_kernel - Tpacked_kernel < Tprepare. Broadcast
  amortizes a scalar load acrosslanes but an effective miss can stall vector
  FMA issue. Use nonoverlapped miss cost,not rawmisscount*latency blindly.
- ResNet18 representative stride1 stages56/28/14/7,C=K64/128/256/512:
  weights144KiB/576KiB/2.25MiB/9MiB,fullpreparetraffic2x. Late smallmaps and
  smallbatch have lessamortization;fullW>cache doesnotruleoutgoodpaneltiling.
- Important1x1 correction:rotation isidentity;standardF[K][C][1][1]
  linearorder k*C+c ALREADY matchesNHWC dInput channel-C vector weights.
  Packing may be unnecessary there WITHOUT scalarbroadcast,dependingnativeformat.
- Depthwise multiplier1:no denseC/Ktranspose;9weights/channel. NCHW scalar
  reversed-tap broadcast is a goodbaseline. NHWC channelSIMD requiresdifferent
  weightperlane;native[r][s][channel] canservebothpasseswithoutrotationcopy.
- Modelalpha4 percentages arehypothetical,NOTFPGAresults orsameachievedrates
  acrosslayertypes. Stride2 needsactualexecutedMAC/weight reuse,notblindN*H*W.

## LATEST — stride2 sliding observation recorded (2026-10-27)

User asked to record the observation, not implement stride2 or startdW.
Added dinput/STRIDE2_SLIDING_NOTES.md and a presentation section in
PRESENTATION_NOTES.md; linked from dinput/README.md.
Forward3tap,stride2,dilation1:evenA0=[x0,x2,...],oddA1=[x1,x3,...],
A2=[x2,x4,...]=slide1down(A0,x[2*vl]). Thus2phase bases+1slide,
NOT no-slides andNOT2ordinary contiguous loads. GeneralT_s[i]=x[S*i+s].
For dInput stride2,parity and bounds needseparate lowering; channel SIMD
shares pixel-validity acrosslanes. NHWC unit-stride weights require compatible
weight layout; predicted advantage is not a measured result. No newtests/runs.

## LATEST — dW deferred; dInput weight-preparation overhead analyzed (2026-10-27)

User interrupted transition to dW and requested theoretical W rotation/packing
overhead BEFORE continuing. No dW files/kernels were generated; do not resume
dW automatically during this question. Analysis now recorded in
 dinput/WEIGHT_PREPARATION_OVERHEAD.md,
 dinput/analyze_weight_preparation.py,
 dinput/weight_preparation_analysis/{analysis.json,cases.csv,weight_preparation_overhead.png/svg/pdf}.

- Current gather dInput uses F[k,c,2-r,2-s], with physical channel/layout
  permutation. Physical rotation copy is optional: unrolled tap offsets can
  address original F, though locality/NHWC unit-stride weight loads may change.
- One fused FP32 rotation+packing pass per unchanged weight version/batch:
  E=C*K*9, traffic8E bytes;weights36/144KiB,traffic72/288KiB.
  DenseMAC M=E*N*H*W;reuse A=N*H*W. Both layers have same MAC count at sameN.
- Model Tprep=L+8E/B,Tkernel=EA/P; alpha=P/B MAC/byte;
  added-time ratio=L/Tkernel+8alpha/A. At hypotheticalalpha4 (NOT measured),
  conv1 N16/32/64:0.1953/0.0977/0.0488%;conv2:0.7813/0.3906/0.1953%.
  Small N/spatial maps, per-sample repacking, slowpacking/cache effects orfixed
  setup can make it significant. Weights CK cancel only underfixedrates.
- Existing checks synthetically generate already transformed weights outside
  kernel;they do NOT measure a real original-F -> W packing pass. No actual
  FPGA packing bandwidth/dInput cycles known. Figures clearly hypothetical.
- No convolution tests/builds/hardware runs in this analysis. Plot labelsEnglish.

## RVV CODE REVIEW COMPLETE — 2026-10-27

User requested inspection of a FEW generated kernels against forward load,
slide2+1 and DB quality patterns. Reviewed8 existing source/object pairs, no
new builds, numeric checks or Spike runs. Report:dinput/code_review/README.md;
machine-readable samples.json, selected C/assembly excerpts, hashes.

- Six previously validated Uk8 examples(all layouts/layers,batch16/32/64),
  plusNHWC conv2_2 m8 DB andactual skewed Pluto U2 NCHW control.
- NCHW/Flat binary sequences match load ->firstFMA ->two slides ->nextload
  ->remainingFMAs. Main Uk8 bodies:NCHW64loads/128slides (864 or2016FMAs),
  Flat48loads/96slides (288 or864FMAs). NoVSET/zero/store inside point-k main.
- NHWC DB72weightloads feed1008/2160/144FMAs (14/30/2accumulators).
  Prefetch alternates buffers without destroying current data. Groups aligned,
  no vector spills,FP stack accesses,double orbudget errors found in8objects.
- Accumulator seed/partial guards match36+28 reduction tiling atK64NCHW;
  existinghostcounts verifyoneOread+twoOstores only there, noOreads forothers.
- Material quality caveat:integer/address stack traffic onlargeUk8 blocks,
  especiallyNCHWm1 (818staticSP accesses,26530textbytes) andNHWCm1 (1661,
  37596bytes). Counts includeprologue/cleanup,NOT dynamic counts/cycles.
  Not a vector correctness bug orproofUk8slower;recorded forfuturetiming.
- No generator/kernel code changed: no concrete RVV semantic/order defect
  found in the sample. Do not launch mass regression or regenerate4473 sources.
  Current production:produce_pool->pool_emit/pool_batch->rvv_schedule;
  directcustom_rvv CLI/unroll_study smoke isolderprimitivebaseline.

## Methodology recorded — 2026-10-27

User requested explanation and written correctness argument. Canonical document:
dinput/METHODOLOGY_AND_CORRECTNESS.md, linked from dinput/README.md.
It distinguishes algebraic obligations, generator checks, sampled numeric/ISA
validation, reproducibility and performance limits. Includes derivative/flip,
Flat guards, tiling/unroll, dynamic strips, seed/partial lifetimes, slide/DB,
batch reuse, integer exactness bound120960<2^24, and existing evidence counts.
No new compilation, numeric or Spike runs were launched for this documentation.

## COMPLETE — rule-filtered dInput RVV source production (2026-10-27)

User requested production under the agreed pruning rules, then explicitly
changed validation to SAMPLE ONLY. This work is complete; no active jobs remain.

-4,473 RVV sources =4,380 main +93 labelled controls, across18 groups
  (NCHW/NHWC/Flat x conv1_2/conv2_2 x batch16/32/64).
  dinput/fpga/production/README.md,kernels.csv,selected.json,manifest.json,
  summary.json; per-case<group>/<name>/rvv.c andscalar.c.gz.
- Rules implemented in select_pool.py:full r/s3x3,28–32 vector regs incl temps,
  useful LMUL per architecture,Un1/2,Uk1/2/3/4/8 JOINTLY with output blocks,
  >=75% main output coverage over actual cache chunks. Few ld/skew/Un4/full-K
  controls;full-K controls skipped for NCHW conv2_2 because K64 exceeds tile36.
- Validation is representative, not all-pool.6 new Uk8 host checks +12 Spike
  VLEN256/4096 checks PASS,one dataset;artifacts:fpga/production_validation/.
  Six final produced bodies match those tested sources ignoring whitespace:
  production/representative_source_identity.json. Do NOT repeat these checks.
- Assembly sample24 cases (18 groups+6 controls), reusing previously completed
  work.965 total compiled audits PASS,mostly from the initial full-audit run
  BEFORE user requested sampling;0 rejects and0 duplicates among those objects.
  Others are source-only/audit_status=not_sampled. Full binary dedup and universal
  spill freedom are NOT claimed. No new exhaustive/native/Spike checks wanted.
- Fast pool_emit.py uses single-pass AST substitution with unchanged checked
  emitter code; pool_batch.py reuses completed N16 custom bodies atN32/N64,
  changing only batch extents/bounds and preserving Pluto batch tile32 (two
  outer tiles forN64).24 existing-source comparisons equal ignoring whitespace,
  no extra builds/runs.1,876 batch-reused final sources. Skew/Pluto use normal
  lowering. Legacy original files/tool binaries remain unchanged.
- Final sampled run session50940 exited0; log:production_sampled_batch_reuse.log.
  Earlier full/two-worker/four-worker runs were stopped and caches reused;
  historical runners/provenance retained. Current generator code snapshot:
  production/generator_sources/. Exact generation policy:policy_snapshot.md.
  Current SWEEP_RULES.md reflects completion and user's sampling override.
- No FPGA runs or FPGA-linked binaries. Future measurement setup needs the
  FPGA harness/linking and dose-mode runs, when explicitly continuing that phase.
  Old "FPGA unavailable today" messages were dated2026-10-26; do not infer
  current board availability. No reason to ask for hardware just for sources.

Earlier checkpoints below are historical and superseded where contradictory.

## LATEST STEERING — sample checks only (2026-10-27)

User interrupted full-pool audits: “γιατι κανεις τοσους ελεγχους... χρειαζεται? ελεγχε δειγματοληπτικα”.
Full compile/audit run was stopped (session28649 exited1 after Ctrl-C).
Continue ALL source production but only SAMPLE compilation/assembly audits.
Current run:python3 -u dinput/produce_pool.py --resume --audit-mode sample
exec session50940; log:dinput/fpga/production_sampled_batch_reuse.log.
Four source-generation workers; compiler subprocesses still share the two-slot
limiter. Batch reuse (pool_batch.py) clones completed N16 custom bodies
forN32/64, changing only batch extents and point-loop bounds;N64 retains the
original outer two batch tiles32. Same C ignoring whitespace against24 existing
checked source examples (no extra compilation/runs). Skew/Pluto controls use
ordinary generation. Old direct-emission caches retained with original hashes. The earlier two-worker sampled run was stopped and its cache reused.

- Select all4,380 main +93 controls. Preserve previous completed source/object
  audits (~945 already finished); do not regenerate or recompile those.
- Planned24 representative assembly cases across18 groups and controls, reusing
  already checked cases. Other sources marked not_sampled, not rejected.
  No claim of all-pool spill freedom or full binary dedup for uncompiled files.
- Six new Uk8 host checks and12 Spike checks are COMPLETE andPASS. Do not
  repeat them or run full-pool native/Spike checks. Artifacts under
  dinput/fpga/production_validation/{host_summary.json,summary.json}.
- Static unroll/coverage/register-budget assertions remain part of generation.
  SWEEP_RULES.md updated to reflect user's sample-check instruction.
- produce_pool.py now separates source readiness from compiled audit status;
  selected.json includes uncompiled sources labelled not_sampled. Only available
  binaries are deduplicated. Historical runner/provenance preserved for safe
  verified cache reuse. Existing handoff below about full audits is superseded.
- Finish production,inspect summary and generation failures only,then document
  final counts. No hardware action or additional exhaustive tests.

## ACTIVE — producing rule-filtered dInput RVV pool (2026-10-27)

User explicitly requested production under the accepted rules. Selector is now
implemented: dinput/select_pool.py -> dinput/fpga/pool.json / POOL.md.
4,380 main +93 labelled controls =4,473 parameter configurations across18 groups.
Skip full-channel controls for NCHW conv2_2: its K tile36 is smaller than K64,
so a factor64 would not execute a full main block. No custom skewed unroll.

- Running: python3 -u dinput/produce_pool.py --resume
  log:dinput/fpga/production.log; exec session28649. Two production workers,
  shared two-slot compiler/process limiter,2GiB per worker/child. No FPGA access.
- Generator helper:dinput/pool_emit.py replaces only repeated deep-copy
  substitution with single-pass AST cloning, under a scoped context. Original
  rvv_schedule.py/custom_rvv.py/lift.py/ir.py are unchanged. Regression checks:
  720 cache-boundary cases,all18 group counts andLMUL eligibility;11 previously
  checked scalar/RVV sources byte-identical. dinput/check_pool.py and
  fpga/production/generator_equivalence.json.
- Production emits rvv.c,compressed scalar/disassembly,rvv.o and per-case
  result.json; object audit excludes FP stack accesses,vector spills,double,
  invalid LMUL groups and missing slide/DB patterns. Dedup includes allocated
  section bytes AND semantic ELF relocations, within each layout/layer/batch.
  Rejections remain inspectable but are excluded from production/selected.json.
  Summary/manifest checkpoint every100 cases. Check actual final counts/status.
- Representative new Uk8 checks:6/6 host numeric/lifetime PASS atVL7. Spike
  validation running:python3 dinput/validate_production.py,exec session97710,
  log:fpga/production_validation.log,artifacts:fpga/production_validation/.
  Six layouts/layers/batches cases,eachVLEN256/4096;verify summary completion.
- Existing2374-caseK1 draft archived as pool_k1_historical.json,
  POOL_K1_HISTORICAL.md and select_pool_k1_historical.py. Old checked baselines
  remain unchanged (108host/48Spike optimized examples plus older study).
- Next:finish all4,473 sources/build audits and dedup;resolve generation/build
  errors if any;verify production numeric results and source identity;write
  final report andupdate status. Do not claim every production kernel numerically
  checked:current checks are representative;all-pool correctness remains a
  requirement before measurement. No hardware work requested in this phase.

Earlier checkpoints below are historical where superseded.

## Selected policy — dInput sweep rules accepted (2026-10-26)

User requested that the recommended rules be recorded for application.
Authoritative policy: [dinput/fpga/SWEEP_RULES.md](dinput/fpga/SWEEP_RULES.md).
Apply full3x3 r/s, 28–32 physical registers including temporaries/no spills,
useful LMUL per architecture, Un={1,2}, Uk={1,2,3,4,8} jointly with eligible
output blocks, >=75% main output-block MAC coverage over actual cache tiles,
real slides/DB and compiled-code deduplication. Keep a small labelled control
set: ld/skewed/Un4/full-channel-unroll, with correctness and spill checks.
Do not restrict output factors to powers of two or require full channel unroll.

Expected main count is 4,380 across18 groups before compiled dedup/controls,
NOT3,504 (the four-Uk alternative was not selected). This is recorded policy,
not yet enforced by select_pool.py or reflected in a regenerated final pool.
Next: implement these filters in select_pool.py and regenerate/audit/validate
the joint pool. Existing2374-case K1 pool is historical draft, not final.
FPGA unavailable today; no hardware action. Earlier checkpoints are historical
where they conflict with this selected policy.

## Latest steering — rule-based joint sweep, FPGA unavailable today

User explicitly said board is NOT available today. No hardware action today.
Initially chose full joint output/K sweep, then objected to its90k size and asks
for pruning rules, suggesting full c/r/s. Clarify:r/s full3x3 yes(already
normalized in unskewed emitter), forward reduction c=dInput k; full channel
unroll is NOT needed for slides. NHWC uses DB, not input spatial slides.

- Current proposed rules/counts:dinput/fpga/RULE_PROPOSAL.md and
  RULE_PROPOSAL_COUNTS.json. ProposedUn1/2,>=75% output main-body coverage,
  K1/2/3/4/8,28..32 regs, useful LMUL, actual slides/db, binary dedup.4,380
  params across18 groups before dedup/controls;3,504 if K1/2/4/8 instead.
  Proposal NOT applied as a final pool yet. PriorK1-first pool2374 is draft and
  superseded as final-scope proposal. Do NOT build90k or assume two-stage choice.
- Code review fixes are implemented in dinput/rvv_schedule.py, original
  custom_rvv.py frozen. Common full3x3 exposure for unskewed ld/sl/db; DAG operand
  sharing preserves every output's exact MAC order. Four-group forward slide
  pipeline, two-group DB over odd streams without overread. Scalar read-only
  operand reuse in separate FP bank capped16. First reduction region vmv0;
  only subsequent tiles load partial O. Host checks all loads/bounds/seen state.
- FINAL optimized checks complete:108/108 host PASS,24 optimized kernels x
  VLEN256/4096 =48/48 real Spike PASS, includingN32/64 and peak32 regs.
  Evidence:dinput/quality/host_summary.json,quality/specimens.json,
  quality/spike/summary.json;logs:check_quality_v2.log,spike_quality.log.
- Stage1 engineering snapshot:quality/generator_v1.py and stage1_sources_logs
  archive;91nativePASS plus2 compiler optimization timeouts then stopped only
  our validator+child groups. Final native runs useClang O0 above20KB elseO1,
  march=native for host only,UBSan/bounds,2GiB/2 shared slots.108final allPASS.
- New prune_bounds.py proves empty min/max CLooG loops before parsing/register
  budgeting. Tests:large skew NHWC U6 284KB->3.5KB andU14 7.7MB->4.8KB;
  pruned scalar and optimized host bothPASS per case(4checks). Their actual
  body has one weight and NO useful DB;select_pool.py now retains proper ld
  variants rather than fake db labels. No custom skewed reduction unroll.
- Existing dinput/fpga/pool.json/POOL.md holds2374 K1/control/Pluto draft cases
  across18 groups. Full custom joint count90,388 before final rules. No final
  selected pool, full-pool native validation, FPGA binaries or hardware runs yet.
- Need finish concise quality report/provenance audit if continuing, then apply
  user-agreed sweep rules and prepare bounded/resumable full joint generator/
  production harness. Board cannot be measured today. Do not ask to reconnect
  repeatedly; user explicitly unavailable today. Original36scalar and older
  unroll_study baseline artifacts/tool binaries untouched.

Earlier checkpoints below are historical.

## ACTIVE — dInput RVV quality review, then final FPGA candidate preparation

Latest user authorized ALL remaining dInput steps (candidate selection/checks,
FPGA binaries and measurements) but explicitly FIRST review generator quality
against forward load reuse/slides/2+1 scheduling and correct load/store placement.

- Read old dse/rvv_emit.py,nchw/rvv_emit.py,nchwc/pluto2rvv.py and forward fixes.
  Original dinput/custom_rvv.py is correct but primitive:only consecutive reuse,
  no slides/db, whole-O zero then reload. It and old validated artifacts stay
  unchanged as a frozen baseline. No new Pluto/compiler patch.
- New dinput/rvv_schedule.py:topological grouping of equal vector operands with
  an exact per-output MAC-sequence assertion. Adjacency preference for ready
  inputs;4-group forward slide pipeline(first FMA,two slides,prefetch next row,
  remaining FMAs),4-group ordered cache fallback for interleaved taps;NHWC
  2-group weight DB(first FMA,prefetch next weight,remaining FMAs).
- For unskewed only:expose small r/s loops for slides (including prior2+1
  cleanups);NHWC leaf s3 opens2+1 for DB. Skewed uses actual Pluto unroll only.
  No custom skewed reduction unroll. Preserve per-output source arithmetic order.
- New output seed:remove scalar whole-O zero nest. vmv.v.i at first reduction
  region;only subsequent regions load partial O. First guard derives actual
  enclosing reduction schedule iterators and excludes vanished loops. True cache
  boundaries and partial stores remain. No fixed16 vector cap.
- Host model checks all loads' tensor bounds, asserts partial O already written,
  all outputs written, exact total MACs, every output seeded exactly once, and
  OWRITE-OREAD=output count. Counts semantic vector payload/slides/FMA/zero.
- First5 tiny quality pilots PASS; after fixing synthetic AST block boundaries,
  slides actually emit3 loads+6 slides per9tap filter, NHWC2+1 emits prefetch.
  New full validator now running:python3 dinput/check_quality.py
  exec session13305; log:dinput/check_quality.log. Generates new sources ONLY
  under dinput/quality/cases. Covers all36 base cases ld,18 noskew sl/db,36
  actual Pluto U2 sl/db,4 U3 sl examples,8 mixed near-register-limit cases,
  plus6 VL1 edge checks. HostVL7, batch16/32/64, m1/2/4/8. No Spike yet for
  optimized code. Native Clang uses O0 for source>200KB elseO1,-march=native,
  UBSan/bounds;shared2 heavy slots,2GiB each. Check actual counts/results.
- Next:fix failures/quality issues, compare old/new semantic traffic and compiled
  instruction sequences, selected Spike VLEN256/4096 INCLUDING batch32/64,
  finite deduplicated/VL-eligible candidate pool, native-check selected pool,
  FPGA harness/binaries with correct output init/single dataset/stack, then
  dose-mode runs on six bitstreams when connected. Do not claim quality ready
  just because numeric checks pass;verify actual slides/prefetch/load counts.
- READ-ONLY board check:lsusb shows NEITHER JTAG0403:6014 nor UART10c4:ea71,
  no ttyUSB, no host SD mount. Asked user asynchronously to connect JTAG/UART
  with SD on board; no reply yet. This blocks future hardware, NOT code work.
  No FPGA/UART/JTAG mutations have been performed this phase.
- Old dinput/unroll_study/RESULTS.md/validation.json:204work profiles,2,138,400
  catalog configs,30native+2edge checks,30Spike for15 original kernels are still
  valid frozen baseline. New code quality modes are separate and unvalidated
  beyond the tiny pilots until check_quality completes. No giant catalogue build.

Earlier checkpoints below are historical.

## COMPLETE — dInput Pluto/custom unroll and selected RVV Spike study

Current user request completed:actual Pluto unrolling at fixed automatic cache
choices, independent custom factors ONLY unskewed, selected Spike correctness.

- Final report:dinput/unroll_study/RESULTS.md; methodology:README.md there;
  audit:validation.json. All profiles/tool/source/ELF/object/golden hashes verified.
-204/204 work-only dynamic profiles across all36 scalar cases; U1..15 where
  output blocks fit m1,12 U16 no-unroll byte-identical controls.348 combinations
  excluded by output-register lower bound, not compiler arithmetic failure.
- Pluto has one global ufactor. With current auto tiles:NCHW both policies and
  unskewed NHWC useful simultaneous-retention U1/2/3;flat U1..5;skewed NHWC
  U1/2/3 and6..15 because spatial tiles5 suppress spatial main unroll for U>5.
  Actual axes/work shares per case are in pluto_summary.json/PLUTO_RESULTS.md.
- custom_rvv.py enumerated2,138,400 configurations over all18 unskewed groups,
  LMUL1/2/4/8, every integer output factor fitting(A+1)*LMUL<=32 and sequential
  k/r/s unroll within point-tile spans. Compressed custom_unskewed.csv.gz;
  on-demand source generator, NOT millions of compiled/unique/validated kernels.
  Unit-stride load path only; slides/db and VL-utilization filtering remain later.
- Custom AST pass jams only invariant-control output copies. Plain k/r/s unroll
  preserves per-output reduction order and handles leftovers. No custom skewed.
- Dynamic strips are inserted directly outside invariant-output reduction
  regions, preserving genuine cache bounds. No fixed16 cap or scalar regeneration
  with16. Scalar zero-init and load/store of partial outputs are retained;
  direct vector-zero/full-reduction tuning is not claimed.
-15 selected RVV kernels:6 actual skewed Pluto U2,3 actual unskewed Pluto U3,
  6 custom mixed unskewed, all3 layouts/both layers and m1/2/4/8, up to32 regs.
-30/30 native scalar/software-RVV(VL7) numeric checks PASS. Extra flat conv1_2
  N64 Un31 m1, two batch tiles32 with31+1 leftovers, scalar+hostVL17:2/2 PASS.
-30/30 REAL SPIKE PASS(15 kernels x VLEN256/4096),one integer dataset,
  11,010,048 valid dInput elements checked. No traps/mismatches. Golden full
  outputs come from established independent original-weight int64 scatter
  reference natively. No FPGA runs. Instret values are not Ara/FPGA cycles.
- One large GCC native+UBSan build hit2GiB at O2/O1/O0; native Clang O1 timed
  out180s; Clang O0 with same UBSan/bounds passed.14 native cases used GCC O2.
  Failure logs retained; no memory limit increased. Cross-RVV builds use usual
  Clang O3 flags, with no double instructions/whole-vector spills in15 audits.
- Original36 paired scalar cases and installed/private Pluto source/objects/
  binaries remain hash-identical. No new compiler patch or upstream publication.
- Runners:study_pluto.py,custom_rvv.py,spike_smoke.py(--resume),report_unroll.py.
  Logs:dinput/study_pluto.log,custom_catalog.log,spike_smoke*.log,edge_check.log,
  report_unroll.log. Final execution and audit sessions exited0; no active jobs.
- Sample generation command:python3 dinput/custom_rvv.py --emit nchw conv1_2 16
  4 3,2,1,1,3,2,3 --output <directory>. Factors:n,c,h,w,k,r,s.

Earlier checkpoints below are historical.

## Latest steering — automatic cache tiling plus dynamic strips in lowering

User superseded the proposal to regenerate scalar kernels with vector tile16:
we know the SIMD dimension and can insert dynamic strips ourselves. Keep the36
validated automatic-cache-tiled scalar sources as baseline. Explicit Pluto
vector tile loops were an old forward-parser requirement, not an RVV necessity.
No tile16 kernels have been generated. Future lowerer must place strips at a
safe scope, preserving real cache bounds, skewed reduction domains and correct
accumulator lifetime; register budgets/unroll study still apply.
Installed/private Pluto has no option for automatic other tiles plus prescribed
vector tile. Model hardcodes512 (including in footprint calculations); tile.c
chooses automatic model OR tile.sizes. Replaying/overriding automatic results is
possible but not a newly solved constrained model. No compiler changes made.
See dinput/UNROLLING_AND_VECTOR_STRIPS.md for current decision and history.
No dInput RVV/dynamic-strip implementation or new native/hardware checks in this
clarification; the18-case unroll diagnostic and36-case scalar matrix remain.

## Latest checkpoint — 2026-10-26: unroll pilot and required vector strips

- User requested actual Pluto unrolling study before RVV, with LMUL-aware
  register budgets, then reminded us to create explicit vector strips in Pluto
  and replace them with dynamic vsetvli as in forward.
- dinput/unroll_probe.py completed18/18 scalar checks:conv1_2,N16,U1/2/4,
  three layouts,two policies,one dataset. Frozen prior automatic U1 tiles in a
  separate diagnostic; all schedule strings match paired baselines,U1 C is
  byte-identical. Executed bodies counted,all MAC totals checked,UBSan/bounds.
- Evidence:dinput/unroll_probe/RESULTS.md,summary.json,validation.json.
  9,437,184 real dX elements checked. All artifact hashes audited.
- Skew blocks unroll-and-jam of k and2k+r due dependent descendant bounds,
  but output axes and final tap can open. U4 NCHW can create64 independent
  output references:too many for simultaneous RVV retention even m1.
- LMUL table is optimistic (A+1)*LMUL<=32,not actual register allocation.
- IMPORTANT NEXT REQUIREMENT:automatic vector tile512 exceeds finite NCHW/
  NHWC extents,so explicit strip loops often vanish. Need separately recorded
  vector-strip tiling/lowering before final unroll search. One nominal vector
  means LMUL*VLEN_bits/32 FP32 elements,not512 fixed elements. Dynamic lowering
  must replace artificial tile boundaries as well as step,preserve real cache
  boundaries and scheduled reduction domains. Strip tiling does not remove
  skew-dependent reduction bounds. No new compiler patch required here.
- Details and pending steps:dinput/UNROLLING_AND_VECTOR_STRIPS.md.
- No dInput RVV,Spike or FPGA runs yet. Original36 scalar paired cases intact.

Earlier checkpoints below are historical.

## Latest checkpoint — 2026-10-26: private Pluto dInput validation COMPLETE

User explicitly authorized testing the private build after asking about the
compiler modification. Prior requested scope:skewed/non-skewed and flat
coalesced/overcomputed dInput, automatic2MiB/FP32 tiling, no unroll sweep yet.

- USER FOLLOW-UP TODO:documented patch in dinput/toolchain/PATCH_NOTES.md.
  Prepare and submit an upstream bondhugula/pluto PR in the future, after
  minimized reproducer/regression tests and full upstream checks. No PR/issue
  has been submitted; this is a recorded future task, not current publication.
- python3 dinput/paired.py completed36/36 PASS:2 schedule policies ×3 layouts
  (NCHW,NHWC,flat) ×2 current layers(conv1_2,conv2_2) ×N16/32/64. One dataset.
- 33,030,144 valid dInput elements checked across1344 sample executions.6 groups
  agree across all layouts/policies. All generated native code used UBSan/bounds
  with halt-on-error; no finding. Cache-model C++ bounds assertions also active.
- All12 skewed NCHW/NHWC generated C sources match stock outputs byte-for-byte.
  Full artifact/source hashes audited. Original12-case manifest unchanged.
- Evidence:dinput/paired/RESULTS.md,summary.json,tiles.csv,validation.json.
  Per-case input.c/out.c,commands,logs,checksums,hashes under paired/<policy>/.
- Paired study consistently uses private modified Pluto. Build/patch/provenance
  in dinput/toolchain/. Installed ~/pluto sources/objects/libs/binary untouched.
  Repair bounds band indices and strips zero polynomial leading coefficients;
  compiler-wide correctness/upstream acceptance are NOT claimed.
- Policies:skew=free scheduler;noskew=--identity --nodiamond-tile, intra-tile
  optimization retained. This changes scheduling policy, not only a skew switch.
- Actual automatic non-skew sizes identical across layers/N:
  NCHW n32,c18,h18,w512,k36;NHWC n32,h63,w63,c512,k126;
  flat n32,c256,t512,k512. r/s outside non-skew tiled band. Scalar42 placeholders
  are not tile dimensions. Raw input schedules preserve original coordinates.
- Flat mirrors old forward physical stream:t=h*(Q+2)+w; two garbage columns/row
  and2 trailing input guards. Extra MAC6.25%/12.5%; valid dX checked independently.
  No RVV compaction or performance claim.
- No RVV generation, unroll search, Spike/FPGA/SD/UART/JTAG activity in this phase.
  Native compile/validation seconds are not hardware timings. Runner exited0.
- Reproduce:python3 dinput/paired.py; successful cases are hash-cached. Upstream
  search results remain diagnostics/upstream_review/README.md (no exact issue/PR
  found;PR82 introduced model;latest file identical to installed).

Earlier checkpoints below are historical.

## Latest checkpoint — 2026-10-26: dInput automatic Pluto tiling COMPLETE

User left input stationary at its current stage and switched to dInput.
User specified cache2MB, implemented explicitly as2 MiB=2097152 bytes, FP32=4
bytes, batch N16/32/64. Asked to document steps and apply automatic tiling only.

- Later user questioned skewing/unroll difficulty. Two isolated conv1_2/N16
  NCHW/NHWC controls added --identity --nodiamond-tile to the same auto flags.
  Both polycc rc1 due internal Pluto memory corruption; not numeric failures.
  Primary12 PASS unchanged. Details/logs: dinput/diagnostics/no_skew/README.md.
  No non-skew auto result established; no Pluto source/binary patch, manual
  tiles, unroll search or hardware run performed. Do not recommend identity+auto
  as already working on these dInput sources without addressing this issue.
- dinput/README.md records the proposed later baseline/automatic/restricted-tiling
  comparison. Only the automatic stage was executed now. WORKLOG.md and
  events.jsonl record each actual command/step. No permission needed to read them.
- Scope:current conv1_2(C=K32,P=Q32) and conv2_2(C=K64,P=Q16), NCHW/NHWC.
  No other MiniVGG layers silently included.12 configurations completed.
- dinput/prepare.py runs actual polycc with --tile --determine-tile-size
  --cache-size=2097152 --data-element-size=4 --ufactor=1 --nounrolljam
  --pet --noparallel --debug. Free scheduler; no --identity, no --rar,
  no manual tile.sizes. The ufactor1 also avoids default8 tile-size rounding.
- True backward-data: I=padded dY, W_backward=original F with C/K transpose
  and3x3 spatial flip, O=dX initialized0; no bias. NHWC backward W is[r][s][k][c].
  Packing outside kernel. No backward activation/pooling/BN/dWeights/dBias.
- 12/12 native FP32 comparisons PASS against independent int64 scatter reference
  using original F indices; one dataset, all batches and borders checked,
  11,010,048 dX elements in448 sample executions;6 cross-layout pairs PASS.
- Original preprocessed and Pluto C, schedules, model tiles, logs, compiler and
  executable/source/tool hashes retained in dinput/pluto/<layout>_<layer>_n<N>/.
  dinput/manifest.json complete=true; dinput/RESULTS.md and tiles.csv summarize.
- Actual model choices same across both layers and batches within each layout:
  NCHW(n,c,h,w,k,2k+r,6k+2r+s)=(32,16,16,512,32,32,32);
  NHWC(n,h,w,c,k,2k+r,6k+2r+s)=(32,5,5,512,10,10,10).
  TN32 is fixed parallel-axis heuristic, not exact remaining-cache division.
  Effective TN16/32/32 for N16/32/64; vector coordinate512 is not VL512.
- User requested no unroll search now. No RVV generation, Spike, FPGA/SD/UART/JTAG
  work occurred. Do not claim these scalar preparations are performance results.
- At most2 heavy child processes shared with input_stationary/process.py,
  2GiB/process. Runner exited successfully; no active dInput work remains.

Earlier checkpoints below are historical.

## Latest checkpoint — 2026-10-26: Spike comparison COMPLETE; best-case scope only

User clarified: this is a test at the existing VLEN256/4096 only. Do not start
additional VLEN/architecture sweeps or top-six profiling without a new request.

- Layout interpretation agreed with user: C=K in both layers; B=C=K makes
  CB=KB=1, so NCHWc is physically NHWC, weights [R][S][C][K]. Label these
  cases NHWC (NCHWc, B=C=K), not distinct NHWC/NCHWc layouts. Dynamic
  strip-mining handles VLEN without smaller layout channel blocks solely for
  vector width. Keep layout blocking separate from register blocking, SIMD
  axis and IS/OS lifetimes. Details recorded in PRESENTATION_NOTES.md.
- Primary Spike study complete:9710 kernels ×2 VLEN =19420 records,
  19417 PASS,3 expected old fixed-VL NCHW SKIP at256,0 FAIL; all8138 new IS
  sources passed both VLENs, both conv1_2/conv2_2, one integer dataset.
- Best-case memory profiling complete:32 selected kernel/VLEN profiles,
  all numerical/reference/instret/histogram/actual-VL checks passed. Includes
  best generated, best proven input reuse when distinct, and best old OS
  (NCHW plus register-blocked/scheduled NCHWc). No top-six memory sweep.
- Main deliverable: input_stationary/spike/best_cases/RESULTS.md,
  measurements.csv and comparisons.csv; source selection/hashes in JSON.
- Best new NCHW and output-SIMD NCHWc converge to full OS lifetime, but no
  exact function-code/relocation match to old best kernels. Best input-SIMD
  NCHWc remains input reuse/partial output with strided W and ordered reduction.
- Original168 OS-converged sources all ufactor1. Separate matched reduction-tile
  controls show actualP4 unrolled OS lifetime too. Details under
  spike/matched_controls/RESULTS.md (12 baseline and8 transformed checks;
  14 dynamic memory profiles; controls never promoted to production images).
- Spike metric is retired instructions, NOT FPGA cycles. Dynamic loads/stores
  count scalar+vector instructions including stack; bytes use actualVL payload,
  NOT cache-line/AXI traffic. Separate scalar/vector breakdown retained.
- Primary report ignores diagnostic/subset ELFs, preserving frozen rankings.
- All9710 actual source SHA256 values reverified unchanged after profiling.
  No FPGA, SD, UART or JTAG run occurred. Main PID601914 has exited.
- Reproduce best profiles: python3 input_stationary/spike_best.py
  then python3 input_stationary/spike_best_report.py (exact cached ELFs/results).
- input_stationary/SPIKE_RESULTS.zip packages reports/raw logs/provenance.

The earlier progress checkpoints below are historical.

## Latest checkpoint — 2026-10-26: Spike study IN PROGRESS (explicitly authorized)

The user now requested actual Spike correctness and preliminary performance, plus
comparison with previous unrolled output-stationary kernels. Later they want
loads/stores for the best5–6 candidates and old counterparts. This supersedes
the older preparation-only/no-Spike scope below. FPGA/SD deployment is not part
of this request and has not happened.

- Main runner: `python3 input_stationary/spike.py --baselines --vlens 256 4096 --batch 24 --timeout 600`
  (log `input_stationary/spike_full.log`; original PID601914).
- Baselines run early in parallel through the same cached batch IDs:
  `python3 input_stationary/spike.py --only-baselines --vlens 256 4096 --batch 24 --timeout 600`
  (log `input_stationary/spike_baselines.log`; original PID614430).
- Both use global2 heavy slots and2GiB/process. Do not start duplicate full runs.
- Full inventory9710 =8138 IS +300 old NCHW +98 RB NCHWcdb +1174 scheduled NCHWcdb.
  Target19420 kernel/VLEN records. One dataset, independent exact reference.
- `python3 input_stationary/spike_report.py` refreshes status, CSVs, provisional
  `input_stationary/spike/RESULTS.md`. `status.json` is authoritative for completion.
- Metric is instret, NOT Ara cycles. Installed Spike maxVLEN4096.
- Original audited4972 FPGA kernel objects are reused unchanged;3166 source-only
  variants compile separately for Spike. Original FPGA artifacts remain intact.
- All794 new NCHW passed VLEN256. Initial24-source3-path/all-LMUL pilot passed
  bothVLENs (48checks). The full sweep is still running; do not claim finished.
-3 old fixed-VL NCHW kernels skipVLEN256; these are not PASS. No FAIL/trap so far.
-168 new sources converge to complete OS retention (8/104/56), allufactor1;
  examples and limitations in `spike/convergence_examples.md`. Larger unroll
  schedules currently retain partial outputs; do not infer all IS algorithms lose.
- Exact object bytes+symbolic relocations are checked separately from dataflow
  convergence. Only final reports can establish full-corpus exact-match counts.
- Original Spike was directly probed: histogram and commit logs unsupported.
  A full tracing rebuild was started, then deferred in `/tmp/conv-spike-trace-build`
  because it competed with current runs and triggered VSCode indexing. It is NOT
  running. Prefer fast upstream histogram-only rebuild:
  `python3 input_stationary/build_histogram_spike.py` (check its running process/log
  `spike_histogram_build.log` first). It recompiles only execute/processor with
  histogram enabled, reuses ABI-compatible instruction objects, pins original
  installed/build Spike hash. Output `spike/trace_bin/spike`. Commit logging stays
  off; histogram counts memory instructions, not vector byte traffic. Histogram-only validation passed48 exact instret/numerical pilot checks.
  `spike_vl` also passed48 pilot cases against source semantic vector traffic;
  `spike_memory.py` is ready for later top-six profiling with actual VL bytes.

## Latest checkpoint — 2026-10-25: input-stationary PREPARATION COMPLETE

The user requested both NCHWc vector-axis alternatives, plus NCHW IS, for conv1_2/conv2_2.
Preparation finished; NO FPGA/SD/UART/JTAG/Spike activity was performed in this task.
The user explicitly said to prepare these kernels first and run them later.

- Read `input_stationary/README.md`, `RESULTS.md`, `summary.json` and `WORKLOG.md` first.
- Three paths: `nchw/input_stationary/`, `nchwc/input_stationary/output_vector/`,
  `nchwc/input_stationary/input_vector/`. Each has a README, scalar spec, real Pluto
  outputs in grid/, final accepted kernels/, isolated bin/ and checks/.
- 3488 actual Pluto jobs, all successful; 27904 LMUL/mode attempts accounted for.
  Source pool8138 (NCHW794, NCHWc input4345, output2999), strict-source duplicates15510,
  NoFit4256, no parser/source-budget exclusions. Full finite grid is documented;
  do not claim all arbitrary independent unroll tuples were exhaustively searched.
- All8138 passed5 VLEN models128/256/512/1024/8192,2 integer datasets, exact elementwise
  comparison, exact MAC count, initialized-output/read and write-coverage assertions.
  40690 VLEN records; no numerical FAIL. Host compiler batch timeout was fixed by
  shared scalar RVV helpers; it was NOT a kernel or FPGA failure. Cache reuse
  reconstructs the exact original model/harness/flags/headers digest.
- 4972 kernels compiled into40 isolated FPGA images, NUM_DATA=1, no double instructions,
  stack0x5FF00000. Call-table names/function pointers/LMUL/AVL/modes verified from bytes.
  Zero direct flw/fsw(sp) kernel instructions in binary_audit.json (do not overstate
  this as proof that every possible scalar spill/address form is absent).
- 3166 sources retained/validated but not built: their larger LMUL increases VL on
  none of the six current bitstreams. Explicit NOT_BUILT_ALWAYS_SKIP inventory in
  fpga_exclusions.json; these are not numeric failures or missing measurements.
- `input_stationary/FPGA_INPUT_STATIONARY.zip` contains40 binaries and metadata;
  `catalog.json`, `image_tables.json`, md5sums.txt pin identities. Nothing deployed.
- Future hardware work: adapt the existing dose runner for IS image names/counts and
  actual stationarity classification, then stage SD only when the user asks to run.
  measurement_plan.json is OFFLINE: one dataset, NCHWc db, <=50 kernels/dose, ordinary
  60 s dose limit, six existing tags. First hardware bring-up should check ordered
  reduction/strided accesses and traps; host PASS is not FPGA performance evidence.
- Actual scheduling can converge to OS (168 fully retained-output source cases).
  Native semantic traffic and real unroll offsets are in CSVs; equal traffic does
  not prove equal code or cycles. The IS scope is reuse across output channels for
  a fixed filter tap, not one input load across every overlapping 3x3 window.
- 178 superseded generated files preserved in diagnostic_kernels; kernels/ matches
  the final manifest. Prior production measurements/binaries/plots are untouched.
  Presentation notes have a new preparation section with a checked IS/OS traffic example.

## PRESENTATION PLOTS COMPLETE — 2026-10-16

User requested plots in English for best kernel per architecture/layout,
scaling at fixed bytes/lanes, best unroll perLMUL. Completed for bothlayers.
Generator: python3 fpga/plot_presentation.py. Outputs fpga/results/plots/.
12mainfigures +7NCHWc per-B appendix, all PNG/PDF/SVG,2multipagePDFs(12+7pages),
READMEindex,36architecturewinnersCSV,109LMULwinnersCSV,36scalingcomparisonsCSV,
manifest input+generatorhashes, validation.json. Zip fpga/results/FPGA_PLOTS.zip.
Constant ratio explicitly VLEN/(8*lanes)=16,64,256vectorbytes/lane; pairs2Lto4L.
Bothretuned-best andfixed-shared-kernel scaling included. TwoNCHWc baselinewinners
becomeSKIP at4L; fixedplots use fastestsharedPASS kernel, flaggeddagger.
Plutolabels showtile/ufactor recipe, notmisrepresentedactualunrollcounts;
Glabels explicitfactors,NCHWc actualP/Qblock+B. MissingSKIP/timeout/unselectedlabels.
Numericminima/scalingvalidatedagainstsourceCSV,12+7PDFpageschecked,
Englishlabelsandartifacthasheschecked, representativefiguresvisuallyinspected;
close endpointlabels separated withleaders. No FPGAaccess/newmeasurements.
All requested work complete. Earlier checkpoints below are historical.

## COMPLETE — 2026-10-16 15:13 — NO ACTIVE RUNNERS

All authorized work completed. Latest user preference:onlyONEdataset for FPGA timing;
NCHWc future runs onlydb bydefault. Old collected2DSmeasurements retained truthfully.
Newclassicconv2_2:1200PASS across6tags,0FAIL,0newtimeout. V2048old2DS200rows;
remaining5tags new1DS1000rows, c1=-1 meansunmeasured, Markdown—.
Finalhardware18341 exited0; log fpga/logs/dose_sweep_conv2_2_one_dataset.log;
state fpga/logs/doses/20261016_145642_578265.json finished;22doses10sets.
BOARD_PARKED_AND_SD_UNMOUNTED confirmed. No activehardware/compilework.

Final audit --allow-timeouts exit0:35complete+29selected_complete+2partial=66sets,
3897PASS,0FAIL,441SKIP,32historicalconv1flatm8timeouts,406intentionalldexclusions.
No pending/errors. 4338latestrows;4776requestedcases reconciled with omissions/timeouts.
All13conv2flatm8loads PASSED on BOTH bigtags; prior32conv1timeouts not resolved.
Current NCHWcbiascopy:333PASS/437SKIP, all db covered,73ldPASScollectedbeforedb-onlysteering.
Before/afterbias333matchedPASS, median0.150% fewercycles; db baseline249/260wins,14.77%fewer.

Scheduled preparation68999 completed16bins2394kernels, mainFPGA1dataset;
allMD5catalogverified, host2DS128/8192proofpreserved. NOTdeployed/FPGA-run peruser.
Originaldse/nchw/nchwc harnesses now defaultFPGA1dataset, host2; no kernelcodechanges for this preference.
Activeconv2preparedcopies same. Per-tagacceptedoldV2048 hashes in
fpga/results/accepted_binary_versions.json and fpga/bin/versions/20261016_two_datasets/.

Finalreports regenerated:MEASUREMENTS_TO_DATE.md, latest/allCSVs, dose_audit.json,
TOP5_AND_COMPARISONS.md(36groups180rows), BIAS_COPY_COMPARISON.md, RESULTS.md,
BEST_CYCLES_BY_BITSTREAM PNG/PDF (visually checked). Final overview:
fpga/results/FINAL_SWEEP_20261016.md. Frozen200selectionchecksPASS, noSpike.
All earlier ACTIVE sections below are historical checkpoints, superseded by this block.

## Scheduler preparation updated to ONE DATASET (15:04)

nchwc/scheduled/build_one_dataset.log complete, exec68999 exit0. Catalog16bins2394kernels,
datasets1,fpga_runfalse,mainSHAandallMD5verified. No scheduledFPGAdeployment/run.
Original dse/main.c,nchw/main.c,nchwc/main.c now FPGA defaultNUM_DATA1,
host default2; storage2/outputunmeasuredc1=-1. Activeconv2copiesalso1.
Oldalreadymeasuredproductionbinsremainactualold2dataset versions, not rebuilt/rerun.
prepare.py main-copytransformation idempotent for newguardedmains.
Activeone-datasethardware18341 log/state below, currentlyV1024; allPASSsofar.

## ACTIVE one-dataset FPGA sweep

Deployment71801 completed all14MD5s verified. New hardware exec18341:
python3 fpga/run_doses.py --names flat_conv2_2_100 nchw_conv2_2_100
 --tags L4_V512 L2_V256 L2_V1024 L2_V4096 L4_V8192 --timeout60
Log fpga/logs/dose_sweep_conv2_2_one_dataset.log
State fpga/logs/doses/20261016_145642_578265.json
First50flatL4V512 passed, DATASETS1/c1=-1, app10s vsold16s(twoDS).
FINAL runner has no keep-mounted; must confirm BOARD_PARKED_AND_SD_UNMOUNTED.
Do not concurrently access UART. User now explicitly wants only1dataset for benchmarks.

## LATEST USER: ONLY ONE DATASET FROM NOW ON (2026-10-16 14:55)

User says run1dataset, cycle measurements redundant. Active classic runner1390851
was SIGINT stopped; finally reset/sync/unmount confirmed. Coordinator56212 exited254.
Preserved complete V2048conv2 Flat100+NCHW100 (2DS); oldL4V512Flat50dose preserved
historically but will rerun that set using newbinary for consistent per-dose identity.
New conv2classic main defaults NUM_DATA1 for FPGA,2 for host checks; output unused
cycles_data1=-1 and SEW header DATASETS=1. No copied/fabricated second timings.
Kernel sources unchanged; new100binaries rebuilt, noD, log build_one_dataset.log.
Host single-DS8192 check ALL200PASS, log check_one_dataset.log/host_validation_one_dataset.json.
Prior full2DS128/8192 proof preserved in host_validation.json.

Old2DSbinaries archived fpga/bin/versions/20261016_two_datasets/.
fpga/results/accepted_binary_versions.json accepts those exact hashes ONLY for
completed V2048sets, so no rerun there; audit verifies archivedELFs/tables/hashes.
exportlatest respects per-tag version; all historicalcaptures retained.
rank/export/audit/compare/make_results now support datasets1 with c1=-1,
Markdown displays —, rankusesc0; dataset1ranking excludes unmeasured rows.

ACTIVE deployment exec71801, log fpga/logs/deploy_conv2_2_one_dataset.log;
SD remounted safely after oldrunstop. Do NOT touch UART meanwhile.
Afterdeploycomplete run new100bothfamilies for ONLY remaining5tags
L4_V512 L2_V256 L2_V1024 L2_V4096 L4_V8192, normal60s/dose,20singleretry.
Use finalrun without keep-mounted, confirm reset/sync/unmount.
Suggested log fpga/logs/dose_sweep_conv2_2_one_dataset.log.
Normalnewclassicstateprevious fpga/logs/doses/20261016_144740_c164b9.json stopped.
RB NCHWc completed333PASS/437SKIP/406intentionalldomissions,0FAIL/newtimeout.
No NCHWc reruns needed. Scheduled16bins2394kernels preparation complete,notrun;
future actualscheduledFPGA benchmarks must also use1dataset (currentpreparedbins2).
Finalreports/audit66sets inclacceptedoldV2048; prior32conv1timeoutsseparate.

## NCHWc hardware phase DONE (2026-10-16)

RB9625 completed exit0, all42sets accounted:13 full ld/db captures already obtained,
29 db-only selected_complete sets. Current NCHWc770rows:333PASS,437VL-policySKIP,
0FAIL,0newtimeout;406intentionallyunmeasuredld. Baselinecomparison333matchedPASS.
Old32conv1flatm8timeouts remain separate. Auditcurrently12pending = newconv2classic only.
Coordinator56212 now deploying new100, log fpga/logs/deploy_conv2_2_100.log;
then will run flat_conv2_2_100/nchw_conv2_2_100 all6tags, log fpga/logs/dose_sweep_conv2_2_100.log,
then reset/sync/unmount. No concurrent UART commands.
Scheduled75847 preparation fullydone:16bins2394kernels, NOTdeployed/FPGA-run.

## Preparation completed 2026-10-16

Scheduled NCHWc build75847 completed exit0:16 isolated binaries,2394 kernels,
all MD5s/catalog verified. They remain NOT deployed / NOT FPGA run.
conv2_2 hostcheck+build12075 completed exit0, bothfamilies100PASS at128/8192,twoDS.
Coordinator56212 waits RB9625 then deploys/runs new100 automatically (serialized UART).
New Flat conv2 at historical m8/load-timeout bitstreams will first test one m8/load
kernel with20s bounded dose. If PASS, group remaining normally; if timeout, every
other sibling individually20s. Never skip requested kernels.

## CURRENT CHECKPOINT 2026-10-16 14:33

Latest user: run only NCHWc double buffering if usually faster. Baseline249/260 db wins,
median14.77% fewer cycles, evidence fpga/results/nchwc_ld_db_matched.csv.
ACTIVE RB sweep exec9625, state fpga/logs/doses/20261016_142533_0f54b7.json,
log fpga/logs/dose_sweep_bias_copy_db_20261016.log, --nchwc-modes db --keep-mounted.
Old80559 interrupted after13 complete sets. Existing current-MD5 ld preserved.
Future ld intentionally omitted, recorded policy_excluded_kernels in partial ledgers;
audit accepts selected_complete, distinct from timeout/SKIP. No new scheduled kernels on FPGA.

conv2_2 100Flat+100NCHW ALL hostPASS twoDS,V128/8192. Binaries BUILT,noD,
flat MD5 759c627da0376ba693362a95641265f9, nchw1de9e484b871e918b7cd649623ee0a23.
Fixed transferred NCHW partial C32 tile bias reset bug via exact C64*3*3 term coverage,
with conservative requirement no external reduction-bound dependencies; unknown/partial
regions preserve partial O. exact_sum.py in new NCHW folder; original conv1 untouched.
Host -O0 avoids GCC giant scalarized kernels O1 timeout, strict FP unchanged.
Build requires matching host validation hashes for both VLENs.

ACTIVE coordinator (see latest tool session): waits first RB state finished (no UART meanwhile),
then deploy fpga/deploy_uart_jtag.py (now includes new100 and14manifest hashes),
log fpga/logs/deploy_conv2_2_100.log; then run100bothfamilies all6tags60snormal/20sretry,
log fpga/logs/dose_sweep_conv2_2_100.log. That FINAL runner MUST unmount SD in finally.
Do NOT run another hardware command while any runner/deploy active.

ACTIVE CPU build exec75847: python3 nchwc/scheduled/build.py,
log nchwc/scheduled/build.log, 2394 kernels16isolatedbins, only2workers2GiB.
Those scheduled kernels remain preparation only, NOT deploy/FPGA run.

Reporting code updated: export suppress100/200 and excludes stale binary MD5 from latest;
partial current-MD5 doses promoted (old captures retained in all CSV).
audit accepts intentional ld exclusions, coverage66sets; plot36groups/bothlayers3dataflows;
compare bothlayers; fpga/compare_bias_copy.py writes matched old/newCSV+MD.
At final rerun export,audit --allow-timeouts,compare,compare_bias_copy,make_results,plot;
verify no pending/errors/numericFAIL, separate policy exclusions/timeouts; update notes.
Prior32conv1flatm8 timeouts remain. User explicitly requested individually attempt all,
so newconv2m8 also attempt all; do not skip class unless user changes instruction.

## LATEST ACTIVE — user authorized RB bias reruns + conv2_2 Flat/NCHW100

User now requests: fix bias in old register-blocked NCHWc kernels and rerun;
transfer the best100 Flat and best100 NCHW conv1_2 configs to conv2_2 and run.
User explicitly chose transfer, not initial200conv2 sweep. Board reconnected.
New scheduled NCHWc2394 preparation remains separate; do NOT run those on
FPGA without further authorization (prior user said prepare first, run later).

RB bias fix completed: nchwc/pluto2rvv.py emits one bias vector load per distinct
kb, then vmv.v.v copies. All196 generated sources compared to snapshot: only
bias-load/copy instructions changed; tables/all other code identical. Snapshot:
fpga/static_audit/20261016_140651_nchwc_before_bias_copy/ (sources+old7ELFs/bins).
Old measurements saved: fpga/results/bias_copy_baseline_20261016.csv (1176rows).
All196 RB kernels passed two datasets, host VLEN128/8192, all LMULs, log
fpga/check_nchwc_bias_copy.log. Shared scalarize now supports vmv.v.v.
7 RB binaries built successfully, no D; MD5s new. UART/JTAG deploy succeeded
(log fpga/logs/deploy_bias_copy_retry.log); all12productionSDhashes matched.
Initial transfer failed before memory writes because JTAG numbering changed;
fixed deploy/run_doses to select target by exact PSU name, never halt ARM.
New screen uses CP2108 ttyUSB1, FT232H ttyUSB0, logfile flush1. GPIO412 reset
exported/held1; /tmp/conv_memread bootstrapped. LinuxRAM staging validated.

ACTIVE HARDWARE exec80559:
python3 fpga/run_doses.py --names <all7 nchwc_conv...> --timeout60 --keep-mounted
Log fpga/logs/dose_sweep_bias_copy_20261016.log
State fpga/logs/doses/20261016_141438_dc1114.json
42 sets across6tags, startsL4_V2048. Several sets alreadyPASS/SKIP,noFAIL.
--keep-mounted intentional between phases; FINAL measurement phase MUST unmount.
Do not touch UART while runner active. Host file reads/compiles safe.
First B32p2q8m1db atL4V2048: new1846100/1847239 vs old1849999/1851156 (~0.21%).
Do not claim bias explains historical large slowdown; preserve before/after data.

conv2_2 Flat/NCHW100: new isolated fpga/layers/conv2_2/{flat,nchw}/.
Selection via select_transfer.py: balanced round-robin of six bitstream ranks,
mean of two datasets. Exact100 each, Flat83Pluto17script (13m8loads), NCHW45Pluto55script.
All selected recipes freshly preprocessed C=K64,P=Q16 and rerun through Pluto
with original schedule flags/tiles, not patched old loops. All scalar checksums
passed (-1477). Five huge NCHW raw outputs exhausted2GiB GCC/Clang; exact existing
NCHW load_pluto/simplify AST removed provably unreachable bodies (10MB->20KB),
then scalar checksums passed. Original raw/source+logs+transformationSHA preserved.
Generated100Flat+100NCHW RVV kernels successfully. Copies of tools in family
folders have newextents64/64/16/16, FlatSTREAM288,NCHWROW16. NCHWwhole-row
load_pluto dynamic restriction relaxed; existing wrapper correctly emits dynamic
strips even if full Q=16. Native validation will check this.

ACTIVE HOST check exec (see latest tool result/session):
python3 fpga/layers/conv2_2/check.py > fpga/layers/conv2_2/check.log 2>&1
Then build: bash fpga/build_fpga.sh flat_conv2_2_100 nchw_conv2_2_100
(build script supports new targets; current runtime/linker/2workers2GiB/noD).
run_batch.NAMES now11includes2new100; run_doses.image_info parses100 suffix,
validation fixture strips any numericselection suffix. Future finalaudit66sets.
Do not deploynew100 while RB runner active. Once RB42finishes, keepmounted,
update deploy_uart_jtag.py to include2new100 names and verify14(not hardcoded12),
then deploy and run_doses.py --names flat_conv2_2_100 nchw_conv2_2_100 --timeout60
without --keep-mounted. All remaining m8suspects individually bounded as before.
Prior32conv1timeouts remain, preserve evidence. conv2smallerAVLmaydiffer, testall.

Scheduled2394 kernels ALL passed host128/8192,twoDS (4788kernel/VLENchecks),
log nchwc/scheduled/check_final.log, host_validation.json. Their16isolatedFPGA
bins still need build via nchwc/scheduled/build.py, after currentCPUphases
(do not exceed2compilers). They remain NOT deployed/NOT run onFPGA.

FINAL reporting: update export_all_measurements.py suppression/labels for_100
(currentonly_200), plot_measurements.py to36groups includingFlat/NCHWconv2, rerun
export,audit --allow-timeouts, compare, make_results,plot. Need before/after bias
comparisonCSV/MD from baseline1176 to currentmatchingkernelrows; bothdatasets,
actual ratios,no unsupportedcausalclaims. Verify66requestedsets accounted,
no pending, numericFAIL/timeouts separate, SD unmounted, checkpointsupdated.
No Spike. Older history below.

## LATEST — scheduler sweep done; final RVV regeneration with bias optimization

User's latest steering: bias vector loads may add unfair cost vs vfmv. Explained
channel-axis distinction: Flat/NCHW broadcast one channel's bias; NCHWc needs
different biases per lane. Scalar bias loads also exist for f-constraint inputs.
Old measured kernels are untouched. Optimize only new scheduled version:
- Prove full reduction coordinates for each output (exact unique cb/r/s/cc set).
- If proven, start sums directly from bias, avoiding initial O store/reload.
- Same bias[kb] loaded once per region, copied with vmv.v.v to other sums.
- If any region is partial/unprovable, keep bias initialization pass and partial O.
- check.py now scalarizes vmv.v.v, compiles strict -O1, runs every kernel at
  host VLEN 128 AND 8192 (two datasets, all LMULs), reports host_validation.json.

prepare session 93340 FINISHED exit0: 1083 grid runs + 7 baselines, ALL scalar
checksums OK. First outdated generation reported3010 kernels; this is provisional.
CURRENT session18821:
python3 nchwc/scheduled/prepare.py --generate-only > nchwc/scheduled/vectorize_final.log 2>&1
It reloads all vectorizer fixes/bias optimization; wait until complete before
native checks (it cleans/rewrites new kernels). Then run check.py to completion,
fix genuine failures, then build.py. Do not compile other phases simultaneously;
2 compiler workers/2 GiB each. build.py requires full native-validation identity
and creates <=200-kernel images in nchwc/scheduled/bin (isolated from fpga/bin).
No hardware actions authorized: user said prepare first, run later. No Spike.

Unit checks passed: exact full reduction accepted, missing/duplicate terms
rejected; B32 baseline emits direct bias without separate bias pass; affine
negative-bound checks preserve zero-trip for-loop initializer for cleanup.
PRESENTATION_NOTES.md now explains bias vector semantics and avoids attributing
old slowdown to bias without measurement. README.md documents exact grid.

Previous host pilot failed before running (host_v declaration) and is historical;
fixed vectorizer uses separate size_t line recognized by scalarize(). Final
checker uses checks/<group>/, different from failed pilot *_v128 directory.
Flat/NCHW conv2_2 extension remains outstanding (earlier request); latest work
is NCHWc preparation. No need to ask for authorization to finish preparations.

Historical checkpoints below.

## ACTIVE — NCHWc scheduler/unroll preparation, no FPGA runs authorized yet

User requested removal of manual NCHWc spatial register blocking and a Pluto
scheduler/unroll sweep like Flat/NCHW. User explicitly clarified: prepare first,
DO NOT run on FPGA; later measurements will be requested separately.
User approved full ufactor range 1..32 and 1..64 for B64.
New isolated tree: nchwc/scheduled/, source conv_nchwc.c (no RBP/RBQ/p/q blocks).
Bias initialization outside SCoP (inside timed kernel) is necessary here:
two-statement pilot unrolled bias only, not convolution. Scheduler enabled,
no --identity. New vectorizer does NOT unroll spatial loops manually.
Grid: 1083 Pluto jobs + 7 baselines, tile switches kb/oj/oi/cc, documented
in nchwc/scheduled/README.md. >31-output full blocks recorded as exclusions.
All LMUL 1/2/4/8, ld/db, retaining fitting versions; no old max-occupancy filter.

RUNNING exec session 93340:
python3 nchwc/scheduled/prepare.py > nchwc/scheduled/prepare.log 2>&1
About 250/1083 jobs complete, scalar checksums so far all OK. Two workers,
2 GiB each. Do NOT launch another compiler phase concurrently.
After it finishes, MUST run --generate-only to reload vectorizer fixes made
while the preparation process was running (native model declaration and
proven-dead-loop initializer preservation). Then run check.py (default VLEN
128 and 8192, every kernel/LMUL, two datasets), fix any semantic issues and
build.py. Builds isolated bin/ batches <=200, does not touch production bins.
No deployment, no programming, no board runs, no Spike. Board absent earlier.
A preliminary host check failed before executing due to missing host_v array
in scalarized declarations; vectorizer declaration fixed, regenerate required.
All host fixtures stay outside fpga/results/ and are never FPGA measurements.

Earlier Flat/NCHW conv2_2 addition request is still outstanding; no generated
implementations of that extension exist yet. Current user steering prioritizes
NCHWc preparation. Existing measured production kernels and reports preserved.
Historical checkpoints below.

## COMPLETED — exhaustive FPGA dose sweep, 2026-10-16 13:05:49 +03:00

This checkpoint supersedes the historical ACTIVE checkpoints below. No runner is active.
All six bitstreams and all 54 selected binary sets were fully accounted for:
3576 requested variants = 2884 PASS + 660 policy SKIP + 32 individual timeouts;
0 numeric FAIL, 0 pending, 0 audit errors. Each PASS covers both datasets.
52 sets are complete canonical aggregates; 2 flat sets are fully attempted partial
sets (184 PASS + 16 timeouts each), L2_V4096 and L4_V8192. All 32 timeouts
are flat m8/loads, individually tested with 20-second limits and reprogramming.
User explicitly chose every remaining suspect one-by-one; none was skipped.
No production kernel sources or binaries were changed to work around hangs.

Final runner session 91046 has ended, expected exit 1 for the timeouts,
finished=2026-10-16T13:05:49+03:00, no error. Log confirms
BOARD_PARKED_AND_SD_UNMOUNTED; core reset asserted and SD sync/unmount verified.
Do not remount or rerun measurements unless further work is requested.
State: fpga/logs/doses/20261016_122701_73cb98.json
Log: fpga/logs/dose_sweep_flat_final_20261016.log

Final regenerated artifacts:
- fpga/results/MEASUREMENTS_TO_DATE.md
- fpga/results/latest_kernel_measurements.csv (3544 unique real PASS/SKIP rows)
- fpga/results/kernel_timeouts.csv (32; no fabricated cycle values)
- fpga/results/dose_coverage.csv and dose_audit.json
- fpga/results/TOP5_AND_COMPARISONS.md (24 groups, 120 Top-5 rows)
- fpga/results/BEST_CYCLES_BY_BITSTREAM.png and .pdf
- RESULTS.md
Validation: audit_dose_results.py --allow-timeouts passed; no pending sets;
all hashes/raw captures/patch readbacks verified, source selection check passed.
VSET-only diagnostic was legal on both large tags (80 cases); root cause of
production m8/loads timeouts remains unproven. Spike was not executed.

Historical checkpoints follow for provenance; active-process descriptions are stale.

## User decision, 2026-10-16: finish EVERY remaining individual suspect

The async time-budget clarification was answered explicitly:
"Συνέχισε όλες μία-μία". Continue every remaining suspect kernel individually
with the existing 20-second limit. Do not skip untested members of a failing
LMUL/load class. Healthy variants stay grouped; previous valid doses and
already-proven single timeouts are preserved. Do not ask again about this.
Active final phase remains exec session 91046, state
fpga/logs/doses/20261016_122701_73cb98.json, log
fpga/logs/dose_sweep_flat_final_20261016.log. At L4/V8192, first three flat
load profiles m1/m2/m4 passed; the following group including m8 timed out
and is being isolated. VSET-only diagnostics were legal on both large tags.
Final cleanup must sync/unmount SD, then export/audit including partial
coverage and timeout evidence without fabricated cycles.

## FINAL FLAT PHASE ACTIVE — latest checkpoint

Previous resumed session 22213 completed successfully. All NCHW and NCHWc
sets across six bitstreams are complete: 52 canonical sets overall, numeric
FAIL=0. SD remains mounted intentionally between phases.

CURRENT: unified exec session 91046, log fpga/logs/dose_sweep_flat_final_20261016.log
State: fpga/logs/doses/20261016_122701_73cb98.json
Command: run_doses.py --tags L4_V8192 L2_V4096 --names flat_conv1_2_200 --timeout 60
Default cleanup will reset/sync/unmount at the end, even if exit status 1
reports confirmed individual timeouts. Do not mistake that for a host crash;
inspect state finished/error and the cleanup marker.

VSET-only diagnostic built/deployed outside production bin set and run on
L2_V4096 and L4_V8192. Both completed; all 80 e32 cases have legal VL values.
L2/V4096 m8 AVL1088 returns1024; L4/V8192 m8 AVL1088 returns1088.
This does NOT establish the cause of the hanging production m8 vector ops.
Artifacts fpga/diagnostics/vsetvl_20261016/. No vector loads/FMA in this test.
Production binaries, code addresses, LMUL and VL requests remain unchanged.

Runner resume/adaptive-host checks passed using actual saved data and
isolated /tmp fixtures: disjoint source reuse, no fake full result for partial
coverage, exact original cycles/order after noncontiguous scheduling.

At final completion: export_all_measurements.py; audit_dose_results.py
--allow-timeouts (requires pending=0 and proven evidence for all partial
kernels); compare_measurements.py; make_results.py; plot_measurements.py.
Audit CSV distinguishes complete/partial/pending, and kernel_timeouts.csv
contains named single-kernel evidence. Latest CSV/Top5/plot explicitly label
dose_partial where original kernels remain unmeasured. Plots mark these *.
Never claim all kernels PASS if there are timeouts. No fabricated cycles.
Update this checkpoint to finished and confirm final SD unmount.

## ACTIVE RESUMED SWEEP — supersedes the older active-sweep note below

The first four tags completed: L4_V2048 (470 PASS/126 SKIP), L4_V512
(499/97), L2_V256 (529/67), L2_V1024 (478/118); zero numeric FAIL.
L2_V4096 flat hit timeouts even in groups. Isolated individual hangs:
p_id_k1_c1_u2_m8_ld and p_id_k1_c2_u2_m8_ld (20-second single-kernel limits).
Adjacent m1/m2/m4 profiles pass. Do not label these timeouts as numeric FAIL
or assign them invented cycles. No definitive hardware root cause yet.

Original session 3022 / state 20261016_110110_6ceef5 was deliberately stopped
with SIGINT at a reset-held programming boundary to avoid repeated mixed-group
timeouts. Cleanup confirmed BOARD_PARKED_AND_SD_UNMOUNTED. Board check then
remounted SD and all 12 MD5s passed. The interrupted Vivado process is gone;
its partial program was followed by a fresh normal programming.

CURRENT RUN: unified exec session 22213; log fpga/logs/dose_sweep_remaining_20261016.log
State: fpga/logs/doses/20261016_120313_a78f9e.json
Command: run_doses.py --tags L2_V4096 L4_V8192 --names nchw_conv1_2_200 plus
all seven NCHWc binaries --timeout 60 --keep-mounted.
After it completes, SD intentionally stays mounted for the final flat phase.
NEXT: run_doses.py --tags L2_V4096 L4_V8192 --names flat_conv1_2_200 --timeout 60
(without --keep-mounted, so final cleanup syncs/unmounts).

The runner now reuses complete disjoint MD5-verified historical doses from
all sessions and preserves confirmed single-kernel timeouts. Those timeouts
identify suspect (LMUL, load/slide) scheduling classes: remaining variants
in that class are still individually attempted, not silently skipped.
Healthy variants are grouped together. Every production instruction, kernel
address and dataset remains unchanged. Aggregate rows are restored to the
original table order regardless of scheduling. No source/kernel/VL cap fix.

If a binary has any unmeasured timeout profiles, no fake complete canonical
result is emitted. results/partial/<tag>_<binary>.json records successful raw
dose paths, missing single-kernel evidence, and whether every requested
kernel was attempted. The exporter now promotes valid raw rows as
measurement_kind=dose_partial when no complete aggregate exists. They are
MD5 matched to the current binary and deduplicated by kernel; no synthetic
cycles. Comparisons and plots label partial coverage. audit_dose_results.py
reports complete/partial/pending sets and per-kernel timeout counts.

Final checks must distinguish numeric FAIL=0 from actual kernel timeouts.
The old 54/54 complete-set expectation may be impossible for the provided
large-VLEN hardware profiles; run every requested variant within bounds,
report timed-out names and preserve all valid measurements. Finish remaining
healthy measurements, then all outstanding flat attempts; do not abandon
those when the first bad profile appears. Keep updates <=60 s apart.

## Active FPGA sweep, 2026-10-16 11:01 Europe/Athens — read first

User explicitly authorized all remaining measurements, then required running
in small doses to avoid the earlier whole-suite stalls. Do not ask again for
permission to program PL, patch the bounded call tables or collect results.

RUNNING: `python3 fpga/run_doses.py --timeout 60`, unified exec session 3022.
Log: fpga/logs/dose_sweep_20261016.log.
State: fpga/logs/doses/20261016_110110_6ceef5.json (updated per dose).
Order: L4_V2048, L4_V512, L2_V256, L2_V1024, L2_V4096, L4_V8192.
Nine binaries per tag: 200 flat + 200 NCHW, 7 NCHWc binaries with 28 entries
(eligible LMUL subset depends on VLEN). Four 50-kernel doses for each flat/
NCHW binary, one dose per NCHWc binary: 90 nominal doses across six tags.
One pilot already completed and will be skipped automatically by MD5.

Production instruction images, function addresses and kernel C are unchanged.
Each dose freshly programs PL, loads/MD5-checks the production binary, patches
only table entries/counts in DDR while reset=1, then JTAG-reads every patch
back before release. Timeout doses are bisected; an irrecoverable single
kernel is recorded as missing, not as a fabricated FAIL/cycle measurement.
Raw results and patches: fpga/results/doses/<session>/; logs/doses_validation/
holds parser fixtures outside the results scanner. Complete disjoint doses
are aggregated in the canonical fpga/results/<tag>_<binary>.txt/.json with
MEASUREMENT_MODE=doses, explicit provenance and original per-kernel cycles.
The exporter labels these dose_aggregate, raw doses as dose. They are not
claimed as a successful uninterrupted whole-suite execution.

SD is IN THE BOARD and currently MOUNTED. USB CP2108 ttyUSB0 and FT232H both
present. Screen board is active. The runner resets the core after each dose
and syncs/unmounts SD in its final cleanup. Do not leave the card mounted at
the end, and do not run a second hardware operation concurrently with it.
When the active runner finishes or fails, inspect state/log before recovery.

All 9 new binaries deployed through PSU JTAG staging at 0x4e000000, outside
Linux RAM, then copied read-only via fpga/memread.c (tiny static AArch64 ELF)
and MD5-verified on SD. Old SD binaries/ELFs were archived under
/mnt/sd/conv/archive/20261016_105622/. All 12 binary MD5s in md5sums.txt match.
Deployment log: fpga/logs/deploy_current.log; deployment manifest under
fpga/logs/deploy/20261016_105622/manifest.json. New target ELFs remain on host.
Transfer helper /tmp/conv_memread is ephemeral. BusyBox has NO base64; screen
stuff consumes backslash escapes and silently drops oversized commands.
The deploy script doubles octal escapes and keeps commands <=500 chars.
Serial state recovered with stty sane. Do not retry old broken bootstrap.

Pilot new nchwc_conv1_2_B32 on L4_V2048: 10 PASS, 0 FAIL, 18 expected SKIP,
reference ok, 9 seconds app polling, ~40.66 seconds including programming.
Saved canonical result/JSON. Pilot runner omitted import sys at fetch (now
fixed); actual hardware result was recovered intact from SD and validated.
Pilot state fpga/logs/doses/20261016_105838_8f3e25.json records the recovery.

User ETA last given: about 75–100 further minutes, contingent on normal runs.
Continue monitoring and give concise progress updates <=60 seconds apart.
At completion regenerate export_all_measurements.py, compare_measurements.py
and make_results.py; verify all 54 canonical sets have current binary MD5,
correct expected tables and all tag coverage, then report PASS/FAIL/SKIP and
any missing/timeouts plus comparisons. No Spike, fp32 only. No agents.

# FPGA status update — read first

## Current NCHWc LMUL expansion and register pruning, 2026-10-16

User explicitly requested LMUL 1/2/4/8 with spatial unroll, skipping larger
LMULs when they no longer increase VL for the vectorized channel block B.
Generator now accepts register usage <=32 rather than requiring exactly 32.
User subsequently requested removal of low-register-use variants. Keep only
the maximum feasible occupancy per (layer, B, LMUL, ld/db mode), retaining
tied spatial orientations. All seven groups now have 28 kernels: m1=10,
m2=8, m4=6, m8=4 (196 total). Removed 280 generated implementations. Retained
sources are unchanged. Current maxima are m1=17/18, m2=18/20, m4=20/24,
m8=24/32 registers (ld/db). These are maxima among existing divisor blocks;
near-full small-LMUL blocks need new shapes and boundary handling, outside
the scope of the deletion request. Selection: nchwc/kernels/selection.csv.
The original 14 kernel sources are unchanged; no new Pluto run or loop-order
change. Runtime main.c keeps m1 and larger LMULs only while the preceding
smaller LMUL has VLMAX < B; redundant variants print SKIP 0 0.
Printed utilization is VL/VLMAX, not measured ALU/FPU utilization.
See `nchwc/LMUL_POLICY.md` for active counts, validation and deployment status.
Archive: `fpga/static_audit/20261016_101950_nchwc_before_lmul/`.
Before pruning: compressed archive in
`fpga/static_audit/20261016_103139_nchwc_before_register_pruning/`.
Flat/NCHW remain frozen at 200 each. The 414-kernel count and old suite ETA
below are historical and do not describe the expanded NCHWc set.
No new FPGA run or SD transfer occurred for this expansion.

## Frozen reduced measurement sets, 2026-10-16

User explicitly requested approximately 200 kernels for BOTH flat and NCHW.
Implemented exactly 200 each: flat 169 Pluto + 31 script; NCHW 98 Pluto +
102 script. All measured top20 per VLEN/dataset, origin/LMUL/mode champions,
regression and small-VLEN controls retained as complete variant families.
Canonical selection, exclusions, source hashes, rationale and time estimates:
`fpga/selections/README.md`, `flat_200/`, `nchw_200/`.
Input is frozen in `fpga/selections/input_fpga_20261016.csv`; do not silently
reselect when new results arrive. Validate using select_measurements.py --check.

New binaries built and verified: flat_conv1_2_200.fpga.bin MD5
be13d89f578102e035002d14aeebb18a; nchw_conv1_2_200.fpga.bin MD5
84223bfbe34a7fd7aa3b32270489a7e2. All 400 kernel object text sections match
the original full-build objects byte for byte. No D instructions. Linker,
datatype, tiling, LMUL and production kernel sources unchanged.
Build and batch defaults now use _200 targets; explicit full names remain
available. Per bitstream: 1400 -> 414 selected variants (200+200+14 NCHWc).
Reduced-result parsing checks counts and prefers a completed reduced run
for current rankings, while preserving full/history captures.

NO NEW FPGA RUN or SD transfer occurred. The SD must receive both new bins
and the updated md5sums.txt before those default runs. Full original binaries
remain untouched. Root cause of the combined full-run stall is still unknown;
pruning is a measurement-time choice, not a demonstrated fix.

## Saved status after session interruption, 2026-10-16

No FPGA test process or screen session is running on the host. Neither the
CP2108 console nor FT232H JTAG USB device is currently detected. The board's
current reset/mount state cannot be checked until it is reconnected. The last
trace wrapper asserted core reset before returning; SD unmount after that
last trace was NOT confirmed before the session closed.

All measurements were saved before closure:
- `fpga/results/MEASUREMENTS_TO_DATE.md`: full readable report.
- `fpga/results/all_run_measurements.csv`: 32 distinct named capture contents.
- `fpga/results/all_kernel_measurements.csv`: 3294 kernel rows, including history.
- `fpga/results/latest_kernel_measurements.csv`: 1868 distinct latest kernel
  rows: 1400 from completed full L4_V2048 runs, 468 V512 diagnostic group rows.
Both datasets' cycles, result status, source paths and available hashes are
included. Identical copies are grouped by named output plus content MD5.
The 1868 latest rows were rechecked as unique by bitstream/family/layer/name
and all PASS. The report does not mix trace cycles with benchmark cycles.

L4_V512 findings:
- Small diagnostic completed in 7 s: 117 cases, zero wrong elements.
- Original flat instruction image with DDR table selection: all 468 distinct
  kernels PASS on both datasets in five non-overlapping runs: Pluto 0..127
  (43 s), 128..255 (48 s), 256..325 (33 s), 326..396 (34 s), generated 0..70
  (33 s). Manifest: `fpga/logs/probes/L4_V512_flat_group_validation.json`.
- The original full flat run had no completion after 601 s and was deliberately
  interrupted. No completed full V512 flat suite, NCHW suite, or NCHWc
  convolution runs exist yet. The 141-kernel/60 s timeout alone is not evidence
  of a bad kernel: both halves subsequently passed (33 and 34 s).
- `fpga/trace_flat.py` preserves original kernel code/addresses but redirects
  call-table pointers through scalar trampolines in unused DDR. Per-call LLC
  flush publishes progress; it changes cache state and timing. A first-kernel
  test passed. The full trace stalled with published kernel index 84
  (`p_id_k1_c1_u4_m1_ld`) and call counter 90. These counters do not match the
  expected first-dataset sequence and must be investigated; do not treat this
  as proof that kernel 84 caused the original hang. That kernel passed in the
  first-128 group. The watchdog wrote operator abort marker 0xAB0A0003 after
  about 30 s without progress; this is NOT a kernel FAIL count.
  Artifacts: `nchwc/out_of_plan/flat_trace_20261015/L4_V512_flat_trace/`.

Source/check changes:
- `fpga/probe_flat.py`: bounded table-count/slice diagnostics. Board BusyBox dd
  lacked required support and /dev/mem writes failed before execution; slices
  now use PSU JTAG with every copied byte read back and compared. Production
  SD binaries, datatype, tiling, LMUL and linker are unchanged.
- `fpga/fetch_results.py`: fixed early completion detection when wrapped UART
  command echo put DONE on its own line before the payload. It now requires
  the whole payload/end/hash/done frame. Offline regression passed with an
  echoed premature DONE and a real saved payload; output MD5 still verified.
- All 468 generated flat scalar loop nests terminate with positive modeled VL
  at VLEN 256/512/2048 (not a hardware test or arithmetic validation):
  `fpga/host_checks/control_20261015_190843/`.
- `fpga/export_all_measurements.py` regenerates the comprehensive report/CSVs.

Root cause of the combined-run stall is NOT established or fixed. Next work:
reconnect/check board without starting a blind long batch, validate tracing
counter consistency, and distinguish tracing/LLC effects from the original
combined-run failure. Preserve all results and sync/unmount SD after use.

## FPGA retry outcome, 2026-10-15 18:31 Europe/Athens

The full six-bitstream sweep is STOPPED, not running. Its first run,
L2_V256 flat_conv1_2, was interrupted after 1047 s without completion.
Original record: `fpga/logs/batches/20261015_180552_253957.json`.
The explicit user-requested retry reprogrammed PL with L2_V256, verified
binary MD5 `01404dbad5532f3d67e57755460df1e7`, and imposed a 120 s limit.
It again did not complete: sentinel `0xDEADDEAD`, console length 0.
The board script timed out at 120 s and asserted reset; GPIO412=1 was
independently confirmed. The trap fields do not contain the valid trap
marker, so this does not establish a hardware trap or a kernel FAIL.
Diagnostics were fetched with verified MD5; SD sync/unmount confirmed.
Retry record: `fpga/logs/batches/20261015_1827_retry120.json`.
PL reprogramming alone did not resolve the symptom. Diagnose L2_V256
startup/progress before restarting the long sweep; 53 batch runs were not
started. The initial 1.5–2 hour estimate is no longer established.

The new L4_V2048 pilot remains clean: flat 468 PASS / 0 FAIL (102 s),
new NCHWc conv1_2 B16 2 PASS / 0 FAIL (7 s), conv2_2 B16 2 PASS / 0 FAIL
(6 s), expanded diagnostic 144/144 cases / zero wrong elements (8 s).
Earlier NCHW 918/918 PASS (277 s) uses the unchanged current binary.
These validate the pilot builds without isolating the causal effect of
the NCHWc memory clobbers from other build/layout changes.

---

# Συνέχεια FPGA convolution — κατάσταση 2026-10-15, 17:56 Europe/Athens

Δούλεψε στο `/home/stavros/pluto_work/conv/`, απάντα στα ελληνικά.
Διάβασε πρώτα `PLAN.md` (ειδικά το FPGA status), `run_in_Fpga.md`,
`fpga/run_board.sh`, `fpga/conv_run.sh`, `fpga/build_fpga.sh` και τις μνήμες
στο `/home/stavros/.claude/projects/-home-stavros-pluto-work-conv/memory/`.

## Σταθεροί κανόνες

- Όχι Spike. Μόνο fp32· fp16 όταν ζητηθεί.
- Το πολύ δύο βαριές δουλειές παράλληλα, όριο μνήμης ανά process.
- Bugs μόνο: όχι αλλαγή datatype, tiling, LMUL ή σχεδίου των kernels.
- Bias στους vector registers, χωρίς περιττό store/load.
- Ο linker μένει στο `fpga/link.fpga.ld`, stack `0x5FF00000`.
- Κανένα binary με εντολές double (RVD=0). Το build τις ελέγχει.
- Καταγραφή κάθε polycc στο `PLUTO_COMMANDS.md`. Δεν χρειάζεται νέο Pluto run τώρα.
- Πειράματα εκτός πλάνου στο `nchwc/out_of_plan/`· δείξε αποτελέσματα πριν μετακινήσεις αρχεία.
- Πάντα sync και umount της SD μετά τη χρήση, και στις δύο πλευρές.
- Ο χρήστης εξουσιοδότησε στατικά bug fixes και μετά πλήρες sweep. Μη ζητήσεις
  ξανά άδεια για αυτά. Αλλαγές datatype/tiling/LMUL/σχεδίου παραμένουν εκτός scope.

## Μετρήθηκαν στο L4_V2048

| Binary | PASS | FAIL |
|---|---|---|
| flat_conv1_2 | 464 | 4 |
| nchw_conv1_2 | 918 | 0 |
| nchwc_conv1_2_B8 | 2 | 0 |
| nchwc_conv1_2_B16 | 0 | 2 |
| nchwc_conv1_2_B32 | 2 | 0 |
| nchwc_conv2_2_B8 | 2 | 0 |
| nchwc_conv2_2_B16 | 0 | 2 |
| nchwc_conv2_2_B32 | 2 | 0 |
| nchwc_conv2_2_B64 | 2 | 0 |

Όλες οι references ok. NCHW: 277 s, 0 SKIP, exit 0· η προηγούμενη
διόρθωση c-block/bias επιβεβαιώθηκε. Flat: 103 s· η διακοπή από τη στοίβα
δεν επανήλθε. Αρχικό nchwc_diag: 80/80 μικροδοκιμές PASS, μηδέν λάθος στοιχεία.
Όλες οι πλήρεις έξοδοι έχουν ανακτηθεί στο `fpga/results/` με έλεγχο MD5.
Τα παλιά αποτελέσματα διατηρούνται στα `sd_copy/` και `archive/`.

## Νέα binaries στον υπολογιστή — ΔΕΝ έχουν τρέξει ακόμη στο FPGA

1. `flat_conv1_2.fpga.bin`, MD5 `01404dbad5532f3d67e57755460df1e7`.
   Τα τέσσερα FAIL είναι `p_id_k8_c16_u8_m{1,2}_{ld,sl}`. Τα c-blocks έχουν
   ξετυλιχτεί σε σταθερούς δείκτες μέσα σε if, οπότε ο μεταφραστής θεωρούσε
   κάθε μισό άθροισμα ολόκληρο και ξεκινούσε το δεύτερο από bias. Το
   `covers_sum` τώρα ελέγχει και τις συνθήκες. Μόνο αυτά τα τέσσερα kernels
   άλλαξαν. Στο host αναπαράχθηκαν ακριβώς τα αρχικά λάθη και, μετά τη διόρθωση,
   πέρασαν 4/4 σε εικονικά VLEN 256, 2048, 8192, δύο datasets, gcc -O0.
   Η SD έχει ακόμη το προηγούμενο flat, MD5 `457fb6853a064fb7c2ad01cbad4bd5fc`.
2. `nchwc_diag.fpga.bin`, MD5 `26c63f5106cef44fa186026dcfe4ae2b`.
   Προστέθηκε T6: compact weight rows, μη περιοδικά δεδομένα, δύο αθροίσματα,
   εναλλαγή βαρών, store/reload μερικών αθροισμάτων, offsets 0/16/32/48 bytes.
   Δηλώνονται τα memory effects των asm loads/stores. Το scalar host μοντέλο
   του νέου διαγνωστικού πέρασε 144/144 περιπτώσεις. Η SD έχει το αρχικό diag,
   MD5 `4dfe7d1c4e9470273c19d8d210e8d315`.

Τα builds είναι στα `fpga/build_flat_fix.log` και `fpga/build_diag_packed.log`.
Και τα δύο πέρασαν τον έλεγχο απουσίας double. Επιπλέον έγινε στατικός έλεγχος:
τα NCHWc loads/stores και το υπάρχον cycle-count fence δεν δήλωναν memory
effects στον compiler. Διορθώθηκαν στον generator και στο main. Τα ίδια
14 kernels αναγεννήθηκαν με μόνη αλλαγή τους memory clobbers, χωρίς αλλαγή
LMUL/tiling/registers/FMA. Όλα περνούν στο host, δύο datasets. Όλα τα επτά
NCHWc binaries ξαναχτίστηκαν χωρίς double. Το main τυπώνει dataset και
ελέγχει τα scalar-visible packed I/W/bias μόνο μετά από αποτυχία.

Αυτό είναι πραγματικό source-level bug, αλλά **δεν έχει αποδειχθεί ότι προκαλεί
τα B16 FAIL στο hardware**. Διάβασε `fpga/STATIC_AUDIT.md`. Τα τρέχοντα MD5
είναι στο `fpga/bin/md5sums.txt` και υπερισχύουν όλων των παλιών NCHWc MD5.
Δεν έχουν γίνει νέα FPGA runs μετά από αυτές τις αλλαγές.

## Τι μένει ανοιχτό στο NCHWc

B16 και στα δύο layers: πρώτη απόκλιση k=8· conv1_2 got -43 want 1,
conv2_2 got -61 want -49. Το conv1_2 B16 περνά το host scalar μοντέλο και
τα δύο datasets. Στο hardware αποτυγχάνει το τυχαίο dataset, ενώ τα απλά
μικροτεστ περνούν. Ευθυγράμμιση και αλληλεπίδραση μερικών αθροισμάτων είναι
υποθέσεις για περαιτέρω έλεγχο, όχι αποδεδειγμένες αιτίες.

## Επόμενα βήματα

**SD deployment update, 2026-10-15 17:58 Europe/Athens:** the card was found
mounted on the host at `/media/stavros/BOOT`. Its 30 result files were backed
up and SHA256-verified in `fpga/results/sd_copy/20261015_175817/`. All 23
current binary/ELF/manifest/helper files were copied and SHA256-verified;
all ten binary MD5 checks passed. `sync; umount` completed on the host.
The SD now contains the current flat fix, seven NCHWc memory-contract fixes,
and expanded diagnostic. CP2108 was absent from USB (JTAG was present).
Next physical step: return the SD to the board and reconnect CP2108, then
check MD5 on the board and run the pilot. No new hardware run yet.

Τα παλιότερα βήματα αντιγραφής παρακάτω έχουν πλέον ολοκληρωθεί·
προέχει η φυσική επιστροφή της κάρτας στο board και η σύνδεση CP2108.

1. Η SD ήταν στο board: έγινε reset=1, sync, umount, και επιβεβαιώθηκε ότι
   δεν εμφανίζεται στο /proc/mounts. Ζητήθηκε να μεταφερθεί στον υπολογιστή.
   Έλεγξε πού είναι τώρα, χωρίς να υποθέσεις ότι έχει ήδη μεταφερθεί.
2. Στο host: βρες το mount, κράτα επαληθευμένο νέο backup του conv/results/,
   αντίγραψε fpga/bin/* και conv_run.sh/condump, md5sum -c, sync, umount.
3. Όταν επιστρέψει στο board: run_board.sh check. Έπειτα στο L4_V2048:
   - run flat_conv1_2: περιμένουμε 468 PASS, 0 FAIL.
   - run nchwc_conv1_2_B16 και nchwc_conv2_2_B16 με τα διορθωμένα asm memory effects.
   - run nchwc_diag: ανάκτησε και ερμήνευσε τα νέα T6 ανά offset/LMUL/vl.
   - Μη θεωρήσεις λυμένο το B16 πριν το hardware βγάλει PASS.
4. Ανάκτησε κάθε πλήρη έξοδο με `python3 fpga/fetch_results.py <tag> <name>`
   όσο το board είναι idle και η SD mounted. Ελέγχει το MD5 έναντι του board.
5. Sync/umount στο τέλος. Μη θεωρήσεις clean το L4_V2048 όσο υπάρχουν FAIL.
6. Τα έξι bitstreams δεν έχουν μετρηθεί όλα. Πριν το πλήρες sweep, δώσε
   εκτίμηση χρόνου (~1,5–2 ώρες με τα τωρινά δεδομένα). Το πλήρες sweep έχει
   εξουσιοδοτηθεί από τον χρήστη, αφού καθαρίσει το pilot.

## Εργαλεία και καταγραφή

- `fpga/build_fpga.sh [target ...]`: επιλεκτικό build· χωρίς ορίσματα όλα.
- `fpga/check_stream_host.py`: scalar προσομοίωση RVV πράξεων, όχι Spike/hardware.
- `fpga/check_nchwc_host.py`: αντίστοιχο για ομάδα π.χ. conv1_2_B16.
- `fpga/rank.py`: κύκλοι FPGA ανά bitstream/οικογένεια/layer, PASS μόνο,
  προεπιλογή κατά cycles_data0, εμφανίζει και τα δύο datasets.
- `python3 make_results.py`: παράγει RESULTS.md με FPGA πίνακες και ranking.
  Τα αρχικά Spike logs είναι πλέον ελλιπή/αντικατεστημένα· τα παλιά νούμερα
  διατηρούνται από το `fpga/results/spike_archive/RESULTS_20261014.md`.
- Η παρωχημένη παράγραφος scheduler στο PLAN.md διορθώθηκε. Ισχύει το
  register-blocked input με k innermost, --identity --notile.
- fp16 και conv2_2 για flat/classic περιμένουν το αίτημα του χρήστη.
  Το NCHWc m1-m4 εξουσιοδοτήθηκε και προστέθηκε στις 2026-10-16 (βλ. αρχή).

Ανάφερε ακριβείς μετρήσεις και ξεχώρισε FPGA έλεγχο από host έλεγχο.
