// Correctness and cycle test of the register-blocked variants of one FC run
// (unroll.py / unroll_fused.py -> fc/<run>/unrolled/). Build with -DKIND_DW=0
// (forward), 1 (dWeights) or 2 (dWeights fused with the momentum-SGD update,
// optionally -DFC_NO_DW_STORE) and -DNV=<length of the vector loop> (512, or 32
// for dw_auto_rar).
//
// KIND_DW=2: before every variant w and v get their initial values again (the
// kernel updates them in place). The expected v and w follow the instructions
// of the kernel: one rounding per fused multiply-add (vfmacc, vfnmsac), so the
// reference uses fmaf, with volatile intermediates so that -ffast-math cannot
// fuse or reorder anything else. The comparison is exact.
//
// Same data and checks as fc/simple/main.c: the small integers of the Pluto
// inputs (every sum exact in fp32), reference in integers, output poisoned
// before every variant, element-by-element comparison.
//
// Spike runs every variant. On the FPGA a variant runs only with 100% VL usage:
// VLMAX = VLMAX(m1) * LMUL divides the NV elements of the vector loop (decision
// 2026-11-06, the list in fc/RUN_LIST.md); the others print SKIP.
//
// Exit code: the number of failing variants.
#include <stdint.h>

#include "printf.h"

#include "fc_arrays.h"
#include "fc_variants.h"

#if !defined(KIND_DW) || !defined(NV)
#error "build with -DKIND_DW=0|1|2 and -DNV=<vector loop length>"
#endif
#define MOMENTUM 0.9f     // train.c, as in the kernels (taken from out.c)
#define WEIGHT_DECAY 5e-4f
#define POISON 1234.0f

float a[FC_B][FC_IN];
float b[FC_IN][FC_OUT];
float bias[FC_OUT];
float c[FC_B][FC_OUT];
float input[FC_B][FC_IN];
float d_output[FC_B][FC_OUT];
float d_weights[FC_IN][FC_OUT];
#if KIND_DW == 2
float w[FC_IN][FC_OUT];
float v[FC_IN][FC_OUT];
float g_lr;
#endif

#if KIND_DW
static int16_t ref[FC_IN][FC_OUT];
#define ROWS FC_IN
#define OUTV d_weights
#else
static int32_t ref[FC_B][FC_OUT];
#define ROWS FC_B
#define OUTV c
#endif

#if KIND_DW
static int x_val(int p, int k) { return (p * 7 + k * 3) % 7 - 3; }
static int dy_val(int p, int i) { return (p * 5 + i * 3) % 5 - 2; }
#if KIND_DW == 2
// pluto_fc_dweights_update_input.c: w_val, v_val; LEARNING_RATE 0.01f.
static float w_val(int k, int i) { return (float)((k * 3 + i * 5) % 9 - 4) * 0.125f; }
static float v_val(int k, int i) { return (float)((k * 5 + i * 7) % 11 - 5) * 0.0625f; }

// The update of one element as the kernel does it.
static void expected_update(float dw, float w0, float v0, float *ve, float *we)
{
    volatile float x = __builtin_fmaf(WEIGHT_DECAY, w0, dw); // vfmacc.vf acc, wd, w
    volatile float vm = MOMENTUM * v0;                       // vfmul.vf v, v, momentum
    volatile float vn = __builtin_fmaf(-g_lr, x, vm);        // vfnmsac.vf v, lr, acc
    float c = vn;
    c = c < -1.0f ? -1.0f : c;                               // vfmax.vf v, v, -1
    c = c > 1.0f ? 1.0f : c;                                 // vfmin.vf v, v, 1
    volatile float wn = w0 + c;                              // vfadd.vv w, w, v
    *ve = c;
    *we = wn;
}
#endif
#else
static int a_val(int i, int j) { return (i * 7 + j * 3) % 7 - 3; }
static int b_val(int j, int p) { return (j * 5 + p * 3) % 5 - 2; }
static int bias_val(int p) { return p % 3 - 1; }
#endif

static void fill_and_reference(void)
{
#if KIND_DW
    for (int p = 0; p < FC_B; ++p)
        for (int k = 0; k < FC_IN; ++k)
            input[p][k] = (float)x_val(p, k);
    for (int p = 0; p < FC_B; ++p)
        for (int i = 0; i < FC_OUT; ++i)
            d_output[p][i] = (float)dy_val(p, i);
    for (int k = 0; k < FC_IN; ++k)
        for (int i = 0; i < FC_OUT; ++i) {
            int32_t acc = 0;
            for (int p = 0; p < FC_B; ++p)
                acc += x_val(p, k) * dy_val(p, i);
            ref[k][i] = (int16_t)acc;
        }
#else
    for (int i = 0; i < FC_B; ++i)
        for (int j = 0; j < FC_IN; ++j)
            a[i][j] = (float)a_val(i, j);
    for (int j = 0; j < FC_IN; ++j)
        for (int p = 0; p < FC_OUT; ++p)
            b[j][p] = (float)b_val(j, p);
    for (int p = 0; p < FC_OUT; ++p)
        bias[p] = (float)bias_val(p);
    for (int i = 0; i < FC_B; ++i)
        for (int p = 0; p < FC_OUT; ++p) {
            int32_t acc = bias_val(p);
            for (int j = 0; j < FC_IN; ++j)
                acc += a_val(i, j) * b_val(j, p);
            ref[i][p] = acc;
        }
#endif
}

