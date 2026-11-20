#include <stddef.h>
#include <stdint.h>

void mp_op_forward_nchw_to_nhwc_pluto(
    const float *restrict input,
    float *restrict output,
    int32_t *restrict indices,
    int channels, int in_h, int in_w, int out_h, int out_w
) {
    int c, out_y, out_x;

#pragma scop
    for (out_y = 0; out_y < 16; out_y++) {
        for (out_x = 0; out_x < 16; out_x++) {
            for (c = 0; c < 32; c++) {
                float v0 = input[c * 32 * 32 + (2 * out_y) * 32 + (2 * out_x)];
                float v1 = input[c * 32 * 32 + (2 * out_y) * 32 + (2 * out_x + 1)];
                float v2 = input[c * 32 * 32 + (2 * out_y + 1) * 32 + (2 * out_x)];
                float v3 = input[c * 32 * 32 + (2 * out_y + 1) * 32 + (2 * out_x + 1)];

                float max_val = v0;
                int32_t max_idx = 0;

                max_idx = (v1 > max_val) ? 1 : max_idx;
                max_val = (v1 > max_val) ? v1 : max_val;
                max_idx = (v2 > max_val) ? 2 : max_idx;
                max_val = (v2 > max_val) ? v2 : max_val;
                max_idx = (v3 > max_val) ? 3 : max_idx;
                max_val = (v3 > max_val) ? v3 : max_val;

                output[(out_y * 16 + out_x) * 32 + c] = max_val;
                indices[(out_y * 16 + out_x) * 32 + c] = max_idx;
            }
        }
    }
#pragma endscop
}
