# What unrolling Pluto can produce for the stream convolution

Written 2026-10-14. A map from (schedule, `tile.sizes`, unroll factor) to the
unrolling Pluto really produces, measured on 79 runs. Every vectorized
kernel is to be based on one of these Pluto outputs; what Pluto cannot produce
comes from `gen_kernels.py`.

## How the runs were made and measured

All runs use the pilot layer (C = K = 32, P = Q = 32) and a strip of 64:

```bash
gcc -E -P -DB=1 -DC=32 -DK=32 -DP=32 -DQ=32 conv_nchw_stream.c -o input.c
# tile.sizes: one number per line, for k t c r s
~/pluto/polycc input.c --pet --noparallel --identity --ufactor=U --debug -o out.c > out.log 2>&1
```

"Skewed" rows leave out `--identity` (Pluto's own schedule; the tile lines are
then for `k`, `t`, `c`, `2c+r`, `6c+2r+s`). Each folder under `pluto/` has
`input.c`, `tile.sizes`, `out.c`, `out.log` and the exact command in
`command.txt`. All 79 outputs give the reference checksum.

The tool is `pluto_probe.py`. It does not read the unrolling off the text. It
compiles a copy of `out.c` with counters and runs it:

- **Main body (Uk, Uc, Ur, Us)**: the vector-loop body that does most of the
  work, and how many different `k`, `c`, `r`, `s` it contains.
- **Share of the work**: how much of the layer goes through that body. The rest
  goes through leftover loops, listed under "other bodies".
- **`k` outside `c`**: whether the unrolled `k` loop encloses the `c` loop.
  Only then can the sums of a `k` group stay in registers across all channels.
- **Order of additions kept**: checked at run time, for every output element
  the terms arrive in `c`, `r`, `s` order. "no" means the result can differ in
  rounding from the scalar loop (not with this integer test data).
- **Statements in the file**: includes bodies that never run.

## Summary

### What the tile sizes do with `--identity`

- **`k` is always unrolled** by the factor, with tile 1 too. Its tile decides
  where it sits: tile 1 keeps `k` the outermost loop; a tile equal to the
  factor splits it into blocks, and then a `c` with tile 1 ends up outside it.
- **`c` is unrolled when its tile is at least the factor**, and not unrolled
  with tile 1.
- **`r` and `s` cannot be switched.** Lines 4 and 5 of `tile.sizes` are
  ignored. They get the same factor, which is real only for factor 2 or 3
  (they have 3 iterations). From factor 4 up their unrolled bodies are in the
  file but never run.
- **One factor for every loop, at most 15.** At 16 Pluto unrolls nothing.

### What Pluto can produce

| Unrolling (Uk, Uc, Ur, Us) | Setting | `k` outside `c` | Order kept |
|---|---|---|---|
| (U, 1, 1, 1) for U = 4 to 15 | `--identity`, `1 64 1 3 3`, factor U | yes | yes |
| (3, 1, 3, 3) | `--identity`, `1 64 1 3 3`, factor 3 | yes | no |
| (2, 1, 2, 2), with leftover taps | `--identity`, `1 64 1 3 3`, factor 2 | yes | no |
| (U, U, 1, 1) for U = 4 to 15 | `--identity`, `1 64 32 3 3`, factor U | yes | no |
| (3, 3, 3, 3) and (2, 2, 2, 2) | `--identity`, `1 64 32 3 3`, factor 3 or 2 | yes | no |
| (U, 1, 1, 1) for U = 4 to 15 | skewed, `U 64 32 65 193`, factor U | yes | yes |
| (3, 1, 1, 3) and (2, 1, 1, 2) | skewed, `U 64 32 65 193`, factor 3 or 2 | yes | yes |
| (1, 1, 1, 3) and (1, 1, 1, 2) | skewed, `1 64 32 65 193`, factor 3 or 2 | yes | yes |

The first row is the main axis of the exploration: `k` outermost, U sums
sharing each input, clean indices, same order of additions. When U does not
divide 32, the last 32 mod U channels go through a leftover loop one at a time
(that is the "(1, 1, 1, 1)" share in the tables).

### What Pluto cannot produce (take these from `gen_kernels.py`)

- **Uk from 16 to 31.** Pluto stops at 15.
- **Different factors on different loops**, for example Uk = 8 with the 9 taps
  written out (Ur = Us = 3). For the loads kernels this does not matter: the
  compiler unrolls `r` and `s` by itself, so (8, 1, 1, 1) and (8, 1, 3, 3)
  compile to the same code.
