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
  int s1;
  int s2;
  int s3;
  int s4;
  int s5;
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
  register int lbv;
  register int ubv;
  for (t2 = 0; t2 <= 1; t2++)
  {
    for (t9 = 32 * t2; t9 <= ((32 * t2) + 31); t9++)
    {
      invstd[t9] = 1.0f / sqrtf(running_var[t9] + 0.00001);
    }

    for (t6 = 0; t6 <= 1; t6++)
    {
      for (t9 = 32 * t2; t9 <= ((32 * t2) + 31); t9++)
      {
        for (t11 = 0; t11 <= 15; t11++)
        {
          for (t13 = 8 * t6; t13 <= ((8 * t6) + 7); t13++)
          {
            {
              t15 = 0;
              {
                if ((t15 + 15) <= 31)
                  asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
                for (; (t15 + 15) <= 31; t15 += 16)
                {
                  size_t rv_vl1 = 16;
                  {
                    asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_gamma[t9])) : "v1", "memory");
                    asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[t15][t11][t13][t9]), "r"((ptrdiff_t)(65536)) : "v2", "memory");
                    asm volatile("vfmv.v.f v3, %0" :  : "f"((float)(running_mean[t9])) : "v3", "memory");
                    asm volatile("vfsub.vv v4, v2, v3" :  :  : "v4", "memory");
                    asm volatile("vfmul.vv v2, v1, v4" :  :  : "v2", "memory");
                    asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(invstd[t9])) : "v1", "memory");
                    asm volatile("vfmul.vv v3, v2, v1" :  :  : "v3", "memory");
                    asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_beta[t9])) : "v1", "memory");
                    asm volatile("vfadd.vv v2, v3, v1" :  :  : "v2", "memory");
                    asm volatile("vsse32.v v2, (%0), %1" :  : "r"(&Y[t15][t11][t13][t9]), "r"((ptrdiff_t)(65536)) : "memory");
                  }
                }

              }
              if (t15 <= 31)
              {
                size_t rv_vl1;
                asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl1) : "r"((size_t)((((31)-t15)/1+1))) : "memory");
                {
                  asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_gamma[t9])) : "v1", "memory");
                  asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[t15][t11][t13][t9]), "r"((ptrdiff_t)(65536)) : "v2", "memory");
                  asm volatile("vfmv.v.f v3, %0" :  : "f"((float)(running_mean[t9])) : "v3", "memory");
                  asm volatile("vfsub.vv v4, v2, v3" :  :  : "v4", "memory");
                  asm volatile("vfmul.vv v2, v1, v4" :  :  : "v2", "memory");
                  asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(invstd[t9])) : "v1", "memory");
                  asm volatile("vfmul.vv v3, v2, v1" :  :  : "v3", "memory");
                  asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_beta[t9])) : "v1", "memory");
                  asm volatile("vfadd.vv v2, v3, v1" :  :  : "v2", "memory");
                  asm volatile("vsse32.v v2, (%0), %1" :  : "r"(&Y[t15][t11][t13][t9]), "r"((ptrdiff_t)(65536)) : "memory");
                }
                t15 += ((int) rv_vl1) * 1;
              }
            }
          }

        }

      }

    }

  }

}


