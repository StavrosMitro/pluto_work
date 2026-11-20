// Regenerated for conv2_2 from the selected conv1_2 recipe.
#include "dse.h"
#if K != 64 || C != 64
#error "wrong convolution shape"
#endif
// LMUL=1 Uk=31 Uc=1 Ur=3 Us=3 input=loads: 31 sums in v0..v30, inputs from v31
void dse_g_m1_k31_c1_r3_s3_ld(void)
{
  int k, c;
  int r = 0, s = 0;
  long lbv;
  size_t avl, vl;
  float host_v[32][2048];
  (void)r; (void)s;
  for (k = 0; k + 31 <= K; k += 31) {
    for (lbv = 0; lbv < S; lbv += (long)vl) {
      avl = (size_t)(S - lbv);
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
for (size_t host_j=0; host_j<vl; ++host_j) host_v[16][host_j] = bias[k + 16];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[17][host_j] = bias[k + 17];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[18][host_j] = bias[k + 18];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[19][host_j] = bias[k + 19];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[20][host_j] = bias[k + 20];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[21][host_j] = bias[k + 21];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[22][host_j] = bias[k + 22];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[23][host_j] = bias[k + 23];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[24][host_j] = bias[k + 24];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[25][host_j] = bias[k + 25];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[26][host_j] = bias[k + 26];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[27][host_j] = bias[k + 27];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[28][host_j] = bias[k + 28];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[29][host_j] = bias[k + 29];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[30][host_j] = bias[k + 30];
      for (c = 0; c < C; c++) {
{ float *host_ptr = &I[0][c][lbv + WP * (0) + (0)]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[31][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][0][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] += (W[k + 1][c][0][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k + 2][c][0][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[3][host_j] += (W[k + 3][c][0][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k + 4][c][0][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[5][host_j] += (W[k + 5][c][0][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k + 6][c][0][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[7][host_j] += (W[k + 7][c][0][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k + 8][c][0][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[9][host_j] += (W[k + 9][c][0][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] += (W[k + 10][c][0][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[11][host_j] += (W[k + 11][c][0][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 12][c][0][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[13][host_j] += (W[k + 13][c][0][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[14][host_j] += (W[k + 14][c][0][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[15][host_j] += (W[k + 15][c][0][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[16][host_j] += (W[k + 16][c][0][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[17][host_j] += (W[k + 17][c][0][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[18][host_j] += (W[k + 18][c][0][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[19][host_j] += (W[k + 19][c][0][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[20][host_j] += (W[k + 20][c][0][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[21][host_j] += (W[k + 21][c][0][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[22][host_j] += (W[k + 22][c][0][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[23][host_j] += (W[k + 23][c][0][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[24][host_j] += (W[k + 24][c][0][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[25][host_j] += (W[k + 25][c][0][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[26][host_j] += (W[k + 26][c][0][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[27][host_j] += (W[k + 27][c][0][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[28][host_j] += (W[k + 28][c][0][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[29][host_j] += (W[k + 29][c][0][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[30][host_j] += (W[k + 30][c][0][0]) * host_v[31][host_j];
{ float *host_ptr = &I[0][c][lbv + WP * (0) + (1)]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[31][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][0][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] += (W[k + 1][c][0][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k + 2][c][0][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[3][host_j] += (W[k + 3][c][0][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k + 4][c][0][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[5][host_j] += (W[k + 5][c][0][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k + 6][c][0][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[7][host_j] += (W[k + 7][c][0][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k + 8][c][0][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[9][host_j] += (W[k + 9][c][0][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] += (W[k + 10][c][0][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[11][host_j] += (W[k + 11][c][0][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 12][c][0][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[13][host_j] += (W[k + 13][c][0][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[14][host_j] += (W[k + 14][c][0][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[15][host_j] += (W[k + 15][c][0][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[16][host_j] += (W[k + 16][c][0][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[17][host_j] += (W[k + 17][c][0][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[18][host_j] += (W[k + 18][c][0][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[19][host_j] += (W[k + 19][c][0][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[20][host_j] += (W[k + 20][c][0][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[21][host_j] += (W[k + 21][c][0][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[22][host_j] += (W[k + 22][c][0][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[23][host_j] += (W[k + 23][c][0][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[24][host_j] += (W[k + 24][c][0][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[25][host_j] += (W[k + 25][c][0][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[26][host_j] += (W[k + 26][c][0][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[27][host_j] += (W[k + 27][c][0][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[28][host_j] += (W[k + 28][c][0][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[29][host_j] += (W[k + 29][c][0][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[30][host_j] += (W[k + 30][c][0][1]) * host_v[31][host_j];
{ float *host_ptr = &I[0][c][lbv + WP * (0) + (2)]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[31][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][0][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] += (W[k + 1][c][0][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k + 2][c][0][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[3][host_j] += (W[k + 3][c][0][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k + 4][c][0][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[5][host_j] += (W[k + 5][c][0][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k + 6][c][0][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[7][host_j] += (W[k + 7][c][0][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k + 8][c][0][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[9][host_j] += (W[k + 9][c][0][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] += (W[k + 10][c][0][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[11][host_j] += (W[k + 11][c][0][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 12][c][0][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[13][host_j] += (W[k + 13][c][0][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[14][host_j] += (W[k + 14][c][0][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[15][host_j] += (W[k + 15][c][0][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[16][host_j] += (W[k + 16][c][0][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[17][host_j] += (W[k + 17][c][0][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[18][host_j] += (W[k + 18][c][0][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[19][host_j] += (W[k + 19][c][0][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[20][host_j] += (W[k + 20][c][0][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[21][host_j] += (W[k + 21][c][0][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[22][host_j] += (W[k + 22][c][0][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[23][host_j] += (W[k + 23][c][0][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[24][host_j] += (W[k + 24][c][0][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[25][host_j] += (W[k + 25][c][0][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[26][host_j] += (W[k + 26][c][0][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[27][host_j] += (W[k + 27][c][0][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[28][host_j] += (W[k + 28][c][0][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[29][host_j] += (W[k + 29][c][0][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[30][host_j] += (W[k + 30][c][0][2]) * host_v[31][host_j];
{ float *host_ptr = &I[0][c][lbv + WP * (1) + (0)]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[31][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][1][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] += (W[k + 1][c][1][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k + 2][c][1][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[3][host_j] += (W[k + 3][c][1][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k + 4][c][1][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[5][host_j] += (W[k + 5][c][1][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k + 6][c][1][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[7][host_j] += (W[k + 7][c][1][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k + 8][c][1][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[9][host_j] += (W[k + 9][c][1][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] += (W[k + 10][c][1][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[11][host_j] += (W[k + 11][c][1][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 12][c][1][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[13][host_j] += (W[k + 13][c][1][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[14][host_j] += (W[k + 14][c][1][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[15][host_j] += (W[k + 15][c][1][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[16][host_j] += (W[k + 16][c][1][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[17][host_j] += (W[k + 17][c][1][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[18][host_j] += (W[k + 18][c][1][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[19][host_j] += (W[k + 19][c][1][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[20][host_j] += (W[k + 20][c][1][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[21][host_j] += (W[k + 21][c][1][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[22][host_j] += (W[k + 22][c][1][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[23][host_j] += (W[k + 23][c][1][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[24][host_j] += (W[k + 24][c][1][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[25][host_j] += (W[k + 25][c][1][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[26][host_j] += (W[k + 26][c][1][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[27][host_j] += (W[k + 27][c][1][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[28][host_j] += (W[k + 28][c][1][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[29][host_j] += (W[k + 29][c][1][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[30][host_j] += (W[k + 30][c][1][0]) * host_v[31][host_j];
{ float *host_ptr = &I[0][c][lbv + WP * (1) + (1)]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[31][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][1][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] += (W[k + 1][c][1][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k + 2][c][1][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[3][host_j] += (W[k + 3][c][1][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k + 4][c][1][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[5][host_j] += (W[k + 5][c][1][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k + 6][c][1][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[7][host_j] += (W[k + 7][c][1][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k + 8][c][1][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[9][host_j] += (W[k + 9][c][1][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] += (W[k + 10][c][1][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[11][host_j] += (W[k + 11][c][1][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 12][c][1][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[13][host_j] += (W[k + 13][c][1][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[14][host_j] += (W[k + 14][c][1][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[15][host_j] += (W[k + 15][c][1][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[16][host_j] += (W[k + 16][c][1][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[17][host_j] += (W[k + 17][c][1][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[18][host_j] += (W[k + 18][c][1][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[19][host_j] += (W[k + 19][c][1][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[20][host_j] += (W[k + 20][c][1][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[21][host_j] += (W[k + 21][c][1][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[22][host_j] += (W[k + 22][c][1][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[23][host_j] += (W[k + 23][c][1][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[24][host_j] += (W[k + 24][c][1][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[25][host_j] += (W[k + 25][c][1][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[26][host_j] += (W[k + 26][c][1][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[27][host_j] += (W[k + 27][c][1][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[28][host_j] += (W[k + 28][c][1][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[29][host_j] += (W[k + 29][c][1][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[30][host_j] += (W[k + 30][c][1][1]) * host_v[31][host_j];
{ float *host_ptr = &I[0][c][lbv + WP * (1) + (2)]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[31][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][1][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] += (W[k + 1][c][1][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k + 2][c][1][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[3][host_j] += (W[k + 3][c][1][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k + 4][c][1][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[5][host_j] += (W[k + 5][c][1][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k + 6][c][1][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[7][host_j] += (W[k + 7][c][1][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k + 8][c][1][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[9][host_j] += (W[k + 9][c][1][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] += (W[k + 10][c][1][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[11][host_j] += (W[k + 11][c][1][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 12][c][1][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[13][host_j] += (W[k + 13][c][1][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[14][host_j] += (W[k + 14][c][1][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[15][host_j] += (W[k + 15][c][1][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[16][host_j] += (W[k + 16][c][1][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[17][host_j] += (W[k + 17][c][1][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[18][host_j] += (W[k + 18][c][1][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[19][host_j] += (W[k + 19][c][1][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[20][host_j] += (W[k + 20][c][1][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[21][host_j] += (W[k + 21][c][1][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[22][host_j] += (W[k + 22][c][1][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[23][host_j] += (W[k + 23][c][1][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[24][host_j] += (W[k + 24][c][1][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[25][host_j] += (W[k + 25][c][1][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[26][host_j] += (W[k + 26][c][1][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[27][host_j] += (W[k + 27][c][1][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[28][host_j] += (W[k + 28][c][1][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[29][host_j] += (W[k + 29][c][1][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[30][host_j] += (W[k + 30][c][1][2]) * host_v[31][host_j];
{ float *host_ptr = &I[0][c][lbv + WP * (2) + (0)]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[31][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][2][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] += (W[k + 1][c][2][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k + 2][c][2][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[3][host_j] += (W[k + 3][c][2][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k + 4][c][2][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[5][host_j] += (W[k + 5][c][2][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k + 6][c][2][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[7][host_j] += (W[k + 7][c][2][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k + 8][c][2][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[9][host_j] += (W[k + 9][c][2][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] += (W[k + 10][c][2][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[11][host_j] += (W[k + 11][c][2][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 12][c][2][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[13][host_j] += (W[k + 13][c][2][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[14][host_j] += (W[k + 14][c][2][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[15][host_j] += (W[k + 15][c][2][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[16][host_j] += (W[k + 16][c][2][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[17][host_j] += (W[k + 17][c][2][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[18][host_j] += (W[k + 18][c][2][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[19][host_j] += (W[k + 19][c][2][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[20][host_j] += (W[k + 20][c][2][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[21][host_j] += (W[k + 21][c][2][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[22][host_j] += (W[k + 22][c][2][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[23][host_j] += (W[k + 23][c][2][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[24][host_j] += (W[k + 24][c][2][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[25][host_j] += (W[k + 25][c][2][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[26][host_j] += (W[k + 26][c][2][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[27][host_j] += (W[k + 27][c][2][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[28][host_j] += (W[k + 28][c][2][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[29][host_j] += (W[k + 29][c][2][0]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[30][host_j] += (W[k + 30][c][2][0]) * host_v[31][host_j];
{ float *host_ptr = &I[0][c][lbv + WP * (2) + (1)]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[31][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][2][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] += (W[k + 1][c][2][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k + 2][c][2][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[3][host_j] += (W[k + 3][c][2][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k + 4][c][2][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[5][host_j] += (W[k + 5][c][2][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k + 6][c][2][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[7][host_j] += (W[k + 7][c][2][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k + 8][c][2][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[9][host_j] += (W[k + 9][c][2][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] += (W[k + 10][c][2][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[11][host_j] += (W[k + 11][c][2][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 12][c][2][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[13][host_j] += (W[k + 13][c][2][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[14][host_j] += (W[k + 14][c][2][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[15][host_j] += (W[k + 15][c][2][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[16][host_j] += (W[k + 16][c][2][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[17][host_j] += (W[k + 17][c][2][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[18][host_j] += (W[k + 18][c][2][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[19][host_j] += (W[k + 19][c][2][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[20][host_j] += (W[k + 20][c][2][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[21][host_j] += (W[k + 21][c][2][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[22][host_j] += (W[k + 22][c][2][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[23][host_j] += (W[k + 23][c][2][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[24][host_j] += (W[k + 24][c][2][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[25][host_j] += (W[k + 25][c][2][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[26][host_j] += (W[k + 26][c][2][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[27][host_j] += (W[k + 27][c][2][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[28][host_j] += (W[k + 28][c][2][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[29][host_j] += (W[k + 29][c][2][1]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[30][host_j] += (W[k + 30][c][2][1]) * host_v[31][host_j];
{ float *host_ptr = &I[0][c][lbv + WP * (2) + (2)]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[31][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][2][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] += (W[k + 1][c][2][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[2][host_j] += (W[k + 2][c][2][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[3][host_j] += (W[k + 3][c][2][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[4][host_j] += (W[k + 4][c][2][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[5][host_j] += (W[k + 5][c][2][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[6][host_j] += (W[k + 6][c][2][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[7][host_j] += (W[k + 7][c][2][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[8][host_j] += (W[k + 8][c][2][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[9][host_j] += (W[k + 9][c][2][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[10][host_j] += (W[k + 10][c][2][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[11][host_j] += (W[k + 11][c][2][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[12][host_j] += (W[k + 12][c][2][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[13][host_j] += (W[k + 13][c][2][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[14][host_j] += (W[k + 14][c][2][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[15][host_j] += (W[k + 15][c][2][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[16][host_j] += (W[k + 16][c][2][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[17][host_j] += (W[k + 17][c][2][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[18][host_j] += (W[k + 18][c][2][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[19][host_j] += (W[k + 19][c][2][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[20][host_j] += (W[k + 20][c][2][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[21][host_j] += (W[k + 21][c][2][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[22][host_j] += (W[k + 22][c][2][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[23][host_j] += (W[k + 23][c][2][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[24][host_j] += (W[k + 24][c][2][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[25][host_j] += (W[k + 25][c][2][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[26][host_j] += (W[k + 26][c][2][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[27][host_j] += (W[k + 27][c][2][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[28][host_j] += (W[k + 28][c][2][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[29][host_j] += (W[k + 29][c][2][2]) * host_v[31][host_j];
for (size_t host_j=0; host_j<vl; ++host_j) host_v[30][host_j] += (W[k + 30][c][2][2]) * host_v[31][host_j];
      }
{ float *host_ptr = &F[0][k][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[0][host_j]; }
{ float *host_ptr = &F[0][k + 1][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[1][host_j]; }
{ float *host_ptr = &F[0][k + 2][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[2][host_j]; }
{ float *host_ptr = &F[0][k + 3][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[3][host_j]; }
{ float *host_ptr = &F[0][k + 4][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[4][host_j]; }
{ float *host_ptr = &F[0][k + 5][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[5][host_j]; }
{ float *host_ptr = &F[0][k + 6][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[6][host_j]; }
{ float *host_ptr = &F[0][k + 7][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[7][host_j]; }
{ float *host_ptr = &F[0][k + 8][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[8][host_j]; }
{ float *host_ptr = &F[0][k + 9][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[9][host_j]; }
{ float *host_ptr = &F[0][k + 10][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[10][host_j]; }
{ float *host_ptr = &F[0][k + 11][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[11][host_j]; }
{ float *host_ptr = &F[0][k + 12][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[12][host_j]; }
{ float *host_ptr = &F[0][k + 13][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[13][host_j]; }
{ float *host_ptr = &F[0][k + 14][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[14][host_j]; }
{ float *host_ptr = &F[0][k + 15][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[15][host_j]; }
{ float *host_ptr = &F[0][k + 16][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[16][host_j]; }
{ float *host_ptr = &F[0][k + 17][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[17][host_j]; }
{ float *host_ptr = &F[0][k + 18][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[18][host_j]; }
{ float *host_ptr = &F[0][k + 19][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[19][host_j]; }
{ float *host_ptr = &F[0][k + 20][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[20][host_j]; }
{ float *host_ptr = &F[0][k + 21][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[21][host_j]; }
{ float *host_ptr = &F[0][k + 22][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[22][host_j]; }
{ float *host_ptr = &F[0][k + 23][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[23][host_j]; }
{ float *host_ptr = &F[0][k + 24][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[24][host_j]; }
{ float *host_ptr = &F[0][k + 25][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[25][host_j]; }
{ float *host_ptr = &F[0][k + 26][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[26][host_j]; }
{ float *host_ptr = &F[0][k + 27][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[27][host_j]; }
{ float *host_ptr = &F[0][k + 28][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[28][host_j]; }
{ float *host_ptr = &F[0][k + 29][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[29][host_j]; }
{ float *host_ptr = &F[0][k + 30][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[30][host_j]; }
    }
  }
  for (; k < K; k++) { // the last K % 31 channels, one at a time
    for (lbv = 0; lbv < S; lbv += (long)vl) {
      avl = (size_t)(S - lbv);
vl = avl < HOST_VLEN / 32 * 1 ? avl : HOST_VLEN / 32 * 1;
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] = bias[k];
      for (c = 0; c < C; c++) {
{ float *host_ptr = &I[0][c][lbv + WP * (0) + (0)]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][0][0]) * host_v[1][host_j];
{ float *host_ptr = &I[0][c][lbv + WP * (0) + (1)]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][0][1]) * host_v[1][host_j];
{ float *host_ptr = &I[0][c][lbv + WP * (0) + (2)]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][0][2]) * host_v[1][host_j];
{ float *host_ptr = &I[0][c][lbv + WP * (1) + (0)]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][1][0]) * host_v[1][host_j];
{ float *host_ptr = &I[0][c][lbv + WP * (1) + (1)]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][1][1]) * host_v[1][host_j];
{ float *host_ptr = &I[0][c][lbv + WP * (1) + (2)]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][1][2]) * host_v[1][host_j];
{ float *host_ptr = &I[0][c][lbv + WP * (2) + (0)]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][2][0]) * host_v[1][host_j];
{ float *host_ptr = &I[0][c][lbv + WP * (2) + (1)]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][2][1]) * host_v[1][host_j];
{ float *host_ptr = &I[0][c][lbv + WP * (2) + (2)]; for (size_t host_j=0; host_j<vl; ++host_j) host_v[1][host_j] = host_ptr[host_j]; }
for (size_t host_j=0; host_j<vl; ++host_j) host_v[0][host_j] += (W[k][c][2][2]) * host_v[1][host_j];
      }
{ float *host_ptr = &F[0][k][lbv]; for (size_t host_j=0; host_j<vl; ++host_j) host_ptr[host_j] = host_v[0][host_j]; }
    }
  }
}
