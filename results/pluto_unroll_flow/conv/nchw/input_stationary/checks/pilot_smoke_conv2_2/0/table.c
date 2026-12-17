#include "dse.h"
void dse_is_nchw_conv2_2_preserved_probe_u1_m1_ld(void);
void dse_is_nchw_conv2_2_preserved_probe_u1_m8_ld(void);
void dse_is_nchw_conv2_2_scheduled_probe_u1_m1_ld(void);
void dse_is_nchw_conv2_2_scheduled_probe_u1_m8_ld(void);
void dse_is_nchw_conv2_2_preserved_channel_u1_m1_ld(void);
void dse_is_nchw_conv2_2_preserved_channel_u1_m8_ld(void);
void dse_is_nchw_conv2_2_preserved_full_u1_m1_ld(void);
void dse_is_nchw_conv2_2_preserved_full_u1_m8_ld(void);
void dse_is_nchw_conv2_2_scheduled_spatial_u1_m1_ld(void);
void dse_is_nchw_conv2_2_scheduled_spatial_u1_m8_ld(void);
void dse_is_nchw_conv2_2_scheduled_full_u1_m1_ld(void);
void dse_is_nchw_conv2_2_scheduled_full_u1_m8_ld(void);
const dse_kernel_t dse_pluto_kernels[]={
{"is_nchw_conv2_2_preserved_probe_u1_m1_ld",dse_is_nchw_conv2_2_preserved_probe_u1_m1_ld,1,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_preserved_probe_u1_m8_ld",dse_is_nchw_conv2_2_preserved_probe_u1_m8_ld,8,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_scheduled_probe_u1_m1_ld",dse_is_nchw_conv2_2_scheduled_probe_u1_m1_ld,1,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_scheduled_probe_u1_m8_ld",dse_is_nchw_conv2_2_scheduled_probe_u1_m8_ld,8,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_preserved_channel_u1_m1_ld",dse_is_nchw_conv2_2_preserved_channel_u1_m1_ld,1,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_preserved_channel_u1_m8_ld",dse_is_nchw_conv2_2_preserved_channel_u1_m8_ld,8,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_preserved_full_u1_m1_ld",dse_is_nchw_conv2_2_preserved_full_u1_m1_ld,1,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_preserved_full_u1_m8_ld",dse_is_nchw_conv2_2_preserved_full_u1_m8_ld,8,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_scheduled_spatial_u1_m1_ld",dse_is_nchw_conv2_2_scheduled_spatial_u1_m1_ld,1,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_scheduled_spatial_u1_m8_ld",dse_is_nchw_conv2_2_scheduled_spatial_u1_m8_ld,8,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_scheduled_full_u1_m1_ld",dse_is_nchw_conv2_2_scheduled_full_u1_m1_ld,1,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_scheduled_full_u1_m8_ld",dse_is_nchw_conv2_2_scheduled_full_u1_m8_ld,8,0,0,0,0,0,0,10000},
};
const int dse_num_pluto_kernels=12;
const dse_kernel_t dse_gen_kernels[1]={{0}};
const int dse_num_gen_kernels=0;
