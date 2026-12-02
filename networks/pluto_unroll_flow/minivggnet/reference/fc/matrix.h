//
// File:        matrix.h
// Description: interface of matrix computation
// Author:      Haris Wang
//
#ifndef MATRIX_H
#define MATRIX_H

#include <stddef.h>

void matrix_multiply(const float *a, const float *b, float *c, const int M, const int N, const int K);
// Same GEMM, but with an explicit skip threshold on `a`. matrix_multiply()'s
// 1e-5 cutoff is an ABSOLUTE magnitude, so it is only meaningful at the scale
// of the data it was tuned for (forward activations, and gradients in the old
// sum convention). Gradient GEMMs now carry a 1/batchsize factor, so they must
// scale the cutoff to match or they silently drop real contributions.
void matrix_multiply_eps(const float *a, const float *b, float *c, const int M, const int N, const int K, const float eps);
// matrix_transpose() works through a scratch buffer of at least m*n floats for
// the largest matrix it will ever see. The network provides it (static) and
// binds it once at setup; transposing without one is a fatal error.
void matrix_bind_workspace(float *buf, size_t elems);
void matrix_transpose(float *x, int m, int n);

#endif // MATRIX_H
