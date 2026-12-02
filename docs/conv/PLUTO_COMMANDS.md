> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# Pluto commands run on the stream convolution

A record of every Pluto command run on `conv_nchw_stream`, with what each one
produced. New runs are added at the end of the matching section.

## How the runs are done

- Pluto is `~/pluto/polycc`. Every run is of the form

  ```bash
  ~/pluto/polycc input.c <flags> --debug -o <out>.c > <out>.log 2>&1
  ```

  The tables below give only `<flags>`.
- Every run is inside `( ulimit -v 3000000; timeout 300 ... )`.
- Pluto reads `tile.sizes` from the folder it runs in and writes hidden files
  there (`.srcfilename`, `.outfilename`, `.regtile`). Runs on existing
  experiment folders are therefore done in a scratch copy of `input.c` and
  `tile.sizes`, and only the new output files are copied back.
- Each output is compiled natively (`gcc -w`) and its checksum is compared with
  `work_stream_tiles.O5vrpS/ref.txt` (`checksum -6895.0` for the pilot layer).
- "Pilot" is C=K=32, P=Q=32. `input.c` for another shape is made with
  `gcc -E -P -DB=1 -DC=.. -DK=.. -DP=.. -DQ=.. conv_nchw_stream.c -o input.c`.
- In the loop orders below, `r` and `s` appear skewed in Pluto's output, as
  `2c+r` and `6c+2r+s`. `t` is the vector loop.

## Runs whose output is kept

### 1. The original tile sweep (not run by me, command confirmed)

48 folders `work_stream_tiles.O5vrpS/fp{16,32}_v{VLEN}_m{LMUL}_uk1/`, each with
its own `tile.sizes` (`1`, VLMAX, `32`, `65`, `193`).

```bash
~/pluto/polycc input.c --pet --noparallel --nounrolljam --debug -o out.c > out.log 2>&1
```

Re-running this on `fp32_v512_m1_uk1` reproduces its `out.c` byte for byte.
Loop order: `k`, strip of `t`, `c`, `r`, `s`, `t`.

### 2. Unroll-and-jam without tiling, 2026-10-12

Folders `work_stream_uj2/`, `work_stream_uj4/`, `work_stream_uj8/`,
`work_stream_uj16/`, pilot layer, no `tile.sizes`.

```bash
gcc -E -P -DB=1 -DC=32 -DK=32 -DP=32 -DQ=32 ../conv_nchw_stream.c -o input.c
~/pluto/polycc input.c --pet --noparallel --notile --ufactor=U --debug -o out.c > out.log 2>&1
```

| U | Loops unrolled | Statement copies | Checksum |
|---|---|---|---|
| 2 | `k` and `s` | 8 | matches |
| 4 | `k` and `s` | 22 | matches |
| 8 | `k` and `s` | 74 | matches |
| 16 | none, refused (`Cost for loop: -1`) | 2 | matches |

From factor 4 up, the loop that steps `s` by U never runs (`s` has 3
iterations); the live code is the leftover loop, with `k` unrolled by U.

### 3. Unroll-and-jam on the tile sweep, default factor, 2026-10-12

All 48 folders, same `input.c` and `tile.sizes` as `out.c`. No `--ufactor`, so
the factor is Pluto's default, 8.

```bash
~/pluto/polycc input.c --pet --noparallel --debug -o out_unrolled.c > out_unrolled.log 2>&1
```

Files per folder: `out_unrolled.c`, `out_unrolled.log`, `result_unrolled.txt`.
Summary: `work_stream_tiles.O5vrpS/results_unrolled.tsv`.

Result, the same in all 48: tiling unchanged, only `s` unrolled (by 8), `k` not
unrolled (`Unroll-jam poly loop not found in AST`), checksum matches.

### 4. Unroll-and-jam on the tile sweep, factors 2, 3, 4, 8, 2026-10-12

All 48 folders, same `input.c` and `tile.sizes` as `out.c`.

```bash
~/pluto/polycc input.c --pet --noparallel --ufactor=N --debug -o out_unrolled_uN.c > out_unrolled_uN.log 2>&1
```

Files per folder: `out_unrolled_u2.c`, `out_unrolled_u3.c`,
`out_unrolled_u4.c`, `out_unrolled_u8.c`, each with its `.log`.
Summary: `work_stream_tiles.O5vrpS/results_unrolled_factors.tsv`.

| Factor | Loops unrolled | Statement copies | Tiling | Checksum | What runs |
|---|---|---|---|---|---|
| 2 | `s` by 2 | 4 | same | matches | 2 taps together, then 1 leftover tap |
| 3 | `s` by 3 | 5 | same | matches | all 3 taps in one body; the leftover loop never runs |
| 4 | `s` by 4 | 6 | same | matches | unrolled body never runs; leftover loop does all 3 taps |
| 8 | `s` by 8 | 10 | same | matches | unrolled body never runs; leftover loop does all 3 taps |

The result is identical in all 48 folders. `k` is not unrolled at any factor.
`out_unrolled_u8.c` is identical to `out_unrolled.c` from run 3.

### 5. `fp16_v1024_m1_uk1/out.c` regenerated without the skew, 2026-10-12 20:48

Run by the user inside the folder, with the folder's own `tile.sizes`
(`1 64 32 65 193`). It replaced `out.c`, `out.log`, `out.pluto.cloog` and the
hidden files of that folder.

```bash
~/pluto/polycc input.c --pet --noparallel --identity --tile --nounrolljam --debug -o out.c > out.log 2>&1
```

Result: nest `k`, strip of 64, `c`, `r`, `s`, `t` with plain indices; the bias
loop is inside the (`k`, strip) nest; checksum matches.

