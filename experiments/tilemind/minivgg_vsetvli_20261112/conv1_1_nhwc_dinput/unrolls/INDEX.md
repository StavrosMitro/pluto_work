# conv1_1_nhwc_dinput

Κάθε source μία φορά· οι συμβατότητες VLEN βρίσκονται στο metadata.

| Kernel | VLEN | LMUL | Factors | Κύριοι/peak registers | RVV | Host |
|---|---|---:|---|---|---|---|
| m1_un1_uh3_uw8_ur3_us3_upc2_uvk1_db | agnostic | 1 | n=1, h=3, w=8, v=1 | 26/26 | [rvv.c](m1_un1_uh3_uw8_ur3_us3_upc2_uvk1_db/rvv.c) | [host.c](m1_un1_uh3_uw8_ur3_us3_upc2_uvk1_db/host.c) |
| m1_un1_uh4_uw7_ur3_us3_upc2_uvk1_db | agnostic | 1 | n=1, h=4, w=7, v=1 | 30/30 | [rvv.c](m1_un1_uh4_uw7_ur3_us3_upc2_uvk1_db/rvv.c) | [host.c](m1_un1_uh4_uw7_ur3_us3_upc2_uvk1_db/host.c) |
| m1_un1_uh5_uw6_ur3_us3_upc2_uvk1_db | agnostic | 1 | n=1, h=5, w=6, v=1 | 32/32 | [rvv.c](m1_un1_uh5_uw6_ur3_us3_upc2_uvk1_db/rvv.c) | [host.c](m1_un1_uh5_uw6_ur3_us3_upc2_uvk1_db/host.c) |
| m1_un1_uh6_uw5_ur3_us3_upc2_uvk1_db | agnostic | 1 | n=1, h=6, w=5, v=1 | 32/32 | [rvv.c](m1_un1_uh6_uw5_ur3_us3_upc2_uvk1_db/rvv.c) | [host.c](m1_un1_uh6_uw5_ur3_us3_upc2_uvk1_db/host.c) |
| m1_un1_uh7_uw4_ur3_us3_upc2_uvk1_db | agnostic | 1 | n=1, h=7, w=4, v=1 | 30/30 | [rvv.c](m1_un1_uh7_uw4_ur3_us3_upc2_uvk1_db/rvv.c) | [host.c](m1_un1_uh7_uw4_ur3_us3_upc2_uvk1_db/host.c) |
| m1_un1_uh10_uw3_ur3_us3_upc2_uvk1_db | agnostic | 1 | n=1, h=10, w=3, v=1 | 32/32 | [rvv.c](m1_un1_uh10_uw3_ur3_us3_upc2_uvk1_db/rvv.c) | [host.c](m1_un1_uh10_uw3_ur3_us3_upc2_uvk1_db/host.c) |
| m1_un1_uh15_uw2_ur3_us3_upc2_uvk1_db | agnostic | 1 | n=1, h=15, w=2, v=1 | 32/32 | [rvv.c](m1_un1_uh15_uw2_ur3_us3_upc2_uvk1_db/rvv.c) | [host.c](m1_un1_uh15_uw2_ur3_us3_upc2_uvk1_db/host.c) |
| m1_un1_uh30_uw1_ur3_us3_upc2_uvk1_db | agnostic | 1 | n=1, h=30, w=1, v=1 | 32/32 | [rvv.c](m1_un1_uh30_uw1_ur3_us3_upc2_uvk1_db/rvv.c) | [host.c](m1_un1_uh30_uw1_ur3_us3_upc2_uvk1_db/host.c) |
| m1_un2_uh2_uw7_ur3_us3_upc2_uvk1_db | agnostic | 1 | n=2, h=2, w=7, v=1 | 30/30 | [rvv.c](m1_un2_uh2_uw7_ur3_us3_upc2_uvk1_db/rvv.c) | [host.c](m1_un2_uh2_uw7_ur3_us3_upc2_uvk1_db/host.c) |
| m1_un2_uh3_uw5_ur3_us3_upc2_uvk1_db | agnostic | 1 | n=2, h=3, w=5, v=1 | 32/32 | [rvv.c](m1_un2_uh3_uw5_ur3_us3_upc2_uvk1_db/rvv.c) | [host.c](m1_un2_uh3_uw5_ur3_us3_upc2_uvk1_db/host.c) |
| m1_un2_uh5_uw3_ur3_us3_upc2_uvk1_db | agnostic | 1 | n=2, h=5, w=3, v=1 | 32/32 | [rvv.c](m1_un2_uh5_uw3_ur3_us3_upc2_uvk1_db/rvv.c) | [host.c](m1_un2_uh5_uw3_ur3_us3_upc2_uvk1_db/host.c) |
| m1_un2_uh7_uw2_ur3_us3_upc2_uvk1_db | agnostic | 1 | n=2, h=7, w=2, v=1 | 30/30 | [rvv.c](m1_un2_uh7_uw2_ur3_us3_upc2_uvk1_db/rvv.c) | [host.c](m1_un2_uh7_uw2_ur3_us3_upc2_uvk1_db/host.c) |
| m1_un2_uh15_uw1_ur3_us3_upc2_uvk1_db | agnostic | 1 | n=2, h=15, w=1, v=1 | 32/32 | [rvv.c](m1_un2_uh15_uw1_ur3_us3_upc2_uvk1_db/rvv.c) | [host.c](m1_un2_uh15_uw1_ur3_us3_upc2_uvk1_db/host.c) |
| m1_un3_uh1_uw8_ur3_us3_upc2_uvk1_db | agnostic | 1 | n=3, h=1, w=8, v=1 | 26/26 | [rvv.c](m1_un3_uh1_uw8_ur3_us3_upc2_uvk1_db/rvv.c) | [host.c](m1_un3_uh1_uw8_ur3_us3_upc2_uvk1_db/host.c) |
| m1_un3_uh2_uw5_ur3_us3_upc2_uvk1_db | agnostic | 1 | n=3, h=2, w=5, v=1 | 32/32 | [rvv.c](m1_un3_uh2_uw5_ur3_us3_upc2_uvk1_db/rvv.c) | [host.c](m1_un3_uh2_uw5_ur3_us3_upc2_uvk1_db/host.c) |
| m1_un3_uh3_uw3_ur3_us3_upc2_uvk1_db | agnostic | 1 | n=3, h=3, w=3, v=1 | 29/29 | [rvv.c](m1_un3_uh3_uw3_ur3_us3_upc2_uvk1_db/rvv.c) | [host.c](m1_un3_uh3_uw3_ur3_us3_upc2_uvk1_db/host.c) |
| m1_un3_uh5_uw2_ur3_us3_upc2_uvk1_db | agnostic | 1 | n=3, h=5, w=2, v=1 | 32/32 | [rvv.c](m1_un3_uh5_uw2_ur3_us3_upc2_uvk1_db/rvv.c) | [host.c](m1_un3_uh5_uw2_ur3_us3_upc2_uvk1_db/host.c) |
| m1_un3_uh10_uw1_ur3_us3_upc2_uvk1_db | agnostic | 1 | n=3, h=10, w=1, v=1 | 32/32 | [rvv.c](m1_un3_uh10_uw1_ur3_us3_upc2_uvk1_db/rvv.c) | [host.c](m1_un3_uh10_uw1_ur3_us3_upc2_uvk1_db/host.c) |
| m1_un4_uh1_uw7_ur3_us3_upc2_uvk1_db | agnostic | 1 | n=4, h=1, w=7, v=1 | 30/30 | [rvv.c](m1_un4_uh1_uw7_ur3_us3_upc2_uvk1_db/rvv.c) | [host.c](m1_un4_uh1_uw7_ur3_us3_upc2_uvk1_db/host.c) |
| m1_un4_uh7_uw1_ur3_us3_upc2_uvk1_db | agnostic | 1 | n=4, h=7, w=1, v=1 | 30/30 | [rvv.c](m1_un4_uh7_uw1_ur3_us3_upc2_uvk1_db/rvv.c) | [host.c](m1_un4_uh7_uw1_ur3_us3_upc2_uvk1_db/host.c) |
| m1_un5_uh1_uw6_ur3_us3_upc2_uvk1_db | agnostic | 1 | n=5, h=1, w=6, v=1 | 32/32 | [rvv.c](m1_un5_uh1_uw6_ur3_us3_upc2_uvk1_db/rvv.c) | [host.c](m1_un5_uh1_uw6_ur3_us3_upc2_uvk1_db/host.c) |
| m1_un5_uh2_uw3_ur3_us3_upc2_uvk1_db | agnostic | 1 | n=5, h=2, w=3, v=1 | 32/32 | [rvv.c](m1_un5_uh2_uw3_ur3_us3_upc2_uvk1_db/rvv.c) | [host.c](m1_un5_uh2_uw3_ur3_us3_upc2_uvk1_db/host.c) |
| m1_un5_uh3_uw2_ur3_us3_upc2_uvk1_db | agnostic | 1 | n=5, h=3, w=2, v=1 | 32/32 | [rvv.c](m1_un5_uh3_uw2_ur3_us3_upc2_uvk1_db/rvv.c) | [host.c](m1_un5_uh3_uw2_ur3_us3_upc2_uvk1_db/host.c) |
| m1_un5_uh6_uw1_ur3_us3_upc2_uvk1_db | agnostic | 1 | n=5, h=6, w=1, v=1 | 32/32 | [rvv.c](m1_un5_uh6_uw1_ur3_us3_upc2_uvk1_db/rvv.c) | [host.c](m1_un5_uh6_uw1_ur3_us3_upc2_uvk1_db/host.c) |
| m1_un6_uh1_uw5_ur3_us3_upc2_uvk1_db | agnostic | 1 | n=6, h=1, w=5, v=1 | 32/32 | [rvv.c](m1_un6_uh1_uw5_ur3_us3_upc2_uvk1_db/rvv.c) | [host.c](m1_un6_uh1_uw5_ur3_us3_upc2_uvk1_db/host.c) |
| m1_un6_uh5_uw1_ur3_us3_upc2_uvk1_db | agnostic | 1 | n=6, h=5, w=1, v=1 | 32/32 | [rvv.c](m1_un6_uh5_uw1_ur3_us3_upc2_uvk1_db/rvv.c) | [host.c](m1_un6_uh5_uw1_ur3_us3_upc2_uvk1_db/host.c) |
| m1_un7_uh1_uw4_ur3_us3_upc2_uvk1_db | agnostic | 1 | n=7, h=1, w=4, v=1 | 30/30 | [rvv.c](m1_un7_uh1_uw4_ur3_us3_upc2_uvk1_db/rvv.c) | [host.c](m1_un7_uh1_uw4_ur3_us3_upc2_uvk1_db/host.c) |
| m1_un7_uh2_uw2_ur3_us3_upc2_uvk1_db | agnostic | 1 | n=7, h=2, w=2, v=1 | 30/30 | [rvv.c](m1_un7_uh2_uw2_ur3_us3_upc2_uvk1_db/rvv.c) | [host.c](m1_un7_uh2_uw2_ur3_us3_upc2_uvk1_db/host.c) |
| m1_un7_uh4_uw1_ur3_us3_upc2_uvk1_db | agnostic | 1 | n=7, h=4, w=1, v=1 | 30/30 | [rvv.c](m1_un7_uh4_uw1_ur3_us3_upc2_uvk1_db/rvv.c) | [host.c](m1_un7_uh4_uw1_ur3_us3_upc2_uvk1_db/host.c) |
| m1_un10_uh1_uw3_ur3_us3_upc2_uvk1_db | agnostic | 1 | n=10, h=1, w=3, v=1 | 32/32 | [rvv.c](m1_un10_uh1_uw3_ur3_us3_upc2_uvk1_db/rvv.c) | [host.c](m1_un10_uh1_uw3_ur3_us3_upc2_uvk1_db/host.c) |
| m1_un10_uh3_uw1_ur3_us3_upc2_uvk1_db | agnostic | 1 | n=10, h=3, w=1, v=1 | 32/32 | [rvv.c](m1_un10_uh3_uw1_ur3_us3_upc2_uvk1_db/rvv.c) | [host.c](m1_un10_uh3_uw1_ur3_us3_upc2_uvk1_db/host.c) |
| m1_un15_uh1_uw2_ur3_us3_upc2_uvk1_db | agnostic | 1 | n=15, h=1, w=2, v=1 | 32/32 | [rvv.c](m1_un15_uh1_uw2_ur3_us3_upc2_uvk1_db/rvv.c) | [host.c](m1_un15_uh1_uw2_ur3_us3_upc2_uvk1_db/host.c) |
| m1_un15_uh2_uw1_ur3_us3_upc2_uvk1_db | agnostic | 1 | n=15, h=2, w=1, v=1 | 32/32 | [rvv.c](m1_un15_uh2_uw1_ur3_us3_upc2_uvk1_db/rvv.c) | [host.c](m1_un15_uh2_uw1_ur3_us3_upc2_uvk1_db/host.c) |
| m1_un30_uh1_uw1_ur3_us3_upc2_uvk1_db | agnostic | 1 | n=30, h=1, w=1, v=1 | 32/32 | [rvv.c](m1_un30_uh1_uw1_ur3_us3_upc2_uvk1_db/rvv.c) | [host.c](m1_un30_uh1_uw1_ur3_us3_upc2_uvk1_db/host.c) |
