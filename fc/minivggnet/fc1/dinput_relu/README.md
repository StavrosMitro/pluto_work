# FC1 dInput with backward ReLU

| Layout | Scalar input | Final scalar | RVV baseline | GEMM candidates |
|---|---|---|---|---|
| Nontransposed | [input.c](nontransposed/input.c) | [tiled.c](nontransposed/tiled.c) | [simple.c](nontransposed/simple.c) | [76 kernels](nontransposed/unrolls/manifest.json) |
| Transposed | [input.c](transposed/input.c) | [tiled.c](transposed/tiled.c) | [simple.c](transposed/simple.c) | [3 kernels](transposed/unrolls/manifest.json) |

Both final scalar files combine the Pluto max-fusion output for zeroing and
backward ReLU with the GEMM block whose point-loop order is fixed. TileMind selected preparation tiles of
`32,4096` for nontransposed and `512,32` (fused region) plus `3584,32`
(zeroing tail) for transposed. The transposed schedule has two outer bands,
which the TileMind frontend models independently. Pluto applied the sizes
while preserving the fused schedule. A final Pluto replay applies `--maxfuse --notile --prevector` only to
the tiled preparation. Both `tiled.c` and `simple.c` use the resulting
loop order. The `prep_tilemind.json` files record the sizes before this
replay.
GEMM retains the earlier tiles `32,64,4096` and `4096,64,32`, respectively.

The transposed input gradient and preactivation use `dO_T[j][i]` and
`O_T[j][i]`. ReLU produces `dZ_T[j][i]` and GEMM computes
`dX_T[k][i] = sum_j W[k][j] * dZ_T[j][i]` using contiguous vector loads.
The nontransposed path keeps `dO[i][j]`, `dZ[i][j]`, and `dX[i][k]`.

Run `python3 -B generate_unrolls.py` to regenerate both baselines and the
GEMM candidates. The simple GEMM uses row × SIMD-strip blocking of 1 × 1.
The generator selects componentwise maximal row × strip blocks for the
retained GEMM TileMind profiles. Both baselines and unrolls use a fixed
double buffered reduction pipeline of `j×2` as in FC1 forward.

For RVV, link `simple.c` and provide the storage declared in `arrays.h`.
Time `fc1_dinput_<layout>_measured()` to include fused zeroing/ReLU and GEMM.
To select an unroll, also link its source and define
`FC1_DINPUT_NONTRANSPOSED_KERNEL` or `FC1_DINPUT_TRANSPOSED_KERNEL` to the
function from the manifest when compiling `simple.c`. The scalar entry is
`kernel()` in the corresponding `tiled.c`.
