# dW experiment plan

Recorded 2026-10-27. User subsequently authorized the first scalar Pluto tiling
step: see [actual observations](TILING_OBSERVATIONS.md). 36 scalar versions
were generated with 8 sampled native checks PASS; no RVV/performance results.
Latest selection: diamond tiling excluded, im2col deferred to the end.
18 additional scalar bases and4 sampled checks PASS are recorded in
[the selected dataflows](DATAFLOW_LOWERING.md): NCHW/Flat identity+nointratileopt
for reductions, NHWC free/intratileopt for channel-SIMD output stationarity.
The remaining experiments below are still a staged plan, not authorization
to start a large sweep. Main comparison remains FP32, MiniVGG conv1_2 and
conv2_2, batches 16/32/64, 2 MiB cache, sampled correctness checks.

## Operation and distinctions

For padded original activations X and upstream gradients G=dY:

```
dW[k,c,r,s] = sum(n,p,q) G[n,k,p,q] * Xpad[n,c,p+r,q+s]
L = N*P*Q
D = C*R*S
```

Original weights are not an input to dW; weight rotation is unnecessary.
Output loops are k,c,r,s; reduction loops are n,p,q. Batch tiling must preserve
partial sums. dInput unroll rules cannot be copied unchanged: r,s now enumerate
independent outputs rather than reduction terms.

Output stationarity does not determine the SIMD axis. Spatial SIMD keeps vector
partial sums for a weight then reduces lanes. Channel SIMD can keep independent
weight gradients in lanes and need no horizontal reduction. Only the narrow
tap-SIMD baseline is expected to suffer VL<=3 when vectorizing one filter row.
Whether it actually loses, and by how much, must be measured.

## Candidate families

| ID | Candidate | Purpose / requested status |
|---|---|---|
| R | Direct NCHW/Flat, spatial SIMD, vector partials + final reduction | Requested reductions; main direct candidate. Reuse X/G with small output blocks. |
| T | Direct tap-SIMD output stationary, vector axis s | Requested short-VL control. Label precisely; do not present this as all OS. |
| C | Direct NHWC, channel-C SIMD, output stationary | Recommended essential comparison: long VL and independent outputs, scalar G with vector X. Optional K SIMD later. |
| E | Explicit im2col + Ara-derived FP32 GEMM, initially per image | Requested GEMM baseline. Include preparation and accumulation costs. |
| P | Panel im2col + the SAME GEMM implementation | Recommended first addition: isolate workspace/cache effects without changing microkernel. |
| I | Implicit GEMM / fused patch addressing | Later candidate: avoid full materialization; account for address and irregular load costs. It may converge to a direct kernel. |
| G | Scalar GEMM -> Pluto scheduling/tiling -> our RVV lowering | Requested later step; feed scalar loops, not the handwritten inline-assembly GEMM, into Pluto. |

For R/T/C, compare the useful Pluto schedule with an unskewed/identity-order
control where supported. Record actual schedules and tile bounds. Tiling is an
experimental axis, not a separate mathematical algorithm and not guaranteed to
produce a useful register block. RVV dynamic strip mining remains explicit.

Initial register experiments should be small: LMUL=1/2/4/8 where legal/useful,
a few output blocks that fit temporaries and accumulators, and matched loads
versus slides where overlap permits. Full 3x3 output blocks may reuse input
windows, but unlike dInput this is not a blanket requirement. Investigate 2-4
independent partial chains only if the first kernels show recurrence pressure.
Do not multiply all these factors into an exhaustive search upfront.

Do not add FFT/Winograd to the initial matrix: they introduce separate
transforms, numerical questions and implementations before the direct/GEMM
comparison is established. Pointwise 1x1 is a later control with no spatial
patch expansion, not another MiniVGG 3x3 implementation.

## GEMM mapping and layout costs

Define `Xcol[L,D]` with patch index `d=(c*R+r)*S+s`, and `Gmat[L,K]`.

```
dW[K,D] = transpose(Gmat)[K,L] * Xcol[L,D]
```

Vectorizing the GEMM output column D computes independent weights and does not
require a horizontal RVV reduction. The CRS order matches NCHW dW storage.
For NHWC output a RSC patch order is possible; record any conversion needed.

For existing NCHW upstream gradients, each image is already a contiguous
`G_n[K,PQ]` matrix. The whole `[N,K,PQ]` allocation is NOT a contiguous
`[K,N*PQ]` view. Therefore the first baseline should use:

```
for n:
    pack Xcol_n[PQ,D]
    dW[K,D] += G_n[K,PQ] * Xcol_n[PQ,D]
```

This needs only one image's scratch and avoids a full-batch G transpose.
The first call initializes dW; later calls must accumulate it (`beta=1`).
Reduction-panel GEMM also needs leading-dimension support or explicit packing
of a G panel: cropping PQ changes matrix width, not the original row stride.

For NHWC, `Gmat[L,K]` is naturally contiguous. The alternative
`dW_transposed[D,K] = Xcol_transposed[D,L] * Gmat[L,K]` may suit K SIMD, but
requires a compatible patch layout and possibly output conversion. Defer this
orientation comparison until the first GEMM path is correct.

## Workspace and 2 MiB cache

FP32 explicit patch matrix size is `4*N*P*Q*C*R*S` bytes:

