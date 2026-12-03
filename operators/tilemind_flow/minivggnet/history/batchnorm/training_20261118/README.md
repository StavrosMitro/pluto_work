# Spatial batch normalization: fresh training-forward experiment

The bitwise results below describe these historical runs. The current
batchnorm acceptance criterion is numerical agreement within documented
tolerances, with FMA and unordered reductions allowed. See the
[Pluto batchnorm flow](../../../../../pluto_flow/minivggnet/BATCHNORM.md).

NCHW, batch 32, FP32 accumulation. `bn1_bn2` uses C=32, S=1024;
`bn3_bn4` uses C=64, S=256. Each pair shares the same geometry.

- `scalar.c`: supplied two-pass algorithm specialized to each shape.
- `pluto_input.c`: equivalent form exposing sum, squared differences and
  inverse standard deviation as three per-channel scratch arrays for PET.
- `fused.c`: actual Pluto max-fusion output, without vector/order optimization.
- `reordered_vector.c`: actual max-fusion output with intratile optimization
  and vector pragmas enabled, explicitly without tiling.
- `tilemind_input.c`: equivalent NCHW array view of that retained schedule.
- `tiled.c`: actual TileMind-selected, stock Pluto tiled output.
- `simple.c`: explicit RVV assembly over that retained tiled schedule.
- `provenance.json`: commands, raw output links, source hashes and native checks.

The scalar keeps sequential batch/spatial reductions, biased batch variance,
EMA running mean, Bessel-corrected running variance, saved x_norm and affine
output. Accumulation is float. The original EPSILON literal `0.00001` is
retained, including its double intermediate before conversion for sqrtf.
No inference or backward implementation is included.

## Observed schedule

Pluto chooses channel outermost, with batch then contiguous spatial elements
inside each phase. Mean reduction completes before squared differences;
variance completes before normalization. These dependent reductions remain
separate passes. The EMA updates join the channel scope. x_norm and output
share a spatial loop, marked with `#pragma ivdep` and `#pragma vector always`.
The reduction loops are not marked as parallel vector loops.

The first normalization sample is emitted separately; the remaining samples
use a shifted batch iterator. Read its address expression to recover n rather
than interpreting the shifted iterator as an array index directly. sqrtf is
still evaluated once per channel/sample, matching the supplied scalar scope.

Pragmas are compiler hints, not generated RVV assembly. The separate simple.c
now contains explicit assembly. No register blocking or FPGA BN measurements
were present at that initial simple stage. Register-blocked sources are now
available as described below; FPGA measurements started after max pooling.

## Simple RVV

Both simple kernels retain the actual TileMind/Pluto tiles and phase order.
The simple.c files are maintained directly by hand. The former template
generator was removed; scripts only compile, validate or audit these kernels.
They use e32/m1 strip mining, contiguous spatial loads/stores, and ordered
`vfredosum.vs` for sum and squared-difference reductions. The reduction seed
is carried between chunks, preserving the scalar FP32 addition order.
Subtraction, multiplication and addition remain separate instructions: no FMA
or unordered reduction is introduced. Per-channel zeroing, mean/variance
scaling and both EMA updates stay in scalar C. Saved x_norm and affine output
use vector instructions.
The already-computed x_norm vector feeds output directly without a reload.

Scalar loops, addresses and the sqrtf/reciprocal stay in C. The inverse standard
deviation is computed once per channel and reused for all 32 samples, removing
992 repeated sqrt/reciprocal pairs in bn1/bn2 and 1,984 in bn3/bn4 per call.
No extra scope blocks wrap the reduction loops. No vector division
or vector sqrt instruction is used. The original epsilon expression is
retained; the no-D target requires scalar software-double helpers for that
expression, not double accumulation. Validation builds those LLVM compiler-rt
helpers for lp64 rather than mixing libraries with incompatible floating ABIs.
The checks use default round-to-nearest mode and ignore libm errno.

Each data asm declares its vector writes and memory effects; configuration
asm has no memory clobber. Constant configurations are outside spatial loops,
and adjacent phases reuse their configuration where valid. The final batch
loop contains neither sqrt/reciprocal nor vector configuration. Configuration
is restored after sqrt/reciprocal, since scalar helper calls may change vector
state. No vector value is held across a call. No vl=1 configuration is used
for per-channel work.

