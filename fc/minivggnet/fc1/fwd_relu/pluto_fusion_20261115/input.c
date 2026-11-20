/* FC1 forward + ReLU: bias seed, complete reduction, then SELECT.
 * Separate O (preactivation) and R (ReLU result), no tiling/unrolling.
 */
float I[32][4096], W[4096][512], bias[512], O[32][512], R[32][512];
void forward_relu(void) {
#pragma scop
for(int n=0;n<32;n++)
  for(int p=0;p<512;p++)
    O[n][p]=bias[p];
for(int n=0;n<32;n++)
  for(int j=0;j<4096;j++)
    for(int p=0;p<512;p++)
      O[n][p]+=I[n][j]*W[j][p];
for(int n=0;n<32;n++)
  for(int p=0;p<512;p++)
    R[n][p]=O[n][p]>0.0f ? O[n][p] : 0.0f;
#pragma endscop
}
