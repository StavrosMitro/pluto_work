extern float I[32][32][1158];
extern float W[32][32][3][3];
extern float O[32][32][1088];
void dinput(void);
float I[32][32][1158];
float W[32][32][3][3];
float O[32][32][1088];
void dinput(void)
{
  int n;
  int c;
  int t;
  int k;
  int r;
  int s;
  for (n = 0; n < 32; n++)
    for (c = 0; c < 32; c++)
    for (t = 0; t < 1088; t++)
    O[n][c][t] = 0.0f;



  #pragma scop
  for (n = 0; n < 32; n++)
    for (c = 0; c < 32; c++)
    for (t = 0; t < 1088; t++)
    for (k = 0; k < 32; k++)
    for (r = 0; r < 3; r++)
    for (s = 0; s < 3; s++)
    O[n][c][t] += I[n][k][(t + (r * 34)) + s] * W[c][k][r][s];






  #pragma endscop
}


