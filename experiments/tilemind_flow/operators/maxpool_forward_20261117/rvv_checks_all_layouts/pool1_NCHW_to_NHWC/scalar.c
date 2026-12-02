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
    for (out_y = 0; out_y < out_h; out_y++) {
        for (out_x = 0; out_x < out_w; out_x++) {
            for (c = 0; c < channels; c++) {
                float v0 = input[c * in_h * in_w + (2 * out_y) * in_w + (2 * out_x)];
                float v1 = input[c * in_h * in_w + (2 * out_y) * in_w + (2 * out_x + 1)];
                float v2 = input[c * in_h * in_w + (2 * out_y + 1) * in_w + (2 * out_x)];
                float v3 = input[c * in_h * in_w + (2 * out_y + 1) * in_w + (2 * out_x + 1)];

                float max_val = v0;
                int32_t max_idx = 0;

                if (v1 > max_val) { max_val = v1; max_idx = 1; }
                if (v2 > max_val) { max_val = v2; max_idx = 2; }
                if (v3 > max_val) { max_val = v3; max_idx = 3; }

                output[(out_y * out_w + out_x) * channels + c] = max_val;
                indices[(out_y * out_w + out_x) * channels + c] = max_idx;
            }
        }
    }
#pragma endscop
}

void mp_op_forward_nchw_to_nhwc_batch32(
    const float *restrict input, float *restrict output, int32_t *restrict indices,
    int channels, int in_h, int in_w, int out_h, int out_w
) {
    for (int n = 0; n < 32; n++) {
        mp_op_forward_nchw_to_nhwc_pluto(
            input + (size_t)n * channels * in_h * in_w,
            output + (size_t)n * channels * out_h * out_w,
            indices + (size_t)n * channels * out_h * out_w,
            channels, in_h, in_w, out_h, out_w);
    }
}
