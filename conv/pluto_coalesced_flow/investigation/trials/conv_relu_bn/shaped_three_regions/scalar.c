#include <math.h>

float I[32][18][18][64], W[3][3][64][64], bias[64];
float bn_gamma[64], bn_beta[64];
float O[512][16][64], R[512][16][64], Y[8192][64], XN[8192][64];
float mean[64], variance[64], running_mean[64], running_var[64];
float sum[64], sq[64], inv[64];

void forward_block(void)
{
    {
#pragma scop
    for (int p = 0; p < 512; ++p)
        for (int w = 0; w < 16; ++w)
            for (int k = 0; k < 64; ++k) {
                O[p][w][k] = bias[k];
                for (int q = 0; q < 576; ++q) {
                    O[p][w][k] += I[p/16][p%16 + q/192][w + (q/64)%3][q%64]
                                * W[q/192][(q/64)%3][q%64][k];
                    if (q == 575) {
                        R[p][w][k] = O[p][w][k] > 0.0f ? O[p][w][k] : 0.0f;
                    }
                }
            }

#pragma endscop
    }
    {
#pragma scop
    for (int k = 0; k < 64; ++k)
        for (int p = 0; p < 512; ++p)
            for (int w = 0; w < 16; ++w) {
            if (p == 0 && w == 0)
                sum[k] = 0.0f;
            sum[k] += R[p][w][k];
            if (p == 511 && w == 15)
                mean[k] = sum[k] * (1.0f / 8192);
        }

    for (int k = 0; k < 64; ++k)
        for (int p = 0; p < 512; ++p)
            for (int w = 0; w < 16; ++w) {
            if (p == 0 && w == 0)
                sq[k] = 0.0f;
            sq[k] += (R[p][w][k] - mean[k]) * (R[p][w][k] - mean[k]);
            if (p == 511 && w == 15) {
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
    for (int p = 0; p < 512; ++p)
            for (int w = 0; w < 16; ++w)
        for (int k = 0; k < 64; ++k) {
            XN[16*p + w][k] = (R[p][w][k] - mean[k]) * inv[k];
            Y[16*p + w][k] = bn_gamma[k] * XN[16*p + w][k] + bn_beta[k];
        }
#pragma endscop
    }
}
