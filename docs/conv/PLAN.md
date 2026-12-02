> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

## LATEST — forward kernels inside the full MiniVGGNet on the FPGA (2026-10-29)

vggnet_fwd/: copy of ~/ara/apps/vggnet (fp32, full variant, training mode, batch 2,
1 step, no eval); conv2=conv1_2, conv4=conv2_2 replaced by the rank-1 kernel of each
bitstream: 4 bitstreams (L2_V256, L2_V1024, L4_V512, L4_V2048) x Flat/NCHW/NHWC = 12
networks. Same compiler/flags/runtime/linker script as fpga/build_fpga.sh; kernel .c
byte-identical. Timed per image: pad+kernel(+Flat compaction); NCHW<->NHWC transposes
untimed. The whole step (backward too) is compiled; the forward report is printed after
the forward, flag 0x5FFFF020 after an LLC flush, the board resets the core there.
Read vggnet_fwd/README.md and vggnet_fwd/results/NETWORK_FWD.md.

Results: 24/24 kernel functions have the same machine code as the measured ELFs (only
placement differs). In-network kernel cycles are +0.3..+5.1% over isolated in all 24.
VERIFY vs the network's fconv3d: 21/24 PASS in round1; NCHW L2_V256 conv2_2 and NCHW
L4_V2048 conv1_2 FAIL bit-reproducibly, NHWC L2_V1024 conv1_2 FAIL once then PASS.
JTAG dumps: errors only in image 0 (first call), first output tile, a few consecutive
vector elements; second call correct; Spike with newlib-identical data PASSES. Treated
as hardware first-call behaviour, not proven. Cycles in vggnet_fwd/results/forward_cycles.csv
and network_fwd_calls.csv; the open VERIFY issue is documented in vggnet_fwd/VERIFY_FAILURES.md.

Board-flow notes: board tty can be stopped by a stray XOFF (send ^Q); the Cheshire LLC is
write-back, read DDR only after a flush; He-normal init needed ~12 min (soft-float logf),
He-uniform now; FC_MAX_IN_UNITS 4096 for the full variant's fc1.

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

## LATEST — dInput RVV v2 COMPLETE, sampled checks only (2026-10-27)

Completed3709/3709 RVV sources from corrected paired_v2/noskew schedules:
3640main+69controls, all18 groups (3layouts×2layers×N16/32/64). LMUL1/2/4/8
where useful, joint output/Uk rules retained, full3x3 tap exposure. No skewed
controls in this new unskewed pool. Old4473-source v1 pool unchanged.

Final evidence: dinput/fpga_v2/README.md, production/FINAL_AUDIT.json,
production/{kernels,main_kernels,controls}.csv and selected.json. All3709 source
hashes, register groups/budgets and new scalar provenance audited statically.
No processing/audit rejects;0 observed binary duplicates in available objects,
full binary dedup/spill/numerical coverage NOT claimed.

623 exact-byte scalar/factor/emitter/compiler cases reused v1 artifacts;
old fixed-tile32 batch rebasing DISABLED.371 object audits available:
13new compilations +358 exact-source prior audits. Final6 host lifetime/traffic
checks and12 Spike checks on6 exact produced bodies PASS (VLEN256/4096,
one dataset). User explicitly said no need all kernels on Spike: no more
Spike runs were performed/planned. Partial K57/64 NHWC accumulation confirmed.

Actual code: dinput/fpga_v2/production/<layout>_<layer>_n<batch>/<kernel>/rvv.c.
scalar.c.gz and result.json alongside; assembly/object only where available.
Scripts select_pool_v2.py, produce_pool_v2.py --resume, validate_production_v2.py,
audit_rvv_pool_v2.py. Auditor is read-only, no kernel runs. Generation source
snapshot retained under production/generation_sources. No FPGA execution.
Task complete; do not start new tests/sweeps or dW RVV without new user scope.

## Previous — dInput RVV v2 migration running; sampled Spike only (2026-10-27)

User requested vectorizing the new dInput schedules, then clarified no need
to run everything on Spike. ONLY6 representative new kernels ran at VLEN256
and4096 (12 checks), allPASS and FINISHED.6 host lifetime/traffic checksPASS.
No further Spike runs planned. Current work is SOURCE generation, not Spike.

select_pool_v2.py recomputed3640 main+69 unskewed controls=3709 from
paired_v2/noskew. produce_pool_v2.py --resume runs into fpga_v2/production/
(log produce_pool_v2.log; session70109), ~1800 sources at latest checkpoint,
no audit rejects. Old batch-tile32 rebasing disabled.623 exact-source old
cases reused only after scalar/factors/emitter/compiler checks. V1 unchanged.
Assembly compilation is sampled; available old audits reused. Full pool is
not claimed numerically executed or binary-deduplicated.

New scripts: select_pool_v2.py, produce_pool_v2.py, validate_production_v2.py,
audit_rvv_pool_v2.py. Validation evidence fpga_v2/production_validation/
summary.json complete True,6host/12Spike. Spike harness gained optional
baseline_source/object_path; checked samples consume exact production bodies.
All other old behavior unchanged. Emitter code itself unchanged.

Pending: finish3709 source generation, then run audit_rvv_pool_v2.py (static,
NO compilation/execution), update completed docs and point user to new RVV
paths. Do not repeat completed tests. Continue source generation after user's
Spike clarification; they did not cancel vectorization.

## Previous — requested unskewed v2 scalar regeneration COMPLETE (2026-10-27)

User requested rerunning Pluto for dInput and dWeights WITHOUT skewing after
the patch repair. Completed36/36 scalar bases:18 per operation, NCHW/Flat/NHWC,
conv1_2/conv2_2, N16/32/64, FP32/cache2MiB. All use identity/nodiamond-tile.
DI keeps intra-tile permutation; DW NCHW/Flat no-intratileopt for w/t innermost;
DW NHWC identity+intratileopt for c innermost. No mixed coordinates in any
pre/final schedule, all36 have effective tile splits and accepted bounds<=2MiB.
All36 bounds agree with independent rectangular convolution formulas.

Eight selected native numerical cases PASS (4 per operation), one bounded
integer dataset each, full independent arrays, UBSan/bounds. Other28 not_sampled.
Static audit only in dinput/audit_unskewed_v2.py; no kernel tests in that audit.
Evidence: UNSKEWED_TILING_V2.md and unskewed_tiling_v2.json at workspace root.

ACTIVE new scalar locations:
 dinput/paired_v2/noskew/<layout>_<layer>_n<batch>/out.c
 dweights/dataflows_v2/reduction/<nchw|flat>_<layer>_n<batch>/out.c
 dweights/dataflows_v2/output_stationary/nhwc_<layer>_n<batch>/out.c
Per-case commands/hashes/logs/status retained. Exact generation sources were
snapshotted; future drivers also store content-addressed source snapshots.
Run commands: paired.py --mode noskew --sample-checks; prepare_dataflows.py.
paired.py now defaults to noskew and sampled checks (--full-checks explicit).

Old scalar artifacts and4473 RVV sources remain historical v1. RVV generation,
new unroll catalogue/pool migration, Spike/FPGA and im2col were NOT performed.
Next vector work must consume NEW scalar tiles and recompute relevant bounds,
not silently relabel the old RVV pool. No automatic further work from this task.

## Previous — footprint patch v2 implemented and validated (2026-10-27)

User explicitly requested fixing the patch. Completed separate private build
dinput/toolchain_v2/{polycc,pluto}, leaving installed Pluto and v1 private
binaries unchanged. build_pluto_v2.py reuses original compiler objects/libs
and adds an authoritative full-domain access-window capacity check after the
legacy seed heuristic. Full self-contained two-file patch, header, source and
provenance retained. Complete patch clean-source dry-run PASS.

New helper uses original iteration domains/access/schedule matrices, includes
all untiled descendants, merges reads/writes by array, computes maximum
coordinate spans via ISL and sums conservative logical boxes. If over budget,
find largest proportional scale on1/1024 grid, then verify final bound. Explicit
failure when unit tiles cannot fit or footprint is unbounded/unsupported.
This bounds REFERENCED ELEMENTS, not cache-line residency/misses/optimality.

Validation:4 small independent exhaustive-enumeration fixtures PASS, impossible
capacity rejection PASS,7 real scalar generations PASS,5 independent closed-form
footprint equalities PASS,6 native numerical samples (dW/dInput×3 layouts) PASS,
UBSan/bounds. No new Spike/FPGA/full-RVV-pool generation. Results under
dinput/toolchain_v2/validation/{RESULTS.md,summary.json}. validate_cache_patch_v2.py
--reuse reparses verified unchanged artifacts without kernel execution.

