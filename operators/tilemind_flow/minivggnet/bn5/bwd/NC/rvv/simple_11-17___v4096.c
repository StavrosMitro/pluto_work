#include <math.h>
#include <stddef.h>
#include <stdint.h>
#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
#define floord(n,d) (((n)<0)?-((-(n)+(d)-1)/(d)):(n)/(d))
#define ceild(n,d) (((n)<0)?-((-(n))/(d)):((n)+(d)-1)/(d))
float I[32][1][1][512];
float Y[32][1][1][512];
float Xnorm[32][1][1][512];
float DY[32][1][1][512];
float DX[32][1][1][512];
float DXnorm[32][1][1][512];
float bn_gamma[512];
float bn_beta[512];
float bn_mean[512];
float bn_var[512];
float running_mean[512];
float running_var[512];
float bn_sum[512];
float bn_sqsum[512];
float invstd[512];
float DG[512];
float DB[512];
float S1[512];
float S2[512];
void kernel(void)
{
  int l0;
  int lbv;
  int s1;
  int s2;
  int s3;
  int s4;
  int t1;
  int t2;
  int t3;
  int t4;
  int t5;
  int t6;
  int t7;
  int t8;
  int u0;
  int ubv;
  {
    t5 = 0;
    {
      if ((t5 + 127) <= 511)
        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :  : "r"((size_t)128) : "memory");
      for (; (t5 + 127) <= 511; t5 += 128)
      {
        size_t rv_vl1 = 128;
        {
          asm volatile("vle32.v v1, (%0)" :  : "r"(&DY[0][0][0][t5]) : "v1", "memory");
          asm volatile("vle32.v v2, (%0)" :  : "r"(&bn_gamma[t5]) : "v2", "memory");
          asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
          asm volatile("vse32.v v3, (%0)" :  : "r"(&DXnorm[0][0][0][t5]) : "memory");
        }
      }

    }
  }
  {
    t5 = 0;
    {
      if ((t5 + 127) <= 511)
        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :  : "r"((size_t)128) : "memory");
      for (; (t5 + 127) <= 511; t5 += 128)
      {
        size_t rv_vl5 = 128;
        {
          asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(0.0f)) : "v1", "memory");
          asm volatile("vse32.v v1, (%0)" :  : "r"(&DB[t5]) : "memory");
        }
      }

    }
  }
  {
    t5 = 0;
    {
      if ((t5 + 127) <= 511)
        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :  : "r"((size_t)128) : "memory");
      for (; (t5 + 127) <= 511; t5 += 128)
      {
        size_t rv_vl7 = 128;
        {
          asm volatile("vle32.v v1, (%0)" :  : "r"(&DY[0][0][0][t5]) : "v1", "memory");
          asm volatile("vle32.v v2, (%0)" :  : "r"(&DB[t5]) : "v2", "memory");
          asm volatile("vfadd.vv v3, v2, v1" :  :  : "v3", "memory");
          asm volatile("vse32.v v3, (%0)" :  : "r"(&DB[t5]) : "memory");
        }
      }

    }
  }
  {
    t5 = 0;
    {
      if ((t5 + 127) <= 511)
        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :  : "r"((size_t)128) : "memory");
      for (; (t5 + 127) <= 511; t5 += 128)
      {
        size_t rv_vl11 = 128;
        {
          asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(0.0f)) : "v1", "memory");
          asm volatile("vse32.v v1, (%0)" :  : "r"(&DG[t5]) : "memory");
        }
      }

    }
  }
  {
    t5 = 0;
    {
      if ((t5 + 127) <= 511)
        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :  : "r"((size_t)128) : "memory");
      for (; (t5 + 127) <= 511; t5 += 128)
      {
        size_t rv_vl13 = 128;
        {
          asm volatile("vle32.v v1, (%0)" :  : "r"(&Xnorm[0][0][0][t5]) : "v1", "memory");
          asm volatile("vle32.v v2, (%0)" :  : "r"(&DY[0][0][0][t5]) : "v2", "memory");
          asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
          asm volatile("vle32.v v1, (%0)" :  : "r"(&DG[t5]) : "v1", "memory");
          asm volatile("vfadd.vv v2, v1, v3" :  :  : "v2", "memory");
          asm volatile("vse32.v v2, (%0)" :  : "r"(&DG[t5]) : "memory");
        }
      }

    }
  }
  {
    t5 = 0;
    {
      if ((t5 + 127) <= 511)
        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :  : "r"((size_t)128) : "memory");
      for (; (t5 + 127) <= 511; t5 += 128)
      {
        size_t rv_vl19 = 128;
        {
          asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(0.0f)) : "v1", "memory");
          asm volatile("vse32.v v1, (%0)" :  : "r"(&S2[t5]) : "memory");
        }
      }

    }
  }
  {
    t5 = 0;
    {
      if ((t5 + 127) <= 511)
        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :  : "r"((size_t)128) : "memory");
      for (; (t5 + 127) <= 511; t5 += 128)
      {
        size_t rv_vl21 = 128;
        {
          asm volatile("vle32.v v1, (%0)" :  : "r"(&DXnorm[0][0][0][t5]) : "v1", "memory");
          asm volatile("vle32.v v2, (%0)" :  : "r"(&Xnorm[0][0][0][t5]) : "v2", "memory");
          asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
          asm volatile("vle32.v v1, (%0)" :  : "r"(&S2[t5]) : "v1", "memory");
          asm volatile("vfadd.vv v2, v1, v3" :  :  : "v2", "memory");
          asm volatile("vse32.v v2, (%0)" :  : "r"(&S2[t5]) : "memory");
        }
      }

    }
  }
  {
    t5 = 0;
    {
      if ((t5 + 127) <= 511)
        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :  : "r"((size_t)128) : "memory");
      for (; (t5 + 127) <= 511; t5 += 128)
      {
        size_t rv_vl27 = 128;
        {
          asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(0.0f)) : "v1", "memory");
          asm volatile("vse32.v v1, (%0)" :  : "r"(&S1[t5]) : "memory");
        }
      }

    }
  }
  {
    t5 = 0;
    {
      if ((t5 + 127) <= 511)
        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :  : "r"((size_t)128) : "memory");
      for (; (t5 + 127) <= 511; t5 += 128)
      {
        size_t rv_vl29 = 128;
        {
          asm volatile("vle32.v v1, (%0)" :  : "r"(&DXnorm[0][0][0][t5]) : "v1", "memory");
          asm volatile("vle32.v v2, (%0)" :  : "r"(&S1[t5]) : "v2", "memory");
          asm volatile("vfadd.vv v3, v2, v1" :  :  : "v3", "memory");
          asm volatile("vse32.v v3, (%0)" :  : "r"(&S1[t5]) : "memory");
        }
      }

    }
  }
  {
    t5 = 0;
    if (t5 <= 511)
      asm volatile("vsetivli zero, 30, e32, m1, ta, ma" :  :  : "memory");
    for (; t5 <= 511; t5++)
    {
      {
        asm volatile("vfmv.s.f v31, %0" :  : "f"(DB[t5]) : "v31", "memory");
        asm volatile("vfmv.s.f v30, %0" :  : "f"(DG[t5]) : "v30", "memory");
        asm volatile("vfmv.s.f v29, %0" :  : "f"(S2[t5]) : "v29", "memory");
        asm volatile("vfmv.s.f v28, %0" :  : "f"(S1[t5]) : "v28", "memory");
        {
          t7 = 1;
          {
            size_t rv_vl33 = 30;
            {
              asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&DY[t7][0][0][t5]), "r"((ptrdiff_t)(2048)) : "v1", "memory");
              asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(bn_gamma[t5])) : "v2", "memory");
              asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
              asm volatile("vfredosum.vs v31, v1, v31" :  :  : "v31", "memory");
              asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&Xnorm[t7][0][0][t5]), "r"((ptrdiff_t)(2048)) : "v2", "memory");
              asm volatile("vfmul.vv v4, v2, v1" :  :  : "v4", "memory");
              asm volatile("vfredosum.vs v30, v4, v30" :  :  : "v30", "memory");
              asm volatile("vfmul.vv v1, v3, v2" :  :  : "v1", "memory");
              asm volatile("vfredosum.vs v29, v1, v29" :  :  : "v29", "memory");
              asm volatile("vfredosum.vs v28, v3, v28" :  :  : "v28", "memory");
              asm volatile("vsse32.v v3, (%0), %1" :  : "r"(&DXnorm[t7][0][0][t5]), "r"((ptrdiff_t)(2048)) : "memory");
            }
          }
          t7 += 30;
        }
        asm volatile("vfmv.f.s %0, v31" : "=f"(DB[t5]) :  : "memory");
        asm volatile("vfmv.f.s %0, v30" : "=f"(DG[t5]) :  : "memory");
        asm volatile("vfmv.f.s %0, v29" : "=f"(S2[t5]) :  : "memory");
        asm volatile("vfmv.f.s %0, v28" : "=f"(S1[t5]) :  : "memory");
      }
    }

  }
  for (t5 = 0; t5 <= 511; t5++)
  {
    invstd[t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
  }

  {
    t5 = 0;
    {
      if ((t5 + 127) <= 511)
        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :  : "r"((size_t)128) : "memory");
      for (; (t5 + 127) <= 511; t5 += 128)
      {
        size_t rv_vl40 = 128;
        {
          asm volatile("vle32.v v1, (%0)" :  : "r"(&DY[31][0][0][t5]) : "v1", "memory");
          asm volatile("vle32.v v2, (%0)" :  : "r"(&bn_gamma[t5]) : "v2", "memory");
          asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
          asm volatile("vse32.v v3, (%0)" :  : "r"(&DXnorm[31][0][0][t5]) : "memory");
        }
      }

    }
  }
  {
    t5 = 0;
    {
      if ((t5 + 127) <= 511)
        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :  : "r"((size_t)128) : "memory");
      for (; (t5 + 127) <= 511; t5 += 128)
      {
        size_t rv_vl44 = 128;
        {
          asm volatile("vle32.v v1, (%0)" :  : "r"(&DY[31][0][0][t5]) : "v1", "memory");
          asm volatile("vle32.v v2, (%0)" :  : "r"(&DB[t5]) : "v2", "memory");
          asm volatile("vfadd.vv v3, v2, v1" :  :  : "v3", "memory");
          asm volatile("vse32.v v3, (%0)" :  : "r"(&DB[t5]) : "memory");
        }
      }

    }
  }
  {
    t5 = 0;
    {
      if ((t5 + 127) <= 511)
        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :  : "r"((size_t)128) : "memory");
      for (; (t5 + 127) <= 511; t5 += 128)
      {
        size_t rv_vl48 = 128;
        {
          asm volatile("vle32.v v1, (%0)" :  : "r"(&Xnorm[31][0][0][t5]) : "v1", "memory");
          asm volatile("vle32.v v2, (%0)" :  : "r"(&DY[31][0][0][t5]) : "v2", "memory");
          asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
          asm volatile("vle32.v v1, (%0)" :  : "r"(&DG[t5]) : "v1", "memory");
          asm volatile("vfadd.vv v2, v1, v3" :  :  : "v2", "memory");
          asm volatile("vse32.v v2, (%0)" :  : "r"(&DG[t5]) : "memory");
        }
      }

    }
  }
  {
    t5 = 0;
    {
      if ((t5 + 127) <= 511)
        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :  : "r"((size_t)128) : "memory");
      for (; (t5 + 127) <= 511; t5 += 128)
      {
        size_t rv_vl54 = 128;
        {
          asm volatile("vle32.v v1, (%0)" :  : "r"(&DXnorm[31][0][0][t5]) : "v1", "memory");
          asm volatile("vle32.v v2, (%0)" :  : "r"(&Xnorm[31][0][0][t5]) : "v2", "memory");
          asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
          asm volatile("vle32.v v1, (%0)" :  : "r"(&S2[t5]) : "v1", "memory");
          asm volatile("vfadd.vv v2, v1, v3" :  :  : "v2", "memory");
          asm volatile("vse32.v v2, (%0)" :  : "r"(&S2[t5]) : "memory");
        }
      }

    }
  }
  {
    t5 = 0;
    {
      if ((t5 + 127) <= 511)
        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :  : "r"((size_t)128) : "memory");
      for (; (t5 + 127) <= 511; t5 += 128)
      {
        size_t rv_vl60 = 128;
        {
          asm volatile("vle32.v v1, (%0)" :  : "r"(&DXnorm[31][0][0][t5]) : "v1", "memory");
          asm volatile("vle32.v v2, (%0)" :  : "r"(&S1[t5]) : "v2", "memory");
          asm volatile("vfadd.vv v3, v2, v1" :  :  : "v3", "memory");
          asm volatile("vse32.v v3, (%0)" :  : "r"(&S1[t5]) : "memory");
        }
      }

    }
  }
  {
    t5 = 0;
    if (t5 <= 511)
      asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :  : "r"((size_t)32) : "memory");
    for (; t5 <= 511; t5++)
    {
      {
        t7 = 31;
        {
          size_t rv_vl64 = 32;
          {
            asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(invstd[t5])) : "v1", "memory");
            asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&DXnorm[(-31) + t7][0][0][t5]), "r"((ptrdiff_t)(2048)) : "v2", "memory");
            asm volatile("vfmv.v.f v3, %0" :  : "f"((float)(S1[t5])) : "v3", "memory");
            asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&Xnorm[(-31) + t7][0][0][t5]), "r"((ptrdiff_t)(2048)) : "v4", "memory");
            asm volatile("vfmv.v.f v5, %0" :  : "f"((float)(S2[t5])) : "v5", "memory");
            asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
            asm volatile("vfadd.vv v4, v3, v6" :  :  : "v4", "memory");
            asm volatile("vfmv.v.f v3, %0" :  : "f"((float)((float) 32)) : "v3", "memory");
            asm volatile("vfdiv.vv v5, v4, v3" :  :  : "v5", "memory");
            asm volatile("vfsub.vv v3, v2, v5" :  :  : "v3", "memory");
            asm volatile("vfmul.vv v2, v1, v3" :  :  : "v2", "memory");
            asm volatile("vsse32.v v2, (%0), %1" :  : "r"(&DX[(-31) + t7][0][0][t5]), "r"((ptrdiff_t)(2048)) : "memory");
          }
        }
        t7 += 32;
      }
    }

  }
}


