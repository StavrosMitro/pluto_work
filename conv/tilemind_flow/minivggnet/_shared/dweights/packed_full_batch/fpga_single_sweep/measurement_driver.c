/* One dataset, one real batch32 call. Offsets are geometry setup outside total;
 * total includes zero padding/copy and the generated gather dWeights kernel.
 * Native REFERENCE mode computes independent direct dense-X gradients. */
#include <stddef.h>
#include <stdint.h>
#include "scalar.h"
#if defined(FPGA) || defined(SPIKE)
#include "printf.h"
#else
#include <stdio.h>
#endif
#define N 32
#define Q (H*W)
#define D (C*9)
#define OUTPUTS (K*D)
float dense_x[N*C*Q] __attribute__((aligned(128)));
float dense_dy[N*K*Q] __attribute__((aligned(128)));
#if !REFERENCE
float padded_x[N*C*(H+2)*(W+2)] __attribute__((aligned(128)));
uint32_t gather_offsets[Q*D] __attribute__((aligned(128)));
float dweights[OUTPUTS] __attribute__((aligned(128)));
extern const float expected[OUTPUTS];
void ENTRY(const float *,const float *,const uint32_t *,float *);
#else
static float reference[OUTPUTS];
#endif

static void initialize(void) {
  for(int n=0;n<N;n++) for(int c=0;c<C;c++) for(int y=0;y<H;y++) for(int x=0;x<W;x++)
    dense_x[((n*C+c)*H+y)*W+x]=(float)((n*17+c*7+y*5+x*3)%5)-2;
  for(int n=0;n<N;n++) for(int k=0;k<K;k++) for(int y=0;y<H;y++) for(int x=0;x<W;x++)
    dense_dy[((n*K+k)*H+y)*W+x]=(float)((n*13+k*3+y*7+x*11)%7)-3;
}

#if !REFERENCE
static inline unsigned long read_cycles(void) {
  unsigned long value;
  __asm__ volatile("fence; csrr %0, cycle" : "=r"(value) :: "memory");
  return value;
}
__attribute__((noinline)) void run_layer(void) {
  for(int n=0;n<N;n++) for(int c=0;c<C;c++) for(int y=0;y<H+2;y++) for(int x=0;x<W+2;x++)
    padded_x[((n*C+c)*(H+2)+y)*(W+2)+x]=(y && y<=H && x && x<=W)
      ? dense_x[((n*C+c)*H+y-1)*W+x-1] : 0.0f;
  ENTRY(padded_x,dense_dy,gather_offsets,dweights);
  __asm__ volatile("" ::: "memory");
}
#endif

int main(void) {
#ifdef FPGA
  extern char __bss_start[], measurement_bss_end[] __asm__("timer");
  for(volatile char *p=__bss_start;p<measurement_bss_end;p++) *p=0;
#endif

#if !REFERENCE
  printf("STAGE initialize\n");
#endif
  initialize();

#if !REFERENCE
  printf("STAGE offsets\n");
#endif
#if REFERENCE
  for(int k=0;k<K;k++) for(int c=0;c<C;c++) for(int r=0;r<3;r++) for(int s=0;s<3;s++) {
    double sum=0;
    for(int n=0;n<N;n++) for(int y=0;y<H;y++) for(int x=0;x<W;x++) {
      int yy=y+r-1,xx=x+s-1;
      if(yy>=0 && yy<H && xx>=0 && xx<W)
        sum+=(double)dense_x[((n*C+c)*H+yy)*W+xx]*dense_dy[((n*K+k)*H+y)*W+x];
    }
    reference[(k*C+c)*9+r*3+s]=(float)sum;
  }
  return fwrite(reference,sizeof(float),OUTPUTS,stdout)!=OUTPUTS;
#else
  const dw_geometry geometry={C,H+2,W+2,H,W,3,3,1,1,1,1};
  if(dw_vector_offsets(&geometry,gather_offsets,Q*D)) { printf("CHECK FAIL offset setup\n");return 1; }
  for(size_t i=0;i<OUTPUTS;i++) dweights[i]=1234567.0f;
  printf("STAGE compute\n");
  unsigned long begin=read_cycles();
  run_layer();
  unsigned long elapsed=read_cycles()-begin;
  extern struct { unsigned long pack,gemm,combine,tiles; } dw_gemm_profile;
  printf("PROFILE pack=%lu gemm=%lu combine=%lu panels=%lu\n",dw_gemm_profile.pack,dw_gemm_profile.gemm,dw_gemm_profile.combine,dw_gemm_profile.tiles);
  printf("STAGE validate\n");
  size_t bad=0;
  for(size_t i=0;i<OUTPUTS;i++) bad+=dweights[i]!=expected[i];
  printf("RESULT kernel=0 data=0 total=%lu outputs=%lu bad=%lu\n",elapsed,(unsigned long)OUTPUTS,(unsigned long)bad);
  printf("CHECK %s\n",bad?"FAIL":"PASS");
  return bad!=0;
#endif
}
