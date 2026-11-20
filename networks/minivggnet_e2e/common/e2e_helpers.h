// Vector helpers of the end-to-end MiniVGGNet glue (RVV, e32 m8, same style as the vggnet utils).
#ifndef E2E_HELPERS_H
#define E2E_HELPERS_H
#include <stddef.h>

// Bit test, not v != v: the network sources are built with -ffast-math (finite-math-only would fold the comparison).
static inline int e2e_isnan(float v) { union { float f; unsigned u; } b = { v }; return (b.u & 0x7fffffffu) > 0x7f800000u; }

static inline void e2e_copy(float *d, const float *s, size_t n)
{
    while (n) {
        size_t vl;
        asm volatile("vsetvli %0, %1, e32, m8, ta, ma" : "=r"(vl) : "r"(n));
        asm volatile("vle32.v v8, (%0)" :: "r"(s) : "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15", "memory");
        asm volatile("vse32.v v8, (%0)" :: "r"(d) : "memory");
        s += vl; d += vl; n -= vl;
    }
}
static inline void e2e_zero(float *d, size_t n)
{
    while (n) {
        size_t vl;
        asm volatile("vsetvli %0, %1, e32, m8, ta, ma" : "=r"(vl) : "r"(n));
        asm volatile("vmv.v.i v8, 0" ::: "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15");
        asm volatile("vse32.v v8, (%0)" :: "r"(d) : "memory");
        d += vl; n -= vl;
    }
}

// out = max(in, 0)   (vfmax, as vggnet activation_layer.c)
static inline void e2e_relu_f(const float *x, float *y, size_t n)
{
    const float zero = 0.0f;
    while (n) {
        size_t vl;
        asm volatile("vsetvli %0, %1, e32, m8, ta, ma" : "=r"(vl) : "r"(n));
        asm volatile("vle32.v v8, (%0)" :: "r"(x) : "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15", "memory");
        asm volatile("vfmax.vf v8, v8, %0" :: "f"(zero) : "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15");
        asm volatile("vse32.v v8, (%0)" :: "r"(y) : "memory");
        x += vl; y += vl; n -= vl;
    }
}
// dx = (x > 0) ? dy : 0   (x = the ReLU input)
static inline void e2e_relu_b(const float *x, const float *dy, float *dx, size_t n)
{
    const float zero = 0.0f;
    while (n) {
        size_t vl;
        asm volatile("vsetvli %0, %1, e32, m8, ta, ma" : "=r"(vl) : "r"(n));
        asm volatile("vle32.v v8, (%0)" :: "r"(x) : "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15", "memory");
        asm volatile("vle32.v v16, (%0)" :: "r"(dy) : "v16", "v17", "v18", "v19", "v20", "v21", "v22", "v23", "memory");
        asm volatile("vmfgt.vf v0, v8, %0" :: "f"(zero) : "v0");
        asm volatile("vmv.v.i v24, 0" ::: "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31");
        asm volatile("vmerge.vvm v24, v24, v16, v0" ::: "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31");
        asm volatile("vse32.v v24, (%0)" :: "r"(dx) : "memory");
        x += vl; dy += vl; dx += vl; n -= vl;
    }
}
// y *= m (elementwise, in place)
static inline void e2e_mul(float *y, const float *m, size_t n)
{
    while (n) {
        size_t vl;
        asm volatile("vsetvli %0, %1, e32, m8, ta, ma" : "=r"(vl) : "r"(n));
        asm volatile("vle32.v v8, (%0)" :: "r"(y) : "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15", "memory");
        asm volatile("vle32.v v16, (%0)" :: "r"(m) : "v16", "v17", "v18", "v19", "v20", "v21", "v22", "v23", "memory");
        asm volatile("vfmul.vv v8, v8, v16" ::: "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15");
        asm volatile("vse32.v v8, (%0)" :: "r"(y) : "memory");
        y += vl; m += vl; n -= vl;
    }
}

