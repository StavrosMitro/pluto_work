/* Depthwise 3x3 BACKWARD-WEIGHTS (dWeights), stride 1, N=32, C=64, out 16x16, input 18x18.
   Layout: I, dO = NCHW.  dW = KCRS with C/groups = 1 -> [64][1][3][3].
   dW[c][0][r][s] = sum_{n,h,w} I[n][c][h+r][w+s] * dO[n][c][h][w] */
extern float I[32][64][16 +2][16 +2];
extern float dO[32][64][16][16];
extern float dW[64][1][3][3];
void dweight(void);
float I[32][64][16 +2][16 +2];
float dO[32][64][16][16];
float dW[64][1][3][3];
void dweight(void) {
  int n,c,h,w,r,s;
  for(c=0;c<64;c++) for(r=0;r<3;r++) for(s=0;s<3;s++) dW[c][0][r][s]=0.0f;
#pragma scop
  for(n=0;n<32;n++)
    for(c=0;c<64;c++)
      for(h=0;h<16;h++)
        for(w=0;w<16;w++)
          for(r=0;r<3;r++)
            for(s=0;s<3;s++)
              dW[c][0][r][s] += I[n][c][h+r][w+s]*dO[n][c][h][w];
#pragma endscop
}
 
