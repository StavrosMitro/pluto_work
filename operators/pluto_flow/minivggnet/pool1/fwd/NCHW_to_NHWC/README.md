# pool1/fwd/NCHW_to_NHWC

Batch 32, 32 channels, 2 × 2 window and stride 2. All outer tile loops collapse to a single tile.
The point loops are `n, out_y, out_x, c`. The vector axis is `c` and covers 32 elements.

The first maximum wins. `vmflt.vv` provides the mask used by `vmerge.vim` for argmax and `vmerge.vvm` for the value. `vlse32.v` loads across input channel planes with a 4096-byte stride. The pooled values and argmax use unit-stride NHWC stores.

[scalar.c](scalar.c) is copied byte-for-byte from the [TileMind Pluto input](../../../../../tilemind_flow/minivggnet/pool1/fwd/NCHW_to_NHWC/scalar/pluto_input.c).
[tiled.c](tiled.c) comes directly from the [recorded Pluto command](pluto_command.txt).
[simple.c](simple.c) uses the [TileMind RVV instruction sequence](../../../../../tilemind_flow/minivggnet/pool1/fwd/NCHW_to_NHWC/rvv/simple.c)
with the new Pluto loop bounds. The [harness](harness/check.c) checks the selected
variant from [measurements.csv](measurements.csv).

## Before tiling

```text
T(S1): (n, out_y, out_x, c, 0, 1, 1, 1, 0, 1)
T(S2): (n, out_y, out_x, c, 0, 1, 1, 1, 0, 1)
T(S3): (n, out_y, out_x, c, 0, 1, 1, 1, 1, 0)
T(S4): (n, out_y, out_x, c, 0, 1, 1, 1, 1, 1)
T(S5): (n, out_y, out_x, c, 1, 0, 0, 0, 0, 0)
T(S6): (n, out_y, out_x, c, 1, 0, 0, 1, 0, 0)
T(S7): (n, out_y, out_x, c, 1, 0, 1, 0, 0, 0)
T(S8): (n, out_y, out_x, c, 1, 1, 0, 0, 0, 0)
```

## After tiling

```text
T(S1): (n/32, out_/32, out_/32, c/512, n, out_y, out_x, c, 0, 1, 1, 1, 0, 1)
T(S2): (n/32, out_/32, out_/32, c/512, n, out_y, out_x, c, 0, 1, 1, 1, 0, 1)
T(S3): (n/32, out_/32, out_/32, c/512, n, out_y, out_x, c, 0, 1, 1, 1, 1, 0)
T(S4): (n/32, out_/32, out_/32, c/512, n, out_y, out_x, c, 0, 1, 1, 1, 1, 1)
T(S5): (n/32, out_/32, out_/32, c/512, n, out_y, out_x, c, 1, 0, 0, 0, 0, 0)
T(S6): (n/32, out_/32, out_/32, c/512, n, out_y, out_x, c, 1, 0, 0, 1, 0, 0)
T(S7): (n/32, out_/32, out_/32, c/512, n, out_y, out_x, c, 1, 0, 1, 0, 0, 0)
T(S8): (n/32, out_/32, out_/32, c/512, n, out_y, out_x, c, 1, 1, 0, 0, 0, 0)
```
