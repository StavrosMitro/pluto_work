// End-to-end MiniVGGNet step, batch 32, one forward + one backward, NHWC activations (E2E_MIX: block 1 NCHW up to the pool1
// which changes NCHW -> NHWC; block 2, pool2 and the FC head NHWC). Every op is timed with ONE interval (e2e_timing.h):
// slot ops = exactly the scope of the measurement harness of the kernel; glue ops (ReLU, dropout, copies into kernel
// globals, bias gradients) have their own interval. Weight packing (prep) is timed apart (phase 2) and is not in the
// fwd/bwd totals. SGD is not part of the step (decision A4).
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <math.h>
#include <printf.h>
#include "e2e_init.h"
#include "e2e_helpers.h"
#include "e2e_timing.h"
#include "e2e_slots.h"      // generated: prototypes of every slot entry point of the net
#ifdef E2E_MIX
#define B1NHWC 0
#else
#define B1NHWC 1
#endif

#define B E2E_BATCH
#define S1 (B * 32 * 32 * 32)       // 32 x 32 x 32 maps
#define S2 (B * 32 * 16 * 16)
#define S3 (B * 64 * 16 * 16)
#define S4 (B * 64 * 8 * 8)

extern const unsigned char cifar10_data[], cifar10_labels[];
extern const float ref_bin[], ref_stats[];

// ---- parameters, canonical NCHW layouts: conv [k][c][r][s], fc [in][out]
static float cw1[32 * 3 * 9], cw2[32 * 32 * 9], cw3[64 * 32 * 9], cw4[64 * 64 * 9];
static float cb1[32], cb2[32], cb3[64], cb4[64];
static float fw1[4096 * 512], fw2[512 * 100], fb1[512], fb2[100];
static float g1[32], g2[32], g3[64], g4[64], g5[512], be1[32], be2[32], be3[64], be4[64], be5[512];
// ---- gradients
static float dcw1[32 * 3 * 9], dcw2[32 * 32 * 9], dcw3[64 * 32 * 9], dcw4[64 * 64 * 9];
static float dcb1[32], dcb2[32], dcb3[64], dcb4[64], dfb1[512], dfb2[100];
static float dg1[32], dg2[32], dg3[64], dg4[64], dg5[512], dbe1[32], dbe2[32], dbe3[64], dbe4[64], dbe5[512];
// ---- BN statistics
static float mn1[32], vr1[32], rm1[32], rv1[32], mn2[32], vr2[32], rm2[32], rv2[32];
static float mn3[64], vr3[64], rm3[64], rv3[64], mn4[64], vr4[64], rm4[64], rv4[64];
static float mn5[512], vr5[512], rm5[512], rv5[512];
// ---- activations
static float x0[B * 3 * 32 * 32];
static int labels[B];
static float r1[S1], n1[S1], xn1[S1], c2b[S1], r2[S1], n2[S1], xn2[S1], p1[S2], m1[S2];
static int i1[S2], i2[S4];
static float c3b[S3], r3[S3], n3[S3], xn3[S3], c4b[S3], r4[S3], n4[S3], xn4[S3], m2[S4];
static float rf[B * 512], xnf[B * 512], mf[B * 512], dl[B * 100];
static float c1b[S1];
// ---- backward chain
static float dnf[B * 512], drf[B * 512], dn4[S3], dr4[S3], dc4[S3], dn3[S3], dr3[S3], dc3[S3];
static float dn2[S1], dr2[S1], dc2[S1], dn1[S1], dr1[S1], dc1[S1], dp1[S2];

static float *c1, *c2, *c3, *c4, *p2, *f1, *nf, *f2;

