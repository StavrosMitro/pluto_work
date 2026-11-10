// Correctness and cycle test for the stride-2 NHWC kernels of one group
// (k tile TK, weight layout WPACK). Same test as nchwc/main.c, adapted:
//
// Every kernel computes the layer (3x3, stride 2, pad 1) into O (NHWC). The
// test packs the data, runs the kernel, unpacks O and compares it, element by
// element and exactly, with a reference from the definition of the
// convolution. Dataset 0 is the Pluto self-check pattern; its reference is the
// table ref_data0.h (gen_ref.c), so the board does not compute it. On Spike
// (NUM_DATA = 2) the reference is computed for both datasets and the table is
// checked against it.
//
// The data are small integers (inputs in [-3, 3], weights in [-2, 2], bias in
// [-1, 1]). With C = 256 every partial sum stays below 2^14: exact in fp32.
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

#include "data.h"
#include "dse.h"
#include "ref_data0.h"

#define MAX_KERNELS 512
#ifndef NUM_DATA
#ifdef FPGA
#define NUM_DATA 1
#else
#define NUM_DATA 2
#endif
#endif
#define POISON 1234 // never a valid result by accident

elem_t I[1][LIH][LIW][LC];
#if WPACK
elem_t W[LKT][3][3][LC][TK];
#else
elem_t W[3][3][LC][LKT][TK];
#endif
elem_t bias[LKT][TK];
elem_t O[1][LP][LQ][LKT][TK];

static int8_t Xi[STRIDE * LP][STRIDE * LQ][LC]; // unpadded input, NHWC
static int8_t Wi[LK][3][3][LC];
static int8_t Bi[LK];
static int32_t O_ref[LK][LP][LQ];

static int32_t cycles[2][MAX_KERNELS];
static int32_t mismatches[2][MAX_KERNELS];

