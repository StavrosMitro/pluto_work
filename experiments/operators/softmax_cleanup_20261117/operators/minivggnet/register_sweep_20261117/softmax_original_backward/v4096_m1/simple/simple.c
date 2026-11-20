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
  int lbv;
  int t1;
  int t2;
  int t3;
  int t4;
  int ubv;
  {
    {
      t3 = 0;
      if (t3 <= 99)
        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :  : "r"((size_t)100) : "memory");
      for (; t3 <= 99; t3++)
      {
        {
          t4 = 0;
          {
            size_t rv_vl1 = 100;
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
          t4 += 100;
        }
      }

    }
  }
  {
    {
      t2 = 0;
      {
        size_t rv_vl16 = 100;
        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :  : "r"((size_t)100) : "memory");
        {
          asm volatile("vle32.v v1, (%0)" :  : "r"(&DX[0][t2]) : "v1", "memory");
          asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(100)) : "v2", "memory");
          asm volatile("vfdiv.vv v3, v1, v2" :  :  : "v3", "memory");
          asm volatile("vse32.v v3, (%0)" :  : "r"(&DX[0][t2]) : "memory");
        }
      }
      t2 += 100;
    }
  }
}


