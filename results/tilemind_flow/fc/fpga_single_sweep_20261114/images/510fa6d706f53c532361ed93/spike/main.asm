
/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/artifacts/fc/fpga_single_sweep_20261114/images/510fa6d706f53c532361ed93/spike/study.elf:	file format elf64-littleriscv

Disassembly of section .text.main:

0000000080801bf4 <main>:
80801bf4: 1101         	addi	sp, sp, -0x20
80801bf6: ec06         	sd	ra, 0x18(sp)
80801bf8: e822         	sd	s0, 0x10(sp)
80801bfa: e426         	sd	s1, 0x8(sp)
80801bfc: 4301         	li	t1, 0x0
80801bfe: 4e01         	li	t3, 0x0
80801c00: 00802517     	auipc	a0, 0x802
80801c04: 53ed         	li	t2, -0x5
80801c06: 6891         	lui	a7, 0x4
80801c08: ba2e9637     	lui	a2, 0xba2e9
80801c0c: 472d         	li	a4, 0xb
80801c0e: 50050293     	addi	t0, a0, 0x500
80801c12: ba360493     	addi	s1, a2, -0x45d
80801c16: 1482         	slli	s1, s1, 0x20
80801c18: 02000813     	li	a6, 0x20
80801c1c: 8416         	mv	s0, t0
80801c1e: 00ee1513     	slli	a0, t3, 0xe
80801c22: 9516         	add	a0, a0, t0
80801c24: 011506b3     	add	a3, a0, a7
80801c28: 859a         	mv	a1, t1
80801c2a: 861e         	mv	a2, t2
80801c2c: 87a2         	mv	a5, s0
80801c2e: 02059513     	slli	a0, a1, 0x20
80801c32: 02953533     	mulhu	a0, a0, s1
80801c36: 910d         	srli	a0, a0, 0x23
80801c38: 02e50533     	mul	a0, a0, a4
80801c3c: 40a6053b     	subw	a0, a2, a0
80801c40: d00577d3     	fcvt.s.w	fa5, a0
80801c44: 00f7a027     	fsw	fa5, 0x0(a5)
80801c48: 0791         	addi	a5, a5, 0x4
80801c4a: 060d         	addi	a2, a2, 0x3
80801c4c: 058d         	addi	a1, a1, 0x3
80801c4e: fed790e3     	bne	a5, a3, 0x80801c2e <main+0x3a>
80801c52: 0e05         	addi	t3, t3, 0x1
80801c54: 9446         	add	s0, s0, a7
80801c56: 039d         	addi	t2, t2, 0x7
80801c58: 031d         	addi	t1, t1, 0x7
80801c5a: fd0e12e3     	bne	t3, a6, 0x80801c1e <main+0x2a>
80801c5e: 4301         	li	t1, 0x0
80801c60: 4581         	li	a1, 0x0
80801c62: 00882517     	auipc	a0, 0x882
80801c66: 53e9         	li	t2, -0x6
80801c68: 4ec4f637     	lui	a2, 0x4ec4f
80801c6c: 46b5         	li	a3, 0xd
80801c6e: 49e50893     	addi	a7, a0, 0x49e
80801c72: c4f60793     	addi	a5, a2, -0x3b1
80801c76: 1782         	slli	a5, a5, 0x20
80801c78: 02000813     	li	a6, 0x20
80801c7c: 82c6         	mv	t0, a7
80801c7e: 00b59513     	slli	a0, a1, 0xb
80801c82: 9546         	add	a0, a0, a7
80801c84: 7ff50493     	addi	s1, a0, 0x7ff
80801c88: 0485         	addi	s1, s1, 0x1
80801c8a: 871a         	mv	a4, t1
80801c8c: 861e         	mv	a2, t2
80801c8e: 8416         	mv	s0, t0
80801c90: 02071513     	slli	a0, a4, 0x20
80801c94: 02f53533     	mulhu	a0, a0, a5
80801c98: 9109         	srli	a0, a0, 0x22
80801c9a: 02d50533     	mul	a0, a0, a3
80801c9e: 40a6053b     	subw	a0, a2, a0
80801ca2: d00577d3     	fcvt.s.w	fa5, a0
80801ca6: 00f42027     	fsw	fa5, 0x0(s0)
80801caa: 0411         	addi	s0, s0, 0x4
80801cac: 060d         	addi	a2, a2, 0x3
80801cae: 070d         	addi	a4, a4, 0x3
80801cb0: fe9410e3     	bne	s0, s1, 0x80801c90 <main+0x9c>
80801cb4: 0585         	addi	a1, a1, 0x1
80801cb6: 7ff28293     	addi	t0, t0, 0x7ff
80801cba: 0395         	addi	t2, t2, 0x5
80801cbc: 0285         	addi	t0, t0, 0x1
80801cbe: 0315         	addi	t1, t1, 0x5
80801cc0: fb059fe3     	bne	a1, a6, 0x80801c7e <main+0x8a>
80801cc4: 00002517     	auipc	a0, 0x2
80801cc8: 4996b5b7     	lui	a1, 0x4996b
80801ccc: 43c50513     	addi	a0, a0, 0x43c
80801cd0: 43858593     	addi	a1, a1, 0x438
80801cd4: 00800637     	lui	a2, 0x800
80801cd8: 962a         	add	a2, a2, a0
80801cda: c10c         	sw	a1, 0x0(a0)
80801cdc: 0511         	addi	a0, a0, 0x4
80801cde: fec51ee3     	bne	a0, a2, 0x80801cda <main+0xe6>
80801ce2: 0ff0000f     	fence
80801ce6: c00024f3     	rdcycle	s1
80801cea: 00000097     	auipc	ra, 0x0
80801cee: 090080e7     	jalr	0x90(ra) <fc1_dweights_v4096_m1_uk10_uvi3_up2_db>
80801cf2: 4401         	li	s0, 0x0
80801cf4: ff7ff517     	auipc	a0, 0xff7ff
80801cf8: 00002597     	auipc	a1, 0x2
80801cfc: 0ff0000f     	fence
80801d00: c0002673     	rdcycle	a2
80801d04: a0c50513     	addi	a0, a0, -0x5f4
80801d08: 40858593     	addi	a1, a1, 0x408
80801d0c: 008006b7     	lui	a3, 0x800
80801d10: 96aa         	add	a3, a3, a0
80801d12: 0005a787     	flw	fa5, 0x0(a1)
80801d16: 00052707     	flw	fa4, 0x0(a0)
80801d1a: 0511         	addi	a0, a0, 0x4
80801d1c: a0e7a753     	feq.s	a4, fa5, fa4
80801d20: 00174713     	xori	a4, a4, 0x1
80801d24: 943a         	add	s0, s0, a4
80801d26: 0591         	addi	a1, a1, 0x4
80801d28: fed515e3     	bne	a0, a3, 0x80801d12 <main+0x11e>
80801d2c: 8e05         	sub	a2, a2, s1
80801d2e: ff7fe517     	auipc	a0, 0xff7fe
80801d32: 58c50513     	addi	a0, a0, 0x58c
80801d36: 002006b7     	lui	a3, 0x200
80801d3a: 4581         	li	a1, 0x0
80801d3c: 8722         	mv	a4, s0
80801d3e: fffff097     	auipc	ra, 0xfffff
80801d42: 0c0080e7     	jalr	0xc0(ra) <_tbss_end+0xff76ccfe>
80801d46: 008034b3     	snez	s1, s0
80801d4a: e411         	bnez	s0, 0x80801d56 <main+0x162>
80801d4c: ff7fe517     	auipc	a0, 0xff7fe
80801d50: 56950593     	addi	a1, a0, 0x569
80801d54: a029         	j	0x80801d5e <main+0x16a>
80801d56: ff7fe517     	auipc	a0, 0xff7fe
80801d5a: 55a50593     	addi	a1, a0, 0x55a
80801d5e: ff7fe517     	auipc	a0, 0xff7fe
80801d62: 59d50513     	addi	a0, a0, 0x59d
80801d66: fffff097     	auipc	ra, 0xfffff
80801d6a: 098080e7     	jalr	0x98(ra) <_tbss_end+0xff76ccfe>
80801d6e: 8526         	mv	a0, s1
80801d70: 60e2         	ld	ra, 0x18(sp)
80801d72: 6442         	ld	s0, 0x10(sp)
80801d74: 64a2         	ld	s1, 0x8(sp)
80801d76: 6105         	addi	sp, sp, 0x20
80801d78: 8082         	ret
