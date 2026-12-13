/* Specialized scalar input for stock Pluto; batch32, 2x2, stride2.
 * Same strict > and first-maximum rule as the supplied scalar.c.
 * Per-point state lives in the output slots so PET retains all statements.
 * This is executable scalar C, not a host model or RVV generator output. */
void mp_pool1_nchw_batch32(
    const float input[restrict 1048576],
    float output[restrict 262144],
    int indices[restrict 262144])
{

#pragma scop
    for (int p = 0; p < 16384; ++p) {
    for (int out_x = 0; out_x < 16; ++out_x) {
                    output[(p / 512) * 8192 + (p / 16 % 32) * 256 + (p % 16) * 16 + out_x] = input[(p / 512) * 32768 + (p / 16 % 32) * 1024 + (2 * (p % 16) + 0) * 32 + (2 * out_x + 0)];
                    indices[(p / 512) * 8192 + (p / 16 % 32) * 256 + (p % 16) * 16 + out_x] = 0;

                    /* Position 1: update the index before changing the maximum. */
                    indices[(p / 512) * 8192 + (p / 16 % 32) * 256 + (p % 16) * 16 + out_x] =
                        (input[(p / 512) * 32768 + (p / 16 % 32) * 1024 + (2 * (p % 16) + 0) * 32 + (2 * out_x + 1)] > output[(p / 512) * 8192 + (p / 16 % 32) * 256 + (p % 16) * 16 + out_x]) ? 1 : indices[(p / 512) * 8192 + (p / 16 % 32) * 256 + (p % 16) * 16 + out_x];
                    output[(p / 512) * 8192 + (p / 16 % 32) * 256 + (p % 16) * 16 + out_x] =
                        (input[(p / 512) * 32768 + (p / 16 % 32) * 1024 + (2 * (p % 16) + 0) * 32 + (2 * out_x + 1)] > output[(p / 512) * 8192 + (p / 16 % 32) * 256 + (p % 16) * 16 + out_x]) ? input[(p / 512) * 32768 + (p / 16 % 32) * 1024 + (2 * (p % 16) + 0) * 32 + (2 * out_x + 1)] : output[(p / 512) * 8192 + (p / 16 % 32) * 256 + (p % 16) * 16 + out_x];

                    /* Position 2: update the index before changing the maximum. */
                    indices[(p / 512) * 8192 + (p / 16 % 32) * 256 + (p % 16) * 16 + out_x] =
                        (input[(p / 512) * 32768 + (p / 16 % 32) * 1024 + (2 * (p % 16) + 1) * 32 + (2 * out_x + 0)] > output[(p / 512) * 8192 + (p / 16 % 32) * 256 + (p % 16) * 16 + out_x]) ? 2 : indices[(p / 512) * 8192 + (p / 16 % 32) * 256 + (p % 16) * 16 + out_x];
                    output[(p / 512) * 8192 + (p / 16 % 32) * 256 + (p % 16) * 16 + out_x] =
                        (input[(p / 512) * 32768 + (p / 16 % 32) * 1024 + (2 * (p % 16) + 1) * 32 + (2 * out_x + 0)] > output[(p / 512) * 8192 + (p / 16 % 32) * 256 + (p % 16) * 16 + out_x]) ? input[(p / 512) * 32768 + (p / 16 % 32) * 1024 + (2 * (p % 16) + 1) * 32 + (2 * out_x + 0)] : output[(p / 512) * 8192 + (p / 16 % 32) * 256 + (p % 16) * 16 + out_x];

                    /* Position 3: update the index before changing the maximum. */
                    indices[(p / 512) * 8192 + (p / 16 % 32) * 256 + (p % 16) * 16 + out_x] =
                        (input[(p / 512) * 32768 + (p / 16 % 32) * 1024 + (2 * (p % 16) + 1) * 32 + (2 * out_x + 1)] > output[(p / 512) * 8192 + (p / 16 % 32) * 256 + (p % 16) * 16 + out_x]) ? 3 : indices[(p / 512) * 8192 + (p / 16 % 32) * 256 + (p % 16) * 16 + out_x];
                    output[(p / 512) * 8192 + (p / 16 % 32) * 256 + (p % 16) * 16 + out_x] =
                        (input[(p / 512) * 32768 + (p / 16 % 32) * 1024 + (2 * (p % 16) + 1) * 32 + (2 * out_x + 1)] > output[(p / 512) * 8192 + (p / 16 % 32) * 256 + (p % 16) * 16 + out_x]) ? input[(p / 512) * 32768 + (p / 16 % 32) * 1024 + (2 * (p % 16) + 1) * 32 + (2 * out_x + 1)] : output[(p / 512) * 8192 + (p / 16 % 32) * 256 + (p % 16) * 16 + out_x];
    }
    }
#pragma endscop
}
