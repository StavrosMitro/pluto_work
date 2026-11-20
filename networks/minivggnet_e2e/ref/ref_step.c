// Native host reference of the end-to-end MiniVGGNet step (batch 32, one forward + one backward), scalar fp32 storage
// with double accumulation, canonical NCHW layouts. Writes ref.bin (embedded in the Spike builds: loss, logits and
// every parameter gradient) and ref_stats.bin (per-tensor norms + samples of every op output/gradient, for E2E_CHECK_ALL).
//   gcc -O2 -ffp-contract=off -o ref_step ref_step.c -lm && ./ref_step <data dir> <out dir>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "../common/e2e_init.h"

#define B E2E_BATCH
typedef float f32;
#ifdef REF_FLOAT
typedef float acc_t;
#else
typedef double acc_t;
#endif
static f32 *A(size_t n) { f32 *p = calloc(n, sizeof(f32)); if (!p) { perror("calloc"); exit(1); } return p; }

// ---- conv 3x3 / pad 1 / stride 1, weights [k][c][r][s]
static void conv_fwd(const f32 *x, const f32 *w, const f32 *b, f32 *y, int C, int K, int H)
{
    for (int n = 0; n < B; n++) for (int k = 0; k < K; k++) for (int i = 0; i < H; i++) for (int j = 0; j < H; j++) {
        acc_t a = b[k];
        for (int c = 0; c < C; c++) for (int r = 0; r < 3; r++) for (int s = 0; s < 3; s++) {
            int yy = i + r - 1, xx = j + s - 1;
            if (yy < 0 || yy >= H || xx < 0 || xx >= H) continue;
            a += (double)x[((n * C + c) * H + yy) * H + xx] * w[((k * C + c) * 3 + r) * 3 + s];
        }
        y[((n * K + k) * H + i) * H + j] = (f32)a;
    }
}
static void conv_dw(const f32 *x, const f32 *dy, f32 *dw, f32 *db, int C, int K, int H)
{
    for (int k = 0; k < K; k++) {
        acc_t a = 0; for (int n = 0; n < B; n++) for (int i = 0; i < H * H; i++) a += dy[(n * K + k) * H * H + i];
        db[k] = (f32)a;
        for (int c = 0; c < C; c++) for (int r = 0; r < 3; r++) for (int s = 0; s < 3; s++) {
            acc_t t = 0;
            for (int n = 0; n < B; n++) for (int i = 0; i < H; i++) for (int j = 0; j < H; j++) {
                int yy = i + r - 1, xx = j + s - 1;
                if (yy < 0 || yy >= H || xx < 0 || xx >= H) continue;
                t += (double)dy[((n * K + k) * H + i) * H + j] * x[((n * C + c) * H + yy) * H + xx];
            }
            dw[((k * C + c) * 3 + r) * 3 + s] = (f32)t;
        }
    }
}
static void conv_din(const f32 *dy, const f32 *w, f32 *dx, int C, int K, int H)
{
    for (int n = 0; n < B; n++) for (int c = 0; c < C; c++) for (int yy = 0; yy < H; yy++) for (int xx = 0; xx < H; xx++) {
        acc_t a = 0;
        for (int k = 0; k < K; k++) for (int r = 0; r < 3; r++) for (int s = 0; s < 3; s++) {
            int i = yy - r + 1, j = xx - s + 1;
            if (i < 0 || i >= H || j < 0 || j >= H) continue;
            a += (double)dy[((n * K + k) * H + i) * H + j] * w[((k * C + c) * 3 + r) * 3 + s];
        }
        dx[((n * C + c) * H + yy) * H + xx] = (f32)a;
    }
}
// ---- relu: y = max(x,0); bwd uses the relu INPUT
static void relu_f(const f32 *x, f32 *y, size_t n) { for (size_t i = 0; i < n; i++) y[i] = x[i] > 0 ? x[i] : 0; }
static void relu_b(const f32 *x, const f32 *dy, f32 *dx, size_t n) { for (size_t i = 0; i < n; i++) dx[i] = x[i] > 0 ? dy[i] : 0; }
// ---- batch norm over channel c: x [N][C][S] (S=1 for NC). eps 1e-5, biased variance.
static void bn_f(const f32 *x, const f32 *g, const f32 *be, f32 *y, f32 *xn, f32 *var, int C, int S)
{
    acc_t cnt = (double)B * S;
    for (int c = 0; c < C; c++) {
        acc_t m = 0, v = 0;
        for (int n = 0; n < B; n++) for (int i = 0; i < S; i++) m += x[(n * C + c) * S + i];
        m /= cnt;
        for (int n = 0; n < B; n++) for (int i = 0; i < S; i++) { acc_t d = x[(n * C + c) * S + i] - m; v += d * d; }
        v /= cnt; var[c] = (f32)v;
        acc_t inv = 1.0 / sqrt(v + 1e-5);
        for (int n = 0; n < B; n++) for (int i = 0; i < S; i++) {
            acc_t h = (x[(n * C + c) * S + i] - m) * inv;
            xn[(n * C + c) * S + i] = (f32)h; y[(n * C + c) * S + i] = (f32)(g[c] * h + be[c]);
        }
    }
}
static void bn_b(const f32 *dy, const f32 *xn, const f32 *g, const f32 *var, f32 *dx, f32 *dg, f32 *dbe, int C, int S)
{
    acc_t cnt = (double)B * S;
    for (int c = 0; c < C; c++) {
        acc_t a = 0, b = 0;   // sum dy*xn, sum dy
        for (int n = 0; n < B; n++) for (int i = 0; i < S; i++) { a += (double)dy[(n * C + c) * S + i] * xn[(n * C + c) * S + i]; b += dy[(n * C + c) * S + i]; }
        dg[c] = (f32)a; dbe[c] = (f32)b;
        acc_t inv = 1.0 / sqrt((double)var[c] + 1e-5);
        for (int n = 0; n < B; n++) for (int i = 0; i < S; i++) {
            size_t q = (n * C + c) * S + i;
            dx[q] = (f32)(g[c] * inv * (dy[q] - (b + xn[q] * a) / cnt));
        }
    }
}
// ---- pool 2x2/2, window position 0..3 (strict '>' keeps the first maximum)
static void pool_f(const f32 *x, f32 *y, int *idx, int C, int H)
{
    int O = H / 2;
    for (int n = 0; n < B; n++) for (int c = 0; c < C; c++) for (int i = 0; i < O; i++) for (int j = 0; j < O; j++) {
        f32 m = x[((n * C + c) * H + 2 * i) * H + 2 * j]; int a = 0;
        for (int p = 1; p < 4; p++) { f32 v = x[((n * C + c) * H + 2 * i + p / 2) * H + 2 * j + p % 2]; if (v > m) { m = v; a = p; } }
        y[((n * C + c) * O + i) * O + j] = m; idx[((n * C + c) * O + i) * O + j] = a;
    }
}
static void pool_b(const f32 *dy, const int *idx, f32 *dx, int C, int H)
{
    int O = H / 2; memset(dx, 0, sizeof(f32) * (size_t)B * C * H * H);
    for (int n = 0; n < B; n++) for (int c = 0; c < C; c++) for (int i = 0; i < O; i++) for (int j = 0; j < O; j++) {
        int a = idx[((n * C + c) * O + i) * O + j];
        dx[((n * C + c) * H + 2 * i + a / 2) * H + 2 * j + a % 2] = dy[((n * C + c) * O + i) * O + j];
    }
}
static void drop(f32 *x, f32 *mask, int seed, float keep, size_t n)
{   // logical index = NCHW/NC flat index (the callers pass NCHW tensors)
    for (size_t i = 0; i < n; i++) { mask[i] = e2e_mask(seed, i, keep); x[i] *= mask[i]; }
}
// ---- fc: W [in][out]
static void fc_f(const f32 *x, const f32 *w, const f32 *b, f32 *y, int I, int O)
{ for (int n = 0; n < B; n++) for (int o = 0; o < O; o++) { acc_t a = b[o]; for (int i = 0; i < I; i++) a += (double)x[n * I + i] * w[i * O + o]; y[n * O + o] = (f32)a; } }
static void fc_b(const f32 *x, const f32 *dy, const f32 *w, f32 *dx, f32 *dw, f32 *db, int I, int O)
{
    for (int n = 0; n < B; n++) for (int i = 0; i < I; i++) { acc_t a = 0; for (int o = 0; o < O; o++) a += (double)dy[n * O + o] * w[i * O + o]; dx[n * I + i] = (f32)a; }
    for (int i = 0; i < I; i++) for (int o = 0; o < O; o++) { acc_t a = 0; for (int n = 0; n < B; n++) a += (double)x[n * I + i] * dy[n * O + o]; dw[i * O + o] = (f32)a; }
    for (int o = 0; o < O; o++) { acc_t a = 0; for (int n = 0; n < B; n++) a += dy[n * O + o]; db[o] = (f32)a; }
}

