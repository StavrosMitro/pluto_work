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
#pragma scop
  for (n = 0; n < 32; n++)
    for (k = 0; k < 32; k++)
      for (c = 0; c < 32; c++)
        for (oj = 0; oj < 32; oj++)
          for (oi = 0; oi < 32; oi++)
            for (r = 0; r < 3; r++)
              for (s = 0; s < 3; s++)
                O[n][k][oj][oi] += I[n][c][oj + r][oi + s] * W[k][c][r][s];
  for (n = 0; n < 32; n++)
    for (k = 0; k < 32; k++)
      for (y = 0; y < 32; y++)
        for (x = 0; x < 32; x++)
          relu_out[n][k][y][x] = (O[n][k][y][x] > 0) ? O[n][k][y][x] : 0;
  for (k = 0; k < 32; k++) {
    bn_avg[k] = 0.0f;
    bn_var[k] = 0.0f;
  }
  for (n = 0; n < 32; n++)
    for (k = 0; k < 32; k++)
      for (y = 0; y < 32; y++)
        for (x = 0; x < 32; x++)
          bn_avg[k] += relu_out[n][k][y][x];
  for (k = 0; k < 32; k++)
    bn_avg[k] *= bn_factor;
  for (n = 0; n < 32; n++)
    for (k = 0; k < 32; k++)
      for (y = 0; y < 32; y++)
        for (x = 0; x < 32; x++)
          bn_var[k] += (relu_out[n][k][y][x] - bn_avg[k]) * (relu_out[n][k][y][x] - bn_avg[k]);
  for (k = 0; k < 32; k++)
    bn_var[k] *= bn_factor;
  for (k = 0; k < 32; k++) {
    bn_running_mean[k] = (1.0f - 0.1f) * bn_running_mean[k] + 0.1f * bn_avg[k];
    bn_running_var[k] = (1.0f - 0.1f) * bn_running_var[k] + 0.1f * (bn_var[k] * bn_bessel);
  }
  for (k = 0; k < 32; k++)
    bn_inv_std[k] = 1.0f / sqrtf(bn_var[k] + 0.00001);
  for (n = 0; n < 32; n++)
    for (k = 0; k < 32; k++)
      for (y = 0; y < 32; y++)
        for (x = 0; x < 32; x++) {
          bn_x_norm[n][k][y][x] = (relu_out[n][k][y][x] - bn_avg[k]) * bn_inv_std[k];
          bn_out[n][k][y][x] = bn_gamma[k] * bn_x_norm[n][k][y][x] + bn_beta[k];
        }
  for (n = 0; n < 32; n++)
    for (k = 0; k < 32; k++)
      for (o_y = 0; o_y < ((32 - 2) / 2 + 1); o_y++)
        for (o_x = 0; o_x < ((32 - 2) / 2 + 1); o_x++) {
          pool_out[n][k][o_y][o_x] = bn_out[n][k][o_y * 2][o_x * 2];
          for (fx = o_x * 2; fx < (((o_x * 2 + 2) < (32)) ? (o_x * 2 + 2) : (32)); fx++)
            for (fy = o_y * 2; fy < (((o_y * 2 + 2) < (32)) ? (o_y * 2 + 2) : (32)); fy++)
              pool_out[n][k][o_y][o_x] = (((pool_out[n][k][o_y][o_x]) > (bn_out[n][k][fy][fx])) ? (pool_out[n][k][o_y][o_x]) : (bn_out[n][k][fy][fx]));
        }
  for (n = 0; n < 32; n++)
    for (k = 0; k < 32; k++)
      for (o_y = 0; o_y < ((32 - 2) / 2 + 1); o_y++)
        for (o_x = 0; o_x < ((32 - 2) / 2 + 1); o_x++)
          pool_out[n][k][o_y][o_x] = (do_mask[n][k][o_y][o_x] != 0.0f) ? pool_out[n][k][o_y][o_x] * do_scale : 0.0f;
#pragma endscop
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
