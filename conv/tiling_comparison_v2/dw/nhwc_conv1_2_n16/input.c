extern float I[16][32 +2][32 +2][32];
extern float G[16][32][32][32];
extern float O[32][3][3][32];
void dweight(void);
float I[16][32 +2][32 +2][32];
float G[16][32][32][32];
float O[32][3][3][32];
void dweight(void) {
  int n,c,k,h,w,r,s;
  for(k=0;k<32;k++) for(r=0;r<3;r++)
    for(s=0;s<3;s++) for(c=0;c<32;c++) O[k][r][s][c]=0.0f;
#pragma scop
  for(k=0;k<32;k++)
    for(r=0;r<3;r++)
      for(s=0;s<3;s++)
        for(c=0;c<32;c++)
          for(n=0;n<16;n++)
            for(h=0;h<32;h++)
              for(w=0;w<32;w++)
                O[k][r][s][c] += I[n][h+r][w+s][c]*G[n][h][w][k];
#pragma endscop
}
