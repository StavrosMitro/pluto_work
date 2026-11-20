> **2026-10-26 update:** Spike testing is complete at VLEN256/4096:19,417 PASS,3 expected SKIP,0 FAIL. [Best-case IS versus OS and load/store counts](spike/best_cases/RESULTS.md) covers32 selected profiles with one dataset and both layers. No additional VLENs or top-six memory sweep was run. See also [full instruction results](spike/RESULTS.md) and [matched scheduling controls](spike/matched_controls/RESULTS.md). No FPGA deployment has occurred.

# Input-stationary convolution preparation

This is an isolated preparation tree. Existing FPGA measurements, selected kernels,
production binaries and plots are unchanged. The original preparation stage used no
board, SD, UART, JTAG, or Spike; subsequent Spike testing is linked above.
The final counts and acceptance results are generated in [RESULTS.md](RESULTS.md).

## Three paths

| Path | Scalar source | SIMD axis | Input retained across output-channel loops | Arithmetic |
|---|---|---|---|---|
| NCHW | `../nchw/input_stationary/conv.c` | Spatial `q` | Input vector | Vector/scalar FMA |
| NCHWc output-vector | `../nchwc/input_stationary/output_vector/conv.c` | Output channels `kk` | Scalar input | Vector/scalar FMA |
| NCHWc input-vector | `../nchwc/input_stationary/input_vector/conv.c` | Input channels `cc` | Input vector | Vector multiply/FMA + ordered vector reduction |

Both `conv1_2` (C=K=32, P=Q=32) and `conv2_2` (C=K=64, P=Q=16) are included.
NCHWc uses B8/B16/B32 for both layers and B64 additionally for conv2_2.
All layouts retain their existing physical tensor arrangements. The input-vector path
therefore uses **strided weight loads** along `cc` in W[kb][cb][r][s][cc][kk].
It includes no hidden weight packing or layout conversion in the measured kernel.

### Full channel blocks are NHWC

For the studied layers C=K. At B=C=K (B32 for conv1_2, B64 for conv2_2),
CB=KB=1: input/output are physically NHWC after removing singleton dimensions,
and weights are [R][S][C][K]. Use **NHWC (NCHWc, B=C=K)** when interpreting or
presenting these cases; historical `nchwc` source names do not denote a separate
layout here. B=C alone would not eliminate KB for arbitrary unequal C and K.
Dynamic channel strip-mining adapts VL without requiring smaller physical channel
blocks solely to match VLEN/LMUL. The observed preference for full blocks concerns
the measured cases, not a universal claim about cache/locality blocking. Physical
layout, SIMD axis and IS/OS register lifetimes are separate choices; layout channel
blocking also differs from register blocking. See [presentation notes](../../docs/conv/PRESENTATION_NOTES.md).

Input-stationary here has a stated scope: retain input for multiple output channels,
for a fixed filter tap and spatial position. The 3x3 tap loops remain outside the
input-position loops in the scalar specification. This does not claim one input load
per tensor element for the entire layer; overlapping windows still revisit inputs.

Where the live-register budget permits, several products for the same output are
accumulated in a vector register and reduced once per MAC block. Otherwise the streaming
form reduces each product vector immediately, leaving more registers for retained inputs.
The strategy is recorded by `deferred_reduction_blocks` and `ordered_reduction_instructions`.
Ordered reduction preserves lane order within each reduction. Separate FP32 multiply
and reduction need not be bitwise equal to fused FP32 FMA. Pluto/unroll can also change
reduction order. Exact correctness claims concern the established small-integer benchmark
inputs, whose products and sums are exactly representable in FP32. These claims do not
establish bitwise agreement on arbitrary floating-point inputs.

## Authentic scheduling and finite search grid

`prepare.py` runs the installed `~/pluto/polycc` on preprocessed scalar sources.
Every case retains the command, tile sizes, pre-tiling and final schedule, output C,
logs, output hash and resource status under each path's `grid/` directory.

Two schedule families are used:

* `preserved`: `--identity --nointratileopt`, starting from the IS source order.
* `scheduled`: the free Pluto scheduler and its intra-tile optimization.

Tiling can change the reuse scope even in the preserved family. Neither the source
name nor `--identity` by itself proves input retention in the final code.

