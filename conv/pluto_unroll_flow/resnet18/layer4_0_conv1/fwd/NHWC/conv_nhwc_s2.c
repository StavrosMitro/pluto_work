/* Pluto owns cache tiling via tile.sizes. No manual tile or register-block loops. */
#define C 256
#define K 512
#define P 7
#define Q 7
#define STRIDE 2
#define IH 16
#define IW 16
float I[1][IH][IW][C];
float W[3][3][C][K];
float bias[K];
float O[1][P][Q][K];
void conv_kernel(void) {
  int k, oj, oi, r, s, c;
#pragma scop
  for (k=0;k<K;k++)
    for (oj=0;oj<P;oj++)
      for (oi=0;oi<Q;oi++)
        for (r=0;r<3;r++)
          for (s=0;s<3;s++)
            for (c=0;c<C;c++)
              O[0][oj][oi][k] += W[r][s][c][k] * I[0][2*oj+r][2*oi+s][c];
#pragma endscop
}
/* ---- Self-check (outside the SCoP, Pluto does not touch it) ---- */
int printf(const char *, ...);

static float in_val(int c, int y, int x)
{
  return (float)((c * 5 + y * 3 + x) % 7 - 3);
}
static float w_val(int k, int c, int r, int s)
{
  return (float)((k * 3 + c * 5 + r * 7 + s * 11) % 5 - 2);
}
static float b_val(int k) { return (float)(k % 3 - 1); }
static double o_wgt(int k, int y, int x)
{
  return (double)((k * 31 + y * 7 + x) % 13 + 1);
}

int main(void)
{
  int k, c, y, x, r, s, oj, oi;
  double sum = 0.0, ref = 0.0;
  int bad = 0;

  for (y = 0; y < IH; y++)
    for (x = 0; x < IW; x++)
      for (c = 0; c < C; c++)
        I[0][y][x][c] = (y >= 1 && y <= STRIDE * P && x >= 1 && x <= STRIDE * Q)
                            ? in_val(c, y - 1, x - 1)
                            : 0.0f;
  for (k = 0; k < K; k++)
    for (c = 0; c < C; c++)
      for (r = 0; r < 3; r++)
        for (s = 0; s < 3; s++)
          W[r][s][c][k] = w_val(k, c, r, s);
  for (k = 0; k < K; k++)
    bias[k] = b_val(k);
  /* Bias is initialized outside the single-statement SCoP. */
  for (oj = 0; oj < P; oj++)
    for (oi = 0; oi < Q; oi++)
      for (k = 0; k < K; k++)
        O[0][oj][oi][k] = b_val(k);

  conv_kernel();

  /* Direct definition: integer data, exact in double. */
  for (k = 0; k < K; k++)
    for (oj = 0; oj < P; oj++)
      for (oi = 0; oi < Q; oi++) {
        double acc = b_val(k);
        for (c = 0; c < C; c++)
          for (r = 0; r < 3; r++)
            for (s = 0; s < 3; s++) {
              y = STRIDE * oj + r - 1;
              x = STRIDE * oi + s - 1;
              if (y >= 0 && y < STRIDE * P && x >= 0 && x < STRIDE * Q)
                acc += (double)in_val(c, y, x) * w_val(k, c, r, s);
            }
        if ((double)O[0][oj][oi][k] != acc) bad++;
        sum += (double)O[0][oj][oi][k] * o_wgt(k, oj, oi);
        ref += acc * o_wgt(k, oj, oi);
      }
  printf("checksum %.1f reference %.1f\n", sum, ref);
  return sum != ref || bad;
}
