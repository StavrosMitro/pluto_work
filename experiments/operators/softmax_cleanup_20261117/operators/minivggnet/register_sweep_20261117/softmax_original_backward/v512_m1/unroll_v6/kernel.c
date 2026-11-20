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
            asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
          for (; (t4 + 95) <= 99; t4 += 96)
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
              asm volatile("vid.v v2\n\tvadd.vx v2, v2, %0\n\tvfcvt.f.x.v v2, v2" :  : "r"((long)(t4)) : "v2", "memory");
              asm volatile("vfmv.v.f v3, %0" :  : "f"((float)(16)) : "v3", "memory");
              asm volatile("vfadd.vv v4, v2, v3" :  :  : "v4", "memory");
              asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(t3)) : "v2", "memory");
              asm volatile("vmfeq.vv v31, v4, v2" :  :  : "v31", "memory");
              asm volatile("vmnand.mm v30, v31, v31" :  :  : "v30", "memory");
              asm volatile("vle32.v v2, (%0)" :  : "r"(&DX[0][t4 + 16]) : "v2", "memory");
              asm volatile("vle32.v v3, (%0)" :  : "r"(&DY[0][t4 + 16]) : "v3", "memory");
              asm volatile("vfmv.v.f v4, %0" :  : "f"((float)(1)) : "v4", "memory");
              asm volatile("vfmv.v.f v5, %0" :  : "f"((float)(DY[0][t3])) : "v5", "memory");
              asm volatile("vmmv.m v0, v31\n\tvfsub.vv v6, v4, v5, v0.t" :  :  : "v0", "v6", "memory");
              asm volatile("vmmv.m v0, v31\n\tvfmul.vv v4, v3, v6, v0.t" :  :  : "v0", "v4", "memory");
              asm volatile("vmmv.m v0, v31\n\tvfadd.vv v6, v2, v4, v0.t" :  :  : "v0", "v6", "memory");
              asm volatile("vmmv.m v0, v30\n\tvfmul.vv v4, v3, v5, v0.t" :  :  : "v0", "v4", "memory");
              asm volatile("vmmv.m v0, v30\n\tvfsub.vv v3, v2, v4, v0.t" :  :  : "v0", "v3", "memory");
              asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v2, v3, v6, v0" :  :  : "v0", "v2", "memory");
              asm volatile("vid.v v3\n\tvadd.vx v3, v3, %0\n\tvfcvt.f.x.v v3, v3" :  : "r"((long)(t4)) : "v3", "memory");
              asm volatile("vfmv.v.f v4, %0" :  : "f"((float)(32)) : "v4", "memory");
              asm volatile("vfadd.vv v5, v3, v4" :  :  : "v5", "memory");
              asm volatile("vfmv.v.f v3, %0" :  : "f"((float)(t3)) : "v3", "memory");
              asm volatile("vmfeq.vv v31, v5, v3" :  :  : "v31", "memory");
              asm volatile("vmnand.mm v30, v31, v31" :  :  : "v30", "memory");
              asm volatile("vle32.v v3, (%0)" :  : "r"(&DX[0][t4 + 32]) : "v3", "memory");
              asm volatile("vle32.v v4, (%0)" :  : "r"(&DY[0][t4 + 32]) : "v4", "memory");
              asm volatile("vfmv.v.f v5, %0" :  : "f"((float)(1)) : "v5", "memory");
              asm volatile("vfmv.v.f v6, %0" :  : "f"((float)(DY[0][t3])) : "v6", "memory");
              asm volatile("vmmv.m v0, v31\n\tvfsub.vv v7, v5, v6, v0.t" :  :  : "v0", "v7", "memory");
              asm volatile("vmmv.m v0, v31\n\tvfmul.vv v5, v4, v7, v0.t" :  :  : "v0", "v5", "memory");
              asm volatile("vmmv.m v0, v31\n\tvfadd.vv v7, v3, v5, v0.t" :  :  : "v0", "v7", "memory");
              asm volatile("vmmv.m v0, v30\n\tvfmul.vv v5, v4, v6, v0.t" :  :  : "v0", "v5", "memory");
              asm volatile("vmmv.m v0, v30\n\tvfsub.vv v4, v3, v5, v0.t" :  :  : "v0", "v4", "memory");
              asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v4, v7, v0" :  :  : "v0", "v3", "memory");
              asm volatile("vid.v v4\n\tvadd.vx v4, v4, %0\n\tvfcvt.f.x.v v4, v4" :  : "r"((long)(t4)) : "v4", "memory");
              asm volatile("vfmv.v.f v5, %0" :  : "f"((float)(48)) : "v5", "memory");
              asm volatile("vfadd.vv v6, v4, v5" :  :  : "v6", "memory");
              asm volatile("vfmv.v.f v4, %0" :  : "f"((float)(t3)) : "v4", "memory");
              asm volatile("vmfeq.vv v31, v6, v4" :  :  : "v31", "memory");
              asm volatile("vmnand.mm v30, v31, v31" :  :  : "v30", "memory");
              asm volatile("vle32.v v4, (%0)" :  : "r"(&DX[0][t4 + 48]) : "v4", "memory");
              asm volatile("vle32.v v5, (%0)" :  : "r"(&DY[0][t4 + 48]) : "v5", "memory");
              asm volatile("vfmv.v.f v6, %0" :  : "f"((float)(1)) : "v6", "memory");
              asm volatile("vfmv.v.f v7, %0" :  : "f"((float)(DY[0][t3])) : "v7", "memory");
              asm volatile("vmmv.m v0, v31\n\tvfsub.vv v8, v6, v7, v0.t" :  :  : "v0", "v8", "memory");
              asm volatile("vmmv.m v0, v31\n\tvfmul.vv v6, v5, v8, v0.t" :  :  : "v0", "v6", "memory");
              asm volatile("vmmv.m v0, v31\n\tvfadd.vv v8, v4, v6, v0.t" :  :  : "v0", "v8", "memory");
              asm volatile("vmmv.m v0, v30\n\tvfmul.vv v6, v5, v7, v0.t" :  :  : "v0", "v6", "memory");
              asm volatile("vmmv.m v0, v30\n\tvfsub.vv v5, v4, v6, v0.t" :  :  : "v0", "v5", "memory");
              asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v4, v5, v8, v0" :  :  : "v0", "v4", "memory");
              asm volatile("vid.v v5\n\tvadd.vx v5, v5, %0\n\tvfcvt.f.x.v v5, v5" :  : "r"((long)(t4)) : "v5", "memory");
              asm volatile("vfmv.v.f v6, %0" :  : "f"((float)(64)) : "v6", "memory");
              asm volatile("vfadd.vv v7, v5, v6" :  :  : "v7", "memory");
              asm volatile("vfmv.v.f v5, %0" :  : "f"((float)(t3)) : "v5", "memory");
              asm volatile("vmfeq.vv v31, v7, v5" :  :  : "v31", "memory");
              asm volatile("vmnand.mm v30, v31, v31" :  :  : "v30", "memory");
              asm volatile("vle32.v v5, (%0)" :  : "r"(&DX[0][t4 + 64]) : "v5", "memory");
              asm volatile("vle32.v v6, (%0)" :  : "r"(&DY[0][t4 + 64]) : "v6", "memory");
              asm volatile("vfmv.v.f v7, %0" :  : "f"((float)(1)) : "v7", "memory");
              asm volatile("vfmv.v.f v8, %0" :  : "f"((float)(DY[0][t3])) : "v8", "memory");
              asm volatile("vmmv.m v0, v31\n\tvfsub.vv v9, v7, v8, v0.t" :  :  : "v0", "v9", "memory");
              asm volatile("vmmv.m v0, v31\n\tvfmul.vv v7, v6, v9, v0.t" :  :  : "v0", "v7", "memory");
              asm volatile("vmmv.m v0, v31\n\tvfadd.vv v9, v5, v7, v0.t" :  :  : "v0", "v9", "memory");
              asm volatile("vmmv.m v0, v30\n\tvfmul.vv v7, v6, v8, v0.t" :  :  : "v0", "v7", "memory");
              asm volatile("vmmv.m v0, v30\n\tvfsub.vv v6, v5, v7, v0.t" :  :  : "v0", "v6", "memory");
              asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v5, v6, v9, v0" :  :  : "v0", "v5", "memory");
              asm volatile("vid.v v6\n\tvadd.vx v6, v6, %0\n\tvfcvt.f.x.v v6, v6" :  : "r"((long)(t4)) : "v6", "memory");
              asm volatile("vfmv.v.f v7, %0" :  : "f"((float)(80)) : "v7", "memory");
              asm volatile("vfadd.vv v8, v6, v7" :  :  : "v8", "memory");
              asm volatile("vfmv.v.f v6, %0" :  : "f"((float)(t3)) : "v6", "memory");
              asm volatile("vmfeq.vv v31, v8, v6" :  :  : "v31", "memory");
              asm volatile("vmnand.mm v30, v31, v31" :  :  : "v30", "memory");
              asm volatile("vle32.v v6, (%0)" :  : "r"(&DX[0][t4 + 80]) : "v6", "memory");
              asm volatile("vle32.v v7, (%0)" :  : "r"(&DY[0][t4 + 80]) : "v7", "memory");
              asm volatile("vfmv.v.f v8, %0" :  : "f"((float)(1)) : "v8", "memory");
              asm volatile("vfmv.v.f v9, %0" :  : "f"((float)(DY[0][t3])) : "v9", "memory");
              asm volatile("vmmv.m v0, v31\n\tvfsub.vv v10, v8, v9, v0.t" :  :  : "v0", "v10", "memory");
              asm volatile("vmmv.m v0, v31\n\tvfmul.vv v8, v7, v10, v0.t" :  :  : "v0", "v8", "memory");
              asm volatile("vmmv.m v0, v31\n\tvfadd.vv v10, v6, v8, v0.t" :  :  : "v0", "v10", "memory");
              asm volatile("vmmv.m v0, v30\n\tvfmul.vv v8, v7, v9, v0.t" :  :  : "v0", "v8", "memory");
              asm volatile("vmmv.m v0, v30\n\tvfsub.vv v7, v6, v8, v0.t" :  :  : "v0", "v7", "memory");
              asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v6, v7, v10, v0" :  :  : "v0", "v6", "memory");
              asm volatile("vse32.v v1, (%0)" :  : "r"(&DX[0][t4]) : "memory");
              asm volatile("vse32.v v2, (%0)" :  : "r"(&DX[0][t4 + 16]) : "memory");
              asm volatile("vse32.v v3, (%0)" :  : "r"(&DX[0][t4 + 32]) : "memory");
              asm volatile("vse32.v v4, (%0)" :  : "r"(&DX[0][t4 + 48]) : "memory");
              asm volatile("vse32.v v5, (%0)" :  : "r"(&DX[0][t4 + 64]) : "memory");
              asm volatile("vse32.v v6, (%0)" :  : "r"(&DX[0][t4 + 80]) : "memory");
            }
          }

        }
        {
          size_t rv_vl1 = 4;
          asm volatile("vsetivli zero, 4, e32, m1, ta, ma" :  :  : "memory");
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
        t4 += 4;
      }
    }

  }
  {
    {
      t2 = 0;
      {
        if ((t2 + 95) <= 99)
          asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
        for (; (t2 + 95) <= 99; t2 += 96)
        {
          size_t rv_vl110 = 16;
          {
            asm volatile("vle32.v v1, (%0)" :  : "r"(&DX[0][t2]) : "v1", "memory");
            asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(100)) : "v2", "memory");
            asm volatile("vfdiv.vv v3, v1, v2" :  :  : "v3", "memory");
            asm volatile("vle32.v v1, (%0)" :  : "r"(&DX[0][t2 + 16]) : "v1", "memory");
            asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(100)) : "v2", "memory");
            asm volatile("vfdiv.vv v4, v1, v2" :  :  : "v4", "memory");
            asm volatile("vle32.v v1, (%0)" :  : "r"(&DX[0][t2 + 32]) : "v1", "memory");
            asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(100)) : "v2", "memory");
            asm volatile("vfdiv.vv v5, v1, v2" :  :  : "v5", "memory");
            asm volatile("vle32.v v1, (%0)" :  : "r"(&DX[0][t2 + 48]) : "v1", "memory");
            asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(100)) : "v2", "memory");
            asm volatile("vfdiv.vv v6, v1, v2" :  :  : "v6", "memory");
            asm volatile("vle32.v v1, (%0)" :  : "r"(&DX[0][t2 + 64]) : "v1", "memory");
            asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(100)) : "v2", "memory");
            asm volatile("vfdiv.vv v7, v1, v2" :  :  : "v7", "memory");
            asm volatile("vle32.v v1, (%0)" :  : "r"(&DX[0][t2 + 80]) : "v1", "memory");
            asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(100)) : "v2", "memory");
            asm volatile("vfdiv.vv v8, v1, v2" :  :  : "v8", "memory");
            asm volatile("vse32.v v3, (%0)" :  : "r"(&DX[0][t2]) : "memory");
            asm volatile("vse32.v v4, (%0)" :  : "r"(&DX[0][t2 + 16]) : "memory");
            asm volatile("vse32.v v5, (%0)" :  : "r"(&DX[0][t2 + 32]) : "memory");
            asm volatile("vse32.v v6, (%0)" :  : "r"(&DX[0][t2 + 48]) : "memory");
            asm volatile("vse32.v v7, (%0)" :  : "r"(&DX[0][t2 + 64]) : "memory");
            asm volatile("vse32.v v8, (%0)" :  : "r"(&DX[0][t2 + 80]) : "memory");
          }
        }

      }
      {
        size_t rv_vl110 = 4;
        asm volatile("vsetivli zero, 4, e32, m1, ta, ma" :  :  : "memory");
        {
          asm volatile("vle32.v v1, (%0)" :  : "r"(&DX[0][t2]) : "v1", "memory");
          asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(100)) : "v2", "memory");
          asm volatile("vfdiv.vv v3, v1, v2" :  :  : "v3", "memory");
          asm volatile("vse32.v v3, (%0)" :  : "r"(&DX[0][t2]) : "memory");
        }
      }
      t2 += 4;
    }
  }
}


