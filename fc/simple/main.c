// Correctness and cycle test of the simplest RVV versions of the fc1 kernels
// (fc/<run>/rvv_simple.c, vectorize_simple.py).
//
// Data: the small integers of the Pluto inputs (pluto_fc_*_input.c), so every
// sum is exact in fp32 (forward below 4096*6+1, dW below 32*6). The reference
// is computed in integers from the definition. Every output is poisoned before
// a kernel (a position never written shows up) and compared element by element.
// The kernels do not read the old output at the first term of a sum: the
// forward starts at the bias, dW at 0.
//
// Exit code: the number of failing kernels.
#include <stdint.h>

#ifdef SPIKE
#include "printf.h"
#else
#include "printf.h"
#endif

#include "fc_arrays.h"

#define POISON 1234.0f

float a[FC_B][FC_IN];
float b[FC_IN][FC_OUT];
float bias[FC_OUT];
float c[FC_B][FC_OUT];
float input[FC_B][FC_IN];
float d_output[FC_B][FC_OUT];
float d_weights[FC_IN][FC_OUT];

static int32_t ref_fwd[FC_B][FC_OUT];
static int16_t ref_dw[FC_IN][FC_OUT];

void fc_fwd_auto_pet(void);
void fc_fwd_auto_rar(void);
void fc_dw_auto_pet(void);
void fc_dw_auto_rar(void);

typedef struct {
    const char *name;
    void (*fn)(void);
    int dw; // 0 = forward, 1 = dWeights
} fc_kernel_t;

static const fc_kernel_t kernels[] = {
    {"fwd_auto_pet", fc_fwd_auto_pet, 0},
    {"fwd_auto_rar", fc_fwd_auto_rar, 0},
    {"dw_auto_pet", fc_dw_auto_pet, 1},
    {"dw_auto_rar", fc_dw_auto_rar, 1},
};
#define NK ((int)(sizeof(kernels) / sizeof(kernels[0])))

// pluto_fc_forward_input.c: a_val, b_val, bias_val
static int a_val(int i, int j) { return (i * 7 + j * 3) % 7 - 3; }
static int b_val(int j, int p) { return (j * 5 + p * 3) % 5 - 2; }
static int bias_val(int p) { return p % 3 - 1; }
// pluto_fc_dweights_input.c: x_val, dy_val
static int x_val(int p, int k) { return (p * 7 + k * 3) % 7 - 3; }
static int dy_val(int p, int i) { return (p * 5 + i * 3) % 5 - 2; }

static void fill_and_reference(void)
{
    for (int i = 0; i < FC_B; ++i)
        for (int j = 0; j < FC_IN; ++j) {
            a[i][j] = (float)a_val(i, j);
            input[i][j] = (float)x_val(i, j);
        }
    for (int j = 0; j < FC_IN; ++j)
        for (int p = 0; p < FC_OUT; ++p)
            b[j][p] = (float)b_val(j, p);
    for (int p = 0; p < FC_OUT; ++p)
        bias[p] = (float)bias_val(p);
    for (int i = 0; i < FC_B; ++i)
        for (int p = 0; p < FC_OUT; ++p)
            d_output[i][p] = (float)dy_val(i, p);

    for (int i = 0; i < FC_B; ++i)
        for (int p = 0; p < FC_OUT; ++p) {
            int32_t acc = bias_val(p);
            for (int j = 0; j < FC_IN; ++j)
                acc += a_val(i, j) * b_val(j, p);
            ref_fwd[i][p] = acc;
        }
    for (int k = 0; k < FC_IN; ++k)
        for (int i = 0; i < FC_OUT; ++i) {
            int32_t acc = 0;
            for (int p = 0; p < FC_B; ++p)
                acc += x_val(p, k) * dy_val(p, i);
            ref_dw[k][i] = (int16_t)acc;
        }
}

static void poison(int dw)
{
    if (dw) {
        for (int k = 0; k < FC_IN; ++k)
            for (int i = 0; i < FC_OUT; ++i)
                d_weights[k][i] = POISON;
    } else {
        for (int i = 0; i < FC_B; ++i)
            for (int p = 0; p < FC_OUT; ++p)
                c[i][p] = POISON;
    }
}

static int32_t compare(const fc_kernel_t *kt)
{
    int32_t bad = 0;
    int rows = kt->dw ? FC_IN : FC_B;
    for (int r = 0; r < rows; ++r)
        for (int q = 0; q < FC_OUT; ++q) {
            float got = kt->dw ? d_weights[r][q] : c[r][q];
            int32_t want = kt->dw ? ref_dw[r][q] : ref_fwd[r][q];
            if (got == (float)want)
                continue;
            if (bad == 0)
                printf("    %s: first mismatch at [%d][%d]: got %d, want %d\n", kt->name, r, q, (int)got, (int)want);
            bad++;
        }
    return bad;
}

static inline int64_t cycle_count(void)
{
    int64_t t = 0;
    asm volatile("fence; csrr %0, cycle" : "=r"(t) :: "memory");
    return t;
}

int main(void)
{
    unsigned long vlmax;
    asm volatile("vsetvli %0, zero, e32, m1, ta, ma" : "=r"(vlmax));
    printf("\n== fc1 simplest RVV kernels: correctness ==\nVLEN=%lu VLMAX(e32,m1)=%lu batch=%d in=%d out=%d\n",
           vlmax * 32, vlmax, FC_B, FC_IN, FC_OUT);
    fill_and_reference();
    int fails = 0;
    printf("kernel result cycles\n");
    for (int n = 0; n < NK; ++n) {
        poison(kernels[n].dw);
        int64_t t0 = cycle_count();
        kernels[n].fn();
        int64_t t1 = cycle_count();
        int32_t bad = compare(&kernels[n]);
        fails += bad != 0;
        printf("%s %s %ld\n", kernels[n].name, bad ? "FAIL" : "PASS", (long)(t1 - t0));
    }
    // On Spike the cycle CSR counts retired instructions, not Ara cycles.
    printf("== %d kernels, %d PASS, %d FAIL ==\n", NK, NK - fails, fails);
    return fails;
}
