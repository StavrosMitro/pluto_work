// NHWC layout glue between vggnet's NCHW feature maps and one measured NCHWc
// kernel with a full channel block, B = C = K (nchwc/kernels/<layer>_B<C>/).
// With one channel block, NCHWc [1][1][H][W][B] is NHWC.
//
// Included at the end of nets/<net>/fwd/<layer>/glue.c, after the layer's
// dse.h and the FWD_* macros. The arrays below are the kernel's globals,
// declared exactly as the harness (nchwc/main.c) declares them.
//
// Not timed: the layout changes NCHW -> NHWC before t0 and NHWC -> NCHW
// after t2. Timed (t0..t2): padding of the NHWC image into I and the kernel.

#if LCB != 1 || LKB != 1
#error "the NHWC glue needs a full channel block (B = C = K)"
#endif

elem_t I[1][LCB][LP + 2][LQ + 2][BLK];
elem_t W[LKB][LCB][3][3][BLK][BLK];
elem_t bias[LKB][BLK];
elem_t O[1][LKB][LP][LQ][BLK];

// The current image in NHWC, as an NHWC network would hold it.
static elem_t X[LP][LQ][LC];

void FWD_KERNEL_FN(void);

const char *const FWD_FN(kernel_name) = FWD_KERNEL_NAME;
const char *const FWD_FN(layout) = "nhwc";
const int FWD_FN(shape)[4] = {LC, LK, LP, LQ};

// Layout change, not timed: X[y][x][c] = in[c][y][x].
static void nchw_to_nhwc(const float *in)
{
    for (int c = 0; c < LC; ++c)
        for (int y = 0; y < LP; ++y)
            for (int x = 0; x < LQ; ++x)
                X[y][x][c] = in[(c * LP + y) * LQ + x];
}

// Layout change, not timed: out[k][y][x] = O[y][x][k].
static void nhwc_to_nchw(float *out)
{
    for (int k = 0; k < LK; ++k)
        for (int y = 0; y < LP; ++y)
            for (int x = 0; x < LQ; ++x)
                out[(k * LP + y) * LQ + x] = O[0][0][y][x][k];
}

// Not timed: once per forward, from the network's [(c*9 + r*3 + s)*K + k],
// which already is [r][s][c][k] of a single block.
void FWD_FN(set_weights)(const float *w, const float *b)
{
    for (int k = 0; k < LK; ++k) {
        bias[0][k] = b[k];
        for (int c = 0; c < LC; ++c)
            for (int r = 0; r < 3; ++r)
                for (int s = 0; s < 3; ++s)
                    W[0][0][r][s][c][k] = w[(c * 9 + r * 3 + s) * LK + k];
    }
}

void FWD_FN(image)(const float *in, float *out, int img)
{
    nchw_to_nhwc(in);
    int64_t t0 = pluto_fwd_cycles();
    // Padding: a padded NHWC row holds LQ*LC contiguous elements after the
    // left border pixel. Same pattern as pad_channels.
    memset_vectorized_zero_f32(&I[0][0][0][0][0], (size_t)(LP + 2) * (LQ + 2) * BLK);
    for (int y = 0; y < LP; ++y)
        memcpy_vectorized_f32(&I[0][0][y + 1][1][0], &X[y][0][0], (size_t)LQ * LC);
    int64_t t1 = pluto_fwd_cycles();
    FWD_KERNEL_FN();
    int64_t t2 = pluto_fwd_cycles();
    pluto_fwd_record(FWD_LAYER, img, t0, t1, t2, t2);
    nhwc_to_nchw(out);
}
