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
    int t9;
    register int lbv;
    register int ubv;
    for (t1 = 0; t1 <= 1; t1++)
    {
      for (t2 = 0; t2 <= 3; t2++)
      {
        for (t5 = 16 * t1; t5 <= ((16 * t1) + 15); t5++)
        {
          for (t6 = 8 * t2; t6 <= ((8 * t2) + 7); t6++)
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
                      asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(-1111111.0f)) : "v2", "memory");
                      asm volatile("vmflt.vv v31, v2, v1" :  :  : "v31", "memory");
                      asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t5][t6][(2 * t7) + 1][2 * t8]), "r"((ptrdiff_t)(8)) : "v3", "memory");
                      asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v4, v2, v1, v0" :  :  : "v0", "v4", "memory");
                      asm volatile("vmflt.vv v30, v4, v3" :  :  : "v30", "memory");
                      asm volatile("vmnand.mm v29, v30, v30" :  :  : "v29", "memory");
                      asm volatile("vmand.mm v28, v31, v29" :  :  : "v28", "memory");
                      asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[t5][t6][2 * t7][(2 * t8) + 1]), "r"((ptrdiff_t)(8)) : "v1", "memory");
                      asm volatile("vmmv.m v0, v30\n\tvmerge.vvm v2, v4, v3, v0" :  :  : "v0", "v2", "memory");
                      asm volatile("vmflt.vv v29, v2, v1" :  :  : "v29", "memory");
                      asm volatile("vmnand.mm v27, v29, v29" :  :  : "v27", "memory");
                      asm volatile("vmand.mm v26, v28, v27" :  :  : "v26", "memory");
                      asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t5][t6][(2 * t7) + 1][(2 * t8) + 1]), "r"((ptrdiff_t)(8)) : "v3", "memory");
                      asm volatile("vmmv.m v0, v29\n\tvmerge.vvm v4, v2, v1, v0" :  :  : "v0", "v4", "memory");
                      asm volatile("vmflt.vv v28, v4, v3" :  :  : "v28", "memory");
                      asm volatile("vmnand.mm v27, v28, v28" :  :  : "v27", "memory");
                      asm volatile("vmand.mm v25, v26, v27" :  :  : "v25", "memory");
                      asm volatile("vmor.mm v27, v31, v30" :  :  : "v27", "memory");
                      asm volatile("vmor.mm v31, v27, v29" :  :  : "v31", "memory");
                      asm volatile("vmor.mm v27, v31, v28" :  :  : "v27", "memory");
                      asm volatile("vmnand.mm v31, v27, v27" :  :  : "v31", "memory");
                      asm volatile("vmor.mm v27, v25, v31" :  :  : "v27", "memory");
                      asm volatile("vle32.v v1, (%0)" :  : "r"(&DY[t5][t6][t7][t8]) : "v1", "memory");
                      asm volatile("vmmv.m v0, v27\n\tvlse32.v v2, (%0), %1, v0.t" :  : "r"(&DX[t5][t6][2 * t7][2 * t8]), "r"((ptrdiff_t)(8)) : "v0", "v2", "memory");
                      asm volatile("vmmv.m v0, v27\n\tvfadd.vv v3, v2, v1, v0.t" :  :  : "v0", "v3", "memory");
                      asm volatile("vmmv.m v0, v27\n\tvsse32.v v3, (%0), %1, v0.t" :  : "r"(&DX[t5][t6][2 * t7][2 * t8]), "r"((ptrdiff_t)(8)) : "v0", "memory");
                      asm volatile("vmnand.mm v31, v29, v29" :  :  : "v31", "memory");
                      asm volatile("vmand.mm v27, v30, v31" :  :  : "v27", "memory");
                      asm volatile("vmnand.mm v31, v28, v28" :  :  : "v31", "memory");
                      asm volatile("vmand.mm v30, v27, v31" :  :  : "v30", "memory");
                      asm volatile("vmmv.m v0, v30\n\tvlse32.v v2, (%0), %1, v0.t" :  : "r"(&DX[t5][t6][(2 * t7) + 1][2 * t8]), "r"((ptrdiff_t)(8)) : "v0", "v2", "memory");
                      asm volatile("vmmv.m v0, v30\n\tvfadd.vv v3, v2, v1, v0.t" :  :  : "v0", "v3", "memory");
                      asm volatile("vmmv.m v0, v30\n\tvsse32.v v3, (%0), %1, v0.t" :  : "r"(&DX[t5][t6][(2 * t7) + 1][2 * t8]), "r"((ptrdiff_t)(8)) : "v0", "memory");
                      asm volatile("vmnand.mm v31, v28, v28" :  :  : "v31", "memory");
                      asm volatile("vmand.mm v30, v29, v31" :  :  : "v30", "memory");
                      asm volatile("vmmv.m v0, v30\n\tvlse32.v v2, (%0), %1, v0.t" :  : "r"(&DX[t5][t6][2 * t7][(2 * t8) + 1]), "r"((ptrdiff_t)(8)) : "v0", "v2", "memory");
                      asm volatile("vmmv.m v0, v30\n\tvfadd.vv v3, v2, v1, v0.t" :  :  : "v0", "v3", "memory");
                      asm volatile("vmmv.m v0, v30\n\tvsse32.v v3, (%0), %1, v0.t" :  : "r"(&DX[t5][t6][2 * t7][(2 * t8) + 1]), "r"((ptrdiff_t)(8)) : "v0", "memory");
                      asm volatile("vmmv.m v0, v28\n\tvlse32.v v2, (%0), %1, v0.t" :  : "r"(&DX[t5][t6][(2 * t7) + 1][(2 * t8) + 1]), "r"((ptrdiff_t)(8)) : "v0", "v2", "memory");
                      asm volatile("vmmv.m v0, v28\n\tvfadd.vv v3, v2, v1, v0.t" :  :  : "v0", "v3", "memory");
                      asm volatile("vmmv.m v0, v28\n\tvsse32.v v3, (%0), %1, v0.t" :  : "r"(&DX[t5][t6][(2 * t7) + 1][(2 * t8) + 1]), "r"((ptrdiff_t)(8)) : "v0", "memory");
                    }
                  }

                }
                if (t8 <= ubv)
                {
                  size_t rv_vl1;
                  asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl1) : "r"((size_t)((((ubv)-t8)/1+1))) : "memory");
                  {
                    asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[t5][t6][2 * t7][2 * t8]), "r"((ptrdiff_t)(8)) : "v1", "memory");
                    asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(-1111111.0f)) : "v2", "memory");
                    asm volatile("vmflt.vv v31, v2, v1" :  :  : "v31", "memory");
                    asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t5][t6][(2 * t7) + 1][2 * t8]), "r"((ptrdiff_t)(8)) : "v3", "memory");
                    asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v4, v2, v1, v0" :  :  : "v0", "v4", "memory");
                    asm volatile("vmflt.vv v30, v4, v3" :  :  : "v30", "memory");
                    asm volatile("vmnand.mm v29, v30, v30" :  :  : "v29", "memory");
                    asm volatile("vmand.mm v28, v31, v29" :  :  : "v28", "memory");
                    asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[t5][t6][2 * t7][(2 * t8) + 1]), "r"((ptrdiff_t)(8)) : "v1", "memory");
                    asm volatile("vmmv.m v0, v30\n\tvmerge.vvm v2, v4, v3, v0" :  :  : "v0", "v2", "memory");
                    asm volatile("vmflt.vv v29, v2, v1" :  :  : "v29", "memory");
                    asm volatile("vmnand.mm v27, v29, v29" :  :  : "v27", "memory");
                    asm volatile("vmand.mm v26, v28, v27" :  :  : "v26", "memory");
                    asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&I[t5][t6][(2 * t7) + 1][(2 * t8) + 1]), "r"((ptrdiff_t)(8)) : "v3", "memory");
                    asm volatile("vmmv.m v0, v29\n\tvmerge.vvm v4, v2, v1, v0" :  :  : "v0", "v4", "memory");
                    asm volatile("vmflt.vv v28, v4, v3" :  :  : "v28", "memory");
                    asm volatile("vmnand.mm v27, v28, v28" :  :  : "v27", "memory");
                    asm volatile("vmand.mm v25, v26, v27" :  :  : "v25", "memory");
                    asm volatile("vmor.mm v27, v31, v30" :  :  : "v27", "memory");
                    asm volatile("vmor.mm v31, v27, v29" :  :  : "v31", "memory");
                    asm volatile("vmor.mm v27, v31, v28" :  :  : "v27", "memory");
                    asm volatile("vmnand.mm v31, v27, v27" :  :  : "v31", "memory");
                    asm volatile("vmor.mm v27, v25, v31" :  :  : "v27", "memory");
                    asm volatile("vle32.v v1, (%0)" :  : "r"(&DY[t5][t6][t7][t8]) : "v1", "memory");
                    asm volatile("vmmv.m v0, v27\n\tvlse32.v v2, (%0), %1, v0.t" :  : "r"(&DX[t5][t6][2 * t7][2 * t8]), "r"((ptrdiff_t)(8)) : "v0", "v2", "memory");
                    asm volatile("vmmv.m v0, v27\n\tvfadd.vv v3, v2, v1, v0.t" :  :  : "v0", "v3", "memory");
                    asm volatile("vmmv.m v0, v27\n\tvsse32.v v3, (%0), %1, v0.t" :  : "r"(&DX[t5][t6][2 * t7][2 * t8]), "r"((ptrdiff_t)(8)) : "v0", "memory");
                    asm volatile("vmnand.mm v31, v29, v29" :  :  : "v31", "memory");
                    asm volatile("vmand.mm v27, v30, v31" :  :  : "v27", "memory");
                    asm volatile("vmnand.mm v31, v28, v28" :  :  : "v31", "memory");
                    asm volatile("vmand.mm v30, v27, v31" :  :  : "v30", "memory");
                    asm volatile("vmmv.m v0, v30\n\tvlse32.v v2, (%0), %1, v0.t" :  : "r"(&DX[t5][t6][(2 * t7) + 1][2 * t8]), "r"((ptrdiff_t)(8)) : "v0", "v2", "memory");
                    asm volatile("vmmv.m v0, v30\n\tvfadd.vv v3, v2, v1, v0.t" :  :  : "v0", "v3", "memory");
                    asm volatile("vmmv.m v0, v30\n\tvsse32.v v3, (%0), %1, v0.t" :  : "r"(&DX[t5][t6][(2 * t7) + 1][2 * t8]), "r"((ptrdiff_t)(8)) : "v0", "memory");
                    asm volatile("vmnand.mm v31, v28, v28" :  :  : "v31", "memory");
                    asm volatile("vmand.mm v30, v29, v31" :  :  : "v30", "memory");
                    asm volatile("vmmv.m v0, v30\n\tvlse32.v v2, (%0), %1, v0.t" :  : "r"(&DX[t5][t6][2 * t7][(2 * t8) + 1]), "r"((ptrdiff_t)(8)) : "v0", "v2", "memory");
                    asm volatile("vmmv.m v0, v30\n\tvfadd.vv v3, v2, v1, v0.t" :  :  : "v0", "v3", "memory");
                    asm volatile("vmmv.m v0, v30\n\tvsse32.v v3, (%0), %1, v0.t" :  : "r"(&DX[t5][t6][2 * t7][(2 * t8) + 1]), "r"((ptrdiff_t)(8)) : "v0", "memory");
                    asm volatile("vmmv.m v0, v28\n\tvlse32.v v2, (%0), %1, v0.t" :  : "r"(&DX[t5][t6][(2 * t7) + 1][(2 * t8) + 1]), "r"((ptrdiff_t)(8)) : "v0", "v2", "memory");
                    asm volatile("vmmv.m v0, v28\n\tvfadd.vv v3, v2, v1, v0.t" :  :  : "v0", "v3", "memory");
                    asm volatile("vmmv.m v0, v28\n\tvsse32.v v3, (%0), %1, v0.t" :  : "r"(&DX[t5][t6][(2 * t7) + 1][(2 * t8) + 1]), "r"((ptrdiff_t)(8)) : "v0", "memory");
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
}


