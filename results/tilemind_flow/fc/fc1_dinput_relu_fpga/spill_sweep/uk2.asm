
/tmp/fc1-dinput-spill/transposed_m1_uk2_uvi1_uj2_db/study.elf:	file format elf64-littleriscv

Disassembly of section .text:

0000000040001d9c <fc1_dinput_transposed_m1_uk2_uvi1_uj2_db>:
40001d9c: 7159         	addi	sp, sp, -0x70
40001d9e: f486         	sd	ra, 0x68(sp)
40001da0: f0a2         	sd	s0, 0x60(sp)
40001da2: eca6         	sd	s1, 0x58(sp)
40001da4: e8ca         	sd	s2, 0x50(sp)
40001da6: e4ce         	sd	s3, 0x48(sp)
40001da8: e0d2         	sd	s4, 0x40(sp)
40001daa: fc56         	sd	s5, 0x38(sp)
40001dac: f85a         	sd	s6, 0x30(sp)
40001dae: f45e         	sd	s7, 0x28(sp)
40001db0: f062         	sd	s8, 0x20(sp)
40001db2: ec66         	sd	s9, 0x18(sp)
40001db4: e86a         	sd	s10, 0x10(sp)
40001db6: e46e         	sd	s11, 0x8(sp)
40001db8: 02000513     	li	a0, 0x20
40001dbc: 0d057c57     	vsetvli	s8, a0, e32, m1, ta, ma
40001dc0: 0f854863     	blt	a0, s8, 0x40001eb0 <fc1_dinput_transposed_m1_uk2_uvi1_uj2_db+0x114>
40001dc4: 4281         	li	t0, 0x0
40001dc6: 4881         	li	a7, 0x0
40001dc8: 002c1c93     	slli	s9, s8, 0x2
40001dcc: 00121517     	auipc	a0, 0x121
40001dd0: 00921597     	auipc	a1, 0x921
40001dd4: 000a1617     	auipc	a2, 0xa1
40001dd8: 02100b93     	li	s7, 0x21
40001ddc: 6305         	lui	t1, 0x1
40001dde: 6809         	lui	a6, 0x2
40001de0: 53450f13     	addi	t5, a0, 0x534
40001de4: 53058f93     	addi	t6, a1, 0x530
40001de8: 4bc60993     	addi	s3, a2, 0x4bc
40001dec: 7fff0393     	addi	t2, t5, 0x7ff
40001df0: 0385         	addi	t2, t2, 0x1
40001df2: 1c000e13     	li	t3, 0x1c0
40001df6: 4a81         	li	s5, 0x0
40001df8: 4b01         	li	s6, 0x0
40001dfa: 8ec6         	mv	t4, a7
40001dfc: 00829513     	slli	a0, t0, 0x8
40001e00: 04088893     	addi	a7, a7, 0x40
40001e04: 7ff50513     	addi	a0, a0, 0x7ff
40001e08: 10150913     	addi	s2, a0, 0x101
40001e0c: 4509         	li	a0, 0x2
40001e0e: 8d1e         	mv	s10, t2
40001e10: 4781         	li	a5, 0x0
40001e12: 8a2a         	mv	s4, a0
40001e14: 00ca9513     	slli	a0, s5, 0xc
40001e18: 001b0593     	addi	a1, s6, 0x1
40001e1c: 007b1d93     	slli	s11, s6, 0x7
40001e20: 954a         	add	a0, a0, s2
40001e22: 9dce         	add	s11, s11, s3
40001e24: 059e         	slli	a1, a1, 0x7
40001e26: 00af06b3     	add	a3, t5, a0
40001e2a: 00b980b3     	add	ra, s3, a1
40001e2e: 877e         	mv	a4, t6
40001e30: 8662         	mv	a2, s8
40001e32: 00279593     	slli	a1, a5, 0x2
40001e36: 00bd8433     	add	s0, s11, a1
40001e3a: 02046007     	vle32.v	v0, (s0)
40001e3e: 9586         	add	a1, a1, ra
40001e40: 0205e087     	vle32.v	v1, (a1)
40001e44: 87b2         	mv	a5, a2
40001e46: 84ea         	mv	s1, s10
40001e48: 863a         	mv	a2, a4
40001e4a: 02066107     	vle32.v	v2, (a2)
40001e4e: 8004a787     	flw	fa5, -0x800(s1)
40001e52: 08060513     	addi	a0, a2, 0x80
40001e56: b227d057     	vfmacc.vf	v0, fa5, v2
40001e5a: 02056187     	vle32.v	v3, (a0)
40001e5e: 0004a787     	flw	fa5, 0x0(s1)
40001e62: b227d0d7     	vfmacc.vf	v1, fa5, v2
40001e66: 8044a787     	flw	fa5, -0x7fc(s1)
40001e6a: b237d057     	vfmacc.vf	v0, fa5, v3
40001e6e: 0044a787     	flw	fa5, 0x4(s1)
40001e72: 04a1         	addi	s1, s1, 0x8
40001e74: b237d0d7     	vfmacc.vf	v1, fa5, v3
40001e78: 10060613     	addi	a2, a2, 0x100
40001e7c: fcd497e3     	bne	s1, a3, 0x40001e4a <fc1_dinput_transposed_m1_uk2_uvi1_uj2_db+0xae>
40001e80: 02046027     	vse32.v	v0, (s0)
40001e84: 0205e0a7     	vse32.v	v1, (a1)
40001e88: 01878633     	add	a2, a5, s8
40001e8c: 9766         	add	a4, a4, s9
40001e8e: fb7642e3     	blt	a2, s7, 0x40001e32 <fc1_dinput_transposed_m1_uk2_uvi1_uj2_db+0x96>
40001e92: 002a0513     	addi	a0, s4, 0x2
40001e96: 0b09         	addi	s6, s6, 0x2
40001e98: 9d1a         	add	s10, s10, t1
40001e9a: fff3059b     	addiw	a1, t1, -0x1
40001e9e: 0a85         	addi	s5, s5, 0x1
40001ea0: f6ba68e3     	bltu	s4, a1, 0x40001e10 <fc1_dinput_transposed_m1_uk2_uvi1_uj2_db+0x74>
40001ea4: 9fc2         	add	t6, t6, a6
40001ea6: 10038393     	addi	t2, t2, 0x100
40001eaa: 0285         	addi	t0, t0, 0x1
40001eac: f5cee5e3     	bltu	t4, t3, 0x40001df6 <fc1_dinput_transposed_m1_uk2_uvi1_uj2_db+0x5a>
40001eb0: 70a6         	ld	ra, 0x68(sp)
40001eb2: 7406         	ld	s0, 0x60(sp)
40001eb4: 64e6         	ld	s1, 0x58(sp)
40001eb6: 6946         	ld	s2, 0x50(sp)
40001eb8: 69a6         	ld	s3, 0x48(sp)
40001eba: 6a06         	ld	s4, 0x40(sp)
40001ebc: 7ae2         	ld	s5, 0x38(sp)
40001ebe: 7b42         	ld	s6, 0x30(sp)
40001ec0: 7ba2         	ld	s7, 0x28(sp)
40001ec2: 7c02         	ld	s8, 0x20(sp)
40001ec4: 6ce2         	ld	s9, 0x18(sp)
40001ec6: 6d42         	ld	s10, 0x10(sp)
40001ec8: 6da2         	ld	s11, 0x8(sp)
40001eca: 6165         	addi	sp, sp, 0x70
40001ecc: 8082         	ret
