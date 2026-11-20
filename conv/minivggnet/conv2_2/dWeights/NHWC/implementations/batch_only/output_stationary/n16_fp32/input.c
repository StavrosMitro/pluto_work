extern float I[16][16 +2][16 +2][64];
extern float G[16][16][16][64];
extern float O[3][3][64][64];
void dweight(void);
float I[16][16 +2][16 +2][64];
float G[16][16][16][64];
float O[3][3][64][64];
void dweight(void) {
  int n,c,k,h,w,r,s;
  for(k=0;k<64;k++) for(r=0;r<3;r++)
    for(s=0;s<3;s++) for(c=0;c<64;c++) O[r][s][c][k]=0.0f;
#pragma scop
  for(k=0;k<64;k++)
    for(r=0;r<3;r++)
      for(s=0;s<3;s++)
        for(c=0;c<64;c++)
          for(n=0;n<16;n++)
            for(h=0;h<16;h++)
              for(w=0;w<16;w++)
                O[r][s][c][k] += I[n][h+r][w+s][c]*G[n][h][w][k];
#pragma endscop
}
