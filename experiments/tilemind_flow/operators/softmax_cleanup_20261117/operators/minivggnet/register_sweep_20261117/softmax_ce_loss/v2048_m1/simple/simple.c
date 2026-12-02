#include <math.h>
#include <stddef.h>
#include <stdint.h>
#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
#define floord(n,d) (((n)<0)?-((-(n)+(d)-1)/(d)):(n)/(d))
#define ceild(n,d) (((n)<0)?-((-(n))/(d)):((n)+(d)-1)/(d))
float I[32][100];
float Y[32][100];
float DX[32][100];
float maximum[32];
float total[32];
float inverse[32];
int labels[32];
float loss[1];
void kernel(void)
{
  int lbv;
  int operator_batch;
  int t1;
  int t2;
  int t3;
  int t4;
  int ubv;
  loss[0] = 0.0f;
  for (operator_batch = 0; operator_batch < 32; operator_batch++)
  {
    {
      maximum[operator_batch] = I[operator_batch][0];
      {
        {
          {
            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :  : "r"((size_t)64) : "memory");
            asm volatile("vfmv.s.f v31, %0" :  : "f"(maximum[operator_batch]) : "v31", "memory");
            {
              t4 = 0;
              {
                for (; (t4 + 63) <= 98; t4 += 64)
                {
                  size_t rv_vl1 = 64;
                  {
                    asm volatile("vle32.v v1, (%0)" :  : "r"(&I[operator_batch][1 + t4]) : "v1", "memory");
                    asm volatile("vfredmax.vs v31, v1, v31" :  :  : "v31", "memory");
                  }
                }

              }
              {
                size_t rv_vl1 = 35;
                asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :  : "r"((size_t)35) : "memory");
                {
                  asm volatile("vle32.v v1, (%0)" :  : "r"(&I[operator_batch][1 + t4]) : "v1", "memory");
                  asm volatile("vfredmax.vs v31, v1, v31" :  :  : "v31", "memory");
                }
              }
              t4 += 35;
            }
            asm volatile("vfmv.f.s %0, v31" : "=f"(maximum[operator_batch]) :  : "memory");
          }
        }
      }
    }
    {
      {
        {
          t4 = 0;
          {
            if ((t4 + 63) <= 99)
              asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :  : "r"((size_t)64) : "memory");
            for (; (t4 + 63) <= 99; t4 += 64)
            {
              size_t rv_vl4 = 64;
              {
                asm volatile("vle32.v v1, (%0)" :  : "r"(&I[operator_batch][t4]) : "v1", "memory");
                asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(maximum[operator_batch])) : "v2", "memory");
                asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
                asm volatile("vfmin.vf v2, v3, %0\n\tvfmax.vf v2, v2, %1\n\tvfmul.vf v4, v2, %2\n\tvfadd.vf v4, v4, %3\n\tvfcvt.rtz.x.f.v v8, v4\n\tvfcvt.f.x.v v5, v8\n\tvmflt.vv v0, v4, v5\n\tvfsub.vf v6, v5, %4\n\tvmerge.vvm v4, v5, v6, v0\n\tvfmul.vf v5, v4, %5\n\tvfsub.vv v2, v2, v5\n\tvfmul.vf v5, v4, %6\n\tvfsub.vv v2, v2, v5\n\tvfmul.vv v6, v2, v2\n\tvfmv.v.f v7, %7\n\tvfmul.vv v7, v7, v2\n\tvfadd.vf v7, v7, %8\n\tvfmul.vv v7, v7, v2\n\tvfadd.vf v7, v7, %9\n\tvfmul.vv v7, v7, v2\n\tvfadd.vf v7, v7, %10\n\tvfmul.vv v7, v7, v2\n\tvfadd.vf v7, v7, %11\n\tvfmul.vv v7, v7, v2\n\tvfadd.vf v7, v7, %12\n\tvfmul.vv v7, v7, v6\n\tvfadd.vv v7, v7, v2\n\tvfadd.vf v7, v7, %4\n\tvfcvt.rtz.x.f.v v8, v4\n\tvadd.vx v8, v8, %13\n\tvsll.vi v8, v8, 23\n\tvfmul.vv v1, v7, v8" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v1", "v2", "v4", "v5", "v6", "v7", "v8", "memory");
                asm volatile("vse32.v v1, (%0)" :  : "r"(&Y[operator_batch][t4]) : "memory");
              }
            }

          }
          {
            size_t rv_vl4 = 36;
            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :  : "r"((size_t)36) : "memory");
            {
              asm volatile("vle32.v v1, (%0)" :  : "r"(&I[operator_batch][t4]) : "v1", "memory");
              asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(maximum[operator_batch])) : "v2", "memory");
              asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
              asm volatile("vfmin.vf v2, v3, %0\n\tvfmax.vf v2, v2, %1\n\tvfmul.vf v4, v2, %2\n\tvfadd.vf v4, v4, %3\n\tvfcvt.rtz.x.f.v v8, v4\n\tvfcvt.f.x.v v5, v8\n\tvmflt.vv v0, v4, v5\n\tvfsub.vf v6, v5, %4\n\tvmerge.vvm v4, v5, v6, v0\n\tvfmul.vf v5, v4, %5\n\tvfsub.vv v2, v2, v5\n\tvfmul.vf v5, v4, %6\n\tvfsub.vv v2, v2, v5\n\tvfmul.vv v6, v2, v2\n\tvfmv.v.f v7, %7\n\tvfmul.vv v7, v7, v2\n\tvfadd.vf v7, v7, %8\n\tvfmul.vv v7, v7, v2\n\tvfadd.vf v7, v7, %9\n\tvfmul.vv v7, v7, v2\n\tvfadd.vf v7, v7, %10\n\tvfmul.vv v7, v7, v2\n\tvfadd.vf v7, v7, %11\n\tvfmul.vv v7, v7, v2\n\tvfadd.vf v7, v7, %12\n\tvfmul.vv v7, v7, v6\n\tvfadd.vv v7, v7, v2\n\tvfadd.vf v7, v7, %4\n\tvfcvt.rtz.x.f.v v8, v4\n\tvadd.vx v8, v8, %13\n\tvsll.vi v8, v8, 23\n\tvfmul.vv v1, v7, v8" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v1", "v2", "v4", "v5", "v6", "v7", "v8", "memory");
              asm volatile("vse32.v v1, (%0)" :  : "r"(&Y[operator_batch][t4]) : "memory");
            }
          }
          t4 += 36;
        }
      }
    }
    {
      total[operator_batch] = 0.0f;
      {
        {
          {
            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :  : "r"((size_t)64) : "memory");
            asm volatile("vfmv.s.f v31, %0" :  : "f"(total[operator_batch]) : "v31", "memory");
            {
              t4 = 0;
              {
                for (; (t4 + 63) <= 99; t4 += 64)
                {
                  size_t rv_vl13 = 64;
                  {
                    asm volatile("vle32.v v1, (%0)" :  : "r"(&Y[operator_batch][t4]) : "v1", "memory");
                    asm volatile("vfredosum.vs v31, v1, v31" :  :  : "v31", "memory");
                  }
                }

              }
              {
                size_t rv_vl13 = 36;
                asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :  : "r"((size_t)36) : "memory");
                {
                  asm volatile("vle32.v v1, (%0)" :  : "r"(&Y[operator_batch][t4]) : "v1", "memory");
                  asm volatile("vfredosum.vs v31, v1, v31" :  :  : "v31", "memory");
                }
              }
              t4 += 36;
            }
            asm volatile("vfmv.f.s %0, v31" : "=f"(total[operator_batch]) :  : "memory");
          }
        }
      }
    }
    inverse[operator_batch] = 1.0f / total[operator_batch];
    loss[0] += logf(total[operator_batch]) + (maximum[operator_batch] - I[operator_batch][labels[operator_batch]]);
    {
      {
        {
          t4 = 0;
          {
            if ((t4 + 63) <= 99)
              asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :  : "r"((size_t)64) : "memory");
            for (; (t4 + 63) <= 99; t4 += 64)
            {
              size_t rv_vl16 = 64;
              {
                asm volatile("vle32.v v1, (%0)" :  : "r"(&Y[operator_batch][t4]) : "v1", "memory");
                asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(inverse[operator_batch])) : "v2", "memory");
                asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
                asm volatile("vse32.v v3, (%0)" :  : "r"(&Y[operator_batch][t4]) : "memory");
              }
            }

          }
          {
            size_t rv_vl16 = 36;
            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :  : "r"((size_t)36) : "memory");
            {
              asm volatile("vle32.v v1, (%0)" :  : "r"(&Y[operator_batch][t4]) : "v1", "memory");
              asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(inverse[operator_batch])) : "v2", "memory");
              asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
              asm volatile("vse32.v v3, (%0)" :  : "r"(&Y[operator_batch][t4]) : "memory");
            }
          }
          t4 += 36;
        }
      }
    }
    {
      {
        {
          t4 = 0;
          {
            if ((t4 + 63) <= 99)
              asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :  : "r"((size_t)64) : "memory");
            for (; (t4 + 63) <= 99; t4 += 64)
            {
              size_t rv_vl23 = 64;
              {
                asm volatile("vle32.v v1, (%0)" :  : "r"(&Y[operator_batch][t4]) : "v1", "memory");
                asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(1.0f / 32.0f)) : "v2", "memory");
                asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
                asm volatile("vse32.v v3, (%0)" :  : "r"(&DX[operator_batch][t4]) : "memory");
              }
            }

          }
          {
            size_t rv_vl23 = 36;
            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :  : "r"((size_t)36) : "memory");
            {
              asm volatile("vle32.v v1, (%0)" :  : "r"(&Y[operator_batch][t4]) : "v1", "memory");
              asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(1.0f / 32.0f)) : "v2", "memory");
              asm volatile("vfmul.vv v3, v1, v2" :  :  : "v3", "memory");
              asm volatile("vse32.v v3, (%0)" :  : "r"(&DX[operator_batch][t4]) : "memory");
            }
          }
          t4 += 36;
        }
      }
    }
    DX[operator_batch][labels[operator_batch]] -= 1.0f / 32.0f;
  }

  loss[0] *= 1.0f / 32.0f;
}


