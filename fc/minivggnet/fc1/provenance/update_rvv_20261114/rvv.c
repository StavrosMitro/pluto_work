/* FC1 standalone momentum-SGD: simple strip-mined RVV, no unrolling.
 * Pattern: ~/ara/apps/fc_layer32/kernel/train.c:momentum_sgd_vec.
 * Keep MiniVGGNet's runtime LR, weight decay and velocity clip.
 * Preserve Pluto cache tiles (k,i)=(256,512).
 */
#include <stddef.h>

#ifndef FC_UPDATE_LMUL
#define FC_UPDATE_LMUL 8
#endif
#if FC_UPDATE_LMUL != 1 && FC_UPDATE_LMUL != 2 && FC_UPDATE_LMUL != 4 && FC_UPDATE_LMUL != 8
#error "FC_UPDATE_LMUL must be 1, 2, 4 or 8"
#endif
#define FC_UPDATE_STRING_INNER(x) #x
#define FC_UPDATE_STRING(x) FC_UPDATE_STRING_INNER(x)
#define FC_UPDATE_VTYPE "e32, m" FC_UPDATE_STRING(FC_UPDATE_LMUL) ", ta, ma"

float weights[4096][512] __attribute__((aligned(128)));
float velocity[4096][512] __attribute__((aligned(128)));
float d_weights[4096][512] __attribute__((aligned(128)));
float learning_rate;

static __attribute__((always_inline)) inline void
update_strip(float *w, float *v, const float *g, float lr)
{
    const float momentum = 0.9f, wd = 5e-4f;
    const float clip_min = -1.0f, clip_max = 1.0f;
    __asm__ volatile(
        "vle32.v v8, (%[v])\n\t"
        "vle32.v v16, (%[g])\n\t"
        "vle32.v v24, (%[w])\n\t"
        "vfmacc.vf v16, %[wd], v24\n\t" /* gradient + decay*old_weight */
        "vfmul.vf v8, v8, %[momentum]\n\t"
        "vfnmsac.vf v8, %[lr], v16\n\t"
        "vfmax.vf v8, v8, %[lo]\n\t"
        "vfmin.vf v8, v8, %[hi]\n\t"
        "vfadd.vv v24, v24, v8\n\t"
        "vse32.v v8, (%[v])\n\t"
        "vse32.v v24, (%[w])"
        :
        : [w] "r"(w), [v] "r"(v), [g] "r"(g), [lr] "f"(lr),
          [wd] "f"(wd), [momentum] "f"(momentum), [lo] "f"(clip_min), [hi] "f"(clip_max)
        : "memory", "v8", "v16", "v24"
#if FC_UPDATE_LMUL >= 2
          , "v9", "v17", "v25"
#endif
#if FC_UPDATE_LMUL >= 4
          , "v10", "v11", "v18", "v19", "v26", "v27"
#endif
#if FC_UPDATE_LMUL >= 8
          , "v12", "v13", "v14", "v15", "v20", "v21", "v22", "v23",
            "v28", "v29", "v30", "v31"
#endif
    );
}

void fc1_update_kernel(void)
{
    size_t vl;
    const float lr = learning_rate;
    __asm__ volatile("vsetvli %0, %1, " FC_UPDATE_VTYPE
                     : "=r"(vl) : "r"((size_t)512) : "memory");
    const size_t full_width = (512 / vl) * vl;

    for (int kb = 0; kb < 16; kb++)
        for (int k = 256 * kb; k < 256 * kb + 256; k++)
            for (size_t i = 0; i < full_width; i += vl)
                update_strip(&weights[k][i], &velocity[k][i], &d_weights[k][i], lr);

    /* Normally absent for the supported power-of-two VLEN/LMUL profiles.
     * A conditional final VL also makes the element remainder safe if the
     * implementation returns a VL that does not divide the row width.
     */
    const size_t tail = 512 - full_width;
    if (tail) {
        size_t tail_vl;
        __asm__ volatile("vsetvli %0, %1, " FC_UPDATE_VTYPE
                         : "=r"(tail_vl) : "r"(tail) : "memory");
        (void)tail_vl;
        for (int kb = 0; kb < 16; kb++)
            for (int k = 256 * kb; k < 256 * kb + 256; k++)
                update_strip(&weights[k][full_width], &velocity[k][full_width],
                             &d_weights[k][full_width], lr);
    }
}
