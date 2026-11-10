# Forward-style dWeights source format

The formatter uses the existing forward kernels as the presentation model:
one instruction per inline-assembly statement/source line, two-space loop
indentation, compact declarations and meaningful loop names. Multi-instruction
reduction blocks retain their instruction grouping with one C string per line.
Compiler constraints/clobbers remain explicit.

Pluto schedule iterators are presented as nb (batch tile), n, k, c, r, s,
h, w or t. The strip origin is lbv, its returned length is vl, and vl_acc
is the initialized lane count for spatial horizontal reduction. Original
initialization-loop iterator names are reused after that initialization ends.
Unused bare integer declarations are removed and duplicates consolidated.
Every accumulator region states its accumulator/input/G register groups.

The transformation preserves loop structure, unroll factors, array indexing,
instruction order, constraints and register allocation requirements. In
particular, a remaining r/s loop with bounds0..0 is the original single full
unrolled block; the three tap offsets occur in its instruction body. It was
not rescheduled or removed as part of this formatting change.

The formatter is called by both `rvv_lower.py` and `unroll_kernels.py`, so
regeneration retains this format. Source production tracks its hash.
The scalar pre-lowering `scalar_unrolled.c` views retain their original Pluto
iterator names; the readable RVV implementation to inspect is `rvv.c`.

`summary.json` records normalized executable-token/assembler equivalence for
every changed source, plus representative compiled allocated-section/relocation
comparisons. Cached numerical results are reused only after compiled payload
equivalence. No new numerical runs or im2col/GEMM changes are required.
`before_sources.tar.gz` preserves the prior source/evidence snapshot; it is an
audit archive, not an active second kernel collection. The migration script
is retained for the record; normal generation uses the formatter directly.
