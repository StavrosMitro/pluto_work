#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include <math.h>

static void update_tensor(float *restrict w, float *restrict v, const float *restrict dw,
                          int count, float decay, float lr)
{
  int t1, t2, t3, t4;
 register int lbv, ubv;
if (count >= 1) {
  for (t1=0;t1<=floord(count-1,32);t1++) {
    lbv=32*t1;
    ubv=min(count-1,32*t1+31);
#pragma ivdep
#pragma vector always
    for (t2=lbv;t2<=ubv;t2++) {
      v[t2] = fmaf(-lr, fmaf(decay, w[t2], dw[t2]), 0.9f * v[t2]);;
      v[t2] = ((v[t2] > 1.0f) ? 1.0f : ((v[t2] < (-1.0f)) ? (-1.0f) : v[t2]));;
      w[t2] += v[t2];;
    }
  }
}
}

void update_fc1(float weights[restrict 2097152],
                    float v_weights[restrict 2097152],
                    const float d_weights[restrict 2097152],
                    float bias[restrict 512],
                    float v_bias[restrict 512],
                    const float d_bias[restrict 512],
                    float lr)
{
    update_tensor(weights, v_weights, d_weights, 2097152, 5e-4f, lr);
    update_tensor(bias, v_bias, d_bias, 512, 0.0f, lr);
}
