# fc: πού είναι κάθε layer / pass / layout

[fc](INDEX.md) · αυτόματα από τα `measurements.csv` των κελιών (2026-12-02).

| Layer | Pass | Layout | Ροή (μετρήσεις) |
|---|---|---|---|
| fc1 | dInput_fused_relu | W_nontransposed | [tilemind_flow](tilemind_flow/minivggnet/fc1/dInput_fused_relu/W_nontransposed/) (92) |
| fc1 | dInput_fused_relu | W_transposed | [tilemind_flow](tilemind_flow/minivggnet/fc1/dInput_fused_relu/W_transposed/) (10) |
| fc1 | dWeights | NC | [tilemind_flow](tilemind_flow/minivggnet/fc1/dWeights/NC/) (66) |
| fc1 | fwd | NC | [tilemind_flow](tilemind_flow/minivggnet/fc1/fwd/NC/) (66) |
| fc1 | update | NC | [tilemind_flow](tilemind_flow/minivggnet/fc1/update/NC/) (21) |
| fc2 | dWeights | NC | [tilemind_flow](tilemind_flow/minivggnet/fc2/dWeights/NC/) (19) |
| fc2 | fwd | NC | [tilemind_flow](tilemind_flow/minivggnet/fc2/fwd/NC/) (19) |
