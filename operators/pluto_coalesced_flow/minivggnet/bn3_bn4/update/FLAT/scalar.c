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

void update_bn3_bn4(float gamma[restrict 64],
                    float v_gamma[restrict 64],
                    const float d_gamma[restrict 64],
                    float beta[restrict 64],
                    float v_beta[restrict 64],
                    const float d_beta[restrict 64],
                    float lr)
{
    update_tensor(gamma, v_gamma, d_gamma, 64, 0.0f, lr);
    update_tensor(beta, v_beta, d_beta, 64, 0.0f, lr);
}
