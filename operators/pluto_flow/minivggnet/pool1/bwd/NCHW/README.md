# pool1/bwd/NCHW

Batch 32, 32 channels, 2 × 2 window and stride 2. All outer tile loops collapse to a single tile.
The point loops are `n, c, out_y, out_x`. The vector axis is `out_x` and covers 16 elements.

For each window position, `vmseq.vi` and `vmerge.vvm` select the gradient or zero. The four stores cover the input window. Pooled gradients and indices use unit-stride loads. `vsse32.v` writes every other input column for each window position.

[scalar.c](scalar.c) is copied byte-for-byte from the [TileMind Pluto input](../../../../../tilemind_flow/minivggnet/pool1/bwd/NCHW/scalar/pluto_input.c).
[tiled.c](tiled.c) comes directly from the [recorded Pluto command](pluto_command.txt).
[simple.c](simple.c) uses the [TileMind RVV instruction sequence](../../../../../tilemind_flow/minivggnet/pool1/bwd/NCHW/rvv/simple.c)
with the new Pluto loop bounds. The [harness](harness/check.c) checks the selected
variant from [measurements.csv](measurements.csv).

## Before tiling

```text
T(S1): (n, c, out_y, out_x)
T(S2): (n, c, out_y, out_x)
T(S3): (n, c, out_y, out_x)
T(S4): (n, c, out_y, out_x)
```

## After tiling

```text
T(S1): (n/32, c/32, out_/32, out_/512, n, c, out_y, out_x)
T(S2): (n/32, c/32, out_/32, out_/512, n, c, out_y, out_x)
T(S3): (n/32, c/32, out_/32, out_/512, n, c, out_y, out_x)
T(S4): (n/32, c/32, out_/32, out_/512, n, c, out_y, out_x)
```
