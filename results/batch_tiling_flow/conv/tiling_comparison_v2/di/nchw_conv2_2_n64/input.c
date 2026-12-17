extern float I[64][64][16 +2][16 +2];
extern float W[64][64][3][3];
extern float O[64][64][16][16];
void dinput(void);
float I[64][64][16 +2][16 +2];
float W[64][64][3][3];
float O[64][64][16][16];
void dinput(void) {
  int n,c,h,w,k,r,s;
  for(n=0;n<64;n++) for(c=0;c<64;c++)
    for(h=0;h<16;h++) for(w=0;w<16;w++) O[n][c][h][w]=0.0f;
#pragma scop
  for(n=0;n<64;n++)
    for(c=0;c<64;c++)
      for(h=0;h<16;h++)
        for(w=0;w<16;w++)
          for(k=0;k<64;k++)
            for(r=0;r<3;r++)
              for(s=0;s<3;s++)
                O[n][c][h][w] += I[n][k][h+r][w+s]*W[c][k][r][s];
#pragma endscop
}
