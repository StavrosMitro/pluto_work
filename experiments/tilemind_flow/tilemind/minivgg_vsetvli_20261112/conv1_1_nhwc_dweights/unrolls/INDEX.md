# conv1_1_nhwc_dweights

Κάθε source μία φορά· οι συμβατότητες VLEN βρίσκονται στο metadata.

| Kernel | VLEN | LMUL | Factors | Κύριοι/peak registers | RVV | Host |
|---|---|---:|---|---|---|---|
| v512_m1_ur1_us3_uc3_upw2_uvk2_db | 512 | 1 | r=1, s=3, c=3, v=2 | 20/20 | [rvv.c](v512_m1_ur1_us3_uc3_upw2_uvk2_db/rvv.c) | [host.c](v512_m1_ur1_us3_uc3_upw2_uvk2_db/host.c) |
| v512_m1_ur2_us2_uc3_upw2_uvk2_db | 512 | 1 | r=2, s=2, c=3, v=2 | 26/26 | [rvv.c](v512_m1_ur2_us2_uc3_upw2_uvk2_db/rvv.c) | [host.c](v512_m1_ur2_us2_uc3_upw2_uvk2_db/host.c) |
| v512_m1_ur2_us3_uc2_upw2_uvk2_db | 512 | 1 | r=2, s=3, c=2, v=2 | 26/26 | [rvv.c](v512_m1_ur2_us3_uc2_upw2_uvk2_db/rvv.c) | [host.c](v512_m1_ur2_us3_uc2_upw2_uvk2_db/host.c) |
| v512_m1_ur3_us1_uc3_upw2_uvk2_db | 512 | 1 | r=3, s=1, c=3, v=2 | 20/20 | [rvv.c](v512_m1_ur3_us1_uc3_upw2_uvk2_db/rvv.c) | [host.c](v512_m1_ur3_us1_uc3_upw2_uvk2_db/host.c) |
| v512_m1_ur3_us2_uc2_upw2_uvk2_db | 512 | 1 | r=3, s=2, c=2, v=2 | 26/26 | [rvv.c](v512_m1_ur3_us2_uc2_upw2_uvk2_db/rvv.c) | [host.c](v512_m1_ur3_us2_uc2_upw2_uvk2_db/host.c) |
| v512_m1_ur3_us3_uc1_upw2_uvk2_db | 512 | 1 | r=3, s=3, c=1, v=2 | 20/20 | [rvv.c](v512_m1_ur3_us3_uc1_upw2_uvk2_db/rvv.c) | [host.c](v512_m1_ur3_us3_uc1_upw2_uvk2_db/host.c) |
| v512_m1_ur3_us3_uc3_upw2_uvk1_db | 512 | 1 | r=3, s=3, c=3, v=1 | 29/29 | [rvv.c](v512_m1_ur3_us3_uc3_upw2_uvk1_db/rvv.c) | [host.c](v512_m1_ur3_us3_uc3_upw2_uvk1_db/host.c) |
| v512_m2_ur1_us3_uc3_upw2_uvk1_db | 512 | 2 | r=1, s=3, c=3, v=1 | 22/22 | [rvv.c](v512_m2_ur1_us3_uc3_upw2_uvk1_db/rvv.c) | [host.c](v512_m2_ur1_us3_uc3_upw2_uvk1_db/host.c) |
| v512_m2_ur2_us2_uc3_upw2_uvk1_db | 512 | 2 | r=2, s=2, c=3, v=1 | 28/28 | [rvv.c](v512_m2_ur2_us2_uc3_upw2_uvk1_db/rvv.c) | [host.c](v512_m2_ur2_us2_uc3_upw2_uvk1_db/host.c) |
| v512_m2_ur2_us3_uc2_upw2_uvk1_db | 512 | 2 | r=2, s=3, c=2, v=1 | 28/28 | [rvv.c](v512_m2_ur2_us3_uc2_upw2_uvk1_db/rvv.c) | [host.c](v512_m2_ur2_us3_uc2_upw2_uvk1_db/host.c) |
| v512_m2_ur3_us1_uc3_upw2_uvk1_db | 512 | 2 | r=3, s=1, c=3, v=1 | 22/22 | [rvv.c](v512_m2_ur3_us1_uc3_upw2_uvk1_db/rvv.c) | [host.c](v512_m2_ur3_us1_uc3_upw2_uvk1_db/host.c) |
| v512_m2_ur3_us2_uc2_upw2_uvk1_db | 512 | 2 | r=3, s=2, c=2, v=1 | 28/28 | [rvv.c](v512_m2_ur3_us2_uc2_upw2_uvk1_db/rvv.c) | [host.c](v512_m2_ur3_us2_uc2_upw2_uvk1_db/host.c) |
| v512_m2_ur3_us3_uc1_upw2_uvk1_db | 512 | 2 | r=3, s=3, c=1, v=1 | 22/22 | [rvv.c](v512_m2_ur3_us3_uc1_upw2_uvk1_db/rvv.c) | [host.c](v512_m2_ur3_us3_uc1_upw2_uvk1_db/host.c) |
| v1024_m1_ur3_us3_uc3_upw2_uvk1_db | 1024 | 1 | r=3, s=3, c=3, v=1 | 29/29 | [rvv.c](v1024_m1_ur3_us3_uc3_upw2_uvk1_db/rvv.c) | [host.c](v1024_m1_ur3_us3_uc3_upw2_uvk1_db/host.c) |
| v2048_m1_ur3_us3_uc3_upw2_uvk1_db | 2048 | 1 | r=3, s=3, c=3, v=1 | 29/29 | [rvv.c](v2048_m1_ur3_us3_uc3_upw2_uvk1_db/rvv.c) | [host.c](v2048_m1_ur3_us3_uc3_upw2_uvk1_db/host.c) |
| v4096_m1_ur3_us3_uc3_upw2_uvk1_db | 4096 | 1 | r=3, s=3, c=3, v=1 | 29/29 | [rvv.c](v4096_m1_ur3_us3_uc3_upw2_uvk1_db/rvv.c) | [host.c](v4096_m1_ur3_us3_uc3_upw2_uvk1_db/host.c) |
