#include <math.h>
typedef struct nonlinear_op {float *input;float *d_input;float *output;float *d_output;int units;short batchsize;} nonlinear_op;
void softmax_op_forward(nonlinear_op *op)
{
    register float *input  = op->input;
    register float *output = op->output;
    for (int p = 0; p < op->batchsize; p++)
    {
        register float esum=0;
        for (int i = 0; i < op->units; i++)
            esum += exp(*(input++));
        for (int i = 0; i < op->units; i++)
            *(output++) = exp(op->input[i + p * op->units]) / esum;
    }
}
void softmax_op_backward(nonlinear_op *op)
{
    for (int i = 0; i < op->units; i++)
    {
        for (int j = 0; j < op->units; j++)
        {
            if (i==j) {
                op->d_input[j] += op->d_output[j] * (1 - op->d_output[i]);
            }else {
                op->d_input[j] -= op->d_output[j] * op->d_output[i];
            }
        }
    }
    for (int i = 0; i < op->units; i++)
        op->d_input[i] /= op->units;
}
