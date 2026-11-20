#include <math.h>
float I[32][34][34][32],W[3][3][32][32],bias[32],O[32][32][32][32],R[32][32][32][32];
float bn_mean[32],bn_var[32],bn_gamma[32],bn_beta[32],bn_running_mean[32],bn_running_var[32];
float bn_sum[32],bn_sqsum[32],bn_invstd[32][32],Xnorm[32][32][32][32],Y[32][32][32][32];
void forward_relu_bn(void) {
#pragma scop
for(int kb=0;kb<2;kb++) {
for(int k=16*kb;k<16*kb+16;k++) bn_sum[k]=0.0f;
}
for(int kb=0;kb<2;kb++) {
for(int n=0;n<32;n++) for(int y=0;y<32;y++) for(int x=0;x<32;x++) {
for(int k=16*kb;k<16*kb+16;k++) O[n][y][x][k]=bias[k];
for(int r=0;r<3;r++) for(int s=0;s<3;s++) for(int c=0;c<32;c++)
for(int k=16*kb;k<16*kb+16;k++) O[n][y][x][k]+=I[n][y+r][x+s][c]*W[r][s][c][k];
for(int k=16*kb;k<16*kb+16;k++) R[n][y][x][k]=O[n][y][x][k]>0.0f?O[n][y][x][k]:0.0f;
}

}
for(int kb=0;kb<2;kb++) {
for(int n=0;n<32;n++) for(int y=0;y<32;y++) for(int x=0;x<32;x++) for(int k=16*kb;k<16*kb+16;k++) bn_sum[k]+=R[n][y][x][k];
}
for(int kb=0;kb<2;kb++) {
for(int k=16*kb;k<16*kb+16;k++) bn_mean[k]=bn_sum[k]*(1.0f/32768);
}
for(int kb=0;kb<2;kb++) {
for(int k=16*kb;k<16*kb+16;k++) bn_sqsum[k]=0.0f;
}
for(int kb=0;kb<2;kb++) {
for(int n=0;n<32;n++) for(int y=0;y<32;y++) for(int x=0;x<32;x++) for(int k=16*kb;k<16*kb+16;k++) bn_sqsum[k]+=(R[n][y][x][k]-bn_mean[k])*(R[n][y][x][k]-bn_mean[k]);
}
for(int kb=0;kb<2;kb++) {
for(int k=16*kb;k<16*kb+16;k++) bn_var[k]=bn_sqsum[k]*(1.0f/32768);
}
for(int kb=0;kb<2;kb++) {
for(int k=16*kb;k<16*kb+16;k++) {
bn_running_mean[k]=(1.0f-0.1f)*bn_running_mean[k]+0.1f*bn_mean[k];
bn_running_var[k]=(1.0f-0.1f)*bn_running_var[k]+0.1f*(bn_var[k]*((float)32768/((float)32768-1.0f)));
}
}
for(int kb=0;kb<2;kb++) {
for(int n=0;n<32;n++) for(int k=16*kb;k<16*kb+16;k++) bn_invstd[n][k]=1.0f/sqrtf(bn_var[k]+0.00001);
}
for(int kb=0;kb<2;kb++) {
for(int n=0;n<32;n++) for(int y=0;y<32;y++) for(int x=0;x<32;x++) for(int k=16*kb;k<16*kb+16;k++) {
Xnorm[n][y][x][k]=(R[n][y][x][k]-bn_mean[k])*bn_invstd[n][k];
Y[n][y][x][k]=bn_gamma[k]*Xnorm[n][y][x][k]+bn_beta[k];
}
}
#pragma endscop
}
