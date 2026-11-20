/* Standalone forward+ReLU, FP32 batch32 stride1 3x3 pad1.
 * Pre-padded inputs. Preserve raw O for the existing ReLU-backward contract.
 * FLAT R remains a stream (including guard columns); compaction is external.
 */
float I[32][64][18][18],W[64][64][3][3],bias[64],O[32][64][16][16],R[32][64][16][16];
void forward_relu(void) {
#pragma scop
for(int n=0;n<32;n++)
  for(int k=0;k<64;k++)
    for(int y=0;y<16;y++)
      for(int x=0;x<16;x++)
        O[n][k][y][x]=bias[k];
for(int n=0;n<32;n++)
  for(int k=0;k<64;k++)
    for(int y=0;y<16;y++)
      for(int x=0;x<16;x++)
        for(int c=0;c<64;c++)
          for(int r=0;r<3;r++)
            for(int s=0;s<3;s++)
              O[n][k][y][x]+=I[n][c][y+r][x+s]*W[k][c][r][s];
for(int n=0;n<32;n++)
  for(int k=0;k<64;k++)
    for(int y=0;y<16;y++)
      for(int x=0;x<16;x++)
        R[n][k][y][x]=O[n][k][y][x]>0.0f ? O[n][k][y][x] : 0.0f;
#pragma endscop
}