static FILE *fr;
static void put(FILE *f, const char *name, const f32 *p, size_t n)
{
    fwrite(p, sizeof(f32), n, f);
    double s = 0, m = 0; for (size_t i = 0; i < n; i++) { s += p[i]; acc_t a = fabs(p[i]); if (a > m) m = a; }
    fprintf(stderr, "%-12s n=%-8zu sum=%14.6f max=%12.6f\n", name, n, s, m);
}

int main(int argc, char **argv)
{
    if (argc < 3) { fprintf(stderr, "usage: ref_step <data dir (cifar100_*.bin)> <out dir>\n"); return 1; }
    char path[512];
    snprintf(path, sizeof path, "%s/cifar100_data.bin", argv[1]); FILE *fd = fopen(path, "rb");
    snprintf(path, sizeof path, "%s/cifar100_labels.bin", argv[1]); FILE *fl = fopen(path, "rb");
    if (!fd || !fl) { perror("data"); return 1; }
    unsigned char *img = malloc(B * 3072); int lab[B];
    if (fread(img, 1, B * 3072, fd) != B * 3072) return 1;
    for (int i = 0; i < B; i++) { unsigned char l[1]; if (fread(l, 1, 1, fl) != 1) return 1; lab[i] = l[0]; }
    // labels: vggnet stores one byte per label (cifar100_labels.bin is 1600 B = 400 x 4 B ints)
    rewind(fl); { int tmp[B]; if (fread(tmp, 4, B, fl) == B) memcpy(lab, tmp, sizeof lab); }

    // ---- parameters (canonical layouts)
    f32 *cw[4], *cb[4], *g[5], *be[5];
    int CC[4] = {3, 32, 32, 64}, KK[4] = {32, 32, 64, 64}, HH[4] = {32, 32, 16, 16};
    for (int l = 0; l < 4; l++) {
        cw[l] = A((size_t)KK[l] * CC[l] * 9); cb[l] = A(KK[l]);
        for (size_t i = 0; i < (size_t)KK[l] * CC[l] * 9; i++) cw[l][i] = e2e_he(E2E_SEED_CONV1 + l, i, CC[l] * 9);
    }
    f32 *fw1 = A(4096 * 512), *fb1 = A(512), *fw2 = A(512 * 100), *fb2 = A(100);
    for (size_t i = 0; i < 4096u * 512; i++) fw1[i] = e2e_he(E2E_SEED_FC1, i, 4096);
    for (size_t i = 0; i < 512u * 100; i++) fw2[i] = e2e_he(E2E_SEED_FC2, i, 512);
    int BC[5] = {32, 32, 64, 64, 512};
    for (int l = 0; l < 5; l++) { g[l] = A(BC[l]); be[l] = A(BC[l]); for (int i = 0; i < BC[l]; i++) g[l][i] = 1.0f; }

    // ---- forward
    f32 *x0 = A(B * 3072);
    for (int n = 0; n < B; n++) for (int c = 0; c < 3; c++) for (int y = 0; y < 32; y++) for (int x = 0; x < 32; x++)
        x0[((n * 3 + c) * 32 + y) * 32 + x] = (f32)((float)img[n * 3072 + (y * 32 + x) * 3 + c] / 127.5f - 1.0f);
    size_t S1 = (size_t)B * 32 * 32 * 32, S2 = (size_t)B * 32 * 16 * 16, S3 = (size_t)B * 64 * 16 * 16, S4 = (size_t)B * 64 * 8 * 8;
    f32 *c1 = A(S1), *r1 = A(S1), *n1 = A(S1), *xn1 = A(S1), *v1 = A(32);
    f32 *c2 = A(S1), *r2 = A(S1), *n2 = A(S1), *xn2 = A(S1), *v2 = A(32);
    f32 *p1 = A(S2); int *i1 = calloc(S2, 4); f32 *m1 = A(S2);
    f32 *c3 = A(S3), *r3 = A(S3), *n3 = A(S3), *xn3 = A(S3), *v3 = A(64);
    f32 *c4 = A(S3), *r4 = A(S3), *n4 = A(S3), *xn4 = A(S3), *v4 = A(64);
    f32 *p2 = A(S4); int *i2 = calloc(S4, 4); f32 *m2 = A(S4);
    f32 *f1 = A(B * 512), *rf = A(B * 512), *nf = A(B * 512), *xnf = A(B * 512), *vf = A(512), *mf = A(B * 512), *f2 = A(B * 100);

    conv_fwd(x0, cw[0], cb[0], c1, 3, 32, 32);  relu_f(c1, r1, S1); bn_f(r1, g[0], be[0], n1, xn1, v1, 32, 1024);
    conv_fwd(n1, cw[1], cb[1], c2, 32, 32, 32); relu_f(c2, r2, S1); bn_f(r2, g[1], be[1], n2, xn2, v2, 32, 1024);
    pool_f(n2, p1, i1, 32, 32); drop(p1, m1, E2E_SEED_DROP1, E2E_KEEP1, S2);
    conv_fwd(p1, cw[2], cb[2], c3, 32, 64, 16); relu_f(c3, r3, S3); bn_f(r3, g[2], be[2], n3, xn3, v3, 64, 256);
    conv_fwd(n3, cw[3], cb[3], c4, 64, 64, 16); relu_f(c4, r4, S3); bn_f(r4, g[3], be[3], n4, xn4, v4, 64, 256);
    pool_f(n4, p2, i2, 64, 16); drop(p2, m2, E2E_SEED_DROP2, E2E_KEEP2, S4);
    fc_f(p2, fw1, fb1, f1, 4096, 512); relu_f(f1, rf, B * 512); bn_f(rf, g[4], be[4], nf, xnf, vf, 512, 1);
    drop(nf, mf, E2E_SEED_DROPFC, E2E_KEEPFC, B * 512);
    fc_f(nf, fw2, fb2, f2, 512, 100);

    // ---- loss + dlogits (mean over batch)
    f32 *dl = A(B * 100); acc_t loss = 0;
    for (int n = 0; n < B; n++) {
        acc_t mx = f2[n * 100]; for (int j = 1; j < 100; j++) if (f2[n * 100 + j] > mx) mx = f2[n * 100 + j];
        acc_t es = 0; for (int j = 0; j < 100; j++) es += exp(f2[n * 100 + j] - mx);
        loss += -(f2[n * 100 + lab[n]] - mx - log(es));
        for (int j = 0; j < 100; j++) dl[n * 100 + j] = (f32)((exp(f2[n * 100 + j] - mx) / es - (j == lab[n])) / B);
    }
    f32 lossf = (f32)(loss / B);

    // ---- backward
    f32 *dnf = A(B * 512), *dw2 = A(512 * 100), *db2 = A(100);
    fc_b(nf, dl, fw2, dnf, dw2, db2, 512, 100);
    for (int i = 0; i < B * 512; i++) dnf[i] *= mf[i];
    f32 *drf = A(B * 512), *dg5 = A(512), *dbe5 = A(512);
    bn_b(dnf, xnf, g[4], vf, drf, dg5, dbe5, 512, 1);
    f32 *df1 = A(B * 512), *dp2 = A(S4), *dw1 = A(4096 * 512), *db1 = A(512);
    relu_b(f1, drf, df1, B * 512);
    fc_b(p2, df1, fw1, dp2, dw1, db1, 4096, 512);
    for (size_t i = 0; i < S4; i++) dp2[i] *= m2[i];
    f32 *dn4 = A(S3); pool_b(dp2, i2, dn4, 64, 16);
    f32 *dr4 = A(S3), *dg4 = A(64), *dbe4 = A(64), *dc4 = A(S3), *dn3 = A(S3), *dw4 = A(64 * 64 * 9), *dcb4 = A(64);
    bn_b(dn4, xn4, g[3], v4, dr4, dg4, dbe4, 64, 256); relu_b(c4, dr4, dc4, S3);
    conv_dw(n3, dc4, dw4, dcb4, 64, 64, 16); conv_din(dc4, cw[3], dn3, 64, 64, 16);
    f32 *dr3 = A(S3), *dg3 = A(64), *dbe3 = A(64), *dc3 = A(S3), *dp1 = A(S2), *dw3 = A(64 * 32 * 9), *dcb3 = A(64);
    bn_b(dn3, xn3, g[2], v3, dr3, dg3, dbe3, 64, 256); relu_b(c3, dr3, dc3, S3);
    conv_dw(p1, dc3, dw3, dcb3, 32, 64, 16); conv_din(dc3, cw[2], dp1, 32, 64, 16);
    for (size_t i = 0; i < S2; i++) dp1[i] *= m1[i];
    f32 *dn2 = A(S1); pool_b(dp1, i1, dn2, 32, 32);
    f32 *dr2 = A(S1), *dg2 = A(32), *dbe2 = A(32), *dc2 = A(S1), *dn1 = A(S1), *dw2c = A(32 * 32 * 9), *dcb2 = A(32);
    bn_b(dn2, xn2, g[1], v2, dr2, dg2, dbe2, 32, 1024); relu_b(c2, dr2, dc2, S1);
    conv_dw(n1, dc2, dw2c, dcb2, 32, 32, 32); conv_din(dc2, cw[1], dn1, 32, 32, 32);
    f32 *dr1 = A(S1), *dg1 = A(32), *dbe1 = A(32), *dc1 = A(S1), *dw1c = A(32 * 3 * 9), *dcb1 = A(32);
    bn_b(dn1, xn1, g[0], v1, dr1, dg1, dbe1, 32, 1024); relu_b(c1, dr1, dc1, S1);
    conv_dw(x0, dc1, dw1c, dcb1, 3, 32, 32);

    // ---- ref.bin: loss, logits, parameter gradients (fixed order, see e2e_step.c)
    snprintf(path, sizeof path, "%s/ref.bin", argv[2]); fr = fopen(path, "wb");
    if (!fr) { perror("out"); return 1; }
    put(fr, "loss", &lossf, 1); put(fr, "logits", f2, B * 100);
    put(fr, "conv1.dW", dw1c, 32 * 3 * 9); put(fr, "conv1.db", dcb1, 32);
    put(fr, "conv2.dW", dw2c, 32 * 32 * 9); put(fr, "conv2.db", dcb2, 32);
    put(fr, "conv3.dW", dw3, 64 * 32 * 9);  put(fr, "conv3.db", dcb3, 64);
    put(fr, "conv4.dW", dw4, 64 * 64 * 9);  put(fr, "conv4.db", dcb4, 64);
    put(fr, "bn1.dg", dg1, 32); put(fr, "bn1.dbeta", dbe1, 32); put(fr, "bn2.dg", dg2, 32); put(fr, "bn2.dbeta", dbe2, 32);
    put(fr, "bn3.dg", dg3, 64); put(fr, "bn3.dbeta", dbe3, 64); put(fr, "bn4.dg", dg4, 64); put(fr, "bn4.dbeta", dbe4, 64);
    put(fr, "bn5.dg", dg5, 512); put(fr, "bn5.dbeta", dbe5, 512);
    put(fr, "fc1.dW", dw1, 4096 * 512); put(fr, "fc1.db", db1, 512); put(fr, "fc2.dW", dw2, 512 * 100); put(fr, "fc2.db", db2, 100);
    // ref_stats.bin: per tensor (fixed order) n, sum of squares, sum of |x|, E2E_NSAMP samples at logical (NCHW/NC) indices
    // hash(0xABC + tensor no, k) % n. Small enough to embed everywhere; used by E2E_CHECK_ALL to find the first bad op.
    snprintf(path, sizeof path, "%s/ref_stats.bin", argv[2]); FILE *fs = fopen(path, "wb");
    if (!fs) { perror("stats"); return 1; }
    f32 *fi1 = A(S2), *fi2 = A(S4);
    for (size_t i = 0; i < S2; i++) fi1[i] = (f32)i1[i];
    for (size_t i = 0; i < S4; i++) fi2[i] = (f32)i2[i];
    struct { const char *n; f32 *p; size_t c; } st[] = {
        {"x0", x0, (size_t)B * 3072},
        {"conv1", c1, S1}, {"relu1", r1, S1}, {"bn1", n1, S1}, {"conv2", c2, S1}, {"relu2", r2, S1}, {"bn2", n2, S1},
        {"pool1", p1, S2}, {"idx1", fi1, S2}, {"conv3", c3, S3}, {"relu3", r3, S3}, {"bn3", n3, S3}, {"conv4", c4, S3},
        {"relu4", r4, S3}, {"bn4", n4, S3}, {"pool2", p2, S4}, {"idx2", fi2, S4}, {"fc1", f1, B * 512}, {"relu5", rf, B * 512},
        {"bn5", nf, B * 512}, {"fc2", f2, B * 100}, {"d_logits", dl, B * 100}, {"d_bn5", dnf, B * 512},
        {"d_relu5", drf, B * 512}, {"d_fc1", df1, B * 512}, {"d_pool2", dp2, S4}, {"d_bn4", dn4, S3}, {"d_relu4", dr4, S3},
        {"d_conv4", dc4, S3}, {"d_bn3", dn3, S3}, {"d_relu3", dr3, S3}, {"d_conv3", dc3, S3}, {"d_pool1", dp1, S2},
        {"d_bn2", dn2, S1}, {"d_relu2", dr2, S1}, {"d_conv2", dc2, S1}, {"d_bn1", dn1, S1}, {"d_relu1", dr1, S1},
        {"d_conv1", dc1, S1}};
    int nst = sizeof st / sizeof *st;
    fwrite(&nst, 4, 1, fs);
    for (int t = 0; t < nst; t++) {
        acc_t l2 = 0, ab = 0; for (size_t i = 0; i < st[t].c; i++) { l2 += (double)st[t].p[i] * st[t].p[i]; ab += fabs(st[t].p[i]); }
        f32 rec[3 + E2E_NSAMP]; rec[0] = (f32)st[t].c; rec[1] = (f32)l2; rec[2] = (f32)ab;
        for (int k = 0; k < E2E_NSAMP; k++) rec[3 + k] = st[t].p[e2e_hash(0xABC + t, k) % st[t].c];
        fwrite(rec, 4, 3 + E2E_NSAMP, fs);
        fprintf(stderr, "stat %2d %-9s n=%-8zu l2=%.6e\n", t, st[t].n, st[t].c, l2);
    }
    fclose(fs);
    fclose(fr);
    fprintf(stderr, "loss = %.7f\n", lossf);
    return 0;
}