The RVV test harness compares full output, x_norm, mean, variance, both EMA
arrays, sum, squared sum and inv_std bitwise against native results of the
actual tiled C. Native fixtures also check its six observable arrays against
the original scalar on every dataset. Five finite datasets cover zero
variance, offset periodic values, random values and small/large amplitudes.

[Spike checks](../../../../experiments/operators/batchnorm_training_20261118/rvv_checks/CHECKS.json)
and [assembly/clobber audit](../../../../experiments/operators/batchnorm_training_20261118/RVV_AUDIT.json).

## Inner-loop register blocking

The user-requested [unroll.py](../../../../experiments/operators/batchnorm_training_20261118/unroll.py)
reads the hand-maintained simple.c without modifying it. It expands only the
four inner SIMD-strip loops: sum, squared differences, peeled first-sample
normalization, and remaining-sample normalization. The outer channel, batch
and LLC tile loops stay intact. Scalar channel operations and the once-per-
channel sqrt/reciprocal remain C. No host model or scalar inline assembly is
generated.

For each target VLEN and useful LMUL, each inner loop is fully unrolled over
its actual SIMD strips using **two alternating banks, up to two chunks per
bank**. After priming the first bank, loads for the next bank appear before
current-bank arithmetic and stores. Registers are recycled after consumption,
so the full unroll factor is not restricted by retaining every strip at once.

- Reductions reserve one full aligned group for the ordered seed: m1 v31,
  m2 v30, m4 v28, m8 v24. The seed stays live across the
  entire batch reduction; chunks consume it in original order, with no partial
  sums. Two banks of width W require `(2*W+1)*LMUL <= 32`; m8 therefore uses
  W=1, while smaller groupings use pairs where enough strips exist.
- Normalization uses up to four input groups (`4*LMUL <= 32`). Each small
  current group computes and stores x_norm, then reuses those registers for
  affine output and stores it. No x_norm reload. This interleaved store policy
  replaces the earlier all-results-at-packet-end policy at the user's request.
- A single-strip phase uses one bank because there is no independent next
  strip to prefetch. No artificial work is introduced to fill a second bank.

All complete SIMD strips are processed; explicit single-strip cleanup handles
runtime leftovers without padding, overcomputation or changing VL. On the
selected profile, the full inner loop is expanded in one pipelined packet.

Useful LMUL means that the previous half-sized group cannot already cover
the actual vector span. This is applied per phase: the small bn1/bn2 spatial
tile of 128 uses a smaller grouping when the requested one is redundant.
Each source uses the maximum factors in all phases; there is no Cartesian
product of independent per-phase factor choices and no outer-loop unroll.

| Shape | VLEN1024 groupings | VLEN2048 groupings | VLEN4096 groupings |
|---|---|---|---|
| bn1/bn2 | m1, m2, m4, m8 | m1, m2, m4, m8 | m1, m2, m4, m8 |
| bn3/bn4 | m1, m2, m4, m8 | m1, m2, m4 | m1, m2 |

There are 21 blocked sources plus the two simple baselines. Sources are under
each shape's `unrolls/v<VLEN>_m<LMUL>/kernel.c`. All 42 blocked-object Spike
checks passed bitwise on five datasets each, covering lp64d and actual lp64
objects. Alignment, physical register clobbers, useful grouping and maximal
factors were audited for all 23 sources. No vector spills or implicit compiler
vector instructions were found.

All 23 FPGA images also passed the remote build, three scalar-validated
datasets, actual soft-ABI object execution, and timer/runtime audits. The
queue contains 35 runs on L2_V1024, L4_V2048, L2_V4096 and L4_V4096, including
eight simple runs. L4_V512 is excluded. The first pending queue was stopped
before any BN execution when the user requested paired double buffering.
After rebuilding, the new sweep started directly once max pooling finished;
the worker holds the common controller lock and does not use systemd.
Timeout is 8 seconds, no retry, reprogram after five
consecutive timeouts. Image initialization and all result checking are outside
the timer; one complete batch32 BN call is measured, with no warmup.

