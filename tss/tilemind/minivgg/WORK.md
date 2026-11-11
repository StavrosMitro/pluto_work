# Latest vsetvli change — 2026-11-11

User accepted full-VL setup outside unroll, separate partial tail, and mandatory
restore before dW horizontal reduction. Implemented in unroll_rvv.py:
uniform-width strip groups only; output tail separate; planar dW full/tail
phases each wrap the ENTIRE reduction nest. One seed init, tu tail, final
restore. No vsetvli inside strip-unrolled MAC bodies.
6 review kernels (both layers, FLAT, fwd/di/dw) compiled + native + Spike PASS
on coroni, parallel --jobs30 --case-jobs6. Sources and reports locally under
tss/tilemind/runs/vsetvli_hoist_review/, INDEX.md. Large old collection NOT
regenerated yet. Its old generator snapshot is under main root
 generation_sources/7e9599b0f7430805303fc5980eeaa7a0aed3a0abaebc086a54e3e4c022864106/.
Summarize accepts the exact archived generator hash for existing old sources.

IMPORTANT next clarification before changing pool/producing new full run set:
With partial tail excluded from main unroll, S>floor(span/VLMAX) executes no
full S-strip group (e.g span288,VL128,S3:2full+32partial). Should exclude these
from execution rather than keep effectively nonexecuting unroll factors?
Do not silently change search domains until user clarifies.

Previous unresolved main work: user wants1363 unique configurations =658
without strip unroll +705 with strip unroll (640 families ignoring v factor).
They rejected treating every VLEN-specialized source as separate kernel.
Current backend STILL specialized per VLEN; a full runtime-VLMAX backend
has NOT been implemented. unique_unroll_catalogue.json captures identities.
Old storage had128 proven full-axis common folders +4446 specialized dirs;
this is storage count, NOT number of unique unroll configurations.
No full FPGA run selector/measurements. Heavy jobs coroni up to30workers.
Spike max4096, never8192. No tool patches or board runs.

--- Earlier context ---

# Latest layout task completed — 2026-11-11

User wants all existing VLEN-agnostic code, folder names without vXXX, and all
dependent code retained under original names. No generic runtime-VLMAX
backend was created. We established128 genuinely common combinations:
strip_unroll1 and full vector span <=256*LMUL/32. Their emitted vsetvli AVL
was checked to equal the full span. All source C bytes unchanged.

Applied organize.py BOTH local and coroni:128 common folders,4446 dependent
folders,170 common copies removed,4574physical folders. Original4744 profile
entries retained in manifest for provenance, pointing to canonical common paths.
4006 distinct RVV C contents remain. Common kernel metadata has vlen=null,
compatible_vlens all6, useful_lmul_vlens separate; kernels.json one/storage dir.
Dependent names kept exactly. layout_migration.json maps old validation names.
Updated run.py (future production auto-organizes), validate.py (aliases and
architecture-specific check IDs), summarize.py and docs. No upstream changes.

Full organized audit on coroni PASSED: exact hashes, old69native/69Spike
checks preserved, cache tiles unchanged, full maximal enumeration preserved.
Local links checked:0broken. Local metadata/catalogue verified128+4446 counts.
Indexes copied back locally. Current user reiterated Spike does not support8192:
confirmed both local and coroni Spike reject8192 (max4096), no patches attempted.
check_portable.py built4binaries, one unchanged common kernel per LMUL, tested
the SAME binary at256/512/1024/2048/4096.20full-output Spike PASS.8192 untested
by simulator; compatibility is static proof only. Report portability_checks.json
copied locally. Some portability failed logs8192 retained as tool-limit evidence.
No board/cycle results.

Remaining final-turn work: sync final scripts/docs to coroni, optionally rerun
organized summarize after cosmetic header change and copy ONLY indexes/reports.
No new heavy tests needed. Source kernel example:
.../conv1_1_nhwc_dinput/unrolls/m1_un2_uh2_uw7_ur3_us3_upc2_uvk1_db/rvv.c
(verified common binary at all five Spike-supported VLENs).

One REAL clarification for final reply before actual run-plan creation:
User now says agnostic on ALL architectures; earlier rule says skip LMUL if
half already covers axis.94 of128 common combinations are useful ONLY on
VLEN256 under that old rule (34 m1 RGB dInput common kernels eligible on all6).
Ask whether to retain useful-LMUL filtering for common kernels or override it.
All-ag-on-all gives5214kernel/VLEN pairs, retaining filter gives4744. Do not
silently choose either or claim a finalized FPGA execution plan.
Heavy work only coroni, user permits up to30workers. No simulations left running.

