#include <stddef.h>
#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
extern float I[32][3][1158];
extern float W[32][3][3][3];
extern float O[32][32][1088];
extern float bias[32];
void kernel(void) {
  int t1,t2,t3,t4,t5,t6,t7,t8,t9;
  long v_origin; size_t vl;
  float vr[32][1024];
  for(t2 = 0;t2 <= 3;t2++) {
    for(t4 = 0;t4 <= (31 - 2);t4 += 3) {
      for(t5 = 8 * t2;t5 <= ((8 * t2) + 7);t5++) {
        vl=1024;
        for(v_origin=0;v_origin<=0;v_origin+=1024) {
          for(size_t z=0;z<vl;z++) vr[0][z]=bias[t5];
          for(size_t z=0;z<vl;z++) vr[8][z]=bias[t5];
          for(size_t z=0;z<vl;z++) vr[16][z]=bias[t5];
          for(t6 = 0;t6 <= 2;t6++) {
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4][t6][((34 * 0) + 0) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][0][0],vr[24][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 1][t6][((34 * 0) + 0) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(W[t5][t6][0][0],vr[24][z],vr[8][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 2][t6][((34 * 0) + 0) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(W[t5][t6][0][0],vr[24][z],vr[16][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4][t6][((34 * 0) + 1) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][0][1],vr[24][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 1][t6][((34 * 0) + 1) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(W[t5][t6][0][1],vr[24][z],vr[8][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 2][t6][((34 * 0) + 1) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(W[t5][t6][0][1],vr[24][z],vr[16][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4][t6][((34 * 0) + 2) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][0][2],vr[24][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 1][t6][((34 * 0) + 2) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(W[t5][t6][0][2],vr[24][z],vr[8][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 2][t6][((34 * 0) + 2) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(W[t5][t6][0][2],vr[24][z],vr[16][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4][t6][((34 * 1) + 0) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][1][0],vr[24][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 1][t6][((34 * 1) + 0) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(W[t5][t6][1][0],vr[24][z],vr[8][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 2][t6][((34 * 1) + 0) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(W[t5][t6][1][0],vr[24][z],vr[16][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4][t6][((34 * 1) + 1) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][1][1],vr[24][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 1][t6][((34 * 1) + 1) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(W[t5][t6][1][1],vr[24][z],vr[8][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 2][t6][((34 * 1) + 1) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(W[t5][t6][1][1],vr[24][z],vr[16][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4][t6][((34 * 1) + 2) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][1][2],vr[24][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 1][t6][((34 * 1) + 2) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(W[t5][t6][1][2],vr[24][z],vr[8][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 2][t6][((34 * 1) + 2) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(W[t5][t6][1][2],vr[24][z],vr[16][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4][t6][((34 * 2) + 0) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][2][0],vr[24][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 1][t6][((34 * 2) + 0) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(W[t5][t6][2][0],vr[24][z],vr[8][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 2][t6][((34 * 2) + 0) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(W[t5][t6][2][0],vr[24][z],vr[16][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4][t6][((34 * 2) + 1) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][2][1],vr[24][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 1][t6][((34 * 2) + 1) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(W[t5][t6][2][1],vr[24][z],vr[8][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 2][t6][((34 * 2) + 1) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(W[t5][t6][2][1],vr[24][z],vr[16][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4][t6][((34 * 2) + 2) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][2][2],vr[24][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 1][t6][((34 * 2) + 2) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(W[t5][t6][2][2],vr[24][z],vr[8][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 2][t6][((34 * 2) + 2) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(W[t5][t6][2][2],vr[24][z],vr[16][z]);
          }
          for(size_t z=0;z<vl;z++) (&O[t4][t5][v_origin])[z]=vr[0][z];
          for(size_t z=0;z<vl;z++) (&O[t4 + 1][t5][v_origin])[z]=vr[8][z];
          for(size_t z=0;z<vl;z++) (&O[t4 + 2][t5][v_origin])[z]=vr[16][z];
        }
        v_origin=1024;
        {
          vl=64;
          for(size_t z=0;z<vl;z++) vr[0][z]=bias[t5];
          for(size_t z=0;z<vl;z++) vr[8][z]=bias[t5];
          for(size_t z=0;z<vl;z++) vr[16][z]=bias[t5];
          for(t6 = 0;t6 <= 2;t6++) {
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4][t6][((34 * 0) + 0) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][0][0],vr[24][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 1][t6][((34 * 0) + 0) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(W[t5][t6][0][0],vr[24][z],vr[8][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 2][t6][((34 * 0) + 0) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(W[t5][t6][0][0],vr[24][z],vr[16][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4][t6][((34 * 0) + 1) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][0][1],vr[24][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 1][t6][((34 * 0) + 1) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(W[t5][t6][0][1],vr[24][z],vr[8][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 2][t6][((34 * 0) + 1) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(W[t5][t6][0][1],vr[24][z],vr[16][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4][t6][((34 * 0) + 2) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][0][2],vr[24][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 1][t6][((34 * 0) + 2) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(W[t5][t6][0][2],vr[24][z],vr[8][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 2][t6][((34 * 0) + 2) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(W[t5][t6][0][2],vr[24][z],vr[16][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4][t6][((34 * 1) + 0) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][1][0],vr[24][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 1][t6][((34 * 1) + 0) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(W[t5][t6][1][0],vr[24][z],vr[8][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 2][t6][((34 * 1) + 0) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(W[t5][t6][1][0],vr[24][z],vr[16][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4][t6][((34 * 1) + 1) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][1][1],vr[24][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 1][t6][((34 * 1) + 1) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(W[t5][t6][1][1],vr[24][z],vr[8][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 2][t6][((34 * 1) + 1) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(W[t5][t6][1][1],vr[24][z],vr[16][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4][t6][((34 * 1) + 2) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][1][2],vr[24][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 1][t6][((34 * 1) + 2) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(W[t5][t6][1][2],vr[24][z],vr[8][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 2][t6][((34 * 1) + 2) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(W[t5][t6][1][2],vr[24][z],vr[16][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4][t6][((34 * 2) + 0) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][2][0],vr[24][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 1][t6][((34 * 2) + 0) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(W[t5][t6][2][0],vr[24][z],vr[8][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 2][t6][((34 * 2) + 0) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(W[t5][t6][2][0],vr[24][z],vr[16][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4][t6][((34 * 2) + 1) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][2][1],vr[24][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 1][t6][((34 * 2) + 1) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(W[t5][t6][2][1],vr[24][z],vr[8][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 2][t6][((34 * 2) + 1) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(W[t5][t6][2][1],vr[24][z],vr[16][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4][t6][((34 * 2) + 2) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][2][2],vr[24][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 1][t6][((34 * 2) + 2) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(W[t5][t6][2][2],vr[24][z],vr[8][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 2][t6][((34 * 2) + 2) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(W[t5][t6][2][2],vr[24][z],vr[16][z]);
          }
          for(size_t z=0;z<vl;z++) (&O[t4][t5][v_origin])[z]=vr[0][z];
          for(size_t z=0;z<vl;z++) (&O[t4 + 1][t5][v_origin])[z]=vr[8][z];
          for(size_t z=0;z<vl;z++) (&O[t4 + 2][t5][v_origin])[z]=vr[16][z];
        }
      }
    }
    for(;t4 <= 31;t4++) {
      for(t5 = 8 * t2;t5 <= ((8 * t2) + 7);t5++) {
        vl=1024;
        for(v_origin=0;v_origin<=0;v_origin+=1024) {
          for(size_t z=0;z<vl;z++) vr[0][z]=bias[t5];
          for(t6 = 0;t6 <= 2;t6++) {
            for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t4][t6][((34 * 0) + 0) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][0][0],vr[8][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t4][t6][((34 * 0) + 1) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][0][1],vr[8][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t4][t6][((34 * 0) + 2) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][0][2],vr[8][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t4][t6][((34 * 1) + 0) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][1][0],vr[8][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t4][t6][((34 * 1) + 1) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][1][1],vr[8][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t4][t6][((34 * 1) + 2) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][1][2],vr[8][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t4][t6][((34 * 2) + 0) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][2][0],vr[8][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t4][t6][((34 * 2) + 1) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][2][1],vr[8][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t4][t6][((34 * 2) + 2) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][2][2],vr[8][z],vr[0][z]);
          }
          for(size_t z=0;z<vl;z++) (&O[t4][t5][v_origin])[z]=vr[0][z];
        }
        v_origin=1024;
        {
          vl=64;
          for(size_t z=0;z<vl;z++) vr[0][z]=bias[t5];
          for(t6 = 0;t6 <= 2;t6++) {
            for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t4][t6][((34 * 0) + 0) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][0][0],vr[8][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t4][t6][((34 * 0) + 1) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][0][1],vr[8][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t4][t6][((34 * 0) + 2) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][0][2],vr[8][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t4][t6][((34 * 1) + 0) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][1][0],vr[8][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t4][t6][((34 * 1) + 1) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][1][1],vr[8][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t4][t6][((34 * 1) + 2) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][1][2],vr[8][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t4][t6][((34 * 2) + 0) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][2][0],vr[8][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t4][t6][((34 * 2) + 1) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][2][1],vr[8][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t4][t6][((34 * 2) + 2) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][2][2],vr[8][z],vr[0][z]);
          }
          for(size_t z=0;z<vl;z++) (&O[t4][t5][v_origin])[z]=vr[0][z];
        }
      }
    }
  }
}
