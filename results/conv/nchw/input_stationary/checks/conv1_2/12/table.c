#include "dse.h"
void dse_is_nchw_conv1_2_scheduled_channel_u1_m8_ld(void);
void dse_is_nchw_conv1_2_scheduled_channel_u2_m1_ld(void);
void dse_is_nchw_conv1_2_scheduled_channel_u2_m2_ld(void);
void dse_is_nchw_conv1_2_scheduled_channel_u2_m4_ld(void);
void dse_is_nchw_conv1_2_scheduled_channel_u2_m8_ld(void);
void dse_is_nchw_conv1_2_scheduled_channel_u3_m1_ld(void);
void dse_is_nchw_conv1_2_scheduled_channel_u3_m2_ld(void);
void dse_is_nchw_conv1_2_scheduled_channel_u3_m4_ld(void);
void dse_is_nchw_conv1_2_scheduled_channel_u4_m1_ld(void);
void dse_is_nchw_conv1_2_scheduled_channel_u4_m2_ld(void);
void dse_is_nchw_conv1_2_scheduled_channel_u4_m4_ld(void);
void dse_is_nchw_conv1_2_scheduled_channel_u5_m1_ld(void);
void dse_is_nchw_conv1_2_scheduled_channel_u5_m2_ld(void);
void dse_is_nchw_conv1_2_scheduled_channel_u6_m1_ld(void);
void dse_is_nchw_conv1_2_scheduled_channel_u6_m2_ld(void);
void dse_is_nchw_conv1_2_scheduled_channel_u7_m1_ld(void);
void dse_is_nchw_conv1_2_scheduled_channel_u7_m2_ld(void);
void dse_is_nchw_conv1_2_scheduled_channel_u8_m1_ld(void);
void dse_is_nchw_conv1_2_scheduled_channel_u8_m2_ld(void);
void dse_is_nchw_conv1_2_scheduled_channel_u9_m1_ld(void);
void dse_is_nchw_conv1_2_scheduled_channel_u10_m1_ld(void);
void dse_is_nchw_conv1_2_scheduled_channel_u11_m1_ld(void);
void dse_is_nchw_conv1_2_scheduled_channel_u12_m1_ld(void);
void dse_is_nchw_conv1_2_scheduled_channel_u13_m1_ld(void);
const dse_kernel_t dse_pluto_kernels[]={
{"is_nchw_conv1_2_scheduled_channel_u1_m8_ld",dse_is_nchw_conv1_2_scheduled_channel_u1_m8_ld,8,0,0,0,0,0,0,10000},
{"is_nchw_conv1_2_scheduled_channel_u2_m1_ld",dse_is_nchw_conv1_2_scheduled_channel_u2_m1_ld,1,0,0,0,0,0,0,10000},
{"is_nchw_conv1_2_scheduled_channel_u2_m2_ld",dse_is_nchw_conv1_2_scheduled_channel_u2_m2_ld,2,0,0,0,0,0,0,10000},
{"is_nchw_conv1_2_scheduled_channel_u2_m4_ld",dse_is_nchw_conv1_2_scheduled_channel_u2_m4_ld,4,0,0,0,0,0,0,10000},
{"is_nchw_conv1_2_scheduled_channel_u2_m8_ld",dse_is_nchw_conv1_2_scheduled_channel_u2_m8_ld,8,0,0,0,0,0,0,10000},
{"is_nchw_conv1_2_scheduled_channel_u3_m1_ld",dse_is_nchw_conv1_2_scheduled_channel_u3_m1_ld,1,0,0,0,0,0,0,10000},
{"is_nchw_conv1_2_scheduled_channel_u3_m2_ld",dse_is_nchw_conv1_2_scheduled_channel_u3_m2_ld,2,0,0,0,0,0,0,10000},
{"is_nchw_conv1_2_scheduled_channel_u3_m4_ld",dse_is_nchw_conv1_2_scheduled_channel_u3_m4_ld,4,0,0,0,0,0,0,10000},
{"is_nchw_conv1_2_scheduled_channel_u4_m1_ld",dse_is_nchw_conv1_2_scheduled_channel_u4_m1_ld,1,0,0,0,0,0,0,10000},
{"is_nchw_conv1_2_scheduled_channel_u4_m2_ld",dse_is_nchw_conv1_2_scheduled_channel_u4_m2_ld,2,0,0,0,0,0,0,10000},
{"is_nchw_conv1_2_scheduled_channel_u4_m4_ld",dse_is_nchw_conv1_2_scheduled_channel_u4_m4_ld,4,0,0,0,0,0,0,10000},
{"is_nchw_conv1_2_scheduled_channel_u5_m1_ld",dse_is_nchw_conv1_2_scheduled_channel_u5_m1_ld,1,0,0,0,0,0,0,10000},
{"is_nchw_conv1_2_scheduled_channel_u5_m2_ld",dse_is_nchw_conv1_2_scheduled_channel_u5_m2_ld,2,0,0,0,0,0,0,10000},
{"is_nchw_conv1_2_scheduled_channel_u6_m1_ld",dse_is_nchw_conv1_2_scheduled_channel_u6_m1_ld,1,0,0,0,0,0,0,10000},
{"is_nchw_conv1_2_scheduled_channel_u6_m2_ld",dse_is_nchw_conv1_2_scheduled_channel_u6_m2_ld,2,0,0,0,0,0,0,10000},
{"is_nchw_conv1_2_scheduled_channel_u7_m1_ld",dse_is_nchw_conv1_2_scheduled_channel_u7_m1_ld,1,0,0,0,0,0,0,10000},
{"is_nchw_conv1_2_scheduled_channel_u7_m2_ld",dse_is_nchw_conv1_2_scheduled_channel_u7_m2_ld,2,0,0,0,0,0,0,10000},
{"is_nchw_conv1_2_scheduled_channel_u8_m1_ld",dse_is_nchw_conv1_2_scheduled_channel_u8_m1_ld,1,0,0,0,0,0,0,10000},
{"is_nchw_conv1_2_scheduled_channel_u8_m2_ld",dse_is_nchw_conv1_2_scheduled_channel_u8_m2_ld,2,0,0,0,0,0,0,10000},
{"is_nchw_conv1_2_scheduled_channel_u9_m1_ld",dse_is_nchw_conv1_2_scheduled_channel_u9_m1_ld,1,0,0,0,0,0,0,10000},
{"is_nchw_conv1_2_scheduled_channel_u10_m1_ld",dse_is_nchw_conv1_2_scheduled_channel_u10_m1_ld,1,0,0,0,0,0,0,10000},
{"is_nchw_conv1_2_scheduled_channel_u11_m1_ld",dse_is_nchw_conv1_2_scheduled_channel_u11_m1_ld,1,0,0,0,0,0,0,10000},
{"is_nchw_conv1_2_scheduled_channel_u12_m1_ld",dse_is_nchw_conv1_2_scheduled_channel_u12_m1_ld,1,0,0,0,0,0,0,10000},
{"is_nchw_conv1_2_scheduled_channel_u13_m1_ld",dse_is_nchw_conv1_2_scheduled_channel_u13_m1_ld,1,0,0,0,0,0,0,10000},
};
const int dse_num_pluto_kernels=24;
const dse_kernel_t dse_gen_kernels[1]={{0}};
const int dse_num_gen_kernels=0;
