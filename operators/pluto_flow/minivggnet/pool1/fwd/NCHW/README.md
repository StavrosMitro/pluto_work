# pool1/fwd/NCHW

Batch 32, 32 channels, 2 × 2 window and stride 2. All outer tile loops collapse to a single tile.
The point loops are `n, c, out_y, out_x`. The vector axis is `out_x` and covers 16 elements.

The first maximum wins. `vmflt.vv` provides the mask used by `vmerge.vim` for argmax and `vmerge.vvm` for the value. `vlse32.v` loads a fixed window position across output columns with an 8-byte stride.

[scalar.c](scalar.c) is copied byte-for-byte from the [TileMind Pluto input](../../../../../tilemind_flow/minivggnet/pool1/fwd/NCHW/scalar/pluto_input.c).
[tiled.c](tiled.c) comes directly from the [recorded Pluto command](pluto_command.txt).
[simple.c](simple.c) uses the [TileMind RVV instruction sequence](../../../../../tilemind_flow/minivggnet/pool1/fwd/NCHW/rvv/simple.c)
with the new Pluto loop bounds. The [harness](harness/check.c) checks the selected
variant from [measurements.csv](measurements.csv).

## Before tiling

```text
T(S1): (n, c, out_y, out_x, 0, 1, 1, 1, 0, 1)
T(S2): (n, c, out_y, out_x, 0, 1, 1, 1, 0, 1)
T(S3): (n, c, out_y, out_x, 0, 1, 1, 1, 1, 0)
T(S4): (n, c, out_y, out_x, 0, 1, 1, 1, 1, 1)
T(S5): (n, c, out_y, out_x, 1, 0, 0, 0, 0, 0)
T(S6): (n, c, out_y, out_x, 1, 0, 0, 1, 0, 0)
T(S7): (n, c, out_y, out_x, 1, 0, 1, 0, 0, 0)
T(S8): (n, c, out_y, out_x, 1, 1, 0, 0, 0, 0)
```

## After tiling

```text
T(S1): (n/32, c/32, out_/32, out_/512, n, c, out_y, out_x, 0, 1, 1, 1, 0, 1)
T(S2): (n/32, c/32, out_/32, out_/512, n, c, out_y, out_x, 0, 1, 1, 1, 0, 1)
T(S3): (n/32, c/32, out_/32, out_/512, n, c, out_y, out_x, 0, 1, 1, 1, 1, 0)
T(S4): (n/32, c/32, out_/32, out_/512, n, c, out_y, out_x, 0, 1, 1, 1, 1, 1)
T(S5): (n/32, c/32, out_/32, out_/512, n, c, out_y, out_x, 1, 0, 0, 0, 0, 0)
T(S6): (n/32, c/32, out_/32, out_/512, n, c, out_y, out_x, 1, 0, 0, 1, 0, 0)
T(S7): (n/32, c/32, out_/32, out_/512, n, c, out_y, out_x, 1, 0, 1, 0, 0, 0)
T(S8): (n/32, c/32, out_/32, out_/512, n, c, out_y, out_x, 1, 1, 0, 0, 0, 0)
```
