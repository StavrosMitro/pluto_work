
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
static void fill(void *buffer, size_t count, int integral, int positive, uint32_t seed, int dataset) {
    for (size_t i = 0; i < count; ++i) {
        seed = 1664525u * seed + 1013904223u;
        if (integral) {
            ((int *)buffer)[i] = (seed >> 30) & 3;
        } else {
            float value = ((int)(seed >> 8) - 8388608) * 0x1p-24f;
            if (dataset == 1 && (i & 1)) value *= 64.0f;
            if (dataset == 2) value = ((int)(seed >> 28) % 4 - 2) * 0.125f;
            if (positive && value < 0.0f) value = -value;
            ((float *)buffer)[i] = value;
        }
    }
}
static float ref_mp_pool1_nhwc_to_nchw_backward_batch32_d_output[262144];
static float out_mp_pool1_nhwc_to_nchw_backward_batch32_d_output[262144];
static int ref_mp_pool1_nhwc_to_nchw_backward_batch32_indices[262144];
static int out_mp_pool1_nhwc_to_nchw_backward_batch32_indices[262144];
static float ref_mp_pool1_nhwc_to_nchw_backward_batch32_d_input[1048576];
static float out_mp_pool1_nhwc_to_nchw_backward_batch32_d_input[1048576];
void ref_mp_pool1_nhwc_to_nchw_backward_batch32(const float d_output[restrict 262144], const int indices[restrict 262144], float d_input[restrict 1048576]);
void out_mp_pool1_nhwc_to_nchw_backward_batch32(const float d_output[restrict 262144], const int indices[restrict 262144], float d_input[restrict 1048576]);
int main(void) {
    int bad = 0;
    for (int dataset = 0; dataset < 3; ++dataset) {
        fill(ref_mp_pool1_nhwc_to_nchw_backward_batch32_d_output, 262144, 0, 0, 24707 + 71u * dataset, dataset);
        fill(out_mp_pool1_nhwc_to_nchw_backward_batch32_d_output, 262144, 0, 0, 24707 + 71u * dataset, dataset);
        fill(ref_mp_pool1_nhwc_to_nchw_backward_batch32_indices, 262144, 1, 0, 49397 + 71u * dataset, dataset);
        fill(out_mp_pool1_nhwc_to_nchw_backward_batch32_indices, 262144, 1, 0, 49397 + 71u * dataset, dataset);
        fill(ref_mp_pool1_nhwc_to_nchw_backward_batch32_d_input, 1048576, 0, 0, 74087 + 71u * dataset, dataset);
        fill(out_mp_pool1_nhwc_to_nchw_backward_batch32_d_input, 1048576, 0, 0, 74087 + 71u * dataset, dataset);
        ref_mp_pool1_nhwc_to_nchw_backward_batch32(ref_mp_pool1_nhwc_to_nchw_backward_batch32_d_output, ref_mp_pool1_nhwc_to_nchw_backward_batch32_indices, ref_mp_pool1_nhwc_to_nchw_backward_batch32_d_input);
        out_mp_pool1_nhwc_to_nchw_backward_batch32(out_mp_pool1_nhwc_to_nchw_backward_batch32_d_output, out_mp_pool1_nhwc_to_nchw_backward_batch32_indices, out_mp_pool1_nhwc_to_nchw_backward_batch32_d_input);
        if (memcmp(ref_mp_pool1_nhwc_to_nchw_backward_batch32_d_output, out_mp_pool1_nhwc_to_nchw_backward_batch32_d_output, sizeof ref_mp_pool1_nhwc_to_nchw_backward_batch32_d_output) != 0) { printf("FAIL dataset=%d array=mp_pool1_nhwc_to_nchw_backward_batch32_d_output\n", dataset); bad = 1; }
        if (memcmp(ref_mp_pool1_nhwc_to_nchw_backward_batch32_indices, out_mp_pool1_nhwc_to_nchw_backward_batch32_indices, sizeof ref_mp_pool1_nhwc_to_nchw_backward_batch32_indices) != 0) { printf("FAIL dataset=%d array=mp_pool1_nhwc_to_nchw_backward_batch32_indices\n", dataset); bad = 1; }
        if (memcmp(ref_mp_pool1_nhwc_to_nchw_backward_batch32_d_input, out_mp_pool1_nhwc_to_nchw_backward_batch32_d_input, sizeof ref_mp_pool1_nhwc_to_nchw_backward_batch32_d_input) != 0) { printf("FAIL dataset=%d array=mp_pool1_nhwc_to_nchw_backward_batch32_d_input\n", dataset); bad = 1; }
    }
    if (!bad) puts("PASS bitwise on 3 datasets");
    return bad;
}
