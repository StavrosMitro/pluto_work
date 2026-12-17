
/tmp/fc1-dinput-spill/transposed_m1_uk3_uvi1_uj2_db/study.elf:	file format elf64-littleriscv

Disassembly of section .text:

0000000040001d9c <fc1_dinput_transposed_m1_uk3_uvi1_uj2_db>:
40001d9c: 7171         	addi	sp, sp, -0xb0
40001d9e: f506         	sd	ra, 0xa8(sp)
40001da0: f122         	sd	s0, 0xa0(sp)
40001da2: ed26         	sd	s1, 0x98(sp)
40001da4: e94a         	sd	s2, 0x90(sp)
40001da6: e54e         	sd	s3, 0x88(sp)
40001da8: e152         	sd	s4, 0x80(sp)
40001daa: fcd6         	sd	s5, 0x78(sp)
40001dac: f8da         	sd	s6, 0x70(sp)
40001dae: f4de         	sd	s7, 0x68(sp)
40001db0: f0e2         	sd	s8, 0x60(sp)
40001db2: ece6         	sd	s9, 0x58(sp)
40001db4: e8ea         	sd	s10, 0x50(sp)
40001db6: e4ee         	sd	s11, 0x48(sp)
40001db8: 02000293     	li	t0, 0x20
40001dbc: 02100f93     	li	t6, 0x21
40001dc0: 0d02fd57     	vsetvli	s10, t0, e32, m1, ta, ma
40001dc4: 00122517     	auipc	a0, 0x122
40001dc8: 000a2597     	auipc	a1, 0xa2
40001dcc: 93c50393     	addi	t2, a0, -0x6c4
40001dd0: 002d1c93     	slli	s9, s10, 0x2
40001dd4: 90858613     	addi	a2, a1, -0x6f8
40001dd8: 1bfd5b63     	bge	s10, t6, 0x40001f8e <fc1_dinput_transposed_m1_uk3_uvi1_uj2_db+0x1f2>
40001ddc: 4781         	li	a5, 0x0
40001dde: 4401         	li	s0, 0x0
40001de0: 6505         	lui	a0, 0x1
40001de2: 008005b7     	lui	a1, 0x800
40001de6: 7ff38693     	addi	a3, t2, 0x7ff
40001dea: 00922717     	auipc	a4, 0x922
40001dee: 4a8d         	li	s5, 0x3
40001df0: 000804b7     	lui	s1, 0x80
40001df4: 2511         	addiw	a0, a0, 0x4
40001df6: 80458b1b     	addiw	s6, a1, -0x7fc
40001dfa: 00568293     	addi	t0, a3, 0x5
40001dfe: 91670f13     	addi	t5, a4, -0x6ea
40001e02: 9045859b     	addiw	a1, a1, -0x6fc
40001e06: e42e         	sd	a1, 0x8(sp)
40001e08: 0aae         	slli	s5, s5, 0xb
40001e0a: f804889b     	addiw	a7, s1, -0x80
40001e0e: 00a38c33     	add	s8, t2, a0
40001e12: 9b1e         	add	s6, s6, t2
40001e14: 891e         	mv	s2, t2
40001e16: e046         	sd	a7, 0x0(sp)
40001e18: f05a         	sd	s6, 0x20(sp)
40001e1a: 4481         	li	s1, 0x0
40001e1c: 4681         	li	a3, 0x0
40001e1e: e0be         	sd	a5, 0x40(sp)
40001e20: 00879513     	slli	a0, a5, 0x8
40001e24: e822         	sd	s0, 0x10(sp)
40001e26: 04040593     	addi	a1, s0, 0x40
40001e2a: fc2e         	sd	a1, 0x38(sp)
40001e2c: ec4a         	sd	s2, 0x18(sp)
40001e2e: f462         	sd	s8, 0x28(sp)
40001e30: f816         	sd	t0, 0x30(sp)
40001e32: 00750433     	add	s0, a0, t2
40001e36: 7ff50513     	addi	a0, a0, 0x7ff
40001e3a: 65a2         	ld	a1, 0x8(sp)
40001e3c: 942e         	add	s0, s0, a1
40001e3e: 10550d93     	addi	s11, a0, 0x105
40001e42: 408d         	li	ra, 0x3
40001e44: 4a01         	li	s4, 0x0
40001e46: 00b49513     	slli	a0, s1, 0xb
40001e4a: 00c49593     	slli	a1, s1, 0xc
40001e4e: 00168313     	addi	t1, a3, 0x1
40001e52: 00268e93     	addi	t4, a3, 0x2
40001e56: 952e         	add	a0, a0, a1
40001e58: 031e         	slli	t1, t1, 0x7
40001e5a: 956e         	add	a0, a0, s11
40001e5c: 8b1e         	mv	s6, t2
40001e5e: 00a38e33     	add	t3, t2, a0
40001e62: 0e9e         	slli	t4, t4, 0x7
40001e64: 88fa         	mv	a7, t5
40001e66: 856a         	mv	a0, s10
40001e68: 00769593     	slli	a1, a3, 0x7
40001e6c: 002a1393     	slli	t2, s4, 0x2
40001e70: 00660833     	add	a6, a2, t1
40001e74: 01d60733     	add	a4, a2, t4
40001e78: 95b2         	add	a1, a1, a2
40001e7a: 981e         	add	a6, a6, t2
40001e7c: 007589b3     	add	s3, a1, t2
40001e80: 0209e007     	vle32.v	v0, (s3)
40001e84: 02086087     	vle32.v	v1, (a6)
40001e88: 93ba         	add	t2, t2, a4
40001e8a: 0203e107     	vle32.v	v2, (t2)
40001e8e: 8a2a         	mv	s4, a0
40001e90: 874a         	mv	a4, s2
40001e92: 85e2         	mv	a1, s8
40001e94: 8516         	mv	a0, t0
40001e96: 8bc6         	mv	s7, a7
40001e98: 020be187     	vle32.v	v3, (s7)
40001e9c: 00072787     	flw	fa5, 0x0(a4)
40001ea0: 080b8793     	addi	a5, s7, 0x80
40001ea4: b237d057     	vfmacc.vf	v0, fa5, v3
40001ea8: 0207e207     	vle32.v	v4, (a5)
40001eac: ffc52787     	flw	fa5, -0x4(a0)
40001eb0: b237d0d7     	vfmacc.vf	v1, fa5, v3
40001eb4: ffc5a787     	flw	fa5, -0x4(a1)
40001eb8: b237d157     	vfmacc.vf	v2, fa5, v3
40001ebc: 00472787     	flw	fa5, 0x4(a4)
40001ec0: b247d057     	vfmacc.vf	v0, fa5, v4
40001ec4: 00052787     	flw	fa5, 0x0(a0)
40001ec8: b247d0d7     	vfmacc.vf	v1, fa5, v4
40001ecc: 0005a787     	flw	fa5, 0x0(a1)
40001ed0: 100b8b93     	addi	s7, s7, 0x100
40001ed4: 0521         	addi	a0, a0, 0x8
40001ed6: 05a1         	addi	a1, a1, 0x8
40001ed8: b247d157     	vfmacc.vf	v2, fa5, v4
40001edc: 0721         	addi	a4, a4, 0x8
40001ede: fbc51de3     	bne	a0, t3, 0x40001e98 <fc1_dinput_transposed_m1_uk3_uvi1_uj2_db+0xfc>
40001ee2: 0209e027     	vse32.v	v0, (s3)
40001ee6: 020860a7     	vse32.v	v1, (a6)
40001eea: 0203e127     	vse32.v	v2, (t2)
40001eee: 01aa0533     	add	a0, s4, s10
40001ef2: 98e6         	add	a7, a7, s9
40001ef4: f7f54ae3     	blt	a0, t6, 0x40001e68 <fc1_dinput_transposed_m1_uk3_uvi1_uj2_db+0xcc>
40001ef8: 0010d513     	srli	a0, ra, 0x1
40001efc: 008d         	addi	ra, ra, 0x3
40001efe: 068d         	addi	a3, a3, 0x3
40001f00: 92d6         	add	t0, t0, s5
40001f02: 9c56         	add	s8, s8, s5
40001f04: 9956         	add	s2, s2, s5
40001f06: 0485         	addi	s1, s1, 0x1
40001f08: 83da         	mv	t2, s6
40001f0a: 7ff00593     	li	a1, 0x7ff
40001f0e: f2b56be3     	bltu	a0, a1, 0x40001e44 <fc1_dinput_transposed_m1_uk3_uvi1_uj2_db+0xa8>
40001f12: 4501         	li	a0, 0x0
40001f14: 84fa         	mv	s1, t5
40001f16: 02000813     	li	a6, 0x20
40001f1a: 72c2         	ld	t0, 0x30(sp)
40001f1c: 6882         	ld	a7, 0x0(sp)
40001f1e: 7c22         	ld	s8, 0x28(sp)
40001f20: 7b02         	ld	s6, 0x20(sp)
40001f22: 6962         	ld	s2, 0x18(sp)
40001f24: 00251593     	slli	a1, a0, 0x2
40001f28: 95b2         	add	a1, a1, a2
40001f2a: 011586b3     	add	a3, a1, a7
40001f2e: 0206e007     	vle32.v	v0, (a3)
40001f32: 875a         	mv	a4, s6
40001f34: 85a6         	mv	a1, s1
40001f36: 0205e087     	vle32.v	v1, (a1)
40001f3a: ffc72787     	flw	fa5, -0x4(a4)
40001f3e: 08058793     	addi	a5, a1, 0x80
40001f42: b217d057     	vfmacc.vf	v0, fa5, v1
40001f46: 0207e107     	vle32.v	v2, (a5)
40001f4a: 00072787     	flw	fa5, 0x0(a4)
40001f4e: 0721         	addi	a4, a4, 0x8
40001f50: b227d057     	vfmacc.vf	v0, fa5, v2
40001f54: 10058593     	addi	a1, a1, 0x100
40001f58: fc871fe3     	bne	a4, s0, 0x40001f36 <fc1_dinput_transposed_m1_uk3_uvi1_uj2_db+0x19a>
40001f5c: 0206e027     	vse32.v	v0, (a3)
40001f60: 956a         	add	a0, a0, s10
40001f62: 94e6         	add	s1, s1, s9
40001f64: fd0540e3     	blt	a0, a6, 0x40001f24 <fc1_dinput_transposed_m1_uk3_uvi1_uj2_db+0x188>
40001f68: 6509         	lui	a0, 0x2
40001f6a: 9f2a         	add	t5, t5, a0
40001f6c: 10028293     	addi	t0, t0, 0x100
40001f70: 100c0c13     	addi	s8, s8, 0x100
40001f74: 10090913     	addi	s2, s2, 0x100
40001f78: 6786         	ld	a5, 0x40(sp)
40001f7a: 0785         	addi	a5, a5, 0x1
40001f7c: 100b0b13     	addi	s6, s6, 0x100
40001f80: 7462         	ld	s0, 0x38(sp)
40001f82: 1c000513     	li	a0, 0x1c0
40001f86: 65c2         	ld	a1, 0x10(sp)
40001f88: e8a5e8e3     	bltu	a1, a0, 0x40001e18 <fc1_dinput_transposed_m1_uk3_uvi1_uj2_db+0x7c>
40001f8c: a685         	j	0x400022ec <fc1_dinput_transposed_m1_uk3_uvi1_uj2_db+0x550>
40001f8e: 4501         	li	a0, 0x0
40001f90: 00921597     	auipc	a1, 0x921
40001f94: 000806b7     	lui	a3, 0x80
40001f98: 00800737     	lui	a4, 0x800
40001f9c: 77058493     	addi	s1, a1, 0x770
40001fa0: f806881b     	addiw	a6, a3, -0x80
40001fa4: 8047041b     	addiw	s0, a4, -0x7fc
40001fa8: 9047079b     	addiw	a5, a4, -0x6fc
40001fac: 008388b3     	add	a7, t2, s0
40001fb0: 979e         	add	a5, a5, t2
40001fb2: 00251593     	slli	a1, a0, 0x2
40001fb6: 95b2         	add	a1, a1, a2
40001fb8: 010586b3     	add	a3, a1, a6
40001fbc: 0206e007     	vle32.v	v0, (a3)
40001fc0: 8746         	mv	a4, a7
40001fc2: 85a6         	mv	a1, s1
40001fc4: 0205e087     	vle32.v	v1, (a1)
40001fc8: ffc72787     	flw	fa5, -0x4(a4)
40001fcc: 08058413     	addi	s0, a1, 0x80
40001fd0: b217d057     	vfmacc.vf	v0, fa5, v1
40001fd4: 02046107     	vle32.v	v2, (s0)
40001fd8: 00072787     	flw	fa5, 0x0(a4)
40001fdc: 0721         	addi	a4, a4, 0x8
40001fde: b227d057     	vfmacc.vf	v0, fa5, v2
40001fe2: 10058593     	addi	a1, a1, 0x100
40001fe6: fcf71fe3     	bne	a4, a5, 0x40001fc4 <fc1_dinput_transposed_m1_uk3_uvi1_uj2_db+0x228>
40001fea: 0206e027     	vse32.v	v0, (a3)
40001fee: 956a         	add	a0, a0, s10
40001ff0: 94e6         	add	s1, s1, s9
40001ff2: fc5540e3     	blt	a0, t0, 0x40001fb2 <fc1_dinput_transposed_m1_uk3_uvi1_uj2_db+0x216>
40001ff6: 4501         	li	a0, 0x0
40001ff8: 00921597     	auipc	a1, 0x921
40001ffc: 6689         	lui	a3, 0x2
40001ffe: 00080737     	lui	a4, 0x80
40002002: 008007b7     	lui	a5, 0x800
40002006: 70858813     	addi	a6, a1, 0x708
4000200a: 0806841b     	addiw	s0, a3, 0x80
4000200e: f807029b     	addiw	t0, a4, -0x80
40002012: 9047871b     	addiw	a4, a5, -0x6fc
40002016: a047849b     	addiw	s1, a5, -0x5fc
4000201a: 9442         	add	s0, s0, a6
4000201c: 00e38333     	add	t1, t2, a4
40002020: 949e         	add	s1, s1, t2
40002022: 02000893     	li	a7, 0x20
40002026: 00251593     	slli	a1, a0, 0x2
4000202a: 95b2         	add	a1, a1, a2
4000202c: 9596         	add	a1, a1, t0
4000202e: 0205e007     	vle32.v	v0, (a1)
40002032: 86a2         	mv	a3, s0
40002034: 879a         	mv	a5, t1
40002036: f8068713     	addi	a4, a3, -0x80
4000203a: 02076087     	vle32.v	v1, (a4)
4000203e: ffc7a787     	flw	fa5, -0x4(a5)
40002042: b217d057     	vfmacc.vf	v0, fa5, v1
40002046: 0206e107     	vle32.v	v2, (a3)
4000204a: 0007a787     	flw	fa5, 0x0(a5)
4000204e: 07a1         	addi	a5, a5, 0x8
40002050: b227d057     	vfmacc.vf	v0, fa5, v2
40002054: 10068693     	addi	a3, a3, 0x100
40002058: fc979fe3     	bne	a5, s1, 0x40002036 <fc1_dinput_transposed_m1_uk3_uvi1_uj2_db+0x29a>
4000205c: 0205e027     	vse32.v	v0, (a1)
40002060: 956a         	add	a0, a0, s10
40002062: 9466         	add	s0, s0, s9
40002064: fd1541e3     	blt	a0, a7, 0x40002026 <fc1_dinput_transposed_m1_uk3_uvi1_uj2_db+0x28a>
40002068: 4501         	li	a0, 0x0
4000206a: 6591         	lui	a1, 0x4
4000206c: 000806b7     	lui	a3, 0x80
40002070: 00800737     	lui	a4, 0x800
40002074: 0805841b     	addiw	s0, a1, 0x80
40002078: f806829b     	addiw	t0, a3, -0x80
4000207c: a047059b     	addiw	a1, a4, -0x5fc
40002080: b047049b     	addiw	s1, a4, -0x4fc
40002084: 9442         	add	s0, s0, a6
40002086: 00b38333     	add	t1, t2, a1
4000208a: 949e         	add	s1, s1, t2
4000208c: 02000893     	li	a7, 0x20
40002090: 00251693     	slli	a3, a0, 0x2
40002094: 96b2         	add	a3, a3, a2
40002096: 00568733     	add	a4, a3, t0
4000209a: 02076007     	vle32.v	v0, (a4)
4000209e: 86a2         	mv	a3, s0
400020a0: 879a         	mv	a5, t1
400020a2: f8068593     	addi	a1, a3, -0x80
400020a6: 0205e087     	vle32.v	v1, (a1)
400020aa: ffc7a787     	flw	fa5, -0x4(a5)
400020ae: b217d057     	vfmacc.vf	v0, fa5, v1
400020b2: 0206e107     	vle32.v	v2, (a3)
400020b6: 0007a787     	flw	fa5, 0x0(a5)
400020ba: 07a1         	addi	a5, a5, 0x8
400020bc: b227d057     	vfmacc.vf	v0, fa5, v2
400020c0: 10068693     	addi	a3, a3, 0x100
400020c4: fc979fe3     	bne	a5, s1, 0x400020a2 <fc1_dinput_transposed_m1_uk3_uvi1_uj2_db+0x306>
400020c8: 02076027     	vse32.v	v0, (a4)
400020cc: 956a         	add	a0, a0, s10
400020ce: 9466         	add	s0, s0, s9
400020d0: fd1540e3     	blt	a0, a7, 0x40002090 <fc1_dinput_transposed_m1_uk3_uvi1_uj2_db+0x2f4>
400020d4: 4501         	li	a0, 0x0
400020d6: 6599         	lui	a1, 0x6
400020d8: 000806b7     	lui	a3, 0x80
400020dc: 00800737     	lui	a4, 0x800
400020e0: 0805841b     	addiw	s0, a1, 0x80
400020e4: f806829b     	addiw	t0, a3, -0x80
400020e8: b047059b     	addiw	a1, a4, -0x4fc
400020ec: c047049b     	addiw	s1, a4, -0x3fc
400020f0: 9442         	add	s0, s0, a6
400020f2: 00b38333     	add	t1, t2, a1
400020f6: 949e         	add	s1, s1, t2
400020f8: 02000893     	li	a7, 0x20
400020fc: 00251693     	slli	a3, a0, 0x2
40002100: 96b2         	add	a3, a3, a2
40002102: 00568733     	add	a4, a3, t0
40002106: 02076007     	vle32.v	v0, (a4)
4000210a: 86a2         	mv	a3, s0
4000210c: 879a         	mv	a5, t1
4000210e: f8068593     	addi	a1, a3, -0x80
40002112: 0205e087     	vle32.v	v1, (a1)
40002116: ffc7a787     	flw	fa5, -0x4(a5)
4000211a: b217d057     	vfmacc.vf	v0, fa5, v1
4000211e: 0206e107     	vle32.v	v2, (a3)
40002122: 0007a787     	flw	fa5, 0x0(a5)
40002126: 07a1         	addi	a5, a5, 0x8
40002128: b227d057     	vfmacc.vf	v0, fa5, v2
4000212c: 10068693     	addi	a3, a3, 0x100
40002130: fc979fe3     	bne	a5, s1, 0x4000210e <fc1_dinput_transposed_m1_uk3_uvi1_uj2_db+0x372>
40002134: 02076027     	vse32.v	v0, (a4)
40002138: 956a         	add	a0, a0, s10
4000213a: 9466         	add	s0, s0, s9
4000213c: fd1540e3     	blt	a0, a7, 0x400020fc <fc1_dinput_transposed_m1_uk3_uvi1_uj2_db+0x360>
40002140: 4501         	li	a0, 0x0
40002142: 65a1         	lui	a1, 0x8
40002144: 000806b7     	lui	a3, 0x80
40002148: 00800737     	lui	a4, 0x800
4000214c: 0805841b     	addiw	s0, a1, 0x80
40002150: f806829b     	addiw	t0, a3, -0x80
40002154: c047059b     	addiw	a1, a4, -0x3fc
40002158: d047049b     	addiw	s1, a4, -0x2fc
4000215c: 9442         	add	s0, s0, a6
4000215e: 00b38333     	add	t1, t2, a1
40002162: 949e         	add	s1, s1, t2
40002164: 02000893     	li	a7, 0x20
40002168: 00251693     	slli	a3, a0, 0x2
4000216c: 96b2         	add	a3, a3, a2
4000216e: 00568733     	add	a4, a3, t0
40002172: 02076007     	vle32.v	v0, (a4)
40002176: 86a2         	mv	a3, s0
40002178: 879a         	mv	a5, t1
4000217a: f8068593     	addi	a1, a3, -0x80
4000217e: 0205e087     	vle32.v	v1, (a1)
40002182: ffc7a787     	flw	fa5, -0x4(a5)
40002186: b217d057     	vfmacc.vf	v0, fa5, v1
4000218a: 0206e107     	vle32.v	v2, (a3)
4000218e: 0007a787     	flw	fa5, 0x0(a5)
40002192: 07a1         	addi	a5, a5, 0x8
40002194: b227d057     	vfmacc.vf	v0, fa5, v2
40002198: 10068693     	addi	a3, a3, 0x100
4000219c: fc979fe3     	bne	a5, s1, 0x4000217a <fc1_dinput_transposed_m1_uk3_uvi1_uj2_db+0x3de>
400021a0: 02076027     	vse32.v	v0, (a4)
400021a4: 956a         	add	a0, a0, s10
400021a6: 9466         	add	s0, s0, s9
400021a8: fd1540e3     	blt	a0, a7, 0x40002168 <fc1_dinput_transposed_m1_uk3_uvi1_uj2_db+0x3cc>
400021ac: 4501         	li	a0, 0x0
400021ae: 65a9         	lui	a1, 0xa
400021b0: 000806b7     	lui	a3, 0x80
400021b4: 00800737     	lui	a4, 0x800
400021b8: 0805841b     	addiw	s0, a1, 0x80
400021bc: f806829b     	addiw	t0, a3, -0x80
400021c0: d047059b     	addiw	a1, a4, -0x2fc
400021c4: e047049b     	addiw	s1, a4, -0x1fc
400021c8: 9442         	add	s0, s0, a6
400021ca: 00b38333     	add	t1, t2, a1
400021ce: 949e         	add	s1, s1, t2
400021d0: 02000893     	li	a7, 0x20
400021d4: 00251693     	slli	a3, a0, 0x2
400021d8: 96b2         	add	a3, a3, a2
400021da: 00568733     	add	a4, a3, t0
400021de: 02076007     	vle32.v	v0, (a4)
400021e2: 86a2         	mv	a3, s0
400021e4: 879a         	mv	a5, t1
400021e6: f8068593     	addi	a1, a3, -0x80
400021ea: 0205e087     	vle32.v	v1, (a1)
400021ee: ffc7a787     	flw	fa5, -0x4(a5)
400021f2: b217d057     	vfmacc.vf	v0, fa5, v1
400021f6: 0206e107     	vle32.v	v2, (a3)
400021fa: 0007a787     	flw	fa5, 0x0(a5)
400021fe: 07a1         	addi	a5, a5, 0x8
40002200: b227d057     	vfmacc.vf	v0, fa5, v2
40002204: 10068693     	addi	a3, a3, 0x100
40002208: fc979fe3     	bne	a5, s1, 0x400021e6 <fc1_dinput_transposed_m1_uk3_uvi1_uj2_db+0x44a>
4000220c: 02076027     	vse32.v	v0, (a4)
40002210: 956a         	add	a0, a0, s10
40002212: 9466         	add	s0, s0, s9
40002214: fd1540e3     	blt	a0, a7, 0x400021d4 <fc1_dinput_transposed_m1_uk3_uvi1_uj2_db+0x438>
40002218: 4501         	li	a0, 0x0
4000221a: 65b1         	lui	a1, 0xc
4000221c: 000806b7     	lui	a3, 0x80
40002220: 00800737     	lui	a4, 0x800
40002224: 0805841b     	addiw	s0, a1, 0x80
40002228: f806829b     	addiw	t0, a3, -0x80
4000222c: e047059b     	addiw	a1, a4, -0x1fc
40002230: f047049b     	addiw	s1, a4, -0xfc
40002234: 9442         	add	s0, s0, a6
40002236: 00b38333     	add	t1, t2, a1
4000223a: 949e         	add	s1, s1, t2
4000223c: 02000893     	li	a7, 0x20
40002240: 00251693     	slli	a3, a0, 0x2
40002244: 96b2         	add	a3, a3, a2
40002246: 00568733     	add	a4, a3, t0
4000224a: 02076007     	vle32.v	v0, (a4)
4000224e: 86a2         	mv	a3, s0
40002250: 879a         	mv	a5, t1
40002252: f8068593     	addi	a1, a3, -0x80
40002256: 0205e087     	vle32.v	v1, (a1)
4000225a: ffc7a787     	flw	fa5, -0x4(a5)
4000225e: b217d057     	vfmacc.vf	v0, fa5, v1
40002262: 0206e107     	vle32.v	v2, (a3)
40002266: 0007a787     	flw	fa5, 0x0(a5)
4000226a: 07a1         	addi	a5, a5, 0x8
4000226c: b227d057     	vfmacc.vf	v0, fa5, v2
40002270: 10068693     	addi	a3, a3, 0x100
40002274: fc979fe3     	bne	a5, s1, 0x40002252 <fc1_dinput_transposed_m1_uk3_uvi1_uj2_db+0x4b6>
40002278: 02076027     	vse32.v	v0, (a4)
4000227c: 956a         	add	a0, a0, s10
4000227e: 9466         	add	s0, s0, s9
40002280: fd1540e3     	blt	a0, a7, 0x40002240 <fc1_dinput_transposed_m1_uk3_uvi1_uj2_db+0x4a4>
40002284: 4501         	li	a0, 0x0
40002286: 65b9         	lui	a1, 0xe
40002288: 000806b7     	lui	a3, 0x80
4000228c: 00800737     	lui	a4, 0x800
40002290: 0805859b     	addiw	a1, a1, 0x80
40002294: f806849b     	addiw	s1, a3, -0x80
40002298: 982e         	add	a6, a6, a1
4000229a: f047041b     	addiw	s0, a4, -0xfc
4000229e: 2711         	addiw	a4, a4, 0x4
400022a0: 941e         	add	s0, s0, t2
400022a2: 00e38ab3     	add	s5, t2, a4
400022a6: 02000893     	li	a7, 0x20
400022aa: 00251593     	slli	a1, a0, 0x2
400022ae: 95b2         	add	a1, a1, a2
400022b0: 95a6         	add	a1, a1, s1
400022b2: 0205e007     	vle32.v	v0, (a1)
400022b6: 8742         	mv	a4, a6
400022b8: 86a2         	mv	a3, s0
400022ba: f8070793     	addi	a5, a4, -0x80
400022be: 0207e087     	vle32.v	v1, (a5)
400022c2: ffc6a787     	flw	fa5, -0x4(a3)
400022c6: b217d057     	vfmacc.vf	v0, fa5, v1
400022ca: 02076107     	vle32.v	v2, (a4)
400022ce: 0006a787     	flw	fa5, 0x0(a3)
400022d2: 06a1         	addi	a3, a3, 0x8
400022d4: b227d057     	vfmacc.vf	v0, fa5, v2
400022d8: 10070713     	addi	a4, a4, 0x100
400022dc: fd569fe3     	bne	a3, s5, 0x400022ba <fc1_dinput_transposed_m1_uk3_uvi1_uj2_db+0x51e>
400022e0: 0205e027     	vse32.v	v0, (a1)
400022e4: 956a         	add	a0, a0, s10
400022e6: 9866         	add	a6, a6, s9
400022e8: fd1541e3     	blt	a0, a7, 0x400022aa <fc1_dinput_transposed_m1_uk3_uvi1_uj2_db+0x50e>
400022ec: 70aa         	ld	ra, 0xa8(sp)
400022ee: 740a         	ld	s0, 0xa0(sp)
400022f0: 64ea         	ld	s1, 0x98(sp)
400022f2: 694a         	ld	s2, 0x90(sp)
400022f4: 69aa         	ld	s3, 0x88(sp)
400022f6: 6a0a         	ld	s4, 0x80(sp)
400022f8: 7ae6         	ld	s5, 0x78(sp)
400022fa: 7b46         	ld	s6, 0x70(sp)
400022fc: 7ba6         	ld	s7, 0x68(sp)
400022fe: 7c06         	ld	s8, 0x60(sp)
40002300: 6ce6         	ld	s9, 0x58(sp)
40002302: 6d46         	ld	s10, 0x50(sp)
40002304: 6da6         	ld	s11, 0x48(sp)
40002306: 614d         	addi	sp, sp, 0xb0
40002308: 8082         	ret