- **`c` unrolled without `k`**, that is (1, U, ., .).
- **Uk = 2 or 3 with `k` outermost, clean indices and the order kept.** With
  `--identity` the taps come out with `r` changing fastest; only the skewed
  schedule keeps the order there.
- **Slides.** Pluto writes scalar code; whether a tap is a load or a slide is
  decided when the kernel is vectorized.

### Settings that do not give a usable nest

- `--identity --nointratileopt`: `t` is not moved innermost, so there is no
  vector loop.
- Skewed with tile 1 on `6c+2r+s`: the same, `t` is not innermost.
- A `k` tile equal to the factor together with `c` tile 1 (or a `c` tile
  between 1 and 32): `c` or its blocks end up outside `k`.

## All runs

### `--identity`, `k` tile 1, `c` tile 1: `k` outermost, `c` not unrolled

| `tile.sizes` | Factor | Main body (Uk, Uc, Ur, Us) | Share of the work | Other bodies that run | `k` outside `c` | Order of additions kept | Statements in the file | Folder |
|---|---|---|---|---|---|---|---|---|
| `1 64 1 3 3` | 1 | (1, 1, 1, 1) | 100% | - | yes | yes | 1 | `pluto/id_k1_c1_u1/` |
| `1 64 1 3 3` | 2 | (2, 1, 2, 2) | 44% | (2,1,1,1) 33%; (2,1,2,1) 22% | yes | no | 15 | `pluto/id_k1_c1_u2/` |
| `1 64 1 3 3` | 3 | (3, 1, 3, 3) | 94% | (1,1,1,1) 6% | yes | no | 40 | `pluto/id_k1_c1_u3/` |
| `1 64 1 3 3` | 4 | (4, 1, 1, 1) | 100% | - | yes | yes | 85 | `pluto/id_k1_c1_u4/` |
| `1 64 1 3 3` | 5 | (5, 1, 1, 1) | 94% | (1,1,1,1) 6% | yes | yes | 156 | `pluto/id_k1_c1_u5/` |
| `1 64 1 3 3` | 6 | (6, 1, 1, 1) | 94% | (1,1,1,1) 6% | yes | yes | 259 | `pluto/id_k1_c1_u6/` |
| `1 64 1 3 3` | 7 | (7, 1, 1, 1) | 88% | (1,1,1,1) 12% | yes | yes | 400 | `pluto/id_k1_c1_u7/` |
| `1 64 1 3 3` | 8 | (8, 1, 1, 1) | 100% | - | yes | yes | 585 | `pluto/id_k1_c1_u8/` |
| `1 64 1 3 3` | 9 | (9, 1, 1, 1) | 84% | (1,1,1,1) 16% | yes | yes | 820 | `pluto/id_k1_c1_u9/` |
| `1 64 1 3 3` | 10 | (10, 1, 1, 1) | 94% | (1,1,1,1) 6% | yes | yes | 1111 | `pluto/id_k1_c1_u10/` |
| `1 64 1 3 3` | 11 | (11, 1, 1, 1) | 69% | (1,1,1,1) 31% | yes | yes | 1464 | `pluto/id_k1_c1_u11/` |
| `1 64 1 3 3` | 12 | (12, 1, 1, 1) | 75% | (1,1,1,1) 25% | yes | yes | 1885 | `pluto/id_k1_c1_u12/` |
| `1 64 1 3 3` | 13 | (13, 1, 1, 1) | 81% | (1,1,1,1) 19% | yes | yes | 2380 | `pluto/id_k1_c1_u13/` |
| `1 64 1 3 3` | 14 | (14, 1, 1, 1) | 88% | (1,1,1,1) 12% | yes | yes | 2955 | `pluto/id_k1_c1_u14/` |
| `1 64 1 3 3` | 15 | (15, 1, 1, 1) | 94% | (1,1,1,1) 6% | yes | yes | 3616 | `pluto/id_k1_c1_u15/` |

### `--identity`, `k` tile 1, `c` tile at least the factor: `c` unrolled too