--- Previous production context follows ---

# Current completed implementation — 2026-11-11

Current user scope: conv1_1/conv2_1 only, forward/dInput/dWeights,
NCHW/FLAT/NHWC, FP32 N32. FC2 excluded. No board runs.

User accepted multi-axis register blocking, including multiple SIMD strips
with separate accumulators. Keep cache tiles unchanged. Generate ALL
componentwise-maximal feasible blocks under32 physical vector registers.
Useful LMUL uses half-grouping full-axis test; m1 always eligible. Prefer
slides; loads fallback only when slides cannot fit. All applied factors in
names. No28-register or75%-coverage thresholds. Equal-ceil factor pruning
is execution selection, not production. No run selector applied yet.
Latest resource instruction: run heavy jobs concurrently on coroni, up to30
workers. Laptop froze earlier; avoid local heavy compilation/simulation.

Completed and audited on coroni:
4744 variants /4006 distinct RVV C sources across18 cases, all compiled.
69 full-output native models and69 real-production-source Spike checks,
sampled across all18 cases. Every generated hash verified and all profiles
matched full maximal enumeration. Scalar source hashes and tile.sizes unchanged.
Five meaningful policy/regression tests pass locally. No FPGA/cycle results.
The old2143 one-axis variants were deleted; these are the NEW replacements.

Source scripts: tss/tilemind/minivgg/{kernels.py,blocking.py,unroll_rvv.py,
run.py,validate.py,summarize.py,test_blocking.py}. README.md fully rewritten.
Generated local root: tss/tilemind/runs/minivgg_conv1_1_conv2_1_n32/;
INDEX.md, validation_summary.json, per-case unrolls/INDEX.md and manifests.
Each variant has rvv.c, host.c, metadata.json with precise checks flags.

Server job (user-authorized ssh -A coroni):
/home/smitropoulos/pluto_work_runs/minivgg_register_blocks_v2_20261111/
project/ contains minimal source tree+copied scalar flows+new artifacts.
venv/ is isolated Python3.8 with pycparser2.22/SymPy1.13.3.
runtime/ is a private copy of existing Ara Spike runtime objects/test.ld.
Existing compiler/Spike are ~/ara_alnet/install/{riscv-llvm,riscv-isa-sim}.
No tool installations modified. Server has40 logical CPUs/187GiB RAM.

Final successful logs/exit status0:
generation_fixed, validation_fixed_a, validation_fixed_b, validation_fixed_c,
audit_summary. A/B checked14 cases; C checked4 NHWC cases concurrently with
--jobs30 --case-jobs4 (28 compiler processes or up to16 parallel samples).
Validator supports parallel cases+samples under a global child-process budget,
private runtime dir, prlimit and Spike -m128. Default workers1 for laptop.

Important implementation details:
- AST helper ir.py reused unchanged; generic multi-axis unroll/jam.
- Preferred planar slides, NHWC DB; fixed filter tap exposure and fixed2-step
pipeline reduction in NHWC are explicit in names/metadata (upc2/upw2).
- dW keeps a zero seed; G buffers reused across strips; separate accumulators
per strip; tu tail and restore initialized VL before final horizontal sums.
- Address ordering now compares coefficients then explicit constant offset:
adding a strip offset must preserve slide-run grouping/buffer allocation.
An earlier failure at flat dW k1/c2/r2/s3/v2 was fixed, fully native+Spike
validated, and the whole final collection was regenerated after that fix.
- Fast single-pass AST clone follows old pool_emit, generated fixed regression
RVV byte-identical after the optimization.
- Old generation.log/validation_a.log are obsolete failed attempts, use fixed.

Final delivery completed: rsync session84832 finished successfully. Local
20 indexes/README files checked: no broken links. Local metadata counts4744
compiled,69 native-validated and69 Spike-validated variants. No .o/.bin/Spike
binaries copied. The example with both multi-axis blocking and strips2 is:
conv2_1_nhwc_fwd/unrolls/v256_m1_un2_uh2_uw3_ur3_us3_upc2_uvk2_db/rvv.c.
Top README/report/todo status describes the new4744 pool.

Original scalar flows, old generators and upstream Pluto/TileMind untouched.
For dInput generated c/k mean operation input/output channels (original K/C),
and caller provides padded dY and preflipped/transposed weights. No changing
cache tiling for blocking. Fully tiled vector-axis bounds are deliberately
unsupported by this specialized backend (current convolution axes untiled).
Future execution dedup across incomparable maximal tuples may need clarifying
before an FPGA run selector is implemented; no such filter is applied here.
