/* Generated from verified Pluto cache loops; FC1-style gather blocking. */
#include <stddef.h>
#include <stdint.h>
void conv1_2_dweights_v512_m2_uk6_uvd2_upq2_db_gather(const float *xp,const float *dy,const uint32_t *offsets,float *out) {
  int t1,t2,t3,t4;
  size_t s,q,vl;
  asm volatile("vsetvli %0, %1, e32, m2, ta, ma" : "=r"(vl) : "r"((size_t)32) : "memory");
  size_t full_width=288/vl*vl, element_tail=288-full_width;
  for(t1=0;t1<=(1);t1++) {
    for(t2=0;t2<=(7);t2++) {
      for(t3=16 * t1;t3+5<=((16 * t1) + 15);t3+=6) {
        for(s=0;s+64<=full_width;s+=64) {
          if((4 * t2)==0) {
            asm volatile("vmv.v.i v0, 0" ::: "v0", "v1");
            asm volatile("vmv.v.i v2, 0" ::: "v2", "v3");
            asm volatile("vmv.v.i v4, 0" ::: "v4", "v5");
            asm volatile("vmv.v.i v6, 0" ::: "v6", "v7");
            asm volatile("vmv.v.i v8, 0" ::: "v8", "v9");
            asm volatile("vmv.v.i v10, 0" ::: "v10", "v11");
            asm volatile("vmv.v.i v12, 0" ::: "v12", "v13");
            asm volatile("vmv.v.i v14, 0" ::: "v14", "v15");
            asm volatile("vmv.v.i v16, 0" ::: "v16", "v17");
            asm volatile("vmv.v.i v18, 0" ::: "v18", "v19");
            asm volatile("vmv.v.i v20, 0" ::: "v20", "v21");
            asm volatile("vmv.v.i v22, 0" ::: "v22", "v23");
          } else {
            asm volatile("vle32.v v0, (%0)" :: "r"(out+((t3)+0)*288+(s)) : "v0", "v1", "memory");
            asm volatile("vle32.v v2, (%0)" :: "r"(out+((t3)+1)*288+(s)) : "v2", "v3", "memory");
            asm volatile("vle32.v v4, (%0)" :: "r"(out+((t3)+2)*288+(s)) : "v4", "v5", "memory");
            asm volatile("vle32.v v6, (%0)" :: "r"(out+((t3)+3)*288+(s)) : "v6", "v7", "memory");
            asm volatile("vle32.v v8, (%0)" :: "r"(out+((t3)+4)*288+(s)) : "v8", "v9", "memory");
            asm volatile("vle32.v v10, (%0)" :: "r"(out+((t3)+5)*288+(s)) : "v10", "v11", "memory");
            asm volatile("vle32.v v12, (%0)" :: "r"(out+((t3)+0)*288+((s+32))) : "v12", "v13", "memory");
            asm volatile("vle32.v v14, (%0)" :: "r"(out+((t3)+1)*288+((s+32))) : "v14", "v15", "memory");
            asm volatile("vle32.v v16, (%0)" :: "r"(out+((t3)+2)*288+((s+32))) : "v16", "v17", "memory");
            asm volatile("vle32.v v18, (%0)" :: "r"(out+((t3)+3)*288+((s+32))) : "v18", "v19", "memory");
            asm volatile("vle32.v v20, (%0)" :: "r"(out+((t3)+4)*288+((s+32))) : "v20", "v21", "memory");
            asm volatile("vle32.v v22, (%0)" :: "r"(out+((t3)+5)*288+((s+32))) : "v22", "v23", "memory");
          }
          for(t4=4 * t2;t4<=((4 * t2) + 3);t4++) {
            for(q=0;q+1<1024;q+=2) {
              asm volatile("vle32.v v28, (%0)\n\tvluxei32.v v24, (%1), v28" :: "r"(offsets+(q+0)*288+(s)), "r"(xp+(t4)*36992) : "v28", "v29", "v24", "v25", "memory");
              asm volatile("vfmacc.vf v0, %0, v24" :: "f"(dy[(((t4)*32+(t3)+0)*1024)+q+0]) : "v0", "v1");
              asm volatile("vle32.v v28, (%0)\n\tvluxei32.v v26, (%1), v28" :: "r"(offsets+(q+1)*288+(s)), "r"(xp+(t4)*36992) : "v28", "v29", "v26", "v27", "memory");
              asm volatile("vfmacc.vf v2, %0, v24" :: "f"(dy[(((t4)*32+(t3)+1)*1024)+q+0]) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v24" :: "f"(dy[(((t4)*32+(t3)+2)*1024)+q+0]) : "v4", "v5");
              asm volatile("vfmacc.vf v6, %0, v24" :: "f"(dy[(((t4)*32+(t3)+3)*1024)+q+0]) : "v6", "v7");
              asm volatile("vfmacc.vf v8, %0, v24" :: "f"(dy[(((t4)*32+(t3)+4)*1024)+q+0]) : "v8", "v9");
              asm volatile("vfmacc.vf v10, %0, v24" :: "f"(dy[(((t4)*32+(t3)+5)*1024)+q+0]) : "v10", "v11");
              asm volatile("vfmacc.vf v0, %0, v26" :: "f"(dy[(((t4)*32+(t3)+0)*1024)+q+1]) : "v0", "v1");
              asm volatile("vfmacc.vf v2, %0, v26" :: "f"(dy[(((t4)*32+(t3)+1)*1024)+q+1]) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v26" :: "f"(dy[(((t4)*32+(t3)+2)*1024)+q+1]) : "v4", "v5");
              asm volatile("vfmacc.vf v6, %0, v26" :: "f"(dy[(((t4)*32+(t3)+3)*1024)+q+1]) : "v6", "v7");
              asm volatile("vfmacc.vf v8, %0, v26" :: "f"(dy[(((t4)*32+(t3)+4)*1024)+q+1]) : "v8", "v9");
              asm volatile("vfmacc.vf v10, %0, v26" :: "f"(dy[(((t4)*32+(t3)+5)*1024)+q+1]) : "v10", "v11");
              asm volatile("vle32.v v28, (%0)\n\tvluxei32.v v24, (%1), v28" :: "r"(offsets+(q+0)*288+((s+32))), "r"(xp+(t4)*36992) : "v28", "v29", "v24", "v25", "memory");
              asm volatile("vfmacc.vf v12, %0, v24" :: "f"(dy[(((t4)*32+(t3)+0)*1024)+q+0]) : "v12", "v13");
              asm volatile("vle32.v v28, (%0)\n\tvluxei32.v v26, (%1), v28" :: "r"(offsets+(q+1)*288+((s+32))), "r"(xp+(t4)*36992) : "v28", "v29", "v26", "v27", "memory");
              asm volatile("vfmacc.vf v14, %0, v24" :: "f"(dy[(((t4)*32+(t3)+1)*1024)+q+0]) : "v14", "v15");
              asm volatile("vfmacc.vf v16, %0, v24" :: "f"(dy[(((t4)*32+(t3)+2)*1024)+q+0]) : "v16", "v17");
              asm volatile("vfmacc.vf v18, %0, v24" :: "f"(dy[(((t4)*32+(t3)+3)*1024)+q+0]) : "v18", "v19");
              asm volatile("vfmacc.vf v20, %0, v24" :: "f"(dy[(((t4)*32+(t3)+4)*1024)+q+0]) : "v20", "v21");
              asm volatile("vfmacc.vf v22, %0, v24" :: "f"(dy[(((t4)*32+(t3)+5)*1024)+q+0]) : "v22", "v23");
              asm volatile("vfmacc.vf v12, %0, v26" :: "f"(dy[(((t4)*32+(t3)+0)*1024)+q+1]) : "v12", "v13");
              asm volatile("vfmacc.vf v14, %0, v26" :: "f"(dy[(((t4)*32+(t3)+1)*1024)+q+1]) : "v14", "v15");
              asm volatile("vfmacc.vf v16, %0, v26" :: "f"(dy[(((t4)*32+(t3)+2)*1024)+q+1]) : "v16", "v17");
              asm volatile("vfmacc.vf v18, %0, v26" :: "f"(dy[(((t4)*32+(t3)+3)*1024)+q+1]) : "v18", "v19");
              asm volatile("vfmacc.vf v20, %0, v26" :: "f"(dy[(((t4)*32+(t3)+4)*1024)+q+1]) : "v20", "v21");
              asm volatile("vfmacc.vf v22, %0, v26" :: "f"(dy[(((t4)*32+(t3)+5)*1024)+q+1]) : "v22", "v23");
            }
          }
          asm volatile("vse32.v v0, (%0)" :: "r"(out+((t3)+0)*288+(s)) : "memory");
          asm volatile("vse32.v v2, (%0)" :: "r"(out+((t3)+1)*288+(s)) : "memory");
          asm volatile("vse32.v v4, (%0)" :: "r"(out+((t3)+2)*288+(s)) : "memory");
          asm volatile("vse32.v v6, (%0)" :: "r"(out+((t3)+3)*288+(s)) : "memory");
          asm volatile("vse32.v v8, (%0)" :: "r"(out+((t3)+4)*288+(s)) : "memory");
          asm volatile("vse32.v v10, (%0)" :: "r"(out+((t3)+5)*288+(s)) : "memory");
          asm volatile("vse32.v v12, (%0)" :: "r"(out+((t3)+0)*288+((s+32))) : "memory");
          asm volatile("vse32.v v14, (%0)" :: "r"(out+((t3)+1)*288+((s+32))) : "memory");
          asm volatile("vse32.v v16, (%0)" :: "r"(out+((t3)+2)*288+((s+32))) : "memory");
          asm volatile("vse32.v v18, (%0)" :: "r"(out+((t3)+3)*288+((s+32))) : "memory");
          asm volatile("vse32.v v20, (%0)" :: "r"(out+((t3)+4)*288+((s+32))) : "memory");
          asm volatile("vse32.v v22, (%0)" :: "r"(out+((t3)+5)*288+((s+32))) : "memory");
        }
        s=256;
        if((4 * t2)==0) {
          asm volatile("vmv.v.i v0, 0" ::: "v0", "v1");
          asm volatile("vmv.v.i v2, 0" ::: "v2", "v3");
          asm volatile("vmv.v.i v4, 0" ::: "v4", "v5");
          asm volatile("vmv.v.i v6, 0" ::: "v6", "v7");
          asm volatile("vmv.v.i v8, 0" ::: "v8", "v9");
          asm volatile("vmv.v.i v10, 0" ::: "v10", "v11");
        } else {
          asm volatile("vle32.v v0, (%0)" :: "r"(out+((t3)+0)*288+(s)) : "v0", "v1", "memory");
          asm volatile("vle32.v v2, (%0)" :: "r"(out+((t3)+1)*288+(s)) : "v2", "v3", "memory");
          asm volatile("vle32.v v4, (%0)" :: "r"(out+((t3)+2)*288+(s)) : "v4", "v5", "memory");
          asm volatile("vle32.v v6, (%0)" :: "r"(out+((t3)+3)*288+(s)) : "v6", "v7", "memory");
          asm volatile("vle32.v v8, (%0)" :: "r"(out+((t3)+4)*288+(s)) : "v8", "v9", "memory");
          asm volatile("vle32.v v10, (%0)" :: "r"(out+((t3)+5)*288+(s)) : "v10", "v11", "memory");
        }
        for(t4=4 * t2;t4<=((4 * t2) + 3);t4++) {
          for(q=0;q+1<1024;q+=2) {
            asm volatile("vle32.v v16, (%0)\n\tvluxei32.v v12, (%1), v16" :: "r"(offsets+(q+0)*288+(s)), "r"(xp+(t4)*36992) : "v16", "v17", "v12", "v13", "memory");
            asm volatile("vfmacc.vf v0, %0, v12" :: "f"(dy[(((t4)*32+(t3)+0)*1024)+q+0]) : "v0", "v1");
            asm volatile("vle32.v v16, (%0)\n\tvluxei32.v v14, (%1), v16" :: "r"(offsets+(q+1)*288+(s)), "r"(xp+(t4)*36992) : "v16", "v17", "v14", "v15", "memory");
            asm volatile("vfmacc.vf v2, %0, v12" :: "f"(dy[(((t4)*32+(t3)+1)*1024)+q+0]) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v12" :: "f"(dy[(((t4)*32+(t3)+2)*1024)+q+0]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v12" :: "f"(dy[(((t4)*32+(t3)+3)*1024)+q+0]) : "v6", "v7");
            asm volatile("vfmacc.vf v8, %0, v12" :: "f"(dy[(((t4)*32+(t3)+4)*1024)+q+0]) : "v8", "v9");
            asm volatile("vfmacc.vf v10, %0, v12" :: "f"(dy[(((t4)*32+(t3)+5)*1024)+q+0]) : "v10", "v11");
            asm volatile("vfmacc.vf v0, %0, v14" :: "f"(dy[(((t4)*32+(t3)+0)*1024)+q+1]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v14" :: "f"(dy[(((t4)*32+(t3)+1)*1024)+q+1]) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v14" :: "f"(dy[(((t4)*32+(t3)+2)*1024)+q+1]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v14" :: "f"(dy[(((t4)*32+(t3)+3)*1024)+q+1]) : "v6", "v7");
            asm volatile("vfmacc.vf v8, %0, v14" :: "f"(dy[(((t4)*32+(t3)+4)*1024)+q+1]) : "v8", "v9");
            asm volatile("vfmacc.vf v10, %0, v14" :: "f"(dy[(((t4)*32+(t3)+5)*1024)+q+1]) : "v10", "v11");
          }
        }
        asm volatile("vse32.v v0, (%0)" :: "r"(out+((t3)+0)*288+(s)) : "memory");
        asm volatile("vse32.v v2, (%0)" :: "r"(out+((t3)+1)*288+(s)) : "memory");
        asm volatile("vse32.v v4, (%0)" :: "r"(out+((t3)+2)*288+(s)) : "memory");
        asm volatile("vse32.v v6, (%0)" :: "r"(out+((t3)+3)*288+(s)) : "memory");
        asm volatile("vse32.v v8, (%0)" :: "r"(out+((t3)+4)*288+(s)) : "memory");
        asm volatile("vse32.v v10, (%0)" :: "r"(out+((t3)+5)*288+(s)) : "memory");
      }
      t3=(16 * t1)+12;
      {
        for(s=0;s+64<=full_width;s+=64) {
          if((4 * t2)==0) {
            asm volatile("vmv.v.i v0, 0" ::: "v0", "v1");
            asm volatile("vmv.v.i v2, 0" ::: "v2", "v3");
            asm volatile("vmv.v.i v4, 0" ::: "v4", "v5");
            asm volatile("vmv.v.i v6, 0" ::: "v6", "v7");
            asm volatile("vmv.v.i v8, 0" ::: "v8", "v9");
            asm volatile("vmv.v.i v10, 0" ::: "v10", "v11");
            asm volatile("vmv.v.i v12, 0" ::: "v12", "v13");
            asm volatile("vmv.v.i v14, 0" ::: "v14", "v15");
          } else {
            asm volatile("vle32.v v0, (%0)" :: "r"(out+((t3)+0)*288+(s)) : "v0", "v1", "memory");
            asm volatile("vle32.v v2, (%0)" :: "r"(out+((t3)+1)*288+(s)) : "v2", "v3", "memory");
            asm volatile("vle32.v v4, (%0)" :: "r"(out+((t3)+2)*288+(s)) : "v4", "v5", "memory");
            asm volatile("vle32.v v6, (%0)" :: "r"(out+((t3)+3)*288+(s)) : "v6", "v7", "memory");
            asm volatile("vle32.v v8, (%0)" :: "r"(out+((t3)+0)*288+((s+32))) : "v8", "v9", "memory");
            asm volatile("vle32.v v10, (%0)" :: "r"(out+((t3)+1)*288+((s+32))) : "v10", "v11", "memory");
            asm volatile("vle32.v v12, (%0)" :: "r"(out+((t3)+2)*288+((s+32))) : "v12", "v13", "memory");
            asm volatile("vle32.v v14, (%0)" :: "r"(out+((t3)+3)*288+((s+32))) : "v14", "v15", "memory");
          }
          for(t4=4 * t2;t4<=((4 * t2) + 3);t4++) {
            for(q=0;q+1<1024;q+=2) {
              asm volatile("vle32.v v20, (%0)\n\tvluxei32.v v16, (%1), v20" :: "r"(offsets+(q+0)*288+(s)), "r"(xp+(t4)*36992) : "v20", "v21", "v16", "v17", "memory");
              asm volatile("vfmacc.vf v0, %0, v16" :: "f"(dy[(((t4)*32+(t3)+0)*1024)+q+0]) : "v0", "v1");
              asm volatile("vle32.v v20, (%0)\n\tvluxei32.v v18, (%1), v20" :: "r"(offsets+(q+1)*288+(s)), "r"(xp+(t4)*36992) : "v20", "v21", "v18", "v19", "memory");
              asm volatile("vfmacc.vf v2, %0, v16" :: "f"(dy[(((t4)*32+(t3)+1)*1024)+q+0]) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v16" :: "f"(dy[(((t4)*32+(t3)+2)*1024)+q+0]) : "v4", "v5");
              asm volatile("vfmacc.vf v6, %0, v16" :: "f"(dy[(((t4)*32+(t3)+3)*1024)+q+0]) : "v6", "v7");
              asm volatile("vfmacc.vf v0, %0, v18" :: "f"(dy[(((t4)*32+(t3)+0)*1024)+q+1]) : "v0", "v1");
              asm volatile("vfmacc.vf v2, %0, v18" :: "f"(dy[(((t4)*32+(t3)+1)*1024)+q+1]) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v18" :: "f"(dy[(((t4)*32+(t3)+2)*1024)+q+1]) : "v4", "v5");
              asm volatile("vfmacc.vf v6, %0, v18" :: "f"(dy[(((t4)*32+(t3)+3)*1024)+q+1]) : "v6", "v7");
              asm volatile("vle32.v v20, (%0)\n\tvluxei32.v v16, (%1), v20" :: "r"(offsets+(q+0)*288+((s+32))), "r"(xp+(t4)*36992) : "v20", "v21", "v16", "v17", "memory");
              asm volatile("vfmacc.vf v8, %0, v16" :: "f"(dy[(((t4)*32+(t3)+0)*1024)+q+0]) : "v8", "v9");
              asm volatile("vle32.v v20, (%0)\n\tvluxei32.v v18, (%1), v20" :: "r"(offsets+(q+1)*288+((s+32))), "r"(xp+(t4)*36992) : "v20", "v21", "v18", "v19", "memory");
              asm volatile("vfmacc.vf v10, %0, v16" :: "f"(dy[(((t4)*32+(t3)+1)*1024)+q+0]) : "v10", "v11");
              asm volatile("vfmacc.vf v12, %0, v16" :: "f"(dy[(((t4)*32+(t3)+2)*1024)+q+0]) : "v12", "v13");
              asm volatile("vfmacc.vf v14, %0, v16" :: "f"(dy[(((t4)*32+(t3)+3)*1024)+q+0]) : "v14", "v15");
              asm volatile("vfmacc.vf v8, %0, v18" :: "f"(dy[(((t4)*32+(t3)+0)*1024)+q+1]) : "v8", "v9");
              asm volatile("vfmacc.vf v10, %0, v18" :: "f"(dy[(((t4)*32+(t3)+1)*1024)+q+1]) : "v10", "v11");
              asm volatile("vfmacc.vf v12, %0, v18" :: "f"(dy[(((t4)*32+(t3)+2)*1024)+q+1]) : "v12", "v13");
              asm volatile("vfmacc.vf v14, %0, v18" :: "f"(dy[(((t4)*32+(t3)+3)*1024)+q+1]) : "v14", "v15");
            }
          }
          asm volatile("vse32.v v0, (%0)" :: "r"(out+((t3)+0)*288+(s)) : "memory");
          asm volatile("vse32.v v2, (%0)" :: "r"(out+((t3)+1)*288+(s)) : "memory");
          asm volatile("vse32.v v4, (%0)" :: "r"(out+((t3)+2)*288+(s)) : "memory");
          asm volatile("vse32.v v6, (%0)" :: "r"(out+((t3)+3)*288+(s)) : "memory");
          asm volatile("vse32.v v8, (%0)" :: "r"(out+((t3)+0)*288+((s+32))) : "memory");
          asm volatile("vse32.v v10, (%0)" :: "r"(out+((t3)+1)*288+((s+32))) : "memory");
          asm volatile("vse32.v v12, (%0)" :: "r"(out+((t3)+2)*288+((s+32))) : "memory");
          asm volatile("vse32.v v14, (%0)" :: "r"(out+((t3)+3)*288+((s+32))) : "memory");
        }
        s=256;
        if((4 * t2)==0) {
          asm volatile("vmv.v.i v0, 0" ::: "v0", "v1");
          asm volatile("vmv.v.i v2, 0" ::: "v2", "v3");
          asm volatile("vmv.v.i v4, 0" ::: "v4", "v5");
          asm volatile("vmv.v.i v6, 0" ::: "v6", "v7");
        } else {
          asm volatile("vle32.v v0, (%0)" :: "r"(out+((t3)+0)*288+(s)) : "v0", "v1", "memory");
          asm volatile("vle32.v v2, (%0)" :: "r"(out+((t3)+1)*288+(s)) : "v2", "v3", "memory");
          asm volatile("vle32.v v4, (%0)" :: "r"(out+((t3)+2)*288+(s)) : "v4", "v5", "memory");
          asm volatile("vle32.v v6, (%0)" :: "r"(out+((t3)+3)*288+(s)) : "v6", "v7", "memory");
        }
        for(t4=4 * t2;t4<=((4 * t2) + 3);t4++) {
          for(q=0;q+1<1024;q+=2) {
            asm volatile("vle32.v v12, (%0)\n\tvluxei32.v v8, (%1), v12" :: "r"(offsets+(q+0)*288+(s)), "r"(xp+(t4)*36992) : "v12", "v13", "v8", "v9", "memory");
            asm volatile("vfmacc.vf v0, %0, v8" :: "f"(dy[(((t4)*32+(t3)+0)*1024)+q+0]) : "v0", "v1");
            asm volatile("vle32.v v12, (%0)\n\tvluxei32.v v10, (%1), v12" :: "r"(offsets+(q+1)*288+(s)), "r"(xp+(t4)*36992) : "v12", "v13", "v10", "v11", "memory");
            asm volatile("vfmacc.vf v2, %0, v8" :: "f"(dy[(((t4)*32+(t3)+1)*1024)+q+0]) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v8" :: "f"(dy[(((t4)*32+(t3)+2)*1024)+q+0]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v8" :: "f"(dy[(((t4)*32+(t3)+3)*1024)+q+0]) : "v6", "v7");
            asm volatile("vfmacc.vf v0, %0, v10" :: "f"(dy[(((t4)*32+(t3)+0)*1024)+q+1]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v10" :: "f"(dy[(((t4)*32+(t3)+1)*1024)+q+1]) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v10" :: "f"(dy[(((t4)*32+(t3)+2)*1024)+q+1]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v10" :: "f"(dy[(((t4)*32+(t3)+3)*1024)+q+1]) : "v6", "v7");
          }
        }
        asm volatile("vse32.v v0, (%0)" :: "r"(out+((t3)+0)*288+(s)) : "memory");
        asm volatile("vse32.v v2, (%0)" :: "r"(out+((t3)+1)*288+(s)) : "memory");
        asm volatile("vse32.v v4, (%0)" :: "r"(out+((t3)+2)*288+(s)) : "memory");
        asm volatile("vse32.v v6, (%0)" :: "r"(out+((t3)+3)*288+(s)) : "memory");
      }
    }
  }
  if(element_tail) {
    asm volatile("vsetvli %0, %1, e32, m2, ta, ma" : "=r"(vl) : "r"(element_tail) : "memory");
  for(t1=0;t1<=(1);t1++) {
    for(t2=0;t2<=(7);t2++) {
      for(t3=16 * t1;t3+5<=((16 * t1) + 15);t3+=6) {
        s=full_width;
        if((4 * t2)==0) {
          asm volatile("vmv.v.i v0, 0" ::: "v0", "v1");
          asm volatile("vmv.v.i v2, 0" ::: "v2", "v3");
          asm volatile("vmv.v.i v4, 0" ::: "v4", "v5");
          asm volatile("vmv.v.i v6, 0" ::: "v6", "v7");
          asm volatile("vmv.v.i v8, 0" ::: "v8", "v9");
          asm volatile("vmv.v.i v10, 0" ::: "v10", "v11");
        } else {
          asm volatile("vle32.v v0, (%0)" :: "r"(out+((t3)+0)*288+(s)) : "v0", "v1", "memory");
          asm volatile("vle32.v v2, (%0)" :: "r"(out+((t3)+1)*288+(s)) : "v2", "v3", "memory");
          asm volatile("vle32.v v4, (%0)" :: "r"(out+((t3)+2)*288+(s)) : "v4", "v5", "memory");
          asm volatile("vle32.v v6, (%0)" :: "r"(out+((t3)+3)*288+(s)) : "v6", "v7", "memory");
          asm volatile("vle32.v v8, (%0)" :: "r"(out+((t3)+4)*288+(s)) : "v8", "v9", "memory");
          asm volatile("vle32.v v10, (%0)" :: "r"(out+((t3)+5)*288+(s)) : "v10", "v11", "memory");
        }
        for(t4=4 * t2;t4<=((4 * t2) + 3);t4++) {
          for(q=0;q+1<1024;q+=2) {
            asm volatile("vle32.v v16, (%0)\n\tvluxei32.v v12, (%1), v16" :: "r"(offsets+(q+0)*288+(s)), "r"(xp+(t4)*36992) : "v16", "v17", "v12", "v13", "memory");
            asm volatile("vfmacc.vf v0, %0, v12" :: "f"(dy[(((t4)*32+(t3)+0)*1024)+q+0]) : "v0", "v1");
            asm volatile("vle32.v v16, (%0)\n\tvluxei32.v v14, (%1), v16" :: "r"(offsets+(q+1)*288+(s)), "r"(xp+(t4)*36992) : "v16", "v17", "v14", "v15", "memory");
            asm volatile("vfmacc.vf v2, %0, v12" :: "f"(dy[(((t4)*32+(t3)+1)*1024)+q+0]) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v12" :: "f"(dy[(((t4)*32+(t3)+2)*1024)+q+0]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v12" :: "f"(dy[(((t4)*32+(t3)+3)*1024)+q+0]) : "v6", "v7");
            asm volatile("vfmacc.vf v8, %0, v12" :: "f"(dy[(((t4)*32+(t3)+4)*1024)+q+0]) : "v8", "v9");
            asm volatile("vfmacc.vf v10, %0, v12" :: "f"(dy[(((t4)*32+(t3)+5)*1024)+q+0]) : "v10", "v11");
            asm volatile("vfmacc.vf v0, %0, v14" :: "f"(dy[(((t4)*32+(t3)+0)*1024)+q+1]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v14" :: "f"(dy[(((t4)*32+(t3)+1)*1024)+q+1]) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v14" :: "f"(dy[(((t4)*32+(t3)+2)*1024)+q+1]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v14" :: "f"(dy[(((t4)*32+(t3)+3)*1024)+q+1]) : "v6", "v7");
            asm volatile("vfmacc.vf v8, %0, v14" :: "f"(dy[(((t4)*32+(t3)+4)*1024)+q+1]) : "v8", "v9");
            asm volatile("vfmacc.vf v10, %0, v14" :: "f"(dy[(((t4)*32+(t3)+5)*1024)+q+1]) : "v10", "v11");
          }
        }
        asm volatile("vse32.v v0, (%0)" :: "r"(out+((t3)+0)*288+(s)) : "memory");
        asm volatile("vse32.v v2, (%0)" :: "r"(out+((t3)+1)*288+(s)) : "memory");
        asm volatile("vse32.v v4, (%0)" :: "r"(out+((t3)+2)*288+(s)) : "memory");
        asm volatile("vse32.v v6, (%0)" :: "r"(out+((t3)+3)*288+(s)) : "memory");
        asm volatile("vse32.v v8, (%0)" :: "r"(out+((t3)+4)*288+(s)) : "memory");
        asm volatile("vse32.v v10, (%0)" :: "r"(out+((t3)+5)*288+(s)) : "memory");
      }
      t3=(16 * t1)+12;
      {
        s=full_width;
        if((4 * t2)==0) {
          asm volatile("vmv.v.i v0, 0" ::: "v0", "v1");
          asm volatile("vmv.v.i v2, 0" ::: "v2", "v3");
          asm volatile("vmv.v.i v4, 0" ::: "v4", "v5");
          asm volatile("vmv.v.i v6, 0" ::: "v6", "v7");
        } else {
          asm volatile("vle32.v v0, (%0)" :: "r"(out+((t3)+0)*288+(s)) : "v0", "v1", "memory");
          asm volatile("vle32.v v2, (%0)" :: "r"(out+((t3)+1)*288+(s)) : "v2", "v3", "memory");
          asm volatile("vle32.v v4, (%0)" :: "r"(out+((t3)+2)*288+(s)) : "v4", "v5", "memory");
          asm volatile("vle32.v v6, (%0)" :: "r"(out+((t3)+3)*288+(s)) : "v6", "v7", "memory");
        }
        for(t4=4 * t2;t4<=((4 * t2) + 3);t4++) {
          for(q=0;q+1<1024;q+=2) {
            asm volatile("vle32.v v12, (%0)\n\tvluxei32.v v8, (%1), v12" :: "r"(offsets+(q+0)*288+(s)), "r"(xp+(t4)*36992) : "v12", "v13", "v8", "v9", "memory");
            asm volatile("vfmacc.vf v0, %0, v8" :: "f"(dy[(((t4)*32+(t3)+0)*1024)+q+0]) : "v0", "v1");
            asm volatile("vle32.v v12, (%0)\n\tvluxei32.v v10, (%1), v12" :: "r"(offsets+(q+1)*288+(s)), "r"(xp+(t4)*36992) : "v12", "v13", "v10", "v11", "memory");
            asm volatile("vfmacc.vf v2, %0, v8" :: "f"(dy[(((t4)*32+(t3)+1)*1024)+q+0]) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v8" :: "f"(dy[(((t4)*32+(t3)+2)*1024)+q+0]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v8" :: "f"(dy[(((t4)*32+(t3)+3)*1024)+q+0]) : "v6", "v7");
            asm volatile("vfmacc.vf v0, %0, v10" :: "f"(dy[(((t4)*32+(t3)+0)*1024)+q+1]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v10" :: "f"(dy[(((t4)*32+(t3)+1)*1024)+q+1]) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v10" :: "f"(dy[(((t4)*32+(t3)+2)*1024)+q+1]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v10" :: "f"(dy[(((t4)*32+(t3)+3)*1024)+q+1]) : "v6", "v7");
          }
        }
        asm volatile("vse32.v v0, (%0)" :: "r"(out+((t3)+0)*288+(s)) : "memory");
        asm volatile("vse32.v v2, (%0)" :: "r"(out+((t3)+1)*288+(s)) : "memory");
        asm volatile("vse32.v v4, (%0)" :: "r"(out+((t3)+2)*288+(s)) : "memory");
        asm volatile("vse32.v v6, (%0)" :: "r"(out+((t3)+3)*288+(s)) : "memory");
      }
    }
  }
  }
}
