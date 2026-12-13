#include <math.h>

float I[32][18][18][64], W[3][3][64][64], bias[64];
float bn_gamma[64], bn_beta[64];
float O[512][16][64], R[8192][64], Y[8192][64], XN[8192][64];
float mean[64], variance[64], running_mean[64], running_var[64];
float sum[64], sq[64], inv[64];

float P[256][8][64];
int PI[256][8][64];

void forward_block(void)
{
    for (int n = 0; n < 32; ++n)
        for (int h = 0; h < 16; ++h)
            for (int w = 0; w < 16; ++w)
                for (int k = 0; k < 64; ++k) {
                    int p = 16*n + h;
                    O[p][w][k] = bias[k];
                    for (int r = 0; r < 3; ++r)
                        for (int s = 0; s < 3; ++s)
                            for (int c = 0; c < 64; ++c)
                                O[p][w][k] += I[n][h+r][w+s][c] * W[r][s][c][k];
                }

    for (int j = 0; j < 8192; ++j)
        for (int k = 0; k < 64; ++k)
            R[j][k] = O[j/16][j%16][k] > 0.0f ? O[j/16][j%16][k] : 0.0f;

    for (int k = 0; k < 64; ++k) {
        sum[k] = 0.0f;
        for (int j = 0; j < 8192; ++j)
            sum[k] += R[j][k];
        mean[k] = sum[k] * (1.0f / 8192);
    }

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

    for (int j = 0; j < 8192; ++j)
        for (int k = 0; k < 64; ++k) {
            XN[j][k] = (R[j][k] - mean[k]) * inv[k];
            Y[j][k] = bn_gamma[k] * XN[j][k] + bn_beta[k];
        }
    for (int p = 0; p < 256; ++p)
        for (int x = 0; x < 8; ++x)
            for (int k = 0; k < 64; ++k) {
                int top_left = 32*p + 2*x;
                float best = Y[top_left][k];
                int position = 0;
                for (int j = 1; j < 4; ++j) {
                    float v = Y[top_left + 16*(j/2) + j%2][k];
                    if (v > best) {
                        best = v;
                        position = j;
                    }
                }
                P[p][x][k] = best;
                PI[p][x][k] = position;
            }
}
