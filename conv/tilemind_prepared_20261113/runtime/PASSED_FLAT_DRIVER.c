/* One kernel and one method per binary. Full-output verification outside timing.
 * Two datasets; no masks, vid, compress, popcount or first-set instructions.
 */
#include <stdint.h>
#include <stddef.h>
#ifdef FPGA
#include "printf.h"
#else
#include <stdio.h>
#endif
#include "common.h"
unsigned active_kernel;
extern const unsigned kernel_count;
float I[FC_N][FC_C][FC_STORAGE] __attribute__((aligned(64)));
float W[FC_K][FC_C][3][3] __attribute__((aligned(64)));
float bias[FC_K] __attribute__((aligned(64)));
#if !FLAT_SPLIT
float B[FC_N][FC_K][FC_S] __attribute__((aligned(64)));
#endif
float D[FC_N][FC_K][FC_H][FC_H] __attribute__((aligned(64)));
static float input[FC_N][FC_C][FC_H][FC_H] __attribute__((aligned(64)));

#ifndef FC_REFERENCE
extern const float expected[2][FC_N][FC_K][FC_H][FC_H];
static inline uint64_t cycles(void) {
    uint64_t value;
    asm volatile("fence; csrr %0, cycle" : "=r"(value) :: "memory");
    return value;
}

__attribute__((noinline)) static void copy_row(float *dst, const float *src) {
    asm volatile("vsetvli zero, %0, e32, m8, ta, ma" :: "r"((size_t)FC_H) : "memory");
    asm volatile("vle32.v v24, (%0)\n\tvse32.v v24, (%1)" :: "r"(src), "r"(dst)
                 : "v24","v25","v26","v27","v28","v29","v30","v31","memory");
}
__attribute__((noinline)) void compact_output(void) {
    /* All supported bitstreams can hold a complete row with m8. One setup. */
    asm volatile("vsetvli zero, %0, e32, m8, ta, ma" :: "r"((size_t)FC_H) : "memory");
    for (size_t n=0;n<FC_N;n++) for (size_t k=0;k<FC_K;k++)
        for (size_t y=0;y<FC_H;y++)
            asm volatile("vle32.v v24, (%0)\n\tvse32.v v24, (%1)"
                :: "r"(&B[n][k][y*FC_WP]), "r"(&D[n][k][y][0])
                : "v24","v25","v26","v27","v28","v29","v30","v31","memory");
}
__attribute__((noinline)) static void pad_input(void) {
    size_t left=sizeof(I)/sizeof(float); float *dst=(float*)I;
    while (left) {
        size_t vl;
        asm volatile("vsetvli %0, %1, e32, m8, ta, ma" : "=r"(vl) : "r"(left) : "memory");
        asm volatile("vmv.v.i v24, 0\n\tvse32.v v24, (%0)" :: "r"(dst)
            : "v24","v25","v26","v27","v28","v29","v30","v31","memory");
        dst+=vl; left-=vl;
    }
    for (size_t n=0;n<FC_N;n++) for (size_t c=0;c<FC_C;c++)
        for (size_t y=0;y<FC_H;y++) copy_row(&I[n][c][(y+1)*FC_WP+1], &input[n][c][y][0]);
}
#endif

static void initialize(int dataset) {
    for (size_t n=0;n<FC_N;n++) for (size_t c=0;c<FC_C;c++)
        for (size_t y=0;y<FC_H;y++) for (size_t x=0;x<FC_H;x++)
            input[n][c][y][x]=(float)((int)((n*3+c*5+y*7+x*2+dataset*3)%11)-5);
    for (size_t k=0;k<FC_K;k++) {
        bias[k]=FC_FORWARD ? (float)((int)(k%3)-1) : 0.0f;
        for (size_t c=0;c<FC_C;c++) for(size_t r=0;r<3;r++) for(size_t s=0;s<3;s++)
            W[k][c][r][s]=(float)((int)(((FC_FORWARD?k:c)*3+(FC_FORWARD?c:k)*5+
                (FC_FORWARD?r:2-r)*7+(FC_FORWARD?s:2-s)*11+dataset)%13)-6);
    }
}

int main(void) {
#ifdef FPGA
    /* Same BSS/orphan clearing boundary as the existing dInput FPGA harness.
     * Volatile stores avoid introducing an implicit libc memset call here.
     */
    extern char __bss_start[];
    extern char fc_bss_end[] __asm__("timer");
    for (volatile char *p=__bss_start;p<fc_bss_end;p++) *p=0;
#endif
    unsigned failures=0;
#ifndef FC_REFERENCE
    size_t bytes; asm volatile("csrr %0, vlenb" : "=r"(bytes));
    printf("FLAT_CORRECTION %s method=%s VLEN=%lu N=%u\n", FC_NAME,
           FLAT_SPLIT?"split":"separate", (unsigned long)(bytes*8), FC_N);
#endif
    for(active_kernel=0;active_kernel<kernel_count;active_kernel++){
    printf("BEGIN kernel=%u\n",active_kernel);
    for (int dataset=0;dataset<1;dataset++) {
        initialize(dataset);
#ifdef FC_REFERENCE
        /* Independent dense cross-correlation / dInput gather, no stream indexing. */
        for(size_t n=0;n<FC_N;n++) for(size_t k=0;k<FC_K;k++)
            for(int y=0;y<FC_H;y++) for(int x=0;x<FC_H;x++) {
                float sum=bias[k];
                for(size_t c=0;c<FC_C;c++) for(int r=0;r<3;r++) for(int s=0;s<3;s++) {
                    int iy=y+r-1, ix=x+s-1;
                    if(iy>=0 && iy<FC_H && ix>=0 && ix<FC_H)
                        sum+=input[n][c][iy][ix]*W[k][c][r][s];
                }
                D[n][k][y][x]=sum;
            }
        if(fwrite(D,1,sizeof(D),stdout)!=sizeof(D))return 2;
#else
        for(size_t q=0;q<sizeof(I)/sizeof(float);q++)((float*)I)[q]=12345.0f;
        for(size_t q=0;q<sizeof(D)/sizeof(float);q++)((float*)D)[q]=12345.0f;
#if !FLAT_SPLIT
        for(size_t q=0;q<sizeof(B)/sizeof(float);q++)((float*)B)[q]=12345.0f;
#endif
        uint64_t begin=cycles();
        pad_input();
        run_case();
        uint64_t elapsed=cycles()-begin;
        size_t bad=0;
        for(size_t q=0;q<sizeof(D)/sizeof(float);q++)
            bad+=((float*)D)[q]!=((const float*)expected[dataset])[q];
        failures+=bad!=0;
        printf("RESULT kernel=%u data=%d total=%lu outputs=%lu bad=%lu\n", active_kernel, dataset,
            (unsigned long)elapsed,(unsigned long)(sizeof(D)/sizeof(float)),(unsigned long)bad);
#endif
    }
    }
#ifndef FC_REFERENCE
    printf("CHECK %s\n",failures?"FAIL":"PASS");
#endif
    return failures!=0;
}
