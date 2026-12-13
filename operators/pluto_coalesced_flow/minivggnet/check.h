#ifndef MINI_VGG_MAXPOOL_PLUTO_CHECK_H
#define MINI_VGG_MAXPOOL_PLUTO_CHECK_H

#include "memops_vec.h"
#include <stdint.h>
#include <string.h>
#if defined(FPGA) || defined(SPIKE)
#include "printf.h"
#else
#include <stdio.h>
#endif

#define BATCH 32
#define IN_WIDTH (2 * OUT_WIDTH)
#define IN_SIZE (BATCH * CHANNELS * IN_WIDTH * IN_WIDTH)
#define OUT_SIZE (BATCH * CHANNELS * OUT_WIDTH * OUT_WIDTH)

#ifndef DATASETS
#define DATASETS 3
#endif
#ifndef VARIANT
#define VARIANT "kernel"
#endif

static float pooled[OUT_SIZE];
static float unpooled[IN_SIZE];
static int indices[OUT_SIZE];

#ifdef BACKWARD
void POOL(const float d_output[restrict OUT_SIZE], const int indices[restrict OUT_SIZE],
          float d_input[restrict IN_SIZE]);

static float expected[IN_SIZE];
#else
void POOL(const float input[restrict IN_SIZE], float output[restrict OUT_SIZE],
          int indices[restrict OUT_SIZE]);

static float expected[OUT_SIZE];
static int expected_indices[OUT_SIZE];
#endif

/* Board runs (2026-12-07, as the conv cells since 2026-12-03): HOST_EXPECTED takes the dataset-0 reference
 * (expected, then expected_indices for forward) from a blob made once per cell on Spike (same ISA), instead of
 * running the reference on the board. DUMP_EXPECTED prints that reference as hex and stops (used to make the
 * blob). Nothing else changes. */
#ifdef HOST_EXPECTED
extern const unsigned char host_expected[];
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

static size_t large_offset(int n, int c, int y, int x)
{
#ifdef LARGE_NHWC
    return ((n * IN_WIDTH + y) * IN_WIDTH + x) * CHANNELS + c;
#else
    return ((n * CHANNELS + c) * IN_WIDTH + y) * IN_WIDTH + x;
#endif
}

static size_t pooled_offset(int n, int c, int y, int x)
{
#ifdef POOLED_NHWC
    return ((n * OUT_WIDTH + y) * OUT_WIDTH + x) * CHANNELS + c;
#else
    return ((n * CHANNELS + c) * OUT_WIDTH + y) * OUT_WIDTH + x;
#endif
}

static float from_bits(uint32_t bits)
{
    union { uint32_t bits; float value; } repr = { .bits = bits };
    return repr.value;
}

static uint32_t float_bits(float value)
{
    union { uint32_t bits; float value; } repr = { .value = value };
    return repr.bits;
}

static float sample(uint32_t *state, unsigned dataset)
{
    *state = 1664525u * *state + 1013904223u;
    if (dataset == 0)
        return (int)((*state >> 24) % 7) - 3;
    if (dataset == 1)
        return ((int)(*state >> 8) - 8388608) * 0x1p-24f;
    const uint32_t values[] = {
        0x00000000u, 0x80000000u, 0x7f800000u, 0xff800000u, 0x7fc00003u, 0x7fc00007u, 0x3f800000u,
    };
    return from_bits(values[(*state >> 24) % (sizeof values / sizeof values[0])]);
}

static void initialize(unsigned dataset)
{
    uint32_t state = 17 + dataset;
#ifdef BACKWARD
    for (size_t i = 0; i < OUT_SIZE; ++i) {
        pooled[i] = sample(&state, dataset);
        indices[i] = dataset == 2 ? (int)((state >> 21) % 6) - 1 : (int)((state >> 21) % 4);
    }
    memset_vectorized_bytes(unpooled, 0xa5, sizeof unpooled);
#else
    for (size_t i = 0; i < IN_SIZE; ++i)
        unpooled[i] = sample(&state, dataset);
    memset_vectorized_bytes(pooled, 0xa5, sizeof pooled);
    memset_vectorized_bytes(indices, 0xff, sizeof indices);
#endif
}

static void reference(void)
{
    for (int n = 0; n < BATCH; ++n)
        for (int c = 0; c < CHANNELS; ++c)
            for (int y = 0; y < OUT_WIDTH; ++y)
                for (int x = 0; x < OUT_WIDTH; ++x) {
                    const size_t dst = pooled_offset(n, c, y, x);
#ifdef BACKWARD
                    for (int p = 0; p < 4; ++p) {
                        const size_t src = large_offset(n, c, 2 * y + p / 2, 2 * x + p % 2);
                        expected[src] = indices[dst] == p ? pooled[dst] : 0.0f;
                    }
#else
                    float best = unpooled[large_offset(n, c, 2 * y, 2 * x)];
                    int winner = 0;
                    for (int p = 1; p < 4; ++p) {
                        const float candidate = unpooled[large_offset(n, c, 2 * y + p / 2, 2 * x + p % 2)];
                        if (candidate > best) {
                            best = candidate;
                            winner = p;
                        }
                    }
                    expected[dst] = best;
                    expected_indices[dst] = winner;
#endif
                }
}

static inline unsigned long counter(void)
{
#if defined(FPGA) || defined(SPIKE)
    unsigned long value;
#ifdef FPGA
    asm volatile("fence; csrr %0, cycle" : "=r"(value) :: "memory");
#else
    asm volatile("csrr %0, instret" : "=r"(value) :: "memory");
#endif
    return value;
#else
    return 0;
#endif
}

int main(void)
{
#ifdef FPGA
    extern char __bss_start[], bss_end[] __asm__("timer");
    for (volatile char *p = __bss_start; p < bss_end; ++p)
        *p = 0;
#endif
#if defined(FPGA) || defined(SPIKE)
    unsigned long vlenb;
    asm volatile("csrr %0, vlenb" : "=r"(vlenb));
    printf("VLEN=%lu\n", vlenb * 8);
#endif
    int failed = 0;
    for (unsigned dataset = 0; dataset < DATASETS; ++dataset) {
        initialize(dataset);
#ifdef HOST_EXPECTED
        memcpy_vectorized_bytes(expected, host_expected, sizeof expected);
#ifndef BACKWARD
        memcpy_vectorized_bytes(expected_indices, host_expected + sizeof expected, sizeof expected_indices);
#endif
#else
        reference();
#endif
#ifdef DUMP_EXPECTED
        dump_bytes((const unsigned char *)expected, sizeof expected);
#ifndef BACKWARD
        dump_bytes((const unsigned char *)expected_indices, sizeof expected_indices);
#endif
        printf("DUMP DONE\n");
        return 0;
#endif
        const unsigned long start = counter();
#ifdef BACKWARD
        POOL(pooled, indices, unpooled);
#else
        POOL(unpooled, pooled, indices);
#endif
        const unsigned long end = counter();

        unsigned long errors = 0;
#ifdef BACKWARD
        for (size_t i = 0; i < IN_SIZE; ++i)
            errors += float_bits(unpooled[i]) != float_bits(expected[i]);
#else
        for (size_t i = 0; i < OUT_SIZE; ++i) {
            errors += float_bits(pooled[i]) != float_bits(expected[i]);
            errors += indices[i] != expected_indices[i];
        }
#endif
        failed |= errors != 0;
        printf("RESULT variant=%s data=%u bad=%lu kernel=%lu\n", VARIANT, dataset, errors, end - start);
    }
    printf("CHECK %s\n", failed ? "FAIL" : "PASS");
    return failed;
}
#endif
