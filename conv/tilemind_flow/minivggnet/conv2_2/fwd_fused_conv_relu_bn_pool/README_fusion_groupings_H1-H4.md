> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# Conv2_2: H1–H4 scalar, tiled και RVV kernels

N32,C=K64,H=W16, FP32, training BN, 2×2/stride2 pooling.

**12/12 scalar και 12/12 tiled PASS**, 3 datasets, bitwise/bounds και exact argmax.

| ID | Fusion groups | FLAT | NCHW | NHWC |
|---|---|---|---|---|
| H1 | Conv→ReLU→BN→Pool | [scalar](FLAT/H1/scalar.c) · [tiled](FLAT/H1/tiled.c) | [scalar](NCHW/H1/scalar.c) · [tiled](NCHW/H1/tiled.c) | [scalar](NHWC/H1/scalar.c) · [tiled](NHWC/H1/tiled.c) |
| H2 | Conv→ReLU / BN→Pool | [scalar](FLAT/H2/scalar.c) · [tiled](FLAT/H2/tiled.c) | [scalar](NCHW/H2/scalar.c) · [tiled](NCHW/H2/tiled.c) | [scalar](NHWC/H2/scalar.c) · [tiled](NHWC/H2/tiled.c) |
| H3 | Conv→ReLU / BN / Pool | [scalar](FLAT/H3/scalar.c) · [tiled](FLAT/H3/tiled.c) | [scalar](NCHW/H3/scalar.c) · [tiled](NCHW/H3/tiled.c) | [scalar](NHWC/H3/scalar.c) · [tiled](NHWC/H3/tiled.c) |
| H4 | Conv→ReLU→BN / Pool | [scalar](FLAT/H4/scalar.c) · [tiled](FLAT/H4/tiled.c) | [scalar](NCHW/H4/scalar.c) · [tiled](NCHW/H4/tiled.c) | [scalar](NHWC/H4/scalar.c) · [tiled](NHWC/H4/tiled.c) |

NHWC: κανένα χειροκίνητο reordering. FLAT/NCHW: innermost spatial MAC axis πριν και μετά το tiling.

LLC budget 2 MiB, reserve 0, unchanged TileMind solver και stock Pluto.

[Πλήρης αναφορά](../../../../../experiments/fusion/four_variants_20261116/README.md) · [Validation manifest](../../../../../results/fusion/four_variants_20261116/SUMMARY.json)

**Ενεργό RVV flow: μόνο inline vector assembly, χωρίς intrinsics ή wrappers.**

Το ReLU είναι `vfmax` στον ίδιο Conv accumulator, με μηδέν επιπλέον vector registers.
Τα παρακάτω `simple.c` είναι οι εκδόσεις **χωρίς register unrolling**.

**Placement review 2026-11-16:** και οι 12 simple διορθώθηκαν για περιττά
configurations και memory traffic. Πέρασαν πραγματικό Spike VLEN512 με
3 datasets/13 buffers και machine assembly audit για τα δύο ABIs.
[Ευρήματα, μετρήσεις και εναπομείναντα vset](../../../../../docs/FUSION_SIMPLE_PLACEMENT_REVIEW_20261116.md).
Οι 3.312 unrolled/control C κώδικες διατηρήθηκαν αμετάβλητοι.

| Assembly | FLAT | NCHW | NHWC |
|---|---|---|---|
| H1 | [simple](FLAT/H1/rvv_asm/simple.c) · [όλα τα register blocks](FLAT/H1/rvv_asm/INDEX.md) | [simple](NCHW/H1/rvv_asm/simple.c) · [όλα τα register blocks](NCHW/H1/rvv_asm/INDEX.md) | [simple](NHWC/H1/rvv_asm/simple.c) · [όλα τα register blocks](NHWC/H1/rvv_asm/INDEX.md) |
| H2 | [simple](FLAT/H2/rvv_asm/simple.c) · [όλα τα register blocks](FLAT/H2/rvv_asm/INDEX.md) | [simple](NCHW/H2/rvv_asm/simple.c) · [όλα τα register blocks](NCHW/H2/rvv_asm/INDEX.md) | [simple](NHWC/H2/rvv_asm/simple.c) · [όλα τα register blocks](NHWC/H2/rvv_asm/INDEX.md) |
| H3 | [simple](FLAT/H3/rvv_asm/simple.c) · [όλα τα register blocks](FLAT/H3/rvv_asm/INDEX.md) | [simple](NCHW/H3/rvv_asm/simple.c) · [όλα τα register blocks](NCHW/H3/rvv_asm/INDEX.md) | [simple](NHWC/H3/rvv_asm/simple.c) · [όλα τα register blocks](NHWC/H3/rvv_asm/INDEX.md) |
| H4 | [simple](FLAT/H4/rvv_asm/simple.c) · [όλα τα register blocks](FLAT/H4/rvv_asm/INDEX.md) | [simple](NCHW/H4/rvv_asm/simple.c) · [όλα τα register blocks](NCHW/H4/rvv_asm/INDEX.md) | [simple](NHWC/H4/rvv_asm/simple.c) · [όλα τα register blocks](NHWC/H4/rvv_asm/INDEX.md) |

3.288 maximal configurations και 24 historical controls, για VLEN256–8192 και useful LMUL1/2/4/8.
[Κανόνες, axes, budgets και έλεγχοι](../../../../../experiments/fusion/four_variants_20261116/ASM_README.md).

Τα προηγούμενα `rvv/` U2/U4 αποτελούν ιστορικό intrinsic pilot. Το ενεργό path είναι `rvv_asm/`.
Δεν έγινε FPGA execution ή νέα μέτρηση κύκλων.
