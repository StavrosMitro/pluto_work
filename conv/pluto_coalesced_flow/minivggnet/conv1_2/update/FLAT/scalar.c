#include <math.h>

static void update_tensor(float *restrict w, float *restrict v, const float *restrict dw,
                          int count, float decay, float lr)
{
#pragma scop
    for (int p = 0; p < count; ++p) {
        v[p] = fmaf(-lr, fmaf(decay, w[p], dw[p]), 0.9f * v[p]);
        v[p] = v[p] > 1.0f ? 1.0f : (v[p] < -1.0f ? -1.0f : v[p]);
        w[p] += v[p];
    }
#pragma endscop
}

void update_conv1_2(float weights[restrict 9216],
                    float v_weights[restrict 9216],
                    const float d_weights[restrict 9216],
                    float bias[restrict 32],
                    float v_bias[restrict 32],
                    const float d_bias[restrict 32],
                    float lr)
{
    update_tensor(weights, v_weights, d_weights, 9216, 5e-4f, lr);
    update_tensor(bias, v_bias, d_bias, 32, 0.0f, lr);
}