The original, skewed `out.c` for this tile size is still in the folders with
the same `tile.sizes`: `fp16_v256_m4_uk1`, `fp16_v512_m2_uk1`,
`fp32_v1024_m2_uk1`, `fp32_v2048_m1_uk1`, `fp32_v256_m8_uk1`,
`fp32_v512_m4_uk1`.

Checked in a scratch copy which parts of this command matter:

| Change against the original command | Effect |
|---|---|
| add `--identity` | the only real difference: Pluto keeps the loops as written |
| add `--tile` | none: tiling is on by default; the original command plus `--tile` gives the original `out.c` |
| `tile.sizes` lines 4-5 as `3 3` instead of `65 193` | none with `--identity`: both leave `r` and `s` untiled, `out.c` is identical |

### 6. Unroll map: grid of schedule, tile sizes and factor, 2026-10-14

79 runs, each in its own folder `dse/pluto/<name>/` with `input.c`,
`tile.sizes`, `out.c`, `out.log` and the exact command in `command.txt`. Run
and measured by `dse/pluto_probe.py`; results in `dse/pluto/results.tsv` and,
with the conclusions, in `dse/PLUTO_UNROLL_MAP.md`.

```bash
gcc -E -P -DB=1 -DC=32 -DK=32 -DP=32 -DQ=32 conv_nchw_stream.c -o input.c
~/pluto/polycc input.c --pet --noparallel --identity --ufactor=U --debug -o out.c > out.log 2>&1
```

| Folder names | Flags besides `--pet --noparallel --ufactor=U` | `tile.sizes` | U |
|---|---|---|---|
| `id_k1_c1_uU` | `--identity` | `1 64 1 3 3` | 1 to 15 (1 uses `--nounrolljam`) |
| `id_k1_cU_uU`, `id_k1_c32_uU` | `--identity` | `1 64 U 3 3`, `1 64 32 3 3` | 2 to 8, 12, 15 |
| `id_kU_c1_uU`, `id_kU_cU_uU`, `id_kU_c32_uU` | `--identity` | `U 64 1 3 3`, `U 64 U 3 3`, `U 64 32 3 3` | 2 to 8, 12, 15 |
| `id_k16_c1_u16`, `id_k16_c32_u16` | `--identity` | `16 64 1 3 3`, `16 64 32 3 3` | 16 |
| `id_k8_c16_u8`, `id_k8_c4_u8`, `id_k32_c32_u8` | `--identity` | `8 64 16 3 3`, `8 64 4 3 3`, `32 64 32 3 3` | 8 |
| `id_k32_c32_u3`, `id_k6_c32_u3`, `id_k6_c1_u3` | `--identity` | `32 64 32 3 3`, `6 64 32 3 3`, `6 64 1 3 3` | 3 |
| `idn_k3_c32_u3` | `--identity --nointratileopt` | `3 64 32 3 3` | 3 |
| `sk_kU_c32_uU`, `sk_k1_c32_uU` | none (skewed schedule) | `U 64 32 65 193`, `1 64 32 65 193` | 2, 3, 8, 15 |
| `sk_k3_c32_u3_s1`, `sk_k8_c32_u8_s1` | none (skewed schedule) | `3 64 32 65 1`, `8 64 32 65 1` | 3, 8 |

All 79 outputs give the reference checksum. Main result: `--identity` with
`1 64 1 3 3` and factor U gives (Uk, Uc, Ur, Us) = (U, 1, 1, 1) for U = 4 to
15, with `k` outermost and the order of additions kept.

## Exploratory runs, 2026-10-12 (output not kept)

These ran in a temporary folder. Only the result is recorded.

### Can vector code go through Pluto?

Input: the pilot kernel with the statement replaced as described.

| Input | Flags | Result |
|---|---|---|
| `asm volatile` statements inside the SCoP | `--pet --noparallel --notile --nounrolljam` | rejected: `this type of statement is not supported`, no SCoP extracted |
| a function call `vmacc(&F[..], &I[..], W[..])` inside the SCoP | same | accepted; 11 dependences; same loop nest as the scalar statement |
| `asm volatile` in another function, outside the SCoP | same | accepted; the asm is copied to the output unchanged |

### Loop orders written by hand

| Input order | `tile.sizes` | Flags | Result |
|---|---|---|---|
| `t, c, r, s, k`, bias in its own nest | `16 32 3 3 32` | `--pet --noparallel --identity --tile --nounrolljam` | strip, `c`, `r`, `s`, `k`, then vector `t` |
| same | none | `--pet --noparallel --identity --notile --nounrolljam` | Pluto makes `k` the vector loop (not contiguous) |
| loop over input positions: `c, u, r, s, k`, writing `Fp[k][70 + u - 34r - s]` | `32 16 3 3 32` | `--pet --noparallel --identity --tile --nounrolljam` | accepted, 8 dependences; Pluto picks `s` as the vector loop |

### `--rar` (count input reuse)

| Shape | Flags | Dependences | Loop order |
|---|---|---|---|
| pilot | `--pet --noparallel --notile --nounrolljam` | 11 | `k, c, r, s, t` |
| pilot | same plus `--rar` | 11 | same: `--rar` is ignored with `--pet` |
| pilot | `--noparallel --notile --nounrolljam` | 11 | `k, c, r, s, t` |
| pilot | same plus `--rar` | 18 | `k, c, r, s, t` |
| pilot, tiled `1 16 32 65 193` | `--noparallel --nounrolljam`, with and without `--pet`, with and without `--rar` | 11 or 18 | `out.c` identical with and without `--rar` |
| K=64, C=32, P=Q=32 | `--noparallel --notile --nounrolljam --rar` | 18 | `c, k, r, s, t` |
| K=32, C=64, P=Q=32 | same | 18 | `k, c, r, s, t` |
| K=64, C=8, P=Q=8 | same | 18 | `c, k, r, s, t` |
| K=64, C=8, P=Q=4 | same | 18 | `c, r, s, k, t` |
| K=128, C=16, P=Q=4 | same | 18 | `c, r, s, k, t` |
| K=256, C=4, P=Q=2 | same | 18 | `c, r, s, k, t` |
| K=64, C=64, P=Q=4 | same | 18 | `k, c, r, s, t` |
| K=64, C=8, P=Q=4, tiled `32 16 65 193 64` | `--noparallel --nounrolljam --rar` | 18 | strip, `c`, `r`, `s`, `k`, `t`; checksum matches |
| same, without `--rar` | `--noparallel --nounrolljam` | 11 | `k` outermost |

