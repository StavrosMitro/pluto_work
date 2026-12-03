# Full MiniVGGNet: BN5 training forward and full backward BN1–BN5

The bitwise results below describe these historical runs. The current
batchnorm acceptance criterion is numerical agreement within documented
tolerances, with FMA and unordered reductions allowed. See the
[Pluto batchnorm flow](../../../../../pluto_flow/minivggnet/BATCHNORM.md).

Batch 32, full widths only: BN1/BN2 C=32, S=1024; BN3/BN4 C=64,
S=256; BN5 has 512 features and no spatial extent (NC, S=1).
The alpha configuration (12/24/192) is excluded. Equal-shape layer pairs
share sources and measurements, as in the preceding spatial-forward suite.
Only the FP32 accumulation path is implemented; no inference or optimizer.

| Case | Scalar | Tool output | Handwritten RVV |
|---|---|---|---|
| BN5 forward, NC | [scalar.c](bn5_NC_forward/scalar.c) | [tiled.c](bn5_NC_forward/tiled.c) | [simple.c](bn5_NC_forward/simple.c) |
| BN1/BN2 full backward, NCHW | [scalar.c](bn1_bn2_NCHW_backward_full/scalar.c) | [tiled.c](bn1_bn2_NCHW_backward_full/tiled.c) | [simple.c](bn1_bn2_NCHW_backward_full/simple.c) |
| BN3/BN4 full backward, NCHW | [scalar.c](bn3_bn4_NCHW_backward_full/scalar.c) | [tiled.c](bn3_bn4_NCHW_backward_full/tiled.c) | [simple.c](bn3_bn4_NCHW_backward_full/simple.c) |
| BN5 full backward, NC | [scalar.c](bn5_NC_backward_full/scalar.c) | [tiled.c](bn5_NC_backward_full/tiled.c) | [simple.c](bn5_NC_backward_full/simple.c) |

Each directory also retains `pluto_input.c`, `fused.c`,
`reordered_vector.c` and `provenance.json`. The simple.c files were edited
directly by hand. Scripts generate only scalar tool inputs, validation and
measurement scaffolding, or register-blocked variants of the pinned simple.
No host model substitutes for executing the real vector objects.

## Scalar semantics and actual tool flow

The backward scalar is specialized from the supplied
`batch_norm_op_backward_full`: independent FP32 reductions for d_gamma,
d_beta, S1 and S2 in batch-then-spatial order, saved dxnorm, and full d_input.
No extra batch normalization factor is applied to d_gamma/d_beta; incoming
d_output already includes cross-entropy's batch factor. The input-gradient
formula divides its correction by M=B*S exactly as supplied.

Pluto receives explicit per-channel scratch arrays to expose the local
accumulators. Input and both real output stages are checked against the
literal-local reference on five datasets. Commands use stock PET/maxfuse,
explicit `--notile`, then `--intratileopt --prevector`; the control output
disables those two options. Exact commands/logs are retained under
[the experiment](../../../../experiments/operators/batchnorm_full_20261118/).

The retained output then goes through the existing multiphase TileMind
adapter, replaying its typed schedule through `.precut` without patching
upstream TileMind or Pluto. LLC budget is 2,097,152 bytes, with no L1 tiling.

| Case | Tool-selected schedule tiles | Conservative footprint bytes |
|---|---|---:|
| BN5 forward | whole 512 features, phase coordinate 94 | 473,088 |
| BN1/BN2 backward | 2 channels, full spatial 1024 | 1,048,632 |
| BN3/BN4 backward | 8 channels, full spatial 256 | 1,048,800 |
| BN5 backward | whole 512 features, phase coordinate 62 | 276,480 |

The NC phase-coordinate sizes 94/62 describe concatenated phases, not a batch
of 94/62. Batch remains 32. Both NC working sets fit without further splitting.
These are conservative capacity bounds, not cache residency guarantees.

## Handwritten simple and explicit adaptations

The actual tiled output is retained intact. In the simple backward, the four
independent reductions are manually fused back onto common d_output/x_norm
loads, restoring the supplied scalar's coupled form. This changes the tool's
point schedule, but retains its channel/feature LLC tiles and each reduction's
exact batch/spatial addition order. It is an explicit manual optimization,
not claimed as additional fusion performed by Pluto.

The spatial backward uses v28/v29/v30/v31 as four ordered scalar seeds and
`vfredosum.vs` for each. dxnorm is stored directly from the d_output*gamma
vector. All four seeds remain live across the complete batch/spatial scope.
The final d_input stage uses separate multiply/add/subtract instructions.
Its division by M is multiplication by the exactly representable reciprocal:
M is 32768, 8192 or 32, all powers of two. No approximate reciprocal or FMA.

NC batch reductions use `vlse32.v` with a 512-float stride and ordered sums;
the corresponding tensor writes use `vsse32.v`. In BN5 forward, the first
sample's independent x_norm/output passes are manually fused and vectorized
over contiguous features, forwarding x_norm to output without a reload.
The remaining 31 samples use proper remaining-length strip mining, including
the VLEN128 validation tail.

