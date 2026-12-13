#include "../../../memops_vec.h"
#include "../../../memset_vec.h"
#include <stdint.h>
#include <string.h>
#include "../../../harness/padding.h"
#if defined(FPGA) || defined(SPIKE)
#include "printf.h"
#else
#include <stdio.h>
#endif

extern float I[32][34][34][32], W[3][3][32][32], bias[32];
extern float O[1024][32][32], R[1024][32][32];
void reference(void);
void forward_relu(void);
#ifndef DATASETS
#define DATASETS 3
#endif
#ifndef VARIANT
#define VARIANT "kernel"
#endif

static float input[32][32][32][32];
static float expected_o[32][32][32][32], expected_r[32][32][32][32];
#ifdef HOST_EXPECTED
extern const unsigned char host_expected[];   /* O then R, dataset 0, made once on Spike */
#endif
#ifdef DUMP_EXPECTED
static void dump_bytes(const unsigned char *p, size_t n)
{
    for (size_t i = 0; i < n; i += 32) {
        printf("X ");
        for (size_t j = i; j < i + 32 && j < n; ++j)
            printf("%02x", p[j]);
        printf("\n");
    }
}
#endif

static uint32_t bits(float value)
{
    union { float value; uint32_t bits; } raw = { .value = value };
    return raw.bits;
}

static float sample(uint32_t *state)
{
    *state = 1664525u * *state + 1013904223u;
    return ((int)(*state >> 8) - 8388608) * 0x1p-24f;
}

static void initialize(int dataset)
{
    uint32_t state = 17 + dataset;
    memset_vectorized_zero_f32((float *)I, sizeof I / sizeof(float));
    for (int n = 0; n < 32; ++n)
        for (int h = 0; h < 32; ++h)
            for (int w = 0; w < 32; ++w)
                for (int c = 0; c < 32; ++c) {
                    const float value = dataset == 2 ? 0.0f : sample(&state);
                    input[n][h][w][c] = value;
                    I[n][h + 1][w + 1][c] = value;
                }

    for (int r = 0; r < 3; ++r)
        for (int s = 0; s < 3; ++s)
            for (int c = 0; c < 32; ++c)
                for (int k = 0; k < 32; ++k)
                    W[r][s][c][k] = sample(&state) * (dataset == 1 && (c & 1) ? 4096.0f : 1.0f);
    for (int k = 0; k < 32; ++k)
        bias[k] = dataset == 2 ? (float)(k % 3 - 1) : sample(&state);
}

#ifdef FPGA
static inline unsigned long counter(void)
{
    unsigned long value;
    asm volatile("fence; csrr %0, cycle" : "=r"(value) :: "memory");
    return value;
}
#elif defined(SPIKE)
static inline unsigned long counter(void)
{
    unsigned long value;
    asm volatile("csrr %0, instret" : "=r"(value) :: "memory");
    return value;
}
#else
static inline unsigned long counter(void) { return 0; }
#endif

int main(void)
{
#ifdef FPGA
    extern char __bss_start[];
    extern char bss_end[] __asm__("timer");
    for (volatile char *p = __bss_start; p < bss_end; ++p)
        *p = 0;
#endif
#if defined(FPGA) || defined(SPIKE)
    unsigned long vlenb;
    asm volatile("csrr %0, vlenb" : "=r"(vlenb));
    printf("VLEN=%lu\n", vlenb * 8);
#endif
    int failed = 0;
    for (int dataset = 0; dataset < DATASETS; ++dataset) {
        initialize(dataset);
#ifdef HOST_EXPECTED
        memcpy_vectorized_bytes(expected_o, host_expected, sizeof expected_o);
        memcpy_vectorized_bytes(expected_r, host_expected + sizeof expected_o, sizeof expected_r);
        for (int n = 0; n < 32; ++n)
            for (int h = 0; h < 32; ++h)
                for (int w = 0; w < 32; ++w)
                    for (int k = 0; k < 32; ++k)
                        O[32 * n + h][w][k] = R[32 * n + h][w][k] = 1234567.0f;
#else
        reference();
#ifdef DUMP_EXPECTED
        dump_bytes((const unsigned char *)O, sizeof O);
        dump_bytes((const unsigned char *)R, sizeof R);
        printf("DUMP DONE\n");
        return 0;
#endif
        for (int n = 0; n < 32; ++n)
            for (int h = 0; h < 32; ++h)
                for (int w = 0; w < 32; ++w)
                    for (int k = 0; k < 32; ++k) {
                        expected_o[n][h][w][k] = O[32 * n + h][w][k];
                        expected_r[n][h][w][k] = R[32 * n + h][w][k];
                        O[32 * n + h][w][k] = R[32 * n + h][w][k] = 1234567.0f;
                    }
#endif
        memset_vectorized_bytes(I, 0xff, sizeof I);
        unsigned long start = counter();
        pad_input_nhwc(input, I);
        unsigned long padded = counter();
        forward_relu();
        unsigned long computed = counter();
        unsigned long padding = padded - start;
        unsigned long kernel = computed - padded;
        unsigned long bad_o = 0, bad_r = 0;
        for (int n = 0; n < 32; ++n)
            for (int h = 0; h < 32; ++h)
                for (int w = 0; w < 32; ++w)
                    for (int k = 0; k < 32; ++k) {
                        bad_o += bits(expected_o[n][h][w][k]) != bits(O[32 * n + h][w][k]);
                        bad_r += bits(expected_r[n][h][w][k]) != bits(R[32 * n + h][w][k]);
                    }
        failed |= bad_o || bad_r;
        printf("RESULT variant=%s data=%d counter=%lu bad_O=%lu bad_R=%lu padding=%lu kernel=%lu compaction=0 total=%lu\n",
               VARIANT, dataset, kernel, bad_o, bad_r, padding, kernel, computed - start);
    }
    printf("CHECK %s\n", failed ? "FAIL" : "PASS");
    return failed;
}