// ---- layout helpers. Logical index = NCHW flat index (hashes, reference); physical = the tensor's own layout.
static inline size_t phys(size_t i, int C, int HW, int nhwc)
{
    if (!nhwc) return i;
    size_t n = i / ((size_t)C * HW), r = i % ((size_t)C * HW);
    return (n * HW + r % HW) * C + r / HW;
}
// conv weight index: canonical [k][c][r][s] (NCHW) or RSCK [r][s][c][k] (NHWC)
static inline size_t widx(int k, int c, int r, int s, int C, int K, int nhwc)
{
    return nhwc ? (((size_t)(r * 3 + s) * C + c) * K + k) : (((size_t)k * C + c) * 3 + r) * 3 + s;
}
static void init_conv(float *w, int seed, int C, int K, int nhwc)
{
    for (int k = 0; k < K; k++) for (int c = 0; c < C; c++) for (int r = 0; r < 3; r++) for (int s = 0; s < 3; s++)
        w[widx(k, c, r, s, C, K, nhwc)] = e2e_he(seed, ((k * C + c) * 3 + r) * 3 + s, C * 9);
}
static void init_params(void)
{
    init_conv(cw1, E2E_SEED_CONV1, 3, 32, B1NHWC);
    init_conv(cw2, E2E_SEED_CONV2, 32, 32, B1NHWC);
    init_conv(cw3, E2E_SEED_CONV3, 32, 64, 1);
    init_conv(cw4, E2E_SEED_CONV4, 64, 64, 1);
    // fc1 rows follow the flatten order of pool2: (h, w, c) here, (c, h, w) in the canonical layout of the reference
    for (int c = 0; c < 64; c++) for (int h = 0; h < 8; h++) for (int w = 0; w < 8; w++) for (int j = 0; j < 512; j++)
        fw1[(((size_t)(h * 8 + w)) * 64 + c) * 512 + j] = e2e_he(E2E_SEED_FC1, ((size_t)(c * 64 + h * 8 + w)) * 512 + j, 4096);
    for (size_t i = 0; i < sizeof fw2 / 4; i++) fw2[i] = e2e_he(E2E_SEED_FC2, i, 512);
    for (int i = 0; i < 32; i++) g1[i] = g2[i] = 1.0f;
    for (int i = 0; i < 64; i++) g3[i] = g4[i] = 1.0f;
    for (int i = 0; i < 512; i++) g5[i] = 1.0f;
    for (int i = 0; i < 32; i++) rv1[i] = rv2[i] = 1.0f;
    for (int i = 0; i < 64; i++) rv3[i] = rv4[i] = 1.0f;
    for (int i = 0; i < 512; i++) rv5[i] = 1.0f;
    for (int n = 0; n < B; n++) {
        labels[n] = ((const int *)cifar10_labels)[n];
        for (int c = 0; c < 3; c++) for (int y = 0; y < 32; y++) for (int x = 0; x < 32; x++)
            x0[B1NHWC ? ((size_t)(n * 32 + y) * 32 + x) * 3 + c : ((size_t)(n * 3 + c) * 32 + y) * 32 + x] =
                (float)cifar10_data[n * 3072 + (y * 32 + x) * 3 + c] / 127.5f - 1.0f;
    }
}

// Dropout masks come from the hash of the logical (NCHW / NC) index, stored in the tensor's layout. Generated in prep
// (outside the timed step); the step only applies them (RVV multiply, e2e_mul), forward and backward.
static void make_mask(float *mask, int seed, float keep, int C, int HW, int nhwc)
{
    size_t n = (size_t)B * C * HW;
    for (size_t q = 0; q < n; q++) {
        size_t i = q;
        if (nhwc) { size_t bn = q / ((size_t)C * HW), r = q % ((size_t)C * HW); i = (bn * C + r % C) * HW + r / C; }
        mask[q] = e2e_mask(seed, i, keep);
    }
}
static void dbias_nc(const float *dy, float *db, int J) { e2e_dbias_nc(dy, db, J, B); }
static void dbias_nchw(const float *dy, float *db, int K, int HW) { e2e_dbias_nchw(dy, db, K, HW, B); }
static void dbias(const float *dy, float *db, int K, int HW, int nhwc) { if (nhwc) e2e_dbias_nhwc(dy, db, K, HW, B); else e2e_dbias_nchw(dy, db, K, HW, B); }

