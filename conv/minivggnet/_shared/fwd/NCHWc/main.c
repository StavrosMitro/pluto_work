// Correctness test for the NCHWc kernels of one (layer, B).
//
// Every kernel computes the layer (3x3, stride 1, pad 1) into O in NCHWc.
// The test packs the data from NCHW, runs the kernel, unpacks O and compares
// it, element by element and exactly, with a scalar reference computed in
// integers from the definition of the convolution. Same test as
// nchw/main.c, with the pack/unpack around the kernel (not timed).
//
// The data are small integers (inputs in [-3, 3], weights in [-2, 2], bias in
// [-1, 1]). For C = 32 every partial sum stays below 2048 (exact in fp16 and
// fp32); for C = 64 it can reach 3457, exact in fp32 only.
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

#include "dse.h"

#define MAX_KERNELS 512
#ifndef NUM_DATA
#ifdef FPGA
#define NUM_DATA 1
#else
#define NUM_DATA 2
#endif
#endif
#define POISON 1234 // exact in fp16; never a valid result by accident
#ifndef REF_CHECKSUM
#error "build with -DREF_CHECKSUM (the Pluto self-check value of the layer)"
#endif

elem_t I[1][LCB][LP + 2][LQ + 2][BLK];
elem_t W[LKB][LCB][3][3][BLK][BLK];
elem_t bias[LKB][BLK];
elem_t O[1][LKB][LP][LQ][BLK];

static int8_t Xi[LC][LP][LQ];
static int8_t Wi[LK][LC][3][3];
static int8_t Bi[LK];
static int32_t O_ref[LK][LP][LQ];

static int32_t cycles[2][MAX_KERNELS];
static int32_t mismatches[2][MAX_KERNELS];

// The Pluto self-check data (conv_nchwc_rb.c: in_val, w_val, b_val).
static void fill_pluto(void)
{
    for (int c = 0; c < LC; ++c)
        for (int y = 0; y < LP; ++y)
            for (int x = 0; x < LQ; ++x)
                Xi[c][y][x] = (int8_t)((c * 5 + y * 3 + x) % 7 - 3);
    for (int k = 0; k < LK; ++k) {
        Bi[k] = (int8_t)(k % 3 - 1);
        for (int c = 0; c < LC; ++c)
            for (int r = 0; r < 3; ++r)
                for (int s = 0; s < 3; ++s)
                    Wi[k][c][r][s] = (int8_t)((k * 3 + c * 5 + r * 7 + s * 11) % 5 - 2);
    }
}

static uint32_t lcg_state;

static int lcg_int(int n)
{
    lcg_state = lcg_state * 1664525u + 1013904223u;
    return (int)((lcg_state >> 8) % (uint32_t)(2 * n + 1)) - n;
}

// Non-periodic data in the same ranges as the Pluto pattern.
static void fill_random(void)
{
    lcg_state = 12345u;
    for (int c = 0; c < LC; ++c)
        for (int y = 0; y < LP; ++y)
            for (int x = 0; x < LQ; ++x)
                Xi[c][y][x] = (int8_t)lcg_int(3);
    for (int k = 0; k < LK; ++k) {
        Bi[k] = (int8_t)lcg_int(1);
        for (int c = 0; c < LC; ++c)
            for (int r = 0; r < 3; ++r)
                for (int s = 0; s < 3; ++s)
                    Wi[k][c][r][s] = (int8_t)lcg_int(2);
    }
}

static void scalar_conv_ref(void)
{
    for (int k = 0; k < LK; ++k)
        for (int oj = 0; oj < LP; ++oj)
            for (int oi = 0; oi < LQ; ++oi) {
                int32_t acc = Bi[k];
                for (int c = 0; c < LC; ++c)
                    for (int r = 0; r < 3; ++r)
                        for (int s = 0; s < 3; ++s) {
                            int y = oj + r - 1, x = oi + s - 1;
                            if (y >= 0 && y < LP && x >= 0 && x < LQ)
                                acc += Xi[c][y][x] * Wi[k][c][r][s];
                        }
                O_ref[k][oj][oi] = acc;
            }
}

