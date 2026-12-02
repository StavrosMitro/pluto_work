# conv1_1_nhwc_dweights — όλα τα maximal blocks

Το `v` στους factors μετρά SIMD strips. Το κύριο budget και το peak περιλαμβάνουν τους προσωρινούς registers.
Οι φάκελοι χωρίς vXXX είναι συμβατοί με όλα τα VLEN256–8192. Το useful-LMUL eligibility καταγράφεται χωριστά στο metadata.

| Συμβατά VLEN | LMUL | Factors | Κύριο / peak registers | Κώδικας | Έλεγχος |
|---:|---:|---|---|---|---|
| 512 | 1 | r=1, s=3, c=3, v=2 | 20 / 20 | [RVV](v512_m1_ur1_us3_uc3_upw2_uvk2_db/rvv.c) · [host](v512_m1_ur1_us3_uc3_upw2_uvk2_db/host.c) · [metadata](v512_m1_ur1_us3_uc3_upw2_uvk2_db/metadata.json) | compile |
| 512 | 1 | r=2, s=2, c=3, v=2 | 26 / 26 | [RVV](v512_m1_ur2_us2_uc3_upw2_uvk2_db/rvv.c) · [host](v512_m1_ur2_us2_uc3_upw2_uvk2_db/host.c) · [metadata](v512_m1_ur2_us2_uc3_upw2_uvk2_db/metadata.json) | host/Spike |
| 512 | 1 | r=2, s=3, c=2, v=2 | 26 / 26 | [RVV](v512_m1_ur2_us3_uc2_upw2_uvk2_db/rvv.c) · [host](v512_m1_ur2_us3_uc2_upw2_uvk2_db/host.c) · [metadata](v512_m1_ur2_us3_uc2_upw2_uvk2_db/metadata.json) | compile |
| 512 | 1 | r=3, s=1, c=3, v=2 | 20 / 20 | [RVV](v512_m1_ur3_us1_uc3_upw2_uvk2_db/rvv.c) · [host](v512_m1_ur3_us1_uc3_upw2_uvk2_db/host.c) · [metadata](v512_m1_ur3_us1_uc3_upw2_uvk2_db/metadata.json) | compile |
| 512 | 1 | r=3, s=2, c=2, v=2 | 26 / 26 | [RVV](v512_m1_ur3_us2_uc2_upw2_uvk2_db/rvv.c) · [host](v512_m1_ur3_us2_uc2_upw2_uvk2_db/host.c) · [metadata](v512_m1_ur3_us2_uc2_upw2_uvk2_db/metadata.json) | compile |
| 512 | 1 | r=3, s=3, c=1, v=2 | 20 / 20 | [RVV](v512_m1_ur3_us3_uc1_upw2_uvk2_db/rvv.c) · [host](v512_m1_ur3_us3_uc1_upw2_uvk2_db/host.c) · [metadata](v512_m1_ur3_us3_uc1_upw2_uvk2_db/metadata.json) | compile |
| 512 | 1 | r=3, s=3, c=3, v=1 | 29 / 29 | [RVV](v512_m1_ur3_us3_uc3_upw2_uvk1_db/rvv.c) · [host](v512_m1_ur3_us3_uc3_upw2_uvk1_db/host.c) · [metadata](v512_m1_ur3_us3_uc3_upw2_uvk1_db/metadata.json) | compile |
| 512 | 2 | r=1, s=3, c=3, v=1 | 22 / 22 | [RVV](v512_m2_ur1_us3_uc3_upw2_uvk1_db/rvv.c) · [host](v512_m2_ur1_us3_uc3_upw2_uvk1_db/host.c) · [metadata](v512_m2_ur1_us3_uc3_upw2_uvk1_db/metadata.json) | compile |
| 512 | 2 | r=2, s=2, c=3, v=1 | 28 / 28 | [RVV](v512_m2_ur2_us2_uc3_upw2_uvk1_db/rvv.c) · [host](v512_m2_ur2_us2_uc3_upw2_uvk1_db/host.c) · [metadata](v512_m2_ur2_us2_uc3_upw2_uvk1_db/metadata.json) | host/Spike |
| 512 | 2 | r=2, s=3, c=2, v=1 | 28 / 28 | [RVV](v512_m2_ur2_us3_uc2_upw2_uvk1_db/rvv.c) · [host](v512_m2_ur2_us3_uc2_upw2_uvk1_db/host.c) · [metadata](v512_m2_ur2_us3_uc2_upw2_uvk1_db/metadata.json) | compile |
| 512 | 2 | r=3, s=1, c=3, v=1 | 22 / 22 | [RVV](v512_m2_ur3_us1_uc3_upw2_uvk1_db/rvv.c) · [host](v512_m2_ur3_us1_uc3_upw2_uvk1_db/host.c) · [metadata](v512_m2_ur3_us1_uc3_upw2_uvk1_db/metadata.json) | compile |
| 512 | 2 | r=3, s=2, c=2, v=1 | 28 / 28 | [RVV](v512_m2_ur3_us2_uc2_upw2_uvk1_db/rvv.c) · [host](v512_m2_ur3_us2_uc2_upw2_uvk1_db/host.c) · [metadata](v512_m2_ur3_us2_uc2_upw2_uvk1_db/metadata.json) | compile |
| 512 | 2 | r=3, s=3, c=1, v=1 | 22 / 22 | [RVV](v512_m2_ur3_us3_uc1_upw2_uvk1_db/rvv.c) · [host](v512_m2_ur3_us3_uc1_upw2_uvk1_db/host.c) · [metadata](v512_m2_ur3_us3_uc1_upw2_uvk1_db/metadata.json) | compile |
| 1024 | 1 | r=3, s=3, c=3, v=1 | 29 / 29 | [RVV](v1024_m1_ur3_us3_uc3_upw2_uvk1_db/rvv.c) · [host](v1024_m1_ur3_us3_uc3_upw2_uvk1_db/host.c) · [metadata](v1024_m1_ur3_us3_uc3_upw2_uvk1_db/metadata.json) | compile |
| 2048 | 1 | r=3, s=3, c=3, v=1 | 29 / 29 | [RVV](v2048_m1_ur3_us3_uc3_upw2_uvk1_db/rvv.c) · [host](v2048_m1_ur3_us3_uc3_upw2_uvk1_db/host.c) · [metadata](v2048_m1_ur3_us3_uc3_upw2_uvk1_db/metadata.json) | compile |
| 4096 | 1 | r=3, s=3, c=3, v=1 | 29 / 29 | [RVV](v4096_m1_ur3_us3_uc3_upw2_uvk1_db/rvv.c) · [host](v4096_m1_ur3_us3_uc3_upw2_uvk1_db/host.c) · [metadata](v4096_m1_ur3_us3_uc3_upw2_uvk1_db/metadata.json) | compile |
