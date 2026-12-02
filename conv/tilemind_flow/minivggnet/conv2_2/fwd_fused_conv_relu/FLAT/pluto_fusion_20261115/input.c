/* Standalone forward+ReLU, FP32 batch32 stride1 3x3 pad1.
 * Pre-padded inputs. Preserve raw O for the existing ReLU-backward contract.
 * FLAT R remains a stream (including guard columns); compaction is external.
 */
float I[32][64][326],W[64][64][3][3],bias[64],O[32][64][288],R[32][64][288];
void forward_relu(void) {
#pragma scop
for(int n=0;n<32;n++)
  for(int k=0;k<64;k++)
    for(int t=0;t<288;t++)
      O[n][k][t]=bias[k];
for(int n=0;n<32;n++)
  for(int k=0;k<64;k++)
    for(int t=0;t<288;t++)
      for(int c=0;c<64;c++)
        for(int r=0;r<3;r++)
          for(int s=0;s<3;s++)
            O[n][k][t]+=I[n][c][t+r*18+s]*W[k][c][r][s];
for(int n=0;n<32;n++)
  for(int k=0;k<64;k++)
    for(int t=0;t<288;t++)
      R[n][k][t]=O[n][k][t]>0.0f ? O[n][k][t] : 0.0f;
#pragma endscop
}
