// Flat (stream) layout glue between vggnet's NCHW feature maps and one
// measured stream kernel (dse/ or fpga/layers/conv2_2/flat/).
//
// Included at the end of nets/<net>/fwd/<layer>/glue.c, after the layer's
// dse.h and the FWD_* macros. The arrays below are the kernel's globals,
// declared exactly as the harness (dse/main.c) declares them.
//
// Timed (t0..t3): padding into the stream input I, the kernel, and the
// compaction of the stream output F into the network's NCHW output.

elem_t I[1][C][(P + 2) * WP + 2];
elem_t W[K][C][3][3];
elem_t bias[K];
elem_t F[1][K][S];

void FWD_KERNEL_FN(void);

const char *const FWD_FN(kernel_name) = FWD_KERNEL_NAME;
const char *const FWD_FN(layout) = "flat";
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
    // Padding: each channel is (P+2) rows of WP, plus the 2 positions the
    // last stream row reads past the plane. Same pattern as pad_channels.
    memset_vectorized_zero_f32(&I[0][0][0], (size_t)C * ((P + 2) * WP + 2));
    for (int c = 0; c < C; ++c)
        for (int y = 0; y < P; ++y)
            memcpy_vectorized_f32(&I[0][c][(y + 1) * WP + 1], in + (c * P + y) * Q, Q);
    int64_t t1 = pluto_fwd_cycles();
    FWD_KERNEL_FN();
    int64_t t2 = pluto_fwd_cycles();
    // Compaction: drop the 2 garbage positions at the end of every stream row.
    for (int k = 0; k < K; ++k)
        for (int y = 0; y < P; ++y)
            memcpy_vectorized_f32(out + (k * P + y) * Q, &F[0][k][y * WP], Q);
    int64_t t3 = pluto_fwd_cycles();
    pluto_fwd_record(FWD_LAYER, img, t0, t1, t2, t3);
}
