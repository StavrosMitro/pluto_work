#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdio.h>
void mp_pool2_nhwc_to_nchw_backward_batch32_reference(const float*,const int*,float*);void mp_pool2_nhwc_to_nchw_backward_batch32(const float*,const int*,float*);
int main(void){float *g=malloc(NO*4),*a=malloc(NI*4),*b=malloc(NI*4);int *ix=malloc(NO*4);for(int data=0;data<8;data++){for(int i=0;i<NO;i++){uint32_t bits=data==1?0x80000000u:data==2?0x7fc12345u:data==3?0x7f800000u:0x3f800000u+(i%255)*1024;memcpy(g+i,&bits,4);ix[i]=(i+data)%6-1;}memset(a,0x55,NI*4);memset(b,0xaa,NI*4);mp_pool2_nhwc_to_nchw_backward_batch32_reference(g,ix,a);mp_pool2_nhwc_to_nchw_backward_batch32(g,ix,b);if(memcmp(a,b,NI*4)){printf("FAIL %d\n",data);return 1;}}puts("PASS 8 datasets");return 0;}