/* Specialized scalar input for stock Pluto; batch32, 2x2, stride2.
 * Same strict > and first-maximum rule as the supplied scalar.c.
 * Per-point state lives in the output slots so PET retains all statements.
 * This is executable scalar C, not a host model or RVV generator output. */
void mp_pool2_nchw_batch32(
    const float input[restrict 524288],
    float output[restrict 131072],
    int indices[restrict 131072])
{

#pragma scop
    for (int p = 0; p < 2048; ++p) {
    for (int out_y = 0; out_y < 8; ++out_y) {
    for (int out_x = 0; out_x < 8; ++out_x) {
                    output[(p / 64) * 4096 + (p % 64) * 64 + out_y * 8 + out_x] = input[(p / 64) * 16384 + (p % 64) * 256 + (2 * out_y + 0) * 16 + (2 * out_x + 0)];
                    indices[(p / 64) * 4096 + (p % 64) * 64 + out_y * 8 + out_x] = 0;

                    /* Position 1: update the index before changing the maximum. */
                    indices[(p / 64) * 4096 + (p % 64) * 64 + out_y * 8 + out_x] =
                        (input[(p / 64) * 16384 + (p % 64) * 256 + (2 * out_y + 0) * 16 + (2 * out_x + 1)] > output[(p / 64) * 4096 + (p % 64) * 64 + out_y * 8 + out_x]) ? 1 : indices[(p / 64) * 4096 + (p % 64) * 64 + out_y * 8 + out_x];
                    output[(p / 64) * 4096 + (p % 64) * 64 + out_y * 8 + out_x] =
                        (input[(p / 64) * 16384 + (p % 64) * 256 + (2 * out_y + 0) * 16 + (2 * out_x + 1)] > output[(p / 64) * 4096 + (p % 64) * 64 + out_y * 8 + out_x]) ? input[(p / 64) * 16384 + (p % 64) * 256 + (2 * out_y + 0) * 16 + (2 * out_x + 1)] : output[(p / 64) * 4096 + (p % 64) * 64 + out_y * 8 + out_x];

                    /* Position 2: update the index before changing the maximum. */
                    indices[(p / 64) * 4096 + (p % 64) * 64 + out_y * 8 + out_x] =
                        (input[(p / 64) * 16384 + (p % 64) * 256 + (2 * out_y + 1) * 16 + (2 * out_x + 0)] > output[(p / 64) * 4096 + (p % 64) * 64 + out_y * 8 + out_x]) ? 2 : indices[(p / 64) * 4096 + (p % 64) * 64 + out_y * 8 + out_x];
                    output[(p / 64) * 4096 + (p % 64) * 64 + out_y * 8 + out_x] =
                        (input[(p / 64) * 16384 + (p % 64) * 256 + (2 * out_y + 1) * 16 + (2 * out_x + 0)] > output[(p / 64) * 4096 + (p % 64) * 64 + out_y * 8 + out_x]) ? input[(p / 64) * 16384 + (p % 64) * 256 + (2 * out_y + 1) * 16 + (2 * out_x + 0)] : output[(p / 64) * 4096 + (p % 64) * 64 + out_y * 8 + out_x];

                    /* Position 3: update the index before changing the maximum. */
                    indices[(p / 64) * 4096 + (p % 64) * 64 + out_y * 8 + out_x] =
                        (input[(p / 64) * 16384 + (p % 64) * 256 + (2 * out_y + 1) * 16 + (2 * out_x + 1)] > output[(p / 64) * 4096 + (p % 64) * 64 + out_y * 8 + out_x]) ? 3 : indices[(p / 64) * 4096 + (p % 64) * 64 + out_y * 8 + out_x];
                    output[(p / 64) * 4096 + (p % 64) * 64 + out_y * 8 + out_x] =
                        (input[(p / 64) * 16384 + (p % 64) * 256 + (2 * out_y + 1) * 16 + (2 * out_x + 1)] > output[(p / 64) * 4096 + (p % 64) * 64 + out_y * 8 + out_x]) ? input[(p / 64) * 16384 + (p % 64) * 256 + (2 * out_y + 1) * 16 + (2 * out_x + 1)] : output[(p / 64) * 4096 + (p % 64) * 64 + out_y * 8 + out_x];
    }
    }
    }
#pragma endscop
}
