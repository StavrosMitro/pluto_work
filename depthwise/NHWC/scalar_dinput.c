/* Depthwise 3x3 BACKWARD-DATA (dInput), stride 1, N=32, C=64, out 16x16, input 18x18.
   Layout: dI, dO = NHWC.  W = RSCK with K = channel multiplier = 1 -> [3][3][64][1].
   dI[n][h+r][w+s][c] += dO[n][h][w][c] * W[r][s][c][0]   (scatter form)
   dI covers the padded 18x18 input; with padding 1 the real gradient is dI[..][1..16][1..16][..]. */
extern float dO[32][16][16][64];
extern float W[3][3][64][1];
extern float dI[32][16 +2][16 +2][64];
void dinput(void);
float dO[32][16][16][64];
float W[3][3][64][1];
float dI[32][16 +2][16 +2][64];
void dinput(void) {
  int n,c,h,w,r,s;
  for(n=0;n<32;n++) for(h=0;h<16 +2;h++)
    for(w=0;w<16 +2;w++) for(c=0;c<64;c++) dI[n][h][w][c]=0.0f;
#pragma scop
  for(n=0;n<32;n++)
    for(h=0;h<16;h++)
      for(w=0;w<16;w++)
        for(c=0;c<64;c++)
          for(r=0;r<3;r++)
            for(s=0;s<3;s++)
              dI[n][h+r][w+s][c] += dO[n][h][w][c]*W[r][s][c][0];
#pragma endscop
}
 
