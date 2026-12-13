#include <math.h>

float I[32][18][18][64], W[3][3][64][64], bias[64];
float bn_gamma[64], bn_beta[64];
float O[8192][64], R[8192][64], Y[8192][64], XN[8192][64];
float mean[64], variance[64], running_mean[64], running_var[64];
float sum[64], sq[64], inv[64];

void forward_block(void)
{
    {
#pragma scop
    for (int j = 0; j < 8192; ++j)
            for (int q = 0; q < 576; ++q)
                for (int k = 0; k < 64; ++k) {
                    if (q == 0) O[j][k] = bias[k];
                    if (q < 575)
                        O[j][k] += I[j/256][(j/16)%16 + q/192][j%16 + (q/64)%3][q%64] * W[q/192][(q/64)%3][q%64][k];
                    else
                        (O[j][k] += I[j/256][(j/16)%16 + q/192][j%16 + (q/64)%3][q%64] * W[q/192][(q/64)%3][q%64][k],
                         R[j][k] = (O[j][k] > 0.0f ? O[j][k] : 0.0f),
                         sum[k] = ((j == 0) ? 0.0f : sum[k]) + R[j][k]);
                }
#pragma endscop
    }
    for (int k = 0; k < 64; ++k)
        mean[k] = sum[k] * (1.0f / 8192);

    {
#pragma scop
    for (int k = 0; k < 64; ++k)
        for (int j = 0; j < 8192; ++j) {
            if (j == 0)
                sq[k] = 0.0f;
            sq[k] += (R[j][k] - mean[k]) * (R[j][k] - mean[k]);
            if (j == 8191) {
                variance[k] = sq[k] * (1.0f / 8192);
                running_mean[k] = (1.0f - 0.1f) * running_mean[k] + 0.1f * mean[k];
                running_var[k] = (1.0f - 0.1f) * running_var[k] +
                                 0.1f * (variance[k] * ((float)8192 / (8192 - 1)));
                inv[k] = 1.0f / sqrtf(variance[k] + 1.0e-5f);
            }
        }

#pragma endscop
    }
    {
#pragma scop
    for (int j = 0; j < 8192; ++j)
        for (int k = 0; k < 64; ++k) {
            XN[j][k] = (R[j][k] - mean[k]) * inv[k];
            Y[j][k] = bn_gamma[k] * XN[j][k] + bn_beta[k];
        }
#pragma endscop
    }
}
