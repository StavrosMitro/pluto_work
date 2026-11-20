// NCHW layout glue between vggnet's NCHW feature maps and one measured NCHW
// kernel (nchw/ or fpga/layers/conv2_2/nchw/).
//
// Included at the end of nets/<net>/fwd/<layer>/glue.c, after the layer's
// dse.h and the FWD_* macros. The arrays below are the kernel's globals,
// declared exactly as the harness (nchw/main.c) declares them.
//
// Timed (t0..t2): padding into the pre-padded input I and the kernel. The
// output O already is NCHW; copying it to the network's buffer is not timed
// (it exists only because the kernel writes a global array).

elem_t I[1][C][P + 2][Q + 2];
elem_t W[K][C][3][3];
elem_t bias[K];
elem_t O[1][K][P][Q];

void FWD_KERNEL_FN(void);

const char *const FWD_FN(kernel_name) = FWD_KERNEL_NAME;
const char *const FWD_FN(layout) = "nchw";
const int FWD_FN(shape)[4] = {C, K, P, Q};

// Not timed: once per forward, from the network's [(c*9 + r*3 + s)*K + k].
void FWD_FN(set_weights)(const float *w, const float *b)
{
    for (int k = 0; k < K; ++k) {
        bias[k] = b[k];
        for (int c = 0; c < C; ++c)
            for (int r = 0; r < 3; ++r)
                for (int s = 0; s < 3; ++s)
                    W[k][c][r][s] = w[(c * 9 + r * 3 + s) * K + k];
    }
}

void FWD_FN(image)(const float *in, float *out, int img)
{
    int64_t t0 = pluto_fwd_cycles();
    // Padding, as pad_channels does it for the network's own fconv3d path.
    memset_vectorized_zero_f32(&I[0][0][0][0], (size_t)C * (P + 2) * (Q + 2));
    for (int c = 0; c < C; ++c)
        for (int y = 0; y < P; ++y)
            memcpy_vectorized_f32(&I[0][c][y + 1][1], in + (c * P + y) * Q, Q);
    int64_t t1 = pluto_fwd_cycles();
    FWD_KERNEL_FN();
    int64_t t2 = pluto_fwd_cycles();
    pluto_fwd_record(FWD_LAYER, img, t0, t1, t2, t2);
    memcpy_vectorized_f32(out, &O[0][0][0][0], (size_t)K * P * Q);
}
