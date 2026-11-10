#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

float sqrtf(float);
float I[32][32][32 + 2][32 + 2];
float W[32][32][3][3];
float O[32][32][32][32];
float relu_out[32][32][32][32];
float bn_gamma[32], bn_beta[32];
float bn_avg[32], bn_var[32], bn_inv_std[32];
float bn_running_mean[32], bn_running_var[32];
float bn_x_norm[32][32][32][32];
float bn_out[32][32][32][32];
float bn_factor, bn_bessel;
float pool_out[32][32][((32 - 2) / 2 + 1)][((32 - 2) / 2 + 1)];
float do_mask[32][32][((32 - 2) / 2 + 1)][((32 - 2) / 2 + 1)];
float do_scale;
void fused_forward(void)
{
  int n, k, c, oj, oi, r, s, y, x, o_y, o_x, fx, fy;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13;
 register int lbv, ubv;
for (t1=0;t1<=31;t1++) {
  bn_avg[t1] = 0.0f;;
  bn_var[t1] = 0.0f;;
  for (t3=0;t3<=31;t3++) {
    for (t4=0;t4<=31;t4++) {
      for (t5=0;t5<=31;t5++) {
        for (t6=0;t6<=31;t6++) {
          for (t7=0;t7<=2;t7++) {
            for (t8=2*t7;t8<=2*t7+2;t8++) {
              O[t3][t1][t5][t6] += (I[t3][t4][t5 + t7][t6 + (-2*t7+t8)] * W[t1][t4][t7][(-2*t7+t8)]);;
            }
          }
        }
      }
    }
  }
  for (t3=0;t3<=31;t3++) {
    for (t4=0;t4<=31;t4++) {
      for (t5=0;t5<=31;t5++) {
        relu_out[t3][t1][t4][t5] = ((O[t3][t1][t4][t5] > 0) ? O[t3][t1][t4][t5] : 0);;
        bn_avg[t1] += relu_out[t3][t1][t4][t5];;
      }
    }
  }
  bn_avg[t1] *= bn_factor;;
  bn_running_mean[t1] = (((1.0f - 0.1f) * bn_running_mean[t1]) + (0.1f * bn_avg[t1]));;
  for (t3=0;t3<=31;t3++) {
    for (t4=0;t4<=31;t4++) {
      for (t5=0;t5<=31;t5++) {
        bn_var[t1] += ((relu_out[t3][t1][t4][t5] - bn_avg[t1]) * (relu_out[t3][t1][t4][t5] - bn_avg[t1]));;
      }
    }
  }
  bn_var[t1] *= bn_factor;;
  bn_inv_std[t1] = (1.0f / sqrtf(bn_var[t1] + 0.00001));;
  for (t3=0;t3<=31;t3++) {
    for (t4=0;t4<=14;t4++) {
      for (t5=0;t5<=31;t5++) {
        bn_x_norm[t3][t1][t4][t5] = ((relu_out[t3][t1][t4][t5] - bn_avg[t1]) * bn_inv_std[t1]);;
        bn_out[t3][t1][t4][t5] = ((bn_gamma[t1] * bn_x_norm[t3][t1][t4][t5]) + bn_beta[t1]);;
      }
    }
    for (t4=15;t4<=30;t4++) {
      for (t5=0;t5<=14;t5++) {
        bn_x_norm[t3][t1][t4][t5] = ((relu_out[t3][t1][t4][t5] - bn_avg[t1]) * bn_inv_std[t1]);;
        bn_out[t3][t1][t4][t5] = ((bn_gamma[t1] * bn_x_norm[t3][t1][t4][t5]) + bn_beta[t1]);;
      }
      for (t5=15;t5<=30;t5++) {
        bn_x_norm[t3][t1][t4][t5] = ((relu_out[t3][t1][t4][t5] - bn_avg[t1]) * bn_inv_std[t1]);;
        bn_out[t3][t1][t4][t5] = ((bn_gamma[t1] * bn_x_norm[t3][t1][t4][t5]) + bn_beta[t1]);;
        pool_out[t3][t1][(t4-15)][(t5-15)] = bn_out[t3][t1][2 * (t4-15)][2 * (t5-15)];;
      }
      bn_x_norm[t3][t1][t4][31] = ((relu_out[t3][t1][t4][31] - bn_avg[t1]) * bn_inv_std[t1]);;
      bn_out[t3][t1][t4][31] = ((bn_gamma[t1] * bn_x_norm[t3][t1][t4][31]) + bn_beta[t1]);;
    }
    for (t5=0;t5<=31;t5++) {
      bn_x_norm[t3][t1][31][t5] = ((relu_out[t3][t1][31][t5] - bn_avg[t1]) * bn_inv_std[t1]);;
      bn_out[t3][t1][31][t5] = ((bn_gamma[t1] * bn_x_norm[t3][t1][31][t5]) + bn_beta[t1]);;
    }
  }
  for (t3=0;t3<=31;t3++) {
    for (t4=0;t4<=15;t4++) {
      for (t5=0;t5<=15;t5++) {
        for (t6=2*t5;t6<=2*t5+1;t6++) {
          for (t7=2*t4+t6;t7<=2*t4+t6+1;t7++) {
            pool_out[t3][t1][t4][t5] = ((pool_out[t3][t1][t4][t5] > bn_out[t3][t1][(-t6+t7)][t6]) ? pool_out[t3][t1][t4][t5] : bn_out[t3][t1][(-t6+t7)][t6]);;
          }
        }
      }
    }
  }
  for (t3=0;t3<=31;t3++) {
    for (t4=0;t4<=15;t4++) {
      lbv=0;
      ubv=15;
#pragma ivdep
#pragma vector always
      for (t5=lbv;t5<=ubv;t5++) {
        pool_out[t3][t1][t4][t5] = ((do_mask[t3][t1][t4][t5] != 0.0f) ? (pool_out[t3][t1][t4][t5] * do_scale) : 0.0f);;
      }
    }
  }
  bn_running_var[t1] = (((1.0f - 0.1f) * bn_running_var[t1]) + (0.1f * (bn_var[t1] * bn_bessel)));;
}
}
int printf(const char *, ...);
void srand(unsigned int);
int rand(void);
static float in_val(int n, int c, int y, int x)
{
  return (float)((n * 7 + c * 5 + y * 3 + x) % 7 - 3);
}
static float w_val(int k, int c, int r, int s)
{
  return (float)((k * 3 + c * 5 + r * 7 + s * 11) % 5 - 2);
}
static float b_val(int k) { return (float)(k % 3 - 1); }
static float gamma_val(int k) { return 1.0f + 0.125f * (float)(k % 5); }
static float beta_val(int k) { return 0.0625f * (float)(k % 3 - 1); }
static double wgt(long i) { return (double)(i % 13 + 1); }
static double checksum(const float *a, long len)
{
  double sum = 0.0;
  long i;
  for (i = 0; i < len; i++)
    sum += (double)a[i] * wgt(i);
  return sum;
}
int main(void)
{
  int n, k, c, y, x, r, s;
  long i;
  for (n = 0; n < 32; n++)
    for (c = 0; c < 32; c++)
      for (y = 0; y < 32 + 2; y++)
        for (x = 0; x < 32 + 2; x++)
          I[n][c][y][x] = (y >= 1 && y <= 32 && x >= 1 && x <= 32) ? in_val(n, c, y - 1, x - 1) : 0.0f;
  for (k = 0; k < 32; k++)
    for (c = 0; c < 32; c++)
      for (r = 0; r < 3; r++)
        for (s = 0; s < 3; s++)
          W[k][c][r][s] = w_val(k, c, r, s);
  for (n = 0; n < 32; n++)
    for (k = 0; k < 32; k++)
      for (y = 0; y < 32; y++)
        for (x = 0; x < 32; x++)
          O[n][k][y][x] = b_val(k);
  for (k = 0; k < 32; k++) {
    bn_gamma[k] = gamma_val(k);
    bn_beta[k] = beta_val(k);
    bn_running_mean[k] = 0.0f;
    bn_running_var[k] = 1.0f;
  }
  bn_factor = 1.0f / (32 * 32 * 32);
  {
    float Nf = (float)(32 * 32 * 32);
    bn_bessel = (Nf > 1.0f) ? Nf / (Nf - 1.0f) : 1.0f;
  }
  srand(42);
  {
    float keep = 1.0f - 0.25f;
    float *mask = &do_mask[0][0][0][0];
    do_scale = 1.0f / keep;
    for (i = 0; i < (long)32 * 32 * ((32 - 2) / 2 + 1) * ((32 - 2) / 2 + 1); i++) {
      float u = (float)rand() / ((float)2147483647 + 1.0f);
      mask[i] = (u < keep) ? do_scale : 0.0f;
    }
  }
  fused_forward();
  printf("checksum conv      %.17g\n", checksum(&O[0][0][0][0], (long)32 * 32 * 32 * 32));
  printf("checksum relu      %.17g\n", checksum(&relu_out[0][0][0][0], (long)32 * 32 * 32 * 32));
  printf("checksum bn_avg    %.17g\n", checksum(bn_avg, 32));
  printf("checksum bn_var    %.17g\n", checksum(bn_var, 32));
  printf("checksum bn_run_m  %.17g\n", checksum(bn_running_mean, 32));
  printf("checksum bn_run_v  %.17g\n", checksum(bn_running_var, 32));
  printf("checksum bn_x_norm %.17g\n", checksum(&bn_x_norm[0][0][0][0], (long)32 * 32 * 32 * 32));
  printf("checksum bn_out    %.17g\n", checksum(&bn_out[0][0][0][0], (long)32 * 32 * 32 * 32));
  printf("checksum pool+drop %.17g\n", checksum(&pool_out[0][0][0][0], (long)32 * 32 * ((32 - 2) / 2 + 1) * ((32 - 2) / 2 + 1)));
  return 0;
}
