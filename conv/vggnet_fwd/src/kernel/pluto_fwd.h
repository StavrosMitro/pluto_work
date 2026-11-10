//
// File:        pluto_fwd.h
// Description: conv2 (conv1_2) and conv4 (conv2_2) forward through the measured
//              Pluto/RVV kernels, and the cycle record of every call.
//
// pluto_work/conv/vggnet_fwd. Each network links one glue.c per layer
// (nets/<layout>_<tag>/fwd/<layer>/glue.c). The glue owns the kernel's global
// arrays, so it cannot include the vggnet headers: its single-letter dse.h
// macros (C, K, P, Q, S, I, W, F, O, bias) would clash with them. This header
// is the plain-pointer interface between the two sides.
//
// Timed per image, with the harness' `fence; csrr cycle`:
//   t0 -> padding into the kernel's input -> t1 -> kernel -> t2 -> flat
//   compaction (Flat only) -> t3.
// The NCHW<->NHWC layout changes and the weight packing are outside t0..t3.
//
#ifndef PLUTO_FWD_H
#define PLUTO_FWD_H

#include <stdint.h>

#define PLUTO_FWD_CONV1_2 0 // vggnet conv2: 32 -> 32, 32x32
#define PLUTO_FWD_CONV2_2 1 // vggnet conv4: 64 -> 64, 16x16

// Written once the report is printed (FPGA builds), polled by the board.
#define PLUTO_FWD_DONE_ADDR 0x5FFFF020UL
#define PLUTO_FWD_DONE_VALUE 0x600DF00Du

static inline int64_t pluto_fwd_cycles(void)
{
    int64_t c;
    asm volatile("fence; csrr %0, cycle" : "=r"(c) :: "memory");
    return c;
}

// glue.c of each layer: w is the network's [(c*9 + r*3 + s)*K + k] layout.
void fwd_conv1_2_set_weights(const float *w, const float *b);
void fwd_conv1_2_image(const float *in_nchw, float *out_nchw, int img);
extern const char *const fwd_conv1_2_kernel_name;
extern const char *const fwd_conv1_2_layout;
extern const int fwd_conv1_2_shape[4]; // C, K, P, Q

void fwd_conv2_2_set_weights(const float *w, const float *b);
void fwd_conv2_2_image(const float *in_nchw, float *out_nchw, int img);
extern const char *const fwd_conv2_2_kernel_name;
extern const char *const fwd_conv2_2_layout;
extern const int fwd_conv2_2_shape[4];

// pluto_fwd.c
void pluto_fwd_record(int layer, int img, int64_t t0, int64_t t1, int64_t t2, int64_t t3);
void pluto_fwd_verify(int layer, int images, float max_abs, float max_rel, int nonfinite);
// Prints the statistics and every recorded call; returns the number of failed
// verifications (0 = every checked layer matched the original fconv3d path).
int pluto_fwd_report(void);

#endif
