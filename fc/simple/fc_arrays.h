// Arrays of the fc1 kernels (MiniVGGNet "full": in 4096, out 512, batch 32), fp32.
// Names as in the Pluto inputs: forward a, b, bias, c; dWeights input, d_output, d_weights.
#ifndef FC_ARRAYS_H
#define FC_ARRAYS_H

#define FC_B 32
#define FC_IN 4096
#define FC_OUT 512

extern float a[FC_B][FC_IN];          // forward input  [batch][in]
extern float b[FC_IN][FC_OUT];        // weights        [in][out]
extern float bias[FC_OUT];
extern float c[FC_B][FC_OUT];         // forward output [batch][out]
extern float input[FC_B][FC_IN];      // dW: layer input [batch][in], read transposed
extern float d_output[FC_B][FC_OUT];
extern float d_weights[FC_IN][FC_OUT];
// dW fused with the momentum-SGD update (dwu_maxfuse): fc1 weights, momentum, learning rate.
extern float w[FC_IN][FC_OUT];
extern float v[FC_IN][FC_OUT];
extern float g_lr;

#endif
