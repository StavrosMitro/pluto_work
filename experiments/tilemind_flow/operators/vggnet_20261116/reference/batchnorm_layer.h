//
// File:        batchnorm_layer.h
// Description: interface of the spatial batch normalization layer
//
// A BN layer is a plain op: the network that owns it assigns every buffer it
// touches (gamma/beta, their gradients, avg/var/x_norm and the running stats)
// when it sets the layer up, so this kernel knows nothing about any particular
// architecture. Only the backward scratch is shared, see bn_workspace below.
//
// During training, avg/var are recomputed from the current batch and used to
// normalise it, exactly matching PyTorch's BN train mode. Alongside, an
// exponential moving average of the batch mean/var is kept in running_mean/
// running_var (see BN_MOMENTUM). At inference (is_training == 0) the layer
// normalises with those frozen running stats instead of the batch, so a
// prediction no longer depends on the other samples in its batch and
// single-image inference is well defined.
//
#ifndef BATCHNORM_LAYER_H
#define BATCHNORM_LAYER_H

#include <stdlib.h>
#include <math.h>
#include <stddef.h>

#define EPSILON 0.00001

// EMA weight for the running mean/var update (PyTorch's BatchNorm default):
//   running = (1 - BN_MOMENTUM) * running + BN_MOMENTUM * batch_stat
#define BN_MOMENTUM 0.1f

typedef struct batch_norm_op {
    float *input; float *d_input;
    float *output; float *d_output;
    float *gamma; float *d_gamma;
    float *beta; float *d_beta;

    int units;          // channels * spatial_size
    int channels;
    int spatial_size;
    short batchsize;
    short layer_id;     // informational only (logging); no kernel behaviour depends on it

    float *x_norm;      // [batchsize * units]  normalised input, kept for backward
    float *avg;         // [channels]           batch mean
    float *var;         // [channels]           batch (biased) variance

    // Running (inference-time) statistics: EMA of the per-channel batch mean
    // and unbiased variance, updated every training forward pass and used to
    // normalise when is_training == 0. Persisted in the checkpoint.
    float *running_mean;
    float *running_var;
    short  is_training;   // 1: batch stats + update running; 0: use running
} batch_norm_op;

// Backward scratch shared by every BN layer, provided by the owning network:
//   dxnorm_elems  >= batchsize * units of the widest BN layer
//   max_channels  >= channels of the widest BN layer (s1/s2 hold one float each)
typedef struct bn_workspace {
    float *dxnorm; size_t dxnorm_elems;
    float *s1;     float *s2;     int max_channels;
} bn_workspace;

void batch_norm_bind_workspace(const bn_workspace *ws);

void batch_norm_op_forward(batch_norm_op *op);
void batch_norm_op_backward(batch_norm_op *op);
void batch_norm_op_backward_full(batch_norm_op *op);
void batch_norm_op_backward_input_only(batch_norm_op *op);

void calloc_batchnorm_weights(batch_norm_op *op);
void free_batchnorm_weights(batch_norm_op *op);

void calloc_batchnorm_dweights(batch_norm_op *op);
void free_batchnorm_dweights(batch_norm_op *op);

void load_batchnorm_weights(batch_norm_op *op, const float *gamma_array, const float *beta_array);
void save_batchnorm_weights(batch_norm_op *op);

// Reset one BN layer's running stats to the identity (mean 0, var 1). Call
// before training a fresh net, or after loading a checkpoint that predates
// running stats, so inference-mode BN starts from a neutral state.
void batch_norm_reset_running_stats(batch_norm_op *op);

#endif // BATCHNORM_LAYER_H
