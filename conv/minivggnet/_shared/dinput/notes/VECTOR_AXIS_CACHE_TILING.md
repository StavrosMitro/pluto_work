# Protecting the RVV axis during cache tiling

Recorded 2026-10-28 at the user's request. This is a documented policy and a
small feasibility investigation, not a new production kernel collection.
The corrected compiler and the existing scalar/RVV pools are unchanged.

## Rules for the next experiment

1. Distinguish cache tiling from dynamic RVV strip mining. Cache tiling aims
   at locality/working-set reuse; `vsetvli` adapts execution to the available
   vector registers. They can coexist. Dynamic strip mining does not remove
   cache-tile boundaries or make arbitrary small cache tiles harmless.
2. First try retaining the entire vector axis while automatically choosing
   tiles for other axes. For these Flat dInput cases, the first experiment is
   batch-only tiling with full channels and full spatial `t`, subject to the
   same 2 MiB referenced-element footprint bound.
3. Batch-only is an experiment for these shapes, not a universal optimality
   claim. If necessary, consider channel tiles or a large spatial tile, then
   re-evaluate the footprint. Preserve dataflow correctness and output partial
   accumulation across reduction tiles.
4. If the vector axis must be tiled, prefer tiles at least VLMAX where the
   finite dimension permits and preferably multiples of the target VLMAX.
   Final finite-domain tails remain valid and unavoidable in general.
   FP32 VLMAX = LMUL * VLEN_bits / 32; the useful size depends on both the
   architecture and LMUL. A dimension shorter than VLMAX cannot be repaired
   by merely choosing a larger nominal tile.
5. Do not force ALL loops to have VLMAX iterations: this protection applies
   to the chosen SIMD axis. Unroll/register blocking and cache tiling of
   other axes remain separate decisions. No static tile equal to VLMAX is
   needed merely to introduce the dynamic RVV loop.
6. Compare against the existing automatic policy; full VL is not sufficient
   evidence of better cycle counts if it sacrifices useful data reuse.

## Current unskewed problem

Example: [Flat conv1_2 N64](paired_v2/noskew/flat_conv1_2_n64/out.c).
The full spatial span is1088, but cache tiles are348+348+348+44. At VLMAX512
no vector operation on that axis can reach512 active elements. Strip-mining
chunk counts over the spatial span are10 versus9 at VLMAX128,7 versus5 at256,
and4 versus3 at512, compared with retaining the full span. These are static
chunk counts, not measured FPGA cycles.

The original model proposes a512 vector-axis tile. Our corrected v2 capacity
acceptance stage proportionally shrinks all proposed dimensions if needed.
For this case, the initial bound is4,517,888 bytes and the accepted bound is
2,095,872 bytes, with the vector tile shrinking512 to348. Correct capacity
accounting does not imply vector-aware tile optimization. The helper has no
protected-axis/fixed-size mask today.

## Installed Pluto: native selective automatic tiling

Inspected the actual installed source, `~/pluto`, and used the unchanged
corrected private v2 binary for five representative scalar-only probes.
All logs, exact commands, schedules and hashes are retained in
[vector_axis_tiling_probe/](vector_axis_tiling_probe/README.md).

**Result: no working native per-loop exclusion plus automatic sizing was
found in this installed revision.** Do not generalize this finding to every
Pluto release or API.

- `tile.sizes` allows manual sizes. Setting the spatial size to the full
  finite extent produces one effective spatial block. But `lib/tile.c`
  calls `find_tile_sizes` INSTEAD OF `read_tile_sizes` when
  `--determine-tile-size` is enabled: partial manual overrides are not merged
  into automatic selection.
- `--ft`/`--lt` are parsed and described as first/last tiling depths. In this
  revision the two branches in `pluto_tile` invoke the same band tiler,
  without narrowing the bands. Probes `--ft=1 --lt=1` and `--ft=1 --lt=3`
  both leave the original spatial348 tiling unchanged. These flags cannot
  be relied upon as a batch-only solution here.
