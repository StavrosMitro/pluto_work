#include <math.h>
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
#define VARIANT "simple"
#endif

void UPDATE(float *, float *, const float *, float *, float *, const float *, float);

static float a[A_COUNT + 2], va[A_COUNT + 2], da[A_COUNT + 2];
static float b[B_COUNT + 2], vb[B_COUNT + 2], db[B_COUNT + 2];

static unsigned long counter(void)
{
#if defined(FPGA) || defined(SPIKE)
    unsigned long value;
    asm volatile("csrr %0, cycle" : "=r"(value) :: "memory");
    return value;
#else
    return 0;
#endif
}

static float sample(size_t p, unsigned dataset, unsigned kind)
{
    const uint32_t bits[] = {0, 0x80000000u, 0x7f800000u, 0xff800000u, 0x7fc00100u, 1, 0x80000001u};
    if (dataset == 2 && p % 11 < sizeof(bits) / sizeof(bits[0])) {
        union { uint32_t bits; float value; } item = { .bits = bits[(p + kind) % 7] };
        return item.value;
    }
    return (float)((int)((p * 19 + kind * 13 + dataset) % 127) - 63) * (dataset ? 0.125f : 0.001f);
}

static int equal(float value, float reference)
{
    union { float value; uint32_t bits; } got = { .value = value }, want = { .value = reference };
    return got.bits == want.bits || (isnan(value) && isnan(reference));
}

static void initialize(float *w, float *v, float *dw, size_t count, unsigned dataset, unsigned kind)
{
    w[0] = w[count + 1] = v[0] = v[count + 1] = dw[0] = dw[count + 1] = 1234.5f;
    for (size_t p = 0; p < count; ++p) {
        w[p + 1] = sample(p, dataset, kind);
        v[p + 1] = sample(p, dataset, kind + 1);
        dw[p + 1] = sample(p, dataset, kind + 2);
    }
}

static unsigned long check(const float *w, const float *v, const float *dw, size_t count,
                           unsigned dataset, unsigned kind, float decay, const float lr[2])
{
    unsigned long bad = w[0] != 1234.5f || w[count + 1] != 1234.5f ||
                        v[0] != 1234.5f || v[count + 1] != 1234.5f ||
                        dw[0] != 1234.5f || dw[count + 1] != 1234.5f;
    for (size_t p = 0; p < count; ++p) {
        float weight = sample(p, dataset, kind);
        float velocity = sample(p, dataset, kind + 1);
        const float gradient = sample(p, dataset, kind + 2);
        for (size_t step = 0; step < 2; ++step) {
            velocity = fmaf(-lr[step], fmaf(decay, weight, gradient), 0.9f * velocity);
            velocity = velocity > 1.0f ? 1.0f : (velocity < -1.0f ? -1.0f : velocity);
            weight += velocity;
        }
        bad += !equal(w[p + 1], weight) || !equal(v[p + 1], velocity) || !equal(dw[p + 1], gradient);
    }
    return bad;
}

int main(void)
{
#if defined(FPGA) || defined(SPIKE)
    unsigned long vlenb;
    asm volatile("csrr %0, vlenb" : "=r"(vlenb));
    printf("VLEN=%lu\n", vlenb * 8);
#endif
    int failed = 0;
    for (unsigned dataset = 0; dataset < DATASETS; ++dataset) {
        const float lr[2] = {dataset == 1 ? 0.75f : 0.01f, dataset == 2 ? 0.0f : 0.001f};
        initialize(a, va, da, A_COUNT, dataset, 0);
        initialize(b, vb, db, B_COUNT, dataset, 4);
        UPDATE(a + 1, va + 1, da + 1, b + 1, vb + 1, db + 1, lr[0]);
        const unsigned long start = counter();
        UPDATE(a + 1, va + 1, da + 1, b + 1, vb + 1, db + 1, lr[1]);
        const unsigned long end = counter();
        const unsigned long bad = check(a, va, da, A_COUNT, dataset, 0, A_DECAY, lr) +
                                  check(b, vb, db, B_COUNT, dataset, 4, 0.0f, lr);
        printf("RESULT variant=%s data=%u bad=%lu kernel=%lu total=%lu\n",
               VARIANT, dataset, bad, end - start, end - start);
        failed |= bad != 0;
    }
    printf("CHECK %s\n", failed ? "FAIL" : "PASS");
    return failed;
}