| `tile.sizes` | Factor | Main body (Uk, Uc, Ur, Us) | Share of the work | Other bodies that run | `k` outside `c` | Order of additions kept | Statements in the file | Folder |
|---|---|---|---|---|---|---|---|---|
| `1 64 2 3 3` | 2 | (2, 2, 2, 2) | 44% | (2,2,1,1) 33%; (2,2,2,1) 22% | yes | no | 31 | `pluto/id_k1_c2_u2/` |
| `1 64 32 3 3` | 2 | (2, 2, 2, 2) | 44% | (2,2,1,1) 33%; (2,2,2,1) 22% | yes | no | 31 | `pluto/id_k1_c32_u2/` |
| `1 64 3 3 3` | 3 | (3, 3, 3, 3) | 88% | (1,1,1,1) 6%; (3,1,1,1) 6% | yes | no | 121 | `pluto/id_k1_c3_u3/` |
| `1 64 32 3 3` | 3 | (3, 3, 3, 3) | 88% | (1,1,1,1) 6%; (3,1,1,1) 6% | yes | no | 121 | `pluto/id_k1_c32_u3/` |
| `1 64 4 3 3` | 4 | (4, 4, 1, 1) | 100% | - | yes | no | 341 | `pluto/id_k1_c4_u4/` |
| `1 64 32 3 3` | 4 | (4, 4, 1, 1) | 100% | - | yes | no | 341 | `pluto/id_k1_c32_u4/` |
| `1 64 5 3 3` | 5 | (5, 5, 1, 1) | 88% | (1,1,1,1) 6%; (5,1,1,1) 6% | yes | no | 781 | `pluto/id_k1_c5_u5/` |
| `1 64 32 3 3` | 5 | (5, 5, 1, 1) | 88% | (1,1,1,1) 6%; (5,1,1,1) 6% | yes | no | 781 | `pluto/id_k1_c32_u5/` |
| `1 64 6 3 3` | 6 | (6, 6, 1, 1) | 88% | (1,1,1,1) 6%; (6,1,1,1) 6% | yes | no | 1555 | `pluto/id_k1_c6_u6/` |
| `1 64 32 3 3` | 6 | (6, 6, 1, 1) | 88% | (1,1,1,1) 6%; (6,1,1,1) 6% | yes | no | 1555 | `pluto/id_k1_c32_u6/` |
| `1 64 7 3 3` | 7 | (7, 7, 1, 1) | 77% | (1,1,1,1) 12%; (7,1,1,1) 11% | yes | no | 2801 | `pluto/id_k1_c7_u7/` |
| `1 64 32 3 3` | 7 | (7, 7, 1, 1) | 77% | (1,1,1,1) 12%; (7,1,1,1) 11% | yes | no | 2801 | `pluto/id_k1_c32_u7/` |
| `1 64 8 3 3` | 8 | (8, 8, 1, 1) | 100% | - | yes | no | 4681 | `pluto/id_k1_c8_u8/` |
| `1 64 32 3 3` | 8 | (8, 8, 1, 1) | 100% | - | yes | no | 4681 | `pluto/id_k1_c32_u8/` |
| `1 64 12 3 3` | 12 | (12, 12, 1, 1) | 56% | (1,1,1,1) 25%; (12,1,1,1) 19% | yes | no | 22621 | `pluto/id_k1_c12_u12/` |
| `1 64 32 3 3` | 12 | (12, 12, 1, 1) | 56% | (1,1,1,1) 25%; (12,1,1,1) 19% | yes | no | 22621 | `pluto/id_k1_c32_u12/` |
| `1 64 15 3 3` | 15 | (15, 15, 1, 1) | 88% | (1,1,1,1) 6%; (15,1,1,1) 6% | yes | no | 54241 | `pluto/id_k1_c15_u15/` |
| `1 64 32 3 3` | 15 | (15, 15, 1, 1) | 88% | (1,1,1,1) 6%; (15,1,1,1) 6% | yes | no | 54241 | `pluto/id_k1_c32_u15/` |

### `--identity`, `k` tile above 1, `c` tile 1: `c` ends up outside `k`

