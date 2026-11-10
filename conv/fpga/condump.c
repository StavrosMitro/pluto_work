// condump: print the CVA6/Ara DDR console buffer and the result registers, for
// the ZCU102 PS Linux (aarch64). The same memory and the same access as
// k4_console.sh / devmem (mmap of /dev/mem with O_SYNC, 32-bit reads), in one
// process instead of one devmem per word.
//
//   condump            -> stdout: the register lines, then the console text
//
// Build (host): aarch64-linux-gnu-gcc -O2 -static -o condump condump.c

#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/mman.h>
#include <unistd.h>

#define BASE 0x50000000UL
#define CON_LEN_OFF 0x4UL
#define CON_BUF_OFF 0x2000UL
#define MAX_CON (16UL << 20) // the console buffer is 16 MB
#define SENTINEL 0x5FFFF010UL

static volatile uint32_t *map(int fd, unsigned long addr, unsigned long len, void **base, size_t *mlen)
{
    unsigned long pg = (unsigned long)sysconf(_SC_PAGESIZE);
    unsigned long start = addr & ~(pg - 1);
    *mlen = (len + (addr - start) + pg - 1) & ~(pg - 1);
    *base = mmap(NULL, *mlen, PROT_READ, MAP_SHARED, fd, (off_t)start);
    if (*base == MAP_FAILED)
        return NULL;
    return (volatile uint32_t *)((char *)*base + (addr - start));
}

int main(void)
{
    int fd = open("/dev/mem", O_RDONLY | O_SYNC);
    if (fd < 0) {
        perror("open /dev/mem");
        return 1;
    }
    void *b0, *b1;
    size_t l0, l1;
    volatile uint32_t *regs = map(fd, BASE, 0x100, &b0, &l0);
    volatile uint32_t *sent = map(fd, SENTINEL, 4, &b1, &l1);
    if (!regs || !sent) {
        perror("mmap");
        return 1;
    }
    uint32_t n = regs[CON_LEN_OFF / 4];
    printf("sentinel 0x%08X\nbytes %u\ntrap_flag 0x%08X\nmcause 0x%08X\nmepc 0x%08X\nmtval 0x%08X\n", sent[0], n,
           regs[0x50 / 4], regs[0x40 / 4], regs[0x48 / 4], regs[0x4C / 4]);
    if (n > MAX_CON)
        n = MAX_CON;
    void *b2;
    size_t l2;
    volatile uint32_t *buf = map(fd, BASE + CON_BUF_OFF, n + 4, &b2, &l2);
    if (!buf) {
        perror("mmap console");
        return 1;
    }
    printf("=== console: %u bytes ===\n", n);
    for (uint32_t i = 0; i < n; i += 4) {
        uint32_t w = buf[i / 4];
        for (uint32_t k = 0; k < 4 && i + k < n; ++k)
            putchar((int)((w >> (8 * k)) & 0xFF));
    }
    printf("\n=== end (%u bytes) ===\n", n);
    return 0;
}
