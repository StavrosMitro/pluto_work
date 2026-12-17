
/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/artifacts/fc/fpga_single_sweep_20261114/images/b0347a766baf1b9820f89d9c/spike/study.elf:	file format elf64-littleriscv

Disassembly of section .text.main:

0000000080004df4 <main>:
80004df4: 1101         	addi	sp, sp, -0x20
80004df6: ec06         	sd	ra, 0x18(sp)
80004df8: e822         	sd	s0, 0x10(sp)
80004dfa: e426         	sd	s1, 0x8(sp)
80004dfc: 4301         	li	t1, 0x0
80004dfe: 4581         	li	a1, 0x0
80004e00: 00005517     	auipc	a0, 0x5
80004e04: 53ed         	li	t2, -0x5
80004e06: ba2e9637     	lui	a2, 0xba2e9
80004e0a: 46ad         	li	a3, 0xb
80004e0c: 50050893     	addi	a7, a0, 0x500
80004e10: ba360793     	addi	a5, a2, -0x45d
80004e14: 1782         	slli	a5, a5, 0x20
80004e16: 02000813     	li	a6, 0x20
80004e1a: 82c6         	mv	t0, a7
80004e1c: 00b59513     	slli	a0, a1, 0xb
80004e20: 9546         	add	a0, a0, a7
80004e22: 7ff50493     	addi	s1, a0, 0x7ff
80004e26: 0485         	addi	s1, s1, 0x1
80004e28: 871a         	mv	a4, t1
80004e2a: 861e         	mv	a2, t2
80004e2c: 8416         	mv	s0, t0
80004e2e: 02071513     	slli	a0, a4, 0x20
80004e32: 02f53533     	mulhu	a0, a0, a5
80004e36: 910d         	srli	a0, a0, 0x23
80004e38: 02d50533     	mul	a0, a0, a3
80004e3c: 40a6053b     	subw	a0, a2, a0
80004e40: d00577d3     	fcvt.s.w	fa5, a0
80004e44: 00f42027     	fsw	fa5, 0x0(s0)
80004e48: 0411         	addi	s0, s0, 0x4
80004e4a: 060d         	addi	a2, a2, 0x3
80004e4c: 070d         	addi	a4, a4, 0x3
80004e4e: fe9410e3     	bne	s0, s1, 0x80004e2e <main+0x3a>
80004e52: 0585         	addi	a1, a1, 0x1
80004e54: 7ff28293     	addi	t0, t0, 0x7ff
80004e58: 039d         	addi	t2, t2, 0x7
80004e5a: 0285         	addi	t0, t0, 0x1
80004e5c: 031d         	addi	t1, t1, 0x7
80004e5e: fb059fe3     	bne	a1, a6, 0x80004e1c <main+0x28>
80004e62: 4301         	li	t1, 0x0
80004e64: 4e01         	li	t3, 0x0
80004e66: 00015517     	auipc	a0, 0x15
80004e6a: 53e9         	li	t2, -0x6
80004e6c: 19000813     	li	a6, 0x190
80004e70: 4ec4f637     	lui	a2, 0x4ec4f
80004e74: 4735         	li	a4, 0xd
80004e76: 49a50293     	addi	t0, a0, 0x49a
80004e7a: c4f60493     	addi	s1, a2, -0x3b1
80004e7e: 1482         	slli	s1, s1, 0x20
80004e80: 20000893     	li	a7, 0x200
80004e84: 8696         	mv	a3, t0
80004e86: 030e0533     	mul	a0, t3, a6
80004e8a: 9516         	add	a0, a0, t0
80004e8c: 19050413     	addi	s0, a0, 0x190
80004e90: 859a         	mv	a1, t1
80004e92: 861e         	mv	a2, t2
80004e94: 87b6         	mv	a5, a3
80004e96: 02059513     	slli	a0, a1, 0x20
80004e9a: 02953533     	mulhu	a0, a0, s1
80004e9e: 9109         	srli	a0, a0, 0x22
80004ea0: 02e50533     	mul	a0, a0, a4
80004ea4: 40a6053b     	subw	a0, a2, a0
80004ea8: d00577d3     	fcvt.s.w	fa5, a0
80004eac: 00f7a027     	fsw	fa5, 0x0(a5)
80004eb0: 0791         	addi	a5, a5, 0x4
80004eb2: 060d         	addi	a2, a2, 0x3
80004eb4: 058d         	addi	a1, a1, 0x3
80004eb6: fe8790e3     	bne	a5, s0, 0x80004e96 <main+0xa2>
80004eba: 0e05         	addi	t3, t3, 0x1
80004ebc: 19068693     	addi	a3, a3, 0x190
80004ec0: 0395         	addi	t2, t2, 0x5
80004ec2: 0315         	addi	t1, t1, 0x5
80004ec4: fd1e11e3     	bne	t3, a7, 0x80004e86 <main+0x92>
80004ec8: 4501         	li	a0, 0x0
80004eca: 00047617     	auipc	a2, 0x47
80004ece: 0ab00593     	li	a1, 0xab
80004ed2: 43660613     	addi	a2, a2, 0x436
80004ed6: 06400693     	li	a3, 0x64
80004eda: 0ff57713     	andi	a4, a0, 0xff
80004ede: 02b70733     	mul	a4, a4, a1
80004ee2: 8325         	srli	a4, a4, 0x9
80004ee4: 00171793     	slli	a5, a4, 0x1
80004ee8: 40e5073b     	subw	a4, a0, a4
80004eec: 0505         	addi	a0, a0, 0x1
80004eee: 9f1d         	subw	a4, a4, a5
80004ef0: 0ff77713     	andi	a4, a4, 0xff
80004ef4: 177d         	addi	a4, a4, -0x1
80004ef6: d00777d3     	fcvt.s.w	fa5, a4
80004efa: 00f62027     	fsw	fa5, 0x0(a2)
80004efe: 0611         	addi	a2, a2, 0x4
80004f00: fcd51de3     	bne	a0, a3, 0x80004eda <main+0xe6>
80004f04: 00002517     	auipc	a0, 0x2
80004f08: 4996b5b7     	lui	a1, 0x4996b
80004f0c: 4665         	li	a2, 0x19
80004f0e: 1fc50513     	addi	a0, a0, 0x1fc
80004f12: 43858593     	addi	a1, a1, 0x438
80004f16: 0626         	slli	a2, a2, 0x9
80004f18: 962a         	add	a2, a2, a0
80004f1a: c10c         	sw	a1, 0x0(a0)
80004f1c: 0511         	addi	a0, a0, 0x4
80004f1e: fec51ee3     	bne	a0, a2, 0x80004f1a <main+0x126>
80004f22: 0ff0000f     	fence
80004f26: c00024f3     	rdcycle	s1
80004f2a: 00000097     	auipc	ra, 0x0
80004f2e: 090080e7     	jalr	0x90(ra) <fc2_fwd_v1024_m1_ui15_uvp2_uj2_db>
80004f32: 4401         	li	s0, 0x0
80004f34: ffffb517     	auipc	a0, 0xffffb
80004f38: 00002597     	auipc	a1, 0x2
80004f3c: 0ff0000f     	fence
80004f40: c0002673     	rdcycle	a2
80004f44: 7cc50513     	addi	a0, a0, 0x7cc
80004f48: 1c858593     	addi	a1, a1, 0x1c8
80004f4c: 46e5         	li	a3, 0x19
80004f4e: 06a6         	slli	a3, a3, 0x9
80004f50: 96aa         	add	a3, a3, a0
80004f52: 0005a787     	flw	fa5, 0x0(a1)
80004f56: 00052707     	flw	fa4, 0x0(a0)
80004f5a: 0511         	addi	a0, a0, 0x4
80004f5c: a0e7a753     	feq.s	a4, fa5, fa4
80004f60: 00174713     	xori	a4, a4, 0x1
80004f64: 943a         	add	s0, s0, a4
80004f66: 0591         	addi	a1, a1, 0x4
80004f68: fed515e3     	bne	a0, a3, 0x80004f52 <main+0x15e>
80004f6c: 8e05         	sub	a2, a2, s1
80004f6e: ffffb517     	auipc	a0, 0xffffb
80004f72: 46e5         	li	a3, 0x19
80004f74: 34c50513     	addi	a0, a0, 0x34c
80004f78: 069e         	slli	a3, a3, 0x7
80004f7a: 4581         	li	a1, 0x0
80004f7c: 8722         	mv	a4, s0
80004f7e: fffff097     	auipc	ra, 0xfffff
80004f82: 080080e7     	jalr	0x80(ra) <_tbss_end+0xfffb7b6e>
80004f86: 008034b3     	snez	s1, s0
80004f8a: e411         	bnez	s0, 0x80004f96 <main+0x1a2>
80004f8c: ffffb517     	auipc	a0, 0xffffb
80004f90: 32950593     	addi	a1, a0, 0x329
80004f94: a029         	j	0x80004f9e <main+0x1aa>
80004f96: ffffb517     	auipc	a0, 0xffffb
80004f9a: 31a50593     	addi	a1, a0, 0x31a
80004f9e: ffffb517     	auipc	a0, 0xffffb
80004fa2: 35d50513     	addi	a0, a0, 0x35d
80004fa6: fffff097     	auipc	ra, 0xfffff
80004faa: 058080e7     	jalr	0x58(ra) <_tbss_end+0xfffb7b6e>
80004fae: 8526         	mv	a0, s1
80004fb0: 60e2         	ld	ra, 0x18(sp)
80004fb2: 6442         	ld	s0, 0x10(sp)
80004fb4: 64a2         	ld	s1, 0x8(sp)
80004fb6: 6105         	addi	sp, sp, 0x20
80004fb8: 8082         	ret
