// NCHWc FPGA diagnosis: which vector operation gives wrong elements?
//
// The NCHWc kernel (B = 16, m8, db) is correct on Spike but on the FPGA
// (L4_V2048) elements 8..15 of every vector are wrong. Each test below does
// one piece of that kernel at every LMUL and vl in {8, 16, 32, 64}, checks
// every element against a scalar computation, and prints the number of wrong
// elements and the first one. Registers v0, v8, v16, v24 (valid at every LMUL).
//
//   T1 copy        vle v8 <- src ; vse v8 -> dst
//   T2 two groups  vle v0, vle v8 (two rows) ; vse both
//   T3 fmacc       vle v0 <- acc ; vle v16 <- w ; vfmacc.vf v0, f, v16 ; vse v0
//   T4 db pattern  the kernel's body: two sums v0, v8, two weights v16, v24,
//                  second weight loaded after the first vfmacc
//   T5 sum         bias in v0, then 288 vfmacc.vf with different weight rows
//                  and scalars (the kernel's reduction), store, compare
//   T6 packed      two sums, compact weight rows, alternating weight groups,
//                  a partial-sum store/reload halfway through the reduction,
//                  non-periodic data, offsets 0/16/32/48 bytes from 64B alignment
#include <stdint.h>
#include "printf.h"

#define MAXN 64
#define ROWS 288
static float src[2 * MAXN] __attribute__((aligned(64)));
static float dst[2 * MAXN] __attribute__((aligned(64)));
static float acc[2 * MAXN] __attribute__((aligned(64)));
static float W[ROWS][MAXN] __attribute__((aligned(64)));
static float X[ROWS][2];
static float want[2 * MAXN];
static float packed_weights[ROWS * MAXN + 16] __attribute__((aligned(64)));
static float packed_out[2 * MAXN + 16] __attribute__((aligned(64)));
static int total_bad;

static float val(int i, int s) { return (float)((i * 7 + s * 3) % 11 - 5); }

static void fill(void)
{
    for (int i = 0; i < 2 * MAXN; ++i) {
        src[i] = val(i, 1);
        acc[i] = val(i, 2);
    }
    for (int r = 0; r < ROWS; ++r) {
        for (int i = 0; i < MAXN; ++i)
            W[r][i] = (float)((r * 7 + i * 3) % 5 - 2);
        X[r][0] = (float)(r % 7 - 3);
        X[r][1] = (float)(r % 5 - 2);
    }
}

static void check(const char *t, int lmul, long vl, int n)
{
    int bad = 0, first = -1;
    for (int i = 0; i < n; ++i)
        if (dst[i] != want[i]) {
            if (first < 0)
                first = i;
            bad++;
        }
    total_bad += bad;
    if (bad)
        printf("%s m%d vl=%d: %d wrong, first at %d: got %d want %d\n", t, lmul, (int)vl, bad, first,
               (int)dst[first], (int)want[first]);
    else
        printf("%s m%d vl=%d: ok\n", t, lmul, (int)vl);
}

