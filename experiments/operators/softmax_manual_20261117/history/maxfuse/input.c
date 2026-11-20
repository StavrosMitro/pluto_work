#include <math.h>

static float cross_entropy_loss(float *delta_preds, const float *preds,
                                const int *labels, int units, int BATCH_SIZE)
{
    float ce_loss = 0.0f;
    const float inv_batch = 1.0f / (float)BATCH_SIZE;

    #pragma scop
    for (int p = 0; p < BATCH_SIZE; p++) {
        float max_val = preds[p * units];
        for (int i = 1; i < units; i++)
            if (preds[i + p * units] > max_val) max_val = preds[i + p * units];

        float esum = 0.0f;
        for (int i = 0; i < units; i++)
            esum += expf(preds[i + p * units] - max_val);

        ce_loss += -logf(expf(preds[labels[p] + p * units] - max_val) / esum);

        for (int i = 0; i < units; i++) {
            float softmax_i = expf(preds[i + p * units] - max_val) / esum;
            delta_preds[p * units + i] =
                (softmax_i - (i == labels[p] ? 1.0f : 0.0f)) * inv_batch;
        }
    }

    #pragma endscop
    return ce_loss / BATCH_SIZE;
}
