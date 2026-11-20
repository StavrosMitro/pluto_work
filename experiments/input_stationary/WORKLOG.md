# Input-stationary implementation — 2026-10-25

User asks same Pluto/scheduler/unroll/vectorization workflow for NCHW and NCHWc.
User explicitly chose BOTH NCHWc vector-axis alternatives: output-channel SIMD with scalar input reuse,
and input-channel SIMD with dot-product/reduction. Both conv1_2 and conv2_2; NCHWc B8/16/32 and B64 for conv2.
Prepare/validate/build first; no FPGA runs yet. No Spike. FPGA timing one dataset.
At most TWO heavy subprocesses total, 2GiB each. Workspace disk only ~963MiB free;
keep new intermediates bounded/compressed, never delete existing measurements/artifacts.
Sandbox exec startup is currently broken (ENOENT); exec with require_escalated works and was auto-approved.
No subagents authorized. Need preserve all old source/binaries/results.

Design: keep NCHW SIMD spatial q; output-vector NCHWc SIMD kk, hoisted scalar input;
input-vector NCHWc SIMD cc, existing W layout retained via strided weight loads and ordered reductions.
Use authentic scalar IS specs, Pluto identity and scheduler pilots, finite full-factor tile grids,
actual-AST RVV lowering with invariant-input caching and local output coalescing.
Distinguish pure IS / partial IS+OS / complete OS schedule convergence by proofs and actual native traffic,
not names. Dedup exact lowered code; report all failed/NoFit/duplicate configurations explicitly.
Lazy first-term bias init where proven/validated avoids an unfair separate bias store/load pass.
Host scalar RVV models need vlse/vsse, vfmul.vv, vfredosum.vs, vfmv.s.f, vfmv.f.s support.
New dot path uses multiply+ordered reduction, and is not general FP32 bitwise-equivalent to FMA.
Native correctness on both small-integer datasets, VLEN128/8192 and tails/all LMULs, no hardware timing.
Build isolated no-D FP32 ELF/bin batches with existing stack0x5FF00000 runtime. Archive source/flags/hashes.

Current: wrote three scalar source specs; next run small Pluto pilots to establish schedule/AST.

## Implementation checkpoint

Three authentic scalar source specs and the real-Pluto AST lowerer are implemented.
Both NCHWc alternatives were explicitly requested by the user. No FPGA run is authorized
for this preparation step. Current available disk is ~17 GiB, superseding the initial
963 MiB observation; existing artifacts have not been removed.

Pilot grid: 224 real Pluto cases (32 default-band probes + 192 explicit tile/u1/u3 cases),
covering 16 layout/layer/block groups and both schedule families. All Pluto calls returned 0.
The small scalar checksums on the original 24 investigation pilots passed.

Important corrections established by inspection/testing:

* Pluto's band width includes constants, but tile.c does NOT consume file entries for them.
  The corrected production grid records consumed dimensions explicitly (`tile_io_version=2`).
* A full SIMD tile plus singleton output-channel tiles can move output-channel traversal
  outside input reuse even with identity. The `full` profile retains channel tiles across
  all K to preserve that reuse; actual proofs/traffic are used instead of source labels.
* Free scheduling plus legal output-SIMD interchange can converge to OS. Complete reduction
  retention is proven by enumerating unique reduction coordinates within a bounded region.
* Native unroll checking found a tail-state bug in the NEW lowerer. `defined()` now counts
  all For iterators and ++/-- mutation; state-carrying cleanup loops are not interchanged.
  Deliberately failing pre-fix host evidence is retained in `regression_evidence/`.
* Multiple matching bias vectors use a load plus vmv copies. Dot-product arithmetic uses
  multiply + ordered reduction and is not general FP32 bitwise-equivalent to FMA.

316 u1 smoke kernels passed VLEN128/8192, both integer datasets, exact MAC counts, and
initialized-output assertions. Corrected full pilot validation and the full-factor Pluto
sweep are underway. The final full checker covers effective capacities at
VLEN128/256/512/1024/8192 and uses explicit host FMA with -march=native to avoid slow libm calls.
Compiler probes: 21 representative sources across all 3 paths and LMUL1/2/4/8 assembled
successfully as rv64imafc_zve64f; no double instructions or FP stack instructions there.
Those probes are diagnostic, not the final acceptance gate.

The full grid is finite: 3 tile profiles x 2 schedule families x every integer ufactor
1..32 (1..64 for B64), plus 32 probes = 3488 Pluto jobs. Realized per-loop affine-offset
counts, aligned vector register budgets, scalar cache limits, mode prefetch/slide counts,
and every exclusion/strict duplicate are recorded. No claim of arbitrary independent
unroll-tuple or schedule exhaustiveness is made.

`process.py` enforces 2 shared heavy-process slots across preparation, native checking,
and building, 2 GiB per process, and kills entire child process groups on timeout.
`build.py` requires exact source-hash-matched full native validation, builds isolated
160-kernel batches with NUM_DATA=1, and audits double instructions and scalar FP stack usage.
Next: finish full-factor generation, full lowering/check/build, generate report and final docs.

Corrected pilot acceptance completed: 1021 kernels, 2042 VLEN cases (128/8192),
two established integer datasets, all PASS. An additional bounded dot optimization
now accumulates products in vector registers before one ordered reduction per output
block when the liveness budget permits; streaming reduction remains the fallback.
Its targeted validation and the final five-VLEN validation include this new code.