Without `--rar`, K=64/C=32, K=32/C=64, K=64/C=8/P=8, K=64/C=8/P=4 and
K=256/C=4/P=2 all give `k, c, r, s, t`.

### Unroll-and-jam: which loops Pluto picks

Pilot layer, factor 2 unless stated.

| Setup | Flags | Loops unrolled | Statement copies |
|---|---|---|---|
| tiled `1 16 32 65 193` | `--pet --noparallel --ufactor=2` | `s` | 3 |
| tiled `1 16 32 65 193` | `--pet --noparallel --ufactor=4` | `s` | 5 |
| untiled | `--pet --noparallel --notile --ufactor=2` | `k` and `s` | 8 |
| untiled, order as written | `--pet --noparallel --identity --notile --ufactor=2` | `k`, `t`, `c`, `r` | 32 |
| tiled `1 16 32 3 3`, order as written | `--pet --noparallel --identity --tile --ufactor=2` | `k` and three inner loops | 32 |
| order `t, c, r, s, k`, tiled `16 32 3 3 32` | `--pet --noparallel --identity --tile --ufactor=2` | two loops | 7 |
| tiled `2 16 32 65 193` (tile of `k` = factor) | `--pet --noparallel --ufactor=2` | `k` and `s`; strip tiling kept | 8 |
| tiled `8 16 32 65 193` | `--pet --noparallel --ufactor=8` | `k` and `s`; strip tiling kept | 74 |
| tiled `32 16 32 65 193` | `--pet --noparallel --ufactor=8` | `k` and `s` | 74 |

All of these outputs that were checked give the reference checksum.

Why these loops, from Pluto's source (no command run): one factor is offered
to every loop that passes three filters.

1. `lib/polyloop.c`, `pluto_get_unroll_jam_loops`: only loops of the innermost
   permutable band; never a tile loop; never the innermost loop; and the
   register cost `32 - (a*U - t*(U-1))` must not be negative (`a` = array
   accesses in the body, `t` = accesses that do not change with that loop).
   Here `a` = 3 and `t` = 1 for every loop, which gives `31 - 2U`.
2. `tool/ast_transform.c`, `pluto_mark_unroll_jam`: every candidate is marked
   with the same factor. A candidate that no longer exists as a loop in the
   generated code gives `Unroll-jam poly loop not found in AST`.
3. `cloog-isl/source/clast.c`, `unroll_jam`: a marked loop is unrolled only if
   its body is rectangular, that is, its iterator does not appear in the bounds
   of any loop inside it. Pluto's skew puts `c` in the bounds of `r` and `s`,
   and `r` in the bounds of `s`, so `c` and `r` are skipped. With `--identity`
   there is no skew, so they are unrolled too.

### How large a factor Pluto accepts

Folder `fp16_v512_m1_uk1`, its own `tile.sizes`, flags
`--pet --noparallel --ufactor=N`.

| N | `Cost for loop` in the log | Result |
|---|---|---|
| 2 | 27 | `s` unrolled |
| 3 | 25 | `s` unrolled |
| 4 | 23 | `s` unrolled |
| 5 | 21 | `s` unrolled |
| 8 | 15 | `s` unrolled |
| 15 | 1 | `s` unrolled |
| 16 | -1 | refused, output equals `out.c` |
| 32 | -33 | refused, output equals `out.c` |

The cost is `31 - 2N`, so Pluto accepts factors up to 15.

### Three ways tried to get `k` unrolled, factor 3

Folder `fp16_v512_m1_uk1` (strip of 32). All runs use `--ufactor=3`.

**A. Larger tile on `k`, same `input.c`.**

| `tile.sizes` | Flags | Loops unrolled | Statement copies | Result |
|---|---|---|---|---|
| `3 32 32 65 193` | `--pet --noparallel --ufactor=3` | `k` by 3 and `s` by 3 | 14 | strip tiling of `t` kept; order `k` block, strip, `k`, `c`, `r`, `s`, `t`; checksum matches |
| `32 32 32 65 193` | same | `k` by 3 and `s` by 3 | 14 | same unrolling; the strip loop is now outside `k`; checksum matches |

The main body has 9 statements: 3 sums, each getting all 3 taps, and each
tap's input is used by the 3 sums. 32 is not a multiple of 3, so the last 2
values of `k` go through a leftover loop, one at a time and with `s` not
unrolled.

**B. The tiled `out.c` given back to Pluto as input.** The vector-loop bounds
were written inline (`for (t11=32*t3;t11<=32*t3+31;t11++)`) and the two nests
wrapped in `#pragma scop`.

| Flags | Loops unrolled | Result |
|---|---|---|
| `--pet --noparallel --notile --ufactor=3` | `s` by 3 | Pluto sees that the strip index is `t11/32` and merges the strip back into one `t` loop of 0..1087; the tiling is lost; `k` not unrolled |
| `--pet --noparallel --identity --notile --ufactor=3` | `s` by 3 | order kept; `k` not unrolled |

The output does not compile as is: Pluto declares `t1`, `t2`, ... again.

**C. A stand-in call per strip, no `t11` loop.** Input: loops `k`, strip `j`,
`c`, `r`, `s` around `vmacc(&F[0][k][32*j], &I[0][c][32*j + 34*r + s],
W[k][c][r][s]);`, with `vmacc` defined as a scalar loop outside the SCoP so
the program still runs and prints the checksum.

