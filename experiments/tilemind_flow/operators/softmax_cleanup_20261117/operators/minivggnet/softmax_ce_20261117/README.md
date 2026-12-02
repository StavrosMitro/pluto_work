# Stable Softmax + cross entropy

[Περιγραφή και επαληθεύσεις](../../../experiments/operators/softmax_ce_20261117/README.md)
[Τελική σύνοψη](../../../results/operators/softmax_ce_20261117/SUMMARY.json)

Batch32×100. Outputs: probabilities, mean loss, logits gradient. Χωρίς ξεχωριστό Softmax backward.

[Scalar](scalar.c) · [Reordered](reordered.c) · [Tiled](tiled.c) · [RVV VLEN512](simple.c)

**FPGA 5/5 PASS**, dataset0. Πραγματικό FPGA-object Spike 4/4 profiles, τρία datasets.

| Αρχιτεκτονική | Αποτέλεσμα | Κύκλοι ολόκληρης κλήσης |
|---|---|---:|
| L4_V512 | PASS | 738788 |
| L2_V1024 | PASS | 706761 |
| L4_V2048 | PASS | 646648 |
| L2_V4096 | PASS | 660160 |
| L4_V4096 | PASS | 630689 |
