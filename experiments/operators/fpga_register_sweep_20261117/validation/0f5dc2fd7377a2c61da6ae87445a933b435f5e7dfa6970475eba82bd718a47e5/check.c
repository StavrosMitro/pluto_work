#include <stdio.h>
#include <math.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include "/home/stavros/pluto_work/operators/minivggnet/register_sweep_20261117/pool1_NHWC_backward/v1024_m1/unroll_n3/host_model.c"
#ifndef RVV_EXECUTION
#define ARA_LINUX 1
#define printf_ printf
#include "/home/stavros/pluto_work/experiments/operators/vggnet_20261116/reference/maxpooling_layer.c"
#endif
#define N 32
#define C 32
#define H 32
#define S 1024
#define ELEMENTS 1048576
#define OUTPUTS 262144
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


}
for(int n=0;n<N;n++)for(int c=0;c<C;c++)for(int z=0;z<S;z++){
size_t k=((size_t)n*C+c)*S+z,p=physical(n,c,z,S);
ri[k]=((float*)I)[p]=data==0?2.0f:data==1?(float)((n*13+c*7+z*5)%19-9): -2000000.0f;
}
for(int n=0;n<N;n++)for(int c=0;c<C;c++)for(int z=0;z<S/4;z++){
size_t k=((size_t)n*C+c)*(S/4)+z,p=physical(n,c,z,S/4);
rdy[k]=((float*)DY)[p]=(float)((int)(k%11)-5)*0.125f;
}
}
#ifndef RVV_EXECUTION
static void oracle(void){
max_pooling_op op={0};op.input=ri;op.output=ry;op.d_input=rdx;op.d_output=rdy;
op.channels=C;op.kernel_size=2;op.stride=2;op.in_w=op.in_h=H;op.out_w=op.out_h=H/2;
op.in_units=C*S;op.out_units=C*S/4;op.batchsize=N;
max_pooling_op_backward(&op);}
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
want=rdx[k];if(dump)fwrite(&want,4,1,dump);
#endif
float got=((float*)DX)[p];float error=fabsf(got-want);if(error>max_abs)max_abs=error;
if(bits(got)!=bits(want))bad++;
}
printf("CHECK data=%d bad=%d max_abs_ppb=%d\n",data,bad,(int)(max_abs*1e9f));failures+=bad;
}
#ifndef RVV_EXECUTION
if(dump)fclose(dump);
if(inputs)fclose(inputs);
#endif
printf("OPERATORS %s\n",failures?"FAIL":"PASS");return failures?1:0;}
