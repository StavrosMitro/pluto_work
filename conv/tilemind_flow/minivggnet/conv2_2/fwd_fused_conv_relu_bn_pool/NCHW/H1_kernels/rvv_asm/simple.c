#include <math.h>
#include <stddef.h>
#include <stdint.h>
#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
#define floord(n,d) (((n)<0)?-((-(n)+(d)-1)/(d)):(n)/(d))
#define ceild(n,d) (((n)<0)?-((-(n))/(d)):((n)+(d)-1)/(d))
float I[32][64][18][18];
float W[64][64][3][3];
float bias[64];
float O[32][64][16][16];
float R[32][64][16][16];
float bn_mean[64];
float bn_var[64];
float bn_gamma[64];
float bn_beta[64];
float bn_running_mean[64];
float bn_running_var[64];
float bn_sum[64];
float bn_sqsum[64];
float bn_invstd[32][64];
float Xnorm[32][64][16][16];
float Y[32][64][16][16];
float P[32][64][8][8];
int PoolIdx[32][64][8][8];
void forward_relu_bn_pool(void)
{
  {
    int s1;
    int s2;
    int s3;
    int s4;
    int s5;
    int s6;
    int s7;
    int s8;
    int s9;
    int s10;
    int s11;
    int s12;
    int s13;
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
    int t13;
    int t14;
    int t15;
    int t16;
    int t17;
    int t18;
    register int lbv;
    register int ubv;
    for (t2 = 0; t2 <= 1; t2++)
    {
      {
        t5 = 32 * t2;
        {
          if (t5 < ((32 * t2) + 32))
            asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
          for (; t5 < ((32 * t2) + 32); t5 += 16)
          {
            {
              size_t rv_vl1 = 16;
              {
                asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(0.0f)) : "v1", "memory");
                asm volatile("vse32.v v1, (%0)" :  : "r"(&bn_sqsum[t5]) : "memory");
              }
            }
          }

        }
      }
      {
        t5 = 32 * t2;
        {
          if (t5 < ((32 * t2) + 32))
            asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
          for (; t5 < ((32 * t2) + 32); t5 += 16)
          {
            {
              size_t rv_vl3 = 16;
              {
                asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(0.0f)) : "v1", "memory");
                asm volatile("vse32.v v1, (%0)" :  : "r"(&bn_sum[t5]) : "memory");
              }
            }
          }

        }
      }
      {
        t4 = 0;
        if (t4 <= 15)
          asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
        for (; t4 <= 15; t4++)
        {
          {
            for (t5 = 32 * t2; t5 <= ((32 * t2) + 31); t5++)
            {
              {
                for (t7 = 2 * t4; t7 <= ((2 * t4) + 1); t7++)
                {
                  {
                    for (t9 = 0; t9 <= 15; t9++)
                    {
                      long v_origin;
                      size_t rv_region5_vl;
                      {
                        rv_region5_vl = 16;
                      }
                      v_origin = 0;
                      asm volatile("vfmv.v.f v0, %0" :  : "f"(bias[t5]) : "v0", "memory");
                      for (t11 = 0; t11 <= 63; t11++)
                      {
                        asm volatile("vle32.v v1, (%0)" :  : "r"(&I[t7][t11][t9][v_origin]) : "v1", "memory");
                        asm volatile("vfmacc.vf v0, %0, v1" :  : "f"(W[t5][t11][0][0]) : "v0", "memory");
                        asm volatile("vle32.v v2, (%0)" :  : "r"(&I[t7][t11][1 + t9][v_origin]) : "v2", "memory");
                        asm volatile("vfslide1down.vf v1, v1, %0" :  : "f"(*(&I[t7][t11][t9][1 + v_origin]+rv_region5_vl-1)) : "v1", "memory");
                        asm volatile("vfmacc.vf v0, %0, v1" :  : "f"(W[t5][t11][0][1]) : "v0", "memory");
                        asm volatile("vfslide1down.vf v1, v1, %0" :  : "f"(*(&I[t7][t11][t9][2 + v_origin]+rv_region5_vl-1)) : "v1", "memory");
                        asm volatile("vfmacc.vf v0, %0, v1" :  : "f"(W[t5][t11][0][2]) : "v0", "memory");
                        asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(W[t5][t11][1][0]) : "v0", "memory");
                        asm volatile("vle32.v v1, (%0)" :  : "r"(&I[t7][t11][2 + t9][v_origin]) : "v1", "memory");
                        asm volatile("vfslide1down.vf v2, v2, %0" :  : "f"(*(&I[t7][t11][1 + t9][1 + v_origin]+rv_region5_vl-1)) : "v2", "memory");
                        asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(W[t5][t11][1][1]) : "v0", "memory");
                        asm volatile("vfslide1down.vf v2, v2, %0" :  : "f"(*(&I[t7][t11][1 + t9][2 + v_origin]+rv_region5_vl-1)) : "v2", "memory");
                        asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(W[t5][t11][1][2]) : "v0", "memory");
                        asm volatile("vfmacc.vf v0, %0, v1" :  : "f"(W[t5][t11][2][0]) : "v0", "memory");
                        asm volatile("vfslide1down.vf v1, v1, %0" :  : "f"(*(&I[t7][t11][2 + t9][1 + v_origin]+rv_region5_vl-1)) : "v1", "memory");
                        asm volatile("vfmacc.vf v0, %0, v1" :  : "f"(W[t5][t11][2][1]) : "v0", "memory");
                        asm volatile("vfslide1down.vf v1, v1, %0" :  : "f"(*(&I[t7][t11][2 + t9][2 + v_origin]+rv_region5_vl-1)) : "v1", "memory");
                        asm volatile("vfmacc.vf v0, %0, v1" :  : "f"(W[t5][t11][2][2]) : "v0", "memory");
                      }

                      asm volatile("vse32.v v0, (%0)" :  : "r"(&O[t7][t5][t9][v_origin]) : "memory");
                      asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
                      asm volatile("vse32.v v0, (%0)" :  : "r"(&R[t7][t5][t9][v_origin]) : "memory");
                      asm volatile("vfmv.s.f v1, %0" :  : "f"(bn_sum[t5]) : "v1", "memory");
                      asm volatile("vfredosum.vs v1, v0, v1" :  :  : "v1", "memory");
                      asm volatile("vfmv.f.s %0, v1" : "=f"(bn_sum[t5]) :  : "memory");
                    }

                  }
                }

              }
            }

          }
        }

      }
      {
        t5 = 32 * t2;
        {
          if (t5 < ((32 * t2) + 32))
            asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
          for (; t5 < ((32 * t2) + 32); t5 += 16)
          {
            {
              size_t rv_vl6 = 16;
              {
                asm volatile("vle32.v v1, (%0)" :  : "r"(&bn_sum[t5]) : "v1", "memory");
                asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(1.0f / 8192)) : "v2", "memory");
                asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
                asm volatile("vse32.v v3, (%0)" :  : "r"(&bn_mean[t5]) : "memory");
              }
            }
          }

        }
      }
      {
        t5 = 32 * t2;
        {
          if (t5 < ((32 * t2) + 32))
            asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
          for (; t5 < ((32 * t2) + 32); t5 += 16)
          {
            {
              size_t rv_vl10 = 16;
              {
                asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(1.0f - 0.1f)) : "v1", "memory");
                asm volatile("vle32.v v2, (%0)" :  : "r"(&bn_running_mean[t5]) : "v2", "memory");
                asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
                asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(0.1f)) : "v1", "memory");
                asm volatile("vle32.v v2, (%0)" :  : "r"(&bn_mean[t5]) : "v2", "memory");
                asm volatile("vfmul.vv v4, v1, v2" :  :  : "v4", "memory");
                asm volatile("vfadd.vv v1, v3, v4" :  :  : "v1", "memory");
                asm volatile("vse32.v v1, (%0)" :  : "r"(&bn_running_mean[t5]) : "memory");
              }
            }
          }

        }
      }
      {
        t4 = 15;
        if (t4 <= 31)
          asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
        for (; t4 <= 31; t4++)
        {
          {
            for (t5 = 32 * t2; t5 <= ((32 * t2) + 31); t5++)
            {
              {
                for (t7 = max(31, 2 * t4); t7 <= min(62, (2 * t4) + 1); t7++)
                {
                  long v_origin;
                  size_t rv_region18_vl;
                  {
                    rv_region18_vl = 16;
                  }
                  asm volatile("vfmv.s.f v0, %0" :  : "f"(bn_sqsum[t5]) : "v0", "memory");
                  for (t9 = 15; t9 <= 30; t9++)
                  {
                    for (v_origin = 15; v_origin < (15 + 16); v_origin += 16)
                    {
                      asm volatile("vle32.v v1, (%0)" :  : "r"(&R[(-31) + t7][t5][(-15) + t9][(-15) + v_origin]) : "v1", "memory");
                      asm volatile("vfsub.vf v3, v1, %0" :  : "f"(bn_mean[t5]) : "v3", "memory");
                      asm volatile("vfmul.vv v3, v3, v3" :  :  : "v3", "memory");
                      asm volatile("vfredosum.vs v0, v3, v0" :  :  : "v0", "memory");
                    }

                  }

                  asm volatile("vfmv.f.s %0, v0" : "=f"(bn_sqsum[t5]) :  : "memory");
                }

              }
            }

          }
        }

      }
      {
        t5 = 32 * t2;
        {
          if (t5 < ((32 * t2) + 32))
            asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
          for (; t5 < ((32 * t2) + 32); t5 += 16)
          {
            {
              size_t rv_vl19 = 16;
              {
                asm volatile("vle32.v v1, (%0)" :  : "r"(&bn_sqsum[t5]) : "v1", "memory");
                asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(1.0f / 8192)) : "v2", "memory");
                asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
                asm volatile("vse32.v v3, (%0)" :  : "r"(&bn_var[t5]) : "memory");
              }
            }
          }

        }
      }
      for (t5 = 32 * t2; t5 <= ((32 * t2) + 31); t5++)
      {
        bn_invstd[0][t5] = 1.0f / sqrtf(bn_var[t5] + 0.00001);
      }

      {
        t5 = 32 * t2;
        {
          if (t5 < ((32 * t2) + 32))
            asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
          for (; t5 < ((32 * t2) + 32); t5 += 16)
          {
            {
              size_t rv_vl23 = 16;
              {
                asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&R[0][t5][0][0]), "r"((ptrdiff_t)(1024)) : "v1", "memory");
                asm volatile("vle32.v v2, (%0)" :  : "r"(&bn_mean[t5]) : "v2", "memory");
                asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
                asm volatile("vle32.v v1, (%0)" :  : "r"(&bn_invstd[0][t5]) : "v1", "memory");
                asm volatile("vfmul.vv v2, v3, v1" :  :  : "v2", "memory");
                asm volatile("vsse32.v v2, (%0), %1" :  : "r"(&Xnorm[0][t5][0][0]), "r"((ptrdiff_t)(1024)) : "memory");
              }
            }
          }

        }
      }
      {
        t5 = 32 * t2;
        {
          if (t5 < ((32 * t2) + 32))
            asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
          for (; t5 < ((32 * t2) + 32); t5 += 16)
          {
            {
              size_t rv_vl29 = 16;
              {
                asm volatile("vle32.v v1, (%0)" :  : "r"(&bn_gamma[t5]) : "v1", "memory");
                asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&Xnorm[0][t5][0][0]), "r"((ptrdiff_t)(1024)) : "v2", "memory");
                asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
                asm volatile("vle32.v v1, (%0)" :  : "r"(&bn_beta[t5]) : "v1", "memory");
                asm volatile("vfadd.vv v2, v3, v1" :  :  : "v2", "memory");
                asm volatile("vsse32.v v2, (%0), %1" :  : "r"(&Y[0][t5][0][0]), "r"((ptrdiff_t)(1024)) : "memory");
              }
            }
          }

        }
      }
      {
        t5 = 32 * t2;
        {
          if (t5 < ((32 * t2) + 32))
            asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
          for (; t5 < ((32 * t2) + 32); t5 += 16)
          {
            {
              size_t rv_vl35 = 16;
              {
                asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(1.0f - 0.1f)) : "v1", "memory");
                asm volatile("vle32.v v2, (%0)" :  : "r"(&bn_running_var[t5]) : "v2", "memory");
                asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
                asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(0.1f)) : "v1", "memory");
                asm volatile("vle32.v v2, (%0)" :  : "r"(&bn_var[t5]) : "v2", "memory");
                asm volatile("vfmv.v.f v4, %0" :  : "f"((float)(((float) 8192) / (((float) 8192) - 1.0f))) : "v4", "memory");
                asm volatile("vfmul.vv v5, v2, v4" :  :  : "v5", "memory");
                asm volatile("vfmul.vv v2, v1, v5" :  :  : "v2", "memory");
                asm volatile("vfadd.vv v1, v3, v2" :  :  : "v1", "memory");
                asm volatile("vse32.v v1, (%0)" :  : "r"(&bn_running_var[t5]) : "memory");
              }
            }
          }

        }
      }
      for (t4 = 15; t4 <= 22; t4++)
      {
        for (t5 = 32 * t2; t5 <= ((32 * t2) + 31); t5++)
        {
          {
            t7 = max(31, 2 * t4);
            while (t7 <= ((2 * t4) + 1))
            {
              size_t rv_vl45;
              asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl45) : "r"((size_t)((size_t)((((2 * t4) + 1)-t7)/1+1))) : "memory");
              {
                asm volatile("vle32.v v1, (%0)" :  : "r"(&R[0][t5][0][t7 - 30]) : "v1", "memory");
                asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(bn_mean[t5])) : "v2", "memory");
                asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
                asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_invstd[0][t5])) : "v1", "memory");
                asm volatile("vfmul.vv v2, v3, v1" :  :  : "v2", "memory");
                asm volatile("vse32.v v2, (%0)" :  : "r"(&Xnorm[0][t5][0][t7 - 30]) : "memory");
                asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_gamma[t5])) : "v1", "memory");
                asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
                asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_beta[t5])) : "v1", "memory");
                asm volatile("vfadd.vv v2, v3, v1" :  :  : "v2", "memory");
                asm volatile("vse32.v v2, (%0)" :  : "r"(&Y[0][t5][0][t7 - 30]) : "memory");
              }
              t7 += ((int) rv_vl45) * 1;
            }

          }
        }

      }

      {
        t4 = 15;
        if (t4 <= 18)
          asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
        for (; t4 <= 18; t4++)
        {
          {
            for (t5 = 32 * t2; t5 <= ((32 * t2) + 31); t5++)
            {
              {
                for (t7 = max(31, 2 * t4); t7 <= ((2 * t4) + 1); t7++)
                {
                  {
                    t9 = 30;
                    {
                      size_t rv_vl55 = 16;
                      {
                        asm volatile("vle32.v v1, (%0)" :  : "r"(&R[0][t5][t7 - 30][t9 - 30]) : "v1", "memory");
                        asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(bn_mean[t5])) : "v2", "memory");
                        asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
                        asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_invstd[0][t5])) : "v1", "memory");
                        asm volatile("vfmul.vv v2, v3, v1" :  :  : "v2", "memory");
                        asm volatile("vse32.v v2, (%0)" :  : "r"(&Xnorm[0][t5][t7 - 30][t9 - 30]) : "memory");
                        asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_gamma[t5])) : "v1", "memory");
                        asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
                        asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_beta[t5])) : "v1", "memory");
                        asm volatile("vfadd.vv v2, v3, v1" :  :  : "v2", "memory");
                        asm volatile("vse32.v v2, (%0)" :  : "r"(&Y[0][t5][t7 - 30][t9 - 30]) : "memory");
                      }
                    }
                    t9 += 16;
                  }
                }

              }
            }

          }
        }

      }
      {
        t4 = 19;
        if (t4 <= 22)
          asm volatile("vsetivli zero, 8, e32, m1, ta, ma" :  :  : "memory");
        for (; t4 <= 22; t4++)
        {
          {
            for (t5 = 32 * t2; t5 <= ((32 * t2) + 31); t5++)
            {
              {
                for (t7 = 2 * t4; t7 <= ((2 * t4) + 1); t7++)
                {
                  {
                    t9 = 30;
                    {
                      size_t rv_vl65 = 8;
                      {
                        asm volatile("vle32.v v1, (%0)" :  : "r"(&R[0][t5][t7 - 30][t9 - 30]) : "v1", "memory");
                        asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(bn_mean[t5])) : "v2", "memory");
                        asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
                        asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_invstd[0][t5])) : "v1", "memory");
                        asm volatile("vfmul.vv v2, v3, v1" :  :  : "v2", "memory");
                        asm volatile("vse32.v v2, (%0)" :  : "r"(&Xnorm[0][t5][t7 - 30][t9 - 30]) : "memory");
                        asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_gamma[t5])) : "v1", "memory");
                        asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
                        asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_beta[t5])) : "v1", "memory");
                        asm volatile("vfadd.vv v2, v3, v1" :  :  : "v2", "memory");
                        asm volatile("vse32.v v2, (%0)" :  : "r"(&Y[0][t5][t7 - 30][t9 - 30]) : "memory");
                      }
                    }
                    t9 += 8;
                  }
                  {
                    t9 = 38;
                    {
                      size_t rv_vl75 = 8;
                      {
                        asm volatile("vle32.v v1, (%0)" :  : "r"(&R[0][t5][t7 - 30][t9 - 30]) : "v1", "memory");
                        asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(bn_mean[t5])) : "v2", "memory");
                        asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
                        asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_invstd[0][t5])) : "v1", "memory");
                        asm volatile("vfmul.vv v2, v3, v1" :  :  : "v2", "memory");
                        asm volatile("vse32.v v2, (%0)" :  : "r"(&Xnorm[0][t5][t7 - 30][t9 - 30]) : "memory");
                        asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_gamma[t5])) : "v1", "memory");
                        asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
                        asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_beta[t5])) : "v1", "memory");
                        asm volatile("vfadd.vv v2, v3, v1" :  :  : "v2", "memory");
                        asm volatile("vse32.v v2, (%0)" :  : "r"(&Y[0][t5][t7 - 30][t9 - 30]) : "memory");
                        asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&Y[0][t5][(2 * t7) - 76][(2 * t9) - 76]), "r"((ptrdiff_t)(8)) : "v1", "memory");
                        asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&Y[0][t5][(2 * t7) - 75][(2 * t9) - 76]), "r"((ptrdiff_t)(8)) : "v2", "memory");
                        asm volatile("vmfle.vv v31, v2, v1" :  :  : "v31", "memory");
                        asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&Y[0][t5][(2 * t7) - 76][(2 * t9) - 75]), "r"((ptrdiff_t)(8)) : "v3", "memory");
                        asm volatile("vmfle.vv v30, v3, v1" :  :  : "v30", "memory");
                        asm volatile("vmand.mm v29, v31, v30" :  :  : "v29", "memory");
                        asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&Y[0][t5][(2 * t7) - 75][(2 * t9) - 75]), "r"((ptrdiff_t)(8)) : "v4", "memory");
                        asm volatile("vmfle.vv v30, v4, v1" :  :  : "v30", "memory");
                        asm volatile("vmand.mm v28, v29, v30" :  :  : "v28", "memory");
                        asm volatile("vmv.v.x v5, %0" :  : "r"((int32_t)(0)) : "v5", "memory");
                        asm volatile("vmfle.vv v30, v3, v2" :  :  : "v30", "memory");
                        asm volatile("vmfle.vv v29, v4, v2" :  :  : "v29", "memory");
                        asm volatile("vmand.mm v27, v30, v29" :  :  : "v27", "memory");
                        asm volatile("vmv.v.x v6, %0" :  : "r"((int32_t)(2)) : "v6", "memory");
                        asm volatile("vmfle.vv v30, v4, v3" :  :  : "v30", "memory");
                        asm volatile("vmv.v.x v7, %0" :  : "r"((int32_t)(1)) : "v7", "memory");
                        asm volatile("vmv.v.x v8, %0" :  : "r"((int32_t)(3)) : "v8", "memory");
                        asm volatile("vmmv.m v0, v30\n\tvmerge.vvm v9, v8, v7, v0" :  :  : "v0", "v9", "memory");
                        asm volatile("vmmv.m v0, v27\n\tvmerge.vvm v7, v9, v6, v0" :  :  : "v0", "v7", "memory");
                        asm volatile("vmmv.m v0, v28\n\tvmerge.vvm v6, v7, v5, v0" :  :  : "v0", "v6", "memory");
                        asm volatile("vse32.v v6, (%0)" :  : "r"(&PoolIdx[0][t5][t7 - 38][t9 - 38]) : "memory");
                        asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v5, v2, v1, v0" :  :  : "v0", "v5", "memory");
                        asm volatile("vmmv.m v0, v30\n\tvmerge.vvm v1, v4, v3, v0" :  :  : "v0", "v1", "memory");
                        asm volatile("vmfle.vv v31, v1, v5" :  :  : "v31", "memory");
                        asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v2, v1, v5, v0" :  :  : "v0", "v2", "memory");
                        asm volatile("vse32.v v2, (%0)" :  : "r"(&P[0][t5][t7 - 38][t9 - 38]) : "memory");
                      }
                    }
                    t9 += 8;
                  }
                }

              }
            }

          }
        }

      }
      for (t4 = 31; t4 <= 46; t4++)
      {
        for (t5 = 32 * t2; t5 <= ((32 * t2) + 31); t5++)
        {
          for (t7 = max(63, 2 * t4); t7 <= ((2 * t4) + 1); t7++)
          {
            bn_invstd[t7 - 62][t5] = bn_invstd[0][t5];
            {
              t9 = 30;
              if (t9 <= 37)
                asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
              for (; t9 <= 37; t9++)
              {
                {
                  t11 = 30;
                  {
                    size_t rv_vl109 = 16;
                    {
                      asm volatile("vle32.v v1, (%0)" :  : "r"(&R[t7 - 62][t5][t9 - 30][t11 - 30]) : "v1", "memory");
                      asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(bn_mean[t5])) : "v2", "memory");
                      asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
                      asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_invstd[t7 - 62][t5])) : "v1", "memory");
                      asm volatile("vfmul.vv v2, v3, v1" :  :  : "v2", "memory");
                      asm volatile("vse32.v v2, (%0)" :  : "r"(&Xnorm[t7 - 62][t5][t9 - 30][t11 - 30]) : "memory");
                      asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_gamma[t5])) : "v1", "memory");
                      asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
                      asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_beta[t5])) : "v1", "memory");
                      asm volatile("vfadd.vv v2, v3, v1" :  :  : "v2", "memory");
                      asm volatile("vse32.v v2, (%0)" :  : "r"(&Y[t7 - 62][t5][t9 - 30][t11 - 30]) : "memory");
                    }
                  }
                  t11 += 16;
                }
              }

            }
            {
              t9 = 38;
              if (t9 <= 45)
                asm volatile("vsetivli zero, 8, e32, m1, ta, ma" :  :  : "memory");
              for (; t9 <= 45; t9++)
              {
                {
                  t11 = 30;
                  {
                    size_t rv_vl119 = 8;
                    {
                      asm volatile("vle32.v v1, (%0)" :  : "r"(&R[t7 - 62][t5][t9 - 30][t11 - 30]) : "v1", "memory");
                      asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(bn_mean[t5])) : "v2", "memory");
                      asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
                      asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_invstd[t7 - 62][t5])) : "v1", "memory");
                      asm volatile("vfmul.vv v2, v3, v1" :  :  : "v2", "memory");
                      asm volatile("vse32.v v2, (%0)" :  : "r"(&Xnorm[t7 - 62][t5][t9 - 30][t11 - 30]) : "memory");
                      asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_gamma[t5])) : "v1", "memory");
                      asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
                      asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_beta[t5])) : "v1", "memory");
                      asm volatile("vfadd.vv v2, v3, v1" :  :  : "v2", "memory");
                      asm volatile("vse32.v v2, (%0)" :  : "r"(&Y[t7 - 62][t5][t9 - 30][t11 - 30]) : "memory");
                    }
                  }
                  t11 += 8;
                }
                {
                  t11 = 38;
                  {
                    size_t rv_vl129 = 8;
                    {
                      asm volatile("vle32.v v1, (%0)" :  : "r"(&R[t7 - 62][t5][t9 - 30][t11 - 30]) : "v1", "memory");
                      asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(bn_mean[t5])) : "v2", "memory");
                      asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
                      asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_invstd[t7 - 62][t5])) : "v1", "memory");
                      asm volatile("vfmul.vv v2, v3, v1" :  :  : "v2", "memory");
                      asm volatile("vse32.v v2, (%0)" :  : "r"(&Xnorm[t7 - 62][t5][t9 - 30][t11 - 30]) : "memory");
                      asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_gamma[t5])) : "v1", "memory");
                      asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
                      asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_beta[t5])) : "v1", "memory");
                      asm volatile("vfadd.vv v2, v3, v1" :  :  : "v2", "memory");
                      asm volatile("vse32.v v2, (%0)" :  : "r"(&Y[t7 - 62][t5][t9 - 30][t11 - 30]) : "memory");
                      asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&Y[t7 - 62][t5][(2 * t9) - 76][(2 * t11) - 76]), "r"((ptrdiff_t)(8)) : "v1", "memory");
                      asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&Y[t7 - 62][t5][(2 * t9) - 75][(2 * t11) - 76]), "r"((ptrdiff_t)(8)) : "v2", "memory");
                      asm volatile("vmfle.vv v31, v2, v1" :  :  : "v31", "memory");
                      asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&Y[t7 - 62][t5][(2 * t9) - 76][(2 * t11) - 75]), "r"((ptrdiff_t)(8)) : "v3", "memory");
                      asm volatile("vmfle.vv v30, v3, v1" :  :  : "v30", "memory");
                      asm volatile("vmand.mm v29, v31, v30" :  :  : "v29", "memory");
                      asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&Y[t7 - 62][t5][(2 * t9) - 75][(2 * t11) - 75]), "r"((ptrdiff_t)(8)) : "v4", "memory");
                      asm volatile("vmfle.vv v30, v4, v1" :  :  : "v30", "memory");
                      asm volatile("vmand.mm v28, v29, v30" :  :  : "v28", "memory");
                      asm volatile("vmv.v.x v5, %0" :  : "r"((int32_t)(0)) : "v5", "memory");
                      asm volatile("vmfle.vv v30, v3, v2" :  :  : "v30", "memory");
                      asm volatile("vmfle.vv v29, v4, v2" :  :  : "v29", "memory");
                      asm volatile("vmand.mm v27, v30, v29" :  :  : "v27", "memory");
                      asm volatile("vmv.v.x v6, %0" :  : "r"((int32_t)(2)) : "v6", "memory");
                      asm volatile("vmfle.vv v30, v4, v3" :  :  : "v30", "memory");
                      asm volatile("vmv.v.x v7, %0" :  : "r"((int32_t)(1)) : "v7", "memory");
                      asm volatile("vmv.v.x v8, %0" :  : "r"((int32_t)(3)) : "v8", "memory");
                      asm volatile("vmmv.m v0, v30\n\tvmerge.vvm v9, v8, v7, v0" :  :  : "v0", "v9", "memory");
                      asm volatile("vmmv.m v0, v27\n\tvmerge.vvm v7, v9, v6, v0" :  :  : "v0", "v7", "memory");
                      asm volatile("vmmv.m v0, v28\n\tvmerge.vvm v6, v7, v5, v0" :  :  : "v0", "v6", "memory");
                      asm volatile("vse32.v v6, (%0)" :  : "r"(&PoolIdx[t7 - 62][t5][t9 - 38][t11 - 38]) : "memory");
                      asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v5, v2, v1, v0" :  :  : "v0", "v5", "memory");
                      asm volatile("vmmv.m v0, v30\n\tvmerge.vvm v1, v4, v3, v0" :  :  : "v0", "v1", "memory");
                      asm volatile("vmfle.vv v31, v1, v5" :  :  : "v31", "memory");
                      asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v2, v1, v5, v0" :  :  : "v0", "v2", "memory");
                      asm volatile("vse32.v v2, (%0)" :  : "r"(&P[t7 - 62][t5][t9 - 38][t11 - 38]) : "memory");
                    }
                  }
                  t11 += 8;
                }
              }

            }
          }

        }

      }

    }

  }
}


