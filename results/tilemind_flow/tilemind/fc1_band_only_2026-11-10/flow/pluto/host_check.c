/* Host-only checker; includes the exact Pluto output without changing it. */
#define main original_example_main
#include "out.c"
#undef main

int main(void)
{
    for (int i = 0; i < 32; ++i)
        for (int j = 0; j < 4096; ++j)
            a[i][j] = (float)((i * 3 + j * 5) % 7 - 3);
    for (int j = 0; j < 4096; ++j)
        for (int p = 0; p < 512; ++p)
            b[j][p] = (float)((j * 3 + p * 2) % 5 - 2);
    for (int p = 0; p < 512; ++p)
        bias[p] = (float)(p % 3 - 1);
    for (int i = 0; i < 32; ++i)
        for (int p = 0; p < 512; ++p)
            c[i][p] = bias[p];

    fc_forward_kernel();

    int bad = 0;
    double checksum = 0, reference = 0, max_error = 0;
    for (int i = 0; i < 32; ++i) {
        for (int p = 0; p < 512; ++p) {
            double acc = bias[p];
            for (int j = 0; j < 4096; ++j)
                acc += (double)a[i][j] * (double)b[j][p];
            double error = (double)c[i][p] - acc;
            if (error < 0) error = -error;
            if (error > max_error) max_error = error;
            if (error != 0) ++bad;
            double weight = (double)((i * 31 + p * 7) % 13 + 1);
            checksum += (double)c[i][p] * weight;
            reference += acc * weight;
        }
    }
    printf("outputs 16384 mismatches %d max_error %.1f checksum %.1f reference %.1f\n",
           bad, max_error, checksum, reference);
    return bad != 0 || checksum != reference;
}
