/*
 * Scalar είσοδος για PET/Pluto: 3x3 convolution, stride 1, padding 1, layout NCHW
 * με τις δύο χωρικές διαστάσεις ΕΝΩΜΕΝΕΣ σε έναν δείκτη t (το coalescing γίνεται
 * εδώ, με το χέρι, γιατί το Pluto δεν ενώνει βρόχους).
 *
 * Προεπιλογή: physical stream (COMPACT=0). Το t τρέχει πάνω στο PADDED πλάτος:
 *   t = oj*(Q+2) + oi
 *   I[N][C][(P+2)*(Q+2) + 2]   pre-padded input, κάθε κανάλι flattened
 *   O[N][K][P*(Q+2)]           έξοδος στο padded πλάτος
 *   O[n][k][t] += I[n][c][t + r*(Q+2) + s] * W[k][c][r][s]
 * Οι θέσεις με t % (Q+2) >= Q είναι "σκουπίδια" (2 ανά γραμμή): υπολογίζονται
 * αλλά δεν ανήκουν στο αποτέλεσμα. Στο RVV kernel πετιούνται με mask/vcompress.
 * Το +2 στο I υπάρχει επειδή τα σκουπίδια της τελευταίας γραμμής διαβάζουν 2
 * στοιχεία μετά το τέλος του καναλιού.
 *
 * COMPACT=1 (πειραματικό): το t τρέχει μόνο στα πραγματικά outputs,
 *   t = oj*Q + oi,  O[N][K][P*Q],  δείκτης input = t + 2*(t/Q) + r*(Q+2) + s
 * Έχει διαίρεση, άρα δεν είναι καθαρά affine. Μπορεί το pet/Pluto να μην το δεχτεί.
 *
 * Σειρά αθροίσματος c -> r -> s σε όλα τα FLOW:
 *   FLOW 0: n,k,c,t,r,s
 *   FLOW 1: n,k,t,c,r,s
 *   FLOW 2: n,k,c,r,s,t   (προεπιλογή: το t, ο vector βρόχος, στο εσωτερικό)
 *   FLOW 3: n,c,t,r,s,k
 *
 * Χρήση:
 *   gcc -E -P -DN=1 -DC=32 -DK=32 -DP=32 -DQ=32 -DFLOW=2 \
 *       pluto_conv_flat_input.c -o input.c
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
#define FLOW 2
#endif
#ifndef COMPACT
#define COMPACT 0
#endif

#define QP (Q + 2)
#if COMPACT
#define NT (P * Q)
#define T_OF(y, x) ((y) * Q + (x))
#define IN_IDX(t, r, s) ((t) + 2 * ((t) / Q) + (r) * QP + (s))
#else
#define NT (P * QP)
#define T_OF(y, x) ((y) * QP + (x))
#define IN_IDX(t, r, s) ((t) + (r) * QP + (s))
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

float I[N][C][(P + 2) * QP + 2];
float W[K][C][3][3];
float O[N][K][NT];

void conv_kernel(void)
{
  int n, k, c, t, r, s;
  (void)n;
#pragma scop
#if FLOW == 0
  FOR_N
    for (k = 0; k < K; k++)
      for (c = 0; c < C; c++)
        for (t = 0; t < NT; t++)
          for (r = 0; r < 3; r++)
            for (s = 0; s < 3; s++)
              O[NI][k][t] += I[NI][c][IN_IDX(t, r, s)] * W[k][c][r][s];
#elif FLOW == 1
  FOR_N
    for (k = 0; k < K; k++)
      for (t = 0; t < NT; t++)
        for (c = 0; c < C; c++)
          for (r = 0; r < 3; r++)
            for (s = 0; s < 3; s++)
              O[NI][k][t] += I[NI][c][IN_IDX(t, r, s)] * W[k][c][r][s];
#elif FLOW == 2
  FOR_N
    for (k = 0; k < K; k++)
      for (c = 0; c < C; c++)
        for (r = 0; r < 3; r++)
          for (s = 0; s < 3; s++)
            for (t = 0; t < NT; t++)
              O[NI][k][t] += I[NI][c][IN_IDX(t, r, s)] * W[k][c][r][s];
#elif FLOW == 3
  FOR_N
    for (c = 0; c < C; c++)
      for (t = 0; t < NT; t++)
        for (r = 0; r < 3; r++)
          for (s = 0; s < 3; s++)
            for (k = 0; k < K; k++)
              O[NI][k][t] += I[NI][c][IN_IDX(t, r, s)] * W[k][c][r][s];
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
  int n, k, c, y, x, r, s, t;
  double sum = 0.0;

  for (n = 0; n < N; n++)
    for (c = 0; c < C; c++) {
      for (y = 0; y < P + 2; y++)
        for (x = 0; x < Q + 2; x++)
          I[n][c][y * QP + x] = (y >= 1 && y <= P && x >= 1 && x <= Q)
                                    ? in_val(n, c, y - 1, x - 1)
                                    : 0.0f;
      I[n][c][(P + 2) * QP] = 0.0f;
      I[n][c][(P + 2) * QP + 1] = 0.0f;
    }
  for (k = 0; k < K; k++)
    for (c = 0; c < C; c++)
      for (r = 0; r < 3; r++)
        for (s = 0; s < 3; s++)
          W[k][c][r][s] = w_val(k, c, r, s);
  for (n = 0; n < N; n++)
    for (k = 0; k < K; k++)
      for (t = 0; t < NT; t++)
        O[n][k][t] = b_val(k);

  conv_kernel();

  /* Μόνο οι πραγματικές θέσεις (unpack): τα σκουπίδια δεν μετράνε. */
  for (n = 0; n < N; n++)
    for (k = 0; k < K; k++)
      for (y = 0; y < P; y++)
        for (x = 0; x < Q; x++)
          sum += (double)O[n][k][T_OF(y, x)] * o_wgt(n, k, y, x);
  printf("checksum %.1f\n", sum);
  return 0;
}
