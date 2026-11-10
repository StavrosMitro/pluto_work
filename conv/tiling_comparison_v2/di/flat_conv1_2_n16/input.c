extern float I[16][32][((32 +2)*(32 +2)+2)];
extern float W[32][32][3][3];
extern float O[16][32][(32*(32 +2))];
void dinput(void);
float I[16][32][((32 +2)*(32 +2)+2)];
float W[32][32][3][3];
float O[16][32][(32*(32 +2))];
void dinput(void) {
  int n,c,t,k,r,s;
  for(n=0;n<16;n++) for(c=0;c<32;c++)
    for(t=0;t<(32*(32 +2));t++) O[n][c][t]=0.0f;
#pragma scop
  for(n=0;n<16;n++)
    for(c=0;c<32;c++)
      for(t=0;t<(32*(32 +2));t++)
        for(k=0;k<32;k++)
          for(r=0;r<3;r++)
            for(s=0;s<3;s++)
              O[n][c][t] += I[n][k][t+r*(32 +2)+s]*W[c][k][r][s];
#pragma endscop
}
