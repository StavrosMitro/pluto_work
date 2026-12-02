/* Generated from verified Pluto cache loops; FC1-style gather blocking. */
#include <stddef.h>
#include <stdint.h>
void conv1_1_dweights_v4096_m1_uk8_uvd1_upq2_db_gather(const float *xp,const float *dy,const uint32_t *offsets,float *out) {
  int t1,t3,t4;
  size_t s,q,vl;
  asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"((size_t)27) : "memory");
  size_t full_width=27/vl*vl, element_tail=27-full_width;
  for(t1=0;t1<=(3);t1++) {
    for(t3=8 * t1;t3+7<=((8 * t1) + 7);t3+=8) {
      for(s=0;s+vl<=full_width;s+=vl) {
        if((0)==0) {
          asm volatile("vmv.v.i v0, 0" ::: "v0");
          asm volatile("vmv.v.i v1, 0" ::: "v1");
          asm volatile("vmv.v.i v2, 0" ::: "v2");
          asm volatile("vmv.v.i v3, 0" ::: "v3");
          asm volatile("vmv.v.i v4, 0" ::: "v4");
          asm volatile("vmv.v.i v5, 0" ::: "v5");
          asm volatile("vmv.v.i v6, 0" ::: "v6");
          asm volatile("vmv.v.i v7, 0" ::: "v7");
        } else {
          asm volatile("vle32.v v0, (%0)" :: "r"(out+((t3)+0)*27+(s)) : "v0", "memory");
          asm volatile("vle32.v v1, (%0)" :: "r"(out+((t3)+1)*27+(s)) : "v1", "memory");
          asm volatile("vle32.v v2, (%0)" :: "r"(out+((t3)+2)*27+(s)) : "v2", "memory");
          asm volatile("vle32.v v3, (%0)" :: "r"(out+((t3)+3)*27+(s)) : "v3", "memory");
          asm volatile("vle32.v v4, (%0)" :: "r"(out+((t3)+4)*27+(s)) : "v4", "memory");
          asm volatile("vle32.v v5, (%0)" :: "r"(out+((t3)+5)*27+(s)) : "v5", "memory");
          asm volatile("vle32.v v6, (%0)" :: "r"(out+((t3)+6)*27+(s)) : "v6", "memory");
          asm volatile("vle32.v v7, (%0)" :: "r"(out+((t3)+7)*27+(s)) : "v7", "memory");
        }
        for(t4=0;t4<=(31);t4++) {
          for(q=0;q+1<1024;q+=2) {
            asm volatile("vle32.v v10, (%0)\n\tvluxei32.v v8, (%1), v10" :: "r"(offsets+(q+0)*27+(s)), "r"(xp+(t4)*3468) : "v10", "v8", "memory");
            asm volatile("vfmacc.vf v0, %0, v8" :: "f"(dy[(((t4)*32+(t3)+0)*1024)+q+0]) : "v0");
            asm volatile("vle32.v v10, (%0)\n\tvluxei32.v v9, (%1), v10" :: "r"(offsets+(q+1)*27+(s)), "r"(xp+(t4)*3468) : "v10", "v9", "memory");
            asm volatile("vfmacc.vf v1, %0, v8" :: "f"(dy[(((t4)*32+(t3)+1)*1024)+q+0]) : "v1");
            asm volatile("vfmacc.vf v2, %0, v8" :: "f"(dy[(((t4)*32+(t3)+2)*1024)+q+0]) : "v2");
            asm volatile("vfmacc.vf v3, %0, v8" :: "f"(dy[(((t4)*32+(t3)+3)*1024)+q+0]) : "v3");
            asm volatile("vfmacc.vf v4, %0, v8" :: "f"(dy[(((t4)*32+(t3)+4)*1024)+q+0]) : "v4");
            asm volatile("vfmacc.vf v5, %0, v8" :: "f"(dy[(((t4)*32+(t3)+5)*1024)+q+0]) : "v5");
            asm volatile("vfmacc.vf v6, %0, v8" :: "f"(dy[(((t4)*32+(t3)+6)*1024)+q+0]) : "v6");
            asm volatile("vfmacc.vf v7, %0, v8" :: "f"(dy[(((t4)*32+(t3)+7)*1024)+q+0]) : "v7");
            asm volatile("vfmacc.vf v0, %0, v9" :: "f"(dy[(((t4)*32+(t3)+0)*1024)+q+1]) : "v0");
            asm volatile("vfmacc.vf v1, %0, v9" :: "f"(dy[(((t4)*32+(t3)+1)*1024)+q+1]) : "v1");
            asm volatile("vfmacc.vf v2, %0, v9" :: "f"(dy[(((t4)*32+(t3)+2)*1024)+q+1]) : "v2");
            asm volatile("vfmacc.vf v3, %0, v9" :: "f"(dy[(((t4)*32+(t3)+3)*1024)+q+1]) : "v3");
            asm volatile("vfmacc.vf v4, %0, v9" :: "f"(dy[(((t4)*32+(t3)+4)*1024)+q+1]) : "v4");
            asm volatile("vfmacc.vf v5, %0, v9" :: "f"(dy[(((t4)*32+(t3)+5)*1024)+q+1]) : "v5");
            asm volatile("vfmacc.vf v6, %0, v9" :: "f"(dy[(((t4)*32+(t3)+6)*1024)+q+1]) : "v6");
            asm volatile("vfmacc.vf v7, %0, v9" :: "f"(dy[(((t4)*32+(t3)+7)*1024)+q+1]) : "v7");
          }
        }
        asm volatile("vse32.v v0, (%0)" :: "r"(out+((t3)+0)*27+(s)) : "memory");
        asm volatile("vse32.v v1, (%0)" :: "r"(out+((t3)+1)*27+(s)) : "memory");
        asm volatile("vse32.v v2, (%0)" :: "r"(out+((t3)+2)*27+(s)) : "memory");
        asm volatile("vse32.v v3, (%0)" :: "r"(out+((t3)+3)*27+(s)) : "memory");
        asm volatile("vse32.v v4, (%0)" :: "r"(out+((t3)+4)*27+(s)) : "memory");
        asm volatile("vse32.v v5, (%0)" :: "r"(out+((t3)+5)*27+(s)) : "memory");
        asm volatile("vse32.v v6, (%0)" :: "r"(out+((t3)+6)*27+(s)) : "memory");
        asm volatile("vse32.v v7, (%0)" :: "r"(out+((t3)+7)*27+(s)) : "memory");
      }
    }
  }
  if(element_tail) {
    asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(element_tail) : "memory");
  for(t1=0;t1<=(3);t1++) {
    for(t3=8 * t1;t3+7<=((8 * t1) + 7);t3+=8) {
      s=full_width;
      if((0)==0) {
        asm volatile("vmv.v.i v0, 0" ::: "v0");
        asm volatile("vmv.v.i v1, 0" ::: "v1");
        asm volatile("vmv.v.i v2, 0" ::: "v2");
        asm volatile("vmv.v.i v3, 0" ::: "v3");
        asm volatile("vmv.v.i v4, 0" ::: "v4");
        asm volatile("vmv.v.i v5, 0" ::: "v5");
        asm volatile("vmv.v.i v6, 0" ::: "v6");
        asm volatile("vmv.v.i v7, 0" ::: "v7");
      } else {
        asm volatile("vle32.v v0, (%0)" :: "r"(out+((t3)+0)*27+(s)) : "v0", "memory");
        asm volatile("vle32.v v1, (%0)" :: "r"(out+((t3)+1)*27+(s)) : "v1", "memory");
        asm volatile("vle32.v v2, (%0)" :: "r"(out+((t3)+2)*27+(s)) : "v2", "memory");
        asm volatile("vle32.v v3, (%0)" :: "r"(out+((t3)+3)*27+(s)) : "v3", "memory");
        asm volatile("vle32.v v4, (%0)" :: "r"(out+((t3)+4)*27+(s)) : "v4", "memory");
        asm volatile("vle32.v v5, (%0)" :: "r"(out+((t3)+5)*27+(s)) : "v5", "memory");
        asm volatile("vle32.v v6, (%0)" :: "r"(out+((t3)+6)*27+(s)) : "v6", "memory");
        asm volatile("vle32.v v7, (%0)" :: "r"(out+((t3)+7)*27+(s)) : "v7", "memory");
      }
      for(t4=0;t4<=(31);t4++) {
        for(q=0;q+1<1024;q+=2) {
          asm volatile("vle32.v v10, (%0)\n\tvluxei32.v v8, (%1), v10" :: "r"(offsets+(q+0)*27+(s)), "r"(xp+(t4)*3468) : "v10", "v8", "memory");
          asm volatile("vfmacc.vf v0, %0, v8" :: "f"(dy[(((t4)*32+(t3)+0)*1024)+q+0]) : "v0");
          asm volatile("vle32.v v10, (%0)\n\tvluxei32.v v9, (%1), v10" :: "r"(offsets+(q+1)*27+(s)), "r"(xp+(t4)*3468) : "v10", "v9", "memory");
          asm volatile("vfmacc.vf v1, %0, v8" :: "f"(dy[(((t4)*32+(t3)+1)*1024)+q+0]) : "v1");
          asm volatile("vfmacc.vf v2, %0, v8" :: "f"(dy[(((t4)*32+(t3)+2)*1024)+q+0]) : "v2");
          asm volatile("vfmacc.vf v3, %0, v8" :: "f"(dy[(((t4)*32+(t3)+3)*1024)+q+0]) : "v3");
          asm volatile("vfmacc.vf v4, %0, v8" :: "f"(dy[(((t4)*32+(t3)+4)*1024)+q+0]) : "v4");
          asm volatile("vfmacc.vf v5, %0, v8" :: "f"(dy[(((t4)*32+(t3)+5)*1024)+q+0]) : "v5");
          asm volatile("vfmacc.vf v6, %0, v8" :: "f"(dy[(((t4)*32+(t3)+6)*1024)+q+0]) : "v6");
          asm volatile("vfmacc.vf v7, %0, v8" :: "f"(dy[(((t4)*32+(t3)+7)*1024)+q+0]) : "v7");
          asm volatile("vfmacc.vf v0, %0, v9" :: "f"(dy[(((t4)*32+(t3)+0)*1024)+q+1]) : "v0");
          asm volatile("vfmacc.vf v1, %0, v9" :: "f"(dy[(((t4)*32+(t3)+1)*1024)+q+1]) : "v1");
          asm volatile("vfmacc.vf v2, %0, v9" :: "f"(dy[(((t4)*32+(t3)+2)*1024)+q+1]) : "v2");
          asm volatile("vfmacc.vf v3, %0, v9" :: "f"(dy[(((t4)*32+(t3)+3)*1024)+q+1]) : "v3");
          asm volatile("vfmacc.vf v4, %0, v9" :: "f"(dy[(((t4)*32+(t3)+4)*1024)+q+1]) : "v4");
          asm volatile("vfmacc.vf v5, %0, v9" :: "f"(dy[(((t4)*32+(t3)+5)*1024)+q+1]) : "v5");
          asm volatile("vfmacc.vf v6, %0, v9" :: "f"(dy[(((t4)*32+(t3)+6)*1024)+q+1]) : "v6");
          asm volatile("vfmacc.vf v7, %0, v9" :: "f"(dy[(((t4)*32+(t3)+7)*1024)+q+1]) : "v7");
        }
      }
      asm volatile("vse32.v v0, (%0)" :: "r"(out+((t3)+0)*27+(s)) : "memory");
      asm volatile("vse32.v v1, (%0)" :: "r"(out+((t3)+1)*27+(s)) : "memory");
      asm volatile("vse32.v v2, (%0)" :: "r"(out+((t3)+2)*27+(s)) : "memory");
      asm volatile("vse32.v v3, (%0)" :: "r"(out+((t3)+3)*27+(s)) : "memory");
      asm volatile("vse32.v v4, (%0)" :: "r"(out+((t3)+4)*27+(s)) : "memory");
      asm volatile("vse32.v v5, (%0)" :: "r"(out+((t3)+5)*27+(s)) : "memory");
      asm volatile("vse32.v v6, (%0)" :: "r"(out+((t3)+6)*27+(s)) : "memory");
      asm volatile("vse32.v v7, (%0)" :: "r"(out+((t3)+7)*27+(s)) : "memory");
    }
  }
  }
}
