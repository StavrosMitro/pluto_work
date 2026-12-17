#include "dse.h"
void dse_is_nchw_conv2_2_scheduled_channel_u30_m4_ld(void);
void dse_is_nchw_conv2_2_scheduled_channel_u30_m8_ld(void);
void dse_is_nchw_conv2_2_scheduled_channel_u31_m1_ld(void);
void dse_is_nchw_conv2_2_scheduled_channel_u31_m2_ld(void);
void dse_is_nchw_conv2_2_scheduled_channel_u31_m4_ld(void);
void dse_is_nchw_conv2_2_scheduled_channel_u31_m8_ld(void);
void dse_is_nchw_conv2_2_scheduled_channel_u32_m1_ld(void);
void dse_is_nchw_conv2_2_scheduled_channel_u32_m2_ld(void);
void dse_is_nchw_conv2_2_scheduled_channel_u32_m4_ld(void);
void dse_is_nchw_conv2_2_scheduled_channel_u32_m8_ld(void);
void dse_is_nchw_conv2_2_scheduled_spatial_u2_m1_ld(void);
void dse_is_nchw_conv2_2_scheduled_spatial_u2_m2_ld(void);
void dse_is_nchw_conv2_2_scheduled_spatial_u2_m4_ld(void);
void dse_is_nchw_conv2_2_scheduled_spatial_u3_m1_ld(void);
void dse_is_nchw_conv2_2_scheduled_spatial_u3_m2_ld(void);
void dse_is_nchw_conv2_2_scheduled_spatial_u4_m1_ld(void);
void dse_is_nchw_conv2_2_scheduled_spatial_u5_m1_ld(void);
void dse_is_nchw_conv2_2_scheduled_spatial_u16_m1_ld(void);
void dse_is_nchw_conv2_2_scheduled_spatial_u16_m2_ld(void);
void dse_is_nchw_conv2_2_scheduled_spatial_u16_m4_ld(void);
void dse_is_nchw_conv2_2_scheduled_spatial_u16_m8_ld(void);
void dse_is_nchw_conv2_2_scheduled_probe_u1_m1_ld(void);
void dse_is_nchw_conv2_2_scheduled_probe_u1_m2_ld(void);
void dse_is_nchw_conv2_2_scheduled_probe_u1_m4_ld(void);
const dse_kernel_t dse_pluto_kernels[]={
{"is_nchw_conv2_2_scheduled_channel_u30_m4_ld",dse_is_nchw_conv2_2_scheduled_channel_u30_m4_ld,4,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_scheduled_channel_u30_m8_ld",dse_is_nchw_conv2_2_scheduled_channel_u30_m8_ld,8,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_scheduled_channel_u31_m1_ld",dse_is_nchw_conv2_2_scheduled_channel_u31_m1_ld,1,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_scheduled_channel_u31_m2_ld",dse_is_nchw_conv2_2_scheduled_channel_u31_m2_ld,2,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_scheduled_channel_u31_m4_ld",dse_is_nchw_conv2_2_scheduled_channel_u31_m4_ld,4,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_scheduled_channel_u31_m8_ld",dse_is_nchw_conv2_2_scheduled_channel_u31_m8_ld,8,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_scheduled_channel_u32_m1_ld",dse_is_nchw_conv2_2_scheduled_channel_u32_m1_ld,1,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_scheduled_channel_u32_m2_ld",dse_is_nchw_conv2_2_scheduled_channel_u32_m2_ld,2,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_scheduled_channel_u32_m4_ld",dse_is_nchw_conv2_2_scheduled_channel_u32_m4_ld,4,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_scheduled_channel_u32_m8_ld",dse_is_nchw_conv2_2_scheduled_channel_u32_m8_ld,8,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_scheduled_spatial_u2_m1_ld",dse_is_nchw_conv2_2_scheduled_spatial_u2_m1_ld,1,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_scheduled_spatial_u2_m2_ld",dse_is_nchw_conv2_2_scheduled_spatial_u2_m2_ld,2,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_scheduled_spatial_u2_m4_ld",dse_is_nchw_conv2_2_scheduled_spatial_u2_m4_ld,4,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_scheduled_spatial_u3_m1_ld",dse_is_nchw_conv2_2_scheduled_spatial_u3_m1_ld,1,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_scheduled_spatial_u3_m2_ld",dse_is_nchw_conv2_2_scheduled_spatial_u3_m2_ld,2,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_scheduled_spatial_u4_m1_ld",dse_is_nchw_conv2_2_scheduled_spatial_u4_m1_ld,1,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_scheduled_spatial_u5_m1_ld",dse_is_nchw_conv2_2_scheduled_spatial_u5_m1_ld,1,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_scheduled_spatial_u16_m1_ld",dse_is_nchw_conv2_2_scheduled_spatial_u16_m1_ld,1,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_scheduled_spatial_u16_m2_ld",dse_is_nchw_conv2_2_scheduled_spatial_u16_m2_ld,2,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_scheduled_spatial_u16_m4_ld",dse_is_nchw_conv2_2_scheduled_spatial_u16_m4_ld,4,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_scheduled_spatial_u16_m8_ld",dse_is_nchw_conv2_2_scheduled_spatial_u16_m8_ld,8,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_scheduled_probe_u1_m1_ld",dse_is_nchw_conv2_2_scheduled_probe_u1_m1_ld,1,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_scheduled_probe_u1_m2_ld",dse_is_nchw_conv2_2_scheduled_probe_u1_m2_ld,2,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_scheduled_probe_u1_m4_ld",dse_is_nchw_conv2_2_scheduled_probe_u1_m4_ld,4,0,0,0,0,0,0,10000},
};
const int dse_num_pluto_kernels=24;
const dse_kernel_t dse_gen_kernels[1]={{0}};
const int dse_num_gen_kernels=0;
