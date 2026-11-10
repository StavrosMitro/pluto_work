# Register budgets for the input-stationary paths

FP and vector registers are separate banks. Retained scalar inputs and scalar dot
accumulators use FP registers; they must not be counted as vector-register groups.
Aligned vector groups always consume LMUL physical vector registers.

| LMUL | All groups in the output-vector/NCHW paths | Groups available in the dot path | Dot input groups after ld / db weights |
|---:|---:|---:|---:|
| 1 | 32 | 31 | 30 / 29 |
| 2 | 16 | 15 | 14 / 13 |
| 4 | 8 | 7 | 6 / 5 |
| 8 | 4 | 3 | 2 / 1 |

The last column is the streaming-reduction upper bound. Deferred reduction additionally
reserves one vector product accumulator per distinct output in the MAC block; it is
chosen only when these accumulators and peak live inputs all fit. Otherwise it uses
streaming reduction.

The current dot lowering reserves **v31** for its one-element reduction seed and
result. Reduction destination/scalar-move instructions do not allocate LMUL-sized
groups, but an input/weight group containing v31 cannot stay live while that seed
is written. Hence the available source groups are floor(31/LMUL), with one group
for ld weights or two for double-buffered weights. This is a property of this
allocation/lifetime scheme, not a claim that every RVV dot implementation must use
this exact schedule. The maximum physical usage can therefore be 31/31/29/25
registers for m1/m2/m4/m8 even when all usable groups are occupied.

Output-vector NCHWc retains scalar input in FP registers, loads vector weights,
and holds vector outputs. NCHW retains vector input and vector output; weights are
scalar operands. Their constraints differ from the input-vector dot path.

The lowerer separately limits retained scalar inputs to 31 and scalar dot
accumulators to 30. Compiler FP stack operations are audited after compilation;
source-level retention is not a promise that the compiler never spills.

Larger LMUL is eligible in the FPGA harness only when it can increase the active
length of at least one vector loop. The maximum AVL is observed from the validated
schedule rather than assumed to equal B: unroll/axis stride can reduce it. All four
LMULs are still validated on the host, including those a particular FPGA VLEN skips.
