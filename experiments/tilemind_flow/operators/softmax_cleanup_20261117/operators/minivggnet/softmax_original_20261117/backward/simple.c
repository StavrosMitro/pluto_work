#include <math.h>
#include <stddef.h>
#include <stdint.h>
#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
#define floord(n,d) (((n)<0)?-((-(n)+(d)-1)/(d)):(n)/(d))
#define ceild(n,d) (((n)<0)?-((-(n))/(d)):((n)+(d)-1)/(d))
float DY[32][100];
float DX[32][100];
void kernel(void)
{
  {
    int t1;
    int t2;
    int t3;
    int t4;
    register int lbv;
    register int ubv;
    for (t3 = 0; t3 <= 99; t3++)
    {
      lbv = 0;
      ubv = 99;
      {
        t4 = lbv;
        {
          if ((t4 + 15) <= ubv)
            asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
          for (; (t4 + 15) <= ubv; t4 += 16)
          {
            size_t rv_vl1 = 16;
            {
              asm volatile("vid.v v1\n\tvadd.vx v1, v1, %0\n\tvfcvt.f.x.v v1, v1" :  : "r"((long)(t4)) : "v1", "memory");
              asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(t3)) : "v2", "memory");
              asm volatile("vmfeq.vv v31, v1, v2" :  :  : "v31", "memory");
              asm volatile("vmnand.mm v30, v31, v31" :  :  : "v30", "memory");
              asm volatile("vle32.v v1, (%0)" :  : "r"(&DX[0][t4]) : "v1", "memory");
              asm volatile("vle32.v v2, (%0)" :  : "r"(&DY[0][t4]) : "v2", "memory");
              asm volatile("vfmv.v.f v3, %0" :  : "f"((float)(1)) : "v3", "memory");
              asm volatile("vfmv.v.f v4, %0" :  : "f"((float)(DY[0][t3])) : "v4", "memory");
              asm volatile("vmmv.m v0, v31\n\tvfsub.vv v5, v3, v4, v0.t" :  :  : "v0", "v5", "memory");
              asm volatile("vmmv.m v0, v31\n\tvfmul.vv v3, v2, v5, v0.t" :  :  : "v0", "v3", "memory");
              asm volatile("vmmv.m v0, v31\n\tvfadd.vv v5, v1, v3, v0.t" :  :  : "v0", "v5", "memory");
              asm volatile("vmmv.m v0, v30\n\tvfmul.vv v3, v2, v4, v0.t" :  :  : "v0", "v3", "memory");
              asm volatile("vmmv.m v0, v30\n\tvfsub.vv v2, v1, v3, v0.t" :  :  : "v0", "v2", "memory");
              asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v1, v2, v5, v0" :  :  : "v0", "v1", "memory");
              asm volatile("vse32.v v1, (%0)" :  : "r"(&DX[0][t4]) : "memory");
            }
          }

        }
        if (t4 <= ubv)
        {
          size_t rv_vl1;
          asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl1) : "r"((size_t)((((ubv)-t4)/1+1))) : "memory");
          {
            asm volatile("vid.v v1\n\tvadd.vx v1, v1, %0\n\tvfcvt.f.x.v v1, v1" :  : "r"((long)(t4)) : "v1", "memory");
            asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(t3)) : "v2", "memory");
            asm volatile("vmfeq.vv v31, v1, v2" :  :  : "v31", "memory");
            asm volatile("vmnand.mm v30, v31, v31" :  :  : "v30", "memory");
            asm volatile("vle32.v v1, (%0)" :  : "r"(&DX[0][t4]) : "v1", "memory");
            asm volatile("vle32.v v2, (%0)" :  : "r"(&DY[0][t4]) : "v2", "memory");
            asm volatile("vfmv.v.f v3, %0" :  : "f"((float)(1)) : "v3", "memory");
            asm volatile("vfmv.v.f v4, %0" :  : "f"((float)(DY[0][t3])) : "v4", "memory");
            asm volatile("vmmv.m v0, v31\n\tvfsub.vv v5, v3, v4, v0.t" :  :  : "v0", "v5", "memory");
            asm volatile("vmmv.m v0, v31\n\tvfmul.vv v3, v2, v5, v0.t" :  :  : "v0", "v3", "memory");
            asm volatile("vmmv.m v0, v31\n\tvfadd.vv v5, v1, v3, v0.t" :  :  : "v0", "v5", "memory");
            asm volatile("vmmv.m v0, v30\n\tvfmul.vv v3, v2, v4, v0.t" :  :  : "v0", "v3", "memory");
            asm volatile("vmmv.m v0, v30\n\tvfsub.vv v2, v1, v3, v0.t" :  :  : "v0", "v2", "memory");
            asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v1, v2, v5, v0" :  :  : "v0", "v1", "memory");
            asm volatile("vse32.v v1, (%0)" :  : "r"(&DX[0][t4]) : "memory");
          }
          t4 += ((int) rv_vl1) * 1;
        }
      }
    }

  }
  {
    int t1;
    int t2;
    register int lbv;
    register int ubv;
    lbv = 0;
    ubv = 99;
    {
      t2 = lbv;
      {
        if ((t2 + 15) <= ubv)
          asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
        for (; (t2 + 15) <= ubv; t2 += 16)
        {
          size_t rv_vl16 = 16;
          {
            asm volatile("vle32.v v1, (%0)" :  : "r"(&DX[0][t2]) : "v1", "memory");
            asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(100)) : "v2", "memory");
            asm volatile("vfdiv.vv v3, v1, v2" :  :  : "v3", "memory");
            asm volatile("vse32.v v3, (%0)" :  : "r"(&DX[0][t2]) : "memory");
          }
        }

      }
      if (t2 <= ubv)
      {
        size_t rv_vl16;
        asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl16) : "r"((size_t)((((ubv)-t2)/1+1))) : "memory");
        {
          asm volatile("vle32.v v1, (%0)" :  : "r"(&DX[0][t2]) : "v1", "memory");
          asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(100)) : "v2", "memory");
          asm volatile("vfdiv.vv v3, v1, v2" :  :  : "v3", "memory");
          asm volatile("vse32.v v3, (%0)" :  : "r"(&DX[0][t2]) : "memory");
        }
        t2 += ((int) rv_vl16) * 1;
      }
    }
  }
}


