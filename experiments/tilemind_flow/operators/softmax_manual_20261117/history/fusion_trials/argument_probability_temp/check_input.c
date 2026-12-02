
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#define cross_entropy_loss reference_ce
#include "/home/stavros/pluto_work/operators/minivggnet/softmax/scalar.c"
#undef cross_entropy_loss
#include "/home/stavros/pluto_work/operators/minivggnet/softmax/fusion_trials/argument_probability_temp/input.c"
static unsigned bits(float x){unsigned v;memcpy(&v,&x,4);return v;}
int main(void){
 float input[3200],expected[3200],actual[3200];int labels[32];
 int batches[]={1,2,3,32},classes[]={1,7,16,31,100};int cases=0,bad=0,inf_cases=0;
 for(int b=0;b<4;b++)for(int c=0;c<5;c++)for(int dataset=0;dataset<3;dataset++){
  int B=batches[b],C=classes[c];
  for(int p=0;p<B;p++){
   labels[p]=(p*17+3)%C;
   for(int i=0;i<C;i++){
    int k=p*C+i;
    input[k]=dataset==0?0.0f:dataset==1?(float)((p*17+i*7)%127-63)*0.0625f:(float)((p*19+i*11)%2001-1000);
    expected[k]=-17.0f;actual[k]=23.0f;
   }
  }
  float want=reference_ce(expected,input,labels,C,B);
  float got=cross_entropy_loss(actual,input,labels,C,B);
  if(isinf(want))inf_cases++;
  int fail=bits(got)!=bits(want);
  for(int k=0;k<B*C;k++)fail+=bits(actual[k])!=bits(expected[k]);
  if(fail){if(bad<4)printf("FAIL B=%d C=%d data=%d mismatch=%d loss=%08x expected=%08x\n",B,C,dataset,fail,bits(got),bits(want));bad++;}
  cases++;
 }
 printf("CHECK cases=%d failed=%d infinite_reference_loss_cases=%d\n",cases,bad,inf_cases);
 return bad!=0;
}
