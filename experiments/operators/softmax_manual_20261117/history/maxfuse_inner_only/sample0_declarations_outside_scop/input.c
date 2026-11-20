#include <math.h>

static float cross_entropy_loss(float *delta_preds, const float *preds,
                                const int *labels, int units, int BATCH_SIZE)
{
    float ce_loss = 0.0f;
    const float inv_batch = 1.0f / (float)BATCH_SIZE;

    float max_val = preds[0];
    float esum = 0.0f;
    float softmax_i;
    #pragma scop


        for (int i = 0; i < units; i++)
            esum += expf(preds[i + 0] - max_val);

        ce_loss += -logf(expf(preds[labels[0] + 0] - max_val) / esum);

        for (int i = 0; i < units; i++) {
            softmax_i = expf(preds[i + 0] - max_val) / esum;
            delta_preds[0 + i] =
                (softmax_i - (i == labels[0] ? 1.0f : 0.0f)) * inv_batch;
        }
    

    #pragma endscop
    return ce_loss / BATCH_SIZE;
}