// ---- comparison against the native reference (ref_step)
static float rel_l2(const float *a, const float *r, size_t n)
{
    float num = 0.0f, den = 0.0f;
    for (size_t i0 = 0; i0 < n; i0 += 1024) {
        float pn = 0.0f, pd = 0.0f;
        size_t e = i0 + 1024 < n ? i0 + 1024 : n;
        for (size_t i = i0; i < e; i++) { float d = a[i] - r[i]; pn += d * d; pd += r[i] * r[i]; if (e2e_isnan(a[i])) pn += 1e30f; }
        num += pn; den += pd;
    }
    return den > 0.0f ? sqrtf(num / den) : sqrtf(num);
}
// conv weight gradient in the layer's layout vs the canonical reference [k][c][r][s]
static float rel_l2_conv(const float *g, const float *ref, int C, int K, int nhwc)
{
    float num = 0.0f, den = 0.0f;
    for (int k = 0; k < K; k++) for (int c = 0; c < C; c++) for (int r = 0; r < 3; r++) for (int s = 0; s < 3; s++) {
        float a = g[widx(k, c, r, s, C, K, nhwc)], b = ref[((k * C + c) * 3 + r) * 3 + s], d = a - b;
        num += d * d; den += b * b; if (e2e_isnan(a)) num += 1e30f;
    }
    return den > 0.0f ? sqrtf(num / den) : sqrtf(num);
}
// fc1 weight gradient: rows (h, w, c) vs the canonical (c, h, w)
static float rel_l2_fc1(const float *g, const float *ref)
{
    float num = 0.0f, den = 0.0f;
    for (int c = 0; c < 64; c++) for (int h = 0; h < 8; h++) for (int w = 0; w < 8; w++) {
        const float *a = g + ((size_t)(h * 8 + w) * 64 + c) * 512, *b = ref + (size_t)(c * 64 + h * 8 + w) * 512;
        float pn = 0.0f, pd = 0.0f;
        for (int j = 0; j < 512; j++) { float d = a[j] - b[j]; pn += d * d; pd += b[j] * b[j]; if (e2e_isnan(a[j])) pn += 1e30f; }
        num += pn; den += pd;
    }
    return den > 0.0f ? sqrtf(num / den) : sqrtf(num);
}
static int nfail;
static void verdict(const char *name, float rel)
{
    const char *v = rel <= 1e-3f ? "PASS" : rel <= 1e-2f ? "WARN" : "FAIL";
    if (v[0] == 'F') nfail++;
    printf("CMP %-10s rel_l2=%.7f %s\n", name, (double)rel, v);
}
#ifdef E2E_CHECK_ALL
static void stat_check(const char *name, int t, const float *p, size_t n, int C, int HW, int nhwc)
{   // norm + 256 samples at logical (NCHW) indices against ref_stats.bin; p is in the tensor's own layout
    const float *rec = ref_stats + 1 + (size_t)t * (3 + E2E_NSAMP);
    float l2 = 0.0f; for (size_t i0 = 0; i0 < n; i0 += 1024) { float s = 0.0f; size_t e = i0 + 1024 < n ? i0 + 1024 : n; for (size_t i = i0; i < e; i++) s += p[i] * p[i]; l2 += s; }
    float e2 = 0.0f, r2 = 0.0f;
    for (int k = 0; k < E2E_NSAMP; k++) { float v = p[phys(e2e_hash(0xABC + t, k) % n, C, HW, nhwc)], d = v - rec[3 + k]; e2 += d * d; r2 += rec[3 + k] * rec[3 + k]; }
    float rn = sqrtf(l2) / (sqrtf(rec[1]) + 1e-30f) - 1.0f, rs = sqrtf(e2 / (r2 + 1e-30f));
    printf("STAT %-9s norm_rel_diff=%.6f samples_rel=%.6f %s\n", name, (double)rn, (double)rs, (fabsf(rn) < 1e-2f && rs < 1e-2f) ? "ok" : "BAD");
}
#define CHK(name, t, p, n, C, HW, nhwc) stat_check(name, t, p, n, C, HW, nhwc)
#else
#define CHK(name, t, p, n, C, HW, nhwc) do { } while (0)
#endif

