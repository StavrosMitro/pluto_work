/* Depthwise 3x3 BACKWARD-WEIGHTS (dWeights), stride 1, N=32, C=64, out 16x16, input 18x18.
   Layout: I, dO = NHWC.  dW = RSCK with K = channel multiplier = 1 -> [3][3][64][1].
   dW[r][s][c][0] = sum_{n,h,w} I[n][h+r][w+s][c] * dO[n][h][w][c] */
extern float I[32][16 +2][16 +2][64];
extern float dO[32][16][16][64];
extern float dW[3][3][64][1];
void dweight(void);
float I[32][16 +2][16 +2][64];
float dO[32][16][16][64];
float dW[3][3][64][1];
void dweight(void) {
  int n,c,h,w,r,s;
  for(r=0;r<3;r++) for(s=0;s<3;s++) for(c=0;c<64;c++) dW[r][s][c][0]=0.0f;
#pragma scop
  for(n=0;n<32;n++)
    for(h=0;h<16;h++)
      for(w=0;w<16;w++)
        for(c=0;c<64;c++)
          for(r=0;r<3;r++)
            for(s=0;s<3;s++)
              dW[r][s][c][0] += I[n][h+r][w+s][c]*dO[n][h][w][c];
#pragma endscop
}
