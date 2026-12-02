#include <stddef.h>
#include "../../arrays.h"

void fc1_dinput_transposed_m1_uk2_uvi1_uj2_db(void)
{
  const int JT = 64;
  const size_t AVL = 32;
  size_t vl;
  int jt, row;
  asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(AVL) : "memory");
  for (jt = 0; jt < 512; jt += JT) {
    for (row = 0; row + 2 <= 4096; row += 2) {
      for (long s = 0; s + 1 * (long)vl <= 32; s += 1 * (long)vl) {
          asm volatile("vle32.v v0, (%0)" :: "r"(&dX_T[row][s]) : "v0", "memory");
          asm volatile("vle32.v v1, (%0)" :: "r"(&dX_T[row + 1][s]) : "v1", "memory");
        for (int j = jt; j < jt + JT; j += 2) {
          asm volatile("vle32.v v2, (%0)" :: "r"(&dZ_T[j][s]) : "v2", "memory");
          asm volatile("vfmacc.vf v0, %0, v2" :: "f"(W[row][j]) : "v0");
          asm volatile("vle32.v v3, (%0)" :: "r"(&dZ_T[j + 1][s]) : "v3", "memory");
          asm volatile("vfmacc.vf v1, %0, v2" :: "f"(W[row + 1][j]) : "v1");
          asm volatile("vfmacc.vf v0, %0, v3" :: "f"(W[row][j + 1]) : "v0");
          asm volatile("vfmacc.vf v1, %0, v3" :: "f"(W[row + 1][j + 1]) : "v1");
        }
          asm volatile("vse32.v v0, (%0)" :: "r"(&dX_T[row][s]) : "memory");
          asm volatile("vse32.v v1, (%0)" :: "r"(&dX_T[row + 1][s]) : "memory");
      }
    }
  }
}
