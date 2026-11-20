extern float I[16][32][(32 +2)*(32 +2)+2];
extern float G[16][32][(32*(32 +2))];
extern float O[32][32][3][3];
void dweight(void);
float I[16][32][(32 +2)*(32 +2)+2];
float G[16][32][(32*(32 +2))];
float O[32][32][3][3];
void dweight(void) {
  int n,c,k,t,r,s;
  for(k=0;k<32;k++) for(c=0;c<32;c++)
    for(r=0;r<3;r++) for(s=0;s<3;s++) O[k][c][r][s]=0.0f;
#pragma scop
  for(k=0;k<32;k++)
    for(c=0;c<32;c++)
      for(r=0;r<3;r++)
        for(s=0;s<3;s++)
          for(n=0;n<16;n++)
            for(t=0;t<(32*(32 +2));t++)
              O[k][c][r][s] += I[n][c][t+r*(32 +2)+s]*G[n][k][t];
#pragma endscop
}
