#include <math.h>
static void sample(float *restrict delta, const float *restrict preds, int label, int units, float inv_batch, float *restrict sum, float *restrict lossbuf){
float max_val=preds[0];
for(int j=1;j<units;j++)if(preds[j]>max_val)max_val=preds[j];
sum[0]=0.0f;
#pragma scop
for(int i=0;i<units;i++)sum[0]+=expf(preds[i]-max_val);
lossbuf[0]=-logf(expf(preds[label]-max_val)/sum[0]);
for(int i=0;i<units;i++){
delta[i]=(expf(preds[i]-max_val)/sum[0]-(i==label?1.0f:0.0f))*inv_batch;
}
#pragma endscop
}
static float cross_entropy_loss(float *delta_preds,const float *preds,const int *labels,int units,int BATCH_SIZE){
float ce_loss=0.0f;const float inv_batch=1.0f/(float)BATCH_SIZE;float sum[1],lossbuf[2],probtmp[1],maximum[1];
for(int p=0;p<BATCH_SIZE;p++){sample(delta_preds+p*units,preds+p*units,labels[p],units,inv_batch,sum,lossbuf);ce_loss+=lossbuf[0];}
return ce_loss/BATCH_SIZE;
}
