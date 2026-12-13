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

void update_fc1(float weights[restrict 2097152],
                    float v_weights[restrict 2097152],
                    const float d_weights[restrict 2097152],
                    float bias[restrict 512],
                    float v_bias[restrict 512],
                    const float d_bias[restrict 512],
                    float lr)
{
    update_tensor(weights, v_weights, d_weights, 2097152, 5e-4f, lr);
    update_tensor(bias, v_bias, d_bias, 512, 0.0f, lr);
}
