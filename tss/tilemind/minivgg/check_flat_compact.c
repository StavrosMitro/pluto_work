/* Standalone check: real case sizes, garbage columns, guarded destination.
 * Run once per VLEN, independently of the convolution/unroll catalogue.
 */
#include <stdio.h>
#include "flat_compact.h"
static float source[32 * 32 * 32 * 34];
static float dense[32 * 32 * 32 * 32 + 2];

static int check(size_t channels, size_t h)
{
    size_t rows = 32 * channels * h, count = rows * h;
    for (size_t row = 0; row < rows; ++row)
        for (size_t x = 0; x < h + 2; ++x)
            source[row * (h + 2) + x] = x < h ? (float)(row * 37 + x) : -999.0f;
    for (size_t x = 0; x < count + 2; ++x) dense[x] = -12345.0f;
    minivgg_flat_compact(source, dense + 1, 32 * channels, h, h);
    int bad = dense[0] != -12345.0f || dense[count + 1] != -12345.0f;
    for (size_t row = 0; row < rows; ++row)
        for (size_t x = 0; x < h; ++x)
            bad += dense[1 + row * h + x] != (float)(row * 37 + x);
    printf("compact N32 C%lu H%lu outputs=%lu bad=%d\n",
           (unsigned long)channels, (unsigned long)h, (unsigned long)count, bad);
    return bad;
}
int main(void)
{
    int bad = check(32, 32); /* conv1_1 fwd */
    bad += check(3, 32);    /* conv1_1 dInput */
    bad += check(64, 16);  /* conv2_1 fwd */
    bad += check(32, 16);  /* conv2_1 dInput */
    return bad != 0;
}