The finite grid covers **every integer Pluto ufactor 1–32**, and **1–64 for B64**,
with three tile profiles per family: `full` channel tiles, `channel` tiles at the
sweep factor, and `spatial` row tiles at the sweep factor. SIMD tiles span the full
q/B dimension. Additional default-tile u1 probes establish each tilable band.
It is not an enumeration of every possible schedule, arbitrary tile size or
independent integer tuple over all loops.

Pluto's command ufactor is not assumed to equal any particular loop's realized
unroll. `actual_unroll_*` records the maximum number of distinct constant offsets
sharing the same affine variable coefficients in a contiguous MAC block. The SIMD
axis step is recorded separately. These fields describe emitted code, not guessed
unroll labels.

Tile sizes are mapped from the actual pre-tiling schedule and tilable band. A local
Pluto implementation detail matters: `lib/tile.c:read_tile_sizes` reports the full
band width but **consumes no tile-size entry for constant/scalar schedule dimensions**.
The files contain entries for loop dimensions only. Initial diagnostic pilots in
`pluto/` are retained as investigation artifacts; the final grid uses `grid/`.

`vectorize.py` lowers the real Pluto AST, never substitutes an unrelated hand-written
kernel. The vector-lowering pass can interchange an independent output-coordinate
SIMD loop with reduction-only loops if its bounds are invariant. This pass is explicitly
counted as `independent_output_simd_interchanges`, separate from Pluto's recorded schedule.
State-carrying cleanup loops are not interchanged.

Invariant-input hoists are allowed only when every input-index variable is unchanged
throughout the loop. Output accumulators may be carried across a whole reduction only
when the complete, nonduplicated reduction-coordinate set is proven. Other contiguous
MAC blocks can retain partial accumulators. The CSV records actual unroll offsets,
register budgets, reuse proofs and complete OS convergence separately.

LMUL 1/2/4/8 are all attempted. Aligned vector groups must fit in 32 physical registers.
The dot path additionally reserves v31 as a single-element ordered-reduction seed;
its seed/destination instructions do not require an LMUL-sized destination group.
Scalar input/accumulator caches have separate conservative FP register limits.
`NoFit`, unsupported code, Pluto resource failures, source-size budgets and exact-source
duplicates are all explicit in `exclusions.json`; none are counted as a successful kernel.
A >1.2 MB live parse source, after affine-provably-empty loop regions are removed,
is recorded as a parser source-budget exclusion, not a register proof. Original and
live source sizes and removed-region counts are recorded. Empty-loop initializers
are preserved, and adjacent initializer/cleanup pairs are normalized without changing
loop semantics. Large-scalar checksum validation is in `prestrip_validation.json`.

Modes are loads/slides for NCHW and loads/double-buffered weights for NCHWc.
`slide_instructions` and `double_buffered_weight_prefetches` state whether those operations
actually survived. A mode name alone does not prove useful sliding/prefetch.
Future board selection can favor NCHWc db cases as previously requested; preparation
also retains distinct ld baselines. No new board measurements are taken in this step.

## Bias and memory traffic

The scalar source initializes bias outside the SCoP to avoid treating initialization
as a scheduling constraint. Vectorized kernels use bias at the first contribution;
the scalar initialization pass is **not** copied into FPGA kernels.

NCHW broadcasts a scalar bias. Output-vector NCHWc needs the actual vector of channel
biases; several spatial accumulators sharing that vector use one load and `vmv.v.v`
copies where the initialization predicate is identical. Input-vector NCHWc seeds a scalar
output sum with its channel bias. Different channel biases cannot be replaced by an
arbitrary common value just to remove loads.

`semantic_traffic.csv` counts operations in the scalar RVV model: input/weight/bias
elements, partial output reads/writes, MAC elements and ordered reductions. It does
not count cache misses, bus transactions, compiler scalar-load hoisting, vector-register
traffic or FPGA cycles. In particular the compiler may reuse scalar operands beyond
these source-operation counts. `traffic_signatures.json` groups identical counts;
equal traffic is not proof of identical code, reduction order or performance.

This lets us test the expected trade-off: channel IS reduces input traffic while
partial outputs may be loaded and stored repeatedly. Full OS convergence retains
outputs and writes them only once. Unrolling may yield partial combinations of both.

