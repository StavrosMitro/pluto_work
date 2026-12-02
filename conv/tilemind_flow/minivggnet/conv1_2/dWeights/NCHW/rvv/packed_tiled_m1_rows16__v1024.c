#ifdef DW_HOST
#include <stddef.h>
static void dw_gemm_32(float *o,const float *a,const float *b,unsigned long m,unsigned long l,unsigned long d) {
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

#ifndef C
#define C 32
#endif
#ifndef K
#define K 32
#endif
#ifndef H
#define H 32
#endif
#ifndef W
#define W 32
#endif
#define TK 32
#define TL 2048
#define TD 144
#ifndef ENTRY
#define ENTRY conv1_2_dweights_v1024_packed_tiled
#endif
/* Instantiated only after a verified Pluto/TileMind/Pluto result.
 * X is padded NCHW, dY is native dense NCHW; output is KCRS.
 * The caller's outer timer includes every operation in ENTRY. */
#include <stddef.h>
#include <stdint.h>
#define DW_N 32
#define DW_Q (H*W)
#define DW_D (C*9)
#define MP (16*((TK+15)/16))
#define LP (2*((TL+1)/2))
float packed_a[MP*LP] __attribute__((aligned(128)));
float packed_b[(LP+1)*TD] __attribute__((aligned(128)));
float packed_partial[MP*TD] __attribute__((aligned(128)));
unsigned long packed_profile[4];
static inline unsigned long phase_clock(void) {
#ifdef DW_HOST
 return 0;
#else
 unsigned long value;asm volatile("fence; csrr %0, cycle":"=r"(value)::"memory");return value;
#endif
}
/* X -> B uses unit-stride loads and strided stores. dY -> A is contiguous.
 * Compiler clobbers cover the complete coherent load/store asm block. */
static void panel_copy(float *dst,long stride,const float *src,size_t count) {
 while(count) {
  size_t vl;
#ifdef DW_HOST
  vl=count<7?count:7;
  for(size_t i=0;i<vl;i++)dst[i*stride]=src[i];
#else
  if(stride==1) {
   asm volatile("vsetvli %0, %1, e32, m1, ta, ma\n\tvle32.v v16, (%2)\n\tvse32.v v16, (%3)"
    : "=&r"(vl) : "r"(count),"r"(src),"r"(dst) : "v16","memory");
  } else {
   asm volatile("vsetvli %0, %1, e32, m1, ta, ma\n\tvle32.v v16, (%2)\n\tvsse32.v v16, (%3), %4"
    : "=&r"(vl) : "r"(count),"r"(src),"r"(dst),"r"(stride*4) : "v16","memory");
  }
#endif
  count-=vl;
  if(count){src+=vl;dst+=vl*stride;}
 }
}
static void pack_gradient(const float *dy,int kb,int lb,int nk,int nl,int mp,int lp) {
 for(int k=0;k<nk;k++) {
  int consumed=0;
  while(consumed<nl) {
   int position=lb+consumed,n=position/DW_Q,q=position%DW_Q;
   int chunk=nl-consumed;if(chunk>DW_Q-q)chunk=DW_Q-q;
   panel_copy(packed_a+(size_t)k*lp+consumed,1,dy+((size_t)n*K+kb+k)*DW_Q+q,chunk);
   consumed+=chunk;
  }
  for(int l=nl;l<lp;l++)packed_a[(size_t)k*lp+l]=0;
 }
 for(int k=nk;k<mp;k++)for(int l=0;l<lp;l++)packed_a[(size_t)k*lp+l]=0;
}
static void pack_im2col(const float *xp,int lb,int db,int nl,int nd,int lp) {
 for(int d=0;d<nd;d++) {
  int feature=db+d,c=feature/9,r=feature%9/3,s=feature%3,consumed=0;
  while(consumed<nl) {
   int position=lb+consumed,n=position/DW_Q,q=position%DW_Q,y=q/W,x=q%W;
   int chunk=nl-consumed;if(chunk>W-x)chunk=W-x;
   const float *src=xp+((size_t)n*C+c)*(H+2)*(W+2)+(y+r)*(W+2)+x+s;
   panel_copy(packed_b+(size_t)consumed*nd+d,nd,src,chunk);
   consumed+=chunk;
  }
 }
 /* Padding reduction element plus the copied GEMM's prefetch guard row. */
 for(int l=nl;l<=lp;l++)for(int d=0;d<nd;d++)packed_b[(size_t)l*nd+d]=0;
}
static void combine_panel(float *dw,int kb,int db,int nk,int nd) {
 for(int k=0;k<nk;k++) {
  float *out=dw+(size_t)(kb+k)*DW_D+db;
  const float *partial=packed_partial+(size_t)k*nd;size_t count=nd;
  while(count) {
   size_t vl;
#ifdef DW_HOST
   vl=count<7?count:7;for(size_t d=0;d<vl;d++)out[d]+=partial[d];
#else
   asm volatile("vsetvli %0, %1, e32, m1, ta, ma\n\tvle32.v v16, (%2)\n\tvle32.v v17, (%3)\n\tvfadd.vv v17, v17, v16\n\tvse32.v v17, (%3)"
    : "=&r"(vl) : "r"(count),"r"(partial),"r"(out) : "v16","v17","memory");
#endif
   count-=vl;if(count){out+=vl;partial+=vl;}
  }
 }
}
void ENTRY(const float *xp,const float *dy,const uint32_t *unused,float *dw) {
 (void)unused;
 for(size_t i=0;i<(size_t)K*DW_D;i++)dw[i]=0;
 for(int i=0;i<4;i++)packed_profile[i]=0;
 /* Tile order and widths are the verified stock Pluto schedule k,l,d.
  * Fixed shapes use divisor tiles, so all cache panels have full width. */
 for(int kb=0;kb<K;kb+=TK)for(int lb=0;lb<DW_N*DW_Q;lb+=TL) {
  unsigned long begin=phase_clock();
  pack_gradient(dy,kb,lb,TK,TL,MP,LP);
  packed_profile[0]+=phase_clock()-begin;
  for(int db=0;db<DW_D;db+=TD) {
   begin=phase_clock();pack_im2col(xp,lb,db,TL,TD,LP);
   packed_profile[1]+=phase_clock()-begin;
   begin=phase_clock();dw_gemm_32(packed_partial,packed_a,packed_b,MP,LP,TD);
   packed_profile[2]+=phase_clock()-begin;
   begin=phase_clock();combine_panel(dw,kb,db,TK,TD);
   packed_profile[3]+=phase_clock()-begin;
  }
 }
}
