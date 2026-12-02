/* Generated from verified Pluto cache loops; FC1-style gather blocking. */
#include <stddef.h>
#include <stdint.h>
void conv2_1_dweights_v2048_m1_uk29_uvd1_upq2_db_gather(const float *xp,const float *dy,const uint32_t *offsets,float *out) {
  int t2,t3,t4;
  size_t s,q,vl;
  asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"((size_t)288) : "memory");
  size_t full_width=288/vl*vl, element_tail=288-full_width;
  for(t2=0;t2<=(1);t2++) {
    for(t3=0;t3+28<=(63);t3+=29) {
      for(s=0;s+vl<=full_width;s+=vl) {
        if((16 * t2)==0) {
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
          asm volatile("vmv.v.i v27, 0" ::: "v27");
          asm volatile("vmv.v.i v28, 0" ::: "v28");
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
          asm volatile("vle32.v v9, (%0)" :: "r"(out+((t3)+9)*288+(s)) : "v9", "memory");
          asm volatile("vle32.v v10, (%0)" :: "r"(out+((t3)+10)*288+(s)) : "v10", "memory");
          asm volatile("vle32.v v11, (%0)" :: "r"(out+((t3)+11)*288+(s)) : "v11", "memory");
          asm volatile("vle32.v v12, (%0)" :: "r"(out+((t3)+12)*288+(s)) : "v12", "memory");
          asm volatile("vle32.v v13, (%0)" :: "r"(out+((t3)+13)*288+(s)) : "v13", "memory");
          asm volatile("vle32.v v14, (%0)" :: "r"(out+((t3)+14)*288+(s)) : "v14", "memory");
          asm volatile("vle32.v v15, (%0)" :: "r"(out+((t3)+15)*288+(s)) : "v15", "memory");
          asm volatile("vle32.v v16, (%0)" :: "r"(out+((t3)+16)*288+(s)) : "v16", "memory");
          asm volatile("vle32.v v17, (%0)" :: "r"(out+((t3)+17)*288+(s)) : "v17", "memory");
          asm volatile("vle32.v v18, (%0)" :: "r"(out+((t3)+18)*288+(s)) : "v18", "memory");
          asm volatile("vle32.v v19, (%0)" :: "r"(out+((t3)+19)*288+(s)) : "v19", "memory");
          asm volatile("vle32.v v20, (%0)" :: "r"(out+((t3)+20)*288+(s)) : "v20", "memory");
          asm volatile("vle32.v v21, (%0)" :: "r"(out+((t3)+21)*288+(s)) : "v21", "memory");
          asm volatile("vle32.v v22, (%0)" :: "r"(out+((t3)+22)*288+(s)) : "v22", "memory");
          asm volatile("vle32.v v23, (%0)" :: "r"(out+((t3)+23)*288+(s)) : "v23", "memory");
          asm volatile("vle32.v v24, (%0)" :: "r"(out+((t3)+24)*288+(s)) : "v24", "memory");
          asm volatile("vle32.v v25, (%0)" :: "r"(out+((t3)+25)*288+(s)) : "v25", "memory");
          asm volatile("vle32.v v26, (%0)" :: "r"(out+((t3)+26)*288+(s)) : "v26", "memory");
          asm volatile("vle32.v v27, (%0)" :: "r"(out+((t3)+27)*288+(s)) : "v27", "memory");
          asm volatile("vle32.v v28, (%0)" :: "r"(out+((t3)+28)*288+(s)) : "v28", "memory");
        }
        for(t4=16 * t2;t4<=((16 * t2) + 15);t4++) {
          for(q=0;q+1<256;q+=2) {
            asm volatile("vle32.v v31, (%0)\n\tvluxei32.v v29, (%1), v31" :: "r"(offsets+(q+0)*288+(s)), "r"(xp+(t4)*10368) : "v31", "v29", "memory");
            asm volatile("vfmacc.vf v0, %0, v29" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+0]) : "v0");
            asm volatile("vle32.v v31, (%0)\n\tvluxei32.v v30, (%1), v31" :: "r"(offsets+(q+1)*288+(s)), "r"(xp+(t4)*10368) : "v31", "v30", "memory");
            asm volatile("vfmacc.vf v1, %0, v29" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+0]) : "v1");
            asm volatile("vfmacc.vf v2, %0, v29" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+0]) : "v2");
            asm volatile("vfmacc.vf v3, %0, v29" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+0]) : "v3");
            asm volatile("vfmacc.vf v4, %0, v29" :: "f"(dy[(((t4)*64+(t3)+4)*256)+q+0]) : "v4");
            asm volatile("vfmacc.vf v5, %0, v29" :: "f"(dy[(((t4)*64+(t3)+5)*256)+q+0]) : "v5");
            asm volatile("vfmacc.vf v6, %0, v29" :: "f"(dy[(((t4)*64+(t3)+6)*256)+q+0]) : "v6");
            asm volatile("vfmacc.vf v7, %0, v29" :: "f"(dy[(((t4)*64+(t3)+7)*256)+q+0]) : "v7");
            asm volatile("vfmacc.vf v8, %0, v29" :: "f"(dy[(((t4)*64+(t3)+8)*256)+q+0]) : "v8");
            asm volatile("vfmacc.vf v9, %0, v29" :: "f"(dy[(((t4)*64+(t3)+9)*256)+q+0]) : "v9");
            asm volatile("vfmacc.vf v10, %0, v29" :: "f"(dy[(((t4)*64+(t3)+10)*256)+q+0]) : "v10");
            asm volatile("vfmacc.vf v11, %0, v29" :: "f"(dy[(((t4)*64+(t3)+11)*256)+q+0]) : "v11");
            asm volatile("vfmacc.vf v12, %0, v29" :: "f"(dy[(((t4)*64+(t3)+12)*256)+q+0]) : "v12");
            asm volatile("vfmacc.vf v13, %0, v29" :: "f"(dy[(((t4)*64+(t3)+13)*256)+q+0]) : "v13");
            asm volatile("vfmacc.vf v14, %0, v29" :: "f"(dy[(((t4)*64+(t3)+14)*256)+q+0]) : "v14");
            asm volatile("vfmacc.vf v15, %0, v29" :: "f"(dy[(((t4)*64+(t3)+15)*256)+q+0]) : "v15");
            asm volatile("vfmacc.vf v16, %0, v29" :: "f"(dy[(((t4)*64+(t3)+16)*256)+q+0]) : "v16");
            asm volatile("vfmacc.vf v17, %0, v29" :: "f"(dy[(((t4)*64+(t3)+17)*256)+q+0]) : "v17");
            asm volatile("vfmacc.vf v18, %0, v29" :: "f"(dy[(((t4)*64+(t3)+18)*256)+q+0]) : "v18");
            asm volatile("vfmacc.vf v19, %0, v29" :: "f"(dy[(((t4)*64+(t3)+19)*256)+q+0]) : "v19");
            asm volatile("vfmacc.vf v20, %0, v29" :: "f"(dy[(((t4)*64+(t3)+20)*256)+q+0]) : "v20");
            asm volatile("vfmacc.vf v21, %0, v29" :: "f"(dy[(((t4)*64+(t3)+21)*256)+q+0]) : "v21");
            asm volatile("vfmacc.vf v22, %0, v29" :: "f"(dy[(((t4)*64+(t3)+22)*256)+q+0]) : "v22");
            asm volatile("vfmacc.vf v23, %0, v29" :: "f"(dy[(((t4)*64+(t3)+23)*256)+q+0]) : "v23");
            asm volatile("vfmacc.vf v24, %0, v29" :: "f"(dy[(((t4)*64+(t3)+24)*256)+q+0]) : "v24");
            asm volatile("vfmacc.vf v25, %0, v29" :: "f"(dy[(((t4)*64+(t3)+25)*256)+q+0]) : "v25");
            asm volatile("vfmacc.vf v26, %0, v29" :: "f"(dy[(((t4)*64+(t3)+26)*256)+q+0]) : "v26");
            asm volatile("vfmacc.vf v27, %0, v29" :: "f"(dy[(((t4)*64+(t3)+27)*256)+q+0]) : "v27");
            asm volatile("vfmacc.vf v28, %0, v29" :: "f"(dy[(((t4)*64+(t3)+28)*256)+q+0]) : "v28");
            asm volatile("vfmacc.vf v0, %0, v30" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+1]) : "v0");
            asm volatile("vfmacc.vf v1, %0, v30" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+1]) : "v1");
            asm volatile("vfmacc.vf v2, %0, v30" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+1]) : "v2");
            asm volatile("vfmacc.vf v3, %0, v30" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+1]) : "v3");
            asm volatile("vfmacc.vf v4, %0, v30" :: "f"(dy[(((t4)*64+(t3)+4)*256)+q+1]) : "v4");
            asm volatile("vfmacc.vf v5, %0, v30" :: "f"(dy[(((t4)*64+(t3)+5)*256)+q+1]) : "v5");
            asm volatile("vfmacc.vf v6, %0, v30" :: "f"(dy[(((t4)*64+(t3)+6)*256)+q+1]) : "v6");
            asm volatile("vfmacc.vf v7, %0, v30" :: "f"(dy[(((t4)*64+(t3)+7)*256)+q+1]) : "v7");
            asm volatile("vfmacc.vf v8, %0, v30" :: "f"(dy[(((t4)*64+(t3)+8)*256)+q+1]) : "v8");
            asm volatile("vfmacc.vf v9, %0, v30" :: "f"(dy[(((t4)*64+(t3)+9)*256)+q+1]) : "v9");
            asm volatile("vfmacc.vf v10, %0, v30" :: "f"(dy[(((t4)*64+(t3)+10)*256)+q+1]) : "v10");
            asm volatile("vfmacc.vf v11, %0, v30" :: "f"(dy[(((t4)*64+(t3)+11)*256)+q+1]) : "v11");
            asm volatile("vfmacc.vf v12, %0, v30" :: "f"(dy[(((t4)*64+(t3)+12)*256)+q+1]) : "v12");
            asm volatile("vfmacc.vf v13, %0, v30" :: "f"(dy[(((t4)*64+(t3)+13)*256)+q+1]) : "v13");
            asm volatile("vfmacc.vf v14, %0, v30" :: "f"(dy[(((t4)*64+(t3)+14)*256)+q+1]) : "v14");
            asm volatile("vfmacc.vf v15, %0, v30" :: "f"(dy[(((t4)*64+(t3)+15)*256)+q+1]) : "v15");
            asm volatile("vfmacc.vf v16, %0, v30" :: "f"(dy[(((t4)*64+(t3)+16)*256)+q+1]) : "v16");
            asm volatile("vfmacc.vf v17, %0, v30" :: "f"(dy[(((t4)*64+(t3)+17)*256)+q+1]) : "v17");
            asm volatile("vfmacc.vf v18, %0, v30" :: "f"(dy[(((t4)*64+(t3)+18)*256)+q+1]) : "v18");
            asm volatile("vfmacc.vf v19, %0, v30" :: "f"(dy[(((t4)*64+(t3)+19)*256)+q+1]) : "v19");
            asm volatile("vfmacc.vf v20, %0, v30" :: "f"(dy[(((t4)*64+(t3)+20)*256)+q+1]) : "v20");
            asm volatile("vfmacc.vf v21, %0, v30" :: "f"(dy[(((t4)*64+(t3)+21)*256)+q+1]) : "v21");
            asm volatile("vfmacc.vf v22, %0, v30" :: "f"(dy[(((t4)*64+(t3)+22)*256)+q+1]) : "v22");
            asm volatile("vfmacc.vf v23, %0, v30" :: "f"(dy[(((t4)*64+(t3)+23)*256)+q+1]) : "v23");
            asm volatile("vfmacc.vf v24, %0, v30" :: "f"(dy[(((t4)*64+(t3)+24)*256)+q+1]) : "v24");
            asm volatile("vfmacc.vf v25, %0, v30" :: "f"(dy[(((t4)*64+(t3)+25)*256)+q+1]) : "v25");
            asm volatile("vfmacc.vf v26, %0, v30" :: "f"(dy[(((t4)*64+(t3)+26)*256)+q+1]) : "v26");
            asm volatile("vfmacc.vf v27, %0, v30" :: "f"(dy[(((t4)*64+(t3)+27)*256)+q+1]) : "v27");
            asm volatile("vfmacc.vf v28, %0, v30" :: "f"(dy[(((t4)*64+(t3)+28)*256)+q+1]) : "v28");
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
        asm volatile("vse32.v v9, (%0)" :: "r"(out+((t3)+9)*288+(s)) : "memory");
        asm volatile("vse32.v v10, (%0)" :: "r"(out+((t3)+10)*288+(s)) : "memory");
        asm volatile("vse32.v v11, (%0)" :: "r"(out+((t3)+11)*288+(s)) : "memory");
        asm volatile("vse32.v v12, (%0)" :: "r"(out+((t3)+12)*288+(s)) : "memory");
        asm volatile("vse32.v v13, (%0)" :: "r"(out+((t3)+13)*288+(s)) : "memory");
        asm volatile("vse32.v v14, (%0)" :: "r"(out+((t3)+14)*288+(s)) : "memory");
        asm volatile("vse32.v v15, (%0)" :: "r"(out+((t3)+15)*288+(s)) : "memory");
        asm volatile("vse32.v v16, (%0)" :: "r"(out+((t3)+16)*288+(s)) : "memory");
        asm volatile("vse32.v v17, (%0)" :: "r"(out+((t3)+17)*288+(s)) : "memory");
        asm volatile("vse32.v v18, (%0)" :: "r"(out+((t3)+18)*288+(s)) : "memory");
        asm volatile("vse32.v v19, (%0)" :: "r"(out+((t3)+19)*288+(s)) : "memory");
        asm volatile("vse32.v v20, (%0)" :: "r"(out+((t3)+20)*288+(s)) : "memory");
        asm volatile("vse32.v v21, (%0)" :: "r"(out+((t3)+21)*288+(s)) : "memory");
        asm volatile("vse32.v v22, (%0)" :: "r"(out+((t3)+22)*288+(s)) : "memory");
        asm volatile("vse32.v v23, (%0)" :: "r"(out+((t3)+23)*288+(s)) : "memory");
        asm volatile("vse32.v v24, (%0)" :: "r"(out+((t3)+24)*288+(s)) : "memory");
        asm volatile("vse32.v v25, (%0)" :: "r"(out+((t3)+25)*288+(s)) : "memory");
        asm volatile("vse32.v v26, (%0)" :: "r"(out+((t3)+26)*288+(s)) : "memory");
        asm volatile("vse32.v v27, (%0)" :: "r"(out+((t3)+27)*288+(s)) : "memory");
        asm volatile("vse32.v v28, (%0)" :: "r"(out+((t3)+28)*288+(s)) : "memory");
      }
    }
    t3=(0)+58;
    {
      for(s=0;s+vl<=full_width;s+=vl) {
        if((16 * t2)==0) {
          asm volatile("vmv.v.i v0, 0" ::: "v0");
          asm volatile("vmv.v.i v1, 0" ::: "v1");
          asm volatile("vmv.v.i v2, 0" ::: "v2");
          asm volatile("vmv.v.i v3, 0" ::: "v3");
          asm volatile("vmv.v.i v4, 0" ::: "v4");
          asm volatile("vmv.v.i v5, 0" ::: "v5");
        } else {
          asm volatile("vle32.v v0, (%0)" :: "r"(out+((t3)+0)*288+(s)) : "v0", "memory");
          asm volatile("vle32.v v1, (%0)" :: "r"(out+((t3)+1)*288+(s)) : "v1", "memory");
          asm volatile("vle32.v v2, (%0)" :: "r"(out+((t3)+2)*288+(s)) : "v2", "memory");
          asm volatile("vle32.v v3, (%0)" :: "r"(out+((t3)+3)*288+(s)) : "v3", "memory");
          asm volatile("vle32.v v4, (%0)" :: "r"(out+((t3)+4)*288+(s)) : "v4", "memory");
          asm volatile("vle32.v v5, (%0)" :: "r"(out+((t3)+5)*288+(s)) : "v5", "memory");
        }
        for(t4=16 * t2;t4<=((16 * t2) + 15);t4++) {
          for(q=0;q+1<256;q+=2) {
            asm volatile("vle32.v v8, (%0)\n\tvluxei32.v v6, (%1), v8" :: "r"(offsets+(q+0)*288+(s)), "r"(xp+(t4)*10368) : "v8", "v6", "memory");
            asm volatile("vfmacc.vf v0, %0, v6" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+0]) : "v0");
            asm volatile("vle32.v v8, (%0)\n\tvluxei32.v v7, (%1), v8" :: "r"(offsets+(q+1)*288+(s)), "r"(xp+(t4)*10368) : "v8", "v7", "memory");
            asm volatile("vfmacc.vf v1, %0, v6" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+0]) : "v1");
            asm volatile("vfmacc.vf v2, %0, v6" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+0]) : "v2");
            asm volatile("vfmacc.vf v3, %0, v6" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+0]) : "v3");
            asm volatile("vfmacc.vf v4, %0, v6" :: "f"(dy[(((t4)*64+(t3)+4)*256)+q+0]) : "v4");
            asm volatile("vfmacc.vf v5, %0, v6" :: "f"(dy[(((t4)*64+(t3)+5)*256)+q+0]) : "v5");
            asm volatile("vfmacc.vf v0, %0, v7" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+1]) : "v0");
            asm volatile("vfmacc.vf v1, %0, v7" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+1]) : "v1");
            asm volatile("vfmacc.vf v2, %0, v7" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+1]) : "v2");
            asm volatile("vfmacc.vf v3, %0, v7" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+1]) : "v3");
            asm volatile("vfmacc.vf v4, %0, v7" :: "f"(dy[(((t4)*64+(t3)+4)*256)+q+1]) : "v4");
            asm volatile("vfmacc.vf v5, %0, v7" :: "f"(dy[(((t4)*64+(t3)+5)*256)+q+1]) : "v5");
          }
        }
        asm volatile("vse32.v v0, (%0)" :: "r"(out+((t3)+0)*288+(s)) : "memory");
        asm volatile("vse32.v v1, (%0)" :: "r"(out+((t3)+1)*288+(s)) : "memory");
        asm volatile("vse32.v v2, (%0)" :: "r"(out+((t3)+2)*288+(s)) : "memory");
        asm volatile("vse32.v v3, (%0)" :: "r"(out+((t3)+3)*288+(s)) : "memory");
        asm volatile("vse32.v v4, (%0)" :: "r"(out+((t3)+4)*288+(s)) : "memory");
        asm volatile("vse32.v v5, (%0)" :: "r"(out+((t3)+5)*288+(s)) : "memory");
      }
    }
  }
  if(element_tail) {
    asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(element_tail) : "memory");
  for(t2=0;t2<=(1);t2++) {
    for(t3=0;t3+28<=(63);t3+=29) {
      s=full_width;
      if((16 * t2)==0) {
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
        asm volatile("vmv.v.i v27, 0" ::: "v27");
        asm volatile("vmv.v.i v28, 0" ::: "v28");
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
        asm volatile("vle32.v v9, (%0)" :: "r"(out+((t3)+9)*288+(s)) : "v9", "memory");
        asm volatile("vle32.v v10, (%0)" :: "r"(out+((t3)+10)*288+(s)) : "v10", "memory");
        asm volatile("vle32.v v11, (%0)" :: "r"(out+((t3)+11)*288+(s)) : "v11", "memory");
        asm volatile("vle32.v v12, (%0)" :: "r"(out+((t3)+12)*288+(s)) : "v12", "memory");
        asm volatile("vle32.v v13, (%0)" :: "r"(out+((t3)+13)*288+(s)) : "v13", "memory");
        asm volatile("vle32.v v14, (%0)" :: "r"(out+((t3)+14)*288+(s)) : "v14", "memory");
        asm volatile("vle32.v v15, (%0)" :: "r"(out+((t3)+15)*288+(s)) : "v15", "memory");
        asm volatile("vle32.v v16, (%0)" :: "r"(out+((t3)+16)*288+(s)) : "v16", "memory");
        asm volatile("vle32.v v17, (%0)" :: "r"(out+((t3)+17)*288+(s)) : "v17", "memory");
        asm volatile("vle32.v v18, (%0)" :: "r"(out+((t3)+18)*288+(s)) : "v18", "memory");
        asm volatile("vle32.v v19, (%0)" :: "r"(out+((t3)+19)*288+(s)) : "v19", "memory");
        asm volatile("vle32.v v20, (%0)" :: "r"(out+((t3)+20)*288+(s)) : "v20", "memory");
        asm volatile("vle32.v v21, (%0)" :: "r"(out+((t3)+21)*288+(s)) : "v21", "memory");
        asm volatile("vle32.v v22, (%0)" :: "r"(out+((t3)+22)*288+(s)) : "v22", "memory");
        asm volatile("vle32.v v23, (%0)" :: "r"(out+((t3)+23)*288+(s)) : "v23", "memory");
        asm volatile("vle32.v v24, (%0)" :: "r"(out+((t3)+24)*288+(s)) : "v24", "memory");
        asm volatile("vle32.v v25, (%0)" :: "r"(out+((t3)+25)*288+(s)) : "v25", "memory");
        asm volatile("vle32.v v26, (%0)" :: "r"(out+((t3)+26)*288+(s)) : "v26", "memory");
        asm volatile("vle32.v v27, (%0)" :: "r"(out+((t3)+27)*288+(s)) : "v27", "memory");
        asm volatile("vle32.v v28, (%0)" :: "r"(out+((t3)+28)*288+(s)) : "v28", "memory");
      }
      for(t4=16 * t2;t4<=((16 * t2) + 15);t4++) {
        for(q=0;q+1<256;q+=2) {
          asm volatile("vle32.v v31, (%0)\n\tvluxei32.v v29, (%1), v31" :: "r"(offsets+(q+0)*288+(s)), "r"(xp+(t4)*10368) : "v31", "v29", "memory");
          asm volatile("vfmacc.vf v0, %0, v29" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+0]) : "v0");
          asm volatile("vle32.v v31, (%0)\n\tvluxei32.v v30, (%1), v31" :: "r"(offsets+(q+1)*288+(s)), "r"(xp+(t4)*10368) : "v31", "v30", "memory");
          asm volatile("vfmacc.vf v1, %0, v29" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+0]) : "v1");
          asm volatile("vfmacc.vf v2, %0, v29" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+0]) : "v2");
          asm volatile("vfmacc.vf v3, %0, v29" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+0]) : "v3");
          asm volatile("vfmacc.vf v4, %0, v29" :: "f"(dy[(((t4)*64+(t3)+4)*256)+q+0]) : "v4");
          asm volatile("vfmacc.vf v5, %0, v29" :: "f"(dy[(((t4)*64+(t3)+5)*256)+q+0]) : "v5");
          asm volatile("vfmacc.vf v6, %0, v29" :: "f"(dy[(((t4)*64+(t3)+6)*256)+q+0]) : "v6");
          asm volatile("vfmacc.vf v7, %0, v29" :: "f"(dy[(((t4)*64+(t3)+7)*256)+q+0]) : "v7");
          asm volatile("vfmacc.vf v8, %0, v29" :: "f"(dy[(((t4)*64+(t3)+8)*256)+q+0]) : "v8");
          asm volatile("vfmacc.vf v9, %0, v29" :: "f"(dy[(((t4)*64+(t3)+9)*256)+q+0]) : "v9");
          asm volatile("vfmacc.vf v10, %0, v29" :: "f"(dy[(((t4)*64+(t3)+10)*256)+q+0]) : "v10");
          asm volatile("vfmacc.vf v11, %0, v29" :: "f"(dy[(((t4)*64+(t3)+11)*256)+q+0]) : "v11");
          asm volatile("vfmacc.vf v12, %0, v29" :: "f"(dy[(((t4)*64+(t3)+12)*256)+q+0]) : "v12");
          asm volatile("vfmacc.vf v13, %0, v29" :: "f"(dy[(((t4)*64+(t3)+13)*256)+q+0]) : "v13");
          asm volatile("vfmacc.vf v14, %0, v29" :: "f"(dy[(((t4)*64+(t3)+14)*256)+q+0]) : "v14");
          asm volatile("vfmacc.vf v15, %0, v29" :: "f"(dy[(((t4)*64+(t3)+15)*256)+q+0]) : "v15");
          asm volatile("vfmacc.vf v16, %0, v29" :: "f"(dy[(((t4)*64+(t3)+16)*256)+q+0]) : "v16");
          asm volatile("vfmacc.vf v17, %0, v29" :: "f"(dy[(((t4)*64+(t3)+17)*256)+q+0]) : "v17");
          asm volatile("vfmacc.vf v18, %0, v29" :: "f"(dy[(((t4)*64+(t3)+18)*256)+q+0]) : "v18");
          asm volatile("vfmacc.vf v19, %0, v29" :: "f"(dy[(((t4)*64+(t3)+19)*256)+q+0]) : "v19");
          asm volatile("vfmacc.vf v20, %0, v29" :: "f"(dy[(((t4)*64+(t3)+20)*256)+q+0]) : "v20");
          asm volatile("vfmacc.vf v21, %0, v29" :: "f"(dy[(((t4)*64+(t3)+21)*256)+q+0]) : "v21");
          asm volatile("vfmacc.vf v22, %0, v29" :: "f"(dy[(((t4)*64+(t3)+22)*256)+q+0]) : "v22");
          asm volatile("vfmacc.vf v23, %0, v29" :: "f"(dy[(((t4)*64+(t3)+23)*256)+q+0]) : "v23");
          asm volatile("vfmacc.vf v24, %0, v29" :: "f"(dy[(((t4)*64+(t3)+24)*256)+q+0]) : "v24");
          asm volatile("vfmacc.vf v25, %0, v29" :: "f"(dy[(((t4)*64+(t3)+25)*256)+q+0]) : "v25");
          asm volatile("vfmacc.vf v26, %0, v29" :: "f"(dy[(((t4)*64+(t3)+26)*256)+q+0]) : "v26");
          asm volatile("vfmacc.vf v27, %0, v29" :: "f"(dy[(((t4)*64+(t3)+27)*256)+q+0]) : "v27");
          asm volatile("vfmacc.vf v28, %0, v29" :: "f"(dy[(((t4)*64+(t3)+28)*256)+q+0]) : "v28");
          asm volatile("vfmacc.vf v0, %0, v30" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+1]) : "v0");
          asm volatile("vfmacc.vf v1, %0, v30" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+1]) : "v1");
          asm volatile("vfmacc.vf v2, %0, v30" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+1]) : "v2");
          asm volatile("vfmacc.vf v3, %0, v30" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+1]) : "v3");
          asm volatile("vfmacc.vf v4, %0, v30" :: "f"(dy[(((t4)*64+(t3)+4)*256)+q+1]) : "v4");
          asm volatile("vfmacc.vf v5, %0, v30" :: "f"(dy[(((t4)*64+(t3)+5)*256)+q+1]) : "v5");
          asm volatile("vfmacc.vf v6, %0, v30" :: "f"(dy[(((t4)*64+(t3)+6)*256)+q+1]) : "v6");
          asm volatile("vfmacc.vf v7, %0, v30" :: "f"(dy[(((t4)*64+(t3)+7)*256)+q+1]) : "v7");
          asm volatile("vfmacc.vf v8, %0, v30" :: "f"(dy[(((t4)*64+(t3)+8)*256)+q+1]) : "v8");
          asm volatile("vfmacc.vf v9, %0, v30" :: "f"(dy[(((t4)*64+(t3)+9)*256)+q+1]) : "v9");
          asm volatile("vfmacc.vf v10, %0, v30" :: "f"(dy[(((t4)*64+(t3)+10)*256)+q+1]) : "v10");
          asm volatile("vfmacc.vf v11, %0, v30" :: "f"(dy[(((t4)*64+(t3)+11)*256)+q+1]) : "v11");
          asm volatile("vfmacc.vf v12, %0, v30" :: "f"(dy[(((t4)*64+(t3)+12)*256)+q+1]) : "v12");
          asm volatile("vfmacc.vf v13, %0, v30" :: "f"(dy[(((t4)*64+(t3)+13)*256)+q+1]) : "v13");
          asm volatile("vfmacc.vf v14, %0, v30" :: "f"(dy[(((t4)*64+(t3)+14)*256)+q+1]) : "v14");
          asm volatile("vfmacc.vf v15, %0, v30" :: "f"(dy[(((t4)*64+(t3)+15)*256)+q+1]) : "v15");
          asm volatile("vfmacc.vf v16, %0, v30" :: "f"(dy[(((t4)*64+(t3)+16)*256)+q+1]) : "v16");
          asm volatile("vfmacc.vf v17, %0, v30" :: "f"(dy[(((t4)*64+(t3)+17)*256)+q+1]) : "v17");
          asm volatile("vfmacc.vf v18, %0, v30" :: "f"(dy[(((t4)*64+(t3)+18)*256)+q+1]) : "v18");
          asm volatile("vfmacc.vf v19, %0, v30" :: "f"(dy[(((t4)*64+(t3)+19)*256)+q+1]) : "v19");
          asm volatile("vfmacc.vf v20, %0, v30" :: "f"(dy[(((t4)*64+(t3)+20)*256)+q+1]) : "v20");
          asm volatile("vfmacc.vf v21, %0, v30" :: "f"(dy[(((t4)*64+(t3)+21)*256)+q+1]) : "v21");
          asm volatile("vfmacc.vf v22, %0, v30" :: "f"(dy[(((t4)*64+(t3)+22)*256)+q+1]) : "v22");
          asm volatile("vfmacc.vf v23, %0, v30" :: "f"(dy[(((t4)*64+(t3)+23)*256)+q+1]) : "v23");
          asm volatile("vfmacc.vf v24, %0, v30" :: "f"(dy[(((t4)*64+(t3)+24)*256)+q+1]) : "v24");
          asm volatile("vfmacc.vf v25, %0, v30" :: "f"(dy[(((t4)*64+(t3)+25)*256)+q+1]) : "v25");
          asm volatile("vfmacc.vf v26, %0, v30" :: "f"(dy[(((t4)*64+(t3)+26)*256)+q+1]) : "v26");
          asm volatile("vfmacc.vf v27, %0, v30" :: "f"(dy[(((t4)*64+(t3)+27)*256)+q+1]) : "v27");
          asm volatile("vfmacc.vf v28, %0, v30" :: "f"(dy[(((t4)*64+(t3)+28)*256)+q+1]) : "v28");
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
      asm volatile("vse32.v v9, (%0)" :: "r"(out+((t3)+9)*288+(s)) : "memory");
      asm volatile("vse32.v v10, (%0)" :: "r"(out+((t3)+10)*288+(s)) : "memory");
      asm volatile("vse32.v v11, (%0)" :: "r"(out+((t3)+11)*288+(s)) : "memory");
      asm volatile("vse32.v v12, (%0)" :: "r"(out+((t3)+12)*288+(s)) : "memory");
      asm volatile("vse32.v v13, (%0)" :: "r"(out+((t3)+13)*288+(s)) : "memory");
      asm volatile("vse32.v v14, (%0)" :: "r"(out+((t3)+14)*288+(s)) : "memory");
      asm volatile("vse32.v v15, (%0)" :: "r"(out+((t3)+15)*288+(s)) : "memory");
      asm volatile("vse32.v v16, (%0)" :: "r"(out+((t3)+16)*288+(s)) : "memory");
      asm volatile("vse32.v v17, (%0)" :: "r"(out+((t3)+17)*288+(s)) : "memory");
      asm volatile("vse32.v v18, (%0)" :: "r"(out+((t3)+18)*288+(s)) : "memory");
      asm volatile("vse32.v v19, (%0)" :: "r"(out+((t3)+19)*288+(s)) : "memory");
      asm volatile("vse32.v v20, (%0)" :: "r"(out+((t3)+20)*288+(s)) : "memory");
      asm volatile("vse32.v v21, (%0)" :: "r"(out+((t3)+21)*288+(s)) : "memory");
      asm volatile("vse32.v v22, (%0)" :: "r"(out+((t3)+22)*288+(s)) : "memory");
      asm volatile("vse32.v v23, (%0)" :: "r"(out+((t3)+23)*288+(s)) : "memory");
      asm volatile("vse32.v v24, (%0)" :: "r"(out+((t3)+24)*288+(s)) : "memory");
      asm volatile("vse32.v v25, (%0)" :: "r"(out+((t3)+25)*288+(s)) : "memory");
      asm volatile("vse32.v v26, (%0)" :: "r"(out+((t3)+26)*288+(s)) : "memory");
      asm volatile("vse32.v v27, (%0)" :: "r"(out+((t3)+27)*288+(s)) : "memory");
      asm volatile("vse32.v v28, (%0)" :: "r"(out+((t3)+28)*288+(s)) : "memory");
    }
    t3=(0)+58;
    {
      s=full_width;
      if((16 * t2)==0) {
        asm volatile("vmv.v.i v0, 0" ::: "v0");
        asm volatile("vmv.v.i v1, 0" ::: "v1");
        asm volatile("vmv.v.i v2, 0" ::: "v2");
        asm volatile("vmv.v.i v3, 0" ::: "v3");
        asm volatile("vmv.v.i v4, 0" ::: "v4");
        asm volatile("vmv.v.i v5, 0" ::: "v5");
      } else {
        asm volatile("vle32.v v0, (%0)" :: "r"(out+((t3)+0)*288+(s)) : "v0", "memory");
        asm volatile("vle32.v v1, (%0)" :: "r"(out+((t3)+1)*288+(s)) : "v1", "memory");
        asm volatile("vle32.v v2, (%0)" :: "r"(out+((t3)+2)*288+(s)) : "v2", "memory");
        asm volatile("vle32.v v3, (%0)" :: "r"(out+((t3)+3)*288+(s)) : "v3", "memory");
        asm volatile("vle32.v v4, (%0)" :: "r"(out+((t3)+4)*288+(s)) : "v4", "memory");
        asm volatile("vle32.v v5, (%0)" :: "r"(out+((t3)+5)*288+(s)) : "v5", "memory");
      }
      for(t4=16 * t2;t4<=((16 * t2) + 15);t4++) {
        for(q=0;q+1<256;q+=2) {
          asm volatile("vle32.v v8, (%0)\n\tvluxei32.v v6, (%1), v8" :: "r"(offsets+(q+0)*288+(s)), "r"(xp+(t4)*10368) : "v8", "v6", "memory");
          asm volatile("vfmacc.vf v0, %0, v6" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+0]) : "v0");
          asm volatile("vle32.v v8, (%0)\n\tvluxei32.v v7, (%1), v8" :: "r"(offsets+(q+1)*288+(s)), "r"(xp+(t4)*10368) : "v8", "v7", "memory");
          asm volatile("vfmacc.vf v1, %0, v6" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+0]) : "v1");
          asm volatile("vfmacc.vf v2, %0, v6" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+0]) : "v2");
          asm volatile("vfmacc.vf v3, %0, v6" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+0]) : "v3");
          asm volatile("vfmacc.vf v4, %0, v6" :: "f"(dy[(((t4)*64+(t3)+4)*256)+q+0]) : "v4");
          asm volatile("vfmacc.vf v5, %0, v6" :: "f"(dy[(((t4)*64+(t3)+5)*256)+q+0]) : "v5");
          asm volatile("vfmacc.vf v0, %0, v7" :: "f"(dy[(((t4)*64+(t3)+0)*256)+q+1]) : "v0");
          asm volatile("vfmacc.vf v1, %0, v7" :: "f"(dy[(((t4)*64+(t3)+1)*256)+q+1]) : "v1");
          asm volatile("vfmacc.vf v2, %0, v7" :: "f"(dy[(((t4)*64+(t3)+2)*256)+q+1]) : "v2");
          asm volatile("vfmacc.vf v3, %0, v7" :: "f"(dy[(((t4)*64+(t3)+3)*256)+q+1]) : "v3");
          asm volatile("vfmacc.vf v4, %0, v7" :: "f"(dy[(((t4)*64+(t3)+4)*256)+q+1]) : "v4");
          asm volatile("vfmacc.vf v5, %0, v7" :: "f"(dy[(((t4)*64+(t3)+5)*256)+q+1]) : "v5");
        }
      }
      asm volatile("vse32.v v0, (%0)" :: "r"(out+((t3)+0)*288+(s)) : "memory");
      asm volatile("vse32.v v1, (%0)" :: "r"(out+((t3)+1)*288+(s)) : "memory");
      asm volatile("vse32.v v2, (%0)" :: "r"(out+((t3)+2)*288+(s)) : "memory");
      asm volatile("vse32.v v3, (%0)" :: "r"(out+((t3)+3)*288+(s)) : "memory");
      asm volatile("vse32.v v4, (%0)" :: "r"(out+((t3)+4)*288+(s)) : "memory");
      asm volatile("vse32.v v5, (%0)" :: "r"(out+((t3)+5)*288+(s)) : "memory");
    }
  }
  }
}
