/* FC1 MiniVGGNet: 4096 inputs, 512 outputs, batch 32.
 * Weight-matrix update from networks/minivggnet/src/kernel/train.c:
 * momentum 0.9, weight decay 5e-4, runtime learning rate, velocity clip [-1,1].
 * Gradients are precomputed for update; plain dense dWeights for fused case.
 * dBias, bias update, gradient threshold and optimizer parameter schedules are external.
 */
float weights[4096][512];
float velocity[4096][512];
float d_weights[4096][512];
float learning_rate;
float input[32][4096];
float d_output[32][512];
void fc1_dweights_update_kernel(void)
{
  int k, i, p;
#pragma scop
  for (k = 0; k < 4096; k++)
    for (i = 0; i < 512; i++) {
      for (p = 0; p < 32; p++)
        d_weights[k][i] += d_output[p][i] * input[p][k];
      velocity[k][i] = 0.9f * velocity[k][i]
          - learning_rate * (d_weights[k][i] + 5e-4f * weights[k][i]);
      velocity[k][i] = velocity[k][i] > 1.0f ? 1.0f
          : (velocity[k][i] < -1.0f ? -1.0f : velocity[k][i]);
      weights[k][i] += velocity[k][i];
    }
#pragma endscop
}
