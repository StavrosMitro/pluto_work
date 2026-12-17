float I[17];
float W[3];
float O[8];
void kernel(void)
{
  int x;
  int r;
  #pragma scop
  for (x = 0; x < 8; x++)
    for (r = 0; r < 3; r++)
    O[x] += I[(2 * x) + r] * W[r];


  #pragma endscop
}


