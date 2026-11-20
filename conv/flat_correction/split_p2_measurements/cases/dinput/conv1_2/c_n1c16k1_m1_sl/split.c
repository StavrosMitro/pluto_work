#include "common.h"
// Scheduled dInput RVV; source-per-output MAC order preserved.
#include <stddef.h>
#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))




void compute(void);
void compute(void) {
size_t vl; long di_x;
  int t1;
  int t2;
  int t3;
  int t4;
  int t5;
  int t6;
  int t7;
  int t8;
  int t9;
  int t10;
  int t11;
  int t12;
  int t13;
  int t14;
  int t15;
  int t16;
  int t17;
  int t18;
  int t19;
  int t20;
  register int lbv;
  register int ubv;
  for (t2 = 0; t2 <= 4; t2++) {
    for (t9 = 7 * t2; t9 <= min(31, (7 * t2) + 6); t9++) {
      for (t11 = 0; t11 <= (31 - 15); t11 += 16) {
        for (di_x = 0; di_x <= (1087); di_x += (long)vl) {
          size_t di_avl = (size_t)((1087) - di_x + 1);
          asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(di_avl) : "memory");
          asm volatile("vle32.v v0, (%0)" :: "r"(&FC_STREAM[t9][t11][di_x]) : "v0", "memory");
          asm volatile("vle32.v v1, (%0)" :: "r"(&FC_STREAM[t9][t11 + 1][di_x]) : "v1", "memory");
          asm volatile("vle32.v v2, (%0)" :: "r"(&FC_STREAM[t9][t11 + 2][di_x]) : "v2", "memory");
          asm volatile("vle32.v v3, (%0)" :: "r"(&FC_STREAM[t9][t11 + 3][di_x]) : "v3", "memory");
          asm volatile("vle32.v v4, (%0)" :: "r"(&FC_STREAM[t9][t11 + 4][di_x]) : "v4", "memory");
          asm volatile("vle32.v v5, (%0)" :: "r"(&FC_STREAM[t9][t11 + 5][di_x]) : "v5", "memory");
          asm volatile("vle32.v v6, (%0)" :: "r"(&FC_STREAM[t9][t11 + 6][di_x]) : "v6", "memory");
          asm volatile("vle32.v v7, (%0)" :: "r"(&FC_STREAM[t9][t11 + 7][di_x]) : "v7", "memory");
          asm volatile("vle32.v v8, (%0)" :: "r"(&FC_STREAM[t9][t11 + 8][di_x]) : "v8", "memory");
          asm volatile("vle32.v v9, (%0)" :: "r"(&FC_STREAM[t9][t11 + 9][di_x]) : "v9", "memory");
          asm volatile("vle32.v v10, (%0)" :: "r"(&FC_STREAM[t9][t11 + 10][di_x]) : "v10", "memory");
          asm volatile("vle32.v v11, (%0)" :: "r"(&FC_STREAM[t9][t11 + 11][di_x]) : "v11", "memory");
          asm volatile("vle32.v v12, (%0)" :: "r"(&FC_STREAM[t9][t11 + 12][di_x]) : "v12", "memory");
          asm volatile("vle32.v v13, (%0)" :: "r"(&FC_STREAM[t9][t11 + 13][di_x]) : "v13", "memory");
          asm volatile("vle32.v v14, (%0)" :: "r"(&FC_STREAM[t9][t11 + 14][di_x]) : "v14", "memory");
          asm volatile("vle32.v v15, (%0)" :: "r"(&FC_STREAM[t9][t11 + 15][di_x]) : "v15", "memory");
          for (t14 = 0; t14 <= 31; t14++) {
          }
          {
            size_t fc_start=(size_t)(di_x);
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
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v0, (%0)" :: "r"(&D[t9][t11][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v0, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9][t11][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9][t11][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v1, (%0)" :: "r"(&D[t9][t11 + 1][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v1, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9][t11 + 1][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9][t11 + 1][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v2, (%0)" :: "r"(&D[t9][t11 + 2][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v2, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9][t11 + 2][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9][t11 + 2][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v3, (%0)" :: "r"(&D[t9][t11 + 3][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v3, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9][t11 + 3][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9][t11 + 3][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v4, (%0)" :: "r"(&D[t9][t11 + 4][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v4, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9][t11 + 4][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9][t11 + 4][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v5, (%0)" :: "r"(&D[t9][t11 + 5][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v5, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9][t11 + 5][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9][t11 + 5][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v6, (%0)" :: "r"(&D[t9][t11 + 6][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v6, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9][t11 + 6][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9][t11 + 6][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v7, (%0)" :: "r"(&D[t9][t11 + 7][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v7, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9][t11 + 7][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9][t11 + 7][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v8, (%0)" :: "r"(&D[t9][t11 + 8][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v8, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9][t11 + 8][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9][t11 + 8][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v9, (%0)" :: "r"(&D[t9][t11 + 9][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v9, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9][t11 + 9][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9][t11 + 9][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v10, (%0)" :: "r"(&D[t9][t11 + 10][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v10, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9][t11 + 10][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9][t11 + 10][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v11, (%0)" :: "r"(&D[t9][t11 + 11][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v11, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9][t11 + 11][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9][t11 + 11][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v12, (%0)" :: "r"(&D[t9][t11 + 12][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v12, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9][t11 + 12][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9][t11 + 12][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v13, (%0)" :: "r"(&D[t9][t11 + 13][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v13, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9][t11 + 13][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9][t11 + 13][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v14, (%0)" :: "r"(&D[t9][t11 + 14][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v14, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9][t11 + 14][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9][t11 + 14][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v15, (%0)" :: "r"(&D[t9][t11 + 15][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v15, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9][t11 + 15][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9][t11 + 15][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              fc_off+=fc_len;
            }
            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(vl)) : "memory");
          }
        }
      }
      for (; t11 <= 31; t11++) {
        for (di_x = 0; di_x <= (1087); di_x += (long)vl) {
          size_t di_avl = (size_t)((1087) - di_x + 1);
          asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(di_avl) : "memory");
          asm volatile("vle32.v v0, (%0)" :: "r"(&FC_STREAM[t9][t11][di_x]) : "v0", "memory");
          for (t14 = 0; t14 <= 31; t14++) {
          }
          {
            size_t fc_start=(size_t)(di_x);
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
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v0, (%0)" :: "r"(&D[t9][t11][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v0, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9][t11][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9][t11][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              fc_off+=fc_len;
            }
            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(vl)) : "memory");
          }
        }
      }
    }
  }
}

void run_case(void) { compute(); }