All 3488 Pluto calls completed successfully. Final lowering now removes affine-provably
empty loop regions BEFORE parsing, preserving initializers; adjacent initializer/cleanup
pairs normalize to a For initializer. This recovers live small kernels hidden behind
megabytes of dead unroll code instead of falsely treating the dead blocks as register
requirements. Reachability is required for the cheap first-block register lower bound.
15 large real Pluto scalar programs passed independent post-removal checksum checks.
Analysis caches apply only after the mutable AST pass and clear between source trees.
m1/ld NoFit propagates only because input/output lifetimes are unchanged and aligned
group capacity cannot improve at higher LMUL or with an extra db weight group.
100 deferred-reduction kernels passed 5 VLENs x2 datasets; 200 paired extreme-VLEN
checks against the earlier correct streaming model showed up to 7.5x fewer reduction
events, with the exact same MAC count. These are semantic counts, NOT FPGA cycle gains.
Final full lowering/check/build/report are running via finish.py. No hardware accessed.

Final lowering completed: 8138 source-distinct kernels (NCHW794, NCHWc input4345,
NCHWc output2999), 15510 strict-source duplicates, 4256 NoFit; all 27904 LMUL/mode
attempts accounted for, no source-budget exclusions. 178 superseded/unreferenced
generated C files moved reversibly to per-path diagnostic_kernels; kernels/ contains
only final manifest entries. Native checking hit a GCC 180 s BATCH compile timeout
on large unrolls (not a numerical failure). Shared noinline/noipa RVV helpers and
a bounded 64-element host bank avoid compiler expansion. Completed native evidence
is reused via exact digest reconstruction using the retained correct inline model,
reference harness, flags, headers and FPGA source hashes. Three helper-model path
checks passed all five VLENs with 2 datasets. Full checking resumed using
finish.py --from-step check; no numerical failures observed so far.

## COMPLETE — 2026-10-25

All local preparation phases completed. Summary: 8138 accepted sources, 40690 VLEN
records at5 VLENs x2 datasets, every source PASS; 4972 compiled kernels in40 images.
3166 always-SKIP larger-LMUL sources intentionally not built; no double instructions,
all call tables/stack symbol audited; zero direct scalar FP stack-access instructions
in compiled kernel objects. Report integrity checks passed. Offline six-architecture
db-only NCHWc measurement inventory is ready. Binary ZIP and md5sums prepared.
No FPGA run/deployment, no new hardware cycle measurements. Next work requires a
later user request to execute; old FPGA data and production binaries remain unchanged.

## 2026-10-26: Spike study explicitly authorized and started

User requested actual Spike correctness, preliminary instruction cost, and comparison with prior unrolled output-stationary implementations; later choose 5–6 candidates for load/store tracing. This supersedes the earlier preparation-only/no-Spike scope. No FPGA/SD access is authorized by this Spike request.

Added isolated `spike.py`, no-D runtime/startup, and `spike_report.py`. Initial 24-source pilot passed at VLEN256/4096 (48 checks). Full inventory 9,710 kernels: all8,138 IS plus300 previous NCHW,98 NCHWc RBdb,1,174 scheduled NCHWcdb. Full 19,420 kernel/VLEN target. One dataset, independent exact integer reference, poison, immediate BEGIN/RESULT, trap diagnostics,600s per24-kernel batch,2 global heavy slots/2GiB each.

Commands running with resumable per-batch evidence:
- `python3 input_stationary/spike.py --baselines --vlens 256 4096 --batch 24 --timeout 600` -> `spike_full.log`
- Same baseline batches also being processed early via `--only-baselines`, sharing global slots; successful full-run baseline tasks will reuse exact ELF/Spike/command cache rather than execute twice.

`spike/measurements.csv`, `top6.csv`, `comparisons.csv`, `status.json` are generated by `spike_report.py` and may be partial until status.complete. Preliminary static convergence:168 IS sources have complete OS retention, allufactor1. Equal counts alone never establish equal code; strict symbolic object fingerprint check is included. Installed Spike hard limit4096. Metric instret, not Ara cycles (source execute.cc increments mcycle by instret).

Tracing build refinement: direct tiny-ELF probes confirmed original Spike rejects both -g and --log-commits (rc255), logs in spike/feature_probe/. Full enabled rebuild was deferred to /tmp/conv-spike-trace-build to prioritize study and avoid VSCode indexing; stopped only its own coordinator via SIGINT, which cleaned its process group. Fast histogram-only alternative rebuilds only execute.cc/processor.cc: macro does not alter the unconditional pc_histogram/state layout. build_histogram_spike.py pins original installed/build executable hashes, changes no original sources/objects; output spike/trace_bin/. Validation against original pilot is still required.

Instrumentation acceptance: upstream histogram-only Spike passed48 exact original-ELF instret/numerical comparisons. Added optional host-side actual-VL-at-memory-PC counters (spike_vl_trace.h), retaining original architectural simulator state; per-PC counts independently checked against upstream histogram. All48 memory-pilot profiles passed exact reference/instret and vector payload counts against existing semantic evidence. These are pilot validation, not final-shortlist memory measurements. Full primary scan still running. See spike/memory/pilot_summary.json.

## 2026-10-26 final two-VLEN comparison

Primary sweep finished:19417 PASS,3 expected fixed-VL SKIP,0 FAIL. User narrowed further work to existing VLEN256/4096 and best cases. Executed32 best-case memory profiles (best generated, best proven input reuse if different, old OS baselines), all reference/instret/histogram/actual-VL checks passed. No top-six memory or additional-VLEN sweep. Reports in spike/best_cases/. Exact code matches0 across40 best-case comparisons; OS lifetime convergence distinguished from code equality. Original9710 source hashes reverified unchanged. No hardware deployment.
