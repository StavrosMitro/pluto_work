#ifndef DW_GATHER_SCALAR_H
#define DW_GATHER_SCALAR_H
#include <stddef.h>
#include <stdint.h>

/* Geometry of ONE already-padded NCHW input image. Padding is supplied by
 * caller. Features have CRS order; offsets are unsigned byte displacements.
 * Every dimension, stride and dilation must be positive. */
typedef struct {
  size_t channels, input_h, input_w;
  size_t output_h, output_w, filter_h, filter_w;
  size_t stride_h, stride_w, dilation_h, dilation_w;
} dw_geometry;

typedef struct {
  size_t positions, features, image_elements, offset_count;
} dw_layout;

/* Return 0 on success, -1 on invalid geometry, size overflow or u32 offset
 * range overflow. All input images must be addressable with u32 byte offsets. */
int dw_scalar_layout(const dw_geometry *geometry, dw_layout *layout);
/* Call once per geometry, not once per training step. Capacity in entries. */
int dw_scalar_offsets(const dw_geometry *geometry, uint32_t *offsets, size_t capacity);
/* RVV pattern + base addition for 3x3; scalar fallback for other filters/host.
 * Same validated geometry, capacity, ordering and return contract. */
int dw_vector_offsets(const dw_geometry *geometry, uint32_t *offsets, size_t capacity);

/* Plain FP32 scalar kernels, no assembly or packed activation matrices.
 * xp [N][C][input_h][input_w], dy [N][K][output_h][output_w],
 * out [K][C][filter_h][filter_w]. Non-overlapping contiguous buffers required.
 * offsets must be produced by dw_scalar_offsets for the same geometry.
 * Output is overwritten (zero seed performed inside the kernel).
 * Returns -1 before touching output for invalid shape/count/pointers.
 * Buffers must have the documented capacities; kernels do not inspect LUT
 * validity on every call. N and K must be positive.
 */
int dw_scalar_indexed(const dw_geometry *, size_t n, size_t k,
                      const float *xp, const float *dy,
                      const uint32_t *offsets, float *out);
/* Same mathematics with explicit affine source coordinates, without LUT.
 * This is the semantic starting point for a shape-specialized Pluto input.
 */
int dw_scalar_affine(const dw_geometry *, size_t n, size_t k,
                     const float *xp, const float *dy, float *out);
#endif