| `tile.sizes` | Factor | Main body (Uk, Uc, Ur, Us) | Share of the work | Other bodies that run | `k` outside `c` | Order of additions kept | Statements in the file | Folder |
|---|---|---|---|---|---|---|---|---|
| `2 64 1 3 3` | 2 | (2, 1, 2, 2) | 44% | (2,1,1,1) 33%; (2,1,2,1) 22% | no | no | 30 | `pluto/id_k2_c1_u2/` |
| `3 64 1 3 3` | 3 | (3, 1, 3, 3) | 94% | (1,1,1,1) 6% | no | no | 80 | `pluto/id_k3_c1_u3/` |
| `6 64 1 3 3` | 3 | (3, 1, 3, 3) | 94% | (1,1,1,1) 6% | no | no | 80 | `pluto/id_k6_c1_u3/` |
| `4 64 1 3 3` | 4 | (4, 1, 1, 1) | 100% | - | no | yes | 170 | `pluto/id_k4_c1_u4/` |
| `5 64 1 3 3` | 5 | (5, 1, 1, 1) | 94% | (1,1,1,1) 6% | no | yes | 312 | `pluto/id_k5_c1_u5/` |
| `6 64 1 3 3` | 6 | (6, 1, 1, 1) | 94% | (1,1,1,1) 6% | no | yes | 518 | `pluto/id_k6_c1_u6/` |
| `7 64 1 3 3` | 7 | (7, 1, 1, 1) | 88% | (1,1,1,1) 12% | no | yes | 800 | `pluto/id_k7_c1_u7/` |
| `8 64 1 3 3` | 8 | (8, 1, 1, 1) | 100% | - | no | yes | 1170 | `pluto/id_k8_c1_u8/` |
| `12 64 1 3 3` | 12 | (12, 1, 1, 1) | 75% | (1,1,1,1) 25% | no | yes | 3770 | `pluto/id_k12_c1_u12/` |
| `15 64 1 3 3` | 15 | (15, 1, 1, 1) | 94% | (1,1,1,1) 6% | no | yes | 7232 | `pluto/id_k15_c1_u15/` |
| `16 64 1 3 3` | 16 | (1, 1, 1, 1) | 100% | - | no | yes | 2 | `pluto/id_k16_c1_u16/` |

### `--identity`, `k` tile above 1, `c` tile above 1

| `tile.sizes` | Factor | Main body (Uk, Uc, Ur, Us) | Share of the work | Other bodies that run | `k` outside `c` | Order of additions kept | Statements in the file | Folder |
|---|---|---|---|---|---|---|---|---|
| `2 64 2 3 3` | 2 | (2, 2, 2, 2) | 44% | (2,2,1,1) 33%; (2,2,2,1) 22% | no | no | 62 | `pluto/id_k2_c2_u2/` |
| `2 64 32 3 3` | 2 | (2, 2, 2, 2) | 44% | (2,2,1,1) 33%; (2,2,2,1) 22% | yes | no | 31 | `pluto/id_k2_c32_u2/` |
| `3 64 3 3 3` | 3 | (3, 3, 3, 3) | 88% | (1,1,1,1) 6%; (3,1,1,1) 6% | no | no | 242 | `pluto/id_k3_c3_u3/` |
| `3 64 32 3 3` | 3 | (3, 3, 3, 3) | 88% | (1,1,1,1) 6%; (3,1,1,1) 6% | yes | no | 121 | `pluto/id_k3_c32_u3/` |
| `6 64 32 3 3` | 3 | (3, 3, 3, 3) | 88% | (1,1,1,1) 6%; (3,1,1,1) 6% | yes | no | 121 | `pluto/id_k6_c32_u3/` |
| `32 64 32 3 3` | 3 | (3, 3, 3, 3) | 88% | (1,1,1,1) 6%; (3,1,1,1) 6% | yes | no | 121 | `pluto/id_k32_c32_u3/` |
| `4 64 4 3 3` | 4 | (4, 4, 1, 1) | 100% | - | no | no | 682 | `pluto/id_k4_c4_u4/` |
| `4 64 32 3 3` | 4 | (4, 4, 1, 1) | 100% | - | yes | no | 341 | `pluto/id_k4_c32_u4/` |
| `5 64 5 3 3` | 5 | (5, 5, 1, 1) | 88% | (1,1,1,1) 6%; (5,1,1,1) 6% | no | no | 1562 | `pluto/id_k5_c5_u5/` |
| `5 64 32 3 3` | 5 | (5, 5, 1, 1) | 88% | (1,1,1,1) 6%; (5,1,1,1) 6% | yes | no | 781 | `pluto/id_k5_c32_u5/` |
| `6 64 6 3 3` | 6 | (6, 6, 1, 1) | 88% | (1,1,1,1) 6%; (6,1,1,1) 6% | no | no | 3110 | `pluto/id_k6_c6_u6/` |
| `6 64 32 3 3` | 6 | (6, 6, 1, 1) | 88% | (1,1,1,1) 6%; (6,1,1,1) 6% | yes | no | 1555 | `pluto/id_k6_c32_u6/` |
| `7 64 7 3 3` | 7 | (7, 7, 1, 1) | 77% | (1,1,1,1) 12%; (7,1,1,1) 11% | no | no | 5602 | `pluto/id_k7_c7_u7/` |
| `7 64 32 3 3` | 7 | (7, 7, 1, 1) | 77% | (1,1,1,1) 12%; (7,1,1,1) 11% | yes | no | 2801 | `pluto/id_k7_c32_u7/` |
| `8 64 4 3 3` | 8 | (8, 1, 1, 1) | 100% | - | no | yes | 9362 | `pluto/id_k8_c4_u8/` |
| `8 64 8 3 3` | 8 | (8, 8, 1, 1) | 100% | - | no | no | 9362 | `pluto/id_k8_c8_u8/` |
| `8 64 16 3 3` | 8 | (8, 8, 1, 1) | 100% | - | no | no | 9362 | `pluto/id_k8_c16_u8/` |
| `8 64 32 3 3` | 8 | (8, 8, 1, 1) | 100% | - | yes | no | 4681 | `pluto/id_k8_c32_u8/` |
| `32 64 32 3 3` | 8 | (8, 8, 1, 1) | 100% | - | yes | no | 4681 | `pluto/id_k32_c32_u8/` |
| `12 64 12 3 3` | 12 | (12, 12, 1, 1) | 56% | (1,1,1,1) 25%; (12,1,1,1) 19% | no | no | 45242 | `pluto/id_k12_c12_u12/` |
| `12 64 32 3 3` | 12 | (12, 12, 1, 1) | 56% | (1,1,1,1) 25%; (12,1,1,1) 19% | yes | no | 22621 | `pluto/id_k12_c32_u12/` |
| `15 64 15 3 3` | 15 | (15, 15, 1, 1) | 88% | (1,1,1,1) 6%; (15,1,1,1) 6% | no | no | 108482 | `pluto/id_k15_c15_u15/` |
| `15 64 32 3 3` | 15 | (15, 15, 1, 1) | 88% | (1,1,1,1) 6%; (15,1,1,1) 6% | yes | no | 54241 | `pluto/id_k15_c32_u15/` |
| `16 64 32 3 3` | 16 | (1, 1, 1, 1) | 100% | - | yes | yes | 1 | `pluto/id_k16_c32_u16/` |

