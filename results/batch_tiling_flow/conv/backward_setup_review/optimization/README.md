# Invariant RVV configuration hoisting

Implemented 2026-10-29 in `dinput/rvv_schedule.py`,
`dweights/unroll_kernels.py`, and the baseline `dweights/rvv_lower.py`.
No FPGA access or compiler modification.

## Result

| Collection | One configuration per function | Byte-identical Flat sources |
|---|---:|---:|
| dInput | 3005 | 475 |
| dW output-unrolled | 2604 | 636 |
| dW baseline | 36 | 24 |

NCHW/NHWC full vector axes are powers of two (16, 32 or 64). RVV VLMAX is
also a power of two for these SEW/LMUL configurations. Setting AVL to the
complete axis therefore returns either the complete axis or an exact divisor.
The same VL applies to every strip. Each function now configures VL once,
and strip loops still advance dynamically by that returned value. The initial
VLMAX query/cap and final reduction restore are removed where redundant.

NCHW dW setup remains after scalar O initialization, which can become a call
to memset and may change vector state. All subsequent MACs, slides, accumulator
initialization, batch tiling, horizontal reductions and O updates retain their
original order. Each output block still starts from zero accumulators.

Generic Flat streams remain unchanged: spans1088/288 can have shorter chunks;
dynamic setup, tu accumulation and restoration before horizontal sums remain.
No full/tail body duplication or new hot-loop condition was introduced.
The separate first-tile scalar-O initialization optimization is not part of
this change. im2col/GEMM was not modified.

## Application and evidence

The complete dW pool was regenerated, with representative compilation only.
For dInput, fresh generation uses `hoist_constant_configuration`. The same
exact pass was applied to existing sources using `dinput/refresh_invariant_vl.py`,
avoiding reconstruction of thousands of unchanged unrolled ASTs. It checks
full-axis bounds and unchanged remaining C text, updates provenance, and never
retains an old compiled PASS for changed source. Already updated specimens
retained their matching compiled objects. Future full generation uses the
same pass and cache keys.

- [Source proof](source_proof.json): all6780 direct sources accounted for;
  13 sampled old/new generator comparisons retain identical loop headers and
  every non-configuration asm template/constraint; freshly generated samples
  exactly match their production source files. All1135 Flat sources are
  byte-identical to their pre-change fingerprints.
- [Source refresh](di_source_refresh.json): dInput per-source fingerprints.
- [Placement/assembly review](../summary.json):11 source samples, six linked
  dW executables and four dInput objects. Every sampled changed compiled
  function has one static vsetvli; linked changed dW main MAC loops contain
  no vsetvli, accumulator zero or horizontal reduction.
- [Final record](summary.json):12 new Spike checks for changed sources; the
  other14 current checks, including GEMM, retained. No exhaustive simulation.
- [Before/after instret](instret_comparison.csv): simulator retired instructions,
  not FPGA cycle counts. Same shape, kernel factors, VLEN and bounded dataset.

Representative simulator indicators:

| Kernel | VLEN | Before instret | After instret | Change |
|---|---:|---:|---:|---:|
| dW NCHW conv1_2 N16, k2c1r3s3/Un2/m1 | 256 | 74,548,890 | 48,368,110 | -35.12% |
| dW NCHW conv1_2 N16, k1c2r1s3/Un1/m4 | 4096 | 42,531,748 | 29,725,611 | -30.11% |
| dW NHWC conv1_2 N16, k3r3s3/Un2/m1 | 256 | 38,208,904 | 35,888,713 | -6.07% |
| dInput NCHW conv1_2 N32, n2c6h1k8/m2 | 256 | 50,022,054 | 49,514,781 | -1.01% |

Removing the configuration-dependent C assignment also lets the compiler
optimize surrounding scalar loop/address work; instret changes therefore
include more than just the removed vector-configuration instructions. They
do not establish an FPGA speedup or its magnitude.

The pre-change generators and audit/numerical records are under `before/`.
Those files are historical evidence, not an alternative active kernel pool.
