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
  int s5;
  int s6;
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
          asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(0.0f)) : "v1", "memory");
          asm volatile("vse32.v v1, (%0)" :  : "r"(&bn_sqsum[t5]) : "memory");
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
        size_t rv_vl3 = 128;
        {
          asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(0.0f)) : "v1", "memory");
          asm volatile("vse32.v v1, (%0)" :  : "r"(&bn_sum[t5]) : "memory");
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
        asm volatile("vfmv.s.f v31, %0" :  : "f"(bn_sum[t5]) : "v31", "memory");
        {
          t7 = 0;
          {
            size_t rv_vl5 = 32;
            {
              asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[t7][0][0][t5]), "r"((ptrdiff_t)(2048)) : "v1", "memory");
              asm volatile("vfredosum.vs v31, v1, v31" :  :  : "v31", "memory");
            }
          }
          t7 += 32;
        }
        asm volatile("vfmv.f.s %0, v31" : "=f"(bn_sum[t5]) :  : "memory");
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
          asm volatile("vle32.v v1, (%0)" :  : "r"(&bn_sum[t5]) : "v1", "memory");
          asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(1.0f / 32)) : "v2", "memory");
          asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
          asm volatile("vse32.v v3, (%0)" :  : "r"(&bn_mean[t5]) : "memory");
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
          asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(1.0f - 0.1f)) : "v1", "memory");
          asm volatile("vle32.v v2, (%0)" :  : "r"(&running_mean[t5]) : "v2", "memory");
          asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
          asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(0.1f)) : "v1", "memory");
          asm volatile("vle32.v v2, (%0)" :  : "r"(&bn_mean[t5]) : "v2", "memory");
          asm volatile("vfmul.vv v4, v1, v2" :  :  : "v4", "memory");
          asm volatile("vfadd.vv v1, v3, v4" :  :  : "v1", "memory");
          asm volatile("vse32.v v1, (%0)" :  : "r"(&running_mean[t5]) : "memory");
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
        asm volatile("vfmv.s.f v31, %0" :  : "f"(bn_sqsum[t5]) : "v31", "memory");
        {
          t7 = 31;
          {
            size_t rv_vl19 = 32;
            {
              asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[(-31) + t7][0][0][t5]), "r"((ptrdiff_t)(2048)) : "v1", "memory");
              asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(bn_mean[t5])) : "v2", "memory");
              asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
              asm volatile("vfmul.vv v1, v3, v3" :  :  : "v1", "memory");
              asm volatile("vfredosum.vs v31, v1, v31" :  :  : "v31", "memory");
            }
          }
          t7 += 32;
        }
        asm volatile("vfmv.f.s %0, v31" : "=f"(bn_sqsum[t5]) :  : "memory");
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
        size_t rv_vl24 = 128;
        {
          asm volatile("vle32.v v1, (%0)" :  : "r"(&bn_sqsum[t5]) : "v1", "memory");
          asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(1.0f / 32)) : "v2", "memory");
          asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
          asm volatile("vse32.v v3, (%0)" :  : "r"(&bn_var[t5]) : "memory");
        }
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
        size_t rv_vl28 = 128;
        {
          asm volatile("vle32.v v1, (%0)" :  : "r"(&I[0][0][0][t5]) : "v1", "memory");
          asm volatile("vle32.v v2, (%0)" :  : "r"(&bn_mean[t5]) : "v2", "memory");
          asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
          asm volatile("vle32.v v1, (%0)" :  : "r"(&invstd[t5]) : "v1", "memory");
          asm volatile("vfmul.vv v2, v3, v1" :  :  : "v2", "memory");
          asm volatile("vse32.v v2, (%0)" :  : "r"(&Xnorm[0][0][0][t5]) : "memory");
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
        size_t rv_vl34 = 128;
        {
          asm volatile("vle32.v v1, (%0)" :  : "r"(&bn_gamma[t5]) : "v1", "memory");
          asm volatile("vle32.v v2, (%0)" :  : "r"(&Xnorm[0][0][0][t5]) : "v2", "memory");
          asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
          asm volatile("vle32.v v1, (%0)" :  : "r"(&bn_beta[t5]) : "v1", "memory");
          asm volatile("vfadd.vv v2, v3, v1" :  :  : "v2", "memory");
          asm volatile("vse32.v v2, (%0)" :  : "r"(&Y[0][0][0][t5]) : "memory");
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
        size_t rv_vl40 = 128;
        {
          asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(1.0f - 0.1f)) : "v1", "memory");
          asm volatile("vle32.v v2, (%0)" :  : "r"(&running_var[t5]) : "v2", "memory");
          asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
          asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(0.1f)) : "v1", "memory");
          asm volatile("vle32.v v2, (%0)" :  : "r"(&bn_var[t5]) : "v2", "memory");
          asm volatile("vfmv.v.f v4, %0" :  : "f"((float)(((float) 32) / (((float) 32) - 1.0f))) : "v4", "memory");
          asm volatile("vfmul.vv v5, v2, v4" :  :  : "v5", "memory");
          asm volatile("vfmul.vv v2, v1, v5" :  :  : "v2", "memory");
          asm volatile("vfadd.vv v1, v3, v2" :  :  : "v1", "memory");
          asm volatile("vse32.v v1, (%0)" :  : "r"(&running_var[t5]) : "memory");
        }
      }

    }
  }
  {
    t5 = 0;
    if (t5 <= 511)
      asm volatile("vsetivli zero, 31, e32, m1, ta, ma" :  :  : "memory");
    for (; t5 <= 511; t5++)
    {
      {
        t7 = 63;
        {
          size_t rv_vl50 = 31;
          {
            asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[(-62) + t7][0][0][t5]), "r"((ptrdiff_t)(2048)) : "v1", "memory");
            asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(bn_mean[t5])) : "v2", "memory");
            asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
            asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(invstd[t5])) : "v1", "memory");
            asm volatile("vfmul.vv v2, v3, v1" :  :  : "v2", "memory");
            asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_gamma[t5])) : "v1", "memory");
            asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
            asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_beta[t5])) : "v1", "memory");
            asm volatile("vfadd.vv v4, v3, v1" :  :  : "v4", "memory");
            asm volatile("vsse32.v v2, (%0), %1" :  : "r"(&Xnorm[(-62) + t7][0][0][t5]), "r"((ptrdiff_t)(2048)) : "memory");
            asm volatile("vsse32.v v4, (%0), %1" :  : "r"(&Y[(-62) + t7][0][0][t5]), "r"((ptrdiff_t)(2048)) : "memory");
          }
        }
        t7 += 31;
      }
    }

  }
}


