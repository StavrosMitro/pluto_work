# Readable inline assembly

`dweights/rvv_lower.py::asm` now emits one RVV instruction per C source line,
using adjacent string literals in a single ordered asm block. Constraints
and clobbers follow on separate lines, with four clobber names per line.
Instruction order, operands, constraints and clobbers are unchanged.

For LMUL4, an operation writing v4 also writes its physical group v4–v7.
The example's three accumulator groups and two input groups therefore require
the twenty clobbers v4–v23. These declarations inform compiler register
allocation. The memory clobber describes otherwise hidden pointer accesses
to the compiler; it is not a hardware fence instruction.

All60 old/new sources have identical lexical tokens after concatenating
adjacent C strings and ignoring whitespace/comments. All6 sampled production
objects are byte-identical. The4 retained Spike specimen objects are identical
after removing debug metadata (source line numbers changed). Their existing
numerical results were reused with this explicit proof; no new Spike runs.
See `summary.json` for before/after hashes and comparison results.
