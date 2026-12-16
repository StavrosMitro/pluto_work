extern float I[32][32][1158], W[32][32][3][3], bias[32];
extern float O[32][32][1088];

static float input[32][32][32][32];
static float dense[32][32][32][32];

#define CHECK_KERNEL fwd_FLAT
#define CHECK_PAD pad_I_FLAT
#define CHECK_PADDED I
#define CHECK_COMPACT compact_output
#define CHECK_OUTPUT dense
#include "../../../memops_vec.h"
#include "../../../harness/check.h"
#include "../../../harness/flat_compact.h"
#include "../../../memcpy_vec.h"
#include "../../../memset_vec.h"

void reference_mac(void);

void pad_I_FLAT(void)
{
    memset_vectorized_zero_f32(&I[0][0][0], sizeof I / sizeof(float));
    for (int n = 0; n < 32; ++n)
        for (int c = 0; c < 32; ++c)
            for (int h = 0; h < 32; ++h)
                memcpy_vectorized_f32(&I[n][c][34 * (h + 1) + 1], input[n][c][h], 32);
}

static void initialize(int dataset)
{
    uint32_t state = 17 + dataset;
    memset_vectorized_zero_f32((float *)I, sizeof I / sizeof(float));
    for (int n = 0; n < 32; ++n)
        for (int c = 0; c < 32; ++c)
            for (int h = 1; h <= 32; ++h)
                for (int w = 1; w <= 32; ++w) {
                    const float value = dataset == 2 ? 0.0f : sample(&state);
                    input[n][c][h - 1][w - 1] = value;
                    I[n][c][34 * h + w] = value;
                }

    for (int k = 0; k < 32; ++k)
        for (int c = 0; c < 32; ++c)
            for (int r = 0; r < 3; ++r)
                for (int s = 0; s < 3; ++s)
                    W[k][c][r][s] = sample(&state) * (dataset == 1 && (c & 1) ? 4096.0f : 1.0f);
    for (int k = 0; k < 32; ++k)
        bias[k] = dataset == 2 ? (float)(k % 3 - 1) : sample(&state);
}

void reference(void)
{
    reference_mac();
    flat_reference_output((const float (*)[1088])O, dense);
    memset_vectorized_bytes(O, 0xff, sizeof O);
}

static void compact_output(void)
{
    flat_compact((const float (*)[1088])O, dense);
}