static void fill_pluto(void)
{
    for (int y = 0; y < STRIDE * LP; ++y)
        for (int x = 0; x < STRIDE * LQ; ++x)
            for (int c = 0; c < LC; ++c)
                Xi[y][x][c] = (int8_t)data0_in(c, y, x);
    for (int k = 0; k < LK; ++k) {
        Bi[k] = (int8_t)data0_b(k);
        for (int r = 0; r < 3; ++r)
            for (int s = 0; s < 3; ++s)
                for (int c = 0; c < LC; ++c)
                    Wi[k][r][s][c] = (int8_t)data0_w(k, c, r, s);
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
    for (int y = 0; y < STRIDE * LP; ++y)
        for (int x = 0; x < STRIDE * LQ; ++x)
            for (int c = 0; c < LC; ++c)
                Xi[y][x][c] = (int8_t)lcg_int(3);
    for (int k = 0; k < LK; ++k) {
        Bi[k] = (int8_t)lcg_int(1);
        for (int r = 0; r < 3; ++r)
            for (int s = 0; s < 3; ++s)
                for (int c = 0; c < LC; ++c)
                    Wi[k][r][s][c] = (int8_t)lcg_int(2);
    }
}

static void scalar_conv_ref(void)
{
    for (int k = 0; k < LK; ++k)
        for (int oj = 0; oj < LP; ++oj)
            for (int oi = 0; oi < LQ; ++oi) {
                int32_t acc = Bi[k];
                for (int r = 0; r < 3; ++r)
                    for (int s = 0; s < 3; ++s) {
                        int y = STRIDE * oj + r - 1, x = STRIDE * oi + s - 1;
                        if (y < 0 || y >= STRIDE * LP || x < 0 || x >= STRIDE * LQ)
                            continue;
                        for (int c = 0; c < LC; ++c)
                            acc += Xi[y][x][c] * Wi[k][r][s][c];
                    }
                O_ref[k][oj][oi] = acc;
            }
}

static void table_ref(void)
{
    for (int k = 0; k < LK; ++k)
        for (int oj = 0; oj < LP; ++oj)
            for (int oi = 0; oi < LQ; ++oi)
                O_ref[k][oj][oi] = REF0[k][oj][oi];
}

static int table_matches(void)
{
    for (int k = 0; k < LK; ++k)
        for (int oj = 0; oj < LP; ++oj)
            for (int oi = 0; oi < LQ; ++oi)
                if (O_ref[k][oj][oi] != REF0[k][oj][oi])
                    return 0;
    return 1;
}

// Integers -> the arrays of the kernels (the border stays 0).
static void pack(void)
{
    for (int y = 0; y < LIH; ++y)
        for (int x = 0; x < LIW; ++x)
            for (int c = 0; c < LC; ++c)
                I[0][y][x][c] = (y >= 1 && y <= STRIDE * LP && x >= 1 && x <= STRIDE * LQ)
                                    ? (elem_t)Xi[y - 1][x - 1][c]
                                    : (elem_t)0;
    for (int k = 0; k < LK; ++k)
        for (int c = 0; c < LC; ++c)
            for (int r = 0; r < 3; ++r)
                for (int s = 0; s < 3; ++s)
                    WAT(k, c, r, s) = (elem_t)Wi[k][r][s][c];
    for (int k = 0; k < LK; ++k)
        bias[k / TK][k % TK] = (elem_t)Bi[k];
}

static void poison_outputs(void)
{
    for (int y = 0; y < LP; ++y)
        for (int x = 0; x < LQ; ++x)
            for (int k = 0; k < LK; ++k)
                O[0][y][x][k / TK][k % TK] = (elem_t)POISON;
}

// Unpack O and count the elements that differ from the reference.
static int32_t compare_with_ref(const char *name, int dataset)
{
    int32_t bad = 0;
    for (int k = 0; k < LK; ++k)
        for (int oj = 0; oj < LP; ++oj)
            for (int oi = 0; oi < LQ; ++oi) {
                elem_t got = O[0][oj][oi][k / TK][k % TK];
                if (got == (elem_t)O_ref[k][oj][oi])
                    continue;
                if (bad == 0)
                    printf("    %s dataset=%d: first mismatch at k=%d oj=%d oi=%d: got %d, want %d\n", name, dataset, k,
                           oj, oi, (int)got, (int)O_ref[k][oj][oi]);
                bad++;
            }
    return bad;
}

static inline int64_t cycle_count(void)
{
    int64_t c = 0;
    asm volatile("fence; csrr %0, cycle" : "=r"(c) :: "memory");
    return c;
}

// Larger LMULs are useful only while they increase the number of output
// channels covered by one vector. Keep the first LMUL that covers the TK
// channels of a tile, even when its last strip is partial.
static int lmul_adds_vl(int lmul, unsigned long vlmax1)
{
    return lmul == 1 || vlmax1 * (unsigned long)(lmul / 2) < TK;
}

static unsigned long report_vlmax(void)
{
    unsigned long v1, v2, v4, v8;
    asm volatile("vsetvli %0, zero, e" SEWS ", m1, ta, ma" : "=r"(v1));
    asm volatile("vsetvli %0, zero, e" SEWS ", m2, ta, ma" : "=r"(v2));
    asm volatile("vsetvli %0, zero, e" SEWS ", m4, ta, ma" : "=r"(v4));
    asm volatile("vsetvli %0, zero, e" SEWS ", m8, ta, ma" : "=r"(v8));
    printf("SEW=%d VLEN=%lu VLMAX m1=%lu m2=%lu m4=%lu m8=%lu layer C=%d K=%d P=%d Q=%d stride=%d TK=%d W=%s "
           "DATASETS=%d\n",
           SEW, v1 * SEW, v1, v2, v4, v8, LC, LK, LP, LQ, STRIDE, TK, WPACK ? "packed" : "RSCK", NUM_DATA);
    for (int lmul = 1; lmul <= 8; lmul *= 2) {
        unsigned long capacity = v1 * (unsigned long)lmul;
        unsigned long active = capacity < TK ? capacity : TK;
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

    printf("\n== NHWC stride-2 kernels: correctness ==\n");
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
#ifdef FPGA
        table_ref(); // NUM_DATA = 1 on the board: dataset 0 only
#else
        scalar_conv_ref();
        if (d == 0 && !table_matches()) {
            printf("REFERENCE WRONG: ref_data0.h differs from the computed reference\n");
            ref_ok = 0;
        }
#endif
        pack();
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
    printf("== %d kernels, %d PASS, %d FAIL, %d SKIP, reference %s ==\n", n, n - fails - num_skipped, fails,
           num_skipped, ref_ok ? "ok" : "WRONG");
    (void)table_ref;
    (void)table_matches;
    if (!ref_ok)
        return 255;
    return fails > 254 ? 254 : fails;
}
