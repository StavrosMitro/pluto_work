> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# Old FPGA binaries archived on coroni

Transfer completed on 2026-11-13 via rsync to:

`coroni:/home/smitropoulos/pluto_work_runs/archive/old_group_binaries_20261113/`

578 binary/ELF files (5,980,718,780 bytes), plus available JSON manifests, Markdown reports, text results and logs, were copied from:

- `flat_correction/group_sweep/`
- `flat_correction/four_v2048/`
- `flat_correction/single_v2048/`
- `tilemind_board_20261112/` (including historical infrastructure diagnostics)

Relative paths are preserved. No local files were deleted. The active `flat_correction/single_sweep/` and cache-order probe artifacts are excluded from this archive.

Remote SHA256 verification: **578/578 matched**, no missing or mismatching binary/ELF files. See `manifest.json`, `remote_verification.json` and `files.txt` beside this report. Archival does not imply that diagnostic binaries passed FPGA validation; their original status/logs are retained.

## Local archive cleanup

On 2026-11-13, at the user's request, 578 locally unchanged binary/ELF files were deleted after confirming their hashes against the remotely verified manifest. Freed 5980718780 bytes. Logs, manifests, source files and the active single-kernel suite were retained. See `LOCAL_DELETION.json`.
