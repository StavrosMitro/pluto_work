/* Generated from verified Pluto cache loops; FC1-style gather blocking. */
#include <stddef.h>
#include <stdint.h>
void conv1_2_dweights_v1024_m8_uk1_uvd1_upq2_db_gather(const float *xp,const float *dy,const uint32_t *offsets,float *out) {
  int t1,t2,t3,t4;
  size_t s,q,vl;
  asm volatile("vsetvli %0, %1, e32, m8, ta, ma" : "=r"(vl) : "r"((size_t)288) : "memory");
  size_t full_width=288/vl*vl, element_tail=288-full_width;
  for(t1=0;t1<=(1);t1++) {
    for(t2=0;t2<=(7);t2++) {
      for(t3=16 * t1;t3+0<=((16 * t1) + 15);t3+=1) {
        for(s=0;s+vl<=full_width;s+=vl) {
          if((4 * t2)==0) {
            asm volatile("vmv.v.i v0, 0" ::: "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7");
          } else {
            asm volatile("vle32.v v0, (%0)" :: "r"(out+((t3)+0)*288+(s)) : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7", "memory");
          }
          for(t4=4 * t2;t4<=((4 * t2) + 3);t4++) {
            for(q=0;q+1<1024;q+=2) {
              asm volatile("vle32.v v24, (%0)\n\tvluxei32.v v8, (%1), v24" :: "r"(offsets+(q+0)*288+(s)), "r"(xp+(t4)*36992) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15", "memory");
              asm volatile("vfmacc.vf v0, %0, v8" :: "f"(dy[(((t4)*32+(t3)+0)*1024)+q+0]) : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7");
              asm volatile("vle32.v v24, (%0)\n\tvluxei32.v v16, (%1), v24" :: "r"(offsets+(q+1)*288+(s)), "r"(xp+(t4)*36992) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "v16", "v17", "v18", "v19", "v20", "v21", "v22", "v23", "memory");
              asm volatile("vfmacc.vf v0, %0, v16" :: "f"(dy[(((t4)*32+(t3)+0)*1024)+q+1]) : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7");
            }
          }
          asm volatile("vse32.v v0, (%0)" :: "r"(out+((t3)+0)*288+(s)) : "memory");
        }
      }
    }
  }
  if(element_tail) {
    asm volatile("vsetvli %0, %1, e32, m8, ta, ma" : "=r"(vl) : "r"(element_tail) : "memory");
  for(t1=0;t1<=(1);t1++) {
    for(t2=0;t2<=(7);t2++) {
      for(t3=16 * t1;t3+0<=((16 * t1) + 15);t3+=1) {
        s=full_width;
        if((4 * t2)==0) {
          asm volatile("vmv.v.i v0, 0" ::: "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7");
        } else {
          asm volatile("vle32.v v0, (%0)" :: "r"(out+((t3)+0)*288+(s)) : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7", "memory");
        }
        for(t4=4 * t2;t4<=((4 * t2) + 3);t4++) {
          for(q=0;q+1<1024;q+=2) {
            asm volatile("vle32.v v24, (%0)\n\tvluxei32.v v8, (%1), v24" :: "r"(offsets+(q+0)*288+(s)), "r"(xp+(t4)*36992) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15", "memory");
            asm volatile("vfmacc.vf v0, %0, v8" :: "f"(dy[(((t4)*32+(t3)+0)*1024)+q+0]) : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7");
            asm volatile("vle32.v v24, (%0)\n\tvluxei32.v v16, (%1), v24" :: "r"(offsets+(q+1)*288+(s)), "r"(xp+(t4)*36992) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "v16", "v17", "v18", "v19", "v20", "v21", "v22", "v23", "memory");
            asm volatile("vfmacc.vf v0, %0, v16" :: "f"(dy[(((t4)*32+(t3)+0)*1024)+q+1]) : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7");
          }
        }
        asm volatile("vse32.v v0, (%0)" :: "r"(out+((t3)+0)*288+(s)) : "memory");
      }
    }
  }
  }
}
