
/home/stavros/pluto_work/conv/input_stationary/compiler_probes/is_nchw_conv2_2_preserved_probe_u1_m8_ld.o:	file format elf64-littleriscv

Disassembly of section .text:

0000000000000000 <dse_is_nchw_conv2_2_preserved_probe_u1_m8_ld>:
       0: 7115         	addi	sp, sp, -0xe0
       2: ed86         	sd	ra, 0xd8(sp)
       4: e9a2         	sd	s0, 0xd0(sp)
       6: e5a6         	sd	s1, 0xc8(sp)
       8: e1ca         	sd	s2, 0xc0(sp)
       a: fd4e         	sd	s3, 0xb8(sp)
       c: f952         	sd	s4, 0xb0(sp)
       e: f556         	sd	s5, 0xa8(sp)
      10: f15a         	sd	s6, 0xa0(sp)
      12: ed5e         	sd	s7, 0x98(sp)
      14: e962         	sd	s8, 0x90(sp)
      16: e566         	sd	s9, 0x88(sp)
      18: e16a         	sd	s10, 0x80(sp)
      1a: fcee         	sd	s11, 0x78(sp)
      1c: 4681         	li	a3, 0x0
      1e: 00024537     	lui	a0, 0x24
      22: 00000f37     	lui	t5, 0x0
      26: 000f0f13     	mv	t5, t5
      2a: 65c9         	lui	a1, 0x12
      2c: 00000d37     	lui	s10, 0x0
      30: 000d0d13     	mv	s10, s10
      34: 4e41         	li	t3, 0x10
      36: 04800813     	li	a6, 0x48
      3a: 00000db7     	lui	s11, 0x0
      3e: 000d8d93     	mv	s11, s11
      42: 6621         	lui	a2, 0x8
      44: 2511         	addiw	a0, a0, 0x4
      46: e42a         	sd	a0, 0x8(sp)
      48: 00bf0fb3     	add	t6, t5, a1
      4c: 0045871b     	addiw	a4, a1, 0x4
      50: 0085851b     	addiw	a0, a1, 0x8
      54: 004f0293     	addi	t0, t5, 0x4
      58: 008f0a13     	addi	s4, t5, 0x8
      5c: 966a         	add	a2, a2, s10
      5e: e0b2         	sd	a2, 0x40(sp)
      60: e03a         	sd	a4, 0x0(sp)
      62: 00ef0ab3     	add	s5, t5, a4
      66: 00af0bb3     	add	s7, t5, a0
      6a: 8c7a         	mv	s8, t5
      6c: 4881         	li	a7, 0x0
      6e: 02400513     	li	a0, 0x24
      72: 02a68533     	mul	a0, a3, a0
      76: 51000593     	li	a1, 0x510
      7a: 02b68333     	mul	t1, a3, a1
      7e: 65a2         	ld	a1, 0x8(sp)
      80: 00b50633     	add	a2, a0, a1
      84: 000245b7     	lui	a1, 0x24
      88: 95aa         	add	a1, a1, a0
      8a: f4ae         	sd	a1, 0x68(sp)
      8c: 6582         	ld	a1, 0x0(sp)
      8e: 00b50733     	add	a4, a0, a1
      92: 65c9         	lui	a1, 0x12
      94: 952e         	add	a0, a0, a1
      96: ecaa         	sd	a0, 0x58(sp)
      98: f8b2         	sd	a2, 0x70(sp)
      9a: 0611         	addi	a2, a2, 0x4
      9c: e8b2         	sd	a2, 0x50(sp)
      9e: f0ba         	sd	a4, 0x60(sp)
      a0: 0711         	addi	a4, a4, 0x4
      a2: e4ba         	sd	a4, 0x48(sp)
      a4: 00000537     	lui	a0, 0x0
      a8: 00050513     	mv	a0, a0
      ac: 932a         	add	t1, t1, a0
      ae: ec5e         	sd	s7, 0x18(sp)
      b0: f056         	sd	s5, 0x20(sp)
      b2: fc7e         	sd	t6, 0x38(sp)
      b4: f452         	sd	s4, 0x28(sp)
      b6: f816         	sd	t0, 0x30(sp)
      b8: e862         	sd	s8, 0x10(sp)
      ba: 00289513     	slli	a0, a7, 0x2
      be: 00489593     	slli	a1, a7, 0x4
      c2: 6666         	ld	a2, 0x58(sp)
      c4: 967a         	add	a2, a2, t5
      c6: 40a583b3     	sub	t2, a1, a0
      ca: 8eb6         	mv	t4, a3
      cc: 00d8e533     	or	a0, a7, a3
      d0: 1502         	slli	a0, a0, 0x20
      d2: 02055913     	srli	s2, a0, 0x20
      d6: 961e         	add	a2, a2, t2
      d8: 4b01         	li	s6, 0x0
      da: 00090063     	beqz	s2, 0xda <dse_is_nchw_conv2_2_preserved_probe_u1_m8_ld+0xda>
      de: 87ea         	mv	a5, s10
      e0: 4481         	li	s1, 0x0
      e2: 011b0533     	add	a0, s6, a7
      e6: 030505b3     	mul	a1, a0, a6
      ea: 409e053b     	subw	a0, t3, s1
      ee: 00b306b3     	add	a3, t1, a1
      f2: 00249713     	slli	a4, s1, 0x2
      f6: 0d357457     	vsetvli	s0, a0, e32, m8, ta, ma
      fa: 96ba         	add	a3, a3, a4
      fc: 0206e007     	vle32.v	v0, (a3)
     100: 00e786b3     	add	a3, a5, a4
     104: 8562         	mv	a0, s8
     106: 0206e407     	vle32.v	v8, (a3)
     10a: 00052787     	flw	fa5, 0x0(a0)
     10e: b207d457     	vfmacc.vf	v8, fa5, v0
     112: 0206e427     	vse32.v	v8, (a3)
     116: 7ff50513     	addi	a0, a0, 0x7ff
     11a: 10150513     	addi	a0, a0, 0x101
     11e: 40068693     	addi	a3, a3, 0x400
     122: 00c51063     	bne	a0, a2, 0x122 <dse_is_nchw_conv2_2_preserved_probe_u1_m8_ld+0x122>
     126: 9ca1         	addw	s1, s1, s0
     128: 01c4c063     	blt	s1, t3, 0x128 <dse_is_nchw_conv2_2_preserved_probe_u1_m8_ld+0x128>
     12c: 0b05         	addi	s6, s6, 0x1
     12e: 04078793     	addi	a5, a5, 0x40
     132: 01cb1063     	bne	s6, t3, 0x132 <dse_is_nchw_conv2_2_preserved_probe_u1_m8_ld+0x132>
     136: a001         	j	0x136 <dse_is_nchw_conv2_2_preserved_probe_u1_m8_ld+0x136>
     138: 8cea         	mv	s9, s10
     13a: 4481         	li	s1, 0x0
     13c: 011b0533     	add	a0, s6, a7
     140: 030505b3     	mul	a1, a0, a6
     144: 959a         	add	a1, a1, t1
     146: 409e053b     	subw	a0, t3, s1
     14a: 00249693     	slli	a3, s1, 0x2
     14e: 0d357457     	vsetvli	s0, a0, e32, m8, ta, ma
     152: 00d58533     	add	a0, a1, a3
     156: 02056007     	vle32.v	v0, (a0)
     15a: 96e6         	add	a3, a3, s9
     15c: 856e         	mv	a0, s11
     15e: 87e2         	mv	a5, s8
     160: 00052787     	flw	fa5, 0x0(a0)
     164: 5e07d457     	vfmv.v.f	v8, fa5
     168: 0007a787     	flw	fa5, 0x0(a5)
     16c: b207d457     	vfmacc.vf	v8, fa5, v0
     170: 0206e427     	vse32.v	v8, (a3)
     174: 7ff78713     	addi	a4, a5, 0x7ff
     178: 10170793     	addi	a5, a4, 0x101
     17c: 40068693     	addi	a3, a3, 0x400
     180: 0511         	addi	a0, a0, 0x4
     182: 00c79063     	bne	a5, a2, 0x182 <dse_is_nchw_conv2_2_preserved_probe_u1_m8_ld+0x182>
     186: 9ca1         	addw	s1, s1, s0
     188: 01c4c063     	blt	s1, t3, 0x188 <dse_is_nchw_conv2_2_preserved_probe_u1_m8_ld+0x188>
     18c: 0b05         	addi	s6, s6, 0x1
     18e: 040c8c93     	addi	s9, s9, 0x40
     192: 01cb1063     	bne	s6, t3, 0x192 <dse_is_nchw_conv2_2_preserved_probe_u1_m8_ld+0x192>
     196: 4c81         	li	s9, 0x0
     198: 6646         	ld	a2, 0x50(sp)
     19a: 961e         	add	a2, a2, t2
     19c: 7b46         	ld	s6, 0x70(sp)
     19e: 9b1e         	add	s6, s6, t2
     1a0: 7526         	ld	a0, 0x68(sp)
     1a2: 951e         	add	a0, a0, t2
     1a4: 64a6         	ld	s1, 0x48(sp)
     1a6: 949e         	add	s1, s1, t2
     1a8: 7586         	ld	a1, 0x60(sp)
     1aa: 959e         	add	a1, a1, t2
     1ac: 967a         	add	a2, a2, t5
     1ae: 9b7a         	add	s6, s6, t5
     1b0: 00af03b3     	add	t2, t5, a0
     1b4: 94fa         	add	s1, s1, t5
     1b6: 00bf0533     	add	a0, t5, a1
     1ba: 87ea         	mv	a5, s10
     1bc: 4081         	li	ra, 0x0
     1be: 011c85b3     	add	a1, s9, a7
     1c2: 030585b3     	mul	a1, a1, a6
     1c6: 401e043b     	subw	s0, t3, ra
     1ca: 00b30733     	add	a4, t1, a1
     1ce: 00209693     	slli	a3, ra, 0x2
     1d2: 0d347457     	vsetvli	s0, s0, e32, m8, ta, ma
     1d6: 9736         	add	a4, a4, a3
     1d8: 0711         	addi	a4, a4, 0x4
     1da: 02076007     	vle32.v	v0, (a4)
     1de: 96be         	add	a3, a3, a5
     1e0: 8996         	mv	s3, t0
     1e2: 0206e407     	vle32.v	v8, (a3)
     1e6: 0009a787     	flw	fa5, 0x0(s3)
     1ea: b207d457     	vfmacc.vf	v8, fa5, v0
     1ee: 0206e427     	vse32.v	v8, (a3)
     1f2: 7ff98713     	addi	a4, s3, 0x7ff
     1f6: 10170993     	addi	s3, a4, 0x101
     1fa: 40068693     	addi	a3, a3, 0x400
     1fe: 00a99063     	bne	s3, a0, 0x1fe <dse_is_nchw_conv2_2_preserved_probe_u1_m8_ld+0x1fe>
     202: 008080bb     	addw	ra, ra, s0
     206: 01c0c063     	blt	ra, t3, 0x206 <dse_is_nchw_conv2_2_preserved_probe_u1_m8_ld+0x206>
     20a: 0c85         	addi	s9, s9, 0x1
     20c: 04078793     	addi	a5, a5, 0x40
     210: 01cc9063     	bne	s9, t3, 0x210 <dse_is_nchw_conv2_2_preserved_probe_u1_m8_ld+0x210>
     214: 4c81         	li	s9, 0x0
     216: 856a         	mv	a0, s10
     218: 69a1         	lui	s3, 0x8
     21a: 4581         	li	a1, 0x0
     21c: 011c86b3     	add	a3, s9, a7
     220: 03068433     	mul	s0, a3, a6
     224: 40be06bb     	subw	a3, t3, a1
     228: 00830733     	add	a4, t1, s0
     22c: 00259793     	slli	a5, a1, 0x2
     230: 0d36f6d7     	vsetvli	a3, a3, e32, m8, ta, ma
     234: 973e         	add	a4, a4, a5
     236: 0721         	addi	a4, a4, 0x8
     238: 02076007     	vle32.v	v0, (a4)
     23c: 97aa         	add	a5, a5, a0
     23e: 8752         	mv	a4, s4
     240: 0207e407     	vle32.v	v8, (a5)
     244: 00072787     	flw	fa5, 0x0(a4)
     248: b207d457     	vfmacc.vf	v8, fa5, v0
     24c: 0207e427     	vse32.v	v8, (a5)
     250: 7ff70713     	addi	a4, a4, 0x7ff
     254: 10170713     	addi	a4, a4, 0x101
     258: 40078793     	addi	a5, a5, 0x400
     25c: 00971063     	bne	a4, s1, 0x25c <dse_is_nchw_conv2_2_preserved_probe_u1_m8_ld+0x25c>
     260: 9db5         	addw	a1, a1, a3
     262: 01c5c063     	blt	a1, t3, 0x262 <dse_is_nchw_conv2_2_preserved_probe_u1_m8_ld+0x262>
     266: 0c85         	addi	s9, s9, 0x1
     268: 04050513     	addi	a0, a0, 0x40
     26c: 01cc9063     	bne	s9, t3, 0x26c <dse_is_nchw_conv2_2_preserved_probe_u1_m8_ld+0x26c>
     270: 00090063     	beqz	s2, 0x270 <dse_is_nchw_conv2_2_preserved_probe_u1_m8_ld+0x270>
     274: 4501         	li	a0, 0x0
     276: 013d07b3     	add	a5, s10, s3
     27a: 4581         	li	a1, 0x0
     27c: 011506b3     	add	a3, a0, a7
     280: 03068433     	mul	s0, a3, a6
     284: 40be06bb     	subw	a3, t3, a1
     288: 00830733     	add	a4, t1, s0
     28c: 00259493     	slli	s1, a1, 0x2
     290: 0d36f6d7     	vsetvli	a3, a3, e32, m8, ta, ma
     294: 9726         	add	a4, a4, s1
     296: 02076007     	vle32.v	v0, (a4)
     29a: 94be         	add	s1, s1, a5
     29c: 877e         	mv	a4, t6
     29e: 0204e407     	vle32.v	v8, (s1)
     2a2: 00072787     	flw	fa5, 0x0(a4)
     2a6: b207d457     	vfmacc.vf	v8, fa5, v0
     2aa: 0204e427     	vse32.v	v8, (s1)
     2ae: 7ff70713     	addi	a4, a4, 0x7ff
     2b2: 10170713     	addi	a4, a4, 0x101
     2b6: 40048493     	addi	s1, s1, 0x400
     2ba: 00771063     	bne	a4, t2, 0x2ba <dse_is_nchw_conv2_2_preserved_probe_u1_m8_ld+0x2ba>
     2be: 9db5         	addw	a1, a1, a3
     2c0: 01c5c063     	blt	a1, t3, 0x2c0 <dse_is_nchw_conv2_2_preserved_probe_u1_m8_ld+0x2c0>
     2c4: 0505         	addi	a0, a0, 0x1
     2c6: 04078793     	addi	a5, a5, 0x40
     2ca: 01c51063     	bne	a0, t3, 0x2ca <dse_is_nchw_conv2_2_preserved_probe_u1_m8_ld+0x2ca>
     2ce: a001         	j	0x2ce <dse_is_nchw_conv2_2_preserved_probe_u1_m8_ld+0x2ce>
     2d0: 6c86         	ld	s9, 0x40(sp)
     2d2: 4781         	li	a5, 0x0
     2d4: 01190533     	add	a0, s2, a7
     2d8: 030505b3     	mul	a1, a0, a6
     2dc: 40fe053b     	subw	a0, t3, a5
     2e0: 00b306b3     	add	a3, t1, a1
     2e4: 00279713     	slli	a4, a5, 0x2
     2e8: 0d357457     	vsetvli	s0, a0, e32, m8, ta, ma
     2ec: 96ba         	add	a3, a3, a4
     2ee: 0206e007     	vle32.v	v0, (a3)
     2f2: 00ec86b3     	add	a3, s9, a4
     2f6: 080d8493     	addi	s1, s11, 0x80
     2fa: 857e         	mv	a0, t6
     2fc: 0004a787     	flw	fa5, 0x0(s1)
     300: 5e07d457     	vfmv.v.f	v8, fa5
     304: 00052787     	flw	fa5, 0x0(a0)
     308: b207d457     	vfmacc.vf	v8, fa5, v0
     30c: 0206e427     	vse32.v	v8, (a3)
     310: 40068693     	addi	a3, a3, 0x400
     314: 7ff50513     	addi	a0, a0, 0x7ff
     318: 10150513     	addi	a0, a0, 0x101
     31c: 0491         	addi	s1, s1, 0x4
     31e: 00751063     	bne	a0, t2, 0x31e <dse_is_nchw_conv2_2_preserved_probe_u1_m8_ld+0x31e>
     322: 9fa1         	addw	a5, a5, s0
     324: 01c7c063     	blt	a5, t3, 0x324 <dse_is_nchw_conv2_2_preserved_probe_u1_m8_ld+0x324>
     328: 0905         	addi	s2, s2, 0x1
     32a: 040c8c93     	addi	s9, s9, 0x40
     32e: 01c91063     	bne	s2, t3, 0x32e <dse_is_nchw_conv2_2_preserved_probe_u1_m8_ld+0x32e>
     332: 4501         	li	a0, 0x0
     334: 013d0433     	add	s0, s10, s3
     338: 4581         	li	a1, 0x0
     33a: 011506b3     	add	a3, a0, a7
     33e: 030684b3     	mul	s1, a3, a6
     342: 40be06bb     	subw	a3, t3, a1
     346: 00930733     	add	a4, t1, s1
     34a: 00259793     	slli	a5, a1, 0x2
     34e: 0d36f6d7     	vsetvli	a3, a3, e32, m8, ta, ma
     352: 973e         	add	a4, a4, a5
     354: 0711         	addi	a4, a4, 0x4
     356: 02076007     	vle32.v	v0, (a4)
     35a: 97a2         	add	a5, a5, s0
     35c: 8756         	mv	a4, s5
     35e: 0207e407     	vle32.v	v8, (a5)
     362: 00072787     	flw	fa5, 0x0(a4)
     366: b207d457     	vfmacc.vf	v8, fa5, v0
     36a: 0207e427     	vse32.v	v8, (a5)
     36e: 7ff70713     	addi	a4, a4, 0x7ff
     372: 10170713     	addi	a4, a4, 0x101
     376: 40078793     	addi	a5, a5, 0x400
     37a: 01671063     	bne	a4, s6, 0x37a <dse_is_nchw_conv2_2_preserved_probe_u1_m8_ld+0x37a>
     37e: 9db5         	addw	a1, a1, a3
     380: 01c5c063     	blt	a1, t3, 0x380 <dse_is_nchw_conv2_2_preserved_probe_u1_m8_ld+0x380>
     384: 0505         	addi	a0, a0, 0x1
     386: 04040413     	addi	s0, s0, 0x40
     38a: 01c51063     	bne	a0, t3, 0x38a <dse_is_nchw_conv2_2_preserved_probe_u1_m8_ld+0x38a>
     38e: 4501         	li	a0, 0x0
     390: 013d0433     	add	s0, s10, s3
     394: 4581         	li	a1, 0x0
     396: 011506b3     	add	a3, a0, a7
     39a: 030684b3     	mul	s1, a3, a6
     39e: 40be06bb     	subw	a3, t3, a1
     3a2: 00930733     	add	a4, t1, s1
     3a6: 00259793     	slli	a5, a1, 0x2
     3aa: 0d36f6d7     	vsetvli	a3, a3, e32, m8, ta, ma
     3ae: 973e         	add	a4, a4, a5
     3b0: 0721         	addi	a4, a4, 0x8
     3b2: 02076007     	vle32.v	v0, (a4)
     3b6: 97a2         	add	a5, a5, s0
     3b8: 875e         	mv	a4, s7
     3ba: 0207e407     	vle32.v	v8, (a5)
     3be: 00072787     	flw	fa5, 0x0(a4)
     3c2: b207d457     	vfmacc.vf	v8, fa5, v0
     3c6: 0207e427     	vse32.v	v8, (a5)
     3ca: 7ff70713     	addi	a4, a4, 0x7ff
     3ce: 10170713     	addi	a4, a4, 0x101
     3d2: 40078793     	addi	a5, a5, 0x400
     3d6: 00c71063     	bne	a4, a2, 0x3d6 <dse_is_nchw_conv2_2_preserved_probe_u1_m8_ld+0x3d6>
     3da: 9db5         	addw	a1, a1, a3
     3dc: 01c5c063     	blt	a1, t3, 0x3dc <dse_is_nchw_conv2_2_preserved_probe_u1_m8_ld+0x3dc>
     3e0: 0505         	addi	a0, a0, 0x1
     3e2: 04040413     	addi	s0, s0, 0x40
     3e6: 01c51063     	bne	a0, t3, 0x3e6 <dse_is_nchw_conv2_2_preserved_probe_u1_m8_ld+0x3e6>
     3ea: 0885         	addi	a7, a7, 0x1
     3ec: 0c31         	addi	s8, s8, 0xc
     3ee: 02b1         	addi	t0, t0, 0xc
     3f0: 0a31         	addi	s4, s4, 0xc
     3f2: 0fb1         	addi	t6, t6, 0xc
     3f4: 0ab1         	addi	s5, s5, 0xc
     3f6: 0bb1         	addi	s7, s7, 0xc
     3f8: 86f6         	mv	a3, t4
     3fa: 450d         	li	a0, 0x3
     3fc: 00a89063     	bne	a7, a0, 0x3fc <dse_is_nchw_conv2_2_preserved_probe_u1_m8_ld+0x3fc>
     400: 0685         	addi	a3, a3, 0x1
     402: 6c42         	ld	s8, 0x10(sp)
     404: 024c0c13     	addi	s8, s8, 0x24
     408: 72c2         	ld	t0, 0x30(sp)
     40a: 02428293     	addi	t0, t0, 0x24
     40e: 7a22         	ld	s4, 0x28(sp)
     410: 024a0a13     	addi	s4, s4, 0x24
     414: 7fe2         	ld	t6, 0x38(sp)
     416: 024f8f93     	addi	t6, t6, 0x24
     41a: 7a82         	ld	s5, 0x20(sp)
     41c: 024a8a93     	addi	s5, s5, 0x24
     420: 6be2         	ld	s7, 0x18(sp)
     422: 024b8b93     	addi	s7, s7, 0x24
     426: 04000513     	li	a0, 0x40
     42a: 00a69063     	bne	a3, a0, 0x42a <dse_is_nchw_conv2_2_preserved_probe_u1_m8_ld+0x42a>
     42e: 60ee         	ld	ra, 0xd8(sp)
     430: 644e         	ld	s0, 0xd0(sp)
     432: 64ae         	ld	s1, 0xc8(sp)
     434: 690e         	ld	s2, 0xc0(sp)
     436: 79ea         	ld	s3, 0xb8(sp)
     438: 7a4a         	ld	s4, 0xb0(sp)
     43a: 7aaa         	ld	s5, 0xa8(sp)
     43c: 7b0a         	ld	s6, 0xa0(sp)
     43e: 6bea         	ld	s7, 0x98(sp)
     440: 6c4a         	ld	s8, 0x90(sp)
     442: 6caa         	ld	s9, 0x88(sp)
     444: 6d0a         	ld	s10, 0x80(sp)
     446: 7de6         	ld	s11, 0x78(sp)
     448: 612d         	addi	sp, sp, 0xe0
     44a: 8082         	ret
