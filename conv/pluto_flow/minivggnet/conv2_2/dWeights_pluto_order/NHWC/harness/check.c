extern float I[32][18][18][64], dO[32][16][16][64];
extern float dW[3][3][64][64];

static float input[32][16][16][64];

#define CHECK_KERNEL dWeights_NHWC
#define CHECK_PAD pad_I_NHWC
#define CHECK_PADDED I
#define CHECK_OUTPUT dW
#include "../../../memset_vec.h"
#include "../../../harness/check.h"
#include "../../../harness/padding.h"

void pad_I_NHWC(void)
{
    pad_input_nhwc(input, I);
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
                    input[n][h][w][c] = value;
                    I[n][h + 1][w + 1][c] = value;
                }

    for (int n = 0; n < 32; ++n)
        for (int k = 0; k < 64; ++k)
            for (int h = 0; h < 16; ++h)
                for (int w = 0; w < 16; ++w)
                    dO[n][h][w][k] = dataset == 2 ? 0.0f :
                        sample(&state) * (dataset == 1 && (w & 1) ? 4096.0f : 1.0f);
}
