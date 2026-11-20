//
// File:        rng_spike.c
// Description: Minimal rand()/srand() for the bare-metal Spike build.
//
// The Spike link is -nostdlib, so newlib's rand/srand are unavailable. The
// training path genuinely needs a PRNG (dropout masks, dataset shuffle, weight
// init, augmentation), so provide a small deterministic LCG. Guarded by SPIKE so
// the native (newlib) build keeps the standard-library versions.
//
// pluto_work/conv/vggnet_fwd: newlib's own sequence (the FPGA build links
// newlib's rand), so Spike sees exactly the data of the board runs:
//   srand: next = (uint32_t)seed;  rand: next = next * 6364136223846793005 + 1,
//   return (next >> 32) & 0x7fffffff.
//
#ifdef SPIKE

static unsigned long long __rng_state = 1ULL;

void srand(unsigned int seed)
{
    __rng_state = (unsigned long long)seed;
}

int rand(void)
{
    __rng_state = __rng_state * 6364136223846793005ULL + 1ULL;
    return (int)((__rng_state >> 32) & 0x7fffffffULL);
}

#endif // SPIKE
