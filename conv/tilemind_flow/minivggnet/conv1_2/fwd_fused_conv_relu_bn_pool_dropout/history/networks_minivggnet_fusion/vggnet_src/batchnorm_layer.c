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

float bn1_avg_buf[BN1_CHANNELS];
float bn2_avg_buf[BN2_CHANNELS];
float bn3_avg_buf[BN3_CHANNELS];
float bn4_avg_buf[BN4_CHANNELS];
float bn5_avg_buf[BN5_CHANNELS];

float bn1_var_buf[BN1_CHANNELS];
float bn2_var_buf[BN2_CHANNELS];
float bn3_var_buf[BN3_CHANNELS];
float bn4_var_buf[BN4_CHANNELS];
float bn5_var_buf[BN5_CHANNELS];

// Running (inference-time) statistics. Initialised to mean 0 / var 1 by
// batchnorm_reset_running_stats(); updated as an EMA during training.
float bn1_run_mean_buf[BN1_CHANNELS];
float bn2_run_mean_buf[BN2_CHANNELS];
float bn3_run_mean_buf[BN3_CHANNELS];
float bn4_run_mean_buf[BN4_CHANNELS];
float bn5_run_mean_buf[BN5_CHANNELS];

float bn1_run_var_buf[BN1_CHANNELS];
float bn2_run_var_buf[BN2_CHANNELS];
float bn3_run_var_buf[BN3_CHANNELS];
float bn4_run_var_buf[BN4_CHANNELS];
float bn5_run_var_buf[BN5_CHANNELS];

float bn1_x_norm_buf[ALEXNET_STATIC_MAX_BATCH * BN1_UNITS];
float bn2_x_norm_buf[ALEXNET_STATIC_MAX_BATCH * BN2_UNITS];
float bn3_x_norm_buf[ALEXNET_STATIC_MAX_BATCH * BN3_UNITS];
float bn4_x_norm_buf[ALEXNET_STATIC_MAX_BATCH * BN4_UNITS];
float bn5_x_norm_buf[ALEXNET_STATIC_MAX_BATCH * BN5_UNITS];

// Scratch sized for the largest BN layer (bn1/bn2: C1 channels × 32×32 spatial)
float bn_dxnorm_scratch[ALEXNET_STATIC_MAX_BATCH * BN_MAX_UNITS];

static void bind_bn_layer_buffers(batch_norm_op *op)
{
    switch (op->layer_id) {
        case 1:
            op->avg    = bn1_avg_buf;
            op->var    = bn1_var_buf;
            op->x_norm = bn1_x_norm_buf;
            op->running_mean = bn1_run_mean_buf;
            op->running_var  = bn1_run_var_buf;
            break;
        case 2:
            op->avg    = bn2_avg_buf;
            op->var    = bn2_var_buf;
            op->x_norm = bn2_x_norm_buf;
            op->running_mean = bn2_run_mean_buf;
            op->running_var  = bn2_run_var_buf;
            break;
        case 3:
            op->avg    = bn3_avg_buf;
            op->var    = bn3_var_buf;
            op->x_norm = bn3_x_norm_buf;
            op->running_mean = bn3_run_mean_buf;
            op->running_var  = bn3_run_var_buf;
            break;
        case 4:
            op->avg    = bn4_avg_buf;
            op->var    = bn4_var_buf;
            op->x_norm = bn4_x_norm_buf;
            op->running_mean = bn4_run_mean_buf;
            op->running_var  = bn4_run_var_buf;
            break;
        case 5:
            op->avg    = bn5_avg_buf;
            op->var    = bn5_var_buf;
            op->x_norm = bn5_x_norm_buf;
            op->running_mean = bn5_run_mean_buf;
            op->running_var  = bn5_run_var_buf;
            break;
        default:
            printf_("Error: invalid batchnorm layer_id=%d\n", op->layer_id);
            exit(1);
    }
}


