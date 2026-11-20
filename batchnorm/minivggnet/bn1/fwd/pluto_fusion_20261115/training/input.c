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
void batch_norm_training_fp32(void)
{
#pragma scop
    for (int c=0;c<32;c++) {
        sum[c]=0.0f;
        for (int p=0;p<32;p++)
            for (int i=0;i<1024;i++) sum[c]+=input[p][c][i];
        avg[c]=sum[c]*(1.0f/(32*1024));
        variance_sum[c]=0.0f;
        for (int p=0;p<32;p++)
            for (int i=0;i<1024;i++)
                variance_sum[c]+=(input[p][c][i]-avg[c])*(input[p][c][i]-avg[c]);
        variance[c]=variance_sum[c]*(1.0f/(32*1024));
    }
    for (int c=0;c<32;c++) {
        running_mean[c]=(1.0f-0.1f)*running_mean[c]+0.1f*avg[c];
        running_var[c]=(1.0f-0.1f)*running_var[c]
            +0.1f*(variance[c]*((float)(32*1024)/((float)(32*1024)-1.0f)));
    }
    for (int n=0;n<32;n++)
        for (int cc=0;cc<32;cc++) {
            inv_std[n][cc]=1.0f/sqrtf(variance[cc]+0.00001);
            for (int s=0;s<1024;s++) {
                x_norm[n][cc][s]=(input[n][cc][s]-avg[cc])*inv_std[n][cc];
                output[n][cc][s]=bn_gamma[cc]*x_norm[n][cc][s]+beta[cc];
            }
        }
#pragma endscop
}