For context, FP32 weights occupy 36 KiB in conv1_2 and 144 KiB in conv2_2; padded inputs
occupy 144.5 KiB and 81 KiB respectively. Weight-stationary usefulness is a reuse/bandwidth
question, not determined solely by calling the weights "few". This preparation implements
the requested input-stationary alternatives only.

## Acceptance and reproducibility

1. `python3 input_stationary/prepare.py`
2. `python3 input_stationary/vectorize.py`
3. `python3 input_stationary/check.py`
4. `python3 input_stationary/build.py`
5. `python3 input_stationary/report.py`

The `--pilot` forms of prepare/vectorize/check are diagnostic subsets. `compiler_probe.py`
checks representative actual RVV assembly separately. Final acceptance uses the full
manifest and exact generated-source hashes, not pilot counts.

The host checker preserves the existing independent integer-reference harnesses,
the two established integer datasets, poisoned outputs and exact elementwise comparison.
It models unit/strided vector loads/stores, FMA, slides, multiplication, ordered reduction
and scalar/vector moves. Each output load asserts that the element has already been
written by this kernel. MAC count must exactly equal C*K*P*Q*9.
VLEN 128/256/512/1024/8192 cover every effective FP32 strip capacity from 4 elements
through the maximum 64-element dimension, for all LMULs, including configurations
that production eligibility would skip. Larger intermediate VLENs already fit all axes.
Host `-march=native` enables hardware FP32 FMA for the explicit `fmaf` model and is
unrelated to the RISC-V target flags. No host cycle counts are interpreted as FPGA results.

The initial unroll pilot caught a cleanup-state/invariant-input fault; retained failing
host evidence and its diagnosis are in `regression_evidence/`. Only final successful
source-hash-matched validation can enter the binary build.

FPGA harnesses default to **one dataset**, preserve cycle measurement around the kernel,
and skip an LMUL only if it cannot increase VL beyond the preceding LMUL for that kernel's
observed maximum AVL. Host correctness checks deliberately bypass that selection.
Batches contain at most 160 kernels and remain separate from existing production images.
Target ISA `rv64imafc_zve64f`, ABI lp64, FP32, stack `0x5FF00000`; each linked image is
disassembled and checked for double instructions. `binary_audit.json` records scalar
FP loads/stores through sp, which may indicate spills and weaken source-level retention.

At most **two heavy compiler/Pluto/model processes** run across these tools, each limited
to 2 GiB. Shared local process slots and whole-process-group timeout cleanup enforce this.
No generated binary has been run on the FPGA. `catalog.json` contains image hashes and
commands ready for a later hardware-measurement step.

`image_tables.json` verifies serialized call-table entries, names/function addresses,
LMUL/mode/AVL fields and stack symbol against each image. `measurement_plan.json` is
an **offline** inventory for the six existing bitstreams: one dataset, db NCHWc selection,
LMUL eligibility and at most 50 kernels per dose, preserving the previous 60 s ordinary
dose limit. It executes nothing. The existing production runner does not recognize IS
image names/counts; adapting it and deploying to SD belong to the later hardware step.

Large unrolls exceeded the original 180 s compiler limit for a host-model batch.
`host_helpers.h` now shares out-of-line RVV-operation implementations (strict FP32 FMA
and ordered sums); the generated FPGA sources are unchanged. The host register bank
is bounded to the study's 64-element axes with an explicit VL assertion. Previously
completed checks are reused only after reconstructing the exact earlier model,
harness, flags and header digest. Both model implementations and targeted three-path
acceptance are pinned in `host_model_provenance.json`. This compiler timeout is not
a numerical kernel FAIL or an FPGA timeout.

The source pool and FPGA inventory have separate counts. Every accepted source is
validated at all five VLEN models. `build.py` omits a larger-LMUL source from FPGA
images only if the preceding LMUL already covers its maximum AVL on **every**
available bitstream. Those sources stay in the pool and are listed as
`NOT_BUILT_ALWAYS_SKIP` in `fpga_exclusions.json`; they are not NoFit, failures or
missing measurements. `catalog.json` pins the six target VLENs and compiled count.