// NCHW integers -> NCHWc arrays of the kernels (the border stays 0).
static void pack(void)
{
    for (int cb = 0; cb < LCB; ++cb)
        for (int y = 0; y < LP + 2; ++y)
            for (int x = 0; x < LQ + 2; ++x)
                for (int cc = 0; cc < BLK; ++cc)
                    I[0][cb][y][x][cc] = (y >= 1 && y <= LP && x >= 1 && x <= LQ)
                                             ? (elem_t)Xi[cb * BLK + cc][y - 1][x - 1]
                                             : (elem_t)0;
    for (int kb = 0; kb < LKB; ++kb)
        for (int cb = 0; cb < LCB; ++cb)
            for (int r = 0; r < 3; ++r)
                for (int s = 0; s < 3; ++s)
                    for (int cc = 0; cc < BLK; ++cc)
                        for (int kk = 0; kk < BLK; ++kk)
                            W[kb][cb][r][s][cc][kk] = (elem_t)Wi[kb * BLK + kk][cb * BLK + cc][r][s];
    for (int kb = 0; kb < LKB; ++kb)
        for (int kk = 0; kk < BLK; ++kk)
            bias[kb][kk] = (elem_t)Bi[kb * BLK + kk];
}

static void poison_outputs(void)
{
    for (int kb = 0; kb < LKB; ++kb)
        for (int y = 0; y < LP; ++y)
            for (int x = 0; x < LQ; ++x)
                for (int kk = 0; kk < BLK; ++kk)
                    O[0][kb][y][x][kk] = (elem_t)POISON;
}

// Only run after a convolution mismatch, outside the timed kernel. This
// distinguishes scalar-visible packing corruption from an output mismatch;
// it does not prove what a vector load observes through the hardware caches.
static void diagnose_packed(int dataset)
{
    int bad_i = 0, bad_w = 0, bad_bias = 0;
    for (int cb = 0; cb < LCB; ++cb)
        for (int y = 0; y < LP + 2; ++y)
            for (int x = 0; x < LQ + 2; ++x)
                for (int cc = 0; cc < BLK; ++cc) {
                    elem_t want = (y >= 1 && y <= LP && x >= 1 && x <= LQ)
                                      ? (elem_t)Xi[cb * BLK + cc][y - 1][x - 1] : (elem_t)0;
                    bad_i += I[0][cb][y][x][cc] != want;
                }
    for (int kb = 0; kb < LKB; ++kb)
        for (int cb = 0; cb < LCB; ++cb)
            for (int r = 0; r < 3; ++r)
                for (int s = 0; s < 3; ++s)
                    for (int cc = 0; cc < BLK; ++cc)
                        for (int kk = 0; kk < BLK; ++kk)
                            bad_w += W[kb][cb][r][s][cc][kk]
                                     != (elem_t)Wi[kb * BLK + kk][cb * BLK + cc][r][s];
    for (int kb = 0; kb < LKB; ++kb)
        for (int kk = 0; kk < BLK; ++kk)
            bad_bias += bias[kb][kk] != (elem_t)Bi[kb * BLK + kk];
    printf("    packed dataset=%d (scalar check): I=%d W=%d bias=%d mismatches\n",
           dataset, bad_i, bad_w, bad_bias);
}

// Unpack O and count the elements that differ from the reference.
static int32_t compare_with_ref(const char *name, int dataset)
{
    int32_t bad = 0;
    for (int k = 0; k < LK; ++k)
        for (int oj = 0; oj < LP; ++oj)
            for (int oi = 0; oi < LQ; ++oi) {
                elem_t got = O[0][k / BLK][oj][oi][k % BLK];
                if (got == (elem_t)O_ref[k][oj][oi])
                    continue;
                if (bad == 0) {
                    printf("    %s dataset=%d: first mismatch at k=%d oj=%d oi=%d: got %d, want %d\n", name, dataset, k, oj, oi,
                           (int)got, (int)O_ref[k][oj][oi]);
                    diagnose_packed(dataset);
                }
                bad++;
            }
    return bad;
}

static int64_t ref_checksum(void)
{
    int64_t sum = 0;
    for (int k = 0; k < LK; ++k)
        for (int y = 0; y < LP; ++y)
            for (int x = 0; x < LQ; ++x)
                sum += (int64_t)O_ref[k][y][x] * ((k * 31 + y * 7 + x) % 13 + 1);
    return sum;
}

