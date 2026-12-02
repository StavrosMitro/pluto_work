#ifndef DW_DIRECT_GATHER_H
#define DW_DIRECT_GATHER_H
#include <stddef.h>
#include <stdint.h>

/* One geometry-only table, offsets[q][c*9+r*3+s] in bytes. */
void dw_direct_offsets(uint32_t *offsets, size_t c, size_t h, size_t w);

/* Xp is NCHW with one-pixel zero padding, dy is dense NCHW, out is KCRS.
 * n,c,k,h,w must be positive; array dimensions and u32 offset range must fit.
 * Output is overwritten; no packed activation or gradient matrices are used. */
void dw_direct_gather(const float *xp, const float *dy, const uint32_t *offsets,
                      float *out, size_t n, size_t c, size_t k,
                      size_t h, size_t w);
#endif
