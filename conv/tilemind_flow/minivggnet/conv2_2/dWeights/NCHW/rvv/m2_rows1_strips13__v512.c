/* Generated from verified Pluto cache loops; FC1-style gather blocking. */
#include <stddef.h>
#include <stdint.h>
void conv2_2_dweights_v512_m2_uk1_uvd13_upq2_db_gather(const float *xp,const float *dy,const uint32_t *offsets,float *out) {
  int t2,t3,t4;
  size_t s,q,vl;
  asm volatile("vsetvli %0, %1, e32, m2, ta, ma" : "=r"(vl) : "r"((size_t)32) : "memory");
  size_t full_width=576/vl*vl, element_tail=576-full_width;
  for(t2=0;t2<=(3);t2++) {
    for(t3=0;t3+0<=(63);t3+=1) {
      for(s=0;s+416<=full_width;s+=416) {
        if((8 * t2)==0) {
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
          asm volatile("vle32.v v0, (%0)" :: "r"(out+((t3)+0)*576+(s)) : "v0", "v1", "memory");
          asm volatile("vle32.v v2, (%0)" :: "r"(out+((t3)+0)*576+((s+32))) : "v2", "v3", "memory");
          asm volatile("vle32.v v4, (%0)" :: "r"(out+((t3)+0)*576+((s+64))) : "v4", "v5", "memory");
          asm volatile("vle32.v v6, (%0)" :: "r"(out+((t3)+0)*576+((s+96))) : "v6", "v7", "memory");
          asm volatile("vle32.v v8, (%0)" :: "r"(out+((t3)+0)*576+((s+128))) : "v8", "v9", "memory");
          asm volatile("vle32.v v10, (%0)" :: "r"(out+((t3)+0)*576+((s+160))) : "v10", "v11", "memory");
          asm volatile("vle32.v v12, (%0)" :: "r"(out+((t3)+0)*576+((s+192))) : "v12", "v13", "memory");
          asm volatile("vle32.v v14, (%0)" :: "r"(out+((t3)+0)*576+((s+224))) : "v14", "v15", "memory");
          asm volatile("vle32.v v16, (%0)" :: "r"(out+((t3)+0)*576+((s+256))) : "v16", "v17", "memory");
          asm volatile("vle32.v v18, (%0)" :: "r"(out+((t3)+0)*576+((s+288))) : "v18", "v19", "memory");
          asm volatile("vle32.v v20, (%0)" :: "r"(out+((t3)+0)*576+((s+320))) : "v20", "v21", "memory");
          asm volatile("vle32.v v22, (%0)" :: "r"(out+((t3)+0)*576+((s+352))) : "v22", "v23", "memory");
          asm volatile("vle32.v v24, (%0)" :: "r"(out+((t3)+0)*576+((s+384))) : "v24", "v25", "memory");
        }
        for(t4=8 * t2;t4<=((8 * t2) + 7);t4++) {
          for(q=0;q+1<256;q+=2) {
            asm volatile("vle32.v v30, (%0)\n\tvluxei32.v v26, (%1), v30" :: "r"(offsets+(q+0)*576+(s)), "r"(xp+(t4)*20736) : "v30", "v31", "v26", "v27", "memory");
            asm volatile("vfmacc.vf v0, %0, v26" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+0]) : "v0", "v1");
            asm volatile("vle32.v v30, (%0)\n\tvluxei32.v v28, (%1), v30" :: "r"(offsets+(q+1)*576+(s)), "r"(xp+(t4)*20736) : "v30", "v31", "v28", "v29", "memory");
            asm volatile("vfmacc.vf v0, %0, v28" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+1]) : "v0", "v1");
            asm volatile("vle32.v v30, (%0)\n\tvluxei32.v v26, (%1), v30" :: "r"(offsets+(q+0)*576+((s+32))), "r"(xp+(t4)*20736) : "v30", "v31", "v26", "v27", "memory");
            asm volatile("vfmacc.vf v2, %0, v26" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+0]) : "v2", "v3");
            asm volatile("vle32.v v30, (%0)\n\tvluxei32.v v28, (%1), v30" :: "r"(offsets+(q+1)*576+((s+32))), "r"(xp+(t4)*20736) : "v30", "v31", "v28", "v29", "memory");
            asm volatile("vfmacc.vf v2, %0, v28" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+1]) : "v2", "v3");
            asm volatile("vle32.v v30, (%0)\n\tvluxei32.v v26, (%1), v30" :: "r"(offsets+(q+0)*576+((s+64))), "r"(xp+(t4)*20736) : "v30", "v31", "v26", "v27", "memory");
            asm volatile("vfmacc.vf v4, %0, v26" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+0]) : "v4", "v5");
            asm volatile("vle32.v v30, (%0)\n\tvluxei32.v v28, (%1), v30" :: "r"(offsets+(q+1)*576+((s+64))), "r"(xp+(t4)*20736) : "v30", "v31", "v28", "v29", "memory");
            asm volatile("vfmacc.vf v4, %0, v28" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+1]) : "v4", "v5");
            asm volatile("vle32.v v30, (%0)\n\tvluxei32.v v26, (%1), v30" :: "r"(offsets+(q+0)*576+((s+96))), "r"(xp+(t4)*20736) : "v30", "v31", "v26", "v27", "memory");
            asm volatile("vfmacc.vf v6, %0, v26" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+0]) : "v6", "v7");
            asm volatile("vle32.v v30, (%0)\n\tvluxei32.v v28, (%1), v30" :: "r"(offsets+(q+1)*576+((s+96))), "r"(xp+(t4)*20736) : "v30", "v31", "v28", "v29", "memory");
            asm volatile("vfmacc.vf v6, %0, v28" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+1]) : "v6", "v7");
            asm volatile("vle32.v v30, (%0)\n\tvluxei32.v v26, (%1), v30" :: "r"(offsets+(q+0)*576+((s+128))), "r"(xp+(t4)*20736) : "v30", "v31", "v26", "v27", "memory");
            asm volatile("vfmacc.vf v8, %0, v26" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+0]) : "v8", "v9");
            asm volatile("vle32.v v30, (%0)\n\tvluxei32.v v28, (%1), v30" :: "r"(offsets+(q+1)*576+((s+128))), "r"(xp+(t4)*20736) : "v30", "v31", "v28", "v29", "memory");
            asm volatile("vfmacc.vf v8, %0, v28" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+1]) : "v8", "v9");
            asm volatile("vle32.v v30, (%0)\n\tvluxei32.v v26, (%1), v30" :: "r"(offsets+(q+0)*576+((s+160))), "r"(xp+(t4)*20736) : "v30", "v31", "v26", "v27", "memory");
            asm volatile("vfmacc.vf v10, %0, v26" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+0]) : "v10", "v11");
            asm volatile("vle32.v v30, (%0)\n\tvluxei32.v v28, (%1), v30" :: "r"(offsets+(q+1)*576+((s+160))), "r"(xp+(t4)*20736) : "v30", "v31", "v28", "v29", "memory");
            asm volatile("vfmacc.vf v10, %0, v28" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+1]) : "v10", "v11");
            asm volatile("vle32.v v30, (%0)\n\tvluxei32.v v26, (%1), v30" :: "r"(offsets+(q+0)*576+((s+192))), "r"(xp+(t4)*20736) : "v30", "v31", "v26", "v27", "memory");
            asm volatile("vfmacc.vf v12, %0, v26" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+0]) : "v12", "v13");
            asm volatile("vle32.v v30, (%0)\n\tvluxei32.v v28, (%1), v30" :: "r"(offsets+(q+1)*576+((s+192))), "r"(xp+(t4)*20736) : "v30", "v31", "v28", "v29", "memory");
            asm volatile("vfmacc.vf v12, %0, v28" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+1]) : "v12", "v13");
            asm volatile("vle32.v v30, (%0)\n\tvluxei32.v v26, (%1), v30" :: "r"(offsets+(q+0)*576+((s+224))), "r"(xp+(t4)*20736) : "v30", "v31", "v26", "v27", "memory");
            asm volatile("vfmacc.vf v14, %0, v26" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+0]) : "v14", "v15");
            asm volatile("vle32.v v30, (%0)\n\tvluxei32.v v28, (%1), v30" :: "r"(offsets+(q+1)*576+((s+224))), "r"(xp+(t4)*20736) : "v30", "v31", "v28", "v29", "memory");
            asm volatile("vfmacc.vf v14, %0, v28" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+1]) : "v14", "v15");
            asm volatile("vle32.v v30, (%0)\n\tvluxei32.v v26, (%1), v30" :: "r"(offsets+(q+0)*576+((s+256))), "r"(xp+(t4)*20736) : "v30", "v31", "v26", "v27", "memory");
            asm volatile("vfmacc.vf v16, %0, v26" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+0]) : "v16", "v17");
            asm volatile("vle32.v v30, (%0)\n\tvluxei32.v v28, (%1), v30" :: "r"(offsets+(q+1)*576+((s+256))), "r"(xp+(t4)*20736) : "v30", "v31", "v28", "v29", "memory");
            asm volatile("vfmacc.vf v16, %0, v28" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+1]) : "v16", "v17");
            asm volatile("vle32.v v30, (%0)\n\tvluxei32.v v26, (%1), v30" :: "r"(offsets+(q+0)*576+((s+288))), "r"(xp+(t4)*20736) : "v30", "v31", "v26", "v27", "memory");
            asm volatile("vfmacc.vf v18, %0, v26" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+0]) : "v18", "v19");
            asm volatile("vle32.v v30, (%0)\n\tvluxei32.v v28, (%1), v30" :: "r"(offsets+(q+1)*576+((s+288))), "r"(xp+(t4)*20736) : "v30", "v31", "v28", "v29", "memory");
            asm volatile("vfmacc.vf v18, %0, v28" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+1]) : "v18", "v19");
            asm volatile("vle32.v v30, (%0)\n\tvluxei32.v v26, (%1), v30" :: "r"(offsets+(q+0)*576+((s+320))), "r"(xp+(t4)*20736) : "v30", "v31", "v26", "v27", "memory");
            asm volatile("vfmacc.vf v20, %0, v26" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+0]) : "v20", "v21");
            asm volatile("vle32.v v30, (%0)\n\tvluxei32.v v28, (%1), v30" :: "r"(offsets+(q+1)*576+((s+320))), "r"(xp+(t4)*20736) : "v30", "v31", "v28", "v29", "memory");
            asm volatile("vfmacc.vf v20, %0, v28" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+1]) : "v20", "v21");
            asm volatile("vle32.v v30, (%0)\n\tvluxei32.v v26, (%1), v30" :: "r"(offsets+(q+0)*576+((s+352))), "r"(xp+(t4)*20736) : "v30", "v31", "v26", "v27", "memory");
            asm volatile("vfmacc.vf v22, %0, v26" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+0]) : "v22", "v23");
            asm volatile("vle32.v v30, (%0)\n\tvluxei32.v v28, (%1), v30" :: "r"(offsets+(q+1)*576+((s+352))), "r"(xp+(t4)*20736) : "v30", "v31", "v28", "v29", "memory");
            asm volatile("vfmacc.vf v22, %0, v28" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+1]) : "v22", "v23");
            asm volatile("vle32.v v30, (%0)\n\tvluxei32.v v26, (%1), v30" :: "r"(offsets+(q+0)*576+((s+384))), "r"(xp+(t4)*20736) : "v30", "v31", "v26", "v27", "memory");
            asm volatile("vfmacc.vf v24, %0, v26" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+0]) : "v24", "v25");
            asm volatile("vle32.v v30, (%0)\n\tvluxei32.v v28, (%1), v30" :: "r"(offsets+(q+1)*576+((s+384))), "r"(xp+(t4)*20736) : "v30", "v31", "v28", "v29", "memory");
            asm volatile("vfmacc.vf v24, %0, v28" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+1]) : "v24", "v25");
          }
        }
        asm volatile("vse32.v v0, (%0)" :: "r"(out+((t3)+0)*576+(s)) : "memory");
        asm volatile("vse32.v v2, (%0)" :: "r"(out+((t3)+0)*576+((s+32))) : "memory");
        asm volatile("vse32.v v4, (%0)" :: "r"(out+((t3)+0)*576+((s+64))) : "memory");
        asm volatile("vse32.v v6, (%0)" :: "r"(out+((t3)+0)*576+((s+96))) : "memory");
        asm volatile("vse32.v v8, (%0)" :: "r"(out+((t3)+0)*576+((s+128))) : "memory");
        asm volatile("vse32.v v10, (%0)" :: "r"(out+((t3)+0)*576+((s+160))) : "memory");
        asm volatile("vse32.v v12, (%0)" :: "r"(out+((t3)+0)*576+((s+192))) : "memory");
        asm volatile("vse32.v v14, (%0)" :: "r"(out+((t3)+0)*576+((s+224))) : "memory");
        asm volatile("vse32.v v16, (%0)" :: "r"(out+((t3)+0)*576+((s+256))) : "memory");
        asm volatile("vse32.v v18, (%0)" :: "r"(out+((t3)+0)*576+((s+288))) : "memory");
        asm volatile("vse32.v v20, (%0)" :: "r"(out+((t3)+0)*576+((s+320))) : "memory");
        asm volatile("vse32.v v22, (%0)" :: "r"(out+((t3)+0)*576+((s+352))) : "memory");
        asm volatile("vse32.v v24, (%0)" :: "r"(out+((t3)+0)*576+((s+384))) : "memory");
      }
      s=416;
      if((8 * t2)==0) {
        asm volatile("vmv.v.i v0, 0" ::: "v0", "v1");
        asm volatile("vmv.v.i v2, 0" ::: "v2", "v3");
        asm volatile("vmv.v.i v4, 0" ::: "v4", "v5");
        asm volatile("vmv.v.i v6, 0" ::: "v6", "v7");
        asm volatile("vmv.v.i v8, 0" ::: "v8", "v9");
      } else {
        asm volatile("vle32.v v0, (%0)" :: "r"(out+((t3)+0)*576+(s)) : "v0", "v1", "memory");
        asm volatile("vle32.v v2, (%0)" :: "r"(out+((t3)+0)*576+((s+32))) : "v2", "v3", "memory");
        asm volatile("vle32.v v4, (%0)" :: "r"(out+((t3)+0)*576+((s+64))) : "v4", "v5", "memory");
        asm volatile("vle32.v v6, (%0)" :: "r"(out+((t3)+0)*576+((s+96))) : "v6", "v7", "memory");
        asm volatile("vle32.v v8, (%0)" :: "r"(out+((t3)+0)*576+((s+128))) : "v8", "v9", "memory");
      }
      for(t4=8 * t2;t4<=((8 * t2) + 7);t4++) {
        for(q=0;q+1<256;q+=2) {
          asm volatile("vle32.v v14, (%0)\n\tvluxei32.v v10, (%1), v14" :: "r"(offsets+(q+0)*576+(s)), "r"(xp+(t4)*20736) : "v14", "v15", "v10", "v11", "memory");
          asm volatile("vfmacc.vf v0, %0, v10" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+0]) : "v0", "v1");
          asm volatile("vle32.v v14, (%0)\n\tvluxei32.v v12, (%1), v14" :: "r"(offsets+(q+1)*576+(s)), "r"(xp+(t4)*20736) : "v14", "v15", "v12", "v13", "memory");
          asm volatile("vfmacc.vf v0, %0, v12" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+1]) : "v0", "v1");
          asm volatile("vle32.v v14, (%0)\n\tvluxei32.v v10, (%1), v14" :: "r"(offsets+(q+0)*576+((s+32))), "r"(xp+(t4)*20736) : "v14", "v15", "v10", "v11", "memory");
          asm volatile("vfmacc.vf v2, %0, v10" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+0]) : "v2", "v3");
          asm volatile("vle32.v v14, (%0)\n\tvluxei32.v v12, (%1), v14" :: "r"(offsets+(q+1)*576+((s+32))), "r"(xp+(t4)*20736) : "v14", "v15", "v12", "v13", "memory");
          asm volatile("vfmacc.vf v2, %0, v12" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+1]) : "v2", "v3");
          asm volatile("vle32.v v14, (%0)\n\tvluxei32.v v10, (%1), v14" :: "r"(offsets+(q+0)*576+((s+64))), "r"(xp+(t4)*20736) : "v14", "v15", "v10", "v11", "memory");
          asm volatile("vfmacc.vf v4, %0, v10" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+0]) : "v4", "v5");
          asm volatile("vle32.v v14, (%0)\n\tvluxei32.v v12, (%1), v14" :: "r"(offsets+(q+1)*576+((s+64))), "r"(xp+(t4)*20736) : "v14", "v15", "v12", "v13", "memory");
          asm volatile("vfmacc.vf v4, %0, v12" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+1]) : "v4", "v5");
          asm volatile("vle32.v v14, (%0)\n\tvluxei32.v v10, (%1), v14" :: "r"(offsets+(q+0)*576+((s+96))), "r"(xp+(t4)*20736) : "v14", "v15", "v10", "v11", "memory");
          asm volatile("vfmacc.vf v6, %0, v10" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+0]) : "v6", "v7");
          asm volatile("vle32.v v14, (%0)\n\tvluxei32.v v12, (%1), v14" :: "r"(offsets+(q+1)*576+((s+96))), "r"(xp+(t4)*20736) : "v14", "v15", "v12", "v13", "memory");
          asm volatile("vfmacc.vf v6, %0, v12" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+1]) : "v6", "v7");
          asm volatile("vle32.v v14, (%0)\n\tvluxei32.v v10, (%1), v14" :: "r"(offsets+(q+0)*576+((s+128))), "r"(xp+(t4)*20736) : "v14", "v15", "v10", "v11", "memory");
          asm volatile("vfmacc.vf v8, %0, v10" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+0]) : "v8", "v9");
          asm volatile("vle32.v v14, (%0)\n\tvluxei32.v v12, (%1), v14" :: "r"(offsets+(q+1)*576+((s+128))), "r"(xp+(t4)*20736) : "v14", "v15", "v12", "v13", "memory");
          asm volatile("vfmacc.vf v8, %0, v12" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+1]) : "v8", "v9");
        }
      }
      asm volatile("vse32.v v0, (%0)" :: "r"(out+((t3)+0)*576+(s)) : "memory");
      asm volatile("vse32.v v2, (%0)" :: "r"(out+((t3)+0)*576+((s+32))) : "memory");
      asm volatile("vse32.v v4, (%0)" :: "r"(out+((t3)+0)*576+((s+64))) : "memory");
      asm volatile("vse32.v v6, (%0)" :: "r"(out+((t3)+0)*576+((s+96))) : "memory");
      asm volatile("vse32.v v8, (%0)" :: "r"(out+((t3)+0)*576+((s+128))) : "memory");
    }
  }
  if(element_tail) {
    asm volatile("vsetvli %0, %1, e32, m2, ta, ma" : "=r"(vl) : "r"(element_tail) : "memory");
  for(t2=0;t2<=(3);t2++) {
    for(t3=0;t3+0<=(63);t3+=1) {
      s=full_width;
      if((8 * t2)==0) {
        asm volatile("vmv.v.i v0, 0" ::: "v0", "v1");
      } else {
        asm volatile("vle32.v v0, (%0)" :: "r"(out+((t3)+0)*576+(s)) : "v0", "v1", "memory");
      }
      for(t4=8 * t2;t4<=((8 * t2) + 7);t4++) {
        for(q=0;q+1<256;q+=2) {
          asm volatile("vle32.v v6, (%0)\n\tvluxei32.v v2, (%1), v6" :: "r"(offsets+(q+0)*576+(s)), "r"(xp+(t4)*20736) : "v6", "v7", "v2", "v3", "memory");
          asm volatile("vfmacc.vf v0, %0, v2" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+0]) : "v0", "v1");
          asm volatile("vle32.v v6, (%0)\n\tvluxei32.v v4, (%1), v6" :: "r"(offsets+(q+1)*576+(s)), "r"(xp+(t4)*20736) : "v6", "v7", "v4", "v5", "memory");
          asm volatile("vfmacc.vf v0, %0, v4" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+1]) : "v0", "v1");
        }
      }
      asm volatile("vse32.v v0, (%0)" :: "r"(out+((t3)+0)*576+(s)) : "memory");
    }
  }
  }
}
