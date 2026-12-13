/* Specialized scalar input for stock Pluto; batch32, 2x2, stride2.
 * Same strict > and first-maximum rule as the supplied scalar.c.
 * Per-point state lives in the output slots so PET retains all statements.
 * This is executable scalar C, not a host model or RVV generator output. */
void mp_pool1_nchw_to_nhwc_batch32(
    const float input[restrict 1048576],
    float output[restrict 262144],
    int indices[restrict 262144])
{

#pragma scop
    for (int p = 0; p < 8192; ++p) {
    for (int c = 0; c < 32; ++c) {
                    output[(p / 256) * 8192 + ((p / 16 % 16) * 16 + (p % 16)) * 32 + c] = input[(p / 256) * 32768 + c * 1024 + (2 * (p / 16 % 16) + 0) * 32 + (2 * (p % 16) + 0)];
                    indices[(p / 256) * 8192 + ((p / 16 % 16) * 16 + (p % 16)) * 32 + c] = 0;

                    /* Position 1: update the index before changing the maximum. */
                    indices[(p / 256) * 8192 + ((p / 16 % 16) * 16 + (p % 16)) * 32 + c] =
                        (input[(p / 256) * 32768 + c * 1024 + (2 * (p / 16 % 16) + 0) * 32 + (2 * (p % 16) + 1)] > output[(p / 256) * 8192 + ((p / 16 % 16) * 16 + (p % 16)) * 32 + c]) ? 1 : indices[(p / 256) * 8192 + ((p / 16 % 16) * 16 + (p % 16)) * 32 + c];
                    output[(p / 256) * 8192 + ((p / 16 % 16) * 16 + (p % 16)) * 32 + c] =
                        (input[(p / 256) * 32768 + c * 1024 + (2 * (p / 16 % 16) + 0) * 32 + (2 * (p % 16) + 1)] > output[(p / 256) * 8192 + ((p / 16 % 16) * 16 + (p % 16)) * 32 + c]) ? input[(p / 256) * 32768 + c * 1024 + (2 * (p / 16 % 16) + 0) * 32 + (2 * (p % 16) + 1)] : output[(p / 256) * 8192 + ((p / 16 % 16) * 16 + (p % 16)) * 32 + c];

                    /* Position 2: update the index before changing the maximum. */
                    indices[(p / 256) * 8192 + ((p / 16 % 16) * 16 + (p % 16)) * 32 + c] =
                        (input[(p / 256) * 32768 + c * 1024 + (2 * (p / 16 % 16) + 1) * 32 + (2 * (p % 16) + 0)] > output[(p / 256) * 8192 + ((p / 16 % 16) * 16 + (p % 16)) * 32 + c]) ? 2 : indices[(p / 256) * 8192 + ((p / 16 % 16) * 16 + (p % 16)) * 32 + c];
                    output[(p / 256) * 8192 + ((p / 16 % 16) * 16 + (p % 16)) * 32 + c] =
                        (input[(p / 256) * 32768 + c * 1024 + (2 * (p / 16 % 16) + 1) * 32 + (2 * (p % 16) + 0)] > output[(p / 256) * 8192 + ((p / 16 % 16) * 16 + (p % 16)) * 32 + c]) ? input[(p / 256) * 32768 + c * 1024 + (2 * (p / 16 % 16) + 1) * 32 + (2 * (p % 16) + 0)] : output[(p / 256) * 8192 + ((p / 16 % 16) * 16 + (p % 16)) * 32 + c];

                    /* Position 3: update the index before changing the maximum. */
                    indices[(p / 256) * 8192 + ((p / 16 % 16) * 16 + (p % 16)) * 32 + c] =
                        (input[(p / 256) * 32768 + c * 1024 + (2 * (p / 16 % 16) + 1) * 32 + (2 * (p % 16) + 1)] > output[(p / 256) * 8192 + ((p / 16 % 16) * 16 + (p % 16)) * 32 + c]) ? 3 : indices[(p / 256) * 8192 + ((p / 16 % 16) * 16 + (p % 16)) * 32 + c];
                    output[(p / 256) * 8192 + ((p / 16 % 16) * 16 + (p % 16)) * 32 + c] =
                        (input[(p / 256) * 32768 + c * 1024 + (2 * (p / 16 % 16) + 1) * 32 + (2 * (p % 16) + 1)] > output[(p / 256) * 8192 + ((p / 16 % 16) * 16 + (p % 16)) * 32 + c]) ? input[(p / 256) * 32768 + c * 1024 + (2 * (p / 16 % 16) + 1) * 32 + (2 * (p % 16) + 1)] : output[(p / 256) * 8192 + ((p / 16 % 16) * 16 + (p % 16)) * 32 + c];
    }
    }
#pragma endscop
}
