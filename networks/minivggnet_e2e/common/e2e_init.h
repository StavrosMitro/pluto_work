// Deterministic, layout-independent init and masks of the end-to-end MiniVGGNet (batch 32).
// Header-only and portable (host reference and Spike/FPGA build use the same code): all values are a
// function of the LOGICAL index, never of the memory layout.
#ifndef E2E_INIT_H
#define E2E_INIT_H
#include <stdint.h>
#include <math.h>

static inline uint64_t e2e_hash(uint64_t seed, uint64_t idx)
{
    uint64_t z = seed * 0x9E3779B97F4A7C15ull + idx * 0xD1B54A32D192ED03ull + 0x8CB92BA72F3D8DD7ull;
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
    return z ^ (z >> 31);
}
// uniform in [0,1), 24 bits
static inline float e2e_u01(uint64_t seed, uint64_t idx) { return (float)(uint32_t)(e2e_hash(seed, idx) >> 40) * (1.0f / 16777216.0f); }
// He-uniform: U(-limit, limit), limit = sqrt(6 / fan_in)
static inline float e2e_he(uint64_t seed, uint64_t idx, int fan_in)
{
    return (2.0f * e2e_u01(seed, idx) - 1.0f) * sqrtf(6.0f / (float)fan_in);
}
// inverted dropout: mask value is 1/keep or 0
static inline float e2e_mask(uint64_t seed, uint64_t idx, float keep) { return e2e_u01(seed, idx) < keep ? 1.0f / keep : 0.0f; }

enum { E2E_SEED_CONV1 = 1, E2E_SEED_CONV2, E2E_SEED_CONV3, E2E_SEED_CONV4, E2E_SEED_FC1, E2E_SEED_FC2,
       E2E_SEED_DROP1 = 11, E2E_SEED_DROP2, E2E_SEED_DROPFC };
#define E2E_BATCH 32
#define E2E_NSAMP 256
#define E2E_KEEP1 0.75f
#define E2E_KEEP2 0.75f
#define E2E_KEEPFC 0.5f
#endif
