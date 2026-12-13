#ifndef MINI_VGG_FC_PLUTO_CHECK_H
#define MINI_VGG_FC_PLUTO_CHECK_H

#include "memops_vec.h"
#include <stdint.h>
#include <string.h>
#if defined(FPGA) || defined(SPIKE)
#include "printf.h"
#else
#include <stdio.h>
#endif

#ifndef DATASETS
#define DATASETS 3
#endif
#ifndef FIRST_DATASET
#define FIRST_DATASET 0
#endif
#ifndef VARIANT
#define VARIANT "kernel"
#endif

void kernel(void);
#ifdef PACK_WEIGHTS
void prepare_weights(void);
#endif

static float sample(unsigned row, unsigned col, unsigned tensor, unsigned dataset)
{
    uint32_t bits = (row + 1) * 0x9e3779b9u ^ (col + 1) * 0x85ebca6bu;
    bits ^= (tensor + 1) * 0xc2b2ae35u ^ dataset * 0x27d4eb2fu;
    bits ^= bits >> 16;
    bits *= 0x7feb352du;
    bits ^= bits >> 15;
    if (dataset == 0)
        return ((int)(bits % 33) - 16) * 0x1p-5f;
    if (dataset == 2 && tensor == 0)
        return 0.0f;
    return ((int)(bits >> 8) - 8388608) * 0x1p-24f;
}

static void initialize(unsigned dataset)
{
#if defined(FORWARD) || defined(DWEIGHTS)
    for (unsigned n = 0; n < BATCH; ++n)
        for (unsigned c = 0; c < IN; ++c)
            I[n][c] = sample(n, c, 0, dataset);
#endif
#ifndef DWEIGHTS
    for (unsigned c = 0; c < IN; ++c)
        for (unsigned k = 0; k < OUT; ++k)
            W[c][k] = sample(c, k, 1, dataset);
#endif
#ifdef FORWARD
    for (unsigned k = 0; k < OUT; ++k)
        bias[k] = sample(0, k, 2, dataset);
#else
    for (unsigned n = 0; n < BATCH; ++n)
        for (unsigned k = 0; k < OUT; ++k) {
#ifdef TRANSPOSED
            dO_T[k][n] = sample(n, k, 0, dataset);
#else
            dO[n][k] = sample(n, k, 0, dataset);
#endif
        }
#endif
}

#if defined(WRITE_REFERENCE) || !defined(OFFLINE_REFERENCE)
static float expected[sizeof RESULT / sizeof(float)];

static void reference(void)
{
#ifdef FORWARD
    for (unsigned n = 0; n < BATCH; ++n)
        for (unsigned k = 0; k < OUT; ++k)
            expected[n * OUT + k] = bias[k];
    for (unsigned n = 0; n < BATCH; ++n)
        for (unsigned c = 0; c < IN; ++c)
            for (unsigned k = 0; k < OUT; ++k)
                expected[n * OUT + k] += I[n][c] * W[c][k];
#elif defined(DWEIGHTS)
    memset_vectorized_bytes(expected, 0, sizeof expected);
    for (unsigned c = 0; c < IN; ++c)
        for (unsigned n = 0; n < BATCH; ++n)
            for (unsigned k = 0; k < OUT; ++k)
                expected[c * OUT + k] += I[n][c] * dO[n][k];
#elif defined(TRANSPOSED)
    for (unsigned c = 0; c < IN; ++c)
        for (unsigned n = 0; n < BATCH; ++n) {
            float sum = 0.0f;
            for (unsigned k = 0; k < OUT; ++k)
                sum += W[c][k] * dO_T[k][n];
            expected[c * BATCH + n] = sum;
        }
#else
    for (unsigned n = 0; n < BATCH; ++n)
        for (unsigned c = 0; c < IN; ++c) {
            float sum = 0.0f;
            for (unsigned k = 0; k < OUT; ++k)
                sum += W[c][k] * dO[n][k];
            expected[n * IN + c] = sum;
        }
#endif
}
#else
extern const float expected[sizeof RESULT / sizeof(float)];
#endif

#ifdef WRITE_REFERENCE
int main(void)
{
    initialize(FIRST_DATASET);
    reference();
    return fwrite(expected, 1, sizeof expected, stdout) != sizeof expected;
}
#else
/* Board runs (2026-12-07, as the conv and operator cells): HOST_EXPECTED takes the dataset-0 reference from a blob
 * made once per cell on Spike (same ISA), instead of running the reference on the board. DUMP_EXPECTED prints that
 * reference as hex and stops (used to make the blob). Nothing else changes. */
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
    for (unsigned dataset = FIRST_DATASET; dataset < FIRST_DATASET + DATASETS; ++dataset) {
        initialize(dataset);
#if defined(HOST_EXPECTED)
        memcpy_vectorized_bytes(expected, host_expected, sizeof expected);
#elif !defined(OFFLINE_REFERENCE)
        reference();
#endif
#ifdef DUMP_EXPECTED
        dump_bytes((const unsigned char *)expected, sizeof expected);
        printf("DUMP DONE\n");
        return 0;
#endif
        memset_vectorized_bytes(RESULT, 0xff, sizeof RESULT);
#ifdef FUSED_RELU
        memset_vectorized_bytes(R, 0xff, sizeof R);
#endif
#ifdef PACK_WEIGHTS
        memset_vectorized_bytes(WT, 0xff, sizeof WT);
#endif
        const unsigned long start = counter();
#ifdef PACK_WEIGHTS
        prepare_weights();
#endif
        const unsigned long packed = counter();
        kernel();
        const unsigned long end = counter();

        unsigned long errors = 0;
        const unsigned char *output = (const unsigned char *)RESULT;
        for (size_t i = 0; i < sizeof expected / sizeof(float); ++i) {
            errors += memcmp(output + i * sizeof(float), &expected[i], sizeof(float)) != 0;
#ifdef FUSED_RELU
            const float activation = expected[i] > 0.0f ? expected[i] : 0.0f;
            const unsigned char *activated = (const unsigned char *)R;
            errors += memcmp(activated + i * sizeof(float), &activation, sizeof(float)) != 0;
#endif
        }
        failed |= errors != 0;
        printf("RESULT variant=%s data=%u bad=%lu packing=%lu kernel=%lu total=%lu\n",
               VARIANT, dataset, errors, packed - start, end - packed, end - start);
    }
    printf("CHECK %s\n", failed ? "FAIL" : "PASS");
    return failed;
}
#endif
#endif
