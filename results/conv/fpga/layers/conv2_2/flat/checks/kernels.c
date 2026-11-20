#include "dse.h"
void dse_g_m4_k4_c2_r3_s3_sl(void);
void dse_g_m1_k16_c1_r3_s3_sl(void);
void dse_g_m2_k8_c2_r3_s3_sl(void);
void dse_g_m2_k8_c4_r3_s3_sl(void);
void dse_g_m1_k8_c2_r3_s3_sl(void);
void dse_g_m1_k8_c4_r3_s3_sl(void);
void dse_g_m4_k2_c4_r3_s3_sl(void);
void dse_g_m2_k4_c2_r3_s3_sl(void);
void dse_g_m1_k4_c2_r3_s3_sl(void);
void dse_g_m4_k4_c2_r3_s3_ld(void);
void dse_g_m2_k2_c4_r3_s3_sl(void);
void dse_g_m2_k8_c2_r3_s3_ld(void);
void dse_g_m2_k8_c4_r3_s3_ld(void);
void dse_g_m1_k31_c1_r3_s3_ld(void);
void dse_g_m1_k16_c1_r3_s3_ld(void);
void dse_g_m8_k2_c4_r3_s3_ld(void);
void dse_g_m1_k2_c4_r3_s3_sl(void);
const dse_kernel_t dse_gen_kernels[]={
    {"g_m4_k4_c2_r3_s3_sl", dse_g_m4_k4_c2_r3_s3_sl, 4, 4, 2, 3, 3, 1, 46961},
    {"g_m1_k16_c1_r3_s3_sl", dse_g_m1_k16_c1_r3_s3_sl, 1, 16, 1, 3, 3, 1, 13544},
    {"g_m2_k8_c2_r3_s3_sl", dse_g_m2_k8_c2_r3_s3_sl, 2, 8, 2, 3, 3, 1, 29681},
    {"g_m2_k8_c4_r3_s3_sl", dse_g_m2_k8_c4_r3_s3_sl, 2, 8, 4, 3, 3, 1, 29699},
    {"g_m1_k8_c2_r3_s3_sl", dse_g_m1_k8_c2_r3_s3_sl, 1, 8, 2, 3, 3, 1, 11249},
    {"g_m1_k8_c4_r3_s3_sl", dse_g_m1_k8_c4_r3_s3_sl, 1, 8, 4, 3, 3, 1, 11267},
    {"g_m4_k2_c4_r3_s3_sl", dse_g_m4_k2_c4_r3_s3_sl, 4, 2, 4, 3, 3, 1, 46403},
    {"g_m2_k4_c2_r3_s3_sl", dse_g_m2_k4_c2_r3_s3_sl, 2, 4, 2, 3, 3, 1, 28529},
    {"g_m1_k4_c2_r3_s3_sl", dse_g_m1_k4_c2_r3_s3_sl, 1, 4, 2, 3, 3, 1, 10097},
    {"g_m4_k4_c2_r3_s3_ld", dse_g_m4_k4_c2_r3_s3_ld, 4, 4, 2, 3, 3, 0, 37745},
    {"g_m2_k2_c4_r3_s3_sl", dse_g_m2_k2_c4_r3_s3_sl, 2, 2, 4, 3, 3, 1, 27971},
    {"g_m2_k8_c2_r3_s3_ld", dse_g_m2_k8_c2_r3_s3_ld, 2, 8, 2, 3, 3, 0, 20465},
    {"g_m2_k8_c4_r3_s3_ld", dse_g_m2_k8_c4_r3_s3_ld, 2, 8, 4, 3, 3, 0, 20483},
    {"g_m1_k31_c1_r3_s3_ld", dse_g_m1_k31_c1_r3_s3_ld, 1, 31, 1, 3, 3, 0, 8648},
    {"g_m1_k16_c1_r3_s3_ld", dse_g_m1_k16_c1_r3_s3_ld, 1, 16, 1, 3, 3, 0, 4328},
    {"g_m8_k2_c4_r3_s3_ld", dse_g_m8_k2_c4_r3_s3_ld, 8, 2, 4, 3, 3, 0, 55619},
    {"g_m1_k2_c4_r3_s3_sl", dse_g_m1_k2_c4_r3_s3_sl, 1, 2, 4, 3, 3, 1, 9539},
};
const int dse_num_gen_kernels=17;
