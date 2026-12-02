> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# Single-kernel old-path probe — L4_V2048

**PASS**: conv1_1 Flat Forward, N=32, one dataset,
`v2048_m1_un1_uk1_ur3_us3_uvt17_sp`.

- Whole layer: **20,683,778 cycles**, about 0.413676 seconds at 50 MHz.
- Dense outputs checked: **1,048,576**, bad=0.
- Sentinel=0; no recorded trap. Standard poll reported completion after 3 s
  including setup/validation, excluding programming/loading.

The unchanged supplied RVV C source is copied as rvv_original.c and verified
against its supplied SHA256. A wrapper aliases kernel→compute and O→B for the
existing separate driver contract. No convolution arithmetic was rewritten.
The old flat_correction driver/build/linker/runtime were used; the only runtime
driver change is running dataset0 only. Native reference buffers were generated
by the unmodified old driver and its independent dense convolution formula.
No custom progress registers or progress watchdog were introduced.

Fresh PL L4_V2048, existing aligned prep/load, full image MD5 verification on SD
and DDR (chunked reads), then old k4_app_poll.sh with 20 s for the single binary.
Kernel timing includes padding + compute + separate vector compaction, while
initialization/poison/check and forward weight preparation are outside timing.

This establishes that this single-kernel case works with the old path. It is
not a controlled proof that grouping four kernels caused the earlier failures:
the earlier failed four-kernel probe was at V512 and also had a different
harness, data/reference formulas and memory layout. No universal claim about
all kernels/architectures follows from this one pass.

[Raw log](board_run/result.txt) · [Run metadata](board_run/status.json) · [Source row](source_row.json)
