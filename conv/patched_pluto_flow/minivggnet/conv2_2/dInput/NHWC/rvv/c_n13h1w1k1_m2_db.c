// Scheduled dInput RVV; source-per-output MAC order preserved.
#include <stddef.h>
#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

extern float I[32][16 +2][16 +2][64];
extern float W[3][3][64][64];
extern float O[32][16][16][64];
void dp_c_n13h1w1k1_m2_db(void);
void dp_c_n13h1w1k1_m2_db(void) {
size_t vl; long di_x;
asm volatile("vsetvli %0, %1, e32, m2, ta, ma" : "=r"(vl) : "r"((size_t)64));
  int t1;
  int t2;
  int t3;
  int t4;
  int t5;
  int t6;
  int t7;
  int t8;
  int t9;
  int t10;
  int t11;
  int t12;
  int t13;
  int t14;
  int t15;
  int t16;
  int t17;
  int t18;
  int t19;
  int t20;
  int t21;
  int t22;
  int t23;
  int t24;
  register int lbv;
  register int ubv;
  for (t2 = 0; t2 <= 2; t2++) {
    for (t11 = 13 * t2; t11 <= (min(31, (13 * t2) + 12) - 12); t11 += 13) {
      for (t13 = 0; t13 <= 15; t13++) {
        for (t15 = 0; t15 <= 15; t15++) {
          for (di_x = 0; di_x <= (63); di_x += (long)vl) {
            asm volatile("vmv.v.i v0, 0" ::: "v0", "v1");
            asm volatile("vmv.v.i v2, 0" ::: "v2", "v3");
            asm volatile("vmv.v.i v4, 0" ::: "v4", "v5");
            asm volatile("vmv.v.i v6, 0" ::: "v6", "v7");
            asm volatile("vmv.v.i v8, 0" ::: "v8", "v9");
            asm volatile("vmv.v.i v10, 0" ::: "v10", "v11");
            asm volatile("vmv.v.i v12, 0" ::: "v12", "v13");
            asm volatile("vmv.v.i v14, 0" ::: "v14", "v15");
            asm volatile("vmv.v.i v16, 0" ::: "v16", "v17");
            asm volatile("vmv.v.i v18, 0" ::: "v18", "v19");
            asm volatile("vmv.v.i v20, 0" ::: "v20", "v21");
            asm volatile("vmv.v.i v22, 0" ::: "v22", "v23");
            asm volatile("vmv.v.i v24, 0" ::: "v24", "v25");
            for (t18 = 0; t18 <= 63; t18++) {
              asm volatile("vle32.v v26, (%0)" :: "r"(&W[0][0][t18][di_x]) : "memory", "v26", "v27");
              asm volatile("vfmacc.vf v0, %0, v26" :: "f"(I[t11][t13 + 0][t15 + 0][t18]) : "v0", "v1");
              asm volatile("vle32.v v28, (%0)" :: "r"(&W[0][1][t18][di_x]) : "memory", "v28", "v29");
              asm volatile("vfmacc.vf v2, %0, v26" :: "f"(I[t11 + 1][t13 + 0][t15 + 0][t18]) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v26" :: "f"(I[t11 + 2][t13 + 0][t15 + 0][t18]) : "v4", "v5");
              asm volatile("vfmacc.vf v6, %0, v26" :: "f"(I[t11 + 3][t13 + 0][t15 + 0][t18]) : "v6", "v7");
              asm volatile("vfmacc.vf v8, %0, v26" :: "f"(I[t11 + 4][t13 + 0][t15 + 0][t18]) : "v8", "v9");
              asm volatile("vfmacc.vf v10, %0, v26" :: "f"(I[t11 + 5][t13 + 0][t15 + 0][t18]) : "v10", "v11");
              asm volatile("vfmacc.vf v12, %0, v26" :: "f"(I[t11 + 6][t13 + 0][t15 + 0][t18]) : "v12", "v13");
              asm volatile("vfmacc.vf v14, %0, v26" :: "f"(I[t11 + 7][t13 + 0][t15 + 0][t18]) : "v14", "v15");
              asm volatile("vfmacc.vf v16, %0, v26" :: "f"(I[t11 + 8][t13 + 0][t15 + 0][t18]) : "v16", "v17");
              asm volatile("vfmacc.vf v18, %0, v26" :: "f"(I[t11 + 9][t13 + 0][t15 + 0][t18]) : "v18", "v19");
              asm volatile("vfmacc.vf v20, %0, v26" :: "f"(I[t11 + 10][t13 + 0][t15 + 0][t18]) : "v20", "v21");
              asm volatile("vfmacc.vf v22, %0, v26" :: "f"(I[t11 + 11][t13 + 0][t15 + 0][t18]) : "v22", "v23");
              asm volatile("vfmacc.vf v24, %0, v26" :: "f"(I[t11 + 12][t13 + 0][t15 + 0][t18]) : "v24", "v25");
              asm volatile("vfmacc.vf v0, %0, v28" :: "f"(I[t11][t13 + 0][t15 + 1][t18]) : "v0", "v1");
              asm volatile("vle32.v v26, (%0)" :: "r"(&W[0][2][t18][di_x]) : "memory", "v26", "v27");
              asm volatile("vfmacc.vf v2, %0, v28" :: "f"(I[t11 + 1][t13 + 0][t15 + 1][t18]) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v28" :: "f"(I[t11 + 2][t13 + 0][t15 + 1][t18]) : "v4", "v5");
              asm volatile("vfmacc.vf v6, %0, v28" :: "f"(I[t11 + 3][t13 + 0][t15 + 1][t18]) : "v6", "v7");
              asm volatile("vfmacc.vf v8, %0, v28" :: "f"(I[t11 + 4][t13 + 0][t15 + 1][t18]) : "v8", "v9");
              asm volatile("vfmacc.vf v10, %0, v28" :: "f"(I[t11 + 5][t13 + 0][t15 + 1][t18]) : "v10", "v11");
              asm volatile("vfmacc.vf v12, %0, v28" :: "f"(I[t11 + 6][t13 + 0][t15 + 1][t18]) : "v12", "v13");
              asm volatile("vfmacc.vf v14, %0, v28" :: "f"(I[t11 + 7][t13 + 0][t15 + 1][t18]) : "v14", "v15");
              asm volatile("vfmacc.vf v16, %0, v28" :: "f"(I[t11 + 8][t13 + 0][t15 + 1][t18]) : "v16", "v17");
              asm volatile("vfmacc.vf v18, %0, v28" :: "f"(I[t11 + 9][t13 + 0][t15 + 1][t18]) : "v18", "v19");
              asm volatile("vfmacc.vf v20, %0, v28" :: "f"(I[t11 + 10][t13 + 0][t15 + 1][t18]) : "v20", "v21");
              asm volatile("vfmacc.vf v22, %0, v28" :: "f"(I[t11 + 11][t13 + 0][t15 + 1][t18]) : "v22", "v23");
              asm volatile("vfmacc.vf v24, %0, v28" :: "f"(I[t11 + 12][t13 + 0][t15 + 1][t18]) : "v24", "v25");
              asm volatile("vfmacc.vf v0, %0, v26" :: "f"(I[t11][t13 + 0][t15 + 2][t18]) : "v0", "v1");
              asm volatile("vle32.v v28, (%0)" :: "r"(&W[1][0][t18][di_x]) : "memory", "v28", "v29");
              asm volatile("vfmacc.vf v2, %0, v26" :: "f"(I[t11 + 1][t13 + 0][t15 + 2][t18]) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v26" :: "f"(I[t11 + 2][t13 + 0][t15 + 2][t18]) : "v4", "v5");
              asm volatile("vfmacc.vf v6, %0, v26" :: "f"(I[t11 + 3][t13 + 0][t15 + 2][t18]) : "v6", "v7");
              asm volatile("vfmacc.vf v8, %0, v26" :: "f"(I[t11 + 4][t13 + 0][t15 + 2][t18]) : "v8", "v9");
              asm volatile("vfmacc.vf v10, %0, v26" :: "f"(I[t11 + 5][t13 + 0][t15 + 2][t18]) : "v10", "v11");
              asm volatile("vfmacc.vf v12, %0, v26" :: "f"(I[t11 + 6][t13 + 0][t15 + 2][t18]) : "v12", "v13");
              asm volatile("vfmacc.vf v14, %0, v26" :: "f"(I[t11 + 7][t13 + 0][t15 + 2][t18]) : "v14", "v15");
              asm volatile("vfmacc.vf v16, %0, v26" :: "f"(I[t11 + 8][t13 + 0][t15 + 2][t18]) : "v16", "v17");
              asm volatile("vfmacc.vf v18, %0, v26" :: "f"(I[t11 + 9][t13 + 0][t15 + 2][t18]) : "v18", "v19");
              asm volatile("vfmacc.vf v20, %0, v26" :: "f"(I[t11 + 10][t13 + 0][t15 + 2][t18]) : "v20", "v21");
              asm volatile("vfmacc.vf v22, %0, v26" :: "f"(I[t11 + 11][t13 + 0][t15 + 2][t18]) : "v22", "v23");
              asm volatile("vfmacc.vf v24, %0, v26" :: "f"(I[t11 + 12][t13 + 0][t15 + 2][t18]) : "v24", "v25");
              asm volatile("vfmacc.vf v0, %0, v28" :: "f"(I[t11][t13 + 1][t15 + 0][t18]) : "v0", "v1");
              asm volatile("vle32.v v26, (%0)" :: "r"(&W[1][1][t18][di_x]) : "memory", "v26", "v27");
              asm volatile("vfmacc.vf v2, %0, v28" :: "f"(I[t11 + 1][t13 + 1][t15 + 0][t18]) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v28" :: "f"(I[t11 + 2][t13 + 1][t15 + 0][t18]) : "v4", "v5");
              asm volatile("vfmacc.vf v6, %0, v28" :: "f"(I[t11 + 3][t13 + 1][t15 + 0][t18]) : "v6", "v7");
              asm volatile("vfmacc.vf v8, %0, v28" :: "f"(I[t11 + 4][t13 + 1][t15 + 0][t18]) : "v8", "v9");
              asm volatile("vfmacc.vf v10, %0, v28" :: "f"(I[t11 + 5][t13 + 1][t15 + 0][t18]) : "v10", "v11");
              asm volatile("vfmacc.vf v12, %0, v28" :: "f"(I[t11 + 6][t13 + 1][t15 + 0][t18]) : "v12", "v13");
              asm volatile("vfmacc.vf v14, %0, v28" :: "f"(I[t11 + 7][t13 + 1][t15 + 0][t18]) : "v14", "v15");
              asm volatile("vfmacc.vf v16, %0, v28" :: "f"(I[t11 + 8][t13 + 1][t15 + 0][t18]) : "v16", "v17");
              asm volatile("vfmacc.vf v18, %0, v28" :: "f"(I[t11 + 9][t13 + 1][t15 + 0][t18]) : "v18", "v19");
              asm volatile("vfmacc.vf v20, %0, v28" :: "f"(I[t11 + 10][t13 + 1][t15 + 0][t18]) : "v20", "v21");
              asm volatile("vfmacc.vf v22, %0, v28" :: "f"(I[t11 + 11][t13 + 1][t15 + 0][t18]) : "v22", "v23");
              asm volatile("vfmacc.vf v24, %0, v28" :: "f"(I[t11 + 12][t13 + 1][t15 + 0][t18]) : "v24", "v25");
              asm volatile("vfmacc.vf v0, %0, v26" :: "f"(I[t11][t13 + 1][t15 + 1][t18]) : "v0", "v1");
              asm volatile("vle32.v v28, (%0)" :: "r"(&W[1][2][t18][di_x]) : "memory", "v28", "v29");
              asm volatile("vfmacc.vf v2, %0, v26" :: "f"(I[t11 + 1][t13 + 1][t15 + 1][t18]) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v26" :: "f"(I[t11 + 2][t13 + 1][t15 + 1][t18]) : "v4", "v5");
              asm volatile("vfmacc.vf v6, %0, v26" :: "f"(I[t11 + 3][t13 + 1][t15 + 1][t18]) : "v6", "v7");
              asm volatile("vfmacc.vf v8, %0, v26" :: "f"(I[t11 + 4][t13 + 1][t15 + 1][t18]) : "v8", "v9");
              asm volatile("vfmacc.vf v10, %0, v26" :: "f"(I[t11 + 5][t13 + 1][t15 + 1][t18]) : "v10", "v11");
              asm volatile("vfmacc.vf v12, %0, v26" :: "f"(I[t11 + 6][t13 + 1][t15 + 1][t18]) : "v12", "v13");
              asm volatile("vfmacc.vf v14, %0, v26" :: "f"(I[t11 + 7][t13 + 1][t15 + 1][t18]) : "v14", "v15");
              asm volatile("vfmacc.vf v16, %0, v26" :: "f"(I[t11 + 8][t13 + 1][t15 + 1][t18]) : "v16", "v17");
              asm volatile("vfmacc.vf v18, %0, v26" :: "f"(I[t11 + 9][t13 + 1][t15 + 1][t18]) : "v18", "v19");
              asm volatile("vfmacc.vf v20, %0, v26" :: "f"(I[t11 + 10][t13 + 1][t15 + 1][t18]) : "v20", "v21");
              asm volatile("vfmacc.vf v22, %0, v26" :: "f"(I[t11 + 11][t13 + 1][t15 + 1][t18]) : "v22", "v23");
              asm volatile("vfmacc.vf v24, %0, v26" :: "f"(I[t11 + 12][t13 + 1][t15 + 1][t18]) : "v24", "v25");
              asm volatile("vfmacc.vf v0, %0, v28" :: "f"(I[t11][t13 + 1][t15 + 2][t18]) : "v0", "v1");
              asm volatile("vle32.v v26, (%0)" :: "r"(&W[2][0][t18][di_x]) : "memory", "v26", "v27");
              asm volatile("vfmacc.vf v2, %0, v28" :: "f"(I[t11 + 1][t13 + 1][t15 + 2][t18]) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v28" :: "f"(I[t11 + 2][t13 + 1][t15 + 2][t18]) : "v4", "v5");
              asm volatile("vfmacc.vf v6, %0, v28" :: "f"(I[t11 + 3][t13 + 1][t15 + 2][t18]) : "v6", "v7");
              asm volatile("vfmacc.vf v8, %0, v28" :: "f"(I[t11 + 4][t13 + 1][t15 + 2][t18]) : "v8", "v9");
              asm volatile("vfmacc.vf v10, %0, v28" :: "f"(I[t11 + 5][t13 + 1][t15 + 2][t18]) : "v10", "v11");
              asm volatile("vfmacc.vf v12, %0, v28" :: "f"(I[t11 + 6][t13 + 1][t15 + 2][t18]) : "v12", "v13");
              asm volatile("vfmacc.vf v14, %0, v28" :: "f"(I[t11 + 7][t13 + 1][t15 + 2][t18]) : "v14", "v15");
              asm volatile("vfmacc.vf v16, %0, v28" :: "f"(I[t11 + 8][t13 + 1][t15 + 2][t18]) : "v16", "v17");
              asm volatile("vfmacc.vf v18, %0, v28" :: "f"(I[t11 + 9][t13 + 1][t15 + 2][t18]) : "v18", "v19");
              asm volatile("vfmacc.vf v20, %0, v28" :: "f"(I[t11 + 10][t13 + 1][t15 + 2][t18]) : "v20", "v21");
              asm volatile("vfmacc.vf v22, %0, v28" :: "f"(I[t11 + 11][t13 + 1][t15 + 2][t18]) : "v22", "v23");
              asm volatile("vfmacc.vf v24, %0, v28" :: "f"(I[t11 + 12][t13 + 1][t15 + 2][t18]) : "v24", "v25");
              asm volatile("vfmacc.vf v0, %0, v26" :: "f"(I[t11][t13 + 2][t15 + 0][t18]) : "v0", "v1");
              asm volatile("vle32.v v28, (%0)" :: "r"(&W[2][1][t18][di_x]) : "memory", "v28", "v29");
              asm volatile("vfmacc.vf v2, %0, v26" :: "f"(I[t11 + 1][t13 + 2][t15 + 0][t18]) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v26" :: "f"(I[t11 + 2][t13 + 2][t15 + 0][t18]) : "v4", "v5");
              asm volatile("vfmacc.vf v6, %0, v26" :: "f"(I[t11 + 3][t13 + 2][t15 + 0][t18]) : "v6", "v7");
              asm volatile("vfmacc.vf v8, %0, v26" :: "f"(I[t11 + 4][t13 + 2][t15 + 0][t18]) : "v8", "v9");
              asm volatile("vfmacc.vf v10, %0, v26" :: "f"(I[t11 + 5][t13 + 2][t15 + 0][t18]) : "v10", "v11");
              asm volatile("vfmacc.vf v12, %0, v26" :: "f"(I[t11 + 6][t13 + 2][t15 + 0][t18]) : "v12", "v13");
              asm volatile("vfmacc.vf v14, %0, v26" :: "f"(I[t11 + 7][t13 + 2][t15 + 0][t18]) : "v14", "v15");
              asm volatile("vfmacc.vf v16, %0, v26" :: "f"(I[t11 + 8][t13 + 2][t15 + 0][t18]) : "v16", "v17");
              asm volatile("vfmacc.vf v18, %0, v26" :: "f"(I[t11 + 9][t13 + 2][t15 + 0][t18]) : "v18", "v19");
              asm volatile("vfmacc.vf v20, %0, v26" :: "f"(I[t11 + 10][t13 + 2][t15 + 0][t18]) : "v20", "v21");
              asm volatile("vfmacc.vf v22, %0, v26" :: "f"(I[t11 + 11][t13 + 2][t15 + 0][t18]) : "v22", "v23");
              asm volatile("vfmacc.vf v24, %0, v26" :: "f"(I[t11 + 12][t13 + 2][t15 + 0][t18]) : "v24", "v25");
              asm volatile("vfmacc.vf v0, %0, v28" :: "f"(I[t11][t13 + 2][t15 + 1][t18]) : "v0", "v1");
              asm volatile("vle32.v v26, (%0)" :: "r"(&W[2][2][t18][di_x]) : "memory", "v26", "v27");
              asm volatile("vfmacc.vf v2, %0, v28" :: "f"(I[t11 + 1][t13 + 2][t15 + 1][t18]) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v28" :: "f"(I[t11 + 2][t13 + 2][t15 + 1][t18]) : "v4", "v5");
              asm volatile("vfmacc.vf v6, %0, v28" :: "f"(I[t11 + 3][t13 + 2][t15 + 1][t18]) : "v6", "v7");
              asm volatile("vfmacc.vf v8, %0, v28" :: "f"(I[t11 + 4][t13 + 2][t15 + 1][t18]) : "v8", "v9");
              asm volatile("vfmacc.vf v10, %0, v28" :: "f"(I[t11 + 5][t13 + 2][t15 + 1][t18]) : "v10", "v11");
              asm volatile("vfmacc.vf v12, %0, v28" :: "f"(I[t11 + 6][t13 + 2][t15 + 1][t18]) : "v12", "v13");
              asm volatile("vfmacc.vf v14, %0, v28" :: "f"(I[t11 + 7][t13 + 2][t15 + 1][t18]) : "v14", "v15");
              asm volatile("vfmacc.vf v16, %0, v28" :: "f"(I[t11 + 8][t13 + 2][t15 + 1][t18]) : "v16", "v17");
              asm volatile("vfmacc.vf v18, %0, v28" :: "f"(I[t11 + 9][t13 + 2][t15 + 1][t18]) : "v18", "v19");
              asm volatile("vfmacc.vf v20, %0, v28" :: "f"(I[t11 + 10][t13 + 2][t15 + 1][t18]) : "v20", "v21");
              asm volatile("vfmacc.vf v22, %0, v28" :: "f"(I[t11 + 11][t13 + 2][t15 + 1][t18]) : "v22", "v23");
              asm volatile("vfmacc.vf v24, %0, v28" :: "f"(I[t11 + 12][t13 + 2][t15 + 1][t18]) : "v24", "v25");
              asm volatile("vfmacc.vf v0, %0, v26" :: "f"(I[t11][t13 + 2][t15 + 2][t18]) : "v0", "v1");
              asm volatile("vfmacc.vf v2, %0, v26" :: "f"(I[t11 + 1][t13 + 2][t15 + 2][t18]) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v26" :: "f"(I[t11 + 2][t13 + 2][t15 + 2][t18]) : "v4", "v5");
              asm volatile("vfmacc.vf v6, %0, v26" :: "f"(I[t11 + 3][t13 + 2][t15 + 2][t18]) : "v6", "v7");
              asm volatile("vfmacc.vf v8, %0, v26" :: "f"(I[t11 + 4][t13 + 2][t15 + 2][t18]) : "v8", "v9");
              asm volatile("vfmacc.vf v10, %0, v26" :: "f"(I[t11 + 5][t13 + 2][t15 + 2][t18]) : "v10", "v11");
              asm volatile("vfmacc.vf v12, %0, v26" :: "f"(I[t11 + 6][t13 + 2][t15 + 2][t18]) : "v12", "v13");
              asm volatile("vfmacc.vf v14, %0, v26" :: "f"(I[t11 + 7][t13 + 2][t15 + 2][t18]) : "v14", "v15");
              asm volatile("vfmacc.vf v16, %0, v26" :: "f"(I[t11 + 8][t13 + 2][t15 + 2][t18]) : "v16", "v17");
              asm volatile("vfmacc.vf v18, %0, v26" :: "f"(I[t11 + 9][t13 + 2][t15 + 2][t18]) : "v18", "v19");
              asm volatile("vfmacc.vf v20, %0, v26" :: "f"(I[t11 + 10][t13 + 2][t15 + 2][t18]) : "v20", "v21");
              asm volatile("vfmacc.vf v22, %0, v26" :: "f"(I[t11 + 11][t13 + 2][t15 + 2][t18]) : "v22", "v23");
              asm volatile("vfmacc.vf v24, %0, v26" :: "f"(I[t11 + 12][t13 + 2][t15 + 2][t18]) : "v24", "v25");
            }
            asm volatile("vse32.v v0, (%0)" :: "r"(&O[t11][t13][t15][di_x]) : "memory");
            asm volatile("vse32.v v2, (%0)" :: "r"(&O[t11 + 1][t13][t15][di_x]) : "memory");
            asm volatile("vse32.v v4, (%0)" :: "r"(&O[t11 + 2][t13][t15][di_x]) : "memory");
            asm volatile("vse32.v v6, (%0)" :: "r"(&O[t11 + 3][t13][t15][di_x]) : "memory");
            asm volatile("vse32.v v8, (%0)" :: "r"(&O[t11 + 4][t13][t15][di_x]) : "memory");
            asm volatile("vse32.v v10, (%0)" :: "r"(&O[t11 + 5][t13][t15][di_x]) : "memory");
            asm volatile("vse32.v v12, (%0)" :: "r"(&O[t11 + 6][t13][t15][di_x]) : "memory");
            asm volatile("vse32.v v14, (%0)" :: "r"(&O[t11 + 7][t13][t15][di_x]) : "memory");
            asm volatile("vse32.v v16, (%0)" :: "r"(&O[t11 + 8][t13][t15][di_x]) : "memory");
            asm volatile("vse32.v v18, (%0)" :: "r"(&O[t11 + 9][t13][t15][di_x]) : "memory");
            asm volatile("vse32.v v20, (%0)" :: "r"(&O[t11 + 10][t13][t15][di_x]) : "memory");
            asm volatile("vse32.v v22, (%0)" :: "r"(&O[t11 + 11][t13][t15][di_x]) : "memory");
            asm volatile("vse32.v v24, (%0)" :: "r"(&O[t11 + 12][t13][t15][di_x]) : "memory");
          }
        }
      }
    }
    for (; t11 <= min(31, (13 * t2) + 12); t11++) {
      for (t13 = 0; t13 <= 15; t13++) {
        for (t15 = 0; t15 <= 15; t15++) {
          for (di_x = 0; di_x <= (63); di_x += (long)vl) {
            asm volatile("vmv.v.i v0, 0" ::: "v0", "v1");
            for (t18 = 0; t18 <= 63; t18++) {
              asm volatile("vle32.v v2, (%0)" :: "r"(&W[0][0][t18][di_x]) : "memory", "v2", "v3");
              asm volatile("vfmacc.vf v0, %0, v2" :: "f"(I[t11][t13 + 0][t15 + 0][t18]) : "v0", "v1");
              asm volatile("vle32.v v4, (%0)" :: "r"(&W[0][1][t18][di_x]) : "memory", "v4", "v5");
              asm volatile("vfmacc.vf v0, %0, v4" :: "f"(I[t11][t13 + 0][t15 + 1][t18]) : "v0", "v1");
              asm volatile("vle32.v v2, (%0)" :: "r"(&W[0][2][t18][di_x]) : "memory", "v2", "v3");
              asm volatile("vfmacc.vf v0, %0, v2" :: "f"(I[t11][t13 + 0][t15 + 2][t18]) : "v0", "v1");
              asm volatile("vle32.v v4, (%0)" :: "r"(&W[1][0][t18][di_x]) : "memory", "v4", "v5");
              asm volatile("vfmacc.vf v0, %0, v4" :: "f"(I[t11][t13 + 1][t15 + 0][t18]) : "v0", "v1");
              asm volatile("vle32.v v2, (%0)" :: "r"(&W[1][1][t18][di_x]) : "memory", "v2", "v3");
              asm volatile("vfmacc.vf v0, %0, v2" :: "f"(I[t11][t13 + 1][t15 + 1][t18]) : "v0", "v1");
              asm volatile("vle32.v v4, (%0)" :: "r"(&W[1][2][t18][di_x]) : "memory", "v4", "v5");
              asm volatile("vfmacc.vf v0, %0, v4" :: "f"(I[t11][t13 + 1][t15 + 2][t18]) : "v0", "v1");
              asm volatile("vle32.v v2, (%0)" :: "r"(&W[2][0][t18][di_x]) : "memory", "v2", "v3");
              asm volatile("vfmacc.vf v0, %0, v2" :: "f"(I[t11][t13 + 2][t15 + 0][t18]) : "v0", "v1");
              asm volatile("vle32.v v4, (%0)" :: "r"(&W[2][1][t18][di_x]) : "memory", "v4", "v5");
              asm volatile("vfmacc.vf v0, %0, v4" :: "f"(I[t11][t13 + 2][t15 + 1][t18]) : "v0", "v1");
              asm volatile("vle32.v v2, (%0)" :: "r"(&W[2][2][t18][di_x]) : "memory", "v2", "v3");
              asm volatile("vfmacc.vf v0, %0, v2" :: "f"(I[t11][t13 + 2][t15 + 2][t18]) : "v0", "v1");
            }
            asm volatile("vse32.v v0, (%0)" :: "r"(&O[t11][t13][t15][di_x]) : "memory");
          }
        }
      }
    }
  }
}
