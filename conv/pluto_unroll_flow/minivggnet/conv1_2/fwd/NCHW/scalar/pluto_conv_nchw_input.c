/*
 * Scalar είσοδος για PET/Pluto: 3x3 convolution, stride 1, padding 1, layout NCHW.
 *
 *   I[N][C][P+2][Q+2]   pre-padded input (το περίγραμμα είναι 0)
 *   W[K][C][3][3]
 *   O[N][K][P][Q]       πρέπει να περιέχει ήδη το bias όταν ξεκινά το SCoP
 *
 * Δείκτες: n batch, k output channel, c input channel, (oj,oi) output pixel,
 * (r,s) θέση του φίλτρου. Η σειρά του αθροίσματος είναι c -> r -> s σε ΟΛΑ τα
 * FLOW (για r -> s -> c δες το pluto_conv_nchw_rsc_input.c).
 *
 *   FLOW 0: n,k,c,oj,oi,r,s   αρχική naive σειρά
 *   FLOW 1: n,k,oj,oi,c,r,s   όλο το άθροισμα ενός output μαζί
 *   FLOW 2: n,k,c,r,s,oj,oi   ένα βάρος σε πολλά output pixels
 *   FLOW 3: n,c,oj,oi,r,s,k   ένα input tap σε πολλά output channels
 *
 * Χρήση:
 *   gcc -E -P -DN=1 -DC=32 -DK=32 -DP=32 -DQ=32 -DFLOW=1 \
 *       pluto_conv_nchw_input.c -o input.c
 *   polycc input.c --pet ...
 *
 * Το input.c, και κάθε έξοδος του Pluto από αυτό, είναι πλήρες πρόγραμμα:
 *   gcc input.c -o chk && ./chk
 * τυπώνει ένα checksum. Πρέπει να είναι ίδιο για κάθε FLOW, layout και schedule
 * με το ίδιο N,C,K,P,Q (οι τιμές είναι μικροί ακέραιοι, άρα το άθροισμα είναι
 * ακριβές με οποιαδήποτε σειρά).
 */
#ifndef N
#define N 1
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
#ifndef FLOW
#define FLOW 0
#endif

/*
 * Ο βρόχος του batch γράφεται μόνο όταν N > 1. Με N = 1 θα ήταν βρόχος μίας
 * επανάληψης: το pet τον απλοποιεί σε σταθερά και τότε το Pluto καταρρέει
 * ("Can't associate domain iterator ... with time iterators") μόλις τρέξει
 * unroll-jam, intra-tile optimization ή prevector.
 */
#if N > 1
#define FOR_N for (n = 0; n < N; n++)
#define NI n
#else
#define FOR_N
#define NI 0
#endif

float I[N][C][P + 2][Q + 2];
float W[K][C][3][3];
float O[N][K][P][Q];

void conv_kernel(void)
{
  int n, k, c, oj, oi, r, s;
  (void)n;
#pragma scop
#if FLOW == 0
  FOR_N
    for (k = 0; k < K; k++)
      for (c = 0; c < C; c++)
        for (oj = 0; oj < P; oj++)
          for (oi = 0; oi < Q; oi++)
            for (r = 0; r < 3; r++)
              for (s = 0; s < 3; s++)
                O[NI][k][oj][oi] += I[NI][c][oj + r][oi + s] * W[k][c][r][s];
#elif FLOW == 1
  FOR_N
    for (k = 0; k < K; k++)
      for (oj = 0; oj < P; oj++)
        for (oi = 0; oi < Q; oi++)
          for (c = 0; c < C; c++)
            for (r = 0; r < 3; r++)
              for (s = 0; s < 3; s++)
                O[NI][k][oj][oi] += I[NI][c][oj + r][oi + s] * W[k][c][r][s];
#elif FLOW == 2
  FOR_N
    for (k = 0; k < K; k++)
      for (c = 0; c < C; c++)
        for (r = 0; r < 3; r++)
          for (s = 0; s < 3; s++)
            for (oj = 0; oj < P; oj++)
              for (oi = 0; oi < Q; oi++)
                O[NI][k][oj][oi] += I[NI][c][oj + r][oi + s] * W[k][c][r][s];
#elif FLOW == 3
  FOR_N
    for (c = 0; c < C; c++)
      for (oj = 0; oj < P; oj++)
        for (oi = 0; oi < Q; oi++)
          for (r = 0; r < 3; r++)
            for (s = 0; s < 3; s++)
              for (k = 0; k < K; k++)
                O[NI][k][oj][oi] += I[NI][c][oj + r][oi + s] * W[k][c][r][s];
#else
#error "FLOW πρέπει να είναι 0, 1, 2 ή 3"
#endif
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

  for (n = 0; n < N; n++)
    for (c = 0; c < C; c++)
      for (y = 0; y < P + 2; y++)
        for (x = 0; x < Q + 2; x++)
          I[n][c][y][x] = (y >= 1 && y <= P && x >= 1 && x <= Q)
                              ? in_val(n, c, y - 1, x - 1)
                              : 0.0f;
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

  conv_kernel();

  for (n = 0; n < N; n++)
    for (k = 0; k < K; k++)
      for (y = 0; y < P; y++)
        for (x = 0; x < Q; x++)
          sum += (double)O[n][k][y][x] * o_wgt(n, k, y, x);
  printf("checksum %.1f\n", sum);
  return 0;
}
