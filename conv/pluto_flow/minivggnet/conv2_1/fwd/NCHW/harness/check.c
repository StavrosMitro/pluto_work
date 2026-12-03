extern float I[32][32][18][18], W[64][32][3][3], bias[64];
extern float O[32][64][16][16];

static float input[32][32][16][16];

#define CHECK_KERNEL fwd_NCHW
#define CHECK_PAD pad_I_NCHW
#define CHECK_PADDED I
#define CHECK_OUTPUT O
#include "../../../memset_vec.h"
#include "../../../harness/check.h"
#include "../../../harness/padding.h"

void pad_I_NCHW(void)
{
    pad_input_nchw(input, I);
}

static void initialize(int dataset)
{
    uint32_t state = 17 + dataset;
    memset_vectorized_zero_f32((float *)I, sizeof I / sizeof(float));
    for (int n = 0; n < 32; ++n)
        for (int c = 0; c < 32; ++c)
            for (int h = 0; h < 16; ++h)
                for (int w = 0; w < 16; ++w) {
                    const float value = dataset == 2 ? 0.0f : sample(&state);
                    input[n][c][h][w] = value;
                    I[n][c][h + 1][w + 1] = value;
                }

    for (int k = 0; k < 64; ++k)
        for (int c = 0; c < 32; ++c)
            for (int r = 0; r < 3; ++r)
                for (int s = 0; s < 3; ++s)
                    W[k][c][r][s] = sample(&state) * (dataset == 1 && (c & 1) ? 4096.0f : 1.0f);
    for (int k = 0; k < 64; ++k)
        bias[k] = dataset == 2 ? (float)(k % 3 - 1) : sample(&state);
}
