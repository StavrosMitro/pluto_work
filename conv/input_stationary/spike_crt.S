.section .text.init
.globl _start
_start:
  .option push
  .option norelax
  la gp, __global_pointer$
  .option pop
  la sp, _end
  li t0, 131072
  add sp, sp, t0
  andi sp, sp, -16
  li t0, 0x6600
  csrs mstatus, t0
  csrwi fcsr, 0
  la t0, spike_trap
  csrw mtvec, t0
  call main
  call spike_exit
1: j 1b
.balign 4
spike_trap:
  csrr a0, mcause
  csrr a1, mepc
  csrr a2, mtval
  call spike_trap_report
  li a0, 250
  call spike_exit
2: j 2b
.section .tohost,"aw",@progbits
.balign 64
.globl tohost
tohost: .dword 0
.balign 64
.globl fromhost
fromhost: .dword 0
