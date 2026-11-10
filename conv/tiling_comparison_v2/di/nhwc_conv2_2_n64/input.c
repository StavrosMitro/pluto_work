extern float I[64][16 +2][16 +2][64];
extern float W[3][3][64][64];
extern float O[64][16][16][64];
void dinput(void);
float I[64][16 +2][16 +2][64];
float W[3][3][64][64];
float O[64][16][16][64];
void dinput(void) {
  int n,c,h,w,k,r,s;
  for(n=0;n<64;n++) for(h=0;h<16;h++)
    for(w=0;w<16;w++) for(c=0;c<64;c++) O[n][h][w][c]=0.0f;
#pragma scop
  for(n=0;n<64;n++)
    for(h=0;h<16;h++)
      for(w=0;w<16;w++)
        for(c=0;c<64;c++)
          for(k=0;k<64;k++)
            for(r=0;r<3;r++)
              for(s=0;s<3;s++)
                O[n][h][w][c] += I[n][h+r][w+s][k]*W[r][s][k][c];
#pragma endscop
}
