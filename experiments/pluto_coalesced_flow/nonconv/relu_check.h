#include <stddef.h>
#include <stdint.h>

#if defined(FPGA) || defined(SPIKE)
#include "printf.h"
#else
#include <stdio.h>
#endif

#ifndef DATASETS
#define DATASETS 3
#endif
#ifndef VARIANT
#define VARIANT "kernel"
#endif

static float x[ELEMENTS], y[ELEMENTS];
#if BACKWARD
static float dy[ELEMENTS];
void kernel(const float *, float *, const float *);
#else
void kernel(const float *, float *);
#endif

static float from_bits(uint32_t bits)
{
    union { uint32_t bits; float value; } item = { .bits = bits };
    return item.value;
}

static uint32_t to_bits(float value)
{
    union { uint32_t bits; float value; } item = { .value = value };
    return item.bits;
}

static unsigned long cycles(void)
{
#if defined(FPGA) || defined(SPIKE)
    unsigned long count;
    asm volatile("rdcycle %0" : "=r"(count) :: "memory");
    return count;
#else
    return 0;
#endif
}

int main(void)
{
#if defined(FPGA) || defined(SPIKE)
    unsigned long vlenb;
    asm volatile("csrr %0, vlenb" : "=r"(vlenb));
    printf("VLEN=%lu\n", vlenb * 8);
#endif
    const uint32_t edge[] = {0, 0x80000000u, 0x7f800000u, 0xff800000u, 0x7fc00100u, 1, 0x80000001u};
    int failed = 0;
    for (unsigned dataset = 0; dataset < DATASETS; ++dataset) {
        for (size_t i = 0; i < ELEMENTS; ++i) {
            x[i] = dataset == 1 ? from_bits(edge[i % (sizeof edge / sizeof edge[0])])
                                : (float)((int)((i * 13 + dataset) % 101) - 50) * 0.125f;
            y[i] = from_bits(0x7fc00200u);
#if BACKWARD
            dy[i] = dataset == 2 ? from_bits(edge[i % (sizeof edge / sizeof edge[0])])
                                 : (float)((int)((i * 17) % 91) - 45) * 0.25f;
#endif
        }
        const unsigned long start = cycles();
#if BACKWARD
        kernel(x, y, dy);
#else
        kernel(x, y);
#endif
        const unsigned long end = cycles();
        unsigned long bad = 0;
        for (size_t i = 0; i < ELEMENTS; ++i) {
#if BACKWARD
            const float ref = x[i] > 0.0f ? dy[i] : 0.0f;
#else
            const float ref = x[i] > 0.0f ? x[i] : 0.0f;
#endif
            bad += to_bits(y[i]) != to_bits(ref);
        }
        printf("RESULT variant=%s data=%u bad=%lu kernel=%lu\n", VARIANT, dataset, bad, end - start);
        failed |= bad != 0;
    }
    return failed;
}
