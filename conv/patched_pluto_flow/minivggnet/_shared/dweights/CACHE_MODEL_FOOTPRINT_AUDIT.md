# Cache-model audit: batch dependence and omitted inner stream

**Status update:** this is a retrospective diagnosis of deleted v1. The user
subsequently requested a repair; [v2](../dinput/toolchain_v2/README.md) now checks
full descendant access footprints before accepting tiles. The audited example
changed from18,436,096 to1,975,832 referenced-element bytes after automatic
resizing, and its new scalar output passed the independent numerical check.
Old kernels/results and the broken patch were subsequently deleted by request;
the installed stock tool is unchanged. See [cleanup](../../../../docs/conv/CLEANUP_V1.md).

2026-10-27. Trigger: user asked why Flat conv1_2 N64 has no batch split even
though both input and upstream gradient scale with batch. Static source/log
inspection and arithmetic only; no new kernels, numerical runs or tool rebuild.

## Finding

Attribution clarified by comparing the original and private sources: the
out-of-bounds crash exists in unmodified Pluto, but the explicit decision
to skip out-of-band loops in this footprint function was introduced by OUR
private patch. The missing full t sweep in the current model is therefore an
incomplete local workaround, not a demonstrated same-behavior upstream bug.
The original model has unsafe indexing here, so we cannot assume it would
otherwise produce correct cache sizes or use undefined results as a reference.

The model does account for n, but its selected partial band is k,c,r,s,n,
ending BEFORE the inner flat t loop. In the current private model,
compute_tile_footprint_coefficient_for_access ignores descendant loops outside
that band. Consequently it does not include the full t=0..1087 sweep when
estimating the access footprint. Its inferred batch tile94 therefore is not
evidence that the actual full tile fits a 2 MiB cache.

The earlier explanation that all model sizes exceed finite dimensions explains
why loops disappeared, but is insufficient to justify those model choices.
The private patch addressed out-of-bounds band indexing in the model; it did
NOT supply a correct footprint for full untiled descendant dimensions.
That limitation must be addressed before treating these sizes as dependable
cache-capacity selections. It does not invalidate scalar numerical checks.

Evidence, all retained locally:

- `dataflows/reduction/flat_conv1_2_n64/pluto.log`: band t2..t10 maps to
  k,c,r,s,n; t is outside. Polynomial `5*x^3 + 64*x - 524288` in FP32
  elements; root47, n tile2*47=94. No full1088 stream extent in that model.
- `../dinput/toolchain/tile_size_selection_model.cpp`, function
  compute_tile_footprint_coefficient_for_access: band-membership guard skips
  descendants outside the tiled band before estimating footprint coefficients.
- `../dinput/toolchain/cache_model.patch`: the guard is part of the existing
  private crash repair. Ignoring out-of-band loops prevents invalid vector
  indexing; complete cache modeling also needs their finite accessed ranges.

## Exact rectangular tile union for this Flat layout

For a rectangular tile containing TN images, TC input channels, TK output
channels, TR filter rows and TS columns, with the FULL t sweep:

```
WP = Q+2
T = P*WP
input_span = T + (TR-1)*WP + (TS-1)
bytes = 4 * [TN*TC*input_span + TN*TK*T + TK*TC*TR*TS]
```

Each input sweep is an interval of T elements shifted by r*WP+s. The intervals
overlap for these shapes, giving the stated contiguous union. This counts
all referenced array elements, including guards; it is not a prediction that
they all need simultaneous cache residency or a measurement of DDR traffic.

For K=C32, TR=TS3, N64, P=Q32:

| Array | Bytes | MiB |
|---|---:|---:|
| I, including two trailing guards per channel | 9,486,336 | 9.046875 |
| G=dO, with two zero columns per row | 8,912,896 | 8.5 |
| O=dW | 36,864 | 0.03515625 |
| Entire clipped selected tile | 18,436,096 | 17.58203125 |

At root47 the heuristic expression estimates only 2,088,492 bytes. The
17.58 MiB full-tile union is therefore inconsistent with interpreting that
expression as an accurate full-array footprint for the selected tile.

If the chosen criterion were to fit the complete K32/C32/TR3/TS3 tile union
in 2 MiB, TN<=7 follows: N7 needs2,049,280 bytes, N8 needs2,336,768. This is
an arithmetic bound for that PARTICULAR channel tile, not a selected/manual
tile, a performance optimum or a promise of residency in a real cache.

## Large total arrays do not alone require batch splitting

The generated execution processes one k,c pair at a time. For one such pair
and ALL64 images, the union of I, G and nine dW entries is only575,012 bytes,
about0.5484 MiB. It can fit by capacity even though the complete tensors do not.

Thus two questions differ:

1. Can the currently active per-pair data fit? Approximately yes by capacity.
2. Can a tile retain MANY k/c channels and exploit reuse across them? The
   whole selected K32/C32/N64 tile does not fit2 MiB. Batch/channel blocking
   can change that reuse opportunity, but requires a valid footprint model
   and later measurements; total tensor size alone does not choose TN.

## Consequence for continuation

Current generated scalar bases remain numerical/scheduling artifacts; their
automatic sizes are not validated cache-fit choices. A repair or replacement
for footprint selection must include full untiled inner-loop spans and real
finite bounds, then compare at least one predicted tile with its actual access
union. Do not claim the earlier crash patch solved that problem, silently
change the installed Pluto, or begin another build merely from this explanation.

Exact arithmetic is retained in [footprint_audit.json](dataflows/footprint_audit.json).
