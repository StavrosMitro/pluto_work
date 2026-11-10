// The test data of dataset 0: the self-check pattern of conv_nhwc_s2.c
// (in_val, w_val, b_val), as small integers. Shared by main.c and gen_ref.c.
#ifndef DATA_H
#define DATA_H

static inline int data0_in(int c, int y, int x) { return (c * 5 + y * 3 + x) % 7 - 3; }
static inline int data0_w(int k, int c, int r, int s) { return (k * 3 + c * 5 + r * 7 + s * 11) % 5 - 2; }
static inline int data0_b(int k) { return k % 3 - 1; }

#endif
