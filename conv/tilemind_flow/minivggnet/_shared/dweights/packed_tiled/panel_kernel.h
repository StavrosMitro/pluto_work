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
