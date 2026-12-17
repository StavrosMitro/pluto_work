
/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/artifacts/fc/fpga_single_sweep_20261114/images/ea2a1874401686ab6f578cec/spike/study.elf:	file format elf64-littleriscv

Disassembly of section .text.main:

0000000080011bf4 <main>:
80011bf4: 1101         	addi	sp, sp, -0x20
80011bf6: ec06         	sd	ra, 0x18(sp)
80011bf8: e822         	sd	s0, 0x10(sp)
80011bfa: e426         	sd	s1, 0x8(sp)
80011bfc: 4301         	li	t1, 0x0
80011bfe: 4e01         	li	t3, 0x0
80011c00: 00012517     	auipc	a0, 0x12
80011c04: 53ed         	li	t2, -0x5
80011c06: 6891         	lui	a7, 0x4
80011c08: ba2e9637     	lui	a2, 0xba2e9
80011c0c: 472d         	li	a4, 0xb
80011c0e: 50050293     	addi	t0, a0, 0x500
80011c12: ba360493     	addi	s1, a2, -0x45d
80011c16: 1482         	slli	s1, s1, 0x20
80011c18: 02000813     	li	a6, 0x20
80011c1c: 8416         	mv	s0, t0
80011c1e: 00ee1513     	slli	a0, t3, 0xe
80011c22: 9516         	add	a0, a0, t0
80011c24: 011506b3     	add	a3, a0, a7
80011c28: 859a         	mv	a1, t1
80011c2a: 861e         	mv	a2, t2
80011c2c: 87a2         	mv	a5, s0
80011c2e: 02059513     	slli	a0, a1, 0x20
80011c32: 02953533     	mulhu	a0, a0, s1
80011c36: 910d         	srli	a0, a0, 0x23
80011c38: 02e50533     	mul	a0, a0, a4
80011c3c: 40a6053b     	subw	a0, a2, a0
80011c40: d00577d3     	fcvt.s.w	fa5, a0
80011c44: 00f7a027     	fsw	fa5, 0x0(a5)
80011c48: 0791         	addi	a5, a5, 0x4
80011c4a: 060d         	addi	a2, a2, 0x3
80011c4c: 058d         	addi	a1, a1, 0x3
80011c4e: fed790e3     	bne	a5, a3, 0x80011c2e <main+0x3a>
80011c52: 0e05         	addi	t3, t3, 0x1
80011c54: 9446         	add	s0, s0, a7
80011c56: 039d         	addi	t2, t2, 0x7
80011c58: 031d         	addi	t1, t1, 0x7
80011c5a: fd0e12e3     	bne	t3, a6, 0x80011c1e <main+0x2a>
80011c5e: 4301         	li	t1, 0x0
80011c60: 4581         	li	a1, 0x0
80011c62: 00092517     	auipc	a0, 0x92
80011c66: 53e9         	li	t2, -0x6
80011c68: 4ec4f637     	lui	a2, 0x4ec4f
80011c6c: 46b5         	li	a3, 0xd
80011c6e: 49e50893     	addi	a7, a0, 0x49e
80011c72: c4f60793     	addi	a5, a2, -0x3b1
80011c76: 1782         	slli	a5, a5, 0x20
80011c78: 6805         	lui	a6, 0x1
80011c7a: 82c6         	mv	t0, a7
80011c7c: 00b59513     	slli	a0, a1, 0xb
80011c80: 9546         	add	a0, a0, a7
80011c82: 7ff50493     	addi	s1, a0, 0x7ff
80011c86: 0485         	addi	s1, s1, 0x1
80011c88: 871a         	mv	a4, t1
80011c8a: 861e         	mv	a2, t2
80011c8c: 8416         	mv	s0, t0
80011c8e: 02071513     	slli	a0, a4, 0x20
80011c92: 02f53533     	mulhu	a0, a0, a5
80011c96: 9109         	srli	a0, a0, 0x22
80011c98: 02d50533     	mul	a0, a0, a3
80011c9c: 40a6053b     	subw	a0, a2, a0
80011ca0: d00577d3     	fcvt.s.w	fa5, a0
80011ca4: 00f42027     	fsw	fa5, 0x0(s0)
80011ca8: 0411         	addi	s0, s0, 0x4
80011caa: 060d         	addi	a2, a2, 0x3
80011cac: 070d         	addi	a4, a4, 0x3
80011cae: fe9410e3     	bne	s0, s1, 0x80011c8e <main+0x9a>
80011cb2: 0585         	addi	a1, a1, 0x1
80011cb4: 7ff28293     	addi	t0, t0, 0x7ff
80011cb8: 0395         	addi	t2, t2, 0x5
80011cba: 0285         	addi	t0, t0, 0x1
80011cbc: 0315         	addi	t1, t1, 0x5
80011cbe: fb059fe3     	bne	a1, a6, 0x80011c7c <main+0x88>
80011cc2: 4501         	li	a0, 0x0
80011cc4: 00892597     	auipc	a1, 0x892
80011cc8: 0aaab637     	lui	a2, 0xaaab
80011ccc: 66c1         	lui	a3, 0x10
80011cce: 43c58593     	addi	a1, a1, 0x43c
80011cd2: 0612         	slli	a2, a2, 0x4
80011cd4: 16fd         	addi	a3, a3, -0x1
80011cd6: 20000713     	li	a4, 0x200
80011cda: 03051793     	slli	a5, a0, 0x30
80011cde: 02c7b7b3     	mulhu	a5, a5, a2
80011ce2: 83c5         	srli	a5, a5, 0x11
80011ce4: 00179493     	slli	s1, a5, 0x1
80011ce8: 40f507bb     	subw	a5, a0, a5
80011cec: 0505         	addi	a0, a0, 0x1
80011cee: 9f85         	subw	a5, a5, s1
80011cf0: 8ff5         	and	a5, a5, a3
80011cf2: 17fd         	addi	a5, a5, -0x1
80011cf4: d007f7d3     	fcvt.s.w	fa5, a5
80011cf8: 00f5a027     	fsw	fa5, 0x0(a1)
80011cfc: 0591         	addi	a1, a1, 0x4
80011cfe: fce51ee3     	bne	a0, a4, 0x80011cda <main+0xe6>
80011d02: 00002517     	auipc	a0, 0x2
80011d06: 4996b5b7     	lui	a1, 0x4996b
80011d0a: 3fe50513     	addi	a0, a0, 0x3fe
80011d0e: 43858593     	addi	a1, a1, 0x438
80011d12: 6641         	lui	a2, 0x10
80011d14: 962a         	add	a2, a2, a0
80011d16: c10c         	sw	a1, 0x0(a0)
80011d18: 0511         	addi	a0, a0, 0x4
80011d1a: fec51ee3     	bne	a0, a2, 0x80011d16 <main+0x122>
80011d1e: 0ff0000f     	fence
80011d22: c00024f3     	rdcycle	s1
80011d26: 00000097     	auipc	ra, 0x0
80011d2a: 08c080e7     	jalr	0x8c(ra) <fc1_fwd_v1024_m1_ui2_uvp15_uj2_db>
80011d2e: 4401         	li	s0, 0x0
80011d30: fffef517     	auipc	a0, 0xfffef
80011d34: 00002597     	auipc	a1, 0x2
80011d38: 0ff0000f     	fence
80011d3c: c0002673     	rdcycle	a2
80011d40: 9d050513     	addi	a0, a0, -0x630
80011d44: 3cc58593     	addi	a1, a1, 0x3cc
80011d48: 66c1         	lui	a3, 0x10
80011d4a: 96aa         	add	a3, a3, a0
80011d4c: 0005a787     	flw	fa5, 0x0(a1)
80011d50: 00052707     	flw	fa4, 0x0(a0)
80011d54: 0511         	addi	a0, a0, 0x4
80011d56: a0e7a753     	feq.s	a4, fa5, fa4
80011d5a: 00174713     	xori	a4, a4, 0x1
80011d5e: 943a         	add	s0, s0, a4
80011d60: 0591         	addi	a1, a1, 0x4
80011d62: fed515e3     	bne	a0, a3, 0x80011d4c <main+0x158>
80011d66: 8e05         	sub	a2, a2, s1
80011d68: fffee517     	auipc	a0, 0xfffee
80011d6c: 55250513     	addi	a0, a0, 0x552
80011d70: 6691         	lui	a3, 0x4
80011d72: 4581         	li	a1, 0x0
80011d74: 8722         	mv	a4, s0
80011d76: fffff097     	auipc	ra, 0xfffff
80011d7a: 088080e7     	jalr	0x88(ra) <_tbss_end+0xff76c4fe>
80011d7e: 008034b3     	snez	s1, s0
80011d82: e411         	bnez	s0, 0x80011d8e <main+0x19a>
80011d84: fffee517     	auipc	a0, 0xfffee
80011d88: 53150593     	addi	a1, a0, 0x531
80011d8c: a029         	j	0x80011d96 <main+0x1a2>
80011d8e: fffee517     	auipc	a0, 0xfffee
80011d92: 52250593     	addi	a1, a0, 0x522
80011d96: fffee517     	auipc	a0, 0xfffee
80011d9a: 56550513     	addi	a0, a0, 0x565
80011d9e: fffff097     	auipc	ra, 0xfffff
80011da2: 060080e7     	jalr	0x60(ra) <_tbss_end+0xff76c4fe>
80011da6: 8526         	mv	a0, s1
80011da8: 60e2         	ld	ra, 0x18(sp)
80011daa: 6442         	ld	s0, 0x10(sp)
80011dac: 64a2         	ld	s1, 0x8(sp)
80011dae: 6105         	addi	sp, sp, 0x20
80011db0: 8082         	ret
