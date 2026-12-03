extern float I[32][64][18][18], dO[32][64][16][16];
extern float dW[64][64][3][3];

static float input[32][64][16][16];

#define CHECK_KERNEL dWeights_NCHW
#define CHECK_PAD pad_I_NCHW
#define CHECK_PADDED I
#define CHECK_OUTPUT dW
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
        for (int c = 0; c < 64; ++c)
            for (int h = 0; h < 16; ++h)
                for (int w = 0; w < 16; ++w) {
                    const float value = sample(&state);
                    input[n][c][h][w] = value;
                    I[n][c][h + 1][w + 1] = value;
                }

    for (int n = 0; n < 32; ++n)
        for (int k = 0; k < 64; ++k)
            for (int h = 0; h < 16; ++h)
                for (int w = 0; w < 16; ++w)
                    dO[n][k][h][w] = dataset == 2 ? 0.0f :
                        sample(&state) * (dataset == 1 && (w & 1) ? 4096.0f : 1.0f);
}
