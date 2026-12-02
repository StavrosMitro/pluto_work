#include <math.h>
#include <stdint.h>
#include <string.h>
#ifdef NATIVE_ORACLE
#include <stdio.h>
#include "scalar.c"
#else
#include <printf.h>
#define printf printf_
extern float run_rvv(float *, const float *, const int *, int, int);
extern float run_rvv_memory(float *, const float *, const int *, int, int);
static float memory_gradient[32 * 257];
extern int run_exp_parity(void);
extern const unsigned char expected_data[];
static size_t expected_offset;
/* Ara's bare-metal util.c returns this pointer from __errno().
 * logf(0) in the original loss needs valid errno storage. */
extern int *__dummy__errno__ptr__;
static int test_errno;
extern void tohost_exit(uintptr_t code);
uintptr_t handle_trap(uintptr_t cause, uintptr_t epc, uintptr_t regs[32])
{
    uintptr_t value;
    asm volatile("csrr %0, mtval" : "=r"(value));
    printf("TRAP cause=%lu pc=%lx value=%lx\n", (unsigned long)cause,
           (unsigned long)epc, (unsigned long)value);
    tohost_exit(1337);
    return epc;
}
#endif

static float input[32 * 257], gradient[32 * 257];
static int labels[32];

#ifndef NATIVE_ORACLE
static float expected_float(void)
{
    float value;
    memcpy(&value, expected_data + expected_offset, sizeof(value));
    expected_offset += sizeof(value);
    return value;
}
static int mismatch(float got, float want)
{
    if (isinf(want))
        return !isinf(got) || signbit(got) != signbit(want);
    return !isfinite(got) || fabsf(got - want) > 2.0e-6f + 2.0e-6f * fabsf(want);
}
static uint32_t float_bits(float value)
{
    uint32_t result;
    memcpy(&result, &value, sizeof(result));
    return result;
}
#endif

#ifdef NATIVE_ORACLE
int main(int argc, char **argv)
#else
int main(void)
#endif
{
#ifndef NATIVE_ORACLE
    __dummy__errno__ptr__ = &test_errno;
    if (run_exp_parity())
        return 1;
#endif
    const int batches[] = {1, 2, 3, 32};
    const int classes[] = {1, 7, 16, 17, 31, 32, 33, 63, 64, 65, 99, 100, 127, 128, 129, 257};
    int failed = 0;
    int register_parity_bad = 0;
#ifdef NATIVE_ORACLE
    FILE *dump = fopen(argv[1], "wb");
    if (!dump)
        return 1;
#endif
    for (int data = 0; data < 3; data++) {
        int bad = 0, cases = 0;
        for (int b = 0; b < 4; b++) {
            for (int c = 0; c < 16; c++) {
                int B = batches[b], C = classes[c];
                for (int p = 0; p < B; p++) {
                    labels[p] = (p * 17 + 3) % C;
                    for (int i = 0; i < C; i++) {
                        input[p * C + i] = data == 0 ? 0.0f :
                            data == 1 ? (float)((p * 17 + i * 7) % 127 - 63) * 0.0625f :
                                        (float)((p * 19 + i * 11) % 2001 - 1000);
                        gradient[p * C + i] = 123.0f;
                    }
                }
#ifdef NATIVE_ORACLE
                float loss = cross_entropy_loss(gradient, input, labels, C, B);
                fwrite(&loss, sizeof(loss), 1, dump);
                fwrite(gradient, sizeof(float), (size_t)B * C, dump);
#else
                float loss = run_rvv(gradient, input, labels, C, B);
                float memory_loss = run_rvv_memory(memory_gradient, input, labels, C, B);
                register_parity_bad += float_bits(loss) != float_bits(memory_loss);
                for (int k = 0; k < B * C; k++)
                    register_parity_bad += float_bits(gradient[k]) != float_bits(memory_gradient[k]);
                int case_bad = mismatch(loss, expected_float());
                for (int k = 0; k < B * C; k++)
                    case_bad += mismatch(gradient[k], expected_float());
                if (case_bad && bad == 0)
                    printf("FIRST_FAIL data=%d batch=%d classes=%d bad=%d\n", data, B, C, case_bad);
                bad += case_bad;
#endif
                cases++;
            }
        }
        printf("CHECK data=%d cases=%d bad=%d\n", data, cases, bad);
        failed += bad;
    }
#ifdef NATIVE_ORACLE
    fclose(dump);
#else
    printf("REGISTER_MEMORY_PARITY cases=192 bad=%d\n", register_parity_bad);
    failed += register_parity_bad;
    /* Expose the loss range of the cached Ara exp, separately from the
     * existing 192-case regression matrix. */
    float edge_input[2] = {0.0f, -88.0f}, edge_gradient[2];
    int edge_label[1] = {1};
    float edge_loss = run_rvv(edge_gradient, edge_input, edge_label, 2, 1);
    printf("LOSS_RANGE_DIAGNOSTIC logit=-88 loss_is_inf=%d\n", isinf(edge_loss) != 0);
#endif
    printf("SOFTMAX_MANUAL %s\n", failed ? "FAIL" : "PASS");
    return failed != 0;
}
