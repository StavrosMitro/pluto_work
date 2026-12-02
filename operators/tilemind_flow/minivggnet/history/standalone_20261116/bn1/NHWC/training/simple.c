#include <math.h>
#include <stddef.h>
#include <stdint.h>
#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
#define floord(n,d) (((n)<0)?-((-(n)+(d)-1)/(d)):(n)/(d))
#define ceild(n,d) (((n)<0)?-((-(n))/(d)):((n)+(d)-1)/(d))
float I[32][32][32][32];
float Y[32][32][32][32];
float Xnorm[32][32][32][32];
float DY[32][32][32][32];
float DX[32][32][32][32];
float DXnorm[32][32][32][32];
float bn_gamma[32];
float bn_beta[32];
float bn_mean[32];
float bn_var[32];
float running_mean[32];
float running_var[32];
float bn_sum[32];
float bn_sqsum[32];
float invstd[32];
float DG[32];
float DB[32];
float S1[32];
float S2[32];
void kernel(void)
{
  int s1;
  int s2;
  int s3;
  int s4;
  int s5;
  int s6;
  int s7;
  int s8;
  register int l0;
  register int u0;
  int t1;
  int t2;
  int t3;
  int t4;
  int t5;
  int t6;
  int t7;
  int t8;
  int t9;
  int t10;
  int t11;
  int t12;
  register int lbv;
  register int ubv;
  for (t2 = 0; t2 <= 7; t2++)
  {
    {
      t5 = 4 * t2;
      size_t rv_vl1 = 4;
      asm volatile("vsetivli zero, 4, e32, m1, ta, ma" :  :  : "memory");
      {
        asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(0.0f)) : "v1", "memory");
        asm volatile("vse32.v v1, (%0)" :  : "r"(&bn_sqsum[t5]) : "memory");
      }
      t5 += 4;
    }
    {
      t5 = 4 * t2;
      size_t rv_vl3 = 4;
      {
        asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(0.0f)) : "v1", "memory");
        asm volatile("vse32.v v1, (%0)" :  : "r"(&bn_sum[t5]) : "memory");
      }
      t5 += 4;
    }
    for (t5 = 4 * t2; t5 <= ((4 * t2) + 3); t5++)
    {
      {
        asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
        asm volatile("vfmv.s.f v31, %0" :  : "f"(bn_sum[t5]) : "v31", "memory");
        for (t7 = 0; t7 <= 31; t7++)
        {
          for (t9 = 0; t9 <= 31; t9++)
          {
            {
              t11 = 0;
              {
                if ((t11 + 15) <= 31)
                  asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
                for (; (t11 + 15) <= 31; t11 += 16)
                {
                  size_t rv_vl5 = 16;
                  {
                    asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[t7][t9][t11][t5]), "r"((ptrdiff_t)(128)) : "v1", "memory");
                    asm volatile("vfredosum.vs v31, v1, v31" :  :  : "v31", "memory");
                  }
                }

              }
              if (t11 <= 31)
              {
                size_t rv_vl5;
                asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl5) : "r"((size_t)((((31)-t11)/1+1))) : "memory");
                {
                  asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[t7][t9][t11][t5]), "r"((ptrdiff_t)(128)) : "v1", "memory");
                  asm volatile("vfredosum.vs v31, v1, v31" :  :  : "v31", "memory");
                }
                t11 += ((int) rv_vl5) * 1;
              }
            }
          }

        }

        asm volatile("vfmv.f.s %0, v31" : "=f"(bn_sum[t5]) :  : "memory");
      }
    }

    {
      t5 = 4 * t2;
      size_t rv_vl7 = 4;
      asm volatile("vsetivli zero, 4, e32, m1, ta, ma" :  :  : "memory");
      {
        asm volatile("vle32.v v1, (%0)" :  : "r"(&bn_sum[t5]) : "v1", "memory");
        asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(1.0f / 32768)) : "v2", "memory");
        asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
        asm volatile("vse32.v v3, (%0)" :  : "r"(&bn_mean[t5]) : "memory");
      }
      t5 += 4;
    }
    {
      t5 = 4 * t2;
      size_t rv_vl11 = 4;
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
      t5 += 4;
    }
    for (t5 = 4 * t2; t5 <= ((4 * t2) + 3); t5++)
    {
      {
        asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
        asm volatile("vfmv.s.f v31, %0" :  : "f"(bn_sqsum[t5]) : "v31", "memory");
        for (t7 = 0; t7 <= 31; t7++)
        {
          for (t9 = 0; t9 <= 31; t9++)
          {
            {
              t11 = 0;
              {
                if ((t11 + 15) <= 31)
                  asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
                for (; (t11 + 15) <= 31; t11 += 16)
                {
                  size_t rv_vl19 = 16;
                  {
                    asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[t7][t9][t11][t5]), "r"((ptrdiff_t)(128)) : "v1", "memory");
                    asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(bn_mean[t5])) : "v2", "memory");
                    asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
                    asm volatile("vfmul.vv v1, v3, v3" :  :  : "v1", "memory");
                    asm volatile("vfredosum.vs v31, v1, v31" :  :  : "v31", "memory");
                  }
                }

              }
              if (t11 <= 31)
              {
                size_t rv_vl19;
                asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl19) : "r"((size_t)((((31)-t11)/1+1))) : "memory");
                {
                  asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[t7][t9][t11][t5]), "r"((ptrdiff_t)(128)) : "v1", "memory");
                  asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(bn_mean[t5])) : "v2", "memory");
                  asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
                  asm volatile("vfmul.vv v1, v3, v3" :  :  : "v1", "memory");
                  asm volatile("vfredosum.vs v31, v1, v31" :  :  : "v31", "memory");
                }
                t11 += ((int) rv_vl19) * 1;
              }
            }
          }

        }

        asm volatile("vfmv.f.s %0, v31" : "=f"(bn_sqsum[t5]) :  : "memory");
      }
    }

    {
      t5 = 4 * t2;
      size_t rv_vl24 = 4;
      asm volatile("vsetivli zero, 4, e32, m1, ta, ma" :  :  : "memory");
      {
        asm volatile("vle32.v v1, (%0)" :  : "r"(&bn_sqsum[t5]) : "v1", "memory");
        asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(1.0f / 32768)) : "v2", "memory");
        asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
        asm volatile("vse32.v v3, (%0)" :  : "r"(&bn_var[t5]) : "memory");
      }
      t5 += 4;
    }
    for (t5 = 4 * t2; t5 <= ((4 * t2) + 3); t5++)
    {
      invstd[t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
    }

    for (t5 = 4 * t2; t5 <= ((4 * t2) + 3); t5++)
    {
      for (t7 = 0; t7 <= 31; t7++)
      {
        for (t9 = 0; t9 <= 31; t9++)
        {
          {
            t11 = 0;
            {
              if ((t11 + 15) <= 31)
                asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
              for (; (t11 + 15) <= 31; t11 += 16)
              {
                size_t rv_vl28 = 16;
                {
                  asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[t7][t9][t11][t5]), "r"((ptrdiff_t)(128)) : "v1", "memory");
                  asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(bn_mean[t5])) : "v2", "memory");
                  asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
                  asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(invstd[t5])) : "v1", "memory");
                  asm volatile("vfmul.vv v2, v3, v1" :  :  : "v2", "memory");
                  asm volatile("vsse32.v v2, (%0), %1" :  : "r"(&Xnorm[t7][t9][t11][t5]), "r"((ptrdiff_t)(128)) : "memory");
                  asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_gamma[t5])) : "v1", "memory");
                  asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
                  asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_beta[t5])) : "v1", "memory");
                  asm volatile("vfadd.vv v2, v3, v1" :  :  : "v2", "memory");
                  asm volatile("vsse32.v v2, (%0), %1" :  : "r"(&Y[t7][t9][t11][t5]), "r"((ptrdiff_t)(128)) : "memory");
                }
              }

            }
            if (t11 <= 31)
            {
              size_t rv_vl28;
              asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl28) : "r"((size_t)((((31)-t11)/1+1))) : "memory");
              {
                asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[t7][t9][t11][t5]), "r"((ptrdiff_t)(128)) : "v1", "memory");
                asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(bn_mean[t5])) : "v2", "memory");
                asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
                asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(invstd[t5])) : "v1", "memory");
                asm volatile("vfmul.vv v2, v3, v1" :  :  : "v2", "memory");
                asm volatile("vsse32.v v2, (%0), %1" :  : "r"(&Xnorm[t7][t9][t11][t5]), "r"((ptrdiff_t)(128)) : "memory");
                asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_gamma[t5])) : "v1", "memory");
                asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
                asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_beta[t5])) : "v1", "memory");
                asm volatile("vfadd.vv v2, v3, v1" :  :  : "v2", "memory");
                asm volatile("vsse32.v v2, (%0), %1" :  : "r"(&Y[t7][t9][t11][t5]), "r"((ptrdiff_t)(128)) : "memory");
              }
              t11 += ((int) rv_vl28) * 1;
            }
          }
        }

      }

    }

    {
      t5 = 4 * t2;
      size_t rv_vl38 = 4;
      asm volatile("vsetivli zero, 4, e32, m1, ta, ma" :  :  : "memory");
      {
        asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(1.0f - 0.1f)) : "v1", "memory");
        asm volatile("vle32.v v2, (%0)" :  : "r"(&running_var[t5]) : "v2", "memory");
        asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
        asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(0.1f)) : "v1", "memory");
        asm volatile("vle32.v v2, (%0)" :  : "r"(&bn_var[t5]) : "v2", "memory");
        asm volatile("vfmv.v.f v4, %0" :  : "f"((float)(((float) 32768) / (((float) 32768) - 1.0f))) : "v4", "memory");
        asm volatile("vfmul.vv v5, v2, v4" :  :  : "v5", "memory");
        asm volatile("vfmul.vv v2, v1, v5" :  :  : "v2", "memory");
        asm volatile("vfadd.vv v1, v3, v2" :  :  : "v1", "memory");
        asm volatile("vse32.v v1, (%0)" :  : "r"(&running_var[t5]) : "memory");
      }
      t5 += 4;
    }
  }

}


