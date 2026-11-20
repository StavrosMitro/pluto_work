/* Pluto-friendly shaped arrays, adapted from the user's scalar BN forward.
 * B32 C32 S1024 (MiniVGGNet BN1/BN2 NCHW). No explicit double stats branch.
 * Temporaries are explicit array assignments because this stock PET/Pluto
 * drops block-local scalar computations. Distinct arrays, FP32 reductions.
 * EPSILON keeps the original header literal 0.00001.
 */
float sqrtf(float);
float input[32][32][1024], output[32][32][1024], x_norm[32][32][1024];
float avg[32], variance[32], bn_gamma[32], beta[32];
float running_mean[32], running_var[32];
float sum[32], variance_sum[32], inv_std[32][32];
void batch_norm_inference_fp32(void)
{
#pragma scop
    for (int n=0;n<32;n++)
        for (int c=0;c<32;c++) {
            inv_std[n][c]=1.0f/sqrtf(running_var[c]+0.00001);
            for (int s=0;s<1024;s++)
                output[n][c][s]=bn_gamma[c]*(input[n][c][s]-running_mean[c])*inv_std[n][c]+beta[c];
        }
#pragma endscop
}
