//
// File:        batchnorm_layer.c
// Description: Implementation of batch normalization layer
//

#include <stdlib.h>
#include <math.h>
#include <string.h>
#ifdef SPIKE
#include <printf.h>
#elif defined ARA_LINUX
#include <stdio.h>
#else
#include "printf.h"
#endif
#include "batchnorm_layer.h"

// BN_ACC_DOUBLE=1: the per-channel batch sums (mean, variance; d_gamma,
// d_beta and the two backward reductions) are accumulated in double, as
// PyTorch's CPU kernels do. A float32 running sum over B*H*W (up to 131k)
// elements shifts the mean by ~1e-6 relative, enough to flip the sign of
// near-zero BN outputs and hence the following ReLU mask. Default 0 keeps the
// float32 sums that mirror the vector kernel (MiniVGG); the ResNet build sets 1.
#ifndef BN_ACC_DOUBLE
#define BN_ACC_DOUBLE 0
#endif

// Backward scratch provided by the owning network (see bn_workspace).
static bn_workspace bn_ws;

void batch_norm_bind_workspace(const bn_workspace *ws)
{
    bn_ws = *ws;
}

// Abort if the layer does not fit the bound workspace (or none was bound).
static void bn_check_workspace(const batch_norm_op *op)
{
    if (bn_ws.dxnorm == NULL ||
        (size_t)op->batchsize * (size_t)op->units > bn_ws.dxnorm_elems ||
        op->channels > bn_ws.max_channels) {
        printf_("Error: BN workspace missing or too small (batch=%d units=%d channels=%d)\n",
                op->batchsize, op->units, op->channels);
        exit(1);
    }
}


void batch_norm_op_forward(batch_norm_op *op)
{
    const float *input  = op->input;
    float       *output = op->output;
    const int C = op->channels, S = op->spatial_size, B = op->batchsize;

    // Inference: normalise with the frozen running stats. No batch statistics
    // are computed and no x_norm is stored (there is no backward pass at eval),
    // so a sample's output is independent of the rest of its batch.
    if (!op->is_training) {
        #pragma omp parallel for collapse(2) schedule(static)
        for (int n = 0; n < B; n++) {
            for (int c = 0; c < C; c++) {
                float inv_std = 1.0f / sqrtf(op->running_var[c] + EPSILON);
                float mean = op->running_mean[c];
                float g = op->gamma[c], b = op->beta[c];
                size_t offset = ((size_t)n * C + c) * S;
                for (int s = 0; s < S; s++)
                    output[offset + s] = g * (input[offset + s] - mean) * inv_std + b;
            }
        }
        return;
    }

    // Batch statistics, one channel per thread. Every channel is summed over
    // n then s, the order of the original sample-outer loops, so the float32
    // path (BN_ACC_DOUBLE=0) gives bit-identical results.
    #pragma omp parallel for schedule(static)
    for (int c = 0; c < C; c++) {
#if BN_ACC_DOUBLE
        const double inv_n = 1.0 / ((double)B * S);
        double sum = 0.0;
        for (int p = 0; p < B; p++) {
            const float *x = input + ((size_t)p * C + c) * S;
            for (int i = 0; i < S; i++) sum += x[i];
        }
        const double mean = sum * inv_n;
        double sq = 0.0;
        for (int p = 0; p < B; p++) {
            const float *x = input + ((size_t)p * C + c) * S;
            for (int i = 0; i < S; i++) { const double d = x[i] - mean; sq += d * d; }
        }
        op->avg[c] = (float)mean;
        op->var[c] = (float)(sq * inv_n);
#else
        const float factor = 1.0f / (B * S);
        float avg = 0.0f;
        for (int p = 0; p < B; p++) {
            const float *x = input + ((size_t)p * C + c) * S;
            for (int i = 0; i < S; i++) avg += x[i];
        }
        avg *= factor;
        float var = 0.0f;
        for (int p = 0; p < B; p++) {
            const float *x = input + ((size_t)p * C + c) * S;
            for (int i = 0; i < S; i++) { float diff = x[i] - avg; var += diff * diff; }
        }
        op->avg[c] = avg;
        op->var[c] = var * factor;
#endif
    }

    // Update the running stats from this batch (EMA). PyTorch stores the
    // UNBIASED batch variance in running_var, so apply Bessel's correction
    // N/(N-1); the batch is still normalised below with the biased var above.
    {
        float N = (float)(B * S);
        float bessel = (N > 1.0f) ? N / (N - 1.0f) : 1.0f;
        for (int c = 0; c < C; c++) {
            op->running_mean[c] = (1.0f - BN_MOMENTUM) * op->running_mean[c]
                                + BN_MOMENTUM * op->avg[c];
            op->running_var[c]  = (1.0f - BN_MOMENTUM) * op->running_var[c]
                                + BN_MOMENTUM * (op->var[c] * bessel);
        }
    }

    #pragma omp parallel for collapse(2) schedule(static)
    for (int n = 0; n < B; n++) {
        for (int cc = 0; cc < C; cc++) {
            const float inv_std = 1.0f / sqrtf(op->var[cc] + EPSILON);
            const size_t offset = ((size_t)n * C + cc) * S;
            for (int s = 0; s < S; s++) {
                op->x_norm[offset + s] = (input[offset + s] - op->avg[cc]) * inv_std;
                output[offset + s] = op->gamma[cc] * op->x_norm[offset + s] + op->beta[cc];
            }
        }
    }
}


void batch_norm_op_backward(batch_norm_op *op)
{
    batch_norm_op_backward_full(op);
}

