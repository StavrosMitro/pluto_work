#ifndef MINI_VGG_BATCHNORM_CHECK_H
#define MINI_VGG_BATCHNORM_CHECK_H

#include "memops_vec.h"
#include <math.h>
#include <stdint.h>
#include <string.h>
#if defined(FPGA) || defined(SPIKE)
#include "printf.h"
#else
#include <stdio.h>
#endif

#define N 32
#define M (N * S)
#define ELEMENTS (M * C)
#ifndef DATASETS
#define DATASETS 3
#endif
#ifndef VARIANT
#define VARIANT "kernel"
#endif

#if defined(NCHW)
typedef float Tensor[N][C][S];
#define AT(a, p, c) (a)[(p) / S][c][(p) % S]
#elif defined(NHWC)
typedef float Tensor[N][S][C];
#define AT(a, p, c) (a)[(p) / S][(p) % S][c]
#else
typedef float Tensor[N][C];
#define AT(a, p, c) (a)[p][c]
#endif

static Tensor input, output, normalized;
static float bn_gamma[C], variance[C], inv[C];

#ifdef BACKWARD
static Tensor dxnorm;
static float d_gamma[C], d_beta[C], S1[C], S2[C];
void kernel(const Tensor, const Tensor, const float[C], const float[C],
            Tensor, float[C], float[C], float[C], float[C], Tensor, float[C]);
#else
static float beta[C], mean[C], running_mean[C], running_var[C], sum[C], sq[C];
void kernel(const Tensor, Tensor, Tensor, const float[C], const float[C],
            float[C], float[C], float[C], float[C], float[C], float[C], float[C]);
#endif

struct Reference {
    Tensor output;
    Tensor saved;
#ifdef BACKWARD
    float gradient[C], bias[C], s1[C], s2[C], inv[C];
    float scale[4][C];
#else
    float mean[C], variance[C], running_mean[C], running_var[C], sum[C], sq[C], inv[C];
    float sum_abs[C];
#endif
};

#ifndef OFFLINE_REFERENCE
static struct Reference ref;
#endif

/* Board runs (2026-12-07, as the conv cells since 2026-12-03): HOST_EXPECTED takes the dataset-0 reference
 * (struct Reference) from a blob made once per cell on Spike (same ISA), instead of running the reference on
 * the board. DUMP_EXPECTED prints that reference as hex and stops (used to make the blob). Nothing else
 * changes, apart from the VLEN= line that the conv and pooling harnesses also print first. */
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

static void initialize(unsigned dataset)
{
    uint32_t state = 17 + dataset;
    memset_vectorized_bytes(output, 0xff, sizeof output);
    memset_vectorized_bytes(inv, 0xff, sizeof inv);
#ifdef BACKWARD
    memset_vectorized_bytes(dxnorm, 0xff, sizeof dxnorm);
    memset_vectorized_bytes(d_beta, 0xff, sizeof d_beta);
    memset_vectorized_bytes(d_gamma, 0xff, sizeof d_gamma);
    memset_vectorized_bytes(S1, 0xff, sizeof S1);
    memset_vectorized_bytes(S2, 0xff, sizeof S2);
#else
    memset_vectorized_bytes(normalized, 0xff, sizeof normalized);
    memset_vectorized_bytes(mean, 0xff, sizeof mean);
    memset_vectorized_bytes(variance, 0xff, sizeof variance);
    memset_vectorized_bytes(sum, 0xff, sizeof sum);
    memset_vectorized_bytes(sq, 0xff, sizeof sq);
#endif
    for (int c = 0; c < C; ++c) {
        bn_gamma[c] = 0.75f + sample(&state);
#ifdef BACKWARD
        variance[c] = dataset == 1 ? 0.0f : 0.5f + sample(&state);
#else
        beta[c] = sample(&state);
        running_mean[c] = sample(&state);
        running_var[c] = 0.5f + sample(&state);
#endif
        for (int p = 0; p < M; ++p) {
            float x = sample(&state);
#ifdef BACKWARD
            AT(normalized, p, c) = dataset == 1 ? 0.0f : 2.0f * sample(&state);
            AT(input, p, c) = dataset == 2 ? x + 0.25f : x;
#else
            if (dataset == 1)
                x = (c % 5) * 0.25f;
            if (dataset == 2)
                x = 8.0f + (int)(x * 32.0f) * 0x1p-5f;
            AT(input, p, c) = x;
#endif
        }
    }
}