// ---- bias gradients (RVV). All three are plain sums of the upstream gradient, accumulated in vector registers.
// NCHW: per channel k, for every image n, reduce the contiguous HW plane (vector accumulate, one reduction per channel).
static inline void e2e_dbias_nchw(const float *dy, float *db, int K, int HW, int B)
{
    size_t vlmax;
    asm volatile("vsetvli %0, zero, e32, m8, ta, ma" : "=r"(vlmax));
    for (int k = 0; k < K; k++) {
        asm volatile("vsetvli zero, %0, e32, m8, ta, ma" :: "r"(vlmax));
        asm volatile("vmv.v.i v16, 0" ::: "v16", "v17", "v18", "v19", "v20", "v21", "v22", "v23");
        for (int n = 0; n < B; n++) {
            const float *p = dy + ((size_t)n * K + k) * HW;
            size_t rem = HW;
            while (rem) {
                size_t vl;
                asm volatile("vsetvli %0, %1, e32, m8, tu, ma" : "=r"(vl) : "r"(rem));   // tail of the accumulator stays
                asm volatile("vle32.v v8, (%0)" :: "r"(p) : "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15", "memory");
                asm volatile("vfadd.vv v16, v16, v8" ::: "v16", "v17", "v18", "v19", "v20", "v21", "v22", "v23");
                p += vl; rem -= vl;
            }
        }
        float sum;
        asm volatile("vsetvli zero, %0, e32, m8, ta, ma" :: "r"(vlmax));
        asm volatile("vmv.s.x v0, zero" ::: "v0");
        asm volatile("vfredusum.vs v0, v16, v0" ::: "v0");
        asm volatile("vfmv.f.s %0, v0" : "=f"(sum));
        db[k] = sum;
    }
}
// NHWC: vector over k (K <= VLMAX m8), sum over all B*HW pixels.
static inline void e2e_dbias_nhwc(const float *dy, float *db, int K, int HW, int B)
{
    size_t vl;
    asm volatile("vsetvli %0, %1, e32, m8, ta, ma" : "=r"(vl) : "r"((size_t)K));
    asm volatile("vmv.v.i v16, 0" ::: "v16", "v17", "v18", "v19", "v20", "v21", "v22", "v23");
    for (size_t q = 0; q < (size_t)B * HW; q++) {
        asm volatile("vle32.v v8, (%0)" :: "r"(dy + q * K) : "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15", "memory");
        asm volatile("vfadd.vv v16, v16, v8" ::: "v16", "v17", "v18", "v19", "v20", "v21", "v22", "v23");
    }
    asm volatile("vse32.v v16, (%0)" :: "r"(db) : "memory");
}
// FC: vector over j, sum over the batch.
static inline void e2e_dbias_nc(const float *dy, float *db, int J, int B)
{
    for (int j = 0; j < J; ) {
        size_t vl;
        asm volatile("vsetvli %0, %1, e32, m8, ta, ma" : "=r"(vl) : "r"((size_t)(J - j)));
        asm volatile("vmv.v.i v16, 0" ::: "v16", "v17", "v18", "v19", "v20", "v21", "v22", "v23");
        for (int n = 0; n < B; n++) {
            asm volatile("vle32.v v8, (%0)" :: "r"(dy + (size_t)n * J + j) : "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15", "memory");
            asm volatile("vfadd.vv v16, v16, v8" ::: "v16", "v17", "v18", "v19", "v20", "v21", "v22", "v23");
        }
        asm volatile("vse32.v v16, (%0)" :: "r"(db + j) : "memory");
        j += (int)vl;
    }
}
// STAND-IN (Spike/board test only, decision A5; no measured kernel exists): fc2 dInput, non-transposed, e32.
// dx[n][k] = sum_o dy[n][o] * w[k][o]; vector over k (strided load of the weight column), o ascending.
static inline void e2e_fc_dinput_standin(const float *dy, const float *w, float *dx, int B, int IN, int OUT)
{
    for (int n = 0; n < B; n++) {
        for (int k = 0; k < IN; ) {
            size_t vl;
            asm volatile("vsetvli %0, %1, e32, m4, ta, ma" : "=r"(vl) : "r"((size_t)(IN - k)));
            asm volatile("vmv.v.i v8, 0" ::: "v8", "v9", "v10", "v11");
            const float *col = w + (size_t)k * OUT;
            for (int o = 0; o < OUT; o++) {
                asm volatile("vlse32.v v16, (%0), %1" :: "r"(col + o), "r"((size_t)OUT * sizeof(float)) : "v16", "v17", "v18", "v19", "memory");
                asm volatile("vfmacc.vf v8, %0, v16" :: "f"(dy[(size_t)n * OUT + o]) : "v8", "v9", "v10", "v11");
            }
            asm volatile("vse32.v v8, (%0)" :: "r"(dx + (size_t)n * IN + k) : "memory");
            k += (int)vl;
        }
    }
}
#endif
