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
  for (t2 = 0; t2 <= 3; t2++)
  {
    for (t5 = 8 * t2; t5 <= ((8 * t2) + 7); t5++)
    {
      invstd[t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
    }

    for (t4 = 0; t4 <= 3; t4++)
    {
      for (t5 = 8 * t2; t5 <= ((8 * t2) + 7); t5++)
      {
        for (t7 = 8 * t4; t7 <= ((8 * t4) + 7); t7++)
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
                  size_t rv_vl1 = 16;
                  {
                    asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&DY[t7][t9][t11][t5]), "r"((ptrdiff_t)(128)) : "v1", "memory");
                    asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(bn_gamma[t5])) : "v2", "memory");
                    asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
                    asm volatile("vsse32.v v3, (%0), %1" :  : "r"(&DXnorm[t7][t9][t11][t5]), "r"((ptrdiff_t)(128)) : "memory");
                  }
                }

              }
              if (t11 <= 31)
              {
                size_t rv_vl1;
                asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl1) : "r"((size_t)((((31)-t11)/1+1))) : "memory");
                {
                  asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&DY[t7][t9][t11][t5]), "r"((ptrdiff_t)(128)) : "v1", "memory");
                  asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(bn_gamma[t5])) : "v2", "memory");
                  asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
                  asm volatile("vsse32.v v3, (%0), %1" :  : "r"(&DXnorm[t7][t9][t11][t5]), "r"((ptrdiff_t)(128)) : "memory");
                }
                t11 += ((int) rv_vl1) * 1;
              }
            }
          }

        }

      }

    }

    {
      t5 = 8 * t2;
      size_t rv_vl5 = 8;
      asm volatile("vsetivli zero, 8, e32, m1, ta, ma" :  :  : "memory");
      {
        asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(0.0f)) : "v1", "memory");
        asm volatile("vse32.v v1, (%0)" :  : "r"(&DB[t5]) : "memory");
      }
      t5 += 8;
    }
    for (t4 = 0; t4 <= 3; t4++)
    {
      for (t5 = 8 * t2; t5 <= ((8 * t2) + 7); t5++)
      {
        {
          asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
          asm volatile("vfmv.s.f v31, %0" :  : "f"(DB[t5]) : "v31", "memory");
          for (t7 = 8 * t4; t7 <= ((8 * t4) + 7); t7++)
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
                    size_t rv_vl7 = 16;
                    {
                      asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&DY[t7][t9][t11][t5]), "r"((ptrdiff_t)(128)) : "v1", "memory");
                      asm volatile("vfredosum.vs v31, v1, v31" :  :  : "v31", "memory");
                    }
                  }

                }
                if (t11 <= 31)
                {
                  size_t rv_vl7;
                  asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl7) : "r"((size_t)((((31)-t11)/1+1))) : "memory");
                  {
                    asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&DY[t7][t9][t11][t5]), "r"((ptrdiff_t)(128)) : "v1", "memory");
                    asm volatile("vfredosum.vs v31, v1, v31" :  :  : "v31", "memory");
                  }
                  t11 += ((int) rv_vl7) * 1;
                }
              }
            }

          }

          asm volatile("vfmv.f.s %0, v31" : "=f"(DB[t5]) :  : "memory");
        }
      }

    }

    {
      t5 = 8 * t2;
      size_t rv_vl9 = 8;
      asm volatile("vsetivli zero, 8, e32, m1, ta, ma" :  :  : "memory");
      {
        asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(0.0f)) : "v1", "memory");
        asm volatile("vse32.v v1, (%0)" :  : "r"(&DG[t5]) : "memory");
      }
      t5 += 8;
    }
    for (t4 = 0; t4 <= 3; t4++)
    {
      for (t5 = 8 * t2; t5 <= ((8 * t2) + 7); t5++)
      {
        {
          asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
          asm volatile("vfmv.s.f v31, %0" :  : "f"(DG[t5]) : "v31", "memory");
          for (t7 = 8 * t4; t7 <= ((8 * t4) + 7); t7++)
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
                    size_t rv_vl11 = 16;
                    {
                      asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&Xnorm[t7][t9][t11][t5]), "r"((ptrdiff_t)(128)) : "v1", "memory");
                      asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&DY[t7][t9][t11][t5]), "r"((ptrdiff_t)(128)) : "v2", "memory");
                      asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
                      asm volatile("vfredosum.vs v31, v3, v31" :  :  : "v31", "memory");
                    }
                  }

                }
                if (t11 <= 31)
                {
                  size_t rv_vl11;
                  asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl11) : "r"((size_t)((((31)-t11)/1+1))) : "memory");
                  {
                    asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&Xnorm[t7][t9][t11][t5]), "r"((ptrdiff_t)(128)) : "v1", "memory");
                    asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&DY[t7][t9][t11][t5]), "r"((ptrdiff_t)(128)) : "v2", "memory");
                    asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
                    asm volatile("vfredosum.vs v31, v3, v31" :  :  : "v31", "memory");
                  }
                  t11 += ((int) rv_vl11) * 1;
                }
              }
            }

          }

          asm volatile("vfmv.f.s %0, v31" : "=f"(DG[t5]) :  : "memory");
        }
      }

    }

    {
      t5 = 8 * t2;
      size_t rv_vl15 = 8;
      asm volatile("vsetivli zero, 8, e32, m1, ta, ma" :  :  : "memory");
      {
        asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(0.0f)) : "v1", "memory");
        asm volatile("vse32.v v1, (%0)" :  : "r"(&S2[t5]) : "memory");
      }
      t5 += 8;
    }
    for (t4 = 0; t4 <= 3; t4++)
    {
      for (t5 = 8 * t2; t5 <= ((8 * t2) + 7); t5++)
      {
        {
          asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
          asm volatile("vfmv.s.f v31, %0" :  : "f"(S2[t5]) : "v31", "memory");
          for (t7 = 8 * t4; t7 <= ((8 * t4) + 7); t7++)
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
                    size_t rv_vl17 = 16;
                    {
                      asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&DXnorm[t7][t9][t11][t5]), "r"((ptrdiff_t)(128)) : "v1", "memory");
                      asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&Xnorm[t7][t9][t11][t5]), "r"((ptrdiff_t)(128)) : "v2", "memory");
                      asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
                      asm volatile("vfredosum.vs v31, v3, v31" :  :  : "v31", "memory");
                    }
                  }

                }
                if (t11 <= 31)
                {
                  size_t rv_vl17;
                  asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl17) : "r"((size_t)((((31)-t11)/1+1))) : "memory");
                  {
                    asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&DXnorm[t7][t9][t11][t5]), "r"((ptrdiff_t)(128)) : "v1", "memory");
                    asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&Xnorm[t7][t9][t11][t5]), "r"((ptrdiff_t)(128)) : "v2", "memory");
                    asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
                    asm volatile("vfredosum.vs v31, v3, v31" :  :  : "v31", "memory");
                  }
                  t11 += ((int) rv_vl17) * 1;
                }
              }
            }

          }

          asm volatile("vfmv.f.s %0, v31" : "=f"(S2[t5]) :  : "memory");
        }
      }

    }

    {
      t5 = 8 * t2;
      size_t rv_vl21 = 8;
      asm volatile("vsetivli zero, 8, e32, m1, ta, ma" :  :  : "memory");
      {
        asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(0.0f)) : "v1", "memory");
        asm volatile("vse32.v v1, (%0)" :  : "r"(&S1[t5]) : "memory");
      }
      t5 += 8;
    }
    for (t4 = 0; t4 <= 3; t4++)
    {
      for (t5 = 8 * t2; t5 <= ((8 * t2) + 7); t5++)
      {
        {
          asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
          asm volatile("vfmv.s.f v31, %0" :  : "f"(S1[t5]) : "v31", "memory");
          for (t7 = 8 * t4; t7 <= ((8 * t4) + 7); t7++)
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
                    size_t rv_vl23 = 16;
                    {
                      asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&DXnorm[t7][t9][t11][t5]), "r"((ptrdiff_t)(128)) : "v1", "memory");
                      asm volatile("vfredosum.vs v31, v1, v31" :  :  : "v31", "memory");
                    }
                  }

                }
                if (t11 <= 31)
                {
                  size_t rv_vl23;
                  asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl23) : "r"((size_t)((((31)-t11)/1+1))) : "memory");
                  {
                    asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&DXnorm[t7][t9][t11][t5]), "r"((ptrdiff_t)(128)) : "v1", "memory");
                    asm volatile("vfredosum.vs v31, v1, v31" :  :  : "v31", "memory");
                  }
                  t11 += ((int) rv_vl23) * 1;
                }
              }
            }

          }

          asm volatile("vfmv.f.s %0, v31" : "=f"(S1[t5]) :  : "memory");
        }
      }

    }

    for (t4 = 0; t4 <= 3; t4++)
    {
      for (t5 = 8 * t2; t5 <= ((8 * t2) + 7); t5++)
      {
        for (t7 = 8 * t4; t7 <= ((8 * t4) + 7); t7++)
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
                  size_t rv_vl25 = 16;
                  {
                    asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(invstd[t5])) : "v1", "memory");
                    asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&DXnorm[t7][t9][t11][t5]), "r"((ptrdiff_t)(128)) : "v2", "memory");
                    asm volatile("vfmv.v.f v3, %0" :  : "f"((float)(S1[t5])) : "v3", "memory");
                    asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&Xnorm[t7][t9][t11][t5]), "r"((ptrdiff_t)(128)) : "v4", "memory");
                    asm volatile("vfmv.v.f v5, %0" :  : "f"((float)(S2[t5])) : "v5", "memory");
                    asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
                    asm volatile("vfadd.vv v4, v3, v6" :  :  : "v4", "memory");
                    asm volatile("vfmv.v.f v3, %0" :  : "f"((float)((float) 32768)) : "v3", "memory");
                    asm volatile("vfdiv.vv v5, v4, v3" :  :  : "v5", "memory");
                    asm volatile("vfsub.vv v3, v2, v5" :  :  : "v3", "memory");
                    asm volatile("vfmul.vv v2, v1, v3" :  :  : "v2", "memory");
                    asm volatile("vsse32.v v2, (%0), %1" :  : "r"(&DX[t7][t9][t11][t5]), "r"((ptrdiff_t)(128)) : "memory");
                  }
                }

              }
              if (t11 <= 31)
              {
                size_t rv_vl25;
                asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl25) : "r"((size_t)((((31)-t11)/1+1))) : "memory");
                {
                  asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(invstd[t5])) : "v1", "memory");
                  asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&DXnorm[t7][t9][t11][t5]), "r"((ptrdiff_t)(128)) : "v2", "memory");
                  asm volatile("vfmv.v.f v3, %0" :  : "f"((float)(S1[t5])) : "v3", "memory");
                  asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&Xnorm[t7][t9][t11][t5]), "r"((ptrdiff_t)(128)) : "v4", "memory");
                  asm volatile("vfmv.v.f v5, %0" :  : "f"((float)(S2[t5])) : "v5", "memory");
                  asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
                  asm volatile("vfadd.vv v4, v3, v6" :  :  : "v4", "memory");
                  asm volatile("vfmv.v.f v3, %0" :  : "f"((float)((float) 32768)) : "v3", "memory");
                  asm volatile("vfdiv.vv v5, v4, v3" :  :  : "v5", "memory");
                  asm volatile("vfsub.vv v3, v2, v5" :  :  : "v3", "memory");
                  asm volatile("vfmul.vv v2, v1, v3" :  :  : "v2", "memory");
                  asm volatile("vsse32.v v2, (%0), %1" :  : "r"(&DX[t7][t9][t11][t5]), "r"((ptrdiff_t)(128)) : "memory");
                }
                t11 += ((int) rv_vl25) * 1;
              }
            }
          }

        }

      }

    }

  }

}


