extern float dO_raw[32][64][16][16], dO[32][64][18][18];
extern float W[64][32][3][3], dI[32][32][16][16];

#define CHECK_KERNEL dInput_NCHW
#define CHECK_DINPUT_PREPARATION
#define CHECK_PAD pad_dO_NCHW
#define CHECK_PADDED dO
#define CHECK_OUTPUT dI
#include "../../../harness/check.h"

void reference_pad(void);
void reference_mac(void);

static void initialize(int dataset)
{
    uint32_t state = 17 + dataset;
    for (int n = 0; n < 32; ++n)
        for (int k = 0; k < 64; ++k)
            for (int h = 0; h < 16; ++h)
                for (int w = 0; w < 16; ++w)
                    dO_raw[n][k][h][w] = dataset == 2 ? 0.0f : sample(&state);

    for (int k = 0; k < 64; ++k)
        for (int c = 0; c < 32; ++c)
            for (int r = 0; r < 3; ++r)
                for (int s = 0; s < 3; ++s)
                    W[k][c][r][s] = sample(&state) * (dataset == 1 && (k & 1) ? 4096.0f : 1.0f);
}

void reference(void)
{
    reference_pad();
    reference_mac();
}