Examples: dW Flat conv1_2 N64 old18,436,096B ->1,975,832B (K8,C11,N23);
dInput NCHW conv1_2 N32 old4,133,120B ->2,078,496B. All accepted bounds<=2MiB.
Signed indices, halos, shifted accesses and fixed outer prefix are covered.

New generation defaults switched: dweights prepare.py ->pluto_v2/toolchain_v2,
prepare_dataflows.py ->dataflows_v2; dinput paired.py ->paired_v2/toolchain_v2
(stock source equality retained as metadata, no longer required since capacity
may intentionally resize tiles). Legacy builder direct invocation needs--legacy.
Old paired/dataflows/4473 RVV sources remain v1 baselines, NOT regenerated or
relabelled. Migrating pool inputs/unroll bounds is separate remaining work,
not implied complete by repairing the compiler. Current checked new examples
are in toolchain_v2/validation. See toolchain_v2/README.md for method/limits.

## Previous — dInput impact of incomplete cache patch audited (2026-10-27)

User asked whether dInput has the same issue. Static audit of all36 paired
metadata: all18 noskew cases skip untiled r,s in the private footprint model;
all18 skew cases cover every nonconstant coordinate (12 NCHW/NHWC already
verified stock-C-identical). In dInput w/t and n are counted; unlike dW,
the omitted dimensions are3x3 taps, affecting W footprint and I halos.
Do not assume the error magnitude or direction equals the dW case.

Read dinput/cache_model_audit/README.md and summary.json, generated by
dinput/audit_cache_model.py without any new kernel generation/tests/builds.
Whole-tile union examples: noskew NCHW conv1_2 N32~3.942MiB, NHWC N16~4.293MiB,
but these are unions not minimum live working sets or measured misses.
Numerical evidence unchanged:36 scalar PASS, final6 host/12 Spike checks PASS.
Production4473=4380main noskew+75control noskew+18control skew; tile-choice
repair may change unroll eligibility/tails, not just a size constant. Keep
existing sources as baselines. Cache-fit inference must be reassessed before
performance claims; no automatic full regeneration/hardware sweep here.
README/methodology/production/future-PR notes annotated with this limitation.

## Previous — selected dW reduction / NHWC OS scalar profiles (2026-10-27)

IMPORTANT latest source audit: current partial-band cache model counts n but
omits the full out-of-band inner t sweep.
Attribution: original unsafe band indexing is upstream; explicit skipping of
out-of-band footprint loops is OUR patch. Its missing t span is an incomplete
local workaround, not a demonstrated identical upstream footprint defect.
Future-PR patch notes now explicitly flag this limitation.
Existing private crash patch skips
those descendants; it did NOT repair full-span footprint accounting. Flat
conv1_2 N64 clipped K32/C32/N64 tile union17.582MiB vs model~1.99MiB at root47.
Do not describe sizes as validated cache-fit choices. Scalar correctness PASS
unaffected. Per-k,c data for allN64~0.548MiB, so total tensor size alone does
not force batch splitting. See dweights/CACHE_MODEL_FOOTPRINT_AUDIT.md and
dataflows/footprint_audit.json. No new build/compiler edit/kernel tests here.

Follow-up: user correctly noticed no tile loops in Flat conv1_2 N64. Confirmed
all three selected Flat conv1_2 cases have NO effective blocking: sizes
k32,c47,r47,s47,n94 cover full finite domains, and t is not tiled. Codegen
removes single-iteration tile loops. Added analyze_effective_tiles.py and
dataflows/EFFECTIVE_TILING.md (3/18 unsplit). No kernels changed/rerun.
Generation-pass success must not be described as useful/effective blocking.

User excluded diamond tiling, deferred im2col/GEMM until the end, and selected
NCHW/Flat identity+nointratileopt for spatial reductions, free NHWC for OS.
Generated18/18 new scalar bases under dweights/dataflows/ with nodiamond-tile
everywhere; original36 paired artifacts preserved. Four sampled native checks
PASS (one bounded integer dataset/full dW per case). No RVV/Spike/FPGA yet.

Read dweights/DATAFLOW_LOWERING.md and dweights/dataflows/RESULTS.md.
NCHW tiles k32,c22,r22,s22,n44, innermostw. Flat k32,c47,r47,s47,n94,
innermostt. NHWC keeps innermostc and may skew n/h despite nodiamond-tile.
prepare_dataflows.py drives optional flags/output/samples in prepare.one;
installed/private tools unchanged, no rebuild. User still prefers sampling.

Important correction to user's concern: Flat overcomputation CAN reduce safely
because two extra G=dY columns per row are ZERO. Their products contribute0,
so no subtraction pass is required. Existing scalar independent check confirms
this scheme. MAC overhead2/Q=6.25%/12.5%; gradient preparation still costs.

Next RVV implementation: NCHW/Flat VV lane partials, final horizontal reduction
per output block/reduction tile; preserve tail partials and restore VL before
reduce. NHWC VF scalarG/vectorX, retain output vectors across reduction; lift
channel-strip loop where necessary. Cache N tiles must combine partial dW,
never reset each tile. This contract is documented, NOT implemented RVV.
Do not confuse scalar profile names with already vectorized kernels.

## Previous — dW scalar Pluto tiling completed (2026-10-27)

User authorized starting automatic Pluto tiling for dW conv1_2/conv2_2 in
NCHW/Flat/NHWC. Retained N=16/32/64, FP32, cache2 MiB and paired free/identity
policies. Generated36/36 scalar kernels using the existing private dInput
Pluto build WITHOUT rebuilding; original installed Pluto and ~/ara unchanged.
No manual tile.sizes, no unrolljam, no RVV/Spike/FPGA/performance runs.

Read dweights/TILING_OBSERVATIONS.md, dweights/README.md and
dweights/pluto/RESULTS.md. prepare.py records commands/hashes/metadata and
reuses unchanged artifacts; generation manifest contains6 initial sampled
native PASS, checks/summary.json has2 additional skew-class PASS. Total8
unique sampled configurations with one exact bounded integer dataset each,
full independent int64 scatter reference comparison.28 remain not_sampled.

Observed: identity all cases and free Flat select k32,c7,r7,s512,n14
(NHWC order k32,r7,s7,c512,n14). No tap splitting at actual length3. Free
NCHW/NHWC conv1_2 N16/32 match identity tile sizes; conv1_2 N64 and allconv2_2
introduce u=(P-1)n+h with k32,c5,r5,s512,n10,u10 (NHWC r5,s5,c512).
NCHW/Flat innermosts length3, NHWC innermostc length32/64 after intra-tile
optimization. vector always is only a scalar pragma, NOT existing RVV.
Spatial-reduction SIMD requires a separate vector-axis transformation later.
Do not start an unroll/RVV/hardware sweep from this first-stage authorization.

Follow-up flags question: diagnostics/vector_options/README.md records three
single-case probes, original36 unchanged. noprevector removes hints only;
nointratileopt leaves w innermost in identity NCHW conv1_2 N16, no hints,
auto tiles k32,c22,r22,s22,n44. No automatic reduction SIMD or extra numerical
tests. Legal alternate C/K schedules may have strided memory; reductions need
explicit partials/lowering, not a forceparallel override.

## Previous — dW experiment discussion and gather review (2026-10-27)

User requested a consolidated dW test plan BEFORE implementation: spatial
reductions, short-VL tap-SIMD OS control, Pluto tiling, im2col + local Ara
fmatmul, then possibly scalar GEMM through Pluto/our RVV. Recommended additions
are NHWC channel-SIMD OS and panel im2col with the SAME GEMM; implicit GEMM later.
Recorded in `dweights/EXPERIMENT_PLAN.md` and `dweights/IM2COL_REVIEW.md`, linked
from `dweights/README.md`. Initial scalar/checker drafts exist but have NOT run.
No dW Pluto/RVV generation, correctness tests, benchmarks or hardware runs yet.
Do not restart a bulk sweep automatically; user prefers sampled checks.

