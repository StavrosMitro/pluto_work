/*
 * Pluto input: weight gradient of the MiniVGGNet fc1 layer, "full" variant of
 * the vggnet Makefile (-DC1_CHANNELS=32 -DC2_CHANNELS=64 -DFC1_LAYER=512):
 *   in = 4096, out = 512, B = 32 (batch).
 *   d_weights[in][out] += input^T[in][B] * d_output[B][out]
 * The output has the shape of the weights.
 *
 * Copied from ~/vggnet/kernel/fc_layer.c, fc_op_backward_full() (unmodified
 * copy in vggnet_src/):
 *   const float thr = 1e-9f / (float)B;
 *   for (int k = 0; k < in; k++) {
 *       float *wrow = op->d_weights + (size_t)k * out;
 *       for (int p = 0; p < B; p++) {
 *           const float x = op->input[(size_t)p * in + k];
 *           const float *orow = op->d_output + (size_t)p * out;
 *           for (int i = 0; i < out; i++) {
 *               const float oe = orow[i];
 *               if (!(fabsf(oe) < thr))
 *                   wrow[i] += oe * x;
 *           }
 *       }
 *   }
 *
 * Changes, only what pet/Pluto needs:
 *   - pointers -> 2-D arrays: wrow[i] -> d_weights[k][i], x -> input[p][k],
 *     oe = orow[i] -> d_output[p][i] (the scalars x and oe folded into the
 *     statement: written in the loop they would be extra statements);
 *   - the threshold `if` is dropped (decision 2026-11-06: the plain sum, every
 *     gradient added). vggnet skips |oe| < 1e-9/B, so with real data tiny
 *     terms differ; with the integer test data the result is the same;
 *   - left out: the OpenMP pragma, and the d_bias loop before it (a separate
 *     sum over the batch).
 *   - d_weights starts at 0 outside the SCoP (vggnet zeroes the gradients
 *     before the backward pass).
 *
 * Usage:
 *   gcc -E -P pluto_fc_dweights_input.c -o input.c
 *   ~/pluto/polycc input.c --pet --noparallel --notile --nounrolljam --debug -o out.c > out.log 2>&1
 * input.c and out.c are complete programs: "checksum X reference Y", X == Y.
 */
#ifndef B
#define B 32     /* batchsize */
#endif
#ifndef IN
#define IN 4096  /* in_units  = C2_CHANNELS * POOLING2_L * POOLING2_L */
#endif
#ifndef OUT
#define OUT 512  /* out_units = FC1_LAYER */
#endif
float input[B][IN];       /* op->input     [batch][in]  */
float d_output[B][OUT];   /* op->d_output  [batch][out] */
float d_weights[IN][OUT]; /* op->d_weights [in][out]    */

void fc_dweights_kernel(void)
{
  int k, p, i;
#pragma scop
  for (k = 0; k < IN; k++)
    for (p = 0; p < B; p++)
      for (i = 0; i < OUT; i++)
        d_weights[k][i] += d_output[p][i] * input[p][k];
#pragma endscop
}

/* ---- Self-check (outside the SCoP, Pluto does not touch it) ---- */
int printf(const char *, ...);

/* Small integers. Sums below 32 * 6. */
static float x_val(int p, int k) { return (float)((p * 7 + k * 3) % 7 - 3); }
static float dy_val(int p, int i) { return (float)((p * 5 + i * 3) % 5 - 2); }
static double o_wgt(int k, int i) { return (double)((k * 31 + i * 7) % 13 + 1); }

int main(void)
{
  int k, p, i;
  double sum = 0.0, ref = 0.0;

  for (p = 0; p < B; p++)
    for (k = 0; k < IN; k++)
      input[p][k] = x_val(p, k);
  for (p = 0; p < B; p++)
    for (i = 0; i < OUT; i++)
      d_output[p][i] = dy_val(p, i);
  for (k = 0; k < IN; k++)
    for (i = 0; i < OUT; i++)
      d_weights[k][i] = 0.0f;

  fc_dweights_kernel();

  for (k = 0; k < IN; k++)
    for (i = 0; i < OUT; i++) {
      double acc = 0.0;
      for (p = 0; p < B; p++)
        acc += (double)dy_val(p, i) * x_val(p, k);
      sum += (double)d_weights[k][i] * o_wgt(k, i);
      ref += acc * o_wgt(k, i);
    }
  printf("checksum %.1f reference %.1f\n", sum, ref);
  return 0;
}
