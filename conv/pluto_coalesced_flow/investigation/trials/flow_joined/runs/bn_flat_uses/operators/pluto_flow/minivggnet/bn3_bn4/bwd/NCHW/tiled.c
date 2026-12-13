#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include <math.h>

#define N 32
#define C 64
#define S 256
#define M (N * S)

void kernel(const float d_output[restrict (M*C)], const float x_norm[restrict (M*C)],
            const float gamma[restrict C], const float variance[restrict C],
            float dxnorm[restrict (M*C)], float d_gamma[restrict C], float d_beta[restrict C],
            float S1[restrict C], float S2[restrict C], float d_input[restrict (M*C)],
            float inv[restrict C])
{
  int t1, t2, t3, t4;
 register int lbv, ubv;
for (t1=0;t1<=62;t1++) {
  inv[t1] = (1.0f / sqrtf(variance[t1] + 1.0e-5f));;
  dxnorm[-(63 * (0 % 256)) + 256 * t1 + 64 * 0] = (d_output[-(63 * (0 % 256)) + 256 * t1 + 64 * 0] * gamma[t1]);;
  S2[t1] = 0.0f;;
  S2[t1] += (dxnorm[-(63 * (0 % 256)) + 256 * t1 + 64 * 0] * x_norm[-(63 * (0 % 256)) + 256 * t1 + 64 * 0]);;
  S1[t1] = 0.0f;;
  S1[t1] += dxnorm[-(63 * (0 % 256)) + 256 * t1 + 64 * 0];;
  d_beta[t1] = 0.0f;;
  d_beta[t1] += d_output[-(63 * (0 % 256)) + 256 * t1 + 64 * 0];;
  d_gamma[t1] = 0.0f;;
  d_gamma[t1] += (x_norm[-(63 * (0 % 256)) + 256 * t1 + 64 * 0] * d_output[-(63 * (0 % 256)) + 256 * t1 + 64 * 0]);;
  for (t2=1;t2<=8191;t2++) {
    dxnorm[-(63 * (t2 % 256)) + 256 * t1 + 64 * t2] = (d_output[-(63 * (t2 % 256)) + 256 * t1 + 64 * t2] * gamma[t1]);;
    S2[t1] += (dxnorm[-(63 * (t2 % 256)) + 256 * t1 + 64 * t2] * x_norm[-(63 * (t2 % 256)) + 256 * t1 + 64 * t2]);;
    S1[t1] += dxnorm[-(63 * (t2 % 256)) + 256 * t1 + 64 * t2];;
    d_beta[t1] += d_output[-(63 * (t2 % 256)) + 256 * t1 + 64 * t2];;
    d_gamma[t1] += (x_norm[-(63 * (t2 % 256)) + 256 * t1 + 64 * t2] * d_output[-(63 * (t2 % 256)) + 256 * t1 + 64 * t2]);;
  }
}
inv[63] = (1.0f / sqrtf(variance[63] + 1.0e-5f));;
dxnorm[-(63 * (0 % 256)) + 256 * 63 + 64 * 0] = (d_output[-(63 * (0 % 256)) + 256 * 63 + 64 * 0] * gamma[63]);;
S2[63] = 0.0f;;
S2[63] += (dxnorm[-(63 * (0 % 256)) + 256 * 63 + 64 * 0] * x_norm[-(63 * (0 % 256)) + 256 * 63 + 64 * 0]);;
S1[63] = 0.0f;;
S1[63] += dxnorm[-(63 * (0 % 256)) + 256 * 63 + 64 * 0];;
d_beta[63] = 0.0f;;
d_beta[63] += d_output[-(63 * (0 % 256)) + 256 * 63 + 64 * 0];;
d_gamma[63] = 0.0f;;
d_gamma[63] += (x_norm[-(63 * (0 % 256)) + 256 * 63 + 64 * 0] * d_output[-(63 * (0 % 256)) + 256 * 63 + 64 * 0]);;
for (t2=1;t2<=502;t2++) {
  dxnorm[-(63 * (t2 % 256)) + 256 * 63 + 64 * t2] = (d_output[-(63 * (t2 % 256)) + 256 * 63 + 64 * t2] * gamma[63]);;
  S2[63] += (dxnorm[-(63 * (t2 % 256)) + 256 * 63 + 64 * t2] * x_norm[-(63 * (t2 % 256)) + 256 * 63 + 64 * t2]);;
  S1[63] += dxnorm[-(63 * (t2 % 256)) + 256 * 63 + 64 * t2];;
  d_beta[63] += d_output[-(63 * (t2 % 256)) + 256 * 63 + 64 * t2];;
  d_gamma[63] += (x_norm[-(63 * (t2 % 256)) + 256 * 63 + 64 * t2] * d_output[-(63 * (t2 % 256)) + 256 * 63 + 64 * t2]);;
}
for (t2=503;t2<=8191;t2++) {
  dxnorm[-(63 * (t2 % 256)) + 256 * 63 + 64 * t2] = (d_output[-(63 * (t2 % 256)) + 256 * 63 + 64 * t2] * gamma[63]);;
  d_input[-(63 * ((t2-503) % 256)) + 256 * 0 + 64 * (t2-503)] = (inv[0] * (dxnorm[-(63 * ((t2-503) % 256)) + 256 * 0 + 64 * (t2-503)] - ((S1[0] + (x_norm[-(63 * ((t2-503) % 256)) + 256 * 0 + 64 * (t2-503)] * S2[0])) * (1.0f / (32 * 256)))));;
  S2[63] += (dxnorm[-(63 * (t2 % 256)) + 256 * 63 + 64 * t2] * x_norm[-(63 * (t2 % 256)) + 256 * 63 + 64 * t2]);;
  S1[63] += dxnorm[-(63 * (t2 % 256)) + 256 * 63 + 64 * t2];;
  d_beta[63] += d_output[-(63 * (t2 % 256)) + 256 * 63 + 64 * t2];;
  d_gamma[63] += (x_norm[-(63 * (t2 % 256)) + 256 * 63 + 64 * t2] * d_output[-(63 * (t2 % 256)) + 256 * 63 + 64 * t2]);;
}
for (t2=8192;t2<=8694;t2++) {
  d_input[-(63 * ((t2-503) % 256)) + 256 * 0 + 64 * (t2-503)] = (inv[0] * (dxnorm[-(63 * ((t2-503) % 256)) + 256 * 0 + 64 * (t2-503)] - ((S1[0] + (x_norm[-(63 * ((t2-503) % 256)) + 256 * 0 + 64 * (t2-503)] * S2[0])) * (1.0f / (32 * 256)))));;
}
for (t1=64;t1<=126;t1++) {
  for (t2=503;t2<=8694;t2++) {
    d_input[-(63 * ((t2-503) % 256)) + 256 * (t1-63) + 64 * (t2-503)] = (inv[(t1-63)] * (dxnorm[-(63 * ((t2-503) % 256)) + 256 * (t1-63) + 64 * (t2-503)] - ((S1[(t1-63)] + (x_norm[-(63 * ((t2-503) % 256)) + 256 * (t1-63) + 64 * (t2-503)] * S2[(t1-63)])) * (1.0f / (32 * 256)))));;
  }
}
}
