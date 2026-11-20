/* dW im2col + copied fc_layer GEMM; source tensors/final dW FP32. */
#ifndef N
#define N 64
#endif
#ifndef C
#define C 32
#endif
#ifndef K
#define K 32
#endif
#ifndef P
#define P 32
#endif
#ifndef Q
#define Q 32
#endif
#ifndef LAYOUT
#define LAYOUT 2
#endif
#include <stddef.h>
#include <stdint.h>
#include "dweights.h"
float I[64][32][(32 +2)*(32 +2)+2];
float G[64][32][(32*(32 +2))];
float O[32][32][3][3];
#define GEMM_BITS 16
#define DW_TN 2
#define DW_D (C*9)
typedef _Float16 elt_t;
static elt_t dw_a[K*DW_TN*P*Q] __attribute__((aligned(64)));
/* One guard row keeps the copied microkernel's final post-load pointer
 * increment inside this allocation even for a nonzero output-column slice.
 * It is included in the workspace bound and is not part of GEMM's L. */
static elt_t dw_b[(DW_TN*P*Q+1)*DW_D] __attribute__((aligned(64)));
static elt_t dw_partial[K*DW_D] __attribute__((aligned(64)));
void dw_gemm_16(elt_t*,const elt_t*,const elt_t*,unsigned long,unsigned long,unsigned long);
#define DW_GEMM dw_gemm_16

static inline unsigned long dw_clock(void) {
#ifdef DW_HOST
  return 0;
#else
  unsigned long x; asm volatile("fence; csrr %0, cycle" : "=r"(x) :: "memory"); return x;
#endif
}
typedef struct { unsigned long pack, gemm, combine, tiles; } dw_gemm_counters;
dw_gemm_counters dw_gemm_profile;
/* Copy FP32 source values to contiguous or strided packed elements. No gather
 * index buffer and no 16-bit byte-offset limit. Conversion is part of packing. */
static void dw_copy(elt_t *dst, long ds, const float *src, long ss, size_t count) {
  while(count) {
    size_t vl;
#ifdef DW_HOST
    vl=count<7?count:7;
    for(size_t j=0;j<vl;j++) dst[j*ds]=(elt_t)src[j*ss];
#else
    asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(count));
    if(ss==1) asm volatile("vle32.v v16, (%0)" :: "r"(src) : "v16","memory");
    else asm volatile("vlse32.v v16, (%0), %1" :: "r"(src),"r"(ss*4) : "v16","memory");
#if GEMM_BITS == 16
    asm volatile("vsetvli zero, %0, e16, mf2, ta, ma\n\tvfncvt.f.f.w v8, v16" :: "r"(vl) : "v8","memory");
    if(ds==1) asm volatile("vse16.v v8, (%0)" :: "r"(dst) : "memory");
    else asm volatile("vsse16.v v8, (%0), %1" :: "r"(dst),"r"(ds*2) : "memory");
#else
    if(ds==1) asm volatile("vse32.v v16, (%0)" :: "r"(dst) : "memory");
    else asm volatile("vsse32.v v16, (%0), %1" :: "r"(dst),"r"(ds*4) : "memory");
#endif
#endif
    count-=vl;
    if(count) {src+=vl*ss;dst+=vl*ds;}
  }
}
static void dw_pack(int nb,int nt) {
  const size_t L=(size_t)nt*P*Q;
  for(int n=0;n<nt;n++)for(int k=0;k<K;k++)for(int h=0;h<P;h++) {
    size_t ell=((size_t)n*P+h)*Q;
    dw_copy(dw_a+(size_t)k*L+ell,1,&UPSTREAM(nb+n,k,h,0),LAYOUT==1?K:1,Q);
  }
#if LAYOUT == 1
  for(int n=0;n<nt;n++)for(int h=0;h<P;h++)for(int w=0;w<Q;w++)
    for(int r=0;r<3;r++)for(int s=0;s<3;s++) {
      size_t ell=((size_t)n*P+h)*Q+w;
      size_t feature=(r*3+s)*C;
      dw_copy(dw_b+ell*DW_D+feature,1,&INPUT(nb+n,0,h+r,w+s),1,C);
    }
#else
  for(int n=0;n<nt;n++)for(int c=0;c<C;c++)for(int r=0;r<3;r++)for(int s=0;s<3;s++)for(int h=0;h<P;h++) {
    size_t ell=((size_t)n*P+h)*Q;
    size_t feature=(c*3+r)*3+s;
    dw_copy(dw_b+ell*DW_D+feature,DW_D,&INPUT(nb+n,c,h+r,s),1,Q);
  }
#endif
}
static void dw_combine(void) {
  float *out=(float*)O;size_t count=(size_t)K*DW_D;
  const elt_t *partial=dw_partial;
  while(count) {
    size_t vl;
#ifdef DW_HOST
    vl=count<7?count:7;
    for(size_t j=0;j<vl;j++) out[j]+=(float)partial[j];
#else
#if GEMM_BITS == 16
    asm volatile("vsetvli %0, %1, e16, mf2, ta, ma\n\tvle16.v v8, (%2)\n\tvfwcvt.f.f.v v16, v8"
      : "=r"(vl) : "r"(count),"r"(partial) : "v8","v16","memory");
    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
#else
    asm volatile("vsetvli %0, %1, e32, m1, ta, ma\n\tvle32.v v16, (%2)"
      : "=r"(vl) : "r"(count),"r"(partial) : "v16","memory");
#endif
    asm volatile("vle32.v v17, (%0)\n\tvfadd.vv v17, v17, v16\n\tvse32.v v17, (%0)"
      :: "r"(out) : "v17","memory");
#endif
    out+=vl;partial+=vl;count-=vl;
  }
}
void dweight(void) {
  /* Sum gradients, not batch averaging; do not call fc_layer's scaled TN API. */
  float *out=(float*)O;
  for(size_t j=0;j<(size_t)K*DW_D;j++)out[j]=0;
  dw_gemm_profile=(dw_gemm_counters){0};
  for(int nb=0;nb<N;nb+=DW_TN) {
    int nt=N-nb<DW_TN?N-nb:DW_TN;
    unsigned long before=dw_clock();dw_pack(nb,nt);dw_gemm_profile.pack+=dw_clock()-before;
    before=dw_clock();DW_GEMM(dw_partial,dw_a,dw_b,K,(unsigned long)nt*P*Q,DW_D);dw_gemm_profile.gemm+=dw_clock()-before;
    before=dw_clock();dw_combine();dw_gemm_profile.combine+=dw_clock()-before;
    dw_gemm_profile.tiles++;
  }
}