#define TESTS(L)                                                                                     \
    static void tests_m##L(long n)                                                                   \
    {                                                                                                \
        long vl;                                                                                     \
        asm volatile("vsetvli %0, %1, e32, m" #L ", ta, ma" : "=r"(vl) : "r"(n));                   \
        if (vl != n) {                                                                               \
            printf("m%d vl=%d: VLMAX too small (vl=%d), skipped\n", L, (int)n, (int)vl);             \
            return;                                                                                  \
        }                                                                                            \
        /* T1 */                                                                                     \
        for (int i = 0; i < 2 * MAXN; ++i) dst[i] = 1234;                                            \
        asm volatile("vle32.v v8, (%0)" ::"r"(src) : "memory");                                                 \
        asm volatile("vse32.v v8, (%0)" ::"r"(dst) : "memory");                                                 \
        for (int i = 0; i < n; ++i) want[i] = src[i];                                                \
        check("T1 copy", L, vl, n);                                                                  \
        /* T2 */                                                                                     \
        for (int i = 0; i < 2 * MAXN; ++i) dst[i] = 1234;                                            \
        asm volatile("vle32.v v0, (%0)" ::"r"(src) : "memory");                                                 \
        asm volatile("vle32.v v8, (%0)" ::"r"(src + n) : "memory");                                             \
        asm volatile("vse32.v v0, (%0)" ::"r"(dst) : "memory");                                                 \
        asm volatile("vse32.v v8, (%0)" ::"r"(dst + n) : "memory");                                             \
        for (int i = 0; i < 2 * n; ++i) want[i] = src[i];                                            \
        check("T2 two groups", L, vl, 2 * n);                                                        \
        /* T3 */                                                                                     \
        for (int i = 0; i < 2 * MAXN; ++i) dst[i] = 1234;                                            \
        asm volatile("vle32.v v0, (%0)" ::"r"(acc) : "memory");                                                 \
        asm volatile("vle32.v v16, (%0)" ::"r"(W[0]) : "memory");                                               \
        asm volatile("vfmacc.vf v0, %0, v16" ::"f"(X[0][0]));                                        \
        asm volatile("vse32.v v0, (%0)" ::"r"(dst) : "memory");                                                 \
        for (int i = 0; i < n; ++i) want[i] = acc[i] + X[0][0] * W[0][i];                            \
        check("T3 fmacc", L, vl, n);                                                                 \
        /* T4 */                                                                                     \
        for (int i = 0; i < 2 * MAXN; ++i) dst[i] = 1234;                                            \
        asm volatile("vle32.v v0, (%0)" ::"r"(acc) : "memory");                                                 \
        asm volatile("vle32.v v8, (%0)" ::"r"(acc + n) : "memory");                                             \
        asm volatile("vle32.v v16, (%0)" ::"r"(W[1]) : "memory");                                               \
        asm volatile("vfmacc.vf v0, %0, v16" ::"f"(X[1][0]));                                        \
        asm volatile("vle32.v v24, (%0)" ::"r"(W[2]) : "memory");                                               \
        asm volatile("vfmacc.vf v8, %0, v16" ::"f"(X[1][1]));                                        \
        asm volatile("vfmacc.vf v0, %0, v24" ::"f"(X[2][0]));                                        \
        asm volatile("vfmacc.vf v8, %0, v24" ::"f"(X[2][1]));                                        \
        asm volatile("vse32.v v0, (%0)" ::"r"(dst) : "memory");                                                 \
        asm volatile("vse32.v v8, (%0)" ::"r"(dst + n) : "memory");                                             \
        for (int i = 0; i < n; ++i) {                                                                \
            want[i] = acc[i] + X[1][0] * W[1][i] + X[2][0] * W[2][i];                                \
            want[n + i] = acc[n + i] + X[1][1] * W[1][i] + X[2][1] * W[2][i];                        \
        }                                                                                            \
        check("T4 db pattern", L, vl, 2 * n);                                                        \
        /* T5 */                                                                                     \
        for (int i = 0; i < 2 * MAXN; ++i) dst[i] = 1234;                                            \
        asm volatile("vle32.v v0, (%0)" ::"r"(acc) : "memory");                                                 \
        for (int r = 0; r < ROWS; ++r) {                                                             \
            asm volatile("vle32.v v16, (%0)" ::"r"(W[r]) : "memory");                                           \
            asm volatile("vfmacc.vf v0, %0, v16" ::"f"(X[r][0]));                                    \
        }                                                                                            \
        asm volatile("vse32.v v0, (%0)" ::"r"(dst) : "memory");                                                 \
        for (int i = 0; i < n; ++i) {                                                                \
            float s = acc[i];                                                                        \
            for (int r = 0; r < ROWS; ++r) s += X[r][0] * W[r][i];                                   \
            want[i] = s;                                                                             \
        }                                                                                            \
        check("T5 sum", L, vl, n);                                                                   \
    }
TESTS(1)
TESTS(2)
TESTS(4)
TESTS(8)

static uint32_t random_state;
static float random_value(int range)
{
    random_state = random_state * 1664525u + 1013904223u;
    return (float)((int)((random_state >> 8) % (uint32_t)(2 * range + 1)) - range);
}

// Separate from T1-T5 so their original coverage remains easy to compare.
#define PACKED_TEST(L)                                                                               \
    static void packed_m##L(long n, int offset)                                                     \
    {                                                                                               \
        long vl;                                                                                    \
        asm volatile("vsetvli %0, %1, e32, m" #L ", ta, ma" : "=r"(vl) : "r"(n));                \
        if (vl != n) return;                                                                        \
        random_state = 12345;                                                                      \
        for (int r = 0; r < ROWS; ++r) {                                                           \
            for (int i = 0; i < n; ++i)                                                            \
                packed_weights[offset + r * n + i] = random_value(2);                             \
            X[r][0] = random_value(3);                                                             \
            X[r][1] = random_value(3);                                                             \
        }                                                                                           \
        for (int i = 0; i < 2 * n; ++i) packed_out[offset + i] = 1234;                            \
        asm volatile("vle32.v v0, (%0)" :: "r"(acc) : "memory");                                 \
        asm volatile("vle32.v v8, (%0)" :: "r"(acc + n) : "memory");                             \
        for (int r = 0; r < ROWS; r += 2) {                                                       \
            asm volatile("vle32.v v16, (%0)" :: "r"(packed_weights + offset + r * n) : "memory"); \
            asm volatile("vfmacc.vf v0, %0, v16" :: "f"(X[r][0]));                                \
            asm volatile("vle32.v v24, (%0)" :: "r"(packed_weights + offset + (r+1) * n) : "memory"); \
            asm volatile("vfmacc.vf v8, %0, v16" :: "f"(X[r][1]));                                \
            asm volatile("vfmacc.vf v0, %0, v24" :: "f"(X[r+1][0]));                              \
            asm volatile("vfmacc.vf v8, %0, v24" :: "f"(X[r+1][1]));                              \
            if (r + 2 == ROWS / 2) {                                                              \
                asm volatile("vse32.v v0, (%0)" :: "r"(packed_out + offset) : "memory");           \
                asm volatile("vse32.v v8, (%0)" :: "r"(packed_out + offset + n) : "memory");       \
                asm volatile("vle32.v v0, (%0)" :: "r"(packed_out + offset) : "memory");           \
                asm volatile("vle32.v v8, (%0)" :: "r"(packed_out + offset + n) : "memory");       \
            }                                                                                       \
        }                                                                                           \
        asm volatile("vse32.v v0, (%0)" :: "r"(packed_out + offset) : "memory");                   \
        asm volatile("vse32.v v8, (%0)" :: "r"(packed_out + offset + n) : "memory");               \
        for (int i = 0; i < n; ++i) {                                                              \
            float s0 = acc[i], s1 = acc[n + i];                                                    \
            for (int r = 0; r < ROWS; ++r) {                                                       \
                s0 += X[r][0] * packed_weights[offset + r * n + i];                               \
                s1 += X[r][1] * packed_weights[offset + r * n + i];                               \
            }                                                                                       \
            want[i] = s0;                                                                          \
            want[n + i] = s1;                                                                      \
            dst[i] = packed_out[offset + i];                                                       \
            dst[n + i] = packed_out[offset + n + i];                                               \
        }                                                                                           \
        printf("T6 setup m%d vl=%d offset_bytes=%d split=%d\n", L, (int)vl, offset * 4, ROWS / 2); \
        check("T6 packed", L, vl, 2 * n);                                                          \
    }
PACKED_TEST(1)
PACKED_TEST(2)
PACKED_TEST(4)
PACKED_TEST(8)

int main(void)
{
    long vlmax;
    asm volatile("vsetvli %0, zero, e32, m1, ta, ma" : "=r"(vlmax));
    printf("\n== NCHWc diagnosis, VLEN=%d ==\n", (int)(vlmax * 32));
    fill();
    for (long n = 8; n <= MAXN; n *= 2) {
        tests_m1(n);
        tests_m2(n);
        tests_m4(n);
        tests_m8(n);
        for (int offset = 0; offset <= 12; offset += 4) {
            packed_m1(n, offset);
            packed_m2(n, offset);
            packed_m4(n, offset);
            packed_m8(n, offset);
        }
    }
    printf("== diagnosis done, %d wrong elements in total ==\n", total_bad);
    return total_bad ? 1 : 0;
}
