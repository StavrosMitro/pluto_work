# FPGA repeat-four dWeights results

conv1_1 FLAT N32 L4_V2048; unchanged supplied binary; fresh PL per execution; 20 s whole-binary limit. Initial run plus three additional runs: 16/16 calls PASS, no timeout or recorded trap. All dense outputs checked per call.

| Run | Position 1 | Position 2 | Position 3 | Position 4 |
|---|---:|---:|---:|---:|
| board_run | 15876102 | 16023617 | 16018269 | 16020704 |
| board_repeat1 | 15875548 | 16032644 | 16019775 | 16027382 |
| board_repeat2 | 15876602 | 16018595 | 16014455 | 16018376 |
| board_repeat3 | 15879614 | 16011481 | 16023179 | 16023648 |

Positions 2–4 mean exceeds position 1 by 0.912%, 0.951%, 0.885%, 0.881% respectively. The faster first invocation recurs in all four executions. This establishes a repeatable order effect in this binary/architecture; it does not identify LLC/cache as the sole cause. Main sweep remains paused.

Full analysis: repeat_analysis.json; raw logs: each board_* directory/result.txt.