void batch_norm_op_backward_full(batch_norm_op *op)
{
    const int channels     = op->channels;
    const int spatial_size = op->spatial_size;
    const int B            = op->batchsize;
    const float M = (float)(B * spatial_size);
    bn_check_workspace(op);

    // dL/dgamma_c = sum over batch AND spatial of (d_output * x_norm), dL/dbeta_c
    // = sum of d_output; cross_entropy_loss already folds the 1/B into d_output.
    // S1[c] / S2[c] are the two per-channel reductions of the input gradient.
    // One channel per thread, summed over n then s (the original order).
    float *dxnorm = bn_ws.dxnorm;
    float *S1 = bn_ws.s1;
    float *S2 = bn_ws.s2;

    #pragma omp parallel for schedule(static)
    for (int c = 0; c < channels; c++) {
        const float g = op->gamma[c];
#if BN_ACC_DOUBLE
        double dg = 0.0, db = 0.0, s1 = 0.0, s2 = 0.0;
#else
        float dg = 0.0f, db = 0.0f, s1 = 0.0f, s2 = 0.0f;
#endif
        for (int n = 0; n < B; n++) {
            const size_t base = ((size_t)n * channels + c) * spatial_size;
            for (int s = 0; s < spatial_size; s++) {
                const float d = op->d_output[base + s], xn = op->x_norm[base + s];
                const float dxn = d * g;
                dxnorm[base + s] = dxn;
#if BN_ACC_DOUBLE
                dg += (double)xn * d;
                db += d;
                s1 += dxn;
                s2 += (double)dxn * xn;
#else
                dg += xn * d;
                db += d;
                s1 += dxn;
                s2 += dxn * xn;
#endif
            }
        }
        op->d_gamma[c] = (float)dg;
        op->d_beta[c]  = (float)db;
        S1[c] = (float)s1;
        S2[c] = (float)s2;
    }

    #pragma omp parallel for collapse(2) schedule(static)
    for (int n = 0; n < B; n++) {
        for (int c = 0; c < channels; c++) {
            const float inv_std = 1.0f / sqrtf(op->var[c] + EPSILON);
            const float s1_c = S1[c];
            const float s2_c = S2[c];
            const size_t offset = ((size_t)n * channels + c) * spatial_size;
            for (int s = 0; s < spatial_size; s++) {
                float dxn = dxnorm[offset + s];
                float xn  = op->x_norm[offset + s];
                float term = (s1_c + xn * s2_c) / M;
                op->d_input[offset + s] = inv_std * (dxn - term);
            }
        }
    }
}

void batch_norm_op_backward_input_only(batch_norm_op *op)
{
    int channels     = op->channels;
    int spatial_size = op->spatial_size;
    float M = (float)(op->batchsize * spatial_size);
    bn_check_workspace(op);

    float *dxnorm = bn_ws.dxnorm;
    float *S1 = bn_ws.s1;
    float *S2 = bn_ws.s2;
    memset(S1, 0, channels * sizeof(float));
    memset(S2, 0, channels * sizeof(float));

    int offset = 0;
    for (int n = 0; n < op->batchsize; n++) {
        for (int c = 0; c < channels; c++) {
            for (int s = 0; s < spatial_size; s++) {
                dxnorm[offset] = op->d_output[offset] * op->gamma[c];
                offset++;
            }
        }
    }

    offset = 0;
    for (int n = 0; n < op->batchsize; n++) {
        for (int c = 0; c < channels; c++) {
            for (int s = 0; s < spatial_size; s++) {
                float dxn = dxnorm[offset];
                float xn  = op->x_norm[offset];
                S1[c] += dxn;
                S2[c] += dxn * xn;
                offset++;
            }
        }
    }

    offset = 0;
    for (int n = 0; n < op->batchsize; n++) {
        for (int c = 0; c < channels; c++) {
            float inv_std = 1.0f / sqrtf(op->var[c] + EPSILON);
            float s1_c = S1[c];
            float s2_c = S2[c];
            for (int s = 0; s < spatial_size; s++) {
                float dxn = dxnorm[offset];
                float xn  = op->x_norm[offset];
                float term = (s1_c + xn * s2_c) / M;
                op->d_input[offset] = inv_std * (dxn - term);
                offset++;
            }
        }
    }
}


void calloc_batchnorm_weights(batch_norm_op *op)
{
    if (op->gamma)
        memset(op->gamma, 0, (size_t)op->channels * sizeof(float));
    if (op->beta)
        memset(op->beta, 0, (size_t)op->channels * sizeof(float));
}

void free_batchnorm_weights(batch_norm_op *op)
{
    (void)op;
}

void calloc_batchnorm_dweights(batch_norm_op *op)
{
    if (op->d_gamma)
        memset(op->d_gamma, 0, (size_t)op->channels * sizeof(float));
    if (op->d_beta)
        memset(op->d_beta, 0, (size_t)op->channels * sizeof(float));
}

void free_batchnorm_dweights(batch_norm_op *op)
{
    (void)op;
}

void save_batchnorm_weights(batch_norm_op *op)
{
    (void)op;
}

void load_batchnorm_weights(batch_norm_op *op, const float *gamma_array, const float *beta_array)
{
    memcpy(op->gamma, gamma_array, op->channels * sizeof(float));
    memcpy(op->beta,  beta_array,  op->channels * sizeof(float));
}

void batch_norm_reset_running_stats(batch_norm_op *op)
{
    for (int c = 0; c < op->channels; c++) {
        op->running_mean[c] = 0.0f;
        op->running_var[c]  = 1.0f;
    }
}
