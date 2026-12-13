#ifndef PLUTO_CONV1_2_CHECK_H
#define PLUTO_CONV1_2_CHECK_H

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
/* The RVV dInput sources define both functions; scalar.c / tiled.c of the planar cells do not. Weak DEFINITIONS
 * (not weak references) give those the old fallback: no preparation, CHECK_PAD as the padding. The calls are direct.
 * Until 2026-12-10 these were weak references tested against 0: on the FPGA their addresses are read from .got, which
 * the linker script places after .bss, and main() clears [__bss_start, timer) before running. They read as 0, the
 * harness took the CHECK_PAD fallback and the weight packing was timed inside "padding" with packing=0. */
__attribute__((weak)) void prepare_dinput_weights(void) {}
__attribute__((weak)) void pad_dO_data(void) { CHECK_PAD(); }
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

/* Board runs (2026-12-03): HOST_EXPECTED takes the dataset-0 reference from a blob made once per
 * cell on Spike (same ISA), instead of running the scalar reference on the board. DUMP_EXPECTED
 * prints that reference as hex and stops (used to make the blob). Nothing else changes. */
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
#ifdef HOST_EXPECTED
        memcpy_vectorized_bytes(expected, host_expected, sizeof expected);
#else
        reference();
        memcpy_vectorized_bytes(expected, &CHECK_OUTPUT, sizeof expected);
#endif
#ifdef DUMP_EXPECTED
        dump_bytes((const unsigned char *)expected, sizeof expected);
        printf("DUMP DONE\n");
        return 0;
#endif
        memset_vectorized_bytes(&CHECK_OUTPUT, 0xff, sizeof CHECK_OUTPUT);
        memset_vectorized_bytes(&CHECK_PADDED, 0xff, sizeof CHECK_PADDED);

        unsigned long packing = 0;
#ifdef CHECK_DINPUT_PREPARATION
        {
            unsigned long pack_start = counter();
            prepare_dinput_weights();
            packing = counter() - pack_start;
        }
        unsigned long start = counter();
        pad_dO_data();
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

#ifdef NO_CHECK
        /* 2026-12-03 board runs: in the reduction cells only simple.c is compared on the board; the other variants
         * are compared on Spike (same source). The error bound took ~100 s per run on the CVA6. Timed code unchanged. */
        printf("RESULT variant=%s data=%d counter=%lu padding=%lu kernel=%lu compaction=%lu total=%lu packing=%lu total_with_packing=%lu\n",
               VARIANT, dataset, elapsed, padding, kernel, compaction, total, packing, total + packing);
        continue;
#endif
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
#ifdef NO_CHECK
    printf("CHECK SKIPPED\n");
    return 0;
#endif
    printf("CHECK %s\n", failed ? "FAIL" : "PASS");
    return failed;
}

#endif
