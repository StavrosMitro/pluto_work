#include <math.h>
#include <stddef.h>
#include <stdint.h>
#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
#define floord(n,d) (((n)<0)?-((-(n)+(d)-1)/(d)):(n)/(d))
#define ceild(n,d) (((n)<0)?-((-(n))/(d)):((n)+(d)-1)/(d))
float I[32][16][16][64];
float Y[32][16][16][64];
float Xnorm[32][16][16][64];
float DY[32][16][16][64];
float DX[32][16][16][64];
float DXnorm[32][16][16][64];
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
  int l0;
  int lbv;
  int s1;
  int s2;
  int s3;
  int s4;
  int s5;
  int s6;
  int t1;
  int t10;
  int t11;
  int t12;
  int t2;
  int t3;
  int t4;
  int t5;
  int t6;
  int t7;
  int t8;
  int t9;
  int u0;
  int ubv;
  for (t2 = 0; t2 <= 7; t2++)
  {
    {
      t5 = 8 * t2;
      {
        size_t rv_vl1 = 8;
        asm volatile("vsetivli zero, 8, e32, m1, ta, ma" :  :  : "memory");
        {
          asm volatile("vle32.v v1, (%0)" :  : "r"(&DY[0][0][0][t5]) : "v1", "memory");
          asm volatile("vle32.v v2, (%0)" :  : "r"(&bn_gamma[t5]) : "v2", "memory");
          asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
          asm volatile("vse32.v v3, (%0)" :  : "r"(&DXnorm[0][0][0][t5]) : "memory");
        }
      }
      t5 += 8;
    }
    {
      t5 = 8 * t2;
      {
        size_t rv_vl5 = 8;
        {
          asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(0.0f)) : "v1", "memory");
          asm volatile("vse32.v v1, (%0)" :  : "r"(&DB[t5]) : "memory");
        }
      }
      t5 += 8;
    }
    {
      t5 = 8 * t2;
      {
        size_t rv_vl7 = 8;
        {
          asm volatile("vle32.v v1, (%0)" :  : "r"(&DY[0][0][0][t5]) : "v1", "memory");
          asm volatile("vle32.v v2, (%0)" :  : "r"(&DB[t5]) : "v2", "memory");
          asm volatile("vfadd.vv v3, v2, v1" :  :  : "v3", "memory");
          asm volatile("vse32.v v3, (%0)" :  : "r"(&DB[t5]) : "memory");
        }
      }
      t5 += 8;
    }
    {
      t5 = 8 * t2;
      {
        size_t rv_vl11 = 8;
        {
          asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(0.0f)) : "v1", "memory");
          asm volatile("vse32.v v1, (%0)" :  : "r"(&DG[t5]) : "memory");
        }
      }
      t5 += 8;
    }
    {
      t5 = 8 * t2;
      {
        size_t rv_vl13 = 8;
        {
          asm volatile("vle32.v v1, (%0)" :  : "r"(&Xnorm[0][0][0][t5]) : "v1", "memory");
          asm volatile("vle32.v v2, (%0)" :  : "r"(&DY[0][0][0][t5]) : "v2", "memory");
          asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
          asm volatile("vle32.v v1, (%0)" :  : "r"(&DG[t5]) : "v1", "memory");
          asm volatile("vfadd.vv v2, v1, v3" :  :  : "v2", "memory");
          asm volatile("vse32.v v2, (%0)" :  : "r"(&DG[t5]) : "memory");
        }
      }
      t5 += 8;
    }
    {
      t5 = 8 * t2;
      {
        size_t rv_vl19 = 8;
        {
          asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(0.0f)) : "v1", "memory");
          asm volatile("vse32.v v1, (%0)" :  : "r"(&S2[t5]) : "memory");
        }
      }
      t5 += 8;
    }
    {
      t5 = 8 * t2;
      {
        size_t rv_vl21 = 8;
        {
          asm volatile("vle32.v v1, (%0)" :  : "r"(&DXnorm[0][0][0][t5]) : "v1", "memory");
          asm volatile("vle32.v v2, (%0)" :  : "r"(&Xnorm[0][0][0][t5]) : "v2", "memory");
          asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
          asm volatile("vle32.v v1, (%0)" :  : "r"(&S2[t5]) : "v1", "memory");
          asm volatile("vfadd.vv v2, v1, v3" :  :  : "v2", "memory");
          asm volatile("vse32.v v2, (%0)" :  : "r"(&S2[t5]) : "memory");
        }
      }
      t5 += 8;
    }
    {
      t5 = 8 * t2;
      {
        size_t rv_vl27 = 8;
        {
          asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(0.0f)) : "v1", "memory");
          asm volatile("vse32.v v1, (%0)" :  : "r"(&S1[t5]) : "memory");
        }
      }
      t5 += 8;
    }
    {
      t5 = 8 * t2;
      {
        size_t rv_vl29 = 8;
        {
          asm volatile("vle32.v v1, (%0)" :  : "r"(&DXnorm[0][0][0][t5]) : "v1", "memory");
          asm volatile("vle32.v v2, (%0)" :  : "r"(&S1[t5]) : "v2", "memory");
          asm volatile("vfadd.vv v3, v2, v1" :  :  : "v3", "memory");
          asm volatile("vse32.v v3, (%0)" :  : "r"(&S1[t5]) : "memory");
        }
      }
      t5 += 8;
    }
    {
      t5 = 8 * t2;
      if (t5 <= ((8 * t2) + 7))
        asm volatile("vsetivli zero, 15, e32, m1, ta, ma" :  :  : "memory");
      for (; t5 <= ((8 * t2) + 7); t5++)
      {
        {
          asm volatile("vfmv.s.f v31, %0" :  : "f"(DB[t5]) : "v31", "memory");
          asm volatile("vfmv.s.f v30, %0" :  : "f"(DG[t5]) : "v30", "memory");
          asm volatile("vfmv.s.f v29, %0" :  : "f"(S2[t5]) : "v29", "memory");
          asm volatile("vfmv.s.f v28, %0" :  : "f"(S1[t5]) : "v28", "memory");
          {
            t7 = 1;
            {
              size_t rv_vl33 = 15;
              {
                asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&DY[0][0][t7][t5]), "r"((ptrdiff_t)(256)) : "v1", "memory");
                asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(bn_gamma[t5])) : "v2", "memory");
                asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
                asm volatile("vfredosum.vs v31, v1, v31" :  :  : "v31", "memory");
                asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&Xnorm[0][0][t7][t5]), "r"((ptrdiff_t)(256)) : "v2", "memory");
                asm volatile("vfmul.vv v4, v2, v1" :  :  : "v4", "memory");
                asm volatile("vfredosum.vs v30, v4, v30" :  :  : "v30", "memory");
                asm volatile("vfmul.vv v1, v3, v2" :  :  : "v1", "memory");
                asm volatile("vfredosum.vs v29, v1, v29" :  :  : "v29", "memory");
                asm volatile("vfredosum.vs v28, v3, v28" :  :  : "v28", "memory");
                asm volatile("vsse32.v v3, (%0), %1" :  : "r"(&DXnorm[0][0][t7][t5]), "r"((ptrdiff_t)(256)) : "memory");
              }
            }
            t7 += 15;
          }
          asm volatile("vfmv.f.s %0, v31" : "=f"(DB[t5]) :  : "memory");
          asm volatile("vfmv.f.s %0, v30" : "=f"(DG[t5]) :  : "memory");
          asm volatile("vfmv.f.s %0, v29" : "=f"(S2[t5]) :  : "memory");
          asm volatile("vfmv.f.s %0, v28" : "=f"(S1[t5]) :  : "memory");
        }
      }

    }
    {
      t5 = 8 * t2;
      if (t5 <= ((8 * t2) + 7))
        asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
      for (; t5 <= ((8 * t2) + 7); t5++)
      {
        {
          asm volatile("vfmv.s.f v31, %0" :  : "f"(DB[t5]) : "v31", "memory");
          asm volatile("vfmv.s.f v30, %0" :  : "f"(DG[t5]) : "v30", "memory");
          asm volatile("vfmv.s.f v29, %0" :  : "f"(S2[t5]) : "v29", "memory");
          asm volatile("vfmv.s.f v28, %0" :  : "f"(S1[t5]) : "v28", "memory");
          {
            for (t7 = 1; t7 <= 15; t7++)
            {
              {
                t9 = 0;
                {
                  size_t rv_vl40 = 16;
                  {
                    asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&DY[0][t7][t9][t5]), "r"((ptrdiff_t)(256)) : "v1", "memory");
                    asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(bn_gamma[t5])) : "v2", "memory");
                    asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
                    asm volatile("vfredosum.vs v31, v1, v31" :  :  : "v31", "memory");
                    asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&Xnorm[0][t7][t9][t5]), "r"((ptrdiff_t)(256)) : "v2", "memory");
                    asm volatile("vfmul.vv v4, v2, v1" :  :  : "v4", "memory");
                    asm volatile("vfredosum.vs v30, v4, v30" :  :  : "v30", "memory");
                    asm volatile("vfmul.vv v1, v3, v2" :  :  : "v1", "memory");
                    asm volatile("vfredosum.vs v29, v1, v29" :  :  : "v29", "memory");
                    asm volatile("vfredosum.vs v28, v3, v28" :  :  : "v28", "memory");
                    asm volatile("vsse32.v v3, (%0), %1" :  : "r"(&DXnorm[0][t7][t9][t5]), "r"((ptrdiff_t)(256)) : "memory");
                  }
                }
                t9 += 16;
              }
            }

          }
          asm volatile("vfmv.f.s %0, v31" : "=f"(DB[t5]) :  : "memory");
          asm volatile("vfmv.f.s %0, v30" : "=f"(DG[t5]) :  : "memory");
          asm volatile("vfmv.f.s %0, v29" : "=f"(S2[t5]) :  : "memory");
          asm volatile("vfmv.f.s %0, v28" : "=f"(S1[t5]) :  : "memory");
        }
      }

    }
    {
      t5 = 8 * t2;
      if (t5 <= ((8 * t2) + 7))
        asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
      for (; t5 <= ((8 * t2) + 7); t5++)
      {
        {
          asm volatile("vfmv.s.f v31, %0" :  : "f"(DB[t5]) : "v31", "memory");
          asm volatile("vfmv.s.f v30, %0" :  : "f"(DG[t5]) : "v30", "memory");
          asm volatile("vfmv.s.f v29, %0" :  : "f"(S2[t5]) : "v29", "memory");
          asm volatile("vfmv.s.f v28, %0" :  : "f"(S1[t5]) : "v28", "memory");
          {
            for (t7 = 1; t7 <= 30; t7++)
            {
              {
                for (t9 = 0; t9 <= 15; t9++)
                {
                  {
                    t11 = 0;
                    {
                      size_t rv_vl47 = 16;
                      {
                        asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&DY[t7][t9][t11][t5]), "r"((ptrdiff_t)(256)) : "v1", "memory");
                        asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(bn_gamma[t5])) : "v2", "memory");
                        asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
                        asm volatile("vfredosum.vs v31, v1, v31" :  :  : "v31", "memory");
                        asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&Xnorm[t7][t9][t11][t5]), "r"((ptrdiff_t)(256)) : "v2", "memory");
                        asm volatile("vfmul.vv v4, v2, v1" :  :  : "v4", "memory");
                        asm volatile("vfredosum.vs v30, v4, v30" :  :  : "v30", "memory");
                        asm volatile("vfmul.vv v1, v3, v2" :  :  : "v1", "memory");
                        asm volatile("vfredosum.vs v29, v1, v29" :  :  : "v29", "memory");
                        asm volatile("vfredosum.vs v28, v3, v28" :  :  : "v28", "memory");
                        asm volatile("vsse32.v v3, (%0), %1" :  : "r"(&DXnorm[t7][t9][t11][t5]), "r"((ptrdiff_t)(256)) : "memory");
                      }
                    }
                    t11 += 16;
                  }
                }

              }
            }

          }
          asm volatile("vfmv.f.s %0, v31" : "=f"(DB[t5]) :  : "memory");
          asm volatile("vfmv.f.s %0, v30" : "=f"(DG[t5]) :  : "memory");
          asm volatile("vfmv.f.s %0, v29" : "=f"(S2[t5]) :  : "memory");
          asm volatile("vfmv.f.s %0, v28" : "=f"(S1[t5]) :  : "memory");
        }
      }

    }
    {
      t5 = 8 * t2;
      if (t5 <= ((8 * t2) + 7))
        asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
      for (; t5 <= ((8 * t2) + 7); t5++)
      {
        {
          asm volatile("vfmv.s.f v31, %0" :  : "f"(DB[t5]) : "v31", "memory");
          asm volatile("vfmv.s.f v30, %0" :  : "f"(DG[t5]) : "v30", "memory");
          asm volatile("vfmv.s.f v29, %0" :  : "f"(S2[t5]) : "v29", "memory");
          asm volatile("vfmv.s.f v28, %0" :  : "f"(S1[t5]) : "v28", "memory");
          {
            for (t7 = 0; t7 <= 14; t7++)
            {
              {
                t9 = 0;
                {
                  size_t rv_vl54 = 16;
                  {
                    asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&DY[31][t7][t9][t5]), "r"((ptrdiff_t)(256)) : "v1", "memory");
                    asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(bn_gamma[t5])) : "v2", "memory");
                    asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
                    asm volatile("vfredosum.vs v31, v1, v31" :  :  : "v31", "memory");
                    asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&Xnorm[31][t7][t9][t5]), "r"((ptrdiff_t)(256)) : "v2", "memory");
                    asm volatile("vfmul.vv v4, v2, v1" :  :  : "v4", "memory");
                    asm volatile("vfredosum.vs v30, v4, v30" :  :  : "v30", "memory");
                    asm volatile("vfmul.vv v1, v3, v2" :  :  : "v1", "memory");
                    asm volatile("vfredosum.vs v29, v1, v29" :  :  : "v29", "memory");
                    asm volatile("vfredosum.vs v28, v3, v28" :  :  : "v28", "memory");
                    asm volatile("vsse32.v v3, (%0), %1" :  : "r"(&DXnorm[31][t7][t9][t5]), "r"((ptrdiff_t)(256)) : "memory");
                  }
                }
                t9 += 16;
              }
            }

          }
          asm volatile("vfmv.f.s %0, v31" : "=f"(DB[t5]) :  : "memory");
          asm volatile("vfmv.f.s %0, v30" : "=f"(DG[t5]) :  : "memory");
          asm volatile("vfmv.f.s %0, v29" : "=f"(S2[t5]) :  : "memory");
          asm volatile("vfmv.f.s %0, v28" : "=f"(S1[t5]) :  : "memory");
        }
      }

    }
    {
      t5 = 8 * t2;
      if (t5 <= ((8 * t2) + 7))
        asm volatile("vsetivli zero, 15, e32, m1, ta, ma" :  :  : "memory");
      for (; t5 <= ((8 * t2) + 7); t5++)
      {
        {
          asm volatile("vfmv.s.f v31, %0" :  : "f"(DB[t5]) : "v31", "memory");
          asm volatile("vfmv.s.f v30, %0" :  : "f"(DG[t5]) : "v30", "memory");
          asm volatile("vfmv.s.f v29, %0" :  : "f"(S2[t5]) : "v29", "memory");
          asm volatile("vfmv.s.f v28, %0" :  : "f"(S1[t5]) : "v28", "memory");
          {
            t7 = 0;
            {
              size_t rv_vl61 = 15;
              {
                asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&DY[31][15][t7][t5]), "r"((ptrdiff_t)(256)) : "v1", "memory");
                asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(bn_gamma[t5])) : "v2", "memory");
                asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
                asm volatile("vfredosum.vs v31, v1, v31" :  :  : "v31", "memory");
                asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&Xnorm[31][15][t7][t5]), "r"((ptrdiff_t)(256)) : "v2", "memory");
                asm volatile("vfmul.vv v4, v2, v1" :  :  : "v4", "memory");
                asm volatile("vfredosum.vs v30, v4, v30" :  :  : "v30", "memory");
                asm volatile("vfmul.vv v1, v3, v2" :  :  : "v1", "memory");
                asm volatile("vfredosum.vs v29, v1, v29" :  :  : "v29", "memory");
                asm volatile("vfredosum.vs v28, v3, v28" :  :  : "v28", "memory");
                asm volatile("vsse32.v v3, (%0), %1" :  : "r"(&DXnorm[31][15][t7][t5]), "r"((ptrdiff_t)(256)) : "memory");
              }
            }
            t7 += 15;
          }
          asm volatile("vfmv.f.s %0, v31" : "=f"(DB[t5]) :  : "memory");
          asm volatile("vfmv.f.s %0, v30" : "=f"(DG[t5]) :  : "memory");
          asm volatile("vfmv.f.s %0, v29" : "=f"(S2[t5]) :  : "memory");
          asm volatile("vfmv.f.s %0, v28" : "=f"(S1[t5]) :  : "memory");
        }
      }

    }
    for (t5 = 8 * t2; t5 <= ((8 * t2) + 7); t5++)
    {
      invstd[t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
    }

    {
      t5 = 8 * t2;
      {
        size_t rv_vl68 = 8;
        asm volatile("vsetivli zero, 8, e32, m1, ta, ma" :  :  : "memory");
        {
          asm volatile("vle32.v v1, (%0)" :  : "r"(&DY[31][15][15][t5]) : "v1", "memory");
          asm volatile("vle32.v v2, (%0)" :  : "r"(&bn_gamma[t5]) : "v2", "memory");
          asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
          asm volatile("vse32.v v3, (%0)" :  : "r"(&DXnorm[31][15][15][t5]) : "memory");
        }
      }
      t5 += 8;
    }
    {
      t5 = 8 * t2;
      {
        size_t rv_vl72 = 8;
        {
          asm volatile("vle32.v v1, (%0)" :  : "r"(&DY[31][15][15][t5]) : "v1", "memory");
          asm volatile("vle32.v v2, (%0)" :  : "r"(&DB[t5]) : "v2", "memory");
          asm volatile("vfadd.vv v3, v2, v1" :  :  : "v3", "memory");
          asm volatile("vse32.v v3, (%0)" :  : "r"(&DB[t5]) : "memory");
        }
      }
      t5 += 8;
    }
    {
      t5 = 8 * t2;
      {
        size_t rv_vl76 = 8;
        {
          asm volatile("vle32.v v1, (%0)" :  : "r"(&Xnorm[31][15][15][t5]) : "v1", "memory");
          asm volatile("vle32.v v2, (%0)" :  : "r"(&DY[31][15][15][t5]) : "v2", "memory");
          asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
          asm volatile("vle32.v v1, (%0)" :  : "r"(&DG[t5]) : "v1", "memory");
          asm volatile("vfadd.vv v2, v1, v3" :  :  : "v2", "memory");
          asm volatile("vse32.v v2, (%0)" :  : "r"(&DG[t5]) : "memory");
        }
      }
      t5 += 8;
    }
    {
      t5 = 8 * t2;
      {
        size_t rv_vl82 = 8;
        {
          asm volatile("vle32.v v1, (%0)" :  : "r"(&DXnorm[31][15][15][t5]) : "v1", "memory");
          asm volatile("vle32.v v2, (%0)" :  : "r"(&Xnorm[31][15][15][t5]) : "v2", "memory");
          asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
          asm volatile("vle32.v v1, (%0)" :  : "r"(&S2[t5]) : "v1", "memory");
          asm volatile("vfadd.vv v2, v1, v3" :  :  : "v2", "memory");
          asm volatile("vse32.v v2, (%0)" :  : "r"(&S2[t5]) : "memory");
        }
      }
      t5 += 8;
    }
    {
      t5 = 8 * t2;
      {
        size_t rv_vl88 = 8;
        {
          asm volatile("vle32.v v1, (%0)" :  : "r"(&DXnorm[31][15][15][t5]) : "v1", "memory");
          asm volatile("vle32.v v2, (%0)" :  : "r"(&S1[t5]) : "v2", "memory");
          asm volatile("vfadd.vv v3, v2, v1" :  :  : "v3", "memory");
          asm volatile("vse32.v v3, (%0)" :  : "r"(&S1[t5]) : "memory");
        }
      }
      t5 += 8;
    }
    {
      t5 = 8 * t2;
      if (t5 <= ((8 * t2) + 7))
        asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
      for (; t5 <= ((8 * t2) + 7); t5++)
      {
        {
          for (t7 = 31; t7 <= 62; t7++)
          {
            {
              for (t9 = 15; t9 <= 30; t9++)
              {
                {
                  t11 = 15;
                  {
                    size_t rv_vl92 = 16;
                    {
                      asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(invstd[t5])) : "v1", "memory");
                      asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&DXnorm[(-31) + t7][(-15) + t9][(-15) + t11][t5]), "r"((ptrdiff_t)(256)) : "v2", "memory");
                      asm volatile("vfmv.v.f v3, %0" :  : "f"((float)(S1[t5])) : "v3", "memory");
                      asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&Xnorm[(-31) + t7][(-15) + t9][(-15) + t11][t5]), "r"((ptrdiff_t)(256)) : "v4", "memory");
                      asm volatile("vfmv.v.f v5, %0" :  : "f"((float)(S2[t5])) : "v5", "memory");
                      asm volatile("vfmul.vv v6, v4, v5" :  :  : "v6", "memory");
                      asm volatile("vfadd.vv v4, v3, v6" :  :  : "v4", "memory");
                      asm volatile("vfmv.v.f v3, %0" :  : "f"((float)((float) 8192)) : "v3", "memory");
                      asm volatile("vfdiv.vv v5, v4, v3" :  :  : "v5", "memory");
                      asm volatile("vfsub.vv v3, v2, v5" :  :  : "v3", "memory");
                      asm volatile("vfmul.vv v2, v1, v3" :  :  : "v2", "memory");
                      asm volatile("vsse32.v v2, (%0), %1" :  : "r"(&DX[(-31) + t7][(-15) + t9][(-15) + t11][t5]), "r"((ptrdiff_t)(256)) : "memory");
                    }
                  }
                  t11 += 16;
                }
              }

            }
          }

        }
      }

    }
  }

}


