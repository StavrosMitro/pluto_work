#include <stddef.h>
#include "../../arrays.h"

void fc1_dinput_transposed_m1_uk29_uvi1_uj2_db(void)
{
  const int JT = 64;
  const size_t AVL = 32;
  size_t vl;
  int jt, row;
  asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(AVL) : "memory");
  for (jt = 0; jt < 512; jt += JT) {
    for (row = 0; row + 29 <= 4096; row += 29) {
      for (long s = 0; s + 1 * (long)vl <= 32; s += 1 * (long)vl) {
          asm volatile("vle32.v v0, (%0)" :: "r"(&dX_T[row][s]) : "v0", "memory");
          asm volatile("vle32.v v1, (%0)" :: "r"(&dX_T[row + 1][s]) : "v1", "memory");
          asm volatile("vle32.v v2, (%0)" :: "r"(&dX_T[row + 2][s]) : "v2", "memory");
          asm volatile("vle32.v v3, (%0)" :: "r"(&dX_T[row + 3][s]) : "v3", "memory");
          asm volatile("vle32.v v4, (%0)" :: "r"(&dX_T[row + 4][s]) : "v4", "memory");
          asm volatile("vle32.v v5, (%0)" :: "r"(&dX_T[row + 5][s]) : "v5", "memory");
          asm volatile("vle32.v v6, (%0)" :: "r"(&dX_T[row + 6][s]) : "v6", "memory");
          asm volatile("vle32.v v7, (%0)" :: "r"(&dX_T[row + 7][s]) : "v7", "memory");
          asm volatile("vle32.v v8, (%0)" :: "r"(&dX_T[row + 8][s]) : "v8", "memory");
          asm volatile("vle32.v v9, (%0)" :: "r"(&dX_T[row + 9][s]) : "v9", "memory");
          asm volatile("vle32.v v10, (%0)" :: "r"(&dX_T[row + 10][s]) : "v10", "memory");
          asm volatile("vle32.v v11, (%0)" :: "r"(&dX_T[row + 11][s]) : "v11", "memory");
          asm volatile("vle32.v v12, (%0)" :: "r"(&dX_T[row + 12][s]) : "v12", "memory");
          asm volatile("vle32.v v13, (%0)" :: "r"(&dX_T[row + 13][s]) : "v13", "memory");
          asm volatile("vle32.v v14, (%0)" :: "r"(&dX_T[row + 14][s]) : "v14", "memory");
          asm volatile("vle32.v v15, (%0)" :: "r"(&dX_T[row + 15][s]) : "v15", "memory");
          asm volatile("vle32.v v16, (%0)" :: "r"(&dX_T[row + 16][s]) : "v16", "memory");
          asm volatile("vle32.v v17, (%0)" :: "r"(&dX_T[row + 17][s]) : "v17", "memory");
          asm volatile("vle32.v v18, (%0)" :: "r"(&dX_T[row + 18][s]) : "v18", "memory");
          asm volatile("vle32.v v19, (%0)" :: "r"(&dX_T[row + 19][s]) : "v19", "memory");
          asm volatile("vle32.v v20, (%0)" :: "r"(&dX_T[row + 20][s]) : "v20", "memory");
          asm volatile("vle32.v v21, (%0)" :: "r"(&dX_T[row + 21][s]) : "v21", "memory");
          asm volatile("vle32.v v22, (%0)" :: "r"(&dX_T[row + 22][s]) : "v22", "memory");
          asm volatile("vle32.v v23, (%0)" :: "r"(&dX_T[row + 23][s]) : "v23", "memory");
          asm volatile("vle32.v v24, (%0)" :: "r"(&dX_T[row + 24][s]) : "v24", "memory");
          asm volatile("vle32.v v25, (%0)" :: "r"(&dX_T[row + 25][s]) : "v25", "memory");
          asm volatile("vle32.v v26, (%0)" :: "r"(&dX_T[row + 26][s]) : "v26", "memory");
          asm volatile("vle32.v v27, (%0)" :: "r"(&dX_T[row + 27][s]) : "v27", "memory");
          asm volatile("vle32.v v28, (%0)" :: "r"(&dX_T[row + 28][s]) : "v28", "memory");
        for (int j = jt; j < jt + JT; j += 2) {
          asm volatile("vle32.v v29, (%0)" :: "r"(&dZ_T[j][s]) : "v29", "memory");
          asm volatile("vfmacc.vf v0, %0, v29" :: "f"(W[row][j]) : "v0");
          asm volatile("vle32.v v30, (%0)" :: "r"(&dZ_T[j + 1][s]) : "v30", "memory");
          asm volatile("vfmacc.vf v1, %0, v29" :: "f"(W[row + 1][j]) : "v1");
          asm volatile("vfmacc.vf v2, %0, v29" :: "f"(W[row + 2][j]) : "v2");
          asm volatile("vfmacc.vf v3, %0, v29" :: "f"(W[row + 3][j]) : "v3");
          asm volatile("vfmacc.vf v4, %0, v29" :: "f"(W[row + 4][j]) : "v4");
          asm volatile("vfmacc.vf v5, %0, v29" :: "f"(W[row + 5][j]) : "v5");
          asm volatile("vfmacc.vf v6, %0, v29" :: "f"(W[row + 6][j]) : "v6");
          asm volatile("vfmacc.vf v7, %0, v29" :: "f"(W[row + 7][j]) : "v7");
          asm volatile("vfmacc.vf v8, %0, v29" :: "f"(W[row + 8][j]) : "v8");
          asm volatile("vfmacc.vf v9, %0, v29" :: "f"(W[row + 9][j]) : "v9");
          asm volatile("vfmacc.vf v10, %0, v29" :: "f"(W[row + 10][j]) : "v10");
          asm volatile("vfmacc.vf v11, %0, v29" :: "f"(W[row + 11][j]) : "v11");
          asm volatile("vfmacc.vf v12, %0, v29" :: "f"(W[row + 12][j]) : "v12");
          asm volatile("vfmacc.vf v13, %0, v29" :: "f"(W[row + 13][j]) : "v13");
          asm volatile("vfmacc.vf v14, %0, v29" :: "f"(W[row + 14][j]) : "v14");
          asm volatile("vfmacc.vf v15, %0, v29" :: "f"(W[row + 15][j]) : "v15");
          asm volatile("vfmacc.vf v16, %0, v29" :: "f"(W[row + 16][j]) : "v16");
          asm volatile("vfmacc.vf v17, %0, v29" :: "f"(W[row + 17][j]) : "v17");
          asm volatile("vfmacc.vf v18, %0, v29" :: "f"(W[row + 18][j]) : "v18");
          asm volatile("vfmacc.vf v19, %0, v29" :: "f"(W[row + 19][j]) : "v19");
          asm volatile("vfmacc.vf v20, %0, v29" :: "f"(W[row + 20][j]) : "v20");
          asm volatile("vfmacc.vf v21, %0, v29" :: "f"(W[row + 21][j]) : "v21");
          asm volatile("vfmacc.vf v22, %0, v29" :: "f"(W[row + 22][j]) : "v22");
          asm volatile("vfmacc.vf v23, %0, v29" :: "f"(W[row + 23][j]) : "v23");
          asm volatile("vfmacc.vf v24, %0, v29" :: "f"(W[row + 24][j]) : "v24");
          asm volatile("vfmacc.vf v25, %0, v29" :: "f"(W[row + 25][j]) : "v25");
          asm volatile("vfmacc.vf v26, %0, v29" :: "f"(W[row + 26][j]) : "v26");
          asm volatile("vfmacc.vf v27, %0, v29" :: "f"(W[row + 27][j]) : "v27");
          asm volatile("vfmacc.vf v28, %0, v29" :: "f"(W[row + 28][j]) : "v28");
          asm volatile("vfmacc.vf v0, %0, v30" :: "f"(W[row][j + 1]) : "v0");
          asm volatile("vfmacc.vf v1, %0, v30" :: "f"(W[row + 1][j + 1]) : "v1");
          asm volatile("vfmacc.vf v2, %0, v30" :: "f"(W[row + 2][j + 1]) : "v2");
          asm volatile("vfmacc.vf v3, %0, v30" :: "f"(W[row + 3][j + 1]) : "v3");
          asm volatile("vfmacc.vf v4, %0, v30" :: "f"(W[row + 4][j + 1]) : "v4");
          asm volatile("vfmacc.vf v5, %0, v30" :: "f"(W[row + 5][j + 1]) : "v5");
          asm volatile("vfmacc.vf v6, %0, v30" :: "f"(W[row + 6][j + 1]) : "v6");
          asm volatile("vfmacc.vf v7, %0, v30" :: "f"(W[row + 7][j + 1]) : "v7");
          asm volatile("vfmacc.vf v8, %0, v30" :: "f"(W[row + 8][j + 1]) : "v8");
          asm volatile("vfmacc.vf v9, %0, v30" :: "f"(W[row + 9][j + 1]) : "v9");
          asm volatile("vfmacc.vf v10, %0, v30" :: "f"(W[row + 10][j + 1]) : "v10");
          asm volatile("vfmacc.vf v11, %0, v30" :: "f"(W[row + 11][j + 1]) : "v11");
          asm volatile("vfmacc.vf v12, %0, v30" :: "f"(W[row + 12][j + 1]) : "v12");
          asm volatile("vfmacc.vf v13, %0, v30" :: "f"(W[row + 13][j + 1]) : "v13");
          asm volatile("vfmacc.vf v14, %0, v30" :: "f"(W[row + 14][j + 1]) : "v14");
          asm volatile("vfmacc.vf v15, %0, v30" :: "f"(W[row + 15][j + 1]) : "v15");
          asm volatile("vfmacc.vf v16, %0, v30" :: "f"(W[row + 16][j + 1]) : "v16");
          asm volatile("vfmacc.vf v17, %0, v30" :: "f"(W[row + 17][j + 1]) : "v17");
          asm volatile("vfmacc.vf v18, %0, v30" :: "f"(W[row + 18][j + 1]) : "v18");
          asm volatile("vfmacc.vf v19, %0, v30" :: "f"(W[row + 19][j + 1]) : "v19");
          asm volatile("vfmacc.vf v20, %0, v30" :: "f"(W[row + 20][j + 1]) : "v20");
          asm volatile("vfmacc.vf v21, %0, v30" :: "f"(W[row + 21][j + 1]) : "v21");
          asm volatile("vfmacc.vf v22, %0, v30" :: "f"(W[row + 22][j + 1]) : "v22");
          asm volatile("vfmacc.vf v23, %0, v30" :: "f"(W[row + 23][j + 1]) : "v23");
          asm volatile("vfmacc.vf v24, %0, v30" :: "f"(W[row + 24][j + 1]) : "v24");
          asm volatile("vfmacc.vf v25, %0, v30" :: "f"(W[row + 25][j + 1]) : "v25");
          asm volatile("vfmacc.vf v26, %0, v30" :: "f"(W[row + 26][j + 1]) : "v26");
          asm volatile("vfmacc.vf v27, %0, v30" :: "f"(W[row + 27][j + 1]) : "v27");
          asm volatile("vfmacc.vf v28, %0, v30" :: "f"(W[row + 28][j + 1]) : "v28");
        }
          asm volatile("vse32.v v0, (%0)" :: "r"(&dX_T[row][s]) : "memory");
          asm volatile("vse32.v v1, (%0)" :: "r"(&dX_T[row + 1][s]) : "memory");
          asm volatile("vse32.v v2, (%0)" :: "r"(&dX_T[row + 2][s]) : "memory");
          asm volatile("vse32.v v3, (%0)" :: "r"(&dX_T[row + 3][s]) : "memory");
          asm volatile("vse32.v v4, (%0)" :: "r"(&dX_T[row + 4][s]) : "memory");
          asm volatile("vse32.v v5, (%0)" :: "r"(&dX_T[row + 5][s]) : "memory");
          asm volatile("vse32.v v6, (%0)" :: "r"(&dX_T[row + 6][s]) : "memory");
          asm volatile("vse32.v v7, (%0)" :: "r"(&dX_T[row + 7][s]) : "memory");
          asm volatile("vse32.v v8, (%0)" :: "r"(&dX_T[row + 8][s]) : "memory");
          asm volatile("vse32.v v9, (%0)" :: "r"(&dX_T[row + 9][s]) : "memory");
          asm volatile("vse32.v v10, (%0)" :: "r"(&dX_T[row + 10][s]) : "memory");
          asm volatile("vse32.v v11, (%0)" :: "r"(&dX_T[row + 11][s]) : "memory");
          asm volatile("vse32.v v12, (%0)" :: "r"(&dX_T[row + 12][s]) : "memory");
          asm volatile("vse32.v v13, (%0)" :: "r"(&dX_T[row + 13][s]) : "memory");
          asm volatile("vse32.v v14, (%0)" :: "r"(&dX_T[row + 14][s]) : "memory");
          asm volatile("vse32.v v15, (%0)" :: "r"(&dX_T[row + 15][s]) : "memory");
          asm volatile("vse32.v v16, (%0)" :: "r"(&dX_T[row + 16][s]) : "memory");
          asm volatile("vse32.v v17, (%0)" :: "r"(&dX_T[row + 17][s]) : "memory");
          asm volatile("vse32.v v18, (%0)" :: "r"(&dX_T[row + 18][s]) : "memory");
          asm volatile("vse32.v v19, (%0)" :: "r"(&dX_T[row + 19][s]) : "memory");
          asm volatile("vse32.v v20, (%0)" :: "r"(&dX_T[row + 20][s]) : "memory");
          asm volatile("vse32.v v21, (%0)" :: "r"(&dX_T[row + 21][s]) : "memory");
          asm volatile("vse32.v v22, (%0)" :: "r"(&dX_T[row + 22][s]) : "memory");
          asm volatile("vse32.v v23, (%0)" :: "r"(&dX_T[row + 23][s]) : "memory");
          asm volatile("vse32.v v24, (%0)" :: "r"(&dX_T[row + 24][s]) : "memory");
          asm volatile("vse32.v v25, (%0)" :: "r"(&dX_T[row + 25][s]) : "memory");
          asm volatile("vse32.v v26, (%0)" :: "r"(&dX_T[row + 26][s]) : "memory");
          asm volatile("vse32.v v27, (%0)" :: "r"(&dX_T[row + 27][s]) : "memory");
          asm volatile("vse32.v v28, (%0)" :: "r"(&dX_T[row + 28][s]) : "memory");
      }
    }
    for (; row < 4096; row++) {
      for (long s = 0; s < 32; ) {
          asm volatile("vle32.v v0, (%0)" :: "r"(&dX_T[row][s]) : "v0", "memory");
        for (int j = jt; j < jt + JT; j += 2) {
          asm volatile("vle32.v v1, (%0)" :: "r"(&dZ_T[j][s]) : "v1", "memory");
          asm volatile("vfmacc.vf v0, %0, v1" :: "f"(W[row][j]) : "v0");
          asm volatile("vle32.v v2, (%0)" :: "r"(&dZ_T[j + 1][s]) : "v2", "memory");
          asm volatile("vfmacc.vf v0, %0, v2" :: "f"(W[row][j + 1]) : "v0");
        }
          asm volatile("vse32.v v0, (%0)" :: "r"(&dX_T[row][s]) : "memory");
        s += (long)vl;
      }
    }
  }
}
