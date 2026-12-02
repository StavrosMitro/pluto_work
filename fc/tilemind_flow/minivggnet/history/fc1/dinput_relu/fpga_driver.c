#include <stddef.h>
#include "printf.h"
#include "arrays.h"

float W[4096][512] __attribute__((aligned(128)));
#if TRANSPOSED
float dO_T[512][32], O_T[512][32], dZ_T[512][32], dX_T[4096][32];
#define DO(i,j) dO_T[j][i]
#define OVAL(i,j) O_T[j][i]
#define DX(i,k) dX_T[k][i]
#define ENTRY fc1_dinput_transposed_measured
#else
float dO[32][512], O[32][512], dZ[32][512], dX[32][4096];
#define DO(i,j) dO[i][j]
#define OVAL(i,j) O[i][j]
#define DX(i,k) dX[i][k]
#define ENTRY fc1_dinput_nontransposed_measured
#endif
void ENTRY(void);

static int grad(int i, int j) { return (i * 7 + j * 3) % 13 - 6; }
static int preact(int i, int j) { return (i * 5 + j * 2) % 11 - 5; }
static int weight(int k, int j) { return (k * 5 + j * 7) % 17 - 8; }

static unsigned long cycles(void)
{
    unsigned long value;
    asm volatile("fence; csrr %0, cycle" : "=r"(value) :: "memory");
    return value;
}

int main(void)
{
    extern char __bss_start[], bss_end[] __asm__("timer");
    for (volatile char *p = __bss_start; p < bss_end; ++p) *p = 0;
    for (int i = 0; i < 32; ++i) {
        for (int j = 0; j < 512; ++j) {
            DO(i,j) = grad(i,j);
            OVAL(i,j) = preact(i,j);
        }
        for (int k = 0; k < 4096; ++k) DX(i,k) = 1234567.0f;
    }
    for (int k = 0; k < 4096; ++k)
        for (int j = 0; j < 512; ++j) W[k][j] = weight(k,j);

    unsigned long start = cycles();
    ENTRY();
    unsigned long elapsed = cycles() - start;
    unsigned long bad = 0;
    extern const float expected[32][4096];
    for (int i = 0; i < 32; ++i)
        for (int k = 0; k < 4096; ++k)
            bad += DX(i,k) != expected[i][k];
    printf("RESULT kernel=0 data=0 total=%lu outputs=131072 bad=%lu\n", elapsed, bad);
    printf("CHECK %s\n", bad ? "FAIL" : "PASS");
    return bad != 0;
}
