/*
 * Pluto input: forward of the MiniVGGNet fc1 layer, "full" variant of the
 * vggnet Makefile (-DC1_CHANNELS=32 -DC2_CHANNELS=64 -DFC1_LAYER=512):
 *   in_units  = C2_CHANNELS * 8 * 8 = 4096, out_units = 512, batch = 32.
 *
 * Copied from ~/vggnet/kernel (unmodified copies in vggnet_src/):
 *   matrix.c, matrix_multiply_eps():  c[M][K] += a[M][N] * b[N][K]
 *     M = batchsize, N = in_units, K = out_units (the names of matrix.c)
 *   fc_layer.c, fc_op_forward_range(): output = t_output + bias, after the GEMM
 *
 * Changes, only what pet/Pluto needs (original lines in the comments):
 *   - pointers -> 2-D arrays: a_row[j] -> a[i][j], c_row[p] -> c[i][p],
 *     b_ptr[p] (b_ptr += K per j) -> b[j][p];
 *   - `float apart = a_row[j];` folded into the statement (a scalar written in
 *     the loop would be a second statement and a false dependence);
 *   - left out: the OpenMP pragma (ignored without -fopenmp) and the split of
 *     fc_op_forward into 8 column blocks with a copy of W into t_weights. That
 *     split is a blocking of the output columns: here Pluto decides the loops.
 *   - the bias initialises c before the SCoP (decision 2026-11-05: in RVV the
 *     sums start at the bias with vmv/vfmv). vggnet instead zeroes t_output and
 *     adds the bias after the GEMM: the same with the integer test data, a
 *     different rounding order with real data.
 *
 * Usage:
 *   gcc -E -P pluto_fc_forward_input.c -o input.c
 *   ~/pluto/polycc input.c --pet --noparallel --notile --nounrolljam --debug -o out.c > out.log 2>&1
 * input.c and out.c are complete programs: "checksum X reference Y", X == Y.
 */
#ifndef M
#define M 32   /* batchsize */
#endif
#ifndef N
#define N 4096 /* in_units  = C2_CHANNELS * POOLING2_L * POOLING2_L */
#endif
#ifndef K
#define K 512  /* out_units = FC1_LAYER */
#endif

float a[M][N];    /* op->input   [batch][in]  */
float b[N][K];    /* op->weights [in][out]    */
float c[M][K];    /* op->output  [batch][out], starts at the bias */
float bias[K];

void fc_forward_kernel(void)
{
  int i, j, p;
#pragma scop
  /* matrix.c, matrix_multiply_eps():
   *   for (int i = 0; i < M; i++) {
   *     const float *a_row = a + (size_t)i * N;
   *     float *c_row = c + (size_t)i * K;
   *     const float *b_ptr = b;
   *     for (int j = 0; j < N; j++) {
   *       float apart = a_row[j];
   *       for (int p = 0; p < K; p++)
   *         c_row[p] += b_ptr[p] * apart;
   *       b_ptr += K;
   *     }
   *   }
   */
  for (i = 0; i < M; i++)
    for (j = 0; j < N; j++)
      for (p = 0; p < K; p++)
        c[i][p] += b[j][p] * a[i][j];
#pragma endscop
}

/* ---- Self-check (outside the SCoP, Pluto does not touch it) ---- */
int printf(const char *, ...);

/* Small integers: every sum is below 4096 * 6 + 1, exact in fp32. */
static float a_val(int i, int j) { return (float)((i * 7 + j * 3) % 7 - 3); }
static float b_val(int j, int p) { return (float)((j * 5 + p * 3) % 5 - 2); }
static float bias_val(int p) { return (float)(p % 3 - 1); }
static double o_wgt(int i, int p) { return (double)((i * 31 + p * 7) % 13 + 1); }

int main(void)
{
  int i, j, p;
  double sum = 0.0, ref = 0.0;


  for (i = 0; i < M; i++)
    for (j = 0; j < N; j++)
      a[i][j] = a_val(i, j);
  for (j = 0; j < N; j++)
    for (p = 0; p < K; p++)
      b[j][p] = b_val(j, p);
  for (p = 0; p < K; p++)
    bias[p] = bias_val(p);
  /* The sums start at the bias (in RVV: vmv/vfmv into the accumulators). */
  for (i = 0; i < M; i++)
    for (p = 0; p < K; p++)
      c[i][p] = bias[p];

  fc_forward_kernel();

  for (i = 0; i < M; i++)
    for (p = 0; p < K; p++) {
      double acc = bias_val(p);
      for (j = 0; j < N; j++)
        acc += (double)a_val(i, j) * b_val(j, p);
      sum += (double)c[i][p] * o_wgt(i, p);
      ref += acc * o_wgt(i, p);
    }
  printf("checksum %.1f reference %.1f\n", sum, ref);
  return 0;
}
