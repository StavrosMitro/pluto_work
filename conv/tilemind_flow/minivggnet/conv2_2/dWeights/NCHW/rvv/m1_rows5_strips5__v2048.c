/* Generated from verified Pluto cache loops; FC1-style gather blocking. */
#include <stddef.h>
#include <stdint.h>
void conv2_2_dweights_v2048_m1_uk5_uvd5_upq2_db_gather(const float *xp,const float *dy,const uint32_t *offsets,float *out) {
  int t2,t3,t4;
  size_t s,q,vl;
  asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"((size_t)64) : "memory");
  size_t full_width=576/vl*vl, element_tail=576-full_width;
  for(t2=0;t2<=(3);t2++) {
    for(t3=0;t3+4<=(63);t3+=5) {
      for(s=0;s+320<=full_width;s+=320) {
        if((8 * t2)==0) {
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
        } else {
          asm volatile("vle32.v v0, (%0)" :: "r"(out+((t3)+0)*576+(s)) : "v0", "memory");
          asm volatile("vle32.v v1, (%0)" :: "r"(out+((t3)+1)*576+(s)) : "v1", "memory");
          asm volatile("vle32.v v2, (%0)" :: "r"(out+((t3)+2)*576+(s)) : "v2", "memory");
          asm volatile("vle32.v v3, (%0)" :: "r"(out+((t3)+3)*576+(s)) : "v3", "memory");
          asm volatile("vle32.v v4, (%0)" :: "r"(out+((t3)+4)*576+(s)) : "v4", "memory");
          asm volatile("vle32.v v5, (%0)" :: "r"(out+((t3)+0)*576+((s+64))) : "v5", "memory");
          asm volatile("vle32.v v6, (%0)" :: "r"(out+((t3)+1)*576+((s+64))) : "v6", "memory");
          asm volatile("vle32.v v7, (%0)" :: "r"(out+((t3)+2)*576+((s+64))) : "v7", "memory");
          asm volatile("vle32.v v8, (%0)" :: "r"(out+((t3)+3)*576+((s+64))) : "v8", "memory");
          asm volatile("vle32.v v9, (%0)" :: "r"(out+((t3)+4)*576+((s+64))) : "v9", "memory");
          asm volatile("vle32.v v10, (%0)" :: "r"(out+((t3)+0)*576+((s+128))) : "v10", "memory");
          asm volatile("vle32.v v11, (%0)" :: "r"(out+((t3)+1)*576+((s+128))) : "v11", "memory");
          asm volatile("vle32.v v12, (%0)" :: "r"(out+((t3)+2)*576+((s+128))) : "v12", "memory");
          asm volatile("vle32.v v13, (%0)" :: "r"(out+((t3)+3)*576+((s+128))) : "v13", "memory");
          asm volatile("vle32.v v14, (%0)" :: "r"(out+((t3)+4)*576+((s+128))) : "v14", "memory");
          asm volatile("vle32.v v15, (%0)" :: "r"(out+((t3)+0)*576+((s+192))) : "v15", "memory");
          asm volatile("vle32.v v16, (%0)" :: "r"(out+((t3)+1)*576+((s+192))) : "v16", "memory");
          asm volatile("vle32.v v17, (%0)" :: "r"(out+((t3)+2)*576+((s+192))) : "v17", "memory");
          asm volatile("vle32.v v18, (%0)" :: "r"(out+((t3)+3)*576+((s+192))) : "v18", "memory");
          asm volatile("vle32.v v19, (%0)" :: "r"(out+((t3)+4)*576+((s+192))) : "v19", "memory");
          asm volatile("vle32.v v20, (%0)" :: "r"(out+((t3)+0)*576+((s+256))) : "v20", "memory");
          asm volatile("vle32.v v21, (%0)" :: "r"(out+((t3)+1)*576+((s+256))) : "v21", "memory");
          asm volatile("vle32.v v22, (%0)" :: "r"(out+((t3)+2)*576+((s+256))) : "v22", "memory");
          asm volatile("vle32.v v23, (%0)" :: "r"(out+((t3)+3)*576+((s+256))) : "v23", "memory");
          asm volatile("vle32.v v24, (%0)" :: "r"(out+((t3)+4)*576+((s+256))) : "v24", "memory");
        }
        for(t4=8 * t2;t4<=((8 * t2) + 7);t4++) {
          for(q=0;q+1<256;q+=2) {
            asm volatile("vle32.v v27, (%0)\n\tvluxei32.v v25, (%1), v27" :: "r"(offsets+(q+0)*576+(s)), "r"(xp+(t4)*20736) : "v27", "v25", "memory");
            asm volatile("vfmacc.vf v0, %0, v25" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+0]) : "v0");
            asm volatile("vle32.v v27, (%0)\n\tvluxei32.v v26, (%1), v27" :: "r"(offsets+(q+1)*576+(s)), "r"(xp+(t4)*20736) : "v27", "v26", "memory");
            asm volatile("vfmacc.vf v1, %0, v25" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+0]) : "v1");
            asm volatile("vfmacc.vf v2, %0, v25" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+0]) : "v2");
            asm volatile("vfmacc.vf v3, %0, v25" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+0]) : "v3");
            asm volatile("vfmacc.vf v4, %0, v25" :: "f"(dy[(((t4)*64+(t3)+4)*256)+q+0]) : "v4");
            asm volatile("vfmacc.vf v0, %0, v26" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+1]) : "v0");
            asm volatile("vfmacc.vf v1, %0, v26" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+1]) : "v1");
            asm volatile("vfmacc.vf v2, %0, v26" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+1]) : "v2");
            asm volatile("vfmacc.vf v3, %0, v26" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+1]) : "v3");
            asm volatile("vfmacc.vf v4, %0, v26" :: "f"(dy[(((t4)*64+(t3)+4)*256)+q+1]) : "v4");
            asm volatile("vle32.v v27, (%0)\n\tvluxei32.v v25, (%1), v27" :: "r"(offsets+(q+0)*576+((s+64))), "r"(xp+(t4)*20736) : "v27", "v25", "memory");
            asm volatile("vfmacc.vf v5, %0, v25" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+0]) : "v5");
            asm volatile("vle32.v v27, (%0)\n\tvluxei32.v v26, (%1), v27" :: "r"(offsets+(q+1)*576+((s+64))), "r"(xp+(t4)*20736) : "v27", "v26", "memory");
            asm volatile("vfmacc.vf v6, %0, v25" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+0]) : "v6");
            asm volatile("vfmacc.vf v7, %0, v25" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+0]) : "v7");
            asm volatile("vfmacc.vf v8, %0, v25" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+0]) : "v8");
            asm volatile("vfmacc.vf v9, %0, v25" :: "f"(dy[(((t4)*64+(t3)+4)*256)+q+0]) : "v9");
            asm volatile("vfmacc.vf v5, %0, v26" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+1]) : "v5");
            asm volatile("vfmacc.vf v6, %0, v26" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+1]) : "v6");
            asm volatile("vfmacc.vf v7, %0, v26" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+1]) : "v7");
            asm volatile("vfmacc.vf v8, %0, v26" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+1]) : "v8");
            asm volatile("vfmacc.vf v9, %0, v26" :: "f"(dy[(((t4)*64+(t3)+4)*256)+q+1]) : "v9");
            asm volatile("vle32.v v27, (%0)\n\tvluxei32.v v25, (%1), v27" :: "r"(offsets+(q+0)*576+((s+128))), "r"(xp+(t4)*20736) : "v27", "v25", "memory");
            asm volatile("vfmacc.vf v10, %0, v25" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+0]) : "v10");
            asm volatile("vle32.v v27, (%0)\n\tvluxei32.v v26, (%1), v27" :: "r"(offsets+(q+1)*576+((s+128))), "r"(xp+(t4)*20736) : "v27", "v26", "memory");
            asm volatile("vfmacc.vf v11, %0, v25" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+0]) : "v11");
            asm volatile("vfmacc.vf v12, %0, v25" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+0]) : "v12");
            asm volatile("vfmacc.vf v13, %0, v25" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+0]) : "v13");
            asm volatile("vfmacc.vf v14, %0, v25" :: "f"(dy[(((t4)*64+(t3)+4)*256)+q+0]) : "v14");
            asm volatile("vfmacc.vf v10, %0, v26" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+1]) : "v10");
            asm volatile("vfmacc.vf v11, %0, v26" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+1]) : "v11");
            asm volatile("vfmacc.vf v12, %0, v26" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+1]) : "v12");
            asm volatile("vfmacc.vf v13, %0, v26" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+1]) : "v13");
            asm volatile("vfmacc.vf v14, %0, v26" :: "f"(dy[(((t4)*64+(t3)+4)*256)+q+1]) : "v14");
            asm volatile("vle32.v v27, (%0)\n\tvluxei32.v v25, (%1), v27" :: "r"(offsets+(q+0)*576+((s+192))), "r"(xp+(t4)*20736) : "v27", "v25", "memory");
            asm volatile("vfmacc.vf v15, %0, v25" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+0]) : "v15");
            asm volatile("vle32.v v27, (%0)\n\tvluxei32.v v26, (%1), v27" :: "r"(offsets+(q+1)*576+((s+192))), "r"(xp+(t4)*20736) : "v27", "v26", "memory");
            asm volatile("vfmacc.vf v16, %0, v25" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+0]) : "v16");
            asm volatile("vfmacc.vf v17, %0, v25" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+0]) : "v17");
            asm volatile("vfmacc.vf v18, %0, v25" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+0]) : "v18");
            asm volatile("vfmacc.vf v19, %0, v25" :: "f"(dy[(((t4)*64+(t3)+4)*256)+q+0]) : "v19");
            asm volatile("vfmacc.vf v15, %0, v26" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+1]) : "v15");
            asm volatile("vfmacc.vf v16, %0, v26" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+1]) : "v16");
            asm volatile("vfmacc.vf v17, %0, v26" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+1]) : "v17");
            asm volatile("vfmacc.vf v18, %0, v26" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+1]) : "v18");
            asm volatile("vfmacc.vf v19, %0, v26" :: "f"(dy[(((t4)*64+(t3)+4)*256)+q+1]) : "v19");
            asm volatile("vle32.v v27, (%0)\n\tvluxei32.v v25, (%1), v27" :: "r"(offsets+(q+0)*576+((s+256))), "r"(xp+(t4)*20736) : "v27", "v25", "memory");
            asm volatile("vfmacc.vf v20, %0, v25" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+0]) : "v20");
            asm volatile("vle32.v v27, (%0)\n\tvluxei32.v v26, (%1), v27" :: "r"(offsets+(q+1)*576+((s+256))), "r"(xp+(t4)*20736) : "v27", "v26", "memory");
            asm volatile("vfmacc.vf v21, %0, v25" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+0]) : "v21");
            asm volatile("vfmacc.vf v22, %0, v25" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+0]) : "v22");
            asm volatile("vfmacc.vf v23, %0, v25" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+0]) : "v23");
            asm volatile("vfmacc.vf v24, %0, v25" :: "f"(dy[(((t4)*64+(t3)+4)*256)+q+0]) : "v24");
            asm volatile("vfmacc.vf v20, %0, v26" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+1]) : "v20");
            asm volatile("vfmacc.vf v21, %0, v26" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+1]) : "v21");
            asm volatile("vfmacc.vf v22, %0, v26" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+1]) : "v22");
            asm volatile("vfmacc.vf v23, %0, v26" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+1]) : "v23");
            asm volatile("vfmacc.vf v24, %0, v26" :: "f"(dy[(((t4)*64+(t3)+4)*256)+q+1]) : "v24");
          }
        }
        asm volatile("vse32.v v0, (%0)" :: "r"(out+((t3)+0)*576+(s)) : "memory");
        asm volatile("vse32.v v1, (%0)" :: "r"(out+((t3)+1)*576+(s)) : "memory");
        asm volatile("vse32.v v2, (%0)" :: "r"(out+((t3)+2)*576+(s)) : "memory");
        asm volatile("vse32.v v3, (%0)" :: "r"(out+((t3)+3)*576+(s)) : "memory");
        asm volatile("vse32.v v4, (%0)" :: "r"(out+((t3)+4)*576+(s)) : "memory");
        asm volatile("vse32.v v5, (%0)" :: "r"(out+((t3)+0)*576+((s+64))) : "memory");
        asm volatile("vse32.v v6, (%0)" :: "r"(out+((t3)+1)*576+((s+64))) : "memory");
        asm volatile("vse32.v v7, (%0)" :: "r"(out+((t3)+2)*576+((s+64))) : "memory");
        asm volatile("vse32.v v8, (%0)" :: "r"(out+((t3)+3)*576+((s+64))) : "memory");
        asm volatile("vse32.v v9, (%0)" :: "r"(out+((t3)+4)*576+((s+64))) : "memory");
        asm volatile("vse32.v v10, (%0)" :: "r"(out+((t3)+0)*576+((s+128))) : "memory");
        asm volatile("vse32.v v11, (%0)" :: "r"(out+((t3)+1)*576+((s+128))) : "memory");
        asm volatile("vse32.v v12, (%0)" :: "r"(out+((t3)+2)*576+((s+128))) : "memory");
        asm volatile("vse32.v v13, (%0)" :: "r"(out+((t3)+3)*576+((s+128))) : "memory");
        asm volatile("vse32.v v14, (%0)" :: "r"(out+((t3)+4)*576+((s+128))) : "memory");
        asm volatile("vse32.v v15, (%0)" :: "r"(out+((t3)+0)*576+((s+192))) : "memory");
        asm volatile("vse32.v v16, (%0)" :: "r"(out+((t3)+1)*576+((s+192))) : "memory");
        asm volatile("vse32.v v17, (%0)" :: "r"(out+((t3)+2)*576+((s+192))) : "memory");
        asm volatile("vse32.v v18, (%0)" :: "r"(out+((t3)+3)*576+((s+192))) : "memory");
        asm volatile("vse32.v v19, (%0)" :: "r"(out+((t3)+4)*576+((s+192))) : "memory");
        asm volatile("vse32.v v20, (%0)" :: "r"(out+((t3)+0)*576+((s+256))) : "memory");
        asm volatile("vse32.v v21, (%0)" :: "r"(out+((t3)+1)*576+((s+256))) : "memory");
        asm volatile("vse32.v v22, (%0)" :: "r"(out+((t3)+2)*576+((s+256))) : "memory");
        asm volatile("vse32.v v23, (%0)" :: "r"(out+((t3)+3)*576+((s+256))) : "memory");
        asm volatile("vse32.v v24, (%0)" :: "r"(out+((t3)+4)*576+((s+256))) : "memory");
      }
      s=320;
      if((8 * t2)==0) {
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
      } else {
        asm volatile("vle32.v v0, (%0)" :: "r"(out+((t3)+0)*576+(s)) : "v0", "memory");
        asm volatile("vle32.v v1, (%0)" :: "r"(out+((t3)+1)*576+(s)) : "v1", "memory");
        asm volatile("vle32.v v2, (%0)" :: "r"(out+((t3)+2)*576+(s)) : "v2", "memory");
        asm volatile("vle32.v v3, (%0)" :: "r"(out+((t3)+3)*576+(s)) : "v3", "memory");
        asm volatile("vle32.v v4, (%0)" :: "r"(out+((t3)+4)*576+(s)) : "v4", "memory");
        asm volatile("vle32.v v5, (%0)" :: "r"(out+((t3)+0)*576+((s+64))) : "v5", "memory");
        asm volatile("vle32.v v6, (%0)" :: "r"(out+((t3)+1)*576+((s+64))) : "v6", "memory");
        asm volatile("vle32.v v7, (%0)" :: "r"(out+((t3)+2)*576+((s+64))) : "v7", "memory");
        asm volatile("vle32.v v8, (%0)" :: "r"(out+((t3)+3)*576+((s+64))) : "v8", "memory");
        asm volatile("vle32.v v9, (%0)" :: "r"(out+((t3)+4)*576+((s+64))) : "v9", "memory");
        asm volatile("vle32.v v10, (%0)" :: "r"(out+((t3)+0)*576+((s+128))) : "v10", "memory");
        asm volatile("vle32.v v11, (%0)" :: "r"(out+((t3)+1)*576+((s+128))) : "v11", "memory");
        asm volatile("vle32.v v12, (%0)" :: "r"(out+((t3)+2)*576+((s+128))) : "v12", "memory");
        asm volatile("vle32.v v13, (%0)" :: "r"(out+((t3)+3)*576+((s+128))) : "v13", "memory");
        asm volatile("vle32.v v14, (%0)" :: "r"(out+((t3)+4)*576+((s+128))) : "v14", "memory");
        asm volatile("vle32.v v15, (%0)" :: "r"(out+((t3)+0)*576+((s+192))) : "v15", "memory");
        asm volatile("vle32.v v16, (%0)" :: "r"(out+((t3)+1)*576+((s+192))) : "v16", "memory");
        asm volatile("vle32.v v17, (%0)" :: "r"(out+((t3)+2)*576+((s+192))) : "v17", "memory");
        asm volatile("vle32.v v18, (%0)" :: "r"(out+((t3)+3)*576+((s+192))) : "v18", "memory");
        asm volatile("vle32.v v19, (%0)" :: "r"(out+((t3)+4)*576+((s+192))) : "v19", "memory");
      }
      for(t4=8 * t2;t4<=((8 * t2) + 7);t4++) {
        for(q=0;q+1<256;q+=2) {
          asm volatile("vle32.v v22, (%0)\n\tvluxei32.v v20, (%1), v22" :: "r"(offsets+(q+0)*576+(s)), "r"(xp+(t4)*20736) : "v22", "v20", "memory");
          asm volatile("vfmacc.vf v0, %0, v20" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+0]) : "v0");
          asm volatile("vle32.v v22, (%0)\n\tvluxei32.v v21, (%1), v22" :: "r"(offsets+(q+1)*576+(s)), "r"(xp+(t4)*20736) : "v22", "v21", "memory");
          asm volatile("vfmacc.vf v1, %0, v20" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+0]) : "v1");
          asm volatile("vfmacc.vf v2, %0, v20" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+0]) : "v2");
          asm volatile("vfmacc.vf v3, %0, v20" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+0]) : "v3");
          asm volatile("vfmacc.vf v4, %0, v20" :: "f"(dy[(((t4)*64+(t3)+4)*256)+q+0]) : "v4");
          asm volatile("vfmacc.vf v0, %0, v21" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+1]) : "v0");
          asm volatile("vfmacc.vf v1, %0, v21" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+1]) : "v1");
          asm volatile("vfmacc.vf v2, %0, v21" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+1]) : "v2");
          asm volatile("vfmacc.vf v3, %0, v21" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+1]) : "v3");
          asm volatile("vfmacc.vf v4, %0, v21" :: "f"(dy[(((t4)*64+(t3)+4)*256)+q+1]) : "v4");
          asm volatile("vle32.v v22, (%0)\n\tvluxei32.v v20, (%1), v22" :: "r"(offsets+(q+0)*576+((s+64))), "r"(xp+(t4)*20736) : "v22", "v20", "memory");
          asm volatile("vfmacc.vf v5, %0, v20" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+0]) : "v5");
          asm volatile("vle32.v v22, (%0)\n\tvluxei32.v v21, (%1), v22" :: "r"(offsets+(q+1)*576+((s+64))), "r"(xp+(t4)*20736) : "v22", "v21", "memory");
          asm volatile("vfmacc.vf v6, %0, v20" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+0]) : "v6");
          asm volatile("vfmacc.vf v7, %0, v20" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+0]) : "v7");
          asm volatile("vfmacc.vf v8, %0, v20" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+0]) : "v8");
          asm volatile("vfmacc.vf v9, %0, v20" :: "f"(dy[(((t4)*64+(t3)+4)*256)+q+0]) : "v9");
          asm volatile("vfmacc.vf v5, %0, v21" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+1]) : "v5");
          asm volatile("vfmacc.vf v6, %0, v21" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+1]) : "v6");
          asm volatile("vfmacc.vf v7, %0, v21" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+1]) : "v7");
          asm volatile("vfmacc.vf v8, %0, v21" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+1]) : "v8");
          asm volatile("vfmacc.vf v9, %0, v21" :: "f"(dy[(((t4)*64+(t3)+4)*256)+q+1]) : "v9");
          asm volatile("vle32.v v22, (%0)\n\tvluxei32.v v20, (%1), v22" :: "r"(offsets+(q+0)*576+((s+128))), "r"(xp+(t4)*20736) : "v22", "v20", "memory");
          asm volatile("vfmacc.vf v10, %0, v20" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+0]) : "v10");
          asm volatile("vle32.v v22, (%0)\n\tvluxei32.v v21, (%1), v22" :: "r"(offsets+(q+1)*576+((s+128))), "r"(xp+(t4)*20736) : "v22", "v21", "memory");
          asm volatile("vfmacc.vf v11, %0, v20" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+0]) : "v11");
          asm volatile("vfmacc.vf v12, %0, v20" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+0]) : "v12");
          asm volatile("vfmacc.vf v13, %0, v20" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+0]) : "v13");
          asm volatile("vfmacc.vf v14, %0, v20" :: "f"(dy[(((t4)*64+(t3)+4)*256)+q+0]) : "v14");
          asm volatile("vfmacc.vf v10, %0, v21" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+1]) : "v10");
          asm volatile("vfmacc.vf v11, %0, v21" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+1]) : "v11");
          asm volatile("vfmacc.vf v12, %0, v21" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+1]) : "v12");
          asm volatile("vfmacc.vf v13, %0, v21" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+1]) : "v13");
          asm volatile("vfmacc.vf v14, %0, v21" :: "f"(dy[(((t4)*64+(t3)+4)*256)+q+1]) : "v14");
          asm volatile("vle32.v v22, (%0)\n\tvluxei32.v v20, (%1), v22" :: "r"(offsets+(q+0)*576+((s+192))), "r"(xp+(t4)*20736) : "v22", "v20", "memory");
          asm volatile("vfmacc.vf v15, %0, v20" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+0]) : "v15");
          asm volatile("vle32.v v22, (%0)\n\tvluxei32.v v21, (%1), v22" :: "r"(offsets+(q+1)*576+((s+192))), "r"(xp+(t4)*20736) : "v22", "v21", "memory");
          asm volatile("vfmacc.vf v16, %0, v20" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+0]) : "v16");
          asm volatile("vfmacc.vf v17, %0, v20" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+0]) : "v17");
          asm volatile("vfmacc.vf v18, %0, v20" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+0]) : "v18");
          asm volatile("vfmacc.vf v19, %0, v20" :: "f"(dy[(((t4)*64+(t3)+4)*256)+q+0]) : "v19");
          asm volatile("vfmacc.vf v15, %0, v21" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+1]) : "v15");
          asm volatile("vfmacc.vf v16, %0, v21" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+1]) : "v16");
          asm volatile("vfmacc.vf v17, %0, v21" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+1]) : "v17");
          asm volatile("vfmacc.vf v18, %0, v21" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+1]) : "v18");
          asm volatile("vfmacc.vf v19, %0, v21" :: "f"(dy[(((t4)*64+(t3)+4)*256)+q+1]) : "v19");
        }
      }
      asm volatile("vse32.v v0, (%0)" :: "r"(out+((t3)+0)*576+(s)) : "memory");
      asm volatile("vse32.v v1, (%0)" :: "r"(out+((t3)+1)*576+(s)) : "memory");
      asm volatile("vse32.v v2, (%0)" :: "r"(out+((t3)+2)*576+(s)) : "memory");
      asm volatile("vse32.v v3, (%0)" :: "r"(out+((t3)+3)*576+(s)) : "memory");
      asm volatile("vse32.v v4, (%0)" :: "r"(out+((t3)+4)*576+(s)) : "memory");
      asm volatile("vse32.v v5, (%0)" :: "r"(out+((t3)+0)*576+((s+64))) : "memory");
      asm volatile("vse32.v v6, (%0)" :: "r"(out+((t3)+1)*576+((s+64))) : "memory");
      asm volatile("vse32.v v7, (%0)" :: "r"(out+((t3)+2)*576+((s+64))) : "memory");
      asm volatile("vse32.v v8, (%0)" :: "r"(out+((t3)+3)*576+((s+64))) : "memory");
      asm volatile("vse32.v v9, (%0)" :: "r"(out+((t3)+4)*576+((s+64))) : "memory");
      asm volatile("vse32.v v10, (%0)" :: "r"(out+((t3)+0)*576+((s+128))) : "memory");
      asm volatile("vse32.v v11, (%0)" :: "r"(out+((t3)+1)*576+((s+128))) : "memory");
      asm volatile("vse32.v v12, (%0)" :: "r"(out+((t3)+2)*576+((s+128))) : "memory");
      asm volatile("vse32.v v13, (%0)" :: "r"(out+((t3)+3)*576+((s+128))) : "memory");
      asm volatile("vse32.v v14, (%0)" :: "r"(out+((t3)+4)*576+((s+128))) : "memory");
      asm volatile("vse32.v v15, (%0)" :: "r"(out+((t3)+0)*576+((s+192))) : "memory");
      asm volatile("vse32.v v16, (%0)" :: "r"(out+((t3)+1)*576+((s+192))) : "memory");
      asm volatile("vse32.v v17, (%0)" :: "r"(out+((t3)+2)*576+((s+192))) : "memory");
      asm volatile("vse32.v v18, (%0)" :: "r"(out+((t3)+3)*576+((s+192))) : "memory");
      asm volatile("vse32.v v19, (%0)" :: "r"(out+((t3)+4)*576+((s+192))) : "memory");
    }
    t3=(0)+60;
    {
      for(s=0;s+320<=full_width;s+=320) {
        if((8 * t2)==0) {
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
        } else {
          asm volatile("vle32.v v0, (%0)" :: "r"(out+((t3)+0)*576+(s)) : "v0", "memory");
          asm volatile("vle32.v v1, (%0)" :: "r"(out+((t3)+1)*576+(s)) : "v1", "memory");
          asm volatile("vle32.v v2, (%0)" :: "r"(out+((t3)+2)*576+(s)) : "v2", "memory");
          asm volatile("vle32.v v3, (%0)" :: "r"(out+((t3)+3)*576+(s)) : "v3", "memory");
          asm volatile("vle32.v v4, (%0)" :: "r"(out+((t3)+0)*576+((s+64))) : "v4", "memory");
          asm volatile("vle32.v v5, (%0)" :: "r"(out+((t3)+1)*576+((s+64))) : "v5", "memory");
          asm volatile("vle32.v v6, (%0)" :: "r"(out+((t3)+2)*576+((s+64))) : "v6", "memory");
          asm volatile("vle32.v v7, (%0)" :: "r"(out+((t3)+3)*576+((s+64))) : "v7", "memory");
          asm volatile("vle32.v v8, (%0)" :: "r"(out+((t3)+0)*576+((s+128))) : "v8", "memory");
          asm volatile("vle32.v v9, (%0)" :: "r"(out+((t3)+1)*576+((s+128))) : "v9", "memory");
          asm volatile("vle32.v v10, (%0)" :: "r"(out+((t3)+2)*576+((s+128))) : "v10", "memory");
          asm volatile("vle32.v v11, (%0)" :: "r"(out+((t3)+3)*576+((s+128))) : "v11", "memory");
          asm volatile("vle32.v v12, (%0)" :: "r"(out+((t3)+0)*576+((s+192))) : "v12", "memory");
          asm volatile("vle32.v v13, (%0)" :: "r"(out+((t3)+1)*576+((s+192))) : "v13", "memory");
          asm volatile("vle32.v v14, (%0)" :: "r"(out+((t3)+2)*576+((s+192))) : "v14", "memory");
          asm volatile("vle32.v v15, (%0)" :: "r"(out+((t3)+3)*576+((s+192))) : "v15", "memory");
          asm volatile("vle32.v v16, (%0)" :: "r"(out+((t3)+0)*576+((s+256))) : "v16", "memory");
          asm volatile("vle32.v v17, (%0)" :: "r"(out+((t3)+1)*576+((s+256))) : "v17", "memory");
          asm volatile("vle32.v v18, (%0)" :: "r"(out+((t3)+2)*576+((s+256))) : "v18", "memory");
          asm volatile("vle32.v v19, (%0)" :: "r"(out+((t3)+3)*576+((s+256))) : "v19", "memory");
        }
        for(t4=8 * t2;t4<=((8 * t2) + 7);t4++) {
          for(q=0;q+1<256;q+=2) {
            asm volatile("vle32.v v22, (%0)\n\tvluxei32.v v20, (%1), v22" :: "r"(offsets+(q+0)*576+(s)), "r"(xp+(t4)*20736) : "v22", "v20", "memory");
            asm volatile("vfmacc.vf v0, %0, v20" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+0]) : "v0");
            asm volatile("vle32.v v22, (%0)\n\tvluxei32.v v21, (%1), v22" :: "r"(offsets+(q+1)*576+(s)), "r"(xp+(t4)*20736) : "v22", "v21", "memory");
            asm volatile("vfmacc.vf v1, %0, v20" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+0]) : "v1");
            asm volatile("vfmacc.vf v2, %0, v20" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+0]) : "v2");
            asm volatile("vfmacc.vf v3, %0, v20" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+0]) : "v3");
            asm volatile("vfmacc.vf v0, %0, v21" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+1]) : "v0");
            asm volatile("vfmacc.vf v1, %0, v21" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+1]) : "v1");
            asm volatile("vfmacc.vf v2, %0, v21" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+1]) : "v2");
            asm volatile("vfmacc.vf v3, %0, v21" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+1]) : "v3");
            asm volatile("vle32.v v22, (%0)\n\tvluxei32.v v20, (%1), v22" :: "r"(offsets+(q+0)*576+((s+64))), "r"(xp+(t4)*20736) : "v22", "v20", "memory");
            asm volatile("vfmacc.vf v4, %0, v20" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+0]) : "v4");
            asm volatile("vle32.v v22, (%0)\n\tvluxei32.v v21, (%1), v22" :: "r"(offsets+(q+1)*576+((s+64))), "r"(xp+(t4)*20736) : "v22", "v21", "memory");
            asm volatile("vfmacc.vf v5, %0, v20" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+0]) : "v5");
            asm volatile("vfmacc.vf v6, %0, v20" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+0]) : "v6");
            asm volatile("vfmacc.vf v7, %0, v20" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+0]) : "v7");
            asm volatile("vfmacc.vf v4, %0, v21" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+1]) : "v4");
            asm volatile("vfmacc.vf v5, %0, v21" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+1]) : "v5");
            asm volatile("vfmacc.vf v6, %0, v21" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+1]) : "v6");
            asm volatile("vfmacc.vf v7, %0, v21" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+1]) : "v7");
            asm volatile("vle32.v v22, (%0)\n\tvluxei32.v v20, (%1), v22" :: "r"(offsets+(q+0)*576+((s+128))), "r"(xp+(t4)*20736) : "v22", "v20", "memory");
            asm volatile("vfmacc.vf v8, %0, v20" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+0]) : "v8");
            asm volatile("vle32.v v22, (%0)\n\tvluxei32.v v21, (%1), v22" :: "r"(offsets+(q+1)*576+((s+128))), "r"(xp+(t4)*20736) : "v22", "v21", "memory");
            asm volatile("vfmacc.vf v9, %0, v20" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+0]) : "v9");
            asm volatile("vfmacc.vf v10, %0, v20" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+0]) : "v10");
            asm volatile("vfmacc.vf v11, %0, v20" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+0]) : "v11");
            asm volatile("vfmacc.vf v8, %0, v21" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+1]) : "v8");
            asm volatile("vfmacc.vf v9, %0, v21" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+1]) : "v9");
            asm volatile("vfmacc.vf v10, %0, v21" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+1]) : "v10");
            asm volatile("vfmacc.vf v11, %0, v21" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+1]) : "v11");
            asm volatile("vle32.v v22, (%0)\n\tvluxei32.v v20, (%1), v22" :: "r"(offsets+(q+0)*576+((s+192))), "r"(xp+(t4)*20736) : "v22", "v20", "memory");
            asm volatile("vfmacc.vf v12, %0, v20" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+0]) : "v12");
            asm volatile("vle32.v v22, (%0)\n\tvluxei32.v v21, (%1), v22" :: "r"(offsets+(q+1)*576+((s+192))), "r"(xp+(t4)*20736) : "v22", "v21", "memory");
            asm volatile("vfmacc.vf v13, %0, v20" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+0]) : "v13");
            asm volatile("vfmacc.vf v14, %0, v20" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+0]) : "v14");
            asm volatile("vfmacc.vf v15, %0, v20" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+0]) : "v15");
            asm volatile("vfmacc.vf v12, %0, v21" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+1]) : "v12");
            asm volatile("vfmacc.vf v13, %0, v21" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+1]) : "v13");
            asm volatile("vfmacc.vf v14, %0, v21" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+1]) : "v14");
            asm volatile("vfmacc.vf v15, %0, v21" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+1]) : "v15");
            asm volatile("vle32.v v22, (%0)\n\tvluxei32.v v20, (%1), v22" :: "r"(offsets+(q+0)*576+((s+256))), "r"(xp+(t4)*20736) : "v22", "v20", "memory");
            asm volatile("vfmacc.vf v16, %0, v20" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+0]) : "v16");
            asm volatile("vle32.v v22, (%0)\n\tvluxei32.v v21, (%1), v22" :: "r"(offsets+(q+1)*576+((s+256))), "r"(xp+(t4)*20736) : "v22", "v21", "memory");
            asm volatile("vfmacc.vf v17, %0, v20" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+0]) : "v17");
            asm volatile("vfmacc.vf v18, %0, v20" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+0]) : "v18");
            asm volatile("vfmacc.vf v19, %0, v20" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+0]) : "v19");
            asm volatile("vfmacc.vf v16, %0, v21" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+1]) : "v16");
            asm volatile("vfmacc.vf v17, %0, v21" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+1]) : "v17");
            asm volatile("vfmacc.vf v18, %0, v21" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+1]) : "v18");
            asm volatile("vfmacc.vf v19, %0, v21" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+1]) : "v19");
          }
        }
        asm volatile("vse32.v v0, (%0)" :: "r"(out+((t3)+0)*576+(s)) : "memory");
        asm volatile("vse32.v v1, (%0)" :: "r"(out+((t3)+1)*576+(s)) : "memory");
        asm volatile("vse32.v v2, (%0)" :: "r"(out+((t3)+2)*576+(s)) : "memory");
        asm volatile("vse32.v v3, (%0)" :: "r"(out+((t3)+3)*576+(s)) : "memory");
        asm volatile("vse32.v v4, (%0)" :: "r"(out+((t3)+0)*576+((s+64))) : "memory");
        asm volatile("vse32.v v5, (%0)" :: "r"(out+((t3)+1)*576+((s+64))) : "memory");
        asm volatile("vse32.v v6, (%0)" :: "r"(out+((t3)+2)*576+((s+64))) : "memory");
        asm volatile("vse32.v v7, (%0)" :: "r"(out+((t3)+3)*576+((s+64))) : "memory");
        asm volatile("vse32.v v8, (%0)" :: "r"(out+((t3)+0)*576+((s+128))) : "memory");
        asm volatile("vse32.v v9, (%0)" :: "r"(out+((t3)+1)*576+((s+128))) : "memory");
        asm volatile("vse32.v v10, (%0)" :: "r"(out+((t3)+2)*576+((s+128))) : "memory");
        asm volatile("vse32.v v11, (%0)" :: "r"(out+((t3)+3)*576+((s+128))) : "memory");
        asm volatile("vse32.v v12, (%0)" :: "r"(out+((t3)+0)*576+((s+192))) : "memory");
        asm volatile("vse32.v v13, (%0)" :: "r"(out+((t3)+1)*576+((s+192))) : "memory");
        asm volatile("vse32.v v14, (%0)" :: "r"(out+((t3)+2)*576+((s+192))) : "memory");
        asm volatile("vse32.v v15, (%0)" :: "r"(out+((t3)+3)*576+((s+192))) : "memory");
        asm volatile("vse32.v v16, (%0)" :: "r"(out+((t3)+0)*576+((s+256))) : "memory");
        asm volatile("vse32.v v17, (%0)" :: "r"(out+((t3)+1)*576+((s+256))) : "memory");
        asm volatile("vse32.v v18, (%0)" :: "r"(out+((t3)+2)*576+((s+256))) : "memory");
        asm volatile("vse32.v v19, (%0)" :: "r"(out+((t3)+3)*576+((s+256))) : "memory");
      }
      s=320;
      if((8 * t2)==0) {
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
      } else {
        asm volatile("vle32.v v0, (%0)" :: "r"(out+((t3)+0)*576+(s)) : "v0", "memory");
        asm volatile("vle32.v v1, (%0)" :: "r"(out+((t3)+1)*576+(s)) : "v1", "memory");
        asm volatile("vle32.v v2, (%0)" :: "r"(out+((t3)+2)*576+(s)) : "v2", "memory");
        asm volatile("vle32.v v3, (%0)" :: "r"(out+((t3)+3)*576+(s)) : "v3", "memory");
        asm volatile("vle32.v v4, (%0)" :: "r"(out+((t3)+0)*576+((s+64))) : "v4", "memory");
        asm volatile("vle32.v v5, (%0)" :: "r"(out+((t3)+1)*576+((s+64))) : "v5", "memory");
        asm volatile("vle32.v v6, (%0)" :: "r"(out+((t3)+2)*576+((s+64))) : "v6", "memory");
        asm volatile("vle32.v v7, (%0)" :: "r"(out+((t3)+3)*576+((s+64))) : "v7", "memory");
        asm volatile("vle32.v v8, (%0)" :: "r"(out+((t3)+0)*576+((s+128))) : "v8", "memory");
        asm volatile("vle32.v v9, (%0)" :: "r"(out+((t3)+1)*576+((s+128))) : "v9", "memory");
        asm volatile("vle32.v v10, (%0)" :: "r"(out+((t3)+2)*576+((s+128))) : "v10", "memory");
        asm volatile("vle32.v v11, (%0)" :: "r"(out+((t3)+3)*576+((s+128))) : "v11", "memory");
        asm volatile("vle32.v v12, (%0)" :: "r"(out+((t3)+0)*576+((s+192))) : "v12", "memory");
        asm volatile("vle32.v v13, (%0)" :: "r"(out+((t3)+1)*576+((s+192))) : "v13", "memory");
        asm volatile("vle32.v v14, (%0)" :: "r"(out+((t3)+2)*576+((s+192))) : "v14", "memory");
        asm volatile("vle32.v v15, (%0)" :: "r"(out+((t3)+3)*576+((s+192))) : "v15", "memory");
      }
      for(t4=8 * t2;t4<=((8 * t2) + 7);t4++) {
        for(q=0;q+1<256;q+=2) {
          asm volatile("vle32.v v18, (%0)\n\tvluxei32.v v16, (%1), v18" :: "r"(offsets+(q+0)*576+(s)), "r"(xp+(t4)*20736) : "v18", "v16", "memory");
          asm volatile("vfmacc.vf v0, %0, v16" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+0]) : "v0");
          asm volatile("vle32.v v18, (%0)\n\tvluxei32.v v17, (%1), v18" :: "r"(offsets+(q+1)*576+(s)), "r"(xp+(t4)*20736) : "v18", "v17", "memory");
          asm volatile("vfmacc.vf v1, %0, v16" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+0]) : "v1");
          asm volatile("vfmacc.vf v2, %0, v16" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+0]) : "v2");
          asm volatile("vfmacc.vf v3, %0, v16" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+0]) : "v3");
          asm volatile("vfmacc.vf v0, %0, v17" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+1]) : "v0");
          asm volatile("vfmacc.vf v1, %0, v17" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+1]) : "v1");
          asm volatile("vfmacc.vf v2, %0, v17" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+1]) : "v2");
          asm volatile("vfmacc.vf v3, %0, v17" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+1]) : "v3");
          asm volatile("vle32.v v18, (%0)\n\tvluxei32.v v16, (%1), v18" :: "r"(offsets+(q+0)*576+((s+64))), "r"(xp+(t4)*20736) : "v18", "v16", "memory");
          asm volatile("vfmacc.vf v4, %0, v16" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+0]) : "v4");
          asm volatile("vle32.v v18, (%0)\n\tvluxei32.v v17, (%1), v18" :: "r"(offsets+(q+1)*576+((s+64))), "r"(xp+(t4)*20736) : "v18", "v17", "memory");
          asm volatile("vfmacc.vf v5, %0, v16" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+0]) : "v5");
          asm volatile("vfmacc.vf v6, %0, v16" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+0]) : "v6");
          asm volatile("vfmacc.vf v7, %0, v16" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+0]) : "v7");
          asm volatile("vfmacc.vf v4, %0, v17" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+1]) : "v4");
          asm volatile("vfmacc.vf v5, %0, v17" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+1]) : "v5");
          asm volatile("vfmacc.vf v6, %0, v17" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+1]) : "v6");
          asm volatile("vfmacc.vf v7, %0, v17" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+1]) : "v7");
          asm volatile("vle32.v v18, (%0)\n\tvluxei32.v v16, (%1), v18" :: "r"(offsets+(q+0)*576+((s+128))), "r"(xp+(t4)*20736) : "v18", "v16", "memory");
          asm volatile("vfmacc.vf v8, %0, v16" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+0]) : "v8");
          asm volatile("vle32.v v18, (%0)\n\tvluxei32.v v17, (%1), v18" :: "r"(offsets+(q+1)*576+((s+128))), "r"(xp+(t4)*20736) : "v18", "v17", "memory");
          asm volatile("vfmacc.vf v9, %0, v16" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+0]) : "v9");
          asm volatile("vfmacc.vf v10, %0, v16" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+0]) : "v10");
          asm volatile("vfmacc.vf v11, %0, v16" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+0]) : "v11");
          asm volatile("vfmacc.vf v8, %0, v17" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+1]) : "v8");
          asm volatile("vfmacc.vf v9, %0, v17" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+1]) : "v9");
          asm volatile("vfmacc.vf v10, %0, v17" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+1]) : "v10");
          asm volatile("vfmacc.vf v11, %0, v17" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+1]) : "v11");
          asm volatile("vle32.v v18, (%0)\n\tvluxei32.v v16, (%1), v18" :: "r"(offsets+(q+0)*576+((s+192))), "r"(xp+(t4)*20736) : "v18", "v16", "memory");
          asm volatile("vfmacc.vf v12, %0, v16" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+0]) : "v12");
          asm volatile("vle32.v v18, (%0)\n\tvluxei32.v v17, (%1), v18" :: "r"(offsets+(q+1)*576+((s+192))), "r"(xp+(t4)*20736) : "v18", "v17", "memory");
          asm volatile("vfmacc.vf v13, %0, v16" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+0]) : "v13");
          asm volatile("vfmacc.vf v14, %0, v16" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+0]) : "v14");
          asm volatile("vfmacc.vf v15, %0, v16" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+0]) : "v15");
          asm volatile("vfmacc.vf v12, %0, v17" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+1]) : "v12");
          asm volatile("vfmacc.vf v13, %0, v17" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+1]) : "v13");
          asm volatile("vfmacc.vf v14, %0, v17" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+1]) : "v14");
          asm volatile("vfmacc.vf v15, %0, v17" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+1]) : "v15");
        }
      }
      asm volatile("vse32.v v0, (%0)" :: "r"(out+((t3)+0)*576+(s)) : "memory");
      asm volatile("vse32.v v1, (%0)" :: "r"(out+((t3)+1)*576+(s)) : "memory");
      asm volatile("vse32.v v2, (%0)" :: "r"(out+((t3)+2)*576+(s)) : "memory");
      asm volatile("vse32.v v3, (%0)" :: "r"(out+((t3)+3)*576+(s)) : "memory");
      asm volatile("vse32.v v4, (%0)" :: "r"(out+((t3)+0)*576+((s+64))) : "memory");
      asm volatile("vse32.v v5, (%0)" :: "r"(out+((t3)+1)*576+((s+64))) : "memory");
      asm volatile("vse32.v v6, (%0)" :: "r"(out+((t3)+2)*576+((s+64))) : "memory");
      asm volatile("vse32.v v7, (%0)" :: "r"(out+((t3)+3)*576+((s+64))) : "memory");
      asm volatile("vse32.v v8, (%0)" :: "r"(out+((t3)+0)*576+((s+128))) : "memory");
      asm volatile("vse32.v v9, (%0)" :: "r"(out+((t3)+1)*576+((s+128))) : "memory");
      asm volatile("vse32.v v10, (%0)" :: "r"(out+((t3)+2)*576+((s+128))) : "memory");
      asm volatile("vse32.v v11, (%0)" :: "r"(out+((t3)+3)*576+((s+128))) : "memory");
      asm volatile("vse32.v v12, (%0)" :: "r"(out+((t3)+0)*576+((s+192))) : "memory");
      asm volatile("vse32.v v13, (%0)" :: "r"(out+((t3)+1)*576+((s+192))) : "memory");
      asm volatile("vse32.v v14, (%0)" :: "r"(out+((t3)+2)*576+((s+192))) : "memory");
      asm volatile("vse32.v v15, (%0)" :: "r"(out+((t3)+3)*576+((s+192))) : "memory");
    }
  }
  if(element_tail) {
    asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(element_tail) : "memory");
  for(t2=0;t2<=(3);t2++) {
    for(t3=0;t3+4<=(63);t3+=5) {
      s=full_width;
      if((8 * t2)==0) {
        asm volatile("vmv.v.i v0, 0" ::: "v0");
        asm volatile("vmv.v.i v1, 0" ::: "v1");
        asm volatile("vmv.v.i v2, 0" ::: "v2");
        asm volatile("vmv.v.i v3, 0" ::: "v3");
        asm volatile("vmv.v.i v4, 0" ::: "v4");
      } else {
        asm volatile("vle32.v v0, (%0)" :: "r"(out+((t3)+0)*576+(s)) : "v0", "memory");
        asm volatile("vle32.v v1, (%0)" :: "r"(out+((t3)+1)*576+(s)) : "v1", "memory");
        asm volatile("vle32.v v2, (%0)" :: "r"(out+((t3)+2)*576+(s)) : "v2", "memory");
        asm volatile("vle32.v v3, (%0)" :: "r"(out+((t3)+3)*576+(s)) : "v3", "memory");
        asm volatile("vle32.v v4, (%0)" :: "r"(out+((t3)+4)*576+(s)) : "v4", "memory");
      }
      for(t4=8 * t2;t4<=((8 * t2) + 7);t4++) {
        for(q=0;q+1<256;q+=2) {
          asm volatile("vle32.v v7, (%0)\n\tvluxei32.v v5, (%1), v7" :: "r"(offsets+(q+0)*576+(s)), "r"(xp+(t4)*20736) : "v7", "v5", "memory");
          asm volatile("vfmacc.vf v0, %0, v5" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+0]) : "v0");
          asm volatile("vle32.v v7, (%0)\n\tvluxei32.v v6, (%1), v7" :: "r"(offsets+(q+1)*576+(s)), "r"(xp+(t4)*20736) : "v7", "v6", "memory");
          asm volatile("vfmacc.vf v1, %0, v5" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+0]) : "v1");
          asm volatile("vfmacc.vf v2, %0, v5" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+0]) : "v2");
          asm volatile("vfmacc.vf v3, %0, v5" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+0]) : "v3");
          asm volatile("vfmacc.vf v4, %0, v5" :: "f"(dy[(((t4)*64+(t3)+4)*256)+q+0]) : "v4");
          asm volatile("vfmacc.vf v0, %0, v6" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+1]) : "v0");
          asm volatile("vfmacc.vf v1, %0, v6" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+1]) : "v1");
          asm volatile("vfmacc.vf v2, %0, v6" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+1]) : "v2");
          asm volatile("vfmacc.vf v3, %0, v6" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+1]) : "v3");
          asm volatile("vfmacc.vf v4, %0, v6" :: "f"(dy[(((t4)*64+(t3)+4)*256)+q+1]) : "v4");
        }
      }
      asm volatile("vse32.v v0, (%0)" :: "r"(out+((t3)+0)*576+(s)) : "memory");
      asm volatile("vse32.v v1, (%0)" :: "r"(out+((t3)+1)*576+(s)) : "memory");
      asm volatile("vse32.v v2, (%0)" :: "r"(out+((t3)+2)*576+(s)) : "memory");
      asm volatile("vse32.v v3, (%0)" :: "r"(out+((t3)+3)*576+(s)) : "memory");
      asm volatile("vse32.v v4, (%0)" :: "r"(out+((t3)+4)*576+(s)) : "memory");
    }
    t3=(0)+60;
    {
      s=full_width;
      if((8 * t2)==0) {
        asm volatile("vmv.v.i v0, 0" ::: "v0");
        asm volatile("vmv.v.i v1, 0" ::: "v1");
        asm volatile("vmv.v.i v2, 0" ::: "v2");
        asm volatile("vmv.v.i v3, 0" ::: "v3");
      } else {
        asm volatile("vle32.v v0, (%0)" :: "r"(out+((t3)+0)*576+(s)) : "v0", "memory");
        asm volatile("vle32.v v1, (%0)" :: "r"(out+((t3)+1)*576+(s)) : "v1", "memory");
        asm volatile("vle32.v v2, (%0)" :: "r"(out+((t3)+2)*576+(s)) : "v2", "memory");
        asm volatile("vle32.v v3, (%0)" :: "r"(out+((t3)+3)*576+(s)) : "v3", "memory");
      }
      for(t4=8 * t2;t4<=((8 * t2) + 7);t4++) {
        for(q=0;q+1<256;q+=2) {
          asm volatile("vle32.v v6, (%0)\n\tvluxei32.v v4, (%1), v6" :: "r"(offsets+(q+0)*576+(s)), "r"(xp+(t4)*20736) : "v6", "v4", "memory");
          asm volatile("vfmacc.vf v0, %0, v4" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+0]) : "v0");
          asm volatile("vle32.v v6, (%0)\n\tvluxei32.v v5, (%1), v6" :: "r"(offsets+(q+1)*576+(s)), "r"(xp+(t4)*20736) : "v6", "v5", "memory");
          asm volatile("vfmacc.vf v1, %0, v4" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+0]) : "v1");
          asm volatile("vfmacc.vf v2, %0, v4" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+0]) : "v2");
          asm volatile("vfmacc.vf v3, %0, v4" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+0]) : "v3");
          asm volatile("vfmacc.vf v0, %0, v5" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+1]) : "v0");
          asm volatile("vfmacc.vf v1, %0, v5" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+1]) : "v1");
          asm volatile("vfmacc.vf v2, %0, v5" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+1]) : "v2");
          asm volatile("vfmacc.vf v3, %0, v5" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+1]) : "v3");
        }
      }
      asm volatile("vse32.v v0, (%0)" :: "r"(out+((t3)+0)*576+(s)) : "memory");
      asm volatile("vse32.v v1, (%0)" :: "r"(out+((t3)+1)*576+(s)) : "memory");
      asm volatile("vse32.v v2, (%0)" :: "r"(out+((t3)+2)*576+(s)) : "memory");
      asm volatile("vse32.v v3, (%0)" :: "r"(out+((t3)+3)*576+(s)) : "memory");
    }
  }
  }
}
