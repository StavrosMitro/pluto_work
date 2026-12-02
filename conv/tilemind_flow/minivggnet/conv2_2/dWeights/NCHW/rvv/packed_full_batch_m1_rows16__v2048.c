#ifdef DW_HOST
#include <stddef.h>
void dw_gemm_32(float *o,const float *a,const float *b,unsigned long m,unsigned long l,unsigned long d) {
 for(unsigned long k=0;k<m;k++)for(unsigned long j=0;j<d;j++) {
  float sum=0;for(unsigned long i=0;i<l;i++)sum+=a[k*l+i]*b[i*d+j];o[k*d+j]=sum;
 }
}
#else
// Copyright 2020 ETH Zurich and University of Bologna.
//
// SPDX-License-Identifier: Apache-2.0
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//    http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

// Author: Matheus Cavalcante, ETH Zurich
//         Samuel Riedel, ETH Zurich
// modified versions of fmatmul_32 Author: Stavros Mitropoulos, NTUA


#include <stddef.h>
#include <stdint.h>
#define MIN(a,b) ((a)<(b)?(a):(b))
void dw_gemm_32(float *c, const float *a, const float *b,
                   unsigned long int M, unsigned long int N,
                   unsigned long int P);
void dw_gemm_init_32();
void dw_gemm_micro_32(float *c, const float *a, const float *b,
                       const unsigned long int N, const unsigned long int P);

void dw_gemm_32(float *c, const float *a, const float *b,
                   unsigned long int M, unsigned long int N,
                   unsigned long int P) {
  // We work on 4 rows of the matrix at once
  const unsigned long int block_size = 16;
  unsigned long int block_size_p;

  // Set the vector configuration
  asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(block_size_p) : "r"(P));

  // Slice the matrix into a manageable number of columns p_
  for (unsigned long int p = 0; p < P; p += block_size_p) {
    // Set the vector length
    const unsigned long int p_ = MIN(P - p, block_size_p);

    // Find pointers to the submatrices
    const float *b_ = b + p;
    float *c_ = c + p;

    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" ::"r"(p_));

    // Iterate over the rows
    for (unsigned long int m = 0; m < M; m += block_size) {
      // Find pointer to the submatrices
      const float *a_ = a + m * N;
      float *c__ = c_ + m * P;

      dw_gemm_init_32();
      dw_gemm_micro_32(c__, a_, b_, N, P);
    }
  }
}

void dw_gemm_init_32() {
  asm volatile("vmv.v.i v0,  0");
  asm volatile("vmv.v.i v1,  0");
  asm volatile("vmv.v.i v2,  0");
  asm volatile("vmv.v.i v3,  0");
  asm volatile("vmv.v.i v4,  0");
  asm volatile("vmv.v.i v5,  0");
  asm volatile("vmv.v.i v6,  0");
  asm volatile("vmv.v.i v7,  0");
  asm volatile("vmv.v.i v8,  0");
  asm volatile("vmv.v.i v9,  0");
  asm volatile("vmv.v.i v10, 0");
  asm volatile("vmv.v.i v11, 0");
  asm volatile("vmv.v.i v12, 0");
  asm volatile("vmv.v.i v13, 0");
  asm volatile("vmv.v.i v14, 0");
  asm volatile("vmv.v.i v15, 0");
}

