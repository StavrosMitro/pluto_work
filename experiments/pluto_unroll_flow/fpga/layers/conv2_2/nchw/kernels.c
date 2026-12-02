#include "dse.h"
void dse_g_m4_k4_p1_c2_sl(void);
void dse_g_m1_k8_p2_c1_sl(void);
void dse_g_m2_k4_p3_c1_sl(void);
void dse_g_m1_k8_p3_c1_sl(void);
void dse_g_m2_k6_p2_c1_sl(void);
void dse_g_m2_k4_p2_c1_sl(void);
void dse_g_m1_k5_p4_c1_sl(void);
void dse_g_m2_k5_p2_c1_sl(void);
void dse_g_m1_k4_p6_c1_sl(void);
void dse_g_m2_k3_p4_c1_sl(void);
void dse_g_m1_k4_p5_c1_sl(void);
void dse_g_m2_k8_p1_c2_sl(void);
void dse_g_m1_k4_p7_c1_sl(void);
void dse_g_m1_k6_p4_c1_sl(void);
void dse_g_m2_k8_p1_c4_sl(void);
void dse_g_m1_k6_p3_c1_sl(void);
void dse_g_m1_k4_p3_c1_sl(void);
void dse_g_m4_k2_p1_c1_sl(void);
void dse_g_m1_k10_p2_c1_sl(void);
void dse_g_m2_k4_p1_c2_sl(void);
void dse_g_m1_k3_p8_c1_sl(void);
void dse_g_m2_k3_p2_c1_sl(void);
void dse_g_m1_k7_p4_c1_sl(void);
void dse_g_m1_k5_p3_c1_sl(void);
void dse_g_m1_k4_p2_c1_sl(void);
void dse_g_m1_k6_p2_c1_sl(void);
void dse_g_m1_k3_p6_c1_sl(void);
void dse_g_m1_k5_p2_c1_sl(void);
void dse_g_m1_k3_p4_c1_sl(void);
void dse_g_m1_k3_p5_c1_sl(void);
void dse_g_m1_k7_p3_c1_sl(void);
void dse_g_m1_k8_p1_c2_sl(void);
void dse_g_m2_k8_p1_c2_ld(void);
void dse_g_m1_k7_p2_c1_sl(void);
void dse_g_m2_k8_p1_c4_ld(void);
void dse_g_m1_k3_p7_c1_sl(void);
void dse_g_m1_k3_p9_c1_sl(void);
void dse_g_m4_k3_p2_c1_ld(void);
void dse_g_m2_k4_p3_c1_ld(void);
void dse_g_m1_k9_p3_c1_sl(void);
void dse_g_m2_k5_p3_c1_ld(void);
void dse_g_m1_k9_p2_c1_sl(void);
void dse_g_m4_k4_p1_c2_ld(void);
void dse_g_m2_k6_p2_c1_ld(void);
void dse_g_m1_k14_p2_c1_sl(void);
void dse_g_m1_k8_p1_c4_sl(void);
void dse_g_m2_k4_p2_c1_ld(void);
void dse_g_m2_k5_p2_c1_ld(void);
void dse_g_m2_k7_p2_c1_ld(void);
void dse_g_m2_k3_p4_c1_ld(void);
void dse_g_m1_k16_p1_c1_sl(void);
void dse_g_m2_k3_p5_c1_ld(void);
void dse_g_m2_k2_p1_c1_sl(void);
void dse_g_m1_k4_p1_c2_sl(void);
void dse_g_m1_k3_p2_c1_sl(void);
const dse_kernel_t dse_gen_kernels[]={
    {"g_m4_k4_p1_c2_sl", dse_g_m4_k4_p1_c2_sl, 4, 4, 1, 2, 3, 3, 1, 0},
    {"g_m1_k8_p2_c1_sl", dse_g_m1_k8_p2_c1_sl, 1, 8, 2, 1, 3, 3, 1, 0},
    {"g_m2_k4_p3_c1_sl", dse_g_m2_k4_p3_c1_sl, 2, 4, 3, 1, 3, 3, 1, 0},
    {"g_m1_k8_p3_c1_sl", dse_g_m1_k8_p3_c1_sl, 1, 8, 3, 1, 3, 3, 1, 0},
    {"g_m2_k6_p2_c1_sl", dse_g_m2_k6_p2_c1_sl, 2, 6, 2, 1, 3, 3, 1, 0},
    {"g_m2_k4_p2_c1_sl", dse_g_m2_k4_p2_c1_sl, 2, 4, 2, 1, 3, 3, 1, 0},
    {"g_m1_k5_p4_c1_sl", dse_g_m1_k5_p4_c1_sl, 1, 5, 4, 1, 3, 3, 1, 0},
    {"g_m2_k5_p2_c1_sl", dse_g_m2_k5_p2_c1_sl, 2, 5, 2, 1, 3, 3, 1, 0},
    {"g_m1_k4_p6_c1_sl", dse_g_m1_k4_p6_c1_sl, 1, 4, 6, 1, 3, 3, 1, 0},
    {"g_m2_k3_p4_c1_sl", dse_g_m2_k3_p4_c1_sl, 2, 3, 4, 1, 3, 3, 1, 0},
    {"g_m1_k4_p5_c1_sl", dse_g_m1_k4_p5_c1_sl, 1, 4, 5, 1, 3, 3, 1, 0},
    {"g_m2_k8_p1_c2_sl", dse_g_m2_k8_p1_c2_sl, 2, 8, 1, 2, 3, 3, 1, 0},
    {"g_m1_k4_p7_c1_sl", dse_g_m1_k4_p7_c1_sl, 1, 4, 7, 1, 3, 3, 1, 0},
    {"g_m1_k6_p4_c1_sl", dse_g_m1_k6_p4_c1_sl, 1, 6, 4, 1, 3, 3, 1, 0},
    {"g_m2_k8_p1_c4_sl", dse_g_m2_k8_p1_c4_sl, 2, 8, 1, 4, 3, 3, 1, 0},
    {"g_m1_k6_p3_c1_sl", dse_g_m1_k6_p3_c1_sl, 1, 6, 3, 1, 3, 3, 1, 0},
    {"g_m1_k4_p3_c1_sl", dse_g_m1_k4_p3_c1_sl, 1, 4, 3, 1, 3, 3, 1, 0},
    {"g_m4_k2_p1_c1_sl", dse_g_m4_k2_p1_c1_sl, 4, 2, 1, 1, 3, 3, 1, 0},
    {"g_m1_k10_p2_c1_sl", dse_g_m1_k10_p2_c1_sl, 1, 10, 2, 1, 3, 3, 1, 0},
    {"g_m2_k4_p1_c2_sl", dse_g_m2_k4_p1_c2_sl, 2, 4, 1, 2, 3, 3, 1, 0},
    {"g_m1_k3_p8_c1_sl", dse_g_m1_k3_p8_c1_sl, 1, 3, 8, 1, 3, 3, 1, 0},
    {"g_m2_k3_p2_c1_sl", dse_g_m2_k3_p2_c1_sl, 2, 3, 2, 1, 3, 3, 1, 0},
    {"g_m1_k7_p4_c1_sl", dse_g_m1_k7_p4_c1_sl, 1, 7, 4, 1, 3, 3, 1, 0},
    {"g_m1_k5_p3_c1_sl", dse_g_m1_k5_p3_c1_sl, 1, 5, 3, 1, 3, 3, 1, 0},
    {"g_m1_k4_p2_c1_sl", dse_g_m1_k4_p2_c1_sl, 1, 4, 2, 1, 3, 3, 1, 0},
    {"g_m1_k6_p2_c1_sl", dse_g_m1_k6_p2_c1_sl, 1, 6, 2, 1, 3, 3, 1, 0},
    {"g_m1_k3_p6_c1_sl", dse_g_m1_k3_p6_c1_sl, 1, 3, 6, 1, 3, 3, 1, 0},
    {"g_m1_k5_p2_c1_sl", dse_g_m1_k5_p2_c1_sl, 1, 5, 2, 1, 3, 3, 1, 0},
    {"g_m1_k3_p4_c1_sl", dse_g_m1_k3_p4_c1_sl, 1, 3, 4, 1, 3, 3, 1, 0},
    {"g_m1_k3_p5_c1_sl", dse_g_m1_k3_p5_c1_sl, 1, 3, 5, 1, 3, 3, 1, 0},
    {"g_m1_k7_p3_c1_sl", dse_g_m1_k7_p3_c1_sl, 1, 7, 3, 1, 3, 3, 1, 0},
    {"g_m1_k8_p1_c2_sl", dse_g_m1_k8_p1_c2_sl, 1, 8, 1, 2, 3, 3, 1, 0},
    {"g_m2_k8_p1_c2_ld", dse_g_m2_k8_p1_c2_ld, 2, 8, 1, 2, 3, 3, 0, 0},
    {"g_m1_k7_p2_c1_sl", dse_g_m1_k7_p2_c1_sl, 1, 7, 2, 1, 3, 3, 1, 0},
    {"g_m2_k8_p1_c4_ld", dse_g_m2_k8_p1_c4_ld, 2, 8, 1, 4, 3, 3, 0, 0},
    {"g_m1_k3_p7_c1_sl", dse_g_m1_k3_p7_c1_sl, 1, 3, 7, 1, 3, 3, 1, 0},
    {"g_m1_k3_p9_c1_sl", dse_g_m1_k3_p9_c1_sl, 1, 3, 9, 1, 3, 3, 1, 0},
    {"g_m4_k3_p2_c1_ld", dse_g_m4_k3_p2_c1_ld, 4, 3, 2, 1, 3, 3, 0, 0},
    {"g_m2_k4_p3_c1_ld", dse_g_m2_k4_p3_c1_ld, 2, 4, 3, 1, 3, 3, 0, 0},
    {"g_m1_k9_p3_c1_sl", dse_g_m1_k9_p3_c1_sl, 1, 9, 3, 1, 3, 3, 1, 0},
    {"g_m2_k5_p3_c1_ld", dse_g_m2_k5_p3_c1_ld, 2, 5, 3, 1, 3, 3, 0, 0},
    {"g_m1_k9_p2_c1_sl", dse_g_m1_k9_p2_c1_sl, 1, 9, 2, 1, 3, 3, 1, 0},
    {"g_m4_k4_p1_c2_ld", dse_g_m4_k4_p1_c2_ld, 4, 4, 1, 2, 3, 3, 0, 0},
    {"g_m2_k6_p2_c1_ld", dse_g_m2_k6_p2_c1_ld, 2, 6, 2, 1, 3, 3, 0, 0},
    {"g_m1_k14_p2_c1_sl", dse_g_m1_k14_p2_c1_sl, 1, 14, 2, 1, 3, 3, 1, 0},
    {"g_m1_k8_p1_c4_sl", dse_g_m1_k8_p1_c4_sl, 1, 8, 1, 4, 3, 3, 1, 0},
    {"g_m2_k4_p2_c1_ld", dse_g_m2_k4_p2_c1_ld, 2, 4, 2, 1, 3, 3, 0, 0},
    {"g_m2_k5_p2_c1_ld", dse_g_m2_k5_p2_c1_ld, 2, 5, 2, 1, 3, 3, 0, 0},
    {"g_m2_k7_p2_c1_ld", dse_g_m2_k7_p2_c1_ld, 2, 7, 2, 1, 3, 3, 0, 0},
    {"g_m2_k3_p4_c1_ld", dse_g_m2_k3_p4_c1_ld, 2, 3, 4, 1, 3, 3, 0, 0},
    {"g_m1_k16_p1_c1_sl", dse_g_m1_k16_p1_c1_sl, 1, 16, 1, 1, 3, 3, 1, 0},
    {"g_m2_k3_p5_c1_ld", dse_g_m2_k3_p5_c1_ld, 2, 3, 5, 1, 3, 3, 0, 0},
    {"g_m2_k2_p1_c1_sl", dse_g_m2_k2_p1_c1_sl, 2, 2, 1, 1, 3, 3, 1, 0},
    {"g_m1_k4_p1_c2_sl", dse_g_m1_k4_p1_c2_sl, 1, 4, 1, 2, 3, 3, 1, 0},
    {"g_m1_k3_p2_c1_sl", dse_g_m1_k3_p2_c1_sl, 1, 3, 2, 1, 3, 3, 1, 0},
};
const int dse_num_gen_kernels=55;
