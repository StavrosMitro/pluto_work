//
// File:        fc_layer.h
// Description: interface of full connected layer
// Author:      Haris Wang
//
// #include <stdlib.h>

#ifndef FC_LAYER_H
#define FC_LAYER_H

#ifndef ALEXNET_STATIC_MAX_BATCH
#define ALEXNET_STATIC_MAX_BATCH 400
#endif

// fc1 takes the flattened pool2 output: C2_CHANNELS * 8 * 8.
// At alpha=1 (C2=64) that is 4096, which sets the bound here.
#define FC_MAX_IN_UNITS 4096
#define FC_MAX_INTERNAL 64

typedef struct fc_op {
    float *input;   float *d_input;
    float *output;  float *d_output;
    float *weights; float *d_weights;
    float *bias;    float *d_bias;
    int in_units, out_units;

    short batchsize;
    short layer_id;
} fc_op;


void fc_op_forward(fc_op *op);
void fc_op_backward(fc_op *op);
void fc_op_backward_full(fc_op *op);
void fc_op_backward_input_only(fc_op *op);

void calloc_fc_weights(fc_op *op);
void free_fc_weights(fc_op *op);

void calloc_fc_dweights(fc_op *op);
void free_fc_dweights(fc_op *op);

void load_fc_weights(fc_op *op, float *w_array, float *b_array);
void save_fc_weights(fc_op *op );

#endif // FC_LAYER_H
