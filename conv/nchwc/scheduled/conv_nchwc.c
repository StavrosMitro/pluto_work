/* NCHWc scalar input without manual register blocking.
 * C/K/P/Q/B define the layer and channel layout only.
 * Run with Pluto's scheduler, without --identity.
 * Self-check and data initialization inherited from conv_nchwc_rb.c.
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

/*
 * The same for the channel-block loops: with B = K (or B = C) there is one
 * block, and a loop of one iteration makes Pluto abort ("Assertion `0' failed"
 * in pluto_stmt_get_remapping), so such a loop is not written and its index is
 * 0 (PLUTO_COMMANDS.md, C8).
 */
#if KB > 1
#define FOR_KB for (kb = 0; kb < KB; kb++)
#define KBI kb
#else
#define FOR_KB
#define KBI 0
#endif
#if CB > 1
#define FOR_CB for (cb = 0; cb < CB; cb++)
#define CBI cb
#else
#define FOR_CB
#define CBI 0
#endif

float I[N][CB][P + 2][Q + 2][B];
float W[KB][CB][3][3][B][B];
float bias[KB][B];
float O[N][KB][P][Q][B];

/* No manual spatial register blocks. Pluto owns the schedule and unrolls. */
void conv_kernel(void)
{
  int n, kb, cb, oj, oi, r, s, cc, kk;
  (void)n; (void)kb; (void)cb;
  FOR_N
    FOR_KB
      for (oj = 0; oj < P; oj++)
        for (oi = 0; oi < Q; oi++) {
          for (kk = 0; kk < B; kk++)
            O[NI][KBI][oj][oi][kk] = bias[KBI][kk];
        }
#pragma scop
  FOR_N
    FOR_KB
      for (oj = 0; oj < P; oj++)
        for (oi = 0; oi < Q; oi++) {
          FOR_CB
            for (r = 0; r < 3; r++)
              for (s = 0; s < 3; s++)
                for (cc = 0; cc < B; cc++)
                  for (kk = 0; kk < B; kk++)
                    O[NI][KBI][oj][oi][kk] +=
                      W[KBI][CBI][r][s][cc][kk] * I[NI][CBI][oj+r][oi+s][cc];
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
  int n, kb, cb, cc, kk, y, x, r, s, ci, ko;
  double sum = 0.0;

  /* Pack: extra channels (ci >= C, ko >= K) and the border stay 0. */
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
  for (kb = 0; kb < KB; kb++)
    for (kk = 0; kk < B; kk++) {
      ko = kb * B + kk;
      bias[kb][kk] = (ko < K) ? b_val(ko) : 0.0f;
    }
  /* The bias is set by the SCoP itself. An unrelated value here, so a
   * position that is never written shows up. */
  for (n = 0; n < N; n++)
    for (kb = 0; kb < KB; kb++)
      for (y = 0; y < P; y++)
        for (x = 0; x < Q; x++)
          for (kk = 0; kk < B; kk++)
            O[n][kb][y][x][kk] = 12345.0f;

  conv_kernel();

  /* Unpack: only the real output channels. */
  for (n = 0; n < N; n++)
    for (ko = 0; ko < K; ko++)
      for (y = 0; y < P; y++)
        for (x = 0; x < Q; x++)
          sum += (double)O[n][ko / B][y][x][ko % B] * o_wgt(n, ko, y, x);
  printf("checksum %.1f\n", sum);
  return 0;
}
