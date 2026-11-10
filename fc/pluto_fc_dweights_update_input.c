/*
 * Pluto input: weight gradient of fc1 fused with its momentum-SGD update, in
 * one SCoP. MiniVGGNet "full" variant: in = 4096, out = 512, B = 32.
 *
 *   S1      d_weights[in][out] += input^T[in][B] * d_output[B][out]
 *   S2..S4  the update of the fc1 weights, element by element:
 *           v = MOMENTUM*v - lr*(dW + wd*w); clip v to [-1, 1]; w += v
 *
 * Copied from ~/vggnet/kernel (unmodified copies in vggnet_src/):
 *   S1: fc_layer.c, fc_op_backward_full() -- as pluto_fc_dweights_input.c
 *       (the plain sum, without the threshold `if`, decision 2026-11-06).
 *   S2..S4: train.c, sgd_step(), called by gradient_descent() as
 *       sgd_step(net->fc1.weights, v_fc1_weights, d_fc1_weights, FC1_W, WEIGHT_DECAY, g_lr):
 *         for (int i = 0; i < n; i++) {
 *             float vi = MOMENTUM * v[i] - lr * (dw[i] + wd * w[i]);
 *             if (vi >  1.0f) vi =  1.0f;
 *             if (vi < -1.0f) vi = -1.0f;
 *             v[i]  = vi;
 *             w[i] += vi;
 *         }
 *
 * Why the fusion is legal: fc_op_backward_full computes d_input first (it reads
 * the weights), then d_weights. After that nothing reads the fc1 weights in this
 * step, so they can be updated right after their gradient instead of in
 * gradient_descent() at the end of the backward pass.
 *
 * Changes, only what pet/Pluto needs:
 *   - n = in*out flat -> two loops [k][i] over the same row-major arrays;
 *   - the scalar vi -> v[k][i] itself: S2 writes the unclipped value, S3 clips
 *     it, S4 adds it to w. v[i] is read only before it is written, so this is
 *     the same computation, operation for operation;
 *   - the two `if` -> one conditional expression (same result);
 *   - wd = WEIGHT_DECAY and MOMENTUM as in train.c; lr = g_lr, a scalar that
 *     the SCoP only reads.
 *   - d_weights starts at 0 outside the SCoP (vggnet zeroes the gradients
 *     every step); the bias update (sgd_step on fc1.bias) is left out.
 *
 * Usage:
 *   gcc -E -P pluto_fc_dweights_update_input.c -o input.c
 *   ~/pluto/polycc input.c --pet --noparallel --notile --nounrolljam [--maxfuse] --debug -o out.c > out.log 2>&1
 * input.c and out.c are complete programs: "checksum dW X v X w X reference ...", equal.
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
#define MOMENTUM 0.9f
#define WEIGHT_DECAY 5e-4f

float input[B][IN];       /* op->input      [batch][in]  */
float d_output[B][OUT];   /* op->d_output   [batch][out] */
float d_weights[IN][OUT]; /* op->d_weights  [in][out]    */
float w[IN][OUT];         /* net->fc1.weights            */
float v[IN][OUT];         /* v_fc1_weights (momentum)    */
float g_lr;               /* learning rate of this step  */

void fc_dweights_update_kernel(void)
{
  int k, p, i;
#pragma scop
  for (k = 0; k < IN; k++)
    for (p = 0; p < B; p++)
      for (i = 0; i < OUT; i++)
        d_weights[k][i] += d_output[p][i] * input[p][k];
  for (k = 0; k < IN; k++)
    for (i = 0; i < OUT; i++) {
      v[k][i] = MOMENTUM * v[k][i] - g_lr * (d_weights[k][i] + WEIGHT_DECAY * w[k][i]);
      v[k][i] = (v[k][i] > 1.0f) ? 1.0f : ((v[k][i] < -1.0f) ? -1.0f : v[k][i]);
      w[k][i] += v[k][i];
    }
#pragma endscop
}

/* ---- Self-check (outside the SCoP, Pluto does not touch it) ---- */
int printf(const char *, ...);

static float x_val(int p, int k) { return (float)((p * 7 + k * 3) % 7 - 3); }
static float dy_val(int p, int i) { return (float)((p * 5 + i * 3) % 5 - 2); }
static float w_val(int k, int i) { return (float)((k * 3 + i * 5) % 9 - 4) * 0.125f; }
static float v_val(int k, int i) { return (float)((k * 5 + i * 7) % 11 - 5) * 0.0625f; }

static float w_ref[IN][OUT], v_ref[IN][OUT];

int main(void)
{
  int k, p, i;
  double sdw = 0.0, sv = 0.0, sw = 0.0, rdw = 0.0, rv = 0.0, rw = 0.0;

  g_lr = 0.01f; /* LEARNING_RATE, training from scratch */
  for (p = 0; p < B; p++)
    for (k = 0; k < IN; k++)
      input[p][k] = x_val(p, k);
  for (p = 0; p < B; p++)
    for (i = 0; i < OUT; i++)
      d_output[p][i] = dy_val(p, i);
  for (k = 0; k < IN; k++)
    for (i = 0; i < OUT; i++) {
      d_weights[k][i] = 0.0f;
      w[k][i] = w_ref[k][i] = w_val(k, i);
      v[k][i] = v_ref[k][i] = v_val(k, i);
    }

  fc_dweights_update_kernel();

  /* Reference: the integer gradient (exact), then sgd_step as in train.c. */
  for (k = 0; k < IN; k++)
    for (i = 0; i < OUT; i++) {
      float dw = 0.0f, vi;
      for (p = 0; p < B; p++)
        dw += dy_val(p, i) * x_val(p, k);
      vi = MOMENTUM * v_ref[k][i] - g_lr * (dw + WEIGHT_DECAY * w_ref[k][i]);
      if (vi >  1.0f) vi =  1.0f;
      if (vi < -1.0f) vi = -1.0f;
      v_ref[k][i] = vi;
      w_ref[k][i] += vi;
      sdw += d_weights[k][i] * (double)((k + i) % 7 + 1);
      sv += v[k][i] * (double)((k + 2 * i) % 7 + 1);
      sw += w[k][i] * (double)((2 * k + i) % 7 + 1);
      rdw += dw * (double)((k + i) % 7 + 1);
      rv += v_ref[k][i] * (double)((k + 2 * i) % 7 + 1);
      rw += w_ref[k][i] * (double)((2 * k + i) % 7 + 1);
    }
  printf("checksum dW %.6f v %.6f w %.6f reference dW %.6f v %.6f w %.6f\n", sdw, sv, sw, rdw, rv, rw);
  return 0;
}
