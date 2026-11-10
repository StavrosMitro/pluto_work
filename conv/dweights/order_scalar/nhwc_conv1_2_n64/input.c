extern float I[64][32 +2][32 +2][32];
extern float G[64][32][32][32];
extern float O[3][3][32][32];
void dweight(void);
float I[64][32 +2][32 +2][32];
float G[64][32][32][32];
float O[3][3][32][32];
void dweight(void) {
  int n,c,k,h,w,r,s;
  for(k=0;k<32;k++) for(r=0;r<3;r++)
    for(s=0;s<3;s++) for(c=0;c<32;c++) O[r][s][c][k]=0.0f;
#pragma scop
  for(k=0;k<32;k++)
    for(r=0;r<3;r++)
      for(s=0;s<3;s++)
        for(c=0;c<32;c++)
          for(n=0;n<64;n++)
            for(h=0;h<32;h++)
              for(w=0;w<32;w++)
                O[r][s][c][k] += I[n][h+r][w+s][c]*G[n][h][w][k];
#pragma endscop
}
