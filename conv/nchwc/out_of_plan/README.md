# NCHWc experiments outside the plan

Runs that answered questions before the plan was fixed (2026-10-15). They are
kept as evidence; the plan does not use them. Commands and results:
`../../PLUTO_COMMANDS.md`, sections C1 to C7.

| Folder | Question | Answer |
|---|---|---|
| `C1_sched_flows/` | Does the FLOW written in the input change Pluto's own schedule? | No: every FLOW ends output stationary; only the order of the outer parallel loops changes |
| `C2_regblock/` | Does Pluto produce the RBP x RBQ register block from tile sizes? | Yes, square (3 x 3 with tiles 3 and factor 3), with Pluto's schedule |
| `C3_C4_paper_input/` | What does Pluto do with the Georganas algorithm as input? With the intra-tile step? | Its own schedule undoes the blocking; `--identity` keeps it, and the intra-tile step changes nothing |
| `C5_vector_pragmas/` | Which loop does Pluto mark as the vector loop in the Georganas input? | `kk` (the whole block of B channels), with `#pragma ivdep` / `#pragma vector always`; `p`, `q` right outside it with `--identity` |
| `C6_paper_literal_order/` | What does Pluto do with the paper's exact order (`r, s, k, c, p, q`)? | Without tiling `q` becomes the vector loop (strided); with tiling the intra-tile step moves `k` innermost, giving `c, p, q, k` |
| `C7_input_forms/` | Paper's order with the intra-tile step (A) or `k` innermost with `--notile` (B), over every configuration of the plan? | B works in all 105; A aborts in 75 (one-iteration loops) and gives the same code where it runs. The plan uses B |

The measurement tool used for C2 is `../bodies.py`. C3 to C5 used the input with `k` written innermost; a copy is in `C3_C4_paper_input/` and `C5_vector_pragmas/`.
