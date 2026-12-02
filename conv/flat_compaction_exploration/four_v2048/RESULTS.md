> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# Four-kernel old-driver probe — L4_V2048

**4/4 PASS**: conv1_1 Flat Forward, N=32, one dataset per kernel. Each kernel checked all 1,048,576 dense outputs with bad=0. The binary completed after 6 s in the standard polling script, including initialization and checking; no timeout or recorded trap.

| Index | Supplied variant | Whole-layer cycles |
|---:|---|---:|
| 0 | `v2048_m1_un1_uk1_ur3_us3_uvt17_sp` | 20,189,981 |
| 1 | `v2048_m1_un1_uk2_ur3_us3_uvt15_sp` | 15,852,739 |
| 2 | `v2048_m1_un1_uk3_ur3_us3_uvt10_sp` | 15,423,523 |
| 3 | `v2048_m1_un1_uk4_ur3_us3_uvt7_sp` | 12,967,336 |

Old flat_correction driver/build/linker/runtime and prep/poll path, fresh PL L4_V2048. One outer kernel-selection loop, dataset0 only. Supplied RVV source bytes copied without MAC/loop changes; preprocessor wrappers alias function names and O→B to the old separate contract. Source hashes are retained in selection.json/source_rows.json. The initial case still prints the first variant name in the shared banner; RESULT kernel indices map to the four distinct sources above.

Timing is padding + compute + separate vectorized compaction. Input/weight initialization, output poison and dense validation remain outside timing. No custom progress watchdog or progress-register writes were added. Whole-binary execution limit was 40 s. SD and full DDR image MD5 were verified before execution.

This confirms that grouping four kernels can work on this case/architecture with the old driver. It does not validate all 3808 candidates or diagnose the earlier custom-harness stalls. The standalone first kernel was 20,683,778 cycles; its value in this grouped run is not a controlled repeated-run comparison, because linking/compiler context and cache history differ.

[Raw log](board_run/result.txt) · [Measurements](board_run/measurements.csv) · [Metadata](board_run/status.json)
