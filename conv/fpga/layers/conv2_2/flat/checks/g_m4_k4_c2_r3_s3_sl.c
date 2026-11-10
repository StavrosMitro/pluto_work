// Regenerated for conv2_2 from the selected conv1_2 recipe.
#include "dse.h"
#if K != 64 || C != 64
#error "wrong convolution shape"
#endif
// LMUL=4 Uk=4 Uc=2 Ur=3 Us=3 input=slides: 4 sums in v0..v12, inputs from v16
void dse_g_m4_k4_c2_r3_s3_sl(void)
{
  int k, c;
  int r = 0, s = 0;
  long lbv;
  size_t avl, vl;
  float host_v[32][2048];
  (void)r; (void)s;
  for (k = 0; k + 4 <= K; k += 4) {
    for (lbv = 0; lbv < S; lbv += (long)vl) {
      avl = (size_t)(S - lbv);
vl = avl < HOST_VLEN / 32 * 4 ? avl : HOST_VLEN / 32 * 4;
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] = bias[k];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] = bias[k + 1];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] = bias[k + 2];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] = bias[k + 3];
      for (c = 0; c + 2 <= C; c += 2) {
{ float *host_ptr = &I[0][c][lbv + WP * (0) + (0)]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[16][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][0][0]) * host_v[16][host_j];
{ float host_tail = I[0][c][(lbv + WP * (0) + (0)) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[20][host_j] = host_v[16][host_j+1]; host_v[20][vl-1] = host_tail; }
{ float host_tail = I[0][c][(lbv + WP * (0) + (1)) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[24][host_j] = host_v[20][host_j+1]; host_v[24][vl-1] = host_tail; }
{ float *host_ptr = &I[0][c][lbv + WP * (1) + (0)]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[28][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k + 1][c][0][0]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k + 2][c][0][0]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 3][c][0][0]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][0][1]) * host_v[20][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k + 1][c][0][1]) * host_v[20][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k + 2][c][0][1]) * host_v[20][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 3][c][0][1]) * host_v[20][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][0][2]) * host_v[24][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k + 1][c][0][2]) * host_v[24][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k + 2][c][0][2]) * host_v[24][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 3][c][0][2]) * host_v[24][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][1][0]) * host_v[28][host_j];
{ float host_tail = I[0][c][(lbv + WP * (1) + (0)) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[16][host_j] = host_v[28][host_j+1]; host_v[16][vl-1] = host_tail; }
{ float host_tail = I[0][c][(lbv + WP * (1) + (1)) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[20][host_j] = host_v[16][host_j+1]; host_v[20][vl-1] = host_tail; }
{ float *host_ptr = &I[0][c][lbv + WP * (2) + (0)]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[24][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k + 1][c][1][0]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k + 2][c][1][0]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 3][c][1][0]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][1][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k + 1][c][1][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k + 2][c][1][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 3][c][1][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][1][2]) * host_v[20][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k + 1][c][1][2]) * host_v[20][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k + 2][c][1][2]) * host_v[20][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 3][c][1][2]) * host_v[20][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][2][0]) * host_v[24][host_j];
{ float host_tail = I[0][c][(lbv + WP * (2) + (0)) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[16][host_j] = host_v[24][host_j+1]; host_v[16][vl-1] = host_tail; }
{ float host_tail = I[0][c][(lbv + WP * (2) + (1)) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[20][host_j] = host_v[16][host_j+1]; host_v[20][vl-1] = host_tail; }
{ float *host_ptr = &I[0][c + 1][lbv + WP * (0) + (0)]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[28][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k + 1][c][2][0]) * host_v[24][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k + 2][c][2][0]) * host_v[24][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 3][c][2][0]) * host_v[24][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][2][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k + 1][c][2][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k + 2][c][2][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 3][c][2][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][2][2]) * host_v[20][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k + 1][c][2][2]) * host_v[20][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k + 2][c][2][2]) * host_v[20][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 3][c][2][2]) * host_v[20][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c + 1][0][0]) * host_v[28][host_j];
{ float host_tail = I[0][c + 1][(lbv + WP * (0) + (0)) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[16][host_j] = host_v[28][host_j+1]; host_v[16][vl-1] = host_tail; }
{ float host_tail = I[0][c + 1][(lbv + WP * (0) + (1)) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[20][host_j] = host_v[16][host_j+1]; host_v[20][vl-1] = host_tail; }
{ float *host_ptr = &I[0][c + 1][lbv + WP * (1) + (0)]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[24][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k + 1][c + 1][0][0]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k + 2][c + 1][0][0]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 3][c + 1][0][0]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c + 1][0][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k + 1][c + 1][0][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k + 2][c + 1][0][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 3][c + 1][0][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c + 1][0][2]) * host_v[20][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k + 1][c + 1][0][2]) * host_v[20][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k + 2][c + 1][0][2]) * host_v[20][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 3][c + 1][0][2]) * host_v[20][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c + 1][1][0]) * host_v[24][host_j];
{ float host_tail = I[0][c + 1][(lbv + WP * (1) + (0)) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[16][host_j] = host_v[24][host_j+1]; host_v[16][vl-1] = host_tail; }
{ float host_tail = I[0][c + 1][(lbv + WP * (1) + (1)) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[20][host_j] = host_v[16][host_j+1]; host_v[20][vl-1] = host_tail; }
{ float *host_ptr = &I[0][c + 1][lbv + WP * (2) + (0)]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[28][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k + 1][c + 1][1][0]) * host_v[24][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k + 2][c + 1][1][0]) * host_v[24][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 3][c + 1][1][0]) * host_v[24][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c + 1][1][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k + 1][c + 1][1][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k + 2][c + 1][1][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 3][c + 1][1][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c + 1][1][2]) * host_v[20][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k + 1][c + 1][1][2]) * host_v[20][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k + 2][c + 1][1][2]) * host_v[20][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 3][c + 1][1][2]) * host_v[20][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c + 1][2][0]) * host_v[28][host_j];
{ float host_tail = I[0][c + 1][(lbv + WP * (2) + (0)) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[16][host_j] = host_v[28][host_j+1]; host_v[16][vl-1] = host_tail; }
{ float host_tail = I[0][c + 1][(lbv + WP * (2) + (1)) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[20][host_j] = host_v[16][host_j+1]; host_v[20][vl-1] = host_tail; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k + 1][c + 1][2][0]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k + 2][c + 1][2][0]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 3][c + 1][2][0]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c + 1][2][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k + 1][c + 1][2][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k + 2][c + 1][2][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 3][c + 1][2][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c + 1][2][2]) * host_v[20][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k + 1][c + 1][2][2]) * host_v[20][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k + 2][c + 1][2][2]) * host_v[20][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 3][c + 1][2][2]) * host_v[20][host_j];
      }
{ float *host_ptr = &F[0][k][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[0][host_j]; }
{ float *host_ptr = &F[0][k + 1][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[4][host_j]; }
{ float *host_ptr = &F[0][k + 2][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[8][host_j]; }
{ float *host_ptr = &F[0][k + 3][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[12][host_j]; }
    }
  }
}
