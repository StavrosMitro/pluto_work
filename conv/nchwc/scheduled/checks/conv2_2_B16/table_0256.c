#include "dse.h"
void dse_p_sched_conv2_2_B16_acq_u9_m1_db(void);
void dse_p_sched_conv2_2_B16_acq_u9_m2_ld(void);
void dse_p_sched_conv2_2_B16_acq_u9_m2_db(void);
const dse_kernel_t dse_kernels[]={
{"p_sched_conv2_2_B16_acq_u9_m1_db",dse_p_sched_conv2_2_B16_acq_u9_m1_db,1,0,0,1},
{"p_sched_conv2_2_B16_acq_u9_m2_ld",dse_p_sched_conv2_2_B16_acq_u9_m2_ld,2,0,0,0},
{"p_sched_conv2_2_B16_acq_u9_m2_db",dse_p_sched_conv2_2_B16_acq_u9_m2_db,2,0,0,1},
};
const int dse_num_kernels=3;