void dw_gemm_micro_32(float *c, const float *a, const float *b,
                       const unsigned long int N, const unsigned long int P) {
  // Temporary variables
  float t0, t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15;

  // Original pointer
  const float *a_ = a;

  // Prefetch one row of scalar values
  t0 = *a, a += N;
  t1 = *a, a += N;
  t2 = *a, a += N;
  t3 = *a, a += N;
  t4 = *a, a += N;
  t5 = *a, a += N;
  t6 = *a, a += N;
  t7 = *a, a += N;
  t8 = *a, a += N;
  t9 = *a, a += N;
  t10 = *a, a += N;
  t11 = *a, a += N;
  t12 = *a, a += N;
  t13 = *a, a += N;
  t14 = *a, a += N;
  t15 = *a;

  // Prefetch one row of matrix B
  asm volatile("vle32.v v16, (%0);" ::"r"(b) : "memory");
  b += P;

  // Compute the multiplication
  unsigned long int n = 0;

  while (n != N) {
#ifdef VCD_DUMP
    // Start dumping VCD
    if (n == 8)
      event_trigger = +1;
    // Stop dumping VCD
    if (n == 12)
      event_trigger = -1;
#endif

    // Calculate pointer to the matrix A
    a = a_ + ++n;

    asm volatile("vfmacc.vf v0, %0, v16" ::"f"(t0));
    t0 = *a, a += N;

    // Load one row of B
    asm volatile("vle32.v v17, (%0);" ::"r"(b) : "memory");
    b += P;

    asm volatile("vfmacc.vf v1, %0, v16" ::"f"(t1));
    t1 = *a, a += N;
    asm volatile("vfmacc.vf v2, %0, v16" ::"f"(t2));
    t2 = *a, a += N;
    asm volatile("vfmacc.vf v3, %0, v16" ::"f"(t3));
    t3 = *a, a += N;
    asm volatile("vfmacc.vf v4, %0, v16" ::"f"(t4));
    t4 = *a, a += N;
    asm volatile("vfmacc.vf v5, %0, v16" ::"f"(t5));
    t5 = *a, a += N;
    asm volatile("vfmacc.vf v6, %0, v16" ::"f"(t6));
    t6 = *a, a += N;
    asm volatile("vfmacc.vf v7, %0, v16" ::"f"(t7));
    t7 = *a, a += N;
    asm volatile("vfmacc.vf v8, %0, v16" ::"f"(t8));
    t8 = *a, a += N;
    asm volatile("vfmacc.vf v9, %0, v16" ::"f"(t9));
    t9 = *a, a += N;
    asm volatile("vfmacc.vf v10, %0, v16" ::"f"(t10));
    t10 = *a, a += N;
    asm volatile("vfmacc.vf v11, %0, v16" ::"f"(t11));
    t11 = *a, a += N;
    asm volatile("vfmacc.vf v12, %0, v16" ::"f"(t12));
    t12 = *a, a += N;
    asm volatile("vfmacc.vf v13, %0, v16" ::"f"(t13));
    t13 = *a, a += N;
    asm volatile("vfmacc.vf v14, %0, v16" ::"f"(t14));
    t14 = *a, a += N;
    asm volatile("vfmacc.vf v15, %0, v16" ::"f"(t15));
    t15 = *a;

    a = a_ + ++n;

    if (n == N)
      break;

    asm volatile("vfmacc.vf v0, %0, v17" ::"f"(t0));
    t0 = *a, a += N;

    // Load one row of B
    asm volatile("vle32.v v16, (%0);" ::"r"(b) : "memory");
    b += P;

    asm volatile("vfmacc.vf v1, %0, v17" ::"f"(t1));
    t1 = *a, a += N;
    asm volatile("vfmacc.vf v2, %0, v17" ::"f"(t2));
    t2 = *a, a += N;
    asm volatile("vfmacc.vf v3, %0, v17" ::"f"(t3));
    t3 = *a, a += N;
    asm volatile("vfmacc.vf v4, %0, v17" ::"f"(t4));
    t4 = *a, a += N;
    asm volatile("vfmacc.vf v5, %0, v17" ::"f"(t5));
    t5 = *a, a += N;
    asm volatile("vfmacc.vf v6, %0, v17" ::"f"(t6));
    t6 = *a, a += N;
    asm volatile("vfmacc.vf v7, %0, v17" ::"f"(t7));
    t7 = *a, a += N;
    asm volatile("vfmacc.vf v8, %0, v17" ::"f"(t8));
    t8 = *a, a += N;
    asm volatile("vfmacc.vf v9, %0, v17" ::"f"(t9));
    t9 = *a, a += N;
    asm volatile("vfmacc.vf v10, %0, v17" ::"f"(t10));
    t10 = *a, a += N;
    asm volatile("vfmacc.vf v11, %0, v17" ::"f"(t11));
    t11 = *a, a += N;
    asm volatile("vfmacc.vf v12, %0, v17" ::"f"(t12));
    t12 = *a, a += N;
    asm volatile("vfmacc.vf v13, %0, v17" ::"f"(t13));
    t13 = *a, a += N;
    asm volatile("vfmacc.vf v14, %0, v17" ::"f"(t14));
    t14 = *a, a += N;
    asm volatile("vfmacc.vf v15, %0, v17" ::"f"(t15));
    t15 = *a;
  }

  // Last iteration: store results
  asm volatile("vfmacc.vf v0, %0, v17" ::"f"(t0));
  asm volatile("vse32.v v0, (%0);" ::"r"(c) : "memory");
  c += P;
  asm volatile("vfmacc.vf v1, %0, v17" ::"f"(t1));
  asm volatile("vse32.v v1, (%0);" ::"r"(c) : "memory");
  c += P;
  asm volatile("vfmacc.vf v2, %0, v17" ::"f"(t2));
  asm volatile("vse32.v v2, (%0);" ::"r"(c) : "memory");
  c += P;
  asm volatile("vfmacc.vf v3, %0, v17" ::"f"(t3));
  asm volatile("vse32.v v3, (%0);" ::"r"(c) : "memory");
  c += P;
  asm volatile("vfmacc.vf v4, %0, v17" ::"f"(t4));
  asm volatile("vse32.v v4, (%0);" ::"r"(c) : "memory");
  c += P;
  asm volatile("vfmacc.vf v5, %0, v17" ::"f"(t5));
  asm volatile("vse32.v v5, (%0);" ::"r"(c) : "memory");
  c += P;
  asm volatile("vfmacc.vf v6, %0, v17" ::"f"(t6));
  asm volatile("vse32.v v6, (%0);" ::"r"(c) : "memory");
  c += P;
  asm volatile("vfmacc.vf v7, %0, v17" ::"f"(t7));
  asm volatile("vse32.v v7, (%0);" ::"r"(c) : "memory");
  c += P;
  asm volatile("vfmacc.vf v8, %0, v17" ::"f"(t8));
  asm volatile("vse32.v v8, (%0);" ::"r"(c) : "memory");
  c += P;
  asm volatile("vfmacc.vf v9, %0, v17" ::"f"(t9));
  asm volatile("vse32.v v9, (%0);" ::"r"(c) : "memory");
  c += P;
  asm volatile("vfmacc.vf v10, %0, v17" ::"f"(t10));
  asm volatile("vse32.v v10, (%0);" ::"r"(c) : "memory");
  c += P;
  asm volatile("vfmacc.vf v11, %0, v17" ::"f"(t11));
  asm volatile("vse32.v v11, (%0);" ::"r"(c) : "memory");
  c += P;
  asm volatile("vfmacc.vf v12, %0, v17" ::"f"(t12));
  asm volatile("vse32.v v12, (%0);" ::"r"(c) : "memory");
  c += P;
  asm volatile("vfmacc.vf v13, %0, v17" ::"f"(t13));
  asm volatile("vse32.v v13, (%0);" ::"r"(c) : "memory");
  c += P;
  asm volatile("vfmacc.vf v14, %0, v17" ::"f"(t14));
  asm volatile("vse32.v v14, (%0);" ::"r"(c) : "memory");
  c += P;
  asm volatile("vfmacc.vf v15, %0, v17" ::"f"(t15));
  asm volatile("vse32.v v15, (%0);" ::"r"(c) : "memory");
}

