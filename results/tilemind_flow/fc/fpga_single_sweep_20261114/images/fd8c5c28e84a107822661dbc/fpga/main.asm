
/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/artifacts/fc/fpga_single_sweep_20261114/images/fd8c5c28e84a107822661dbc/fpga/study.elf:	file format elf64-littleriscv

Disassembly of section .text:

000000004000293c <main>:
4000293c: 1101         	addi	sp, sp, -0x20
4000293e: ec06         	sd	ra, 0x18(sp)
40002940: e822         	sd	s0, 0x10(sp)
40002942: e426         	sd	s1, 0x8(sp)
40002944: 00078517     	auipc	a0, 0x78
40002948: 00033617     	auipc	a2, 0x33
4000294c: 03c50593     	addi	a1, a0, 0x3c
40002950: e3860513     	addi	a0, a2, -0x1c8
40002954: 00b57863     	bgeu	a0, a1, 0x40002964 <main+0x28>
40002958: 8d89         	sub	a1, a1, a0
4000295a: 00050023     	sb	zero, 0x0(a0)
4000295e: 15fd         	addi	a1, a1, -0x1
40002960: 0505         	addi	a0, a0, 0x1
40002962: fde5         	bnez	a1, 0x4000295a <main+0x1e>
40002964: 4301         	li	t1, 0x0
40002966: 4581         	li	a1, 0x0
40002968: 00065517     	auipc	a0, 0x65
4000296c: 53ed         	li	t2, -0x5
4000296e: ba2e9637     	lui	a2, 0xba2e9
40002972: 46ad         	li	a3, 0xb
40002974: e1850893     	addi	a7, a0, -0x1e8
40002978: ba360793     	addi	a5, a2, -0x45d
4000297c: 1782         	slli	a5, a5, 0x20
4000297e: 02000813     	li	a6, 0x20
40002982: 82c6         	mv	t0, a7
40002984: 00b59513     	slli	a0, a1, 0xb
40002988: 9546         	add	a0, a0, a7
4000298a: 7ff50493     	addi	s1, a0, 0x7ff
4000298e: 0485         	addi	s1, s1, 0x1
40002990: 871a         	mv	a4, t1
40002992: 861e         	mv	a2, t2
40002994: 8416         	mv	s0, t0
40002996: 02071513     	slli	a0, a4, 0x20
4000299a: 02f53533     	mulhu	a0, a0, a5
4000299e: 910d         	srli	a0, a0, 0x23
400029a0: 02d50533     	mul	a0, a0, a3
400029a4: 40a6053b     	subw	a0, a2, a0
400029a8: d00577d3     	fcvt.s.w	fa5, a0
400029ac: 00f42027     	fsw	fa5, 0x0(s0)
400029b0: 0411         	addi	s0, s0, 0x4
400029b2: 060d         	addi	a2, a2, 0x3
400029b4: 070d         	addi	a4, a4, 0x3
400029b6: fe9410e3     	bne	s0, s1, 0x40002996 <main+0x5a>
400029ba: 0585         	addi	a1, a1, 0x1
400029bc: 7ff28293     	addi	t0, t0, 0x7ff
400029c0: 039d         	addi	t2, t2, 0x7
400029c2: 0285         	addi	t0, t0, 0x1
400029c4: 031d         	addi	t1, t1, 0x7
400029c6: fb059fe3     	bne	a1, a6, 0x40002984 <main+0x48>
400029ca: 4301         	li	t1, 0x0
400029cc: 4e01         	li	t3, 0x0
400029ce: 00075517     	auipc	a0, 0x75
400029d2: 53e9         	li	t2, -0x6
400029d4: 19000813     	li	a6, 0x190
400029d8: 4ec4f637     	lui	a2, 0x4ec4f
400029dc: 4735         	li	a4, 0xd
400029de: db250293     	addi	t0, a0, -0x24e
400029e2: c4f60493     	addi	s1, a2, -0x3b1
400029e6: 1482         	slli	s1, s1, 0x20
400029e8: 02000893     	li	a7, 0x20
400029ec: 8696         	mv	a3, t0
400029ee: 030e0533     	mul	a0, t3, a6
400029f2: 9516         	add	a0, a0, t0
400029f4: 19050413     	addi	s0, a0, 0x190
400029f8: 859a         	mv	a1, t1
400029fa: 861e         	mv	a2, t2
400029fc: 87b6         	mv	a5, a3
400029fe: 02059513     	slli	a0, a1, 0x20
40002a02: 02953533     	mulhu	a0, a0, s1
40002a06: 9109         	srli	a0, a0, 0x22
40002a08: 02e50533     	mul	a0, a0, a4
40002a0c: 40a6053b     	subw	a0, a2, a0
40002a10: d00577d3     	fcvt.s.w	fa5, a0
40002a14: 00f7a027     	fsw	fa5, 0x0(a5)
40002a18: 0791         	addi	a5, a5, 0x4
40002a1a: 060d         	addi	a2, a2, 0x3
40002a1c: 058d         	addi	a1, a1, 0x3
40002a1e: fe8790e3     	bne	a5, s0, 0x400029fe <main+0xc2>
40002a22: 0e05         	addi	t3, t3, 0x1
40002a24: 19068693     	addi	a3, a3, 0x190
40002a28: 0395         	addi	t2, t2, 0x5
40002a2a: 0315         	addi	t1, t1, 0x5
40002a2c: fd1e11e3     	bne	t3, a7, 0x400029ee <main+0xb2>
40002a30: 00033517     	auipc	a0, 0x33
40002a34: 4996b5b7     	lui	a1, 0x4996b
40002a38: d5050513     	addi	a0, a0, -0x2b0
40002a3c: 43858593     	addi	a1, a1, 0x438
40002a40: 00032637     	lui	a2, 0x32
40002a44: 962a         	add	a2, a2, a0
40002a46: c10c         	sw	a1, 0x0(a0)
40002a48: 0511         	addi	a0, a0, 0x4
40002a4a: fec51ee3     	bne	a0, a2, 0x40002a46 <main+0x10a>
40002a4e: 0ff0000f     	fence
40002a52: c00024f3     	rdcycle	s1
40002a56: 00000097     	auipc	ra, 0x0
40002a5a: 090080e7     	jalr	0x90(ra) <fc2_dweights_v1024_m1_uk10_uvi3_up2_db>
40002a5e: 4401         	li	s0, 0x0
40002a60: 00001517     	auipc	a0, 0x1
40002a64: 00033597     	auipc	a1, 0x33
40002a68: 0ff0000f     	fence
40002a6c: c0002673     	rdcycle	a2
40002a70: d2050513     	addi	a0, a0, -0x2e0
40002a74: d1c58593     	addi	a1, a1, -0x2e4
40002a78: 000326b7     	lui	a3, 0x32
40002a7c: 96aa         	add	a3, a3, a0
40002a7e: 0005a787     	flw	fa5, 0x0(a1)
40002a82: 00052707     	flw	fa4, 0x0(a0)
40002a86: 0511         	addi	a0, a0, 0x4
40002a88: a0e7a753     	feq.s	a4, fa5, fa4
40002a8c: 00174713     	xori	a4, a4, 0x1
40002a90: 943a         	add	s0, s0, a4
40002a92: 0591         	addi	a1, a1, 0x4
40002a94: fed515e3     	bne	a0, a3, 0x40002a7e <main+0x142>
40002a98: 8e05         	sub	a2, a2, s1
40002a9a: 00001517     	auipc	a0, 0x1
40002a9e: 46e5         	li	a3, 0x19
40002aa0: c3850513     	addi	a0, a0, -0x3c8
40002aa4: 06ae         	slli	a3, a3, 0xb
40002aa6: 4581         	li	a1, 0x0
40002aa8: 8722         	mv	a4, s0
40002aaa: fffff097     	auipc	ra, 0xfffff
40002aae: f10080e7     	jalr	-0xf0(ra) <timer+0xfff8703a>
40002ab2: 008034b3     	snez	s1, s0
40002ab6: e411         	bnez	s0, 0x40002ac2 <main+0x186>
40002ab8: 00001517     	auipc	a0, 0x1
40002abc: c1550593     	addi	a1, a0, -0x3eb
40002ac0: a029         	j	0x40002aca <main+0x18e>
40002ac2: 00001517     	auipc	a0, 0x1
40002ac6: c0650593     	addi	a1, a0, -0x3fa
40002aca: 00001517     	auipc	a0, 0x1
40002ace: c3f50513     	addi	a0, a0, -0x3c1
40002ad2: fffff097     	auipc	ra, 0xfffff
40002ad6: ee8080e7     	jalr	-0x118(ra) <timer+0xfff8703a>
40002ada: 8526         	mv	a0, s1
40002adc: 60e2         	ld	ra, 0x18(sp)
40002ade: 6442         	ld	s0, 0x10(sp)
40002ae0: 64a2         	ld	s1, 0x8(sp)
40002ae2: 6105         	addi	sp, sp, 0x20
40002ae4: 8082         	ret
