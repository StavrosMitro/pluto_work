
/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/artifacts/fc/fpga_single_sweep_20261114/images/7096ba5356d32f014e8bf168/fpga/study.elf:	file format elf64-littleriscv

Disassembly of section .text:

000000004000293c <main>:
4000293c: 1101         	addi	sp, sp, -0x20
4000293e: ec06         	sd	ra, 0x18(sp)
40002940: e822         	sd	s0, 0x10(sp)
40002942: e426         	sd	s1, 0x8(sp)
40002944: 01091517     	auipc	a0, 0x1091
40002948: 00801617     	auipc	a2, 0x801
4000294c: e3c50593     	addi	a1, a0, -0x1c4
40002950: e3860513     	addi	a0, a2, -0x1c8
40002954: 00b57863     	bgeu	a0, a1, 0x40002964 <main+0x28>
40002958: 8d89         	sub	a1, a1, a0
4000295a: 00050023     	sb	zero, 0x0(a0)
4000295e: 15fd         	addi	a1, a1, -0x1
40002960: 0505         	addi	a0, a0, 0x1
40002962: fde5         	bnez	a1, 0x4000295a <main+0x1e>
40002964: 4301         	li	t1, 0x0
40002966: 4e01         	li	t3, 0x0
40002968: 01001517     	auipc	a0, 0x1001
4000296c: 53ed         	li	t2, -0x5
4000296e: 6891         	lui	a7, 0x4
40002970: ba2e9637     	lui	a2, 0xba2e9
40002974: 472d         	li	a4, 0xb
40002976: e1850293     	addi	t0, a0, -0x1e8
4000297a: ba360493     	addi	s1, a2, -0x45d
4000297e: 1482         	slli	s1, s1, 0x20
40002980: 02000813     	li	a6, 0x20
40002984: 8416         	mv	s0, t0
40002986: 00ee1513     	slli	a0, t3, 0xe
4000298a: 9516         	add	a0, a0, t0
4000298c: 011506b3     	add	a3, a0, a7
40002990: 859a         	mv	a1, t1
40002992: 861e         	mv	a2, t2
40002994: 87a2         	mv	a5, s0
40002996: 02059513     	slli	a0, a1, 0x20
4000299a: 02953533     	mulhu	a0, a0, s1
4000299e: 910d         	srli	a0, a0, 0x23
400029a0: 02e50533     	mul	a0, a0, a4
400029a4: 40a6053b     	subw	a0, a2, a0
400029a8: d00577d3     	fcvt.s.w	fa5, a0
400029ac: 00f7a027     	fsw	fa5, 0x0(a5)
400029b0: 0791         	addi	a5, a5, 0x4
400029b2: 060d         	addi	a2, a2, 0x3
400029b4: 058d         	addi	a1, a1, 0x3
400029b6: fed790e3     	bne	a5, a3, 0x40002996 <main+0x5a>
400029ba: 0e05         	addi	t3, t3, 0x1
400029bc: 9446         	add	s0, s0, a7
400029be: 039d         	addi	t2, t2, 0x7
400029c0: 031d         	addi	t1, t1, 0x7
400029c2: fd0e12e3     	bne	t3, a6, 0x40002986 <main+0x4a>
400029c6: 4301         	li	t1, 0x0
400029c8: 4581         	li	a1, 0x0
400029ca: 01081517     	auipc	a0, 0x1081
400029ce: 53e9         	li	t2, -0x6
400029d0: 4ec4f637     	lui	a2, 0x4ec4f
400029d4: 46b5         	li	a3, 0xd
400029d6: db650893     	addi	a7, a0, -0x24a
400029da: c4f60793     	addi	a5, a2, -0x3b1
400029de: 1782         	slli	a5, a5, 0x20
400029e0: 02000813     	li	a6, 0x20
400029e4: 82c6         	mv	t0, a7
400029e6: 00b59513     	slli	a0, a1, 0xb
400029ea: 9546         	add	a0, a0, a7
400029ec: 7ff50493     	addi	s1, a0, 0x7ff
400029f0: 0485         	addi	s1, s1, 0x1
400029f2: 871a         	mv	a4, t1
400029f4: 861e         	mv	a2, t2
400029f6: 8416         	mv	s0, t0
400029f8: 02071513     	slli	a0, a4, 0x20
400029fc: 02f53533     	mulhu	a0, a0, a5
40002a00: 9109         	srli	a0, a0, 0x22
40002a02: 02d50533     	mul	a0, a0, a3
40002a06: 40a6053b     	subw	a0, a2, a0
40002a0a: d00577d3     	fcvt.s.w	fa5, a0
40002a0e: 00f42027     	fsw	fa5, 0x0(s0)
40002a12: 0411         	addi	s0, s0, 0x4
40002a14: 060d         	addi	a2, a2, 0x3
40002a16: 070d         	addi	a4, a4, 0x3
40002a18: fe9410e3     	bne	s0, s1, 0x400029f8 <main+0xbc>
40002a1c: 0585         	addi	a1, a1, 0x1
40002a1e: 7ff28293     	addi	t0, t0, 0x7ff
40002a22: 0395         	addi	t2, t2, 0x5
40002a24: 0285         	addi	t0, t0, 0x1
40002a26: 0315         	addi	t1, t1, 0x5
40002a28: fb059fe3     	bne	a1, a6, 0x400029e6 <main+0xaa>
40002a2c: 00801517     	auipc	a0, 0x801
40002a30: 4996b5b7     	lui	a1, 0x4996b
40002a34: d5450513     	addi	a0, a0, -0x2ac
40002a38: 43858593     	addi	a1, a1, 0x438
40002a3c: 00800637     	lui	a2, 0x800
40002a40: 962a         	add	a2, a2, a0
40002a42: c10c         	sw	a1, 0x0(a0)
40002a44: 0511         	addi	a0, a0, 0x4
40002a46: fec51ee3     	bne	a0, a2, 0x40002a42 <main+0x106>
40002a4a: 0ff0000f     	fence
40002a4e: c00024f3     	rdcycle	s1
40002a52: 00000097     	auipc	ra, 0x0
40002a56: 090080e7     	jalr	0x90(ra) <fc1_dweights_v1024_m1_uk10_uvi3_up2_db>
40002a5a: 4401         	li	s0, 0x0
40002a5c: 00001517     	auipc	a0, 0x1
40002a60: 00801597     	auipc	a1, 0x801
40002a64: 0ff0000f     	fence
40002a68: c0002673     	rdcycle	a2
40002a6c: d2450513     	addi	a0, a0, -0x2dc
40002a70: d2058593     	addi	a1, a1, -0x2e0
40002a74: 008006b7     	lui	a3, 0x800
40002a78: 96aa         	add	a3, a3, a0
40002a7a: 0005a787     	flw	fa5, 0x0(a1)
40002a7e: 00052707     	flw	fa4, 0x0(a0)
40002a82: 0511         	addi	a0, a0, 0x4
40002a84: a0e7a753     	feq.s	a4, fa5, fa4
40002a88: 00174713     	xori	a4, a4, 0x1
40002a8c: 943a         	add	s0, s0, a4
40002a8e: 0591         	addi	a1, a1, 0x4
40002a90: fed515e3     	bne	a0, a3, 0x40002a7a <main+0x13e>
40002a94: 8e05         	sub	a2, a2, s1
40002a96: 00001517     	auipc	a0, 0x1
40002a9a: c3c50513     	addi	a0, a0, -0x3c4
40002a9e: 002006b7     	lui	a3, 0x200
40002aa2: 4581         	li	a1, 0x0
40002aa4: 8722         	mv	a4, s0
40002aa6: fffff097     	auipc	ra, 0xfffff
40002aaa: f14080e7     	jalr	-0xec(ra) <timer+0xfef6e23a>
40002aae: 008034b3     	snez	s1, s0
40002ab2: e411         	bnez	s0, 0x40002abe <main+0x182>
40002ab4: 00001517     	auipc	a0, 0x1
40002ab8: c1950593     	addi	a1, a0, -0x3e7
40002abc: a029         	j	0x40002ac6 <main+0x18a>
40002abe: 00001517     	auipc	a0, 0x1
40002ac2: c0a50593     	addi	a1, a0, -0x3f6
40002ac6: 00001517     	auipc	a0, 0x1
40002aca: c4350513     	addi	a0, a0, -0x3bd
40002ace: fffff097     	auipc	ra, 0xfffff
40002ad2: eec080e7     	jalr	-0x114(ra) <timer+0xfef6e23a>
40002ad6: 8526         	mv	a0, s1
40002ad8: 60e2         	ld	ra, 0x18(sp)
40002ada: 6442         	ld	s0, 0x10(sp)
40002adc: 64a2         	ld	s1, 0x8(sp)
40002ade: 6105         	addi	sp, sp, 0x20
40002ae0: 8082         	ret
