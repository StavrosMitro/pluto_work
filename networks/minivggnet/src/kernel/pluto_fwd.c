//
// File:        pluto_fwd.c
// Description: Cycle record and report of the Pluto/RVV conv1_2 / conv2_2
//              forward calls (see pluto_fwd.h).
//
#include <stdint.h>
#ifdef SPIKE
#include "printf.h"
#elif defined ARA_LINUX
#include <stdio.h>
#else
#include "printf.h"
#endif
#include "pluto_fwd.h"

#define PLUTO_FWD_MAX_CALLS 1024

typedef struct {
    int32_t img;
    int64_t pad, kernel, compact, total;
} pluto_fwd_call_t;

static pluto_fwd_call_t calls[2][PLUTO_FWD_MAX_CALLS];
static int num_calls[2];
static int dropped_calls[2];

typedef struct {
    int checked, images, nonfinite, pass;
    float max_abs, max_rel;
} pluto_fwd_check_t;

static pluto_fwd_check_t checks[2];

static const char *const layer_names[2] = {"conv1_2", "conv2_2"};

void pluto_fwd_record(int layer, int img, int64_t t0, int64_t t1, int64_t t2, int64_t t3)
{
    if (num_calls[layer] == PLUTO_FWD_MAX_CALLS) {
        dropped_calls[layer]++;
        return;
    }
    pluto_fwd_call_t *c = &calls[layer][num_calls[layer]++];
    c->img = img;
    c->pad = t1 - t0;
    c->kernel = t2 - t1;
    c->compact = t3 - t2;
    c->total = t3 - t0;
}

// The fconv3d reference and the Pluto kernel sum the 9*C products in different
// orders, so the fp32 results agree to rounding, not bit for bit.
#define PLUTO_FWD_MAX_ABS_DIFF 1e-3f

void pluto_fwd_verify(int layer, int images, float max_abs, float max_rel, int nonfinite)
{
    pluto_fwd_check_t *c = &checks[layer];
    c->checked = 1;
    c->images = images;
    c->max_abs = max_abs;
    c->max_rel = max_rel;
    c->nonfinite = nonfinite;
    c->pass = nonfinite == 0 && max_abs <= PLUTO_FWD_MAX_ABS_DIFF;
    printf_("VERIFY %s images=%d max_abs=%.9f max_rel=%.9f nonfinite=%d %s\n",
            layer_names[layer], images, (double)max_abs, (double)max_rel, nonfinite,
            c->pass ? "PASS" : "FAIL");
}

static void sort_i64(int64_t *v, int n)
{
    for (int i = 1; i < n; ++i) {
        int64_t x = v[i];
        int j = i - 1;
        while (j >= 0 && v[j] > x) {
            v[j + 1] = v[j];
            --j;
        }
        v[j + 1] = x;
    }
}

static int64_t sorted[PLUTO_FWD_MAX_CALLS];

#ifdef FPGA
// Writes back and invalidates every way of the Cheshire LLC, the sequence of
// crt0.S's _eoc: axi_llc config registers at 0x03001000, CFG_FLUSH_LOW +0x8,
// CFG_FLUSH_HIGH +0xc, COMMIT_CFG +0x10, SET_ASSO_LOW +0x28 (number of ways).
// CFG_FLUSH is cleared by the hardware when the flush completes.
static void pluto_fwd_flush_llc(void)
{
    volatile uint32_t *llc = (volatile uint32_t *)0x03001000UL;
    __sync_synchronize();
    uint32_t ways = llc[0x28 / 4];
    llc[0x8 / 4] = (1u << ways) - 1;
    llc[0xc / 4] = 0;
    llc[0x10 / 4] = 1;
    while (llc[0x8 / 4] != 0)
        ;
    __sync_synchronize();
}
#endif

// n first min median mean max of one column of a layer's calls. The median of
// an even count is the lower middle value, so it is always a measured call.
static void print_stats(const char *what, int layer, int column)
{
    int n = num_calls[layer];
    int64_t sum = 0;
    for (int i = 0; i < n; ++i) {
        const pluto_fwd_call_t *c = &calls[layer][i];
        int64_t v = column == 0 ? c->total : column == 1 ? c->kernel
                  : column == 2 ? c->pad : c->compact;
        sorted[i] = v;
        sum += v;
    }
    int64_t first = sorted[0];
    sort_i64(sorted, n);
    printf_("STAT,%s,%s,n=%d,first=%ld,min=%ld,median=%ld,mean=%ld,max=%ld\n",
            layer_names[layer], what, n, (long)first, (long)sorted[0],
            (long)sorted[(n - 1) / 2], (long)(sum / n), (long)sorted[n - 1]);
}

int pluto_fwd_report(void)
{
    unsigned long v1, v2, v4, v8;
    asm volatile("vsetvli %0, zero, e32, m1, ta, ma" : "=r"(v1));
    asm volatile("vsetvli %0, zero, e32, m2, ta, ma" : "=r"(v2));
    asm volatile("vsetvli %0, zero, e32, m4, ta, ma" : "=r"(v4));
    asm volatile("vsetvli %0, zero, e32, m8, ta, ma" : "=r"(v8));
    printf_("\n== pluto fwd: SEW=32 VLEN=%lu VLMAX m1=%lu m2=%lu m4=%lu m8=%lu ==\n",
            v1 * 32, v1, v2, v4, v8);

    const char *const kernels[2] = {fwd_conv1_2_kernel_name, fwd_conv2_2_kernel_name};
    const char *const layouts[2] = {fwd_conv1_2_layout, fwd_conv2_2_layout};
    int fails = 0;
    for (int l = 0; l < 2; ++l) {
        printf_("LAYER,%s,%s,%s,calls=%d,dropped=%d\n", layer_names[l], layouts[l],
                kernels[l], num_calls[l], dropped_calls[l]);
        if (!checks[l].checked || !checks[l].pass)
            fails++;
        if (num_calls[l] == 0)
            continue;
        print_stats("total", l, 0);
        print_stats("kernel", l, 1);
        print_stats("pad", l, 2);
        print_stats("compact", l, 3);
    }
    printf_("FWD,layer,img,pad,kernel,compact,total\n");
    for (int l = 0; l < 2; ++l)
        for (int i = 0; i < num_calls[l]; ++i) {
            const pluto_fwd_call_t *c = &calls[l][i];
            printf_("FWD,%s,%d,%ld,%ld,%ld,%ld\n", layer_names[l], (int)c->img, (long)c->pad,
                    (long)c->kernel, (long)c->compact, (long)c->total);
        }
    printf_("== pluto fwd: %d verification failure(s) ==\n", fails);
#ifdef FPGA
    // Tells the board the report is complete, so it can stop the run without
    // reading the console while the core writes it. Next to the exit sentinel
    // (0x5FFFF010); vggnet_fwd/board.py clears it before releasing the core.
    // The LLC is write-back and the board reads DDR, so the console is flushed
    // first and the flag after it: the flag cannot reach DDR before the text.
    pluto_fwd_flush_llc();
    *(volatile uint32_t *)PLUTO_FWD_DONE_ADDR = PLUTO_FWD_DONE_VALUE;
    pluto_fwd_flush_llc();
#endif
    return fails;
}
