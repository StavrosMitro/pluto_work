#include <stddef.h>

void sum_rows(const float *values, float *sums, float *work,
              size_t rows, size_t columns, size_t tile, int pairwise)
{
    for (size_t row = 0; row < rows; ++row) {
        const float *source = values + row * columns;
        float acc = 0.0f;
        for (size_t start = 0; start < columns; start += tile) {
            size_t remaining = columns - start;
            size_t count = remaining < tile ? remaining : tile;
            if (pairwise) {
                for (size_t i = 0; i < count; ++i)
                    work[i] = source[start + i];
                while (count > 1) {
                    size_t pairs = count / 2;
                    for (size_t i = 0; i < pairs; ++i)
                        work[i] = work[2 * i] + work[2 * i + 1];
                    if (count % 2)
                        work[pairs] = work[count - 1];
                    count = pairs + count % 2;
                }
                acc += work[0];
            } else {
                for (size_t i = 0; i < count; ++i)
                    acc += source[start + i];
            }
        }
        sums[row] = acc;
    }
}
