// Correctness test for the generated convolution kernels (kernels.c).
//
// Every kernel in dse_kernels[] computes the pilot layer (3x3, stride 1,
// pad 1, C = K = 64, P = Q = 16) into the stream buffer F. The test compacts F
// and compares it, element by element and exactly, with a scalar reference
// computed in integers from the definition of the convolution.
//
// The data are small integers, so every partial sum is an integer below 2048
// in magnitude. That is exact in both fp32 and fp16, whatever the order of the
// additions, so any difference is a wrong term and not rounding.
//
// Build with -DSEW=32 or -DSEW=16. Only integers are printed: no float
// formatting and no 64-bit integer/float conversions are needed.
//
// Exit code: the number of failing kernels (0 = all pass).

#include <stdint.h>

#ifdef SPIKE
#include "printf.h"
#elif defined ARA_LINUX
#include <stdio.h>
#else
#include "printf.h"
#endif

// Last: defines the single-letter shape macros C, K, P, Q, S.
#include "dse.h"

#define MAX_KERNELS 2048
#ifndef NUM_DATA
#ifdef FPGA
#define NUM_DATA 1
#else
#define NUM_DATA 2
#endif
#endif
#define POISON 1234 // exact in fp16; never a valid result position by accident
#define PLUTO_CHECKSUM (-1477) // the Pluto self-check value for this layer

elem_t I[1][C][(P + 2) * WP + 2];
elem_t W[K][C][3][3];
elem_t bias[K];
elem_t F[1][K][S];
elem_t O[1][K][P][Q];

// Integer source data and reference.
static int8_t Xi[C][P][Q];
static int8_t Wi[K][C][3][3];
static int8_t Bi[K];
static int32_t O_ref[K][P][Q];

static int64_t cycles[2][MAX_KERNELS];
static int32_t mismatches[2][MAX_KERNELS];

// The Pluto self-check data (conv_nchw_stream.c: in_val, w_val, b_val).
static void fill_pluto(void)
{
    for (int c = 0; c < C; ++c)
        for (int y = 0; y < P; ++y)
            for (int x = 0; x < Q; ++x)
                Xi[c][y][x] = (int8_t)((c * 5 + y * 3 + x) % 7 - 3);
    for (int k = 0; k < K; ++k) {
        Bi[k] = (int8_t)(k % 3 - 1);
        for (int c = 0; c < C; ++c)
            for (int r = 0; r < 3; ++r)
                for (int s = 0; s < 3; ++s)
                    Wi[k][c][r][s] = (int8_t)((k * 3 + c * 5 + r * 7 + s * 11) % 5 - 2);
    }
}

static uint32_t lcg_state;

// Integer in [-n, n].
static int lcg_int(int n)
{
    lcg_state = lcg_state * 1664525u + 1013904223u;
    return (int)((lcg_state >> 8) % (uint32_t)(2 * n + 1)) - n;
}

// Non-periodic data in the same ranges as the Pluto pattern (inputs in
// [-3, 3], weights in [-2, 2], bias in [-1, 1]): an index that is off by a
// multiple of that pattern's period cannot hide here.
static void fill_random(void)
{
    lcg_state = 12345u;
    for (int c = 0; c < C; ++c)
        for (int y = 0; y < P; ++y)
            for (int x = 0; x < Q; ++x)
                Xi[c][y][x] = (int8_t)lcg_int(3);
    for (int k = 0; k < K; ++k) {
        Bi[k] = (int8_t)lcg_int(1);
        for (int c = 0; c < C; ++c)
            for (int r = 0; r < 3; ++r)
                for (int s = 0; s < 3; ++s)
                    Wi[k][c][r][s] = (int8_t)lcg_int(2);
    }
}

// The convolution from its definition, on the unpadded integer input.
static void scalar_conv_ref(void)
{
    for (int k = 0; k < K; ++k) {
        for (int oj = 0; oj < P; ++oj) {
            for (int oi = 0; oi < Q; ++oi) {
                int32_t acc = Bi[k];
                for (int c = 0; c < C; ++c) {
                    for (int r = 0; r < 3; ++r) {
                        for (int s = 0; s < 3; ++s) {
                            int y = oj + r - 1;
                            int x = oi + s - 1;
                            if (y >= 0 && y < P && x >= 0 && x < Q)
                                acc += Xi[c][y][x] * Wi[k][c][r][s];
                        }
                    }
                }
                O_ref[k][oj][oi] = acc;
            }
        }
    }
}

// Copies the integer data into the kernels' arrays, zero-padding the input.
static void load_arrays(void)
{
    for (int c = 0; c < C; ++c) {
        for (int y = 0; y < P + 2; ++y)
            for (int x = 0; x < WP; ++x)
                I[0][c][y * WP + x] = (y >= 1 && y <= P && x >= 1 && x <= Q)
                                          ? (elem_t)Xi[c][y - 1][x - 1]
                                          : (elem_t)0;
        // The 2 garbage positions of the last stream row read past the channel.
        I[0][c][(P + 2) * WP] = (elem_t)0;
        I[0][c][(P + 2) * WP + 1] = (elem_t)0;
    }
    for (int k = 0; k < K; ++k) {
        bias[k] = (elem_t)Bi[k];
        for (int c = 0; c < C; ++c)
            for (int r = 0; r < 3; ++r)
                for (int s = 0; s < 3; ++s)
                    W[k][c][r][s] = (elem_t)Wi[k][c][r][s];
    }
}

