float I[32][34][34][32];
float W[3][3][32][32];
float bias[32];
float O[32][32][32][32];
float R[32][32][32][32];
void forward_relu(void)
{
  #pragma scop
  for (int a0 = 0; a0 < 32; a0++)
  {
    for (int a1 = 0; a1 < 32; a1++)
    {
      for (int a2 = 0; a2 < 32; a2++)
      {
        for (int a3 = 0; a3 < 32; a3++)
        {
          O[a0][a1][a2][a3] = bias[a3];
          ;
          for (int a4 = 0; a4 < 3; a4++)
          {
            for (int a5 = 0; a5 < 3; a5++)
            {
              for (int a6 = 0; a6 < 32; a6++)
              {
                O[a0][a1][a2][a3] += I[a0][a1 + a4][a2 + a5][a6] * W[a4][a5][a6][a3];
                ;
              }

            }

          }

          R[a0][a1][a2][a3] = (O[a0][a1][a2][a3] > 0.0f) ? (O[a0][a1][a2][a3]) : (0.0f);
          ;
        }

      }

    }

  }

  #pragma endscop
}


