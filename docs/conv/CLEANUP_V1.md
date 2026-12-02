> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# Removal of defective private Pluto v1 — 2026-10-27

Completed at the user's request. Deleted 21,881 files, 1,418,050,711 apparent bytes (about 1.42 GB); allocated file blocks totalled 1,332,793,344 bytes before deletion. This is an inventory, not a filesystem free-space measurement. Exact deletion list: [cleanup_v1.json](../../results/conv/cleanup_v1.json).

Removed the old compiler, model source, incomplete patch, builder and its bytecode; old paired schedules, RVV production/validation pools, unroll studies, quality outputs and associated derived reports/logs; and old dWeights scalar/dataflow/check/diagnostic outputs. No copy of the broken patch is retained by this cleanup.

Kept the corrected `dinput/toolchain_v2/`, `dinput/paired_v2/`, `dinput/fpga_v2/`, `dweights/dataflows_v2/` and new `tiling_comparison_v2/`. Original convolution sources, forward FPGA measurements, theoretical analysis notes and original stock-Pluto diagnostic evidence remain. `dinput/pluto/` was produced with the stock compiler before the private patch, so it is not part of this deletion. Historical worklogs and old hash/path strings are records, not live dependencies or retained broken binaries.

The corrected RVV pool contains 3709 sources. Its 623 previously copied cases remain valid independent files: reuse required byte-identical scalar output accepted by the corrected compiler, matching unroll factors, emitters and compiler settings. Deleting their former originals does not change those bytes or invalidate the matching v2 provenance. Historical reuse fields are preserved honestly.

The v2 builder now applies its own complete fixed patch to stock sources; it imports no old builder. The v2 selector has its own policy helpers, and the producer no longer reads the old pool. Shared lowering/runtime helpers remain because the current producer uses them. Historical generator snapshots remain for reproducibility. Some legacy standalone scripts target deleted v1 studies; use the current v2 entry points in the READMEs.

## Skewed versus unskewed with the corrected compiler

[Full 36-case comparison](../../results/conv/tiling_comparison_v2/RESULTS.md), [metadata](../../results/conv/tiling_comparison_v2/summary.json). Both runs use FP32, 2 MiB and disabled diamond tiling. Only `--identity` changes; each case preserves its intra-tile option.

| Operation | Different tile maps | Same tile maps |
|---|---:|---:|
| dInput | 18/18 | 0/18 |
| dWeights | 8/18 | 10/18 |

The free scheduler actually uses skewing in the 26 differing cases. In the ten matching dWeights cases it chooses no skewing. Matching size maps alone do not prove equal loop ordering or performance. The corrected model enforces a conservative referenced-element footprint bound for each proposed geometry; it does not force different schedules to use identical tiles. Selected sizes larger than finite dimensions clip to those dimensions.

Example, dInput NCHW conv1_2 N64: identity selects N24,C14,H14,W399,K28; free scheduling selects N32,C16,H16,W512,K32 plus transformed `2k+r` and `6k+2r+s` tiles of32. W clips to32 in both. These are different tile regions.

## Verification after deletion

- Corrected compiler builder succeeds with the identical cached binary/build record and no v1 folder.
- All36 retained corrected scalar outputs pass their static hash/schedule/footprint audit.
- The independent current selector reproduces all3709 existing RVV parameter rows.
- All3709 current RVV files pass source hash/register/provenance checks.
- No additional convolution numerical execution, Spike run or FPGA run was requested or launched for cleanup. Existing numerical sample evidence is retained with its original limited scope.
