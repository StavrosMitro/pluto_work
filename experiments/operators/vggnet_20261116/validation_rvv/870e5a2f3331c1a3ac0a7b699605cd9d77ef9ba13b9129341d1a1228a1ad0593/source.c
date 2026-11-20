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
  register int lbv;
  register int ubv;
  for (t3 = 0; t3 <= 31; t3++)
  {
    {
      t4 = 0;
      {
        if ((t4 + 15) <= 99)
          asm volatile("vsetivli zero, 16, e32, m1, ta, ma" :  :  : "memory");
        for (; (t4 + 15) <= 99; t4 += 16)
        {
          size_t rv_vl1 = 16;
          {
            asm volatile("vle32.v v1, (%0)" :  : "r"(&Y[t3][t4]) : "v1", "memory");
            asm volatile("vle32.v v2, (%0)" :  : "r"(&onehot[t3][t4]) : "v2", "memory");
            asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
            asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(1.0f / 32)) : "v1", "memory");
            asm volatile("vfmul.vv v2, v3, v1" :  :  : "v2", "memory");
            asm volatile("vse32.v v2, (%0)" :  : "r"(&DX[t3][t4]) : "memory");
          }
        }

      }
      if (t4 <= 99)
      {
        size_t rv_vl1;
        asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(rv_vl1) : "r"((size_t)((((99)-t4)/1+1))) : "memory");
        {
          asm volatile("vle32.v v1, (%0)" :  : "r"(&Y[t3][t4]) : "v1", "memory");
          asm volatile("vle32.v v2, (%0)" :  : "r"(&onehot[t3][t4]) : "v2", "memory");
          asm volatile("vfsub.vv v3, v1, v2" :  :  : "v3", "memory");
          asm volatile("vfmv.v.f v1, %0" :  : "f"((float)(1.0f / 32)) : "v1", "memory");
          asm volatile("vfmul.vv v2, v3, v1" :  :  : "v2", "memory");
          asm volatile("vse32.v v2, (%0)" :  : "r"(&DX[t3][t4]) : "memory");
        }
        t4 += ((int) rv_vl1) * 1;
      }
    }
  }

}


