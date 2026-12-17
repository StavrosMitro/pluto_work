
/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/artifacts/fc/fpga_single_sweep_20261114/images/49c836d3dae77afea31e78b1/fpga/study.elf:	file format elf64-littleriscv

Disassembly of section .text:

000000004000293c <main>:
4000293c: 1101         	addi	sp, sp, -0x20
4000293e: ec06         	sd	ra, 0x18(sp)
40002940: e822         	sd	s0, 0x10(sp)
40002942: e426         	sd	s1, 0x8(sp)
40002944: 008a1517     	auipc	a0, 0x8a1
40002948: 00011617     	auipc	a2, 0x11
4000294c: 6bc50593     	addi	a1, a0, 0x6bc
40002950: eb860513     	addi	a0, a2, -0x148
40002954: 00b57863     	bgeu	a0, a1, 0x40002964 <main+0x28>
40002958: 8d89         	sub	a1, a1, a0
4000295a: 00050023     	sb	zero, 0x0(a0)
4000295e: 15fd         	addi	a1, a1, -0x1
40002960: 0505         	addi	a0, a0, 0x1
40002962: fde5         	bnez	a1, 0x4000295a <main+0x1e>
40002964: 4301         	li	t1, 0x0
40002966: 4e01         	li	t3, 0x0
40002968: 00021517     	auipc	a0, 0x21
4000296c: 53ed         	li	t2, -0x5
4000296e: 6891         	lui	a7, 0x4
40002970: ba2e9637     	lui	a2, 0xba2e9
40002974: 472d         	li	a4, 0xb
40002976: e9850293     	addi	t0, a0, -0x168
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
400029ca: 000a1517     	auipc	a0, 0xa1
400029ce: 53e9         	li	t2, -0x6
400029d0: 4ec4f637     	lui	a2, 0x4ec4f
400029d4: 46b5         	li	a3, 0xd
400029d6: e3650893     	addi	a7, a0, -0x1ca
400029da: c4f60793     	addi	a5, a2, -0x3b1
400029de: 1782         	slli	a5, a5, 0x20
400029e0: 6805         	lui	a6, 0x1
400029e2: 82c6         	mv	t0, a7
400029e4: 00b59513     	slli	a0, a1, 0xb
400029e8: 9546         	add	a0, a0, a7
400029ea: 7ff50493     	addi	s1, a0, 0x7ff
400029ee: 0485         	addi	s1, s1, 0x1
400029f0: 871a         	mv	a4, t1
400029f2: 861e         	mv	a2, t2
400029f4: 8416         	mv	s0, t0
400029f6: 02071513     	slli	a0, a4, 0x20
400029fa: 02f53533     	mulhu	a0, a0, a5
400029fe: 9109         	srli	a0, a0, 0x22
40002a00: 02d50533     	mul	a0, a0, a3
40002a04: 40a6053b     	subw	a0, a2, a0
40002a08: d00577d3     	fcvt.s.w	fa5, a0
40002a0c: 00f42027     	fsw	fa5, 0x0(s0)
40002a10: 0411         	addi	s0, s0, 0x4
40002a12: 060d         	addi	a2, a2, 0x3
40002a14: 070d         	addi	a4, a4, 0x3
40002a16: fe9410e3     	bne	s0, s1, 0x400029f6 <main+0xba>
40002a1a: 0585         	addi	a1, a1, 0x1
40002a1c: 7ff28293     	addi	t0, t0, 0x7ff
40002a20: 0395         	addi	t2, t2, 0x5
40002a22: 0285         	addi	t0, t0, 0x1
40002a24: 0315         	addi	t1, t1, 0x5
40002a26: fb059fe3     	bne	a1, a6, 0x400029e4 <main+0xa8>
40002a2a: 4501         	li	a0, 0x0
40002a2c: 008a1597     	auipc	a1, 0x8a1
40002a30: 0aaab637     	lui	a2, 0xaaab
40002a34: 66c1         	lui	a3, 0x10
40002a36: dd458593     	addi	a1, a1, -0x22c
40002a3a: 0612         	slli	a2, a2, 0x4
40002a3c: 16fd         	addi	a3, a3, -0x1
40002a3e: 20000713     	li	a4, 0x200
40002a42: 03051793     	slli	a5, a0, 0x30
40002a46: 02c7b7b3     	mulhu	a5, a5, a2
40002a4a: 83c5         	srli	a5, a5, 0x11
40002a4c: 00179493     	slli	s1, a5, 0x1
40002a50: 40f507bb     	subw	a5, a0, a5
40002a54: 0505         	addi	a0, a0, 0x1
40002a56: 9f85         	subw	a5, a5, s1
40002a58: 8ff5         	and	a5, a5, a3
40002a5a: 17fd         	addi	a5, a5, -0x1
40002a5c: d007f7d3     	fcvt.s.w	fa5, a5
40002a60: 00f5a027     	fsw	fa5, 0x0(a1)
40002a64: 0591         	addi	a1, a1, 0x4
40002a66: fce51ee3     	bne	a0, a4, 0x40002a42 <main+0x106>
40002a6a: 00011517     	auipc	a0, 0x11
40002a6e: 4996b5b7     	lui	a1, 0x4996b
40002a72: d9650513     	addi	a0, a0, -0x26a
40002a76: 43858593     	addi	a1, a1, 0x438
40002a7a: 6641         	lui	a2, 0x10
40002a7c: 962a         	add	a2, a2, a0
40002a7e: c10c         	sw	a1, 0x0(a0)
40002a80: 0511         	addi	a0, a0, 0x4
40002a82: fec51ee3     	bne	a0, a2, 0x40002a7e <main+0x142>
40002a86: 0ff0000f     	fence
40002a8a: c00024f3     	rdcycle	s1
40002a8e: 00000097     	auipc	ra, 0x0
40002a92: 08c080e7     	jalr	0x8c(ra) <fc1_fwd_v2048_m1_ui15_uvp2_uj2_db>
40002a96: 4401         	li	s0, 0x0
40002a98: 00001517     	auipc	a0, 0x1
40002a9c: 00011597     	auipc	a1, 0x11
40002aa0: 0ff0000f     	fence
40002aa4: c0002673     	rdcycle	a2
40002aa8: d6850513     	addi	a0, a0, -0x298
40002aac: d6458593     	addi	a1, a1, -0x29c
40002ab0: 66c1         	lui	a3, 0x10
40002ab2: 96aa         	add	a3, a3, a0
40002ab4: 0005a787     	flw	fa5, 0x0(a1)
40002ab8: 00052707     	flw	fa4, 0x0(a0)
40002abc: 0511         	addi	a0, a0, 0x4
40002abe: a0e7a753     	feq.s	a4, fa5, fa4
40002ac2: 00174713     	xori	a4, a4, 0x1
40002ac6: 943a         	add	s0, s0, a4
40002ac8: 0591         	addi	a1, a1, 0x4
40002aca: fed515e3     	bne	a0, a3, 0x40002ab4 <main+0x178>
40002ace: 8e05         	sub	a2, a2, s1
40002ad0: 00001517     	auipc	a0, 0x1
40002ad4: c8250513     	addi	a0, a0, -0x37e
40002ad8: 6691         	lui	a3, 0x4
40002ada: 4581         	li	a1, 0x0
40002adc: 8722         	mv	a4, s0
40002ade: fffff097     	auipc	ra, 0xfffff
40002ae2: edc080e7     	jalr	-0x124(ra) <timer+0xff75d9ba>
40002ae6: 008034b3     	snez	s1, s0
40002aea: e411         	bnez	s0, 0x40002af6 <main+0x1ba>
40002aec: 00001517     	auipc	a0, 0x1
40002af0: c6150593     	addi	a1, a0, -0x39f
40002af4: a029         	j	0x40002afe <main+0x1c2>
40002af6: 00001517     	auipc	a0, 0x1
40002afa: c5250593     	addi	a1, a0, -0x3ae
40002afe: 00001517     	auipc	a0, 0x1
40002b02: c8b50513     	addi	a0, a0, -0x375
40002b06: fffff097     	auipc	ra, 0xfffff
40002b0a: eb4080e7     	jalr	-0x14c(ra) <timer+0xff75d9ba>
40002b0e: 8526         	mv	a0, s1
40002b10: 60e2         	ld	ra, 0x18(sp)
40002b12: 6442         	ld	s0, 0x10(sp)
40002b14: 64a2         	ld	s1, 0x8(sp)
40002b16: 6105         	addi	sp, sp, 0x20
40002b18: 8082         	ret
