/* Scalar training forward from the user's pasted BN function, no double branch.
 * BN1/BN2 NCHW: B=32, C=32, spatial S=32*32. Buffers are distinct.
 * op-> fields become shaped global arrays; arithmetic/reduction order retained.
 * EPSILON retains the network header's literal (0.00001); only the explicit
 * BN_ACC_DOUBLE statistics branch is removed. No OpenMP in this Pluto probe.
 */
float sqrtf(float);
float input[32][32][1024], output[32][32][1024], x_norm[32][32][1024];
float avg[32], variance[32], gamma[32], beta[32];
float running_mean[32], running_var[32];
void batch_norm_training_fp32(void)
{
#pragma scop
    for (int c=0;c<32;c++) {
        const float factor=1.0f/(32*1024);
        float a=0.0f;
        for (int p=0;p<32;p++)
            for (int i=0;i<1024;i++) a+=input[p][c][i];
        a*=factor;
        float v=0.0f;
        for (int p=0;p<32;p++)
            for (int i=0;i<1024;i++) {
                float diff=input[p][c][i]-a;
                v+=diff*diff;
            }
        avg[c]=a;
        variance[c]=v*factor;
    }
    for (int c=0;c<32;c++) {
        const float N=(float)(32*1024);
        const float bessel=N/(N-1.0f);
        running_mean[c]=(1.0f-0.1f)*running_mean[c]+0.1f*avg[c];
        running_var[c]=(1.0f-0.1f)*running_var[c]+0.1f*(variance[c]*bessel);
    }
    for (int n=0;n<32;n++)
        for (int cc=0;cc<32;cc++) {
            const float inv_std=1.0f/sqrtf(variance[cc]+0.00001);
            for (int s=0;s<1024;s++) {
                x_norm[n][cc][s]=(input[n][cc][s]-avg[cc])*inv_std;
                output[n][cc][s]=gamma[cc]*x_norm[n][cc][s]+beta[cc];
            }
        }
#pragma endscop
}
