# dInput: current coverage and proposed measurement policy

2026-10-29. This note does not generate kernels, change the existing pool,
prune candidates, or run FPGA measurements.

## Current decision: vector register blocking only

The latest user decision supersedes the three-point Uk proposal below.
For the active batch-32 FPGA suite, fix Uk=1 and vary only the independent
output blocks and useful LMUL choices. Uk>1 does not add live vector groups
in this emitter and is outside the current study. All existing kernel sources
and older binaries are retained; exclusion is from scheduling, not deletion.

The main pool still requires componentwise-maximal feasible vector output
blocks. It contains 129 batch-32 kernels. Keep six preferred-access vectorized
baselines as explicit controls, plus three existing Un=4 controls, since batch
blocking does add independent vector accumulators. This gives 138 sources.
The NHWC controls use double buffering; spatial controls use slides. Matched
loads-only controls and full reduction-unroll controls are not scheduled.
The existing full 3x3 tap exposure remains necessary for the slides schedule;
it is not a new reduction-unroll sweep.

Execution policy updated by the user on 2026-10-30: one linked kernel per
binary, one kernel per run, ten seconds from GPIO reset release, after
programming/loading. No longer initial checks or timeout-driven group splitting.
The complete program window includes initialization/checking/exit; cycle counts
still measure the kernel call alone. There are 138 single-kernel images and
561 eligible kernel/architecture executions, with unchanged Uk=1 source kernels.
Current selection and SD files are in `../../fpga/dinput_n32_single/`.
The previous 29 grouped images and their results remain under
`../../fpga/dinput_n32_vector_blocks/`; they are not reused as results of the
new single-kernel experiment, whose link layout differs.

Older sections below explain the previous proposals and remain as rationale.

## What exists

18 tiled scalar sources =3 layouts *2 layers *3 total batch sizes. All use
batch-only effective cache blocking. Other Pluto tile sizes cover the complete
dimensions; their formal tile coordinates are constant and do not partition
the vector axis. The24 vectorized baselines and3456 unrolled variants consume
these same current scalar schedules. No older vector-axis-tiled pool remains.

| Layout | conv1_2 TN | conv2_2 TN | Full vector span, conv1_2 /conv2_2 |
|---|---:|---:|---|
| NCHW | 7 | 13 | width32 /16 |
| Flat | 7 | 12 | spatial1088 /288 |
| NHWC | 7 | 13 | channels32 /64 |

N16/32/64 denotes the complete problem batch, not the batch tile size.
Output blocking introduced during unrolling is register blocking, not a new
Pluto cache tile on the vector axis.

Current selection:3425 main sources,55 controls. Main reserved vector-register
counts:28 ->1115 sources;29 ->165;30 ->510;31 ->150;32 ->1485.
These counts cover accumulator and operand groups in the main region; they
are not measurements of hardware utilization. Remainder regions can use fewer
groups because fewer independent outputs remain.

For slides: A=Un*Uc*Uh (NCHW) or Un*Uc (Flat), R=LMUL*(A+4).
For NHWC double buffering: A=Un*Uh*Uw, R=LMUL*(A+2).
Uk unrolls reduction work without creating independent output accumulators;
it must be evaluated separately for code size and scalar-register pressure.

The selector enumerates integer factors inside its existing limits, then
filters by28–32 registers, at least75% main-body output coverage, useful LMUL,
Un1/2 for main candidates, and Uk1/2/3/4/8. The resulting factors need not form
a balanced rectangular grid. They were not selected by measured performance.

Example: NCHW conv1_2 N16, m1/sl, Un=Uc=Uk=1 contains Uh24/25/26/27/28.
Their register budgets are28/29/30/31/32 respectively. Uh29 requires33 groups
and is infeasible for this fixed family. The original question's Uh27 is
therefore present in this specific family.

## Proposed main-pool filter: maximal feasible output blocks

Hold layout, shape, LMUL, access schedule and Uk fixed. Keep a block only when
no output factor can be increased, with all others fixed, while satisfying
the register limit, extents, current coverage rule and other search limits.
This is componentwise maximality, not a requirement for exactly32 registers.
Changing the distribution among axes remains a distinct candidate.