#endif

/* dW im2col + copied fc_layer GEMM; source tensors/final dW FP32. */
#ifndef N
#define N 32
#endif
#ifndef C
#define C 64
#endif
#ifndef K
#define K 64
#endif
#ifndef P
#define P 16
#endif
#ifndef Q
#define Q 16
#endif
#ifndef LAYOUT
#define LAYOUT 0
#endif
#include <stddef.h>
#include <stdint.h>
static const float *packed_input, *packed_gradient;
static float *packed_output;
#define INPUT(n,c,h,w) packed_input[(((n)*C+(c))*(P+2)+(h))*(Q+2)+(w)]
#define UPSTREAM(n,k,h,w) packed_gradient[(((n)*K+(k))*P+(h))*Q+(w)]
#define O packed_output
#define GEMM_BITS 32
#define DW_TN 32
#define DW_D (C*9)
typedef float elt_t;
static elt_t dw_a[K*DW_TN*P*Q] __attribute__((aligned(64)));
/* One guard row keeps the copied microkernel's final post-load pointer
 * increment inside this allocation even for a nonzero output-column slice.
 * It is included in the workspace bound and is not part of GEMM's L. */
static elt_t dw_b[(DW_TN*P*Q+1)*DW_D] __attribute__((aligned(64)));
static elt_t dw_partial[K*DW_D] __attribute__((aligned(64)));
void dw_gemm_32(elt_t*,const elt_t*,const elt_t*,unsigned long,unsigned long,unsigned long);
#define DW_GEMM dw_gemm_32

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

void conv2_2_dweights_v2048_packed_full_batch(const float *xp,const float *dy,const uint32_t *idx,float *dw) { (void)idx; packed_input=xp; packed_gradient=dy; packed_output=dw; dweight(); }
