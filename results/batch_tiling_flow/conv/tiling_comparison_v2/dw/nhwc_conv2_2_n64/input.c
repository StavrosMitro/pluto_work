extern float I[64][16 +2][16 +2][64];
extern float G[64][16][16][64];
extern float O[64][3][3][64];
void dweight(void);
float I[64][16 +2][16 +2][64];
float G[64][16][16][64];
float O[64][3][3][64];
void dweight(void) {
  int n,c,k,h,w,r,s;
  for(k=0;k<64;k++) for(r=0;r<3;r++)
    for(s=0;s<3;s++) for(c=0;c<64;c++) O[k][r][s][c]=0.0f;
#pragma scop
  for(k=0;k<64;k++)
    for(r=0;r<3;r++)
      for(s=0;s<3;s++)
        for(c=0;c<64;c++)
          for(n=0;n<64;n++)
            for(h=0;h<16;h++)
              for(w=0;w<16;w++)
                O[k][r][s][c] += I[n][h+r][w+s][c]*G[n][h][w][k];
#pragma endscop
}
