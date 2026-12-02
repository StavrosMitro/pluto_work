#include "baseline_simple.c"
float run_rvv_memory(float *delta, const float *input, const int *labels, int units, int batch) { return cross_entropy_loss(delta, input, labels, units, batch); }
