/* Specialized scalar input for stock Pluto; batch32, 2x2, stride2.
 * Same strict > and first-maximum rule as the supplied scalar.c.
 * Per-point state lives in the output slots so PET retains all statements.
 * This is executable scalar C, not a host model or RVV generator output. */
void mp_pool2_nchw_batch32(
    const float input[restrict 524288],
    float output[restrict 131072],
    int indices[restrict 131072])
{
    int n, c, out_y, out_x;

#pragma scop
    for (n = 0; n < 32; n++) {
        for (c = 0; c < 64; c++) {
            for (int q = 0; q < 64; ++q) {
                output[n * 4096 + c * 64 + (q / 8) * 8 + (q % 8)] = input[n * 16384 + c * 256 + (2 * (q / 8) + 0) * 16 + (2 * (q % 8) + 0)];
                indices[n * 4096 + c * 64 + (q / 8) * 8 + (q % 8)] = 0;

                /* Position 1: update the index before changing the maximum. */
                indices[n * 4096 + c * 64 + (q / 8) * 8 + (q % 8)] =
                    (input[n * 16384 + c * 256 + (2 * (q / 8) + 0) * 16 + (2 * (q % 8) + 1)] > output[n * 4096 + c * 64 + (q / 8) * 8 + (q % 8)]) ? 1 : indices[n * 4096 + c * 64 + (q / 8) * 8 + (q % 8)];
                output[n * 4096 + c * 64 + (q / 8) * 8 + (q % 8)] =
                    (input[n * 16384 + c * 256 + (2 * (q / 8) + 0) * 16 + (2 * (q % 8) + 1)] > output[n * 4096 + c * 64 + (q / 8) * 8 + (q % 8)]) ? input[n * 16384 + c * 256 + (2 * (q / 8) + 0) * 16 + (2 * (q % 8) + 1)] : output[n * 4096 + c * 64 + (q / 8) * 8 + (q % 8)];

                /* Position 2: update the index before changing the maximum. */
                indices[n * 4096 + c * 64 + (q / 8) * 8 + (q % 8)] =
                    (input[n * 16384 + c * 256 + (2 * (q / 8) + 1) * 16 + (2 * (q % 8) + 0)] > output[n * 4096 + c * 64 + (q / 8) * 8 + (q % 8)]) ? 2 : indices[n * 4096 + c * 64 + (q / 8) * 8 + (q % 8)];
                output[n * 4096 + c * 64 + (q / 8) * 8 + (q % 8)] =
                    (input[n * 16384 + c * 256 + (2 * (q / 8) + 1) * 16 + (2 * (q % 8) + 0)] > output[n * 4096 + c * 64 + (q / 8) * 8 + (q % 8)]) ? input[n * 16384 + c * 256 + (2 * (q / 8) + 1) * 16 + (2 * (q % 8) + 0)] : output[n * 4096 + c * 64 + (q / 8) * 8 + (q % 8)];

                /* Position 3: update the index before changing the maximum. */
                indices[n * 4096 + c * 64 + (q / 8) * 8 + (q % 8)] =
                    (input[n * 16384 + c * 256 + (2 * (q / 8) + 1) * 16 + (2 * (q % 8) + 1)] > output[n * 4096 + c * 64 + (q / 8) * 8 + (q % 8)]) ? 3 : indices[n * 4096 + c * 64 + (q / 8) * 8 + (q % 8)];
                output[n * 4096 + c * 64 + (q / 8) * 8 + (q % 8)] =
                    (input[n * 16384 + c * 256 + (2 * (q / 8) + 1) * 16 + (2 * (q % 8) + 1)] > output[n * 4096 + c * 64 + (q / 8) * 8 + (q % 8)]) ? input[n * 16384 + c * 256 + (2 * (q / 8) + 1) * 16 + (2 * (q % 8) + 1)] : output[n * 4096 + c * 64 + (q / 8) * 8 + (q % 8)];
            }
        }
    }
#pragma endscop
}
