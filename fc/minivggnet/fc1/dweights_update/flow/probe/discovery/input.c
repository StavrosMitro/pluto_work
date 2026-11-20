float weights[4096][512];
float velocity[4096][512];
float d_weights[4096][512];
float learning_rate;
float input[32][4096];
float d_output[32][512];
void fc1_dweights_update_kernel(void)
{
  int k;
  int i;
  int p;
  #pragma scop
  for (k = 0; k < 4096; k++)
    for (i = 0; i < 512; i++)
  {
    for (p = 0; p < 32; p++)
      d_weights[k][i] += d_output[p][i] * input[p][k];

    velocity[k][i] = (0.9f * velocity[k][i]) - (learning_rate * (d_weights[k][i] + (5e-4f * weights[k][i])));
    velocity[k][i] = (velocity[k][i] > 1.0f) ? (1.0f) : ((velocity[k][i] < (-1.0f)) ? (-1.0f) : (velocity[k][i]));
    weights[k][i] += velocity[k][i];
  }


  #pragma endscop
}


