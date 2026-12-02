# Selected dW dataflows: scalar bases and RVV lowering contract

**Latest scalar bases (27/10/2026):**18/18 regenerated under `dataflows_v2/`
with corrected footprint model and NO skewing for every layout, including
NHWC. Four numerical samples PASS, all18 bounds independently checked and
with effective splits. Read [combined v2 report](../../../../docs/conv/UNSKEWED_TILING_V2.md).
The original v1 tile sizes/scheduling observations below are historical;
RVV algorithmic requirements remain applicable. RVV is still not generated.

2026-10-27. User selected NCHW/Flat spatial reductions and NHWC output
stationarity. Diamond tiling is excluded; im2col/GEMM is deferred until after
these direct implementations. The following RVV algorithms are a lowering
plan, not already generated/validated RVV kernels.

## Scalar profiles now generated

`python3 dweights/prepare_dataflows.py` generates 18 scalar bases under
`dataflows_v2/`: two layers, N16/32/64, three layouts.

| Intended dataflow | Layout | Flags besides automatic tiling | Innermost point axis |
|---|---|---|---|
| Spatial SIMD + reduction | NCHW | --identity --nointratileopt --nodiamond-tile | w |
| Spatial SIMD + reduction | Flat | --identity --nointratileopt --nodiamond-tile | t |
| Channel SIMD, output stationary | NHWC | --identity --nodiamond-tile; intratileopt enabled | c |

All use FP32/cache2 MiB, unrolljam disabled. Existing patched private Pluto
is reused without rebuilding. Earlier 36-case paired artifacts remain separate.
prepare.py gained optional output/profile/sample/driver arguments; its default
generation behavior remains the original paired study. No old cases were rerun.

Actual auto tiles:

- NCHW, all cases: k32,c22,r22,s22,n44.
- Flat, all cases: k32,c47,r47,s47,n94.
- NHWC conv1_2 N16/32: k32,r7,s7,c512,n14.
- NHWC conv1_2 N64 and all conv2_2: k32,r5,s5,c512,n10,u10,
  u=(P-1)n+h. Disabling diamond tiling does not disable every affine skew.

**Effective splitting:** Flat conv1_2 has K=C32, R=S3 and N<=64; all selected
sizes cover their full finite dimensions. All outer tile loops simplify away,
and t is not in the selected tile band. These three outputs have NO effective
cache blocking. Flat conv2_2 splits K64 into two blocks32 and C64 into two
blocks47, but not batch or t. See [per-case analysis](dataflows/EFFECTIVE_TILING.md).
The tiling pass having run is not sufficient evidence of useful blocking.
Follow-up source audit found an omitted full inner-t extent in the current
partial-band footprint model. See [cache-model audit](CACHE_MODEL_FOOTPRINT_AUDIT.md):
the automatic sizes are not validated cache-fit choices. This is separate
from scalar numerical correctness and from implementing RVV reductions.

Four sampled native checks PASS on one bounded integer dataset each, all
weights compared against the independent int64 scatter reference: reduction
NCHW conv1_2 N16, reduction Flat conv2_2 N64, NHWC conv1_2 N16 and conv2_2 N64.
These checks concern scalar schedules, not reduction-vector arithmetic.

## NCHW spatial reduction

For a fixed k,c,r,s, the scalar operation is a sum over n,p,q:

```
dW[k,c,r,s] += Xpad[n,c,p+r,q+s] * G[n,k,p,q]
```

Lanes span q. Both X and G are unit-stride vector loads. Different lanes
contribute to the SAME weight, so each lane keeps a partial sum. Abstractly,
for one output weight and one reduction tile:

```
cap = min(VLMAX, Q)
partial[0:cap] = 0
for n,p in this reduction tile:
    for q0 in strips of cap:
        vl = min(cap, Q-q0)
        partial[0:vl] += Xpad[n,c,p+r,q0+s:q0+s+vl] * G[n,k,p,q0:q0+vl]
dW[k,c,r,s] += horizontal_sum(partial[0:cap])
```

RVV uses vfmacc.vv and a final reduction, not a scalar-input broadcast. A
selected block of independent output weights receives separate accumulator
groups. Unrolling r/s can expose shared windows/slides; the block size must
fit accumulators AND X/G/slide temporaries for each LMUL.