void batch_norm_op_forward(batch_norm_op *op)
{
    register float *input  = op->input;
    register float *output = op->output;

    bind_bn_layer_buffers(op);
    if (op->batchsize > ALEXNET_STATIC_MAX_BATCH) {
        printf_("Error: BN batchsize %d exceeds static max %d\n", op->batchsize, ALEXNET_STATIC_MAX_BATCH);
        exit(1);
    }

    // Inference: normalise with the frozen running stats. No batch statistics
    // are computed and no x_norm is stored (there is no backward pass at eval),
    // so a sample's output is independent of the rest of its batch.
    if (!op->is_training) {
        int offset = 0;
        for (int n = 0; n < op->batchsize; n++) {
            for (int c = 0; c < op->channels; c++) {
                float inv_std = 1.0f / sqrtf(op->running_var[c] + EPSILON);
                float mean = op->running_mean[c];
                float g = op->gamma[c], b = op->beta[c];
                for (int s = 0; s < op->spatial_size; s++) {
                    output[offset] = g * (input[offset] - mean) * inv_std + b;
                    offset++;
                }
            }
        }
        return;
    }

    memset(op->avg, 0, (size_t)op->channels * sizeof(float));
    memset(op->var, 0, (size_t)op->channels * sizeof(float));

    register int i, p, c;
    register int offset = 0;

    for (p = 0; p < op->batchsize; p++) {
        for (c = 0; c < op->channels; c++) {
            for (i = 0; i < op->spatial_size; i++) {
                op->avg[c] += input[offset++];
            }
        }
    }
    offset = 0;
    register float factor = 1.0f / (op->batchsize * op->spatial_size);
    for (c = 0; c < op->channels; c++)
        op->avg[c] *= factor;

    register float diff = 0;
    for (p = 0; p < op->batchsize; p++) {
        for (c = 0; c < op->channels; c++) {
            for (i = 0; i < op->spatial_size; i++) {
                diff = input[offset++] - op->avg[c];
                op->var[c] += diff * diff;
            }
        }
    }
    for (c = 0; c < op->channels; c++)
        op->var[c] *= factor;

    // Update the running stats from this batch (EMA). PyTorch stores the
    // UNBIASED batch variance in running_var, so apply Bessel's correction
    // N/(N-1); the batch is still normalised below with the biased var above.
    {
        float N = (float)(op->batchsize * op->spatial_size);
        float bessel = (N > 1.0f) ? N / (N - 1.0f) : 1.0f;
        for (c = 0; c < op->channels; c++) {
            op->running_mean[c] = (1.0f - BN_MOMENTUM) * op->running_mean[c]
                                + BN_MOMENTUM * op->avg[c];
            op->running_var[c]  = (1.0f - BN_MOMENTUM) * op->running_var[c]
                                + BN_MOMENTUM * (op->var[c] * bessel);
        }
    }

    offset = 0;
    register float inv_std;
    for (int n = 0; n < op->batchsize; n++) {
        for (int cc = 0; cc < op->channels; cc++) {
            inv_std = 1.0f / sqrtf(op->var[cc] + EPSILON);
            for (int s = 0; s < op->spatial_size; s++) {
                op->x_norm[offset] = (input[offset] - op->avg[cc]) * inv_std;
                output[offset] = op->gamma[cc] * op->x_norm[offset] + op->beta[cc];
                offset++;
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
    int channels     = op->channels;
    int spatial_size = op->spatial_size;
    float M = (float)(op->batchsize * spatial_size);

    for (int c = 0; c < channels; c++) {
        op->d_gamma[c] = 0.0f;
        op->d_beta[c]  = 0.0f;
    }

    // dL/dgamma_c = sum over batch AND spatial of (d_output * x_norm), then
    // averaged over the batch only. cross_entropy_loss emits a per-sample
    // gradient with no 1/B factor, so — exactly like the conv and fc kernels —
    // this divides by batchsize. Dividing by M (= batchsize * spatial) instead
    // would shrink the gradient by a further factor of spatial_size, which for
    // the conv BNs (spatial 1024 / 256) leaves gamma and beta effectively frozen.
    register int offset = 0;
    for (int n = 0; n < op->batchsize; n++) {
        for (int c = 0; c < channels; c++) {
            for (int s = 0; s < spatial_size; s++) {
                op->d_gamma[c] += op->x_norm[offset] * op->d_output[offset];
                offset++;
            }
        }
    }

    offset = 0;
    for (int n = 0; n < op->batchsize; n++) {
        for (int c = 0; c < channels; c++) {
            for (int s = 0; s < spatial_size; s++) {
                op->d_beta[c] += op->d_output[offset++];
            }
        }
    }

    float *dxnorm = bn_dxnorm_scratch;
    // S1[c] and S2[c] accumulate per-channel sums; use BN_MAX_CHANNELS
    float S1[BN_MAX_CHANNELS];
    float S2[BN_MAX_CHANNELS];
    memset(S1, 0, channels * sizeof(float));
    memset(S2, 0, channels * sizeof(float));

    offset = 0;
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

void batch_norm_op_backward_input_only(batch_norm_op *op)
{
    int channels     = op->channels;
    int spatial_size = op->spatial_size;
    float M = (float)(op->batchsize * spatial_size);

    float *dxnorm = bn_dxnorm_scratch;
    float S1[BN_MAX_CHANNELS];
    float S2[BN_MAX_CHANNELS];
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

void batchnorm_reset_running_stats(void)
{
    struct { float *mean; float *var; int n; } bn[] = {
        { bn1_run_mean_buf, bn1_run_var_buf, BN1_CHANNELS },
        { bn2_run_mean_buf, bn2_run_var_buf, BN2_CHANNELS },
        { bn3_run_mean_buf, bn3_run_var_buf, BN3_CHANNELS },
        { bn4_run_mean_buf, bn4_run_var_buf, BN4_CHANNELS },
        { bn5_run_mean_buf, bn5_run_var_buf, BN5_CHANNELS },
    };
    for (int k = 0; k < 5; k++) {
        for (int c = 0; c < bn[k].n; c++) {
            bn[k].mean[c] = 0.0f;
            bn[k].var[c]  = 1.0f;
        }
    }
}
