/* Scalar inference from the user's pasted BN function, BN1/BN2 NCHW B32 C32 S1024.
 * Frozen running stats; x_norm must remain untouched. No OpenMP or tiling.
 */
float sqrtf(float);
float input[32][32][1024], output[32][32][1024], x_norm[32][32][1024];
float avg[32], variance[32], gamma[32], beta[32];
float running_mean[32], running_var[32];
void batch_norm_inference_fp32(void)
{
#pragma scop
    for (int n=0;n<32;n++)
        for (int c=0;c<32;c++) {
            float inv_std=1.0f/sqrtf(running_var[c]+0.00001);
            float mean=running_mean[c];
            float g=gamma[c], b=beta[c];
            for (int s=0;s<1024;s++)
                output[n][c][s]=g*(input[n][c][s]-mean)*inv_std+b;
        }
#pragma endscop
}
