#include <math.h>
#include <stddef.h>
#include <stdint.h>
#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
#define floord(n,d) (((n)<0)?-((-(n)+(d)-1)/(d)):(n)/(d))
#define ceild(n,d) (((n)<0)?-((-(n))/(d)):((n)+(d)-1)/(d))
float I[32][64][326];
float W[64][64][3][3];
float bias[64];
float O[32][64][288];
float R[32][64][288];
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
                    long v_origin;
                    size_t rv_region5_vl;
                    {
                      rv_region5_vl = 16;
                    }
                    for (v_origin = 0; v_origin <= (0 + 272); v_origin += 16)
                    {
                      asm volatile("vfmv.v.f v0, %0" :  : "f"(bias[t5]) : "v0", "memory");
                      for (t9 = 0; t9 <= 63; t9++)
                      {
                        asm volatile("vle32.v v1, (%0)" :  : "r"(&I[t7][t9][v_origin]) : "v1", "memory");
                        asm volatile("vfmacc.vf v0, %0, v1" :  : "f"(W[t5][t9][0][0]) : "v0", "memory");
                        asm volatile("vle32.v v2, (%0)" :  : "r"(&I[t7][t9][18 + v_origin]) : "v2", "memory");
                        asm volatile("vfslide1down.vf v1, v1, %0" :  : "f"(*(&I[t7][t9][1 + v_origin]+rv_region5_vl-1)) : "v1", "memory");
                        asm volatile("vfmacc.vf v0, %0, v1" :  : "f"(W[t5][t9][0][1]) : "v0", "memory");
                        asm volatile("vfslide1down.vf v1, v1, %0" :  : "f"(*(&I[t7][t9][2 + v_origin]+rv_region5_vl-1)) : "v1", "memory");
                        asm volatile("vfmacc.vf v0, %0, v1" :  : "f"(W[t5][t9][0][2]) : "v0", "memory");
                        asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(W[t5][t9][1][0]) : "v0", "memory");
                        asm volatile("vle32.v v1, (%0)" :  : "r"(&I[t7][t9][36 + v_origin]) : "v1", "memory");
                        asm volatile("vfslide1down.vf v2, v2, %0" :  : "f"(*(&I[t7][t9][19 + v_origin]+rv_region5_vl-1)) : "v2", "memory");
                        asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(W[t5][t9][1][1]) : "v0", "memory");
                        asm volatile("vfslide1down.vf v2, v2, %0" :  : "f"(*(&I[t7][t9][20 + v_origin]+rv_region5_vl-1)) : "v2", "memory");
                        asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(W[t5][t9][1][2]) : "v0", "memory");
                        asm volatile("vfmacc.vf v0, %0, v1" :  : "f"(W[t5][t9][2][0]) : "v0", "memory");
                        asm volatile("vfslide1down.vf v1, v1, %0" :  : "f"(*(&I[t7][t9][37 + v_origin]+rv_region5_vl-1)) : "v1", "memory");
                        asm volatile("vfmacc.vf v0, %0, v1" :  : "f"(W[t5][t9][2][1]) : "v0", "memory");
                        asm volatile("vfslide1down.vf v1, v1, %0" :  : "f"(*(&I[t7][t9][38 + v_origin]+rv_region5_vl-1)) : "v1", "memory");
                        asm volatile("vfmacc.vf v0, %0, v1" :  : "f"(W[t5][t9][2][2]) : "v0", "memory");
                      }

                      asm volatile("vse32.v v0, (%0)" :  : "r"(&O[t7][t5][v_origin]) : "memory");
                      asm volatile("vfmax.vf v0, v0, %0" :  : "f"(0.0f) : "v0", "memory");
                      asm volatile("vse32.v v0, (%0)" :  : "r"(&R[t7][t5][v_origin]) : "memory");
                    }

                  }
                  {
                    long v_origin;
                    size_t rv_region6_vl;
                    {
                      rv_region6_vl = 16;
                    }
                    asm volatile("vfmv.s.f v0, %0" :  : "f"(bn_sum[t5]) : "v0", "memory");
                    for (t9 = 0; t9 <= 15; t9++)
                    {
                      for (v_origin = 15 * t9; v_origin < ((15 * t9) + 16); v_origin += 16)
                      {
                        asm volatile("vle32.v v1, (%0)" :  : "r"(&R[t7][t5][v_origin + (3 * t9)]) : "v1", "memory");
                        asm volatile("vfredosum.vs v0, v1, v0" :  :  : "v0", "memory");
                      }

                    }

                    asm volatile("vfmv.f.s %0, v0" : "=f"(bn_sum[t5]) :  : "memory");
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
              size_t rv_vl7 = 16;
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
              size_t rv_vl11 = 16;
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
                  size_t rv_region19_vl;
                  {
                    rv_region19_vl = 16;
                  }
                  asm volatile("vfmv.s.f v0, %0" :  : "f"(bn_sqsum[t5]) : "v0", "memory");
                  for (t9 = 0; t9 <= 15; t9++)
                  {
                    for (v_origin = 15 * t9; v_origin < ((15 * t9) + 16); v_origin += 16)
                    {
                      asm volatile("vle32.v v1, (%0)" :  : "r"(&R[(-31) + t7][t5][v_origin + (3 * t9)]) : "v1", "memory");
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
              size_t rv_vl20 = 16;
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
        t4 = 0;
        if (t4 <= 7)
          asm volatile("vsetivli zero, 2, e32, m1, ta, ma" :  :  : "memory");
        for (; t4 <= 7; t4++)
        {
          {
            for (t5 = 32 * t2; t5 <= ((32 * t2) + 31); t5++)
            {
              {
                t7 = 2 * t4;
                {
                  size_t rv_vl24 = 2;
                  {
                    asm volatile("vle32.v v1, (%0)" :  : "r"(&R[0][t5][t7]) : "v1", "memory");
                    asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(bn_mean[t5])) : "v2", "memory");
                    asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
                    asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_invstd[0][t5])) : "v1", "memory");
                    asm volatile("vfmul.vv v2, v3, v1" :  :  : "v2", "memory");
                    asm volatile("vse32.v v2, (%0)" :  : "r"(&Xnorm[0][t5][0][t7]) : "memory");
                    asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_gamma[t5])) : "v1", "memory");
                    asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
                    asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_beta[t5])) : "v1", "memory");
                    asm volatile("vfadd.vv v2, v3, v1" :  :  : "v2", "memory");
                    asm volatile("vse32.v v2, (%0)" :  : "r"(&Y[0][t5][0][t7]) : "memory");
                  }
                }
                t7 += 2;
              }
            }

          }
        }

      }
      for (t4 = 0; t4 <= 7; t4++)
      {
        if (t4 >= 1)
        {
          for (t5 = 32 * t2; t5 <= ((32 * t2) + 31); t5++)
          {
            Xnorm[0][t5][2 * t4][0] = (R[0][t5][(18 * 2) * t4] - bn_mean[t5]) * bn_invstd[0][t5];
            Y[0][t5][2 * t4][0] = (bn_gamma[t5] * Xnorm[0][t5][2 * t4][0]) + bn_beta[t5];
            {
              t9 = 1;
              {
                size_t rv_vl34 = 15;
                asm volatile("vsetivli zero, 15, e32, m1, ta, ma" :  :  : "memory");
                {
                  asm volatile("vle32.v v1, (%0)" :  : "r"(&R[0][t5][((18 * 2) * t4) + t9]) : "v1", "memory");
                  asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(bn_mean[t5])) : "v2", "memory");
                  asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
                  asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_invstd[0][t5])) : "v1", "memory");
                  asm volatile("vfmul.vv v2, v3, v1" :  :  : "v2", "memory");
                  asm volatile("vse32.v v2, (%0)" :  : "r"(&Xnorm[0][t5][2 * t4][t9]) : "memory");
                  asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_gamma[t5])) : "v1", "memory");
                  asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
                  asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_beta[t5])) : "v1", "memory");
                  asm volatile("vfadd.vv v2, v3, v1" :  :  : "v2", "memory");
                  asm volatile("vse32.v v2, (%0)" :  : "r"(&Y[0][t5][2 * t4][t9]) : "memory");
                }
              }
              t9 += 15;
            }
            Xnorm[0][t5][(2 * t4) + 1][0] = (R[0][t5][18 * ((2 * t4) + 1)] - bn_mean[t5]) * bn_invstd[0][t5];
            Y[0][t5][(2 * t4) + 1][0] = (bn_gamma[t5] * Xnorm[0][t5][(2 * t4) + 1][0]) + bn_beta[t5];
            {
              t9 = 1;
              {
                size_t rv_vl44 = 15;
                {
                  asm volatile("vle32.v v1, (%0)" :  : "r"(&R[0][t5][(18 * ((2 * t4) + 1)) + t9]) : "v1", "memory");
                  asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(bn_mean[t5])) : "v2", "memory");
                  asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
                  asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_invstd[0][t5])) : "v1", "memory");
                  asm volatile("vfmul.vv v2, v3, v1" :  :  : "v2", "memory");
                  asm volatile("vse32.v v2, (%0)" :  : "r"(&Xnorm[0][t5][(2 * t4) + 1][t9]) : "memory");
                  asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_gamma[t5])) : "v1", "memory");
                  asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
                  asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_beta[t5])) : "v1", "memory");
                  asm volatile("vfadd.vv v2, v3, v1" :  :  : "v2", "memory");
                  asm volatile("vse32.v v2, (%0)" :  : "r"(&Y[0][t5][(2 * t4) + 1][t9]) : "memory");
                }
                {
                  int rv_saved54 = t9;
                  t9 += (t9 % 2) == 0;
                  size_t rv_vl55 = 8;
                  asm volatile("vsetivli zero, 8, e32, m1, ta, ma" :  :  : "memory");
                  {
                    asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&Y[0][t5][((2 * t4) + 1) - 1][t9 - 1]), "r"((ptrdiff_t)(8)) : "v1", "memory");
                    asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&Y[0][t5][(2 * t4) + 1][t9 - 1]), "r"((ptrdiff_t)(8)) : "v2", "memory");
                    asm volatile("vmfle.vv v31, v2, v1" :  :  : "v31", "memory");
                    asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&Y[0][t5][((2 * t4) + 1) - 1][t9]), "r"((ptrdiff_t)(8)) : "v3", "memory");
                    asm volatile("vmfle.vv v30, v3, v1" :  :  : "v30", "memory");
                    asm volatile("vmand.mm v29, v31, v30" :  :  : "v29", "memory");
                    asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&Y[0][t5][(2 * t4) + 1][t9]), "r"((ptrdiff_t)(8)) : "v4", "memory");
                    asm volatile("vmfle.vv v31, v4, v1" :  :  : "v31", "memory");
                    asm volatile("vmand.mm v30, v29, v31" :  :  : "v30", "memory");
                    asm volatile("vmv.v.x v1, %0" :  : "r"((int32_t)(0)) : "v1", "memory");
                    asm volatile("vmfle.vv v31, v3, v2" :  :  : "v31", "memory");
                    asm volatile("vmfle.vv v29, v4, v2" :  :  : "v29", "memory");
                    asm volatile("vmand.mm v28, v31, v29" :  :  : "v28", "memory");
                    asm volatile("vmv.v.x v2, %0" :  : "r"((int32_t)(2)) : "v2", "memory");
                    asm volatile("vmfle.vv v31, v4, v3" :  :  : "v31", "memory");
                    asm volatile("vmv.v.x v3, %0" :  : "r"((int32_t)(1)) : "v3", "memory");
                    asm volatile("vmv.v.x v4, %0" :  : "r"((int32_t)(3)) : "v4", "memory");
                    asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v5, v4, v3, v0" :  :  : "v0", "v5", "memory");
                    asm volatile("vmmv.m v0, v28\n\tvmerge.vvm v3, v5, v2, v0" :  :  : "v0", "v3", "memory");
                    asm volatile("vmmv.m v0, v30\n\tvmerge.vvm v2, v3, v1, v0" :  :  : "v0", "v2", "memory");
                    asm volatile("vse32.v v2, (%0)" :  : "r"(&PoolIdx[0][t5][(((2 * t4) + 1) - 1) / 2][(t9 - 1) / 2]) : "memory");
                  }
                  t9 = rv_saved54;
                }
                {
                  int rv_saved76 = t9;
                  t9 += (t9 % 2) == 0;
                  size_t rv_vl77 = 8;
                  {
                    asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&Y[0][t5][((2 * t4) + 1) - 1][t9 - 1]), "r"((ptrdiff_t)(8)) : "v1", "memory");
                    asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&Y[0][t5][(2 * t4) + 1][t9 - 1]), "r"((ptrdiff_t)(8)) : "v2", "memory");
                    asm volatile("vmfle.vv v31, v2, v1" :  :  : "v31", "memory");
                    asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
                    asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&Y[0][t5][((2 * t4) + 1) - 1][t9]), "r"((ptrdiff_t)(8)) : "v1", "memory");
                    asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&Y[0][t5][(2 * t4) + 1][t9]), "r"((ptrdiff_t)(8)) : "v2", "memory");
                    asm volatile("vmfle.vv v31, v2, v1" :  :  : "v31", "memory");
                    asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v4, v2, v1, v0" :  :  : "v0", "v4", "memory");
                    asm volatile("vmfle.vv v31, v4, v3" :  :  : "v31", "memory");
                    asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v1, v4, v3, v0" :  :  : "v0", "v1", "memory");
                    asm volatile("vse32.v v1, (%0)" :  : "r"(&P[0][t5][(((2 * t4) + 1) - 1) / 2][(t9 - 1) / 2]) : "memory");
                  }
                  t9 = rv_saved76;
                }
              }
              t9 += 15;
            }
          }

        }
        if (t4 == 0)
        {
          for (t5 = 32 * t2; t5 <= ((32 * t2) + 31); t5++)
          {
            Xnorm[0][t5][1][0] = (R[0][t5][18 * 1] - bn_mean[t5]) * bn_invstd[0][t5];
            Y[0][t5][1][0] = (bn_gamma[t5] * Xnorm[0][t5][1][0]) + bn_beta[t5];
            {
              t9 = 1;
              {
                size_t rv_vl88 = 15;
                asm volatile("vsetivli zero, 15, e32, m1, ta, ma" :  :  : "memory");
                {
                  asm volatile("vle32.v v1, (%0)" :  : "r"(&R[0][t5][(18 * 1) + t9]) : "v1", "memory");
                  asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(bn_mean[t5])) : "v2", "memory");
                  asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
                  asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_invstd[0][t5])) : "v1", "memory");
                  asm volatile("vfmul.vv v2, v3, v1" :  :  : "v2", "memory");
                  asm volatile("vse32.v v2, (%0)" :  : "r"(&Xnorm[0][t5][1][t9]) : "memory");
                  asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_gamma[t5])) : "v1", "memory");
                  asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
                  asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_beta[t5])) : "v1", "memory");
                  asm volatile("vfadd.vv v2, v3, v1" :  :  : "v2", "memory");
                  asm volatile("vse32.v v2, (%0)" :  : "r"(&Y[0][t5][1][t9]) : "memory");
                }
                {
                  int rv_saved98 = t9;
                  t9 += (t9 % 2) == 0;
                  size_t rv_vl99 = 8;
                  asm volatile("vsetivli zero, 8, e32, m1, ta, ma" :  :  : "memory");
                  {
                    asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&Y[0][t5][1 - 1][t9 - 1]), "r"((ptrdiff_t)(8)) : "v1", "memory");
                    asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&Y[0][t5][1][t9 - 1]), "r"((ptrdiff_t)(8)) : "v2", "memory");
                    asm volatile("vmfle.vv v31, v2, v1" :  :  : "v31", "memory");
                    asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&Y[0][t5][1 - 1][t9]), "r"((ptrdiff_t)(8)) : "v3", "memory");
                    asm volatile("vmfle.vv v30, v3, v1" :  :  : "v30", "memory");
                    asm volatile("vmand.mm v29, v31, v30" :  :  : "v29", "memory");
                    asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&Y[0][t5][1][t9]), "r"((ptrdiff_t)(8)) : "v4", "memory");
                    asm volatile("vmfle.vv v31, v4, v1" :  :  : "v31", "memory");
                    asm volatile("vmand.mm v30, v29, v31" :  :  : "v30", "memory");
                    asm volatile("vmv.v.x v1, %0" :  : "r"((int32_t)(0)) : "v1", "memory");
                    asm volatile("vmfle.vv v31, v3, v2" :  :  : "v31", "memory");
                    asm volatile("vmfle.vv v29, v4, v2" :  :  : "v29", "memory");
                    asm volatile("vmand.mm v28, v31, v29" :  :  : "v28", "memory");
                    asm volatile("vmv.v.x v2, %0" :  : "r"((int32_t)(2)) : "v2", "memory");
                    asm volatile("vmfle.vv v31, v4, v3" :  :  : "v31", "memory");
                    asm volatile("vmv.v.x v3, %0" :  : "r"((int32_t)(1)) : "v3", "memory");
                    asm volatile("vmv.v.x v4, %0" :  : "r"((int32_t)(3)) : "v4", "memory");
                    asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v5, v4, v3, v0" :  :  : "v0", "v5", "memory");
                    asm volatile("vmmv.m v0, v28\n\tvmerge.vvm v3, v5, v2, v0" :  :  : "v0", "v3", "memory");
                    asm volatile("vmmv.m v0, v30\n\tvmerge.vvm v2, v3, v1, v0" :  :  : "v0", "v2", "memory");
                    asm volatile("vse32.v v2, (%0)" :  : "r"(&PoolIdx[0][t5][(1 - 1) / 2][(t9 - 1) / 2]) : "memory");
                  }
                  t9 = rv_saved98;
                }
                {
                  int rv_saved120 = t9;
                  t9 += (t9 % 2) == 0;
                  size_t rv_vl121 = 8;
                  {
                    asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&Y[0][t5][1 - 1][t9 - 1]), "r"((ptrdiff_t)(8)) : "v1", "memory");
                    asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&Y[0][t5][1][t9 - 1]), "r"((ptrdiff_t)(8)) : "v2", "memory");
                    asm volatile("vmfle.vv v31, v2, v1" :  :  : "v31", "memory");
                    asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
                    asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&Y[0][t5][1 - 1][t9]), "r"((ptrdiff_t)(8)) : "v1", "memory");
                    asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&Y[0][t5][1][t9]), "r"((ptrdiff_t)(8)) : "v2", "memory");
                    asm volatile("vmfle.vv v31, v2, v1" :  :  : "v31", "memory");
                    asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v4, v2, v1, v0" :  :  : "v0", "v4", "memory");
                    asm volatile("vmfle.vv v31, v4, v3" :  :  : "v31", "memory");
                    asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v1, v4, v3, v0" :  :  : "v0", "v1", "memory");
                    asm volatile("vse32.v v1, (%0)" :  : "r"(&P[0][t5][(1 - 1) / 2][(t9 - 1) / 2]) : "memory");
                  }
                  t9 = rv_saved120;
                }
              }
              t9 += 15;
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
              size_t rv_vl132 = 16;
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
      for (t4 = 31; t4 <= 46; t4++)
      {
        for (t5 = 32 * t2; t5 <= ((32 * t2) + 31); t5++)
        {
          for (t7 = max(63, 2 * t4); t7 <= ((2 * t4) + 1); t7++)
          {
            bn_invstd[t7 - 62][t5] = bn_invstd[0][t5];
            {
              t9 = 0;
              {
                size_t rv_vl142 = 16;
                asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
                {
                  asm volatile("vle32.v v1, (%0)" :  : "r"(&R[t7 - 62][t5][t9]) : "v1", "memory");
                  asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(bn_mean[t5])) : "v2", "memory");
                  asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
                  asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_invstd[t7 - 62][t5])) : "v1", "memory");
                  asm volatile("vfmul.vv v2, v3, v1" :  :  : "v2", "memory");
                  asm volatile("vse32.v v2, (%0)" :  : "r"(&Xnorm[t7 - 62][t5][0][t9]) : "memory");
                  asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_gamma[t5])) : "v1", "memory");
                  asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
                  asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_beta[t5])) : "v1", "memory");
                  asm volatile("vfadd.vv v2, v3, v1" :  :  : "v2", "memory");
                  asm volatile("vse32.v v2, (%0)" :  : "r"(&Y[t7 - 62][t5][0][t9]) : "memory");
                }
              }
              t9 += 16;
            }
            for (t9 = 1; t9 <= 15; t9++)
            {
              Xnorm[t7 - 62][t5][t9][0] = (R[t7 - 62][t5][18 * t9] - bn_mean[t5]) * bn_invstd[t7 - 62][t5];
              Y[t7 - 62][t5][t9][0] = (bn_gamma[t5] * Xnorm[t7 - 62][t5][t9][0]) + bn_beta[t5];
              {
                t11 = 1;
                {
                  size_t rv_vl152 = 15;
                  asm volatile("vsetivli zero, 15, e32, m1, ta, ma" :  :  : "memory");
                  {
                    asm volatile("vle32.v v1, (%0)" :  : "r"(&R[t7 - 62][t5][(18 * t9) + t11]) : "v1", "memory");
                    asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(bn_mean[t5])) : "v2", "memory");
                    asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
                    asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_invstd[t7 - 62][t5])) : "v1", "memory");
                    asm volatile("vfmul.vv v2, v3, v1" :  :  : "v2", "memory");
                    asm volatile("vse32.v v2, (%0)" :  : "r"(&Xnorm[t7 - 62][t5][t9][t11]) : "memory");
                    asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_gamma[t5])) : "v1", "memory");
                    asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
                    asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_beta[t5])) : "v1", "memory");
                    asm volatile("vfadd.vv v2, v3, v1" :  :  : "v2", "memory");
                    asm volatile("vse32.v v2, (%0)" :  : "r"(&Y[t7 - 62][t5][t9][t11]) : "memory");
                  }
                  if (((t9 + 1) % 2) == 0)
                  {
                    {
                      int rv_saved162 = t11;
                      t11 += (t11 % 2) == 0;
                      size_t rv_vl163 = 8;
                      asm volatile("vsetivli zero, 8, e32, m1, ta, ma" :  :  : "memory");
                      {
                        asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&Y[t7 - 62][t5][t9 - 1][t11 - 1]), "r"((ptrdiff_t)(8)) : "v1", "memory");
                        asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&Y[t7 - 62][t5][t9][t11 - 1]), "r"((ptrdiff_t)(8)) : "v2", "memory");
                        asm volatile("vmfle.vv v31, v2, v1" :  :  : "v31", "memory");
                        asm volatile("vlse32.v v3, (%0), %1" :  : "r"(&Y[t7 - 62][t5][t9 - 1][t11]), "r"((ptrdiff_t)(8)) : "v3", "memory");
                        asm volatile("vmfle.vv v30, v3, v1" :  :  : "v30", "memory");
                        asm volatile("vmand.mm v29, v31, v30" :  :  : "v29", "memory");
                        asm volatile("vlse32.v v4, (%0), %1" :  : "r"(&Y[t7 - 62][t5][t9][t11]), "r"((ptrdiff_t)(8)) : "v4", "memory");
                        asm volatile("vmfle.vv v31, v4, v1" :  :  : "v31", "memory");
                        asm volatile("vmand.mm v30, v29, v31" :  :  : "v30", "memory");
                        asm volatile("vmv.v.x v1, %0" :  : "r"((int32_t)(0)) : "v1", "memory");
                        asm volatile("vmfle.vv v31, v3, v2" :  :  : "v31", "memory");
                        asm volatile("vmfle.vv v29, v4, v2" :  :  : "v29", "memory");
                        asm volatile("vmand.mm v28, v31, v29" :  :  : "v28", "memory");
                        asm volatile("vmv.v.x v2, %0" :  : "r"((int32_t)(2)) : "v2", "memory");
                        asm volatile("vmfle.vv v31, v4, v3" :  :  : "v31", "memory");
                        asm volatile("vmv.v.x v3, %0" :  : "r"((int32_t)(1)) : "v3", "memory");
                        asm volatile("vmv.v.x v4, %0" :  : "r"((int32_t)(3)) : "v4", "memory");
                        asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v5, v4, v3, v0" :  :  : "v0", "v5", "memory");
                        asm volatile("vmmv.m v0, v28\n\tvmerge.vvm v3, v5, v2, v0" :  :  : "v0", "v3", "memory");
                        asm volatile("vmmv.m v0, v30\n\tvmerge.vvm v2, v3, v1, v0" :  :  : "v0", "v2", "memory");
                        asm volatile("vse32.v v2, (%0)" :  : "r"(&PoolIdx[t7 - 62][t5][(t9 - 1) / 2][(t11 - 1) / 2]) : "memory");
                      }
                      t11 = rv_saved162;
                    }
                  }
                  if (((t9 + 1) % 2) == 0)
                  {
                    {
                      int rv_saved184 = t11;
                      t11 += (t11 % 2) == 0;
                      size_t rv_vl185 = 8;
                      asm volatile("vsetivli zero, 8, e32, m1, ta, ma" :  :  : "memory");
                      {
                        asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&Y[t7 - 62][t5][t9 - 1][t11 - 1]), "r"((ptrdiff_t)(8)) : "v1", "memory");
                        asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&Y[t7 - 62][t5][t9][t11 - 1]), "r"((ptrdiff_t)(8)) : "v2", "memory");
                        asm volatile("vmfle.vv v31, v2, v1" :  :  : "v31", "memory");
                        asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v3, v2, v1, v0" :  :  : "v0", "v3", "memory");
                        asm volatile("vlse32.v v1, (%0), %1" :  : "r"(&Y[t7 - 62][t5][t9 - 1][t11]), "r"((ptrdiff_t)(8)) : "v1", "memory");
                        asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&Y[t7 - 62][t5][t9][t11]), "r"((ptrdiff_t)(8)) : "v2", "memory");
                        asm volatile("vmfle.vv v31, v2, v1" :  :  : "v31", "memory");
                        asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v4, v2, v1, v0" :  :  : "v0", "v4", "memory");
                        asm volatile("vmfle.vv v31, v4, v3" :  :  : "v31", "memory");
                        asm volatile("vmmv.m v0, v31\n\tvmerge.vvm v1, v4, v3, v0" :  :  : "v0", "v1", "memory");
                        asm volatile("vse32.v v1, (%0)" :  : "r"(&P[t7 - 62][t5][(t9 - 1) / 2][(t11 - 1) / 2]) : "memory");
                      }
                      t11 = rv_saved184;
                    }
                  }
                }
                t11 += 15;
              }
            }

          }

        }

      }

    }

  }
}


