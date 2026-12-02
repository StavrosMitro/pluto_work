/* Isolated Spike runtime. No board MMIO; integer-only printf is linked. */
#include <stdint.h>
#include "printf.h"
extern volatile uint64_t tohost;
void spike_exit(unsigned long code) {
  __asm__ volatile("fence" ::: "memory");
  tohost = (code << 1) | 1;
  for (;;) {}
}
void spike_trap_report(unsigned long cause, unsigned long pc, unsigned long value) {
  printf("SPIKE_TRAP cause=%lu pc=0x%lx mtval=0x%lx\n",cause,pc,value);
}
