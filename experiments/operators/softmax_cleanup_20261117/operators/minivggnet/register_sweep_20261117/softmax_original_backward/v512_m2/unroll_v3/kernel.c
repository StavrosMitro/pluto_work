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
    for (t3 = 0; t3 <= 99; t3++)
    {
      {
        t4 = 0;
        {
          if ((t4 + 95) <= 99)
            asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :  : "r"((size_t)32) : "memory");
          for (; (t4 + 95) <= 99; t4 += 96)
          {
            size_t rv_vl1 = 32;
            {
              asm volatile("vid.v v2\n\tvadd.vx v2, v2, %0\n\tvfcvt.f.x.v v2, v2" :  : "r"((long)(t4)) : "v2", "v3", "memory");
              asm volatile("vfmv.v.f v4, %0" :  : "f"((float)(t3)) : "v4", "v5", "memory");
              asm volatile("vmfeq.vv v31, v2, v4" :  :  : "v31", "memory");
              asm volatile("vmnand.mm v30, v31, v31" :  :  : "v30", "memory");
              asm volatile("vle32.v v2, (%0)" :  : "r"(&DX[0][t4]) : "v2", "v3", "memory");
              asm volatile("vle32.v v4, (%0)" :  : "r"(&DY[0][t4]) : "v4", "v5", "memory");
              asm volatile("vfmv.v.f v6, %0" :  : "f"((float)(1)) : "v6", "v7", "memory");
              asm volatile("vfmv.v.f v8, %0" :  : "f"((float)(DY[0][t3])) : "v8", "v9", "memory");
              asm volatile("vmmv.m v0, v31\n\tvfsub.vv v10, v6, v8, v0.t" :  :  : "v0", "v10", "v11", "memory");
              asm volatile("vmmv.m v0, v31\n\tvfmul.vv v6, v4, v10, v0.t" :  :  : "v0", "v6", "v7", "memory");
              asm volatile("vmmv.m v0, v31\n\tvfadd.vv v10, v2, v6, v0.t" :  :  : "v0", "v10", "v11", "memory");
              asm volatile("vmmv.m v0, v30\n\tvfmul.vv v6, v4, v8, v0.t" :  :  : "v0", "v6", "v7", "memory");
              asm volatile("vmmv.m v0, v30\n\tvfsub.vv v4, v2, v6, v0.t" :  :  : "v0", "v4", "v5", "memory");
              asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v2, v4, v10, v0" :  :  : "v0", "v2", "v3", "memory");
              asm volatile("vid.v v4\n\tvadd.vx v4, v4, %0\n\tvfcvt.f.x.v v4, v4" :  : "r"((long)(t4)) : "v4", "v5", "memory");
              asm volatile("vfmv.v.f v6, %0" :  : "f"((float)(32)) : "v6", "v7", "memory");
              asm volatile("vfadd.vv v8, v4, v6" :  :  : "v8", "v9", "memory");
              asm volatile("vfmv.v.f v4, %0" :  : "f"((float)(t3)) : "v4", "v5", "memory");
              asm volatile("vmfeq.vv v31, v8, v4" :  :  : "v31", "memory");
              asm volatile("vmnand.mm v30, v31, v31" :  :  : "v30", "memory");
              asm volatile("vle32.v v4, (%0)" :  : "r"(&DX[0][t4 + 32]) : "v4", "v5", "memory");
              asm volatile("vle32.v v6, (%0)" :  : "r"(&DY[0][t4 + 32]) : "v6", "v7", "memory");
              asm volatile("vfmv.v.f v8, %0" :  : "f"((float)(1)) : "v8", "v9", "memory");
              asm volatile("vfmv.v.f v10, %0" :  : "f"((float)(DY[0][t3])) : "v10", "v11", "memory");
              asm volatile("vmmv.m v0, v31\n\tvfsub.vv v12, v8, v10, v0.t" :  :  : "v0", "v12", "v13", "memory");
              asm volatile("vmmv.m v0, v31\n\tvfmul.vv v8, v6, v12, v0.t" :  :  : "v0", "v8", "v9", "memory");
              asm volatile("vmmv.m v0, v31\n\tvfadd.vv v12, v4, v8, v0.t" :  :  : "v0", "v12", "v13", "memory");
              asm volatile("vmmv.m v0, v30\n\tvfmul.vv v8, v6, v10, v0.t" :  :  : "v0", "v8", "v9", "memory");
              asm volatile("vmmv.m v0, v30\n\tvfsub.vv v6, v4, v8, v0.t" :  :  : "v0", "v6", "v7", "memory");
              asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v4, v6, v12, v0" :  :  : "v0", "v4", "v5", "memory");
              asm volatile("vid.v v6\n\tvadd.vx v6, v6, %0\n\tvfcvt.f.x.v v6, v6" :  : "r"((long)(t4)) : "v6", "v7", "memory");
              asm volatile("vfmv.v.f v8, %0" :  : "f"((float)(64)) : "v8", "v9", "memory");
              asm volatile("vfadd.vv v10, v6, v8" :  :  : "v10", "v11", "memory");
              asm volatile("vfmv.v.f v6, %0" :  : "f"((float)(t3)) : "v6", "v7", "memory");
              asm volatile("vmfeq.vv v31, v10, v6" :  :  : "v31", "memory");
              asm volatile("vmnand.mm v30, v31, v31" :  :  : "v30", "memory");
              asm volatile("vle32.v v6, (%0)" :  : "r"(&DX[0][t4 + 64]) : "v6", "v7", "memory");
              asm volatile("vle32.v v8, (%0)" :  : "r"(&DY[0][t4 + 64]) : "v8", "v9", "memory");
              asm volatile("vfmv.v.f v10, %0" :  : "f"((float)(1)) : "v10", "v11", "memory");
              asm volatile("vfmv.v.f v12, %0" :  : "f"((float)(DY[0][t3])) : "v12", "v13", "memory");
              asm volatile("vmmv.m v0, v31\n\tvfsub.vv v14, v10, v12, v0.t" :  :  : "v0", "v14", "v15", "memory");
              asm volatile("vmmv.m v0, v31\n\tvfmul.vv v10, v8, v14, v0.t" :  :  : "v0", "v10", "v11", "memory");
              asm volatile("vmmv.m v0, v31\n\tvfadd.vv v14, v6, v10, v0.t" :  :  : "v0", "v14", "v15", "memory");
              asm volatile("vmmv.m v0, v30\n\tvfmul.vv v10, v8, v12, v0.t" :  :  : "v0", "v10", "v11", "memory");
              asm volatile("vmmv.m v0, v30\n\tvfsub.vv v8, v6, v10, v0.t" :  :  : "v0", "v8", "v9", "memory");
              asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v6, v8, v14, v0" :  :  : "v0", "v6", "v7", "memory");
              asm volatile("vse32.v v2, (%0)" :  : "r"(&DX[0][t4]) : "memory");
              asm volatile("vse32.v v4, (%0)" :  : "r"(&DX[0][t4 + 32]) : "memory");
              asm volatile("vse32.v v6, (%0)" :  : "r"(&DX[0][t4 + 64]) : "memory");
            }
          }

        }
        {
          size_t rv_vl1 = 4;
          asm volatile("vsetivli zero, 4, e32, m2, ta, ma" :  :  : "memory");
          {
            asm volatile("vid.v v2\n\tvadd.vx v2, v2, %0\n\tvfcvt.f.x.v v2, v2" :  : "r"((long)(t4)) : "v2", "v3", "memory");
            asm volatile("vfmv.v.f v4, %0" :  : "f"((float)(t3)) : "v4", "v5", "memory");
            asm volatile("vmfeq.vv v31, v2, v4" :  :  : "v31", "memory");
            asm volatile("vmnand.mm v30, v31, v31" :  :  : "v30", "memory");
            asm volatile("vle32.v v2, (%0)" :  : "r"(&DX[0][t4]) : "v2", "v3", "memory");
            asm volatile("vle32.v v4, (%0)" :  : "r"(&DY[0][t4]) : "v4", "v5", "memory");
            asm volatile("vfmv.v.f v6, %0" :  : "f"((float)(1)) : "v6", "v7", "memory");
            asm volatile("vfmv.v.f v8, %0" :  : "f"((float)(DY[0][t3])) : "v8", "v9", "memory");
            asm volatile("vmmv.m v0, v31\n\tvfsub.vv v10, v6, v8, v0.t" :  :  : "v0", "v10", "v11", "memory");
            asm volatile("vmmv.m v0, v31\n\tvfmul.vv v6, v4, v10, v0.t" :  :  : "v0", "v6", "v7", "memory");
            asm volatile("vmmv.m v0, v31\n\tvfadd.vv v10, v2, v6, v0.t" :  :  : "v0", "v10", "v11", "memory");
            asm volatile("vmmv.m v0, v30\n\tvfmul.vv v6, v4, v8, v0.t" :  :  : "v0", "v6", "v7", "memory");
            asm volatile("vmmv.m v0, v30\n\tvfsub.vv v4, v2, v6, v0.t" :  :  : "v0", "v4", "v5", "memory");
            asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v2, v4, v10, v0" :  :  : "v0", "v2", "v3", "memory");
            asm volatile("vse32.v v2, (%0)" :  : "r"(&DX[0][t4]) : "memory");
          }
        }
        t4 += 4;
      }
    }

  }
  {
    {
      t2 = 0;
      {
        if ((t2 + 95) <= 99)
          asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :  : "r"((size_t)32) : "memory");
        for (; (t2 + 95) <= 99; t2 += 96)
        {
          size_t rv_vl62 = 32;
          {
            asm volatile("vle32.v v2, (%0)" :  : "r"(&DX[0][t2]) : "v2", "v3", "memory");
            asm volatile("vfmv.v.f v4, %0" :  : "f"((float)(100)) : "v4", "v5", "memory");
            asm volatile("vfdiv.vv v6, v2, v4" :  :  : "v6", "v7", "memory");
            asm volatile("vle32.v v2, (%0)" :  : "r"(&DX[0][t2 + 32]) : "v2", "v3", "memory");
            asm volatile("vfmv.v.f v4, %0" :  : "f"((float)(100)) : "v4", "v5", "memory");
            asm volatile("vfdiv.vv v8, v2, v4" :  :  : "v8", "v9", "memory");
            asm volatile("vle32.v v2, (%0)" :  : "r"(&DX[0][t2 + 64]) : "v2", "v3", "memory");
            asm volatile("vfmv.v.f v4, %0" :  : "f"((float)(100)) : "v4", "v5", "memory");
            asm volatile("vfdiv.vv v10, v2, v4" :  :  : "v10", "v11", "memory");
            asm volatile("vse32.v v6, (%0)" :  : "r"(&DX[0][t2]) : "memory");
            asm volatile("vse32.v v8, (%0)" :  : "r"(&DX[0][t2 + 32]) : "memory");
            asm volatile("vse32.v v10, (%0)" :  : "r"(&DX[0][t2 + 64]) : "memory");
          }
        }

      }
      {
        size_t rv_vl62 = 4;
        asm volatile("vsetivli zero, 4, e32, m2, ta, ma" :  :  : "memory");
        {
          asm volatile("vle32.v v2, (%0)" :  : "r"(&DX[0][t2]) : "v2", "v3", "memory");
          asm volatile("vfmv.v.f v4, %0" :  : "f"((float)(100)) : "v4", "v5", "memory");
          asm volatile("vfdiv.vv v6, v2, v4" :  :  : "v6", "v7", "memory");
          asm volatile("vse32.v v6, (%0)" :  : "r"(&DX[0][t2]) : "memory");
        }
      }
      t2 += 4;
    }
  }
}


