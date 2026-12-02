#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <printf.h>
void exp_intrinsic(float *, const float *, size_t);
void exp_assembly_under_test(float *, const float *, size_t);
static float input[4097], expected[4097], actual[4097];
static uint32_t bits(float value)
{
    uint32_t result;
    memcpy(&result, &value, 4);
    return result;
}
int run_exp_parity(void)
{
    const uint32_t corner[] = {
        0x00000000, 0x80000000, 0x7f800000, 0xff800000,
        0x7fc00001, 0x7fa00001, 0xffc12345, 0x7f7fffff,
        0xff7fffff, 0x00000001, 0x80000001, 0x3f800000,
        0xbf800000, 0x42b0c0a4, 0x42b0c0a5, 0x42b0c0a6,
        0xc2b0c0a4, 0xc2b0c0a5, 0xc2b0c0a6
    };
    const size_t sizes[] = {1, 7, 16, 17, 31, 32, 33, 63, 64, 65, 99, 100,
                            127, 128, 129, 257, 1025, 4097};
    uint32_t random = 0x12345678;
    for (size_t i = 0; i < 4097; i++) {
        random ^= random << 13;
        random ^= random >> 17;
        random ^= random << 5;
        uint32_t pattern = i < sizeof(corner) / sizeof(corner[0]) ? corner[i] : random;
        memcpy(input + i, &pattern, 4);
        if (i >= sizeof(corner) / sizeof(corner[0]) && i % 3 == 0)
            input[i] = (float)((int)(random % 16385) - 8192) * 0.03125f;
    }
    unsigned long saved_frm;
    asm volatile("csrr %0, frm" : "=r"(saved_frm));
    int failed = 0;
    for (unsigned long mode = 0; mode < 5; mode++) {
        asm volatile("csrw frm, %0" :: "r"(mode) : "memory");
        int bad = 0, flags_bad = 0;
        for (size_t s = 0; s < sizeof(sizes) / sizeof(sizes[0]); s++) {
            unsigned long oracle_flags, assembly_flags;
            asm volatile("csrw fflags, zero" ::: "memory");
            exp_intrinsic(expected, input, sizes[s]);
            asm volatile("csrr %0, fflags" : "=r"(oracle_flags));
            asm volatile("csrw fflags, zero" ::: "memory");
            exp_assembly_under_test(actual, input, sizes[s]);
            asm volatile("csrr %0, fflags" : "=r"(assembly_flags));
            flags_bad += oracle_flags != assembly_flags;
            for (size_t i = 0; i < sizes[s]; i++) {
                if (bits(actual[i]) != bits(expected[i])) {
                    if (bad == 0)
                        printf_("EXP_FIRST_FAIL mode=%lu n=%lu lane=%lu input=%08x got=%08x want=%08x\n",
                                mode, (unsigned long)sizes[s], (unsigned long)i,
                                bits(input[i]), bits(actual[i]), bits(expected[i]));
                    bad++;
                }
            }
        }
        printf_("EXP_PARITY mode=%lu cases=18 bad=%d flags_bad=%d\n", mode, bad, flags_bad);
        failed += bad + flags_bad;
    }
    asm volatile("csrw frm, %0" :: "r"(saved_frm) : "memory");
    printf_("EXP_INTRINSIC_PARITY %s\n", failed ? "FAIL" : "PASS");
    return failed != 0;
}
