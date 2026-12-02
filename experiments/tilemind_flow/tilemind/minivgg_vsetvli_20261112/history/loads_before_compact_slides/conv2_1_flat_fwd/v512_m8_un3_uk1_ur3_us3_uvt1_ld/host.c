#include <stddef.h>
#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
extern float I[32][32][326];
extern float W[64][32][3][3];
extern float O[32][64][288];
extern float bias[64];
void kernel(void) {
  int t1,t2,t3,t4,t5,t6,t7,t8,t9;
  long v_origin; size_t vl;
  float vr[32][128];
  for(t1 = 0;t1 <= 1;t1++) {
    for(t4 = 16 * t1;t4 <= (((16 * t1) + 15) - 2);t4 += 3) {
      for(t5 = 0;t5 <= 63;t5++) {
        vl=128;
        for(v_origin=0;v_origin<=128;v_origin+=128) {
          for(size_t z=0;z<vl;z++) vr[0][z]=bias[t5];
          for(size_t z=0;z<vl;z++) vr[8][z]=bias[t5];
          for(size_t z=0;z<vl;z++) vr[16][z]=bias[t5];
          for(t6 = 0;t6 <= 31;t6++) {
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4][t6][((18 * 0) + 0) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][0][0],vr[24][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 1][t6][((18 * 0) + 0) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(W[t5][t6][0][0],vr[24][z],vr[8][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 2][t6][((18 * 0) + 0) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(W[t5][t6][0][0],vr[24][z],vr[16][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4][t6][((18 * 0) + 1) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][0][1],vr[24][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 1][t6][((18 * 0) + 1) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(W[t5][t6][0][1],vr[24][z],vr[8][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 2][t6][((18 * 0) + 1) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(W[t5][t6][0][1],vr[24][z],vr[16][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4][t6][((18 * 0) + 2) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][0][2],vr[24][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 1][t6][((18 * 0) + 2) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(W[t5][t6][0][2],vr[24][z],vr[8][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 2][t6][((18 * 0) + 2) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(W[t5][t6][0][2],vr[24][z],vr[16][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4][t6][((18 * 1) + 0) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][1][0],vr[24][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 1][t6][((18 * 1) + 0) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(W[t5][t6][1][0],vr[24][z],vr[8][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 2][t6][((18 * 1) + 0) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(W[t5][t6][1][0],vr[24][z],vr[16][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4][t6][((18 * 1) + 1) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][1][1],vr[24][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 1][t6][((18 * 1) + 1) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(W[t5][t6][1][1],vr[24][z],vr[8][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 2][t6][((18 * 1) + 1) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(W[t5][t6][1][1],vr[24][z],vr[16][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4][t6][((18 * 1) + 2) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][1][2],vr[24][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 1][t6][((18 * 1) + 2) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(W[t5][t6][1][2],vr[24][z],vr[8][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 2][t6][((18 * 1) + 2) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(W[t5][t6][1][2],vr[24][z],vr[16][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4][t6][((18 * 2) + 0) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][2][0],vr[24][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 1][t6][((18 * 2) + 0) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(W[t5][t6][2][0],vr[24][z],vr[8][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 2][t6][((18 * 2) + 0) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(W[t5][t6][2][0],vr[24][z],vr[16][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4][t6][((18 * 2) + 1) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][2][1],vr[24][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 1][t6][((18 * 2) + 1) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(W[t5][t6][2][1],vr[24][z],vr[8][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 2][t6][((18 * 2) + 1) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(W[t5][t6][2][1],vr[24][z],vr[16][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4][t6][((18 * 2) + 2) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][2][2],vr[24][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 1][t6][((18 * 2) + 2) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(W[t5][t6][2][2],vr[24][z],vr[8][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 2][t6][((18 * 2) + 2) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(W[t5][t6][2][2],vr[24][z],vr[16][z]);
          }
          for(size_t z=0;z<vl;z++) (&O[t4][t5][v_origin])[z]=vr[0][z];
          for(size_t z=0;z<vl;z++) (&O[t4 + 1][t5][v_origin])[z]=vr[8][z];
          for(size_t z=0;z<vl;z++) (&O[t4 + 2][t5][v_origin])[z]=vr[16][z];
        }
        v_origin=256;
        {
          vl=32;
          for(size_t z=0;z<vl;z++) vr[0][z]=bias[t5];
          for(size_t z=0;z<vl;z++) vr[8][z]=bias[t5];
          for(size_t z=0;z<vl;z++) vr[16][z]=bias[t5];
          for(t6 = 0;t6 <= 31;t6++) {
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4][t6][((18 * 0) + 0) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][0][0],vr[24][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 1][t6][((18 * 0) + 0) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(W[t5][t6][0][0],vr[24][z],vr[8][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 2][t6][((18 * 0) + 0) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(W[t5][t6][0][0],vr[24][z],vr[16][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4][t6][((18 * 0) + 1) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][0][1],vr[24][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 1][t6][((18 * 0) + 1) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(W[t5][t6][0][1],vr[24][z],vr[8][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 2][t6][((18 * 0) + 1) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(W[t5][t6][0][1],vr[24][z],vr[16][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4][t6][((18 * 0) + 2) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][0][2],vr[24][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 1][t6][((18 * 0) + 2) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(W[t5][t6][0][2],vr[24][z],vr[8][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 2][t6][((18 * 0) + 2) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(W[t5][t6][0][2],vr[24][z],vr[16][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4][t6][((18 * 1) + 0) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][1][0],vr[24][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 1][t6][((18 * 1) + 0) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(W[t5][t6][1][0],vr[24][z],vr[8][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 2][t6][((18 * 1) + 0) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(W[t5][t6][1][0],vr[24][z],vr[16][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4][t6][((18 * 1) + 1) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][1][1],vr[24][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 1][t6][((18 * 1) + 1) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(W[t5][t6][1][1],vr[24][z],vr[8][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 2][t6][((18 * 1) + 1) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(W[t5][t6][1][1],vr[24][z],vr[16][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4][t6][((18 * 1) + 2) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][1][2],vr[24][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 1][t6][((18 * 1) + 2) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(W[t5][t6][1][2],vr[24][z],vr[8][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 2][t6][((18 * 1) + 2) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(W[t5][t6][1][2],vr[24][z],vr[16][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4][t6][((18 * 2) + 0) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][2][0],vr[24][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 1][t6][((18 * 2) + 0) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(W[t5][t6][2][0],vr[24][z],vr[8][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 2][t6][((18 * 2) + 0) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(W[t5][t6][2][0],vr[24][z],vr[16][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4][t6][((18 * 2) + 1) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][2][1],vr[24][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 1][t6][((18 * 2) + 1) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(W[t5][t6][2][1],vr[24][z],vr[8][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 2][t6][((18 * 2) + 1) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(W[t5][t6][2][1],vr[24][z],vr[16][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4][t6][((18 * 2) + 2) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][2][2],vr[24][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 1][t6][((18 * 2) + 2) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[8][z]=__builtin_fmaf(W[t5][t6][2][2],vr[24][z],vr[8][z]);
            for(size_t z=0;z<vl;z++) vr[24][z]=(&I[t4 + 2][t6][((18 * 2) + 2) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[16][z]=__builtin_fmaf(W[t5][t6][2][2],vr[24][z],vr[16][z]);
          }
          for(size_t z=0;z<vl;z++) (&O[t4][t5][v_origin])[z]=vr[0][z];
          for(size_t z=0;z<vl;z++) (&O[t4 + 1][t5][v_origin])[z]=vr[8][z];
          for(size_t z=0;z<vl;z++) (&O[t4 + 2][t5][v_origin])[z]=vr[16][z];
        }
      }
    }
    for(;t4 <= ((16 * t1) + 15);t4++) {
      for(t5 = 0;t5 <= 63;t5++) {
        vl=128;
        for(v_origin=0;v_origin<=128;v_origin+=128) {
          for(size_t z=0;z<vl;z++) vr[0][z]=bias[t5];
          for(t6 = 0;t6 <= 31;t6++) {
            for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t4][t6][((18 * 0) + 0) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][0][0],vr[8][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t4][t6][((18 * 0) + 1) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][0][1],vr[8][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t4][t6][((18 * 0) + 2) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][0][2],vr[8][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t4][t6][((18 * 1) + 0) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][1][0],vr[8][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t4][t6][((18 * 1) + 1) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][1][1],vr[8][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t4][t6][((18 * 1) + 2) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][1][2],vr[8][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t4][t6][((18 * 2) + 0) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][2][0],vr[8][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t4][t6][((18 * 2) + 1) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][2][1],vr[8][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t4][t6][((18 * 2) + 2) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][2][2],vr[8][z],vr[0][z]);
          }
          for(size_t z=0;z<vl;z++) (&O[t4][t5][v_origin])[z]=vr[0][z];
        }
        v_origin=256;
        {
          vl=32;
          for(size_t z=0;z<vl;z++) vr[0][z]=bias[t5];
          for(t6 = 0;t6 <= 31;t6++) {
            for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t4][t6][((18 * 0) + 0) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][0][0],vr[8][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t4][t6][((18 * 0) + 1) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][0][1],vr[8][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t4][t6][((18 * 0) + 2) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][0][2],vr[8][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t4][t6][((18 * 1) + 0) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][1][0],vr[8][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t4][t6][((18 * 1) + 1) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][1][1],vr[8][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t4][t6][((18 * 1) + 2) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][1][2],vr[8][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t4][t6][((18 * 2) + 0) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][2][0],vr[8][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t4][t6][((18 * 2) + 1) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][2][1],vr[8][z],vr[0][z]);
            for(size_t z=0;z<vl;z++) vr[8][z]=(&I[t4][t6][((18 * 2) + 2) + v_origin])[z];
            for(size_t z=0;z<vl;z++) vr[0][z]=__builtin_fmaf(W[t5][t6][2][2],vr[8][z],vr[0][z]);
          }
          for(size_t z=0;z<vl;z++) (&O[t4][t5][v_origin])[z]=vr[0][z];
        }
      }
    }
  }
}
