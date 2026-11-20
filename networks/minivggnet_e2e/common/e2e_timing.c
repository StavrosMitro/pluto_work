#include "e2e_timing.h"
#include <stddef.h>
#ifdef SPIKE
#include <printf.h>
#else
#include <printf.h>
#endif

static struct { const char *name; int phase; int64_t cycles; int64_t t0; } ops[E2E_MAX_OPS];
static int nops;

void e2e_op_begin(const char *name, int phase)
{
    if (nops >= E2E_MAX_OPS) return;
    ops[nops].name = name;
    ops[nops].phase = phase;
    ops[nops].t0 = e2e_cycles();
}

void e2e_op_end(void)
{
    if (nops >= E2E_MAX_OPS) return;
    ops[nops].cycles = e2e_cycles() - ops[nops].t0;
    nops++;
}

void e2e_report(void)
{
    int64_t tot[3] = {0, 0, 0};
    printf("E2E_BEGIN ops=%d\n", nops);
    for (int i = 0; i < nops; i++) {
        tot[ops[i].phase] += ops[i].cycles;
        printf("E2E_OP %d %s %d %lld\n", i, ops[i].name, ops[i].phase, (long long)ops[i].cycles);
    }
    printf("E2E_TOTAL fwd %lld bwd %lld prep %lld\n", (long long)tot[0], (long long)tot[1], (long long)tot[2]);
}

void e2e_done(void)
{
#ifdef FPGA
    *(volatile unsigned *)E2E_DONE_ADDR = E2E_DONE_VALUE;
#endif
}
