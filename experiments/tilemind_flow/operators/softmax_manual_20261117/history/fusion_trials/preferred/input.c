#include <math.h>
static void sample(float *delta, const float *preds, int label, int units, float inv_batch,
                   float *sum, float *lossbuf, float *maximum)
{
    sum[0] = 0.0f;
    maximum[0] = preds[0];
#pragma scop
    for (int j = 1; j < units; j++)
        maximum[0] = preds[j] > maximum[0] ? preds[j] : maximum[0];
    for (int i = 0; i < units; i++)
        sum[0] += expf(preds[i] - maximum[0]);
    lossbuf[0] = -logf(expf(preds[label] - maximum[0]) / sum[0]);
    for (int i = 0; i < units; i++) {
        delta[i] = (expf(preds[i] - maximum[0]) / sum[0] - (i == label ? 1.0f : 0.0f)) * inv_batch;
    }
#pragma endscop
}
static float cross_entropy_loss(float *delta_preds, const float *preds, const int *labels,
                                int units, int BATCH_SIZE)
{
    float ce_loss = 0.0f;
    const float inv_batch = 1.0f / (float)BATCH_SIZE;
    float sum[1], lossbuf[1], maximum[1];
    for (int p = 0; p < BATCH_SIZE; p++) {
        sample(delta_preds + p * units, preds + p * units, labels[p], units, inv_batch, sum,
               lossbuf, maximum);
        ce_loss += lossbuf[0];
    }
    return ce_loss / BATCH_SIZE;
}