Read-only Ara findings: requested apps/fmatmul/kernel/fmatmul.c is FP64 and
contains diagnostic dispatcher/drain edits; a documented FP32 adaptation needs
batch/panel accumulation support (original zeroes C). Fixed row blocks and
positive even reduction assumptions need explicit guards. Its conv_layer
relative uses FP16 inputs with FP32 accumulation, not an all-FP32 replacement.
NCHW per-image GEMM avoids full-batch dY transpose; panel GEMM needs leading
dimensions or packed G. All ~/ara sources untouched.

Gather: supplied e16,m8/u16 register groups are legal, but fixed-base uint16
BYTE offsets have a 64 KiB range. Padded conv1_2 FP16 exceeds it; both FP32
inputs exceed it. Need rebasing or legal u32 configuration (e16,m8/u32 is
illegal EMUL16). Inline asm misses memory/vector contracts. Related conv_layer
FP32 offset builder requests 9 entries at e32,m1 without strip mining: at
VLEN256 at most 8 are written per 9-entry patch. Static findings, not runtime tests.

FP32 per-image Xcol: conv1_2 1.125 MiB, conv2_2 0.5625 MiB; batch16 totals
18/9 MiB but no need to allocate whole batch. uint32 LUT adds the same space;
conv1_2 LUT+Xcol exceeds 2 MiB before other data. Plan measures preparation
and accumulation as well as GEMM cycles.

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

- FUTURE UPSTREAM PR:see dinput/toolchain/PATCH_NOTES.md for the exact repair,
  reproduction, validation evidence and outstanding regression/upstream tests.
  User requested to return to this PR later; nothing has been submitted.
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

## Latest steering: only future NCHWc db doses (2026-10-16)

Matched historical ld/db comparison: db wins249/260, ld11/260; median ld/db1.1733 (~14.77% fewer cycles).
Interrupted old runner80559 safely; replacement9625 uses --nchwc-modes db,
log fpga/logs/dose_sweep_bias_copy_db_20261016.log. Reuses all completed current-MD5 doses.
Unmeasured ld variants recorded as policy_excluded_kernels in partial ledgers, never timeout/SKIP.
Existing complete ld/db captures preserved. No new scheduled NCHWc FPGA execution authorized.
conv2_2 hostcheck compiler -O1 exceeded120s on giant scalarized kernels; now -O0,
strict FP unchanged, session97806, same two workers/2GiB/two datasets and VLENs.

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

# Plan: correct RVV implementations of the 3x3 convolution

Written 2026-10-12. Covers the 3x3, stride 1, pad 1 convolution in the "stream"
layout (`conv_nchw_stream`, folder `dse/`) and, since 2026-10-14, in the
classic NCHW layout (`nchw/`), vectorized from Pluto output.

**Results:** `RESULTS.md` (generated by `python3 make_results.py` from the
Spike logs of both folders): correctness, top 5 per VLEN, best per LMUL, and
the flat-against-classic comparison. **Pluto commands:** `PLUTO_COMMANDS.md`.
**How tile sizes and the unroll factor choose the unrolled loops:**
`TILE_SIZES_AND_UNROLL.md`.

**Running heavy jobs on this machine (7 GB of RAM):** at most 2 Pluto runs,
compiles or Spike runs at once, each under a 2 GB memory limit. Six parallel
Pluto runs with unlimited `gcc` froze the computer on 2026-10-14. The scripts
(`pluto_probe.py`, `build_spike.sh`, `run_spike.sh`, `step4_unroll.sh`) now
enforce this.

**Current validation rule (2026-10-15).** Do not run Spike. Correctness and
cycles are checked on the FPGA, fp32 only. Host checks of generated loop/index
semantics use gcc -O0; they do not validate RVV hardware. fp16 and conv2_2 for
flat/classic wait for the user's request. NCHWc LMUL 1/2/4/8 was explicitly
requested on 2026-10-16; see the current update below.
The older Spike results below describe earlier builds.

## NCHWc LMUL coverage and register pruning, 2026-10-16

User requested LMUL 1/2/4/8 with spatial unroll, excluding larger LMULs once
the vectorized channel block B is already covered. Implemented register fit
as <=32 instead of exact occupancy. User then requested deletion of blocks
that do not maximize register use. Only the highest-occupancy fitting blocks
per (layer, B, LMUL, ld/db mode) remain; tied spatial shapes are retained.
All 7 groups now contain 28 kernels each: m1=10, m2=8, m4=6, m8=4 (196 total).
280 of the previous 476 generated C implementations were removed, and build
object directories are rebuilt from the retained set. Every retained source
is byte-identical, including the original 14 m8 kernels. Existing Pluto
outputs, loop order and block shapes are retained. Current maximum register
use is m1=17/18, m2=18/20, m4=20/24, m8=24/32 (ld/db). Achieving 28–32 for
small LMULs requires new non-divisor block shapes and boundary handling;
that algorithm extension was not part of the deletion request.
At runtime main.c keeps m1 and each larger LMUL only if the preceding smaller
LMUL has VLMAX < B; others are reported as SKIP 0 0, outside timing/checks.
The first LMUL that covers B is retained even if partially utilized.
Utilization printed here means VL/VLMAX, not measured FPU occupancy.

Details, active counts per bitstream and validation: `nchwc/LMUL_POLICY.md`.
Sources/binaries from before this change are archived with SHA256 in
`fpga/static_audit/20261016_101950_nchwc_before_lmul/`.
The 476-kernel version is archived, compressed, in
`fpga/static_audit/20261016_103139_nchwc_before_register_pruning/`.
Pruning decisions: `nchwc/kernels/selection.csv`.
Flat/NCHW frozen 200 selections remain unchanged. The old 414 variants per
bitstream and earlier total-suite time estimate describe the old NCHWc set.
No new FPGA execution or SD transfer has occurred for the expanded set.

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

## Static audit update, 2026-10-15, 17:56 Europe/Athens

**SD deployment update, 2026-10-15 17:58 Europe/Athens:** the card was found
mounted on the host at `/media/stavros/BOOT`. Its 30 result files were backed
up and SHA256-verified in `fpga/results/sd_copy/20261015_175817/`. All 23
current binary/ELF/manifest/helper files were copied and SHA256-verified;
all ten binary MD5 checks passed. `sync; umount` completed on the host.
The SD now contains the current flat fix, seven NCHWc memory-contract fixes,
and expanded diagnostic. CP2108 was absent from USB (JTAG was present).
Next physical step: return the SD to the board and reconnect CP2108, then
check MD5 on the board and run the pilot. No new hardware run yet.

The user explicitly authorized static bug fixes and then the full
six-bitstream sweep. The prior requirement to request permission for an
NCHWc bug fix is superseded by this authorization; changes to datatype,
tiling, LMUL, or kernel design remain out of scope.

`nchwc/pluto2rvv.py` now declares memory effects for every vector load/store;
`nchwc/main.c` declares the memory barrier on its existing cycle-count fence.
The same 14 kernels were regenerated, differing only by these memory
clobbers; all pass the host scalar reference check on both datasets.
On a hardware mismatch the harness now reports the dataset and verifies
scalar-visible packed I/W/bias outside the timed kernel. A one-weight fault
injection verified that diagnostic. All seven NCHWc binaries were rebuilt
without double instructions (`fpga/build_nchwc_memory_fix.log`).

These are actual compiler-contract bugs, but they are **not proven to cause
the B16 hardware mismatch**. No new FPGA run has occurred. The detailed
findings, limits and validation artifacts are in `fpga/STATIC_AUDIT.md`.
Current `fpga/bin/md5sums.txt` supersedes the earlier NCHWc checksums below.
The new flat and expanded diagnostic are also ready. The SD is still
unmounted on the board and needs a host copy of the current binaries.
Rerun L4_V2048 flat, both B16 binaries and expanded diag first; then all nine
convolution binaries on all six tags after the pilot is clean. Budget roughly
1.5–2 hours for the full sweep, subject to measured timing on the other tags.

## Measured FPGA status, 2026-10-15, 17:41 Europe/Athens

All runs below used L4_V2048, FPUS, fp32; the FPGA was reprogrammed before
each run. Complete output was fetched from the board over `screen`, with
the received file's MD5 checked against the SD copy. Results are in
`fpga/results/`; prior results are preserved in `sd_copy/` and `archive/`.

