
/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/artifacts/fc/fpga_single_sweep_20261114/images/9fd62b4630e2b0467fcf9d02/fpga/study.elf:	file format elf64-littleriscv

Disassembly of section .text:

000000004000293c <main>:
4000293c: 711d         	addi	sp, sp, -0x60
4000293e: ec86         	sd	ra, 0x58(sp)
40002940: e8a2         	sd	s0, 0x50(sp)
40002942: e4a6         	sd	s1, 0x48(sp)
40002944: e0ca         	sd	s2, 0x40(sp)
40002946: fc4e         	sd	s3, 0x38(sp)
40002948: f852         	sd	s4, 0x30(sp)
4000294a: f456         	sd	s5, 0x28(sp)
4000294c: f05a         	sd	s6, 0x20(sp)
4000294e: ec5e         	sd	s7, 0x18(sp)
40002950: e862         	sd	s8, 0x10(sp)
40002952: e466         	sd	s9, 0x8(sp)
40002954: e06a         	sd	s10, 0x0(sp)
40002956: 02801517     	auipc	a0, 0x2801
4000295a: 01001617     	auipc	a2, 0x1001
4000295e: d2a50593     	addi	a1, a0, -0x2d6
40002962: ca660513     	addi	a0, a2, -0x35a
40002966: 00b57863     	bgeu	a0, a1, 0x40002976 <main+0x3a>
4000296a: 8d89         	sub	a1, a1, a0
4000296c: 00050023     	sb	zero, 0x0(a0)
40002970: 15fd         	addi	a1, a1, -0x1
40002972: 0505         	addi	a0, a0, 0x1
40002974: fde5         	bnez	a1, 0x4000296c <main+0x30>
40002976: 4881         	li	a7, 0x0
40002978: 4281         	li	t0, 0x0
4000297a: 4e81         	li	t4, 0x0
4000297c: 53a1         	li	t2, -0x18
4000297e: 5e31         	li	t3, -0x14
40002980: 01001517     	auipc	a0, 0x1001
40002984: 01801597     	auipc	a1, 0x1801
40002988: 4985         	li	s3, 0x1
4000298a: 53978637     	lui	a2, 0x53978
4000298e: 03100913     	li	s2, 0x31
40002992: c7ce16b7     	lui	a3, 0xc7ce1
40002996: 02900a13     	li	s4, 0x29
4000299a: 3e000737     	lui	a4, 0x3e000
4000299e: d0050813     	addi	a6, a0, -0x300
400029a2: cfc58f13     	addi	t5, a1, -0x304
400029a6: 09ae         	slli	s3, s3, 0xb
400029a8: 29d60a93     	addi	s5, a2, 0x29d
400029ac: c7d68593     	addi	a1, a3, -0x383
400029b0: f00707d3     	fmv.w.x	fa5, a4
400029b4: 1a82         	slli	s5, s5, 0x20
400029b6: 02059b13     	slli	s6, a1, 0x20
400029ba: 6305         	lui	t1, 0x1
400029bc: 8fc2         	mv	t6, a6
400029be: 00be9513     	slli	a0, t4, 0xb
400029c2: 954e         	add	a0, a0, s3
400029c4: 00a80bb3     	add	s7, a6, a0
400029c8: 847a         	mv	s0, t5
400029ca: 86fe         	mv	a3, t6
400029cc: 8646         	mv	a2, a7
400029ce: 87f2         	mv	a5, t3
400029d0: 8496         	mv	s1, t0
400029d2: 851e         	mv	a0, t2
400029d4: 02049593     	slli	a1, s1, 0x20
400029d8: 02061713     	slli	a4, a2, 0x20
400029dc: 0495         	addi	s1, s1, 0x5
400029de: 061d         	addi	a2, a2, 0x7
400029e0: 0355b5b3     	mulhu	a1, a1, s5
400029e4: 03673733     	mulhu	a4, a4, s6
400029e8: 9191         	srli	a1, a1, 0x24
400029ea: 9315         	srli	a4, a4, 0x25
400029ec: 032585b3     	mul	a1, a1, s2
400029f0: 03470733     	mul	a4, a4, s4
400029f4: 40b505bb     	subw	a1, a0, a1
400029f8: 40e7873b     	subw	a4, a5, a4
400029fc: 0515         	addi	a0, a0, 0x5
400029fe: 079d         	addi	a5, a5, 0x7
40002a00: d0077753     	fcvt.s.w	fa4, a4
40002a04: 10f77753     	fmul.s	fa4, fa4, fa5
40002a08: 00e6a027     	fsw	fa4, 0x0(a3)
40002a0c: d005f753     	fcvt.s.w	fa4, a1
40002a10: 10f77753     	fmul.s	fa4, fa4, fa5
40002a14: 00e42027     	fsw	fa4, 0x0(s0)
40002a18: 0691         	addi	a3, a3, 0x4
40002a1a: 0411         	addi	s0, s0, 0x4
40002a1c: fb769ce3     	bne	a3, s7, 0x400029d4 <main+0x98>
40002a20: 0e85         	addi	t4, t4, 0x1
40002a22: 03ad         	addi	t2, t2, 0xb
40002a24: 02ad         	addi	t0, t0, 0xb
40002a26: 0e0d         	addi	t3, t3, 0x3
40002a28: 088d         	addi	a7, a7, 0x3
40002a2a: 9fce         	add	t6, t6, s3
40002a2c: 9f4e         	add	t5, t5, s3
40002a2e: f86e98e3     	bne	t4, t1, 0x400029be <main+0x82>
40002a32: 4281         	li	t0, 0x0
40002a34: 4581         	li	a1, 0x0
40002a36: 01001517     	auipc	a0, 0x1001
40002a3a: 3c23d637     	lui	a2, 0x3c23d
40002a3e: 02001717     	auipc	a4, 0x2001
40002a42: 5389         	li	t2, -0x1e
40002a44: 4325c7b7     	lui	a5, 0x4325c
40002a48: 3f0006b7     	lui	a3, 0x3f000
40002a4c: f00687d3     	fmv.w.x	fa5, a3
40002a50: 03d00693     	li	a3, 0x3d
40002a54: 70a60613     	addi	a2, a2, 0x70a
40002a58: c4270893     	addi	a7, a4, -0x3be
40002a5c: 53f78793     	addi	a5, a5, 0x53f
40002a60: bcc52523     	sw	a2, -0x436(a0)
40002a64: 1782         	slli	a5, a5, 0x20
40002a66: 6805         	lui	a6, 0x1
40002a68: 8346         	mv	t1, a7
40002a6a: 00b59513     	slli	a0, a1, 0xb
40002a6e: 954e         	add	a0, a0, s3
40002a70: 00a88433     	add	s0, a7, a0
40002a74: 8496         	mv	s1, t0
40002a76: 861e         	mv	a2, t2
40002a78: 871a         	mv	a4, t1
40002a7a: 02049513     	slli	a0, s1, 0x20
40002a7e: 02f53533     	mulhu	a0, a0, a5
40002a82: 9111         	srli	a0, a0, 0x24
40002a84: 02d50533     	mul	a0, a0, a3
40002a88: 40a6053b     	subw	a0, a2, a0
40002a8c: d0057753     	fcvt.s.w	fa4, a0
40002a90: 10f77753     	fmul.s	fa4, fa4, fa5
40002a94: 00e72027     	fsw	fa4, 0x0(a4)
40002a98: 0711         	addi	a4, a4, 0x4
40002a9a: 060d         	addi	a2, a2, 0x3
40002a9c: 048d         	addi	s1, s1, 0x3
40002a9e: fc871ee3     	bne	a4, s0, 0x40002a7a <main+0x13e>
40002aa2: 0585         	addi	a1, a1, 0x1
40002aa4: 7ff30313     	addi	t1, t1, 0x7ff
40002aa8: 03c5         	addi	t2, t2, 0x11
40002aaa: 0305         	addi	t1, t1, 0x1
40002aac: 02c5         	addi	t0, t0, 0x11
40002aae: fb059ee3     	bne	a1, a6, 0x40002a6a <main+0x12e>
40002ab2: 0ff0000f     	fence
40002ab6: c0002973     	rdcycle	s2
40002aba: 00000097     	auipc	ra, 0x0
40002abe: 132080e7     	jalr	0x132(ra) <fc1_update_kernel>
40002ac2: 4301         	li	t1, 0x0
40002ac4: 4f01         	li	t5, 0x0
40002ac6: 4c81         	li	s9, 0x0
40002ac8: 01001517     	auipc	a0, 0x1001
40002acc: 00001597     	auipc	a1, 0x1
40002ad0: 01801617     	auipc	a2, 0x1801
40002ad4: 02001697     	auipc	a3, 0x2001
40002ad8: 5e89         	li	t4, -0x1e
40002ada: 0ff0000f     	fence
40002ade: c0002873     	rdcycle	a6
40002ae2: 4325c737     	lui	a4, 0x4325c
40002ae6: 03d00293     	li	t0, 0x3d
40002aea: 00800b37     	lui	s6, 0x800
40002aee: 3f0007b7     	lui	a5, 0x3f000
40002af2: 4385         	li	t2, 0x1
40002af4: bb850893     	addi	a7, a0, -0x448
40002af8: b3458f93     	addi	t6, a1, -0x4cc
40002afc: bb060a13     	addi	s4, a2, -0x450
40002b00: bac68a93     	addi	s5, a3, -0x454
40002b04: 53f70c13     	addi	s8, a4, 0x53f
40002b08: f00787d3     	fmv.w.x	fa5, a5
40002b0c: 1c02         	slli	s8, s8, 0x20
40002b0e: 03ae         	slli	t2, t2, 0xb
40002b10: 6e05         	lui	t3, 0x1
40002b12: 8bc6         	mv	s7, a7
40002b14: a811         	j	0x40002b28 <main+0x1ec>
40002b16: 0f05         	addi	t5, t5, 0x1
40002b18: 9b9e         	add	s7, s7, t2
40002b1a: 9f9e         	add	t6, t6, t2
40002b1c: 9a1e         	add	s4, s4, t2
40002b1e: 9a9e         	add	s5, s5, t2
40002b20: 0ec5         	addi	t4, t4, 0x11
40002b22: 0345         	addi	t1, t1, 0x11
40002b24: 07cf0463     	beq	t5, t3, 0x40002b8c <main+0x250>
40002b28: 00bf1513     	slli	a0, t5, 0xb
40002b2c: 954e         	add	a0, a0, s3
40002b2e: 00a88d33     	add	s10, a7, a0
40002b32: 861a         	mv	a2, t1
40002b34: 84f6         	mv	s1, t4
40002b36: 8756         	mv	a4, s5
40002b38: 87d2         	mv	a5, s4
40002b3a: 86fe         	mv	a3, t6
40002b3c: 855e         	mv	a0, s7
40002b3e: a811         	j	0x40002b52 <main+0x216>
40002b40: 0c85         	addi	s9, s9, 0x1
40002b42: 0511         	addi	a0, a0, 0x4
40002b44: 0691         	addi	a3, a3, 0x4
40002b46: 0791         	addi	a5, a5, 0x4
40002b48: 0711         	addi	a4, a4, 0x4
40002b4a: 048d         	addi	s1, s1, 0x3
40002b4c: 060d         	addi	a2, a2, 0x3
40002b4e: fda504e3     	beq	a0, s10, 0x40002b16 <main+0x1da>
40002b52: 4100         	lw	s0, 0x0(a0)
40002b54: 428c         	lw	a1, 0x0(a3)
40002b56: feb415e3     	bne	s0, a1, 0x40002b40 <main+0x204>
40002b5a: 438c         	lw	a1, 0x0(a5)
40002b5c: 01668433     	add	s0, a3, s6
40002b60: 4000         	lw	s0, 0x0(s0)
40002b62: fc859fe3     	bne	a1, s0, 0x40002b40 <main+0x204>
40002b66: 02061593     	slli	a1, a2, 0x20
40002b6a: 0385b5b3     	mulhu	a1, a1, s8
40002b6e: 9191         	srli	a1, a1, 0x24
40002b70: 025585b3     	mul	a1, a1, t0
40002b74: 40b485bb     	subw	a1, s1, a1
40002b78: 4300         	lw	s0, 0x0(a4)
40002b7a: d005f753     	fcvt.s.w	fa4, a1
40002b7e: 10f77753     	fmul.s	fa4, fa4, fa5
40002b82: e00705d3     	fmv.x.w	a1, fa4
40002b86: fab41de3     	bne	s0, a1, 0x40002b40 <main+0x204>
40002b8a: bf65         	j	0x40002b42 <main+0x206>
40002b8c: 41280633     	sub	a2, a6, s2
40002b90: 00001517     	auipc	a0, 0x1
40002b94: 9c250513     	addi	a0, a0, -0x63e
40002b98: 4581         	li	a1, 0x0
40002b9a: 86e6         	mv	a3, s9
40002b9c: fffff097     	auipc	ra, 0xfffff
40002ba0: e1e080e7     	jalr	-0x1e2(ra) <timer+0xfd7fe33a>
40002ba4: 019034b3     	snez	s1, s9
40002ba8: 000c9763     	bnez	s9, 0x40002bb6 <main+0x27a>
40002bac: 00001517     	auipc	a0, 0x1
40002bb0: 9a150593     	addi	a1, a0, -0x65f
40002bb4: a029         	j	0x40002bbe <main+0x282>
40002bb6: 00001517     	auipc	a0, 0x1
40002bba: 99250593     	addi	a1, a0, -0x66e
40002bbe: 00001517     	auipc	a0, 0x1
40002bc2: 9cf50513     	addi	a0, a0, -0x631
40002bc6: fffff097     	auipc	ra, 0xfffff
40002bca: df4080e7     	jalr	-0x20c(ra) <timer+0xfd7fe33a>
40002bce: 8526         	mv	a0, s1
40002bd0: 60e6         	ld	ra, 0x58(sp)
40002bd2: 6446         	ld	s0, 0x50(sp)
40002bd4: 64a6         	ld	s1, 0x48(sp)
40002bd6: 6906         	ld	s2, 0x40(sp)
40002bd8: 79e2         	ld	s3, 0x38(sp)
40002bda: 7a42         	ld	s4, 0x30(sp)
40002bdc: 7aa2         	ld	s5, 0x28(sp)
40002bde: 7b02         	ld	s6, 0x20(sp)
40002be0: 6be2         	ld	s7, 0x18(sp)
40002be2: 6c42         	ld	s8, 0x10(sp)
40002be4: 6ca2         	ld	s9, 0x8(sp)
40002be6: 6d02         	ld	s10, 0x0(sp)
40002be8: 6125         	addi	sp, sp, 0x60
40002bea: 8082         	ret
