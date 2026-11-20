/*
 * Scalar είσοδος για PET/Pluto: 3x3 convolution, stride 1, padding 1,
 * blocked layout NCHWc (τα κανάλια σε blocks των B, με το κανάλι τελευταίο
 * στη μνήμη).
 *
 *   CB = ceil(C/B), KB = ceil(K/B)
 *   I[N][CB][P+2][Q+2][B]      pre-padded input
 *   W[KB][CB][3][3][B][B]      οι δύο τελευταίοι δείκτες: input cc, output kk
 *   O[N][KB][P][Q][B]          με το bias ήδη μέσα
 *
 * Λογικό κανάλι: c = cb*B + cc, k = kb*B + kk. Αν το C ή το K δεν διαιρείται
 * με το B, τα επιπλέον κανάλια (input, βάρη, bias) πρέπει να είναι 0 και τα
 * επιπλέον output channels αγνοούνται στο unpack.
 *
 * Το B είναι πλήθος στοιχείων, π.χ. B = VLMAX = VLEN*LMUL/SEW. Το Pluto δεν
 * αλλάζει layout: κάθε τιμή του B είναι ξεχωριστή είσοδος.
 *
 * Σειρά αθροίσματος cb -> r -> s -> cc σε όλα τα FLOW. Το kk (συνεχόμενο στη
 * μνήμη σε O και W) είναι πάντα ο εσωτερικός βρόχος, ο υποψήφιος για vector.
 *
 *   FLOW 0: n,kb,cb,oj,oi,r,s,cc,kk   naive blocked
 *   FLOW 1: n,kb,oj,oi,cb,r,s,cc,kk   όλο το άθροισμα ενός output block μαζί
 *   FLOW 2: n,kb,cb,r,s,cc,oj,oi,kk   ένα διάνυσμα βαρών σε πολλά output pixels
 *   FLOW 3: n,cb,oj,oi,r,s,cc,kb,kk   ένα input (scalar) σε πολλά output channels
 *
 * Χρήση:
 *   gcc -E -P -DN=1 -DC=32 -DK=32 -DP=32 -DQ=32 -DB=8 -DFLOW=1 \
 *       pluto_conv_nchwc_input.c -o input.c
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
#ifndef B
#define B 8
#endif
#ifndef FLOW
#define FLOW 0
#endif

#ifndef CB
#define CB ((C + B - 1) / B)
#endif
#ifndef KB
#define KB ((K + B - 1) / B)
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

float I[N][CB][P + 2][Q + 2][B];
float W[KB][CB][3][3][B][B];
float O[N][KB][P][Q][B];

void conv_kernel(void)
{
  int n, kb, cb, oj, oi, r, s, cc, kk;
  (void)n;
#pragma scop
#if FLOW == 0
  FOR_N
    for (kb = 0; kb < KB; kb++)
      for (cb = 0; cb < CB; cb++)
        for (oj = 0; oj < P; oj++)
          for (oi = 0; oi < Q; oi++)
            for (r = 0; r < 3; r++)
              for (s = 0; s < 3; s++)
                for (cc = 0; cc < B; cc++)
                  for (kk = 0; kk < B; kk++)
                    O[NI][kb][oj][oi][kk] +=
                        I[NI][cb][oj + r][oi + s][cc] * W[kb][cb][r][s][cc][kk];
#elif FLOW == 1
  FOR_N
    for (kb = 0; kb < KB; kb++)
      for (oj = 0; oj < P; oj++)
        for (oi = 0; oi < Q; oi++)
          for (cb = 0; cb < CB; cb++)
            for (r = 0; r < 3; r++)
              for (s = 0; s < 3; s++)
                for (cc = 0; cc < B; cc++)
                  for (kk = 0; kk < B; kk++)
                    O[NI][kb][oj][oi][kk] +=
                        I[NI][cb][oj + r][oi + s][cc] * W[kb][cb][r][s][cc][kk];
#elif FLOW == 2
  FOR_N
    for (kb = 0; kb < KB; kb++)
      for (cb = 0; cb < CB; cb++)
        for (r = 0; r < 3; r++)
          for (s = 0; s < 3; s++)
            for (cc = 0; cc < B; cc++)
              for (oj = 0; oj < P; oj++)
                for (oi = 0; oi < Q; oi++)
                  for (kk = 0; kk < B; kk++)
                    O[NI][kb][oj][oi][kk] +=
                        I[NI][cb][oj + r][oi + s][cc] * W[kb][cb][r][s][cc][kk];
#elif FLOW == 3
  FOR_N
    for (cb = 0; cb < CB; cb++)
      for (oj = 0; oj < P; oj++)
        for (oi = 0; oi < Q; oi++)
          for (r = 0; r < 3; r++)
            for (s = 0; s < 3; s++)
              for (cc = 0; cc < B; cc++)
                for (kb = 0; kb < KB; kb++)
                  for (kk = 0; kk < B; kk++)
                    O[NI][kb][oj][oi][kk] +=
                        I[NI][cb][oj + r][oi + s][cc] * W[kb][cb][r][s][cc][kk];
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
  int n, kb, cb, cc, kk, y, x, r, s, ci, ko;
  double sum = 0.0;

  /* Pack: τα επιπλέον κανάλια (ci >= C, ko >= K) και το περίγραμμα μένουν 0. */
  for (n = 0; n < N; n++)
    for (cb = 0; cb < CB; cb++)
      for (y = 0; y < P + 2; y++)
        for (x = 0; x < Q + 2; x++)
          for (cc = 0; cc < B; cc++) {
            ci = cb * B + cc;
            I[n][cb][y][x][cc] =
                (ci < C && y >= 1 && y <= P && x >= 1 && x <= Q)
                    ? in_val(n, ci, y - 1, x - 1)
                    : 0.0f;
          }
  for (kb = 0; kb < KB; kb++)
    for (cb = 0; cb < CB; cb++)
      for (r = 0; r < 3; r++)
        for (s = 0; s < 3; s++)
          for (cc = 0; cc < B; cc++)
            for (kk = 0; kk < B; kk++) {
              ci = cb * B + cc;
              ko = kb * B + kk;
              W[kb][cb][r][s][cc][kk] =
                  (ci < C && ko < K) ? w_val(ko, ci, r, s) : 0.0f;
            }
  for (n = 0; n < N; n++)
    for (kb = 0; kb < KB; kb++)
      for (y = 0; y < P; y++)
        for (x = 0; x < Q; x++)
          for (kk = 0; kk < B; kk++) {
            ko = kb * B + kk;
            O[n][kb][y][x][kk] = (ko < K) ? b_val(ko) : 0.0f;
          }

  conv_kernel();

  /* Unpack: μόνο τα πραγματικά output channels. */
  for (n = 0; n < N; n++)
    for (ko = 0; ko < K; ko++)
      for (y = 0; y < P; y++)
        for (x = 0; x < Q; x++)
          sum += (double)O[n][ko / B][y][x][ko % B] * o_wgt(n, ko, y, x);
  printf("checksum %.1f\n", sum);
  return 0;
}
