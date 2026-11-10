// Regenerated for conv2_2 from the selected conv1_2 recipe.
#include "dse.h"
#if K != 64 || C != 64 || P != 16
#error "wrong convolution shape"
#endif
// LMUL=1 Uk=16 Up=1 Uc=1 input=slides: 16 sums in v0..v15, inputs from v16
void dse_g_m1_k16_p1_c1_sl(void)
{
  int k, oj, c;
  long lbv;
  size_t avl, vl;
  float host_v[32][2048];
  for (k = 0; k + 16 <= K; k += 16) {
    for (oj = 0; oj < P; oj++) {
      for (lbv = 0; lbv < Q; lbv += (long)vl) {
        avl = (size_t)(Q - lbv);
vl = avl < HOST_VLEN / 32 * 1 ? avl : HOST_VLEN / 32 * 1;
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] = bias[k];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] = bias[k + 1];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] = bias[k + 2];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[3][host_j] = bias[k + 3];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] = bias[k + 4];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[5][host_j] = bias[k + 5];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] = bias[k + 6];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[7][host_j] = bias[k + 7];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] = bias[k + 8];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[9][host_j] = bias[k + 9];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] = bias[k + 10];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[11][host_j] = bias[k + 11];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] = bias[k + 12];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[13][host_j] = bias[k + 13];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[14][host_j] = bias[k + 14];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[15][host_j] = bias[k + 15];
        for (c = 0; c < C; c++) {
{ float *host_ptr = &I[0][c][oj][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[16][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][0][0]) * host_v[16][host_j];
{ float host_tail = I[0][c][oj][(lbv) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[17][host_j] = host_v[16][host_j+1]; host_v[17][vl-1] = host_tail; }
{ float host_tail = I[0][c][oj][(lbv + 1) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[18][host_j] = host_v[17][host_j+1]; host_v[18][vl-1] = host_tail; }
{ float *host_ptr = &I[0][c][oj + 1][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[19][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] += (W[k + 1][c][0][0]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k + 2][c][0][0]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[3][host_j] += (W[k + 3][c][0][0]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k + 4][c][0][0]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[5][host_j] += (W[k + 5][c][0][0]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k + 6][c][0][0]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[7][host_j] += (W[k + 7][c][0][0]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k + 8][c][0][0]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[9][host_j] += (W[k + 9][c][0][0]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] += (W[k + 10][c][0][0]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[11][host_j] += (W[k + 11][c][0][0]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 12][c][0][0]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[13][host_j] += (W[k + 13][c][0][0]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[14][host_j] += (W[k + 14][c][0][0]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[15][host_j] += (W[k + 15][c][0][0]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][0][1]) * host_v[17][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] += (W[k + 1][c][0][1]) * host_v[17][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k + 2][c][0][1]) * host_v[17][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[3][host_j] += (W[k + 3][c][0][1]) * host_v[17][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k + 4][c][0][1]) * host_v[17][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[5][host_j] += (W[k + 5][c][0][1]) * host_v[17][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k + 6][c][0][1]) * host_v[17][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[7][host_j] += (W[k + 7][c][0][1]) * host_v[17][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k + 8][c][0][1]) * host_v[17][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[9][host_j] += (W[k + 9][c][0][1]) * host_v[17][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] += (W[k + 10][c][0][1]) * host_v[17][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[11][host_j] += (W[k + 11][c][0][1]) * host_v[17][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 12][c][0][1]) * host_v[17][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[13][host_j] += (W[k + 13][c][0][1]) * host_v[17][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[14][host_j] += (W[k + 14][c][0][1]) * host_v[17][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[15][host_j] += (W[k + 15][c][0][1]) * host_v[17][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][0][2]) * host_v[18][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] += (W[k + 1][c][0][2]) * host_v[18][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k + 2][c][0][2]) * host_v[18][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[3][host_j] += (W[k + 3][c][0][2]) * host_v[18][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k + 4][c][0][2]) * host_v[18][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[5][host_j] += (W[k + 5][c][0][2]) * host_v[18][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k + 6][c][0][2]) * host_v[18][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[7][host_j] += (W[k + 7][c][0][2]) * host_v[18][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k + 8][c][0][2]) * host_v[18][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[9][host_j] += (W[k + 9][c][0][2]) * host_v[18][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] += (W[k + 10][c][0][2]) * host_v[18][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[11][host_j] += (W[k + 11][c][0][2]) * host_v[18][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 12][c][0][2]) * host_v[18][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[13][host_j] += (W[k + 13][c][0][2]) * host_v[18][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[14][host_j] += (W[k + 14][c][0][2]) * host_v[18][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[15][host_j] += (W[k + 15][c][0][2]) * host_v[18][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][1][0]) * host_v[19][host_j];
{ float host_tail = I[0][c][oj + 1][(lbv) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[16][host_j] = host_v[19][host_j+1]; host_v[16][vl-1] = host_tail; }
{ float host_tail = I[0][c][oj + 1][(lbv + 1) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[17][host_j] = host_v[16][host_j+1]; host_v[17][vl-1] = host_tail; }
{ float *host_ptr = &I[0][c][oj + 2][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[18][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] += (W[k + 1][c][1][0]) * host_v[19][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k + 2][c][1][0]) * host_v[19][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[3][host_j] += (W[k + 3][c][1][0]) * host_v[19][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k + 4][c][1][0]) * host_v[19][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[5][host_j] += (W[k + 5][c][1][0]) * host_v[19][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k + 6][c][1][0]) * host_v[19][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[7][host_j] += (W[k + 7][c][1][0]) * host_v[19][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k + 8][c][1][0]) * host_v[19][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[9][host_j] += (W[k + 9][c][1][0]) * host_v[19][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] += (W[k + 10][c][1][0]) * host_v[19][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[11][host_j] += (W[k + 11][c][1][0]) * host_v[19][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 12][c][1][0]) * host_v[19][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[13][host_j] += (W[k + 13][c][1][0]) * host_v[19][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[14][host_j] += (W[k + 14][c][1][0]) * host_v[19][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[15][host_j] += (W[k + 15][c][1][0]) * host_v[19][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][1][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] += (W[k + 1][c][1][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k + 2][c][1][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[3][host_j] += (W[k + 3][c][1][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k + 4][c][1][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[5][host_j] += (W[k + 5][c][1][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k + 6][c][1][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[7][host_j] += (W[k + 7][c][1][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k + 8][c][1][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[9][host_j] += (W[k + 9][c][1][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] += (W[k + 10][c][1][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[11][host_j] += (W[k + 11][c][1][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 12][c][1][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[13][host_j] += (W[k + 13][c][1][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[14][host_j] += (W[k + 14][c][1][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[15][host_j] += (W[k + 15][c][1][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][1][2]) * host_v[17][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] += (W[k + 1][c][1][2]) * host_v[17][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k + 2][c][1][2]) * host_v[17][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[3][host_j] += (W[k + 3][c][1][2]) * host_v[17][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k + 4][c][1][2]) * host_v[17][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[5][host_j] += (W[k + 5][c][1][2]) * host_v[17][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k + 6][c][1][2]) * host_v[17][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[7][host_j] += (W[k + 7][c][1][2]) * host_v[17][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k + 8][c][1][2]) * host_v[17][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[9][host_j] += (W[k + 9][c][1][2]) * host_v[17][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] += (W[k + 10][c][1][2]) * host_v[17][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[11][host_j] += (W[k + 11][c][1][2]) * host_v[17][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 12][c][1][2]) * host_v[17][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[13][host_j] += (W[k + 13][c][1][2]) * host_v[17][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[14][host_j] += (W[k + 14][c][1][2]) * host_v[17][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[15][host_j] += (W[k + 15][c][1][2]) * host_v[17][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][2][0]) * host_v[18][host_j];
{ float host_tail = I[0][c][oj + 2][(lbv) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[16][host_j] = host_v[18][host_j+1]; host_v[16][vl-1] = host_tail; }
{ float host_tail = I[0][c][oj + 2][(lbv + 1) + (long)vl]; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[17][host_j] = host_v[16][host_j+1]; host_v[17][vl-1] = host_tail; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] += (W[k + 1][c][2][0]) * host_v[18][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k + 2][c][2][0]) * host_v[18][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[3][host_j] += (W[k + 3][c][2][0]) * host_v[18][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k + 4][c][2][0]) * host_v[18][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[5][host_j] += (W[k + 5][c][2][0]) * host_v[18][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k + 6][c][2][0]) * host_v[18][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[7][host_j] += (W[k + 7][c][2][0]) * host_v[18][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k + 8][c][2][0]) * host_v[18][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[9][host_j] += (W[k + 9][c][2][0]) * host_v[18][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] += (W[k + 10][c][2][0]) * host_v[18][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[11][host_j] += (W[k + 11][c][2][0]) * host_v[18][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 12][c][2][0]) * host_v[18][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[13][host_j] += (W[k + 13][c][2][0]) * host_v[18][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[14][host_j] += (W[k + 14][c][2][0]) * host_v[18][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[15][host_j] += (W[k + 15][c][2][0]) * host_v[18][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][2][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] += (W[k + 1][c][2][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k + 2][c][2][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[3][host_j] += (W[k + 3][c][2][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k + 4][c][2][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[5][host_j] += (W[k + 5][c][2][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k + 6][c][2][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[7][host_j] += (W[k + 7][c][2][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k + 8][c][2][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[9][host_j] += (W[k + 9][c][2][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] += (W[k + 10][c][2][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[11][host_j] += (W[k + 11][c][2][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 12][c][2][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[13][host_j] += (W[k + 13][c][2][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[14][host_j] += (W[k + 14][c][2][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[15][host_j] += (W[k + 15][c][2][1]) * host_v[16][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][2][2]) * host_v[17][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] += (W[k + 1][c][2][2]) * host_v[17][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k + 2][c][2][2]) * host_v[17][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[3][host_j] += (W[k + 3][c][2][2]) * host_v[17][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k + 4][c][2][2]) * host_v[17][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[5][host_j] += (W[k + 5][c][2][2]) * host_v[17][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k + 6][c][2][2]) * host_v[17][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[7][host_j] += (W[k + 7][c][2][2]) * host_v[17][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k + 8][c][2][2]) * host_v[17][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[9][host_j] += (W[k + 9][c][2][2]) * host_v[17][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] += (W[k + 10][c][2][2]) * host_v[17][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[11][host_j] += (W[k + 11][c][2][2]) * host_v[17][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 12][c][2][2]) * host_v[17][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[13][host_j] += (W[k + 13][c][2][2]) * host_v[17][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[14][host_j] += (W[k + 14][c][2][2]) * host_v[17][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[15][host_j] += (W[k + 15][c][2][2]) * host_v[17][host_j];
        }
{ float *host_ptr = &O[0][k][oj][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[0][host_j]; }
{ float *host_ptr = &O[0][k + 1][oj][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[1][host_j]; }
{ float *host_ptr = &O[0][k + 2][oj][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[2][host_j]; }
{ float *host_ptr = &O[0][k + 3][oj][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[3][host_j]; }
{ float *host_ptr = &O[0][k + 4][oj][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[4][host_j]; }
{ float *host_ptr = &O[0][k + 5][oj][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[5][host_j]; }
{ float *host_ptr = &O[0][k + 6][oj][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[6][host_j]; }
{ float *host_ptr = &O[0][k + 7][oj][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[7][host_j]; }
{ float *host_ptr = &O[0][k + 8][oj][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[8][host_j]; }
{ float *host_ptr = &O[0][k + 9][oj][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[9][host_j]; }
{ float *host_ptr = &O[0][k + 10][oj][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[10][host_j]; }
{ float *host_ptr = &O[0][k + 11][oj][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[11][host_j]; }
{ float *host_ptr = &O[0][k + 12][oj][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[12][host_j]; }
{ float *host_ptr = &O[0][k + 13][oj][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[13][host_j]; }
{ float *host_ptr = &O[0][k + 14][oj][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[14][host_j]; }
{ float *host_ptr = &O[0][k + 15][oj][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[15][host_j]; }
      }
    }
  }
}
