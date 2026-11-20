
#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))


float I[32][64][18][18],W[64][64][3][3],bias[64],O[32][64][16][16],R[32][64][16][16];
float bn_mean[64],bn_var[64],bn_gamma[64],bn_beta[64],bn_running_mean[64],bn_running_var[64];
float bn_sum[64],bn_sqsum[64],bn_invstd[32][64],Xnorm[32][64][16][16],Y[32][64][16][16];
float P[32][64][8][8];
int PoolIdx[32][64][8][8];
void forward_relu_bn_pool(void) {
#pragma scop

for(int n=0;n<32;n++)for(int k=0;k<64;k++)for(int y=0;y<16;y++)for(int x=0;x<16;x++) {
 O[n][k][y][x]=bias[k];
 for(int c=0;c<64;c++)for(int r=0;r<3;r++)for(int s=0;s<3;s++)
  O[n][k][y][x]+=I[n][c][y+r][x+s]*W[k][c][r][s];
 R[n][k][y][x]=O[n][k][y][x]>0.0f?O[n][k][y][x]:0.0f;
}
for(int k=0;k<64;k++) {
  bn_sum[k]=0.0f;
  for(int n=0;n<32;n++)
    for(int y=0;y<16;y++)
      for(int x=0;x<16;x++)
        bn_sum[k]+=R[n][k][y][x];
  bn_mean[k]=bn_sum[k]*(1.0f/8192);
  bn_sqsum[k]=0.0f;
  for(int n=0;n<32;n++)
    for(int y=0;y<16;y++)
      for(int x=0;x<16;x++)
        bn_sqsum[k]+=(R[n][k][y][x]-bn_mean[k])*(R[n][k][y][x]-bn_mean[k]);
  bn_var[k]=bn_sqsum[k]*(1.0f/8192);
}
for(int k=0;k<64;k++) {
 bn_running_mean[k]=(1.0f-0.1f)*bn_running_mean[k]+0.1f*bn_mean[k];
 bn_running_var[k]=(1.0f-0.1f)*bn_running_var[k]+0.1f*(bn_var[k]*((float)8192/((float)8192-1.0f)));
}
for(int n=0;n<32;n++) for(int k=0;k<64;k++) {
 bn_invstd[n][k]=1.0f/sqrtf(bn_var[k]+0.00001);
  for(int y=0;y<16;y++)
    for(int x=0;x<16;x++)
      { Xnorm[n][k][y][x]=(R[n][k][y][x]-bn_mean[k])*bn_invstd[n][k];
Y[n][k][y][x]=bn_gamma[k]*Xnorm[n][k][y][x]+bn_beta[k]; }
}
for(int n=0;n<32;n++) for(int k=0;k<64;k++) for(int py=0;py<8;py++) for(int px=0;px<8;px++) {
P[n][k][py][px]=((((Y[n][k][2*py+0][2*px+0])>=(Y[n][k][2*py+1][2*px+0])?(Y[n][k][2*py+0][2*px+0]):(Y[n][k][2*py+1][2*px+0])))>=(((Y[n][k][2*py+0][2*px+1])>=(Y[n][k][2*py+1][2*px+1])?(Y[n][k][2*py+0][2*px+1]):(Y[n][k][2*py+1][2*px+1])))?(((Y[n][k][2*py+0][2*px+0])>=(Y[n][k][2*py+1][2*px+0])?(Y[n][k][2*py+0][2*px+0]):(Y[n][k][2*py+1][2*px+0]))):(((Y[n][k][2*py+0][2*px+1])>=(Y[n][k][2*py+1][2*px+1])?(Y[n][k][2*py+0][2*px+1]):(Y[n][k][2*py+1][2*px+1]))));
PoolIdx[n][k][py][px]=((Y[n][k][2*py+0][2*px+0]>=Y[n][k][2*py+1][2*px+0] && Y[n][k][2*py+0][2*px+0]>=Y[n][k][2*py+0][2*px+1] && Y[n][k][2*py+0][2*px+0]>=Y[n][k][2*py+1][2*px+1])?0:((Y[n][k][2*py+1][2*px+0]>=Y[n][k][2*py+0][2*px+1] && Y[n][k][2*py+1][2*px+0]>=Y[n][k][2*py+1][2*px+1])?2:(Y[n][k][2*py+0][2*px+1]>=Y[n][k][2*py+1][2*px+1]?1:3)));
}
#pragma endscop
}
