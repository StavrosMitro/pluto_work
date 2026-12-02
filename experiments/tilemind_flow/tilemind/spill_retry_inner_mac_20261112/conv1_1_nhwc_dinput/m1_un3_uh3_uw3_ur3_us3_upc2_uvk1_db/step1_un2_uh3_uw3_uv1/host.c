#include <stddef.h>
#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
extern float I[32][34][34][32];
extern float W[3][3][32][3];
extern float O[32][32][32][3];
void kernel(void) {
  int t1,t2,t3,t4,t5,t6,t7,t8,t9,t10,t11;
  long v_origin; size_t vl;
  float vr[32][16];
  vl=3;
  for(t3 = 0;t3 <= 3;t3++) {
    for(t5 = 0;t5 <= (31 - 1);t5 += 2) {
      for(t6 = 0;t6 <= (31 - 2);t6 += 3) {
        for(t7 = 8 * t3;t7 <= (((8 * t3) + 7) - 2);t7 += 3) {
          v_origin=0;
          {
            for(size_t z=0;z<vl;z++) vr[0][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[1][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[2][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[3][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[4][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[5][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[6][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[7][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[8][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[9][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[10][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[11][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[12][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[13][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[14][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[15][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[16][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[17][z]=0.0f;
            for(t10 = 0;t10 <= (31 - 1);t10 += 2) {
              for(size_t z=0;z<vl;z++) vr[18][z]=(&W[0][0][t10][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 0][t7 + 0][t10],vr[18][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[19][z]=(&W[0][0][t10 + 1][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5][t6 + 0][(t7 + 1) + 0][t10],vr[18][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][t6 + 0][(t7 + 2) + 0][t10],vr[18][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][t6 + 0][t7 + 0][t10],vr[18][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5 + 1][t6 + 0][(t7 + 1) + 0][t10],vr[18][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][t6 + 0][(t7 + 2) + 0][t10],vr[18][z],vr[5][z]);
              for(size_t z=0;z<vl;z++) vr[6][z]=__builtin_fmaf(I[t5][(t6 + 1) + 0][t7 + 0][t10],vr[18][z],vr[6][z]);
              for(size_t z=0;z<vl;z++) vr[7][z]=__builtin_fmaf(I[t5][(t6 + 1) + 0][(t7 + 1) + 0][t10],vr[18][z],vr[7][z]);
              for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(I[t5][(t6 + 1) + 0][(t7 + 2) + 0][t10],vr[18][z],vr[8][z]);
              for(size_t z=0;z<vl;z++) vr[9][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 0][t7 + 0][t10],vr[18][z],vr[9][z]);
              for(size_t z=0;z<vl;z++) vr[10][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 0][(t7 + 1) + 0][t10],vr[18][z],vr[10][z]);
              for(size_t z=0;z<vl;z++) vr[11][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 0][(t7 + 2) + 0][t10],vr[18][z],vr[11][z]);
              for(size_t z=0;z<vl;z++) vr[12][z]=__builtin_fmaf(I[t5][(t6 + 2) + 0][t7 + 0][t10],vr[18][z],vr[12][z]);
              for(size_t z=0;z<vl;z++) vr[13][z]=__builtin_fmaf(I[t5][(t6 + 2) + 0][(t7 + 1) + 0][t10],vr[18][z],vr[13][z]);
              for(size_t z=0;z<vl;z++) vr[14][z]=__builtin_fmaf(I[t5][(t6 + 2) + 0][(t7 + 2) + 0][t10],vr[18][z],vr[14][z]);
              for(size_t z=0;z<vl;z++) vr[15][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 0][t7 + 0][t10],vr[18][z],vr[15][z]);
              for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 0][(t7 + 1) + 0][t10],vr[18][z],vr[16][z]);
              for(size_t z=0;z<vl;z++) vr[17][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 0][(t7 + 2) + 0][t10],vr[18][z],vr[17][z]);
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 0][t7 + 0][t10 + 1],vr[19][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5][t6 + 0][(t7 + 1) + 0][t10 + 1],vr[19][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][t6 + 0][(t7 + 2) + 0][t10 + 1],vr[19][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][t6 + 0][t7 + 0][t10 + 1],vr[19][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5 + 1][t6 + 0][(t7 + 1) + 0][t10 + 1],vr[19][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][t6 + 0][(t7 + 2) + 0][t10 + 1],vr[19][z],vr[5][z]);
              for(size_t z=0;z<vl;z++) vr[6][z]=__builtin_fmaf(I[t5][(t6 + 1) + 0][t7 + 0][t10 + 1],vr[19][z],vr[6][z]);
              for(size_t z=0;z<vl;z++) vr[7][z]=__builtin_fmaf(I[t5][(t6 + 1) + 0][(t7 + 1) + 0][t10 + 1],vr[19][z],vr[7][z]);
              for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(I[t5][(t6 + 1) + 0][(t7 + 2) + 0][t10 + 1],vr[19][z],vr[8][z]);
              for(size_t z=0;z<vl;z++) vr[9][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 0][t7 + 0][t10 + 1],vr[19][z],vr[9][z]);
              for(size_t z=0;z<vl;z++) vr[10][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 0][(t7 + 1) + 0][t10 + 1],vr[19][z],vr[10][z]);
              for(size_t z=0;z<vl;z++) vr[11][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 0][(t7 + 2) + 0][t10 + 1],vr[19][z],vr[11][z]);
              for(size_t z=0;z<vl;z++) vr[12][z]=__builtin_fmaf(I[t5][(t6 + 2) + 0][t7 + 0][t10 + 1],vr[19][z],vr[12][z]);
              for(size_t z=0;z<vl;z++) vr[13][z]=__builtin_fmaf(I[t5][(t6 + 2) + 0][(t7 + 1) + 0][t10 + 1],vr[19][z],vr[13][z]);
              for(size_t z=0;z<vl;z++) vr[14][z]=__builtin_fmaf(I[t5][(t6 + 2) + 0][(t7 + 2) + 0][t10 + 1],vr[19][z],vr[14][z]);
              for(size_t z=0;z<vl;z++) vr[15][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 0][t7 + 0][t10 + 1],vr[19][z],vr[15][z]);
              for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 0][(t7 + 1) + 0][t10 + 1],vr[19][z],vr[16][z]);
              for(size_t z=0;z<vl;z++) vr[17][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 0][(t7 + 2) + 0][t10 + 1],vr[19][z],vr[17][z]);
            }
            for(t10 = 0;t10 <= (31 - 1);t10 += 2) {
              for(size_t z=0;z<vl;z++) vr[18][z]=(&W[0][1][t10][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 0][t7 + 1][t10],vr[18][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[19][z]=(&W[0][1][t10 + 1][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5][t6 + 0][(t7 + 1) + 1][t10],vr[18][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][t6 + 0][(t7 + 2) + 1][t10],vr[18][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][t6 + 0][t7 + 1][t10],vr[18][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5 + 1][t6 + 0][(t7 + 1) + 1][t10],vr[18][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][t6 + 0][(t7 + 2) + 1][t10],vr[18][z],vr[5][z]);
              for(size_t z=0;z<vl;z++) vr[6][z]=__builtin_fmaf(I[t5][(t6 + 1) + 0][t7 + 1][t10],vr[18][z],vr[6][z]);
              for(size_t z=0;z<vl;z++) vr[7][z]=__builtin_fmaf(I[t5][(t6 + 1) + 0][(t7 + 1) + 1][t10],vr[18][z],vr[7][z]);
              for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(I[t5][(t6 + 1) + 0][(t7 + 2) + 1][t10],vr[18][z],vr[8][z]);
              for(size_t z=0;z<vl;z++) vr[9][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 0][t7 + 1][t10],vr[18][z],vr[9][z]);
              for(size_t z=0;z<vl;z++) vr[10][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 0][(t7 + 1) + 1][t10],vr[18][z],vr[10][z]);
              for(size_t z=0;z<vl;z++) vr[11][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 0][(t7 + 2) + 1][t10],vr[18][z],vr[11][z]);
              for(size_t z=0;z<vl;z++) vr[12][z]=__builtin_fmaf(I[t5][(t6 + 2) + 0][t7 + 1][t10],vr[18][z],vr[12][z]);
              for(size_t z=0;z<vl;z++) vr[13][z]=__builtin_fmaf(I[t5][(t6 + 2) + 0][(t7 + 1) + 1][t10],vr[18][z],vr[13][z]);
              for(size_t z=0;z<vl;z++) vr[14][z]=__builtin_fmaf(I[t5][(t6 + 2) + 0][(t7 + 2) + 1][t10],vr[18][z],vr[14][z]);
              for(size_t z=0;z<vl;z++) vr[15][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 0][t7 + 1][t10],vr[18][z],vr[15][z]);
              for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 0][(t7 + 1) + 1][t10],vr[18][z],vr[16][z]);
              for(size_t z=0;z<vl;z++) vr[17][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 0][(t7 + 2) + 1][t10],vr[18][z],vr[17][z]);
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 0][t7 + 1][t10 + 1],vr[19][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5][t6 + 0][(t7 + 1) + 1][t10 + 1],vr[19][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][t6 + 0][(t7 + 2) + 1][t10 + 1],vr[19][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][t6 + 0][t7 + 1][t10 + 1],vr[19][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5 + 1][t6 + 0][(t7 + 1) + 1][t10 + 1],vr[19][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][t6 + 0][(t7 + 2) + 1][t10 + 1],vr[19][z],vr[5][z]);
              for(size_t z=0;z<vl;z++) vr[6][z]=__builtin_fmaf(I[t5][(t6 + 1) + 0][t7 + 1][t10 + 1],vr[19][z],vr[6][z]);
              for(size_t z=0;z<vl;z++) vr[7][z]=__builtin_fmaf(I[t5][(t6 + 1) + 0][(t7 + 1) + 1][t10 + 1],vr[19][z],vr[7][z]);
              for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(I[t5][(t6 + 1) + 0][(t7 + 2) + 1][t10 + 1],vr[19][z],vr[8][z]);
              for(size_t z=0;z<vl;z++) vr[9][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 0][t7 + 1][t10 + 1],vr[19][z],vr[9][z]);
              for(size_t z=0;z<vl;z++) vr[10][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 0][(t7 + 1) + 1][t10 + 1],vr[19][z],vr[10][z]);
              for(size_t z=0;z<vl;z++) vr[11][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 0][(t7 + 2) + 1][t10 + 1],vr[19][z],vr[11][z]);
              for(size_t z=0;z<vl;z++) vr[12][z]=__builtin_fmaf(I[t5][(t6 + 2) + 0][t7 + 1][t10 + 1],vr[19][z],vr[12][z]);
              for(size_t z=0;z<vl;z++) vr[13][z]=__builtin_fmaf(I[t5][(t6 + 2) + 0][(t7 + 1) + 1][t10 + 1],vr[19][z],vr[13][z]);
              for(size_t z=0;z<vl;z++) vr[14][z]=__builtin_fmaf(I[t5][(t6 + 2) + 0][(t7 + 2) + 1][t10 + 1],vr[19][z],vr[14][z]);
              for(size_t z=0;z<vl;z++) vr[15][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 0][t7 + 1][t10 + 1],vr[19][z],vr[15][z]);
              for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 0][(t7 + 1) + 1][t10 + 1],vr[19][z],vr[16][z]);
              for(size_t z=0;z<vl;z++) vr[17][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 0][(t7 + 2) + 1][t10 + 1],vr[19][z],vr[17][z]);
            }
            for(t10 = 0;t10 <= (31 - 1);t10 += 2) {
              for(size_t z=0;z<vl;z++) vr[18][z]=(&W[0][2][t10][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 0][t7 + 2][t10],vr[18][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[19][z]=(&W[0][2][t10 + 1][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5][t6 + 0][(t7 + 1) + 2][t10],vr[18][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][t6 + 0][(t7 + 2) + 2][t10],vr[18][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][t6 + 0][t7 + 2][t10],vr[18][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5 + 1][t6 + 0][(t7 + 1) + 2][t10],vr[18][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][t6 + 0][(t7 + 2) + 2][t10],vr[18][z],vr[5][z]);
              for(size_t z=0;z<vl;z++) vr[6][z]=__builtin_fmaf(I[t5][(t6 + 1) + 0][t7 + 2][t10],vr[18][z],vr[6][z]);
              for(size_t z=0;z<vl;z++) vr[7][z]=__builtin_fmaf(I[t5][(t6 + 1) + 0][(t7 + 1) + 2][t10],vr[18][z],vr[7][z]);
              for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(I[t5][(t6 + 1) + 0][(t7 + 2) + 2][t10],vr[18][z],vr[8][z]);
              for(size_t z=0;z<vl;z++) vr[9][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 0][t7 + 2][t10],vr[18][z],vr[9][z]);
              for(size_t z=0;z<vl;z++) vr[10][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 0][(t7 + 1) + 2][t10],vr[18][z],vr[10][z]);
              for(size_t z=0;z<vl;z++) vr[11][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 0][(t7 + 2) + 2][t10],vr[18][z],vr[11][z]);
              for(size_t z=0;z<vl;z++) vr[12][z]=__builtin_fmaf(I[t5][(t6 + 2) + 0][t7 + 2][t10],vr[18][z],vr[12][z]);
              for(size_t z=0;z<vl;z++) vr[13][z]=__builtin_fmaf(I[t5][(t6 + 2) + 0][(t7 + 1) + 2][t10],vr[18][z],vr[13][z]);
              for(size_t z=0;z<vl;z++) vr[14][z]=__builtin_fmaf(I[t5][(t6 + 2) + 0][(t7 + 2) + 2][t10],vr[18][z],vr[14][z]);
              for(size_t z=0;z<vl;z++) vr[15][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 0][t7 + 2][t10],vr[18][z],vr[15][z]);
              for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 0][(t7 + 1) + 2][t10],vr[18][z],vr[16][z]);
              for(size_t z=0;z<vl;z++) vr[17][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 0][(t7 + 2) + 2][t10],vr[18][z],vr[17][z]);
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 0][t7 + 2][t10 + 1],vr[19][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5][t6 + 0][(t7 + 1) + 2][t10 + 1],vr[19][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][t6 + 0][(t7 + 2) + 2][t10 + 1],vr[19][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][t6 + 0][t7 + 2][t10 + 1],vr[19][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5 + 1][t6 + 0][(t7 + 1) + 2][t10 + 1],vr[19][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][t6 + 0][(t7 + 2) + 2][t10 + 1],vr[19][z],vr[5][z]);
              for(size_t z=0;z<vl;z++) vr[6][z]=__builtin_fmaf(I[t5][(t6 + 1) + 0][t7 + 2][t10 + 1],vr[19][z],vr[6][z]);
              for(size_t z=0;z<vl;z++) vr[7][z]=__builtin_fmaf(I[t5][(t6 + 1) + 0][(t7 + 1) + 2][t10 + 1],vr[19][z],vr[7][z]);
              for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(I[t5][(t6 + 1) + 0][(t7 + 2) + 2][t10 + 1],vr[19][z],vr[8][z]);
              for(size_t z=0;z<vl;z++) vr[9][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 0][t7 + 2][t10 + 1],vr[19][z],vr[9][z]);
              for(size_t z=0;z<vl;z++) vr[10][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 0][(t7 + 1) + 2][t10 + 1],vr[19][z],vr[10][z]);
              for(size_t z=0;z<vl;z++) vr[11][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 0][(t7 + 2) + 2][t10 + 1],vr[19][z],vr[11][z]);
              for(size_t z=0;z<vl;z++) vr[12][z]=__builtin_fmaf(I[t5][(t6 + 2) + 0][t7 + 2][t10 + 1],vr[19][z],vr[12][z]);
              for(size_t z=0;z<vl;z++) vr[13][z]=__builtin_fmaf(I[t5][(t6 + 2) + 0][(t7 + 1) + 2][t10 + 1],vr[19][z],vr[13][z]);
              for(size_t z=0;z<vl;z++) vr[14][z]=__builtin_fmaf(I[t5][(t6 + 2) + 0][(t7 + 2) + 2][t10 + 1],vr[19][z],vr[14][z]);
              for(size_t z=0;z<vl;z++) vr[15][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 0][t7 + 2][t10 + 1],vr[19][z],vr[15][z]);
              for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 0][(t7 + 1) + 2][t10 + 1],vr[19][z],vr[16][z]);
              for(size_t z=0;z<vl;z++) vr[17][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 0][(t7 + 2) + 2][t10 + 1],vr[19][z],vr[17][z]);
            }
            for(t10 = 0;t10 <= (31 - 1);t10 += 2) {
              for(size_t z=0;z<vl;z++) vr[18][z]=(&W[1][0][t10][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 1][t7 + 0][t10],vr[18][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[19][z]=(&W[1][0][t10 + 1][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5][t6 + 1][(t7 + 1) + 0][t10],vr[18][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][t6 + 1][(t7 + 2) + 0][t10],vr[18][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][t6 + 1][t7 + 0][t10],vr[18][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5 + 1][t6 + 1][(t7 + 1) + 0][t10],vr[18][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][t6 + 1][(t7 + 2) + 0][t10],vr[18][z],vr[5][z]);
              for(size_t z=0;z<vl;z++) vr[6][z]=__builtin_fmaf(I[t5][(t6 + 1) + 1][t7 + 0][t10],vr[18][z],vr[6][z]);
              for(size_t z=0;z<vl;z++) vr[7][z]=__builtin_fmaf(I[t5][(t6 + 1) + 1][(t7 + 1) + 0][t10],vr[18][z],vr[7][z]);
              for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(I[t5][(t6 + 1) + 1][(t7 + 2) + 0][t10],vr[18][z],vr[8][z]);
              for(size_t z=0;z<vl;z++) vr[9][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 1][t7 + 0][t10],vr[18][z],vr[9][z]);
              for(size_t z=0;z<vl;z++) vr[10][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 1][(t7 + 1) + 0][t10],vr[18][z],vr[10][z]);
              for(size_t z=0;z<vl;z++) vr[11][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 1][(t7 + 2) + 0][t10],vr[18][z],vr[11][z]);
              for(size_t z=0;z<vl;z++) vr[12][z]=__builtin_fmaf(I[t5][(t6 + 2) + 1][t7 + 0][t10],vr[18][z],vr[12][z]);
              for(size_t z=0;z<vl;z++) vr[13][z]=__builtin_fmaf(I[t5][(t6 + 2) + 1][(t7 + 1) + 0][t10],vr[18][z],vr[13][z]);
              for(size_t z=0;z<vl;z++) vr[14][z]=__builtin_fmaf(I[t5][(t6 + 2) + 1][(t7 + 2) + 0][t10],vr[18][z],vr[14][z]);
              for(size_t z=0;z<vl;z++) vr[15][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 1][t7 + 0][t10],vr[18][z],vr[15][z]);
              for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 1][(t7 + 1) + 0][t10],vr[18][z],vr[16][z]);
              for(size_t z=0;z<vl;z++) vr[17][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 1][(t7 + 2) + 0][t10],vr[18][z],vr[17][z]);
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 1][t7 + 0][t10 + 1],vr[19][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5][t6 + 1][(t7 + 1) + 0][t10 + 1],vr[19][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][t6 + 1][(t7 + 2) + 0][t10 + 1],vr[19][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][t6 + 1][t7 + 0][t10 + 1],vr[19][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5 + 1][t6 + 1][(t7 + 1) + 0][t10 + 1],vr[19][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][t6 + 1][(t7 + 2) + 0][t10 + 1],vr[19][z],vr[5][z]);
              for(size_t z=0;z<vl;z++) vr[6][z]=__builtin_fmaf(I[t5][(t6 + 1) + 1][t7 + 0][t10 + 1],vr[19][z],vr[6][z]);
              for(size_t z=0;z<vl;z++) vr[7][z]=__builtin_fmaf(I[t5][(t6 + 1) + 1][(t7 + 1) + 0][t10 + 1],vr[19][z],vr[7][z]);
              for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(I[t5][(t6 + 1) + 1][(t7 + 2) + 0][t10 + 1],vr[19][z],vr[8][z]);
              for(size_t z=0;z<vl;z++) vr[9][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 1][t7 + 0][t10 + 1],vr[19][z],vr[9][z]);
              for(size_t z=0;z<vl;z++) vr[10][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 1][(t7 + 1) + 0][t10 + 1],vr[19][z],vr[10][z]);
              for(size_t z=0;z<vl;z++) vr[11][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 1][(t7 + 2) + 0][t10 + 1],vr[19][z],vr[11][z]);
              for(size_t z=0;z<vl;z++) vr[12][z]=__builtin_fmaf(I[t5][(t6 + 2) + 1][t7 + 0][t10 + 1],vr[19][z],vr[12][z]);
              for(size_t z=0;z<vl;z++) vr[13][z]=__builtin_fmaf(I[t5][(t6 + 2) + 1][(t7 + 1) + 0][t10 + 1],vr[19][z],vr[13][z]);
              for(size_t z=0;z<vl;z++) vr[14][z]=__builtin_fmaf(I[t5][(t6 + 2) + 1][(t7 + 2) + 0][t10 + 1],vr[19][z],vr[14][z]);
              for(size_t z=0;z<vl;z++) vr[15][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 1][t7 + 0][t10 + 1],vr[19][z],vr[15][z]);
              for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 1][(t7 + 1) + 0][t10 + 1],vr[19][z],vr[16][z]);
              for(size_t z=0;z<vl;z++) vr[17][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 1][(t7 + 2) + 0][t10 + 1],vr[19][z],vr[17][z]);
            }
            for(t10 = 0;t10 <= (31 - 1);t10 += 2) {
              for(size_t z=0;z<vl;z++) vr[18][z]=(&W[1][1][t10][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 1][t7 + 1][t10],vr[18][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[19][z]=(&W[1][1][t10 + 1][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5][t6 + 1][(t7 + 1) + 1][t10],vr[18][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][t6 + 1][(t7 + 2) + 1][t10],vr[18][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][t6 + 1][t7 + 1][t10],vr[18][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5 + 1][t6 + 1][(t7 + 1) + 1][t10],vr[18][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][t6 + 1][(t7 + 2) + 1][t10],vr[18][z],vr[5][z]);
              for(size_t z=0;z<vl;z++) vr[6][z]=__builtin_fmaf(I[t5][(t6 + 1) + 1][t7 + 1][t10],vr[18][z],vr[6][z]);
              for(size_t z=0;z<vl;z++) vr[7][z]=__builtin_fmaf(I[t5][(t6 + 1) + 1][(t7 + 1) + 1][t10],vr[18][z],vr[7][z]);
              for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(I[t5][(t6 + 1) + 1][(t7 + 2) + 1][t10],vr[18][z],vr[8][z]);
              for(size_t z=0;z<vl;z++) vr[9][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 1][t7 + 1][t10],vr[18][z],vr[9][z]);
              for(size_t z=0;z<vl;z++) vr[10][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 1][(t7 + 1) + 1][t10],vr[18][z],vr[10][z]);
              for(size_t z=0;z<vl;z++) vr[11][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 1][(t7 + 2) + 1][t10],vr[18][z],vr[11][z]);
              for(size_t z=0;z<vl;z++) vr[12][z]=__builtin_fmaf(I[t5][(t6 + 2) + 1][t7 + 1][t10],vr[18][z],vr[12][z]);
              for(size_t z=0;z<vl;z++) vr[13][z]=__builtin_fmaf(I[t5][(t6 + 2) + 1][(t7 + 1) + 1][t10],vr[18][z],vr[13][z]);
              for(size_t z=0;z<vl;z++) vr[14][z]=__builtin_fmaf(I[t5][(t6 + 2) + 1][(t7 + 2) + 1][t10],vr[18][z],vr[14][z]);
              for(size_t z=0;z<vl;z++) vr[15][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 1][t7 + 1][t10],vr[18][z],vr[15][z]);
              for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 1][(t7 + 1) + 1][t10],vr[18][z],vr[16][z]);
              for(size_t z=0;z<vl;z++) vr[17][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 1][(t7 + 2) + 1][t10],vr[18][z],vr[17][z]);
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 1][t7 + 1][t10 + 1],vr[19][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5][t6 + 1][(t7 + 1) + 1][t10 + 1],vr[19][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][t6 + 1][(t7 + 2) + 1][t10 + 1],vr[19][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][t6 + 1][t7 + 1][t10 + 1],vr[19][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5 + 1][t6 + 1][(t7 + 1) + 1][t10 + 1],vr[19][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][t6 + 1][(t7 + 2) + 1][t10 + 1],vr[19][z],vr[5][z]);
              for(size_t z=0;z<vl;z++) vr[6][z]=__builtin_fmaf(I[t5][(t6 + 1) + 1][t7 + 1][t10 + 1],vr[19][z],vr[6][z]);
              for(size_t z=0;z<vl;z++) vr[7][z]=__builtin_fmaf(I[t5][(t6 + 1) + 1][(t7 + 1) + 1][t10 + 1],vr[19][z],vr[7][z]);
              for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(I[t5][(t6 + 1) + 1][(t7 + 2) + 1][t10 + 1],vr[19][z],vr[8][z]);
              for(size_t z=0;z<vl;z++) vr[9][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 1][t7 + 1][t10 + 1],vr[19][z],vr[9][z]);
              for(size_t z=0;z<vl;z++) vr[10][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 1][(t7 + 1) + 1][t10 + 1],vr[19][z],vr[10][z]);
              for(size_t z=0;z<vl;z++) vr[11][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 1][(t7 + 2) + 1][t10 + 1],vr[19][z],vr[11][z]);
              for(size_t z=0;z<vl;z++) vr[12][z]=__builtin_fmaf(I[t5][(t6 + 2) + 1][t7 + 1][t10 + 1],vr[19][z],vr[12][z]);
              for(size_t z=0;z<vl;z++) vr[13][z]=__builtin_fmaf(I[t5][(t6 + 2) + 1][(t7 + 1) + 1][t10 + 1],vr[19][z],vr[13][z]);
              for(size_t z=0;z<vl;z++) vr[14][z]=__builtin_fmaf(I[t5][(t6 + 2) + 1][(t7 + 2) + 1][t10 + 1],vr[19][z],vr[14][z]);
              for(size_t z=0;z<vl;z++) vr[15][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 1][t7 + 1][t10 + 1],vr[19][z],vr[15][z]);
              for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 1][(t7 + 1) + 1][t10 + 1],vr[19][z],vr[16][z]);
              for(size_t z=0;z<vl;z++) vr[17][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 1][(t7 + 2) + 1][t10 + 1],vr[19][z],vr[17][z]);
            }
            for(t10 = 0;t10 <= (31 - 1);t10 += 2) {
              for(size_t z=0;z<vl;z++) vr[18][z]=(&W[1][2][t10][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 1][t7 + 2][t10],vr[18][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[19][z]=(&W[1][2][t10 + 1][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5][t6 + 1][(t7 + 1) + 2][t10],vr[18][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][t6 + 1][(t7 + 2) + 2][t10],vr[18][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][t6 + 1][t7 + 2][t10],vr[18][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5 + 1][t6 + 1][(t7 + 1) + 2][t10],vr[18][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][t6 + 1][(t7 + 2) + 2][t10],vr[18][z],vr[5][z]);
              for(size_t z=0;z<vl;z++) vr[6][z]=__builtin_fmaf(I[t5][(t6 + 1) + 1][t7 + 2][t10],vr[18][z],vr[6][z]);
              for(size_t z=0;z<vl;z++) vr[7][z]=__builtin_fmaf(I[t5][(t6 + 1) + 1][(t7 + 1) + 2][t10],vr[18][z],vr[7][z]);
              for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(I[t5][(t6 + 1) + 1][(t7 + 2) + 2][t10],vr[18][z],vr[8][z]);
              for(size_t z=0;z<vl;z++) vr[9][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 1][t7 + 2][t10],vr[18][z],vr[9][z]);
              for(size_t z=0;z<vl;z++) vr[10][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 1][(t7 + 1) + 2][t10],vr[18][z],vr[10][z]);
              for(size_t z=0;z<vl;z++) vr[11][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 1][(t7 + 2) + 2][t10],vr[18][z],vr[11][z]);
              for(size_t z=0;z<vl;z++) vr[12][z]=__builtin_fmaf(I[t5][(t6 + 2) + 1][t7 + 2][t10],vr[18][z],vr[12][z]);
              for(size_t z=0;z<vl;z++) vr[13][z]=__builtin_fmaf(I[t5][(t6 + 2) + 1][(t7 + 1) + 2][t10],vr[18][z],vr[13][z]);
              for(size_t z=0;z<vl;z++) vr[14][z]=__builtin_fmaf(I[t5][(t6 + 2) + 1][(t7 + 2) + 2][t10],vr[18][z],vr[14][z]);
              for(size_t z=0;z<vl;z++) vr[15][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 1][t7 + 2][t10],vr[18][z],vr[15][z]);
              for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 1][(t7 + 1) + 2][t10],vr[18][z],vr[16][z]);
              for(size_t z=0;z<vl;z++) vr[17][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 1][(t7 + 2) + 2][t10],vr[18][z],vr[17][z]);
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 1][t7 + 2][t10 + 1],vr[19][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5][t6 + 1][(t7 + 1) + 2][t10 + 1],vr[19][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][t6 + 1][(t7 + 2) + 2][t10 + 1],vr[19][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][t6 + 1][t7 + 2][t10 + 1],vr[19][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5 + 1][t6 + 1][(t7 + 1) + 2][t10 + 1],vr[19][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][t6 + 1][(t7 + 2) + 2][t10 + 1],vr[19][z],vr[5][z]);
              for(size_t z=0;z<vl;z++) vr[6][z]=__builtin_fmaf(I[t5][(t6 + 1) + 1][t7 + 2][t10 + 1],vr[19][z],vr[6][z]);
              for(size_t z=0;z<vl;z++) vr[7][z]=__builtin_fmaf(I[t5][(t6 + 1) + 1][(t7 + 1) + 2][t10 + 1],vr[19][z],vr[7][z]);
              for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(I[t5][(t6 + 1) + 1][(t7 + 2) + 2][t10 + 1],vr[19][z],vr[8][z]);
              for(size_t z=0;z<vl;z++) vr[9][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 1][t7 + 2][t10 + 1],vr[19][z],vr[9][z]);
              for(size_t z=0;z<vl;z++) vr[10][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 1][(t7 + 1) + 2][t10 + 1],vr[19][z],vr[10][z]);
              for(size_t z=0;z<vl;z++) vr[11][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 1][(t7 + 2) + 2][t10 + 1],vr[19][z],vr[11][z]);
              for(size_t z=0;z<vl;z++) vr[12][z]=__builtin_fmaf(I[t5][(t6 + 2) + 1][t7 + 2][t10 + 1],vr[19][z],vr[12][z]);
              for(size_t z=0;z<vl;z++) vr[13][z]=__builtin_fmaf(I[t5][(t6 + 2) + 1][(t7 + 1) + 2][t10 + 1],vr[19][z],vr[13][z]);
              for(size_t z=0;z<vl;z++) vr[14][z]=__builtin_fmaf(I[t5][(t6 + 2) + 1][(t7 + 2) + 2][t10 + 1],vr[19][z],vr[14][z]);
              for(size_t z=0;z<vl;z++) vr[15][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 1][t7 + 2][t10 + 1],vr[19][z],vr[15][z]);
              for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 1][(t7 + 1) + 2][t10 + 1],vr[19][z],vr[16][z]);
              for(size_t z=0;z<vl;z++) vr[17][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 1][(t7 + 2) + 2][t10 + 1],vr[19][z],vr[17][z]);
            }
            for(t10 = 0;t10 <= (31 - 1);t10 += 2) {
              for(size_t z=0;z<vl;z++) vr[18][z]=(&W[2][0][t10][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 2][t7 + 0][t10],vr[18][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[19][z]=(&W[2][0][t10 + 1][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5][t6 + 2][(t7 + 1) + 0][t10],vr[18][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][t6 + 2][(t7 + 2) + 0][t10],vr[18][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][t6 + 2][t7 + 0][t10],vr[18][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5 + 1][t6 + 2][(t7 + 1) + 0][t10],vr[18][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][t6 + 2][(t7 + 2) + 0][t10],vr[18][z],vr[5][z]);
              for(size_t z=0;z<vl;z++) vr[6][z]=__builtin_fmaf(I[t5][(t6 + 1) + 2][t7 + 0][t10],vr[18][z],vr[6][z]);
              for(size_t z=0;z<vl;z++) vr[7][z]=__builtin_fmaf(I[t5][(t6 + 1) + 2][(t7 + 1) + 0][t10],vr[18][z],vr[7][z]);
              for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(I[t5][(t6 + 1) + 2][(t7 + 2) + 0][t10],vr[18][z],vr[8][z]);
              for(size_t z=0;z<vl;z++) vr[9][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 2][t7 + 0][t10],vr[18][z],vr[9][z]);
              for(size_t z=0;z<vl;z++) vr[10][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 2][(t7 + 1) + 0][t10],vr[18][z],vr[10][z]);
              for(size_t z=0;z<vl;z++) vr[11][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 2][(t7 + 2) + 0][t10],vr[18][z],vr[11][z]);
              for(size_t z=0;z<vl;z++) vr[12][z]=__builtin_fmaf(I[t5][(t6 + 2) + 2][t7 + 0][t10],vr[18][z],vr[12][z]);
              for(size_t z=0;z<vl;z++) vr[13][z]=__builtin_fmaf(I[t5][(t6 + 2) + 2][(t7 + 1) + 0][t10],vr[18][z],vr[13][z]);
              for(size_t z=0;z<vl;z++) vr[14][z]=__builtin_fmaf(I[t5][(t6 + 2) + 2][(t7 + 2) + 0][t10],vr[18][z],vr[14][z]);
              for(size_t z=0;z<vl;z++) vr[15][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 2][t7 + 0][t10],vr[18][z],vr[15][z]);
              for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 2][(t7 + 1) + 0][t10],vr[18][z],vr[16][z]);
              for(size_t z=0;z<vl;z++) vr[17][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 2][(t7 + 2) + 0][t10],vr[18][z],vr[17][z]);
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 2][t7 + 0][t10 + 1],vr[19][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5][t6 + 2][(t7 + 1) + 0][t10 + 1],vr[19][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][t6 + 2][(t7 + 2) + 0][t10 + 1],vr[19][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][t6 + 2][t7 + 0][t10 + 1],vr[19][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5 + 1][t6 + 2][(t7 + 1) + 0][t10 + 1],vr[19][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][t6 + 2][(t7 + 2) + 0][t10 + 1],vr[19][z],vr[5][z]);
              for(size_t z=0;z<vl;z++) vr[6][z]=__builtin_fmaf(I[t5][(t6 + 1) + 2][t7 + 0][t10 + 1],vr[19][z],vr[6][z]);
              for(size_t z=0;z<vl;z++) vr[7][z]=__builtin_fmaf(I[t5][(t6 + 1) + 2][(t7 + 1) + 0][t10 + 1],vr[19][z],vr[7][z]);
              for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(I[t5][(t6 + 1) + 2][(t7 + 2) + 0][t10 + 1],vr[19][z],vr[8][z]);
              for(size_t z=0;z<vl;z++) vr[9][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 2][t7 + 0][t10 + 1],vr[19][z],vr[9][z]);
              for(size_t z=0;z<vl;z++) vr[10][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 2][(t7 + 1) + 0][t10 + 1],vr[19][z],vr[10][z]);
              for(size_t z=0;z<vl;z++) vr[11][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 2][(t7 + 2) + 0][t10 + 1],vr[19][z],vr[11][z]);
              for(size_t z=0;z<vl;z++) vr[12][z]=__builtin_fmaf(I[t5][(t6 + 2) + 2][t7 + 0][t10 + 1],vr[19][z],vr[12][z]);
              for(size_t z=0;z<vl;z++) vr[13][z]=__builtin_fmaf(I[t5][(t6 + 2) + 2][(t7 + 1) + 0][t10 + 1],vr[19][z],vr[13][z]);
              for(size_t z=0;z<vl;z++) vr[14][z]=__builtin_fmaf(I[t5][(t6 + 2) + 2][(t7 + 2) + 0][t10 + 1],vr[19][z],vr[14][z]);
              for(size_t z=0;z<vl;z++) vr[15][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 2][t7 + 0][t10 + 1],vr[19][z],vr[15][z]);
              for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 2][(t7 + 1) + 0][t10 + 1],vr[19][z],vr[16][z]);
              for(size_t z=0;z<vl;z++) vr[17][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 2][(t7 + 2) + 0][t10 + 1],vr[19][z],vr[17][z]);
            }
            for(t10 = 0;t10 <= (31 - 1);t10 += 2) {
              for(size_t z=0;z<vl;z++) vr[18][z]=(&W[2][1][t10][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 2][t7 + 1][t10],vr[18][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[19][z]=(&W[2][1][t10 + 1][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5][t6 + 2][(t7 + 1) + 1][t10],vr[18][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][t6 + 2][(t7 + 2) + 1][t10],vr[18][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][t6 + 2][t7 + 1][t10],vr[18][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5 + 1][t6 + 2][(t7 + 1) + 1][t10],vr[18][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][t6 + 2][(t7 + 2) + 1][t10],vr[18][z],vr[5][z]);
              for(size_t z=0;z<vl;z++) vr[6][z]=__builtin_fmaf(I[t5][(t6 + 1) + 2][t7 + 1][t10],vr[18][z],vr[6][z]);
              for(size_t z=0;z<vl;z++) vr[7][z]=__builtin_fmaf(I[t5][(t6 + 1) + 2][(t7 + 1) + 1][t10],vr[18][z],vr[7][z]);
              for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(I[t5][(t6 + 1) + 2][(t7 + 2) + 1][t10],vr[18][z],vr[8][z]);
              for(size_t z=0;z<vl;z++) vr[9][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 2][t7 + 1][t10],vr[18][z],vr[9][z]);
              for(size_t z=0;z<vl;z++) vr[10][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 2][(t7 + 1) + 1][t10],vr[18][z],vr[10][z]);
              for(size_t z=0;z<vl;z++) vr[11][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 2][(t7 + 2) + 1][t10],vr[18][z],vr[11][z]);
              for(size_t z=0;z<vl;z++) vr[12][z]=__builtin_fmaf(I[t5][(t6 + 2) + 2][t7 + 1][t10],vr[18][z],vr[12][z]);
              for(size_t z=0;z<vl;z++) vr[13][z]=__builtin_fmaf(I[t5][(t6 + 2) + 2][(t7 + 1) + 1][t10],vr[18][z],vr[13][z]);
              for(size_t z=0;z<vl;z++) vr[14][z]=__builtin_fmaf(I[t5][(t6 + 2) + 2][(t7 + 2) + 1][t10],vr[18][z],vr[14][z]);
              for(size_t z=0;z<vl;z++) vr[15][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 2][t7 + 1][t10],vr[18][z],vr[15][z]);
              for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 2][(t7 + 1) + 1][t10],vr[18][z],vr[16][z]);
              for(size_t z=0;z<vl;z++) vr[17][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 2][(t7 + 2) + 1][t10],vr[18][z],vr[17][z]);
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 2][t7 + 1][t10 + 1],vr[19][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5][t6 + 2][(t7 + 1) + 1][t10 + 1],vr[19][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][t6 + 2][(t7 + 2) + 1][t10 + 1],vr[19][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][t6 + 2][t7 + 1][t10 + 1],vr[19][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5 + 1][t6 + 2][(t7 + 1) + 1][t10 + 1],vr[19][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][t6 + 2][(t7 + 2) + 1][t10 + 1],vr[19][z],vr[5][z]);
              for(size_t z=0;z<vl;z++) vr[6][z]=__builtin_fmaf(I[t5][(t6 + 1) + 2][t7 + 1][t10 + 1],vr[19][z],vr[6][z]);
              for(size_t z=0;z<vl;z++) vr[7][z]=__builtin_fmaf(I[t5][(t6 + 1) + 2][(t7 + 1) + 1][t10 + 1],vr[19][z],vr[7][z]);
              for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(I[t5][(t6 + 1) + 2][(t7 + 2) + 1][t10 + 1],vr[19][z],vr[8][z]);
              for(size_t z=0;z<vl;z++) vr[9][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 2][t7 + 1][t10 + 1],vr[19][z],vr[9][z]);
              for(size_t z=0;z<vl;z++) vr[10][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 2][(t7 + 1) + 1][t10 + 1],vr[19][z],vr[10][z]);
              for(size_t z=0;z<vl;z++) vr[11][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 2][(t7 + 2) + 1][t10 + 1],vr[19][z],vr[11][z]);
              for(size_t z=0;z<vl;z++) vr[12][z]=__builtin_fmaf(I[t5][(t6 + 2) + 2][t7 + 1][t10 + 1],vr[19][z],vr[12][z]);
              for(size_t z=0;z<vl;z++) vr[13][z]=__builtin_fmaf(I[t5][(t6 + 2) + 2][(t7 + 1) + 1][t10 + 1],vr[19][z],vr[13][z]);
              for(size_t z=0;z<vl;z++) vr[14][z]=__builtin_fmaf(I[t5][(t6 + 2) + 2][(t7 + 2) + 1][t10 + 1],vr[19][z],vr[14][z]);
              for(size_t z=0;z<vl;z++) vr[15][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 2][t7 + 1][t10 + 1],vr[19][z],vr[15][z]);
              for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 2][(t7 + 1) + 1][t10 + 1],vr[19][z],vr[16][z]);
              for(size_t z=0;z<vl;z++) vr[17][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 2][(t7 + 2) + 1][t10 + 1],vr[19][z],vr[17][z]);
            }
            for(t10 = 0;t10 <= (31 - 1);t10 += 2) {
              for(size_t z=0;z<vl;z++) vr[18][z]=(&W[2][2][t10][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 2][t7 + 2][t10],vr[18][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[19][z]=(&W[2][2][t10 + 1][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5][t6 + 2][(t7 + 1) + 2][t10],vr[18][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][t6 + 2][(t7 + 2) + 2][t10],vr[18][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][t6 + 2][t7 + 2][t10],vr[18][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5 + 1][t6 + 2][(t7 + 1) + 2][t10],vr[18][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][t6 + 2][(t7 + 2) + 2][t10],vr[18][z],vr[5][z]);
              for(size_t z=0;z<vl;z++) vr[6][z]=__builtin_fmaf(I[t5][(t6 + 1) + 2][t7 + 2][t10],vr[18][z],vr[6][z]);
              for(size_t z=0;z<vl;z++) vr[7][z]=__builtin_fmaf(I[t5][(t6 + 1) + 2][(t7 + 1) + 2][t10],vr[18][z],vr[7][z]);
              for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(I[t5][(t6 + 1) + 2][(t7 + 2) + 2][t10],vr[18][z],vr[8][z]);
              for(size_t z=0;z<vl;z++) vr[9][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 2][t7 + 2][t10],vr[18][z],vr[9][z]);
              for(size_t z=0;z<vl;z++) vr[10][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 2][(t7 + 1) + 2][t10],vr[18][z],vr[10][z]);
              for(size_t z=0;z<vl;z++) vr[11][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 2][(t7 + 2) + 2][t10],vr[18][z],vr[11][z]);
              for(size_t z=0;z<vl;z++) vr[12][z]=__builtin_fmaf(I[t5][(t6 + 2) + 2][t7 + 2][t10],vr[18][z],vr[12][z]);
              for(size_t z=0;z<vl;z++) vr[13][z]=__builtin_fmaf(I[t5][(t6 + 2) + 2][(t7 + 1) + 2][t10],vr[18][z],vr[13][z]);
              for(size_t z=0;z<vl;z++) vr[14][z]=__builtin_fmaf(I[t5][(t6 + 2) + 2][(t7 + 2) + 2][t10],vr[18][z],vr[14][z]);
              for(size_t z=0;z<vl;z++) vr[15][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 2][t7 + 2][t10],vr[18][z],vr[15][z]);
              for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 2][(t7 + 1) + 2][t10],vr[18][z],vr[16][z]);
              for(size_t z=0;z<vl;z++) vr[17][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 2][(t7 + 2) + 2][t10],vr[18][z],vr[17][z]);
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 2][t7 + 2][t10 + 1],vr[19][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5][t6 + 2][(t7 + 1) + 2][t10 + 1],vr[19][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][t6 + 2][(t7 + 2) + 2][t10 + 1],vr[19][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][t6 + 2][t7 + 2][t10 + 1],vr[19][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5 + 1][t6 + 2][(t7 + 1) + 2][t10 + 1],vr[19][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][t6 + 2][(t7 + 2) + 2][t10 + 1],vr[19][z],vr[5][z]);
              for(size_t z=0;z<vl;z++) vr[6][z]=__builtin_fmaf(I[t5][(t6 + 1) + 2][t7 + 2][t10 + 1],vr[19][z],vr[6][z]);
              for(size_t z=0;z<vl;z++) vr[7][z]=__builtin_fmaf(I[t5][(t6 + 1) + 2][(t7 + 1) + 2][t10 + 1],vr[19][z],vr[7][z]);
              for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(I[t5][(t6 + 1) + 2][(t7 + 2) + 2][t10 + 1],vr[19][z],vr[8][z]);
              for(size_t z=0;z<vl;z++) vr[9][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 2][t7 + 2][t10 + 1],vr[19][z],vr[9][z]);
              for(size_t z=0;z<vl;z++) vr[10][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 2][(t7 + 1) + 2][t10 + 1],vr[19][z],vr[10][z]);
              for(size_t z=0;z<vl;z++) vr[11][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 2][(t7 + 2) + 2][t10 + 1],vr[19][z],vr[11][z]);
              for(size_t z=0;z<vl;z++) vr[12][z]=__builtin_fmaf(I[t5][(t6 + 2) + 2][t7 + 2][t10 + 1],vr[19][z],vr[12][z]);
              for(size_t z=0;z<vl;z++) vr[13][z]=__builtin_fmaf(I[t5][(t6 + 2) + 2][(t7 + 1) + 2][t10 + 1],vr[19][z],vr[13][z]);
              for(size_t z=0;z<vl;z++) vr[14][z]=__builtin_fmaf(I[t5][(t6 + 2) + 2][(t7 + 2) + 2][t10 + 1],vr[19][z],vr[14][z]);
              for(size_t z=0;z<vl;z++) vr[15][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 2][t7 + 2][t10 + 1],vr[19][z],vr[15][z]);
              for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 2][(t7 + 1) + 2][t10 + 1],vr[19][z],vr[16][z]);
              for(size_t z=0;z<vl;z++) vr[17][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 2][(t7 + 2) + 2][t10 + 1],vr[19][z],vr[17][z]);
            }
            for(size_t z=0;z<vl;z++) (&O[t5][t6][t7][v_origin])[z]=vr[0][z];
            for(size_t z=0;z<vl;z++) (&O[t5][t6][t7 + 1][v_origin])[z]=vr[1][z];
            for(size_t z=0;z<vl;z++) (&O[t5][t6][t7 + 2][v_origin])[z]=vr[2][z];
            for(size_t z=0;z<vl;z++) (&O[t5 + 1][t6][t7][v_origin])[z]=vr[3][z];
            for(size_t z=0;z<vl;z++) (&O[t5 + 1][t6][t7 + 1][v_origin])[z]=vr[4][z];
            for(size_t z=0;z<vl;z++) (&O[t5 + 1][t6][t7 + 2][v_origin])[z]=vr[5][z];
            for(size_t z=0;z<vl;z++) (&O[t5][t6 + 1][t7][v_origin])[z]=vr[6][z];
            for(size_t z=0;z<vl;z++) (&O[t5][t6 + 1][t7 + 1][v_origin])[z]=vr[7][z];
            for(size_t z=0;z<vl;z++) (&O[t5][t6 + 1][t7 + 2][v_origin])[z]=vr[8][z];
            for(size_t z=0;z<vl;z++) (&O[t5 + 1][t6 + 1][t7][v_origin])[z]=vr[9][z];
            for(size_t z=0;z<vl;z++) (&O[t5 + 1][t6 + 1][t7 + 1][v_origin])[z]=vr[10][z];
            for(size_t z=0;z<vl;z++) (&O[t5 + 1][t6 + 1][t7 + 2][v_origin])[z]=vr[11][z];
            for(size_t z=0;z<vl;z++) (&O[t5][t6 + 2][t7][v_origin])[z]=vr[12][z];
            for(size_t z=0;z<vl;z++) (&O[t5][t6 + 2][t7 + 1][v_origin])[z]=vr[13][z];
            for(size_t z=0;z<vl;z++) (&O[t5][t6 + 2][t7 + 2][v_origin])[z]=vr[14][z];
            for(size_t z=0;z<vl;z++) (&O[t5 + 1][t6 + 2][t7][v_origin])[z]=vr[15][z];
            for(size_t z=0;z<vl;z++) (&O[t5 + 1][t6 + 2][t7 + 1][v_origin])[z]=vr[16][z];
            for(size_t z=0;z<vl;z++) (&O[t5 + 1][t6 + 2][t7 + 2][v_origin])[z]=vr[17][z];
          }
        }
        for(;t7 <= ((8 * t3) + 7);t7++) {
          v_origin=0;
          {
            for(size_t z=0;z<vl;z++) vr[0][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[1][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[2][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[3][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[4][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[5][z]=0.0f;
            for(t10 = 0;t10 <= (31 - 1);t10 += 2) {
              for(size_t z=0;z<vl;z++) vr[6][z]=(&W[0][0][t10][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 0][t7 + 0][t10],vr[6][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[7][z]=(&W[0][0][t10 + 1][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5 + 1][t6 + 0][t7 + 0][t10],vr[6][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][(t6 + 1) + 0][t7 + 0][t10],vr[6][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 0][t7 + 0][t10],vr[6][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5][(t6 + 2) + 0][t7 + 0][t10],vr[6][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 0][t7 + 0][t10],vr[6][z],vr[5][z]);
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 0][t7 + 0][t10 + 1],vr[7][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5 + 1][t6 + 0][t7 + 0][t10 + 1],vr[7][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][(t6 + 1) + 0][t7 + 0][t10 + 1],vr[7][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 0][t7 + 0][t10 + 1],vr[7][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5][(t6 + 2) + 0][t7 + 0][t10 + 1],vr[7][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 0][t7 + 0][t10 + 1],vr[7][z],vr[5][z]);
            }
            for(t10 = 0;t10 <= (31 - 1);t10 += 2) {
              for(size_t z=0;z<vl;z++) vr[6][z]=(&W[0][1][t10][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 0][t7 + 1][t10],vr[6][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[7][z]=(&W[0][1][t10 + 1][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5 + 1][t6 + 0][t7 + 1][t10],vr[6][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][(t6 + 1) + 0][t7 + 1][t10],vr[6][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 0][t7 + 1][t10],vr[6][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5][(t6 + 2) + 0][t7 + 1][t10],vr[6][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 0][t7 + 1][t10],vr[6][z],vr[5][z]);
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 0][t7 + 1][t10 + 1],vr[7][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5 + 1][t6 + 0][t7 + 1][t10 + 1],vr[7][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][(t6 + 1) + 0][t7 + 1][t10 + 1],vr[7][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 0][t7 + 1][t10 + 1],vr[7][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5][(t6 + 2) + 0][t7 + 1][t10 + 1],vr[7][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 0][t7 + 1][t10 + 1],vr[7][z],vr[5][z]);
            }
            for(t10 = 0;t10 <= (31 - 1);t10 += 2) {
              for(size_t z=0;z<vl;z++) vr[6][z]=(&W[0][2][t10][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 0][t7 + 2][t10],vr[6][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[7][z]=(&W[0][2][t10 + 1][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5 + 1][t6 + 0][t7 + 2][t10],vr[6][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][(t6 + 1) + 0][t7 + 2][t10],vr[6][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 0][t7 + 2][t10],vr[6][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5][(t6 + 2) + 0][t7 + 2][t10],vr[6][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 0][t7 + 2][t10],vr[6][z],vr[5][z]);
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 0][t7 + 2][t10 + 1],vr[7][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5 + 1][t6 + 0][t7 + 2][t10 + 1],vr[7][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][(t6 + 1) + 0][t7 + 2][t10 + 1],vr[7][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 0][t7 + 2][t10 + 1],vr[7][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5][(t6 + 2) + 0][t7 + 2][t10 + 1],vr[7][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 0][t7 + 2][t10 + 1],vr[7][z],vr[5][z]);
            }
            for(t10 = 0;t10 <= (31 - 1);t10 += 2) {
              for(size_t z=0;z<vl;z++) vr[6][z]=(&W[1][0][t10][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 1][t7 + 0][t10],vr[6][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[7][z]=(&W[1][0][t10 + 1][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5 + 1][t6 + 1][t7 + 0][t10],vr[6][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][(t6 + 1) + 1][t7 + 0][t10],vr[6][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 1][t7 + 0][t10],vr[6][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5][(t6 + 2) + 1][t7 + 0][t10],vr[6][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 1][t7 + 0][t10],vr[6][z],vr[5][z]);
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 1][t7 + 0][t10 + 1],vr[7][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5 + 1][t6 + 1][t7 + 0][t10 + 1],vr[7][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][(t6 + 1) + 1][t7 + 0][t10 + 1],vr[7][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 1][t7 + 0][t10 + 1],vr[7][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5][(t6 + 2) + 1][t7 + 0][t10 + 1],vr[7][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 1][t7 + 0][t10 + 1],vr[7][z],vr[5][z]);
            }
            for(t10 = 0;t10 <= (31 - 1);t10 += 2) {
              for(size_t z=0;z<vl;z++) vr[6][z]=(&W[1][1][t10][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 1][t7 + 1][t10],vr[6][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[7][z]=(&W[1][1][t10 + 1][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5 + 1][t6 + 1][t7 + 1][t10],vr[6][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][(t6 + 1) + 1][t7 + 1][t10],vr[6][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 1][t7 + 1][t10],vr[6][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5][(t6 + 2) + 1][t7 + 1][t10],vr[6][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 1][t7 + 1][t10],vr[6][z],vr[5][z]);
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 1][t7 + 1][t10 + 1],vr[7][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5 + 1][t6 + 1][t7 + 1][t10 + 1],vr[7][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][(t6 + 1) + 1][t7 + 1][t10 + 1],vr[7][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 1][t7 + 1][t10 + 1],vr[7][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5][(t6 + 2) + 1][t7 + 1][t10 + 1],vr[7][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 1][t7 + 1][t10 + 1],vr[7][z],vr[5][z]);
            }
            for(t10 = 0;t10 <= (31 - 1);t10 += 2) {
              for(size_t z=0;z<vl;z++) vr[6][z]=(&W[1][2][t10][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 1][t7 + 2][t10],vr[6][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[7][z]=(&W[1][2][t10 + 1][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5 + 1][t6 + 1][t7 + 2][t10],vr[6][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][(t6 + 1) + 1][t7 + 2][t10],vr[6][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 1][t7 + 2][t10],vr[6][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5][(t6 + 2) + 1][t7 + 2][t10],vr[6][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 1][t7 + 2][t10],vr[6][z],vr[5][z]);
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 1][t7 + 2][t10 + 1],vr[7][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5 + 1][t6 + 1][t7 + 2][t10 + 1],vr[7][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][(t6 + 1) + 1][t7 + 2][t10 + 1],vr[7][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 1][t7 + 2][t10 + 1],vr[7][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5][(t6 + 2) + 1][t7 + 2][t10 + 1],vr[7][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 1][t7 + 2][t10 + 1],vr[7][z],vr[5][z]);
            }
            for(t10 = 0;t10 <= (31 - 1);t10 += 2) {
              for(size_t z=0;z<vl;z++) vr[6][z]=(&W[2][0][t10][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 2][t7 + 0][t10],vr[6][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[7][z]=(&W[2][0][t10 + 1][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5 + 1][t6 + 2][t7 + 0][t10],vr[6][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][(t6 + 1) + 2][t7 + 0][t10],vr[6][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 2][t7 + 0][t10],vr[6][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5][(t6 + 2) + 2][t7 + 0][t10],vr[6][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 2][t7 + 0][t10],vr[6][z],vr[5][z]);
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 2][t7 + 0][t10 + 1],vr[7][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5 + 1][t6 + 2][t7 + 0][t10 + 1],vr[7][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][(t6 + 1) + 2][t7 + 0][t10 + 1],vr[7][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 2][t7 + 0][t10 + 1],vr[7][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5][(t6 + 2) + 2][t7 + 0][t10 + 1],vr[7][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 2][t7 + 0][t10 + 1],vr[7][z],vr[5][z]);
            }
            for(t10 = 0;t10 <= (31 - 1);t10 += 2) {
              for(size_t z=0;z<vl;z++) vr[6][z]=(&W[2][1][t10][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 2][t7 + 1][t10],vr[6][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[7][z]=(&W[2][1][t10 + 1][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5 + 1][t6 + 2][t7 + 1][t10],vr[6][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][(t6 + 1) + 2][t7 + 1][t10],vr[6][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 2][t7 + 1][t10],vr[6][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5][(t6 + 2) + 2][t7 + 1][t10],vr[6][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 2][t7 + 1][t10],vr[6][z],vr[5][z]);
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 2][t7 + 1][t10 + 1],vr[7][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5 + 1][t6 + 2][t7 + 1][t10 + 1],vr[7][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][(t6 + 1) + 2][t7 + 1][t10 + 1],vr[7][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 2][t7 + 1][t10 + 1],vr[7][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5][(t6 + 2) + 2][t7 + 1][t10 + 1],vr[7][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 2][t7 + 1][t10 + 1],vr[7][z],vr[5][z]);
            }
            for(t10 = 0;t10 <= (31 - 1);t10 += 2) {
              for(size_t z=0;z<vl;z++) vr[6][z]=(&W[2][2][t10][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 2][t7 + 2][t10],vr[6][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[7][z]=(&W[2][2][t10 + 1][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5 + 1][t6 + 2][t7 + 2][t10],vr[6][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][(t6 + 1) + 2][t7 + 2][t10],vr[6][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 2][t7 + 2][t10],vr[6][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5][(t6 + 2) + 2][t7 + 2][t10],vr[6][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 2][t7 + 2][t10],vr[6][z],vr[5][z]);
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 2][t7 + 2][t10 + 1],vr[7][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5 + 1][t6 + 2][t7 + 2][t10 + 1],vr[7][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][(t6 + 1) + 2][t7 + 2][t10 + 1],vr[7][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][(t6 + 1) + 2][t7 + 2][t10 + 1],vr[7][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5][(t6 + 2) + 2][t7 + 2][t10 + 1],vr[7][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][(t6 + 2) + 2][t7 + 2][t10 + 1],vr[7][z],vr[5][z]);
            }
            for(size_t z=0;z<vl;z++) (&O[t5][t6][t7][v_origin])[z]=vr[0][z];
            for(size_t z=0;z<vl;z++) (&O[t5 + 1][t6][t7][v_origin])[z]=vr[1][z];
            for(size_t z=0;z<vl;z++) (&O[t5][t6 + 1][t7][v_origin])[z]=vr[2][z];
            for(size_t z=0;z<vl;z++) (&O[t5 + 1][t6 + 1][t7][v_origin])[z]=vr[3][z];
            for(size_t z=0;z<vl;z++) (&O[t5][t6 + 2][t7][v_origin])[z]=vr[4][z];
            for(size_t z=0;z<vl;z++) (&O[t5 + 1][t6 + 2][t7][v_origin])[z]=vr[5][z];
          }
        }
      }
      for(;t6 <= 31;t6++) {
        for(t7 = 8 * t3;t7 <= (((8 * t3) + 7) - 2);t7 += 3) {
          v_origin=0;
          {
            for(size_t z=0;z<vl;z++) vr[0][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[1][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[2][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[3][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[4][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[5][z]=0.0f;
            for(t10 = 0;t10 <= (31 - 1);t10 += 2) {
              for(size_t z=0;z<vl;z++) vr[6][z]=(&W[0][0][t10][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 0][t7 + 0][t10],vr[6][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[7][z]=(&W[0][0][t10 + 1][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5][t6 + 0][(t7 + 1) + 0][t10],vr[6][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][t6 + 0][(t7 + 2) + 0][t10],vr[6][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][t6 + 0][t7 + 0][t10],vr[6][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5 + 1][t6 + 0][(t7 + 1) + 0][t10],vr[6][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][t6 + 0][(t7 + 2) + 0][t10],vr[6][z],vr[5][z]);
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 0][t7 + 0][t10 + 1],vr[7][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5][t6 + 0][(t7 + 1) + 0][t10 + 1],vr[7][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][t6 + 0][(t7 + 2) + 0][t10 + 1],vr[7][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][t6 + 0][t7 + 0][t10 + 1],vr[7][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5 + 1][t6 + 0][(t7 + 1) + 0][t10 + 1],vr[7][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][t6 + 0][(t7 + 2) + 0][t10 + 1],vr[7][z],vr[5][z]);
            }
            for(t10 = 0;t10 <= (31 - 1);t10 += 2) {
              for(size_t z=0;z<vl;z++) vr[6][z]=(&W[0][1][t10][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 0][t7 + 1][t10],vr[6][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[7][z]=(&W[0][1][t10 + 1][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5][t6 + 0][(t7 + 1) + 1][t10],vr[6][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][t6 + 0][(t7 + 2) + 1][t10],vr[6][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][t6 + 0][t7 + 1][t10],vr[6][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5 + 1][t6 + 0][(t7 + 1) + 1][t10],vr[6][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][t6 + 0][(t7 + 2) + 1][t10],vr[6][z],vr[5][z]);
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 0][t7 + 1][t10 + 1],vr[7][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5][t6 + 0][(t7 + 1) + 1][t10 + 1],vr[7][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][t6 + 0][(t7 + 2) + 1][t10 + 1],vr[7][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][t6 + 0][t7 + 1][t10 + 1],vr[7][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5 + 1][t6 + 0][(t7 + 1) + 1][t10 + 1],vr[7][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][t6 + 0][(t7 + 2) + 1][t10 + 1],vr[7][z],vr[5][z]);
            }
            for(t10 = 0;t10 <= (31 - 1);t10 += 2) {
              for(size_t z=0;z<vl;z++) vr[6][z]=(&W[0][2][t10][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 0][t7 + 2][t10],vr[6][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[7][z]=(&W[0][2][t10 + 1][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5][t6 + 0][(t7 + 1) + 2][t10],vr[6][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][t6 + 0][(t7 + 2) + 2][t10],vr[6][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][t6 + 0][t7 + 2][t10],vr[6][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5 + 1][t6 + 0][(t7 + 1) + 2][t10],vr[6][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][t6 + 0][(t7 + 2) + 2][t10],vr[6][z],vr[5][z]);
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 0][t7 + 2][t10 + 1],vr[7][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5][t6 + 0][(t7 + 1) + 2][t10 + 1],vr[7][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][t6 + 0][(t7 + 2) + 2][t10 + 1],vr[7][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][t6 + 0][t7 + 2][t10 + 1],vr[7][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5 + 1][t6 + 0][(t7 + 1) + 2][t10 + 1],vr[7][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][t6 + 0][(t7 + 2) + 2][t10 + 1],vr[7][z],vr[5][z]);
            }
            for(t10 = 0;t10 <= (31 - 1);t10 += 2) {
              for(size_t z=0;z<vl;z++) vr[6][z]=(&W[1][0][t10][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 1][t7 + 0][t10],vr[6][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[7][z]=(&W[1][0][t10 + 1][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5][t6 + 1][(t7 + 1) + 0][t10],vr[6][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][t6 + 1][(t7 + 2) + 0][t10],vr[6][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][t6 + 1][t7 + 0][t10],vr[6][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5 + 1][t6 + 1][(t7 + 1) + 0][t10],vr[6][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][t6 + 1][(t7 + 2) + 0][t10],vr[6][z],vr[5][z]);
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 1][t7 + 0][t10 + 1],vr[7][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5][t6 + 1][(t7 + 1) + 0][t10 + 1],vr[7][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][t6 + 1][(t7 + 2) + 0][t10 + 1],vr[7][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][t6 + 1][t7 + 0][t10 + 1],vr[7][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5 + 1][t6 + 1][(t7 + 1) + 0][t10 + 1],vr[7][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][t6 + 1][(t7 + 2) + 0][t10 + 1],vr[7][z],vr[5][z]);
            }
            for(t10 = 0;t10 <= (31 - 1);t10 += 2) {
              for(size_t z=0;z<vl;z++) vr[6][z]=(&W[1][1][t10][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 1][t7 + 1][t10],vr[6][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[7][z]=(&W[1][1][t10 + 1][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5][t6 + 1][(t7 + 1) + 1][t10],vr[6][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][t6 + 1][(t7 + 2) + 1][t10],vr[6][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][t6 + 1][t7 + 1][t10],vr[6][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5 + 1][t6 + 1][(t7 + 1) + 1][t10],vr[6][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][t6 + 1][(t7 + 2) + 1][t10],vr[6][z],vr[5][z]);
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 1][t7 + 1][t10 + 1],vr[7][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5][t6 + 1][(t7 + 1) + 1][t10 + 1],vr[7][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][t6 + 1][(t7 + 2) + 1][t10 + 1],vr[7][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][t6 + 1][t7 + 1][t10 + 1],vr[7][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5 + 1][t6 + 1][(t7 + 1) + 1][t10 + 1],vr[7][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][t6 + 1][(t7 + 2) + 1][t10 + 1],vr[7][z],vr[5][z]);
            }
            for(t10 = 0;t10 <= (31 - 1);t10 += 2) {
              for(size_t z=0;z<vl;z++) vr[6][z]=(&W[1][2][t10][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 1][t7 + 2][t10],vr[6][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[7][z]=(&W[1][2][t10 + 1][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5][t6 + 1][(t7 + 1) + 2][t10],vr[6][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][t6 + 1][(t7 + 2) + 2][t10],vr[6][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][t6 + 1][t7 + 2][t10],vr[6][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5 + 1][t6 + 1][(t7 + 1) + 2][t10],vr[6][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][t6 + 1][(t7 + 2) + 2][t10],vr[6][z],vr[5][z]);
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 1][t7 + 2][t10 + 1],vr[7][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5][t6 + 1][(t7 + 1) + 2][t10 + 1],vr[7][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][t6 + 1][(t7 + 2) + 2][t10 + 1],vr[7][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][t6 + 1][t7 + 2][t10 + 1],vr[7][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5 + 1][t6 + 1][(t7 + 1) + 2][t10 + 1],vr[7][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][t6 + 1][(t7 + 2) + 2][t10 + 1],vr[7][z],vr[5][z]);
            }
            for(t10 = 0;t10 <= (31 - 1);t10 += 2) {
              for(size_t z=0;z<vl;z++) vr[6][z]=(&W[2][0][t10][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 2][t7 + 0][t10],vr[6][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[7][z]=(&W[2][0][t10 + 1][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5][t6 + 2][(t7 + 1) + 0][t10],vr[6][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][t6 + 2][(t7 + 2) + 0][t10],vr[6][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][t6 + 2][t7 + 0][t10],vr[6][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5 + 1][t6 + 2][(t7 + 1) + 0][t10],vr[6][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][t6 + 2][(t7 + 2) + 0][t10],vr[6][z],vr[5][z]);
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 2][t7 + 0][t10 + 1],vr[7][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5][t6 + 2][(t7 + 1) + 0][t10 + 1],vr[7][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][t6 + 2][(t7 + 2) + 0][t10 + 1],vr[7][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][t6 + 2][t7 + 0][t10 + 1],vr[7][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5 + 1][t6 + 2][(t7 + 1) + 0][t10 + 1],vr[7][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][t6 + 2][(t7 + 2) + 0][t10 + 1],vr[7][z],vr[5][z]);
            }
            for(t10 = 0;t10 <= (31 - 1);t10 += 2) {
              for(size_t z=0;z<vl;z++) vr[6][z]=(&W[2][1][t10][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 2][t7 + 1][t10],vr[6][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[7][z]=(&W[2][1][t10 + 1][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5][t6 + 2][(t7 + 1) + 1][t10],vr[6][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][t6 + 2][(t7 + 2) + 1][t10],vr[6][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][t6 + 2][t7 + 1][t10],vr[6][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5 + 1][t6 + 2][(t7 + 1) + 1][t10],vr[6][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][t6 + 2][(t7 + 2) + 1][t10],vr[6][z],vr[5][z]);
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 2][t7 + 1][t10 + 1],vr[7][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5][t6 + 2][(t7 + 1) + 1][t10 + 1],vr[7][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][t6 + 2][(t7 + 2) + 1][t10 + 1],vr[7][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][t6 + 2][t7 + 1][t10 + 1],vr[7][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5 + 1][t6 + 2][(t7 + 1) + 1][t10 + 1],vr[7][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][t6 + 2][(t7 + 2) + 1][t10 + 1],vr[7][z],vr[5][z]);
            }
            for(t10 = 0;t10 <= (31 - 1);t10 += 2) {
              for(size_t z=0;z<vl;z++) vr[6][z]=(&W[2][2][t10][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 2][t7 + 2][t10],vr[6][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[7][z]=(&W[2][2][t10 + 1][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5][t6 + 2][(t7 + 1) + 2][t10],vr[6][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][t6 + 2][(t7 + 2) + 2][t10],vr[6][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][t6 + 2][t7 + 2][t10],vr[6][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5 + 1][t6 + 2][(t7 + 1) + 2][t10],vr[6][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][t6 + 2][(t7 + 2) + 2][t10],vr[6][z],vr[5][z]);
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 2][t7 + 2][t10 + 1],vr[7][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5][t6 + 2][(t7 + 1) + 2][t10 + 1],vr[7][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(I[t5][t6 + 2][(t7 + 2) + 2][t10 + 1],vr[7][z],vr[2][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(I[t5 + 1][t6 + 2][t7 + 2][t10 + 1],vr[7][z],vr[3][z]);
              for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(I[t5 + 1][t6 + 2][(t7 + 1) + 2][t10 + 1],vr[7][z],vr[4][z]);
              for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(I[t5 + 1][t6 + 2][(t7 + 2) + 2][t10 + 1],vr[7][z],vr[5][z]);
            }
            for(size_t z=0;z<vl;z++) (&O[t5][t6][t7][v_origin])[z]=vr[0][z];
            for(size_t z=0;z<vl;z++) (&O[t5][t6][t7 + 1][v_origin])[z]=vr[1][z];
            for(size_t z=0;z<vl;z++) (&O[t5][t6][t7 + 2][v_origin])[z]=vr[2][z];
            for(size_t z=0;z<vl;z++) (&O[t5 + 1][t6][t7][v_origin])[z]=vr[3][z];
            for(size_t z=0;z<vl;z++) (&O[t5 + 1][t6][t7 + 1][v_origin])[z]=vr[4][z];
            for(size_t z=0;z<vl;z++) (&O[t5 + 1][t6][t7 + 2][v_origin])[z]=vr[5][z];
          }
        }
        for(;t7 <= ((8 * t3) + 7);t7++) {
          v_origin=0;
          {
            for(size_t z=0;z<vl;z++) vr[0][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[1][z]=0.0f;
            for(t10 = 0;t10 <= (31 - 1);t10 += 2) {
              for(size_t z=0;z<vl;z++) vr[2][z]=(&W[0][0][t10][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 0][t7 + 0][t10],vr[2][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=(&W[0][0][t10 + 1][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5 + 1][t6 + 0][t7 + 0][t10],vr[2][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 0][t7 + 0][t10 + 1],vr[3][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5 + 1][t6 + 0][t7 + 0][t10 + 1],vr[3][z],vr[1][z]);
            }
            for(t10 = 0;t10 <= (31 - 1);t10 += 2) {
              for(size_t z=0;z<vl;z++) vr[2][z]=(&W[0][1][t10][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 0][t7 + 1][t10],vr[2][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=(&W[0][1][t10 + 1][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5 + 1][t6 + 0][t7 + 1][t10],vr[2][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 0][t7 + 1][t10 + 1],vr[3][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5 + 1][t6 + 0][t7 + 1][t10 + 1],vr[3][z],vr[1][z]);
            }
            for(t10 = 0;t10 <= (31 - 1);t10 += 2) {
              for(size_t z=0;z<vl;z++) vr[2][z]=(&W[0][2][t10][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 0][t7 + 2][t10],vr[2][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=(&W[0][2][t10 + 1][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5 + 1][t6 + 0][t7 + 2][t10],vr[2][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 0][t7 + 2][t10 + 1],vr[3][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5 + 1][t6 + 0][t7 + 2][t10 + 1],vr[3][z],vr[1][z]);
            }
            for(t10 = 0;t10 <= (31 - 1);t10 += 2) {
              for(size_t z=0;z<vl;z++) vr[2][z]=(&W[1][0][t10][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 1][t7 + 0][t10],vr[2][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=(&W[1][0][t10 + 1][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5 + 1][t6 + 1][t7 + 0][t10],vr[2][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 1][t7 + 0][t10 + 1],vr[3][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5 + 1][t6 + 1][t7 + 0][t10 + 1],vr[3][z],vr[1][z]);
            }
            for(t10 = 0;t10 <= (31 - 1);t10 += 2) {
              for(size_t z=0;z<vl;z++) vr[2][z]=(&W[1][1][t10][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 1][t7 + 1][t10],vr[2][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=(&W[1][1][t10 + 1][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5 + 1][t6 + 1][t7 + 1][t10],vr[2][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 1][t7 + 1][t10 + 1],vr[3][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5 + 1][t6 + 1][t7 + 1][t10 + 1],vr[3][z],vr[1][z]);
            }
            for(t10 = 0;t10 <= (31 - 1);t10 += 2) {
              for(size_t z=0;z<vl;z++) vr[2][z]=(&W[1][2][t10][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 1][t7 + 2][t10],vr[2][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=(&W[1][2][t10 + 1][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5 + 1][t6 + 1][t7 + 2][t10],vr[2][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 1][t7 + 2][t10 + 1],vr[3][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5 + 1][t6 + 1][t7 + 2][t10 + 1],vr[3][z],vr[1][z]);
            }
            for(t10 = 0;t10 <= (31 - 1);t10 += 2) {
              for(size_t z=0;z<vl;z++) vr[2][z]=(&W[2][0][t10][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 2][t7 + 0][t10],vr[2][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=(&W[2][0][t10 + 1][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5 + 1][t6 + 2][t7 + 0][t10],vr[2][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 2][t7 + 0][t10 + 1],vr[3][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5 + 1][t6 + 2][t7 + 0][t10 + 1],vr[3][z],vr[1][z]);
            }
            for(t10 = 0;t10 <= (31 - 1);t10 += 2) {
              for(size_t z=0;z<vl;z++) vr[2][z]=(&W[2][1][t10][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 2][t7 + 1][t10],vr[2][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=(&W[2][1][t10 + 1][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5 + 1][t6 + 2][t7 + 1][t10],vr[2][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 2][t7 + 1][t10 + 1],vr[3][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5 + 1][t6 + 2][t7 + 1][t10 + 1],vr[3][z],vr[1][z]);
            }
            for(t10 = 0;t10 <= (31 - 1);t10 += 2) {
              for(size_t z=0;z<vl;z++) vr[2][z]=(&W[2][2][t10][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 2][t7 + 2][t10],vr[2][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[3][z]=(&W[2][2][t10 + 1][v_origin])[z];
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5 + 1][t6 + 2][t7 + 2][t10],vr[2][z],vr[1][z]);
              for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(I[t5][t6 + 2][t7 + 2][t10 + 1],vr[3][z],vr[0][z]);
              for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(I[t5 + 1][t6 + 2][t7 + 2][t10 + 1],vr[3][z],vr[1][z]);
            }
            for(size_t z=0;z<vl;z++) (&O[t5][t6][t7][v_origin])[z]=vr[0][z];
            for(size_t z=0;z<vl;z++) (&O[t5 + 1][t6][t7][v_origin])[z]=vr[1][z];
          }
        }
      }
    }
  }
}
