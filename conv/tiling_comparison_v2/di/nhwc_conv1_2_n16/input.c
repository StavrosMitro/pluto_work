extern float I[16][32 +2][32 +2][32];
extern float W[3][3][32][32];
extern float O[16][32][32][32];
void dinput(void);
float I[16][32 +2][32 +2][32];
float W[3][3][32][32];
float O[16][32][32][32];
void dinput(void) {
  int n,c,h,w,k,r,s;
  for(n=0;n<16;n++) for(h=0;h<32;h++)
    for(w=0;w<32;w++) for(c=0;c<32;c++) O[n][h][w][c]=0.0f;
#pragma scop
  for(n=0;n<16;n++)
    for(h=0;h<32;h++)
      for(w=0;w<32;w++)
        for(c=0;c<32;c++)
          for(k=0;k<32;k++)
            for(r=0;r<3;r++)
              for(s=0;s<3;s++)
                O[n][h][w][c] += I[n][h+r][w+s][k]*W[r][s][k][c];
#pragma endscop
}