Per-channel/per-feature scalar statistics and EMA stay C. inv_std is computed
once per channel/feature. The original unsuffixed epsilon literal 0.00001 is
retained, including the scalar software-double intermediate required by the
no-D FPGA ABI; accumulations remain FP32. No vector div/sqrt instructions.
There are no extra scope blocks around loops and no scalar inline assembly.
Configuration asm has no memory clobber; data asm declares physical vector
writes and memory effects. Configuration is restored after scalar math calls.

## Register blocking and paired scheduling

[unroll.py](../../../../experiments/operators/batchnorm_full_20261118/unroll.py)
reads the pinned handwritten sources without editing them. It fully expands
the inner SIMD strips for each profile, with two alternating input banks of
up to two chunks. Next-bank loads precede current-bank arithmetic and stores.
Explicit single-strip cleanup avoids overcomputation on runtime leftovers.

Spatial coupled reductions keep all four ordered seeds. Register allocation
accounts for both input tensors, prefetch banks, shared product scratch and
four full aligned seed groups. m8 cannot fit four seeds plus operands and is
never used for this reduction phase. m4 is retained only for a single-strip
phase where four seed groups plus three operand groups fit; otherwise paired
prefetch needs m2 or m1. Seed bases are m1: v28/v29/v30/v31;
m2: v24/v26/v28/v30; m4: v16/v20/v24/v28. The d_input phase independently
uses its largest useful grouping, with smaller banks where required.

BN5 forward blocks only the contiguous 512-feature normalization loop;
32/31-sample batch loops remain useful m1. BN5 backward's 32-sample vector
loops already fit in one strip at VLEN1024/2048/4096, so no redundant blocked
sources are emitted for it. No outer-loop unroll or cross-phase Cartesian
product is introduced. LLC tiles are unchanged by register blocking.

There are **4 simple + 32 blocked sources**, producing **57 FPGA tasks**
across L2_V1024, L4_V2048, L2_V4096 and L4_V4096. L4_V512 is excluded.

## Validation and execution

- All four scalar adaptations and actual Pluto/TileMind outputs passed
  bitwise native checks on five datasets.
- The four handwritten kernels passed **40/40 Spike checks**: both lp64d
  and actual lp64 objects, VLEN128/512/1024/2048/4096, five datasets each.
- The blocked sources passed **64/64 Spike checks**, both ABIs at each
  retained profile VLEN, five datasets each.
- All 36 sources passed physical-clobber, alignment, register-budget and
  useful-grouping audits. No vector spills or implicit compiler RVV.
- All 36 remote images passed scalar/tiled native oracles, three datasets
  on Spike, actual soft-ABI FPGA-object execution, and timer/runtime audits.

The fixtures check every element of both full tensors plus all scalar result
arrays and inverse scratch. Backward includes dxnorm/d_input, d_gamma,
d_beta, S1/S2 and inv. Tests use RNE, no fast-math, contraction or compiler
vectorization. Native oracle code is the actual literal scalar/tiled C.

The 57-task queue waits for the preceding spatial training-forward sweep,
then uses the common FPGA controller lock. Direct Python only, no systemd.
One complete batch32 kernel call is timed, with initialization, checks and
printing outside the fenced timer and no warmup. Timeout is 8 seconds, no
timeout retry, reprogram after five consecutive timeouts. Failed hardware
attempts are recorded separately and excluded from valid cycle rankings.
Spike/build readiness is not an FPGA PASS.

### Reduction-seed alignment correction

Active unrolls reserve four complete aligned groups, replacing the previous
four single-register reservation. Initialization and extraction use the same
allocation as the ordered sums, and clobbers cover each reserved group. The
allocator checks both operands and prefetch buffers before selecting the
reduction LMUL. Simple sources, scalar arithmetic and tool LLC tiles remain
unchanged. New tests explicitly reject the old hardware-incompatible seeds.

Historical FPGA results and original sources remain under
`history_before_seed_alignment/` in the experiment. They are not measurements
of the corrected revision. New correctness checks are under
`aligned_seed_checks/`; corrected FPGA measurements require new images.

[40 simple checks](../../../../experiments/operators/batchnorm_full_20261118/simple_checks/CHECKS.json)
· [64 aligned-seed blocked checks](../../../../experiments/operators/batchnorm_full_20261118/aligned_seed_checks/CHECKS.json)
· [Register audit](../../../../experiments/operators/batchnorm_full_20261118/REGISTER_AUDIT.json)
· [Source/factor catalogue](../../../../experiments/operators/batchnorm_full_20261118/UNROLL_CATALOGUE.json)
· [Queue status](../../../../experiments/operators/batchnorm_full_20261118/QUEUE_STATUS.json)
· [Actual FPGA results](../../../../experiments/operators/batchnorm_full_20261118/FPGA_RESULTS.md).
