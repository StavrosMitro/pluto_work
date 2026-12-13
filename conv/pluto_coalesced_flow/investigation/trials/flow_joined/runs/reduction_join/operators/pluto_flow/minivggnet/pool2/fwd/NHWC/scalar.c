/* Specialized scalar input for stock Pluto; batch32, 2x2, stride2.
 * Same strict > and first-maximum rule as the supplied scalar.c.
 * Per-point state lives in the output slots so PET retains all statements.
 * This is executable scalar C, not a host model or RVV generator output. */
void mp_pool2_nhwc_batch32(
    const float input[restrict 524288],
    float output[restrict 131072],
    int indices[restrict 131072])
{
    int n, c, out_y, out_x;

#pragma scop
    for (n = 0; n < 32; n++) {
        for (int q = 0; q < 64; ++q) {
            for (c = 0; c < 64; c++) {
                output[n * 4096 + ((q / 8) * 8 + (q % 8)) * 64 + c] = input[n * 16384 + ((2 * (q / 8) + 0) * 16 + (2 * (q % 8) + 0)) * 64 + c];
                indices[n * 4096 + ((q / 8) * 8 + (q % 8)) * 64 + c] = 0;

                /* Position 1: update the index before changing the maximum. */
                indices[n * 4096 + ((q / 8) * 8 + (q % 8)) * 64 + c] =
                    (input[n * 16384 + ((2 * (q / 8) + 0) * 16 + (2 * (q % 8) + 1)) * 64 + c] > output[n * 4096 + ((q / 8) * 8 + (q % 8)) * 64 + c]) ? 1 : indices[n * 4096 + ((q / 8) * 8 + (q % 8)) * 64 + c];
                output[n * 4096 + ((q / 8) * 8 + (q % 8)) * 64 + c] =
                    (input[n * 16384 + ((2 * (q / 8) + 0) * 16 + (2 * (q % 8) + 1)) * 64 + c] > output[n * 4096 + ((q / 8) * 8 + (q % 8)) * 64 + c]) ? input[n * 16384 + ((2 * (q / 8) + 0) * 16 + (2 * (q % 8) + 1)) * 64 + c] : output[n * 4096 + ((q / 8) * 8 + (q % 8)) * 64 + c];

                /* Position 2: update the index before changing the maximum. */
                indices[n * 4096 + ((q / 8) * 8 + (q % 8)) * 64 + c] =
                    (input[n * 16384 + ((2 * (q / 8) + 1) * 16 + (2 * (q % 8) + 0)) * 64 + c] > output[n * 4096 + ((q / 8) * 8 + (q % 8)) * 64 + c]) ? 2 : indices[n * 4096 + ((q / 8) * 8 + (q % 8)) * 64 + c];
                output[n * 4096 + ((q / 8) * 8 + (q % 8)) * 64 + c] =
                    (input[n * 16384 + ((2 * (q / 8) + 1) * 16 + (2 * (q % 8) + 0)) * 64 + c] > output[n * 4096 + ((q / 8) * 8 + (q % 8)) * 64 + c]) ? input[n * 16384 + ((2 * (q / 8) + 1) * 16 + (2 * (q % 8) + 0)) * 64 + c] : output[n * 4096 + ((q / 8) * 8 + (q % 8)) * 64 + c];

                /* Position 3: update the index before changing the maximum. */
                indices[n * 4096 + ((q / 8) * 8 + (q % 8)) * 64 + c] =
                    (input[n * 16384 + ((2 * (q / 8) + 1) * 16 + (2 * (q % 8) + 1)) * 64 + c] > output[n * 4096 + ((q / 8) * 8 + (q % 8)) * 64 + c]) ? 3 : indices[n * 4096 + ((q / 8) * 8 + (q % 8)) * 64 + c];
                output[n * 4096 + ((q / 8) * 8 + (q % 8)) * 64 + c] =
                    (input[n * 16384 + ((2 * (q / 8) + 1) * 16 + (2 * (q % 8) + 1)) * 64 + c] > output[n * 4096 + ((q / 8) * 8 + (q % 8)) * 64 + c]) ? input[n * 16384 + ((2 * (q / 8) + 1) * 16 + (2 * (q % 8) + 1)) * 64 + c] : output[n * 4096 + ((q / 8) * 8 + (q % 8)) * 64 + c];
            }
        }
    }
#pragma endscop
}
