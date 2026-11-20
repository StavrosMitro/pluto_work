//
// File:        e2e.h
// Description: per-op cycle timing of the end-to-end MiniVGGNet step (one forward, one backward).
//
// pluto_work/networks/minivggnet_e2e. Every op of the step (slot kernel + its glue, or a glue-only op such as
// ReLU/dropout) is timed with ONE interval, `fence; csrr cycle`, as in the measurement harnesses.
// The op table is filled in order; e2e_report() prints it and the forward/backward totals.
//
#ifndef E2E_H
#define E2E_H

#include <stdint.h>

#ifndef E2E_MAX_OPS
#define E2E_MAX_OPS 64
#endif

static inline int64_t e2e_cycles(void)
{
    int64_t c;
    asm volatile("fence; csrr %0, cycle" : "=r"(c) :: "memory");
    return c;
}

// phase: 0 forward, 1 backward, 2 outside fwd/bwd totals (prep, packing)
void e2e_op_begin(const char *name, int phase);
void e2e_op_end(void);
void e2e_report(void);
// FPGA: done flag polled by the board (0x5FFFF020 = 0x600DF00D, as pluto_fwd.h); no-op elsewhere.
#define E2E_DONE_ADDR 0x5FFFF020UL
#define E2E_DONE_VALUE 0x600DF00Du
void e2e_done(void);

#ifdef E2E_TIMING
#define E2E_OP(name, phase, ...) do { e2e_op_begin((name), (phase)); __VA_ARGS__; e2e_op_end(); } while (0)
#else
#define E2E_OP(name, phase, ...) do { __VA_ARGS__; } while (0)
#endif

#endif