| Flags | Dependences | Loops unrolled | `vmacc` calls | Result |
|---|---|---|---|---|
| `--pet --noparallel --notile --nounrolljam` | 12 | none | 1 | order `k, j, c, r, s`; checksum matches |
| `--pet --noparallel --notile --ufactor=3` | 12 | `k` by 3 and the strip `j` by 3 | 13 | `s` is now the innermost loop, so it is not unrolled; checksum matches |
| `--pet --noparallel --identity --notile --ufactor=3` | 12 | `k`, `j`, `c`, `r` by 3 | 121 | checksum matches |

### Without the skew (`--identity`), same strip tiling

Folder `fp16_v1024_m1_uk1` (strip of 64), same `input.c`. The tile lines are
now for `k`, `t`, `c`, `r`, `s` as written.

| `tile.sizes` | Flags | Loops unrolled | Statement copies | Result |
|---|---|---|---|---|
| `1 64 32 3 3` | `--pet --noparallel --identity --tile --nounrolljam` | none | 2 | nest `k`, strip, `c`, `r`, `s`, `t` with plain indices (`34 * r + s`, `W[k][c][r][s]`); the bias loop sits inside the (`k`, strip) nest, before the taps; checksum matches |
| `3 64 32 3 3` | `--pet --noparallel --identity --tile --ufactor=3` | `k`, `c`, `r`, `s`, all by 3 | 122 | main body of 81 statements; checksum matches |

Which flag causes the skew: folder `fp32_v2048_m1_uk1`, `tile.sizes`
`1 64 32 65 193`, base flags `--pet --noparallel --nounrolljam`, plus one
extra flag per run. The schedule is the first `T(S2)` line of the log.

| Extra flag | Schedule Pluto chose |
|---|---|
| none (the original command) | `k, t, c, 2c+r, 6c+2r+s` |
| `--notile` | same |
| `--nointratileopt` | same |
| `--noprevector` | same |
| `--nodiamond-tile` | same |
| `--nofuse` | same |
| `--maxfuse` | same loops; only the bias statement is placed differently |
| `--lastwriter` | same |
| `--notile --nointratileopt --noprevector --nodiamond-tile` | same |
| `--identity` | `k, t, c, r, s`, no skew |

All ten outputs give the reference checksum. No flag switches the skew on; it
comes from Pluto's own scheduling step, which runs unless `--identity` is
given.

Which step moves `t` inward: folder `fp32_v2048_m1_uk1`, `tile.sizes`
`1 64 32 65 193`, flags
`--pet --noparallel --identity --nounrolljam --nointratileopt`. Result: nest
`k`, strip, `t` inside the strip, then `c`, `r`, `s` (the order of `input.c`
with `t` cut into strips); checksum matches. So with `--identity` it is the
intra-tile step, on by default, that moves `t` to the innermost position. The
log of the normal `--identity` run shows the three stages of `T(S2)`: as
written, after tiling, after the intra-tile step.

In the 81-statement body the additions into one sum are no longer in `c`,
`r`, `s` order: `c`, `c+1`, `c+2` come first for the same `r`, `s`. The
checksum still matches because this test data is exact.

### Tile sizes as the switch for unrolling, with `--identity`, 2026-10-14

Pilot `input.c`, flags `--pet --noparallel --identity --ufactor=U`. The tile
lines are `k t c r s`. "Order" is the last `T(S2)` line without the scalar
positions. All outputs give the reference checksum.

| `tile.sizes` | U | Order after Pluto | Loops unrolled | Statement copies |
|---|---|---|---|---|
| `3 64 32 3 3` | 3 | `k` block, strip, `k`, `c`, `r`, `s`, `t` | `k`, `c`, `r`, `s` | 122 |
| `3 64 32 1 1` | 3 | same | `k`, `c`, `r`, `s` | 122 |
| `3 64 32 1 3` | 3 | same | `k`, `c`, `r`, `s` | 122 |
| `3 64 1 3 3` | 3 | `k` block, strip, `c`, `k`, `r`, `s`, `t` | `k`, `r`, `s` | 81 |
| `3 64 1 1 3` | 3 | same | `k`, `r`, `s` | 81 |
| `3 64 1 1 1` | 3 | same | `k`, `r`, `s` | 81 |
| `1 64 32 3 3` | 3 | `k`, strip, `c`, `r`, `s`, `t` | `c`, `r`, `s` | 122 |
| `1 64 1 3 3` | 3 | `k`, strip, `c`, `r`, `s`, `t` | `r`, `s` | 41 |
| `1 64 1 1 3` | 3 | same | `r`, `s` | 41 |
| `1 64 1 1 1` | 3 | same | `r`, `s` | 41 |
| `2 64 1 3 3` | 2 | `k` block, strip, `c`, `k`, `r`, `s`, `t` | `k`, `r`, `s` | 31 |
| `2 64 32 3 3` | 2 | `k` block, strip, `k`, `c`, `r`, `s`, `t` | `k`, `c`, `r`, `s` | 32 |
| `8 64 1 3 3` | 8 | `k` block, strip, `c`, `k`, `r`, `s`, `t` | `k`, `r`, `s` in the code | 1171 |
| `8 64 32 3 3` | 8 | `k` block, strip, `k`, `c`, `r`, `s`, `t` | `k`, `c`, `r`, `s` in the code | 4682 |
| `8 64 8 3 3` | 8 | same, `c` in tiles of 8 | `k`, `c`, `r`, `s` in the code | 9363 |
| `15 64 1 3 3` | 15 | `k` block, strip, `c`, `k`, `r`, `s`, `t` | `k`, `r`, `s` in the code | 7233 |
| `16 64 1 3 3` | 16 | same | none, refused | 3 |

