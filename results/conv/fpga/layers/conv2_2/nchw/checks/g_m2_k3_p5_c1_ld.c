// Regenerated for conv2_2 from the selected conv1_2 recipe.
#include "dse.h"
#if K != 64 || C != 64 || P != 16
#error "wrong convolution shape"
#endif
// LMUL=2 Uk=3 Up=5 Uc=1 input=loads: 15 sums in v0..v28, inputs from v30
void dse_g_m2_k3_p5_c1_ld(void)
{
  int k, oj, c;
  long lbv;
  size_t avl, vl;
  float host_v[32][2048];
  for (k = 0; k + 3 <= K; k += 3) {
    for (oj = 0; oj + 5 <= P; oj += 5) {
      for (lbv = 0; lbv < Q; lbv += (long)vl) {
        avl = (size_t)(Q - lbv);
vl = avl < HOST_VLEN / 32 * 2 ? avl : HOST_VLEN / 32 * 2;
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] = bias[k];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] = bias[k];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] = bias[k];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] = bias[k];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] = bias[k];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] = bias[k + 1];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] = bias[k + 1];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[14][host_j] = bias[k + 1];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[16][host_j] = bias[k + 1];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[18][host_j] = bias[k + 1];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[20][host_j] = bias[k + 2];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[22][host_j] = bias[k + 2];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[24][host_j] = bias[k + 2];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[26][host_j] = bias[k + 2];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[28][host_j] = bias[k + 2];
        for (c = 0; c < C; c++) {
{ float *host_ptr = &I[0][c][oj][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[30][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][0][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] += (W[k + 1][c][0][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[20][host_j] += (W[k + 2][c][0][0]) * host_v[30][host_j];
{ float *host_ptr = &I[0][c][oj][lbv + 1]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[30][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][0][1]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] += (W[k + 1][c][0][1]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[20][host_j] += (W[k + 2][c][0][1]) * host_v[30][host_j];
{ float *host_ptr = &I[0][c][oj][lbv + 2]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[30][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][0][2]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] += (W[k + 1][c][0][2]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[20][host_j] += (W[k + 2][c][0][2]) * host_v[30][host_j];
{ float *host_ptr = &I[0][c][oj + 1][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[30][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][1][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k][c][0][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] += (W[k + 1][c][1][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 1][c][0][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[20][host_j] += (W[k + 2][c][1][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[22][host_j] += (W[k + 2][c][0][0]) * host_v[30][host_j];
{ float *host_ptr = &I[0][c][oj + 1][lbv + 1]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[30][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][1][1]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k][c][0][1]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] += (W[k + 1][c][1][1]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 1][c][0][1]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[20][host_j] += (W[k + 2][c][1][1]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[22][host_j] += (W[k + 2][c][0][1]) * host_v[30][host_j];
{ float *host_ptr = &I[0][c][oj + 1][lbv + 2]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[30][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][1][2]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k][c][0][2]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] += (W[k + 1][c][1][2]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 1][c][0][2]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[20][host_j] += (W[k + 2][c][1][2]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[22][host_j] += (W[k + 2][c][0][2]) * host_v[30][host_j];
{ float *host_ptr = &I[0][c][oj + 2][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[30][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][2][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k][c][1][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k][c][0][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] += (W[k + 1][c][2][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 1][c][1][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[14][host_j] += (W[k + 1][c][0][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[20][host_j] += (W[k + 2][c][2][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[22][host_j] += (W[k + 2][c][1][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[24][host_j] += (W[k + 2][c][0][0]) * host_v[30][host_j];
{ float *host_ptr = &I[0][c][oj + 2][lbv + 1]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[30][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][2][1]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k][c][1][1]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k][c][0][1]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] += (W[k + 1][c][2][1]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 1][c][1][1]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[14][host_j] += (W[k + 1][c][0][1]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[20][host_j] += (W[k + 2][c][2][1]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[22][host_j] += (W[k + 2][c][1][1]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[24][host_j] += (W[k + 2][c][0][1]) * host_v[30][host_j];
{ float *host_ptr = &I[0][c][oj + 2][lbv + 2]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[30][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][2][2]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k][c][1][2]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k][c][0][2]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] += (W[k + 1][c][2][2]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 1][c][1][2]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[14][host_j] += (W[k + 1][c][0][2]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[20][host_j] += (W[k + 2][c][2][2]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[22][host_j] += (W[k + 2][c][1][2]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[24][host_j] += (W[k + 2][c][0][2]) * host_v[30][host_j];
{ float *host_ptr = &I[0][c][oj + 3][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[30][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k][c][2][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k][c][1][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k][c][0][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 1][c][2][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[14][host_j] += (W[k + 1][c][1][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[16][host_j] += (W[k + 1][c][0][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[22][host_j] += (W[k + 2][c][2][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[24][host_j] += (W[k + 2][c][1][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[26][host_j] += (W[k + 2][c][0][0]) * host_v[30][host_j];
{ float *host_ptr = &I[0][c][oj + 3][lbv + 1]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[30][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k][c][2][1]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k][c][1][1]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k][c][0][1]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 1][c][2][1]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[14][host_j] += (W[k + 1][c][1][1]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[16][host_j] += (W[k + 1][c][0][1]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[22][host_j] += (W[k + 2][c][2][1]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[24][host_j] += (W[k + 2][c][1][1]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[26][host_j] += (W[k + 2][c][0][1]) * host_v[30][host_j];
{ float *host_ptr = &I[0][c][oj + 3][lbv + 2]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[30][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k][c][2][2]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k][c][1][2]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k][c][0][2]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 1][c][2][2]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[14][host_j] += (W[k + 1][c][1][2]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[16][host_j] += (W[k + 1][c][0][2]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[22][host_j] += (W[k + 2][c][2][2]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[24][host_j] += (W[k + 2][c][1][2]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[26][host_j] += (W[k + 2][c][0][2]) * host_v[30][host_j];
{ float *host_ptr = &I[0][c][oj + 4][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[30][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k][c][2][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k][c][1][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k][c][0][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[14][host_j] += (W[k + 1][c][2][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[16][host_j] += (W[k + 1][c][1][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[18][host_j] += (W[k + 1][c][0][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[24][host_j] += (W[k + 2][c][2][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[26][host_j] += (W[k + 2][c][1][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[28][host_j] += (W[k + 2][c][0][0]) * host_v[30][host_j];
{ float *host_ptr = &I[0][c][oj + 4][lbv + 1]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[30][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k][c][2][1]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k][c][1][1]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k][c][0][1]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[14][host_j] += (W[k + 1][c][2][1]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[16][host_j] += (W[k + 1][c][1][1]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[18][host_j] += (W[k + 1][c][0][1]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[24][host_j] += (W[k + 2][c][2][1]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[26][host_j] += (W[k + 2][c][1][1]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[28][host_j] += (W[k + 2][c][0][1]) * host_v[30][host_j];
{ float *host_ptr = &I[0][c][oj + 4][lbv + 2]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[30][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k][c][2][2]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k][c][1][2]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k][c][0][2]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[14][host_j] += (W[k + 1][c][2][2]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[16][host_j] += (W[k + 1][c][1][2]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[18][host_j] += (W[k + 1][c][0][2]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[24][host_j] += (W[k + 2][c][2][2]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[26][host_j] += (W[k + 2][c][1][2]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[28][host_j] += (W[k + 2][c][0][2]) * host_v[30][host_j];
{ float *host_ptr = &I[0][c][oj + 5][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[30][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k][c][2][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k][c][1][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[16][host_j] += (W[k + 1][c][2][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[18][host_j] += (W[k + 1][c][1][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[26][host_j] += (W[k + 2][c][2][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[28][host_j] += (W[k + 2][c][1][0]) * host_v[30][host_j];
{ float *host_ptr = &I[0][c][oj + 5][lbv + 1]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[30][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k][c][2][1]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k][c][1][1]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[16][host_j] += (W[k + 1][c][2][1]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[18][host_j] += (W[k + 1][c][1][1]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[26][host_j] += (W[k + 2][c][2][1]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[28][host_j] += (W[k + 2][c][1][1]) * host_v[30][host_j];
{ float *host_ptr = &I[0][c][oj + 5][lbv + 2]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[30][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k][c][2][2]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k][c][1][2]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[16][host_j] += (W[k + 1][c][2][2]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[18][host_j] += (W[k + 1][c][1][2]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[26][host_j] += (W[k + 2][c][2][2]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[28][host_j] += (W[k + 2][c][1][2]) * host_v[30][host_j];
{ float *host_ptr = &I[0][c][oj + 6][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[30][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k][c][2][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[18][host_j] += (W[k + 1][c][2][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[28][host_j] += (W[k + 2][c][2][0]) * host_v[30][host_j];
{ float *host_ptr = &I[0][c][oj + 6][lbv + 1]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[30][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k][c][2][1]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[18][host_j] += (W[k + 1][c][2][1]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[28][host_j] += (W[k + 2][c][2][1]) * host_v[30][host_j];
{ float *host_ptr = &I[0][c][oj + 6][lbv + 2]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[30][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k][c][2][2]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[18][host_j] += (W[k + 1][c][2][2]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[28][host_j] += (W[k + 2][c][2][2]) * host_v[30][host_j];
        }
{ float *host_ptr = &O[0][k][oj][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[0][host_j]; }
{ float *host_ptr = &O[0][k][oj + 1][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[2][host_j]; }
{ float *host_ptr = &O[0][k][oj + 2][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[4][host_j]; }
{ float *host_ptr = &O[0][k][oj + 3][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[6][host_j]; }
{ float *host_ptr = &O[0][k][oj + 4][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[8][host_j]; }
{ float *host_ptr = &O[0][k + 1][oj][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[10][host_j]; }
{ float *host_ptr = &O[0][k + 1][oj + 1][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[12][host_j]; }
{ float *host_ptr = &O[0][k + 1][oj + 2][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[14][host_j]; }
{ float *host_ptr = &O[0][k + 1][oj + 3][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[16][host_j]; }
{ float *host_ptr = &O[0][k + 1][oj + 4][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[18][host_j]; }
{ float *host_ptr = &O[0][k + 2][oj][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[20][host_j]; }
{ float *host_ptr = &O[0][k + 2][oj + 1][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[22][host_j]; }
{ float *host_ptr = &O[0][k + 2][oj + 2][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[24][host_j]; }
{ float *host_ptr = &O[0][k + 2][oj + 3][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[26][host_j]; }
{ float *host_ptr = &O[0][k + 2][oj + 4][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[28][host_j]; }
      }
    }
    for (; oj < P; oj++) { // the last P % 5 rows, one at a time
      for (lbv = 0; lbv < Q; lbv += (long)vl) {
        avl = (size_t)(Q - lbv);
vl = avl < HOST_VLEN / 32 * 2 ? avl : HOST_VLEN / 32 * 2;
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] = bias[k];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] = bias[k + 1];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] = bias[k + 2];
        for (c = 0; c < C; c++) {
{ float *host_ptr = &I[0][c][oj][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][0][0]) * host_v[6][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k + 1][c][0][0]) * host_v[6][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k + 2][c][0][0]) * host_v[6][host_j];
{ float *host_ptr = &I[0][c][oj][lbv + 1]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][0][1]) * host_v[6][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k + 1][c][0][1]) * host_v[6][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k + 2][c][0][1]) * host_v[6][host_j];
{ float *host_ptr = &I[0][c][oj][lbv + 2]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][0][2]) * host_v[6][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k + 1][c][0][2]) * host_v[6][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k + 2][c][0][2]) * host_v[6][host_j];
{ float *host_ptr = &I[0][c][oj + 1][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][1][0]) * host_v[6][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k + 1][c][1][0]) * host_v[6][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k + 2][c][1][0]) * host_v[6][host_j];
{ float *host_ptr = &I[0][c][oj + 1][lbv + 1]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][1][1]) * host_v[6][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k + 1][c][1][1]) * host_v[6][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k + 2][c][1][1]) * host_v[6][host_j];
{ float *host_ptr = &I[0][c][oj + 1][lbv + 2]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][1][2]) * host_v[6][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k + 1][c][1][2]) * host_v[6][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k + 2][c][1][2]) * host_v[6][host_j];
{ float *host_ptr = &I[0][c][oj + 2][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][2][0]) * host_v[6][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k + 1][c][2][0]) * host_v[6][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k + 2][c][2][0]) * host_v[6][host_j];
{ float *host_ptr = &I[0][c][oj + 2][lbv + 1]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][2][1]) * host_v[6][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k + 1][c][2][1]) * host_v[6][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k + 2][c][2][1]) * host_v[6][host_j];
{ float *host_ptr = &I[0][c][oj + 2][lbv + 2]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][2][2]) * host_v[6][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k + 1][c][2][2]) * host_v[6][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k + 2][c][2][2]) * host_v[6][host_j];
        }
{ float *host_ptr = &O[0][k][oj][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[0][host_j]; }
{ float *host_ptr = &O[0][k + 1][oj][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[2][host_j]; }
{ float *host_ptr = &O[0][k + 2][oj][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[4][host_j]; }
      }
    }
  }
  for (; k < K; k++) { // the last K % 3 channels, one at a time
    for (oj = 0; oj + 5 <= P; oj += 5) {
      for (lbv = 0; lbv < Q; lbv += (long)vl) {
        avl = (size_t)(Q - lbv);
vl = avl < HOST_VLEN / 32 * 2 ? avl : HOST_VLEN / 32 * 2;
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] = bias[k];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] = bias[k];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] = bias[k];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] = bias[k];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] = bias[k];
        for (c = 0; c < C; c++) {
{ float *host_ptr = &I[0][c][oj][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][0][0]) * host_v[10][host_j];
{ float *host_ptr = &I[0][c][oj][lbv + 1]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][0][1]) * host_v[10][host_j];
{ float *host_ptr = &I[0][c][oj][lbv + 2]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][0][2]) * host_v[10][host_j];
{ float *host_ptr = &I[0][c][oj + 1][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][1][0]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k][c][0][0]) * host_v[10][host_j];
{ float *host_ptr = &I[0][c][oj + 1][lbv + 1]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][1][1]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k][c][0][1]) * host_v[10][host_j];
{ float *host_ptr = &I[0][c][oj + 1][lbv + 2]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][1][2]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k][c][0][2]) * host_v[10][host_j];
{ float *host_ptr = &I[0][c][oj + 2][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][2][0]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k][c][1][0]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k][c][0][0]) * host_v[10][host_j];
{ float *host_ptr = &I[0][c][oj + 2][lbv + 1]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][2][1]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k][c][1][1]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k][c][0][1]) * host_v[10][host_j];
{ float *host_ptr = &I[0][c][oj + 2][lbv + 2]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][2][2]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k][c][1][2]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k][c][0][2]) * host_v[10][host_j];
{ float *host_ptr = &I[0][c][oj + 3][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k][c][2][0]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k][c][1][0]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k][c][0][0]) * host_v[10][host_j];
{ float *host_ptr = &I[0][c][oj + 3][lbv + 1]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k][c][2][1]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k][c][1][1]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k][c][0][1]) * host_v[10][host_j];
{ float *host_ptr = &I[0][c][oj + 3][lbv + 2]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k][c][2][2]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k][c][1][2]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k][c][0][2]) * host_v[10][host_j];
{ float *host_ptr = &I[0][c][oj + 4][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k][c][2][0]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k][c][1][0]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k][c][0][0]) * host_v[10][host_j];
{ float *host_ptr = &I[0][c][oj + 4][lbv + 1]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k][c][2][1]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k][c][1][1]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k][c][0][1]) * host_v[10][host_j];
{ float *host_ptr = &I[0][c][oj + 4][lbv + 2]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k][c][2][2]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k][c][1][2]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k][c][0][2]) * host_v[10][host_j];
{ float *host_ptr = &I[0][c][oj + 5][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k][c][2][0]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k][c][1][0]) * host_v[10][host_j];
{ float *host_ptr = &I[0][c][oj + 5][lbv + 1]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k][c][2][1]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k][c][1][1]) * host_v[10][host_j];
{ float *host_ptr = &I[0][c][oj + 5][lbv + 2]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k][c][2][2]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k][c][1][2]) * host_v[10][host_j];
{ float *host_ptr = &I[0][c][oj + 6][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k][c][2][0]) * host_v[10][host_j];
{ float *host_ptr = &I[0][c][oj + 6][lbv + 1]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k][c][2][1]) * host_v[10][host_j];
{ float *host_ptr = &I[0][c][oj + 6][lbv + 2]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k][c][2][2]) * host_v[10][host_j];
        }
{ float *host_ptr = &O[0][k][oj][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[0][host_j]; }
{ float *host_ptr = &O[0][k][oj + 1][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[2][host_j]; }
{ float *host_ptr = &O[0][k][oj + 2][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[4][host_j]; }
{ float *host_ptr = &O[0][k][oj + 3][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[6][host_j]; }
{ float *host_ptr = &O[0][k][oj + 4][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[8][host_j]; }
      }
    }
    for (; oj < P; oj++) { // the last P % 5 rows, one at a time
      for (lbv = 0; lbv < Q; lbv += (long)vl) {
        avl = (size_t)(Q - lbv);
vl = avl < HOST_VLEN / 32 * 2 ? avl : HOST_VLEN / 32 * 2;
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] = bias[k];
        for (c = 0; c < C; c++) {
{ float *host_ptr = &I[0][c][oj][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][0][0]) * host_v[2][host_j];
{ float *host_ptr = &I[0][c][oj][lbv + 1]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][0][1]) * host_v[2][host_j];
{ float *host_ptr = &I[0][c][oj][lbv + 2]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][0][2]) * host_v[2][host_j];
{ float *host_ptr = &I[0][c][oj + 1][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][1][0]) * host_v[2][host_j];
{ float *host_ptr = &I[0][c][oj + 1][lbv + 1]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][1][1]) * host_v[2][host_j];
{ float *host_ptr = &I[0][c][oj + 1][lbv + 2]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][1][2]) * host_v[2][host_j];
{ float *host_ptr = &I[0][c][oj + 2][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][2][0]) * host_v[2][host_j];
{ float *host_ptr = &I[0][c][oj + 2][lbv + 1]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][2][1]) * host_v[2][host_j];
{ float *host_ptr = &I[0][c][oj + 2][lbv + 2]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][2][2]) * host_v[2][host_j];
        }
{ float *host_ptr = &O[0][k][oj][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[0][host_j]; }
      }
    }
  }
}
