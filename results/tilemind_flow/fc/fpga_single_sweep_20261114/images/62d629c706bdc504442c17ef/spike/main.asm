
/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/artifacts/fc/fpga_single_sweep_20261114/images/62d629c706bdc504442c17ef/spike/study.elf:	file format elf64-littleriscv

Disassembly of section .text.main:

0000000080033bf4 <main>:
80033bf4: 1101         	addi	sp, sp, -0x20
80033bf6: ec06         	sd	ra, 0x18(sp)
80033bf8: e822         	sd	s0, 0x10(sp)
80033bfa: e426         	sd	s1, 0x8(sp)
80033bfc: 4301         	li	t1, 0x0
80033bfe: 4581         	li	a1, 0x0
80033c00: 00034517     	auipc	a0, 0x34
80033c04: 53ed         	li	t2, -0x5
80033c06: ba2e9637     	lui	a2, 0xba2e9
80033c0a: 46ad         	li	a3, 0xb
80033c0c: 50050893     	addi	a7, a0, 0x500
80033c10: ba360793     	addi	a5, a2, -0x45d
80033c14: 1782         	slli	a5, a5, 0x20
80033c16: 02000813     	li	a6, 0x20
80033c1a: 82c6         	mv	t0, a7
80033c1c: 00b59513     	slli	a0, a1, 0xb
80033c20: 9546         	add	a0, a0, a7
80033c22: 7ff50493     	addi	s1, a0, 0x7ff
80033c26: 0485         	addi	s1, s1, 0x1
80033c28: 871a         	mv	a4, t1
80033c2a: 861e         	mv	a2, t2
80033c2c: 8416         	mv	s0, t0
80033c2e: 02071513     	slli	a0, a4, 0x20
80033c32: 02f53533     	mulhu	a0, a0, a5
80033c36: 910d         	srli	a0, a0, 0x23
80033c38: 02d50533     	mul	a0, a0, a3
80033c3c: 40a6053b     	subw	a0, a2, a0
80033c40: d00577d3     	fcvt.s.w	fa5, a0
80033c44: 00f42027     	fsw	fa5, 0x0(s0)
80033c48: 0411         	addi	s0, s0, 0x4
80033c4a: 060d         	addi	a2, a2, 0x3
80033c4c: 070d         	addi	a4, a4, 0x3
80033c4e: fe9410e3     	bne	s0, s1, 0x80033c2e <main+0x3a>
80033c52: 0585         	addi	a1, a1, 0x1
80033c54: 7ff28293     	addi	t0, t0, 0x7ff
80033c58: 039d         	addi	t2, t2, 0x7
80033c5a: 0285         	addi	t0, t0, 0x1
80033c5c: 031d         	addi	t1, t1, 0x7
80033c5e: fb059fe3     	bne	a1, a6, 0x80033c1c <main+0x28>
80033c62: 4301         	li	t1, 0x0
80033c64: 4e01         	li	t3, 0x0
80033c66: 00044517     	auipc	a0, 0x44
80033c6a: 53e9         	li	t2, -0x6
80033c6c: 19000813     	li	a6, 0x190
80033c70: 4ec4f637     	lui	a2, 0x4ec4f
80033c74: 4735         	li	a4, 0xd
80033c76: 49a50293     	addi	t0, a0, 0x49a
80033c7a: c4f60493     	addi	s1, a2, -0x3b1
80033c7e: 1482         	slli	s1, s1, 0x20
80033c80: 02000893     	li	a7, 0x20
80033c84: 8696         	mv	a3, t0
80033c86: 030e0533     	mul	a0, t3, a6
80033c8a: 9516         	add	a0, a0, t0
80033c8c: 19050413     	addi	s0, a0, 0x190
80033c90: 859a         	mv	a1, t1
80033c92: 861e         	mv	a2, t2
80033c94: 87b6         	mv	a5, a3
80033c96: 02059513     	slli	a0, a1, 0x20
80033c9a: 02953533     	mulhu	a0, a0, s1
80033c9e: 9109         	srli	a0, a0, 0x22
80033ca0: 02e50533     	mul	a0, a0, a4
80033ca4: 40a6053b     	subw	a0, a2, a0
80033ca8: d00577d3     	fcvt.s.w	fa5, a0
80033cac: 00f7a027     	fsw	fa5, 0x0(a5)
80033cb0: 0791         	addi	a5, a5, 0x4
80033cb2: 060d         	addi	a2, a2, 0x3
80033cb4: 058d         	addi	a1, a1, 0x3
80033cb6: fe8790e3     	bne	a5, s0, 0x80033c96 <main+0xa2>
80033cba: 0e05         	addi	t3, t3, 0x1
80033cbc: 19068693     	addi	a3, a3, 0x190
80033cc0: 0395         	addi	t2, t2, 0x5
80033cc2: 0315         	addi	t1, t1, 0x5
80033cc4: fd1e11e3     	bne	t3, a7, 0x80033c86 <main+0x92>
80033cc8: 00002517     	auipc	a0, 0x2
80033ccc: 4996b5b7     	lui	a1, 0x4996b
80033cd0: 43850513     	addi	a0, a0, 0x438
80033cd4: 43858593     	addi	a1, a1, 0x438
80033cd8: 00032637     	lui	a2, 0x32
80033cdc: 962a         	add	a2, a2, a0
80033cde: c10c         	sw	a1, 0x0(a0)
80033ce0: 0511         	addi	a0, a0, 0x4
80033ce2: fec51ee3     	bne	a0, a2, 0x80033cde <main+0xea>
80033ce6: 0ff0000f     	fence
80033cea: c00024f3     	rdcycle	s1
80033cee: 00000097     	auipc	ra, 0x0
80033cf2: 090080e7     	jalr	0x90(ra) <fc2_dweights_v1024_m1_uk15_uvi2_up2_db>
80033cf6: 4401         	li	s0, 0x0
80033cf8: fffcd517     	auipc	a0, 0xfffcd
80033cfc: 00002597     	auipc	a1, 0x2
80033d00: 0ff0000f     	fence
80033d04: c0002673     	rdcycle	a2
80033d08: a0850513     	addi	a0, a0, -0x5f8
80033d0c: 40458593     	addi	a1, a1, 0x404
80033d10: 000326b7     	lui	a3, 0x32
80033d14: 96aa         	add	a3, a3, a0
80033d16: 0005a787     	flw	fa5, 0x0(a1)
80033d1a: 00052707     	flw	fa4, 0x0(a0)
80033d1e: 0511         	addi	a0, a0, 0x4
80033d20: a0e7a753     	feq.s	a4, fa5, fa4
80033d24: 00174713     	xori	a4, a4, 0x1
80033d28: 943a         	add	s0, s0, a4
80033d2a: 0591         	addi	a1, a1, 0x4
80033d2c: fed515e3     	bne	a0, a3, 0x80033d16 <main+0x122>
80033d30: 8e05         	sub	a2, a2, s1
80033d32: fffcc517     	auipc	a0, 0xfffcc
80033d36: 46e5         	li	a3, 0x19
80033d38: 58850513     	addi	a0, a0, 0x588
80033d3c: 06ae         	slli	a3, a3, 0xb
80033d3e: 4581         	li	a1, 0x0
80033d40: 8722         	mv	a4, s0
80033d42: fffff097     	auipc	ra, 0xfffff
80033d46: 0bc080e7     	jalr	0xbc(ra) <_tbss_end+0xfffb7afe>
80033d4a: 008034b3     	snez	s1, s0
80033d4e: e411         	bnez	s0, 0x80033d5a <main+0x166>
80033d50: fffcc517     	auipc	a0, 0xfffcc
80033d54: 56550593     	addi	a1, a0, 0x565
80033d58: a029         	j	0x80033d62 <main+0x16e>
80033d5a: fffcc517     	auipc	a0, 0xfffcc
80033d5e: 55650593     	addi	a1, a0, 0x556
80033d62: fffcc517     	auipc	a0, 0xfffcc
80033d66: 59950513     	addi	a0, a0, 0x599
80033d6a: fffff097     	auipc	ra, 0xfffff
80033d6e: 094080e7     	jalr	0x94(ra) <_tbss_end+0xfffb7afe>
80033d72: 8526         	mv	a0, s1
80033d74: 60e2         	ld	ra, 0x18(sp)
80033d76: 6442         	ld	s0, 0x10(sp)
80033d78: 64a2         	ld	s1, 0x8(sp)
80033d7a: 6105         	addi	sp, sp, 0x20
80033d7c: 8082         	ret
