/*
 * Ενιαίο αρχείο για PET/Pluto: training forward ενός block του MiniVGGNet
 *
 *   conv 3x3 -> ReLU -> BatchNorm (training) -> MaxPool 2x2/2 -> Dropout
 *
 * Η σειρά είναι αυτή του ~/vggnet/main.c (conv2 -> relu2 -> bn2 -> pool1 -> dropout).
 * Κάθε layer είναι το δικό του loop nest, όπως στο δίκτυο. Αν θα συγχωνευτούν
 * το αποφασίζει το Pluto (--maxfuse / --smartfuse / --nofuse).
 *
 * Από πού είναι κάθε κομμάτι (τα αρχικά, αμετάβλητα, στο vggnet_src/):
 *   conv     pluto_conv_nchw_input.c   ίδιο statement, ίδια FLOW, bias μέσα στο O
 *   ReLU     activation_layer.c        relu_op_forward_single
 *   BN       batchnorm_layer.c         batch_norm_op_forward, κλάδος is_training
 *   MaxPool  maxpooling_layer.c        mp_op_forward_single
 *   Dropout  dropout_layer.c           dropout_forward, κλάδος prob > 0
 *
 * Οι πράξεις είναι οι ίδιες και με την ίδια σειρά. Άλλαξαν μόνο όσα δεν δέχεται το pet/Pluto:
 *   - ένα function με ένα SCoP· όρια = σταθερές (#define) αντί για op->...
 *   - πίνακες [n][c][y][x] αντί για pointer + offset++. Ο βρόχος i < spatial_size
 *     γίνεται y < P, x < Q (ίδια σειρά: i = y*Q + x)
 *   - scalars που περνάνε από επανάληψη σε επανάληψη: pixel -> pool_out[..],
 *     diff -> (x - avg) γραμμένο δύο φορές, inv_std -> bn_inv_std[c] (μία φορά ανά
 *     κανάλι· το BN το ξαναϋπολογίζει για κάθε n με ίδια τιμή), o_x/o_y -> δείκτες
 *     βρόχων με j = o_y*STRIDE, i = o_x*STRIDE
 *   - if/else του ReLU -> ternary (το Pluto δεν δέχεται if που εξαρτάται από δεδομένα)
 *   - memset -> βρόχος
 *   - rand() του dropout: δεν μπαίνει σε SCoP. Η μάσκα φτιάχνεται στο main με την ίδια
 *     ακολουθία rand() που κάνει το dropout_forward· στο SCoP μένει x *= scale / x = 0
 *   - factor, bessel: υπολογίζονται στο main όπως στο batch_norm_op_forward
 *
 * Χρήση (N > 1· με N = 1 ο βρόχος του batch έχει μία επανάληψη και το Pluto καταρρέει):
 *   conv1_2: gcc -E -P -DN=32 -DC=32 -DK=32 -DP=32 -DQ=32 pluto_fused_input.c -o input.c
 *   conv2_2: gcc -E -P -DN=32 -DC=64 -DK=64 -DP=16 -DQ=16 pluto_fused_input.c -o input.c
 *   ~/pluto/polycc input.c --pet --noparallel --nounrolljam --maxfuse -o out.c
 *   gcc -O2 out.c -o out -lm && ./out
 * Το input.c και κάθε έξοδος του Pluto πρέπει να τυπώνουν ίδια checksums (το Pluto
 * κρατά τη σειρά κάθε αθροίσματος, άρα τα αποτελέσματα βγαίνουν bit-identical).
 */
#ifndef N
#define N 32
#endif
#ifndef C
#define C 32
#endif
#ifndef K
#define K 32
#endif
#ifndef P
#define P 32
#endif
#ifndef Q
#define Q 32
#endif
/* Σειρά βρόχων του conv. 0-3 όπως στο pluto_conv_nchw_input.c.
 * 4 = η σειρά που βγάζει το Pluto για το conv μόνο του (nchw/step1_sched: k, oj, c, r, s, oi,
 *     με το oi εσωτερικό και vector pragma). Μέσα στο fused SCoP το Pluto δεν κάνει αυτή την
 *     αλλαγή μόνο του (χωρίς tiling, το intra-tile optimize δεν τρέχει), γι' αυτό τη δίνουμε εμείς. */
#ifndef FLOW
#define FLOW 4
#endif
#if N < 2
#error "N πρέπει να είναι > 1"
#endif

/* batchnorm_layer.h */
#define EPSILON 0.00001
#define BN_MOMENTUM 0.1f