What the tile sizes do with `--identity`:

- Only the lines for `k`, `t`, `c` count. `r` and `s` are not in the tiled
  group, so lines 4 and 5 are ignored and `r`, `s` always get the factor.
- `k` (corrected after the measured grid below): `k` is unrolled by the factor
  with tile 1 as well. The rows above with `k` tile 1 show the factor on `t2`,
  which is the `k` loop. Its tile only decides where `k` sits.
- `c`: a tile of at least the factor unrolls it. Tile 1 does not. With a `k`
  tile above 1, a `c` of tile 1 ends up outside the unrolled `k`; with `k`
  tile 1 it stays inside.
- `r` and `s` have 3 iterations, so they are really unrolled only with factor
  2 or 3. With a larger factor their unrolled bodies are in the file but never
  run (that is where the large statement counts come from).
- With `r` and `s` unrolled (factor 3, tile `3 64 1`), the 27-statement body
  lists the taps with `r` changing fastest: (r,s), (r+1,s), (r+2,s), then s+1.
  So the additions into one sum are no longer row by row.

### Which tile of `k` fits which factor

Folder `fp16_v1024_m2_uk1` (strip of 128), same `input.c`, `tile.sizes` =
`<k tile> 128 32 65 193`, flags `--pet --noparallel --ufactor=N`. All outputs
give the reference checksum.

"Statements per body" lists the loop bodies in order: `k` and `s` both
unrolled, then `k` unrolled with one tap, then the leftover `k`.

| `k` tile | N | Loops unrolled in the code | Statements per body | What runs |
|---|---|---|---|---|
| 1 | 3 | `s` | 3, 1 | `k` is a tile loop, never unrolled |
| 2 | 3 | `k` and `s` | 9, 3, 1 | the tile holds 2 values of `k`, fewer than 3: the unrolled body never runs |
| 3 | 3 | `k` and `s` | 9, 3, 1 | 9-statement body; only the last 2 `k` are leftover |
| 6 | 3 | `k` and `s` | 9, 3, 1 | same, two unrolled steps per tile |
| 8 | 3 | `k` and `s` | 9, 3, 1 | 6 of every 8 `k` unrolled, 2 leftover in every tile |
| 32 | 3 | `k` and `s` | 9, 3, 1 | 30 `k` unrolled, 2 leftover; strip loop outside `k` |
| 4 | 8 | `k` and `s` | 64, 8, 1 | the tile holds 4, fewer than 8: nothing unrolled runs |
| 8 | 8 | `k` and `s` | 64, 8, 1 | the 8-statement body (`k` by 8, one tap at a time); the 64-statement body is dead because `s` has 3 iterations |
| 16 | 8 | `k` and `s` | 64, 8, 1 | same, two unrolled steps per tile |
| 7 | 7 | `k` and `s` | 49, 7, 1 | 7-statement body; the last 4 `k` are leftover |
| 15 | 15 | `k` and `s` | 225, 15, 1 | 15-statement body; the last 2 `k` are leftover |
| 16 | 16 | none | 1 | refused, output equals `out.c` |

# Classic NCHW convolution (`nchw/`), 2026-10-14

The same process as for the stream convolution, on the classic loop nest
`k, oj, oi, c, r, s` (FLOW 1 of `pluto_conv_nchw_input.c`, with the bias inside
the SCoP as in `conv_nchw_stream.c`). Input: `nchw/conv_nchw.c`. Pilot layer
C = K = 32, P = Q = 32; reference checksum -6895.0 (the same as the stream).

```bash
gcc -E -P -DB=1 -DC=32 -DK=32 -DP=32 -DQ=32 nchw/conv_nchw.c -o input.c
```

Every run is inside a memory limit (3 GB for the runs up to the grid, 2 GB
after the machine froze with 6 parallel runs) and a timeout.

### N1. Pluto's own schedule, no tiling

Folder `nchw/step1_sched/`.

```bash
~/pluto/polycc input.c --pet --noparallel --notile --nounrolljam --debug -o sched.c > sched.log 2>&1
```

Schedule `T(S2): (1, k, oj, c, 2c+r, 6c+2r+s, oi)`: the same skew as for the
stream, `oi` innermost (the vector loop). The bias goes into its own nest.
Checksum matches.

### N2. The tile sweep

48 folders `nchw/step2_tiles/fp{16,32}_v{256..8192}_m{1,2,4,8}/`, script
`nchw/step2_tiles.sh`. `tile.sizes` = `1 1 VLMAX 32 65 193` (band `k`, `oj`,
`oi`, `c`, `2c+r`, `6c+2r+s`).

```bash
~/pluto/polycc input.c --pet --noparallel --nounrolljam --debug -o out.c > out.log 2>&1
```

All 48 checksums match (`step2_tiles/results.tsv`). Only three different
`out.c`: tile 8 (fp32 VLEN 256 m1), tile 16 (three folders), whole row (the
other 44, every VLMAX from 32 up).

### N4. Unroll-and-jam on the tile sweep

All 48 folders, script `nchw/step4_unroll.sh`, same `input.c` and
`tile.sizes`.

```bash
~/pluto/polycc input.c --pet --noparallel --debug -o out_unrolled.c > out_unrolled.log 2>&1
~/pluto/polycc input.c --pet --noparallel --ufactor=N --debug -o out_unrolled_uN.c > out_unrolled_uN.log 2>&1   # N = 2, 3, 4, 8
```

240 outputs, all checksums match (`step2_tiles/results_unrolled_factors.tsv`).
As for the stream: only `s` unrolled (factor 2: 2 + 1 leftover; 3: all three;
4, 8 and the default: a body that never runs).

### N5. Unroll map with tile sizes

