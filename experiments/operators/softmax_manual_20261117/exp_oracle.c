/* Independent oracle: the exact Ara header supplied by the user. */
#include <stddef.h>
#include <riscv_vector.h>
#define inline static inline __attribute__((always_inline))
#include "ara_exp_reference.h"
#undef inline

void exp_intrinsic(float *output, const float *input, size_t count)
{
    while (count > 0) {
        size_t vl = __riscv_vsetvl_e32m1(count);
        vfloat32m1_t x = __riscv_vle32_v_f32m1(input, vl);
        vfloat32m1_t y = __exp_2xf32(x, vl);
        __riscv_vse32_v_f32m1(output, y, vl);
        input += vl;
        output += vl;
        count -= vl;
    }
}
