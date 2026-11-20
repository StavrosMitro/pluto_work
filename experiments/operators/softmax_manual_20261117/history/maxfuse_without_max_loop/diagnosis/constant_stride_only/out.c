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

  int t1, t2, t3, t4;
 register int lbv, ubv;
if (BATCH_SIZE >= 1) {
  for (t1=0;t1<=floord(BATCH_SIZE-1,32);t1++) {
    for (t2=0;t2<=min(min(min(min(floord(71582788250*BATCH_SIZE+357913941*units+768614264105948518,22906492240),floord(2147483647*units+4611686016279904256,68719476768)),floord(6871947827200*t1-214748054900*BATCH_SIZE+3147*units+4611686233175591556,68719478272)),floord(6871947670400*t1+2147483647*units+4611686016279904256,137438854272)),floord(214748364700*BATCH_SIZE+2147483647*units+4611685801531539556,137438953472));t2++) {
      if ((BATCH_SIZE >= 2) && (t1 == 0) && (t2 == 0) && (units >= 1)) {
        ce_loss += (-logf(expf(preds[labels[0] + 100 * 0] - max_val) / esum));;
        delta_preds[100 * 0 + 0] = ((softmax_i - (((0) == labels[0]) ? 1.0f : 0.0f)) * inv_batch);;
        for (t4=1;t4<=min(31,BATCH_SIZE-1);t4++) {
          ce_loss += (-logf(expf(preds[labels[t4] + 100 * t4] - max_val) / esum));;
        }
      }
      if ((BATCH_SIZE == 1) && (t1 == 0) && (t2 == 0) && (units >= 1)) {
        ce_loss += (-logf(expf(preds[labels[0] + 100 * 0] - max_val) / esum));;
        delta_preds[100 * 0 + 0] = ((softmax_i - (((0) == labels[0]) ? 1.0f : 0.0f)) * inv_batch);;
      }
      if ((t2 == 0) && (units <= 0)) {
        for (t4=32*t1;t4<=min(BATCH_SIZE-1,32*t1+31);t4++) {
          ce_loss += (-logf(expf(preds[labels[t4] + 100 * t4] - max_val) / esum));;
        }
      }
      if ((t1 >= 1) && (t2 == 0) && (units >= 1)) {
        for (t4=32*t1;t4<=min(BATCH_SIZE-1,32*t1+31);t4++) {
          ce_loss += (-logf(expf(preds[labels[t4] + 100 * t4] - max_val) / esum));;
        }
      }
      if (units >= 1) {
        for (t3=max(max(1,3200*t1),32*t2);t3<=min(min(32*t2+31,100*BATCH_SIZE+units-101),3200*t1+units+3099);t3++) {
          for (t4=max(ceild(t3-units+1,100),32*t1);t4<=min(min(floord(t3,100),BATCH_SIZE-1),32*t1+31);t4++) {
            delta_preds[100 * t4 + (t3-100*t4)] = ((softmax_i - ((((t3-100*t4)) == labels[t4]) ? 1.0f : 0.0f)) * inv_batch);;
          }
        }
      }
    }
  }
}
    return ce_loss / BATCH_SIZE;
}
