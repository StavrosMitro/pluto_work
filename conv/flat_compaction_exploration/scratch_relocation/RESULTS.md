> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# Scratch register relocation — controlled FPGA result, 2026-11-12

Case: L4_V512, store-only dInput conv2_2, N=32, c_n1c4k1_m4_sl, LMUL=4, VLMAX=64. One dataset per execution.

| Execution | Variant | Scratch groups | Outcome | Kernel cycles | Bad / outputs |
|---:|---|---|---|---:|---|
| 1 | baseline | v28–v31 / v24–v27 | PASS | 3038022 | 0 / 524288 |
| 2 | relocated | v20–v23 / v16–v19 | TIMEOUT | — | No completed dataset |
| 3 | relocated | v20–v23 / v16–v19 | TIMEOUT | — | No completed dataset |
| 4 | baseline | v28–v31 / v24–v27 | PASS | 3035430 | 0 / 524288 |

## Interpretation

Baseline passed twice; relocated timed out twice, including the reversed order. No recorded trap. Both relocated captures contain only the application header, sentinel DEADDEAD and no dataset result. The original baseline timeout did not reproduce in these two new controls.

These controlled observations support a dependence on the vector-register placement in this particular instruction sequence under these test conditions. They do not demonstrate that the relocated layout is a fix (it is not in this test), or that particular VRF banks are generally faulty. The previous baseline timeout shows that placement alone does not explain all historical outcomes. Four trials do not establish determinism or a complete cause.

The timeout is 20 seconds for the entire executable, including setup and validation. No PC trace/checkpoint identifies the stopped instruction, so a timeout cannot yet be localized specifically to a slide or store. No Verilator run was performed here.

## Controls and evidence

Fresh PL programming to the same L4_V512 image before every execution, reset/reload per binary, identical 20-second watchdog and validation. Architecture evidence is the programming log; the application prints vlenb=0. Both source binary SHA256 values matched the supplied run plan. All 23 allowed register-field patches were independently checked; reversing them reconstructs the baseline binary. No compile/relink was performed.

The compressed transfer was MD5-verified, and each loaded image was read back from DDR in full and MD5-checked before execution. Result capture used split-token echo markers that cannot be confused with the command echo. POLL_DONE was required; every result payload was MD5-verified. Core reset was asserted before console extraction and remains asserted after the final run.

An initial host framing assertion occurred after successful archive extraction and before any kernel execution. The framing was corrected locally; the table includes only the four actual executions.

[Machine-readable status](board_run/status.json) · [Runner](run_pair.py) · [Static manifest](manifest.json)

Raw console and programming logs are in board_run/01_baseline_*, 02_relocated_*, 03_relocated_* and 04_baseline_*.