static inline int64_t cycle_count(void)
{
    int64_t c = 0;
    asm volatile("fence; csrr %0, cycle" : "=r"(c) :: "memory");
    return c;
}

// Larger LMULs are useful only while they increase the number of output
// channels covered by one vector. Keep the first LMUL that covers BLK, even
// when its last strip is partial; all subsequent LMULs only reserve registers.
static int lmul_adds_vl(int lmul, unsigned long vlmax1)
{
    return lmul == 1 || vlmax1 * (unsigned long)(lmul / 2) < BLK;
}

static unsigned long report_vlmax(void)
{
    unsigned long v1, v2, v4, v8;
    asm volatile("vsetvli %0, zero, e" SEWS ", m1, ta, ma" : "=r"(v1));
    asm volatile("vsetvli %0, zero, e" SEWS ", m2, ta, ma" : "=r"(v2));
    asm volatile("vsetvli %0, zero, e" SEWS ", m4, ta, ma" : "=r"(v4));
    asm volatile("vsetvli %0, zero, e" SEWS ", m8, ta, ma" : "=r"(v8));
    printf("SEW=%d VLEN=%lu VLMAX m1=%lu m2=%lu m4=%lu m8=%lu layer C=%d K=%d P=%d Q=%d B=%d DATASETS=%d\n", SEW,
           v1 * SEW, v1, v2, v4, v8, LC, LK, LP, LQ, BLK, NUM_DATA);
    for (int lmul = 1; lmul <= 8; lmul *= 2) {
        unsigned long capacity = v1 * (unsigned long)lmul;
        unsigned long active = capacity < BLK ? capacity : BLK;
        printf("LMUL=%d VL=%lu VLMAX=%lu utilization=%lu%% %s\n", lmul, active, capacity,
               active * 100 / capacity, lmul_adds_vl(lmul, v1) ? "eligible" : "SKIP: no VL gain");
    }
    return v1;
}

int main(void)
{
    int n = dse_num_kernels;
    int ref_ok = 1;
    int skipped[MAX_KERNELS] = {0};
    int num_skipped = 0;

    printf("\n== NCHWc kernels: correctness ==\n");
    unsigned long vlmax1 = report_vlmax();
    if (n > MAX_KERNELS) {
        printf("too many kernels (%d > %d)\n", n, MAX_KERNELS);
        return 255;
    }
    for (int i = 0; i < n; ++i) {
        skipped[i] = !lmul_adds_vl(dse_kernels[i].lmul, vlmax1);
        num_skipped += skipped[i];
    }
    for (int d = 0; d < NUM_DATA; ++d) {
        if (d == 0)
            fill_pluto();
        else
            fill_random();
        scalar_conv_ref();
        pack();
        if (d == 0 && ref_checksum() != REF_CHECKSUM) {
            printf("REFERENCE WRONG: checksum %d, expected %d\n", (int)ref_checksum(), REF_CHECKSUM);
            ref_ok = 0;
        }
        for (int i = 0; i < n; ++i) {
            if (skipped[i])
                continue;
            poison_outputs();
            int64_t t0 = cycle_count();
            dse_kernels[i].fn();
            cycles[d][i] = (int32_t)(cycle_count() - t0);
            mismatches[d][i] = compare_with_ref(dse_kernels[i].name, d);
        }
    }
    // On Spike the cycle CSR counts retired instructions, not Ara cycles.
    int fails = 0;
    printf("kernel result cycles_data0 cycles_data1\n");
    for (int i = 0; i < n; ++i) {
        if (skipped[i]) {
            printf("%s SKIP 0 0\n", dse_kernels[i].name);
            continue;
        }
        int bad = mismatches[0][i] != 0 || (NUM_DATA > 1 && mismatches[1][i] != 0);
        fails += bad;
        printf("%s %s %d %d\n", dse_kernels[i].name, bad ? "FAIL" : "PASS", (int)cycles[0][i],
               (NUM_DATA > 1 ? (int)cycles[1][i] : -1));
    }
    printf("== %d kernels, %d PASS, %d FAIL, %d SKIP, reference %s ==\n", n, n - fails - num_skipped,
           fails, num_skipped, ref_ok ? "ok" : "WRONG");
    if (!ref_ok)
        return 255;
    return fails > 254 ? 254 : fails;
}
