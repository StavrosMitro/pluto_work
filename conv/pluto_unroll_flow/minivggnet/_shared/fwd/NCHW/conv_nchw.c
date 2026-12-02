/*
 * Scalar είσοδος για PET/Pluto: το κλασικό 3x3 convolution, stride 1,
 * padding 1, layout NCHW, σειρά k, oj, oi, c, r, s (FLOW 1 του
 * pluto_conv_nchw_input.c), με το bias ΜΕΣΑ στο SCoP όπως στο
 * conv_nchw_stream.c. Το SCoP έχει δύο εντολές:
 *
 *   S1:  O[b][k][oj][oi]  = bias[k];
 *   S2:  O[b][k][oj][oi] += I[b][c][oj + r][oi + s] * W[k][c][r][s];
 *
 * Πίνακες:
 *   I[B][C][P+2][Q+2]   pre-padded input (το περίγραμμα είναι 0)
 *   W[K][C][3][3]
 *   bias[K]
 *   O[B][K][P][Q]       έξοδος, χωρίς σκουπίδια: δεν χρειάζεται compact
 *
 * Ο βρόχος του batch γράφεται μόνο όταν B > 1. Με B = 1 θα ήταν βρόχος μίας
 * επανάληψης και το Pluto καταρρέει ("Can't associate domain iterator ...").
 *
 * Χρήση:
 *   gcc -E -P -DB=1 -DC=32 -DK=32 -DP=32 -DQ=32 conv_nchw.c -o input.c
 *   polycc input.c --pet ...
 *
 * Το input.c, και κάθε έξοδος του Pluto από αυτό, είναι πλήρες πρόγραμμα που
 * τυπώνει ένα checksum. Είναι το ίδιο με των υπόλοιπων αρχείων εισόδου για το
 * ίδιο layer (-6895.0 για C=K=P=Q=32).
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
  int b, k, oj, oi, c, r, s;
  (void)b;
#pragma scop
  FOR_B
    for (k = 0; k < K; k++)
      for (oj = 0; oj < P; oj++)
        for (oi = 0; oi < Q; oi++) {
          O[BI][k][oj][oi] = bias[k];

          for (c = 0; c < C; c++)
            for (r = 0; r < 3; r++)
              for (s = 0; s < 3; s++)
                O[BI][k][oj][oi] += I[BI][c][oj + r][oi + s] * W[k][c][r][s];
        }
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
