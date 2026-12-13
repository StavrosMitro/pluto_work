#include <stddef.h>

enum { update_tile_width = 32 };

static inline void update_strip(float *w, float *v, const float *dw, float decay, float lr)
{
    const float momentum = 0.9f;
    const float lo = -1.0f, hi = 1.0f;
    asm volatile(
        "vle32.v v2, (%[v])\n\t"
        "vle32.v v4, (%[dw])\n\t"
        "vle32.v v6, (%[w])\n\t"
        "vfmacc.vf v4, %[decay], v6\n\t"
        "vfmul.vf v2, v2, %[momentum]\n\t"
        "vfnmsac.vf v2, %[lr], v4\n\t"
        "vmfgt.vf v0, v2, %[hi]\n\t"
        "vfmerge.vfm v2, v2, %[hi], v0\n\t"
        "vmflt.vf v0, v2, %[lo]\n\t"
        "vfmerge.vfm v2, v2, %[lo], v0\n\t"
        "vfadd.vv v6, v6, v2\n\t"
        "vse32.v v2, (%[v])\n\t"
        "vse32.v v6, (%[w])"
        :
        : [w] "r"(w), [v] "r"(v), [dw] "r"(dw), [decay] "f"(decay), [lr] "f"(lr),
          [momentum] "f"(momentum), [lo] "f"(lo), [hi] "f"(hi)
        : "v0", "v2", "v3", "v4", "v5", "v6", "v7", "memory");
}

static void update_tensor(float *restrict w, float *restrict v, const float *restrict dw,
                          size_t count, float decay, float lr)
{
    size_t full_vl;
    asm volatile("vsetvli %0, %1, e32, m2, ta, ma"
                 : "=r"(full_vl) : "r"((size_t)update_tile_width));

    size_t tile = 0;
    for (; count - tile >= update_tile_width; tile += update_tile_width) {
        const size_t end = tile + update_tile_width;
        for (size_t p = tile; p < end; p += full_vl)
            update_strip(w + p, v + p, dw + p, decay, lr);
    }
    for (size_t p = tile; p < count;) {
        size_t vl;
        asm volatile("vsetvli %0, %1, e32, m2, ta, ma"
                     : "=r"(vl) : "r"(count - p));
        update_strip(w + p, v + p, dw + p, decay, lr);
        p += vl;
    }
}

void update_fc1(float weights[restrict 2097152],
                    float v_weights[restrict 2097152],
                    const float d_weights[restrict 2097152],
                    float bias[restrict 512],
                    float v_bias[restrict 512],
                    const float d_bias[restrict 512],
                    float lr)
{
    update_tensor(weights, v_weights, d_weights, 2097152, 5e-4f, lr);
    update_tensor(bias, v_bias, d_bias, 512, 0.0f, lr);
}
