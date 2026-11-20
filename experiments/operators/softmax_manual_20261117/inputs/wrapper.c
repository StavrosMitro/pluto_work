#include "simple.c"
float run_rvv(float *delta, const float *input, const int *labels, int units, int batch) { return cross_entropy_loss(delta, input, labels, units, batch); }
