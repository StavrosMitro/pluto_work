#include <stdint.h>
#include <string.h>

#include "printf.h"
#include "source.h"

static unsigned long cycles(void)
{
    unsigned long count;
    asm volatile("fence; csrr %0, cycle" : "=r"(count) :: "memory");
    return count;
}

int main(void)
{
    extern char __bss_start[], end[] __asm__("timer");
    for (volatile char *p = __bss_start; p < end; ++p)
        *p = 0;

    initialize_data(0);
    const unsigned long start = cycles();
    kernel();
    const unsigned long elapsed = cycles() - start;

    // Read every output after timing. This checksum is independent of the oracle.
    uint32_t checksum = 2166136261u;
    for (size_t i = 0; i < ND; ++i) {
        const float value = observe(i);
        uint32_t bits;
        memcpy(&bits, &value, sizeof(bits));
        checksum = (checksum ^ bits) * 16777619u;
    }

    printf_("TIMING_ONLY cycles=%lu outputs=%u checksum=%08x\n",
            elapsed, (unsigned)ND, (unsigned)checksum);
    return 0;
}
