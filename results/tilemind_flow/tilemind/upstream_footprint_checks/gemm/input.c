float A[2][3];
float B[3][4];
float C[2][4];
void kernel(void)
{
  int i;
  int j;
  int p;
  #pragma scop
  for (i = 0; i < 2; i++)
    for (j = 0; j < 3; j++)
    for (p = 0; p < 4; p++)
    C[i][p] += A[i][j] * B[j][p];



  #pragma endscop
}


