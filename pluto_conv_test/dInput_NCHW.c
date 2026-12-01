extern float I[32][32][32 +2][32 +2];
extern float W[32][32][3][3];
extern float O[32][32][32][32];
void dinput(void);
float I[32][32][32 +2][32 +2];
float W[32][32][3][3];
float O[32][32][32][32];
void dinput(void) {
  int n,c,h,w,k,r,s;
  for(n=0;n<32;n++) for(c=0;c<32;c++)
    for(h=0;h<32;h++) for(w=0;w<32;w++) O[n][c][h][w]=0.0f;
#pragma scop
  for(n=0;n<32;n++)
    for(c=0;c<32;c++)
      for(h=0;h<32;h++)
        for(w=0;w<32;w++)
          for(k=0;k<32;k++)
            for(r=0;r<3;r++)
              for(s=0;s<3;s++)
                O[n][c][h][w] += I[n][k][h+r][w+s]*W[c][k][r][s];
#pragma endscop
}

