// Diagnostic only: VSETVLI return values, without vector loads/stores/FMA.
// It is excluded from convolution benchmark rankings.
#include <stddef.h>
#include "printf.h"

static const size_t requested[] = {64, 128, 256, 512, 513, 1023, 1024, 1025, 1088, 2048};

#define CHECK(L) do { \
    size_t maximum; \
    asm volatile("vsetvli %0, zero, e32, m" #L ", ta, ma" : "=r"(maximum)); \
    printf("MAX LMUL=%d VL=%lu\n", L, (unsigned long)maximum); \
    for (size_t i=0; i<sizeof(requested)/sizeof(requested[0]); ++i) { \
        size_t actual; \
        asm volatile("vsetvli %0, %1, e32, m" #L ", ta, ma" : "=r"(actual) : "r"(requested[i])); \
        printf("VSET LMUL=%d AVL=%lu VL=%lu\n", L, (unsigned long)requested[i], (unsigned long)actual); \
    } \
} while (0)

int main(void)
{
    printf("== VSET-only diagnostic, e32 ==\n");
    CHECK(1);
    CHECK(2);
    CHECK(4);
    CHECK(8);
    printf("== VSET-only diagnostic done ==\n");
    return 0;
}
