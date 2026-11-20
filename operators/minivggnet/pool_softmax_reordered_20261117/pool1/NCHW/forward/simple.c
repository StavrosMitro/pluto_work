#include <math.h>
#include <stddef.h>
#include <stdint.h>
#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
#define floord(n,d) (((n)<0)?-((-(n)+(d)-1)/(d)):(n)/(d))
#define ceild(n,d) (((n)<0)?-((-(n))/(d)):((n)+(d)-1)/(d))
float I[32][32][32][32];
float DX[32][32][32][32];
float Y[32][32][16][16];
float DY[32][32][16][16];
void kernel(void)
{
  {
    int t1;
    int t2;
    int t3;
    int t4;
    int t5;
    int t6;
    int t7;
    int t8;
    register int lbv;
    register int ubv;
    for (t1 = 0; t1 <= 3; t1++)
    {
      for (t5 = 8 * t1; t5 <= ((8 * t1) + 7); t5++)
      {
        for (t6 = 0; t6 <= 31; t6++)
        {
          for (t7 = 0; t7 <= 15; t7++)
          {
            lbv = 0;
            ubv = 15;
            {
              t8 = lbv;
              {
                if ((t8 + 15) <= ubv)
                  asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
                for (; (t8 + 15) <= ubv; t8 += 16)
                {
                  size_t rv_vl1 = 16;
                  {
                    asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[t5][t6][2 * t7][2 * t8]), "r"((ptrdiff_t)(8)) : "v1", "memory");
                    asm volatile("vmflt.vv v31, v1, v1" :  :  : "v31", "memory");
                    asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v2, v1, v1, v0" :  :  : "v0", "v2", "memory");
                    asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[t5][t6][(2 * t7) + 1][2 * t8]), "r"((ptrdiff_t)(8)) : "v1", "memory");
                    asm volatile("vmflt.vv v31, v1, v2" :  :  : "v31", "memory");
                    asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v1, v2, v0" :  :  : "v0", "v3", "memory");
                    asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[t5][t6][2 * t7][(2 * t8) + 1]), "r"((ptrdiff_t)(8)) : "v1", "memory");
                    asm volatile("vmflt.vv v31, v1, v3" :  :  : "v31", "memory");
                    asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v2, v1, v3, v0" :  :  : "v0", "v2", "memory");
                    asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[t5][t6][(2 * t7) + 1][(2 * t8) + 1]), "r"((ptrdiff_t)(8)) : "v1", "memory");
                    asm volatile("vmflt.vv v31, v1, v2" :  :  : "v31", "memory");
                    asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v1, v2, v0" :  :  : "v0", "v3", "memory");
                    asm volatile("vse32.v v3, (%0)" :  : "r"(&Y[t5][t6][t7][t8]) : "memory");
                  }
                }

              }
              if (t8 <= ubv)
              {
                size_t rv_vl1;
                asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl1) : "r"((size_t)((((ubv)-t8)/1+1))) : "memory");
                {
                  asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[t5][t6][2 * t7][2 * t8]), "r"((ptrdiff_t)(8)) : "v1", "memory");
                  asm volatile("vmflt.vv v31, v1, v1" :  :  : "v31", "memory");
                  asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v2, v1, v1, v0" :  :  : "v0", "v2", "memory");
                  asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[t5][t6][(2 * t7) + 1][2 * t8]), "r"((ptrdiff_t)(8)) : "v1", "memory");
                  asm volatile("vmflt.vv v31, v1, v2" :  :  : "v31", "memory");
                  asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v1, v2, v0" :  :  : "v0", "v3", "memory");
                  asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[t5][t6][2 * t7][(2 * t8) + 1]), "r"((ptrdiff_t)(8)) : "v1", "memory");
                  asm volatile("vmflt.vv v31, v1, v3" :  :  : "v31", "memory");
                  asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v2, v1, v3, v0" :  :  : "v0", "v2", "memory");
                  asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[t5][t6][(2 * t7) + 1][(2 * t8) + 1]), "r"((ptrdiff_t)(8)) : "v1", "memory");
                  asm volatile("vmflt.vv v31, v1, v2" :  :  : "v31", "memory");
                  asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v1, v2, v0" :  :  : "v0", "v3", "memory");
                  asm volatile("vse32.v v3, (%0)" :  : "r"(&Y[t5][t6][t7][t8]) : "memory");
                }
                t8 += ((int) rv_vl1) * 1;
              }
            }
          }

        }

      }

    }

  }
}


