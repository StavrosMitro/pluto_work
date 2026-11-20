/*
 * Scalar input for PET/Pluto: 3x3 convolution, stride 1, pad 1, blocked
 * layout NCHWc, with the register-blocked loop nest of Georganas et al. (the
 * user's reference algorithm). This is the input of the NCHWc plan
 * (PLAN.md): Pluto is run on it with --identity --notile, so it keeps this
 * loop nest as written (PLUTO_COMMANDS.md, C6, C7).
 *
 *   CB = C/B, KB = K/B        channels in blocks of B (B = the vector length)
 *   I[N][CB][P+2][Q+2][B]     pre-padded input
 *   W[KB][CB][3][3][B][B]     the last two indices: input c, output k
 *   bias[KB][B]
 *   O[N][KB][P][Q][B]
 *
 * Two statements, as in the stream and classic inputs, the bias inside the
 * SCoP:
 *   S1: O[kb][oj][oi][kk]  = bias[kb][kk]              (its own nest first)
 *   S2: O[kb][oj][oi][kk] += W[kb][cb][r][s][cc][kk] * I[cb][oj+r][oi+s][cc]
 *
 * S2 loops: kb, cb, ojb, oib, r, s, cc, p, q, kk with oj = ojb*RBP + p,
 * oi = oib*RBQ + q. RBP x RBQ is the register block of output pixels, chosen
 * per LMUL (its sums stay in vector registers); kk is written innermost, which
 * is how the vector loop is written in scalar code (the paper lists it before
 * c, p, q). The bias has its own nest because cb is outside the pixel blocks.
 * RBP must divide P and RBQ must divide Q.
 *
 * Usage:
 *   gcc -E -P -DN=1 -DC=32 -DK=32 -DP=32 -DQ=32 -DB=16 -DRBP=2 -DRBQ=8 \
 *       conv_nchwc_rb.c -o input.c
 *   polycc input.c --pet --noparallel --identity --notile --nounrolljam ...
 *
 * input.c, and every Pluto output from it, is a complete program printing a
 * checksum: -6895.0 for conv1_2 (C = K = 32, P = Q = 32), -1477.0 for conv2_2
 * (C = K = 64, P = Q = 16), whatever B, RBP, RBQ.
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

#ifndef RBP
#define RBP 4
#endif
#ifndef RBQ
#define RBQ 4
#endif

void conv_kernel(void)
{
  int n, kb, cb, ojb, oib, oj, oi, r, s, cc, p, q, kk;
  (void)n;
  (void)kb;
  (void)cb;
#pragma scop
  FOR_N
    FOR_KB
      for (oj = 0; oj < P; oj++)
        for (oi = 0; oi < Q; oi++)
          for (kk = 0; kk < B; kk++)
            O[NI][KBI][oj][oi][kk] = bias[KBI][kk];
  FOR_N
    FOR_KB
      FOR_CB
        for (ojb = 0; ojb < P / RBP; ojb++)
          for (oib = 0; oib < Q / RBQ; oib++)
            for (r = 0; r < 3; r++)
              for (s = 0; s < 3; s++)
                for (cc = 0; cc < B; cc++)
                  for (p = 0; p < RBP; p++)
                    for (q = 0; q < RBQ; q++)
                      for (kk = 0; kk < B; kk++)
                        O[NI][KBI][ojb * RBP + p][oib * RBQ + q][kk] +=
                            W[KBI][CBI][r][s][cc][kk] * I[NI][CBI][ojb * RBP + p + r][oib * RBQ + q + s][cc];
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