141 runs, each in `nchw/pluto/<name>/` with `input.c`, `tile.sizes`, `out.c`,
`out.log` and the exact command in `command.txt`; tool
`nchw/pluto_probe.py` (16 exploratory runs first, then `--grid`); results in
`nchw/pluto/results.tsv` and `nchw/PLUTO_UNROLL_MAP.md`.

```bash
~/pluto/polycc input.c --pet --noparallel --identity --ufactor=U --debug -o out.c > out.log 2>&1
```

| Folder names | Flags besides `--pet --noparallel` | `tile.sizes` (k oj oi c r s) | U |
|---|---|---|---|
| `id_k{1,2,U}_p{1,2,U}_c{1,U,32}_uU` | `--identity --ufactor=U` | `kt pt 16 ct 3 3` | 2 to 5 |
| `id_k{1,U}_p2_c{1,U,32}_uU`, `id_k2_p1_c1_uU`, `id_k1_p1_c1_uU` | same | same | 6, 7, 8 |
| `id_k{1,U}_p2_c1_uU`, `id_k2_p1_c1_uU`, `id_k1_p1_c1_uU` | same | same | 12, 15 |
| `id_k1_p8_c1_u8`, `id_k1_p2_c32_u3` and the other exploratory runs | same | as in the name | as in the name |
| `id_k1_p1_c{1,32}_u1` | `--identity --nounrolljam` | `1 1 16 c 3 3` | 1 |
| `sk_k{1,U}_p{1,U}_c32_uU` | `--ufactor=U` (Pluto's own schedule) | `kt pt 16 32 65 193` | 2, 3, 8 |
| `sk_k1_p1_c32_u1` | `--nounrolljam` | `1 1 16 32 65 193` | 1 |

All 141 outputs give the reference checksum. Factors 12 and 15 with `c`
unrolled were not run: with the tile of `oj` at 2 the file holds the unrolled
`oj` body that never runs, times U copies of `c`, hundreds of MB per output.
Main findings: the tiles of `k` and `oj` switch their unrolling (a tile of 2
below the factor turns a loop off); one factor for all loops, at most 15; with
both unrolled Pluto produces U^2 sums, which fit the registers only up to U = 5.

### N6. `--rar` on the classic NCHW (input reuse), 2026-10-14

Folder `nchw/rar/`, one subfolder per run with `input.c`, `out.c`, `out.log`
and `command.txt`; script `nchw/rar/run_rar.sh` for the first table. No
`--pet` (with `--pet`, `--rar` is ignored). Memory limit 2 to 3.5 GB.

```bash
~/pluto/polycc input.c --noparallel --notile --nounrolljam [--rar] [--lastwriter] --debug -o out.c > out.log 2>&1
```

| Input | Flags besides `--noparallel --nounrolljam --debug` | Deps | Result |
|---|---|---|---|
| `conv_nchw.c`, 7 shapes (pilot; K64 C32 P32; K32 C64 P32; K64 C8 P8; K64 C8 P4; K128 C16 P4; K16 C64 P56) | `--notile` | 11 | `k, oj, c, 2c+r, 6c+2r+s, oi` for every shape |
| same 7 shapes | `--notile --rar` | 21 | fails: `ERROR: Not enough memory to allocate constraints` (2 GB; the pilot also at 3.5 GB) |
| `pluto_conv_nchw_input.c` FLOW 1 (no bias statement), pilot | `--notile --rar` | 17 | fails the same way at 3 GB |
| `conv_nchw.c`, pilot, K64 C8 P4, K128 C16 P4, K64 C32 P32 | `--notile --rar --lastwriter` | 27 to 31 | `k, oj, oi, c, oj+2c+r, 2oj+oi+6c+2r+s`; checksums match |
| `conv_nchw.c`, pilot, `tile.sizes` `1 1 16 32 96 288` | `--rar --lastwriter` | 31 | same order tiled; `oi` is not the innermost loop, no vector loop; checksum matches |

`--lastwriter` (fewer transitive RAW/WAW dependences) is what lets `--rar`
finish. With it, Pluto expresses the inner hyperplanes in input coordinates
(`oj+r` = input row, `oi+s` = input column) but keeps `k, oj, oi` outermost:
the order stays output stationary, and the vectorizable `oi` is no longer the
innermost loop.

# NCHWc and the FLOW inputs, 2026-10-14

### C1. Does the order written in the input change Pluto's own schedule?

Folder `nchwc/out_of_plan/C1_sched_flows/`, script `run.sh`; one subfolder per input with
`input.c`, `out.c`, `out.log`, `command.txt`. Inputs:
`pluto_conv_nchwc_input.c` (B = 8 and 16, FLOW 0 to 3) and
`pluto_conv_nchw_input.c` (FLOW 0 to 3), pilot layer, no bias statement.

```bash
gcc -E -P -DN=1 -DC=32 -DK=32 -DP=32 -DQ=32 -DB=8 -DFLOW=F pluto_conv_nchwc_input.c -o input.c
~/pluto/polycc input.c --pet --noparallel --notile --nounrolljam --debug -o out.c > out.log 2>&1
~/pluto/polycc input.c --pet --noparallel --nounrolljam --debug -o out.c > out.log 2>&1   # *_tiled, default tiles
```

| Input | FLOW as written | Pluto's schedule (last `T(S1)`) |
|---|---|---|
| NCHWc B=8, B=16 | 0 `kb,cb,oj,oi,r,s,cc,kk` | `kb, oj, oi, kk, cb, 2cb+r, 6cb+2r+s, cc` |
| | 1 `kb,oj,oi,cb,r,s,cc,kk` | the same; `out.c` identical to FLOW 0 |
| | 2 `kb,cb,r,s,cc,oj,oi,kk` | the same loops (only the index expressions are written in another order) |
| | 3 `cb,oj,oi,r,s,cc,kb,kk` | `oj, oi, kb, kk, cb, 2cb+r, 6cb+2r+s, cc` |
| NCHWc B=8, tiled | 1 | point loops `kb, oj, oi, cb, 2cb+r, 6cb+2r+s, cc, kk`: `kk` innermost, vector loop |
| | 3 | point loops `oj, oi, kb, cb, 2cb+r, 6cb+2r+s, cc, kk` |
| classic NCHW | 0, 1, 2 | `k, oj, c, 2c+r, 6c+2r+s, oi` |
| | 3 | `oj, k, c, 2c+r, 6c+2r+s, oi` |

All checksums match. Without `--identity`, every FLOW ends output stationary
(the whole sum over `cb`, `r`, `s`, `cc` inside the loops of one output); the
written order only changes the order of the outer parallel loops (FLOW 3 puts
the pixels before `kb`). Untiled, Pluto leaves `cc` innermost and `kk` is not
the vector loop; with tiling the intra-tile step moves `kk` innermost.

### C2. The RBP x RBQ register block of the blocked direct convolution

The user's reference algorithm (blocked direct convolution: loops
`kb, cb, ojb, oib, r, s, k (vector), c, p, q`, an RBP x RBQ block of output
pixels whose sums stay in registers, each weight vector used by the whole
block). Folder `nchwc/out_of_plan/C2_regblock/`, one subfolder per run with `input.c`,
`tile.sizes`, `out.c`, `out.log`, `command.txt`; `nchwc/bodies.py` measures the
bodies that run (counters, as `pluto_probe.py`). B = 8, factor 3, pilot layer.