int main(void)
{
#ifdef FPGA
    // The .bin stops at __bss_start (build.sh drops .l2): clear .bss and its orphans before any use, with vector stores.
    extern char __bss_start[], end_bss[] __asm__("timer");
    e2e_zero((float *)__bss_start, (size_t)(end_bss - __bss_start) / 4);
    for (volatile char *q = __bss_start + ((size_t)(end_bss - __bss_start) / 4) * 4; q < end_bss; q++) *q = 0;
#endif
    E2E_OP("init", 2, init_params());

    // ---- prep: weight packing into the kernels' globals (untimed, phase 2)
    E2E_OP("prep", 2, E2E_PREP_ALL());
    E2E_OP("prep.masks", 2, { make_mask(m1, E2E_SEED_DROP1, E2E_KEEP1, 32, 256, 1); make_mask(m2, E2E_SEED_DROP2, E2E_KEEP2, 64, 64, 1); make_mask(mf, E2E_SEED_DROPFC, E2E_KEEPFC, 512, 1, 0); });

    // ================= forward =================
    E2E_OP("conv1_1.fwd", 0, c1 = conv1_1_fwd_run(x0, c1b));
    E2E_OP("relu1", 0, e2e_relu_f(c1, r1, S1));
    bn1bn2_fwd_CALL("bn1", r1, n1, xn1, g1, be1, mn1, vr1, rm1, rv1);
    E2E_OP("conv1_2.fwd", 0, c2 = conv1_2_fwd_run(n1, c2b));
    E2E_OP("relu2", 0, e2e_relu_f(c2, r2, S1));
    bn1bn2_fwd_CALL("bn2", r2, n2, xn2, g2, be2, mn2, vr2, rm2, rv2);
    E2E_OP("pool1.fwd", 0, pool1_fwd_run(n2, p1, i1));
    E2E_OP("drop1", 0, e2e_mul(p1, m1, S2));
    E2E_OP("conv2_1.fwd", 0, c3 = conv2_1_fwd_run(p1, c3b));
    E2E_OP("relu3", 0, e2e_relu_f(c3, r3, S3));
    bn3bn4_fwd_CALL("bn3", r3, n3, xn3, g3, be3, mn3, vr3, rm3, rv3);
    E2E_OP("conv2_2.fwd", 0, c4 = conv2_2_fwd_run(n3, c4b));
    E2E_OP("relu4", 0, e2e_relu_f(c4, r4, S3));
    bn3bn4_fwd_CALL("bn4", r4, n4, xn4, g4, be4, mn4, vr4, rm4, rv4);
    p2 = fc1_fwd_inbuf();                                    // pool2 writes straight into fc1's input array
    E2E_OP("pool2.fwd", 0, pool2_fwd_run(n4, p2, i2));
    E2E_OP("drop2", 0, e2e_mul(p2, m2, S4));
    E2E_OP("fc1.fwd", 0, fc1_fwd_run());
    f1 = fc1_fwd_out();
    E2E_OP("relu5", 0, e2e_relu_f(f1, rf, B * 512));
    nf = fc2_fwd_inbuf();
    bn5_fwd_CALL("bn5", rf, nf, xnf, g5, be5, mn5, vr5, rm5, rv5);
    E2E_OP("drop_fc", 0, e2e_mul(nf, mf, B * 512));
    E2E_OP("fc2.fwd", 0, fc2_fwd_run());
    f2 = fc2_fwd_out();
    float loss = 0.0f;
    E2E_OP("softmax_ce", 0, loss = softmax_ce_run(f2, labels, dl));

    CHK("conv1", 1, c1, S1, 32, 1024, B1NHWC); CHK("relu1", 2, r1, S1, 32, 1024, B1NHWC); CHK("bn1", 3, n1, S1, 32, 1024, B1NHWC);
    CHK("conv2", 4, c2, S1, 32, 1024, B1NHWC); CHK("relu2", 5, r2, S1, 32, 1024, B1NHWC); CHK("bn2", 6, n2, S1, 32, 1024, B1NHWC);
    CHK("pool1", 7, p1, S2, 32, 256, 1); CHK("conv3", 9, c3, S3, 64, 256, 1); CHK("relu3", 10, r3, S3, 64, 256, 1);
    CHK("bn3", 11, n3, S3, 64, 256, 1); CHK("conv4", 12, c4, S3, 64, 256, 1); CHK("relu4", 13, r4, S3, 64, 256, 1);
    CHK("bn4", 14, n4, S3, 64, 256, 1); CHK("pool2", 15, p2, S4, 64, 64, 1);
    CHK("fc1", 17, f1, B * 512, 512, 1, 0); CHK("relu5", 18, rf, B * 512, 512, 1, 0); CHK("bn5", 19, nf, B * 512, 512, 1, 0);
    CHK("fc2", 20, f2, B * 100, 100, 1, 0); CHK("d_logits", 21, dl, B * 100, 100, 1, 0);

#ifdef E2E_STOP_FWD
    e2e_report();
    printf("E2E_LOSS %.7f (ref %.7f)\n", (double)loss, (double)ref_bin[0]);
    verdict("logits", rel_l2(f2, ref_bin + 1, B * 100));
    printf("E2E_STOPPED after forward\n");
    e2e_done();
    return nfail != 0;
#endif
#include "e2e_backward_nhwc.inc"
    e2e_done();
    return nfail != 0;
}
