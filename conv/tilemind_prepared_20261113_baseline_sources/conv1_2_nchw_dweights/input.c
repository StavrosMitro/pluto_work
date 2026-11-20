float I[32][32][34][34];
float W[32][32][32][32];
float O[32][32][3][3];
void kernel(void) {
  int k,c,r,s,n,h,w;
#pragma scop
  for (k=0; k<32; k++)
    for (c=0; c<32; c++)
      for (r=0; r<3; r++)
        for (s=0; s<3; s++)
          for (n=0; n<32; n++)
            for (h=0; h<32; h++)
              for (w=0; w<32; w++)
                O[k][c][r][s] += I[n][c][h+r][w+s] * W[n][k][h][w];
#pragma endscop
}