#ifndef OFFLINE_REFERENCE
static void reference(void)
{
    for (int c = 0; c < C; ++c) {
#ifdef BACKWARD
        double dg = 0, db = 0, s1 = 0, s2 = 0;
        double abs_dg = 0, abs_db = 0, abs_s1 = 0, abs_s2 = 0;
        for (int p = 0; p < M; ++p) {
            const double grad = AT(input, p, c);
            const double x = AT(normalized, p, c);
            const double dn = grad * bn_gamma[c];
            AT(ref.saved, p, c) = (float)dn;
            dg += grad * x;
            db += grad;
            s1 += dn;
            s2 += dn * x;
            abs_dg += __builtin_fabs(grad * x);
            abs_db += __builtin_fabs(grad);
            abs_s1 += __builtin_fabs(dn);
            abs_s2 += __builtin_fabs(dn * x);
        }
        ref.gradient[c] = (float)dg;
        ref.bias[c] = (float)db;
        ref.s1[c] = (float)s1;
        ref.s2[c] = (float)s2;
        ref.scale[0][c] = (float)abs_dg;
        ref.scale[1][c] = (float)abs_db;
        ref.scale[2][c] = (float)abs_s1;
        ref.scale[3][c] = (float)abs_s2;
        ref.inv[c] = 1.0f / sqrtf(variance[c] + 1.0e-5f);
        for (int p = 0; p < M; ++p) {
            const double x = AT(normalized, p, c);
            AT(ref.output, p, c) = (float)(ref.inv[c] *
                                    (AT(ref.saved, p, c) - (s1 + x * s2) / M));
        }
#else
        double total = 0, total_abs = 0, square = 0;
        for (int p = 0; p < M; ++p) {
            const double x = AT(input, p, c);
            total += x;
            total_abs += __builtin_fabs(x);
        }
        const double mu = total / M;
        for (int p = 0; p < M; ++p) {
            const double centered = AT(input, p, c) - mu;
            square += centered * centered;
        }
        const double var = square / M;
        ref.sum[c] = (float)total;
        ref.sum_abs[c] = (float)total_abs;
        ref.sq[c] = (float)square;
        ref.mean[c] = (float)mu;
        ref.variance[c] = (float)var;
        ref.inv[c] = 1.0f / sqrtf((float)var + 1.0e-5f);
        ref.running_mean[c] = (float)(0.9 * running_mean[c] + 0.1 * mu);
        ref.running_var[c] = (float)(0.9 * running_var[c] + 0.1 * var * M / (M - 1));
        for (int p = 0; p < M; ++p) {
            const float norm = (float)((AT(input, p, c) - mu) * ref.inv[c]);
            AT(ref.saved, p, c) = norm;
            AT(ref.output, p, c) = (float)((double)bn_gamma[c] * norm + beta[c]);
        }
#endif
    }
}
#endif

#ifdef WRITE_REFERENCE
int main(void)
{
    for (unsigned dataset = 0; dataset < DATASETS; ++dataset) {
        initialize(dataset);
        reference();
        if (fwrite(&ref, 1, sizeof ref, stdout) != sizeof ref)
            return 1;
    }
    return 0;
}
#else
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

static int mismatch(float value, float expected, float atol, float rtol)
{
    return !(__builtin_fabsf(value - expected) <= atol + rtol * __builtin_fabsf(expected));
}

#ifdef OFFLINE_REFERENCE
extern const struct Reference references[];
#endif

static unsigned long check(const struct Reference *expected)
{
    unsigned long errors = 0;
    for (int c = 0; c < C; ++c) {
#ifdef BACKWARD
        const float got[] = {d_gamma[c], d_beta[c], S1[c], S2[c]};
        const float want[] = {expected->gradient[c], expected->bias[c], expected->s1[c], expected->s2[c]};
        for (int i = 0; i < 4; ++i)
            errors += mismatch(got[i], want[i], 2.0e-5f + 2.0e-5f * expected->scale[i][c], 0);
#else
        errors += mismatch(sum[c], expected->sum[c], 2.0e-5f + 2.0e-5f * expected->sum_abs[c], 0);
        errors += mismatch(mean[c], expected->mean[c], 1.0e-5f, 2.0e-5f);
        errors += mismatch(sq[c], expected->sq[c], 2.0e-5f, 1.0e-4f);
        errors += mismatch(variance[c], expected->variance[c], 1.0e-6f, 1.0e-4f);
        errors += mismatch(running_mean[c], expected->running_mean[c], 1.0e-5f, 2.0e-5f);
        errors += mismatch(running_var[c], expected->running_var[c], 1.0e-6f, 1.0e-4f);
#endif
        errors += mismatch(inv[c], expected->inv[c], 1.0e-6f, 1.0e-4f);
        for (int p = 0; p < M; ++p) {
#ifdef BACKWARD
            errors += mismatch(AT(dxnorm, p, c), AT(expected->saved, p, c), 1.0e-6f, 2.0e-6f);
#else
            errors += mismatch(AT(normalized, p, c), AT(expected->saved, p, c), 4.0e-5f, 3.0e-4f);
#endif
            errors += mismatch(AT(output, p, c), AT(expected->output, p, c), 4.0e-5f, 3.0e-4f);
        }
    }
    return errors;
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
#if defined(HOST_EXPECTED)
        memcpy_vectorized_bytes(&ref, host_expected, sizeof ref);
#elif !defined(OFFLINE_REFERENCE)
        reference();
#endif
#ifdef DUMP_EXPECTED
        dump_bytes((const unsigned char *)&ref, sizeof ref);
        printf("DUMP DONE\n");
        return 0;
#endif
        const unsigned long start = counter();
#ifdef BACKWARD
        kernel(input, normalized, bn_gamma, variance, dxnorm, d_gamma, d_beta, S1, S2, output, inv);
#else
        kernel(input, output, normalized, bn_gamma, beta, mean, variance, running_mean, running_var, sum, sq, inv);
#endif
        const unsigned long end = counter();
#ifdef OFFLINE_REFERENCE
        unsigned long errors = check(&references[dataset]);
#else
        unsigned long errors = check(&ref);
#endif
        failed |= errors != 0;
        printf("RESULT variant=%s data=%u bad=%lu kernel=%lu\n", VARIANT, dataset, errors, end - start);
    }
    printf("CHECK %s\n", failed ? "FAIL" : "PASS");
    return failed;
}
#endif
#endif
