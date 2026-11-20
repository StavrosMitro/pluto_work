# Isolated vectorized separate compaction cost

16 selected architecture/kernel cases, two datasets each. Forward N=1, dInput
N=32; the same four architectures as the original 32-run comparison.

The diagnostic driver executes padding and the unchanged compute function first,
then measures fence; rdcycle -> compact_output -> fence; rdcycle. Full dense output
is validated afterwards. The producer therefore establishes the input/cache state;
this does not time compaction on an unrelated pre-filled buffer.

Initialization, padding and convolution are outside this diagnostic interval.
The existing whole-layer measurements are kept unchanged and are not replaced.
These are new binaries and a separate SD deployment/results directory.

The console RESULT total field means compaction-only cycles in these diagnostic
binaries. The output CSV explicitly names this column compaction_cycles.
The value includes timing-boundary cost and the final fence. Additional fences
serialize the producer/consumer boundary, so this is not an exact additive
attribution or a measured end-to-end saving from eliminating compaction.

No scalar compaction variant is included. The compaction code is the same
vectorized implementation as the successful separate version.