Do not reduce after every vector FMA unless deliberately measuring that
baseline. Retain lane partials across the available reduction tile. Cache
tiles constrain lifetime: in the current NCHW schedule N64 has two n44 tiles,
so unchanged tile order needs combining partial dW between them. Retaining
all vectors across arbitrary intervening output weights would exceed the
register budget; it requires a separate legal schedule/blocking change.

The row-wise NCHW vector length is capped by Q=32/16. Increasing LMUL beyond
that useful width cannot add q elements. Flattening with a padded gradient
stream is the candidate that can span rows with unit-stride loads.

## Flat overcomputation is compatible with reduction

Use WP=Q+2 and t=p*WP+q. The physical gradient stream is:

```
Gflat[n,k,p*WP+q] = G[n,k,p,q]  for q<Q
Gflat[n,k,p*WP+q] = 0            for q=Q,Q+1
```

For each weight, reduce all P*WP positions with offset r*WP+s into Xpad.
Every extra position contributes zero. Therefore:

```
sum_valid(X*G) = sum_all_flat_positions(X*Gflat)
```

No subtraction pass is required. Keeping extra G values nonzero and subtracting
their contributions later would add work, extra sums and a different rounding
path; it is not needed for the already zero-padded layout. Gradient zero-padding
preparation and workspace still belong in end-to-end accounting.

The source has two trailing X guards for shifted loads. At maximum t,r,s the
index is `(P+2)*WP+1`, within the allocated `(P+2)*WP+2` elements. Padding and
guards must be initialized before execution, including RVV tails that are
actually loaded. The existing scalar checker fills both zero G columns and
the guards and compares against a reference that never visits extra positions.

Use t as the reduction vector axis. Strips may cross image rows; zeros in Gflat
neutralize extra columns without per-row compaction or masks. Extra MACs are
2/Q: 6.25% for conv1_2 and 12.5% for conv2_2, independent of batch. Wider useful
VL and simpler row traversal may compensate; no performance result exists yet.

## NHWC output stationarity

Lanes span c, representing DIFFERENT dW entries for fixed k,r,s. Per channel
strip and reduction tile:

```
acc = current_dW[k,r,s,c0:c0+vl]  # zero for first contribution
for n,p,q in this reduction tile:
    x = vector_load(Xpad[n,p+r,q+s,c0:c0+vl])
    g = scalar_load(G[n,p,q,k])
    acc += x * g
vector_store(dW[k,r,s,c0:c0+vl], acc)
```

Use vfmacc.vf, with no horizontal reduction. Lift the channel-strip loop
outside the reduction traversal when necessary, preserving its tile domains,
so the accumulator survives across n,p,q. Simply replacing each scalar c loop
by vector instructions with dW loads/stores at every spatial position is NOT
the intended register-level output stationarity. For N tiles, initialize/load
current dW once per tile, retain, then store; do not reset at every batch tile.
For skewed schedules preserve u bounds and h=u-(P-1)n exactly.

## RVV correctness requirements for the next step

- Initialize the active accumulator range before first use. For reduction
  vectors use a defined full cap, preserve inactive tail partials on shorter
  strips (e.g. tail-undisturbed), and restore cap before horizontal reduction.
  Tail-agnostic updates plus reducing only the final short VL can lose sums.
- Actual VL is obtained with vsetvli, respecting each row/tile bound. Constant
  cache tile sizes are not vector lengths or register-block factors.
- Lane partials reassociate FP32 sums. Even an ordered final vfredosum does
  not restore the original scalar accumulation order. Validate bounded integer
  samples and sampled non-integer errors when RVV lowering is implemented.
- Keep compiler memory/vector-register contracts explicit; inspect sample
  generated code/disassembly for load reuse, slides and spills.
- Select register blocks after reserving temporaries. Do not reuse the dInput
  rule that every r/s must always be fully held in registers: these are dW
  output axes, and the feasible block depends on LMUL and load strategy.

No RVV lowering or new hardware/Spike sweep is part of this scalar preparation
step. Next implementation work is the vector accumulators/reductions and NHWC
accumulator retention described above, followed by sampled correctness checks.