Under those existing limits, the current3425 main sources comprise1900
componentwise-maximal blocks and1525 blocks that still have a feasible
extension. This is a static classification, not a speed ranking or a proposed
deletion of the underlying source files. The24 simple vectorized baselines
remain explicitly identified comparison controls.

Example: with slides/m1 and Un1, Uc3/Uh9 uses31 registers; increasing either
factor exceeds32, so it is maximal. Uc1/Uh25 uses29 but extends to Uh28/32
registers; it is not maximal. Both Uc1/Uh28 and Uc2/Uh14 use32 but expose
different reuse, and both can be considered.

## Proposed adaptive evaluation

Maintain separate results per architecture, layout, layer, batch, LMUL and
access mode. Seed the search with feasible maximal blocks representing
different distributions of output blocking, then evaluate neighboring maximal
blocks and the independent Uk choices. Generate a missing candidate only if
an improving measured neighborhood motivates it and all static rules pass.
No new candidates are generated by this note.

An isolated Uh25 ->Uh26 regression does not prove Uh27 is slower: cleanup,
divisibility, scalar spills and code layout can change discontinuously. A local
early-stop rule is a time-saving heuristic. If used, retain a feasible upper
anchor and stop a direction after repeated regressions rather than claiming
that one loss excludes every larger factor.

Strict maximal-only search does not measure Uh25/26/27 in the Uc1/sl/m1 example:
it starts at Uh28. Exploring those smaller blocks would be a deliberate
additional tuning/control experiment, separate from the maximal-only rule.

No candidate's FPGA performance is implied by high register occupancy.

## Accepted maximal blocking and three-point reduction-unroll proposal

The user accepted componentwise-maximal feasible output blocking on
2026-10-29. This is a search constraint, not a proof that maximal blocks are
the fastest. Preserve comparison controls and distinguish the output-register
budget from scalar-register pressure.

For unroll parameters that do not add live vector groups (Uk in the present
dInput emitter), propose three initial anchors: minimum, near the arithmetic
midpoint of the declared feasible range, and maximum. This is a coarse
empirical search followed, if warranted by measurements, by local refinement.
Do not infer monotonic performance from a single neighboring comparison.
Measure Uk separately for each output block, LMUL, architecture and problem;
its interaction with scalar address registers and code size can change the
winner. Sample compiled code for scalar spills; no-spill status alone does not
determine speed. More than one such unroll parameter requires accounting for
their combinations: three anchors each can mean 3**d configurations.

Declare the range explicitly. Within the EXISTING main set {1,2,3,4,8}, the
anchors are {1,4,8}. Across the complete channel loop they would instead be
approximately {1,16,32} for conv1_2 and {1,32,64} for conv2_2, subject to
emitter constraints. The present main pool does not cover these latter triples
for every block. Full-channel controls do not establish complete coverage.
No missing sources are generated by this note.

Recount of the existing sources: 1900 maximal main candidates consist of
380 output-block configurations times five Uk choices. Selecting {1,4,8}
would retain 1140 main candidates; preserving all 55 controls gives 1195
instead of 3480 sources scheduled for an initial sweep (65.66% fewer unique
sources). These are dInput source counts, not FPGA execution counts or an
estimate for dWeights. Architecture eligibility and later refinement affect
the number of actual measurements. No selection manifest is changed here.

Scientific framing: hardware-constrained empirical autotuning, with coarse
sampling and adaptive refinement. Three anchors and maximal-only blocking
are project heuristics; they do not guarantee the global optimum. Relevant
primary work on hardware-bounded empirical search and search heuristics:

- You, Seymour and Dongarra, *An Effective Empirical Search Method for
  Automatic Software Tuning* (2005):
  https://icl.utk.edu/files/publications/2005/icl-utk-224-2005.pdf
- Ansel et al., *OpenTuner: An Extensible Framework for Program Autotuning*
  (PACT 2014): https://commit.csail.mit.edu/papers/2014/ansel-pact14-opentuner.pdf

These references support empirical search methodology, not the exact
three-anchor rule. OpenTuner also explicitly discusses the risk of excessive
pruning excluding good configurations.