```bash
gcc -E -P -DN=1 -DC=32 -DK=32 -DP=32 -DQ=32 -DB=8 -DFLOW=F pluto_conv_nchwc_input.c -o input.c
~/pluto/polycc input.c --pet --noparallel [--identity] --ufactor=3 --debug -o out.c > out.log 2>&1
```

| Run | FLOW, schedule | `tile.sizes` | Main body (share of the work) |
|---|---|---|---|
| `sched_flow1_p3_q3` | 1, Pluto's own (band `kb oj oi kk cb 2cb+r 6cb+2r+s cc`) | `1 3 3 4 4 65 193 8` | 66%: **9 pixels (3 x 3), 1 `kb`, 9 weight vectors** each used by the 9 pixel sums; order `kb, oj/3, oi/3, strip, cb, r, s, cc`: the sums stay over all `cb` |
| `id_flow0_p3_q3` | 0 (the paper's order), `--identity` | `1 1 3 3 3 3 8 4` | 37%: 9 pixels, but 3 `kb` and 243 weight vectors (`kb`, `cb`, `cc` unrolled too); 25% in leftover bodies |
| `id_flow0_p3_q3_kboff_ccoff` | 0, `--identity` | `2 1 3 3 3 3 2 4` | 49%: 9 pixels, 1 `kb` (tile 2 switched `kb` off), 81 weight vectors (`cb` and `cc` still unrolled) |

All checksums match. With 32 pixels per row and a block of 3, 2 of every 32
rows and columns go through leftover bodies.

### C3. The Georganas algorithm itself as Pluto's input

Folder `nchwc/out_of_plan/C3_C4_paper_input/`: `georganas_nchwc_input.c` (also
in `nchwc/`, where the plan starts from it) is the NCHWc input
with the kernel written as the paper's blocked loop nest (`kb, cb, ojb, oib,
r, s, cc, p, q, kk`, `oj = ojb*RBP + p`, `oi = oib*RBQ + q`; the vector `kk`
innermost in this scalar form). B = 8, RBP = RBQ = 4, pilot layer; checksum
-6895.0. One subfolder per run with `input.c`, `out.c`, `out.log`,
`command.txt`.

```bash
gcc -E -P -DN=1 -DC=32 -DK=32 -DP=32 -DQ=32 -DB=8 -DRBP=4 -DRBQ=4 georganas_nchwc_input.c -o input.c
~/pluto/polycc input.c --pet --noparallel [--identity] [--notile] --nounrolljam --debug -o out.c > out.log 2>&1
```

| Run | Flags | Pluto's schedule |
|---|---|---|
| `sched_notile` | `--notile` | `kb, ojb, oib, p, q, cb, 2cb+r, 6cb+2r+s, 63cb+21r+7s+cc, kk` |
| `sched_tiled` | default tiles (32) | the same, tiled |
| `identity_notile` | `--identity --notile` | the paper's order kept: `kb, cb, ojb, oib, r, s, cc, p, q, kk` |

All checksums match. Pluto's own scheduler moves `p` and `q` back next to
`ojb`, `oib` (plain pixel loops) and `cb` inside: it undoes the paper's
blocking and gives the same output-stationary nest as the naive FLOWs (C1).
Only `--identity` keeps the paper's order.

### C4. Intra-tile step on the register-blocked Georganas input

Folder `nchwc/out_of_plan/C3_C4_paper_input/`, `identity_tiled_intratile` and
`identity_tiled_nointratile`; B = 8, RBP = RBQ = 4; `tile.sizes`
(`kb cb ojb oib r s cc p q kk`) `1 1 8 8 3 3 8 4 4 4`.

```bash
~/pluto/polycc input.c --pet --noparallel --identity --nounrolljam [--nointratileopt] --debug -o out.c > out.log 2>&1
```

Both give the same `out.c`, with the order as written
(`kb, cb, ojb, oib, r, s, cc, p, q, kk`; `kk` already innermost, so the
intra-tile step has nothing to move). Checksums match.

### C5. Which loop Pluto marks as the vector loop in the Georganas input

Folder `nchwc/out_of_plan/C5_vector_pragmas/`; conv1_2, B = 16, RBP = 2,
RBQ = 8 (`georganas_nchwc_input.c`), default tile sizes.

```bash
gcc -E -P -DN=1 -DC=32 -DK=32 -DP=32 -DQ=32 -DB=16 -DRBP=2 -DRBQ=8 georganas_nchwc_input.c -o input.c
~/pluto/polycc input.c --pet --noparallel [--identity] [--notile] --nounrolljam --debug -o out.c > out.log 2>&1
```

| Run | Order | Vector loop |
|---|---|---|
| `identity_notile` | `kb, cb, ojb, oib, r, s, cc, p, q, kk` | `kk`, `lbv=0; ubv=15;` with `#pragma ivdep` / `#pragma vector always` |
| `identity_tiled` | the same (same loop nest) | the same |
| `sched_tiled` | `kb, ojb, oib, p, q, cb, 2cb+r, 6cb+2r+s, cc, kk` | the same `kk` loop, but `p`, `q` outside `cb`: no register block |

All checksums match. In every run the marked loop is `kk`, the whole block
(0..B-1, one vector of B channels); `p` and `q` are the two loops right
outside it with `--identity`.

### C6. The Georganas input in the paper's exact loop order

The paper lists `r, s, k, c, p, q` (k = the vector); C3 to C5 used
`r, s, c, p, q, k`. Folder `nchwc/out_of_plan/C6_paper_literal_order/`
(`georganas_literal_input.c`, now also `nchwc/georganas_nchwc_input.c`);
conv1_2, B = 16, RBP = 2, RBQ = 8.

```bash
~/pluto/polycc input.c --pet --noparallel --identity [--notile] --nounrolljam --debug -o out.c > out.log 2>&1
```

| Run | Final order | Vector loop |
|---|---|---|
| `identity_notile` | `… r, s, kk, cc, p, q` (as written) | `q` (`ubv=7`): 8 pixels B elements apart, strided |
| `identity_tiled` | `… r, s, cc, p, q, kk` (the intra-tile step moved `kk` innermost) | `kk` (`ubv=15`) |
| `identity_tiled_nointratile` (`--nointratileopt`) | `… r, s, kk, cc, p, q` (as written) | `q` (`ubv=7`) |

All checksums match. With tiling, Pluto turns the paper's order into the
nest used in C3 to C5; it is the intra-tile step that moves `kk` (tiling
alone does not). The default tiles (32) cover every loop here, so no tile loop
appears in the code. (A first attempt that wrote `kk, p, q, cc` by mistake
was deleted before it was recorded.)

### C7. The two input forms over every configuration of the plan

Folder `nchwc/out_of_plan/C7_input_forms/`: script `pluto_forms.py`, runs in
`runs/<layer>_B<b>_p<RBP>q<RBQ>_<form>/` (each with `command.txt`), summary
`runs/forms.tsv`. Configurations: conv1_2 (B = 8, 16, 32) and conv2_2
(B = 8, 16, 32, 64), every register block RBP x RBQ that divides the image
and has at most 30 sums (15 shapes, from 1 x 1 to 16 x 1). No bias statement.

| Form | Input | Flags besides `--pet --noparallel --identity --nounrolljam` | Runs | Result |
|---|---|---|---|---|
| A | paper's order (`k, c, p, q`), `georganas_nchwc_input.c` | `tile.sizes` 1024 on every line (nothing cut; the intra-tile step runs) | 105 | 30 ok, all identical to B; **75 abort** |
| A0 | the same | default tile sizes (32); B = 64 only | 15 | **15 abort** |
| B | `k` innermost (`c, p, q, k`), `georganas_nchwc_kinner_input.c` | `--notile` | 105 | **105 ok**; checksums match; vector loop `kk` = 0..B-1 everywhere |

The aborts are Pluto's known failure with one-iteration loops ("Can't
associate domain iterator ... with time iterators", assertion in
`pluto_stmt_get_remapping`): pet turns such a loop into a constant and the
intra-tile step then fails. Form A aborts exactly when RBP = 1, RBQ = 1, or
B = K (one channel block: B = 32 for conv1_2, B = 64 for conv2_2). Form B does
not run the intra-tile step and is not affected. Where both run, the code is
the same (loop nest compared with the `tN` names normalized). Because every
B = 64 run aborted, A0 could not show whether the default tile cuts `kk`.

