#include <math.h>
#include <stddef.h>
#include <stdint.h>
#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
#define floord(n,d) (((n)<0)?-((-(n)+(d)-1)/(d)):(n)/(d))
#define ceild(n,d) (((n)<0)?-((-(n))/(d)):((n)+(d)-1)/(d))
float I[32][100];
float Y[32][100];
float total[32];
void kernel(void)
{
  int lbv;
  int operator_batch;
  int t1;
  int t2;
  int t3;
  int t4;
  int ubv;
  {
    for (operator_batch = 0; operator_batch < (32 - 2); operator_batch += 3)
    {
      total[operator_batch + 0] = 0.0f;
      total[operator_batch + 1] = 0.0f;
      total[operator_batch + 2] = 0.0f;
      {
        asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
        asm volatile("vfmv.s.f v31, %0" :  : "f"(total[operator_batch + 0]) : "v31", "memory");
        asm volatile("vfmv.s.f v30, %0" :  : "f"(total[operator_batch + 1]) : "v30", "memory");
        asm volatile("vfmv.s.f v29, %0" :  : "f"(total[operator_batch + 2]) : "v29", "memory");
        {
          t4 = 0;
          {
            for (; (t4 + 15) <= 99; t4 += 16)
            {
              size_t rv_vl1 = 16;
              {
                asm volatile("vle32.v v1, (%0)" :  : "r"(&I[operator_batch + 0][t4]) : "v1", "memory");
                asm volatile("vfmin.vf v3, v1, %0\n\tvfmax.vf v3, v3, %1\n\tvfmul.vf v4, v3, %2\n\tvfadd.vf v4, v4, %3\n\tvfcvt.rtz.x.f.v v8, v4\n\tvfcvt.f.x.v v5, v8\n\tvmflt.vv v0, v4, v5\n\tvfsub.vf v6, v5, %4\n\tvmerge.vvm v4, v5, v6, v0\n\tvfmul.vf v5, v4, %5\n\tvfsub.vv v3, v3, v5\n\tvfmul.vf v5, v4, %6\n\tvfsub.vv v3, v3, v5\n\tvfmul.vv v6, v3, v3\n\tvfmv.v.f v7, %7\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %8\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %9\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %10\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %11\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %12\n\tvfmul.vv v7, v7, v6\n\tvfadd.vv v7, v7, v3\n\tvfadd.vf v7, v7, %4\n\tvfcvt.rtz.x.f.v v8, v4\n\tvadd.vx v8, v8, %13\n\tvsll.vi v8, v8, 23\n\tvfmul.vv v2, v7, v8" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v2", "v3", "v4", "v5", "v6", "v7", "v8", "memory");
                asm volatile("vfredosum.vs v31, v2, v31" :  :  : "v31", "memory");
                asm volatile("vle32.v v1, (%0)" :  : "r"(&I[operator_batch + 1][t4]) : "v1", "memory");
                asm volatile("vfmin.vf v3, v1, %0\n\tvfmax.vf v3, v3, %1\n\tvfmul.vf v4, v3, %2\n\tvfadd.vf v4, v4, %3\n\tvfcvt.rtz.x.f.v v8, v4\n\tvfcvt.f.x.v v5, v8\n\tvmflt.vv v0, v4, v5\n\tvfsub.vf v6, v5, %4\n\tvmerge.vvm v4, v5, v6, v0\n\tvfmul.vf v5, v4, %5\n\tvfsub.vv v3, v3, v5\n\tvfmul.vf v5, v4, %6\n\tvfsub.vv v3, v3, v5\n\tvfmul.vv v6, v3, v3\n\tvfmv.v.f v7, %7\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %8\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %9\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %10\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %11\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %12\n\tvfmul.vv v7, v7, v6\n\tvfadd.vv v7, v7, v3\n\tvfadd.vf v7, v7, %4\n\tvfcvt.rtz.x.f.v v8, v4\n\tvadd.vx v8, v8, %13\n\tvsll.vi v8, v8, 23\n\tvfmul.vv v2, v7, v8" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v2", "v3", "v4", "v5", "v6", "v7", "v8", "memory");
                asm volatile("vfredosum.vs v30, v2, v30" :  :  : "v30", "memory");
                asm volatile("vle32.v v1, (%0)" :  : "r"(&I[operator_batch + 2][t4]) : "v1", "memory");
                asm volatile("vfmin.vf v3, v1, %0\n\tvfmax.vf v3, v3, %1\n\tvfmul.vf v4, v3, %2\n\tvfadd.vf v4, v4, %3\n\tvfcvt.rtz.x.f.v v8, v4\n\tvfcvt.f.x.v v5, v8\n\tvmflt.vv v0, v4, v5\n\tvfsub.vf v6, v5, %4\n\tvmerge.vvm v4, v5, v6, v0\n\tvfmul.vf v5, v4, %5\n\tvfsub.vv v3, v3, v5\n\tvfmul.vf v5, v4, %6\n\tvfsub.vv v3, v3, v5\n\tvfmul.vv v6, v3, v3\n\tvfmv.v.f v7, %7\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %8\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %9\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %10\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %11\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %12\n\tvfmul.vv v7, v7, v6\n\tvfadd.vv v7, v7, v3\n\tvfadd.vf v7, v7, %4\n\tvfcvt.rtz.x.f.v v8, v4\n\tvadd.vx v8, v8, %13\n\tvsll.vi v8, v8, 23\n\tvfmul.vv v2, v7, v8" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v2", "v3", "v4", "v5", "v6", "v7", "v8", "memory");
                asm volatile("vfredosum.vs v29, v2, v29" :  :  : "v29", "memory");
              }
            }

          }
          {
            size_t rv_vl1 = 4;
            asm volatile("vsetivli zero, 4, e32, m1, ta, ma" :  :  : "memory");
            {
              asm volatile("vle32.v v1, (%0)" :  : "r"(&I[operator_batch + 0][t4]) : "v1", "memory");
              asm volatile("vfmin.vf v3, v1, %0\n\tvfmax.vf v3, v3, %1\n\tvfmul.vf v4, v3, %2\n\tvfadd.vf v4, v4, %3\n\tvfcvt.rtz.x.f.v v8, v4\n\tvfcvt.f.x.v v5, v8\n\tvmflt.vv v0, v4, v5\n\tvfsub.vf v6, v5, %4\n\tvmerge.vvm v4, v5, v6, v0\n\tvfmul.vf v5, v4, %5\n\tvfsub.vv v3, v3, v5\n\tvfmul.vf v5, v4, %6\n\tvfsub.vv v3, v3, v5\n\tvfmul.vv v6, v3, v3\n\tvfmv.v.f v7, %7\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %8\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %9\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %10\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %11\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %12\n\tvfmul.vv v7, v7, v6\n\tvfadd.vv v7, v7, v3\n\tvfadd.vf v7, v7, %4\n\tvfcvt.rtz.x.f.v v8, v4\n\tvadd.vx v8, v8, %13\n\tvsll.vi v8, v8, 23\n\tvfmul.vv v2, v7, v8" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v2", "v3", "v4", "v5", "v6", "v7", "v8", "memory");
              asm volatile("vfredosum.vs v31, v2, v31" :  :  : "v31", "memory");
              asm volatile("vle32.v v1, (%0)" :  : "r"(&I[operator_batch + 1][t4]) : "v1", "memory");
              asm volatile("vfmin.vf v3, v1, %0\n\tvfmax.vf v3, v3, %1\n\tvfmul.vf v4, v3, %2\n\tvfadd.vf v4, v4, %3\n\tvfcvt.rtz.x.f.v v8, v4\n\tvfcvt.f.x.v v5, v8\n\tvmflt.vv v0, v4, v5\n\tvfsub.vf v6, v5, %4\n\tvmerge.vvm v4, v5, v6, v0\n\tvfmul.vf v5, v4, %5\n\tvfsub.vv v3, v3, v5\n\tvfmul.vf v5, v4, %6\n\tvfsub.vv v3, v3, v5\n\tvfmul.vv v6, v3, v3\n\tvfmv.v.f v7, %7\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %8\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %9\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %10\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %11\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %12\n\tvfmul.vv v7, v7, v6\n\tvfadd.vv v7, v7, v3\n\tvfadd.vf v7, v7, %4\n\tvfcvt.rtz.x.f.v v8, v4\n\tvadd.vx v8, v8, %13\n\tvsll.vi v8, v8, 23\n\tvfmul.vv v2, v7, v8" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v2", "v3", "v4", "v5", "v6", "v7", "v8", "memory");
              asm volatile("vfredosum.vs v30, v2, v30" :  :  : "v30", "memory");
              asm volatile("vle32.v v1, (%0)" :  : "r"(&I[operator_batch + 2][t4]) : "v1", "memory");
              asm volatile("vfmin.vf v3, v1, %0\n\tvfmax.vf v3, v3, %1\n\tvfmul.vf v4, v3, %2\n\tvfadd.vf v4, v4, %3\n\tvfcvt.rtz.x.f.v v8, v4\n\tvfcvt.f.x.v v5, v8\n\tvmflt.vv v0, v4, v5\n\tvfsub.vf v6, v5, %4\n\tvmerge.vvm v4, v5, v6, v0\n\tvfmul.vf v5, v4, %5\n\tvfsub.vv v3, v3, v5\n\tvfmul.vf v5, v4, %6\n\tvfsub.vv v3, v3, v5\n\tvfmul.vv v6, v3, v3\n\tvfmv.v.f v7, %7\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %8\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %9\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %10\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %11\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %12\n\tvfmul.vv v7, v7, v6\n\tvfadd.vv v7, v7, v3\n\tvfadd.vf v7, v7, %4\n\tvfcvt.rtz.x.f.v v8, v4\n\tvadd.vx v8, v8, %13\n\tvsll.vi v8, v8, 23\n\tvfmul.vv v2, v7, v8" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v2", "v3", "v4", "v5", "v6", "v7", "v8", "memory");
              asm volatile("vfredosum.vs v29, v2, v29" :  :  : "v29", "memory");
            }
          }
          t4 += 4;
        }
        asm volatile("vfmv.f.s %0, v31" : "=f"(total[operator_batch + 0]) :  : "memory");
        asm volatile("vfmv.f.s %0, v30" : "=f"(total[operator_batch + 1]) :  : "memory");
        asm volatile("vfmv.f.s %0, v29" : "=f"(total[operator_batch + 2]) :  : "memory");
      }
      {
        t4 = 0;
        {
          if ((t4 + 95) <= 99)
            asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
          for (; (t4 + 95) <= 99; t4 += 96)
          {
            size_t rv_vl14 = 16;
            {
              asm volatile("vle32.v v1, (%0)" :  : "r"(&I[operator_batch + 0][t4]) : "v1", "memory");
              asm volatile("vfmin.vf v3, v1, %0\n\tvfmax.vf v3, v3, %1\n\tvfmul.vf v4, v3, %2\n\tvfadd.vf v4, v4, %3\n\tvfcvt.rtz.x.f.v v8, v4\n\tvfcvt.f.x.v v5, v8\n\tvmflt.vv v0, v4, v5\n\tvfsub.vf v6, v5, %4\n\tvmerge.vvm v4, v5, v6, v0\n\tvfmul.vf v5, v4, %5\n\tvfsub.vv v3, v3, v5\n\tvfmul.vf v5, v4, %6\n\tvfsub.vv v3, v3, v5\n\tvfmul.vv v6, v3, v3\n\tvfmv.v.f v7, %7\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %8\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %9\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %10\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %11\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %12\n\tvfmul.vv v7, v7, v6\n\tvfadd.vv v7, v7, v3\n\tvfadd.vf v7, v7, %4\n\tvfcvt.rtz.x.f.v v8, v4\n\tvadd.vx v8, v8, %13\n\tvsll.vi v8, v8, 23\n\tvfmul.vv v2, v7, v8" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v2", "v3", "v4", "v5", "v6", "v7", "v8", "memory");
              asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(total[operator_batch + 0])) : "v1", "memory");
              asm volatile("vfdiv.vv v3, v2, v1" :  :  : "v3", "memory");
              asm volatile("vle32.v v2, (%0)" :  : "r"(&I[operator_batch + 1][t4]) : "v2", "memory");
              asm volatile("vfmin.vf v5, v2, %0\n\tvfmax.vf v5, v5, %1\n\tvfmul.vf v6, v5, %2\n\tvfadd.vf v6, v6, %3\n\tvfcvt.rtz.x.f.v v10, v6\n\tvfcvt.f.x.v v7, v10\n\tvmflt.vv v0, v6, v7\n\tvfsub.vf v8, v7, %4\n\tvmerge.vvm v6, v7, v8, v0\n\tvfmul.vf v7, v6, %5\n\tvfsub.vv v5, v5, v7\n\tvfmul.vf v7, v6, %6\n\tvfsub.vv v5, v5, v7\n\tvfmul.vv v8, v5, v5\n\tvfmv.v.f v9, %7\n\tvfmul.vv v9, v9, v5\n\tvfadd.vf v9, v9, %8\n\tvfmul.vv v9, v9, v5\n\tvfadd.vf v9, v9, %9\n\tvfmul.vv v9, v9, v5\n\tvfadd.vf v9, v9, %10\n\tvfmul.vv v9, v9, v5\n\tvfadd.vf v9, v9, %11\n\tvfmul.vv v9, v9, v5\n\tvfadd.vf v9, v9, %12\n\tvfmul.vv v9, v9, v8\n\tvfadd.vv v9, v9, v5\n\tvfadd.vf v9, v9, %4\n\tvfcvt.rtz.x.f.v v10, v6\n\tvadd.vx v10, v10, %13\n\tvsll.vi v10, v10, 23\n\tvfmul.vv v4, v9, v10" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v4", "v5", "v6", "v7", "v8", "v9", "v10", "memory");
              asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(total[operator_batch + 1])) : "v2", "memory");
              asm volatile("vfdiv.vv v5, v4, v2" :  :  : "v5", "memory");
              asm volatile("vle32.v v4, (%0)" :  : "r"(&I[operator_batch + 2][t4]) : "v4", "memory");
              asm volatile("vfmin.vf v7, v4, %0\n\tvfmax.vf v7, v7, %1\n\tvfmul.vf v8, v7, %2\n\tvfadd.vf v8, v8, %3\n\tvfcvt.rtz.x.f.v v12, v8\n\tvfcvt.f.x.v v9, v12\n\tvmflt.vv v0, v8, v9\n\tvfsub.vf v10, v9, %4\n\tvmerge.vvm v8, v9, v10, v0\n\tvfmul.vf v9, v8, %5\n\tvfsub.vv v7, v7, v9\n\tvfmul.vf v9, v8, %6\n\tvfsub.vv v7, v7, v9\n\tvfmul.vv v10, v7, v7\n\tvfmv.v.f v11, %7\n\tvfmul.vv v11, v11, v7\n\tvfadd.vf v11, v11, %8\n\tvfmul.vv v11, v11, v7\n\tvfadd.vf v11, v11, %9\n\tvfmul.vv v11, v11, v7\n\tvfadd.vf v11, v11, %10\n\tvfmul.vv v11, v11, v7\n\tvfadd.vf v11, v11, %11\n\tvfmul.vv v11, v11, v7\n\tvfadd.vf v11, v11, %12\n\tvfmul.vv v11, v11, v10\n\tvfadd.vv v11, v11, v7\n\tvfadd.vf v11, v11, %4\n\tvfcvt.rtz.x.f.v v12, v8\n\tvadd.vx v12, v12, %13\n\tvsll.vi v12, v12, 23\n\tvfmul.vv v6, v11, v12" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v6", "v7", "v8", "v9", "v10", "v11", "v12", "memory");
              asm volatile("vfmv.v.f v4, %0" :  : "f"((float)(total[operator_batch + 2])) : "v4", "memory");
              asm volatile("vfdiv.vv v7, v6, v4" :  :  : "v7", "memory");
              asm volatile("vle32.v v6, (%0)" :  : "r"(&I[operator_batch + 0][t4 + 16]) : "v6", "memory");
              asm volatile("vfmin.vf v9, v6, %0\n\tvfmax.vf v9, v9, %1\n\tvfmul.vf v10, v9, %2\n\tvfadd.vf v10, v10, %3\n\tvfcvt.rtz.x.f.v v14, v10\n\tvfcvt.f.x.v v11, v14\n\tvmflt.vv v0, v10, v11\n\tvfsub.vf v12, v11, %4\n\tvmerge.vvm v10, v11, v12, v0\n\tvfmul.vf v11, v10, %5\n\tvfsub.vv v9, v9, v11\n\tvfmul.vf v11, v10, %6\n\tvfsub.vv v9, v9, v11\n\tvfmul.vv v12, v9, v9\n\tvfmv.v.f v13, %7\n\tvfmul.vv v13, v13, v9\n\tvfadd.vf v13, v13, %8\n\tvfmul.vv v13, v13, v9\n\tvfadd.vf v13, v13, %9\n\tvfmul.vv v13, v13, v9\n\tvfadd.vf v13, v13, %10\n\tvfmul.vv v13, v13, v9\n\tvfadd.vf v13, v13, %11\n\tvfmul.vv v13, v13, v9\n\tvfadd.vf v13, v13, %12\n\tvfmul.vv v13, v13, v12\n\tvfadd.vv v13, v13, v9\n\tvfadd.vf v13, v13, %4\n\tvfcvt.rtz.x.f.v v14, v10\n\tvadd.vx v14, v14, %13\n\tvsll.vi v14, v14, 23\n\tvfmul.vv v8, v13, v14" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v8", "v9", "v10", "v11", "v12", "v13", "v14", "memory");
              asm volatile("vfdiv.vv v6, v8, v1" :  :  : "v6", "memory");
              asm volatile("vle32.v v8, (%0)" :  : "r"(&I[operator_batch + 1][t4 + 16]) : "v8", "memory");
              asm volatile("vfmin.vf v10, v8, %0\n\tvfmax.vf v10, v10, %1\n\tvfmul.vf v11, v10, %2\n\tvfadd.vf v11, v11, %3\n\tvfcvt.rtz.x.f.v v15, v11\n\tvfcvt.f.x.v v12, v15\n\tvmflt.vv v0, v11, v12\n\tvfsub.vf v13, v12, %4\n\tvmerge.vvm v11, v12, v13, v0\n\tvfmul.vf v12, v11, %5\n\tvfsub.vv v10, v10, v12\n\tvfmul.vf v12, v11, %6\n\tvfsub.vv v10, v10, v12\n\tvfmul.vv v13, v10, v10\n\tvfmv.v.f v14, %7\n\tvfmul.vv v14, v14, v10\n\tvfadd.vf v14, v14, %8\n\tvfmul.vv v14, v14, v10\n\tvfadd.vf v14, v14, %9\n\tvfmul.vv v14, v14, v10\n\tvfadd.vf v14, v14, %10\n\tvfmul.vv v14, v14, v10\n\tvfadd.vf v14, v14, %11\n\tvfmul.vv v14, v14, v10\n\tvfadd.vf v14, v14, %12\n\tvfmul.vv v14, v14, v13\n\tvfadd.vv v14, v14, v10\n\tvfadd.vf v14, v14, %4\n\tvfcvt.rtz.x.f.v v15, v11\n\tvadd.vx v15, v15, %13\n\tvsll.vi v15, v15, 23\n\tvfmul.vv v9, v14, v15" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v9", "v10", "v11", "v12", "v13", "v14", "v15", "memory");
              asm volatile("vfdiv.vv v8, v9, v2" :  :  : "v8", "memory");
              asm volatile("vle32.v v9, (%0)" :  : "r"(&I[operator_batch + 2][t4 + 16]) : "v9", "memory");
              asm volatile("vfmin.vf v11, v9, %0\n\tvfmax.vf v11, v11, %1\n\tvfmul.vf v12, v11, %2\n\tvfadd.vf v12, v12, %3\n\tvfcvt.rtz.x.f.v v16, v12\n\tvfcvt.f.x.v v13, v16\n\tvmflt.vv v0, v12, v13\n\tvfsub.vf v14, v13, %4\n\tvmerge.vvm v12, v13, v14, v0\n\tvfmul.vf v13, v12, %5\n\tvfsub.vv v11, v11, v13\n\tvfmul.vf v13, v12, %6\n\tvfsub.vv v11, v11, v13\n\tvfmul.vv v14, v11, v11\n\tvfmv.v.f v15, %7\n\tvfmul.vv v15, v15, v11\n\tvfadd.vf v15, v15, %8\n\tvfmul.vv v15, v15, v11\n\tvfadd.vf v15, v15, %9\n\tvfmul.vv v15, v15, v11\n\tvfadd.vf v15, v15, %10\n\tvfmul.vv v15, v15, v11\n\tvfadd.vf v15, v15, %11\n\tvfmul.vv v15, v15, v11\n\tvfadd.vf v15, v15, %12\n\tvfmul.vv v15, v15, v14\n\tvfadd.vv v15, v15, v11\n\tvfadd.vf v15, v15, %4\n\tvfcvt.rtz.x.f.v v16, v12\n\tvadd.vx v16, v16, %13\n\tvsll.vi v16, v16, 23\n\tvfmul.vv v10, v15, v16" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v10", "v11", "v12", "v13", "v14", "v15", "v16", "memory");
              asm volatile("vfdiv.vv v9, v10, v4" :  :  : "v9", "memory");
              asm volatile("vle32.v v10, (%0)" :  : "r"(&I[operator_batch + 0][t4 + 32]) : "v10", "memory");
              asm volatile("vfmin.vf v12, v10, %0\n\tvfmax.vf v12, v12, %1\n\tvfmul.vf v13, v12, %2\n\tvfadd.vf v13, v13, %3\n\tvfcvt.rtz.x.f.v v17, v13\n\tvfcvt.f.x.v v14, v17\n\tvmflt.vv v0, v13, v14\n\tvfsub.vf v15, v14, %4\n\tvmerge.vvm v13, v14, v15, v0\n\tvfmul.vf v14, v13, %5\n\tvfsub.vv v12, v12, v14\n\tvfmul.vf v14, v13, %6\n\tvfsub.vv v12, v12, v14\n\tvfmul.vv v15, v12, v12\n\tvfmv.v.f v16, %7\n\tvfmul.vv v16, v16, v12\n\tvfadd.vf v16, v16, %8\n\tvfmul.vv v16, v16, v12\n\tvfadd.vf v16, v16, %9\n\tvfmul.vv v16, v16, v12\n\tvfadd.vf v16, v16, %10\n\tvfmul.vv v16, v16, v12\n\tvfadd.vf v16, v16, %11\n\tvfmul.vv v16, v16, v12\n\tvfadd.vf v16, v16, %12\n\tvfmul.vv v16, v16, v15\n\tvfadd.vv v16, v16, v12\n\tvfadd.vf v16, v16, %4\n\tvfcvt.rtz.x.f.v v17, v13\n\tvadd.vx v17, v17, %13\n\tvsll.vi v17, v17, 23\n\tvfmul.vv v11, v16, v17" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v11", "v12", "v13", "v14", "v15", "v16", "v17", "memory");
              asm volatile("vfdiv.vv v10, v11, v1" :  :  : "v10", "memory");
              asm volatile("vle32.v v11, (%0)" :  : "r"(&I[operator_batch + 1][t4 + 32]) : "v11", "memory");
              asm volatile("vfmin.vf v13, v11, %0\n\tvfmax.vf v13, v13, %1\n\tvfmul.vf v14, v13, %2\n\tvfadd.vf v14, v14, %3\n\tvfcvt.rtz.x.f.v v18, v14\n\tvfcvt.f.x.v v15, v18\n\tvmflt.vv v0, v14, v15\n\tvfsub.vf v16, v15, %4\n\tvmerge.vvm v14, v15, v16, v0\n\tvfmul.vf v15, v14, %5\n\tvfsub.vv v13, v13, v15\n\tvfmul.vf v15, v14, %6\n\tvfsub.vv v13, v13, v15\n\tvfmul.vv v16, v13, v13\n\tvfmv.v.f v17, %7\n\tvfmul.vv v17, v17, v13\n\tvfadd.vf v17, v17, %8\n\tvfmul.vv v17, v17, v13\n\tvfadd.vf v17, v17, %9\n\tvfmul.vv v17, v17, v13\n\tvfadd.vf v17, v17, %10\n\tvfmul.vv v17, v17, v13\n\tvfadd.vf v17, v17, %11\n\tvfmul.vv v17, v17, v13\n\tvfadd.vf v17, v17, %12\n\tvfmul.vv v17, v17, v16\n\tvfadd.vv v17, v17, v13\n\tvfadd.vf v17, v17, %4\n\tvfcvt.rtz.x.f.v v18, v14\n\tvadd.vx v18, v18, %13\n\tvsll.vi v18, v18, 23\n\tvfmul.vv v12, v17, v18" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v12", "v13", "v14", "v15", "v16", "v17", "v18", "memory");
              asm volatile("vfdiv.vv v11, v12, v2" :  :  : "v11", "memory");
              asm volatile("vle32.v v12, (%0)" :  : "r"(&I[operator_batch + 2][t4 + 32]) : "v12", "memory");
              asm volatile("vfmin.vf v14, v12, %0\n\tvfmax.vf v14, v14, %1\n\tvfmul.vf v15, v14, %2\n\tvfadd.vf v15, v15, %3\n\tvfcvt.rtz.x.f.v v19, v15\n\tvfcvt.f.x.v v16, v19\n\tvmflt.vv v0, v15, v16\n\tvfsub.vf v17, v16, %4\n\tvmerge.vvm v15, v16, v17, v0\n\tvfmul.vf v16, v15, %5\n\tvfsub.vv v14, v14, v16\n\tvfmul.vf v16, v15, %6\n\tvfsub.vv v14, v14, v16\n\tvfmul.vv v17, v14, v14\n\tvfmv.v.f v18, %7\n\tvfmul.vv v18, v18, v14\n\tvfadd.vf v18, v18, %8\n\tvfmul.vv v18, v18, v14\n\tvfadd.vf v18, v18, %9\n\tvfmul.vv v18, v18, v14\n\tvfadd.vf v18, v18, %10\n\tvfmul.vv v18, v18, v14\n\tvfadd.vf v18, v18, %11\n\tvfmul.vv v18, v18, v14\n\tvfadd.vf v18, v18, %12\n\tvfmul.vv v18, v18, v17\n\tvfadd.vv v18, v18, v14\n\tvfadd.vf v18, v18, %4\n\tvfcvt.rtz.x.f.v v19, v15\n\tvadd.vx v19, v19, %13\n\tvsll.vi v19, v19, 23\n\tvfmul.vv v13, v18, v19" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v13", "v14", "v15", "v16", "v17", "v18", "v19", "memory");
              asm volatile("vfdiv.vv v12, v13, v4" :  :  : "v12", "memory");
              asm volatile("vle32.v v13, (%0)" :  : "r"(&I[operator_batch + 0][t4 + 48]) : "v13", "memory");
              asm volatile("vfmin.vf v15, v13, %0\n\tvfmax.vf v15, v15, %1\n\tvfmul.vf v16, v15, %2\n\tvfadd.vf v16, v16, %3\n\tvfcvt.rtz.x.f.v v20, v16\n\tvfcvt.f.x.v v17, v20\n\tvmflt.vv v0, v16, v17\n\tvfsub.vf v18, v17, %4\n\tvmerge.vvm v16, v17, v18, v0\n\tvfmul.vf v17, v16, %5\n\tvfsub.vv v15, v15, v17\n\tvfmul.vf v17, v16, %6\n\tvfsub.vv v15, v15, v17\n\tvfmul.vv v18, v15, v15\n\tvfmv.v.f v19, %7\n\tvfmul.vv v19, v19, v15\n\tvfadd.vf v19, v19, %8\n\tvfmul.vv v19, v19, v15\n\tvfadd.vf v19, v19, %9\n\tvfmul.vv v19, v19, v15\n\tvfadd.vf v19, v19, %10\n\tvfmul.vv v19, v19, v15\n\tvfadd.vf v19, v19, %11\n\tvfmul.vv v19, v19, v15\n\tvfadd.vf v19, v19, %12\n\tvfmul.vv v19, v19, v18\n\tvfadd.vv v19, v19, v15\n\tvfadd.vf v19, v19, %4\n\tvfcvt.rtz.x.f.v v20, v16\n\tvadd.vx v20, v20, %13\n\tvsll.vi v20, v20, 23\n\tvfmul.vv v14, v19, v20" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v14", "v15", "v16", "v17", "v18", "v19", "v20", "memory");
              asm volatile("vfdiv.vv v13, v14, v1" :  :  : "v13", "memory");
              asm volatile("vle32.v v14, (%0)" :  : "r"(&I[operator_batch + 1][t4 + 48]) : "v14", "memory");
              asm volatile("vfmin.vf v16, v14, %0\n\tvfmax.vf v16, v16, %1\n\tvfmul.vf v17, v16, %2\n\tvfadd.vf v17, v17, %3\n\tvfcvt.rtz.x.f.v v21, v17\n\tvfcvt.f.x.v v18, v21\n\tvmflt.vv v0, v17, v18\n\tvfsub.vf v19, v18, %4\n\tvmerge.vvm v17, v18, v19, v0\n\tvfmul.vf v18, v17, %5\n\tvfsub.vv v16, v16, v18\n\tvfmul.vf v18, v17, %6\n\tvfsub.vv v16, v16, v18\n\tvfmul.vv v19, v16, v16\n\tvfmv.v.f v20, %7\n\tvfmul.vv v20, v20, v16\n\tvfadd.vf v20, v20, %8\n\tvfmul.vv v20, v20, v16\n\tvfadd.vf v20, v20, %9\n\tvfmul.vv v20, v20, v16\n\tvfadd.vf v20, v20, %10\n\tvfmul.vv v20, v20, v16\n\tvfadd.vf v20, v20, %11\n\tvfmul.vv v20, v20, v16\n\tvfadd.vf v20, v20, %12\n\tvfmul.vv v20, v20, v19\n\tvfadd.vv v20, v20, v16\n\tvfadd.vf v20, v20, %4\n\tvfcvt.rtz.x.f.v v21, v17\n\tvadd.vx v21, v21, %13\n\tvsll.vi v21, v21, 23\n\tvfmul.vv v15, v20, v21" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v15", "v16", "v17", "v18", "v19", "v20", "v21", "memory");
              asm volatile("vfdiv.vv v14, v15, v2" :  :  : "v14", "memory");
              asm volatile("vle32.v v15, (%0)" :  : "r"(&I[operator_batch + 2][t4 + 48]) : "v15", "memory");
              asm volatile("vfmin.vf v17, v15, %0\n\tvfmax.vf v17, v17, %1\n\tvfmul.vf v18, v17, %2\n\tvfadd.vf v18, v18, %3\n\tvfcvt.rtz.x.f.v v22, v18\n\tvfcvt.f.x.v v19, v22\n\tvmflt.vv v0, v18, v19\n\tvfsub.vf v20, v19, %4\n\tvmerge.vvm v18, v19, v20, v0\n\tvfmul.vf v19, v18, %5\n\tvfsub.vv v17, v17, v19\n\tvfmul.vf v19, v18, %6\n\tvfsub.vv v17, v17, v19\n\tvfmul.vv v20, v17, v17\n\tvfmv.v.f v21, %7\n\tvfmul.vv v21, v21, v17\n\tvfadd.vf v21, v21, %8\n\tvfmul.vv v21, v21, v17\n\tvfadd.vf v21, v21, %9\n\tvfmul.vv v21, v21, v17\n\tvfadd.vf v21, v21, %10\n\tvfmul.vv v21, v21, v17\n\tvfadd.vf v21, v21, %11\n\tvfmul.vv v21, v21, v17\n\tvfadd.vf v21, v21, %12\n\tvfmul.vv v21, v21, v20\n\tvfadd.vv v21, v21, v17\n\tvfadd.vf v21, v21, %4\n\tvfcvt.rtz.x.f.v v22, v18\n\tvadd.vx v22, v22, %13\n\tvsll.vi v22, v22, 23\n\tvfmul.vv v16, v21, v22" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v16", "v17", "v18", "v19", "v20", "v21", "v22", "memory");
              asm volatile("vfdiv.vv v15, v16, v4" :  :  : "v15", "memory");
              asm volatile("vle32.v v16, (%0)" :  : "r"(&I[operator_batch + 0][t4 + 64]) : "v16", "memory");
              asm volatile("vfmin.vf v18, v16, %0\n\tvfmax.vf v18, v18, %1\n\tvfmul.vf v19, v18, %2\n\tvfadd.vf v19, v19, %3\n\tvfcvt.rtz.x.f.v v23, v19\n\tvfcvt.f.x.v v20, v23\n\tvmflt.vv v0, v19, v20\n\tvfsub.vf v21, v20, %4\n\tvmerge.vvm v19, v20, v21, v0\n\tvfmul.vf v20, v19, %5\n\tvfsub.vv v18, v18, v20\n\tvfmul.vf v20, v19, %6\n\tvfsub.vv v18, v18, v20\n\tvfmul.vv v21, v18, v18\n\tvfmv.v.f v22, %7\n\tvfmul.vv v22, v22, v18\n\tvfadd.vf v22, v22, %8\n\tvfmul.vv v22, v22, v18\n\tvfadd.vf v22, v22, %9\n\tvfmul.vv v22, v22, v18\n\tvfadd.vf v22, v22, %10\n\tvfmul.vv v22, v22, v18\n\tvfadd.vf v22, v22, %11\n\tvfmul.vv v22, v22, v18\n\tvfadd.vf v22, v22, %12\n\tvfmul.vv v22, v22, v21\n\tvfadd.vv v22, v22, v18\n\tvfadd.vf v22, v22, %4\n\tvfcvt.rtz.x.f.v v23, v19\n\tvadd.vx v23, v23, %13\n\tvsll.vi v23, v23, 23\n\tvfmul.vv v17, v22, v23" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v17", "v18", "v19", "v20", "v21", "v22", "v23", "memory");
              asm volatile("vfdiv.vv v16, v17, v1" :  :  : "v16", "memory");
              asm volatile("vle32.v v17, (%0)" :  : "r"(&I[operator_batch + 1][t4 + 64]) : "v17", "memory");
              asm volatile("vfmin.vf v19, v17, %0\n\tvfmax.vf v19, v19, %1\n\tvfmul.vf v20, v19, %2\n\tvfadd.vf v20, v20, %3\n\tvfcvt.rtz.x.f.v v24, v20\n\tvfcvt.f.x.v v21, v24\n\tvmflt.vv v0, v20, v21\n\tvfsub.vf v22, v21, %4\n\tvmerge.vvm v20, v21, v22, v0\n\tvfmul.vf v21, v20, %5\n\tvfsub.vv v19, v19, v21\n\tvfmul.vf v21, v20, %6\n\tvfsub.vv v19, v19, v21\n\tvfmul.vv v22, v19, v19\n\tvfmv.v.f v23, %7\n\tvfmul.vv v23, v23, v19\n\tvfadd.vf v23, v23, %8\n\tvfmul.vv v23, v23, v19\n\tvfadd.vf v23, v23, %9\n\tvfmul.vv v23, v23, v19\n\tvfadd.vf v23, v23, %10\n\tvfmul.vv v23, v23, v19\n\tvfadd.vf v23, v23, %11\n\tvfmul.vv v23, v23, v19\n\tvfadd.vf v23, v23, %12\n\tvfmul.vv v23, v23, v22\n\tvfadd.vv v23, v23, v19\n\tvfadd.vf v23, v23, %4\n\tvfcvt.rtz.x.f.v v24, v20\n\tvadd.vx v24, v24, %13\n\tvsll.vi v24, v24, 23\n\tvfmul.vv v18, v23, v24" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v18", "v19", "v20", "v21", "v22", "v23", "v24", "memory");
              asm volatile("vfdiv.vv v17, v18, v2" :  :  : "v17", "memory");
              asm volatile("vle32.v v18, (%0)" :  : "r"(&I[operator_batch + 2][t4 + 64]) : "v18", "memory");
              asm volatile("vfmin.vf v20, v18, %0\n\tvfmax.vf v20, v20, %1\n\tvfmul.vf v21, v20, %2\n\tvfadd.vf v21, v21, %3\n\tvfcvt.rtz.x.f.v v25, v21\n\tvfcvt.f.x.v v22, v25\n\tvmflt.vv v0, v21, v22\n\tvfsub.vf v23, v22, %4\n\tvmerge.vvm v21, v22, v23, v0\n\tvfmul.vf v22, v21, %5\n\tvfsub.vv v20, v20, v22\n\tvfmul.vf v22, v21, %6\n\tvfsub.vv v20, v20, v22\n\tvfmul.vv v23, v20, v20\n\tvfmv.v.f v24, %7\n\tvfmul.vv v24, v24, v20\n\tvfadd.vf v24, v24, %8\n\tvfmul.vv v24, v24, v20\n\tvfadd.vf v24, v24, %9\n\tvfmul.vv v24, v24, v20\n\tvfadd.vf v24, v24, %10\n\tvfmul.vv v24, v24, v20\n\tvfadd.vf v24, v24, %11\n\tvfmul.vv v24, v24, v20\n\tvfadd.vf v24, v24, %12\n\tvfmul.vv v24, v24, v23\n\tvfadd.vv v24, v24, v20\n\tvfadd.vf v24, v24, %4\n\tvfcvt.rtz.x.f.v v25, v21\n\tvadd.vx v25, v25, %13\n\tvsll.vi v25, v25, 23\n\tvfmul.vv v19, v24, v25" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v19", "v20", "v21", "v22", "v23", "v24", "v25", "memory");
              asm volatile("vfdiv.vv v18, v19, v4" :  :  : "v18", "memory");
              asm volatile("vle32.v v19, (%0)" :  : "r"(&I[operator_batch + 0][t4 + 80]) : "v19", "memory");
              asm volatile("vfmin.vf v21, v19, %0\n\tvfmax.vf v21, v21, %1\n\tvfmul.vf v22, v21, %2\n\tvfadd.vf v22, v22, %3\n\tvfcvt.rtz.x.f.v v26, v22\n\tvfcvt.f.x.v v23, v26\n\tvmflt.vv v0, v22, v23\n\tvfsub.vf v24, v23, %4\n\tvmerge.vvm v22, v23, v24, v0\n\tvfmul.vf v23, v22, %5\n\tvfsub.vv v21, v21, v23\n\tvfmul.vf v23, v22, %6\n\tvfsub.vv v21, v21, v23\n\tvfmul.vv v24, v21, v21\n\tvfmv.v.f v25, %7\n\tvfmul.vv v25, v25, v21\n\tvfadd.vf v25, v25, %8\n\tvfmul.vv v25, v25, v21\n\tvfadd.vf v25, v25, %9\n\tvfmul.vv v25, v25, v21\n\tvfadd.vf v25, v25, %10\n\tvfmul.vv v25, v25, v21\n\tvfadd.vf v25, v25, %11\n\tvfmul.vv v25, v25, v21\n\tvfadd.vf v25, v25, %12\n\tvfmul.vv v25, v25, v24\n\tvfadd.vv v25, v25, v21\n\tvfadd.vf v25, v25, %4\n\tvfcvt.rtz.x.f.v v26, v22\n\tvadd.vx v26, v26, %13\n\tvsll.vi v26, v26, 23\n\tvfmul.vv v20, v25, v26" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v20", "v21", "v22", "v23", "v24", "v25", "v26", "memory");
              asm volatile("vfdiv.vv v19, v20, v1" :  :  : "v19", "memory");
              asm volatile("vle32.v v1, (%0)" :  : "r"(&I[operator_batch + 1][t4 + 80]) : "v1", "memory");
              asm volatile("vfmin.vf v21, v1, %0\n\tvfmax.vf v21, v21, %1\n\tvfmul.vf v22, v21, %2\n\tvfadd.vf v22, v22, %3\n\tvfcvt.rtz.x.f.v v26, v22\n\tvfcvt.f.x.v v23, v26\n\tvmflt.vv v0, v22, v23\n\tvfsub.vf v24, v23, %4\n\tvmerge.vvm v22, v23, v24, v0\n\tvfmul.vf v23, v22, %5\n\tvfsub.vv v21, v21, v23\n\tvfmul.vf v23, v22, %6\n\tvfsub.vv v21, v21, v23\n\tvfmul.vv v24, v21, v21\n\tvfmv.v.f v25, %7\n\tvfmul.vv v25, v25, v21\n\tvfadd.vf v25, v25, %8\n\tvfmul.vv v25, v25, v21\n\tvfadd.vf v25, v25, %9\n\tvfmul.vv v25, v25, v21\n\tvfadd.vf v25, v25, %10\n\tvfmul.vv v25, v25, v21\n\tvfadd.vf v25, v25, %11\n\tvfmul.vv v25, v25, v21\n\tvfadd.vf v25, v25, %12\n\tvfmul.vv v25, v25, v24\n\tvfadd.vv v25, v25, v21\n\tvfadd.vf v25, v25, %4\n\tvfcvt.rtz.x.f.v v26, v22\n\tvadd.vx v26, v26, %13\n\tvsll.vi v26, v26, 23\n\tvfmul.vv v20, v25, v26" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v20", "v21", "v22", "v23", "v24", "v25", "v26", "memory");
              asm volatile("vfdiv.vv v1, v20, v2" :  :  : "v1", "memory");
              asm volatile("vle32.v v2, (%0)" :  : "r"(&I[operator_batch + 2][t4 + 80]) : "v2", "memory");
              asm volatile("vfmin.vf v21, v2, %0\n\tvfmax.vf v21, v21, %1\n\tvfmul.vf v22, v21, %2\n\tvfadd.vf v22, v22, %3\n\tvfcvt.rtz.x.f.v v26, v22\n\tvfcvt.f.x.v v23, v26\n\tvmflt.vv v0, v22, v23\n\tvfsub.vf v24, v23, %4\n\tvmerge.vvm v22, v23, v24, v0\n\tvfmul.vf v23, v22, %5\n\tvfsub.vv v21, v21, v23\n\tvfmul.vf v23, v22, %6\n\tvfsub.vv v21, v21, v23\n\tvfmul.vv v24, v21, v21\n\tvfmv.v.f v25, %7\n\tvfmul.vv v25, v25, v21\n\tvfadd.vf v25, v25, %8\n\tvfmul.vv v25, v25, v21\n\tvfadd.vf v25, v25, %9\n\tvfmul.vv v25, v25, v21\n\tvfadd.vf v25, v25, %10\n\tvfmul.vv v25, v25, v21\n\tvfadd.vf v25, v25, %11\n\tvfmul.vv v25, v25, v21\n\tvfadd.vf v25, v25, %12\n\tvfmul.vv v25, v25, v24\n\tvfadd.vv v25, v25, v21\n\tvfadd.vf v25, v25, %4\n\tvfcvt.rtz.x.f.v v26, v22\n\tvadd.vx v26, v26, %13\n\tvsll.vi v26, v26, 23\n\tvfmul.vv v20, v25, v26" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v20", "v21", "v22", "v23", "v24", "v25", "v26", "memory");
              asm volatile("vfdiv.vv v2, v20, v4" :  :  : "v2", "memory");
              asm volatile("vse32.v v3, (%0)" :  : "r"(&Y[operator_batch + 0][t4]) : "memory");
              asm volatile("vse32.v v5, (%0)" :  : "r"(&Y[operator_batch + 1][t4]) : "memory");
              asm volatile("vse32.v v7, (%0)" :  : "r"(&Y[operator_batch + 2][t4]) : "memory");
              asm volatile("vse32.v v6, (%0)" :  : "r"(&Y[operator_batch + 0][t4 + 16]) : "memory");
              asm volatile("vse32.v v8, (%0)" :  : "r"(&Y[operator_batch + 1][t4 + 16]) : "memory");
              asm volatile("vse32.v v9, (%0)" :  : "r"(&Y[operator_batch + 2][t4 + 16]) : "memory");
              asm volatile("vse32.v v10, (%0)" :  : "r"(&Y[operator_batch + 0][t4 + 32]) : "memory");
              asm volatile("vse32.v v11, (%0)" :  : "r"(&Y[operator_batch + 1][t4 + 32]) : "memory");
              asm volatile("vse32.v v12, (%0)" :  : "r"(&Y[operator_batch + 2][t4 + 32]) : "memory");
              asm volatile("vse32.v v13, (%0)" :  : "r"(&Y[operator_batch + 0][t4 + 48]) : "memory");
              asm volatile("vse32.v v14, (%0)" :  : "r"(&Y[operator_batch + 1][t4 + 48]) : "memory");
              asm volatile("vse32.v v15, (%0)" :  : "r"(&Y[operator_batch + 2][t4 + 48]) : "memory");
              asm volatile("vse32.v v16, (%0)" :  : "r"(&Y[operator_batch + 0][t4 + 64]) : "memory");
              asm volatile("vse32.v v17, (%0)" :  : "r"(&Y[operator_batch + 1][t4 + 64]) : "memory");
              asm volatile("vse32.v v18, (%0)" :  : "r"(&Y[operator_batch + 2][t4 + 64]) : "memory");
              asm volatile("vse32.v v19, (%0)" :  : "r"(&Y[operator_batch + 0][t4 + 80]) : "memory");
              asm volatile("vse32.v v1, (%0)" :  : "r"(&Y[operator_batch + 1][t4 + 80]) : "memory");
              asm volatile("vse32.v v2, (%0)" :  : "r"(&Y[operator_batch + 2][t4 + 80]) : "memory");
            }
          }

        }
        {
          size_t rv_vl14 = 4;
          asm volatile("vsetivli zero, 4, e32, m1, ta, ma" :  :  : "memory");
          {
            asm volatile("vle32.v v1, (%0)" :  : "r"(&I[operator_batch + 0][t4]) : "v1", "memory");
            asm volatile("vfmin.vf v3, v1, %0\n\tvfmax.vf v3, v3, %1\n\tvfmul.vf v4, v3, %2\n\tvfadd.vf v4, v4, %3\n\tvfcvt.rtz.x.f.v v8, v4\n\tvfcvt.f.x.v v5, v8\n\tvmflt.vv v0, v4, v5\n\tvfsub.vf v6, v5, %4\n\tvmerge.vvm v4, v5, v6, v0\n\tvfmul.vf v5, v4, %5\n\tvfsub.vv v3, v3, v5\n\tvfmul.vf v5, v4, %6\n\tvfsub.vv v3, v3, v5\n\tvfmul.vv v6, v3, v3\n\tvfmv.v.f v7, %7\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %8\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %9\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %10\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %11\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %12\n\tvfmul.vv v7, v7, v6\n\tvfadd.vv v7, v7, v3\n\tvfadd.vf v7, v7, %4\n\tvfcvt.rtz.x.f.v v8, v4\n\tvadd.vx v8, v8, %13\n\tvsll.vi v8, v8, 23\n\tvfmul.vv v2, v7, v8" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v2", "v3", "v4", "v5", "v6", "v7", "v8", "memory");
            asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(total[operator_batch + 0])) : "v1", "memory");
            asm volatile("vfdiv.vv v3, v2, v1" :  :  : "v3", "memory");
            asm volatile("vle32.v v1, (%0)" :  : "r"(&I[operator_batch + 1][t4]) : "v1", "memory");
            asm volatile("vfmin.vf v4, v1, %0\n\tvfmax.vf v4, v4, %1\n\tvfmul.vf v5, v4, %2\n\tvfadd.vf v5, v5, %3\n\tvfcvt.rtz.x.f.v v9, v5\n\tvfcvt.f.x.v v6, v9\n\tvmflt.vv v0, v5, v6\n\tvfsub.vf v7, v6, %4\n\tvmerge.vvm v5, v6, v7, v0\n\tvfmul.vf v6, v5, %5\n\tvfsub.vv v4, v4, v6\n\tvfmul.vf v6, v5, %6\n\tvfsub.vv v4, v4, v6\n\tvfmul.vv v7, v4, v4\n\tvfmv.v.f v8, %7\n\tvfmul.vv v8, v8, v4\n\tvfadd.vf v8, v8, %8\n\tvfmul.vv v8, v8, v4\n\tvfadd.vf v8, v8, %9\n\tvfmul.vv v8, v8, v4\n\tvfadd.vf v8, v8, %10\n\tvfmul.vv v8, v8, v4\n\tvfadd.vf v8, v8, %11\n\tvfmul.vv v8, v8, v4\n\tvfadd.vf v8, v8, %12\n\tvfmul.vv v8, v8, v7\n\tvfadd.vv v8, v8, v4\n\tvfadd.vf v8, v8, %4\n\tvfcvt.rtz.x.f.v v9, v5\n\tvadd.vx v9, v9, %13\n\tvsll.vi v9, v9, 23\n\tvfmul.vv v2, v8, v9" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v2", "v4", "v5", "v6", "v7", "v8", "v9", "memory");
            asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(total[operator_batch + 1])) : "v1", "memory");
            asm volatile("vfdiv.vv v4, v2, v1" :  :  : "v4", "memory");
            asm volatile("vle32.v v1, (%0)" :  : "r"(&I[operator_batch + 2][t4]) : "v1", "memory");
            asm volatile("vfmin.vf v5, v1, %0\n\tvfmax.vf v5, v5, %1\n\tvfmul.vf v6, v5, %2\n\tvfadd.vf v6, v6, %3\n\tvfcvt.rtz.x.f.v v10, v6\n\tvfcvt.f.x.v v7, v10\n\tvmflt.vv v0, v6, v7\n\tvfsub.vf v8, v7, %4\n\tvmerge.vvm v6, v7, v8, v0\n\tvfmul.vf v7, v6, %5\n\tvfsub.vv v5, v5, v7\n\tvfmul.vf v7, v6, %6\n\tvfsub.vv v5, v5, v7\n\tvfmul.vv v8, v5, v5\n\tvfmv.v.f v9, %7\n\tvfmul.vv v9, v9, v5\n\tvfadd.vf v9, v9, %8\n\tvfmul.vv v9, v9, v5\n\tvfadd.vf v9, v9, %9\n\tvfmul.vv v9, v9, v5\n\tvfadd.vf v9, v9, %10\n\tvfmul.vv v9, v9, v5\n\tvfadd.vf v9, v9, %11\n\tvfmul.vv v9, v9, v5\n\tvfadd.vf v9, v9, %12\n\tvfmul.vv v9, v9, v8\n\tvfadd.vv v9, v9, v5\n\tvfadd.vf v9, v9, %4\n\tvfcvt.rtz.x.f.v v10, v6\n\tvadd.vx v10, v10, %13\n\tvsll.vi v10, v10, 23\n\tvfmul.vv v2, v9, v10" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v2", "v5", "v6", "v7", "v8", "v9", "v10", "memory");
            asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(total[operator_batch + 2])) : "v1", "memory");
            asm volatile("vfdiv.vv v5, v2, v1" :  :  : "v5", "memory");
            asm volatile("vse32.v v3, (%0)" :  : "r"(&Y[operator_batch + 0][t4]) : "memory");
            asm volatile("vse32.v v4, (%0)" :  : "r"(&Y[operator_batch + 1][t4]) : "memory");
            asm volatile("vse32.v v5, (%0)" :  : "r"(&Y[operator_batch + 2][t4]) : "memory");
          }
        }
        t4 += 4;
      }
    }

    for (operator_batch = operator_batch; operator_batch < 32; operator_batch++)
    {
      {
        total[operator_batch] = 0.0f;
        {
          {
            {
              asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
              asm volatile("vfmv.s.f v31, %0" :  : "f"(total[operator_batch]) : "v31", "memory");
              {
                t4 = 0;
                {
                  for (; (t4 + 15) <= 99; t4 += 16)
                  {
                    size_t rv_vl84 = 16;
                    {
                      asm volatile("vle32.v v1, (%0)" :  : "r"(&I[operator_batch][t4]) : "v1", "memory");
                      asm volatile("vfmin.vf v3, v1, %0\n\tvfmax.vf v3, v3, %1\n\tvfmul.vf v4, v3, %2\n\tvfadd.vf v4, v4, %3\n\tvfcvt.rtz.x.f.v v8, v4\n\tvfcvt.f.x.v v5, v8\n\tvmflt.vv v0, v4, v5\n\tvfsub.vf v6, v5, %4\n\tvmerge.vvm v4, v5, v6, v0\n\tvfmul.vf v5, v4, %5\n\tvfsub.vv v3, v3, v5\n\tvfmul.vf v5, v4, %6\n\tvfsub.vv v3, v3, v5\n\tvfmul.vv v6, v3, v3\n\tvfmv.v.f v7, %7\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %8\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %9\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %10\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %11\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %12\n\tvfmul.vv v7, v7, v6\n\tvfadd.vv v7, v7, v3\n\tvfadd.vf v7, v7, %4\n\tvfcvt.rtz.x.f.v v8, v4\n\tvadd.vx v8, v8, %13\n\tvsll.vi v8, v8, 23\n\tvfmul.vv v2, v7, v8" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v2", "v3", "v4", "v5", "v6", "v7", "v8", "memory");
                      asm volatile("vfredosum.vs v31, v2, v31" :  :  : "v31", "memory");
                    }
                  }

                }
                {
                  size_t rv_vl84 = 4;
                  asm volatile("vsetivli zero, 4, e32, m1, ta, ma" :  :  : "memory");
                  {
                    asm volatile("vle32.v v1, (%0)" :  : "r"(&I[operator_batch][t4]) : "v1", "memory");
                    asm volatile("vfmin.vf v3, v1, %0\n\tvfmax.vf v3, v3, %1\n\tvfmul.vf v4, v3, %2\n\tvfadd.vf v4, v4, %3\n\tvfcvt.rtz.x.f.v v8, v4\n\tvfcvt.f.x.v v5, v8\n\tvmflt.vv v0, v4, v5\n\tvfsub.vf v6, v5, %4\n\tvmerge.vvm v4, v5, v6, v0\n\tvfmul.vf v5, v4, %5\n\tvfsub.vv v3, v3, v5\n\tvfmul.vf v5, v4, %6\n\tvfsub.vv v3, v3, v5\n\tvfmul.vv v6, v3, v3\n\tvfmv.v.f v7, %7\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %8\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %9\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %10\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %11\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %12\n\tvfmul.vv v7, v7, v6\n\tvfadd.vv v7, v7, v3\n\tvfadd.vf v7, v7, %4\n\tvfcvt.rtz.x.f.v v8, v4\n\tvadd.vx v8, v8, %13\n\tvsll.vi v8, v8, 23\n\tvfmul.vv v2, v7, v8" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v2", "v3", "v4", "v5", "v6", "v7", "v8", "memory");
                    asm volatile("vfredosum.vs v31, v2, v31" :  :  : "v31", "memory");
                  }
                }
                t4 += 4;
              }
              asm volatile("vfmv.f.s %0, v31" : "=f"(total[operator_batch]) :  : "memory");
            }
          }
        }
      }
      {
        {
          {
            t4 = 0;
            {
              if ((t4 + 95) <= 99)
                asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
              for (; (t4 + 95) <= 99; t4 += 96)
              {
                size_t rv_vl89 = 16;
                {
                  asm volatile("vle32.v v1, (%0)" :  : "r"(&I[operator_batch][t4]) : "v1", "memory");
                  asm volatile("vfmin.vf v3, v1, %0\n\tvfmax.vf v3, v3, %1\n\tvfmul.vf v4, v3, %2\n\tvfadd.vf v4, v4, %3\n\tvfcvt.rtz.x.f.v v8, v4\n\tvfcvt.f.x.v v5, v8\n\tvmflt.vv v0, v4, v5\n\tvfsub.vf v6, v5, %4\n\tvmerge.vvm v4, v5, v6, v0\n\tvfmul.vf v5, v4, %5\n\tvfsub.vv v3, v3, v5\n\tvfmul.vf v5, v4, %6\n\tvfsub.vv v3, v3, v5\n\tvfmul.vv v6, v3, v3\n\tvfmv.v.f v7, %7\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %8\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %9\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %10\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %11\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %12\n\tvfmul.vv v7, v7, v6\n\tvfadd.vv v7, v7, v3\n\tvfadd.vf v7, v7, %4\n\tvfcvt.rtz.x.f.v v8, v4\n\tvadd.vx v8, v8, %13\n\tvsll.vi v8, v8, 23\n\tvfmul.vv v2, v7, v8" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v2", "v3", "v4", "v5", "v6", "v7", "v8", "memory");
                  asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(total[operator_batch])) : "v1", "memory");
                  asm volatile("vfdiv.vv v3, v2, v1" :  :  : "v3", "memory");
                  asm volatile("vle32.v v2, (%0)" :  : "r"(&I[operator_batch][t4 + 16]) : "v2", "memory");
                  asm volatile("vfmin.vf v5, v2, %0\n\tvfmax.vf v5, v5, %1\n\tvfmul.vf v6, v5, %2\n\tvfadd.vf v6, v6, %3\n\tvfcvt.rtz.x.f.v v10, v6\n\tvfcvt.f.x.v v7, v10\n\tvmflt.vv v0, v6, v7\n\tvfsub.vf v8, v7, %4\n\tvmerge.vvm v6, v7, v8, v0\n\tvfmul.vf v7, v6, %5\n\tvfsub.vv v5, v5, v7\n\tvfmul.vf v7, v6, %6\n\tvfsub.vv v5, v5, v7\n\tvfmul.vv v8, v5, v5\n\tvfmv.v.f v9, %7\n\tvfmul.vv v9, v9, v5\n\tvfadd.vf v9, v9, %8\n\tvfmul.vv v9, v9, v5\n\tvfadd.vf v9, v9, %9\n\tvfmul.vv v9, v9, v5\n\tvfadd.vf v9, v9, %10\n\tvfmul.vv v9, v9, v5\n\tvfadd.vf v9, v9, %11\n\tvfmul.vv v9, v9, v5\n\tvfadd.vf v9, v9, %12\n\tvfmul.vv v9, v9, v8\n\tvfadd.vv v9, v9, v5\n\tvfadd.vf v9, v9, %4\n\tvfcvt.rtz.x.f.v v10, v6\n\tvadd.vx v10, v10, %13\n\tvsll.vi v10, v10, 23\n\tvfmul.vv v4, v9, v10" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v4", "v5", "v6", "v7", "v8", "v9", "v10", "memory");
                  asm volatile("vfdiv.vv v2, v4, v1" :  :  : "v2", "memory");
                  asm volatile("vle32.v v4, (%0)" :  : "r"(&I[operator_batch][t4 + 32]) : "v4", "memory");
                  asm volatile("vfmin.vf v6, v4, %0\n\tvfmax.vf v6, v6, %1\n\tvfmul.vf v7, v6, %2\n\tvfadd.vf v7, v7, %3\n\tvfcvt.rtz.x.f.v v11, v7\n\tvfcvt.f.x.v v8, v11\n\tvmflt.vv v0, v7, v8\n\tvfsub.vf v9, v8, %4\n\tvmerge.vvm v7, v8, v9, v0\n\tvfmul.vf v8, v7, %5\n\tvfsub.vv v6, v6, v8\n\tvfmul.vf v8, v7, %6\n\tvfsub.vv v6, v6, v8\n\tvfmul.vv v9, v6, v6\n\tvfmv.v.f v10, %7\n\tvfmul.vv v10, v10, v6\n\tvfadd.vf v10, v10, %8\n\tvfmul.vv v10, v10, v6\n\tvfadd.vf v10, v10, %9\n\tvfmul.vv v10, v10, v6\n\tvfadd.vf v10, v10, %10\n\tvfmul.vv v10, v10, v6\n\tvfadd.vf v10, v10, %11\n\tvfmul.vv v10, v10, v6\n\tvfadd.vf v10, v10, %12\n\tvfmul.vv v10, v10, v9\n\tvfadd.vv v10, v10, v6\n\tvfadd.vf v10, v10, %4\n\tvfcvt.rtz.x.f.v v11, v7\n\tvadd.vx v11, v11, %13\n\tvsll.vi v11, v11, 23\n\tvfmul.vv v5, v10, v11" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v5", "v6", "v7", "v8", "v9", "v10", "v11", "memory");
                  asm volatile("vfdiv.vv v4, v5, v1" :  :  : "v4", "memory");
                  asm volatile("vle32.v v5, (%0)" :  : "r"(&I[operator_batch][t4 + 48]) : "v5", "memory");
                  asm volatile("vfmin.vf v7, v5, %0\n\tvfmax.vf v7, v7, %1\n\tvfmul.vf v8, v7, %2\n\tvfadd.vf v8, v8, %3\n\tvfcvt.rtz.x.f.v v12, v8\n\tvfcvt.f.x.v v9, v12\n\tvmflt.vv v0, v8, v9\n\tvfsub.vf v10, v9, %4\n\tvmerge.vvm v8, v9, v10, v0\n\tvfmul.vf v9, v8, %5\n\tvfsub.vv v7, v7, v9\n\tvfmul.vf v9, v8, %6\n\tvfsub.vv v7, v7, v9\n\tvfmul.vv v10, v7, v7\n\tvfmv.v.f v11, %7\n\tvfmul.vv v11, v11, v7\n\tvfadd.vf v11, v11, %8\n\tvfmul.vv v11, v11, v7\n\tvfadd.vf v11, v11, %9\n\tvfmul.vv v11, v11, v7\n\tvfadd.vf v11, v11, %10\n\tvfmul.vv v11, v11, v7\n\tvfadd.vf v11, v11, %11\n\tvfmul.vv v11, v11, v7\n\tvfadd.vf v11, v11, %12\n\tvfmul.vv v11, v11, v10\n\tvfadd.vv v11, v11, v7\n\tvfadd.vf v11, v11, %4\n\tvfcvt.rtz.x.f.v v12, v8\n\tvadd.vx v12, v12, %13\n\tvsll.vi v12, v12, 23\n\tvfmul.vv v6, v11, v12" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v6", "v7", "v8", "v9", "v10", "v11", "v12", "memory");
                  asm volatile("vfdiv.vv v5, v6, v1" :  :  : "v5", "memory");
                  asm volatile("vle32.v v6, (%0)" :  : "r"(&I[operator_batch][t4 + 64]) : "v6", "memory");
                  asm volatile("vfmin.vf v8, v6, %0\n\tvfmax.vf v8, v8, %1\n\tvfmul.vf v9, v8, %2\n\tvfadd.vf v9, v9, %3\n\tvfcvt.rtz.x.f.v v13, v9\n\tvfcvt.f.x.v v10, v13\n\tvmflt.vv v0, v9, v10\n\tvfsub.vf v11, v10, %4\n\tvmerge.vvm v9, v10, v11, v0\n\tvfmul.vf v10, v9, %5\n\tvfsub.vv v8, v8, v10\n\tvfmul.vf v10, v9, %6\n\tvfsub.vv v8, v8, v10\n\tvfmul.vv v11, v8, v8\n\tvfmv.v.f v12, %7\n\tvfmul.vv v12, v12, v8\n\tvfadd.vf v12, v12, %8\n\tvfmul.vv v12, v12, v8\n\tvfadd.vf v12, v12, %9\n\tvfmul.vv v12, v12, v8\n\tvfadd.vf v12, v12, %10\n\tvfmul.vv v12, v12, v8\n\tvfadd.vf v12, v12, %11\n\tvfmul.vv v12, v12, v8\n\tvfadd.vf v12, v12, %12\n\tvfmul.vv v12, v12, v11\n\tvfadd.vv v12, v12, v8\n\tvfadd.vf v12, v12, %4\n\tvfcvt.rtz.x.f.v v13, v9\n\tvadd.vx v13, v13, %13\n\tvsll.vi v13, v13, 23\n\tvfmul.vv v7, v12, v13" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v7", "v8", "v9", "v10", "v11", "v12", "v13", "memory");
                  asm volatile("vfdiv.vv v6, v7, v1" :  :  : "v6", "memory");
                  asm volatile("vle32.v v7, (%0)" :  : "r"(&I[operator_batch][t4 + 80]) : "v7", "memory");
                  asm volatile("vfmin.vf v9, v7, %0\n\tvfmax.vf v9, v9, %1\n\tvfmul.vf v10, v9, %2\n\tvfadd.vf v10, v10, %3\n\tvfcvt.rtz.x.f.v v14, v10\n\tvfcvt.f.x.v v11, v14\n\tvmflt.vv v0, v10, v11\n\tvfsub.vf v12, v11, %4\n\tvmerge.vvm v10, v11, v12, v0\n\tvfmul.vf v11, v10, %5\n\tvfsub.vv v9, v9, v11\n\tvfmul.vf v11, v10, %6\n\tvfsub.vv v9, v9, v11\n\tvfmul.vv v12, v9, v9\n\tvfmv.v.f v13, %7\n\tvfmul.vv v13, v13, v9\n\tvfadd.vf v13, v13, %8\n\tvfmul.vv v13, v13, v9\n\tvfadd.vf v13, v13, %9\n\tvfmul.vv v13, v13, v9\n\tvfadd.vf v13, v13, %10\n\tvfmul.vv v13, v13, v9\n\tvfadd.vf v13, v13, %11\n\tvfmul.vv v13, v13, v9\n\tvfadd.vf v13, v13, %12\n\tvfmul.vv v13, v13, v12\n\tvfadd.vv v13, v13, v9\n\tvfadd.vf v13, v13, %4\n\tvfcvt.rtz.x.f.v v14, v10\n\tvadd.vx v14, v14, %13\n\tvsll.vi v14, v14, 23\n\tvfmul.vv v8, v13, v14" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v8", "v9", "v10", "v11", "v12", "v13", "v14", "memory");
                  asm volatile("vfdiv.vv v7, v8, v1" :  :  : "v7", "memory");
                  asm volatile("vse32.v v3, (%0)" :  : "r"(&Y[operator_batch][t4]) : "memory");
                  asm volatile("vse32.v v2, (%0)" :  : "r"(&Y[operator_batch][t4 + 16]) : "memory");
                  asm volatile("vse32.v v4, (%0)" :  : "r"(&Y[operator_batch][t4 + 32]) : "memory");
                  asm volatile("vse32.v v5, (%0)" :  : "r"(&Y[operator_batch][t4 + 48]) : "memory");
                  asm volatile("vse32.v v6, (%0)" :  : "r"(&Y[operator_batch][t4 + 64]) : "memory");
                  asm volatile("vse32.v v7, (%0)" :  : "r"(&Y[operator_batch][t4 + 80]) : "memory");
                }
              }

            }
            {
              size_t rv_vl89 = 4;
              asm volatile("vsetivli zero, 4, e32, m1, ta, ma" :  :  : "memory");
              {
                asm volatile("vle32.v v1, (%0)" :  : "r"(&I[operator_batch][t4]) : "v1", "memory");
                asm volatile("vfmin.vf v3, v1, %0\n\tvfmax.vf v3, v3, %1\n\tvfmul.vf v4, v3, %2\n\tvfadd.vf v4, v4, %3\n\tvfcvt.rtz.x.f.v v8, v4\n\tvfcvt.f.x.v v5, v8\n\tvmflt.vv v0, v4, v5\n\tvfsub.vf v6, v5, %4\n\tvmerge.vvm v4, v5, v6, v0\n\tvfmul.vf v5, v4, %5\n\tvfsub.vv v3, v3, v5\n\tvfmul.vf v5, v4, %6\n\tvfsub.vv v3, v3, v5\n\tvfmul.vv v6, v3, v3\n\tvfmv.v.f v7, %7\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %8\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %9\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %10\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %11\n\tvfmul.vv v7, v7, v3\n\tvfadd.vf v7, v7, %12\n\tvfmul.vv v7, v7, v6\n\tvfadd.vv v7, v7, v3\n\tvfadd.vf v7, v7, %4\n\tvfcvt.rtz.x.f.v v8, v4\n\tvadd.vx v8, v8, %13\n\tvsll.vi v8, v8, 23\n\tvfmul.vv v2, v7, v8" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v2", "v3", "v4", "v5", "v6", "v7", "v8", "memory");
                asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(total[operator_batch])) : "v1", "memory");
                asm volatile("vfdiv.vv v3, v2, v1" :  :  : "v3", "memory");
                asm volatile("vse32.v v3, (%0)" :  : "r"(&Y[operator_batch][t4]) : "memory");
              }
            }
            t4 += 4;
          }
        }
      }
    }

  }
}


