#include <stdio.h>
#include <math.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include "/home/stavros/pluto_work/operators/minivggnet/register_sweep_20261117/bn1_NHWC_inference/v512_m1/unroll_c3_v2_y3/host_model.c"
#ifndef RVV_EXECUTION
#define ARA_LINUX 1
#define printf_ printf
#include "/home/stavros/pluto_work/experiments/operators/vggnet_20261116/reference/batchnorm_layer.c"
#endif
#define N 32
#define C 32
#define H 32
#define S 1024
#define ELEMENTS 1048576
#define OUTPUTS 1048576
static float ri[ELEMENTS],ry[ELEMENTS],rxn[ELEMENTS],rdy[ELEMENTS],rdx[ELEMENTS],rdxn[ELEMENTS];
static float rg[C],rb[C],rm[C],rv[C],rrm[C],rrv[C],rdg[C],rdb[C],rs1[C],rs2[C];
static float re[ELEMENTS],rmaximum[N],rtotal[N],rdot[N],rloss[N];
static size_t physical(int n,int c,int z,int spatial){
return (size_t)n*spatial*C+(size_t)z*C+c;}
static uint32_t bits(float x){uint32_t b;memcpy(&b,&x,4);return b;}
static void initialize(int data){
for(int n=0;n<N;n++)for(int c=0;c<C;c++)for(int z=0;z<S;z++){
size_t k=((size_t)n*C+c)*S+z, p=physical(n,c,z,S);
float value=data==0?(float)(c%7-3)*0.25f:data==1?(float)((n*17+c*11+z*7)%127-63)*0.03125f:1000.0f+(float)((n+c+z)%7-3)*0.0625f;
ri[k]=((float*)I)[p]=value;
rdx[k]=((float*)DX)[p]=(float)((int)(k%7)-3)*0.0625f;
rdy[k]=((float*)DY)[p]=(float)((int)(k%17)-8)*0.0625f;
rxn[k]=((float*)Xnorm)[p]=(float)((int)(k%23)-11)*0.125f;
}
for(int c=0;c<C;c++){
rg[c]=bn_gamma[c]=(float)(c%7-3)*0.25f;rb[c]=bn_beta[c]=(float)(c%5-2)*0.125f;
rm[c]=bn_mean[c]=-0.25f;rv[c]=bn_var[c]=0.5f+(float)(c%13)*0.0625f;
rrm[c]=running_mean[c]=(float)(c%11-5)*0.25f;rrv[c]=running_var[c]=1.0f+(float)(c%7)*0.125f;
rdg[c]=DG[c]=77.0f;rdb[c]=DB[c]=-77.0f;S1[c]=S2[c]=17.0f;
}
for(size_t k=0;k<ELEMENTS;k++)((float*)Y)[k]=ry[k]=9.0f;
}
#ifndef RVV_EXECUTION
static void oracle(void){
batch_norm_op op={0};
op.input=ri;op.output=ry;op.d_input=rdx;op.d_output=rdy;op.x_norm=rxn;
op.gamma=rg;op.beta=rb;op.avg=rm;op.var=rv;op.running_mean=rrm;op.running_var=rrv;
op.d_gamma=rdg;op.d_beta=rdb;op.channels=C;op.spatial_size=S;op.units=C*S;op.batchsize=N;op.is_training=0;
bn_workspace ws={rdxn,ELEMENTS,rs1,rs2,C};batch_norm_bind_workspace(&ws);
batch_norm_op_forward(&op);}
#endif
#ifdef RVV_EXECUTION
extern const unsigned char expected_data[];
static size_t expected_offset;
#endif
int main(int argc,char **argv){int failures=0;
#ifndef RVV_EXECUTION
FILE *dump=argc>1?fopen(argv[1],"wb"):NULL;
FILE *inputs=argc>2?fopen(argv[2],"wb"):NULL;
#endif
for(int data=0;data<3;data++){initialize(data);

#ifndef RVV_EXECUTION
oracle();
#endif
kernel();int bad=0;float max_abs=0;
for(size_t k=0;k<1048576;k++){size_t p=physical((int)(k/(32*1024)),(int)((k/1024)%32),(int)(k%1024),1024);float want;
#ifdef RVV_EXECUTION
memcpy(&want,expected_data+expected_offset,4);expected_offset+=4;
#else
want=ry[k];if(dump)fwrite(&want,4,1,dump);
#endif
float got=((float*)Y)[p];float error=fabsf(got-want);if(error>max_abs)max_abs=error;
if(bits(got)!=bits(want))bad++;
}
for(size_t k=0;k<1048576;k++){size_t p=physical((int)(k/(32*1024)),(int)((k/1024)%32),(int)(k%1024),1024);float want;
#ifdef RVV_EXECUTION
memcpy(&want,expected_data+expected_offset,4);expected_offset+=4;
#else
want=rxn[k];if(dump)fwrite(&want,4,1,dump);
#endif
float got=((float*)Xnorm)[p];float error=fabsf(got-want);if(error>max_abs)max_abs=error;
if(bits(got)!=bits(want))bad++;
}
for(size_t k=0;k<32;k++){size_t p=k;float want;
#ifdef RVV_EXECUTION
memcpy(&want,expected_data+expected_offset,4);expected_offset+=4;
#else
want=rm[k];if(dump)fwrite(&want,4,1,dump);
#endif
float got=((float*)bn_mean)[p];float error=fabsf(got-want);if(error>max_abs)max_abs=error;
if(bits(got)!=bits(want))bad++;
}
for(size_t k=0;k<32;k++){size_t p=k;float want;
#ifdef RVV_EXECUTION
memcpy(&want,expected_data+expected_offset,4);expected_offset+=4;
#else
want=rv[k];if(dump)fwrite(&want,4,1,dump);
#endif
float got=((float*)bn_var)[p];float error=fabsf(got-want);if(error>max_abs)max_abs=error;
if(bits(got)!=bits(want))bad++;
}
for(size_t k=0;k<32;k++){size_t p=k;float want;
#ifdef RVV_EXECUTION
memcpy(&want,expected_data+expected_offset,4);expected_offset+=4;
#else
want=rrm[k];if(dump)fwrite(&want,4,1,dump);
#endif
float got=((float*)running_mean)[p];float error=fabsf(got-want);if(error>max_abs)max_abs=error;
if(bits(got)!=bits(want))bad++;
}
for(size_t k=0;k<32;k++){size_t p=k;float want;
#ifdef RVV_EXECUTION
memcpy(&want,expected_data+expected_offset,4);expected_offset+=4;
#else
want=rrv[k];if(dump)fwrite(&want,4,1,dump);
#endif
float got=((float*)running_var)[p];float error=fabsf(got-want);if(error>max_abs)max_abs=error;
if(bits(got)!=bits(want))bad++;
}
printf("CHECK data=%d bad=%d max_abs_ppb=%d\n",data,bad,(int)(max_abs*1e9f));failures+=bad;
}
#ifndef RVV_EXECUTION
if(dump)fclose(dump);
if(inputs)fclose(inputs);
#endif
printf("OPERATORS %s\n",failures?"FAIL":"PASS");return failures?1:0;}