Decision: the plan uses form B (`k` innermost, `--identity --notile`).

### C8. The NCHWc plan: Pluto on the register-blocked input (form B)

Folder `nchwc/pluto/<layer>_B<b>_p<RBP>q<RBQ>/` (with `command.txt`), script
`nchwc/run_pluto.py`, summary `nchwc/pluto/results.tsv`. Input
`nchwc/conv_nchwc_rb.c`: the register-blocked nest with `k` innermost (form B
of C7) plus the bias statement as a first nest. Configurations: conv1_2
(B = 8, 16, 32) and conv2_2 (B = 8, 16, 32, 64), 15 register blocks each
(RBP x RBQ dividing the image, at most 30 sums): 105 runs.

```bash
gcc -E -P -DN=1 -DC=.. -DK=.. -DP=.. -DQ=.. -DB=b -DRBP=.. -DRBQ=.. conv_nchwc_rb.c -o input.c
~/pluto/polycc input.c --pet --noparallel --identity --notile --nounrolljam --debug -o out.c > out.log 2>&1
```

First attempt: the 30 runs with B = K (one channel block: conv1_2 B = 32,
conv2_2 B = 64) aborted with the bias statement in the program (assertion in
`pluto_stmt_get_remapping`, the one-iteration-loop failure; without the bias
they had run, C7). Fix in the input: like the batch loop (`FOR_N`), the `kb`
and `cb` loops are written only when they have more than one iteration
(`FOR_KB`, `FOR_CB`). Rerun: **105 of 105 ok**, all checksums match, the
order is the one written, and the vector loop is `kk` = 0..B-1 everywhere.
