
/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/artifacts/fc/fpga_single_sweep_20261114/images/10c570ffca984af1af56fd05/spike/study.elf:	file format elf64-littleriscv

Disassembly of section .text.main:

0000000081001bf4 <main>:
81001bf4: 711d         	addi	sp, sp, -0x60
81001bf6: ec86         	sd	ra, 0x58(sp)
81001bf8: e8a2         	sd	s0, 0x50(sp)
81001bfa: e4a6         	sd	s1, 0x48(sp)
81001bfc: e0ca         	sd	s2, 0x40(sp)
81001bfe: fc4e         	sd	s3, 0x38(sp)
81001c00: f852         	sd	s4, 0x30(sp)
81001c02: f456         	sd	s5, 0x28(sp)
81001c04: f05a         	sd	s6, 0x20(sp)
81001c06: ec5e         	sd	s7, 0x18(sp)
81001c08: e862         	sd	s8, 0x10(sp)
81001c0a: e466         	sd	s9, 0x8(sp)
81001c0c: e06a         	sd	s10, 0x0(sp)
81001c0e: 4881         	li	a7, 0x0
81001c10: 4281         	li	t0, 0x0
81001c12: 4e81         	li	t4, 0x0
81001c14: 53a1         	li	t2, -0x18
81001c16: 5e31         	li	t3, -0x14
81001c18: 00002517     	auipc	a0, 0x2
81001c1c: 00802597     	auipc	a1, 0x802
81001c20: 4985         	li	s3, 0x1
81001c22: 53978637     	lui	a2, 0x53978
81001c26: 03100913     	li	s2, 0x31
81001c2a: c7ce16b7     	lui	a3, 0xc7ce1
81001c2e: 02900a13     	li	s4, 0x29
81001c32: 3e000737     	lui	a4, 0x3e000
81001c36: 56850813     	addi	a6, a0, 0x568
81001c3a: 56458f13     	addi	t5, a1, 0x564
81001c3e: 09ae         	slli	s3, s3, 0xb
81001c40: 29d60a93     	addi	s5, a2, 0x29d
81001c44: c7d68593     	addi	a1, a3, -0x383
81001c48: f00707d3     	fmv.w.x	fa5, a4
81001c4c: 1a82         	slli	s5, s5, 0x20
81001c4e: 02059b13     	slli	s6, a1, 0x20
81001c52: 6305         	lui	t1, 0x1
81001c54: 8fc2         	mv	t6, a6
81001c56: 00be9513     	slli	a0, t4, 0xb
81001c5a: 954e         	add	a0, a0, s3
81001c5c: 00a80bb3     	add	s7, a6, a0
81001c60: 847a         	mv	s0, t5
81001c62: 86fe         	mv	a3, t6
81001c64: 8646         	mv	a2, a7
81001c66: 87f2         	mv	a5, t3
81001c68: 8496         	mv	s1, t0
81001c6a: 851e         	mv	a0, t2
81001c6c: 02049593     	slli	a1, s1, 0x20
81001c70: 02061713     	slli	a4, a2, 0x20
81001c74: 0495         	addi	s1, s1, 0x5
81001c76: 061d         	addi	a2, a2, 0x7
81001c78: 0355b5b3     	mulhu	a1, a1, s5
81001c7c: 03673733     	mulhu	a4, a4, s6
81001c80: 9191         	srli	a1, a1, 0x24
81001c82: 9315         	srli	a4, a4, 0x25
81001c84: 032585b3     	mul	a1, a1, s2
81001c88: 03470733     	mul	a4, a4, s4
81001c8c: 40b505bb     	subw	a1, a0, a1
81001c90: 40e7873b     	subw	a4, a5, a4
81001c94: 0515         	addi	a0, a0, 0x5
81001c96: 079d         	addi	a5, a5, 0x7
81001c98: d0077753     	fcvt.s.w	fa4, a4
81001c9c: 10f77753     	fmul.s	fa4, fa4, fa5
81001ca0: 00e6a027     	fsw	fa4, 0x0(a3)
81001ca4: d005f753     	fcvt.s.w	fa4, a1
81001ca8: 10f77753     	fmul.s	fa4, fa4, fa5
81001cac: 00e42027     	fsw	fa4, 0x0(s0)
81001cb0: 0691         	addi	a3, a3, 0x4
81001cb2: 0411         	addi	s0, s0, 0x4
81001cb4: fb769ce3     	bne	a3, s7, 0x81001c6c <main+0x78>
81001cb8: 0e85         	addi	t4, t4, 0x1
81001cba: 03ad         	addi	t2, t2, 0xb
81001cbc: 02ad         	addi	t0, t0, 0xb
81001cbe: 0e0d         	addi	t3, t3, 0x3
81001cc0: 088d         	addi	a7, a7, 0x3
81001cc2: 9fce         	add	t6, t6, s3
81001cc4: 9f4e         	add	t5, t5, s3
81001cc6: f86e98e3     	bne	t4, t1, 0x81001c56 <main+0x62>
81001cca: 4281         	li	t0, 0x0
81001ccc: 4581         	li	a1, 0x0
81001cce: 00002517     	auipc	a0, 0x2
81001cd2: 3c23d637     	lui	a2, 0x3c23d
81001cd6: 01002717     	auipc	a4, 0x1002
81001cda: 5389         	li	t2, -0x1e
81001cdc: 4325c7b7     	lui	a5, 0x4325c
81001ce0: 3f0006b7     	lui	a3, 0x3f000
81001ce4: f00687d3     	fmv.w.x	fa5, a3
81001ce8: 03d00693     	li	a3, 0x3d
81001cec: 70a60613     	addi	a2, a2, 0x70a
81001cf0: 4aa70893     	addi	a7, a4, 0x4aa
81001cf4: 53f78793     	addi	a5, a5, 0x53f
81001cf8: 42c52923     	sw	a2, 0x432(a0)
81001cfc: 1782         	slli	a5, a5, 0x20
81001cfe: 6805         	lui	a6, 0x1
81001d00: 8346         	mv	t1, a7
81001d02: 00b59513     	slli	a0, a1, 0xb
81001d06: 954e         	add	a0, a0, s3
81001d08: 00a88433     	add	s0, a7, a0
81001d0c: 8496         	mv	s1, t0
81001d0e: 861e         	mv	a2, t2
81001d10: 871a         	mv	a4, t1
81001d12: 02049513     	slli	a0, s1, 0x20
81001d16: 02f53533     	mulhu	a0, a0, a5
81001d1a: 9111         	srli	a0, a0, 0x24
81001d1c: 02d50533     	mul	a0, a0, a3
81001d20: 40a6053b     	subw	a0, a2, a0
81001d24: d0057753     	fcvt.s.w	fa4, a0
81001d28: 10f77753     	fmul.s	fa4, fa4, fa5
81001d2c: 00e72027     	fsw	fa4, 0x0(a4)
81001d30: 0711         	addi	a4, a4, 0x4
81001d32: 060d         	addi	a2, a2, 0x3
81001d34: 048d         	addi	s1, s1, 0x3
81001d36: fc871ee3     	bne	a4, s0, 0x81001d12 <main+0x11e>
81001d3a: 0585         	addi	a1, a1, 0x1
81001d3c: 7ff30313     	addi	t1, t1, 0x7ff
81001d40: 03c5         	addi	t2, t2, 0x11
81001d42: 0305         	addi	t1, t1, 0x1
81001d44: 02c5         	addi	t0, t0, 0x11
81001d46: fb059ee3     	bne	a1, a6, 0x81001d02 <main+0x10e>
81001d4a: 0ff0000f     	fence
81001d4e: c0002973     	rdcycle	s2
81001d52: 00000097     	auipc	ra, 0x0
81001d56: 132080e7     	jalr	0x132(ra) <fc1_update_kernel>
81001d5a: 4301         	li	t1, 0x0
81001d5c: 4f01         	li	t5, 0x0
81001d5e: 4c81         	li	s9, 0x0
81001d60: 00002517     	auipc	a0, 0x2
81001d64: fefff597     	auipc	a1, 0xfefff
81001d68: 00802617     	auipc	a2, 0x802
81001d6c: 01002697     	auipc	a3, 0x1002
81001d70: 5e89         	li	t4, -0x1e
81001d72: 0ff0000f     	fence
81001d76: c0002873     	rdcycle	a6
81001d7a: 4325c737     	lui	a4, 0x4325c
81001d7e: 03d00293     	li	t0, 0x3d
81001d82: 00800b37     	lui	s6, 0x800
81001d86: 3f0007b7     	lui	a5, 0x3f000
81001d8a: 4385         	li	t2, 0x1
81001d8c: 42050893     	addi	a7, a0, 0x420
81001d90: 99c58f93     	addi	t6, a1, -0x664
81001d94: 41860a13     	addi	s4, a2, 0x418
81001d98: 41468a93     	addi	s5, a3, 0x414
81001d9c: 53f70c13     	addi	s8, a4, 0x53f
81001da0: f00787d3     	fmv.w.x	fa5, a5
81001da4: 1c02         	slli	s8, s8, 0x20
81001da6: 03ae         	slli	t2, t2, 0xb
81001da8: 6e05         	lui	t3, 0x1
81001daa: 8bc6         	mv	s7, a7
81001dac: a811         	j	0x81001dc0 <main+0x1cc>
81001dae: 0f05         	addi	t5, t5, 0x1
81001db0: 9b9e         	add	s7, s7, t2
81001db2: 9f9e         	add	t6, t6, t2
81001db4: 9a1e         	add	s4, s4, t2
81001db6: 9a9e         	add	s5, s5, t2
81001db8: 0ec5         	addi	t4, t4, 0x11
81001dba: 0345         	addi	t1, t1, 0x11
81001dbc: 07cf0463     	beq	t5, t3, 0x81001e24 <main+0x230>
81001dc0: 00bf1513     	slli	a0, t5, 0xb
81001dc4: 954e         	add	a0, a0, s3
81001dc6: 00a88d33     	add	s10, a7, a0
81001dca: 861a         	mv	a2, t1
81001dcc: 84f6         	mv	s1, t4
81001dce: 8756         	mv	a4, s5
81001dd0: 87d2         	mv	a5, s4
81001dd2: 86fe         	mv	a3, t6
81001dd4: 855e         	mv	a0, s7
81001dd6: a811         	j	0x81001dea <main+0x1f6>
81001dd8: 0c85         	addi	s9, s9, 0x1
81001dda: 0511         	addi	a0, a0, 0x4
81001ddc: 0691         	addi	a3, a3, 0x4
81001dde: 0791         	addi	a5, a5, 0x4
81001de0: 0711         	addi	a4, a4, 0x4
81001de2: 048d         	addi	s1, s1, 0x3
81001de4: 060d         	addi	a2, a2, 0x3
81001de6: fda504e3     	beq	a0, s10, 0x81001dae <main+0x1ba>
81001dea: 4100         	lw	s0, 0x0(a0)
81001dec: 428c         	lw	a1, 0x0(a3)
81001dee: feb415e3     	bne	s0, a1, 0x81001dd8 <main+0x1e4>
81001df2: 438c         	lw	a1, 0x0(a5)
81001df4: 01668433     	add	s0, a3, s6
81001df8: 4000         	lw	s0, 0x0(s0)
81001dfa: fc859fe3     	bne	a1, s0, 0x81001dd8 <main+0x1e4>
81001dfe: 02061593     	slli	a1, a2, 0x20
81001e02: 0385b5b3     	mulhu	a1, a1, s8
81001e06: 9191         	srli	a1, a1, 0x24
81001e08: 025585b3     	mul	a1, a1, t0
81001e0c: 40b485bb     	subw	a1, s1, a1
81001e10: 4300         	lw	s0, 0x0(a4)
81001e12: d005f753     	fcvt.s.w	fa4, a1
81001e16: 10f77753     	fmul.s	fa4, fa4, fa5
81001e1a: e00705d3     	fmv.x.w	a1, fa4
81001e1e: fab41de3     	bne	s0, a1, 0x81001dd8 <main+0x1e4>
81001e22: bf65         	j	0x81001dda <main+0x1e6>
81001e24: 41280633     	sub	a2, a6, s2
81001e28: feffe517     	auipc	a0, 0xfeffe
81001e2c: 49c50513     	addi	a0, a0, 0x49c
81001e30: 4581         	li	a1, 0x0
81001e32: 86e6         	mv	a3, s9
81001e34: fffff097     	auipc	ra, 0xfffff
81001e38: fca080e7     	jalr	-0x36(ra) <_tbss_end+0xfe7fcc7e>
81001e3c: 019034b3     	snez	s1, s9
81001e40: 000c9763     	bnez	s9, 0x81001e4e <main+0x25a>
81001e44: feffe517     	auipc	a0, 0xfeffe
81001e48: 47150593     	addi	a1, a0, 0x471
81001e4c: a029         	j	0x81001e56 <main+0x262>
81001e4e: feffe517     	auipc	a0, 0xfeffe
81001e52: 46250593     	addi	a1, a0, 0x462
81001e56: feffe517     	auipc	a0, 0xfeffe
81001e5a: 4a950513     	addi	a0, a0, 0x4a9
81001e5e: fffff097     	auipc	ra, 0xfffff
81001e62: fa0080e7     	jalr	-0x60(ra) <_tbss_end+0xfe7fcc7e>
81001e66: 8526         	mv	a0, s1
81001e68: 60e6         	ld	ra, 0x58(sp)
81001e6a: 6446         	ld	s0, 0x50(sp)
81001e6c: 64a6         	ld	s1, 0x48(sp)
81001e6e: 6906         	ld	s2, 0x40(sp)
81001e70: 79e2         	ld	s3, 0x38(sp)
81001e72: 7a42         	ld	s4, 0x30(sp)
81001e74: 7aa2         	ld	s5, 0x28(sp)
81001e76: 7b02         	ld	s6, 0x20(sp)
81001e78: 6be2         	ld	s7, 0x18(sp)
81001e7a: 6c42         	ld	s8, 0x10(sp)
81001e7c: 6ca2         	ld	s9, 0x8(sp)
81001e7e: 6d02         	ld	s10, 0x0(sp)
81001e80: 6125         	addi	sp, sp, 0x60
81001e82: 8082         	ret
