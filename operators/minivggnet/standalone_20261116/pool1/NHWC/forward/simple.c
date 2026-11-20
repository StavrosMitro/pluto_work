#include <math.h>
#include <stddef.h>
#include <stdint.h>
#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
#define floord(n,d) (((n)<0)?-((-(n)+(d)-1)/(d)):(n)/(d))
#define ceild(n,d) (((n)<0)?-((-(n))/(d)):((n)+(d)-1)/(d))
float I[32][32][32][32];
float DX[32][32][32][32];
float Y[32][16][16][32];
float DY[32][16][16][32];
void kernel(void)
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
  {
    t2 = 0;
    if (t2 <= 1)
      asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
    for (; t2 <= 1; t2++)
    {
      {
        for (t3 = 0; t3 <= 1; t3++)
        {
          {
            for (t5 = 0; t5 <= 31; t5++)
            {
              {
                for (t6 = 16 * t2; t6 <= ((16 * t2) + 15); t6++)
                {
                  {
                    for (t7 = 8 * t3; t7 <= ((8 * t3) + 7); t7++)
                    {
                      {
                        t8 = 0;
                        size_t rv_vl1 = 16;
                        {
                          asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[t5][2 * t7][2 * t8][t6]), "r"((ptrdiff_t)(256)) : "v1", "memory");
                          asm volatile("vmflt.vv v31, v1, v1" :  :  : "v31", "memory");
                          asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v2, v1, v1, v0" :  :  : "v0", "v2", "memory");
                          asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[t5][(2 * t7) + 1][2 * t8][t6]), "r"((ptrdiff_t)(256)) : "v1", "memory");
                          asm volatile("vmflt.vv v31, v1, v2" :  :  : "v31", "memory");
                          asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v1, v2, v0" :  :  : "v0", "v3", "memory");
                          asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[t5][2 * t7][(2 * t8) + 1][t6]), "r"((ptrdiff_t)(256)) : "v1", "memory");
                          asm volatile("vmflt.vv v31, v1, v3" :  :  : "v31", "memory");
                          asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v2, v1, v3, v0" :  :  : "v0", "v2", "memory");
                          asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[t5][(2 * t7) + 1][(2 * t8) + 1][t6]), "r"((ptrdiff_t)(256)) : "v1", "memory");
                          asm volatile("vmflt.vv v31, v1, v2" :  :  : "v31", "memory");
                          asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v1, v2, v0" :  :  : "v0", "v3", "memory");
                          asm volatile("vsse32.v v3, (%0), %1" :  : "r"(&Y[t5][t7][t8][t6]), "r"((ptrdiff_t)(128)) : "memory");
                        }
                        t8 += 16;
                      }
                    }

                  }
                }

              }
            }

          }
        }

      }
    }

  }
}


