extern float I[64][64][16 +2][16 +2];
extern float G[64][64][16][16];
extern float O[64][64][3][3];
void dweight(void);
float I[64][64][16 +2][16 +2];
float G[64][64][16][16];
float O[64][64][3][3];
void dweight(void) {
  int n,c,k,h,w,r,s;
  for(k=0;k<64;k++) for(c=0;c<64;c++)
    for(r=0;r<3;r++) for(s=0;s<3;s++) O[k][c][r][s]=0.0f;
#pragma scop
  for(k=0;k<64;k++)
    for(c=0;c<64;c++)
      for(r=0;r<3;r++)
        for(s=0;s<3;s++)
          for(n=0;n<64;n++)
            for(h=0;h<16;h++)
              for(w=0;w<16;w++)
                O[k][c][r][s] += I[n][c][h+r][w+s]*G[n][k][h][w];
#pragma endscop
}
