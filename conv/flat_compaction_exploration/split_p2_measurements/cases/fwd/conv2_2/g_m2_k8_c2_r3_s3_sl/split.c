// Regenerated for conv2_2 from the selected conv1_2 recipe.
#include "common.h"
#if K != 64 || C != 64
#error "wrong convolution shape"
#endif
// LMUL=2 Uk=8 Uc=2 Ur=3 Us=3 input=slides: 8 sums in v0..v14, inputs from v16
void compute(void)
{
  int k, c;
  int r = 0, s = 0;
  long lbv;
  size_t avl, vl;
  (void)r; (void)s;
  for (k = 0; k + 8 <= K; k += 8) {
    for (lbv = 0; lbv < S; lbv += (long)vl) {
      avl = (size_t)(S - lbv);
      asm volatile("vsetvli %0, %1, e32, m2, ta, ma" : "=r"(vl) : "r"(avl) : "memory");
      asm volatile("vle32.v v0, (%0)" :: "r"(&FC_STREAM[0][k][lbv]) : "v0", "v1", "memory");
      asm volatile("vle32.v v2, (%0)" :: "r"(&FC_STREAM[0][k + 1][lbv]) : "v2", "v3", "memory");
      asm volatile("vle32.v v4, (%0)" :: "r"(&FC_STREAM[0][k + 2][lbv]) : "v4", "v5", "memory");
      asm volatile("vle32.v v6, (%0)" :: "r"(&FC_STREAM[0][k + 3][lbv]) : "v6", "v7", "memory");
      asm volatile("vle32.v v8, (%0)" :: "r"(&FC_STREAM[0][k + 4][lbv]) : "v8", "v9", "memory");
      asm volatile("vle32.v v10, (%0)" :: "r"(&FC_STREAM[0][k + 5][lbv]) : "v10", "v11", "memory");
      asm volatile("vle32.v v12, (%0)" :: "r"(&FC_STREAM[0][k + 6][lbv]) : "v12", "v13", "memory");
      asm volatile("vle32.v v14, (%0)" :: "r"(&FC_STREAM[0][k + 7][lbv]) : "v14", "v15", "memory");
      for (c = 0; c + 2 <= C; c += 2) {
      }
      {
        size_t fc_start=(size_t)(lbv);
        size_t fc_off=0;
        while(fc_off<vl) {
          size_t fc_t=fc_start+fc_off;
          size_t fc_col=fc_t%FC_WP;
          size_t fc_len=FC_WP-fc_col;
          if(fc_len>vl-fc_off)fc_len=vl-fc_off;
          if(fc_col>=FC_H){fc_off+=fc_len;continue;}
          if(fc_len>FC_H-fc_col)fc_len=FC_H-fc_col;
          {
            size_t fc_pending=fc_off;
            if(!fc_pending) {
              asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
              asm volatile("vse32.v v0, (%0)" :: "r"(&D[0][k][fc_t/FC_WP][fc_col]) : "memory");
            } else {
              size_t fc_shift=fc_pending & -fc_pending;
              fc_pending-=fc_shift;
              asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
              asm volatile("vslidedown.vx v30, v0, %0" :: "r"(fc_shift) : "v30", "v31", "memory");
              unsigned fc_bank=0;
              while(fc_pending) {
                fc_shift=fc_pending & -fc_pending;
                fc_pending-=fc_shift;
                asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                if(!fc_bank) { asm volatile("vslidedown.vx v28, v30, %0" :: "r"(fc_shift) : "v28", "v29", "memory"); }
                else { asm volatile("vslidedown.vx v30, v28, %0" :: "r"(fc_shift) : "v30", "v31", "memory"); }
                fc_bank^=1;
              }
              if(!fc_bank) { asm volatile("vse32.v v30, (%0)" :: "r"(&D[0][k][fc_t/FC_WP][fc_col]) : "memory"); }
              else { asm volatile("vse32.v v28, (%0)" :: "r"(&D[0][k][fc_t/FC_WP][fc_col]) : "memory"); }
            }
          }
          {
            size_t fc_pending=fc_off;
            if(!fc_pending) {
              asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
              asm volatile("vse32.v v2, (%0)" :: "r"(&D[0][k + 1][fc_t/FC_WP][fc_col]) : "memory");
            } else {
              size_t fc_shift=fc_pending & -fc_pending;
              fc_pending-=fc_shift;
              asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
              asm volatile("vslidedown.vx v30, v2, %0" :: "r"(fc_shift) : "v30", "v31", "memory");
              unsigned fc_bank=0;
              while(fc_pending) {
                fc_shift=fc_pending & -fc_pending;
                fc_pending-=fc_shift;
                asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                if(!fc_bank) { asm volatile("vslidedown.vx v28, v30, %0" :: "r"(fc_shift) : "v28", "v29", "memory"); }
                else { asm volatile("vslidedown.vx v30, v28, %0" :: "r"(fc_shift) : "v30", "v31", "memory"); }
                fc_bank^=1;
              }
              if(!fc_bank) { asm volatile("vse32.v v30, (%0)" :: "r"(&D[0][k + 1][fc_t/FC_WP][fc_col]) : "memory"); }
              else { asm volatile("vse32.v v28, (%0)" :: "r"(&D[0][k + 1][fc_t/FC_WP][fc_col]) : "memory"); }
            }
          }
          {
            size_t fc_pending=fc_off;
            if(!fc_pending) {
              asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
              asm volatile("vse32.v v4, (%0)" :: "r"(&D[0][k + 2][fc_t/FC_WP][fc_col]) : "memory");
            } else {
              size_t fc_shift=fc_pending & -fc_pending;
              fc_pending-=fc_shift;
              asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
              asm volatile("vslidedown.vx v30, v4, %0" :: "r"(fc_shift) : "v30", "v31", "memory");
              unsigned fc_bank=0;
              while(fc_pending) {
                fc_shift=fc_pending & -fc_pending;
                fc_pending-=fc_shift;
                asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                if(!fc_bank) { asm volatile("vslidedown.vx v28, v30, %0" :: "r"(fc_shift) : "v28", "v29", "memory"); }
                else { asm volatile("vslidedown.vx v30, v28, %0" :: "r"(fc_shift) : "v30", "v31", "memory"); }
                fc_bank^=1;
              }
              if(!fc_bank) { asm volatile("vse32.v v30, (%0)" :: "r"(&D[0][k + 2][fc_t/FC_WP][fc_col]) : "memory"); }
              else { asm volatile("vse32.v v28, (%0)" :: "r"(&D[0][k + 2][fc_t/FC_WP][fc_col]) : "memory"); }
            }
          }
          {
            size_t fc_pending=fc_off;
            if(!fc_pending) {
              asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
              asm volatile("vse32.v v6, (%0)" :: "r"(&D[0][k + 3][fc_t/FC_WP][fc_col]) : "memory");
            } else {
              size_t fc_shift=fc_pending & -fc_pending;
              fc_pending-=fc_shift;
              asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
              asm volatile("vslidedown.vx v30, v6, %0" :: "r"(fc_shift) : "v30", "v31", "memory");
              unsigned fc_bank=0;
              while(fc_pending) {
                fc_shift=fc_pending & -fc_pending;
                fc_pending-=fc_shift;
                asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                if(!fc_bank) { asm volatile("vslidedown.vx v28, v30, %0" :: "r"(fc_shift) : "v28", "v29", "memory"); }
                else { asm volatile("vslidedown.vx v30, v28, %0" :: "r"(fc_shift) : "v30", "v31", "memory"); }
                fc_bank^=1;
              }
              if(!fc_bank) { asm volatile("vse32.v v30, (%0)" :: "r"(&D[0][k + 3][fc_t/FC_WP][fc_col]) : "memory"); }
              else { asm volatile("vse32.v v28, (%0)" :: "r"(&D[0][k + 3][fc_t/FC_WP][fc_col]) : "memory"); }
            }
          }
          {
            size_t fc_pending=fc_off;
            if(!fc_pending) {
              asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
              asm volatile("vse32.v v8, (%0)" :: "r"(&D[0][k + 4][fc_t/FC_WP][fc_col]) : "memory");
            } else {
              size_t fc_shift=fc_pending & -fc_pending;
              fc_pending-=fc_shift;
              asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
              asm volatile("vslidedown.vx v30, v8, %0" :: "r"(fc_shift) : "v30", "v31", "memory");
              unsigned fc_bank=0;
              while(fc_pending) {
                fc_shift=fc_pending & -fc_pending;
                fc_pending-=fc_shift;
                asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                if(!fc_bank) { asm volatile("vslidedown.vx v28, v30, %0" :: "r"(fc_shift) : "v28", "v29", "memory"); }
                else { asm volatile("vslidedown.vx v30, v28, %0" :: "r"(fc_shift) : "v30", "v31", "memory"); }
                fc_bank^=1;
              }
              if(!fc_bank) { asm volatile("vse32.v v30, (%0)" :: "r"(&D[0][k + 4][fc_t/FC_WP][fc_col]) : "memory"); }
              else { asm volatile("vse32.v v28, (%0)" :: "r"(&D[0][k + 4][fc_t/FC_WP][fc_col]) : "memory"); }
            }
          }
          {
            size_t fc_pending=fc_off;
            if(!fc_pending) {
              asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
              asm volatile("vse32.v v10, (%0)" :: "r"(&D[0][k + 5][fc_t/FC_WP][fc_col]) : "memory");
            } else {
              size_t fc_shift=fc_pending & -fc_pending;
              fc_pending-=fc_shift;
              asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
              asm volatile("vslidedown.vx v30, v10, %0" :: "r"(fc_shift) : "v30", "v31", "memory");
              unsigned fc_bank=0;
              while(fc_pending) {
                fc_shift=fc_pending & -fc_pending;
                fc_pending-=fc_shift;
                asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                if(!fc_bank) { asm volatile("vslidedown.vx v28, v30, %0" :: "r"(fc_shift) : "v28", "v29", "memory"); }
                else { asm volatile("vslidedown.vx v30, v28, %0" :: "r"(fc_shift) : "v30", "v31", "memory"); }
                fc_bank^=1;
              }
              if(!fc_bank) { asm volatile("vse32.v v30, (%0)" :: "r"(&D[0][k + 5][fc_t/FC_WP][fc_col]) : "memory"); }
              else { asm volatile("vse32.v v28, (%0)" :: "r"(&D[0][k + 5][fc_t/FC_WP][fc_col]) : "memory"); }
            }
          }
          {
            size_t fc_pending=fc_off;
            if(!fc_pending) {
              asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
              asm volatile("vse32.v v12, (%0)" :: "r"(&D[0][k + 6][fc_t/FC_WP][fc_col]) : "memory");
            } else {
              size_t fc_shift=fc_pending & -fc_pending;
              fc_pending-=fc_shift;
              asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
              asm volatile("vslidedown.vx v30, v12, %0" :: "r"(fc_shift) : "v30", "v31", "memory");
              unsigned fc_bank=0;
              while(fc_pending) {
                fc_shift=fc_pending & -fc_pending;
                fc_pending-=fc_shift;
                asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                if(!fc_bank) { asm volatile("vslidedown.vx v28, v30, %0" :: "r"(fc_shift) : "v28", "v29", "memory"); }
                else { asm volatile("vslidedown.vx v30, v28, %0" :: "r"(fc_shift) : "v30", "v31", "memory"); }
                fc_bank^=1;
              }
              if(!fc_bank) { asm volatile("vse32.v v30, (%0)" :: "r"(&D[0][k + 6][fc_t/FC_WP][fc_col]) : "memory"); }
              else { asm volatile("vse32.v v28, (%0)" :: "r"(&D[0][k + 6][fc_t/FC_WP][fc_col]) : "memory"); }
            }
          }
          {
            size_t fc_pending=fc_off;
            if(!fc_pending) {
              asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
              asm volatile("vse32.v v14, (%0)" :: "r"(&D[0][k + 7][fc_t/FC_WP][fc_col]) : "memory");
            } else {
              size_t fc_shift=fc_pending & -fc_pending;
              fc_pending-=fc_shift;
              asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
              asm volatile("vslidedown.vx v30, v14, %0" :: "r"(fc_shift) : "v30", "v31", "memory");
              unsigned fc_bank=0;
              while(fc_pending) {
                fc_shift=fc_pending & -fc_pending;
                fc_pending-=fc_shift;
                asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                if(!fc_bank) { asm volatile("vslidedown.vx v28, v30, %0" :: "r"(fc_shift) : "v28", "v29", "memory"); }
                else { asm volatile("vslidedown.vx v30, v28, %0" :: "r"(fc_shift) : "v30", "v31", "memory"); }
                fc_bank^=1;
              }
              if(!fc_bank) { asm volatile("vse32.v v30, (%0)" :: "r"(&D[0][k + 7][fc_t/FC_WP][fc_col]) : "memory"); }
              else { asm volatile("vse32.v v28, (%0)" :: "r"(&D[0][k + 7][fc_t/FC_WP][fc_col]) : "memory"); }
            }
          }
          fc_off+=fc_len;
        }
        asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(vl)) : "memory");
      }
    }
  }
}

void run_case(void) { compute(); }
