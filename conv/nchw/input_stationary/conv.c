// Input reuse across output channels; scalar specification for PET/Pluto.
/* NCHW, 3x3 stride-one padded convolution.
 * Scalar IS order: c,r,s,oj,oi,k. Bias initialization is outside the SCoP.
 * RVV lowering uses proven lazy first-contribution initialization.
 * The self-check is host-only; FPGA uses the FP32 integer-reference harness.
 */
#ifndef B
#define B 1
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

#if B > 1
#define FOR_B for (b = 0; b < B; b++)
#define BI b
#else
#define FOR_B
#define BI 0
#endif

float I[B][C][P + 2][Q + 2];
float W[K][C][3][3];
float bias[K];
float O[B][K][P][Q];

void conv_nchw(void)
{
  int b,k,oj,oi,c,r,s;
  (void)b;
  FOR_B
    for(k=0;k<K;k++)
      for(oj=0;oj<P;oj++)
        for(oi=0;oi<Q;oi++) O[BI][k][oj][oi]=bias[k];
#pragma scop
  FOR_B
    for(c=0;c<C;c++)
      for(r=0;r<3;r++)
        for(s=0;s<3;s++)
          for(oj=0;oj<P;oj++)
            for(oi=0;oi<Q;oi++)
              for(k=0;k<K;k++)
                O[BI][k][oj][oi] += I[BI][c][oj+r][oi+s]*W[k][c][r][s];
#pragma endscop
}

/* ---- Αυτοέλεγχος (εκτός SCoP, το Pluto δεν τον αγγίζει) ---- */
int printf(const char *, ...);

static float in_val(int n, int c, int y, int x)
{
  return (float)((n * 7 + c * 5 + y * 3 + x) % 7 - 3);
}
static float w_val(int k, int c, int r, int s)
{
  return (float)((k * 3 + c * 5 + r * 7 + s * 11) % 5 - 2);
}
static float b_val(int k) { return (float)(k % 3 - 1); }
static double o_wgt(int n, int k, int y, int x)
{
  return (double)((n * 131 + k * 31 + y * 7 + x) % 13 + 1);
}

int main(void)
{
  int n, k, c, y, x, r, s;
  double sum = 0.0;

  for (n = 0; n < B; n++)
    for (c = 0; c < C; c++)
      for (y = 0; y < P + 2; y++)
        for (x = 0; x < Q + 2; x++)
          I[n][c][y][x] = (y >= 1 && y <= P && x >= 1 && x <= Q)
                              ? in_val(n, c, y - 1, x - 1)
                              : 0.0f;
  for (k = 0; k < K; k++) {
    bias[k] = b_val(k);
    for (c = 0; c < C; c++)
      for (r = 0; r < 3; r++)
        for (s = 0; s < 3; s++)
          W[k][c][r][s] = w_val(k, c, r, s);
  }
  /* Το bias το βάζει το ίδιο το SCoP. Εδώ μπαίνει μια άσχετη τιμή, ώστε να
   * φανεί αν κάποια θέση δεν αρχικοποιηθεί. */
  for (n = 0; n < B; n++)
    for (k = 0; k < K; k++)
      for (y = 0; y < P; y++)
        for (x = 0; x < Q; x++)
          O[n][k][y][x] = 12345.0f;

  conv_nchw();

  for (n = 0; n < B; n++)
    for (k = 0; k < K; k++)
      for (y = 0; y < P; y++)
        for (x = 0; x < Q; x++)
          sum += (double)O[n][k][y][x] * o_wgt(n, k, y, x);
  printf("checksum %.1f\n", sum);
  return 0;
}
