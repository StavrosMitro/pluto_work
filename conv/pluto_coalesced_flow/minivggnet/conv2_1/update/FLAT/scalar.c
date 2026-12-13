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

void update_conv2_1(float weights[restrict 18432],
                    float v_weights[restrict 18432],
                    const float d_weights[restrict 18432],
                    float bias[restrict 64],
                    float v_bias[restrict 64],
                    const float d_bias[restrict 64],
                    float lr)
{
    update_tensor(weights, v_weights, d_weights, 18432, 5e-4f, lr);
    update_tensor(bias, v_bias, d_bias, 64, 0.0f, lr);
}
