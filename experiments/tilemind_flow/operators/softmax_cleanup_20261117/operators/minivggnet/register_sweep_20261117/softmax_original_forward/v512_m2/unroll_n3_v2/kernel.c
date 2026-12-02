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
        asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :  : "r"((size_t)32) : "memory");
        asm volatile("vfmv.s.f v31, %0" :  : "f"(total[operator_batch + 0]) : "v31", "memory");
        asm volatile("vfmv.s.f v30, %0" :  : "f"(total[operator_batch + 1]) : "v30", "memory");
        asm volatile("vfmv.s.f v29, %0" :  : "f"(total[operator_batch + 2]) : "v29", "memory");
        {
          t4 = 0;
          {
            for (; (t4 + 31) <= 99; t4 += 32)
            {
              size_t rv_vl1 = 32;
              {
                asm volatile("vle32.v v2, (%0)" :  : "r"(&I[operator_batch + 0][t4]) : "v2", "v3", "memory");
                asm volatile("vfmin.vf v6, v2, %0\n\tvfmax.vf v6, v6, %1\n\tvfmul.vf v8, v6, %2\n\tvfadd.vf v8, v8, %3\n\tvfcvt.rtz.x.f.v v16, v8\n\tvfcvt.f.x.v v10, v16\n\tvmflt.vv v0, v8, v10\n\tvfsub.vf v12, v10, %4\n\tvmerge.vvm v8, v10, v12, v0\n\tvfmul.vf v10, v8, %5\n\tvfsub.vv v6, v6, v10\n\tvfmul.vf v10, v8, %6\n\tvfsub.vv v6, v6, v10\n\tvfmul.vv v12, v6, v6\n\tvfmv.v.f v14, %7\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %8\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %9\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %10\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %11\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %12\n\tvfmul.vv v14, v14, v12\n\tvfadd.vv v14, v14, v6\n\tvfadd.vf v14, v14, %4\n\tvfcvt.rtz.x.f.v v16, v8\n\tvadd.vx v16, v16, %13\n\tvsll.vi v16, v16, 23\n\tvfmul.vv v4, v14, v16" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v4", "v5", "v6", "v7", "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15", "v16", "v17", "memory");
                asm volatile("vfredosum.vs v31, v4, v31" :  :  : "v31", "memory");
                asm volatile("vle32.v v2, (%0)" :  : "r"(&I[operator_batch + 1][t4]) : "v2", "v3", "memory");
                asm volatile("vfmin.vf v6, v2, %0\n\tvfmax.vf v6, v6, %1\n\tvfmul.vf v8, v6, %2\n\tvfadd.vf v8, v8, %3\n\tvfcvt.rtz.x.f.v v16, v8\n\tvfcvt.f.x.v v10, v16\n\tvmflt.vv v0, v8, v10\n\tvfsub.vf v12, v10, %4\n\tvmerge.vvm v8, v10, v12, v0\n\tvfmul.vf v10, v8, %5\n\tvfsub.vv v6, v6, v10\n\tvfmul.vf v10, v8, %6\n\tvfsub.vv v6, v6, v10\n\tvfmul.vv v12, v6, v6\n\tvfmv.v.f v14, %7\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %8\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %9\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %10\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %11\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %12\n\tvfmul.vv v14, v14, v12\n\tvfadd.vv v14, v14, v6\n\tvfadd.vf v14, v14, %4\n\tvfcvt.rtz.x.f.v v16, v8\n\tvadd.vx v16, v16, %13\n\tvsll.vi v16, v16, 23\n\tvfmul.vv v4, v14, v16" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v4", "v5", "v6", "v7", "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15", "v16", "v17", "memory");
                asm volatile("vfredosum.vs v30, v4, v30" :  :  : "v30", "memory");
                asm volatile("vle32.v v2, (%0)" :  : "r"(&I[operator_batch + 2][t4]) : "v2", "v3", "memory");
                asm volatile("vfmin.vf v6, v2, %0\n\tvfmax.vf v6, v6, %1\n\tvfmul.vf v8, v6, %2\n\tvfadd.vf v8, v8, %3\n\tvfcvt.rtz.x.f.v v16, v8\n\tvfcvt.f.x.v v10, v16\n\tvmflt.vv v0, v8, v10\n\tvfsub.vf v12, v10, %4\n\tvmerge.vvm v8, v10, v12, v0\n\tvfmul.vf v10, v8, %5\n\tvfsub.vv v6, v6, v10\n\tvfmul.vf v10, v8, %6\n\tvfsub.vv v6, v6, v10\n\tvfmul.vv v12, v6, v6\n\tvfmv.v.f v14, %7\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %8\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %9\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %10\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %11\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %12\n\tvfmul.vv v14, v14, v12\n\tvfadd.vv v14, v14, v6\n\tvfadd.vf v14, v14, %4\n\tvfcvt.rtz.x.f.v v16, v8\n\tvadd.vx v16, v16, %13\n\tvsll.vi v16, v16, 23\n\tvfmul.vv v4, v14, v16" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v4", "v5", "v6", "v7", "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15", "v16", "v17", "memory");
                asm volatile("vfredosum.vs v29, v4, v29" :  :  : "v29", "memory");
              }
            }

          }
          {
            size_t rv_vl1 = 4;
            asm volatile("vsetivli zero, 4, e32, m2, ta, ma" :  :  : "memory");
            {
              asm volatile("vle32.v v2, (%0)" :  : "r"(&I[operator_batch + 0][t4]) : "v2", "v3", "memory");
              asm volatile("vfmin.vf v6, v2, %0\n\tvfmax.vf v6, v6, %1\n\tvfmul.vf v8, v6, %2\n\tvfadd.vf v8, v8, %3\n\tvfcvt.rtz.x.f.v v16, v8\n\tvfcvt.f.x.v v10, v16\n\tvmflt.vv v0, v8, v10\n\tvfsub.vf v12, v10, %4\n\tvmerge.vvm v8, v10, v12, v0\n\tvfmul.vf v10, v8, %5\n\tvfsub.vv v6, v6, v10\n\tvfmul.vf v10, v8, %6\n\tvfsub.vv v6, v6, v10\n\tvfmul.vv v12, v6, v6\n\tvfmv.v.f v14, %7\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %8\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %9\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %10\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %11\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %12\n\tvfmul.vv v14, v14, v12\n\tvfadd.vv v14, v14, v6\n\tvfadd.vf v14, v14, %4\n\tvfcvt.rtz.x.f.v v16, v8\n\tvadd.vx v16, v16, %13\n\tvsll.vi v16, v16, 23\n\tvfmul.vv v4, v14, v16" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v4", "v5", "v6", "v7", "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15", "v16", "v17", "memory");
              asm volatile("vfredosum.vs v31, v4, v31" :  :  : "v31", "memory");
              asm volatile("vle32.v v2, (%0)" :  : "r"(&I[operator_batch + 1][t4]) : "v2", "v3", "memory");
              asm volatile("vfmin.vf v6, v2, %0\n\tvfmax.vf v6, v6, %1\n\tvfmul.vf v8, v6, %2\n\tvfadd.vf v8, v8, %3\n\tvfcvt.rtz.x.f.v v16, v8\n\tvfcvt.f.x.v v10, v16\n\tvmflt.vv v0, v8, v10\n\tvfsub.vf v12, v10, %4\n\tvmerge.vvm v8, v10, v12, v0\n\tvfmul.vf v10, v8, %5\n\tvfsub.vv v6, v6, v10\n\tvfmul.vf v10, v8, %6\n\tvfsub.vv v6, v6, v10\n\tvfmul.vv v12, v6, v6\n\tvfmv.v.f v14, %7\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %8\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %9\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %10\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %11\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %12\n\tvfmul.vv v14, v14, v12\n\tvfadd.vv v14, v14, v6\n\tvfadd.vf v14, v14, %4\n\tvfcvt.rtz.x.f.v v16, v8\n\tvadd.vx v16, v16, %13\n\tvsll.vi v16, v16, 23\n\tvfmul.vv v4, v14, v16" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v4", "v5", "v6", "v7", "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15", "v16", "v17", "memory");
              asm volatile("vfredosum.vs v30, v4, v30" :  :  : "v30", "memory");
              asm volatile("vle32.v v2, (%0)" :  : "r"(&I[operator_batch + 2][t4]) : "v2", "v3", "memory");
              asm volatile("vfmin.vf v6, v2, %0\n\tvfmax.vf v6, v6, %1\n\tvfmul.vf v8, v6, %2\n\tvfadd.vf v8, v8, %3\n\tvfcvt.rtz.x.f.v v16, v8\n\tvfcvt.f.x.v v10, v16\n\tvmflt.vv v0, v8, v10\n\tvfsub.vf v12, v10, %4\n\tvmerge.vvm v8, v10, v12, v0\n\tvfmul.vf v10, v8, %5\n\tvfsub.vv v6, v6, v10\n\tvfmul.vf v10, v8, %6\n\tvfsub.vv v6, v6, v10\n\tvfmul.vv v12, v6, v6\n\tvfmv.v.f v14, %7\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %8\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %9\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %10\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %11\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %12\n\tvfmul.vv v14, v14, v12\n\tvfadd.vv v14, v14, v6\n\tvfadd.vf v14, v14, %4\n\tvfcvt.rtz.x.f.v v16, v8\n\tvadd.vx v16, v16, %13\n\tvsll.vi v16, v16, 23\n\tvfmul.vv v4, v14, v16" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v4", "v5", "v6", "v7", "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15", "v16", "v17", "memory");
              asm volatile("vfredosum.vs v29, v4, v29" :  :  : "v29", "memory");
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
          if ((t4 + 63) <= 99)
            asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :  : "r"((size_t)32) : "memory");
          for (; (t4 + 63) <= 99; t4 += 64)
          {
            size_t rv_vl14 = 32;
            {
              asm volatile("vle32.v v2, (%0)" :  : "r"(&I[operator_batch + 0][t4]) : "v2", "v3", "memory");
              asm volatile("vfmin.vf v6, v2, %0\n\tvfmax.vf v6, v6, %1\n\tvfmul.vf v8, v6, %2\n\tvfadd.vf v8, v8, %3\n\tvfcvt.rtz.x.f.v v16, v8\n\tvfcvt.f.x.v v10, v16\n\tvmflt.vv v0, v8, v10\n\tvfsub.vf v12, v10, %4\n\tvmerge.vvm v8, v10, v12, v0\n\tvfmul.vf v10, v8, %5\n\tvfsub.vv v6, v6, v10\n\tvfmul.vf v10, v8, %6\n\tvfsub.vv v6, v6, v10\n\tvfmul.vv v12, v6, v6\n\tvfmv.v.f v14, %7\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %8\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %9\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %10\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %11\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %12\n\tvfmul.vv v14, v14, v12\n\tvfadd.vv v14, v14, v6\n\tvfadd.vf v14, v14, %4\n\tvfcvt.rtz.x.f.v v16, v8\n\tvadd.vx v16, v16, %13\n\tvsll.vi v16, v16, 23\n\tvfmul.vv v4, v14, v16" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v4", "v5", "v6", "v7", "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15", "v16", "v17", "memory");
              asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(total[operator_batch + 0])) : "v2", "v3", "memory");
              asm volatile("vfdiv.vv v6, v4, v2" :  :  : "v6", "v7", "memory");
              asm volatile("vle32.v v4, (%0)" :  : "r"(&I[operator_batch + 1][t4]) : "v4", "v5", "memory");
              asm volatile("vfmin.vf v10, v4, %0\n\tvfmax.vf v10, v10, %1\n\tvfmul.vf v12, v10, %2\n\tvfadd.vf v12, v12, %3\n\tvfcvt.rtz.x.f.v v20, v12\n\tvfcvt.f.x.v v14, v20\n\tvmflt.vv v0, v12, v14\n\tvfsub.vf v16, v14, %4\n\tvmerge.vvm v12, v14, v16, v0\n\tvfmul.vf v14, v12, %5\n\tvfsub.vv v10, v10, v14\n\tvfmul.vf v14, v12, %6\n\tvfsub.vv v10, v10, v14\n\tvfmul.vv v16, v10, v10\n\tvfmv.v.f v18, %7\n\tvfmul.vv v18, v18, v10\n\tvfadd.vf v18, v18, %8\n\tvfmul.vv v18, v18, v10\n\tvfadd.vf v18, v18, %9\n\tvfmul.vv v18, v18, v10\n\tvfadd.vf v18, v18, %10\n\tvfmul.vv v18, v18, v10\n\tvfadd.vf v18, v18, %11\n\tvfmul.vv v18, v18, v10\n\tvfadd.vf v18, v18, %12\n\tvfmul.vv v18, v18, v16\n\tvfadd.vv v18, v18, v10\n\tvfadd.vf v18, v18, %4\n\tvfcvt.rtz.x.f.v v20, v12\n\tvadd.vx v20, v20, %13\n\tvsll.vi v20, v20, 23\n\tvfmul.vv v8, v18, v20" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15", "v16", "v17", "v18", "v19", "v20", "v21", "memory");
              asm volatile("vfmv.v.f v4, %0" :  : "f"((float)(total[operator_batch + 1])) : "v4", "v5", "memory");
              asm volatile("vfdiv.vv v10, v8, v4" :  :  : "v10", "v11", "memory");
              asm volatile("vle32.v v8, (%0)" :  : "r"(&I[operator_batch + 2][t4]) : "v8", "v9", "memory");
              asm volatile("vfmin.vf v14, v8, %0\n\tvfmax.vf v14, v14, %1\n\tvfmul.vf v16, v14, %2\n\tvfadd.vf v16, v16, %3\n\tvfcvt.rtz.x.f.v v24, v16\n\tvfcvt.f.x.v v18, v24\n\tvmflt.vv v0, v16, v18\n\tvfsub.vf v20, v18, %4\n\tvmerge.vvm v16, v18, v20, v0\n\tvfmul.vf v18, v16, %5\n\tvfsub.vv v14, v14, v18\n\tvfmul.vf v18, v16, %6\n\tvfsub.vv v14, v14, v18\n\tvfmul.vv v20, v14, v14\n\tvfmv.v.f v22, %7\n\tvfmul.vv v22, v22, v14\n\tvfadd.vf v22, v22, %8\n\tvfmul.vv v22, v22, v14\n\tvfadd.vf v22, v22, %9\n\tvfmul.vv v22, v22, v14\n\tvfadd.vf v22, v22, %10\n\tvfmul.vv v22, v22, v14\n\tvfadd.vf v22, v22, %11\n\tvfmul.vv v22, v22, v14\n\tvfadd.vf v22, v22, %12\n\tvfmul.vv v22, v22, v20\n\tvfadd.vv v22, v22, v14\n\tvfadd.vf v22, v22, %4\n\tvfcvt.rtz.x.f.v v24, v16\n\tvadd.vx v24, v24, %13\n\tvsll.vi v24, v24, 23\n\tvfmul.vv v12, v22, v24" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v12", "v13", "v14", "v15", "v16", "v17", "v18", "v19", "v20", "v21", "v22", "v23", "v24", "v25", "memory");
              asm volatile("vfmv.v.f v8, %0" :  : "f"((float)(total[operator_batch + 2])) : "v8", "v9", "memory");
              asm volatile("vfdiv.vv v14, v12, v8" :  :  : "v14", "v15", "memory");
              asm volatile("vle32.v v12, (%0)" :  : "r"(&I[operator_batch + 0][t4 + 32]) : "v12", "v13", "memory");
              asm volatile("vfmin.vf v18, v12, %0\n\tvfmax.vf v18, v18, %1\n\tvfmul.vf v20, v18, %2\n\tvfadd.vf v20, v20, %3\n\tvfcvt.rtz.x.f.v v28, v20\n\tvfcvt.f.x.v v22, v28\n\tvmflt.vv v0, v20, v22\n\tvfsub.vf v24, v22, %4\n\tvmerge.vvm v20, v22, v24, v0\n\tvfmul.vf v22, v20, %5\n\tvfsub.vv v18, v18, v22\n\tvfmul.vf v22, v20, %6\n\tvfsub.vv v18, v18, v22\n\tvfmul.vv v24, v18, v18\n\tvfmv.v.f v26, %7\n\tvfmul.vv v26, v26, v18\n\tvfadd.vf v26, v26, %8\n\tvfmul.vv v26, v26, v18\n\tvfadd.vf v26, v26, %9\n\tvfmul.vv v26, v26, v18\n\tvfadd.vf v26, v26, %10\n\tvfmul.vv v26, v26, v18\n\tvfadd.vf v26, v26, %11\n\tvfmul.vv v26, v26, v18\n\tvfadd.vf v26, v26, %12\n\tvfmul.vv v26, v26, v24\n\tvfadd.vv v26, v26, v18\n\tvfadd.vf v26, v26, %4\n\tvfcvt.rtz.x.f.v v28, v20\n\tvadd.vx v28, v28, %13\n\tvsll.vi v28, v28, 23\n\tvfmul.vv v16, v26, v28" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v16", "v17", "v18", "v19", "v20", "v21", "v22", "v23", "v24", "v25", "v26", "v27", "v28", "v29", "memory");
              asm volatile("vfdiv.vv v12, v16, v2" :  :  : "v12", "v13", "memory");
              asm volatile("vle32.v v2, (%0)" :  : "r"(&I[operator_batch + 1][t4 + 32]) : "v2", "v3", "memory");
              asm volatile("vfmin.vf v18, v2, %0\n\tvfmax.vf v18, v18, %1\n\tvfmul.vf v20, v18, %2\n\tvfadd.vf v20, v20, %3\n\tvfcvt.rtz.x.f.v v28, v20\n\tvfcvt.f.x.v v22, v28\n\tvmflt.vv v0, v20, v22\n\tvfsub.vf v24, v22, %4\n\tvmerge.vvm v20, v22, v24, v0\n\tvfmul.vf v22, v20, %5\n\tvfsub.vv v18, v18, v22\n\tvfmul.vf v22, v20, %6\n\tvfsub.vv v18, v18, v22\n\tvfmul.vv v24, v18, v18\n\tvfmv.v.f v26, %7\n\tvfmul.vv v26, v26, v18\n\tvfadd.vf v26, v26, %8\n\tvfmul.vv v26, v26, v18\n\tvfadd.vf v26, v26, %9\n\tvfmul.vv v26, v26, v18\n\tvfadd.vf v26, v26, %10\n\tvfmul.vv v26, v26, v18\n\tvfadd.vf v26, v26, %11\n\tvfmul.vv v26, v26, v18\n\tvfadd.vf v26, v26, %12\n\tvfmul.vv v26, v26, v24\n\tvfadd.vv v26, v26, v18\n\tvfadd.vf v26, v26, %4\n\tvfcvt.rtz.x.f.v v28, v20\n\tvadd.vx v28, v28, %13\n\tvsll.vi v28, v28, 23\n\tvfmul.vv v16, v26, v28" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v16", "v17", "v18", "v19", "v20", "v21", "v22", "v23", "v24", "v25", "v26", "v27", "v28", "v29", "memory");
              asm volatile("vfdiv.vv v2, v16, v4" :  :  : "v2", "v3", "memory");
              asm volatile("vle32.v v4, (%0)" :  : "r"(&I[operator_batch + 2][t4 + 32]) : "v4", "v5", "memory");
              asm volatile("vfmin.vf v18, v4, %0\n\tvfmax.vf v18, v18, %1\n\tvfmul.vf v20, v18, %2\n\tvfadd.vf v20, v20, %3\n\tvfcvt.rtz.x.f.v v28, v20\n\tvfcvt.f.x.v v22, v28\n\tvmflt.vv v0, v20, v22\n\tvfsub.vf v24, v22, %4\n\tvmerge.vvm v20, v22, v24, v0\n\tvfmul.vf v22, v20, %5\n\tvfsub.vv v18, v18, v22\n\tvfmul.vf v22, v20, %6\n\tvfsub.vv v18, v18, v22\n\tvfmul.vv v24, v18, v18\n\tvfmv.v.f v26, %7\n\tvfmul.vv v26, v26, v18\n\tvfadd.vf v26, v26, %8\n\tvfmul.vv v26, v26, v18\n\tvfadd.vf v26, v26, %9\n\tvfmul.vv v26, v26, v18\n\tvfadd.vf v26, v26, %10\n\tvfmul.vv v26, v26, v18\n\tvfadd.vf v26, v26, %11\n\tvfmul.vv v26, v26, v18\n\tvfadd.vf v26, v26, %12\n\tvfmul.vv v26, v26, v24\n\tvfadd.vv v26, v26, v18\n\tvfadd.vf v26, v26, %4\n\tvfcvt.rtz.x.f.v v28, v20\n\tvadd.vx v28, v28, %13\n\tvsll.vi v28, v28, 23\n\tvfmul.vv v16, v26, v28" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v16", "v17", "v18", "v19", "v20", "v21", "v22", "v23", "v24", "v25", "v26", "v27", "v28", "v29", "memory");
              asm volatile("vfdiv.vv v4, v16, v8" :  :  : "v4", "v5", "memory");
              asm volatile("vse32.v v6, (%0)" :  : "r"(&Y[operator_batch + 0][t4]) : "memory");
              asm volatile("vse32.v v10, (%0)" :  : "r"(&Y[operator_batch + 1][t4]) : "memory");
              asm volatile("vse32.v v14, (%0)" :  : "r"(&Y[operator_batch + 2][t4]) : "memory");
              asm volatile("vse32.v v12, (%0)" :  : "r"(&Y[operator_batch + 0][t4 + 32]) : "memory");
              asm volatile("vse32.v v2, (%0)" :  : "r"(&Y[operator_batch + 1][t4 + 32]) : "memory");
              asm volatile("vse32.v v4, (%0)" :  : "r"(&Y[operator_batch + 2][t4 + 32]) : "memory");
            }
          }

        }
        {
          size_t rv_vl14 = 32;
          asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :  : "r"((size_t)32) : "memory");
          {
            asm volatile("vle32.v v2, (%0)" :  : "r"(&I[operator_batch + 0][t4]) : "v2", "v3", "memory");
            asm volatile("vfmin.vf v6, v2, %0\n\tvfmax.vf v6, v6, %1\n\tvfmul.vf v8, v6, %2\n\tvfadd.vf v8, v8, %3\n\tvfcvt.rtz.x.f.v v16, v8\n\tvfcvt.f.x.v v10, v16\n\tvmflt.vv v0, v8, v10\n\tvfsub.vf v12, v10, %4\n\tvmerge.vvm v8, v10, v12, v0\n\tvfmul.vf v10, v8, %5\n\tvfsub.vv v6, v6, v10\n\tvfmul.vf v10, v8, %6\n\tvfsub.vv v6, v6, v10\n\tvfmul.vv v12, v6, v6\n\tvfmv.v.f v14, %7\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %8\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %9\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %10\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %11\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %12\n\tvfmul.vv v14, v14, v12\n\tvfadd.vv v14, v14, v6\n\tvfadd.vf v14, v14, %4\n\tvfcvt.rtz.x.f.v v16, v8\n\tvadd.vx v16, v16, %13\n\tvsll.vi v16, v16, 23\n\tvfmul.vv v4, v14, v16" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v4", "v5", "v6", "v7", "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15", "v16", "v17", "memory");
            asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(total[operator_batch + 0])) : "v2", "v3", "memory");
            asm volatile("vfdiv.vv v6, v4, v2" :  :  : "v6", "v7", "memory");
            asm volatile("vle32.v v2, (%0)" :  : "r"(&I[operator_batch + 1][t4]) : "v2", "v3", "memory");
            asm volatile("vfmin.vf v8, v2, %0\n\tvfmax.vf v8, v8, %1\n\tvfmul.vf v10, v8, %2\n\tvfadd.vf v10, v10, %3\n\tvfcvt.rtz.x.f.v v18, v10\n\tvfcvt.f.x.v v12, v18\n\tvmflt.vv v0, v10, v12\n\tvfsub.vf v14, v12, %4\n\tvmerge.vvm v10, v12, v14, v0\n\tvfmul.vf v12, v10, %5\n\tvfsub.vv v8, v8, v12\n\tvfmul.vf v12, v10, %6\n\tvfsub.vv v8, v8, v12\n\tvfmul.vv v14, v8, v8\n\tvfmv.v.f v16, %7\n\tvfmul.vv v16, v16, v8\n\tvfadd.vf v16, v16, %8\n\tvfmul.vv v16, v16, v8\n\tvfadd.vf v16, v16, %9\n\tvfmul.vv v16, v16, v8\n\tvfadd.vf v16, v16, %10\n\tvfmul.vv v16, v16, v8\n\tvfadd.vf v16, v16, %11\n\tvfmul.vv v16, v16, v8\n\tvfadd.vf v16, v16, %12\n\tvfmul.vv v16, v16, v14\n\tvfadd.vv v16, v16, v8\n\tvfadd.vf v16, v16, %4\n\tvfcvt.rtz.x.f.v v18, v10\n\tvadd.vx v18, v18, %13\n\tvsll.vi v18, v18, 23\n\tvfmul.vv v4, v16, v18" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v4", "v5", "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15", "v16", "v17", "v18", "v19", "memory");
            asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(total[operator_batch + 1])) : "v2", "v3", "memory");
            asm volatile("vfdiv.vv v8, v4, v2" :  :  : "v8", "v9", "memory");
            asm volatile("vle32.v v2, (%0)" :  : "r"(&I[operator_batch + 2][t4]) : "v2", "v3", "memory");
            asm volatile("vfmin.vf v10, v2, %0\n\tvfmax.vf v10, v10, %1\n\tvfmul.vf v12, v10, %2\n\tvfadd.vf v12, v12, %3\n\tvfcvt.rtz.x.f.v v20, v12\n\tvfcvt.f.x.v v14, v20\n\tvmflt.vv v0, v12, v14\n\tvfsub.vf v16, v14, %4\n\tvmerge.vvm v12, v14, v16, v0\n\tvfmul.vf v14, v12, %5\n\tvfsub.vv v10, v10, v14\n\tvfmul.vf v14, v12, %6\n\tvfsub.vv v10, v10, v14\n\tvfmul.vv v16, v10, v10\n\tvfmv.v.f v18, %7\n\tvfmul.vv v18, v18, v10\n\tvfadd.vf v18, v18, %8\n\tvfmul.vv v18, v18, v10\n\tvfadd.vf v18, v18, %9\n\tvfmul.vv v18, v18, v10\n\tvfadd.vf v18, v18, %10\n\tvfmul.vv v18, v18, v10\n\tvfadd.vf v18, v18, %11\n\tvfmul.vv v18, v18, v10\n\tvfadd.vf v18, v18, %12\n\tvfmul.vv v18, v18, v16\n\tvfadd.vv v18, v18, v10\n\tvfadd.vf v18, v18, %4\n\tvfcvt.rtz.x.f.v v20, v12\n\tvadd.vx v20, v20, %13\n\tvsll.vi v20, v20, 23\n\tvfmul.vv v4, v18, v20" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v4", "v5", "v10", "v11", "v12", "v13", "v14", "v15", "v16", "v17", "v18", "v19", "v20", "v21", "memory");
            asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(total[operator_batch + 2])) : "v2", "v3", "memory");
            asm volatile("vfdiv.vv v10, v4, v2" :  :  : "v10", "v11", "memory");
            asm volatile("vse32.v v6, (%0)" :  : "r"(&Y[operator_batch + 0][t4]) : "memory");
            asm volatile("vse32.v v8, (%0)" :  : "r"(&Y[operator_batch + 1][t4]) : "memory");
            asm volatile("vse32.v v10, (%0)" :  : "r"(&Y[operator_batch + 2][t4]) : "memory");
          }
        }
        t4 += 32;
        {
          size_t rv_vl14 = 4;
          asm volatile("vsetivli zero, 4, e32, m2, ta, ma" :  :  : "memory");
          {
            asm volatile("vle32.v v2, (%0)" :  : "r"(&I[operator_batch + 0][t4]) : "v2", "v3", "memory");
            asm volatile("vfmin.vf v6, v2, %0\n\tvfmax.vf v6, v6, %1\n\tvfmul.vf v8, v6, %2\n\tvfadd.vf v8, v8, %3\n\tvfcvt.rtz.x.f.v v16, v8\n\tvfcvt.f.x.v v10, v16\n\tvmflt.vv v0, v8, v10\n\tvfsub.vf v12, v10, %4\n\tvmerge.vvm v8, v10, v12, v0\n\tvfmul.vf v10, v8, %5\n\tvfsub.vv v6, v6, v10\n\tvfmul.vf v10, v8, %6\n\tvfsub.vv v6, v6, v10\n\tvfmul.vv v12, v6, v6\n\tvfmv.v.f v14, %7\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %8\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %9\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %10\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %11\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %12\n\tvfmul.vv v14, v14, v12\n\tvfadd.vv v14, v14, v6\n\tvfadd.vf v14, v14, %4\n\tvfcvt.rtz.x.f.v v16, v8\n\tvadd.vx v16, v16, %13\n\tvsll.vi v16, v16, 23\n\tvfmul.vv v4, v14, v16" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v4", "v5", "v6", "v7", "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15", "v16", "v17", "memory");
            asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(total[operator_batch + 0])) : "v2", "v3", "memory");
            asm volatile("vfdiv.vv v6, v4, v2" :  :  : "v6", "v7", "memory");
            asm volatile("vle32.v v2, (%0)" :  : "r"(&I[operator_batch + 1][t4]) : "v2", "v3", "memory");
            asm volatile("vfmin.vf v8, v2, %0\n\tvfmax.vf v8, v8, %1\n\tvfmul.vf v10, v8, %2\n\tvfadd.vf v10, v10, %3\n\tvfcvt.rtz.x.f.v v18, v10\n\tvfcvt.f.x.v v12, v18\n\tvmflt.vv v0, v10, v12\n\tvfsub.vf v14, v12, %4\n\tvmerge.vvm v10, v12, v14, v0\n\tvfmul.vf v12, v10, %5\n\tvfsub.vv v8, v8, v12\n\tvfmul.vf v12, v10, %6\n\tvfsub.vv v8, v8, v12\n\tvfmul.vv v14, v8, v8\n\tvfmv.v.f v16, %7\n\tvfmul.vv v16, v16, v8\n\tvfadd.vf v16, v16, %8\n\tvfmul.vv v16, v16, v8\n\tvfadd.vf v16, v16, %9\n\tvfmul.vv v16, v16, v8\n\tvfadd.vf v16, v16, %10\n\tvfmul.vv v16, v16, v8\n\tvfadd.vf v16, v16, %11\n\tvfmul.vv v16, v16, v8\n\tvfadd.vf v16, v16, %12\n\tvfmul.vv v16, v16, v14\n\tvfadd.vv v16, v16, v8\n\tvfadd.vf v16, v16, %4\n\tvfcvt.rtz.x.f.v v18, v10\n\tvadd.vx v18, v18, %13\n\tvsll.vi v18, v18, 23\n\tvfmul.vv v4, v16, v18" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v4", "v5", "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15", "v16", "v17", "v18", "v19", "memory");
            asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(total[operator_batch + 1])) : "v2", "v3", "memory");
            asm volatile("vfdiv.vv v8, v4, v2" :  :  : "v8", "v9", "memory");
            asm volatile("vle32.v v2, (%0)" :  : "r"(&I[operator_batch + 2][t4]) : "v2", "v3", "memory");
            asm volatile("vfmin.vf v10, v2, %0\n\tvfmax.vf v10, v10, %1\n\tvfmul.vf v12, v10, %2\n\tvfadd.vf v12, v12, %3\n\tvfcvt.rtz.x.f.v v20, v12\n\tvfcvt.f.x.v v14, v20\n\tvmflt.vv v0, v12, v14\n\tvfsub.vf v16, v14, %4\n\tvmerge.vvm v12, v14, v16, v0\n\tvfmul.vf v14, v12, %5\n\tvfsub.vv v10, v10, v14\n\tvfmul.vf v14, v12, %6\n\tvfsub.vv v10, v10, v14\n\tvfmul.vv v16, v10, v10\n\tvfmv.v.f v18, %7\n\tvfmul.vv v18, v18, v10\n\tvfadd.vf v18, v18, %8\n\tvfmul.vv v18, v18, v10\n\tvfadd.vf v18, v18, %9\n\tvfmul.vv v18, v18, v10\n\tvfadd.vf v18, v18, %10\n\tvfmul.vv v18, v18, v10\n\tvfadd.vf v18, v18, %11\n\tvfmul.vv v18, v18, v10\n\tvfadd.vf v18, v18, %12\n\tvfmul.vv v18, v18, v16\n\tvfadd.vv v18, v18, v10\n\tvfadd.vf v18, v18, %4\n\tvfcvt.rtz.x.f.v v20, v12\n\tvadd.vx v20, v20, %13\n\tvsll.vi v20, v20, 23\n\tvfmul.vv v4, v18, v20" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v4", "v5", "v10", "v11", "v12", "v13", "v14", "v15", "v16", "v17", "v18", "v19", "v20", "v21", "memory");
            asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(total[operator_batch + 2])) : "v2", "v3", "memory");
            asm volatile("vfdiv.vv v10, v4, v2" :  :  : "v10", "v11", "memory");
            asm volatile("vse32.v v6, (%0)" :  : "r"(&Y[operator_batch + 0][t4]) : "memory");
            asm volatile("vse32.v v8, (%0)" :  : "r"(&Y[operator_batch + 1][t4]) : "memory");
            asm volatile("vse32.v v10, (%0)" :  : "r"(&Y[operator_batch + 2][t4]) : "memory");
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
              asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :  : "r"((size_t)32) : "memory");
              asm volatile("vfmv.s.f v31, %0" :  : "f"(total[operator_batch]) : "v31", "memory");
              {
                t4 = 0;
                {
                  for (; (t4 + 31) <= 99; t4 += 32)
                  {
                    size_t rv_vl60 = 32;
                    {
                      asm volatile("vle32.v v2, (%0)" :  : "r"(&I[operator_batch][t4]) : "v2", "v3", "memory");
                      asm volatile("vfmin.vf v6, v2, %0\n\tvfmax.vf v6, v6, %1\n\tvfmul.vf v8, v6, %2\n\tvfadd.vf v8, v8, %3\n\tvfcvt.rtz.x.f.v v16, v8\n\tvfcvt.f.x.v v10, v16\n\tvmflt.vv v0, v8, v10\n\tvfsub.vf v12, v10, %4\n\tvmerge.vvm v8, v10, v12, v0\n\tvfmul.vf v10, v8, %5\n\tvfsub.vv v6, v6, v10\n\tvfmul.vf v10, v8, %6\n\tvfsub.vv v6, v6, v10\n\tvfmul.vv v12, v6, v6\n\tvfmv.v.f v14, %7\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %8\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %9\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %10\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %11\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %12\n\tvfmul.vv v14, v14, v12\n\tvfadd.vv v14, v14, v6\n\tvfadd.vf v14, v14, %4\n\tvfcvt.rtz.x.f.v v16, v8\n\tvadd.vx v16, v16, %13\n\tvsll.vi v16, v16, 23\n\tvfmul.vv v4, v14, v16" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v4", "v5", "v6", "v7", "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15", "v16", "v17", "memory");
                      asm volatile("vfredosum.vs v31, v4, v31" :  :  : "v31", "memory");
                    }
                  }

                }
                {
                  size_t rv_vl60 = 4;
                  asm volatile("vsetivli zero, 4, e32, m2, ta, ma" :  :  : "memory");
                  {
                    asm volatile("vle32.v v2, (%0)" :  : "r"(&I[operator_batch][t4]) : "v2", "v3", "memory");
                    asm volatile("vfmin.vf v6, v2, %0\n\tvfmax.vf v6, v6, %1\n\tvfmul.vf v8, v6, %2\n\tvfadd.vf v8, v8, %3\n\tvfcvt.rtz.x.f.v v16, v8\n\tvfcvt.f.x.v v10, v16\n\tvmflt.vv v0, v8, v10\n\tvfsub.vf v12, v10, %4\n\tvmerge.vvm v8, v10, v12, v0\n\tvfmul.vf v10, v8, %5\n\tvfsub.vv v6, v6, v10\n\tvfmul.vf v10, v8, %6\n\tvfsub.vv v6, v6, v10\n\tvfmul.vv v12, v6, v6\n\tvfmv.v.f v14, %7\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %8\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %9\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %10\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %11\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %12\n\tvfmul.vv v14, v14, v12\n\tvfadd.vv v14, v14, v6\n\tvfadd.vf v14, v14, %4\n\tvfcvt.rtz.x.f.v v16, v8\n\tvadd.vx v16, v16, %13\n\tvsll.vi v16, v16, 23\n\tvfmul.vv v4, v14, v16" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v4", "v5", "v6", "v7", "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15", "v16", "v17", "memory");
                    asm volatile("vfredosum.vs v31, v4, v31" :  :  : "v31", "memory");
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
              if ((t4 + 63) <= 99)
                asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :  : "r"((size_t)32) : "memory");
              for (; (t4 + 63) <= 99; t4 += 64)
              {
                size_t rv_vl65 = 32;
                {
                  asm volatile("vle32.v v2, (%0)" :  : "r"(&I[operator_batch][t4]) : "v2", "v3", "memory");
                  asm volatile("vfmin.vf v6, v2, %0\n\tvfmax.vf v6, v6, %1\n\tvfmul.vf v8, v6, %2\n\tvfadd.vf v8, v8, %3\n\tvfcvt.rtz.x.f.v v16, v8\n\tvfcvt.f.x.v v10, v16\n\tvmflt.vv v0, v8, v10\n\tvfsub.vf v12, v10, %4\n\tvmerge.vvm v8, v10, v12, v0\n\tvfmul.vf v10, v8, %5\n\tvfsub.vv v6, v6, v10\n\tvfmul.vf v10, v8, %6\n\tvfsub.vv v6, v6, v10\n\tvfmul.vv v12, v6, v6\n\tvfmv.v.f v14, %7\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %8\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %9\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %10\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %11\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %12\n\tvfmul.vv v14, v14, v12\n\tvfadd.vv v14, v14, v6\n\tvfadd.vf v14, v14, %4\n\tvfcvt.rtz.x.f.v v16, v8\n\tvadd.vx v16, v16, %13\n\tvsll.vi v16, v16, 23\n\tvfmul.vv v4, v14, v16" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v4", "v5", "v6", "v7", "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15", "v16", "v17", "memory");
                  asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(total[operator_batch])) : "v2", "v3", "memory");
                  asm volatile("vfdiv.vv v6, v4, v2" :  :  : "v6", "v7", "memory");
                  asm volatile("vle32.v v4, (%0)" :  : "r"(&I[operator_batch][t4 + 32]) : "v4", "v5", "memory");
                  asm volatile("vfmin.vf v10, v4, %0\n\tvfmax.vf v10, v10, %1\n\tvfmul.vf v12, v10, %2\n\tvfadd.vf v12, v12, %3\n\tvfcvt.rtz.x.f.v v20, v12\n\tvfcvt.f.x.v v14, v20\n\tvmflt.vv v0, v12, v14\n\tvfsub.vf v16, v14, %4\n\tvmerge.vvm v12, v14, v16, v0\n\tvfmul.vf v14, v12, %5\n\tvfsub.vv v10, v10, v14\n\tvfmul.vf v14, v12, %6\n\tvfsub.vv v10, v10, v14\n\tvfmul.vv v16, v10, v10\n\tvfmv.v.f v18, %7\n\tvfmul.vv v18, v18, v10\n\tvfadd.vf v18, v18, %8\n\tvfmul.vv v18, v18, v10\n\tvfadd.vf v18, v18, %9\n\tvfmul.vv v18, v18, v10\n\tvfadd.vf v18, v18, %10\n\tvfmul.vv v18, v18, v10\n\tvfadd.vf v18, v18, %11\n\tvfmul.vv v18, v18, v10\n\tvfadd.vf v18, v18, %12\n\tvfmul.vv v18, v18, v16\n\tvfadd.vv v18, v18, v10\n\tvfadd.vf v18, v18, %4\n\tvfcvt.rtz.x.f.v v20, v12\n\tvadd.vx v20, v20, %13\n\tvsll.vi v20, v20, 23\n\tvfmul.vv v8, v18, v20" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15", "v16", "v17", "v18", "v19", "v20", "v21", "memory");
                  asm volatile("vfdiv.vv v4, v8, v2" :  :  : "v4", "v5", "memory");
                  asm volatile("vse32.v v6, (%0)" :  : "r"(&Y[operator_batch][t4]) : "memory");
                  asm volatile("vse32.v v4, (%0)" :  : "r"(&Y[operator_batch][t4 + 32]) : "memory");
                }
              }

            }
            {
              size_t rv_vl65 = 32;
              asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :  : "r"((size_t)32) : "memory");
              {
                asm volatile("vle32.v v2, (%0)" :  : "r"(&I[operator_batch][t4]) : "v2", "v3", "memory");
                asm volatile("vfmin.vf v6, v2, %0\n\tvfmax.vf v6, v6, %1\n\tvfmul.vf v8, v6, %2\n\tvfadd.vf v8, v8, %3\n\tvfcvt.rtz.x.f.v v16, v8\n\tvfcvt.f.x.v v10, v16\n\tvmflt.vv v0, v8, v10\n\tvfsub.vf v12, v10, %4\n\tvmerge.vvm v8, v10, v12, v0\n\tvfmul.vf v10, v8, %5\n\tvfsub.vv v6, v6, v10\n\tvfmul.vf v10, v8, %6\n\tvfsub.vv v6, v6, v10\n\tvfmul.vv v12, v6, v6\n\tvfmv.v.f v14, %7\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %8\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %9\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %10\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %11\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %12\n\tvfmul.vv v14, v14, v12\n\tvfadd.vv v14, v14, v6\n\tvfadd.vf v14, v14, %4\n\tvfcvt.rtz.x.f.v v16, v8\n\tvadd.vx v16, v16, %13\n\tvsll.vi v16, v16, 23\n\tvfmul.vv v4, v14, v16" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v4", "v5", "v6", "v7", "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15", "v16", "v17", "memory");
                asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(total[operator_batch])) : "v2", "v3", "memory");
                asm volatile("vfdiv.vv v6, v4, v2" :  :  : "v6", "v7", "memory");
                asm volatile("vse32.v v6, (%0)" :  : "r"(&Y[operator_batch][t4]) : "memory");
              }
            }
            t4 += 32;
            {
              size_t rv_vl65 = 4;
              asm volatile("vsetivli zero, 4, e32, m2, ta, ma" :  :  : "memory");
              {
                asm volatile("vle32.v v2, (%0)" :  : "r"(&I[operator_batch][t4]) : "v2", "v3", "memory");
                asm volatile("vfmin.vf v6, v2, %0\n\tvfmax.vf v6, v6, %1\n\tvfmul.vf v8, v6, %2\n\tvfadd.vf v8, v8, %3\n\tvfcvt.rtz.x.f.v v16, v8\n\tvfcvt.f.x.v v10, v16\n\tvmflt.vv v0, v8, v10\n\tvfsub.vf v12, v10, %4\n\tvmerge.vvm v8, v10, v12, v0\n\tvfmul.vf v10, v8, %5\n\tvfsub.vv v6, v6, v10\n\tvfmul.vf v10, v8, %6\n\tvfsub.vv v6, v6, v10\n\tvfmul.vv v12, v6, v6\n\tvfmv.v.f v14, %7\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %8\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %9\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %10\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %11\n\tvfmul.vv v14, v14, v6\n\tvfadd.vf v14, v14, %12\n\tvfmul.vv v14, v14, v12\n\tvfadd.vv v14, v14, v6\n\tvfadd.vf v14, v14, %4\n\tvfcvt.rtz.x.f.v v16, v8\n\tvadd.vx v16, v16, %13\n\tvsll.vi v16, v16, 23\n\tvfmul.vv v4, v14, v16" :  : "f"(88.3762626647949f), "f"(-88.3762626647949f), "f"(1.44269504088896341f), "f"(0.5f), "f"(1.0f), "f"(0.693359375f), "f"(-2.12194440e-4f), "f"(1.9875691500E-4f), "f"(1.3981999507E-3f), "f"(8.3334519073E-3f), "f"(4.1665795894E-2f), "f"(1.6666665459E-1f), "f"(5.0000001201E-1f), "r"((long)127) : "v0", "v4", "v5", "v6", "v7", "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15", "v16", "v17", "memory");
                asm volatile("vfmv.v.f v2, %0" :  : "f"((float)(total[operator_batch])) : "v2", "v3", "memory");
                asm volatile("vfdiv.vv v6, v4, v2" :  :  : "v6", "v7", "memory");
                asm volatile("vse32.v v6, (%0)" :  : "r"(&Y[operator_batch][t4]) : "memory");
              }
            }
            t4 += 4;
          }
        }
      }
    }

  }
}


