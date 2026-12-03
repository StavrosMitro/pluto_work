#ifndef PLUTO_CONV1_2_CHECK_DW_REDUCTION_H
#define PLUTO_CONV1_2_CHECK_DW_REDUCTION_H

extern float dW[32][32][3][3];

#ifdef FLAT_DWEIGHTS
extern float I_raw[32][32][32][32], dO_raw[32][32][32][32];
extern float I[32][32][1158];
void pad_dWeights_FLAT(void);
void reference_pad(void);
#define CHECK_KERNEL dWeights_FLAT
#define DENSE_INPUT I_raw
#define DENSE_GRADIENT dO_raw
#else
extern float I[32][32][34][34], dO[32][32][32][32];
static float dense_input[32][32][32][32];
#define CHECK_KERNEL dWeights_NCHW
#define DENSE_INPUT dense_input
#define DENSE_GRADIENT dO
#endif

#define CHECK_PAD prepare_inputs
#define CHECK_PADDED I
#define CHECK_OUTPUT dW
#define CHECK_ERROR_SCALE sum_abs_products
#include "check.h"
#include "padding.h"

void reference_mac(void);

void prepare_inputs(void)
{
#ifdef FLAT_DWEIGHTS
    pad_dWeights_FLAT();
#else
    pad_input_nchw(DENSE_INPUT, I);
#endif
}

void reference(void)
{
#ifdef FLAT_DWEIGHTS
    reference_pad();
#else
    prepare_inputs();
#endif
    reference_mac();
}

static void initialize(int dataset)
{
    uint32_t state = 17 + dataset;
    for (int n = 0; n < 32; ++n)
        for (int c = 0; c < 32; ++c)
            for (int h = 0; h < 32; ++h)
                for (int w = 0; w < 32; ++w)
                    DENSE_INPUT[n][c][h][w] = sample(&state);

    for (int n = 0; n < 32; ++n)
        for (int k = 0; k < 32; ++k)
            for (int h = 0; h < 32; ++h)
                for (int w = 0; w < 32; ++w)
                    DENSE_GRADIENT[n][k][h][w] = dataset == 2 ? 0.0f :
                        sample(&state) * (dataset == 1 && (w & 1) ? 4096.0f : 1.0f);
}

static float sum_abs_products(size_t index)
{
    const int s = index % 3;
    const int r = index / 3 % 3;
    const int c = index / 9 % 32;
    const int k = index / (9 * 32);
    float sum = 0.0f;
    for (int n = 0; n < 32; ++n)
        for (int h = (r == 0); h < 32 - (r == 2); ++h)
            for (int w = (s == 0); w < 32 - (s == 2); ++w)
                sum += __builtin_fabsf(DENSE_INPUT[n][c][h + r - 1][w + s - 1] *
                                       DENSE_GRADIENT[n][k][h][w]);
    return sum;
}

#endif
