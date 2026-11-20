# Aligned reduction seeds: current revision

Both generators now require LMUL-aligned reduction destination/seed registers
and reserve full groups. Forward seeds are m1 v31, m2 v30, m4 v28, m8 v24.
Spatial backward reserves four groups: m1 v28/v29/v30/v31,
m2 v24/v26/v28/v30, m4 v16/v20/v24/v28. The reduction phase lowers LMUL
when four seed groups, operands and prefetch buffers do not fit. m8 is never
used for the four-seed phase. Normalization may still use m8.

- Five regression tests passed, including rejection of the original trap sources.
- Forward blocked objects: 42/42 bit-exact Spike checks passed.
- Full-suite blocked objects: 64/64 bit-exact Spike checks passed.
- Six handwritten simple sources and all LLC tiles remain unchanged.
- All 59 images passed remote build/actual soft-ABI object/timer audits.

The new 92-run FPGA sweep is under [board_runs](board_runs/). Historical failed
runs remain in their original experiment directories. [FPGA_RESULTS.md](FPGA_RESULTS.md)
contains only the current sweep; invalid results do not contribute ranked cycles.

Temporary local validation binaries were copied to
`coroni:/home/smitropoulos/pluto_work_runs/local_artifact_archive_20261118_seed_alignment/`
and verified by SHA-256 before removal. Source, log and result files remain local.
See [archive receipt](REMOTE_VERIFIED.json) and [cleanup record](CLEANUP_RESULT.json).
