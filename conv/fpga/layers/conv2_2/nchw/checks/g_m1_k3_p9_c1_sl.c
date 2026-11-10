// Regenerated for conv2_2 from the selected conv1_2 recipe.
#include "dse.h"
#if K != 64 || C != 64 || P != 16
#error "wrong convolution shape"
#endif
// LMUL=1 Uk=3 Up=9 Uc=1 input=slides: 27 sums in v0..v26, inputs from v27
void dse_g_m1_k3_p9_c1_sl(void)
{
  int k, oj, c;
  long lbv;
  size_t avl, vl;
  float host_v[32][2048];
  for (k = 0; k + 3 <= K; k += 3) {
    for (oj = 0; oj + 9 <= P; oj += 9) {
      for (lbv = 0; lbv < Q; lbv += (long)vl) {
        avl = (size_t)(Q - lbv);
vl = avl < HOST_VLEN / 32 * 1 ? avl : HOST_VLEN / 32 * 1;
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] = bias[k];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] = bias[k];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] = bias[k];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[3][host_j] = bias[k];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] = bias[k];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[5][host_j] = bias[k];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] = bias[k];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[7][host_j] = bias[k];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] = bias[k];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[9][host_j] = bias[k + 1];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] = bias[k + 1];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[11][host_j] = bias[k + 1];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] = bias[k + 1];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[13][host_j] = bias[k + 1];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[14][host_j] = bias[k + 1];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[15][host_j] = bias[k + 1];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[16][host_j] = bias[k + 1];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[17][host_j] = bias[k + 1];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[18][host_j] = bias[k + 2];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[19][host_j] = bias[k + 2];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[20][host_j] = bias[k + 2];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[21][host_j] = bias[k + 2];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[22][host_j] = bias[k + 2];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[23][host_j] = bias[k + 2];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[24][host_j] = bias[k + 2];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[25][host_j] = bias[k + 2];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[26][host_j] = bias[k + 2];
        for (c = 0; c < C; c++) {
{ float *host_ptr = &I[0][c][oj][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[27][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][0][0]) * host_v[27][host_j];
{ float host_tail = I[0][c][oj][(lbv) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[28][host_j] = host_v[27][host_j+1]; host_v[28][vl-1] = host_tail; }
{ float host_tail = I[0][c][oj][(lbv + 1) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[29][host_j] = host_v[28][host_j+1]; host_v[29][vl-1] = host_tail; }
{ float *host_ptr = &I[0][c][oj + 1][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[30][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[9][host_j] += (W[k + 1][c][0][0]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[18][host_j] += (W[k + 2][c][0][0]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][0][1]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[9][host_j] += (W[k + 1][c][0][1]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[18][host_j] += (W[k + 2][c][0][1]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][0][2]) * host_v[29][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[9][host_j] += (W[k + 1][c][0][2]) * host_v[29][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[18][host_j] += (W[k + 2][c][0][2]) * host_v[29][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][1][0]) * host_v[30][host_j];
{ float host_tail = I[0][c][oj + 1][(lbv) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[27][host_j] = host_v[30][host_j+1]; host_v[27][vl-1] = host_tail; }
{ float host_tail = I[0][c][oj + 1][(lbv + 1) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[28][host_j] = host_v[27][host_j+1]; host_v[28][vl-1] = host_tail; }
{ float *host_ptr = &I[0][c][oj + 2][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[29][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] += (W[k][c][0][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[9][host_j] += (W[k + 1][c][1][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] += (W[k + 1][c][0][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[18][host_j] += (W[k + 2][c][1][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[19][host_j] += (W[k + 2][c][0][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][1][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] += (W[k][c][0][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[9][host_j] += (W[k + 1][c][1][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] += (W[k + 1][c][0][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[18][host_j] += (W[k + 2][c][1][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[19][host_j] += (W[k + 2][c][0][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][1][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] += (W[k][c][0][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[9][host_j] += (W[k + 1][c][1][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] += (W[k + 1][c][0][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[18][host_j] += (W[k + 2][c][1][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[19][host_j] += (W[k + 2][c][0][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][2][0]) * host_v[29][host_j];
{ float host_tail = I[0][c][oj + 2][(lbv) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[27][host_j] = host_v[29][host_j+1]; host_v[27][vl-1] = host_tail; }
{ float host_tail = I[0][c][oj + 2][(lbv + 1) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[28][host_j] = host_v[27][host_j+1]; host_v[28][vl-1] = host_tail; }
{ float *host_ptr = &I[0][c][oj + 3][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[30][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] += (W[k][c][1][0]) * host_v[29][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k][c][0][0]) * host_v[29][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[9][host_j] += (W[k + 1][c][2][0]) * host_v[29][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] += (W[k + 1][c][1][0]) * host_v[29][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[11][host_j] += (W[k + 1][c][0][0]) * host_v[29][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[18][host_j] += (W[k + 2][c][2][0]) * host_v[29][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[19][host_j] += (W[k + 2][c][1][0]) * host_v[29][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[20][host_j] += (W[k + 2][c][0][0]) * host_v[29][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][2][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] += (W[k][c][1][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k][c][0][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[9][host_j] += (W[k + 1][c][2][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] += (W[k + 1][c][1][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[11][host_j] += (W[k + 1][c][0][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[18][host_j] += (W[k + 2][c][2][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[19][host_j] += (W[k + 2][c][1][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[20][host_j] += (W[k + 2][c][0][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][2][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] += (W[k][c][1][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k][c][0][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[9][host_j] += (W[k + 1][c][2][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] += (W[k + 1][c][1][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[11][host_j] += (W[k + 1][c][0][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[18][host_j] += (W[k + 2][c][2][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[19][host_j] += (W[k + 2][c][1][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[20][host_j] += (W[k + 2][c][0][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] += (W[k][c][2][0]) * host_v[30][host_j];
{ float host_tail = I[0][c][oj + 3][(lbv) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[27][host_j] = host_v[30][host_j+1]; host_v[27][vl-1] = host_tail; }
{ float host_tail = I[0][c][oj + 3][(lbv + 1) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[28][host_j] = host_v[27][host_j+1]; host_v[28][vl-1] = host_tail; }
{ float *host_ptr = &I[0][c][oj + 4][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[29][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k][c][1][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[3][host_j] += (W[k][c][0][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] += (W[k + 1][c][2][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[11][host_j] += (W[k + 1][c][1][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 1][c][0][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[19][host_j] += (W[k + 2][c][2][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[20][host_j] += (W[k + 2][c][1][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[21][host_j] += (W[k + 2][c][0][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] += (W[k][c][2][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k][c][1][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[3][host_j] += (W[k][c][0][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] += (W[k + 1][c][2][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[11][host_j] += (W[k + 1][c][1][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 1][c][0][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[19][host_j] += (W[k + 2][c][2][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[20][host_j] += (W[k + 2][c][1][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[21][host_j] += (W[k + 2][c][0][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] += (W[k][c][2][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k][c][1][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[3][host_j] += (W[k][c][0][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] += (W[k + 1][c][2][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[11][host_j] += (W[k + 1][c][1][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 1][c][0][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[19][host_j] += (W[k + 2][c][2][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[20][host_j] += (W[k + 2][c][1][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[21][host_j] += (W[k + 2][c][0][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k][c][2][0]) * host_v[29][host_j];
{ float host_tail = I[0][c][oj + 4][(lbv) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[27][host_j] = host_v[29][host_j+1]; host_v[27][vl-1] = host_tail; }
{ float host_tail = I[0][c][oj + 4][(lbv + 1) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[28][host_j] = host_v[27][host_j+1]; host_v[28][vl-1] = host_tail; }
{ float *host_ptr = &I[0][c][oj + 5][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[30][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[3][host_j] += (W[k][c][1][0]) * host_v[29][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k][c][0][0]) * host_v[29][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[11][host_j] += (W[k + 1][c][2][0]) * host_v[29][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 1][c][1][0]) * host_v[29][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[13][host_j] += (W[k + 1][c][0][0]) * host_v[29][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[20][host_j] += (W[k + 2][c][2][0]) * host_v[29][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[21][host_j] += (W[k + 2][c][1][0]) * host_v[29][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[22][host_j] += (W[k + 2][c][0][0]) * host_v[29][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k][c][2][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[3][host_j] += (W[k][c][1][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k][c][0][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[11][host_j] += (W[k + 1][c][2][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 1][c][1][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[13][host_j] += (W[k + 1][c][0][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[20][host_j] += (W[k + 2][c][2][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[21][host_j] += (W[k + 2][c][1][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[22][host_j] += (W[k + 2][c][0][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k][c][2][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[3][host_j] += (W[k][c][1][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k][c][0][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[11][host_j] += (W[k + 1][c][2][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 1][c][1][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[13][host_j] += (W[k + 1][c][0][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[20][host_j] += (W[k + 2][c][2][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[21][host_j] += (W[k + 2][c][1][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[22][host_j] += (W[k + 2][c][0][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[3][host_j] += (W[k][c][2][0]) * host_v[30][host_j];
{ float host_tail = I[0][c][oj + 5][(lbv) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[27][host_j] = host_v[30][host_j+1]; host_v[27][vl-1] = host_tail; }
{ float host_tail = I[0][c][oj + 5][(lbv + 1) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[28][host_j] = host_v[27][host_j+1]; host_v[28][vl-1] = host_tail; }
{ float *host_ptr = &I[0][c][oj + 6][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[29][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k][c][1][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[5][host_j] += (W[k][c][0][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 1][c][2][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[13][host_j] += (W[k + 1][c][1][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[14][host_j] += (W[k + 1][c][0][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[21][host_j] += (W[k + 2][c][2][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[22][host_j] += (W[k + 2][c][1][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[23][host_j] += (W[k + 2][c][0][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[3][host_j] += (W[k][c][2][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k][c][1][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[5][host_j] += (W[k][c][0][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 1][c][2][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[13][host_j] += (W[k + 1][c][1][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[14][host_j] += (W[k + 1][c][0][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[21][host_j] += (W[k + 2][c][2][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[22][host_j] += (W[k + 2][c][1][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[23][host_j] += (W[k + 2][c][0][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[3][host_j] += (W[k][c][2][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k][c][1][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[5][host_j] += (W[k][c][0][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 1][c][2][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[13][host_j] += (W[k + 1][c][1][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[14][host_j] += (W[k + 1][c][0][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[21][host_j] += (W[k + 2][c][2][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[22][host_j] += (W[k + 2][c][1][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[23][host_j] += (W[k + 2][c][0][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k][c][2][0]) * host_v[29][host_j];
{ float host_tail = I[0][c][oj + 6][(lbv) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[27][host_j] = host_v[29][host_j+1]; host_v[27][vl-1] = host_tail; }
{ float host_tail = I[0][c][oj + 6][(lbv + 1) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[28][host_j] = host_v[27][host_j+1]; host_v[28][vl-1] = host_tail; }
{ float *host_ptr = &I[0][c][oj + 7][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[30][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[5][host_j] += (W[k][c][1][0]) * host_v[29][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k][c][0][0]) * host_v[29][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[13][host_j] += (W[k + 1][c][2][0]) * host_v[29][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[14][host_j] += (W[k + 1][c][1][0]) * host_v[29][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[15][host_j] += (W[k + 1][c][0][0]) * host_v[29][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[22][host_j] += (W[k + 2][c][2][0]) * host_v[29][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[23][host_j] += (W[k + 2][c][1][0]) * host_v[29][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[24][host_j] += (W[k + 2][c][0][0]) * host_v[29][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k][c][2][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[5][host_j] += (W[k][c][1][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k][c][0][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[13][host_j] += (W[k + 1][c][2][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[14][host_j] += (W[k + 1][c][1][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[15][host_j] += (W[k + 1][c][0][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[22][host_j] += (W[k + 2][c][2][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[23][host_j] += (W[k + 2][c][1][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[24][host_j] += (W[k + 2][c][0][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k][c][2][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[5][host_j] += (W[k][c][1][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k][c][0][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[13][host_j] += (W[k + 1][c][2][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[14][host_j] += (W[k + 1][c][1][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[15][host_j] += (W[k + 1][c][0][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[22][host_j] += (W[k + 2][c][2][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[23][host_j] += (W[k + 2][c][1][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[24][host_j] += (W[k + 2][c][0][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[5][host_j] += (W[k][c][2][0]) * host_v[30][host_j];
{ float host_tail = I[0][c][oj + 7][(lbv) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[27][host_j] = host_v[30][host_j+1]; host_v[27][vl-1] = host_tail; }
{ float host_tail = I[0][c][oj + 7][(lbv + 1) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[28][host_j] = host_v[27][host_j+1]; host_v[28][vl-1] = host_tail; }
{ float *host_ptr = &I[0][c][oj + 8][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[29][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k][c][1][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[7][host_j] += (W[k][c][0][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[14][host_j] += (W[k + 1][c][2][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[15][host_j] += (W[k + 1][c][1][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[16][host_j] += (W[k + 1][c][0][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[23][host_j] += (W[k + 2][c][2][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[24][host_j] += (W[k + 2][c][1][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[25][host_j] += (W[k + 2][c][0][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[5][host_j] += (W[k][c][2][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k][c][1][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[7][host_j] += (W[k][c][0][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[14][host_j] += (W[k + 1][c][2][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[15][host_j] += (W[k + 1][c][1][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[16][host_j] += (W[k + 1][c][0][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[23][host_j] += (W[k + 2][c][2][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[24][host_j] += (W[k + 2][c][1][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[25][host_j] += (W[k + 2][c][0][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[5][host_j] += (W[k][c][2][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k][c][1][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[7][host_j] += (W[k][c][0][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[14][host_j] += (W[k + 1][c][2][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[15][host_j] += (W[k + 1][c][1][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[16][host_j] += (W[k + 1][c][0][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[23][host_j] += (W[k + 2][c][2][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[24][host_j] += (W[k + 2][c][1][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[25][host_j] += (W[k + 2][c][0][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k][c][2][0]) * host_v[29][host_j];
{ float host_tail = I[0][c][oj + 8][(lbv) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[27][host_j] = host_v[29][host_j+1]; host_v[27][vl-1] = host_tail; }
{ float host_tail = I[0][c][oj + 8][(lbv + 1) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[28][host_j] = host_v[27][host_j+1]; host_v[28][vl-1] = host_tail; }
{ float *host_ptr = &I[0][c][oj + 9][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[30][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[7][host_j] += (W[k][c][1][0]) * host_v[29][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k][c][0][0]) * host_v[29][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[15][host_j] += (W[k + 1][c][2][0]) * host_v[29][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[16][host_j] += (W[k + 1][c][1][0]) * host_v[29][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[17][host_j] += (W[k + 1][c][0][0]) * host_v[29][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[24][host_j] += (W[k + 2][c][2][0]) * host_v[29][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[25][host_j] += (W[k + 2][c][1][0]) * host_v[29][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[26][host_j] += (W[k + 2][c][0][0]) * host_v[29][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k][c][2][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[7][host_j] += (W[k][c][1][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k][c][0][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[15][host_j] += (W[k + 1][c][2][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[16][host_j] += (W[k + 1][c][1][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[17][host_j] += (W[k + 1][c][0][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[24][host_j] += (W[k + 2][c][2][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[25][host_j] += (W[k + 2][c][1][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[26][host_j] += (W[k + 2][c][0][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k][c][2][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[7][host_j] += (W[k][c][1][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k][c][0][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[15][host_j] += (W[k + 1][c][2][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[16][host_j] += (W[k + 1][c][1][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[17][host_j] += (W[k + 1][c][0][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[24][host_j] += (W[k + 2][c][2][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[25][host_j] += (W[k + 2][c][1][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[26][host_j] += (W[k + 2][c][0][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[7][host_j] += (W[k][c][2][0]) * host_v[30][host_j];
{ float host_tail = I[0][c][oj + 9][(lbv) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[27][host_j] = host_v[30][host_j+1]; host_v[27][vl-1] = host_tail; }
{ float host_tail = I[0][c][oj + 9][(lbv + 1) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[28][host_j] = host_v[27][host_j+1]; host_v[28][vl-1] = host_tail; }
{ float *host_ptr = &I[0][c][oj + 10][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[29][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k][c][1][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[16][host_j] += (W[k + 1][c][2][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[17][host_j] += (W[k + 1][c][1][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[25][host_j] += (W[k + 2][c][2][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[26][host_j] += (W[k + 2][c][1][0]) * host_v[30][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[7][host_j] += (W[k][c][2][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k][c][1][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[16][host_j] += (W[k + 1][c][2][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[17][host_j] += (W[k + 1][c][1][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[25][host_j] += (W[k + 2][c][2][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[26][host_j] += (W[k + 2][c][1][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[7][host_j] += (W[k][c][2][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k][c][1][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[16][host_j] += (W[k + 1][c][2][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[17][host_j] += (W[k + 1][c][1][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[25][host_j] += (W[k + 2][c][2][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[26][host_j] += (W[k + 2][c][1][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k][c][2][0]) * host_v[29][host_j];
{ float host_tail = I[0][c][oj + 10][(lbv) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[27][host_j] = host_v[29][host_j+1]; host_v[27][vl-1] = host_tail; }
{ float host_tail = I[0][c][oj + 10][(lbv + 1) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[28][host_j] = host_v[27][host_j+1]; host_v[28][vl-1] = host_tail; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[17][host_j] += (W[k + 1][c][2][0]) * host_v[29][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[26][host_j] += (W[k + 2][c][2][0]) * host_v[29][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k][c][2][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[17][host_j] += (W[k + 1][c][2][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[26][host_j] += (W[k + 2][c][2][1]) * host_v[27][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k][c][2][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[17][host_j] += (W[k + 1][c][2][2]) * host_v[28][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[26][host_j] += (W[k + 2][c][2][2]) * host_v[28][host_j];
        }
{ float *host_ptr = &O[0][k][oj][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[0][host_j]; }
{ float *host_ptr = &O[0][k][oj + 1][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[1][host_j]; }
{ float *host_ptr = &O[0][k][oj + 2][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[2][host_j]; }
{ float *host_ptr = &O[0][k][oj + 3][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[3][host_j]; }
{ float *host_ptr = &O[0][k][oj + 4][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[4][host_j]; }
{ float *host_ptr = &O[0][k][oj + 5][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[5][host_j]; }
{ float *host_ptr = &O[0][k][oj + 6][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[6][host_j]; }
{ float *host_ptr = &O[0][k][oj + 7][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[7][host_j]; }
{ float *host_ptr = &O[0][k][oj + 8][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[8][host_j]; }
{ float *host_ptr = &O[0][k + 1][oj][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[9][host_j]; }
{ float *host_ptr = &O[0][k + 1][oj + 1][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[10][host_j]; }
{ float *host_ptr = &O[0][k + 1][oj + 2][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[11][host_j]; }
{ float *host_ptr = &O[0][k + 1][oj + 3][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[12][host_j]; }
{ float *host_ptr = &O[0][k + 1][oj + 4][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[13][host_j]; }
{ float *host_ptr = &O[0][k + 1][oj + 5][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[14][host_j]; }
{ float *host_ptr = &O[0][k + 1][oj + 6][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[15][host_j]; }
{ float *host_ptr = &O[0][k + 1][oj + 7][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[16][host_j]; }
{ float *host_ptr = &O[0][k + 1][oj + 8][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[17][host_j]; }
{ float *host_ptr = &O[0][k + 2][oj][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[18][host_j]; }
{ float *host_ptr = &O[0][k + 2][oj + 1][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[19][host_j]; }
{ float *host_ptr = &O[0][k + 2][oj + 2][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[20][host_j]; }
{ float *host_ptr = &O[0][k + 2][oj + 3][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[21][host_j]; }
{ float *host_ptr = &O[0][k + 2][oj + 4][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[22][host_j]; }
{ float *host_ptr = &O[0][k + 2][oj + 5][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[23][host_j]; }
{ float *host_ptr = &O[0][k + 2][oj + 6][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[24][host_j]; }
{ float *host_ptr = &O[0][k + 2][oj + 7][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[25][host_j]; }
{ float *host_ptr = &O[0][k + 2][oj + 8][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[26][host_j]; }
      }
    }
    for (; oj < P; oj++) { // the last P % 9 rows, one at a time
      for (lbv = 0; lbv < Q; lbv += (long)vl) {
        avl = (size_t)(Q - lbv);
vl = avl < HOST_VLEN / 32 * 1 ? avl : HOST_VLEN / 32 * 1;
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] = bias[k];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] = bias[k + 1];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] = bias[k + 2];
        for (c = 0; c < C; c++) {
{ float *host_ptr = &I[0][c][oj][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[3][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][0][0]) * host_v[3][host_j];
{ float host_tail = I[0][c][oj][(lbv) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[4][host_j] = host_v[3][host_j+1]; host_v[4][vl-1] = host_tail; }
{ float host_tail = I[0][c][oj][(lbv + 1) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[5][host_j] = host_v[4][host_j+1]; host_v[5][vl-1] = host_tail; }
{ float *host_ptr = &I[0][c][oj + 1][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] += (W[k + 1][c][0][0]) * host_v[3][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k + 2][c][0][0]) * host_v[3][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][0][1]) * host_v[4][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] += (W[k + 1][c][0][1]) * host_v[4][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k + 2][c][0][1]) * host_v[4][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][0][2]) * host_v[5][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] += (W[k + 1][c][0][2]) * host_v[5][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k + 2][c][0][2]) * host_v[5][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][1][0]) * host_v[6][host_j];
{ float host_tail = I[0][c][oj + 1][(lbv) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[3][host_j] = host_v[6][host_j+1]; host_v[3][vl-1] = host_tail; }
{ float host_tail = I[0][c][oj + 1][(lbv + 1) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[4][host_j] = host_v[3][host_j+1]; host_v[4][vl-1] = host_tail; }
{ float *host_ptr = &I[0][c][oj + 2][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[5][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] += (W[k + 1][c][1][0]) * host_v[6][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k + 2][c][1][0]) * host_v[6][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][1][1]) * host_v[3][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] += (W[k + 1][c][1][1]) * host_v[3][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k + 2][c][1][1]) * host_v[3][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][1][2]) * host_v[4][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] += (W[k + 1][c][1][2]) * host_v[4][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k + 2][c][1][2]) * host_v[4][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][2][0]) * host_v[5][host_j];
{ float host_tail = I[0][c][oj + 2][(lbv) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[3][host_j] = host_v[5][host_j+1]; host_v[3][vl-1] = host_tail; }
{ float host_tail = I[0][c][oj + 2][(lbv + 1) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[4][host_j] = host_v[3][host_j+1]; host_v[4][vl-1] = host_tail; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] += (W[k + 1][c][2][0]) * host_v[5][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k + 2][c][2][0]) * host_v[5][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][2][1]) * host_v[3][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] += (W[k + 1][c][2][1]) * host_v[3][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k + 2][c][2][1]) * host_v[3][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][2][2]) * host_v[4][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] += (W[k + 1][c][2][2]) * host_v[4][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k + 2][c][2][2]) * host_v[4][host_j];
        }
{ float *host_ptr = &O[0][k][oj][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[0][host_j]; }
{ float *host_ptr = &O[0][k + 1][oj][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[1][host_j]; }
{ float *host_ptr = &O[0][k + 2][oj][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[2][host_j]; }
      }
    }
  }
  for (; k < K; k++) { // the last K % 3 channels, one at a time
    for (oj = 0; oj + 9 <= P; oj += 9) {
      for (lbv = 0; lbv < Q; lbv += (long)vl) {
        avl = (size_t)(Q - lbv);
vl = avl < HOST_VLEN / 32 * 1 ? avl : HOST_VLEN / 32 * 1;
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] = bias[k];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] = bias[k];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] = bias[k];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[3][host_j] = bias[k];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] = bias[k];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[5][host_j] = bias[k];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] = bias[k];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[7][host_j] = bias[k];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] = bias[k];
        for (c = 0; c < C; c++) {
{ float *host_ptr = &I[0][c][oj][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[9][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][0][0]) * host_v[9][host_j];
{ float host_tail = I[0][c][oj][(lbv) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[10][host_j] = host_v[9][host_j+1]; host_v[10][vl-1] = host_tail; }
{ float host_tail = I[0][c][oj][(lbv + 1) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[11][host_j] = host_v[10][host_j+1]; host_v[11][vl-1] = host_tail; }
{ float *host_ptr = &I[0][c][oj + 1][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][0][1]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][0][2]) * host_v[11][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][1][0]) * host_v[12][host_j];
{ float host_tail = I[0][c][oj + 1][(lbv) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[9][host_j] = host_v[12][host_j+1]; host_v[9][vl-1] = host_tail; }
{ float host_tail = I[0][c][oj + 1][(lbv + 1) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[10][host_j] = host_v[9][host_j+1]; host_v[10][vl-1] = host_tail; }
{ float *host_ptr = &I[0][c][oj + 2][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[11][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] += (W[k][c][0][0]) * host_v[12][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][1][1]) * host_v[9][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] += (W[k][c][0][1]) * host_v[9][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][1][2]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] += (W[k][c][0][2]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][2][0]) * host_v[11][host_j];
{ float host_tail = I[0][c][oj + 2][(lbv) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[9][host_j] = host_v[11][host_j+1]; host_v[9][vl-1] = host_tail; }
{ float host_tail = I[0][c][oj + 2][(lbv + 1) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[10][host_j] = host_v[9][host_j+1]; host_v[10][vl-1] = host_tail; }
{ float *host_ptr = &I[0][c][oj + 3][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] += (W[k][c][1][0]) * host_v[11][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k][c][0][0]) * host_v[11][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][2][1]) * host_v[9][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] += (W[k][c][1][1]) * host_v[9][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k][c][0][1]) * host_v[9][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][2][2]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] += (W[k][c][1][2]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k][c][0][2]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] += (W[k][c][2][0]) * host_v[12][host_j];
{ float host_tail = I[0][c][oj + 3][(lbv) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[9][host_j] = host_v[12][host_j+1]; host_v[9][vl-1] = host_tail; }
{ float host_tail = I[0][c][oj + 3][(lbv + 1) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[10][host_j] = host_v[9][host_j+1]; host_v[10][vl-1] = host_tail; }
{ float *host_ptr = &I[0][c][oj + 4][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[11][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k][c][1][0]) * host_v[12][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[3][host_j] += (W[k][c][0][0]) * host_v[12][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] += (W[k][c][2][1]) * host_v[9][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k][c][1][1]) * host_v[9][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[3][host_j] += (W[k][c][0][1]) * host_v[9][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] += (W[k][c][2][2]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k][c][1][2]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[3][host_j] += (W[k][c][0][2]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k][c][2][0]) * host_v[11][host_j];
{ float host_tail = I[0][c][oj + 4][(lbv) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[9][host_j] = host_v[11][host_j+1]; host_v[9][vl-1] = host_tail; }
{ float host_tail = I[0][c][oj + 4][(lbv + 1) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[10][host_j] = host_v[9][host_j+1]; host_v[10][vl-1] = host_tail; }
{ float *host_ptr = &I[0][c][oj + 5][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[3][host_j] += (W[k][c][1][0]) * host_v[11][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k][c][0][0]) * host_v[11][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k][c][2][1]) * host_v[9][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[3][host_j] += (W[k][c][1][1]) * host_v[9][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k][c][0][1]) * host_v[9][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k][c][2][2]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[3][host_j] += (W[k][c][1][2]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k][c][0][2]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[3][host_j] += (W[k][c][2][0]) * host_v[12][host_j];
{ float host_tail = I[0][c][oj + 5][(lbv) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[9][host_j] = host_v[12][host_j+1]; host_v[9][vl-1] = host_tail; }
{ float host_tail = I[0][c][oj + 5][(lbv + 1) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[10][host_j] = host_v[9][host_j+1]; host_v[10][vl-1] = host_tail; }
{ float *host_ptr = &I[0][c][oj + 6][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[11][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k][c][1][0]) * host_v[12][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[5][host_j] += (W[k][c][0][0]) * host_v[12][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[3][host_j] += (W[k][c][2][1]) * host_v[9][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k][c][1][1]) * host_v[9][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[5][host_j] += (W[k][c][0][1]) * host_v[9][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[3][host_j] += (W[k][c][2][2]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k][c][1][2]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[5][host_j] += (W[k][c][0][2]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k][c][2][0]) * host_v[11][host_j];
{ float host_tail = I[0][c][oj + 6][(lbv) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[9][host_j] = host_v[11][host_j+1]; host_v[9][vl-1] = host_tail; }
{ float host_tail = I[0][c][oj + 6][(lbv + 1) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[10][host_j] = host_v[9][host_j+1]; host_v[10][vl-1] = host_tail; }
{ float *host_ptr = &I[0][c][oj + 7][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[5][host_j] += (W[k][c][1][0]) * host_v[11][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k][c][0][0]) * host_v[11][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k][c][2][1]) * host_v[9][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[5][host_j] += (W[k][c][1][1]) * host_v[9][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k][c][0][1]) * host_v[9][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k][c][2][2]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[5][host_j] += (W[k][c][1][2]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k][c][0][2]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[5][host_j] += (W[k][c][2][0]) * host_v[12][host_j];
{ float host_tail = I[0][c][oj + 7][(lbv) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[9][host_j] = host_v[12][host_j+1]; host_v[9][vl-1] = host_tail; }
{ float host_tail = I[0][c][oj + 7][(lbv + 1) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[10][host_j] = host_v[9][host_j+1]; host_v[10][vl-1] = host_tail; }
{ float *host_ptr = &I[0][c][oj + 8][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[11][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k][c][1][0]) * host_v[12][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[7][host_j] += (W[k][c][0][0]) * host_v[12][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[5][host_j] += (W[k][c][2][1]) * host_v[9][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k][c][1][1]) * host_v[9][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[7][host_j] += (W[k][c][0][1]) * host_v[9][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[5][host_j] += (W[k][c][2][2]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k][c][1][2]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[7][host_j] += (W[k][c][0][2]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k][c][2][0]) * host_v[11][host_j];
{ float host_tail = I[0][c][oj + 8][(lbv) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[9][host_j] = host_v[11][host_j+1]; host_v[9][vl-1] = host_tail; }
{ float host_tail = I[0][c][oj + 8][(lbv + 1) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[10][host_j] = host_v[9][host_j+1]; host_v[10][vl-1] = host_tail; }
{ float *host_ptr = &I[0][c][oj + 9][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[7][host_j] += (W[k][c][1][0]) * host_v[11][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k][c][0][0]) * host_v[11][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k][c][2][1]) * host_v[9][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[7][host_j] += (W[k][c][1][1]) * host_v[9][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k][c][0][1]) * host_v[9][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k][c][2][2]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[7][host_j] += (W[k][c][1][2]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k][c][0][2]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[7][host_j] += (W[k][c][2][0]) * host_v[12][host_j];
{ float host_tail = I[0][c][oj + 9][(lbv) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[9][host_j] = host_v[12][host_j+1]; host_v[9][vl-1] = host_tail; }
{ float host_tail = I[0][c][oj + 9][(lbv + 1) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[10][host_j] = host_v[9][host_j+1]; host_v[10][vl-1] = host_tail; }
{ float *host_ptr = &I[0][c][oj + 10][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[11][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k][c][1][0]) * host_v[12][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[7][host_j] += (W[k][c][2][1]) * host_v[9][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k][c][1][1]) * host_v[9][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[7][host_j] += (W[k][c][2][2]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k][c][1][2]) * host_v[10][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k][c][2][0]) * host_v[11][host_j];
{ float host_tail = I[0][c][oj + 10][(lbv) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[9][host_j] = host_v[11][host_j+1]; host_v[9][vl-1] = host_tail; }
{ float host_tail = I[0][c][oj + 10][(lbv + 1) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[10][host_j] = host_v[9][host_j+1]; host_v[10][vl-1] = host_tail; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k][c][2][1]) * host_v[9][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k][c][2][2]) * host_v[10][host_j];
        }
{ float *host_ptr = &O[0][k][oj][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[0][host_j]; }
{ float *host_ptr = &O[0][k][oj + 1][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[1][host_j]; }
{ float *host_ptr = &O[0][k][oj + 2][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[2][host_j]; }
{ float *host_ptr = &O[0][k][oj + 3][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[3][host_j]; }
{ float *host_ptr = &O[0][k][oj + 4][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[4][host_j]; }
{ float *host_ptr = &O[0][k][oj + 5][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[5][host_j]; }
{ float *host_ptr = &O[0][k][oj + 6][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[6][host_j]; }
{ float *host_ptr = &O[0][k][oj + 7][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[7][host_j]; }
{ float *host_ptr = &O[0][k][oj + 8][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[8][host_j]; }
      }
    }
    for (; oj < P; oj++) { // the last P % 9 rows, one at a time
      for (lbv = 0; lbv < Q; lbv += (long)vl) {
        avl = (size_t)(Q - lbv);
vl = avl < HOST_VLEN / 32 * 1 ? avl : HOST_VLEN / 32 * 1;
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] = bias[k];
        for (c = 0; c < C; c++) {
{ float *host_ptr = &I[0][c][oj][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][0][0]) * host_v[1][host_j];
{ float host_tail = I[0][c][oj][(lbv) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[2][host_j] = host_v[1][host_j+1]; host_v[2][vl-1] = host_tail; }
{ float host_tail = I[0][c][oj][(lbv + 1) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[3][host_j] = host_v[2][host_j+1]; host_v[3][vl-1] = host_tail; }
{ float *host_ptr = &I[0][c][oj + 1][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][0][1]) * host_v[2][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][0][2]) * host_v[3][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][1][0]) * host_v[4][host_j];
{ float host_tail = I[0][c][oj + 1][(lbv) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[1][host_j] = host_v[4][host_j+1]; host_v[1][vl-1] = host_tail; }
{ float host_tail = I[0][c][oj + 1][(lbv + 1) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[2][host_j] = host_v[1][host_j+1]; host_v[2][vl-1] = host_tail; }
{ float *host_ptr = &I[0][c][oj + 2][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[3][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][1][1]) * host_v[1][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][1][2]) * host_v[2][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][2][0]) * host_v[3][host_j];
{ float host_tail = I[0][c][oj + 2][(lbv) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[1][host_j] = host_v[3][host_j+1]; host_v[1][vl-1] = host_tail; }
{ float host_tail = I[0][c][oj + 2][(lbv + 1) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[2][host_j] = host_v[1][host_j+1]; host_v[2][vl-1] = host_tail; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][2][1]) * host_v[1][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][2][2]) * host_v[2][host_j];
        }
{ float *host_ptr = &O[0][k][oj][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[0][host_j]; }
      }
    }
  }
}
