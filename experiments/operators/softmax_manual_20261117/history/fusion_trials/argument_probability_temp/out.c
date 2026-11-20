#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include <math.h>
static void sample(float *delta, const float *preds, int label, int units, float inv_batch, float *sum, float *lossbuf, float *probtmp){
float max_val=preds[0];
for(int j=1;j<units;j++)if(preds[j]>max_val)max_val=preds[j];
sum[0]=0.0f;
  int t1, t2, t3, t4;
 register int lbv, ubv;
for (t3=0;t3<=units-1;t3++) {
  sum[0] += expf(preds[t3] - max_val);;
}
for (t3=0;t3<=units-1;t3++) {
  probtmp[0] = (expf(preds[t3] - max_val) / sum[0]);;
  delta[t3] = ((probtmp[0] - ((t3 == label ? 1 : 0) ? 1.0f : 0.0f)) * inv_batch);;
}
lossbuf[0] = (-logf(expf(preds[label] - max_val) / sum[0]));;
}
static float cross_entropy_loss(float *delta_preds,const float *preds,const int *labels,int units,int BATCH_SIZE){
float ce_loss=0.0f;const float inv_batch=1.0f/(float)BATCH_SIZE;float sum[1],lossbuf[2],probtmp[1],maximum[1];
for(int p=0;p<BATCH_SIZE;p++){sample(delta_preds+p*units,preds+p*units,labels[p],units,inv_batch,sum,lossbuf,probtmp);ce_loss+=lossbuf[0];}
return ce_loss/BATCH_SIZE;
}