### Skewed (Pluto's own schedule)

| `tile.sizes` | Factor | Main body (Uk, Uc, Ur, Us) | Share of the work | Other bodies that run | `k` outside `c` | Order of additions kept | Statements in the file | Folder |
|---|---|---|---|---|---|---|---|---|
| `1 64 32 65 193` | 2 | (1, 1, 1, 2) | 67% | (1,1,1,1) 33% | yes | yes | 3 | `pluto/sk_k1_c32_u2/` |
| `2 64 32 65 193` | 2 | (2, 1, 1, 2) | 67% | (2,1,1,1) 33% | yes | yes | 7 | `pluto/sk_k2_c32_u2/` |
| `1 64 32 65 193` | 3 | (1, 1, 1, 3) | 100% | - | yes | yes | 4 | `pluto/sk_k1_c32_u3/` |
| `3 64 32 65 193` | 3 | (3, 1, 1, 3) | 94% | (1,1,1,1) 6% | yes | yes | 13 | `pluto/sk_k3_c32_u3/` |
| `1 64 32 65 193` | 8 | (1, 1, 1, 1) | 100% | - | yes | yes | 9 | `pluto/sk_k1_c32_u8/` |
| `8 64 32 65 193` | 8 | (8, 1, 1, 1) | 100% | - | yes | yes | 73 | `pluto/sk_k8_c32_u8/` |
| `1 64 32 65 193` | 15 | (1, 1, 1, 1) | 100% | - | yes | yes | 16 | `pluto/sk_k1_c32_u15/` |
| `15 64 32 65 193` | 15 | (15, 1, 1, 1) | 94% | (1,1,1,1) 6% | yes | yes | 241 | `pluto/sk_k15_c32_u15/` |

### No usable nest

| `tile.sizes` | Factor | Main body (Uk, Uc, Ur, Us) | Share of the work | Other bodies that run | `k` outside `c` | Order of additions kept | Statements in the file | Folder |
|---|---|---|---|---|---|---|---|---|
| `3 64 32 3 3` | 3 | - | - | - | yes | yes | 0 | `pluto/idn_k3_c32_u3/` |
| `3 64 32 65 1` | 3 | - | - | - | yes | yes | 0 | `pluto/sk_k3_c32_u3_s1/` |
| `8 64 32 65 1` | 8 | - | - | - | yes | yes | 0 | `pluto/sk_k8_c32_u8_s1/` |