| Binary | PASS | FAIL | Notes |
|---|---|---|---|
| flat_conv1_2 | 464 | 4 | 103 s; stack/sentinel collision did not recur |
| nchw_conv1_2 | 918 | 0 | 277 s, 0 SKIP; c-block/bias correction verified |
| nchwc_conv1_2_B8 | 2 | 0 | |
| nchwc_conv1_2_B16 | 0 | 2 | first mismatch k=8: -43 instead of 1 |
| nchwc_conv1_2_B32 | 2 | 0 | |
| nchwc_conv2_2_B8 | 2 | 0 | |
| nchwc_conv2_2_B16 | 0 | 2 | first mismatch k=8: -61 instead of -49 |
| nchwc_conv2_2_B32 | 2 | 0 | |
| nchwc_conv2_2_B64 | 2 | 0 | |

Every convolution reference was ok. The original `nchwc_diag` completed its
80 operation/LMUL/vl cases with zero wrong elements, exit 0 (3 s). This does
not reproduce or explain the B16 convolution failures. A blanket explanation
that vl=16/m8 is broken is not established.

**Flat correction prepared after this measurement:** the four FAIL kernels
are `p_id_k8_c16_u8_m{1,2}_{ld,sl}`. Pluto fully unrolled the c-blocks under
`if (t6 == 0/1)`, so `covers_sum` saw constant c indices and incorrectly
treated each block as a whole reduction. The second block restarted at bias.
`dse/pluto2rvv.py` now includes branch conditions in this decision. Exactly
those four generated kernels changed; all other generated stream kernels
were compared and were unchanged. The first block starts from bias in
registers and the second loads the partial sum. No bias-only store is added.

Host reproduction at gcc -O0 gave the exact FPGA mismatches on both datasets
before the fix. Afterwards all four pass at emulated VLEN 256, 2048 and 8192.
See `fpga/check_stream_host.py` and `fpga/host_checks/`. The rebuilt FPGA
binary has MD5 `01404dbad5532f3d67e57755460df1e7`, with no double instructions
(`fpga/build_flat_fix.log`). **It has not yet run on the FPGA.** The measured
flat binary on the SD has MD5 `457fb6853a064fb7c2ad01cbad4bd5fc`.

**NCHWc diagnosis prepared:** conv1_2 B16 passes both datasets with the host
scalar-operation check (`fpga/check_nchwc_host.py`). Its hardware mismatch is
in the random dataset (independently checked reference at k=8,y=x=0 is 1;
the Pluto-pattern reference there is 8). The diagnostic now varies weight
rows, declares memory effects of vector loads/stores, and adds T6: compact
weight rows, non-periodic inputs, two accumulators, alternating weight
registers, a partial-sum store/reload, and address offsets 0/16/32/48 bytes.
The scalar host check of the expanded diagnostic passes all 144 cases.
New `nchwc_diag.fpga.bin` MD5: `26c63f5106cef44fa186026dcfe4ae2b`, no double
instructions (`fpga/build_diag_packed.log`). **This version has not run on
the FPGA.** The SD still has the original diagnostic, MD5
`4dfe7d1c4e9470273c19d8d210e8d315`. Alignment and partial-sum interaction
are diagnostic hypotheses, not established causes. No NCHWc kernel changed.

**Next:** the board is parked in reset; `sync; umount /mnt/sd` completed and
`/proc/mounts` confirmed the SD is unmounted. Move the SD to the host, preserve
its results, copy the new flat/diagnostic binaries and manifest, verify MD5,
sync/unmount, then return it to the board. Repeat flat and the expanded
diagnosis on L4_V2048. Ask the user before applying any proposed NCHWc kernel
workaround. Do not start the six-bitstream sweep while correctness failures
remain; give an updated runtime estimate before that sweep.

**Reporting tools:** `fpga/fetch_results.py` fetches one completed run while
the board shell is idle and the SD is mounted. `fpga/rank.py` ranks measured
cycles per bitstream/family/layer, with FAIL kernels excluded and log/exit
consistency checked. `make_results.py` regenerates the FPGA tables in
`RESULTS.md`. The old Spike source logs are incomplete/overwritten; the
previous generated report is preserved in
`fpga/results/spike_archive/RESULTS_20261014.md`, so its historical numbers
are retained without inventing source data or rerunning Spike.

`fpga/build_fpga.sh [target ...]` now supports rebuilding selected binaries;
with no arguments it still rebuilds all. Every build scans all ELF files for
double instructions and refreshes the manifest. At most two compiler jobs
run at once, each under the existing 2 GB memory limit. Linker unchanged:
`_stack_top = 0x5FF00000`. Other bitstreams have not been run in this session.

## Target layers: MiniVGGNet conv1_2 and conv2_2 (2026-10-15)

The network is MiniVGGNet on CIFAR-10 (32 x 32 x 3 input; CONV 32, CONV 32,
POOL, CONV 64, CONV 64, POOL, FC 512, FC 10; every CONV 3 x 3, stride 1,
pad 1). The user wants its largest convolution measured on the FPGA, and two
layers kept as targets, one large in width and height and one large in
channels. They have the same work:

| Layer | C | K | P = Q | MACs | Input / weights / output (fp32) | Pluto checksum |
|---|---|---|---|---|---|---|
| **conv1_2** (the pilot so far) | 32 | 32 | 32 | 9.44 M | 0.141 / 0.035 / 0.125 MB | -6895.0 |
| **conv2_2** | 64 | 64 | 16 | 9.44 M | 0.079 / 0.141 / 0.062 MB | -1477.0 |

(conv1_1: 0.88 M MACs, conv2_1: 4.72 M.) Both fit the 2 MB LLC many times
over, so no tiling for the cache is needed; tiling is used only for the strip
and as the lever for register blocking. The checksums are the same for the
stream, classic and NCHWc inputs (checked for conv2_2 with B = 8).

Everything done so far is for conv1_2. To do for conv2_2, in every layout
(stream, classic NCHW, NCHWc): the same steps (Pluto runs, translation,
missing kernels, Spike, ranking). What changes:

- **The shape is written as 32 in the tools.** To be made a parameter:
  `dse.h` and `nchw/dse.h` (`C K P Q`), `main.c` (`PLUTO_CHECKSUM`),
  `gen_kernels.py` (`K_EXTENT`, `C_EXTENT`, `P_EXTENT`), `pluto_probe.py`
  (`SHAPE`, `REF`, `EXTENT`, the `__last` array), `pluto2rvv.py` (`STREAM` =
  P x (Q + 2), `ROW` = Q).
- **Stream:** rows of Q + 2 = 18, S = 16 x 18 = 288 positions per channel
  (32 of them garbage, 11%, against 6% for conv1_2).
- **Classic NCHW:** a row is 16 elements, so vl <= 16; the cap comes at
  VLMAX = 16 (fp32: VLEN 512 at m1).
- **NCHWc:** B up to 64 (K = 64), so vl up to 64.
- **More channels to unroll:** K = 64 is divisible by 2, 4, 8, 16 and 32, so
  those factors leave no leftover channels; the registers still cap
  Uk x Up at 31 (m1).
- **fp16 exactness:** with C = 64 a sum can reach 64 x 9 x 3 x 2 + 1 = 3457,
  above 2048, so the current test data is not exact in fp16 (fine in fp32,
  which is what Spike runs). If fp16 is wanted for conv2_2, the data ranges
  must shrink (for example inputs in [-1, 1]: at most 1153).

## Plan, 2026-10-15: the NCHWc layout

Layout (`pluto_conv_nchwc_input.c`): channels in blocks of B, the block index
last in memory:

```
I[CB][P+2][Q+2][B]   W[KB][CB][3][3][B][B]   O[KB][P][Q][B]   bias[KB][B]
O[kb][oj][oi][kk] += I[cb][oj+r][oi+s][cc] * W[kb][cb][r][s][cc][kk]
```

What changes against the other two layouts: the vector is the block of B
output channels `kk` of one pixel. The vector load is the **weights**
`W[..][cc][0..B-1]`, the scalar of `vfmacc.vf` is the **input** `I[..][cc]`,
and a sum is the B channels of one pixel. There are no slides (the input is a
scalar). The vector length is at most B <= K = 32.

Pluto's input (2026-10-15): **the naive nest (FLOW 1), not the paper's
algorithm.** Given the paper's blocked nest, Pluto's scheduler undoes the
blocking and returns the same output-stationary nest as for the naive FLOWs
(`PLUTO_COMMANDS.md`, C3); the register block comes from the tile sizes and
the factor anyway (C2). The paper's exact form (`cb` outside, `p`, `q` inside
`r`, `s`, `c`) is kept only with `--identity` (*), and the script writes any
RBP x RBQ, square or not.

