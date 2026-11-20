#include <math.h>
#include <stddef.h>
#include <stdint.h>
#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
#define floord(n,d) (((n)<0)?-((-(n)+(d)-1)/(d)):(n)/(d))
#define ceild(n,d) (((n)<0)?-((-(n))/(d)):((n)+(d)-1)/(d))
float I[32][100];
float Y[32][100];
float E[32][100];
float DY[32][100];
float DX[32][100];
float maximum[32];
float total[32];
float dot[32];
float loss[32];
int labels[32];
void kernel(void)
{
  int t1;
  int t2;
  int t3;
  int t4;
  int t5;
  int t6;
  register int lbv;
  register int ubv;
  {
    t4 = 0;
    {
      if ((t4 + 15) <= 31)
        asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
      for (; (t4 + 15) <= 31; t4 += 16)
      {
        size_t rv_vl1 = 16;
        {
          asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[t4][0]), "r"((ptrdiff_t)(400)) : "v1", "memory");
          asm volatile("vse32.v v1, (%0)" :  : "r"(&maximum[t4]) : "memory");
        }
      }

    }
    if (t4 <= 31)
    {
      size_t rv_vl1;
      asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl1) : "r"((size_t)((((31)-t4)/1+1))) : "memory");
      {
        asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[t4][0]), "r"((ptrdiff_t)(400)) : "v1", "memory");
        asm volatile("vse32.v v1, (%0)" :  : "r"(&maximum[t4]) : "memory");
      }
      t4 += ((int) rv_vl1) * 1;
    }
  }
  for (t4 = 0; t4 <= 31; t4++)
  {
    {
      asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
      asm volatile("vfmv.s.f v31, %0" :  : "f"(maximum[t4]) : "v31", "memory");
      {
        t6 = 1;
        {
          for (; (t6 + 15) <= 99; t6 += 16)
          {
            size_t rv_vl3 = 16;
            {
              asm volatile("vle32.v v1, (%0)" :  : "r"(&I[t4][t6]) : "v1", "memory");
              asm volatile("vfredmax.vs v31, v1, v31" :  :  : "v31", "memory");
            }
          }

        }
        if (t6 <= 99)
        {
          size_t rv_vl3;
          asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl3) : "r"((size_t)((((99)-t6)/1+1))) : "memory");
          {
            asm volatile("vle32.v v1, (%0)" :  : "r"(&I[t4][t6]) : "v1", "memory");
            asm volatile("vfredmax.vs v31, v1, v31" :  :  : "v31", "memory");
          }
          t6 += ((int) rv_vl3) * 1;
        }
      }
      asm volatile("vfmv.f.s %0, v31" : "=f"(maximum[t4]) :  : "memory");
    }
  }

  for (t4 = 0; t4 <= 31; t4++)
  {
    {
      t6 = 0;
      {
        if ((t6 + 15) <= 99)
          asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
        for (; (t6 + 15) <= 99; t6 += 16)
        {
          size_t rv_vl5 = 16;
          {
            asm volatile("vle32.v v1, (%0)" :  : "r"(&I[t4][t6]) : "v1", "memory");
            asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(maximum[t4])) : "v2", "memory");
            asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
            asm volatile("vfmin.vf v2, v3, %0\n\tvfmax.vf v2, v2, %1\n\tvfmul.vf v4, v2, %2\n\tvfadd.vf v4, v4, %3\n\tvfcvt.rtz.x.f.v v8, v4\n\tvfcvt.f.x.v v5, v8\n\tvmflt.vv v0, v4, v5\n\tvfsub.vf v6, v5, %4\n\tvmerge.vvm v4, v5, v6, v0\n\tvfmul.vf v5, v4, %5\n\tvfsub.vv v2, v2, v5\n\tvfmul.vf v5, v4, %6\n\tvfsub.vv v2, v2, v5\n\tvfmul.vv v6, v2, v2\n\tvfmv.v.f v7, %7\n\tvfmul.vv v7, v7, v2\n\tvfadd.vf v7, v7, %8\n\tvfmul.vv v7, v7, v2\n\tvfadd.vf v7, v7, %9\n\tvfmul.vv v7, v7, v2\n\tvfadd.vf v7, v7, %10\n\tvfmul.vv v7, v7, v2\n\tvfadd.vf v7, v7, %11\n\tvfmul.vv v7, v7, v2\n\tvfadd.vf v7, v7, %12\n\tvfmul.vv v7, v7, v6\n\tvfadd.vv v7, v7, v2\n\tvfadd.vf v7, v7, %4\n\tvfcvt.rtz.x.f.v v8, v4\n\tvadd.vx v8, v8, %13\n\tvsll.vi v8, v8, 23\n\tvfmul.vv v1, v7, v8" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v1", "v2", "v4", "v5", "v6", "v7", "v8", "memory");
            asm volatile("vse32.v v1, (%0)" :  : "r"(&E[t4][t6]) : "memory");
          }
        }

      }
      if (t6 <= 99)
      {
        size_t rv_vl5;
        asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl5) : "r"((size_t)((((99)-t6)/1+1))) : "memory");
        {
          asm volatile("vle32.v v1, (%0)" :  : "r"(&I[t4][t6]) : "v1", "memory");
          asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(maximum[t4])) : "v2", "memory");
          asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
          asm volatile("vfmin.vf v2, v3, %0\n\tvfmax.vf v2, v2, %1\n\tvfmul.vf v4, v2, %2\n\tvfadd.vf v4, v4, %3\n\tvfcvt.rtz.x.f.v v8, v4\n\tvfcvt.f.x.v v5, v8\n\tvmflt.vv v0, v4, v5\n\tvfsub.vf v6, v5, %4\n\tvmerge.vvm v4, v5, v6, v0\n\tvfmul.vf v5, v4, %5\n\tvfsub.vv v2, v2, v5\n\tvfmul.vf v5, v4, %6\n\tvfsub.vv v2, v2, v5\n\tvfmul.vv v6, v2, v2\n\tvfmv.v.f v7, %7\n\tvfmul.vv v7, v7, v2\n\tvfadd.vf v7, v7, %8\n\tvfmul.vv v7, v7, v2\n\tvfadd.vf v7, v7, %9\n\tvfmul.vv v7, v7, v2\n\tvfadd.vf v7, v7, %10\n\tvfmul.vv v7, v7, v2\n\tvfadd.vf v7, v7, %11\n\tvfmul.vv v7, v7, v2\n\tvfadd.vf v7, v7, %12\n\tvfmul.vv v7, v7, v6\n\tvfadd.vv v7, v7, v2\n\tvfadd.vf v7, v7, %4\n\tvfcvt.rtz.x.f.v v8, v4\n\tvadd.vx v8, v8, %13\n\tvsll.vi v8, v8, 23\n\tvfmul.vv v1, v7, v8" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v1", "v2", "v4", "v5", "v6", "v7", "v8", "memory");
          asm volatile("vse32.v v1, (%0)" :  : "r"(&E[t4][t6]) : "memory");
        }
        t6 += ((int) rv_vl5) * 1;
      }
    }
  }

  {
    t4 = 0;
    {
      if ((t4 + 15) <= 31)
        asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
      for (; (t4 + 15) <= 31; t4 += 16)
      {
        size_t rv_vl10 = 16;
        {
          asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(0.0f)) : "v1", "memory");
          asm volatile("vse32.v v1, (%0)" :  : "r"(&total[t4]) : "memory");
        }
      }

    }
    if (t4 <= 31)
    {
      size_t rv_vl10;
      asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl10) : "r"((size_t)((((31)-t4)/1+1))) : "memory");
      {
        asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(0.0f)) : "v1", "memory");
        asm volatile("vse32.v v1, (%0)" :  : "r"(&total[t4]) : "memory");
      }
      t4 += ((int) rv_vl10) * 1;
    }
  }
  for (t4 = 0; t4 <= 31; t4++)
  {
    {
      asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
      asm volatile("vfmv.s.f v31, %0" :  : "f"(total[t4]) : "v31", "memory");
      {
        t6 = 0;
        {
          for (; (t6 + 15) <= 99; t6 += 16)
          {
            size_t rv_vl12 = 16;
            {
              asm volatile("vle32.v v1, (%0)" :  : "r"(&E[t4][t6]) : "v1", "memory");
              asm volatile("vfredosum.vs v31, v1, v31" :  :  : "v31", "memory");
            }
          }

        }
        if (t6 <= 99)
        {
          size_t rv_vl12;
          asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl12) : "r"((size_t)((((99)-t6)/1+1))) : "memory");
          {
            asm volatile("vle32.v v1, (%0)" :  : "r"(&E[t4][t6]) : "v1", "memory");
            asm volatile("vfredosum.vs v31, v1, v31" :  :  : "v31", "memory");
          }
          t6 += ((int) rv_vl12) * 1;
        }
      }
      asm volatile("vfmv.f.s %0, v31" : "=f"(total[t4]) :  : "memory");
    }
  }

  for (t4 = 0; t4 <= 31; t4++)
  {
    {
      t6 = 0;
      {
        if ((t6 + 15) <= 99)
          asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
        for (; (t6 + 15) <= 99; t6 += 16)
        {
          size_t rv_vl14 = 16;
          {
            asm volatile("vle32.v v1, (%0)" :  : "r"(&E[t4][t6]) : "v1", "memory");
            asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(total[t4])) : "v2", "memory");
            asm volatile("vfdiv.vv v3, v1, v2" :  :  : "v3", "memory");
            asm volatile("vse32.v v3, (%0)" :  : "r"(&Y[t4][t6]) : "memory");
          }
        }

      }
      if (t6 <= 99)
      {
        size_t rv_vl14;
        asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl14) : "r"((size_t)((((99)-t6)/1+1))) : "memory");
        {
          asm volatile("vle32.v v1, (%0)" :  : "r"(&E[t4][t6]) : "v1", "memory");
          asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(total[t4])) : "v2", "memory");
          asm volatile("vfdiv.vv v3, v1, v2" :  :  : "v3", "memory");
          asm volatile("vse32.v v3, (%0)" :  : "r"(&Y[t4][t6]) : "memory");
        }
        t6 += ((int) rv_vl14) * 1;
      }
    }
  }

}


