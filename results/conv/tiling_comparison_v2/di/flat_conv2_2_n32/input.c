extern float I[32][64][((16 +2)*(16 +2)+2)];
extern float W[64][64][3][3];
extern float O[32][64][(16*(16 +2))];
void dinput(void);
float I[32][64][((16 +2)*(16 +2)+2)];
float W[64][64][3][3];
float O[32][64][(16*(16 +2))];
void dinput(void) {
  int n,c,t,k,r,s;
  for(n=0;n<32;n++) for(c=0;c<64;c++)
    for(t=0;t<(16*(16 +2));t++) O[n][c][t]=0.0f;
#pragma scop
  for(n=0;n<32;n++)
    for(c=0;c<64;c++)
      for(t=0;t<(16*(16 +2));t++)
        for(k=0;k<64;k++)
          for(r=0;r<3;r++)
            for(s=0;s<3;s++)
              O[n][c][t] += I[n][k][t+r*(16 +2)+s]*W[c][k][r][s];
#pragma endscop
}
