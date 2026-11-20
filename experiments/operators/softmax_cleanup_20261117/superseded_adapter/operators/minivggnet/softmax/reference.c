#include <math.h>
float cross_entropy_loss(float *delta, float *prob, const float *logits,
                         const int *labels, int units, int batch){
 float loss=0.0f; const float inv_batch=1.0f/(float)batch;
 for(int p=0;p<batch;p++){
  const float *x=logits+p*units; float *y=prob+p*units;
  float maximum=x[0];
  for(int i=1;i<units;i++)if(x[i]>maximum)maximum=x[i];
  float total=0.0f;
  for(int i=0;i<units;i++){y[i]=expf(x[i]-maximum);total+=y[i];}
  const float inverse=1.0f/total;
  loss+=logf(total)+(maximum-x[labels[p]]);
  for(int i=0;i<units;i++){
   y[i]*=inverse;
   delta[p*units+i]=(y[i]-(i==labels[p]?1.0f:0.0f))*inv_batch;
  }
 }
 return loss*inv_batch;
}
