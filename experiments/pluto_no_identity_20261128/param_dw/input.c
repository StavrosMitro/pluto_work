float I[32][3][34][34];
float W[32][32][32][32];
float O[32][3][3][3];
int PH, PW;
void kernel(void)
{
  int k;
  int c;
  int r;
  int s;
  int n;
  int h;
  int w;
  #pragma scop
  for (k = 0; k < 32; k++)
    for (c = 0; c < 3; c++)
    for (r = 0; r < 3; r++)
    for (s = 0; s < 3; s++)
    for (n = 0; n < 32; n++)
    for (h = 0; h < PH; h++)
    for (w = 0; w < PW; w++)
    O[k][c][r][s] += I[n][c][h + r][w + s] * W[n][k][h][w];







  #pragma endscop
}