- README documents per-level tiling flags in `.precut`, but the inspected
  reader consumes them into one scalar `stmt->tile`, retaining only the
  last value. A six-level prescribed schedule with a zero specifically at
  `t` still returns `t/348`. This does not provide per-axis exclusion here.
  `.precut` can also change scheduling, so it is not interchangeable with
  keeping all original scheduling options identical.
- A manual control with sizes N7,C32,t1088,K32 generates successfully and
  yields only effective batch blocking. Its independently calculated logical
  footprint is2,049,280 bytes, below2,097,152. This establishes a feasible
  example, not automatically selected sizes, a numerical PASS, optimality,
  or physical cache-line residency.

Potential implementation choices, not yet applied:

1. A generator wrapper chooses constrained sizes and supplies `tile.sizes`
   with automatic Pluto sizing disabled. Pluto still generates the tiled
   schedule; size selection belongs to our wrapper and must be labelled as
   such, with independent capacity checks.
2. A separate private compiler extension accepts fixed/protected schedule
   coordinates and varies only the others inside capacity selection. The
   full protected-axis footprint must remain in the existing ISL bound.
   A nominal full-extent tile is effective non-splitting for these zero-based
   finite axes; it is not a universal implementation of arbitrary exclusion.
   Unsupported/infeasible constraints must fail explicitly. This would be a
   new optimization extension, not another correctness fix to silently apply.

No compiler rebuild, production regeneration, numerical execution, Spike run,
or FPGA run was performed for this investigation.

## Did the skewed schedules also split the vector axis?

Yes in Flat conv1_2, but with different sizes. All three batch sizes have
skewed `t` tiles512+512+64. This fits VLMAX512 chunks but prevents a full1024
chunk. Skewing mixes `k,r,s`; `t` itself remains the original pure spatial
coordinate, so its span is directly comparable in these cases.

| Layout / layer | Vector axis | Skewed effective chunks | Unskewed effective chunks |
|---|---|---|---|
| Flat conv1_2 N16 | t, extent1088 | 512+512+64 | 468+468+152 |
| Flat conv1_2 N32/64 | t, extent1088 | 512+512+64 | 348+348+348+44 |
| Flat conv2_2 N16/32/64 | t, extent288 | 288 (selected512 clips) | 239+49 |
| NCHW conv1_2, all N | w, extent32 | 32 | 32 |
| NCHW conv2_2, all N | w, extent16 | 16 | 16 |
| NHWC conv1_2, all N | c, extent32 | 32 | 32 |
| NHWC conv2_2, all N | c, extent64 | 64 | 64 |

These observations cover the18 retained corrected dInput comparisons in
[the matched free/identity study](../tiling_comparison_v2/RESULTS.md).
Skewed Flat's512 is the accepted original heuristic size, not the348 outcome
of the unskewed capacity shrink. Skewed conv2_2 does not effectively split
its shorter spatial dimension. NCHW/NHWC retain their full chosen SIMD axes
under both schedules; their smaller physical dimensions still limit VL.

For a future schedule that mixes the desired SIMD coordinate with other
iterators, excluding a source loop name alone is insufficient: identify the
actual schedule coordinate and resulting contiguous iteration span first.

## Source references

- `~/pluto/lib/tile.c`: `read_tile_sizes`, `pluto_tile`,
  `pluto_tile_scattering_dims`.
- `~/pluto/tool/main.cpp`: option parsing for `--ft`, `--lt` and
  `--determine-tile-size`.
- `~/pluto/lib/pluto.c`: `.precut` parser near lines942–1003.
- `toolchain_v2/cache_footprint.h`: capacity acceptance/scaling, near line191.
- [Upstream README](https://github.com/bondhugula/pluto#specifying-custom-tile-sizes-through-the-tilesizes-file):
  manual tile sizes and the documented `.precut` interface. Actual installed
  source and returned schedules determine the local feasibility conclusions.
