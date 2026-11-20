#include <stddef.h>
float input[32][4096];
float d_output[32][512];
float d_weights[4096][512];
void initialize_data(int data){for(int n=0;n<32;n++)for(int k=0;k<4096;k++)input[n][k]=(float)((n*7+k*3+data*5)%11-5);
for(int n=0;n<32;n++)for(int p=0;p<512;p++)d_output[n][p]=(float)((n*5+p*3+data*7)%13-6);}
#ifndef NATIVE_REFERENCE
#include "kernel.c"
#endif
void kernel(void){
#ifdef NATIVE_REFERENCE
for(int k=0;k<4096;k++)for(int p=0;p<512;p++){float sum=0;for(int n=0;n<32;n++)sum+=input[n][k]*d_output[n][p];d_weights[k][p]=sum;}
#else
untiled_fc_operation();
#endif
}
float observe(size_t i){return ((float*)d_weights)[i];}

#include "e2e_helpers.h"
void fc1_dW_in(const float *x, const float *dz) { e2e_copy(&input[0][0], x, sizeof input / 4); e2e_copy(&d_output[0][0], dz, sizeof d_output / 4); }
void fc1_dW_run(void) { kernel(); }
float *fc1_dW_out(void) { return &d_weights[0][0]; }