/* maxpooling_layer.c */
#define MAX(a,b) (((a) > (b)) ? (a) : (b))
#define MIN(a,b) (((a) < (b)) ? (a) : (b))
#define POOL_SIZE 2
#define STRIDE 2
#define POOL_OH ((P - STRIDE) / STRIDE + 1)   /* πλήθος j στο for (j = 0; j < in_h-strides+1; j += strides) */
#define POOL_OW ((Q - STRIDE) / STRIDE + 1)
#if P % 2 || Q % 2
#error "το pool είναι γραμμένο για 2x2/2: P και Q πρέπει να είναι άρτια"
#endif

/* alexnet.h: DROPOUT1 (μετά το pool1) */
#define DROP_PROB 0.25f

float sqrtf(float);

/* conv (pluto_conv_nchw_input.c) */
float I[N][C][P + 2][Q + 2];
float W[K][C][3][3];
float O[N][K][P][Q];               /* έξοδος conv· περιέχει ήδη το bias */

/* ReLU */
float relu_out[N][K][P][Q];

/* BN */
float bn_gamma[K], bn_beta[K];
float bn_avg[K], bn_var[K], bn_inv_std[K];
float bn_running_mean[K], bn_running_var[K];
float bn_x_norm[N][K][P][Q];
float bn_out[N][K][P][Q];
float bn_factor, bn_bessel;

/* MaxPool + Dropout (in-place στην έξοδο του pool, όπως στο δίκτυο) */
float pool_out[N][K][POOL_OH][POOL_OW];
float do_mask[N][K][POOL_OH][POOL_OW];
float do_scale;

