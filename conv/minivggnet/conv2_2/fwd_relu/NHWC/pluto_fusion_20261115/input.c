/* Standalone forward+ReLU, FP32 batch32 stride1 3x3 pad1.
 * Pre-padded inputs. Preserve raw O for the existing ReLU-backward contract.
 * FLAT R remains a stream (including guard columns); compaction is external.
 */
float I[32][18][18][64],W[3][3][64][64],bias[64],O[32][16][16][64],R[32][16][16][64];
void forward_relu(void) {
#pragma scop
for(int n=0;n<32;n++)
  for(int y=0;y<16;y++)
    for(int x=0;x<16;x++)
      for(int k=0;k<64;k++)
        O[n][y][x][k]=bias[k];
for(int n=0;n<32;n++)
  for(int y=0;y<16;y++)
    for(int x=0;x<16;x++)
      for(int k=0;k<64;k++)
        for(int r=0;r<3;r++)
          for(int s=0;s<3;s++)
            for(int c=0;c<64;c++)
              O[n][y][x][k]+=I[n][y+r][x+s][c]*W[r][s][c][k];
for(int n=0;n<32;n++)
  for(int y=0;y<16;y++)
    for(int x=0;x<16;x++)
      for(int k=0;k<64;k++)
        R[n][y][x][k]=O[n][y][x][k]>0.0f ? O[n][y][x][k] : 0.0f;
#pragma endscop
}
