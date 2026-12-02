#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include <math.h>

static float cross_entropy_loss(float *delta_preds, const float *preds,
                                const int *labels, int units, int BATCH_SIZE)
{
    float ce_loss = 0.0f;
    const float inv_batch = 1.0f / (float)BATCH_SIZE;

  int t1, t2;
 register int lbv, ubv;
ce_loss += (-logf(expf(preds[labels[0]] - max_val) / esum));;
for (t1=0;t1<=floord(units-1,32);t1++) {
  for (t2=32*t1;t2<=min(32*t1+31,units-1);t2++) {
    delta_preds[t2] = ((softmax_i - (((t2) == labels[0]) ? 1.0f : 0.0f)) * inv_batch);;
  }
}
    return ce_loss / BATCH_SIZE;
}
