/* Specialized scalar input for stock Pluto; batch32, 2x2, stride2.
 * Same strict > and first-maximum rule as the supplied scalar.c.
 * Per-point state lives in the output slots so PET retains all statements.
 * This is executable scalar C, not a host model or RVV generator output. */
void mp_pool2_nhwc_batch32(
    const float input[restrict 524288],
    float output[restrict 131072],
    int indices[restrict 131072])
{

#pragma scop
    for (int p = 0; p < 2048; ++p) {
    for (int c = 0; c < 64; ++c) {
                    output[(p / 64) * 4096 + ((p / 8 % 8) * 8 + (p % 8)) * 64 + c] = input[(p / 64) * 16384 + ((2 * (p / 8 % 8) + 0) * 16 + (2 * (p % 8) + 0)) * 64 + c];
                    indices[(p / 64) * 4096 + ((p / 8 % 8) * 8 + (p % 8)) * 64 + c] = 0;

                    /* Position 1: update the index before changing the maximum. */
                    indices[(p / 64) * 4096 + ((p / 8 % 8) * 8 + (p % 8)) * 64 + c] =
                        (input[(p / 64) * 16384 + ((2 * (p / 8 % 8) + 0) * 16 + (2 * (p % 8) + 1)) * 64 + c] > output[(p / 64) * 4096 + ((p / 8 % 8) * 8 + (p % 8)) * 64 + c]) ? 1 : indices[(p / 64) * 4096 + ((p / 8 % 8) * 8 + (p % 8)) * 64 + c];
                    output[(p / 64) * 4096 + ((p / 8 % 8) * 8 + (p % 8)) * 64 + c] =
                        (input[(p / 64) * 16384 + ((2 * (p / 8 % 8) + 0) * 16 + (2 * (p % 8) + 1)) * 64 + c] > output[(p / 64) * 4096 + ((p / 8 % 8) * 8 + (p % 8)) * 64 + c]) ? input[(p / 64) * 16384 + ((2 * (p / 8 % 8) + 0) * 16 + (2 * (p % 8) + 1)) * 64 + c] : output[(p / 64) * 4096 + ((p / 8 % 8) * 8 + (p % 8)) * 64 + c];

                    /* Position 2: update the index before changing the maximum. */
                    indices[(p / 64) * 4096 + ((p / 8 % 8) * 8 + (p % 8)) * 64 + c] =
                        (input[(p / 64) * 16384 + ((2 * (p / 8 % 8) + 1) * 16 + (2 * (p % 8) + 0)) * 64 + c] > output[(p / 64) * 4096 + ((p / 8 % 8) * 8 + (p % 8)) * 64 + c]) ? 2 : indices[(p / 64) * 4096 + ((p / 8 % 8) * 8 + (p % 8)) * 64 + c];
                    output[(p / 64) * 4096 + ((p / 8 % 8) * 8 + (p % 8)) * 64 + c] =
                        (input[(p / 64) * 16384 + ((2 * (p / 8 % 8) + 1) * 16 + (2 * (p % 8) + 0)) * 64 + c] > output[(p / 64) * 4096 + ((p / 8 % 8) * 8 + (p % 8)) * 64 + c]) ? input[(p / 64) * 16384 + ((2 * (p / 8 % 8) + 1) * 16 + (2 * (p % 8) + 0)) * 64 + c] : output[(p / 64) * 4096 + ((p / 8 % 8) * 8 + (p % 8)) * 64 + c];

                    /* Position 3: update the index before changing the maximum. */
                    indices[(p / 64) * 4096 + ((p / 8 % 8) * 8 + (p % 8)) * 64 + c] =
                        (input[(p / 64) * 16384 + ((2 * (p / 8 % 8) + 1) * 16 + (2 * (p % 8) + 1)) * 64 + c] > output[(p / 64) * 4096 + ((p / 8 % 8) * 8 + (p % 8)) * 64 + c]) ? 3 : indices[(p / 64) * 4096 + ((p / 8 % 8) * 8 + (p % 8)) * 64 + c];
                    output[(p / 64) * 4096 + ((p / 8 % 8) * 8 + (p % 8)) * 64 + c] =
                        (input[(p / 64) * 16384 + ((2 * (p / 8 % 8) + 1) * 16 + (2 * (p % 8) + 1)) * 64 + c] > output[(p / 64) * 4096 + ((p / 8 % 8) * 8 + (p % 8)) * 64 + c]) ? input[(p / 64) * 16384 + ((2 * (p / 8 % 8) + 1) * 16 + (2 * (p % 8) + 1)) * 64 + c] : output[(p / 64) * 4096 + ((p / 8 % 8) * 8 + (p % 8)) * 64 + c];
    }
    }
#pragma endscop
}