void fused_forward(void)
{
  int n, k, c, oj, oi, r, s, y, x, o_y, o_x;
#pragma scop
  /* ================= conv (pluto_conv_nchw_input.c) ================= */
#if FLOW == 0
  for (n = 0; n < N; n++)
    for (k = 0; k < K; k++)
      for (c = 0; c < C; c++)
        for (oj = 0; oj < P; oj++)
          for (oi = 0; oi < Q; oi++)
            for (r = 0; r < 3; r++)
              for (s = 0; s < 3; s++)
                O[n][k][oj][oi] += I[n][c][oj + r][oi + s] * W[k][c][r][s];
#elif FLOW == 1
  for (n = 0; n < N; n++)
    for (k = 0; k < K; k++)
      for (oj = 0; oj < P; oj++)
        for (oi = 0; oi < Q; oi++)
          for (c = 0; c < C; c++)
            for (r = 0; r < 3; r++)
              for (s = 0; s < 3; s++)
                O[n][k][oj][oi] += I[n][c][oj + r][oi + s] * W[k][c][r][s];
#elif FLOW == 2
  for (n = 0; n < N; n++)
    for (k = 0; k < K; k++)
      for (c = 0; c < C; c++)
        for (r = 0; r < 3; r++)
          for (s = 0; s < 3; s++)
            for (oj = 0; oj < P; oj++)
              for (oi = 0; oi < Q; oi++)
                O[n][k][oj][oi] += I[n][c][oj + r][oi + s] * W[k][c][r][s];
#elif FLOW == 3
  for (n = 0; n < N; n++)
    for (c = 0; c < C; c++)
      for (oj = 0; oj < P; oj++)
        for (oi = 0; oi < Q; oi++)
          for (r = 0; r < 3; r++)
            for (s = 0; s < 3; s++)
              for (k = 0; k < K; k++)
                O[n][k][oj][oi] += I[n][c][oj + r][oi + s] * W[k][c][r][s];
#elif FLOW == 4
  for (n = 0; n < N; n++)
    for (k = 0; k < K; k++)
      for (oj = 0; oj < P; oj++)
        for (c = 0; c < C; c++)
          for (r = 0; r < 3; r++)
            for (s = 0; s < 3; s++)
              for (oi = 0; oi < Q; oi++)
                O[n][k][oj][oi] += I[n][c][oj + r][oi + s] * W[k][c][r][s];
#else
#error "FLOW πρέπει να είναι 0, 1, 2, 3 ή 4"
#endif

  /* ================= ReLU (relu_op_forward_single) ================= */
  /* if (input[i] > 0) output[i] = input[i]; else output[i] = 0; */
  for (n = 0; n < N; n++)
    for (k = 0; k < K; k++)
      for (y = 0; y < P; y++)
        for (x = 0; x < Q; x++)
          relu_out[n][k][y][x] = (O[n][k][y][x] > 0) ? O[n][k][y][x] : 0;

  /* ================= BN training (batch_norm_op_forward) ================= */
  /* memset(op->avg, 0, ...); memset(op->var, 0, ...); */
  for (k = 0; k < K; k++) {
    bn_avg[k] = 0.0f;
    bn_var[k] = 0.0f;
  }

  /* op->avg[c] += input[offset++]; */
  for (n = 0; n < N; n++)
    for (k = 0; k < K; k++)
      for (y = 0; y < P; y++)
        for (x = 0; x < Q; x++)
          bn_avg[k] += relu_out[n][k][y][x];
  for (k = 0; k < K; k++)
    bn_avg[k] *= bn_factor;

  /* diff = input[offset++] - op->avg[c]; op->var[c] += diff * diff; */
  for (n = 0; n < N; n++)
    for (k = 0; k < K; k++)
      for (y = 0; y < P; y++)
        for (x = 0; x < Q; x++)
          bn_var[k] += (relu_out[n][k][y][x] - bn_avg[k]) * (relu_out[n][k][y][x] - bn_avg[k]);
  for (k = 0; k < K; k++)
    bn_var[k] *= bn_factor;

  /* running stats (EMA) */
  for (k = 0; k < K; k++) {
    bn_running_mean[k] = (1.0f - BN_MOMENTUM) * bn_running_mean[k] + BN_MOMENTUM * bn_avg[k];
    bn_running_var[k] = (1.0f - BN_MOMENTUM) * bn_running_var[k] + BN_MOMENTUM * (bn_var[k] * bn_bessel);
  }

  /* inv_std = 1.0f / sqrtf(op->var[cc] + EPSILON); */
  for (k = 0; k < K; k++)
    bn_inv_std[k] = 1.0f / sqrtf(bn_var[k] + EPSILON);

  /* op->x_norm[offset] = (input[offset] - op->avg[cc]) * inv_std;
     output[offset] = op->gamma[cc] * op->x_norm[offset] + op->beta[cc]; */
  for (n = 0; n < N; n++)
    for (k = 0; k < K; k++)
      for (y = 0; y < P; y++)
        for (x = 0; x < Q; x++) {
          bn_x_norm[n][k][y][x] = (relu_out[n][k][y][x] - bn_avg[k]) * bn_inv_std[k];
          bn_out[n][k][y][x] = bn_gamma[k] * bn_x_norm[n][k][y][x] + bn_beta[k];
        }

  /* ================= MaxPool (mp_op_forward_single) ================= */
  /* pixel = input[i + j*in_w + c*iwih];
     for (fx = i; fx < MIN(i+pool_size, in_w); fx++)
       for (fy = j; fy < MIN(j+pool_size, in_h); fy++)
         pixel = MAX(pixel, input[fx + fy*in_w + c*iwih]);
     output[o_x + o_y*out_w + c*owoh] = pixel;

     Οι βρόχοι fx, fy (παράθυρο 2x2) είναι γραμμένοι με το χέρι, με την ίδια σειρά
     (fx = στήλη έξω, fy = γραμμή μέσα). Έτσι κάθε εντολή του pool έχει 4 βρόχους
     (n, k, o_y, o_x) όπως τα άλλα layers, και το Pluto δεν κόβει εκεί που θα άλλαζε
     ο αριθμός των βρόχων. Με 2x2/2 και άρτια P, Q το MIN(...) δεν κόβει ποτέ. */
  for (n = 0; n < N; n++)
    for (k = 0; k < K; k++)
      for (o_y = 0; o_y < POOL_OH; o_y++)
        for (o_x = 0; o_x < POOL_OW; o_x++) {
          pool_out[n][k][o_y][o_x] = bn_out[n][k][o_y * STRIDE][o_x * STRIDE];
          pool_out[n][k][o_y][o_x] = MAX(pool_out[n][k][o_y][o_x], bn_out[n][k][o_y * STRIDE][o_x * STRIDE]);         /* fx=0, fy=0 */
          pool_out[n][k][o_y][o_x] = MAX(pool_out[n][k][o_y][o_x], bn_out[n][k][o_y * STRIDE + 1][o_x * STRIDE]);     /* fx=0, fy=1 */
          pool_out[n][k][o_y][o_x] = MAX(pool_out[n][k][o_y][o_x], bn_out[n][k][o_y * STRIDE][o_x * STRIDE + 1]);     /* fx=1, fy=0 */
          pool_out[n][k][o_y][o_x] = MAX(pool_out[n][k][o_y][o_x], bn_out[n][k][o_y * STRIDE + 1][o_x * STRIDE + 1]); /* fx=1, fy=1 */
        }

  /* ================= Dropout (dropout_forward) ================= */
  /* if (u < keep) { mask[i] = scale; x[i] *= scale; } else { mask[i] = 0.0f; x[i] = 0.0f; }
     η μάσκα έχει ήδη φτιαχτεί στο main */
  for (n = 0; n < N; n++)
    for (k = 0; k < K; k++)
      for (o_y = 0; o_y < POOL_OH; o_y++)
        for (o_x = 0; o_x < POOL_OW; o_x++)
          pool_out[n][k][o_y][o_x] = (do_mask[n][k][o_y][o_x] != 0.0f) ? pool_out[n][k][o_y][o_x] * do_scale : 0.0f;
#pragma endscop
}

