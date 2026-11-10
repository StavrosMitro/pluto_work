#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

float input[32][4096];
float d_output[32][512];
float d_weights[4096][512];
float w[4096][512];
float v[4096][512];
float g_lr;
void fc_dweights_update_kernel(void)
{
  int k, p, i;
  int t1, t2, t3, t4, t5;
 register int lbv, ubv;
for (t2=0;t2<=4095;t2++) {
  for (t3=0;t3<=31;t3++) {
    lbv=0;
    ubv=511;
#pragma ivdep
#pragma vector always
    for (t4=lbv;t4<=ubv;t4++) {
      d_weights[t2][t4] += (d_output[t3][t4] * input[t3][t2]);;
    }
  }
}
for (t2=0;t2<=4095;t2++) {
  lbv=0;
  ubv=511;
#pragma ivdep
#pragma vector always
  for (t3=lbv;t3<=ubv;t3++) {
    v[t2][t3] = ((0.9f * v[t2][t3]) - (g_lr * (d_weights[t2][t3] + (5e-4f * w[t2][t3]))));;
    v[t2][t3] = ((v[t2][t3] > 1.0f) ? 1.0f : ((v[t2][t3] < (-1.0f)) ? (-1.0f) : v[t2][t3]));;
    w[t2][t3] += v[t2][t3];;
  }
}
}
int printf(const char *, ...);
static float x_val(int p, int k) { return (float)((p * 7 + k * 3) % 7 - 3); }
static float dy_val(int p, int i) { return (float)((p * 5 + i * 3) % 5 - 2); }
static float w_val(int k, int i) { return (float)((k * 3 + i * 5) % 9 - 4) * 0.125f; }
static float v_val(int k, int i) { return (float)((k * 5 + i * 7) % 11 - 5) * 0.0625f; }
static float w_ref[4096][512], v_ref[4096][512];
int main(void)
{
  int k, p, i;
  double sdw = 0.0, sv = 0.0, sw = 0.0, rdw = 0.0, rv = 0.0, rw = 0.0;
  g_lr = 0.01f;
  for (p = 0; p < 32; p++)
    for (k = 0; k < 4096; k++)
      input[p][k] = x_val(p, k);
  for (p = 0; p < 32; p++)
    for (i = 0; i < 512; i++)
      d_output[p][i] = dy_val(p, i);
  for (k = 0; k < 4096; k++)
    for (i = 0; i < 512; i++) {
      d_weights[k][i] = 0.0f;
      w[k][i] = w_ref[k][i] = w_val(k, i);
      v[k][i] = v_ref[k][i] = v_val(k, i);
    }
  fc_dweights_update_kernel();
  for (k = 0; k < 4096; k++)
    for (i = 0; i < 512; i++) {
      float dw = 0.0f, vi;
      for (p = 0; p < 32; p++)
        dw += dy_val(p, i) * x_val(p, k);
      vi = 0.9f * v_ref[k][i] - g_lr * (dw + 5e-4f * w_ref[k][i]);
      if (vi > 1.0f) vi = 1.0f;
      if (vi < -1.0f) vi = -1.0f;
      v_ref[k][i] = vi;
      w_ref[k][i] += vi;
      sdw += d_weights[k][i] * (double)((k + i) % 7 + 1);
      sv += v[k][i] * (double)((k + 2 * i) % 7 + 1);
      sw += w[k][i] * (double)((2 * k + i) % 7 + 1);
      rdw += dw * (double)((k + i) % 7 + 1);
      rv += v_ref[k][i] * (double)((k + 2 * i) % 7 + 1);
      rw += w_ref[k][i] * (double)((2 * k + i) % 7 + 1);
    }
  printf("checksum dW %.6f v %.6f w %.6f reference dW %.6f v %.6f w %.6f\n", sdw, sv, sw, rdw, rv, rw);
  return 0;
}
