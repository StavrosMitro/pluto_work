/* Depthwise 3x3 FORWARD, stride 1, N=32, C=64, out 16x16, input pre-padded to 18x18.
   Layout: I, O = NCHW.  W = KCRS with C/groups = 1 -> [64][1][3][3].
   O[n][c][h][w] = sum_{r,s} I[n][c][h+r][w+s] * W[c][0][r][s] */
extern float I[32][64][16 +2][16 +2];
extern float W[64][1][3][3];
extern float O[32][64][16][16];
void fwd(void);
float I[32][64][16 +2][16 +2];
float W[64][1][3][3];
float O[32][64][16][16];
void fwd(void) {
  int n,c,h,w,r,s;
  for(n=0;n<32;n++) for(c=0;c<64;c++)
    for(h=0;h<16;h++) for(w=0;w<16;w++) O[n][c][h][w]=0.0f;
#pragma scop
  for(n=0;n<32;n++)
    for(c=0;c<64;c++)
      for(h=0;h<16;h++)
        for(w=0;w<16;w++)
          for(r=0;r<3;r++)
            for(s=0;s<3;s++)
              O[n][c][h][w] += I[n][c][h+r][w+s]*W[c][0][r][s];
#pragma endscop
}