/* ---- Δεδομένα και checksums (εκτός SCoP, το Pluto δεν τα αγγίζει) ---- */
int printf(const char *, ...);
void srand(unsigned int);
int rand(void);
#define RAND_MAX_VALUE 2147483647   /* RAND_MAX σε glibc και newlib */

static float in_val(int n, int c, int y, int x)
{
  return (float)((n * 7 + c * 5 + y * 3 + x) % 7 - 3);
}
static float w_val(int k, int c, int r, int s)
{
  return (float)((k * 3 + c * 5 + r * 7 + s * 11) % 5 - 2);
}
static float b_val(int k) { return (float)(k % 3 - 1); }
static float gamma_val(int k) { return 1.0f + 0.125f * (float)(k % 5); }
static float beta_val(int k) { return 0.0625f * (float)(k % 3 - 1); }
static double wgt(long i) { return (double)(i % 13 + 1); }

static double checksum(const float *a, long len)
{
  double sum = 0.0;
  long i;
  for (i = 0; i < len; i++)
    sum += (double)a[i] * wgt(i);
  return sum;
}

int main(void)
{
  int n, k, c, y, x, r, s;
  long i;

  for (n = 0; n < N; n++)
    for (c = 0; c < C; c++)
      for (y = 0; y < P + 2; y++)
        for (x = 0; x < Q + 2; x++)
          I[n][c][y][x] = (y >= 1 && y <= P && x >= 1 && x <= Q) ? in_val(n, c, y - 1, x - 1) : 0.0f;
  for (k = 0; k < K; k++)
    for (c = 0; c < C; c++)
      for (r = 0; r < 3; r++)
        for (s = 0; s < 3; s++)
          W[k][c][r][s] = w_val(k, c, r, s);
  for (n = 0; n < N; n++)
    for (k = 0; k < K; k++)
      for (y = 0; y < P; y++)
        for (x = 0; x < Q; x++)
          O[n][k][y][x] = b_val(k);

  for (k = 0; k < K; k++) {
    bn_gamma[k] = gamma_val(k);
    bn_beta[k] = beta_val(k);
    bn_running_mean[k] = 0.0f;   /* batchnorm_reset_running_stats */
    bn_running_var[k] = 1.0f;
  }

  /* batch_norm_op_forward */
  bn_factor = 1.0f / (N * P * Q);
  {
    float Nf = (float)(N * P * Q);
    bn_bessel = (Nf > 1.0f) ? Nf / (Nf - 1.0f) : 1.0f;
  }

  /* dropout_forward: ίδια ακολουθία rand(), ίδια σειρά στοιχείων (NCHW) */
  srand(42);
  {
    float keep = 1.0f - DROP_PROB;
    float *mask = &do_mask[0][0][0][0];
    do_scale = 1.0f / keep;
    for (i = 0; i < (long)N * K * POOL_OH * POOL_OW; i++) {
      float u = (float)rand() / ((float)RAND_MAX_VALUE + 1.0f);
      mask[i] = (u < keep) ? do_scale : 0.0f;
    }
  }

  fused_forward();

  printf("checksum conv      %.17g\n", checksum(&O[0][0][0][0], (long)N * K * P * Q));
  printf("checksum relu      %.17g\n", checksum(&relu_out[0][0][0][0], (long)N * K * P * Q));
  printf("checksum bn_avg    %.17g\n", checksum(bn_avg, K));
  printf("checksum bn_var    %.17g\n", checksum(bn_var, K));
  printf("checksum bn_run_m  %.17g\n", checksum(bn_running_mean, K));
  printf("checksum bn_run_v  %.17g\n", checksum(bn_running_var, K));
  printf("checksum bn_x_norm %.17g\n", checksum(&bn_x_norm[0][0][0][0], (long)N * K * P * Q));
  printf("checksum bn_out    %.17g\n", checksum(&bn_out[0][0][0][0], (long)N * K * P * Q));
  printf("checksum pool+drop %.17g\n", checksum(&pool_out[0][0][0][0], (long)N * K * POOL_OH * POOL_OW));
  return 0;
}