The exploration (agreed 2026-10-15): **RBP x RBQ against LMUL.** The VLEN
blocking (B, the `kk`/`cc` loops) is the layout itself; the RBP x RBQ register
block is the unroll-and-jam of `oj` and `oi`, asked from Pluto with tile `oj`
= RBP, tile `oi` = RBQ and the factor (square or 1 x U), and written by the
script for other shapes. B is tied to LMUL (B = VLMAX(LMUL) for full vectors,
B <= K), and (RBP x RBQ + weight registers) x LMUL <= 32. Left to choose
besides: the shape for one product (1x16, 2x8, 4x4: leftovers, contiguity),
the load order of the weights (open decision below), and Ukb (unroll of `kb`,
not in the paper; kept only if Pluto produces it, otherwise *).

Input and flags (decided 2026-10-15, `PLUTO_COMMANDS.md`, C6 and C7): the
register-blocked Georganas nest with `k` written innermost
(`georganas_nchwc_kinner_input.c`: `kb, cb, ojb, oib, r, s, c, p, q, k`), run
with `--identity --notile`. No tiling at all: the layers fit the LLC and the
blocking is the register block. The paper's order (`k, c, p, q`) gives the same
code but needs the intra-tile step, which crashes Pluto in 75 of the 105
configurations (any loop with one iteration).

Current starting point (agreed 2026-10-15): **the register-blocked nest with
`k` innermost, using `--identity --notile`**, as specified above and recorded
in `PLUTO_COMMANDS.md`, C6-C7. The earlier scheduler exploration (C1-C4)
explains this choice; Pluto's own scheduler is not the current starting point.

Folder layout: `nchwc/` holds only what the plan uses (for now
`georganas_nchwc_kinner_input.c` and the measurement tool `bodies.py`); the
code for
every VLEN and LMUL is generated there. The experiments that led to the plan
(C1 to C4 in `PLUTO_COMMANDS.md`) are in `nchwc/out_of_plan/`, with a README.

Steps, in `~/pluto_work/conv/nchwc/`, the same as for the classic NCHW:

| Step | What | Output |
|---|---|---|
| 0 | Scalar input `conv_nchwc.c`: one nest, bias inside the SCoP (`bias[KB][B]`), B as a parameter (4, 8, 16, 32); checksum -6895.0 for every B | `conv_nchwc.c` |
| 1 | Pluto's schedule, untiled, per B | `step1_sched/` |
| 2 | Tile sweep, tile of `kk` = VLMAX (fp32, VLEN 128 to 4096, LMUL 1 to 8); only min(VLMAX, B) matters, so about 10 different outputs | `step2_tiles/` |
| 3 | Unroll-and-jam on the sweep, factors 2, 3, 4, 8 | `step2_tiles/*/out_unrolled_u*.c` |
| 4 | Unroll map, Pluto's schedule, tile sizes of `kb`, `oj`, `oi` (and `cb`, `cc`) as the lever; tile of `kk` below B so that a strip loop exists | `pluto/<name>/`, `PLUTO_UNROLL_MAP.md` |
| 5 | Translator: sums `O[kb][oj][oi][lbv..]` in registers (bias by `vfmv.v.f`), weight vector loads, input scalars; a weight vector that several pixels need is loaded once | `pluto2rvv.py`, `rvv_emit.py`, `kernels_pluto/` |
| 6 | What Pluto cannot produce | `gen_kernels.py --set missing`, `kernels/` |
| 7 | Test: pack NCHW -> NCHWc, kernel, unpack, exact compare with the integer reference; one binary per B; Spike fp32, VLEN 128 to 4096 | `main.c`, `build_spike.sh`, `run_spike.sh` |
| 8 | Ranking; comparison with stream and classic in `RESULTS.md` | `rank.py`, `make_results.py` |

Unroll axes Pluto may produce here: `kb` (one input scalar for several channel
blocks), `oi` / `oj` (one weight vector for several pixels), `cc` (more
independent instructions only).

Reference algorithm (the user's, 2026-10-15): the blocked direct convolution
with an RBP x RBQ register block of output pixels, loops
`kb, cb, ojb, oib, r, s, k (vector), c, p, q`. It is the FLOW 0 order plus the
tiling of `oj`, `oi` and the unroll-and-jam of their point loops, which Pluto
does from `tile.sizes`; it is not written in the input. Measured
(`PLUTO_COMMANDS.md`, C2): Pluto's schedule with tiles `oj` = `oi` = 3 and
factor 3 gives the 3 x 3 block, each weight vector used by the 9 pixel sums.
Differences:

- Pluto's schedule puts `cb` inside the pixel block (the sums stay over all
  `cb`); the paper keeps `cb` outside (the sums are loaded and stored once
  per `cb`). The paper's order needs FLOW 0 with `--identity` (*), where `kb`,
  `cb` and `cc` must be switched off with tiles of 2.
- One factor: Pluto gives RBP = RBQ. Other shapes (1 x 8, 2 x 4, 4 x 7, ...)
  come from the script. Registers: RBP x RBQ sums + the weight registers.
- RBP and RBQ that do not divide 32 leave leftover bodies (12% of the work for
  3 x 3).


Open decisions:

- [ ] Load rule for the weight vectors, in place of the slide rule (proposed:
      two weight registers in turn, the load of the next weight issued right
      after the first `vfmacc` of the current one; the input scalar loaded
      before the `vfmacc` that use it).
- [ ] Values of B (proposed 4, 8, 16, 32; above K = 32 only zero channels).
- [ ] Count the pack/unpack, or only the kernel (as if the network stays in
      NCHWc between layers).

