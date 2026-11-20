# Packed dWeights with Pluto / TileMind cache tiling

New case: `minivggnet/<layer>/dWeights/NCHW/implementations/packed_tiled/n32_fp32/` for all four MiniVGGNet convolution layers.

The logical GEMM is `O[K][D] += A[K][L] * B[L][D]`, with `L=N*H*W`, `D=C*3*3`. L is flattened before Pluto so reduction tiles may be smaller than an image and feature-column tiling is available. Full logical A/B arrays appear only in the affine reference. The actual kernel allocates bounded cache panels, not full im2col matrices.

The unmodified workflow is full-extent Pluto probe → retained schedule/band → common TileMind frontend → unchanged solver → final stock Pluto with selected sizes. A local capacity adapter accounts for the source data and the physical packed scratch. No upstream tools are patched and cache sizes are not chosen manually.

| Layer | Tk | TL | TD | Images per reduction tile | Model bytes / 2,097,152 |
|---|---:|---:|---:|---:|---:|
| conv1_1 | 32 | 4096 | 27 | 4 | 1,553,452 |
| conv1_2 | 32 | 2048 | 144 | 2 | 2,037,312 |
| conv2_1 | 64 | 1024 | 288 | 4 | 2,018,432 |
| conv2_2 | 64 | 512 | 576 | 2 | 1,904,896 |

TL is the number of flattened reduction positions, selected by TileMind. The image count is derived as TL/(H*W) for the current solutions; it is not a manual TN setting. Tk/TL/TD are scalar cache-only choices shared by VLEN512/1024/2048/4096. They are not a VLEN-specific performance search. TileMind minimizes tile count under its capacity constraint; this does not guarantee fastest measured execution.

## Capacity and lowering

For selected Tk, TL, TD, `MP=16*ceil(Tk/16)` and `LP=2*ceil(TL/2)`. The model counts:

- Packed dY panel: `4*MP*LP`.
- Packed im2col panel, including the copied GEMM's prefetch guard: `4*(LP+1)*TD`.
- Partial result: `4*MP*TD`; final referenced output: `4*Tk*TD`.
- Padded X: complete image slabs touched by the aligned reduction tile, `4*ceil(TL/(H*W))*C*(H+2)*(W+2)`.
- Referenced native dY: `4*Tk*TL`.

Current logical extents and tile sizes are divisors, making each panel full-sized. Padded rows and an odd reduction tail are explicitly zero-filled for the historical 16-row, even-reduction copied FC GEMM. Extra scratch is included in capacity. These are logical referenced-byte bounds, not a claim of LLC residency or cold caches.

The lowering retains the verified k,l,d cache tile order. It packs dY once per k/l panel and reuses that packed A across feature tiles. For each feature tile it creates B using contiguous X loads and strided B stores, calls the unchanged copied FC 16-row m1 GEMM, then combines the partial output. It has no indexed gather in the GEMM. The `kernels/v*/metadata.json` files pin the tiled C, template and copied GEMM hashes.

## What is timed

**The total fenced interval includes dense-X padding, output initialization, every dY packing operation, every X-to-im2col packing operation, row/reduction padding, GEMM, partial-output combination and internal profiling overhead.** No packing or warmup is performed before that interval.

Separate cycle counters for `dy_pack`, `x_im2col`, `gemm`, `combine` are collected inside the timed call and printed only afterward. Their sum need not equal total: total also includes input padding, output initialization, loop/call overhead and the profiling itself. Geometry-only offset setup remains outside timing in the common comparison driver, even though this packed method does not consume offsets. Validation/printing are outside total.

The comparison uses the existing driver/runtime/data and pinned five bitstreams, with a common 60-second executable limit and three independent reset/load runs per case. Existing packed and direct-gather matched results are preserved. This adds a cache-tiled packed implementation using the same copied GEMM; it does not change or replace the direct-gather kernels.

## Files and validation

- `flow.py`: reference, packed capacity adapter and actual solver/Pluto runs.
- `lower.py`, `panel_kernel.h`: verified tiled GEMM → materialized RVV cache panels.
- Per-layer `flow/`: retained probe, solver model/log/candidates, final Pluto C and result.
- Per-layer `native_validation.json`: full-N32 scalar Pluto and lowered host kernels against the independent integer oracle and a second direct FP64 convolution oracle.
- `fpga_single_sweep/`: both-ABI build/runtime/scratch audits, final-source Spike checks, local binary cache and board results.

```sh
/home/stavros/.venvs/tilemind/bin/python -B minivggnet/_shared/dweights/packed_tiled/flow.py --layer conv1_2 --out-dir /tmp/new_packed_flow
/home/stavros/.venvs/tilemind/bin/python -B minivggnet/_shared/dweights/packed_tiled/lower.py --flow /tmp/new_packed_flow
python3 -B minivggnet/_shared/dweights/packed_tiled/check_native.py --layer conv1_2
```

[Ακριβής σύγκριση μνήμης packed/gather και σχέση με τον χρόνο](MEMORY_AND_PERFORMANCE.md).

[Κοινή σύγκριση όλων των μεθόδων και paired gather με/χωρίς cache tiling](../gather_comparison/README.md).
