#include "dse.h"
void dse_is_nchwc_output_conv2_2_B32_scheduled_probe_u1_m8_ld(void);
void dse_is_nchwc_output_conv2_2_B32_scheduled_probe_u1_m8_db(void);
const dse_kernel_t dse_kernels[]={
{"is_nchwc_output_conv2_2_B32_scheduled_probe_u1_m8_ld",dse_is_nchwc_output_conv2_2_B32_scheduled_probe_u1_m8_ld,8,10000,1,0},
{"is_nchwc_output_conv2_2_B32_scheduled_probe_u1_m8_db",dse_is_nchwc_output_conv2_2_B32_scheduled_probe_u1_m8_db,8,10000,1,1},
};
const int dse_num_kernels=2;
