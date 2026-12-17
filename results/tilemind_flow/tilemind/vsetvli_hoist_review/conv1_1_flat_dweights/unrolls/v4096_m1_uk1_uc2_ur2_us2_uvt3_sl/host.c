#include <stddef.h>
#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
extern float I[32][3][1158];
extern float W[32][32][1088];
extern float O[32][3][3][3];
void kernel(void) {
  int t1,t2,t3,t4,t5,t6,t7,t8,t9,t10,t11;
  long v_origin; size_t vl;
  float vr[32][128];
  vl=128;
  for(t5 = 0;t5 <= 3;t5++) {
    for(t6 = 0;t6 <= 31;t6++) {
      for(t7 = 0;t7 <= (2 - 1);t7 += 2) {
        for(t8 = 0;t8 <= (2 - 1);t8 += 2) {
          for(t9 = 0;t9 <= (2 - 1);t9 += 2) {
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
            for(size_t z=0;z<vl;z++) vr[18][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[19][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[20][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[21][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[22][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[23][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[24][z]=0.0f;
            for(t10 = 8 * t5;t10 <= ((8 * t5) + 7);t10++) {
              for(v_origin=0;v_origin<=384;v_origin+=384) {
                for(size_t z=0;z<vl;z++) vr[26][z]=(&I[t10][t7][((34 * t8) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[25][z]=(&W[t10][t6][v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(vr[26][z],vr[25][z],vr[1][z]);
                for(size_t z=0;z+1<vl;z++) vr[27][z]=vr[26][z+1]; vr[27][vl-1]=*(&I[t10][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1);
                for(size_t z=0;z<vl;z++) vr[28][z]=(&I[t10][t7][((34 * (t8 + 1)) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(vr[27][z],vr[25][z],vr[2][z]);
                for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(vr[28][z],vr[25][z],vr[3][z]);
                for(size_t z=0;z+1<vl;z++) vr[26][z]=vr[28][z+1]; vr[26][vl-1]=*(&I[t10][t7][((34 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1);
                for(size_t z=0;z<vl;z++) vr[27][z]=(&I[t10][t7 + 1][((34 * t8) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(vr[26][z],vr[25][z],vr[4][z]);
                for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(vr[27][z],vr[25][z],vr[5][z]);
                for(size_t z=0;z+1<vl;z++) vr[26][z]=vr[27][z+1]; vr[26][vl-1]=*(&I[t10][t7 + 1][((34 * t8) + (t9 + 1)) + v_origin]+vl-1);
                for(size_t z=0;z<vl;z++) vr[28][z]=(&I[t10][t7 + 1][((34 * (t8 + 1)) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[6][z]=__builtin_fmaf(vr[26][z],vr[25][z],vr[6][z]);
                for(size_t z=0;z<vl;z++) vr[7][z]=__builtin_fmaf(vr[28][z],vr[25][z],vr[7][z]);
                for(size_t z=0;z+1<vl;z++) vr[26][z]=vr[28][z+1]; vr[26][vl-1]=*(&I[t10][t7 + 1][((34 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1);
                for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(vr[26][z],vr[25][z],vr[8][z]);
                for(size_t z=0;z<vl;z++) vr[26][z]=(&I[t10][t7][((34 * t8) + t9) + (v_origin + 128)])[z];
                for(size_t z=0;z<vl;z++) vr[25][z]=(&W[t10][t6][v_origin + 128])[z];
                for(size_t z=0;z<vl;z++) vr[9][z]=__builtin_fmaf(vr[26][z],vr[25][z],vr[9][z]);
                for(size_t z=0;z+1<vl;z++) vr[27][z]=vr[26][z+1]; vr[27][vl-1]=*(&I[t10][t7][((34 * t8) + (t9 + 1)) + (v_origin + 128)]+vl-1);
                for(size_t z=0;z<vl;z++) vr[28][z]=(&I[t10][t7][((34 * (t8 + 1)) + t9) + (v_origin + 128)])[z];
                for(size_t z=0;z<vl;z++) vr[10][z]=__builtin_fmaf(vr[27][z],vr[25][z],vr[10][z]);
                for(size_t z=0;z<vl;z++) vr[11][z]=__builtin_fmaf(vr[28][z],vr[25][z],vr[11][z]);
                for(size_t z=0;z+1<vl;z++) vr[26][z]=vr[28][z+1]; vr[26][vl-1]=*(&I[t10][t7][((34 * (t8 + 1)) + (t9 + 1)) + (v_origin + 128)]+vl-1);
                for(size_t z=0;z<vl;z++) vr[27][z]=(&I[t10][t7 + 1][((34 * t8) + t9) + (v_origin + 128)])[z];
                for(size_t z=0;z<vl;z++) vr[12][z]=__builtin_fmaf(vr[26][z],vr[25][z],vr[12][z]);
                for(size_t z=0;z<vl;z++) vr[13][z]=__builtin_fmaf(vr[27][z],vr[25][z],vr[13][z]);
                for(size_t z=0;z+1<vl;z++) vr[26][z]=vr[27][z+1]; vr[26][vl-1]=*(&I[t10][t7 + 1][((34 * t8) + (t9 + 1)) + (v_origin + 128)]+vl-1);
                for(size_t z=0;z<vl;z++) vr[28][z]=(&I[t10][t7 + 1][((34 * (t8 + 1)) + t9) + (v_origin + 128)])[z];
                for(size_t z=0;z<vl;z++) vr[14][z]=__builtin_fmaf(vr[26][z],vr[25][z],vr[14][z]);
                for(size_t z=0;z<vl;z++) vr[15][z]=__builtin_fmaf(vr[28][z],vr[25][z],vr[15][z]);
                for(size_t z=0;z+1<vl;z++) vr[26][z]=vr[28][z+1]; vr[26][vl-1]=*(&I[t10][t7 + 1][((34 * (t8 + 1)) + (t9 + 1)) + (v_origin + 128)]+vl-1);
                for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(vr[26][z],vr[25][z],vr[16][z]);
                for(size_t z=0;z<vl;z++) vr[26][z]=(&I[t10][t7][((34 * t8) + t9) + (v_origin + 256)])[z];
                for(size_t z=0;z<vl;z++) vr[25][z]=(&W[t10][t6][v_origin + 256])[z];
                for(size_t z=0;z<vl;z++) vr[17][z]=__builtin_fmaf(vr[26][z],vr[25][z],vr[17][z]);
                for(size_t z=0;z+1<vl;z++) vr[27][z]=vr[26][z+1]; vr[27][vl-1]=*(&I[t10][t7][((34 * t8) + (t9 + 1)) + (v_origin + 256)]+vl-1);
                for(size_t z=0;z<vl;z++) vr[28][z]=(&I[t10][t7][((34 * (t8 + 1)) + t9) + (v_origin + 256)])[z];
                for(size_t z=0;z<vl;z++) vr[18][z]=__builtin_fmaf(vr[27][z],vr[25][z],vr[18][z]);
                for(size_t z=0;z<vl;z++) vr[19][z]=__builtin_fmaf(vr[28][z],vr[25][z],vr[19][z]);
                for(size_t z=0;z+1<vl;z++) vr[26][z]=vr[28][z+1]; vr[26][vl-1]=*(&I[t10][t7][((34 * (t8 + 1)) + (t9 + 1)) + (v_origin + 256)]+vl-1);
                for(size_t z=0;z<vl;z++) vr[27][z]=(&I[t10][t7 + 1][((34 * t8) + t9) + (v_origin + 256)])[z];
                for(size_t z=0;z<vl;z++) vr[20][z]=__builtin_fmaf(vr[26][z],vr[25][z],vr[20][z]);
                for(size_t z=0;z<vl;z++) vr[21][z]=__builtin_fmaf(vr[27][z],vr[25][z],vr[21][z]);
                for(size_t z=0;z+1<vl;z++) vr[26][z]=vr[27][z+1]; vr[26][vl-1]=*(&I[t10][t7 + 1][((34 * t8) + (t9 + 1)) + (v_origin + 256)]+vl-1);
                for(size_t z=0;z<vl;z++) vr[28][z]=(&I[t10][t7 + 1][((34 * (t8 + 1)) + t9) + (v_origin + 256)])[z];
                for(size_t z=0;z<vl;z++) vr[22][z]=__builtin_fmaf(vr[26][z],vr[25][z],vr[22][z]);
                for(size_t z=0;z<vl;z++) vr[23][z]=__builtin_fmaf(vr[28][z],vr[25][z],vr[23][z]);
                for(size_t z=0;z+1<vl;z++) vr[26][z]=vr[28][z+1]; vr[26][vl-1]=*(&I[t10][t7 + 1][((34 * (t8 + 1)) + (t9 + 1)) + (v_origin + 256)]+vl-1);
                for(size_t z=0;z<vl;z++) vr[24][z]=__builtin_fmaf(vr[26][z],vr[25][z],vr[24][z]);
              }
              v_origin=768;
              {
                for(size_t z=0;z<vl;z++) vr[26][z]=(&I[t10][t7][((34 * t8) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[25][z]=(&W[t10][t6][v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(vr[26][z],vr[25][z],vr[1][z]);
                for(size_t z=0;z+1<vl;z++) vr[27][z]=vr[26][z+1]; vr[27][vl-1]=*(&I[t10][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1);
                for(size_t z=0;z<vl;z++) vr[28][z]=(&I[t10][t7][((34 * (t8 + 1)) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(vr[27][z],vr[25][z],vr[2][z]);
                for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(vr[28][z],vr[25][z],vr[3][z]);
                for(size_t z=0;z+1<vl;z++) vr[26][z]=vr[28][z+1]; vr[26][vl-1]=*(&I[t10][t7][((34 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1);
                for(size_t z=0;z<vl;z++) vr[27][z]=(&I[t10][t7 + 1][((34 * t8) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(vr[26][z],vr[25][z],vr[4][z]);
                for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(vr[27][z],vr[25][z],vr[5][z]);
                for(size_t z=0;z+1<vl;z++) vr[26][z]=vr[27][z+1]; vr[26][vl-1]=*(&I[t10][t7 + 1][((34 * t8) + (t9 + 1)) + v_origin]+vl-1);
                for(size_t z=0;z<vl;z++) vr[28][z]=(&I[t10][t7 + 1][((34 * (t8 + 1)) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[6][z]=__builtin_fmaf(vr[26][z],vr[25][z],vr[6][z]);
                for(size_t z=0;z<vl;z++) vr[7][z]=__builtin_fmaf(vr[28][z],vr[25][z],vr[7][z]);
                for(size_t z=0;z+1<vl;z++) vr[26][z]=vr[28][z+1]; vr[26][vl-1]=*(&I[t10][t7 + 1][((34 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1);
                for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(vr[26][z],vr[25][z],vr[8][z]);
                for(size_t z=0;z<vl;z++) vr[26][z]=(&I[t10][t7][((34 * t8) + t9) + (v_origin + 128)])[z];
                for(size_t z=0;z<vl;z++) vr[25][z]=(&W[t10][t6][v_origin + 128])[z];
                for(size_t z=0;z<vl;z++) vr[9][z]=__builtin_fmaf(vr[26][z],vr[25][z],vr[9][z]);
                for(size_t z=0;z+1<vl;z++) vr[27][z]=vr[26][z+1]; vr[27][vl-1]=*(&I[t10][t7][((34 * t8) + (t9 + 1)) + (v_origin + 128)]+vl-1);
                for(size_t z=0;z<vl;z++) vr[28][z]=(&I[t10][t7][((34 * (t8 + 1)) + t9) + (v_origin + 128)])[z];
                for(size_t z=0;z<vl;z++) vr[10][z]=__builtin_fmaf(vr[27][z],vr[25][z],vr[10][z]);
                for(size_t z=0;z<vl;z++) vr[11][z]=__builtin_fmaf(vr[28][z],vr[25][z],vr[11][z]);
                for(size_t z=0;z+1<vl;z++) vr[26][z]=vr[28][z+1]; vr[26][vl-1]=*(&I[t10][t7][((34 * (t8 + 1)) + (t9 + 1)) + (v_origin + 128)]+vl-1);
                for(size_t z=0;z<vl;z++) vr[27][z]=(&I[t10][t7 + 1][((34 * t8) + t9) + (v_origin + 128)])[z];
                for(size_t z=0;z<vl;z++) vr[12][z]=__builtin_fmaf(vr[26][z],vr[25][z],vr[12][z]);
                for(size_t z=0;z<vl;z++) vr[13][z]=__builtin_fmaf(vr[27][z],vr[25][z],vr[13][z]);
                for(size_t z=0;z+1<vl;z++) vr[26][z]=vr[27][z+1]; vr[26][vl-1]=*(&I[t10][t7 + 1][((34 * t8) + (t9 + 1)) + (v_origin + 128)]+vl-1);
                for(size_t z=0;z<vl;z++) vr[28][z]=(&I[t10][t7 + 1][((34 * (t8 + 1)) + t9) + (v_origin + 128)])[z];
                for(size_t z=0;z<vl;z++) vr[14][z]=__builtin_fmaf(vr[26][z],vr[25][z],vr[14][z]);
                for(size_t z=0;z<vl;z++) vr[15][z]=__builtin_fmaf(vr[28][z],vr[25][z],vr[15][z]);
                for(size_t z=0;z+1<vl;z++) vr[26][z]=vr[28][z+1]; vr[26][vl-1]=*(&I[t10][t7 + 1][((34 * (t8 + 1)) + (t9 + 1)) + (v_origin + 128)]+vl-1);
                for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(vr[26][z],vr[25][z],vr[16][z]);
              }
            }
            vl=64;
            for(t10 = 8 * t5;t10 <= ((8 * t5) + 7);t10++) {
              v_origin=1024;
              {
                for(size_t z=0;z<vl;z++) vr[26][z]=(&I[t10][t7][((34 * t8) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[25][z]=(&W[t10][t6][v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[17][z]=__builtin_fmaf(vr[26][z],vr[25][z],vr[17][z]);
                for(size_t z=0;z+1<vl;z++) vr[27][z]=vr[26][z+1]; vr[27][vl-1]=*(&I[t10][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1);
                for(size_t z=0;z<vl;z++) vr[28][z]=(&I[t10][t7][((34 * (t8 + 1)) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[18][z]=__builtin_fmaf(vr[27][z],vr[25][z],vr[18][z]);
                for(size_t z=0;z<vl;z++) vr[19][z]=__builtin_fmaf(vr[28][z],vr[25][z],vr[19][z]);
                for(size_t z=0;z+1<vl;z++) vr[26][z]=vr[28][z+1]; vr[26][vl-1]=*(&I[t10][t7][((34 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1);
                for(size_t z=0;z<vl;z++) vr[27][z]=(&I[t10][t7 + 1][((34 * t8) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[20][z]=__builtin_fmaf(vr[26][z],vr[25][z],vr[20][z]);
                for(size_t z=0;z<vl;z++) vr[21][z]=__builtin_fmaf(vr[27][z],vr[25][z],vr[21][z]);
                for(size_t z=0;z+1<vl;z++) vr[26][z]=vr[27][z+1]; vr[26][vl-1]=*(&I[t10][t7 + 1][((34 * t8) + (t9 + 1)) + v_origin]+vl-1);
                for(size_t z=0;z<vl;z++) vr[28][z]=(&I[t10][t7 + 1][((34 * (t8 + 1)) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[22][z]=__builtin_fmaf(vr[26][z],vr[25][z],vr[22][z]);
                for(size_t z=0;z<vl;z++) vr[23][z]=__builtin_fmaf(vr[28][z],vr[25][z],vr[23][z]);
                for(size_t z=0;z+1<vl;z++) vr[26][z]=vr[28][z+1]; vr[26][vl-1]=*(&I[t10][t7 + 1][((34 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1);
                for(size_t z=0;z<vl;z++) vr[24][z]=__builtin_fmaf(vr[26][z],vr[25][z],vr[24][z]);
              }
            }
            vl=128;
            float sum_0=0.0f;
            float reduced_0_0;
            reduced_0_0=0; for(size_t z=0;z<128;z++) reduced_0_0+=vr[1][z];
            sum_0+=reduced_0_0;
            float reduced_0_1;
            reduced_0_1=0; for(size_t z=0;z<128;z++) reduced_0_1+=vr[9][z];
            sum_0+=reduced_0_1;
            float reduced_0_2;
            reduced_0_2=0; for(size_t z=0;z<128;z++) reduced_0_2+=vr[17][z];
            sum_0+=reduced_0_2;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
            float sum_1=0.0f;
            float reduced_1_0;
            reduced_1_0=0; for(size_t z=0;z<128;z++) reduced_1_0+=vr[2][z];
            sum_1+=reduced_1_0;
            float reduced_1_1;
            reduced_1_1=0; for(size_t z=0;z<128;z++) reduced_1_1+=vr[10][z];
            sum_1+=reduced_1_1;
            float reduced_1_2;
            reduced_1_2=0; for(size_t z=0;z<128;z++) reduced_1_2+=vr[18][z];
            sum_1+=reduced_1_2;
            O[t6][t7][t8][t9 + 1]=(t5 == 0) ? sum_1 : O[t6][t7][t8][t9 + 1]+sum_1;
            float sum_2=0.0f;
            float reduced_2_0;
            reduced_2_0=0; for(size_t z=0;z<128;z++) reduced_2_0+=vr[3][z];
            sum_2+=reduced_2_0;
            float reduced_2_1;
            reduced_2_1=0; for(size_t z=0;z<128;z++) reduced_2_1+=vr[11][z];
            sum_2+=reduced_2_1;
            float reduced_2_2;
            reduced_2_2=0; for(size_t z=0;z<128;z++) reduced_2_2+=vr[19][z];
            sum_2+=reduced_2_2;
            O[t6][t7][t8 + 1][t9]=(t5 == 0) ? sum_2 : O[t6][t7][t8 + 1][t9]+sum_2;
            float sum_3=0.0f;
            float reduced_3_0;
            reduced_3_0=0; for(size_t z=0;z<128;z++) reduced_3_0+=vr[4][z];
            sum_3+=reduced_3_0;
            float reduced_3_1;
            reduced_3_1=0; for(size_t z=0;z<128;z++) reduced_3_1+=vr[12][z];
            sum_3+=reduced_3_1;
            float reduced_3_2;
            reduced_3_2=0; for(size_t z=0;z<128;z++) reduced_3_2+=vr[20][z];
            sum_3+=reduced_3_2;
            O[t6][t7][t8 + 1][t9 + 1]=(t5 == 0) ? sum_3 : O[t6][t7][t8 + 1][t9 + 1]+sum_3;
            float sum_4=0.0f;
            float reduced_4_0;
            reduced_4_0=0; for(size_t z=0;z<128;z++) reduced_4_0+=vr[5][z];
            sum_4+=reduced_4_0;
            float reduced_4_1;
            reduced_4_1=0; for(size_t z=0;z<128;z++) reduced_4_1+=vr[13][z];
            sum_4+=reduced_4_1;
            float reduced_4_2;
            reduced_4_2=0; for(size_t z=0;z<128;z++) reduced_4_2+=vr[21][z];
            sum_4+=reduced_4_2;
            O[t6][t7 + 1][t8][t9]=(t5 == 0) ? sum_4 : O[t6][t7 + 1][t8][t9]+sum_4;
            float sum_5=0.0f;
            float reduced_5_0;
            reduced_5_0=0; for(size_t z=0;z<128;z++) reduced_5_0+=vr[6][z];
            sum_5+=reduced_5_0;
            float reduced_5_1;
            reduced_5_1=0; for(size_t z=0;z<128;z++) reduced_5_1+=vr[14][z];
            sum_5+=reduced_5_1;
            float reduced_5_2;
            reduced_5_2=0; for(size_t z=0;z<128;z++) reduced_5_2+=vr[22][z];
            sum_5+=reduced_5_2;
            O[t6][t7 + 1][t8][t9 + 1]=(t5 == 0) ? sum_5 : O[t6][t7 + 1][t8][t9 + 1]+sum_5;
            float sum_6=0.0f;
            float reduced_6_0;
            reduced_6_0=0; for(size_t z=0;z<128;z++) reduced_6_0+=vr[7][z];
            sum_6+=reduced_6_0;
            float reduced_6_1;
            reduced_6_1=0; for(size_t z=0;z<128;z++) reduced_6_1+=vr[15][z];
            sum_6+=reduced_6_1;
            float reduced_6_2;
            reduced_6_2=0; for(size_t z=0;z<128;z++) reduced_6_2+=vr[23][z];
            sum_6+=reduced_6_2;
            O[t6][t7 + 1][t8 + 1][t9]=(t5 == 0) ? sum_6 : O[t6][t7 + 1][t8 + 1][t9]+sum_6;
            float sum_7=0.0f;
            float reduced_7_0;
            reduced_7_0=0; for(size_t z=0;z<128;z++) reduced_7_0+=vr[8][z];
            sum_7+=reduced_7_0;
            float reduced_7_1;
            reduced_7_1=0; for(size_t z=0;z<128;z++) reduced_7_1+=vr[16][z];
            sum_7+=reduced_7_1;
            float reduced_7_2;
            reduced_7_2=0; for(size_t z=0;z<128;z++) reduced_7_2+=vr[24][z];
            sum_7+=reduced_7_2;
            O[t6][t7 + 1][t8 + 1][t9 + 1]=(t5 == 0) ? sum_7 : O[t6][t7 + 1][t8 + 1][t9 + 1]+sum_7;
          }
          for(;t9 <= 2;t9++) {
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
            for(t10 = 8 * t5;t10 <= ((8 * t5) + 7);t10++) {
              for(v_origin=0;v_origin<=384;v_origin+=384) {
                for(size_t z=0;z<vl;z++) vr[14][z]=(&I[t10][t7][((34 * t8) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[13][z]=(&W[t10][t6][v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(vr[14][z],vr[13][z],vr[1][z]);
                for(size_t z=0;z<vl;z++) vr[15][z]=(&I[t10][t7][((34 * (t8 + 1)) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(vr[15][z],vr[13][z],vr[2][z]);
                for(size_t z=0;z<vl;z++) vr[14][z]=(&I[t10][t7 + 1][((34 * t8) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(vr[14][z],vr[13][z],vr[3][z]);
                for(size_t z=0;z<vl;z++) vr[15][z]=(&I[t10][t7 + 1][((34 * (t8 + 1)) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(vr[15][z],vr[13][z],vr[4][z]);
                for(size_t z=0;z<vl;z++) vr[14][z]=(&I[t10][t7][((34 * t8) + t9) + (v_origin + 128)])[z];
                for(size_t z=0;z<vl;z++) vr[13][z]=(&W[t10][t6][v_origin + 128])[z];
                for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(vr[14][z],vr[13][z],vr[5][z]);
                for(size_t z=0;z<vl;z++) vr[15][z]=(&I[t10][t7][((34 * (t8 + 1)) + t9) + (v_origin + 128)])[z];
                for(size_t z=0;z<vl;z++) vr[6][z]=__builtin_fmaf(vr[15][z],vr[13][z],vr[6][z]);
                for(size_t z=0;z<vl;z++) vr[14][z]=(&I[t10][t7 + 1][((34 * t8) + t9) + (v_origin + 128)])[z];
                for(size_t z=0;z<vl;z++) vr[7][z]=__builtin_fmaf(vr[14][z],vr[13][z],vr[7][z]);
                for(size_t z=0;z<vl;z++) vr[15][z]=(&I[t10][t7 + 1][((34 * (t8 + 1)) + t9) + (v_origin + 128)])[z];
                for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(vr[15][z],vr[13][z],vr[8][z]);
                for(size_t z=0;z<vl;z++) vr[14][z]=(&I[t10][t7][((34 * t8) + t9) + (v_origin + 256)])[z];
                for(size_t z=0;z<vl;z++) vr[13][z]=(&W[t10][t6][v_origin + 256])[z];
                for(size_t z=0;z<vl;z++) vr[9][z]=__builtin_fmaf(vr[14][z],vr[13][z],vr[9][z]);
                for(size_t z=0;z<vl;z++) vr[15][z]=(&I[t10][t7][((34 * (t8 + 1)) + t9) + (v_origin + 256)])[z];
                for(size_t z=0;z<vl;z++) vr[10][z]=__builtin_fmaf(vr[15][z],vr[13][z],vr[10][z]);
                for(size_t z=0;z<vl;z++) vr[14][z]=(&I[t10][t7 + 1][((34 * t8) + t9) + (v_origin + 256)])[z];
                for(size_t z=0;z<vl;z++) vr[11][z]=__builtin_fmaf(vr[14][z],vr[13][z],vr[11][z]);
                for(size_t z=0;z<vl;z++) vr[15][z]=(&I[t10][t7 + 1][((34 * (t8 + 1)) + t9) + (v_origin + 256)])[z];
                for(size_t z=0;z<vl;z++) vr[12][z]=__builtin_fmaf(vr[15][z],vr[13][z],vr[12][z]);
              }
              v_origin=768;
              {
                for(size_t z=0;z<vl;z++) vr[14][z]=(&I[t10][t7][((34 * t8) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[13][z]=(&W[t10][t6][v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(vr[14][z],vr[13][z],vr[1][z]);
                for(size_t z=0;z<vl;z++) vr[15][z]=(&I[t10][t7][((34 * (t8 + 1)) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(vr[15][z],vr[13][z],vr[2][z]);
                for(size_t z=0;z<vl;z++) vr[14][z]=(&I[t10][t7 + 1][((34 * t8) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(vr[14][z],vr[13][z],vr[3][z]);
                for(size_t z=0;z<vl;z++) vr[15][z]=(&I[t10][t7 + 1][((34 * (t8 + 1)) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(vr[15][z],vr[13][z],vr[4][z]);
                for(size_t z=0;z<vl;z++) vr[14][z]=(&I[t10][t7][((34 * t8) + t9) + (v_origin + 128)])[z];
                for(size_t z=0;z<vl;z++) vr[13][z]=(&W[t10][t6][v_origin + 128])[z];
                for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(vr[14][z],vr[13][z],vr[5][z]);
                for(size_t z=0;z<vl;z++) vr[15][z]=(&I[t10][t7][((34 * (t8 + 1)) + t9) + (v_origin + 128)])[z];
                for(size_t z=0;z<vl;z++) vr[6][z]=__builtin_fmaf(vr[15][z],vr[13][z],vr[6][z]);
                for(size_t z=0;z<vl;z++) vr[14][z]=(&I[t10][t7 + 1][((34 * t8) + t9) + (v_origin + 128)])[z];
                for(size_t z=0;z<vl;z++) vr[7][z]=__builtin_fmaf(vr[14][z],vr[13][z],vr[7][z]);
                for(size_t z=0;z<vl;z++) vr[15][z]=(&I[t10][t7 + 1][((34 * (t8 + 1)) + t9) + (v_origin + 128)])[z];
                for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(vr[15][z],vr[13][z],vr[8][z]);
              }
            }
            vl=64;
            for(t10 = 8 * t5;t10 <= ((8 * t5) + 7);t10++) {
              v_origin=1024;
              {
                for(size_t z=0;z<vl;z++) vr[14][z]=(&I[t10][t7][((34 * t8) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[13][z]=(&W[t10][t6][v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[9][z]=__builtin_fmaf(vr[14][z],vr[13][z],vr[9][z]);
                for(size_t z=0;z<vl;z++) vr[15][z]=(&I[t10][t7][((34 * (t8 + 1)) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[10][z]=__builtin_fmaf(vr[15][z],vr[13][z],vr[10][z]);
                for(size_t z=0;z<vl;z++) vr[14][z]=(&I[t10][t7 + 1][((34 * t8) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[11][z]=__builtin_fmaf(vr[14][z],vr[13][z],vr[11][z]);
                for(size_t z=0;z<vl;z++) vr[15][z]=(&I[t10][t7 + 1][((34 * (t8 + 1)) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[12][z]=__builtin_fmaf(vr[15][z],vr[13][z],vr[12][z]);
              }
            }
            vl=128;
            float sum_0=0.0f;
            float reduced_0_0;
            reduced_0_0=0; for(size_t z=0;z<128;z++) reduced_0_0+=vr[1][z];
            sum_0+=reduced_0_0;
            float reduced_0_1;
            reduced_0_1=0; for(size_t z=0;z<128;z++) reduced_0_1+=vr[5][z];
            sum_0+=reduced_0_1;
            float reduced_0_2;
            reduced_0_2=0; for(size_t z=0;z<128;z++) reduced_0_2+=vr[9][z];
            sum_0+=reduced_0_2;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
            float sum_1=0.0f;
            float reduced_1_0;
            reduced_1_0=0; for(size_t z=0;z<128;z++) reduced_1_0+=vr[2][z];
            sum_1+=reduced_1_0;
            float reduced_1_1;
            reduced_1_1=0; for(size_t z=0;z<128;z++) reduced_1_1+=vr[6][z];
            sum_1+=reduced_1_1;
            float reduced_1_2;
            reduced_1_2=0; for(size_t z=0;z<128;z++) reduced_1_2+=vr[10][z];
            sum_1+=reduced_1_2;
            O[t6][t7][t8 + 1][t9]=(t5 == 0) ? sum_1 : O[t6][t7][t8 + 1][t9]+sum_1;
            float sum_2=0.0f;
            float reduced_2_0;
            reduced_2_0=0; for(size_t z=0;z<128;z++) reduced_2_0+=vr[3][z];
            sum_2+=reduced_2_0;
            float reduced_2_1;
            reduced_2_1=0; for(size_t z=0;z<128;z++) reduced_2_1+=vr[7][z];
            sum_2+=reduced_2_1;
            float reduced_2_2;
            reduced_2_2=0; for(size_t z=0;z<128;z++) reduced_2_2+=vr[11][z];
            sum_2+=reduced_2_2;
            O[t6][t7 + 1][t8][t9]=(t5 == 0) ? sum_2 : O[t6][t7 + 1][t8][t9]+sum_2;
            float sum_3=0.0f;
            float reduced_3_0;
            reduced_3_0=0; for(size_t z=0;z<128;z++) reduced_3_0+=vr[4][z];
            sum_3+=reduced_3_0;
            float reduced_3_1;
            reduced_3_1=0; for(size_t z=0;z<128;z++) reduced_3_1+=vr[8][z];
            sum_3+=reduced_3_1;
            float reduced_3_2;
            reduced_3_2=0; for(size_t z=0;z<128;z++) reduced_3_2+=vr[12][z];
            sum_3+=reduced_3_2;
            O[t6][t7 + 1][t8 + 1][t9]=(t5 == 0) ? sum_3 : O[t6][t7 + 1][t8 + 1][t9]+sum_3;
          }
        }
        for(;t8 <= 2;t8++) {
          for(t9 = 0;t9 <= (2 - 1);t9 += 2) {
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
            for(t10 = 8 * t5;t10 <= ((8 * t5) + 7);t10++) {
              for(v_origin=0;v_origin<=384;v_origin+=384) {
                for(size_t z=0;z<vl;z++) vr[14][z]=(&I[t10][t7][((34 * t8) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[13][z]=(&W[t10][t6][v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(vr[14][z],vr[13][z],vr[1][z]);
                for(size_t z=0;z+1<vl;z++) vr[15][z]=vr[14][z+1]; vr[15][vl-1]=*(&I[t10][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1);
                for(size_t z=0;z<vl;z++) vr[16][z]=(&I[t10][t7 + 1][((34 * t8) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(vr[15][z],vr[13][z],vr[2][z]);
                for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(vr[16][z],vr[13][z],vr[3][z]);
                for(size_t z=0;z+1<vl;z++) vr[14][z]=vr[16][z+1]; vr[14][vl-1]=*(&I[t10][t7 + 1][((34 * t8) + (t9 + 1)) + v_origin]+vl-1);
                for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(vr[14][z],vr[13][z],vr[4][z]);
                for(size_t z=0;z<vl;z++) vr[14][z]=(&I[t10][t7][((34 * t8) + t9) + (v_origin + 128)])[z];
                for(size_t z=0;z<vl;z++) vr[13][z]=(&W[t10][t6][v_origin + 128])[z];
                for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(vr[14][z],vr[13][z],vr[5][z]);
                for(size_t z=0;z+1<vl;z++) vr[15][z]=vr[14][z+1]; vr[15][vl-1]=*(&I[t10][t7][((34 * t8) + (t9 + 1)) + (v_origin + 128)]+vl-1);
                for(size_t z=0;z<vl;z++) vr[16][z]=(&I[t10][t7 + 1][((34 * t8) + t9) + (v_origin + 128)])[z];
                for(size_t z=0;z<vl;z++) vr[6][z]=__builtin_fmaf(vr[15][z],vr[13][z],vr[6][z]);
                for(size_t z=0;z<vl;z++) vr[7][z]=__builtin_fmaf(vr[16][z],vr[13][z],vr[7][z]);
                for(size_t z=0;z+1<vl;z++) vr[14][z]=vr[16][z+1]; vr[14][vl-1]=*(&I[t10][t7 + 1][((34 * t8) + (t9 + 1)) + (v_origin + 128)]+vl-1);
                for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(vr[14][z],vr[13][z],vr[8][z]);
                for(size_t z=0;z<vl;z++) vr[14][z]=(&I[t10][t7][((34 * t8) + t9) + (v_origin + 256)])[z];
                for(size_t z=0;z<vl;z++) vr[13][z]=(&W[t10][t6][v_origin + 256])[z];
                for(size_t z=0;z<vl;z++) vr[9][z]=__builtin_fmaf(vr[14][z],vr[13][z],vr[9][z]);
                for(size_t z=0;z+1<vl;z++) vr[15][z]=vr[14][z+1]; vr[15][vl-1]=*(&I[t10][t7][((34 * t8) + (t9 + 1)) + (v_origin + 256)]+vl-1);
                for(size_t z=0;z<vl;z++) vr[16][z]=(&I[t10][t7 + 1][((34 * t8) + t9) + (v_origin + 256)])[z];
                for(size_t z=0;z<vl;z++) vr[10][z]=__builtin_fmaf(vr[15][z],vr[13][z],vr[10][z]);
                for(size_t z=0;z<vl;z++) vr[11][z]=__builtin_fmaf(vr[16][z],vr[13][z],vr[11][z]);
                for(size_t z=0;z+1<vl;z++) vr[14][z]=vr[16][z+1]; vr[14][vl-1]=*(&I[t10][t7 + 1][((34 * t8) + (t9 + 1)) + (v_origin + 256)]+vl-1);
                for(size_t z=0;z<vl;z++) vr[12][z]=__builtin_fmaf(vr[14][z],vr[13][z],vr[12][z]);
              }
              v_origin=768;
              {
                for(size_t z=0;z<vl;z++) vr[14][z]=(&I[t10][t7][((34 * t8) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[13][z]=(&W[t10][t6][v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(vr[14][z],vr[13][z],vr[1][z]);
                for(size_t z=0;z+1<vl;z++) vr[15][z]=vr[14][z+1]; vr[15][vl-1]=*(&I[t10][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1);
                for(size_t z=0;z<vl;z++) vr[16][z]=(&I[t10][t7 + 1][((34 * t8) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(vr[15][z],vr[13][z],vr[2][z]);
                for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(vr[16][z],vr[13][z],vr[3][z]);
                for(size_t z=0;z+1<vl;z++) vr[14][z]=vr[16][z+1]; vr[14][vl-1]=*(&I[t10][t7 + 1][((34 * t8) + (t9 + 1)) + v_origin]+vl-1);
                for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(vr[14][z],vr[13][z],vr[4][z]);
                for(size_t z=0;z<vl;z++) vr[14][z]=(&I[t10][t7][((34 * t8) + t9) + (v_origin + 128)])[z];
                for(size_t z=0;z<vl;z++) vr[13][z]=(&W[t10][t6][v_origin + 128])[z];
                for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(vr[14][z],vr[13][z],vr[5][z]);
                for(size_t z=0;z+1<vl;z++) vr[15][z]=vr[14][z+1]; vr[15][vl-1]=*(&I[t10][t7][((34 * t8) + (t9 + 1)) + (v_origin + 128)]+vl-1);
                for(size_t z=0;z<vl;z++) vr[16][z]=(&I[t10][t7 + 1][((34 * t8) + t9) + (v_origin + 128)])[z];
                for(size_t z=0;z<vl;z++) vr[6][z]=__builtin_fmaf(vr[15][z],vr[13][z],vr[6][z]);
                for(size_t z=0;z<vl;z++) vr[7][z]=__builtin_fmaf(vr[16][z],vr[13][z],vr[7][z]);
                for(size_t z=0;z+1<vl;z++) vr[14][z]=vr[16][z+1]; vr[14][vl-1]=*(&I[t10][t7 + 1][((34 * t8) + (t9 + 1)) + (v_origin + 128)]+vl-1);
                for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(vr[14][z],vr[13][z],vr[8][z]);
              }
            }
            vl=64;
            for(t10 = 8 * t5;t10 <= ((8 * t5) + 7);t10++) {
              v_origin=1024;
              {
                for(size_t z=0;z<vl;z++) vr[14][z]=(&I[t10][t7][((34 * t8) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[13][z]=(&W[t10][t6][v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[9][z]=__builtin_fmaf(vr[14][z],vr[13][z],vr[9][z]);
                for(size_t z=0;z+1<vl;z++) vr[15][z]=vr[14][z+1]; vr[15][vl-1]=*(&I[t10][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1);
                for(size_t z=0;z<vl;z++) vr[16][z]=(&I[t10][t7 + 1][((34 * t8) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[10][z]=__builtin_fmaf(vr[15][z],vr[13][z],vr[10][z]);
                for(size_t z=0;z<vl;z++) vr[11][z]=__builtin_fmaf(vr[16][z],vr[13][z],vr[11][z]);
                for(size_t z=0;z+1<vl;z++) vr[14][z]=vr[16][z+1]; vr[14][vl-1]=*(&I[t10][t7 + 1][((34 * t8) + (t9 + 1)) + v_origin]+vl-1);
                for(size_t z=0;z<vl;z++) vr[12][z]=__builtin_fmaf(vr[14][z],vr[13][z],vr[12][z]);
              }
            }
            vl=128;
            float sum_0=0.0f;
            float reduced_0_0;
            reduced_0_0=0; for(size_t z=0;z<128;z++) reduced_0_0+=vr[1][z];
            sum_0+=reduced_0_0;
            float reduced_0_1;
            reduced_0_1=0; for(size_t z=0;z<128;z++) reduced_0_1+=vr[5][z];
            sum_0+=reduced_0_1;
            float reduced_0_2;
            reduced_0_2=0; for(size_t z=0;z<128;z++) reduced_0_2+=vr[9][z];
            sum_0+=reduced_0_2;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
            float sum_1=0.0f;
            float reduced_1_0;
            reduced_1_0=0; for(size_t z=0;z<128;z++) reduced_1_0+=vr[2][z];
            sum_1+=reduced_1_0;
            float reduced_1_1;
            reduced_1_1=0; for(size_t z=0;z<128;z++) reduced_1_1+=vr[6][z];
            sum_1+=reduced_1_1;
            float reduced_1_2;
            reduced_1_2=0; for(size_t z=0;z<128;z++) reduced_1_2+=vr[10][z];
            sum_1+=reduced_1_2;
            O[t6][t7][t8][t9 + 1]=(t5 == 0) ? sum_1 : O[t6][t7][t8][t9 + 1]+sum_1;
            float sum_2=0.0f;
            float reduced_2_0;
            reduced_2_0=0; for(size_t z=0;z<128;z++) reduced_2_0+=vr[3][z];
            sum_2+=reduced_2_0;
            float reduced_2_1;
            reduced_2_1=0; for(size_t z=0;z<128;z++) reduced_2_1+=vr[7][z];
            sum_2+=reduced_2_1;
            float reduced_2_2;
            reduced_2_2=0; for(size_t z=0;z<128;z++) reduced_2_2+=vr[11][z];
            sum_2+=reduced_2_2;
            O[t6][t7 + 1][t8][t9]=(t5 == 0) ? sum_2 : O[t6][t7 + 1][t8][t9]+sum_2;
            float sum_3=0.0f;
            float reduced_3_0;
            reduced_3_0=0; for(size_t z=0;z<128;z++) reduced_3_0+=vr[4][z];
            sum_3+=reduced_3_0;
            float reduced_3_1;
            reduced_3_1=0; for(size_t z=0;z<128;z++) reduced_3_1+=vr[8][z];
            sum_3+=reduced_3_1;
            float reduced_3_2;
            reduced_3_2=0; for(size_t z=0;z<128;z++) reduced_3_2+=vr[12][z];
            sum_3+=reduced_3_2;
            O[t6][t7 + 1][t8][t9 + 1]=(t5 == 0) ? sum_3 : O[t6][t7 + 1][t8][t9 + 1]+sum_3;
          }
          for(;t9 <= 2;t9++) {
            for(size_t z=0;z<vl;z++) vr[1][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[2][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[3][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[4][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[5][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[6][z]=0.0f;
            for(t10 = 8 * t5;t10 <= ((8 * t5) + 7);t10++) {
              for(v_origin=0;v_origin<=384;v_origin+=384) {
                for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t10][t7][((34 * t8) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[7][z]=(&W[t10][t6][v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(vr[8][z],vr[7][z],vr[1][z]);
                for(size_t z=0;z<vl;z++) vr[9][z]=(&I[t10][t7 + 1][((34 * t8) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(vr[9][z],vr[7][z],vr[2][z]);
                for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t10][t7][((34 * t8) + t9) + (v_origin + 128)])[z];
                for(size_t z=0;z<vl;z++) vr[7][z]=(&W[t10][t6][v_origin + 128])[z];
                for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(vr[8][z],vr[7][z],vr[3][z]);
                for(size_t z=0;z<vl;z++) vr[9][z]=(&I[t10][t7 + 1][((34 * t8) + t9) + (v_origin + 128)])[z];
                for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(vr[9][z],vr[7][z],vr[4][z]);
                for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t10][t7][((34 * t8) + t9) + (v_origin + 256)])[z];
                for(size_t z=0;z<vl;z++) vr[7][z]=(&W[t10][t6][v_origin + 256])[z];
                for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(vr[8][z],vr[7][z],vr[5][z]);
                for(size_t z=0;z<vl;z++) vr[9][z]=(&I[t10][t7 + 1][((34 * t8) + t9) + (v_origin + 256)])[z];
                for(size_t z=0;z<vl;z++) vr[6][z]=__builtin_fmaf(vr[9][z],vr[7][z],vr[6][z]);
              }
              v_origin=768;
              {
                for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t10][t7][((34 * t8) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[7][z]=(&W[t10][t6][v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(vr[8][z],vr[7][z],vr[1][z]);
                for(size_t z=0;z<vl;z++) vr[9][z]=(&I[t10][t7 + 1][((34 * t8) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(vr[9][z],vr[7][z],vr[2][z]);
                for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t10][t7][((34 * t8) + t9) + (v_origin + 128)])[z];
                for(size_t z=0;z<vl;z++) vr[7][z]=(&W[t10][t6][v_origin + 128])[z];
                for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(vr[8][z],vr[7][z],vr[3][z]);
                for(size_t z=0;z<vl;z++) vr[9][z]=(&I[t10][t7 + 1][((34 * t8) + t9) + (v_origin + 128)])[z];
                for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(vr[9][z],vr[7][z],vr[4][z]);
              }
            }
            vl=64;
            for(t10 = 8 * t5;t10 <= ((8 * t5) + 7);t10++) {
              v_origin=1024;
              {
                for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t10][t7][((34 * t8) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[7][z]=(&W[t10][t6][v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(vr[8][z],vr[7][z],vr[5][z]);
                for(size_t z=0;z<vl;z++) vr[9][z]=(&I[t10][t7 + 1][((34 * t8) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[6][z]=__builtin_fmaf(vr[9][z],vr[7][z],vr[6][z]);
              }
            }
            vl=128;
            float sum_0=0.0f;
            float reduced_0_0;
            reduced_0_0=0; for(size_t z=0;z<128;z++) reduced_0_0+=vr[1][z];
            sum_0+=reduced_0_0;
            float reduced_0_1;
            reduced_0_1=0; for(size_t z=0;z<128;z++) reduced_0_1+=vr[3][z];
            sum_0+=reduced_0_1;
            float reduced_0_2;
            reduced_0_2=0; for(size_t z=0;z<128;z++) reduced_0_2+=vr[5][z];
            sum_0+=reduced_0_2;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
            float sum_1=0.0f;
            float reduced_1_0;
            reduced_1_0=0; for(size_t z=0;z<128;z++) reduced_1_0+=vr[2][z];
            sum_1+=reduced_1_0;
            float reduced_1_1;
            reduced_1_1=0; for(size_t z=0;z<128;z++) reduced_1_1+=vr[4][z];
            sum_1+=reduced_1_1;
            float reduced_1_2;
            reduced_1_2=0; for(size_t z=0;z<128;z++) reduced_1_2+=vr[6][z];
            sum_1+=reduced_1_2;
            O[t6][t7 + 1][t8][t9]=(t5 == 0) ? sum_1 : O[t6][t7 + 1][t8][t9]+sum_1;
          }
        }
      }
      for(;t7 <= 2;t7++) {
        for(t8 = 0;t8 <= (2 - 1);t8 += 2) {
          for(t9 = 0;t9 <= (2 - 1);t9 += 2) {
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
            for(t10 = 8 * t5;t10 <= ((8 * t5) + 7);t10++) {
              for(v_origin=0;v_origin<=384;v_origin+=384) {
                for(size_t z=0;z<vl;z++) vr[14][z]=(&I[t10][t7][((34 * t8) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[13][z]=(&W[t10][t6][v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(vr[14][z],vr[13][z],vr[1][z]);
                for(size_t z=0;z+1<vl;z++) vr[15][z]=vr[14][z+1]; vr[15][vl-1]=*(&I[t10][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1);
                for(size_t z=0;z<vl;z++) vr[16][z]=(&I[t10][t7][((34 * (t8 + 1)) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(vr[15][z],vr[13][z],vr[2][z]);
                for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(vr[16][z],vr[13][z],vr[3][z]);
                for(size_t z=0;z+1<vl;z++) vr[14][z]=vr[16][z+1]; vr[14][vl-1]=*(&I[t10][t7][((34 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1);
                for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(vr[14][z],vr[13][z],vr[4][z]);
                for(size_t z=0;z<vl;z++) vr[14][z]=(&I[t10][t7][((34 * t8) + t9) + (v_origin + 128)])[z];
                for(size_t z=0;z<vl;z++) vr[13][z]=(&W[t10][t6][v_origin + 128])[z];
                for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(vr[14][z],vr[13][z],vr[5][z]);
                for(size_t z=0;z+1<vl;z++) vr[15][z]=vr[14][z+1]; vr[15][vl-1]=*(&I[t10][t7][((34 * t8) + (t9 + 1)) + (v_origin + 128)]+vl-1);
                for(size_t z=0;z<vl;z++) vr[16][z]=(&I[t10][t7][((34 * (t8 + 1)) + t9) + (v_origin + 128)])[z];
                for(size_t z=0;z<vl;z++) vr[6][z]=__builtin_fmaf(vr[15][z],vr[13][z],vr[6][z]);
                for(size_t z=0;z<vl;z++) vr[7][z]=__builtin_fmaf(vr[16][z],vr[13][z],vr[7][z]);
                for(size_t z=0;z+1<vl;z++) vr[14][z]=vr[16][z+1]; vr[14][vl-1]=*(&I[t10][t7][((34 * (t8 + 1)) + (t9 + 1)) + (v_origin + 128)]+vl-1);
                for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(vr[14][z],vr[13][z],vr[8][z]);
                for(size_t z=0;z<vl;z++) vr[14][z]=(&I[t10][t7][((34 * t8) + t9) + (v_origin + 256)])[z];
                for(size_t z=0;z<vl;z++) vr[13][z]=(&W[t10][t6][v_origin + 256])[z];
                for(size_t z=0;z<vl;z++) vr[9][z]=__builtin_fmaf(vr[14][z],vr[13][z],vr[9][z]);
                for(size_t z=0;z+1<vl;z++) vr[15][z]=vr[14][z+1]; vr[15][vl-1]=*(&I[t10][t7][((34 * t8) + (t9 + 1)) + (v_origin + 256)]+vl-1);
                for(size_t z=0;z<vl;z++) vr[16][z]=(&I[t10][t7][((34 * (t8 + 1)) + t9) + (v_origin + 256)])[z];
                for(size_t z=0;z<vl;z++) vr[10][z]=__builtin_fmaf(vr[15][z],vr[13][z],vr[10][z]);
                for(size_t z=0;z<vl;z++) vr[11][z]=__builtin_fmaf(vr[16][z],vr[13][z],vr[11][z]);
                for(size_t z=0;z+1<vl;z++) vr[14][z]=vr[16][z+1]; vr[14][vl-1]=*(&I[t10][t7][((34 * (t8 + 1)) + (t9 + 1)) + (v_origin + 256)]+vl-1);
                for(size_t z=0;z<vl;z++) vr[12][z]=__builtin_fmaf(vr[14][z],vr[13][z],vr[12][z]);
              }
              v_origin=768;
              {
                for(size_t z=0;z<vl;z++) vr[14][z]=(&I[t10][t7][((34 * t8) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[13][z]=(&W[t10][t6][v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(vr[14][z],vr[13][z],vr[1][z]);
                for(size_t z=0;z+1<vl;z++) vr[15][z]=vr[14][z+1]; vr[15][vl-1]=*(&I[t10][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1);
                for(size_t z=0;z<vl;z++) vr[16][z]=(&I[t10][t7][((34 * (t8 + 1)) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(vr[15][z],vr[13][z],vr[2][z]);
                for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(vr[16][z],vr[13][z],vr[3][z]);
                for(size_t z=0;z+1<vl;z++) vr[14][z]=vr[16][z+1]; vr[14][vl-1]=*(&I[t10][t7][((34 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1);
                for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(vr[14][z],vr[13][z],vr[4][z]);
                for(size_t z=0;z<vl;z++) vr[14][z]=(&I[t10][t7][((34 * t8) + t9) + (v_origin + 128)])[z];
                for(size_t z=0;z<vl;z++) vr[13][z]=(&W[t10][t6][v_origin + 128])[z];
                for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(vr[14][z],vr[13][z],vr[5][z]);
                for(size_t z=0;z+1<vl;z++) vr[15][z]=vr[14][z+1]; vr[15][vl-1]=*(&I[t10][t7][((34 * t8) + (t9 + 1)) + (v_origin + 128)]+vl-1);
                for(size_t z=0;z<vl;z++) vr[16][z]=(&I[t10][t7][((34 * (t8 + 1)) + t9) + (v_origin + 128)])[z];
                for(size_t z=0;z<vl;z++) vr[6][z]=__builtin_fmaf(vr[15][z],vr[13][z],vr[6][z]);
                for(size_t z=0;z<vl;z++) vr[7][z]=__builtin_fmaf(vr[16][z],vr[13][z],vr[7][z]);
                for(size_t z=0;z+1<vl;z++) vr[14][z]=vr[16][z+1]; vr[14][vl-1]=*(&I[t10][t7][((34 * (t8 + 1)) + (t9 + 1)) + (v_origin + 128)]+vl-1);
                for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(vr[14][z],vr[13][z],vr[8][z]);
              }
            }
            vl=64;
            for(t10 = 8 * t5;t10 <= ((8 * t5) + 7);t10++) {
              v_origin=1024;
              {
                for(size_t z=0;z<vl;z++) vr[14][z]=(&I[t10][t7][((34 * t8) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[13][z]=(&W[t10][t6][v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[9][z]=__builtin_fmaf(vr[14][z],vr[13][z],vr[9][z]);
                for(size_t z=0;z+1<vl;z++) vr[15][z]=vr[14][z+1]; vr[15][vl-1]=*(&I[t10][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1);
                for(size_t z=0;z<vl;z++) vr[16][z]=(&I[t10][t7][((34 * (t8 + 1)) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[10][z]=__builtin_fmaf(vr[15][z],vr[13][z],vr[10][z]);
                for(size_t z=0;z<vl;z++) vr[11][z]=__builtin_fmaf(vr[16][z],vr[13][z],vr[11][z]);
                for(size_t z=0;z+1<vl;z++) vr[14][z]=vr[16][z+1]; vr[14][vl-1]=*(&I[t10][t7][((34 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1);
                for(size_t z=0;z<vl;z++) vr[12][z]=__builtin_fmaf(vr[14][z],vr[13][z],vr[12][z]);
              }
            }
            vl=128;
            float sum_0=0.0f;
            float reduced_0_0;
            reduced_0_0=0; for(size_t z=0;z<128;z++) reduced_0_0+=vr[1][z];
            sum_0+=reduced_0_0;
            float reduced_0_1;
            reduced_0_1=0; for(size_t z=0;z<128;z++) reduced_0_1+=vr[5][z];
            sum_0+=reduced_0_1;
            float reduced_0_2;
            reduced_0_2=0; for(size_t z=0;z<128;z++) reduced_0_2+=vr[9][z];
            sum_0+=reduced_0_2;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
            float sum_1=0.0f;
            float reduced_1_0;
            reduced_1_0=0; for(size_t z=0;z<128;z++) reduced_1_0+=vr[2][z];
            sum_1+=reduced_1_0;
            float reduced_1_1;
            reduced_1_1=0; for(size_t z=0;z<128;z++) reduced_1_1+=vr[6][z];
            sum_1+=reduced_1_1;
            float reduced_1_2;
            reduced_1_2=0; for(size_t z=0;z<128;z++) reduced_1_2+=vr[10][z];
            sum_1+=reduced_1_2;
            O[t6][t7][t8][t9 + 1]=(t5 == 0) ? sum_1 : O[t6][t7][t8][t9 + 1]+sum_1;
            float sum_2=0.0f;
            float reduced_2_0;
            reduced_2_0=0; for(size_t z=0;z<128;z++) reduced_2_0+=vr[3][z];
            sum_2+=reduced_2_0;
            float reduced_2_1;
            reduced_2_1=0; for(size_t z=0;z<128;z++) reduced_2_1+=vr[7][z];
            sum_2+=reduced_2_1;
            float reduced_2_2;
            reduced_2_2=0; for(size_t z=0;z<128;z++) reduced_2_2+=vr[11][z];
            sum_2+=reduced_2_2;
            O[t6][t7][t8 + 1][t9]=(t5 == 0) ? sum_2 : O[t6][t7][t8 + 1][t9]+sum_2;
            float sum_3=0.0f;
            float reduced_3_0;
            reduced_3_0=0; for(size_t z=0;z<128;z++) reduced_3_0+=vr[4][z];
            sum_3+=reduced_3_0;
            float reduced_3_1;
            reduced_3_1=0; for(size_t z=0;z<128;z++) reduced_3_1+=vr[8][z];
            sum_3+=reduced_3_1;
            float reduced_3_2;
            reduced_3_2=0; for(size_t z=0;z<128;z++) reduced_3_2+=vr[12][z];
            sum_3+=reduced_3_2;
            O[t6][t7][t8 + 1][t9 + 1]=(t5 == 0) ? sum_3 : O[t6][t7][t8 + 1][t9 + 1]+sum_3;
          }
          for(;t9 <= 2;t9++) {
            for(size_t z=0;z<vl;z++) vr[1][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[2][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[3][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[4][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[5][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[6][z]=0.0f;
            for(t10 = 8 * t5;t10 <= ((8 * t5) + 7);t10++) {
              for(v_origin=0;v_origin<=384;v_origin+=384) {
                for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t10][t7][((34 * t8) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[7][z]=(&W[t10][t6][v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(vr[8][z],vr[7][z],vr[1][z]);
                for(size_t z=0;z<vl;z++) vr[9][z]=(&I[t10][t7][((34 * (t8 + 1)) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(vr[9][z],vr[7][z],vr[2][z]);
                for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t10][t7][((34 * t8) + t9) + (v_origin + 128)])[z];
                for(size_t z=0;z<vl;z++) vr[7][z]=(&W[t10][t6][v_origin + 128])[z];
                for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(vr[8][z],vr[7][z],vr[3][z]);
                for(size_t z=0;z<vl;z++) vr[9][z]=(&I[t10][t7][((34 * (t8 + 1)) + t9) + (v_origin + 128)])[z];
                for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(vr[9][z],vr[7][z],vr[4][z]);
                for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t10][t7][((34 * t8) + t9) + (v_origin + 256)])[z];
                for(size_t z=0;z<vl;z++) vr[7][z]=(&W[t10][t6][v_origin + 256])[z];
                for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(vr[8][z],vr[7][z],vr[5][z]);
                for(size_t z=0;z<vl;z++) vr[9][z]=(&I[t10][t7][((34 * (t8 + 1)) + t9) + (v_origin + 256)])[z];
                for(size_t z=0;z<vl;z++) vr[6][z]=__builtin_fmaf(vr[9][z],vr[7][z],vr[6][z]);
              }
              v_origin=768;
              {
                for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t10][t7][((34 * t8) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[7][z]=(&W[t10][t6][v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(vr[8][z],vr[7][z],vr[1][z]);
                for(size_t z=0;z<vl;z++) vr[9][z]=(&I[t10][t7][((34 * (t8 + 1)) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(vr[9][z],vr[7][z],vr[2][z]);
                for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t10][t7][((34 * t8) + t9) + (v_origin + 128)])[z];
                for(size_t z=0;z<vl;z++) vr[7][z]=(&W[t10][t6][v_origin + 128])[z];
                for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(vr[8][z],vr[7][z],vr[3][z]);
                for(size_t z=0;z<vl;z++) vr[9][z]=(&I[t10][t7][((34 * (t8 + 1)) + t9) + (v_origin + 128)])[z];
                for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(vr[9][z],vr[7][z],vr[4][z]);
              }
            }
            vl=64;
            for(t10 = 8 * t5;t10 <= ((8 * t5) + 7);t10++) {
              v_origin=1024;
              {
                for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t10][t7][((34 * t8) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[7][z]=(&W[t10][t6][v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(vr[8][z],vr[7][z],vr[5][z]);
                for(size_t z=0;z<vl;z++) vr[9][z]=(&I[t10][t7][((34 * (t8 + 1)) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[6][z]=__builtin_fmaf(vr[9][z],vr[7][z],vr[6][z]);
              }
            }
            vl=128;
            float sum_0=0.0f;
            float reduced_0_0;
            reduced_0_0=0; for(size_t z=0;z<128;z++) reduced_0_0+=vr[1][z];
            sum_0+=reduced_0_0;
            float reduced_0_1;
            reduced_0_1=0; for(size_t z=0;z<128;z++) reduced_0_1+=vr[3][z];
            sum_0+=reduced_0_1;
            float reduced_0_2;
            reduced_0_2=0; for(size_t z=0;z<128;z++) reduced_0_2+=vr[5][z];
            sum_0+=reduced_0_2;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
            float sum_1=0.0f;
            float reduced_1_0;
            reduced_1_0=0; for(size_t z=0;z<128;z++) reduced_1_0+=vr[2][z];
            sum_1+=reduced_1_0;
            float reduced_1_1;
            reduced_1_1=0; for(size_t z=0;z<128;z++) reduced_1_1+=vr[4][z];
            sum_1+=reduced_1_1;
            float reduced_1_2;
            reduced_1_2=0; for(size_t z=0;z<128;z++) reduced_1_2+=vr[6][z];
            sum_1+=reduced_1_2;
            O[t6][t7][t8 + 1][t9]=(t5 == 0) ? sum_1 : O[t6][t7][t8 + 1][t9]+sum_1;
          }
        }
        for(;t8 <= 2;t8++) {
          for(t9 = 0;t9 <= (2 - 1);t9 += 2) {
            for(size_t z=0;z<vl;z++) vr[1][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[2][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[3][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[4][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[5][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[6][z]=0.0f;
            for(t10 = 8 * t5;t10 <= ((8 * t5) + 7);t10++) {
              for(v_origin=0;v_origin<=384;v_origin+=384) {
                for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t10][t7][((34 * t8) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[7][z]=(&W[t10][t6][v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(vr[8][z],vr[7][z],vr[1][z]);
                for(size_t z=0;z+1<vl;z++) vr[8][z]=vr[8][z+1]; vr[8][vl-1]=*(&I[t10][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1);
                for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(vr[8][z],vr[7][z],vr[2][z]);
                for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t10][t7][((34 * t8) + t9) + (v_origin + 128)])[z];
                for(size_t z=0;z<vl;z++) vr[7][z]=(&W[t10][t6][v_origin + 128])[z];
                for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(vr[8][z],vr[7][z],vr[3][z]);
                for(size_t z=0;z+1<vl;z++) vr[8][z]=vr[8][z+1]; vr[8][vl-1]=*(&I[t10][t7][((34 * t8) + (t9 + 1)) + (v_origin + 128)]+vl-1);
                for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(vr[8][z],vr[7][z],vr[4][z]);
                for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t10][t7][((34 * t8) + t9) + (v_origin + 256)])[z];
                for(size_t z=0;z<vl;z++) vr[7][z]=(&W[t10][t6][v_origin + 256])[z];
                for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(vr[8][z],vr[7][z],vr[5][z]);
                for(size_t z=0;z+1<vl;z++) vr[8][z]=vr[8][z+1]; vr[8][vl-1]=*(&I[t10][t7][((34 * t8) + (t9 + 1)) + (v_origin + 256)]+vl-1);
                for(size_t z=0;z<vl;z++) vr[6][z]=__builtin_fmaf(vr[8][z],vr[7][z],vr[6][z]);
              }
              v_origin=768;
              {
                for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t10][t7][((34 * t8) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[7][z]=(&W[t10][t6][v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(vr[8][z],vr[7][z],vr[1][z]);
                for(size_t z=0;z+1<vl;z++) vr[8][z]=vr[8][z+1]; vr[8][vl-1]=*(&I[t10][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1);
                for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(vr[8][z],vr[7][z],vr[2][z]);
                for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t10][t7][((34 * t8) + t9) + (v_origin + 128)])[z];
                for(size_t z=0;z<vl;z++) vr[7][z]=(&W[t10][t6][v_origin + 128])[z];
                for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(vr[8][z],vr[7][z],vr[3][z]);
                for(size_t z=0;z+1<vl;z++) vr[8][z]=vr[8][z+1]; vr[8][vl-1]=*(&I[t10][t7][((34 * t8) + (t9 + 1)) + (v_origin + 128)]+vl-1);
                for(size_t z=0;z<vl;z++) vr[4][z]=__builtin_fmaf(vr[8][z],vr[7][z],vr[4][z]);
              }
            }
            vl=64;
            for(t10 = 8 * t5;t10 <= ((8 * t5) + 7);t10++) {
              v_origin=1024;
              {
                for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t10][t7][((34 * t8) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[7][z]=(&W[t10][t6][v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[5][z]=__builtin_fmaf(vr[8][z],vr[7][z],vr[5][z]);
                for(size_t z=0;z+1<vl;z++) vr[8][z]=vr[8][z+1]; vr[8][vl-1]=*(&I[t10][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1);
                for(size_t z=0;z<vl;z++) vr[6][z]=__builtin_fmaf(vr[8][z],vr[7][z],vr[6][z]);
              }
            }
            vl=128;
            float sum_0=0.0f;
            float reduced_0_0;
            reduced_0_0=0; for(size_t z=0;z<128;z++) reduced_0_0+=vr[1][z];
            sum_0+=reduced_0_0;
            float reduced_0_1;
            reduced_0_1=0; for(size_t z=0;z<128;z++) reduced_0_1+=vr[3][z];
            sum_0+=reduced_0_1;
            float reduced_0_2;
            reduced_0_2=0; for(size_t z=0;z<128;z++) reduced_0_2+=vr[5][z];
            sum_0+=reduced_0_2;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
            float sum_1=0.0f;
            float reduced_1_0;
            reduced_1_0=0; for(size_t z=0;z<128;z++) reduced_1_0+=vr[2][z];
            sum_1+=reduced_1_0;
            float reduced_1_1;
            reduced_1_1=0; for(size_t z=0;z<128;z++) reduced_1_1+=vr[4][z];
            sum_1+=reduced_1_1;
            float reduced_1_2;
            reduced_1_2=0; for(size_t z=0;z<128;z++) reduced_1_2+=vr[6][z];
            sum_1+=reduced_1_2;
            O[t6][t7][t8][t9 + 1]=(t5 == 0) ? sum_1 : O[t6][t7][t8][t9 + 1]+sum_1;
          }
          for(;t9 <= 2;t9++) {
            for(size_t z=0;z<vl;z++) vr[1][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[2][z]=0.0f;
            for(size_t z=0;z<vl;z++) vr[3][z]=0.0f;
            for(t10 = 8 * t5;t10 <= ((8 * t5) + 7);t10++) {
              for(v_origin=0;v_origin<=384;v_origin+=384) {
                for(size_t z=0;z<vl;z++) vr[5][z]=(&I[t10][t7][((34 * t8) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[4][z]=(&W[t10][t6][v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(vr[5][z],vr[4][z],vr[1][z]);
                for(size_t z=0;z<vl;z++) vr[5][z]=(&I[t10][t7][((34 * t8) + t9) + (v_origin + 128)])[z];
                for(size_t z=0;z<vl;z++) vr[4][z]=(&W[t10][t6][v_origin + 128])[z];
                for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(vr[5][z],vr[4][z],vr[2][z]);
                for(size_t z=0;z<vl;z++) vr[5][z]=(&I[t10][t7][((34 * t8) + t9) + (v_origin + 256)])[z];
                for(size_t z=0;z<vl;z++) vr[4][z]=(&W[t10][t6][v_origin + 256])[z];
                for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(vr[5][z],vr[4][z],vr[3][z]);
              }
              v_origin=768;
              {
                for(size_t z=0;z<vl;z++) vr[5][z]=(&I[t10][t7][((34 * t8) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[4][z]=(&W[t10][t6][v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[1][z]=__builtin_fmaf(vr[5][z],vr[4][z],vr[1][z]);
                for(size_t z=0;z<vl;z++) vr[5][z]=(&I[t10][t7][((34 * t8) + t9) + (v_origin + 128)])[z];
                for(size_t z=0;z<vl;z++) vr[4][z]=(&W[t10][t6][v_origin + 128])[z];
                for(size_t z=0;z<vl;z++) vr[2][z]=__builtin_fmaf(vr[5][z],vr[4][z],vr[2][z]);
              }
            }
            vl=64;
            for(t10 = 8 * t5;t10 <= ((8 * t5) + 7);t10++) {
              v_origin=1024;
              {
                for(size_t z=0;z<vl;z++) vr[5][z]=(&I[t10][t7][((34 * t8) + t9) + v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[4][z]=(&W[t10][t6][v_origin])[z];
                for(size_t z=0;z<vl;z++) vr[3][z]=__builtin_fmaf(vr[5][z],vr[4][z],vr[3][z]);
              }
            }
            vl=128;
            float sum_0=0.0f;
            float reduced_0_0;
            reduced_0_0=0; for(size_t z=0;z<128;z++) reduced_0_0+=vr[1][z];
            sum_0+=reduced_0_0;
            float reduced_0_1;
            reduced_0_1=0; for(size_t z=0;z<128;z++) reduced_0_1+=vr[2][z];
            sum_0+=reduced_0_1;
            float reduced_0_2;
            reduced_0_2=0; for(size_t z=0;z<128;z++) reduced_0_2+=vr[3][z];
            sum_0+=reduced_0_2;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
          }
        }
      }
    }
  }
}
