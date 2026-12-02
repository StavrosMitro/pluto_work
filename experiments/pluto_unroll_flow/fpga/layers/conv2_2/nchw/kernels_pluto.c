#include "dse.h"
void dse_p_id_k4_p2_c32_u4_m4_sl(void);
void dse_p_id_k1_p1_c1_u4_m1_sl(void);
void dse_p_id_k1_p2_c32_u4_m4_sl(void);
void dse_p_id_k1_p1_c32_u2_m4_sl(void);
void dse_p_id_k4_p2_c4_u4_m4_sl(void);
void dse_p_id_k1_p2_c4_u4_m4_sl(void);
void dse_p_id_k1_p2_c32_u3_m4_sl(void);
void dse_p_id_k1_p2_c32_u8_m2_sl(void);
void dse_p_id_k8_p2_c32_u8_m2_sl(void);
void dse_p_id_k1_p2_c8_u8_m2_sl(void);
void dse_p_id_k8_p2_c8_u8_m2_sl(void);
void dse_p_id_k1_p1_c1_u3_m2_sl(void);
void dse_p_id_k1_p1_c32_u3_m2_sl(void);
void dse_p_id_k1_p3_c32_u3_m2_sl(void);
void dse_p_id_k1_p1_c4_u4_m1_sl(void);
void dse_p_id_k4_p2_c32_u4_m2_sl(void);
void dse_p_id_k1_p2_c32_u4_m2_sl(void);
void dse_p_id_k1_p2_c32_u6_m2_sl(void);
void dse_p_id_k1_p1_c32_u4_m1_sl(void);
void dse_p_id_k4_p4_c32_u4_m1_sl(void);
void dse_p_id_k1_p4_c32_u4_m1_sl(void);
void dse_p_id_k3_p3_c32_u3_m2_sl(void);
void dse_p_id_k4_p2_c4_u4_m2_sl(void);
void dse_p_id_k1_p1_c32_u2_m2_sl(void);
void dse_p_id_k1_p2_c32_u6_m4_ld(void);
void dse_p_id_k1_p2_c4_u4_m2_sl(void);
void dse_p_id_k1_p2_c32_u8_m1_sl(void);
void dse_p_id_k1_p2_c32_u8_m2_ld(void);
void dse_p_id_k8_p2_c32_u8_m2_ld(void);
void dse_p_id_k8_p2_c8_u8_m2_ld(void);
void dse_p_id_k8_p2_c32_u8_m1_sl(void);
void dse_p_id_k1_p2_c32_u4_m4_ld(void);
void dse_p_id_k1_p2_c8_u8_m2_ld(void);
void dse_p_id_k4_p2_c32_u4_m4_ld(void);
void dse_p_id_k1_p2_c32_u3_m2_sl(void);
void dse_p_id_k1_p2_c8_u8_m1_sl(void);
void dse_p_id_k8_p2_c8_u8_m1_sl(void);
void dse_p_id_k4_p2_c4_u4_m4_ld(void);
void dse_p_id_k1_p2_c4_u4_m4_ld(void);
void dse_p_id_k4_p2_c32_u4_m1_sl(void);
void dse_p_id_k1_p1_c1_u3_m1_sl(void);
void dse_p_id_k1_p2_c32_u6_m2_ld(void);
void dse_p_id_k1_p1_c32_u2_m4_ld(void);
void dse_p_id_k1_p1_c32_u3_m1_sl(void);
void dse_p_id_k1_p2_c32_u4_m1_sl(void);
const dse_kernel_t dse_pluto_kernels[]={
    {"p_id_k4_p2_c32_u4_m4_sl", dse_p_id_k4_p2_c32_u4_m4_sl, 4, 4, 1, 1, 1, 1, 1, 0},
    {"p_id_k1_p1_c1_u4_m1_sl", dse_p_id_k1_p1_c1_u4_m1_sl, 1, 4, 4, 1, 1, 1, 1, 0},
    {"p_id_k1_p2_c32_u4_m4_sl", dse_p_id_k1_p2_c32_u4_m4_sl, 4, 4, 1, 1, 1, 1, 1, 0},
    {"p_id_k1_p1_c32_u2_m4_sl", dse_p_id_k1_p1_c32_u2_m4_sl, 4, 2, 2, 2, 2, 2, 1, 0},
    {"p_id_k4_p2_c4_u4_m4_sl", dse_p_id_k4_p2_c4_u4_m4_sl, 4, 4, 1, 1, 1, 1, 1, 0},
    {"p_id_k1_p2_c4_u4_m4_sl", dse_p_id_k1_p2_c4_u4_m4_sl, 4, 4, 1, 1, 1, 1, 1, 0},
    {"p_id_k1_p2_c32_u3_m4_sl", dse_p_id_k1_p2_c32_u3_m4_sl, 4, 3, 1, 1, 1, 1, 1, 0},
    {"p_id_k1_p2_c32_u8_m2_sl", dse_p_id_k1_p2_c32_u8_m2_sl, 2, 8, 1, 1, 1, 1, 1, 0},
    {"p_id_k8_p2_c32_u8_m2_sl", dse_p_id_k8_p2_c32_u8_m2_sl, 2, 8, 1, 1, 1, 1, 1, 0},
    {"p_id_k1_p2_c8_u8_m2_sl", dse_p_id_k1_p2_c8_u8_m2_sl, 2, 8, 1, 1, 1, 1, 1, 0},
    {"p_id_k8_p2_c8_u8_m2_sl", dse_p_id_k8_p2_c8_u8_m2_sl, 2, 8, 1, 1, 1, 1, 1, 0},
    {"p_id_k1_p1_c1_u3_m2_sl", dse_p_id_k1_p1_c1_u3_m2_sl, 2, 3, 3, 1, 3, 3, 1, 0},
    {"p_id_k1_p1_c32_u3_m2_sl", dse_p_id_k1_p1_c32_u3_m2_sl, 2, 3, 3, 3, 3, 3, 1, 0},
    {"p_id_k1_p3_c32_u3_m2_sl", dse_p_id_k1_p3_c32_u3_m2_sl, 2, 3, 3, 3, 3, 3, 1, 0},
    {"p_id_k1_p1_c4_u4_m1_sl", dse_p_id_k1_p1_c4_u4_m1_sl, 1, 4, 4, 4, 1, 1, 1, 0},
    {"p_id_k4_p2_c32_u4_m2_sl", dse_p_id_k4_p2_c32_u4_m2_sl, 2, 4, 1, 1, 1, 1, 1, 0},
    {"p_id_k1_p2_c32_u4_m2_sl", dse_p_id_k1_p2_c32_u4_m2_sl, 2, 4, 1, 1, 1, 1, 1, 0},
    {"p_id_k1_p2_c32_u6_m2_sl", dse_p_id_k1_p2_c32_u6_m2_sl, 2, 6, 1, 1, 1, 1, 1, 0},
    {"p_id_k1_p1_c32_u4_m1_sl", dse_p_id_k1_p1_c32_u4_m1_sl, 1, 4, 4, 4, 1, 1, 1, 0},
    {"p_id_k4_p4_c32_u4_m1_sl", dse_p_id_k4_p4_c32_u4_m1_sl, 1, 4, 4, 4, 1, 1, 1, 0},
    {"p_id_k1_p4_c32_u4_m1_sl", dse_p_id_k1_p4_c32_u4_m1_sl, 1, 4, 4, 4, 1, 1, 1, 0},
    {"p_id_k3_p3_c32_u3_m2_sl", dse_p_id_k3_p3_c32_u3_m2_sl, 2, 3, 3, 3, 3, 3, 1, 0},
    {"p_id_k4_p2_c4_u4_m2_sl", dse_p_id_k4_p2_c4_u4_m2_sl, 2, 4, 1, 1, 1, 1, 1, 0},
    {"p_id_k1_p1_c32_u2_m2_sl", dse_p_id_k1_p1_c32_u2_m2_sl, 2, 2, 2, 2, 2, 2, 1, 0},
    {"p_id_k1_p2_c32_u6_m4_ld", dse_p_id_k1_p2_c32_u6_m4_ld, 4, 6, 1, 1, 1, 1, 0, 0},
    {"p_id_k1_p2_c4_u4_m2_sl", dse_p_id_k1_p2_c4_u4_m2_sl, 2, 4, 1, 1, 1, 1, 1, 0},
    {"p_id_k1_p2_c32_u8_m1_sl", dse_p_id_k1_p2_c32_u8_m1_sl, 1, 8, 1, 1, 1, 1, 1, 0},
    {"p_id_k1_p2_c32_u8_m2_ld", dse_p_id_k1_p2_c32_u8_m2_ld, 2, 8, 1, 1, 1, 1, 0, 0},
    {"p_id_k8_p2_c32_u8_m2_ld", dse_p_id_k8_p2_c32_u8_m2_ld, 2, 8, 1, 1, 1, 1, 0, 0},
    {"p_id_k8_p2_c8_u8_m2_ld", dse_p_id_k8_p2_c8_u8_m2_ld, 2, 8, 1, 1, 1, 1, 0, 0},
    {"p_id_k8_p2_c32_u8_m1_sl", dse_p_id_k8_p2_c32_u8_m1_sl, 1, 8, 1, 1, 1, 1, 1, 0},
    {"p_id_k1_p2_c32_u4_m4_ld", dse_p_id_k1_p2_c32_u4_m4_ld, 4, 4, 1, 1, 1, 1, 0, 0},
    {"p_id_k1_p2_c8_u8_m2_ld", dse_p_id_k1_p2_c8_u8_m2_ld, 2, 8, 1, 1, 1, 1, 0, 0},
    {"p_id_k4_p2_c32_u4_m4_ld", dse_p_id_k4_p2_c32_u4_m4_ld, 4, 4, 1, 1, 1, 1, 0, 0},
    {"p_id_k1_p2_c32_u3_m2_sl", dse_p_id_k1_p2_c32_u3_m2_sl, 2, 3, 1, 1, 1, 1, 1, 0},
    {"p_id_k1_p2_c8_u8_m1_sl", dse_p_id_k1_p2_c8_u8_m1_sl, 1, 8, 1, 1, 1, 1, 1, 0},
    {"p_id_k8_p2_c8_u8_m1_sl", dse_p_id_k8_p2_c8_u8_m1_sl, 1, 8, 1, 1, 1, 1, 1, 0},
    {"p_id_k4_p2_c4_u4_m4_ld", dse_p_id_k4_p2_c4_u4_m4_ld, 4, 4, 1, 1, 1, 1, 0, 0},
    {"p_id_k1_p2_c4_u4_m4_ld", dse_p_id_k1_p2_c4_u4_m4_ld, 4, 4, 1, 1, 1, 1, 0, 0},
    {"p_id_k4_p2_c32_u4_m1_sl", dse_p_id_k4_p2_c32_u4_m1_sl, 1, 4, 1, 1, 1, 1, 1, 0},
    {"p_id_k1_p1_c1_u3_m1_sl", dse_p_id_k1_p1_c1_u3_m1_sl, 1, 3, 3, 1, 3, 3, 1, 0},
    {"p_id_k1_p2_c32_u6_m2_ld", dse_p_id_k1_p2_c32_u6_m2_ld, 2, 6, 1, 1, 1, 1, 0, 0},
    {"p_id_k1_p1_c32_u2_m4_ld", dse_p_id_k1_p1_c32_u2_m4_ld, 4, 2, 2, 2, 2, 2, 0, 0},
    {"p_id_k1_p1_c32_u3_m1_sl", dse_p_id_k1_p1_c32_u3_m1_sl, 1, 3, 3, 3, 3, 3, 1, 0},
    {"p_id_k1_p2_c32_u4_m1_sl", dse_p_id_k1_p2_c32_u4_m1_sl, 1, 4, 1, 1, 1, 1, 1, 0},
};
const int dse_num_pluto_kernels=45;