static int32_t check(const char *name)
{
    int32_t bad = 0;
#if KIND_DW == 2
    for (int r = 0; r < FC_IN; ++r)
        for (int q = 0; q < FC_OUT; ++q) {
            float ve, we;
            expected_update((float)ref[r][q], w_val(r, q), v_val(r, q), &ve, &we);
#ifndef FC_NO_DW_STORE
            int dw_ok = d_weights[r][q] == (float)ref[r][q];
#else
            int dw_ok = 1;
#endif
            if (dw_ok && v[r][q] == ve && w[r][q] == we)
                continue;
            if (bad == 0)
                printf("    %s: first mismatch at [%d][%d]: dW %d/%d, v %s, w %s\n", name, r, q, (int)d_weights[r][q],
                       (int)ref[r][q], v[r][q] == ve ? "ok" : "differs", w[r][q] == we ? "ok" : "differs");
            bad++;
        }
    return bad;
#endif
    for (int r = 0; r < ROWS; ++r)
        for (int q = 0; q < FC_OUT; ++q) {
            if (OUTV[r][q] == (float)ref[r][q])
                continue;
            if (bad == 0)
                printf("    %s: first mismatch at [%d][%d]: got %d, want %d\n", name, r, q, (int)OUTV[r][q],
                       (int)ref[r][q]);
            bad++;
        }
    return bad;
}

static void poison(void)
{
#if KIND_DW == 2
    for (int r = 0; r < FC_IN; ++r)
        for (int q = 0; q < FC_OUT; ++q) {
            w[r][q] = w_val(r, q);
            v[r][q] = v_val(r, q);
        }
#endif
    for (int r = 0; r < ROWS; ++r)
        for (int q = 0; q < FC_OUT; ++q)
            OUTV[r][q] = POISON;
}

static inline int64_t cycle_count(void)
{
    int64_t t = 0;
    asm volatile("fence; csrr %0, cycle" : "=r"(t) :: "memory");
    return t;
}

// 100% VL usage: every strip of the NV-element vector loop is full.
static int full_vl(int lmul, unsigned long vlmax1)
{
    unsigned long vlmax = vlmax1 * (unsigned long)lmul;
    return vlmax <= NV && NV % vlmax == 0;
}

#define PROGRESS ((volatile uint32_t *)0x50000060UL)
static void progress(unsigned index,unsigned phase) { PROGRESS[0]=index; PROGRESS[1]=phase; asm volatile("fence" ::: "memory"); }
int main(void)
{
    unsigned long vlmax1;
    asm volatile("vsetvli %0, zero, e32, m1, ta, ma" : "=r"(vlmax1));
#if KIND_DW == 2
    g_lr = 0.01f;
#endif
    printf("\n== fc1 %s register-blocked variants ==\nVLEN=%lu VLMAX(m1)=%lu NV=%d variants=%d\n",
           KIND_DW == 2 ? "dWeights+update" : KIND_DW ? "dWeights" : "forward", vlmax1 * 32, vlmax1, NV,
           fc_num_variants);
    progress(0,0);
    fill_and_reference();
    int fails = 0, skipped = 0;
    printf("variant result cycles\n");
    for (int n = 0; n < fc_num_variants; ++n) {
        if ((unsigned)n < PROGRESS[4]) { skipped++; continue; }
        const fc_variant_t *var = &fc_variants[n];
#ifdef FPGA
        if (!full_vl(var->lmul, vlmax1)) {
            printf("%s SKIP 0\n", var->name);
            skipped++;
            continue;
        }
#else
        (void)full_vl;
#endif
        progress(n,3);
        poison();
        progress(n,1);
        int64_t t0 = cycle_count();
        var->fn();
        int64_t t1 = cycle_count();
        progress(n,2);
        int32_t bad = check(var->name);
        fails += bad != 0;
        printf("%s %s %ld\n", var->name, bad ? "FAIL" : "PASS", (long)(t1 - t0));
    }
    // On Spike the cycle CSR counts retired instructions, not Ara cycles.
    printf("== %d variants, %d PASS, %d FAIL, %d SKIP ==\n", fc_num_variants, fc_num_variants - fails - skipped,
           fails, skipped);
    progress(fc_num_variants,4);
    return fails > 254 ? 254 : fails;
}
