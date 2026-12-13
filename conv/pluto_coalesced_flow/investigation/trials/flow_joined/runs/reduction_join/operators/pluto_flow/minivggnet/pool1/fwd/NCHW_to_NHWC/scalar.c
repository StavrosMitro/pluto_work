/* Specialized scalar input for stock Pluto; batch32, 2x2, stride2.
 * Same strict > and first-maximum rule as the supplied scalar.c.
 * Per-point state lives in the output slots so PET retains all statements.
 * This is executable scalar C, not a host model or RVV generator output. */
void mp_pool1_nchw_to_nhwc_batch32(
    const float input[restrict 1048576],
    float output[restrict 262144],
    int indices[restrict 262144])
{
    int n, c, out_y, out_x;

#pragma scop
    for (n = 0; n < 32; n++) {
        for (int q = 0; q < 256; ++q) {
            for (c = 0; c < 32; c++) {
                output[n * 8192 + ((q / 16) * 16 + (q % 16)) * 32 + c] = input[n * 32768 + c * 1024 + (2 * (q / 16) + 0) * 32 + (2 * (q % 16) + 0)];
                indices[n * 8192 + ((q / 16) * 16 + (q % 16)) * 32 + c] = 0;

                /* Position 1: update the index before changing the maximum. */
                indices[n * 8192 + ((q / 16) * 16 + (q % 16)) * 32 + c] =
                    (input[n * 32768 + c * 1024 + (2 * (q / 16) + 0) * 32 + (2 * (q % 16) + 1)] > output[n * 8192 + ((q / 16) * 16 + (q % 16)) * 32 + c]) ? 1 : indices[n * 8192 + ((q / 16) * 16 + (q % 16)) * 32 + c];
                output[n * 8192 + ((q / 16) * 16 + (q % 16)) * 32 + c] =
                    (input[n * 32768 + c * 1024 + (2 * (q / 16) + 0) * 32 + (2 * (q % 16) + 1)] > output[n * 8192 + ((q / 16) * 16 + (q % 16)) * 32 + c]) ? input[n * 32768 + c * 1024 + (2 * (q / 16) + 0) * 32 + (2 * (q % 16) + 1)] : output[n * 8192 + ((q / 16) * 16 + (q % 16)) * 32 + c];

                /* Position 2: update the index before changing the maximum. */
                indices[n * 8192 + ((q / 16) * 16 + (q % 16)) * 32 + c] =
                    (input[n * 32768 + c * 1024 + (2 * (q / 16) + 1) * 32 + (2 * (q % 16) + 0)] > output[n * 8192 + ((q / 16) * 16 + (q % 16)) * 32 + c]) ? 2 : indices[n * 8192 + ((q / 16) * 16 + (q % 16)) * 32 + c];
                output[n * 8192 + ((q / 16) * 16 + (q % 16)) * 32 + c] =
                    (input[n * 32768 + c * 1024 + (2 * (q / 16) + 1) * 32 + (2 * (q % 16) + 0)] > output[n * 8192 + ((q / 16) * 16 + (q % 16)) * 32 + c]) ? input[n * 32768 + c * 1024 + (2 * (q / 16) + 1) * 32 + (2 * (q % 16) + 0)] : output[n * 8192 + ((q / 16) * 16 + (q % 16)) * 32 + c];

                /* Position 3: update the index before changing the maximum. */
                indices[n * 8192 + ((q / 16) * 16 + (q % 16)) * 32 + c] =
                    (input[n * 32768 + c * 1024 + (2 * (q / 16) + 1) * 32 + (2 * (q % 16) + 1)] > output[n * 8192 + ((q / 16) * 16 + (q % 16)) * 32 + c]) ? 3 : indices[n * 8192 + ((q / 16) * 16 + (q % 16)) * 32 + c];
                output[n * 8192 + ((q / 16) * 16 + (q % 16)) * 32 + c] =
                    (input[n * 32768 + c * 1024 + (2 * (q / 16) + 1) * 32 + (2 * (q % 16) + 1)] > output[n * 8192 + ((q / 16) * 16 + (q % 16)) * 32 + c]) ? input[n * 32768 + c * 1024 + (2 * (q / 16) + 1) * 32 + (2 * (q % 16) + 1)] : output[n * 8192 + ((q / 16) * 16 + (q % 16)) * 32 + c];
            }
        }
    }
#pragma endscop
}
