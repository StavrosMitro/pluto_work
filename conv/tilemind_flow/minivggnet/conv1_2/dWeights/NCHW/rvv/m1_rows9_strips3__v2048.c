/* Generated from verified Pluto cache loops; FC1-style gather blocking. */
#include <stddef.h>
#include <stdint.h>
void conv1_2_dweights_v2048_m1_uk9_uvd3_upq2_db_gather(const float *xp,const float *dy,const uint32_t *offsets,float *out) {
  int t1,t2,t3,t4;
  size_t s,q,vl;
  asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"((size_t)64) : "memory");
  size_t full_width=288/vl*vl, element_tail=288-full_width;
  for(t1=0;t1<=(1);t1++) {
    for(t2=0;t2<=(7);t2++) {
      for(t3=16 * t1;t3+8<=((16 * t1) + 15);t3+=9) {
        for(s=0;s+192<=full_width;s+=192) {
          if((4 * t2)==0) {
            asm volatile("vmv.v.i v0, 0" ::: "v0");
            asm volatile("vmv.v.i v1, 0" ::: "v1");
            asm volatile("vmv.v.i v2, 0" ::: "v2");
            asm volatile("vmv.v.i v3, 0" ::: "v3");
            asm volatile("vmv.v.i v4, 0" ::: "v4");
            asm volatile("vmv.v.i v5, 0" ::: "v5");
            asm volatile("vmv.v.i v6, 0" ::: "v6");
            asm volatile("vmv.v.i v7, 0" ::: "v7");
            asm volatile("vmv.v.i v8, 0" ::: "v8");
            asm volatile("vmv.v.i v9, 0" ::: "v9");
            asm volatile("vmv.v.i v10, 0" ::: "v10");
            asm volatile("vmv.v.i v11, 0" ::: "v11");
            asm volatile("vmv.v.i v12, 0" ::: "v12");
            asm volatile("vmv.v.i v13, 0" ::: "v13");
            asm volatile("vmv.v.i v14, 0" ::: "v14");
            asm volatile("vmv.v.i v15, 0" ::: "v15");
            asm volatile("vmv.v.i v16, 0" ::: "v16");
            asm volatile("vmv.v.i v17, 0" ::: "v17");
            asm volatile("vmv.v.i v18, 0" ::: "v18");
            asm volatile("vmv.v.i v19, 0" ::: "v19");
            asm volatile("vmv.v.i v20, 0" ::: "v20");
            asm volatile("vmv.v.i v21, 0" ::: "v21");
            asm volatile("vmv.v.i v22, 0" ::: "v22");
            asm volatile("vmv.v.i v23, 0" ::: "v23");
            asm volatile("vmv.v.i v24, 0" ::: "v24");
            asm volatile("vmv.v.i v25, 0" ::: "v25");
            asm volatile("vmv.v.i v26, 0" ::: "v26");
          } else {
            asm volatile("vle32.v v0, (%0)" :: "r"(out+((t3)+0)*288+(s)) : "v0", "memory");
            asm volatile("vle32.v v1, (%0)" :: "r"(out+((t3)+1)*288+(s)) : "v1", "memory");
            asm volatile("vle32.v v2, (%0)" :: "r"(out+((t3)+2)*288+(s)) : "v2", "memory");
            asm volatile("vle32.v v3, (%0)" :: "r"(out+((t3)+3)*288+(s)) : "v3", "memory");
            asm volatile("vle32.v v4, (%0)" :: "r"(out+((t3)+4)*288+(s)) : "v4", "memory");
            asm volatile("vle32.v v5, (%0)" :: "r"(out+((t3)+5)*288+(s)) : "v5", "memory");
            asm volatile("vle32.v v6, (%0)" :: "r"(out+((t3)+6)*288+(s)) : "v6", "memory");
            asm volatile("vle32.v v7, (%0)" :: "r"(out+((t3)+7)*288+(s)) : "v7", "memory");
            asm volatile("vle32.v v8, (%0)" :: "r"(out+((t3)+8)*288+(s)) : "v8", "memory");
            asm volatile("vle32.v v9, (%0)" :: "r"(out+((t3)+0)*288+((s+64))) : "v9", "memory");
            asm volatile("vle32.v v10, (%0)" :: "r"(out+((t3)+1)*288+((s+64))) : "v10", "memory");
            asm volatile("vle32.v v11, (%0)" :: "r"(out+((t3)+2)*288+((s+64))) : "v11", "memory");
            asm volatile("vle32.v v12, (%0)" :: "r"(out+((t3)+3)*288+((s+64))) : "v12", "memory");
            asm volatile("vle32.v v13, (%0)" :: "r"(out+((t3)+4)*288+((s+64))) : "v13", "memory");
            asm volatile("vle32.v v14, (%0)" :: "r"(out+((t3)+5)*288+((s+64))) : "v14", "memory");
            asm volatile("vle32.v v15, (%0)" :: "r"(out+((t3)+6)*288+((s+64))) : "v15", "memory");
            asm volatile("vle32.v v16, (%0)" :: "r"(out+((t3)+7)*288+((s+64))) : "v16", "memory");
            asm volatile("vle32.v v17, (%0)" :: "r"(out+((t3)+8)*288+((s+64))) : "v17", "memory");
            asm volatile("vle32.v v18, (%0)" :: "r"(out+((t3)+0)*288+((s+128))) : "v18", "memory");
            asm volatile("vle32.v v19, (%0)" :: "r"(out+((t3)+1)*288+((s+128))) : "v19", "memory");
            asm volatile("vle32.v v20, (%0)" :: "r"(out+((t3)+2)*288+((s+128))) : "v20", "memory");
            asm volatile("vle32.v v21, (%0)" :: "r"(out+((t3)+3)*288+((s+128))) : "v21", "memory");
            asm volatile("vle32.v v22, (%0)" :: "r"(out+((t3)+4)*288+((s+128))) : "v22", "memory");
            asm volatile("vle32.v v23, (%0)" :: "r"(out+((t3)+5)*288+((s+128))) : "v23", "memory");
            asm volatile("vle32.v v24, (%0)" :: "r"(out+((t3)+6)*288+((s+128))) : "v24", "memory");
            asm volatile("vle32.v v25, (%0)" :: "r"(out+((t3)+7)*288+((s+128))) : "v25", "memory");
            asm volatile("vle32.v v26, (%0)" :: "r"(out+((t3)+8)*288+((s+128))) : "v26", "memory");
          }
          for(t4=4 * t2;t4<=((4 * t2) + 3);t4++) {
            for(q=0;q+1<1024;q+=2) {
              asm volatile("vle32.v v29, (%0)\n\tvluxei32.v v27, (%1), v29" :: "r"(offsets+(q+0)*288+(s)), "r"(xp+(t4)*36992) : "v29", "v27", "memory");
              asm volatile("vfmacc.vf v0, %0, v27" :: "f"(dy[(((t4)*32+(t3)+0)*1024)+q+0]) : "v0");
              asm volatile("vle32.v v29, (%0)\n\tvluxei32.v v28, (%1), v29" :: "r"(offsets+(q+1)*288+(s)), "r"(xp+(t4)*36992) : "v29", "v28", "memory");
              asm volatile("vfmacc.vf v1, %0, v27" :: "f"(dy[(((t4)*32+(t3)+1)*1024)+q+0]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v27" :: "f"(dy[(((t4)*32+(t3)+2)*1024)+q+0]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v27" :: "f"(dy[(((t4)*32+(t3)+3)*1024)+q+0]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v27" :: "f"(dy[(((t4)*32+(t3)+4)*1024)+q+0]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v27" :: "f"(dy[(((t4)*32+(t3)+5)*1024)+q+0]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v27" :: "f"(dy[(((t4)*32+(t3)+6)*1024)+q+0]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v27" :: "f"(dy[(((t4)*32+(t3)+7)*1024)+q+0]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v27" :: "f"(dy[(((t4)*32+(t3)+8)*1024)+q+0]) : "v8");
              asm volatile("vfmacc.vf v0, %0, v28" :: "f"(dy[(((t4)*32+(t3)+0)*1024)+q+1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v28" :: "f"(dy[(((t4)*32+(t3)+1)*1024)+q+1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v28" :: "f"(dy[(((t4)*32+(t3)+2)*1024)+q+1]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v28" :: "f"(dy[(((t4)*32+(t3)+3)*1024)+q+1]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v28" :: "f"(dy[(((t4)*32+(t3)+4)*1024)+q+1]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v28" :: "f"(dy[(((t4)*32+(t3)+5)*1024)+q+1]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v28" :: "f"(dy[(((t4)*32+(t3)+6)*1024)+q+1]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v28" :: "f"(dy[(((t4)*32+(t3)+7)*1024)+q+1]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v28" :: "f"(dy[(((t4)*32+(t3)+8)*1024)+q+1]) : "v8");
              asm volatile("vle32.v v29, (%0)\n\tvluxei32.v v27, (%1), v29" :: "r"(offsets+(q+0)*288+((s+64))), "r"(xp+(t4)*36992) : "v29", "v27", "memory");
              asm volatile("vfmacc.vf v9, %0, v27" :: "f"(dy[(((t4)*32+(t3)+0)*1024)+q+0]) : "v9");
              asm volatile("vle32.v v29, (%0)\n\tvluxei32.v v28, (%1), v29" :: "r"(offsets+(q+1)*288+((s+64))), "r"(xp+(t4)*36992) : "v29", "v28", "memory");
              asm volatile("vfmacc.vf v10, %0, v27" :: "f"(dy[(((t4)*32+(t3)+1)*1024)+q+0]) : "v10");
              asm volatile("vfmacc.vf v11, %0, v27" :: "f"(dy[(((t4)*32+(t3)+2)*1024)+q+0]) : "v11");
              asm volatile("vfmacc.vf v12, %0, v27" :: "f"(dy[(((t4)*32+(t3)+3)*1024)+q+0]) : "v12");
              asm volatile("vfmacc.vf v13, %0, v27" :: "f"(dy[(((t4)*32+(t3)+4)*1024)+q+0]) : "v13");
              asm volatile("vfmacc.vf v14, %0, v27" :: "f"(dy[(((t4)*32+(t3)+5)*1024)+q+0]) : "v14");
              asm volatile("vfmacc.vf v15, %0, v27" :: "f"(dy[(((t4)*32+(t3)+6)*1024)+q+0]) : "v15");
              asm volatile("vfmacc.vf v16, %0, v27" :: "f"(dy[(((t4)*32+(t3)+7)*1024)+q+0]) : "v16");
              asm volatile("vfmacc.vf v17, %0, v27" :: "f"(dy[(((t4)*32+(t3)+8)*1024)+q+0]) : "v17");
              asm volatile("vfmacc.vf v9, %0, v28" :: "f"(dy[(((t4)*32+(t3)+0)*1024)+q+1]) : "v9");
              asm volatile("vfmacc.vf v10, %0, v28" :: "f"(dy[(((t4)*32+(t3)+1)*1024)+q+1]) : "v10");
              asm volatile("vfmacc.vf v11, %0, v28" :: "f"(dy[(((t4)*32+(t3)+2)*1024)+q+1]) : "v11");
              asm volatile("vfmacc.vf v12, %0, v28" :: "f"(dy[(((t4)*32+(t3)+3)*1024)+q+1]) : "v12");
              asm volatile("vfmacc.vf v13, %0, v28" :: "f"(dy[(((t4)*32+(t3)+4)*1024)+q+1]) : "v13");
              asm volatile("vfmacc.vf v14, %0, v28" :: "f"(dy[(((t4)*32+(t3)+5)*1024)+q+1]) : "v14");
              asm volatile("vfmacc.vf v15, %0, v28" :: "f"(dy[(((t4)*32+(t3)+6)*1024)+q+1]) : "v15");
              asm volatile("vfmacc.vf v16, %0, v28" :: "f"(dy[(((t4)*32+(t3)+7)*1024)+q+1]) : "v16");
              asm volatile("vfmacc.vf v17, %0, v28" :: "f"(dy[(((t4)*32+(t3)+8)*1024)+q+1]) : "v17");
              asm volatile("vle32.v v29, (%0)\n\tvluxei32.v v27, (%1), v29" :: "r"(offsets+(q+0)*288+((s+128))), "r"(xp+(t4)*36992) : "v29", "v27", "memory");
              asm volatile("vfmacc.vf v18, %0, v27" :: "f"(dy[(((t4)*32+(t3)+0)*1024)+q+0]) : "v18");
              asm volatile("vle32.v v29, (%0)\n\tvluxei32.v v28, (%1), v29" :: "r"(offsets+(q+1)*288+((s+128))), "r"(xp+(t4)*36992) : "v29", "v28", "memory");
              asm volatile("vfmacc.vf v19, %0, v27" :: "f"(dy[(((t4)*32+(t3)+1)*1024)+q+0]) : "v19");
              asm volatile("vfmacc.vf v20, %0, v27" :: "f"(dy[(((t4)*32+(t3)+2)*1024)+q+0]) : "v20");
              asm volatile("vfmacc.vf v21, %0, v27" :: "f"(dy[(((t4)*32+(t3)+3)*1024)+q+0]) : "v21");
              asm volatile("vfmacc.vf v22, %0, v27" :: "f"(dy[(((t4)*32+(t3)+4)*1024)+q+0]) : "v22");
              asm volatile("vfmacc.vf v23, %0, v27" :: "f"(dy[(((t4)*32+(t3)+5)*1024)+q+0]) : "v23");
              asm volatile("vfmacc.vf v24, %0, v27" :: "f"(dy[(((t4)*32+(t3)+6)*1024)+q+0]) : "v24");
              asm volatile("vfmacc.vf v25, %0, v27" :: "f"(dy[(((t4)*32+(t3)+7)*1024)+q+0]) : "v25");
              asm volatile("vfmacc.vf v26, %0, v27" :: "f"(dy[(((t4)*32+(t3)+8)*1024)+q+0]) : "v26");
              asm volatile("vfmacc.vf v18, %0, v28" :: "f"(dy[(((t4)*32+(t3)+0)*1024)+q+1]) : "v18");
              asm volatile("vfmacc.vf v19, %0, v28" :: "f"(dy[(((t4)*32+(t3)+1)*1024)+q+1]) : "v19");
              asm volatile("vfmacc.vf v20, %0, v28" :: "f"(dy[(((t4)*32+(t3)+2)*1024)+q+1]) : "v20");
              asm volatile("vfmacc.vf v21, %0, v28" :: "f"(dy[(((t4)*32+(t3)+3)*1024)+q+1]) : "v21");
              asm volatile("vfmacc.vf v22, %0, v28" :: "f"(dy[(((t4)*32+(t3)+4)*1024)+q+1]) : "v22");
              asm volatile("vfmacc.vf v23, %0, v28" :: "f"(dy[(((t4)*32+(t3)+5)*1024)+q+1]) : "v23");
              asm volatile("vfmacc.vf v24, %0, v28" :: "f"(dy[(((t4)*32+(t3)+6)*1024)+q+1]) : "v24");
              asm volatile("vfmacc.vf v25, %0, v28" :: "f"(dy[(((t4)*32+(t3)+7)*1024)+q+1]) : "v25");
              asm volatile("vfmacc.vf v26, %0, v28" :: "f"(dy[(((t4)*32+(t3)+8)*1024)+q+1]) : "v26");
            }
          }
          asm volatile("vse32.v v0, (%0)" :: "r"(out+((t3)+0)*288+(s)) : "memory");
          asm volatile("vse32.v v1, (%0)" :: "r"(out+((t3)+1)*288+(s)) : "memory");
          asm volatile("vse32.v v2, (%0)" :: "r"(out+((t3)+2)*288+(s)) : "memory");
          asm volatile("vse32.v v3, (%0)" :: "r"(out+((t3)+3)*288+(s)) : "memory");
          asm volatile("vse32.v v4, (%0)" :: "r"(out+((t3)+4)*288+(s)) : "memory");
          asm volatile("vse32.v v5, (%0)" :: "r"(out+((t3)+5)*288+(s)) : "memory");
          asm volatile("vse32.v v6, (%0)" :: "r"(out+((t3)+6)*288+(s)) : "memory");
          asm volatile("vse32.v v7, (%0)" :: "r"(out+((t3)+7)*288+(s)) : "memory");
          asm volatile("vse32.v v8, (%0)" :: "r"(out+((t3)+8)*288+(s)) : "memory");
          asm volatile("vse32.v v9, (%0)" :: "r"(out+((t3)+0)*288+((s+64))) : "memory");
          asm volatile("vse32.v v10, (%0)" :: "r"(out+((t3)+1)*288+((s+64))) : "memory");
          asm volatile("vse32.v v11, (%0)" :: "r"(out+((t3)+2)*288+((s+64))) : "memory");
          asm volatile("vse32.v v12, (%0)" :: "r"(out+((t3)+3)*288+((s+64))) : "memory");
          asm volatile("vse32.v v13, (%0)" :: "r"(out+((t3)+4)*288+((s+64))) : "memory");
          asm volatile("vse32.v v14, (%0)" :: "r"(out+((t3)+5)*288+((s+64))) : "memory");
          asm volatile("vse32.v v15, (%0)" :: "r"(out+((t3)+6)*288+((s+64))) : "memory");
          asm volatile("vse32.v v16, (%0)" :: "r"(out+((t3)+7)*288+((s+64))) : "memory");
          asm volatile("vse32.v v17, (%0)" :: "r"(out+((t3)+8)*288+((s+64))) : "memory");
          asm volatile("vse32.v v18, (%0)" :: "r"(out+((t3)+0)*288+((s+128))) : "memory");
          asm volatile("vse32.v v19, (%0)" :: "r"(out+((t3)+1)*288+((s+128))) : "memory");
          asm volatile("vse32.v v20, (%0)" :: "r"(out+((t3)+2)*288+((s+128))) : "memory");
          asm volatile("vse32.v v21, (%0)" :: "r"(out+((t3)+3)*288+((s+128))) : "memory");
          asm volatile("vse32.v v22, (%0)" :: "r"(out+((t3)+4)*288+((s+128))) : "memory");
          asm volatile("vse32.v v23, (%0)" :: "r"(out+((t3)+5)*288+((s+128))) : "memory");
          asm volatile("vse32.v v24, (%0)" :: "r"(out+((t3)+6)*288+((s+128))) : "memory");
          asm volatile("vse32.v v25, (%0)" :: "r"(out+((t3)+7)*288+((s+128))) : "memory");
          asm volatile("vse32.v v26, (%0)" :: "r"(out+((t3)+8)*288+((s+128))) : "memory");
        }
        s=192;
        if((4 * t2)==0) {
          asm volatile("vmv.v.i v0, 0" ::: "v0");
          asm volatile("vmv.v.i v1, 0" ::: "v1");
          asm volatile("vmv.v.i v2, 0" ::: "v2");
          asm volatile("vmv.v.i v3, 0" ::: "v3");
          asm volatile("vmv.v.i v4, 0" ::: "v4");
          asm volatile("vmv.v.i v5, 0" ::: "v5");
          asm volatile("vmv.v.i v6, 0" ::: "v6");
          asm volatile("vmv.v.i v7, 0" ::: "v7");
          asm volatile("vmv.v.i v8, 0" ::: "v8");
        } else {
          asm volatile("vle32.v v0, (%0)" :: "r"(out+((t3)+0)*288+(s)) : "v0", "memory");
          asm volatile("vle32.v v1, (%0)" :: "r"(out+((t3)+1)*288+(s)) : "v1", "memory");
          asm volatile("vle32.v v2, (%0)" :: "r"(out+((t3)+2)*288+(s)) : "v2", "memory");
          asm volatile("vle32.v v3, (%0)" :: "r"(out+((t3)+3)*288+(s)) : "v3", "memory");
          asm volatile("vle32.v v4, (%0)" :: "r"(out+((t3)+4)*288+(s)) : "v4", "memory");
          asm volatile("vle32.v v5, (%0)" :: "r"(out+((t3)+5)*288+(s)) : "v5", "memory");
          asm volatile("vle32.v v6, (%0)" :: "r"(out+((t3)+6)*288+(s)) : "v6", "memory");
          asm volatile("vle32.v v7, (%0)" :: "r"(out+((t3)+7)*288+(s)) : "v7", "memory");
          asm volatile("vle32.v v8, (%0)" :: "r"(out+((t3)+8)*288+(s)) : "v8", "memory");
        }
        for(t4=4 * t2;t4<=((4 * t2) + 3);t4++) {
          for(q=0;q+1<1024;q+=2) {
            asm volatile("vle32.v v11, (%0)\n\tvluxei32.v v9, (%1), v11" :: "r"(offsets+(q+0)*288+(s)), "r"(xp+(t4)*36992) : "v11", "v9", "memory");
            asm volatile("vfmacc.vf v0, %0, v9" :: "f"(dy[(((t4)*32+(t3)+0)*1024)+q+0]) : "v0");
            asm volatile("vle32.v v11, (%0)\n\tvluxei32.v v10, (%1), v11" :: "r"(offsets+(q+1)*288+(s)), "r"(xp+(t4)*36992) : "v11", "v10", "memory");
            asm volatile("vfmacc.vf v1, %0, v9" :: "f"(dy[(((t4)*32+(t3)+1)*1024)+q+0]) : "v1");
            asm volatile("vfmacc.vf v2, %0, v9" :: "f"(dy[(((t4)*32+(t3)+2)*1024)+q+0]) : "v2");
            asm volatile("vfmacc.vf v3, %0, v9" :: "f"(dy[(((t4)*32+(t3)+3)*1024)+q+0]) : "v3");
            asm volatile("vfmacc.vf v4, %0, v9" :: "f"(dy[(((t4)*32+(t3)+4)*1024)+q+0]) : "v4");
            asm volatile("vfmacc.vf v5, %0, v9" :: "f"(dy[(((t4)*32+(t3)+5)*1024)+q+0]) : "v5");
            asm volatile("vfmacc.vf v6, %0, v9" :: "f"(dy[(((t4)*32+(t3)+6)*1024)+q+0]) : "v6");
            asm volatile("vfmacc.vf v7, %0, v9" :: "f"(dy[(((t4)*32+(t3)+7)*1024)+q+0]) : "v7");
            asm volatile("vfmacc.vf v8, %0, v9" :: "f"(dy[(((t4)*32+(t3)+8)*1024)+q+0]) : "v8");
            asm volatile("vfmacc.vf v0, %0, v10" :: "f"(dy[(((t4)*32+(t3)+0)*1024)+q+1]) : "v0");
            asm volatile("vfmacc.vf v1, %0, v10" :: "f"(dy[(((t4)*32+(t3)+1)*1024)+q+1]) : "v1");
            asm volatile("vfmacc.vf v2, %0, v10" :: "f"(dy[(((t4)*32+(t3)+2)*1024)+q+1]) : "v2");
            asm volatile("vfmacc.vf v3, %0, v10" :: "f"(dy[(((t4)*32+(t3)+3)*1024)+q+1]) : "v3");
            asm volatile("vfmacc.vf v4, %0, v10" :: "f"(dy[(((t4)*32+(t3)+4)*1024)+q+1]) : "v4");
            asm volatile("vfmacc.vf v5, %0, v10" :: "f"(dy[(((t4)*32+(t3)+5)*1024)+q+1]) : "v5");
            asm volatile("vfmacc.vf v6, %0, v10" :: "f"(dy[(((t4)*32+(t3)+6)*1024)+q+1]) : "v6");
            asm volatile("vfmacc.vf v7, %0, v10" :: "f"(dy[(((t4)*32+(t3)+7)*1024)+q+1]) : "v7");
            asm volatile("vfmacc.vf v8, %0, v10" :: "f"(dy[(((t4)*32+(t3)+8)*1024)+q+1]) : "v8");
          }
        }
        asm volatile("vse32.v v0, (%0)" :: "r"(out+((t3)+0)*288+(s)) : "memory");
        asm volatile("vse32.v v1, (%0)" :: "r"(out+((t3)+1)*288+(s)) : "memory");
        asm volatile("vse32.v v2, (%0)" :: "r"(out+((t3)+2)*288+(s)) : "memory");
        asm volatile("vse32.v v3, (%0)" :: "r"(out+((t3)+3)*288+(s)) : "memory");
        asm volatile("vse32.v v4, (%0)" :: "r"(out+((t3)+4)*288+(s)) : "memory");
        asm volatile("vse32.v v5, (%0)" :: "r"(out+((t3)+5)*288+(s)) : "memory");
        asm volatile("vse32.v v6, (%0)" :: "r"(out+((t3)+6)*288+(s)) : "memory");
        asm volatile("vse32.v v7, (%0)" :: "r"(out+((t3)+7)*288+(s)) : "memory");
        asm volatile("vse32.v v8, (%0)" :: "r"(out+((t3)+8)*288+(s)) : "memory");
      }
      t3=(16 * t1)+9;
      {
        for(s=0;s+192<=full_width;s+=192) {
          if((4 * t2)==0) {
            asm volatile("vmv.v.i v0, 0" ::: "v0");
            asm volatile("vmv.v.i v1, 0" ::: "v1");
            asm volatile("vmv.v.i v2, 0" ::: "v2");
            asm volatile("vmv.v.i v3, 0" ::: "v3");
            asm volatile("vmv.v.i v4, 0" ::: "v4");
            asm volatile("vmv.v.i v5, 0" ::: "v5");
            asm volatile("vmv.v.i v6, 0" ::: "v6");
            asm volatile("vmv.v.i v7, 0" ::: "v7");
            asm volatile("vmv.v.i v8, 0" ::: "v8");
            asm volatile("vmv.v.i v9, 0" ::: "v9");
            asm volatile("vmv.v.i v10, 0" ::: "v10");
            asm volatile("vmv.v.i v11, 0" ::: "v11");
            asm volatile("vmv.v.i v12, 0" ::: "v12");
            asm volatile("vmv.v.i v13, 0" ::: "v13");
            asm volatile("vmv.v.i v14, 0" ::: "v14");
            asm volatile("vmv.v.i v15, 0" ::: "v15");
            asm volatile("vmv.v.i v16, 0" ::: "v16");
            asm volatile("vmv.v.i v17, 0" ::: "v17");
            asm volatile("vmv.v.i v18, 0" ::: "v18");
            asm volatile("vmv.v.i v19, 0" ::: "v19");
            asm volatile("vmv.v.i v20, 0" ::: "v20");
          } else {
            asm volatile("vle32.v v0, (%0)" :: "r"(out+((t3)+0)*288+(s)) : "v0", "memory");
            asm volatile("vle32.v v1, (%0)" :: "r"(out+((t3)+1)*288+(s)) : "v1", "memory");
            asm volatile("vle32.v v2, (%0)" :: "r"(out+((t3)+2)*288+(s)) : "v2", "memory");
            asm volatile("vle32.v v3, (%0)" :: "r"(out+((t3)+3)*288+(s)) : "v3", "memory");
            asm volatile("vle32.v v4, (%0)" :: "r"(out+((t3)+4)*288+(s)) : "v4", "memory");
            asm volatile("vle32.v v5, (%0)" :: "r"(out+((t3)+5)*288+(s)) : "v5", "memory");
            asm volatile("vle32.v v6, (%0)" :: "r"(out+((t3)+6)*288+(s)) : "v6", "memory");
            asm volatile("vle32.v v7, (%0)" :: "r"(out+((t3)+0)*288+((s+64))) : "v7", "memory");
            asm volatile("vle32.v v8, (%0)" :: "r"(out+((t3)+1)*288+((s+64))) : "v8", "memory");
            asm volatile("vle32.v v9, (%0)" :: "r"(out+((t3)+2)*288+((s+64))) : "v9", "memory");
            asm volatile("vle32.v v10, (%0)" :: "r"(out+((t3)+3)*288+((s+64))) : "v10", "memory");
            asm volatile("vle32.v v11, (%0)" :: "r"(out+((t3)+4)*288+((s+64))) : "v11", "memory");
            asm volatile("vle32.v v12, (%0)" :: "r"(out+((t3)+5)*288+((s+64))) : "v12", "memory");
            asm volatile("vle32.v v13, (%0)" :: "r"(out+((t3)+6)*288+((s+64))) : "v13", "memory");
            asm volatile("vle32.v v14, (%0)" :: "r"(out+((t3)+0)*288+((s+128))) : "v14", "memory");
            asm volatile("vle32.v v15, (%0)" :: "r"(out+((t3)+1)*288+((s+128))) : "v15", "memory");
            asm volatile("vle32.v v16, (%0)" :: "r"(out+((t3)+2)*288+((s+128))) : "v16", "memory");
            asm volatile("vle32.v v17, (%0)" :: "r"(out+((t3)+3)*288+((s+128))) : "v17", "memory");
            asm volatile("vle32.v v18, (%0)" :: "r"(out+((t3)+4)*288+((s+128))) : "v18", "memory");
            asm volatile("vle32.v v19, (%0)" :: "r"(out+((t3)+5)*288+((s+128))) : "v19", "memory");
            asm volatile("vle32.v v20, (%0)" :: "r"(out+((t3)+6)*288+((s+128))) : "v20", "memory");
          }
          for(t4=4 * t2;t4<=((4 * t2) + 3);t4++) {
            for(q=0;q+1<1024;q+=2) {
              asm volatile("vle32.v v23, (%0)\n\tvluxei32.v v21, (%1), v23" :: "r"(offsets+(q+0)*288+(s)), "r"(xp+(t4)*36992) : "v23", "v21", "memory");
              asm volatile("vfmacc.vf v0, %0, v21" :: "f"(dy[(((t4)*32+(t3)+0)*1024)+q+0]) : "v0");
              asm volatile("vle32.v v23, (%0)\n\tvluxei32.v v22, (%1), v23" :: "r"(offsets+(q+1)*288+(s)), "r"(xp+(t4)*36992) : "v23", "v22", "memory");
              asm volatile("vfmacc.vf v1, %0, v21" :: "f"(dy[(((t4)*32+(t3)+1)*1024)+q+0]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v21" :: "f"(dy[(((t4)*32+(t3)+2)*1024)+q+0]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v21" :: "f"(dy[(((t4)*32+(t3)+3)*1024)+q+0]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v21" :: "f"(dy[(((t4)*32+(t3)+4)*1024)+q+0]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v21" :: "f"(dy[(((t4)*32+(t3)+5)*1024)+q+0]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v21" :: "f"(dy[(((t4)*32+(t3)+6)*1024)+q+0]) : "v6");
              asm volatile("vfmacc.vf v0, %0, v22" :: "f"(dy[(((t4)*32+(t3)+0)*1024)+q+1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v22" :: "f"(dy[(((t4)*32+(t3)+1)*1024)+q+1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v22" :: "f"(dy[(((t4)*32+(t3)+2)*1024)+q+1]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v22" :: "f"(dy[(((t4)*32+(t3)+3)*1024)+q+1]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v22" :: "f"(dy[(((t4)*32+(t3)+4)*1024)+q+1]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v22" :: "f"(dy[(((t4)*32+(t3)+5)*1024)+q+1]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v22" :: "f"(dy[(((t4)*32+(t3)+6)*1024)+q+1]) : "v6");
              asm volatile("vle32.v v23, (%0)\n\tvluxei32.v v21, (%1), v23" :: "r"(offsets+(q+0)*288+((s+64))), "r"(xp+(t4)*36992) : "v23", "v21", "memory");
              asm volatile("vfmacc.vf v7, %0, v21" :: "f"(dy[(((t4)*32+(t3)+0)*1024)+q+0]) : "v7");
              asm volatile("vle32.v v23, (%0)\n\tvluxei32.v v22, (%1), v23" :: "r"(offsets+(q+1)*288+((s+64))), "r"(xp+(t4)*36992) : "v23", "v22", "memory");
              asm volatile("vfmacc.vf v8, %0, v21" :: "f"(dy[(((t4)*32+(t3)+1)*1024)+q+0]) : "v8");
              asm volatile("vfmacc.vf v9, %0, v21" :: "f"(dy[(((t4)*32+(t3)+2)*1024)+q+0]) : "v9");
              asm volatile("vfmacc.vf v10, %0, v21" :: "f"(dy[(((t4)*32+(t3)+3)*1024)+q+0]) : "v10");
              asm volatile("vfmacc.vf v11, %0, v21" :: "f"(dy[(((t4)*32+(t3)+4)*1024)+q+0]) : "v11");
              asm volatile("vfmacc.vf v12, %0, v21" :: "f"(dy[(((t4)*32+(t3)+5)*1024)+q+0]) : "v12");
              asm volatile("vfmacc.vf v13, %0, v21" :: "f"(dy[(((t4)*32+(t3)+6)*1024)+q+0]) : "v13");
              asm volatile("vfmacc.vf v7, %0, v22" :: "f"(dy[(((t4)*32+(t3)+0)*1024)+q+1]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v22" :: "f"(dy[(((t4)*32+(t3)+1)*1024)+q+1]) : "v8");
              asm volatile("vfmacc.vf v9, %0, v22" :: "f"(dy[(((t4)*32+(t3)+2)*1024)+q+1]) : "v9");
              asm volatile("vfmacc.vf v10, %0, v22" :: "f"(dy[(((t4)*32+(t3)+3)*1024)+q+1]) : "v10");
              asm volatile("vfmacc.vf v11, %0, v22" :: "f"(dy[(((t4)*32+(t3)+4)*1024)+q+1]) : "v11");
              asm volatile("vfmacc.vf v12, %0, v22" :: "f"(dy[(((t4)*32+(t3)+5)*1024)+q+1]) : "v12");
              asm volatile("vfmacc.vf v13, %0, v22" :: "f"(dy[(((t4)*32+(t3)+6)*1024)+q+1]) : "v13");
              asm volatile("vle32.v v23, (%0)\n\tvluxei32.v v21, (%1), v23" :: "r"(offsets+(q+0)*288+((s+128))), "r"(xp+(t4)*36992) : "v23", "v21", "memory");
              asm volatile("vfmacc.vf v14, %0, v21" :: "f"(dy[(((t4)*32+(t3)+0)*1024)+q+0]) : "v14");
              asm volatile("vle32.v v23, (%0)\n\tvluxei32.v v22, (%1), v23" :: "r"(offsets+(q+1)*288+((s+128))), "r"(xp+(t4)*36992) : "v23", "v22", "memory");
              asm volatile("vfmacc.vf v15, %0, v21" :: "f"(dy[(((t4)*32+(t3)+1)*1024)+q+0]) : "v15");
              asm volatile("vfmacc.vf v16, %0, v21" :: "f"(dy[(((t4)*32+(t3)+2)*1024)+q+0]) : "v16");
              asm volatile("vfmacc.vf v17, %0, v21" :: "f"(dy[(((t4)*32+(t3)+3)*1024)+q+0]) : "v17");
              asm volatile("vfmacc.vf v18, %0, v21" :: "f"(dy[(((t4)*32+(t3)+4)*1024)+q+0]) : "v18");
              asm volatile("vfmacc.vf v19, %0, v21" :: "f"(dy[(((t4)*32+(t3)+5)*1024)+q+0]) : "v19");
              asm volatile("vfmacc.vf v20, %0, v21" :: "f"(dy[(((t4)*32+(t3)+6)*1024)+q+0]) : "v20");
              asm volatile("vfmacc.vf v14, %0, v22" :: "f"(dy[(((t4)*32+(t3)+0)*1024)+q+1]) : "v14");
              asm volatile("vfmacc.vf v15, %0, v22" :: "f"(dy[(((t4)*32+(t3)+1)*1024)+q+1]) : "v15");
              asm volatile("vfmacc.vf v16, %0, v22" :: "f"(dy[(((t4)*32+(t3)+2)*1024)+q+1]) : "v16");
              asm volatile("vfmacc.vf v17, %0, v22" :: "f"(dy[(((t4)*32+(t3)+3)*1024)+q+1]) : "v17");
              asm volatile("vfmacc.vf v18, %0, v22" :: "f"(dy[(((t4)*32+(t3)+4)*1024)+q+1]) : "v18");
              asm volatile("vfmacc.vf v19, %0, v22" :: "f"(dy[(((t4)*32+(t3)+5)*1024)+q+1]) : "v19");
              asm volatile("vfmacc.vf v20, %0, v22" :: "f"(dy[(((t4)*32+(t3)+6)*1024)+q+1]) : "v20");
            }
          }
          asm volatile("vse32.v v0, (%0)" :: "r"(out+((t3)+0)*288+(s)) : "memory");
          asm volatile("vse32.v v1, (%0)" :: "r"(out+((t3)+1)*288+(s)) : "memory");
          asm volatile("vse32.v v2, (%0)" :: "r"(out+((t3)+2)*288+(s)) : "memory");
          asm volatile("vse32.v v3, (%0)" :: "r"(out+((t3)+3)*288+(s)) : "memory");
          asm volatile("vse32.v v4, (%0)" :: "r"(out+((t3)+4)*288+(s)) : "memory");
          asm volatile("vse32.v v5, (%0)" :: "r"(out+((t3)+5)*288+(s)) : "memory");
          asm volatile("vse32.v v6, (%0)" :: "r"(out+((t3)+6)*288+(s)) : "memory");
          asm volatile("vse32.v v7, (%0)" :: "r"(out+((t3)+0)*288+((s+64))) : "memory");
          asm volatile("vse32.v v8, (%0)" :: "r"(out+((t3)+1)*288+((s+64))) : "memory");
          asm volatile("vse32.v v9, (%0)" :: "r"(out+((t3)+2)*288+((s+64))) : "memory");
          asm volatile("vse32.v v10, (%0)" :: "r"(out+((t3)+3)*288+((s+64))) : "memory");
          asm volatile("vse32.v v11, (%0)" :: "r"(out+((t3)+4)*288+((s+64))) : "memory");
          asm volatile("vse32.v v12, (%0)" :: "r"(out+((t3)+5)*288+((s+64))) : "memory");
          asm volatile("vse32.v v13, (%0)" :: "r"(out+((t3)+6)*288+((s+64))) : "memory");
          asm volatile("vse32.v v14, (%0)" :: "r"(out+((t3)+0)*288+((s+128))) : "memory");
          asm volatile("vse32.v v15, (%0)" :: "r"(out+((t3)+1)*288+((s+128))) : "memory");
          asm volatile("vse32.v v16, (%0)" :: "r"(out+((t3)+2)*288+((s+128))) : "memory");
          asm volatile("vse32.v v17, (%0)" :: "r"(out+((t3)+3)*288+((s+128))) : "memory");
          asm volatile("vse32.v v18, (%0)" :: "r"(out+((t3)+4)*288+((s+128))) : "memory");
          asm volatile("vse32.v v19, (%0)" :: "r"(out+((t3)+5)*288+((s+128))) : "memory");
          asm volatile("vse32.v v20, (%0)" :: "r"(out+((t3)+6)*288+((s+128))) : "memory");
        }
        s=192;
        if((4 * t2)==0) {
          asm volatile("vmv.v.i v0, 0" ::: "v0");
          asm volatile("vmv.v.i v1, 0" ::: "v1");
          asm volatile("vmv.v.i v2, 0" ::: "v2");
          asm volatile("vmv.v.i v3, 0" ::: "v3");
          asm volatile("vmv.v.i v4, 0" ::: "v4");
          asm volatile("vmv.v.i v5, 0" ::: "v5");
          asm volatile("vmv.v.i v6, 0" ::: "v6");
        } else {
          asm volatile("vle32.v v0, (%0)" :: "r"(out+((t3)+0)*288+(s)) : "v0", "memory");
          asm volatile("vle32.v v1, (%0)" :: "r"(out+((t3)+1)*288+(s)) : "v1", "memory");
          asm volatile("vle32.v v2, (%0)" :: "r"(out+((t3)+2)*288+(s)) : "v2", "memory");
          asm volatile("vle32.v v3, (%0)" :: "r"(out+((t3)+3)*288+(s)) : "v3", "memory");
          asm volatile("vle32.v v4, (%0)" :: "r"(out+((t3)+4)*288+(s)) : "v4", "memory");
          asm volatile("vle32.v v5, (%0)" :: "r"(out+((t3)+5)*288+(s)) : "v5", "memory");
          asm volatile("vle32.v v6, (%0)" :: "r"(out+((t3)+6)*288+(s)) : "v6", "memory");
        }
        for(t4=4 * t2;t4<=((4 * t2) + 3);t4++) {
          for(q=0;q+1<1024;q+=2) {
            asm volatile("vle32.v v9, (%0)\n\tvluxei32.v v7, (%1), v9" :: "r"(offsets+(q+0)*288+(s)), "r"(xp+(t4)*36992) : "v9", "v7", "memory");
            asm volatile("vfmacc.vf v0, %0, v7" :: "f"(dy[(((t4)*32+(t3)+0)*1024)+q+0]) : "v0");
            asm volatile("vle32.v v9, (%0)\n\tvluxei32.v v8, (%1), v9" :: "r"(offsets+(q+1)*288+(s)), "r"(xp+(t4)*36992) : "v9", "v8", "memory");
            asm volatile("vfmacc.vf v1, %0, v7" :: "f"(dy[(((t4)*32+(t3)+1)*1024)+q+0]) : "v1");
            asm volatile("vfmacc.vf v2, %0, v7" :: "f"(dy[(((t4)*32+(t3)+2)*1024)+q+0]) : "v2");
            asm volatile("vfmacc.vf v3, %0, v7" :: "f"(dy[(((t4)*32+(t3)+3)*1024)+q+0]) : "v3");
            asm volatile("vfmacc.vf v4, %0, v7" :: "f"(dy[(((t4)*32+(t3)+4)*1024)+q+0]) : "v4");
            asm volatile("vfmacc.vf v5, %0, v7" :: "f"(dy[(((t4)*32+(t3)+5)*1024)+q+0]) : "v5");
            asm volatile("vfmacc.vf v6, %0, v7" :: "f"(dy[(((t4)*32+(t3)+6)*1024)+q+0]) : "v6");
            asm volatile("vfmacc.vf v0, %0, v8" :: "f"(dy[(((t4)*32+(t3)+0)*1024)+q+1]) : "v0");
            asm volatile("vfmacc.vf v1, %0, v8" :: "f"(dy[(((t4)*32+(t3)+1)*1024)+q+1]) : "v1");
            asm volatile("vfmacc.vf v2, %0, v8" :: "f"(dy[(((t4)*32+(t3)+2)*1024)+q+1]) : "v2");
            asm volatile("vfmacc.vf v3, %0, v8" :: "f"(dy[(((t4)*32+(t3)+3)*1024)+q+1]) : "v3");
            asm volatile("vfmacc.vf v4, %0, v8" :: "f"(dy[(((t4)*32+(t3)+4)*1024)+q+1]) : "v4");
            asm volatile("vfmacc.vf v5, %0, v8" :: "f"(dy[(((t4)*32+(t3)+5)*1024)+q+1]) : "v5");
            asm volatile("vfmacc.vf v6, %0, v8" :: "f"(dy[(((t4)*32+(t3)+6)*1024)+q+1]) : "v6");
          }
        }
        asm volatile("vse32.v v0, (%0)" :: "r"(out+((t3)+0)*288+(s)) : "memory");
        asm volatile("vse32.v v1, (%0)" :: "r"(out+((t3)+1)*288+(s)) : "memory");
        asm volatile("vse32.v v2, (%0)" :: "r"(out+((t3)+2)*288+(s)) : "memory");
        asm volatile("vse32.v v3, (%0)" :: "r"(out+((t3)+3)*288+(s)) : "memory");
        asm volatile("vse32.v v4, (%0)" :: "r"(out+((t3)+4)*288+(s)) : "memory");
        asm volatile("vse32.v v5, (%0)" :: "r"(out+((t3)+5)*288+(s)) : "memory");
        asm volatile("vse32.v v6, (%0)" :: "r"(out+((t3)+6)*288+(s)) : "memory");
      }
    }
  }
  if(element_tail) {
    asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(element_tail) : "memory");
  for(t1=0;t1<=(1);t1++) {
    for(t2=0;t2<=(7);t2++) {
      for(t3=16 * t1;t3+8<=((16 * t1) + 15);t3+=9) {
        s=full_width;
        if((4 * t2)==0) {
          asm volatile("vmv.v.i v0, 0" ::: "v0");
          asm volatile("vmv.v.i v1, 0" ::: "v1");
          asm volatile("vmv.v.i v2, 0" ::: "v2");
          asm volatile("vmv.v.i v3, 0" ::: "v3");
          asm volatile("vmv.v.i v4, 0" ::: "v4");
          asm volatile("vmv.v.i v5, 0" ::: "v5");
          asm volatile("vmv.v.i v6, 0" ::: "v6");
          asm volatile("vmv.v.i v7, 0" ::: "v7");
          asm volatile("vmv.v.i v8, 0" ::: "v8");
        } else {
          asm volatile("vle32.v v0, (%0)" :: "r"(out+((t3)+0)*288+(s)) : "v0", "memory");
          asm volatile("vle32.v v1, (%0)" :: "r"(out+((t3)+1)*288+(s)) : "v1", "memory");
          asm volatile("vle32.v v2, (%0)" :: "r"(out+((t3)+2)*288+(s)) : "v2", "memory");
          asm volatile("vle32.v v3, (%0)" :: "r"(out+((t3)+3)*288+(s)) : "v3", "memory");
          asm volatile("vle32.v v4, (%0)" :: "r"(out+((t3)+4)*288+(s)) : "v4", "memory");
          asm volatile("vle32.v v5, (%0)" :: "r"(out+((t3)+5)*288+(s)) : "v5", "memory");
          asm volatile("vle32.v v6, (%0)" :: "r"(out+((t3)+6)*288+(s)) : "v6", "memory");
          asm volatile("vle32.v v7, (%0)" :: "r"(out+((t3)+7)*288+(s)) : "v7", "memory");
          asm volatile("vle32.v v8, (%0)" :: "r"(out+((t3)+8)*288+(s)) : "v8", "memory");
        }
        for(t4=4 * t2;t4<=((4 * t2) + 3);t4++) {
          for(q=0;q+1<1024;q+=2) {
            asm volatile("vle32.v v11, (%0)\n\tvluxei32.v v9, (%1), v11" :: "r"(offsets+(q+0)*288+(s)), "r"(xp+(t4)*36992) : "v11", "v9", "memory");
            asm volatile("vfmacc.vf v0, %0, v9" :: "f"(dy[(((t4)*32+(t3)+0)*1024)+q+0]) : "v0");
            asm volatile("vle32.v v11, (%0)\n\tvluxei32.v v10, (%1), v11" :: "r"(offsets+(q+1)*288+(s)), "r"(xp+(t4)*36992) : "v11", "v10", "memory");
            asm volatile("vfmacc.vf v1, %0, v9" :: "f"(dy[(((t4)*32+(t3)+1)*1024)+q+0]) : "v1");
            asm volatile("vfmacc.vf v2, %0, v9" :: "f"(dy[(((t4)*32+(t3)+2)*1024)+q+0]) : "v2");
            asm volatile("vfmacc.vf v3, %0, v9" :: "f"(dy[(((t4)*32+(t3)+3)*1024)+q+0]) : "v3");
            asm volatile("vfmacc.vf v4, %0, v9" :: "f"(dy[(((t4)*32+(t3)+4)*1024)+q+0]) : "v4");
            asm volatile("vfmacc.vf v5, %0, v9" :: "f"(dy[(((t4)*32+(t3)+5)*1024)+q+0]) : "v5");
            asm volatile("vfmacc.vf v6, %0, v9" :: "f"(dy[(((t4)*32+(t3)+6)*1024)+q+0]) : "v6");
            asm volatile("vfmacc.vf v7, %0, v9" :: "f"(dy[(((t4)*32+(t3)+7)*1024)+q+0]) : "v7");
            asm volatile("vfmacc.vf v8, %0, v9" :: "f"(dy[(((t4)*32+(t3)+8)*1024)+q+0]) : "v8");
            asm volatile("vfmacc.vf v0, %0, v10" :: "f"(dy[(((t4)*32+(t3)+0)*1024)+q+1]) : "v0");
            asm volatile("vfmacc.vf v1, %0, v10" :: "f"(dy[(((t4)*32+(t3)+1)*1024)+q+1]) : "v1");
            asm volatile("vfmacc.vf v2, %0, v10" :: "f"(dy[(((t4)*32+(t3)+2)*1024)+q+1]) : "v2");
            asm volatile("vfmacc.vf v3, %0, v10" :: "f"(dy[(((t4)*32+(t3)+3)*1024)+q+1]) : "v3");
            asm volatile("vfmacc.vf v4, %0, v10" :: "f"(dy[(((t4)*32+(t3)+4)*1024)+q+1]) : "v4");
            asm volatile("vfmacc.vf v5, %0, v10" :: "f"(dy[(((t4)*32+(t3)+5)*1024)+q+1]) : "v5");
            asm volatile("vfmacc.vf v6, %0, v10" :: "f"(dy[(((t4)*32+(t3)+6)*1024)+q+1]) : "v6");
            asm volatile("vfmacc.vf v7, %0, v10" :: "f"(dy[(((t4)*32+(t3)+7)*1024)+q+1]) : "v7");
            asm volatile("vfmacc.vf v8, %0, v10" :: "f"(dy[(((t4)*32+(t3)+8)*1024)+q+1]) : "v8");
          }
        }
        asm volatile("vse32.v v0, (%0)" :: "r"(out+((t3)+0)*288+(s)) : "memory");
        asm volatile("vse32.v v1, (%0)" :: "r"(out+((t3)+1)*288+(s)) : "memory");
        asm volatile("vse32.v v2, (%0)" :: "r"(out+((t3)+2)*288+(s)) : "memory");
        asm volatile("vse32.v v3, (%0)" :: "r"(out+((t3)+3)*288+(s)) : "memory");
        asm volatile("vse32.v v4, (%0)" :: "r"(out+((t3)+4)*288+(s)) : "memory");
        asm volatile("vse32.v v5, (%0)" :: "r"(out+((t3)+5)*288+(s)) : "memory");
        asm volatile("vse32.v v6, (%0)" :: "r"(out+((t3)+6)*288+(s)) : "memory");
        asm volatile("vse32.v v7, (%0)" :: "r"(out+((t3)+7)*288+(s)) : "memory");
        asm volatile("vse32.v v8, (%0)" :: "r"(out+((t3)+8)*288+(s)) : "memory");
      }
      t3=(16 * t1)+9;
      {
        s=full_width;
        if((4 * t2)==0) {
          asm volatile("vmv.v.i v0, 0" ::: "v0");
          asm volatile("vmv.v.i v1, 0" ::: "v1");
          asm volatile("vmv.v.i v2, 0" ::: "v2");
          asm volatile("vmv.v.i v3, 0" ::: "v3");
          asm volatile("vmv.v.i v4, 0" ::: "v4");
          asm volatile("vmv.v.i v5, 0" ::: "v5");
          asm volatile("vmv.v.i v6, 0" ::: "v6");
        } else {
          asm volatile("vle32.v v0, (%0)" :: "r"(out+((t3)+0)*288+(s)) : "v0", "memory");
          asm volatile("vle32.v v1, (%0)" :: "r"(out+((t3)+1)*288+(s)) : "v1", "memory");
          asm volatile("vle32.v v2, (%0)" :: "r"(out+((t3)+2)*288+(s)) : "v2", "memory");
          asm volatile("vle32.v v3, (%0)" :: "r"(out+((t3)+3)*288+(s)) : "v3", "memory");
          asm volatile("vle32.v v4, (%0)" :: "r"(out+((t3)+4)*288+(s)) : "v4", "memory");
          asm volatile("vle32.v v5, (%0)" :: "r"(out+((t3)+5)*288+(s)) : "v5", "memory");
          asm volatile("vle32.v v6, (%0)" :: "r"(out+((t3)+6)*288+(s)) : "v6", "memory");
        }
        for(t4=4 * t2;t4<=((4 * t2) + 3);t4++) {
          for(q=0;q+1<1024;q+=2) {
            asm volatile("vle32.v v9, (%0)\n\tvluxei32.v v7, (%1), v9" :: "r"(offsets+(q+0)*288+(s)), "r"(xp+(t4)*36992) : "v9", "v7", "memory");
            asm volatile("vfmacc.vf v0, %0, v7" :: "f"(dy[(((t4)*32+(t3)+0)*1024)+q+0]) : "v0");
            asm volatile("vle32.v v9, (%0)\n\tvluxei32.v v8, (%1), v9" :: "r"(offsets+(q+1)*288+(s)), "r"(xp+(t4)*36992) : "v9", "v8", "memory");
            asm volatile("vfmacc.vf v1, %0, v7" :: "f"(dy[(((t4)*32+(t3)+1)*1024)+q+0]) : "v1");
            asm volatile("vfmacc.vf v2, %0, v7" :: "f"(dy[(((t4)*32+(t3)+2)*1024)+q+0]) : "v2");
            asm volatile("vfmacc.vf v3, %0, v7" :: "f"(dy[(((t4)*32+(t3)+3)*1024)+q+0]) : "v3");
            asm volatile("vfmacc.vf v4, %0, v7" :: "f"(dy[(((t4)*32+(t3)+4)*1024)+q+0]) : "v4");
            asm volatile("vfmacc.vf v5, %0, v7" :: "f"(dy[(((t4)*32+(t3)+5)*1024)+q+0]) : "v5");
            asm volatile("vfmacc.vf v6, %0, v7" :: "f"(dy[(((t4)*32+(t3)+6)*1024)+q+0]) : "v6");
            asm volatile("vfmacc.vf v0, %0, v8" :: "f"(dy[(((t4)*32+(t3)+0)*1024)+q+1]) : "v0");
            asm volatile("vfmacc.vf v1, %0, v8" :: "f"(dy[(((t4)*32+(t3)+1)*1024)+q+1]) : "v1");
            asm volatile("vfmacc.vf v2, %0, v8" :: "f"(dy[(((t4)*32+(t3)+2)*1024)+q+1]) : "v2");
            asm volatile("vfmacc.vf v3, %0, v8" :: "f"(dy[(((t4)*32+(t3)+3)*1024)+q+1]) : "v3");
            asm volatile("vfmacc.vf v4, %0, v8" :: "f"(dy[(((t4)*32+(t3)+4)*1024)+q+1]) : "v4");
            asm volatile("vfmacc.vf v5, %0, v8" :: "f"(dy[(((t4)*32+(t3)+5)*1024)+q+1]) : "v5");
            asm volatile("vfmacc.vf v6, %0, v8" :: "f"(dy[(((t4)*32+(t3)+6)*1024)+q+1]) : "v6");
          }
        }
        asm volatile("vse32.v v0, (%0)" :: "r"(out+((t3)+0)*288+(s)) : "memory");
        asm volatile("vse32.v v1, (%0)" :: "r"(out+((t3)+1)*288+(s)) : "memory");
        asm volatile("vse32.v v2, (%0)" :: "r"(out+((t3)+2)*288+(s)) : "memory");
        asm volatile("vse32.v v3, (%0)" :: "r"(out+((t3)+3)*288+(s)) : "memory");
        asm volatile("vse32.v v4, (%0)" :: "r"(out+((t3)+4)*288+(s)) : "memory");
        asm volatile("vse32.v v5, (%0)" :: "r"(out+((t3)+5)*288+(s)) : "memory");
        asm volatile("vse32.v v6, (%0)" :: "r"(out+((t3)+6)*288+(s)) : "memory");
      }
    }
  }
  }
}