Bitstreams (the user's, 2026-10-15): L2_V256, L4_V512, L2_V1024, L4_V2048,
L2_V4096, L4_V8192 (Lx = lanes, V = VLEN in bits), LMUL 1 to 8. One dataflow
with parameters (B, LMUL, RBP x RBQ), not one per bitstream: every kernel runs
on every bitstream (`vsetvli`), and on each bitstream the "matched" ones are
those with B = VLMAX(LMUL). fp32:

| Bitstream | m1 | m2 | m4 | m8 |
|---|---|---|---|---|
| L2_V256 | B 8 | B 16 | B 32 | B 64 (conv2_2) |
| L4_V512 | B 16 | B 32 | B 64 (conv2_2) | - |
| L2_V1024 | B 32 | B 64 (conv2_2) | - | - |
| L4_V2048 | B 64 (conv2_2) | - | - | - |
| L2_V4096, L4_V8192 | - | - | - | - |

"-": VLMAX > K, no channel block fills a vector. There the plan is m1, B = K,
and the largest register block (up to 30 accumulators); a larger LMUL or more
unrolling does not fill the vector (vl = B either way), more unrolling only
adds independent instructions and weight reuse. Lanes (L2/L4) do not change
which kernels are written. Spike checks up to VLEN 4096; at 8192 every B is
below VLMAX, so the code takes the same path as at 4096.

Later (*):

- [ ] (*) NCHWc with full vectors at large VLEN: a vector of RBQ pixels x B
      channels (contiguous in `O`), weights replicated RBQ times, the input
      spread per segment (`vrgather` or strided load), `vfmacc.vv`. Not
      something Pluto produces.
- [ ] (*) The FLOWs with `--identity`: FLOW 1 output stationary as written,
      FLOW 2 weight stationary, FLOW 3 input stationary; steps 4 to 8 on each.
- [ ] (*) Classic NCHW, input stationary (proposed 2026-10-14, not started):
      A. input stationary over `k` (strip, `c`, `r`, `s`, `k`, sums in memory);
      B. strict, loop over input positions (scatter, sums in memory);
      C. rolling rows: each input row loaded once per block of Uk channels,
      3 x Uk sums in registers, an output row stored when complete.

## Update, 2026-10-14 (later): the same process for the classic NCHW convolution

The classic loop nest `k, oj, oi, c, r, s` (FLOW 1 of
`pluto_conv_nchw_input.c`), with the bias inside the SCoP as in the stream
input, went through the same steps as the stream convolution. Everything is in
`~/pluto_work/conv/nchw/`; Pluto commands in `PLUTO_COMMANDS.md`, section
"Classic NCHW convolution".

| Step | File in `nchw/` | Result |
|---|---|---|
| Scalar input | `conv_nchw.c` | checksum -6895.0, as the stream |
| 1. Pluto's own schedule | `step1_sched/` | `k, oj, c, 2c+r, 6c+2r+s, oi`: `oi` is the vector loop |
| 2. Tile sweep, tile of `oi` = VLMAX | `step2_tiles.sh`, `step2_tiles/<fp>_v<VLEN>_m<L>/` | 48 folders, 3 different `out.c` (tile 8, 16, whole row) |
| 3. Vectorized, vl = tile and dynamic strips | `pluto2rvv.py` (`p_fix_t*` and every `p_*`) | |
| 4. Unroll-jam on the sweep, factors 2, 3, 4, 8 | `step4_unroll.sh` | only `s` unrolled, as for the stream |
| 5. Unroll map with `--identity` and tile sizes | `pluto_probe.py`, `pluto/<name>/`, `PLUTO_UNROLL_MAP.md` | 141 runs, all checksums match |
| 6. Vectorize every Pluto output | `pluto2rvv.py`, `rvv_emit.py` -> `kernels_pluto/` | 695 kernels |
| 7. What Pluto cannot produce | `gen_kernels.py --set missing` -> `kernels/` | 223 kernels |
| 8. Spike, fp32, VLEN 128 to 4096 (fp16 not run: the user sees no point) | `build_spike.sh`, `run_spike.sh`, `rank.py` | `build/results_spike.tsv` |

Differences from the stream:

- **One axis more, the output rows `oj` (Up).** With `oj` unrolled, one input
  row feeds every output row that needs it (for 3 output rows, 15 loads per
  channel instead of 27).
- **The tiles of `k` and `oj` switch the unrolling:** a tile of 2 below the
  factor turns that loop off. Pluto gives (U,1), (1,U) or (U,U); (U,U) fits the
  registers only up to U = 5.
- **The vector length is capped by the row (Q = 32).** Above VLMAX = 32 a
  larger LMUL only leaves the register partly empty, so the larger LMULs no
  longer win by construction on Spike.
- **No compaction:** the output has no garbage columns.

Kernel names: `p_<Pluto run>_m<L>_<ld|sl>` (Pluto run = `id`/`sk` +
tile sizes of `k`, `oj`, `c` + factor, e.g. `p_id_k1_p2_c32_u8_m2_ld`),
`p_fix_t<T>_m<L>_<ld|sl>` (the tile sweep, vl = tile T),
`g_m<L>_k<Uk>_p<Up>_c<Uc>_<ld|sl>` (script). `ld` = every tap is a load,
`sl` = one load and two slides per kernel row, with the load of the next row
between them.

How to run (from `nchw/`):

```bash
./step2_tiles.sh && ./step4_unroll.sh          # steps 2 and 4
python3 pluto_probe.py --grid --jobs 2         # step 5 (skips runs already done)
python3 pluto2rvv.py && python3 gen_kernels.py --set missing
./build_spike.sh && ./run_spike.sh             # fp32; SEWS="32 16" for fp16 too
python3 rank.py --vlen 512 --top 10
```

Bias: the sums start at the bias with one `vfmv.v.f` per sum register, with
no store to `O` and load back (the user's correction). The store stays only
where Pluto's own schedule puts the bias in a separate nest (`p_sk_*`,
`p_fix_*`).

Status:

- [x] All steps above. fp32, VLEN 128 to 4096: 0 FAIL; every kernel PASS
      except the fixed-vl ones whose tile is above VLMAX (SKIP: 6 at 128, 3 at
      256, 1 at 512).
- [x] Spike ranking (`python3 rank.py --vlen N`): the winner is the LMUL with
      VLMAX = 32 (the whole row) plus the most unrolling that fits: m8 Uk=3
      (Pluto) at 128, m4 Uk=6 (Pluto) at 256, m2 Uk=8 Uc=2 slides (script)
      at 512, m1 Uk=8 Up=2 (script) from 1024 up (the same counts at 1024,
      2048, 4096, because vl stops at 32).
- [x] Stream (flat) against classic, Spike instruction counts, fp32, best
      kernel of each; the stream needs the compaction to NCHW on top
      (`nchw/compare/compact_cost.c`: scalar 111,777, vector 17,676):

      | VLEN | stream | + vector compact | classic |
      |---|---|---|---|
      | 128 | 897,623 | 915,299 | 870,445 |
      | 256 | 448,976 | 466,652 | 763,089 |
      | 512 | 237,848 | 255,524 | 692,963 |
      | 1024 | 132,284 | 149,960 | 659,319 |
      | 2048 | 79,502 | 97,178 | 659,319 |
      | 4096 | 53,111 | 70,787 | 659,319 |

      Where both fill their registers (VLMAX <= 32), the classic needs 5-10%
      fewer instructions (1024 positions per channel instead of 1088, and the
      reuse of input rows across output rows). Above that the classic is
      capped at vl = 32. Instruction counts, not cycles: the FPGA decides.
- [ ] Put the classic test into `~/ara/apps` (fp32) for the FPGA builds.
- [ ] FPGA: cycles per kernel.

## Update, 2026-10-14: every vector kernel is based on a Pluto output

Rule: each vectorized implementation is derived from a scalar unrolled file
that Pluto produced. Only what Pluto cannot produce is written by
`gen_kernels.py`. This replaces the first-phase set described in the next
section; the files and the test are the same.

| File in `~/pluto_work/conv/dse/` | What it is |
|---|---|
| `PLUTO_UNROLL_MAP.md` | What unrolling Pluto can and cannot produce, measured on 79 runs |
| `pluto_probe.py`, `pluto/<name>/` | Runs Pluto for one (schedule, tile sizes, factor) and measures the result; one folder per run with `out.c` |
| `pluto2rvv.py` | Vectorizes every Pluto output: `kernels_pluto/p_<name>_m<L>_<ld\|sl>.c`, table in `kernels_pluto.c` |
| `gen_kernels.py --set missing` | The kernels Pluto cannot produce: `kernels/g_*.c`, table in `kernels.c` |
| `rvv_emit.py` | The vector statements both use, with the load/slide rule |
| `rank.py` | Ranks the kernels of one Spike run and marks identical machine code |

Load/slide rule (slides mode), per input channel: load the first tap of a row,
start one `vfmacc` on it, issue the two slides together, issue the load of the
next row, then the remaining `vfmacc`. Four input registers are used in turn.
Registers: (sums + 1) x LMUL <= 32 with loads, (sums + 4) x LMUL <= 32 with
slides, so there is no slides kernel at m8.

Status:

- [x] 397 kernels vectorized from 76 Pluto runs (3 runs have no vector loop).
- [x] 71 script kernels for what Pluto cannot produce: Uk 16 to 31, `c`
      unrolled without `k`, different factors on `k` and `c`.
- [x] All 468 pass on Spike in fp32 and fp16 at VLEN 128, 256, 512, 1024,
      2048, 4096 (`build/results_spike.tsv`).
- [x] Spike ranking (`python3 rank.py`): the first five are all from Pluto,
      m8 with loads and 3 sums, led by `p_id_k1_c1_u3_m8_ld`. Spike counts
      instructions, so this favours the largest LMUL by construction.
- [ ] Put the test into `~/ara/apps` as two apps (fp32 and fp16) and measure
      on the FPGA; the order of loads and slides only shows there.
- [ ] Bias: these kernels still write the bias to `F` and load it back into
      the sum registers (`vfmv` + `vse`, then `vle`). In the classic kernels
      this was replaced by one `vfmv.v.f` per sum register (the user's
      correction, 2026-10-14); the same change is still to be made here.
- Sweep script: `run_spike.sh` (fp32 and fp16, 2 runs at a time).

## Update, 2026-10-13: the variants are generated, not produced by Pluto

A variant is now defined by (LMUL, Uk, Uc, Ur, Us, loads or slides). It uses
dynamic strips, so it does not depend on VLEN, and the element type is a build
switch. Pluto cannot produce these variants: it has one unroll factor for all
loops and no slides. A generator writes them instead, which covers steps 1 to 4
below for this family of kernels.

Everything is in `~/pluto_work/conv/dse/`:

| File | What it is |
|---|---|
| `gen_kernels.py` | Generator: one inline-asm C function per configuration |
| `kernels/<name>.c` | Generated, one file per kernel (40 to 410 lines); currently the first-phase set of 120. The name gives the variant: `m8_k3_c1_r3_s3_sl` is LMUL 8, Uk 3, Uc 1, Ur 3, Us 3, slides (`ld` = loads) |
| `kernels.c` | Generated table of all the kernels |
| `dse.h`, `main.c` | The test: every kernel against a scalar integer reference, exact compare, two data sets |
| `build_spike.sh` | Builds `build/dse_fp32.spike` and `build/dse_fp16.spike` with the Ara flags; touches nothing under `~/ara` |
| `build/results_spike.tsv`, `build/run_*.log` | Spike results per type and VLEN |

```bash
cd ~/pluto_work/conv/dse
python3 gen_kernels.py --set phase1      # or --set smoke, or --cfg 4,3,1,3,3,slides
./build_spike.sh
~/ara/install/riscv-isa-sim/bin/spike --isa=rv64gcv_zfh --varch=vlen:512,elen:64 build/dse_fp32.spike
```

The list of candidates is `all_dynamic.jsonl.gz` in
`~/Downloads/dynamic_convolution_dse.zip`: 73,728 descriptions, a list only.
Each generated kernel carries its `raw_index`, which is its row in that list.

Kernel structure: `k` block of Uk, strip (`vsetvli`), `c`, `r`, `s`, vector
statements. The Uk sums are in register groups `v0`, `vL`, `v2L`, ... and the
input in group `v(Uk*L)`, so a variant needs (Uk + 1) x LMUL <= 32. Uc, Ur, Us
are plain unrolls written in order, so each sum keeps its `c`, `r`, `s` order.

First-phase set (`--set phase1`): every LMUL, every Uk that fits (31, 15, 7,
3), loads and slides, with the 9 taps written out (112 kernels), plus the same
structure with every loop kept, for comparison (8 kernels).

Status:

- [x] Generator and test written.
- [x] Small set of 39 kernels that walks every branch of the generator
      (leftovers in `k`, `c`, `r`, `s`; slides in a loop): all pass.
- [x] First-phase set of 120 kernels: all pass in fp32 and fp16 at VLEN 128,
      256, 512, 1024, 2048 and 4096.
- [x] The test catches errors: three bugs injected in a scratch copy (wrong
      element entering a slide, wrong row in one tap, a sum stored to the wrong
      channel) made exactly those three kernels fail.
- [ ] Put the test into `~/ara/apps` as two apps (fp32 and fp16) for the FPGA
      builds.
- [ ] FPGA: cycles per kernel. The test already prints the cycle CSR per
      kernel and per data set.
- [ ] Check on Ara that the slide in place works. The generated slides use the
      same register group as source and destination; this is correct on Spike,
      but the existing `fconv3d` kernels always slide into another register.
      The alternative needs a second input group, which lowers the largest Uk
      by one.
- [ ] Later sets: Uc above 1, slides between rows, several sums per output.

Findings:

- The compiler already unrolls the `r` and `s` loops (3 iterations each) by
  itself. In the loads mode a kernel with those loops kept and one with the 9
  taps written out compile to identical machine code (4 such pairs in the
  first-phase set, 116 distinct kernels out of 120). So Ur and Us are not real
  axes for loads.
- On Spike the cycle CSR counts instructions, so its numbers cannot rank the
  variants.

## Where things are

| What | Where |
|---|---|
| Pluto scalar input | `~/pluto_work/conv/conv_nchw_stream.c` |
| Test app | `~/ara/apps/pluto_conv_stream/` (`main.c`, `kernel/conv_nchw_stream.c`, `kernel/conv_nchw_stream.h`) |
| Existing kernel used for comparison | `fconv3d_CHx3x3_f32`, symlinked from `conv_layer32/kernel/` |
| Pluto cheatsheet | `~/pluto_work/PLUTO_CHEATSHEET.md` |

Run the test on Spike:

```bash
cd ~/ara/apps
make bin/pluto_conv_stream.spike
make spike-run-pluto_conv_stream RISCV_SIM_OPT="--isa=rv64gcv_zfh --varch=vlen:512,elen:64"
```

The test computes the layer with a scalar reference (written from the
definition, on the unpadded input), with `fconv3d_CHx3x3_f32`, and with each
stream kernel followed by `compact_stream_output()`. It compares them element by
element with exact equality, on two data sets, and exits non-zero on any
mismatch. Adding a kernel is one prototype in the header and one
`check_stream(...)` line in `run_case()`.

## State today

| Kernel | What it is | Spike result |
|---|---|---|
| `conv_nchw_stream` | fixed tile of 16, `e32, m1` | passes at VLEN 512 and above; fails below, because the tile needs `vl = 16` |
| `conv_nchw_stream_dyn` | dynamic strips, `e32, m1` | passes at VLEN 128 to 4096 |
| `conv_nchw_stream_dyn_m8` | dynamic strips, `e32, m8` | written, not yet in the header or the test |
| `conv_nchw_stream_is` | strip, `c`, `r`, `s`, `k` order (Appendix A) | passes at VLEN 128 to 4096; tested in a scratch copy only |
| `conv_nchw_stream_scatter` | loop over input positions (Appendix B) | passes at VLEN 128 to 4096; tested in a scratch copy only |

In the first two kernels the load and the store of the sum are already hoisted
to the strip level.

## Rules every kernel must respect

1. **Use the `vl` that `vsetvli` returns.** Dynamic strips make one kernel per
   (SEW, LMUL) correct at every VLEN. A fixed tile is correct only when it
   equals what `vsetvli` gives on that bitstream.
2. **Keep SEW the same in three places:** the array type, the `e16`/`e32` in
   `vsetvli`, and the `vle`/`vse` mnemonic. The scalar weight type must match.
3. **Register numbers must be multiples of LMUL.** At m8 only `v0`, `v8`, `v16`,
   `v24` exist as groups.
4. **Count the register groups.** There are 32/LMUL. One holds the input, the
   rest hold sums. A kernel that uses a mask keeps `v0` for the mask, which
   leaves one group fewer.
5. **Set the bias exactly once per output element,** before any tap is added.

## Step 0: get the file building again

- [ ] Remove the stray `S` after `{` on lines 90 and 126 of
      `kernel/conv_nchw_stream.c`.
- [ ] Add `conv_nchw_stream_dyn_m8` to the header and to `run_case()`, and run
      it on Spike.

## Step 1: one source for SEW, LMUL and layer shape

This replaces the hand copies. It gives 8 kernels (2 types x 4 LMUL) for all 48
configurations, and it is needed before step 3a can be tested.

- [ ] Replace the literals (31, 34, 1088) with `C`, `K`, `P`, `Q`, `WP`, `S`.
- [ ] SEW switch: array type, `eNN`, `vleNN`/`vseNN`.
- [ ] LMUL switch: the `mN` in `vsetvli` and the register numbers.
- [ ] Test, fp16: compare against `fconv3d_CHx3x3_f16` (in
      `conv_layer16only/kernel/`, as `fconv_cmp` does).
- [ ] Test, fp16: rescale the second data set. fp16 sums are exact only below
      2048 steps; the current set goes far above that. The Pluto integer
      pattern is already fine.
- [ ] Test: add a layer with odd sizes (for example P=Q=5 or 7). Today the short
      last strip is exercised only at VLEN=4096, because 1088 divides evenly at
      every smaller VLEN.
- [ ] Test: run every LMUL at every VLEN from 256 to 4096. Spike refuses 8192.

## Step 2: unroll-and-jam on `k` (UK)

UK sums are kept in registers and all use one loaded input vector. The UK
`vfmacc` lines are written out by hand, each with its own register. Each output
channel keeps its own sum, so results are identical to UK=1.

| LMUL | Register groups | Largest UK |
|---|---|---|
| m1 | 32 | 31 |
| m2 | 16 | 15 |
| m4 | 8 | 7 |
| m8 | 4 | 3 |

- [ ] UK = 2, 4, 8, 16 where the table allows it.
- [ ] A remainder block when UK does not divide K (UK=3 with K=32).
- [ ] Keep the LMUL-only kernels next to these: LMUL and UK draw on the same
      registers, and that is the comparison to make on the board.

## Step 3: input stationary

### 3a. Let Pluto choose with `--rar` only, then vectorize what it gives

`--rar` makes Pluto count input reuse, and on some shapes it changes the loop
order. Each changed order is a new kernel to vectorize.

Two conditions:

- **No `--pet`.** With `--pet` the flag is silently ignored (dependences stay at
  11 instead of 18).
- **The result depends on the layer sizes.** Pluto decides from the extents of
  the loops, not from wanting the input in a register.

Commands, one folder per shape:

```bash
cd ~/pluto_work/conv && mkdir -p work_rar_K64_C8_P4 && cd work_rar_K64_C8_P4
gcc -E -P -DB=1 -DC=8 -DK=64 -DP=4 -DQ=4 ../conv_nchw_stream.c -o input.c
printf '32\n16\n65\n193\n64\n' > tile.sizes      # line 2 is the tile of t
~/pluto/polycc input.c --noparallel --nounrolljam --rar --debug -o out.c > out.log 2>&1
grep 'T(S2)' out.log | tail -1                  # the loop order Pluto chose
gcc -w input.c -o in.bin && gcc -w out.c -o out.bin && ./in.bin && ./out.bin
```

Run the same without `--rar` and compare the two `T(S2)` lines. The tile sizes
follow Pluto's loop order for that run, so check in the log that the 16 landed
on `t`.

Orders found so far (`r` and `s` appear skewed in Pluto's output, as `2c+r` and
`6c+2r+s`):

| Shape | Without `--rar` | With `--rar` |
|---|---|---|
| K=32, C=32, P=Q=32 (pilot) | `k, c, r, s, t` | no change |
| K=32, C=64, P=Q=32 | `k, c, r, s, t` | no change |
| K=64, C=64, P=Q=4 | not run | `k, c, r, s, t` |
| K=64, C=32, P=Q=32 | `k, c, r, s, t` | `c, k, r, s, t` |
| K=64, C=8, P=Q=8 | `k, c, r, s, t` | `c, k, r, s, t` |
| K=64, C=8, P=Q=4 | `k, c, r, s, t` | `c, r, s, k, t` |
| K=128, C=16, P=Q=4 | not run | `c, r, s, k, t` |
| K=256, C=4, P=Q=2 | `k, c, r, s, t` | `c, r, s, k, t` |

Two new orders come out of this:

- **`c, r, s, k, t`.** With the tile on `t`, Pluto's nest for K=64, C=8, P=Q=4
  is strip, `c`, `r`, `s`, `k`, then the vector loop. One loaded input vector is
  used by every output channel. This is the loop nest of Appendix A.
- **`c, k, r, s, t`.** The current kernel with `c` moved outermost. The sum can
  no longer stay in a register across `c`, so it is loaded and stored once per
  (`c`, `k`, strip). Not written yet.

- [ ] For every layer shape of interest, run with and without `--rar` and add
      the result to the table above.
- [ ] Check each Pluto output natively (the two checksums must match).
- [ ] Vectorize `c, r, s, k, t` from Appendix A, with the shape as parameters,
      and test it on the shapes where Pluto chose it.
- [ ] Write, vectorize and test `c, k, r, s, t`.

### 3b. Strict form: loop over input positions

Each piece of input is loaded once, everything it contributes to (all `k`, all 9
taps) is added and stored, then the loop moves on. `--rar` did not produce this
in any run, and when the scalar form is given to Pluto with `--identity --tile`
it picks `s` (3 iterations) as the vector loop. So this one is written by hand.
The code is in Appendix B.

Tap `(r,s)` of input position `u` belongs to output position `u - r*WP - s`. The
first input positions therefore contribute to positions before the stream, so
the output buffer needs a guard of `2*WP + 2` positions in front.

- [ ] Move Appendix B into the app.
- [ ] Give it a compact step that reads the guarded buffer directly, in place of
      the test-only copy at the end of the function.

### 3c. Combine with UK

- [ ] Apply step 2 to the orders from 3a, so several sums stay in registers
      while one input vector is shared.

## Step 4: nine taps written out

- [ ] Unroll `r` and `s` into 9 written-out taps.
- [ ] Try slides in place of three loads per row, as `fconv3d_CHx3x3_f32` does.

Splitting one sum into several changes the order of the additions, so fp16
results may differ in the last bit. Such a version needs a tolerance compare.

## Step 5: compaction

- [ ] Vectorize the copy (it is a scalar loop today).
- [ ] Mask and compress inside the kernel, modelled on
      `fconv3d_CHx3x3_f16_stream`. This one uses `v0` as the mask.
- [ ] No compaction: write the stream at offset `WP + 1` of the next layer's
      padded input. By the index arithmetic the two garbage positions per row
      land on that layer's left and right padding, so they only need zeroing.
      Not tested yet.

## Step 6: weight layout

- [ ] Store weights as `W[c][r][s][k]`, so the UK weights of one tap are
      adjacent. Today they are `C*9` elements apart.

## Facts this plan relies on

- **The 48 tile variants are one kernel.** They differ only in the tile size,
  which is what `vsetvli` returns at run time.
- **Pluto does not accept `asm volatile` inside the SCoP.** It is fine outside.
  Pluto reorders the scalar code; the vector statements are written afterwards.
- **Pluto has no model of the machine.** It keeps uses of the same written
  element close together, which gives the output-stationary order by default.
- **Spike refuses VLEN above 4096,** so the 8192 bitstream cannot be checked
  there. Dynamic-strip kernels do not depend on VLEN.
- **Spike's cycle counter counts instructions.** It cannot rank LMUL against
  UK.

## Appendix A: kernel for the order strip, `c`, `r`, `s`, `k` (tested)

Pilot shape, `e32, m1`. The scalar bias pass comes first.

```c
void conv_nchw_stream_is(void)
{
  int k, t, c, r, s;
  int lbv;
  size_t avl, vl;
  for (k=0;k<=31;k++) {
    for (t=0;t<S;t++) {
      F[0][k][t] = bias[k];
    }
  }
  for (lbv=0;lbv<S;lbv+=(int)vl) {
    avl = (size_t)(S - lbv);
    asm volatile(
        "vsetvli %0, %1, e32, m1, ta, ma"
        : "=r"(vl)
        : "r"(avl)
    );
    for (c=0;c<=31;c++) {
      for (r=0;r<=2;r++) {
        for (s=0;s<=2;s++) {
          // v1 = I[0][c][lbv + 34*r + s ...]: loaded once, used by all 32 output channels
          asm volatile("vle32.v v1, (%0)" :: "r"(&I[0][c][lbv + 34 * r + s]));
          for (k=0;k<=31;k++) {
            asm volatile("vle32.v v0, (%0)" :: "r"(&F[0][k][lbv]));
            asm volatile("vfmacc.vf v0, %0, v1" :: "f"(W[k][c][r][s]));
            asm volatile("vse32.v v0, (%0)" :: "r"(&F[0][k][lbv]));
          }
        }
      }
    }
  }
}
```

## Appendix B: kernel that loops over input positions (tested)

Pilot shape, `e32, m1`. The last loop is for the test only: it puts the real
stream where `compact_stream_output()` reads it.

```c
#define STREAM_GUARD (2 * WP + 2)       // 70: the largest tap offset
#define STREAM_IN ((P + 2) * WP + 2)    // 1158: input positions per channel
float Fp[B][K][STREAM_GUARD + STREAM_IN];

void conv_nchw_stream_scatter(void)
{
  int k, t, c, r, s;
  int lbv;
  size_t avl, vl;
  for (k=0;k<=31;k++) {
    for (t=0;t<STREAM_GUARD + STREAM_IN;t++) {
      Fp[0][k][t] = bias[k];
    }
  }
  for (c=0;c<=31;c++) {
    for (lbv=0;lbv<STREAM_IN;lbv+=(int)vl) {
      avl = (size_t)(STREAM_IN - lbv);
      asm volatile(
          "vsetvli %0, %1, e32, m1, ta, ma"
          : "=r"(vl)
          : "r"(avl)
      );
      // v1 = I[0][c][lbv..lbv+vl-1]: this piece of the input, loaded once
      asm volatile("vle32.v v1, (%0)" :: "r"(&I[0][c][lbv]));
      for (r=0;r<=2;r++) {
        for (s=0;s<=2;s++) {
          for (k=0;k<=31;k++) {
            asm volatile("vle32.v v0, (%0)" :: "r"(&Fp[0][k][STREAM_GUARD + lbv - 34 * r - s]));
            asm volatile("vfmacc.vf v0, %0, v1" :: "f"(W[k][c][r][s]));
            asm volatile("vse32.v v0, (%0)" :: "r"(&Fp[0][k][STREAM_GUARD + lbv - 34 * r - s]));
          }
        }
      }
    }
  }
  for (k=0;k<=31;k++) {
    for (t=0;t<S;t++) {
      F[0][k][t] = Fp[0][k][STREAM_GUARD + t];
    }
  }
}
```

Both kernels keep the order of the additions for every output element (`c`,
then `r`, then `s`), so they give the same results as the reference.
