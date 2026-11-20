#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include "/home/stavros/pluto_work/operators/minivggnet/register_sweep_20261117/softmax_original_backward/v512_m2/unroll_v3/host_model.c"
#ifndef RVV_EXECUTION
#include "/home/stavros/pluto_work/experiments/operators/softmax_original_20261117/reference.c"
#endif
static float ri[3200],ry[3200],rdy[3200],rdx[3200],rtotal[32];
static unsigned bits(float value){unsigned b;memcpy(&b,&value,4);return b;}
static void initialize(int data){
for(int n=0;n<32;n++)for(int i=0;i<100;i++){
int k=n*100+i;
rdy[k]=DY[n][i]=data==0?0.01f:data==1?(float)((n*17+i*7)%23-11)*0.03125f:(i==7?1.0f:0.0f);
rdx[k]=DX[n][i]=(float)((n*13+i*3)%31-15)*0.0625f;
}}
#ifndef RVV_EXECUTION
static void oracle(void){nonlinear_op op={0};op.input=ri;op.output=ry;op.d_input=rdx;op.d_output=rdy;op.units=100;op.batchsize=32;
softmax_op_backward(&op);
}
#endif
#ifdef RVV_EXECUTION
extern const unsigned char expected_data[];static size_t expected_offset;
#endif
int main(int argc,char **argv){int failed=0;
#ifndef RVV_EXECUTION
FILE *dump=argc>1?fopen(argv[1],"wb"):NULL;
#endif
for(int data=0;data<3;data++){initialize(data);
#ifndef RVV_EXECUTION
oracle();
#endif
kernel();int bad=0;float max_scaled=0.0f;
for(int k=0;k<3200;k++){float want;
#ifdef RVV_EXECUTION
memcpy(&want,expected_data+expected_offset,4);expected_offset+=4;
#else
want=rdx[k];if(dump)fwrite(&want,4,1,dump);
#endif
float got=((float*)DX)[k];float error=fabsf(got-want);float scaled=error/fmaxf(1.0f,fabsf(want));if(scaled>max_scaled)max_scaled=scaled;
if(bits(got)!=bits(want))bad++;
}
printf("CHECK data=%d bad=%d max_scaled_ppb=%d\n",data,bad,(int)(fminf(1.0f,max_scaled)*1.0e9f));failed+=bad;
}
#ifndef RVV_EXECUTION
if(dump)fclose(dump);
#endif
printf("OPERATORS %s\n",failed?"FAIL":"PASS");return failed?1:0;}
