> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# Untiled handwritten Softmax + CE: FPGA cycles

Batch32×100, full mean loss + logits gradient. One call per architecture, dataset0 (uniform zero logits), no warmup.
Initialization and output validation are outside the fenced cycle timer. Runtime startup/exit LLC flush remains enabled. No cold-cache claim.
Data working set: 25,732 bytes (25.13 KiB), LLC 2 MiB; no cache tiling. RVV strip-mining remains.
Loaded measurement binary: 85288 bytes, including its runtime and reference data.
One identical binary on all five architectures. Source SHA256: `b4550c071df7c70adc8e0ffd55aca0ffc232f3948abc199e0ff4642e24d653a8`.

| Architecture | Result | Cycles |
|---|---|---:|
| L4_V512 | PASS | 695957 |
| L2_V1024 | PASS | 694820 |
| L4_V2048 | PASS | 650932 |
| L2_V4096 | PASS | 673829 |
| L4_V4096 | PASS | 643823 |

Source: [simple.c](../../../operators/minivggnet/softmax/simple.c).
Machine-readable measurements: [MEASUREMENTS.json](MEASUREMENTS.json).
Plan/source binding: [MEASUREMENT_PLAN.json](MEASUREMENT_PLAN.json).
Raw outcomes/logs: [board_measurement_b4550c07/](board_measurement_b4550c07/).

These results belong to this source snapshot; earlier automatic CE or later register-retained versions are different implementations.
