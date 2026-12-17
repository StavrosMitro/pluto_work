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
            W[r][i] = (float)((r * 5 + i * 3) % 5 - 2);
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
        asm volatile("vle32.v v8, (%0)" ::"r"(src));                                                 \
        asm volatile("vse32.v v8, (%0)" ::"r"(dst));                                                 \
        for (int i = 0; i < n; ++i) want[i] = src[i];                                                \
        check("T1 copy", L, vl, n);                                                                  \
        /* T2 */                                                                                     \
        for (int i = 0; i < 2 * MAXN; ++i) dst[i] = 1234;                                            \
        asm volatile("vle32.v v0, (%0)" ::"r"(src));                                                 \
        asm volatile("vle32.v v8, (%0)" ::"r"(src + n));                                             \
        asm volatile("vse32.v v0, (%0)" ::"r"(dst));                                                 \
        asm volatile("vse32.v v8, (%0)" ::"r"(dst + n));                                             \
        for (int i = 0; i < 2 * n; ++i) want[i] = src[i];                                            \
        check("T2 two groups", L, vl, 2 * n);                                                        \
        /* T3 */                                                                                     \
        for (int i = 0; i < 2 * MAXN; ++i) dst[i] = 1234;                                            \
        asm volatile("vle32.v v0, (%0)" ::"r"(acc));                                                 \
        asm volatile("vle32.v v16, (%0)" ::"r"(W[0]));                                               \
        asm volatile("vfmacc.vf v0, %0, v16" ::"f"(X[0][0]));                                        \
        asm volatile("vse32.v v0, (%0)" ::"r"(dst));                                                 \
        for (int i = 0; i < n; ++i) want[i] = acc[i] + X[0][0] * W[0][i];                            \
        check("T3 fmacc", L, vl, n);                                                                 \
        /* T4 */                                                                                     \
        for (int i = 0; i < 2 * MAXN; ++i) dst[i] = 1234;                                            \
        asm volatile("vle32.v v0, (%0)" ::"r"(acc));                                                 \
        asm volatile("vle32.v v8, (%0)" ::"r"(acc + n));                                             \
        asm volatile("vle32.v v16, (%0)" ::"r"(W[1]));                                               \
        asm volatile("vfmacc.vf v0, %0, v16" ::"f"(X[1][0]));                                        \
        asm volatile("vle32.v v24, (%0)" ::"r"(W[2]));                                               \
        asm volatile("vfmacc.vf v8, %0, v16" ::"f"(X[1][1]));                                        \
        asm volatile("vfmacc.vf v0, %0, v24" ::"f"(X[2][0]));                                        \
        asm volatile("vfmacc.vf v8, %0, v24" ::"f"(X[2][1]));                                        \
        asm volatile("vse32.v v0, (%0)" ::"r"(dst));                                                 \
        asm volatile("vse32.v v8, (%0)" ::"r"(dst + n));                                             \
        for (int i = 0; i < n; ++i) {                                                                \
            want[i] = acc[i] + X[1][0] * W[1][i] + X[2][0] * W[2][i];                                \
            want[n + i] = acc[n + i] + X[1][1] * W[1][i] + X[2][1] * W[2][i];                        \
        }                                                                                            \
        check("T4 db pattern", L, vl, 2 * n);                                                        \
        /* T5 */                                                                                     \
        for (int i = 0; i < 2 * MAXN; ++i) dst[i] = 1234;                                            \
        asm volatile("vle32.v v0, (%0)" ::"r"(acc));                                                 \
        for (int r = 0; r < ROWS; ++r) {                                                             \
            asm volatile("vle32.v v16, (%0)" ::"r"(W[r]));                                           \
            asm volatile("vfmacc.vf v0, %0, v16" ::"f"(X[r][0]));                                    \
        }                                                                                            \
        asm volatile("vse32.v v0, (%0)" ::"r"(dst));                                                 \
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
    }
    printf("== diagnosis done, %d wrong elements in total ==\n", total_bad);
    return total_bad ? 1 : 0;
}
