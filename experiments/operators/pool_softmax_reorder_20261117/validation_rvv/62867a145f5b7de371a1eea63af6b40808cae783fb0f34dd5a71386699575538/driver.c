#include <printf.h>
#define printf printf_
#include <math.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include "source.h"
#define N 32
#define C 100
#define H 1
#define S 1
#define ELEMENTS 3200
#define OUTPUTS 3200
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

}
for(int n=0;n<N;n++){
labels[n]=(n*13+data*7)%C;
float maxv=-INFINITY,denom=0;
for(int i=0;i<C;i++){float v=data==0?0.0f:data==1?(float)((n*17+i*7)%127-63)*0.125f:(float)((i*31+n*7)%2001-1000);I[n][i]=ri[n*C+i]=v;if(v>maxv)maxv=v;}
for(int i=0;i<C;i++)denom+=expf(I[n][i]-maxv);
for(int i=0;i<C;i++){ry[n*C+i]=Y[n][i]=expf(I[n][i]-maxv)/denom;
DY[n][i]=rdy[n*C+i]=(float)((i*3+n*7)%17-8)*0.0625f;}
}
}
#ifndef RVV_EXECUTION
static void oracle(void){
for(int n=0;n<N;n++){
rmaximum[n]=ri[n*C];for(int i=1;i<C;i++)if(ri[n*C+i]>rmaximum[n])rmaximum[n]=ri[n*C+i];
rtotal[n]=0;for(int i=0;i<C;i++){re[n*C+i]=expf(ri[n*C+i]-rmaximum[n]);rtotal[n]+=re[n*C+i];}
for(int i=0;i<C;i++)ry[n*C+i]=re[n*C+i]/rtotal[n];}
}
#endif
#ifdef RVV_EXECUTION
extern const unsigned char expected_data[];
static size_t expected_offset;
#endif
extern const unsigned char input_data[];static size_t input_offset;
static void load_inputs(void){
memcpy(I,input_data+input_offset,sizeof(I));input_offset+=sizeof(I);
memcpy(Y,input_data+input_offset,sizeof(Y));input_offset+=sizeof(Y);
memcpy(E,input_data+input_offset,sizeof(E));input_offset+=sizeof(E);
memcpy(DY,input_data+input_offset,sizeof(DY));input_offset+=sizeof(DY);
memcpy(DX,input_data+input_offset,sizeof(DX));input_offset+=sizeof(DX);
memcpy(maximum,input_data+input_offset,sizeof(maximum));input_offset+=sizeof(maximum);
memcpy(total,input_data+input_offset,sizeof(total));input_offset+=sizeof(total);
memcpy(dot,input_data+input_offset,sizeof(dot));input_offset+=sizeof(dot);
memcpy(loss,input_data+input_offset,sizeof(loss));input_offset+=sizeof(loss);
memcpy(labels,input_data+input_offset,sizeof(labels));input_offset+=sizeof(labels);
}
int main(int argc,char **argv){int failures=0;
#ifndef RVV_EXECUTION
FILE *dump=argc>1?fopen(argv[1],"wb"):NULL;
FILE *inputs=argc>2?fopen(argv[2],"wb"):NULL;
#endif
for(int data=0;data<3;data++){load_inputs();
#ifndef RVV_EXECUTION
if(inputs)fwrite(I,1,sizeof(I),inputs);
if(inputs)fwrite(Y,1,sizeof(Y),inputs);
if(inputs)fwrite(E,1,sizeof(E),inputs);
if(inputs)fwrite(DY,1,sizeof(DY),inputs);
if(inputs)fwrite(DX,1,sizeof(DX),inputs);
if(inputs)fwrite(maximum,1,sizeof(maximum),inputs);
if(inputs)fwrite(total,1,sizeof(total),inputs);
if(inputs)fwrite(dot,1,sizeof(dot),inputs);
if(inputs)fwrite(loss,1,sizeof(loss),inputs);
if(inputs)fwrite(labels,1,sizeof(labels),inputs);
#endif

#ifndef RVV_EXECUTION
oracle();
#endif
kernel();int bad=0;float max_abs=0;
for(size_t k=0;k<3200;k++){size_t p=k;float want;
#ifdef RVV_EXECUTION
memcpy(&want,expected_data+expected_offset,4);expected_offset+=4;
#else
want=ry[k];if(dump)fwrite(&want,4,1,dump);
#endif
float got=((float*)Y)[p];float error=fabsf(got-want);if(error>max_abs)max_abs=error;
#ifdef APPROX_EXP
if(!isfinite(got)||error>2.0e-6f+2.0e-6f*fabsf(want))bad++;
#else
if(bits(got)!=bits(want))bad++;
#endif
}
for(size_t k=0;k<32;k++){size_t p=k;float want;
#ifdef RVV_EXECUTION
memcpy(&want,expected_data+expected_offset,4);expected_offset+=4;
#else
want=rmaximum[k];if(dump)fwrite(&want,4,1,dump);
#endif
float got=((float*)maximum)[p];float error=fabsf(got-want);if(error>max_abs)max_abs=error;
#ifdef APPROX_EXP
if(!isfinite(got)||error>2.0e-6f+2.0e-6f*fabsf(want))bad++;
#else
if(bits(got)!=bits(want))bad++;
#endif
}
for(size_t k=0;k<32;k++){size_t p=k;float want;
#ifdef RVV_EXECUTION
memcpy(&want,expected_data+expected_offset,4);expected_offset+=4;
#else
want=rtotal[k];if(dump)fwrite(&want,4,1,dump);
#endif
float got=((float*)total)[p];float error=fabsf(got-want);if(error>max_abs)max_abs=error;
#ifdef APPROX_EXP
if(!isfinite(got)||error>2.0e-6f+2.0e-6f*fabsf(want))bad++;
#else
if(bits(got)!=bits(want))bad++;
#endif
}
for(size_t k=0;k<3200;k++){size_t p=k;float want;
#ifdef RVV_EXECUTION
memcpy(&want,expected_data+expected_offset,4);expected_offset+=4;
#else
want=re[k];if(dump)fwrite(&want,4,1,dump);
#endif
float got=((float*)E)[p];float error=fabsf(got-want);if(error>max_abs)max_abs=error;
#ifdef APPROX_EXP
if(!isfinite(got)||error>2.0e-6f+2.0e-6f*fabsf(want))bad++;
#else
if(bits(got)!=bits(want))bad++;
#endif
}
printf("CHECK data=%d bad=%d max_abs_ppb=%d\n",data,bad,(int)(max_abs*1e9f));failures+=bad;
}
#ifndef RVV_EXECUTION
if(dump)fclose(dump);
if(inputs)fclose(inputs);
#endif
printf("OPERATORS %s\n",failures?"FAIL":"PASS");return failures?1:0;}
