#include <math.h>
#include <stddef.h>
#include <stdint.h>
#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
#define floord(n,d) (((n)<0)?-((-(n)+(d)-1)/(d)):(n)/(d))
#define ceild(n,d) (((n)<0)?-((-(n))/(d)):((n)+(d)-1)/(d))
float I[32][100];
float Y[32][100];
float E[32][100];
float DY[32][100];
float DX[32][100];
float maximum[32];
float total[32];
float dot[32];
float loss[32];
int labels[32];
float onehot[32][100];
void kernel(void)
{
  int t1;
  int t2;
  int t3;
  int t4;
  int t5;
  int t6;
  register int lbv;
  register int ubv;
  for (t4 = 0; t4 <= 31; t4++)
  {
    loss[t4] = -logf(Y[t4][labels[t4]]);
  }

  for (t4 = 0; t4 <= 31; t4++)
  {
    {
      t6 = 0;
      {
        if ((t6 + 15) <= 99)
          asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
        for (; (t6 + 15) <= 99; t6 += 16)
        {
          size_t rv_vl1 = 16;
          {
            asm volatile("vle32.v v1, (%0)" :  : "r"(&Y[t4][t6]) : "v1", "memory");
            asm volatile("vle32.v v2, (%0)" :  : "r"(&onehot[t4][t6]) : "v2", "memory");
            asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
            asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(1.0f / 32)) : "v1", "memory");
            asm volatile("vfmul.vv v2, v3, v1" :  :  : "v2", "memory");
            asm volatile("vse32.v v2, (%0)" :  : "r"(&DX[t4][t6]) : "memory");
          }
        }

      }
      if (t6 <= 99)
      {
        size_t rv_vl1;
        asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl1) : "r"((size_t)((((99)-t6)/1+1))) : "memory");
        {
          asm volatile("vle32.v v1, (%0)" :  : "r"(&Y[t4][t6]) : "v1", "memory");
          asm volatile("vle32.v v2, (%0)" :  : "r"(&onehot[t4][t6]) : "v2", "memory");
          asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
          asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(1.0f / 32)) : "v1", "memory");
          asm volatile("vfmul.vv v2, v3, v1" :  :  : "v2", "memory");
          asm volatile("vse32.v v2, (%0)" :  : "r"(&DX[t4][t6]) : "memory");
        }
        t6 += ((int) rv_vl1) * 1;
      }
    }
  }

}


