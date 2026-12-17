#include <stdint.h>
#include <stddef.h>
#include "printf.h"
#include "flat.h"
float I[32][32][((32 +2)*(32 +2)+2)];
float W[32][32][3][3];
float O[32][32][(32*(32 +2))];
extern const float di_expected[];
void dp_c_n1c4k2_m4_sl(void);
typedef struct {const char *name;void (*fn)(void);} di_case;
static const di_case cases[]={
{"c_n1c4k2_m4_sl",dp_c_n1c4k2_m4_sl},
};

static inline unsigned long instret(void) { unsigned long x; asm volatile("fence; csrr %0, instret" : "=r"(x) :: "memory");return x; }
static int dy(int n,int k,int h,int w) {return n-31+(k*5+h*3+w)%7-3;}
static int fw(int k,int c,int r,int s) {return (k*3+c*5+r*7+s*11)%13-6;}
int main(void) {
  for(int n=0;n<N;n++)for(int k=0;k<K;k++)for(int h=0;h<P+2;h++)for(int w=0;w<Q+2;w++)
    INPUT(n,k,h,w)=(h>0&&h<=P&&w>0&&w<=Q)?dy(n,k,h-1,w-1):0;
  for(int c=0;c<C;c++)for(int k=0;k<K;k++)for(int r=0;r<3;r++)for(int s=0;s<3;s++)
    WEIGHT(c,k,r,s)=fw(k,c,2-r,2-s);
  unsigned failures=0;
  for(unsigned test=0;test<sizeof(cases)/sizeof(cases[0]);test++) {
    for(int n=0;n<N;n++)for(int c=0;c<C;c++)for(int h=0;h<P;h++)for(int w=0;w<Q;w++)OUTPUT(n,c,h,w)=1234567.0f;

for(int n=0;n<N;n++)for(int c=0;c<C;c++)for(int h=0;h<P;h++)for(int w=Q;w<WP;w++)O[n][c][h*WP+w]=1234567.0f;

    unsigned long before=instret();cases[test].fn();unsigned long elapsed=instret()-before;
    size_t checked=0,bad=0;
    for(int n=0;n<N;n++)for(int c=0;c<C;c++)for(int h=0;h<P;h++)for(int w=0;w<Q;w++) {
      size_t index=(((size_t)n*C+c)*P+h)*Q+w;
      if(OUTPUT(n,c,h,w)!=di_expected[index]) {if(bad<3)printf("BAD n=%d c=%d h=%d w=%d\n",n,c,h,w);bad++;}
      checked++;
    }

for(int n=0;n<N;n++)for(int c=0;c<C;c++)for(int h=0;h<P;h++)for(int w=Q;w<WP;w++)if(O[n][c][h*WP+w]==1234567.0f)bad++;

    printf("CASE %s %s checked=%lu bad=%lu instret=%lu\n",cases[test].name,bad?"FAIL":"PASS",(unsigned long)checked,(unsigned long)bad,elapsed);
    failures+=(bad!=0);
  }
  printf("COMPLETE %u kernels failures=%u datasets=1\n",(unsigned)(sizeof(cases)/sizeof(cases[0])),failures);
  return failures;
}
