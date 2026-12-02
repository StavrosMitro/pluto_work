/* Generated from verified Pluto cache loops; FC1-style gather blocking. */
#include <stddef.h>
#include <stdint.h>
void conv2_1_dweights_v1024_m2_uk13_uvd1_upq2_db_gather(const float *xp,const float *dy,const uint32_t *offsets,float *out) {
  int t2,t3,t4;
  size_t s,q,vl;
  asm volatile("vsetvli %0, %1, e32, m2, ta, ma" : "=r"(vl) : "r"((size_t)288) : "memory");
  size_t full_width=288/vl*vl, element_tail=288-full_width;
  for(t2=0;t2<=(1);t2++) {
    for(t3=0;t3+12<=(63);t3+=13) {
      for(s=0;s+vl<=full_width;s+=vl) {
        if((16 * t2)==0) {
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
          asm volatile("vmv.v.i v24, 0" ::: "v24", "v25");
        } else {
          asm volatile("vle32.v v0, (%0)" :: "r"(out+((t3)+0)*288+(s)) : "v0", "v1", "memory");
          asm volatile("vle32.v v2, (%0)" :: "r"(out+((t3)+1)*288+(s)) : "v2", "v3", "memory");
          asm volatile("vle32.v v4, (%0)" :: "r"(out+((t3)+2)*288+(s)) : "v4", "v5", "memory");
          asm volatile("vle32.v v6, (%0)" :: "r"(out+((t3)+3)*288+(s)) : "v6", "v7", "memory");
          asm volatile("vle32.v v8, (%0)" :: "r"(out+((t3)+4)*288+(s)) : "v8", "v9", "memory");
          asm volatile("vle32.v v10, (%0)" :: "r"(out+((t3)+5)*288+(s)) : "v10", "v11", "memory");
          asm volatile("vle32.v v12, (%0)" :: "r"(out+((t3)+6)*288+(s)) : "v12", "v13", "memory");
          asm volatile("vle32.v v14, (%0)" :: "r"(out+((t3)+7)*288+(s)) : "v14", "v15", "memory");
          asm volatile("vle32.v v16, (%0)" :: "r"(out+((t3)+8)*288+(s)) : "v16", "v17", "memory");
          asm volatile("vle32.v v18, (%0)" :: "r"(out+((t3)+9)*288+(s)) : "v18", "v19", "memory");
          asm volatile("vle32.v v20, (%0)" :: "r"(out+((t3)+10)*288+(s)) : "v20", "v21", "memory");
          asm volatile("vle32.v v22, (%0)" :: "r"(out+((t3)+11)*288+(s)) : "v22", "v23", "memory");
          asm volatile("vle32.v v24, (%0)" :: "r"(out+((t3)+12)*288+(s)) : "v24", "v25", "memory");
        }
        for(t4=16 * t2;t4<=((16 * t2) + 15);t4++) {
          for(q=0;q+1<256;q+=2) {
            asm volatile("vle32.v v30, (%0)\n\tvluxei32.v v26, (%1), v30" :: "r"(offsets+(q+0)*288+(s)), "r"(xp+(t4)*10368) : "v30", "v31", "v26", "v27", "memory");
            asm volatile("vfmacc.vf v0, %0, v26" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+0]) : "v0", "v1");
            asm volatile("vle32.v v30, (%0)\n\tvluxei32.v v28, (%1), v30" :: "r"(offsets+(q+1)*288+(s)), "r"(xp+(t4)*10368) : "v30", "v31", "v28", "v29", "memory");
            asm volatile("vfmacc.vf v2, %0, v26" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+0]) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v26" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+0]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v26" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+0]) : "v6", "v7");
            asm volatile("vfmacc.vf v8, %0, v26" :: "f"(dy[(((t4)*64+(t3)+4)*256)+q+0]) : "v8", "v9");
            asm volatile("vfmacc.vf v10, %0, v26" :: "f"(dy[(((t4)*64+(t3)+5)*256)+q+0]) : "v10", "v11");
            asm volatile("vfmacc.vf v12, %0, v26" :: "f"(dy[(((t4)*64+(t3)+6)*256)+q+0]) : "v12", "v13");
            asm volatile("vfmacc.vf v14, %0, v26" :: "f"(dy[(((t4)*64+(t3)+7)*256)+q+0]) : "v14", "v15");
            asm volatile("vfmacc.vf v16, %0, v26" :: "f"(dy[(((t4)*64+(t3)+8)*256)+q+0]) : "v16", "v17");
            asm volatile("vfmacc.vf v18, %0, v26" :: "f"(dy[(((t4)*64+(t3)+9)*256)+q+0]) : "v18", "v19");
            asm volatile("vfmacc.vf v20, %0, v26" :: "f"(dy[(((t4)*64+(t3)+10)*256)+q+0]) : "v20", "v21");
            asm volatile("vfmacc.vf v22, %0, v26" :: "f"(dy[(((t4)*64+(t3)+11)*256)+q+0]) : "v22", "v23");
            asm volatile("vfmacc.vf v24, %0, v26" :: "f"(dy[(((t4)*64+(t3)+12)*256)+q+0]) : "v24", "v25");
            asm volatile("vfmacc.vf v0, %0, v28" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+1]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v28" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+1]) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v28" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+1]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v28" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+1]) : "v6", "v7");
            asm volatile("vfmacc.vf v8, %0, v28" :: "f"(dy[(((t4)*64+(t3)+4)*256)+q+1]) : "v8", "v9");
            asm volatile("vfmacc.vf v10, %0, v28" :: "f"(dy[(((t4)*64+(t3)+5)*256)+q+1]) : "v10", "v11");
            asm volatile("vfmacc.vf v12, %0, v28" :: "f"(dy[(((t4)*64+(t3)+6)*256)+q+1]) : "v12", "v13");
            asm volatile("vfmacc.vf v14, %0, v28" :: "f"(dy[(((t4)*64+(t3)+7)*256)+q+1]) : "v14", "v15");
            asm volatile("vfmacc.vf v16, %0, v28" :: "f"(dy[(((t4)*64+(t3)+8)*256)+q+1]) : "v16", "v17");
            asm volatile("vfmacc.vf v18, %0, v28" :: "f"(dy[(((t4)*64+(t3)+9)*256)+q+1]) : "v18", "v19");
            asm volatile("vfmacc.vf v20, %0, v28" :: "f"(dy[(((t4)*64+(t3)+10)*256)+q+1]) : "v20", "v21");
            asm volatile("vfmacc.vf v22, %0, v28" :: "f"(dy[(((t4)*64+(t3)+11)*256)+q+1]) : "v22", "v23");
            asm volatile("vfmacc.vf v24, %0, v28" :: "f"(dy[(((t4)*64+(t3)+12)*256)+q+1]) : "v24", "v25");
          }
        }
        asm volatile("vse32.v v0, (%0)" :: "r"(out+((t3)+0)*288+(s)) : "memory");
        asm volatile("vse32.v v2, (%0)" :: "r"(out+((t3)+1)*288+(s)) : "memory");
        asm volatile("vse32.v v4, (%0)" :: "r"(out+((t3)+2)*288+(s)) : "memory");
        asm volatile("vse32.v v6, (%0)" :: "r"(out+((t3)+3)*288+(s)) : "memory");
        asm volatile("vse32.v v8, (%0)" :: "r"(out+((t3)+4)*288+(s)) : "memory");
        asm volatile("vse32.v v10, (%0)" :: "r"(out+((t3)+5)*288+(s)) : "memory");
        asm volatile("vse32.v v12, (%0)" :: "r"(out+((t3)+6)*288+(s)) : "memory");
        asm volatile("vse32.v v14, (%0)" :: "r"(out+((t3)+7)*288+(s)) : "memory");
        asm volatile("vse32.v v16, (%0)" :: "r"(out+((t3)+8)*288+(s)) : "memory");
        asm volatile("vse32.v v18, (%0)" :: "r"(out+((t3)+9)*288+(s)) : "memory");
        asm volatile("vse32.v v20, (%0)" :: "r"(out+((t3)+10)*288+(s)) : "memory");
        asm volatile("vse32.v v22, (%0)" :: "r"(out+((t3)+11)*288+(s)) : "memory");
        asm volatile("vse32.v v24, (%0)" :: "r"(out+((t3)+12)*288+(s)) : "memory");
      }
    }
    t3=(0)+52;
    {
      for(s=0;s+vl<=full_width;s+=vl) {
        if((16 * t2)==0) {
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
          asm volatile("vle32.v v12, (%0)" :: "r"(out+((t3)+6)*288+(s)) : "v12", "v13", "memory");
          asm volatile("vle32.v v14, (%0)" :: "r"(out+((t3)+7)*288+(s)) : "v14", "v15", "memory");
          asm volatile("vle32.v v16, (%0)" :: "r"(out+((t3)+8)*288+(s)) : "v16", "v17", "memory");
          asm volatile("vle32.v v18, (%0)" :: "r"(out+((t3)+9)*288+(s)) : "v18", "v19", "memory");
          asm volatile("vle32.v v20, (%0)" :: "r"(out+((t3)+10)*288+(s)) : "v20", "v21", "memory");
          asm volatile("vle32.v v22, (%0)" :: "r"(out+((t3)+11)*288+(s)) : "v22", "v23", "memory");
        }
        for(t4=16 * t2;t4<=((16 * t2) + 15);t4++) {
          for(q=0;q+1<256;q+=2) {
            asm volatile("vle32.v v28, (%0)\n\tvluxei32.v v24, (%1), v28" :: "r"(offsets+(q+0)*288+(s)), "r"(xp+(t4)*10368) : "v28", "v29", "v24", "v25", "memory");
            asm volatile("vfmacc.vf v0, %0, v24" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+0]) : "v0", "v1");
            asm volatile("vle32.v v28, (%0)\n\tvluxei32.v v26, (%1), v28" :: "r"(offsets+(q+1)*288+(s)), "r"(xp+(t4)*10368) : "v28", "v29", "v26", "v27", "memory");
            asm volatile("vfmacc.vf v2, %0, v24" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+0]) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v24" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+0]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v24" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+0]) : "v6", "v7");
            asm volatile("vfmacc.vf v8, %0, v24" :: "f"(dy[(((t4)*64+(t3)+4)*256)+q+0]) : "v8", "v9");
            asm volatile("vfmacc.vf v10, %0, v24" :: "f"(dy[(((t4)*64+(t3)+5)*256)+q+0]) : "v10", "v11");
            asm volatile("vfmacc.vf v12, %0, v24" :: "f"(dy[(((t4)*64+(t3)+6)*256)+q+0]) : "v12", "v13");
            asm volatile("vfmacc.vf v14, %0, v24" :: "f"(dy[(((t4)*64+(t3)+7)*256)+q+0]) : "v14", "v15");
            asm volatile("vfmacc.vf v16, %0, v24" :: "f"(dy[(((t4)*64+(t3)+8)*256)+q+0]) : "v16", "v17");
            asm volatile("vfmacc.vf v18, %0, v24" :: "f"(dy[(((t4)*64+(t3)+9)*256)+q+0]) : "v18", "v19");
            asm volatile("vfmacc.vf v20, %0, v24" :: "f"(dy[(((t4)*64+(t3)+10)*256)+q+0]) : "v20", "v21");
            asm volatile("vfmacc.vf v22, %0, v24" :: "f"(dy[(((t4)*64+(t3)+11)*256)+q+0]) : "v22", "v23");
            asm volatile("vfmacc.vf v0, %0, v26" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+1]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v26" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+1]) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v26" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+1]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v26" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+1]) : "v6", "v7");
            asm volatile("vfmacc.vf v8, %0, v26" :: "f"(dy[(((t4)*64+(t3)+4)*256)+q+1]) : "v8", "v9");
            asm volatile("vfmacc.vf v10, %0, v26" :: "f"(dy[(((t4)*64+(t3)+5)*256)+q+1]) : "v10", "v11");
            asm volatile("vfmacc.vf v12, %0, v26" :: "f"(dy[(((t4)*64+(t3)+6)*256)+q+1]) : "v12", "v13");
            asm volatile("vfmacc.vf v14, %0, v26" :: "f"(dy[(((t4)*64+(t3)+7)*256)+q+1]) : "v14", "v15");
            asm volatile("vfmacc.vf v16, %0, v26" :: "f"(dy[(((t4)*64+(t3)+8)*256)+q+1]) : "v16", "v17");
            asm volatile("vfmacc.vf v18, %0, v26" :: "f"(dy[(((t4)*64+(t3)+9)*256)+q+1]) : "v18", "v19");
            asm volatile("vfmacc.vf v20, %0, v26" :: "f"(dy[(((t4)*64+(t3)+10)*256)+q+1]) : "v20", "v21");
            asm volatile("vfmacc.vf v22, %0, v26" :: "f"(dy[(((t4)*64+(t3)+11)*256)+q+1]) : "v22", "v23");
          }
        }
        asm volatile("vse32.v v0, (%0)" :: "r"(out+((t3)+0)*288+(s)) : "memory");
        asm volatile("vse32.v v2, (%0)" :: "r"(out+((t3)+1)*288+(s)) : "memory");
        asm volatile("vse32.v v4, (%0)" :: "r"(out+((t3)+2)*288+(s)) : "memory");
        asm volatile("vse32.v v6, (%0)" :: "r"(out+((t3)+3)*288+(s)) : "memory");
        asm volatile("vse32.v v8, (%0)" :: "r"(out+((t3)+4)*288+(s)) : "memory");
        asm volatile("vse32.v v10, (%0)" :: "r"(out+((t3)+5)*288+(s)) : "memory");
        asm volatile("vse32.v v12, (%0)" :: "r"(out+((t3)+6)*288+(s)) : "memory");
        asm volatile("vse32.v v14, (%0)" :: "r"(out+((t3)+7)*288+(s)) : "memory");
        asm volatile("vse32.v v16, (%0)" :: "r"(out+((t3)+8)*288+(s)) : "memory");
        asm volatile("vse32.v v18, (%0)" :: "r"(out+((t3)+9)*288+(s)) : "memory");
        asm volatile("vse32.v v20, (%0)" :: "r"(out+((t3)+10)*288+(s)) : "memory");
        asm volatile("vse32.v v22, (%0)" :: "r"(out+((t3)+11)*288+(s)) : "memory");
      }
    }
  }
  if(element_tail) {
    asm volatile("vsetvli %0, %1, e32, m2, ta, ma" : "=r"(vl) : "r"(element_tail) : "memory");
  for(t2=0;t2<=(1);t2++) {
    for(t3=0;t3+12<=(63);t3+=13) {
      s=full_width;
      if((16 * t2)==0) {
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
        asm volatile("vmv.v.i v24, 0" ::: "v24", "v25");
      } else {
        asm volatile("vle32.v v0, (%0)" :: "r"(out+((t3)+0)*288+(s)) : "v0", "v1", "memory");
        asm volatile("vle32.v v2, (%0)" :: "r"(out+((t3)+1)*288+(s)) : "v2", "v3", "memory");
        asm volatile("vle32.v v4, (%0)" :: "r"(out+((t3)+2)*288+(s)) : "v4", "v5", "memory");
        asm volatile("vle32.v v6, (%0)" :: "r"(out+((t3)+3)*288+(s)) : "v6", "v7", "memory");
        asm volatile("vle32.v v8, (%0)" :: "r"(out+((t3)+4)*288+(s)) : "v8", "v9", "memory");
        asm volatile("vle32.v v10, (%0)" :: "r"(out+((t3)+5)*288+(s)) : "v10", "v11", "memory");
        asm volatile("vle32.v v12, (%0)" :: "r"(out+((t3)+6)*288+(s)) : "v12", "v13", "memory");
        asm volatile("vle32.v v14, (%0)" :: "r"(out+((t3)+7)*288+(s)) : "v14", "v15", "memory");
        asm volatile("vle32.v v16, (%0)" :: "r"(out+((t3)+8)*288+(s)) : "v16", "v17", "memory");
        asm volatile("vle32.v v18, (%0)" :: "r"(out+((t3)+9)*288+(s)) : "v18", "v19", "memory");
        asm volatile("vle32.v v20, (%0)" :: "r"(out+((t3)+10)*288+(s)) : "v20", "v21", "memory");
        asm volatile("vle32.v v22, (%0)" :: "r"(out+((t3)+11)*288+(s)) : "v22", "v23", "memory");
        asm volatile("vle32.v v24, (%0)" :: "r"(out+((t3)+12)*288+(s)) : "v24", "v25", "memory");
      }
      for(t4=16 * t2;t4<=((16 * t2) + 15);t4++) {
        for(q=0;q+1<256;q+=2) {
          asm volatile("vle32.v v30, (%0)\n\tvluxei32.v v26, (%1), v30" :: "r"(offsets+(q+0)*288+(s)), "r"(xp+(t4)*10368) : "v30", "v31", "v26", "v27", "memory");
          asm volatile("vfmacc.vf v0, %0, v26" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+0]) : "v0", "v1");
          asm volatile("vle32.v v30, (%0)\n\tvluxei32.v v28, (%1), v30" :: "r"(offsets+(q+1)*288+(s)), "r"(xp+(t4)*10368) : "v30", "v31", "v28", "v29", "memory");
          asm volatile("vfmacc.vf v2, %0, v26" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+0]) : "v2", "v3");
          asm volatile("vfmacc.vf v4, %0, v26" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+0]) : "v4", "v5");
          asm volatile("vfmacc.vf v6, %0, v26" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+0]) : "v6", "v7");
          asm volatile("vfmacc.vf v8, %0, v26" :: "f"(dy[(((t4)*64+(t3)+4)*256)+q+0]) : "v8", "v9");
          asm volatile("vfmacc.vf v10, %0, v26" :: "f"(dy[(((t4)*64+(t3)+5)*256)+q+0]) : "v10", "v11");
          asm volatile("vfmacc.vf v12, %0, v26" :: "f"(dy[(((t4)*64+(t3)+6)*256)+q+0]) : "v12", "v13");
          asm volatile("vfmacc.vf v14, %0, v26" :: "f"(dy[(((t4)*64+(t3)+7)*256)+q+0]) : "v14", "v15");
          asm volatile("vfmacc.vf v16, %0, v26" :: "f"(dy[(((t4)*64+(t3)+8)*256)+q+0]) : "v16", "v17");
          asm volatile("vfmacc.vf v18, %0, v26" :: "f"(dy[(((t4)*64+(t3)+9)*256)+q+0]) : "v18", "v19");
          asm volatile("vfmacc.vf v20, %0, v26" :: "f"(dy[(((t4)*64+(t3)+10)*256)+q+0]) : "v20", "v21");
          asm volatile("vfmacc.vf v22, %0, v26" :: "f"(dy[(((t4)*64+(t3)+11)*256)+q+0]) : "v22", "v23");
          asm volatile("vfmacc.vf v24, %0, v26" :: "f"(dy[(((t4)*64+(t3)+12)*256)+q+0]) : "v24", "v25");
          asm volatile("vfmacc.vf v0, %0, v28" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+1]) : "v0", "v1");
          asm volatile("vfmacc.vf v2, %0, v28" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+1]) : "v2", "v3");
          asm volatile("vfmacc.vf v4, %0, v28" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+1]) : "v4", "v5");
          asm volatile("vfmacc.vf v6, %0, v28" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+1]) : "v6", "v7");
          asm volatile("vfmacc.vf v8, %0, v28" :: "f"(dy[(((t4)*64+(t3)+4)*256)+q+1]) : "v8", "v9");
          asm volatile("vfmacc.vf v10, %0, v28" :: "f"(dy[(((t4)*64+(t3)+5)*256)+q+1]) : "v10", "v11");
          asm volatile("vfmacc.vf v12, %0, v28" :: "f"(dy[(((t4)*64+(t3)+6)*256)+q+1]) : "v12", "v13");
          asm volatile("vfmacc.vf v14, %0, v28" :: "f"(dy[(((t4)*64+(t3)+7)*256)+q+1]) : "v14", "v15");
          asm volatile("vfmacc.vf v16, %0, v28" :: "f"(dy[(((t4)*64+(t3)+8)*256)+q+1]) : "v16", "v17");
          asm volatile("vfmacc.vf v18, %0, v28" :: "f"(dy[(((t4)*64+(t3)+9)*256)+q+1]) : "v18", "v19");
          asm volatile("vfmacc.vf v20, %0, v28" :: "f"(dy[(((t4)*64+(t3)+10)*256)+q+1]) : "v20", "v21");
          asm volatile("vfmacc.vf v22, %0, v28" :: "f"(dy[(((t4)*64+(t3)+11)*256)+q+1]) : "v22", "v23");
          asm volatile("vfmacc.vf v24, %0, v28" :: "f"(dy[(((t4)*64+(t3)+12)*256)+q+1]) : "v24", "v25");
        }
      }
      asm volatile("vse32.v v0, (%0)" :: "r"(out+((t3)+0)*288+(s)) : "memory");
      asm volatile("vse32.v v2, (%0)" :: "r"(out+((t3)+1)*288+(s)) : "memory");
      asm volatile("vse32.v v4, (%0)" :: "r"(out+((t3)+2)*288+(s)) : "memory");
      asm volatile("vse32.v v6, (%0)" :: "r"(out+((t3)+3)*288+(s)) : "memory");
      asm volatile("vse32.v v8, (%0)" :: "r"(out+((t3)+4)*288+(s)) : "memory");
      asm volatile("vse32.v v10, (%0)" :: "r"(out+((t3)+5)*288+(s)) : "memory");
      asm volatile("vse32.v v12, (%0)" :: "r"(out+((t3)+6)*288+(s)) : "memory");
      asm volatile("vse32.v v14, (%0)" :: "r"(out+((t3)+7)*288+(s)) : "memory");
      asm volatile("vse32.v v16, (%0)" :: "r"(out+((t3)+8)*288+(s)) : "memory");
      asm volatile("vse32.v v18, (%0)" :: "r"(out+((t3)+9)*288+(s)) : "memory");
      asm volatile("vse32.v v20, (%0)" :: "r"(out+((t3)+10)*288+(s)) : "memory");
      asm volatile("vse32.v v22, (%0)" :: "r"(out+((t3)+11)*288+(s)) : "memory");
      asm volatile("vse32.v v24, (%0)" :: "r"(out+((t3)+12)*288+(s)) : "memory");
    }
    t3=(0)+52;
    {
      s=full_width;
      if((16 * t2)==0) {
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
        asm volatile("vle32.v v12, (%0)" :: "r"(out+((t3)+6)*288+(s)) : "v12", "v13", "memory");
        asm volatile("vle32.v v14, (%0)" :: "r"(out+((t3)+7)*288+(s)) : "v14", "v15", "memory");
        asm volatile("vle32.v v16, (%0)" :: "r"(out+((t3)+8)*288+(s)) : "v16", "v17", "memory");
        asm volatile("vle32.v v18, (%0)" :: "r"(out+((t3)+9)*288+(s)) : "v18", "v19", "memory");
        asm volatile("vle32.v v20, (%0)" :: "r"(out+((t3)+10)*288+(s)) : "v20", "v21", "memory");
        asm volatile("vle32.v v22, (%0)" :: "r"(out+((t3)+11)*288+(s)) : "v22", "v23", "memory");
      }
      for(t4=16 * t2;t4<=((16 * t2) + 15);t4++) {
        for(q=0;q+1<256;q+=2) {
          asm volatile("vle32.v v28, (%0)\n\tvluxei32.v v24, (%1), v28" :: "r"(offsets+(q+0)*288+(s)), "r"(xp+(t4)*10368) : "v28", "v29", "v24", "v25", "memory");
          asm volatile("vfmacc.vf v0, %0, v24" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+0]) : "v0", "v1");
          asm volatile("vle32.v v28, (%0)\n\tvluxei32.v v26, (%1), v28" :: "r"(offsets+(q+1)*288+(s)), "r"(xp+(t4)*10368) : "v28", "v29", "v26", "v27", "memory");
          asm volatile("vfmacc.vf v2, %0, v24" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+0]) : "v2", "v3");
          asm volatile("vfmacc.vf v4, %0, v24" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+0]) : "v4", "v5");
          asm volatile("vfmacc.vf v6, %0, v24" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+0]) : "v6", "v7");
          asm volatile("vfmacc.vf v8, %0, v24" :: "f"(dy[(((t4)*64+(t3)+4)*256)+q+0]) : "v8", "v9");
          asm volatile("vfmacc.vf v10, %0, v24" :: "f"(dy[(((t4)*64+(t3)+5)*256)+q+0]) : "v10", "v11");
          asm volatile("vfmacc.vf v12, %0, v24" :: "f"(dy[(((t4)*64+(t3)+6)*256)+q+0]) : "v12", "v13");
          asm volatile("vfmacc.vf v14, %0, v24" :: "f"(dy[(((t4)*64+(t3)+7)*256)+q+0]) : "v14", "v15");
          asm volatile("vfmacc.vf v16, %0, v24" :: "f"(dy[(((t4)*64+(t3)+8)*256)+q+0]) : "v16", "v17");
          asm volatile("vfmacc.vf v18, %0, v24" :: "f"(dy[(((t4)*64+(t3)+9)*256)+q+0]) : "v18", "v19");
          asm volatile("vfmacc.vf v20, %0, v24" :: "f"(dy[(((t4)*64+(t3)+10)*256)+q+0]) : "v20", "v21");
          asm volatile("vfmacc.vf v22, %0, v24" :: "f"(dy[(((t4)*64+(t3)+11)*256)+q+0]) : "v22", "v23");
          asm volatile("vfmacc.vf v0, %0, v26" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+1]) : "v0", "v1");
          asm volatile("vfmacc.vf v2, %0, v26" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+1]) : "v2", "v3");
          asm volatile("vfmacc.vf v4, %0, v26" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+1]) : "v4", "v5");
          asm volatile("vfmacc.vf v6, %0, v26" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+1]) : "v6", "v7");
          asm volatile("vfmacc.vf v8, %0, v26" :: "f"(dy[(((t4)*64+(t3)+4)*256)+q+1]) : "v8", "v9");
          asm volatile("vfmacc.vf v10, %0, v26" :: "f"(dy[(((t4)*64+(t3)+5)*256)+q+1]) : "v10", "v11");
          asm volatile("vfmacc.vf v12, %0, v26" :: "f"(dy[(((t4)*64+(t3)+6)*256)+q+1]) : "v12", "v13");
          asm volatile("vfmacc.vf v14, %0, v26" :: "f"(dy[(((t4)*64+(t3)+7)*256)+q+1]) : "v14", "v15");
          asm volatile("vfmacc.vf v16, %0, v26" :: "f"(dy[(((t4)*64+(t3)+8)*256)+q+1]) : "v16", "v17");
          asm volatile("vfmacc.vf v18, %0, v26" :: "f"(dy[(((t4)*64+(t3)+9)*256)+q+1]) : "v18", "v19");
          asm volatile("vfmacc.vf v20, %0, v26" :: "f"(dy[(((t4)*64+(t3)+10)*256)+q+1]) : "v20", "v21");
          asm volatile("vfmacc.vf v22, %0, v26" :: "f"(dy[(((t4)*64+(t3)+11)*256)+q+1]) : "v22", "v23");
        }
      }
      asm volatile("vse32.v v0, (%0)" :: "r"(out+((t3)+0)*288+(s)) : "memory");
      asm volatile("vse32.v v2, (%0)" :: "r"(out+((t3)+1)*288+(s)) : "memory");
      asm volatile("vse32.v v4, (%0)" :: "r"(out+((t3)+2)*288+(s)) : "memory");
      asm volatile("vse32.v v6, (%0)" :: "r"(out+((t3)+3)*288+(s)) : "memory");
      asm volatile("vse32.v v8, (%0)" :: "r"(out+((t3)+4)*288+(s)) : "memory");
      asm volatile("vse32.v v10, (%0)" :: "r"(out+((t3)+5)*288+(s)) : "memory");
      asm volatile("vse32.v v12, (%0)" :: "r"(out+((t3)+6)*288+(s)) : "memory");
      asm volatile("vse32.v v14, (%0)" :: "r"(out+((t3)+7)*288+(s)) : "memory");
      asm volatile("vse32.v v16, (%0)" :: "r"(out+((t3)+8)*288+(s)) : "memory");
      asm volatile("vse32.v v18, (%0)" :: "r"(out+((t3)+9)*288+(s)) : "memory");
      asm volatile("vse32.v v20, (%0)" :: "r"(out+((t3)+10)*288+(s)) : "memory");
      asm volatile("vse32.v v22, (%0)" :: "r"(out+((t3)+11)*288+(s)) : "memory");
    }
  }
  }
}