// An unrelated value everywhere, so a position a kernel never writes shows up.
static void poison_outputs(void)
{
    for (int k = 0; k < K; ++k) {
        for (int t = 0; t < S; ++t)
            F[0][k][t] = (elem_t)POISON;
        for (int oj = 0; oj < P; ++oj)
            for (int oi = 0; oi < Q; ++oi)
                O[0][k][oj][oi] = (elem_t)POISON;
    }
}

static void compact_stream_output(void)
{
    for (int k = 0; k < K; ++k)
        for (int oj = 0; oj < P; ++oj)
            for (int oi = 0; oi < Q; ++oi)
                O[0][k][oj][oi] = F[0][k][oj * WP + oi];
}

// Returns the number of elements of O that differ from the reference and
// prints the first one.
static int32_t compare_with_ref(const char *name)
{
    int32_t bad = 0;
    for (int k = 0; k < K; ++k) {
        for (int oj = 0; oj < P; ++oj) {
            for (int oi = 0; oi < Q; ++oi) {
                if (O[0][k][oj][oi] == (elem_t)O_ref[k][oj][oi])
                    continue;
                if (bad == 0)
                    printf("    %s: first mismatch at k=%d oj=%d oi=%d (stream t=%d): got %d, want %d\n",
                           name, k, oj, oi, oj * WP + oi, (int)O[0][k][oj][oi],
                           (int)O_ref[k][oj][oi]);
                bad++;
            }
        }
    }
    return bad;
}

static int64_t ref_checksum(void)
{
    int64_t sum = 0;
    for (int k = 0; k < K; ++k)
        for (int y = 0; y < P; ++y)
            for (int x = 0; x < Q; ++x)
                sum += (int64_t)O_ref[k][y][x] * ((k * 31 + y * 7 + x) % 13 + 1);
    return sum;
}

static inline int64_t cycle_count(void)
{
    int64_t c = 0;
    asm volatile("fence; csrr %0, cycle" : "=r"(c));
    return c;
}

// VLMAX of this run for each LMUL, at the SEW of this build.
static void report_vlmax(void)
{
    unsigned long int v1, v2, v4, v8;
    asm volatile("vsetvli %0, zero, e" SEWS ", m1, ta, ma" : "=r"(v1));
    asm volatile("vsetvli %0, zero, e" SEWS ", m2, ta, ma" : "=r"(v2));
    asm volatile("vsetvli %0, zero, e" SEWS ", m4, ta, ma" : "=r"(v4));
    asm volatile("vsetvli %0, zero, e" SEWS ", m8, ta, ma" : "=r"(v8));
    printf("SEW=%d VLEN=%lu VLMAX m1=%lu m2=%lu m4=%lu m8=%lu stream=%d DATASETS=%d\n",
           SEW, v1 * SEW, v1, v2, v4, v8, S, NUM_DATA);
}

// The Pluto-based kernels first, then the generated ones.
static const dse_kernel_t *kernel(int i)
{
    return i < dse_num_pluto_kernels ? &dse_pluto_kernels[i]
                                     : &dse_gen_kernels[i - dse_num_pluto_kernels];
}

int main(void)
{
    int n = dse_num_pluto_kernels + dse_num_gen_kernels;
    int ref_ok = 1;

    printf("\n== convolution DSE kernels: correctness ==\n");
    report_vlmax();
    if (n > MAX_KERNELS) {
        printf("too many kernels (%d > %d)\n", n, MAX_KERNELS);
        return 255;
    }

    for (int d = 0; d < NUM_DATA; ++d) {
        if (d == 0)
            fill_pluto();
        else
            fill_random();
        scalar_conv_ref();
        load_arrays();

        // The reference itself must give the Pluto checksum on the Pluto data.
        if (d == 0 && ref_checksum() != PLUTO_CHECKSUM) {
            printf("REFERENCE WRONG: checksum %d, expected %d\n", (int)ref_checksum(),
                   PLUTO_CHECKSUM);
            ref_ok = 0;
        }

        for (int i = 0; i < n; ++i) {
            poison_outputs();
            int64_t t0 = cycle_count();
            kernel(i)->fn();
            cycles[d][i] = cycle_count() - t0;
            compact_stream_output();
            mismatches[d][i] = compare_with_ref(kernel(i)->name);
        }
    }

    // On Spike the cycle CSR counts retired instructions, not Ara cycles.
    int fails = 0;
    printf("kernel result cycles_data0 cycles_data1 raw_index\n");
    for (int i = 0; i < n; ++i) {
        int bad = mismatches[0][i] != 0 || (NUM_DATA > 1 && mismatches[1][i] != 0);
        fails += bad;
        printf("%s %s %d %d %d\n", kernel(i)->name, bad ? "FAIL" : "PASS",
               (int)cycles[0][i], (NUM_DATA > 1 ? (int)cycles[1][i] : -1), kernel(i)->raw_index);
    }
    printf("== %d kernels, %d PASS, %d FAIL, reference %s ==\n", n, n - fails, fails,
           ref_ok ? "ok" : "WRONG");
    if (!ref_ok)
        return 255;
    return fails > 254 ? 254 : fails;
}
