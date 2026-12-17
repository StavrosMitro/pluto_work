#include "dse.h"
void dse_p_id_k8_c16_u8_m1_ld(void);
void dse_p_id_k8_c16_u8_m2_ld(void);
void dse_p_id_k8_c16_u8_m1_sl(void);
void dse_p_id_k8_c16_u8_m2_sl(void);
const dse_kernel_t dse_pluto_kernels[] = {
    {"p_id_k8_c16_u8_m1_ld", dse_p_id_k8_c16_u8_m1_ld, 1, 8, 8, 1, 1, 0, -1},
    {"p_id_k8_c16_u8_m2_ld", dse_p_id_k8_c16_u8_m2_ld, 2, 8, 8, 1, 1, 0, -1},
    {"p_id_k8_c16_u8_m1_sl", dse_p_id_k8_c16_u8_m1_sl, 1, 8, 8, 1, 1, 1, -1},
    {"p_id_k8_c16_u8_m2_sl", dse_p_id_k8_c16_u8_m2_sl, 2, 8, 8, 1, 1, 1, -1},
};
const int dse_num_pluto_kernels = 4;
const dse_kernel_t dse_gen_kernels[1] = {{0}};
const int dse_num_gen_kernels = 0;
