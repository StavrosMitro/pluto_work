/* Depthwise 3x3 FORWARD, stride 1, N=32, C=64, out 16x16, input pre-padded to 18x18.
   Layout: I, O = NHWC.  W = RSCK with K = channel multiplier = 1 -> [3][3][64][1].
   O[n][h][w][c] = sum_{r,s} I[n][h+r][w+s][c] * W[r][s][c][0] */
extern float I[32][16 +2][16 +2][64];
extern float W[3][3][64][1];
extern float O[32][16][16][64];
void fwd(void);
float I[32][16 +2][16 +2][64];
float W[3][3][64][1];
float O[32][16][16][64];
void fwd(void) {
  int n,c,h,w,r,s;
  for(n=0;n<32;n++) for(h=0;h<16;h++)
    for(w=0;w<16;w++) for(c=0;c<64;c++) O[n][h][w][c]=0.0f;
#pragma scop
  for(n=0;n<32;n++)
    for(h=0;h<16;h++)
      for(w=0;w<16;w++)
        for(c=0;c<64;c++)
          for(r=0;r<3;r++)
            for(s=0;s<3;s++)
              O[n][h][w][c] += I[n][h+r][w+s][c]*W[r][s][c][0];
#pragma endscop
}
