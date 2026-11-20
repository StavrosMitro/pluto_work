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
  int s1;
  int s2;
  int s3;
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
  register int lbv;
  register int ubv;
  for (t5 = 0; t5 <= 511; t5++)
  {
    invstd[t5] = 1.0f / sqrtf(running_var[t5] + 0.00001);
  }

  for (t5 = 0; t5 <= 511; t5++)
  {
    {
      t7 = 0;
      {
        if ((t7 + 15) <= 31)
          asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
        for (; (t7 + 15) <= 31; t7 += 16)
        {
          size_t rv_vl1 = 16;
          {
            asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_gamma[t5])) : "v1", "memory");
            asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[t7][0][0][t5]), "r"((ptrdiff_t)(2048)) : "v2", "memory");
            asm volatile("vfmv.v.f v3, %0" :  : "f"((float)(running_mean[t5])) : "v3", "memory");
            asm volatile("vfsub.vv v4, v2, v3" :  :  : "v4", "memory");
            asm volatile("vfmul.vv v2, v1, v4" :  :  : "v2", "memory");
            asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(invstd[t5])) : "v1", "memory");
            asm volatile("vfmul.vv v3, v2, v1" :  :  : "v3", "memory");
            asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_beta[t5])) : "v1", "memory");
            asm volatile("vfadd.vv v2, v3, v1" :  :  : "v2", "memory");
            asm volatile("vsse32.v v2, (%0), %1" :  : "r"(&Y[t7][0][0][t5]), "r"((ptrdiff_t)(2048)) : "memory");
          }
        }

      }
      if (t7 <= 31)
      {
        size_t rv_vl1;
        asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl1) : "r"((size_t)((((31)-t7)/1+1))) : "memory");
        {
          asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_gamma[t5])) : "v1", "memory");
          asm volatile("vlse32.v v2, (%0), %1" :  : "r"(&I[t7][0][0][t5]), "r"((ptrdiff_t)(2048)) : "v2", "memory");
          asm volatile("vfmv.v.f v3, %0" :  : "f"((float)(running_mean[t5])) : "v3", "memory");
          asm volatile("vfsub.vv v4, v2, v3" :  :  : "v4", "memory");
          asm volatile("vfmul.vv v2, v1, v4" :  :  : "v2", "memory");
          asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(invstd[t5])) : "v1", "memory");
          asm volatile("vfmul.vv v3, v2, v1" :  :  : "v3", "memory");
          asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(bn_beta[t5])) : "v1", "memory");
          asm volatile("vfadd.vv v2, v3, v1" :  :  : "v2", "memory");
          asm volatile("vsse32.v v2, (%0), %1" :  : "r"(&Y[t7][0][0][t5]), "r"((ptrdiff_t)(2048)) : "memory");
        }
        t7 += ((int) rv_vl1) * 1;
      }
    }
  }

}


