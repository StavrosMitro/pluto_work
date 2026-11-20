#include "dse.h"
void dse_is_nchw_conv2_2_preserved_full_u1_m1_ld(void);
void dse_is_nchw_conv2_2_preserved_full_u1_m2_ld(void);
void dse_is_nchw_conv2_2_preserved_full_u1_m4_ld(void);
void dse_is_nchw_conv2_2_preserved_full_u1_m8_ld(void);
void dse_is_nchw_conv2_2_preserved_full_u2_m1_ld(void);
void dse_is_nchw_conv2_2_preserved_full_u2_m1_sl(void);
void dse_is_nchw_conv2_2_preserved_full_u2_m2_ld(void);
void dse_is_nchw_conv2_2_preserved_full_u2_m2_sl(void);
void dse_is_nchw_conv2_2_preserved_full_u3_m1_ld(void);
void dse_is_nchw_conv2_2_preserved_full_u3_m1_sl(void);
void dse_is_nchw_conv2_2_preserved_channel_u1_m1_ld(void);
void dse_is_nchw_conv2_2_preserved_channel_u1_m2_ld(void);
void dse_is_nchw_conv2_2_preserved_channel_u1_m4_ld(void);
void dse_is_nchw_conv2_2_preserved_channel_u1_m8_ld(void);
void dse_is_nchw_conv2_2_preserved_channel_u2_m1_ld(void);
void dse_is_nchw_conv2_2_preserved_channel_u2_m1_sl(void);
void dse_is_nchw_conv2_2_preserved_channel_u2_m2_ld(void);
void dse_is_nchw_conv2_2_preserved_channel_u2_m2_sl(void);
void dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld(void);
void dse_is_nchw_conv2_2_preserved_channel_u3_m1_sl(void);
void dse_is_nchw_conv2_2_preserved_channel_u4_m1_ld(void);
void dse_is_nchw_conv2_2_preserved_channel_u4_m2_ld(void);
void dse_is_nchw_conv2_2_preserved_channel_u4_m4_ld(void);
void dse_is_nchw_conv2_2_preserved_channel_u4_m8_ld(void);
const dse_kernel_t dse_pluto_kernels[]={
{"is_nchw_conv2_2_preserved_full_u1_m1_ld",dse_is_nchw_conv2_2_preserved_full_u1_m1_ld,1,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_preserved_full_u1_m2_ld",dse_is_nchw_conv2_2_preserved_full_u1_m2_ld,2,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_preserved_full_u1_m4_ld",dse_is_nchw_conv2_2_preserved_full_u1_m4_ld,4,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_preserved_full_u1_m8_ld",dse_is_nchw_conv2_2_preserved_full_u1_m8_ld,8,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_preserved_full_u2_m1_ld",dse_is_nchw_conv2_2_preserved_full_u2_m1_ld,1,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_preserved_full_u2_m1_sl",dse_is_nchw_conv2_2_preserved_full_u2_m1_sl,1,0,0,0,0,0,1,10000},
{"is_nchw_conv2_2_preserved_full_u2_m2_ld",dse_is_nchw_conv2_2_preserved_full_u2_m2_ld,2,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_preserved_full_u2_m2_sl",dse_is_nchw_conv2_2_preserved_full_u2_m2_sl,2,0,0,0,0,0,1,10000},
{"is_nchw_conv2_2_preserved_full_u3_m1_ld",dse_is_nchw_conv2_2_preserved_full_u3_m1_ld,1,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_preserved_full_u3_m1_sl",dse_is_nchw_conv2_2_preserved_full_u3_m1_sl,1,0,0,0,0,0,1,10000},
{"is_nchw_conv2_2_preserved_channel_u1_m1_ld",dse_is_nchw_conv2_2_preserved_channel_u1_m1_ld,1,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_preserved_channel_u1_m2_ld",dse_is_nchw_conv2_2_preserved_channel_u1_m2_ld,2,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_preserved_channel_u1_m4_ld",dse_is_nchw_conv2_2_preserved_channel_u1_m4_ld,4,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_preserved_channel_u1_m8_ld",dse_is_nchw_conv2_2_preserved_channel_u1_m8_ld,8,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_preserved_channel_u2_m1_ld",dse_is_nchw_conv2_2_preserved_channel_u2_m1_ld,1,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_preserved_channel_u2_m1_sl",dse_is_nchw_conv2_2_preserved_channel_u2_m1_sl,1,0,0,0,0,0,1,10000},
{"is_nchw_conv2_2_preserved_channel_u2_m2_ld",dse_is_nchw_conv2_2_preserved_channel_u2_m2_ld,2,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_preserved_channel_u2_m2_sl",dse_is_nchw_conv2_2_preserved_channel_u2_m2_sl,2,0,0,0,0,0,1,10000},
{"is_nchw_conv2_2_preserved_channel_u3_m1_ld",dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld,1,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_preserved_channel_u3_m1_sl",dse_is_nchw_conv2_2_preserved_channel_u3_m1_sl,1,0,0,0,0,0,1,10000},
{"is_nchw_conv2_2_preserved_channel_u4_m1_ld",dse_is_nchw_conv2_2_preserved_channel_u4_m1_ld,1,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_preserved_channel_u4_m2_ld",dse_is_nchw_conv2_2_preserved_channel_u4_m2_ld,2,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_preserved_channel_u4_m4_ld",dse_is_nchw_conv2_2_preserved_channel_u4_m4_ld,4,0,0,0,0,0,0,10000},
{"is_nchw_conv2_2_preserved_channel_u4_m8_ld",dse_is_nchw_conv2_2_preserved_channel_u4_m8_ld,8,0,0,0,0,0,0,10000},
};
const int dse_num_pluto_kernels=24;
const dse_kernel_t dse_gen_kernels[1]={{0}};
const int dse_num_gen_kernels=0;
