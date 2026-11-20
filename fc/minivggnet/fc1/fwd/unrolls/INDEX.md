# FC1 fwd: generated RVV kernels

55 physical sources; 66 architecture entries. Host/Spike full-output checks PASS, two datasets each. No FPGA execution.

[Full report](../../TILEMIND.md) · [Manifest](manifest.json) · [Scalar C](../flow/scalar/tiles_32_512_512/out.c)

| Kernel | Eligible bitstreams | Registers | RVV | Host |
|---|---|---:|---|---|
| v512_m1_ui1_uvp30_uj2_db | L4_V512 | 32 | [rvv.c](v512_m1_ui1_uvp30_uj2_db/rvv.c) | [host.c](v512_m1_ui1_uvp30_uj2_db/host.c) |
| v512_m1_ui2_uvp15_uj2_db | L4_V512 | 32 | [rvv.c](v512_m1_ui2_uvp15_uj2_db/rvv.c) | [host.c](v512_m1_ui2_uvp15_uj2_db/host.c) |
| v512_m1_ui3_uvp10_uj2_db | L4_V512 | 32 | [rvv.c](v512_m1_ui3_uvp10_uj2_db/rvv.c) | [host.c](v512_m1_ui3_uvp10_uj2_db/host.c) |
| v512_m1_ui4_uvp7_uj2_db | L4_V512 | 30 | [rvv.c](v512_m1_ui4_uvp7_uj2_db/rvv.c) | [host.c](v512_m1_ui4_uvp7_uj2_db/host.c) |
| v512_m1_ui5_uvp6_uj2_db | L4_V512 | 32 | [rvv.c](v512_m1_ui5_uvp6_uj2_db/rvv.c) | [host.c](v512_m1_ui5_uvp6_uj2_db/host.c) |
| v512_m1_ui6_uvp5_uj2_db | L4_V512 | 32 | [rvv.c](v512_m1_ui6_uvp5_uj2_db/rvv.c) | [host.c](v512_m1_ui6_uvp5_uj2_db/host.c) |
| v512_m1_ui7_uvp4_uj2_db | L4_V512 | 30 | [rvv.c](v512_m1_ui7_uvp4_uj2_db/rvv.c) | [host.c](v512_m1_ui7_uvp4_uj2_db/host.c) |
| v512_m1_ui10_uvp3_uj2_db | L4_V512 | 32 | [rvv.c](v512_m1_ui10_uvp3_uj2_db/rvv.c) | [host.c](v512_m1_ui10_uvp3_uj2_db/host.c) |
| v512_m1_ui15_uvp2_uj2_db | L4_V512 | 32 | [rvv.c](v512_m1_ui15_uvp2_uj2_db/rvv.c) | [host.c](v512_m1_ui15_uvp2_uj2_db/host.c) |
| m1_ui30_uvp1_uj2_db | L4_V512, L2_V1024, L4_V2048, L2_V4096 | 32 | [rvv.c](m1_ui30_uvp1_uj2_db/rvv.c) | [host.c](m1_ui30_uvp1_uj2_db/host.c) |
| v512_m2_ui1_uvp14_uj2_db | L4_V512 | 32 | [rvv.c](v512_m2_ui1_uvp14_uj2_db/rvv.c) | [host.c](v512_m2_ui1_uvp14_uj2_db/host.c) |
| v512_m2_ui2_uvp7_uj2_db | L4_V512 | 32 | [rvv.c](v512_m2_ui2_uvp7_uj2_db/rvv.c) | [host.c](v512_m2_ui2_uvp7_uj2_db/host.c) |
| v512_m2_ui3_uvp4_uj2_db | L4_V512 | 28 | [rvv.c](v512_m2_ui3_uvp4_uj2_db/rvv.c) | [host.c](v512_m2_ui3_uvp4_uj2_db/host.c) |
| v512_m2_ui4_uvp3_uj2_db | L4_V512 | 28 | [rvv.c](v512_m2_ui4_uvp3_uj2_db/rvv.c) | [host.c](v512_m2_ui4_uvp3_uj2_db/host.c) |
| v512_m2_ui7_uvp2_uj2_db | L4_V512 | 32 | [rvv.c](v512_m2_ui7_uvp2_uj2_db/rvv.c) | [host.c](v512_m2_ui7_uvp2_uj2_db/host.c) |
| m2_ui14_uvp1_uj2_db | L4_V512, L2_V1024, L4_V2048, L2_V4096 | 32 | [rvv.c](m2_ui14_uvp1_uj2_db/rvv.c) | [host.c](m2_ui14_uvp1_uj2_db/host.c) |
| v512_m4_ui1_uvp6_uj2_db | L4_V512 | 32 | [rvv.c](v512_m4_ui1_uvp6_uj2_db/rvv.c) | [host.c](v512_m4_ui1_uvp6_uj2_db/host.c) |
| v512_m4_ui2_uvp3_uj2_db | L4_V512 | 32 | [rvv.c](v512_m4_ui2_uvp3_uj2_db/rvv.c) | [host.c](v512_m4_ui2_uvp3_uj2_db/host.c) |
| v512_m4_ui3_uvp2_uj2_db | L4_V512 | 32 | [rvv.c](v512_m4_ui3_uvp2_uj2_db/rvv.c) | [host.c](v512_m4_ui3_uvp2_uj2_db/host.c) |
| m4_ui6_uvp1_uj2_db | L4_V512, L2_V1024, L4_V2048, L2_V4096 | 32 | [rvv.c](m4_ui6_uvp1_uj2_db/rvv.c) | [host.c](m4_ui6_uvp1_uj2_db/host.c) |
| v512_m8_ui1_uvp2_uj2_db | L4_V512 | 32 | [rvv.c](v512_m8_ui1_uvp2_uj2_db/rvv.c) | [host.c](v512_m8_ui1_uvp2_uj2_db/host.c) |
| m8_ui2_uvp1_uj2_db | L4_V512, L2_V1024, L4_V2048 | 32 | [rvv.c](m8_ui2_uvp1_uj2_db/rvv.c) | [host.c](m8_ui2_uvp1_uj2_db/host.c) |
| v1024_m1_ui1_uvp16_uj2_db | L2_V1024 | 18 | [rvv.c](v1024_m1_ui1_uvp16_uj2_db/rvv.c) | [host.c](v1024_m1_ui1_uvp16_uj2_db/host.c) |
| v1024_m1_ui2_uvp15_uj2_db | L2_V1024 | 32 | [rvv.c](v1024_m1_ui2_uvp15_uj2_db/rvv.c) | [host.c](v1024_m1_ui2_uvp15_uj2_db/host.c) |
| v1024_m1_ui3_uvp10_uj2_db | L2_V1024 | 32 | [rvv.c](v1024_m1_ui3_uvp10_uj2_db/rvv.c) | [host.c](v1024_m1_ui3_uvp10_uj2_db/host.c) |
| v1024_m1_ui4_uvp7_uj2_db | L2_V1024 | 30 | [rvv.c](v1024_m1_ui4_uvp7_uj2_db/rvv.c) | [host.c](v1024_m1_ui4_uvp7_uj2_db/host.c) |
| v1024_m1_ui5_uvp6_uj2_db | L2_V1024 | 32 | [rvv.c](v1024_m1_ui5_uvp6_uj2_db/rvv.c) | [host.c](v1024_m1_ui5_uvp6_uj2_db/host.c) |
| v1024_m1_ui6_uvp5_uj2_db | L2_V1024 | 32 | [rvv.c](v1024_m1_ui6_uvp5_uj2_db/rvv.c) | [host.c](v1024_m1_ui6_uvp5_uj2_db/host.c) |
| v1024_m1_ui7_uvp4_uj2_db | L2_V1024 | 30 | [rvv.c](v1024_m1_ui7_uvp4_uj2_db/rvv.c) | [host.c](v1024_m1_ui7_uvp4_uj2_db/host.c) |
| v1024_m1_ui10_uvp3_uj2_db | L2_V1024 | 32 | [rvv.c](v1024_m1_ui10_uvp3_uj2_db/rvv.c) | [host.c](v1024_m1_ui10_uvp3_uj2_db/host.c) |
| v1024_m1_ui15_uvp2_uj2_db | L2_V1024 | 32 | [rvv.c](v1024_m1_ui15_uvp2_uj2_db/rvv.c) | [host.c](v1024_m1_ui15_uvp2_uj2_db/host.c) |
| v1024_m2_ui1_uvp8_uj2_db | L2_V1024 | 20 | [rvv.c](v1024_m2_ui1_uvp8_uj2_db/rvv.c) | [host.c](v1024_m2_ui1_uvp8_uj2_db/host.c) |
| v1024_m2_ui2_uvp7_uj2_db | L2_V1024 | 32 | [rvv.c](v1024_m2_ui2_uvp7_uj2_db/rvv.c) | [host.c](v1024_m2_ui2_uvp7_uj2_db/host.c) |
| v1024_m2_ui3_uvp4_uj2_db | L2_V1024 | 28 | [rvv.c](v1024_m2_ui3_uvp4_uj2_db/rvv.c) | [host.c](v1024_m2_ui3_uvp4_uj2_db/host.c) |
| v1024_m2_ui4_uvp3_uj2_db | L2_V1024 | 28 | [rvv.c](v1024_m2_ui4_uvp3_uj2_db/rvv.c) | [host.c](v1024_m2_ui4_uvp3_uj2_db/host.c) |
| v1024_m2_ui7_uvp2_uj2_db | L2_V1024 | 32 | [rvv.c](v1024_m2_ui7_uvp2_uj2_db/rvv.c) | [host.c](v1024_m2_ui7_uvp2_uj2_db/host.c) |
| v1024_m4_ui1_uvp4_uj2_db | L2_V1024 | 24 | [rvv.c](v1024_m4_ui1_uvp4_uj2_db/rvv.c) | [host.c](v1024_m4_ui1_uvp4_uj2_db/host.c) |
| v1024_m4_ui2_uvp3_uj2_db | L2_V1024 | 32 | [rvv.c](v1024_m4_ui2_uvp3_uj2_db/rvv.c) | [host.c](v1024_m4_ui2_uvp3_uj2_db/host.c) |
| v1024_m4_ui3_uvp2_uj2_db | L2_V1024 | 32 | [rvv.c](v1024_m4_ui3_uvp2_uj2_db/rvv.c) | [host.c](v1024_m4_ui3_uvp2_uj2_db/host.c) |
| v1024_m8_ui1_uvp2_uj2_db | L2_V1024 | 32 | [rvv.c](v1024_m8_ui1_uvp2_uj2_db/rvv.c) | [host.c](v1024_m8_ui1_uvp2_uj2_db/host.c) |
| v2048_m1_ui3_uvp8_uj2_db | L4_V2048 | 26 | [rvv.c](v2048_m1_ui3_uvp8_uj2_db/rvv.c) | [host.c](v2048_m1_ui3_uvp8_uj2_db/host.c) |
| v2048_m1_ui4_uvp7_uj2_db | L4_V2048 | 30 | [rvv.c](v2048_m1_ui4_uvp7_uj2_db/rvv.c) | [host.c](v2048_m1_ui4_uvp7_uj2_db/host.c) |
| v2048_m1_ui5_uvp6_uj2_db | L4_V2048 | 32 | [rvv.c](v2048_m1_ui5_uvp6_uj2_db/rvv.c) | [host.c](v2048_m1_ui5_uvp6_uj2_db/host.c) |
| v2048_m1_ui6_uvp5_uj2_db | L4_V2048 | 32 | [rvv.c](v2048_m1_ui6_uvp5_uj2_db/rvv.c) | [host.c](v2048_m1_ui6_uvp5_uj2_db/host.c) |
| v2048_m1_ui7_uvp4_uj2_db | L4_V2048 | 30 | [rvv.c](v2048_m1_ui7_uvp4_uj2_db/rvv.c) | [host.c](v2048_m1_ui7_uvp4_uj2_db/host.c) |
| v2048_m1_ui10_uvp3_uj2_db | L4_V2048 | 32 | [rvv.c](v2048_m1_ui10_uvp3_uj2_db/rvv.c) | [host.c](v2048_m1_ui10_uvp3_uj2_db/host.c) |
| v2048_m1_ui15_uvp2_uj2_db | L4_V2048 | 32 | [rvv.c](v2048_m1_ui15_uvp2_uj2_db/rvv.c) | [host.c](v2048_m1_ui15_uvp2_uj2_db/host.c) |
| v2048_m2_ui3_uvp4_uj2_db | L4_V2048 | 28 | [rvv.c](v2048_m2_ui3_uvp4_uj2_db/rvv.c) | [host.c](v2048_m2_ui3_uvp4_uj2_db/host.c) |
| v2048_m2_ui4_uvp3_uj2_db | L4_V2048 | 28 | [rvv.c](v2048_m2_ui4_uvp3_uj2_db/rvv.c) | [host.c](v2048_m2_ui4_uvp3_uj2_db/host.c) |
| v2048_m2_ui7_uvp2_uj2_db | L4_V2048 | 32 | [rvv.c](v2048_m2_ui7_uvp2_uj2_db/rvv.c) | [host.c](v2048_m2_ui7_uvp2_uj2_db/host.c) |
| v2048_m4_ui3_uvp2_uj2_db | L4_V2048 | 32 | [rvv.c](v2048_m4_ui3_uvp2_uj2_db/rvv.c) | [host.c](v2048_m4_ui3_uvp2_uj2_db/host.c) |
| v4096_m1_ui7_uvp4_uj2_db | L2_V4096 | 30 | [rvv.c](v4096_m1_ui7_uvp4_uj2_db/rvv.c) | [host.c](v4096_m1_ui7_uvp4_uj2_db/host.c) |
| v4096_m1_ui10_uvp3_uj2_db | L2_V4096 | 32 | [rvv.c](v4096_m1_ui10_uvp3_uj2_db/rvv.c) | [host.c](v4096_m1_ui10_uvp3_uj2_db/host.c) |
| v4096_m1_ui15_uvp2_uj2_db | L2_V4096 | 32 | [rvv.c](v4096_m1_ui15_uvp2_uj2_db/rvv.c) | [host.c](v4096_m1_ui15_uvp2_uj2_db/host.c) |
| v4096_m2_ui7_uvp2_uj2_db | L2_V4096 | 32 | [rvv.c](v4096_m2_ui7_uvp2_uj2_db/rvv.c) | [host.c](v4096_m2_ui7_uvp2_uj2_db/host.c) |
