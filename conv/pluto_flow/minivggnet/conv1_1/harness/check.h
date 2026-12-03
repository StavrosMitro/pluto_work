#ifndef PLUTO_CONV1_1_CHECK_H
#define PLUTO_CONV1_1_CHECK_H

#include "../memops_vec.h"
#include <stdint.h>
#include <string.h>
#if defined(FPGA) || defined(SPIKE)
#include "printf.h"
#else
#include <stdio.h>
#endif

void CHECK_KERNEL(void);
void CHECK_PAD(void);
#ifdef CHECK_DINPUT_PREPARATION
/* Packed variants keep CHECK_PAD as a compatibility entry point. */
void prepare_dinput_weights(void) __attribute__((weak));
void pad_dO_data(void) __attribute__((weak));
#endif
#ifdef CHECK_COMPACT
static void CHECK_COMPACT(void);
#endif
void reference(void);
static void initialize(int dataset);
#ifdef CHECK_ERROR_SCALE
static float CHECK_ERROR_SCALE(size_t index);
#endif

#ifndef DATASETS
#define DATASETS 3
#endif
#ifndef VARIANT
#define VARIANT "kernel"
#endif

static float expected[sizeof CHECK_OUTPUT / sizeof(float)];

static float sample(uint32_t *state)
{
    *state = 1664525u * *state + 1013904223u;
    return ((int)(*state >> 8) - 8388608) * 0x1p-24f;
}

static inline unsigned long counter(void)
{
#if defined(FPGA)
    unsigned long value;
    asm volatile("fence; csrr %0, cycle" : "=r"(value) :: "memory");
    return value;
#elif defined(SPIKE)
    unsigned long value;
    asm volatile("csrr %0, instret" : "=r"(value) :: "memory");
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
    for (int dataset = 0; dataset < DATASETS; ++dataset) {
        initialize(dataset);
        reference();
        memcpy_vectorized_bytes(expected, &CHECK_OUTPUT, sizeof expected);
        memset_vectorized_bytes(&CHECK_OUTPUT, 0xff, sizeof CHECK_OUTPUT);
        memset_vectorized_bytes(&CHECK_PADDED, 0xff, sizeof CHECK_PADDED);

        unsigned long packing = 0;
#ifdef CHECK_DINPUT_PREPARATION
        void (*pad)(void) = CHECK_PAD;
        if (prepare_dinput_weights && pad_dO_data) {
            unsigned long pack_start = counter();
            prepare_dinput_weights();
            packing = counter() - pack_start;
            pad = pad_dO_data;
        }
        unsigned long start = counter();
        pad();
#else
        unsigned long start = counter();
        CHECK_PAD();
#endif
        unsigned long padded = counter();
        CHECK_KERNEL();
        unsigned long computed = counter();
#ifdef CHECK_COMPACT
        CHECK_COMPACT();
        unsigned long end = counter();
        unsigned long elapsed = end - start;
#else
        unsigned long end = computed;
        unsigned long elapsed = computed - padded;
#endif
        unsigned long padding = padded - start;
        unsigned long kernel = computed - padded;
        unsigned long compaction = end - computed;
        unsigned long total = end - start;

        const float *output = (const float *)&CHECK_OUTPUT;
        unsigned long bad = 0;
        for (size_t i = 0; i < sizeof expected / sizeof(float); ++i) {
#ifdef CHECK_ERROR_SCALE
            const float actual_value = output[i];
            const float expected_value = expected[i];
            if (actual_value != expected_value) {
                const float error = __builtin_fabsf(actual_value - expected_value);
                const float bound = 4.0e-6f * CHECK_ERROR_SCALE(i);
                bad += !(error <= bound);
            }
#else
            bad += memcmp(expected + i, output + i, sizeof(float)) != 0;
#endif
        }
        failed |= bad != 0;
        printf("RESULT variant=%s data=%d counter=%lu bad=%lu padding=%lu kernel=%lu compaction=%lu total=%lu packing=%lu total_with_packing=%lu\n",
               VARIANT, dataset, elapsed, bad, padding, kernel, compaction, total, packing, total + packing);
    }
    printf("CHECK %s\n", failed ? "FAIL" : "PASS");
    return failed;
}

#endif