The first hardware simple baseline on L2_V1024 returned NUMERICAL_FAIL
(348,889 differing elements out of 2,097,376). This baseline has no paired
double buffering and had passed actual-object Spike validation. The sweep
continues under the existing policy; failed results are excluded from cycle
rankings. No hardware/software cause has been established.

[Catalogue and factors](../../../../experiments/operators/batchnorm_training_20261118/UNROLL_CATALOGUE.json)
· [42 aligned-seed Spike checks](../../../../experiments/operators/batchnorm_training_20261118/aligned_seed_checks/CHECKS.json)
· [Register audit](../../../../experiments/operators/batchnorm_training_20261118/UNROLL_AUDIT.json)
· [Queue status](../../../../experiments/operators/batchnorm_training_20261118/QUEUE_STATUS.json)
· [Live FPGA results](../../../../experiments/operators/batchnorm_training_20261118/FPGA_RESULTS.md).

### Reduction-seed alignment correction

The active unrolls now use aligned seed/destination registers, including the
matching initialization, extraction and physical clobbers. Ara's decoder
requires this alignment for LMUL>1; the previous scalar-seed exception accepted
by Spike was insufficient for these bitstreams. A regression check now tests
reduction destination and seed alignment explicitly.

Original FPGA logs and sources are preserved under the experiment's
`history_before_seed_alignment/`. Existing FPGA results describe that original
revision, not the corrected unrolls. The simple.c files and LLC tiles are
unchanged. New correctness checks are under `aligned_seed_checks/`.

## LLC tiling, batch32

The TileMind-selected tiling below is the retained baseline for subsequent
work, as selected by the user. No manual channel-only tiling replaces it.
The conservative capacity-model limitations remain applicable.

| Shape | Schedule tiles | Conservative bytes | LLC budget |
|---|---|---:|---:|
| bn1/bn2 | channel 1, phase-specific coordinate 128 | 1,187,876 | 2,097,152 |
| bn3/bn4 | channel 2, phase-specific coordinate 256 | 1,118,280 | 2,097,152 |

The second schedule coordinate represents spatial position in the peeled
first-sample normalization and batch iteration in other phases; it is not
a batch tile of 128 or 256. In actual emitted bn1/bn2 C, the first sample's
normalization has eight spatial tiles of 128. The other samples and both
reductions keep complete inner loops. bn3/bn4 groups two channels, with the
second coordinate covering the whole spatial loop. Batch remains 32.

The existing multiphase adapter replays the retained schedule via `.precut`,
preserving scalar phase barriers. It disables new vector/order optimization;
the tiled result has no reinserted vector pragmas. The earlier pragma-bearing
output remains separately available. No new affine schedule is chosen here.

Flat one-dimensional array declarations made the conservative footprint
infeasible even for the smallest tile. The same buffers were exposed as
`[32][C][S]` without copying or changing layout. Every rewritten access has an
audited exact linear-offset identity, and the view passed bitwise validation.
The workspace adapter was extended to read declared function-array arguments;
upstream TileMind and Pluto were not patched.

Both raw tiled outputs and formatted public copies passed all six observable
array comparisons on five datasets each. The conservative footprint is a
capacity bound, not a guarantee of cache residency or improved performance.

[Tile selection and numerical checks](../../../../experiments/operators/batchnorm_training_20261118/TILING_VIEWS_RESULTS.json).

## Validation and rejected trials

Native checks compare all six results (output, x_norm, mean, variance and both
running statistics) bitwise against scalar.c on five datasets: random values,
constant zero, small and large amplitudes, and offset periodic input. GCC
uses no fast-math, disables contraction and vectorization. Validation wrappers
for global-array diagnostic trials only copy buffers; they contain no BN model.

The literal-local input produced undeclared temporaries in Pluto output.
Earlier trials without explicit `--notile`, including a full-extent tiling
trial, produced incorrect schedules: mean/variance finalization occurred after
dependent consumers. These outputs are retained as rejected diagnostics,
not installed as the active result. Explicit `--notile` produces passing
max-fusion and vector/order outputs. No upstream tool patch was applied.

[Experiments, commands and logs](../../../../experiments/operators/batchnorm_training_20261118/)
and [retained validation](../../../../experiments/operators/batchnorm_training_20261118/RETAINED_CHECKS.json).