| Layer | C=K | P=Q | D | One image | N=16 | N=32 | N=64 |
|---|---:|---:|---:|---:|---:|---:|---:|
| conv1_2 | 32 | 32 | 288 | 1.125 MiB | 18 MiB | 36 MiB | 72 MiB |
| conv2_2 | 64 | 16 | 576 | 0.5625 MiB | 9 MiB | 18 MiB | 36 MiB |

These batch totals describe materialization volume, not a requirement to allocate
all images together. Each materialized value needs a write and at least one
GEMM read: minimum logical patch-buffer traffic is twice these sizes. Actual
cache/DDR traffic depends on reuse and the GEMM schedule.

A per-image uint32 offset table is as large as the FP32 patch matrix. For
conv1_2, scratch + LUT alone is 2.25 MiB, before X, G and dW. A full LUT is
therefore a material cache cost, even when generated only once per geometry.
Activation packing must be repeated for changed inputs; a reusable index table
does not make activation packing free. Reusing a retained forward Xcol buffer
would be a separate case that charges its storage/lifetime.

Start panel comparisons with L_panel=128 and 256, not an arbitrary large sweep.
Illustrative working storage, counting an FP32 Xcol panel, a packed G panel
and the entire dW:

| Layer | L_panel=128 | L_panel=256 |
|---|---:|---:|
| conv1_2 | 196 KiB | 356 KiB |
| conv2_2 | 464 KiB | 784 KiB |

These are arithmetic storage totals, not a cache-fit proof: source activations,
metadata, associativity and other traffic also matter.

## Ara GEMM source audit before reuse

Read-only source requested by user:
`/home/stavros/ara/apps/fmatmul/kernel/fmatmul.c`.

- It is FP64 (`double`, e64, vle64/vse64), not an FP32 baseline. Create a
  documented local FP32 adaptation before comparing against FP32 direct dW.
- It contains local diagnostic edits. `KERNEL_DRAIN` undefined disables drains;
  defining it as zero still takes the fence branch. The M<=128 dispatcher was
  changed to a different microkernel. These comments are historical diagnostics,
  not current evidence of a hardware fault. Record selected dispatch and flags.
- Its API `(M,N,P)` means rows, reduction length, output columns. For per-image
  dW these are `(K, P*Q, C*R*S)` using convolution symbols on the right.
- It zeroes accumulators on each call: add a defined initialize/accumulate
  interface for multiple images and panels.
- Row blocks are fixed 4/8/16 and need divisible M or explicit tails. Inner
  reduction is pipelined in pairs and assumes positive even N. Current K/PQ
  shapes satisfy these restrictions; generic/panel tails must be guarded.
- Audit inline-asm operands/clobbers in the adaptation. Do not assume the
  original assembly/compiler contract is safe merely because it is handwritten.

There is also a local mixed-precision relative at
`/home/stavros/ara/apps/conv_layer/kernel/fmatmul.c`: FP16 operands and FP32
accumulators. It is not an already equivalent all-FP32 replacement.
No Ara source was edited during this review.

## Correctness and measurements

1. Validate scalar drafts and one representative per family against an
   independent reference. Use deterministic small integers for exact checks,
   plus a sampled non-integer FP32 case with absolute/relative error reporting.
   Long reductions reorder sums; bitwise scalar equality is not a general
   requirement. Do not claim exhaustive verification from sampled checks.
2. Check reduction-panel and batch accumulation explicitly; poison outputs
   to detect missing initialization. Verify padded Flat G columns are zero.
   Sampling must include VL/tile tails, even if main MiniVGG dimensions divide.
3. For spatial reduction SIMD, preserve inactive-lane partial sums across
   changing VL. Do not use tail-agnostic accumulation and reduce only at the
   final short VL, which can discard earlier contributions.
4. Inspect a few RVV sources and disassemblies: load placement, FMA reuse,
   slides, vsetvli placement, no unintended vector spills. Check compiler
   contracts before trusting instruction counts.
5. Spike: sampled correctness and dynamic instructions/loads/stores only.
   Treat these as structural indicators, not FPGA cycle predictions.
6. FPGA later: same bitstreams/clocks and one dataset as previously requested;
   report cycles, useful MACs/cycle, VL utilization, workspace, and available
   load/store or memory-traffic counters. Include reduction/combine overhead.
7. Report both compute-only and end-to-end cycles, separating index setup,
   padding, Xcol packing, G packing/transposition, GEMM, partial combination
   and output conversion. Amortize index setup explicitly. Use identical GEMM
   for full versus panel packing before attributing differences to tiling.

Implementation order: R/T/C representatives and scalar checks -> E per-image
FP32 GEMM -> P panel packing -> sampled comparisons -> I/G only if justified.
Do not start all architectures/batches/unroll combinations automatically.

## References

- [CUTLASS convolution/GEMM mapping and implicit materialization](https://docs.nvidia.com/cutlass/4.3.5/media/docs/cpp/implicit_gemm_convolution.html).
  Conceptual mapping only; GPU performance conclusions are not transferred to Ara.
- [RVV specification](https://docs.riscv.org/reference/isa/unpriv/v-st-ext).
- [GCC extended asm](https://gcc.gnu.org/onlinedocs/gcc/Extended-Asm.html).
