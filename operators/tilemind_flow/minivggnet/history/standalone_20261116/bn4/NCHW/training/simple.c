#include <math.h>
#include <stddef.h>
#include <stdint.h>
#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
#define floord(n,d) (((n)<0)?-((-(n)+(d)-1)/(d)):(n)/(d))
#define ceild(n,d) (((n)<0)?-((-(n))/(d)):((n)+(d)-1)/(d))
float I[32][64][16][16];
float Y[32][64][16][16];
float Xnorm[32][64][16][16];
float DY[32][64][16][16];
float DX[32][64][16][16];
float DXnorm[32][64][16][16];
float bn_gamma[64];
float bn_beta[64];
float bn_mean[64];
float bn_var[64];
float running_mean[64];
float running_var[64];
float bn_sum[64];
float bn_sqsum[64];
float invstd[64];
float DG[64];
float DB[64];
float S1[64];
float S2[64];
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
  for (t2 = 0; t2 <= 15; t2++)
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
    {
      t5 = 4 * t2;
      if (t5 <= ((4 * t2) + 3))
        asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
      for (; t5 <= ((4 * t2) + 3); t5++)
      {
        {
          asm volatile("vfmv.s.f v31, %0" :  : "f"(bn_sum[t5]) : "v31", "memory");
          {
            for (t7 = 0; t7 <= 31; t7++)
            {
              {
                for (t9 = 0; t9 <= 15; t9++)
                {
                  {
                    t11 = 0;
                    size_t rv_vl5 = 16;
                    {
                      asm volatile("vle32.v v1, (%0)" :  : "r"(&I[t7][t5][t9][t11]) : "v1", "memory");
                      asm volatile("vfredosum.vs v31, v1, v31" :  :  : "v31", "memory");
                    }
                    t11 += 16;
                  }
                }

              }
            }

          }
          asm volatile("vfmv.f.s %0, v31" : "=f"(bn_sum[t5]) :  : "memory");
        }
      }

    }
    {
      t5 = 4 * t2;
      size_t rv_vl7 = 4;
      asm volatile("vsetivli zero, 4, e32, m1, ta, ma" :  :  : "memory");
      {
        asm volatile("vle32.v v1, (%0)" :  : "r"(&bn_sum[t5]) : "v1", "memory");
        asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(1.0f / 8192)) : "v2", "memory");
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
    {
      t5 = 4 * t2;
      if (t5 <= ((4 * t2) + 3))
        asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
      for (; t5 <= ((4 * t2) + 3); t5++)
      {
        {
          asm volatile("vfmv.s.f v31, %0" :  : "f"(bn_sqsum[t5]) : "v31", "memory");
          {
            for (t7 = 31; t7 <= 62; t7++)
            {
              {
                for (t9 = 15; t9 <= 30; t9++)
                {
                  {
                    t11 = 15;
                    size_t rv_vl19 = 16;
                    {
                      asm volatile("vle32.v v1, (%0)" :  : "r"(&I[t7 - 31][t5][t9 - 15][t11 - 15]) : "v1", "memory");
                      asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(bn_mean[t5])) : "v2", "memory");
                      asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
                      asm volatile("vfmul.vv v1, v3, v3" :  :  : "v1", "memory");
                      asm volatile("vfredosum.vs v31, v1, v31" :  :  : "v31", "memory");
                    }
                    t11 += 16;
                  }
                }

              }
            }

          }
          asm volatile("vfmv.f.s %0, v31" : "=f"(bn_sqsum[t5]) :  : "memory");
        }
      }

    }
    {
      t5 = 4 * t2;
      size_t rv_vl24 = 4;
      asm volatile("vsetivli zero, 4, e32, m1, ta, ma" :  :  : "memory");
      {
        asm volatile("vle32.v v1, (%0)" :  : "r"(&bn_sqsum[t5]) : "v1", "memory");
        asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(1.0f / 8192)) : "v2", "memory");
        asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
        asm volatile("vse32.v v3, (%0)" :  : "r"(&bn_var[t5]) : "memory");
      }
      t5 += 4;
    }
    for (t5 = 4 * t2; t5 <= ((4 * t2) + 3); t5++)
    {
      invstd[t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
    }

    {
      t5 = 4 * t2;
      size_t rv_vl28 = 4;
      asm volatile("vsetivli zero, 4, e32, m1, ta, ma" :  :  : "memory");
      {
        asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[0][t5][0][0]), "r"((ptrdiff_t)(1024)) : "v1", "memory");
        asm volatile("vle32.v v2, (%0)" :  : "r"(&bn_mean[t5]) : "v2", "memory");
        asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
        asm volatile("vle32.v v1, (%0)" :  : "r"(&invstd[t5]) : "v1", "memory");
        asm volatile("vfmul.vv v2, v3, v1" :  :  : "v2", "memory");
        asm volatile("vsse32.v v2, (%0), %1" :  : "r"(&Xnorm[0][t5][0][0]), "r"((ptrdiff_t)(1024)) : "memory");
      }
      t5 += 4;
    }
    {
      t5 = 4 * t2;
      size_t rv_vl34 = 4;
      {
        asm volatile("vle32.v v1, (%0)" :  : "r"(&bn_gamma[t5]) : "v1", "memory");
        asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&Xnorm[0][t5][0][0]), "r"((ptrdiff_t)(1024)) : "v2", "memory");
        asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
        asm volatile("vle32.v v1, (%0)" :  : "r"(&bn_beta[t5]) : "v1", "memory");
        asm volatile("vfadd.vv v2, v3, v1" :  :  : "v2", "memory");
        asm volatile("vsse32.v v2, (%0), %1" :  : "r"(&Y[0][t5][0][0]), "r"((ptrdiff_t)(1024)) : "memory");
      }
      t5 += 4;
    }
    {
      t5 = 4 * t2;
      size_t rv_vl40 = 4;
      {
        asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(1.0f - 0.1f)) : "v1", "memory");
        asm volatile("vle32.v v2, (%0)" :  : "r"(&running_var[t5]) : "v2", "memory");
        asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
        asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(0.1f)) : "v1", "memory");
        asm volatile("vle32.v v2, (%0)" :  : "r"(&bn_var[t5]) : "v2", "memory");
        asm volatile("vfmv.v.f v4, %0" :  : "f"((float)(((float) 8192) / (((float) 8192) - 1.0f))) : "v4", "memory");
        asm volatile("vfmul.vv v5, v2, v4" :  :  : "v5", "memory");
        asm volatile("vfmul.vv v2, v1, v5" :  :  : "v2", "memory");
        asm volatile("vfadd.vv v1, v3, v2" :  :  : "v1", "memory");
        asm volatile("vse32.v v1, (%0)" :  : "r"(&running_var[t5]) : "memory");
      }
      t5 += 4;
    }
    for (t5 = 4 * t2; t5 <= ((4 * t2) + 3); t5++)
    {
      {
        t7 = 31;
        {
          if ((t7 + 15) <= 61)
            asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
          for (; (t7 + 15) <= 61; t7 += 16)
          {
            size_t rv_vl50 = 16;
            {
              asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[t7 - 30][t5][0][0]), "r"((ptrdiff_t)(65536)) : "v1", "memory");
              asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(bn_mean[t5])) : "v2", "memory");
              asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
              asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(invstd[t5])) : "v1", "memory");
              asm volatile("vfmul.vv v2, v3, v1" :  :  : "v2", "memory");
              asm volatile("vsse32.v v2, (%0), %1" :  : "r"(&Xnorm[t7 - 30][t5][0][0]), "r"((ptrdiff_t)(65536)) : "memory");
              asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_gamma[t5])) : "v1", "memory");
              asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
              asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_beta[t5])) : "v1", "memory");
              asm volatile("vfadd.vv v2, v3, v1" :  :  : "v2", "memory");
              asm volatile("vsse32.v v2, (%0), %1" :  : "r"(&Y[t7 - 30][t5][0][0]), "r"((ptrdiff_t)(65536)) : "memory");
            }
          }

        }
        if (t7 <= 61)
        {
          size_t rv_vl50;
          asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl50) : "r"((size_t)((((61)-t7)/1+1))) : "memory");
          {
            asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[t7 - 30][t5][0][0]), "r"((ptrdiff_t)(65536)) : "v1", "memory");
            asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(bn_mean[t5])) : "v2", "memory");
            asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
            asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(invstd[t5])) : "v1", "memory");
            asm volatile("vfmul.vv v2, v3, v1" :  :  : "v2", "memory");
            asm volatile("vsse32.v v2, (%0), %1" :  : "r"(&Xnorm[t7 - 30][t5][0][0]), "r"((ptrdiff_t)(65536)) : "memory");
            asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_gamma[t5])) : "v1", "memory");
            asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
            asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_beta[t5])) : "v1", "memory");
            asm volatile("vfadd.vv v2, v3, v1" :  :  : "v2", "memory");
            asm volatile("vsse32.v v2, (%0), %1" :  : "r"(&Y[t7 - 30][t5][0][0]), "r"((ptrdiff_t)(65536)) : "memory");
          }
          t7 += ((int) rv_vl50) * 1;
        }
      }
    }

    for (t5 = 4 * t2; t5 <= ((4 * t2) + 3); t5++)
    {
      for (t7 = 31; t7 <= 45; t7++)
      {
        {
          t9 = 30;
          {
            if ((t9 + 15) <= 61)
              asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
            for (; (t9 + 15) <= 61; t9 += 16)
            {
              size_t rv_vl60 = 16;
              {
                asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[t9 - 30][t5][0][t7 - 30]), "r"((ptrdiff_t)(65536)) : "v1", "memory");
                asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(bn_mean[t5])) : "v2", "memory");
                asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
                asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(invstd[t5])) : "v1", "memory");
                asm volatile("vfmul.vv v2, v3, v1" :  :  : "v2", "memory");
                asm volatile("vsse32.v v2, (%0), %1" :  : "r"(&Xnorm[t9 - 30][t5][0][t7 - 30]), "r"((ptrdiff_t)(65536)) : "memory");
                asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_gamma[t5])) : "v1", "memory");
                asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
                asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_beta[t5])) : "v1", "memory");
                asm volatile("vfadd.vv v2, v3, v1" :  :  : "v2", "memory");
                asm volatile("vsse32.v v2, (%0), %1" :  : "r"(&Y[t9 - 30][t5][0][t7 - 30]), "r"((ptrdiff_t)(65536)) : "memory");
              }
            }

          }
          if (t9 <= 61)
          {
            size_t rv_vl60;
            asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl60) : "r"((size_t)((((61)-t9)/1+1))) : "memory");
            {
              asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[t9 - 30][t5][0][t7 - 30]), "r"((ptrdiff_t)(65536)) : "v1", "memory");
              asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(bn_mean[t5])) : "v2", "memory");
              asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
              asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(invstd[t5])) : "v1", "memory");
              asm volatile("vfmul.vv v2, v3, v1" :  :  : "v2", "memory");
              asm volatile("vsse32.v v2, (%0), %1" :  : "r"(&Xnorm[t9 - 30][t5][0][t7 - 30]), "r"((ptrdiff_t)(65536)) : "memory");
              asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_gamma[t5])) : "v1", "memory");
              asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
              asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_beta[t5])) : "v1", "memory");
              asm volatile("vfadd.vv v2, v3, v1" :  :  : "v2", "memory");
              asm volatile("vsse32.v v2, (%0), %1" :  : "r"(&Y[t9 - 30][t5][0][t7 - 30]), "r"((ptrdiff_t)(65536)) : "memory");
            }
            t9 += ((int) rv_vl60) * 1;
          }
        }
      }

    }

    for (t5 = 4 * t2; t5 <= ((4 * t2) + 3); t5++)
    {
      for (t7 = 63; t7 <= 77; t7++)
      {
        for (t9 = 30; t9 <= 45; t9++)
        {
          {
            t11 = 30;
            {
              if ((t11 + 15) <= 61)
                asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
              for (; (t11 + 15) <= 61; t11 += 16)
              {
                size_t rv_vl70 = 16;
                {
                  asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[t11 - 30][t5][t7 - 62][t9 - 30]), "r"((ptrdiff_t)(65536)) : "v1", "memory");
                  asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(bn_mean[t5])) : "v2", "memory");
                  asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
                  asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(invstd[t5])) : "v1", "memory");
                  asm volatile("vfmul.vv v2, v3, v1" :  :  : "v2", "memory");
                  asm volatile("vsse32.v v2, (%0), %1" :  : "r"(&Xnorm[t11 - 30][t5][t7 - 62][t9 - 30]), "r"((ptrdiff_t)(65536)) : "memory");
                  asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_gamma[t5])) : "v1", "memory");
                  asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
                  asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_beta[t5])) : "v1", "memory");
                  asm volatile("vfadd.vv v2, v3, v1" :  :  : "v2", "memory");
                  asm volatile("vsse32.v v2, (%0), %1" :  : "r"(&Y[t11 - 30][t5][t7 - 62][t9 - 30]), "r"((ptrdiff_t)(65536)) : "memory");
                }
              }

            }
            if (t11 <= 61)
            {
              size_t rv_vl70;
              asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl70) : "r"((size_t)((((61)-t11)/1+1))) : "memory");
              {
                asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&I[t11 - 30][t5][t7 - 62][t9 - 30]), "r"((ptrdiff_t)(65536)) : "v1", "memory");
                asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(bn_mean[t5])) : "v2", "memory");
                asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
                asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(invstd[t5])) : "v1", "memory");
                asm volatile("vfmul.vv v2, v3, v1" :  :  : "v2", "memory");
                asm volatile("vsse32.v v2, (%0), %1" :  : "r"(&Xnorm[t11 - 30][t5][t7 - 62][t9 - 30]), "r"((ptrdiff_t)(65536)) : "memory");
                asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_gamma[t5])) : "v1", "memory");
                asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
                asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_beta[t5])) : "v1", "memory");
                asm volatile("vfadd.vv v2, v3, v1" :  :  : "v2", "memory");
                asm volatile("vsse32.v v2, (%0), %1" :  : "r"(&Y[t11 - 30][t5][t7 - 62][t9 - 30]), "r"((ptrdiff_t)(65536)) : "memory");
              }
              t11 += ((int) rv_vl70) * 1;
            }
          }
        }

      }

    }

  }

}


