
/home/stavros/pluto_work/conv/input_stationary/compiler_probes/is_nchw_conv2_2_scheduled_spatial_u3_m2_ld.o:	file format elf64-littleriscv

Disassembly of section .text:

0000000000000000 <dse_is_nchw_conv2_2_scheduled_spatial_u3_m2_ld>:
       0: 7149         	addi	sp, sp, -0x170
       2: f686         	sd	ra, 0x168(sp)
       4: f2a2         	sd	s0, 0x160(sp)
       6: eea6         	sd	s1, 0x158(sp)
       8: eaca         	sd	s2, 0x150(sp)
       a: e6ce         	sd	s3, 0x148(sp)
       c: e2d2         	sd	s4, 0x140(sp)
       e: fe56         	sd	s5, 0x138(sp)
      10: fa5a         	sd	s6, 0x130(sp)
      12: f65e         	sd	s7, 0x128(sp)
      14: f262         	sd	s8, 0x120(sp)
      16: ee66         	sd	s9, 0x118(sp)
      18: ea6a         	sd	s10, 0x110(sp)
      1a: e66e         	sd	s11, 0x108(sp)
      1c: f082         	sd	zero, 0x60(sp)
      1e: 4381         	li	t2, 0x0
      20: 557d         	li	a0, -0x1
      22: 4e11         	li	t3, 0x4
      24: 00000eb7     	lui	t4, 0x0
      28: 000e8e93     	mv	t4, t4
      2c: 4a41         	li	s4, 0x10
      2e: 04800f13     	li	t5, 0x48
      32: 00000fb7     	lui	t6, 0x0
      36: 000f8f93     	mv	t6, t6
      3a: aaaab5b7     	lui	a1, 0xaaaab
      3e: 4631         	li	a2, 0xc
      40: 02055913     	srli	s2, a0, 0x20
      44: aab58513     	addi	a0, a1, -0x555
      48: 1502         	slli	a0, a0, 0x20
      4a: f5aa         	sd	a0, 0xe8(sp)
      4c: e0ca         	sd	s2, 0x40(sp)
      4e: a001         	j	0x4e <dse_is_nchw_conv2_2_scheduled_spatial_u3_m2_ld+0x4e>
      50: 2385         	addiw	t2, t2, 0x1
      52: 7506         	ld	a0, 0x60(sp)
      54: 050d         	addi	a0, a0, 0x3
      56: f0aa         	sd	a0, 0x60(sp)
      58: 4519         	li	a0, 0x6
      5a: 00a38063     	beq	t2, a0, 0x5a <dse_is_nchw_conv2_2_scheduled_spatial_u3_m2_ld+0x5a>
      5e: 00139513     	slli	a0, t2, 0x1
      62: 007509bb     	addw	s3, a0, t2
      66: 8ace         	mv	s5, s3
      68: 4535         	li	a0, 0xd
      6a: 00a9e063     	bltu	s3, a0, 0x6a <dse_is_nchw_conv2_2_scheduled_spatial_u3_m2_ld+0x6a>
      6e: 4ab5         	li	s5, 0xd
      70: 4b81         	li	s7, 0x0
      72: 002a8c13     	addi	s8, s5, 0x2
      76: ec9e         	sd	t2, 0x58(sp)
      78: e8ce         	sd	s3, 0x50(sp)
      7a: e1d6         	sd	s5, 0xc0(sp)
      7c: e4e2         	sd	s8, 0x48(sp)
      7e: a001         	j	0x7e <dse_is_nchw_conv2_2_scheduled_spatial_u3_m2_ld+0x7e>
      80: 0b85         	addi	s7, s7, 0x1
      82: 04000513     	li	a0, 0x40
      86: 00ab8063     	beq	s7, a0, 0x86 <dse_is_nchw_conv2_2_scheduled_spatial_u3_m2_ld+0x86>
      8a: 4701         	li	a4, 0x0
      8c: 4781         	li	a5, 0x0
      8e: 4481         	li	s1, 0x0
      90: 002b9513     	slli	a0, s7, 0x2
      94: 000005b7     	lui	a1, 0x0
      98: 00058593     	mv	a1, a1
      9c: 00a58cb3     	add	s9, a1, a0
      a0: 450d         	li	a0, 0x3
      a2: f42a         	sd	a0, 0x28(sp)
      a4: f4de         	sd	s7, 0x68(sp)
      a6: f1e6         	sd	s9, 0xe0(sp)
      a8: a001         	j	0xa8 <dse_is_nchw_conv2_2_scheduled_spatial_u3_m2_ld+0xa8>
      aa: 0705         	addi	a4, a4, 0x1
      ac: 6482         	ld	s1, 0x0(sp)
      ae: 0499         	addi	s1, s1, 0x6
      b0: 67a2         	ld	a5, 0x8(sp)
      b2: 0789         	addi	a5, a5, 0x2
      b4: 7522         	ld	a0, 0x28(sp)
      b6: 0509         	addi	a0, a0, 0x2
      b8: f42a         	sd	a0, 0x28(sp)
      ba: 04000513     	li	a0, 0x40
      be: 00a70063     	beq	a4, a0, 0xbe <dse_is_nchw_conv2_2_scheduled_spatial_u3_m2_ld+0xbe>
      c2: 00171513     	slli	a0, a4, 0x1
      c6: 02400593     	li	a1, 0x24
      ca: 02b70db3     	mul	s11, a4, a1
      ce: 51000593     	li	a1, 0x510
      d2: 02b706b3     	mul	a3, a4, a1
      d6: 00250593     	addi	a1, a0, 0x2
      da: ec2e         	sd	a1, 0x18(sp)
      dc: 40a00533     	neg	a0, a0
      e0: e82a         	sd	a0, 0x10(sp)
      e2: 000008b7     	lui	a7, 0x0
      e6: 00088893     	mv	a7, a7
      ea: 98b6         	add	a7, a7, a3
      ec: e43e         	sd	a5, 0x8(sp)
      ee: e026         	sd	s1, 0x0(sp)
      f0: f03a         	sd	a4, 0x20(sp)
      f2: f8ee         	sd	s11, 0x70(sp)
      f4: a001         	j	0xf4 <dse_is_nchw_conv2_2_scheduled_spatial_u3_m2_ld+0xf4>
      f6: 77e2         	ld	a5, 0x38(sp)
      f8: 0785         	addi	a5, a5, 0x1
      fa: 74c2         	ld	s1, 0x30(sp)
      fc: 0489         	addi	s1, s1, 0x2
      fe: 7702         	ld	a4, 0x20(sp)
     100: 7522         	ld	a0, 0x28(sp)
     102: 00a78063     	beq	a5, a0, 0x102 <dse_is_nchw_conv2_2_scheduled_spatial_u3_m2_ld+0x102>
     106: 00179513     	slli	a0, a5, 0x1
     10a: 00e7e0b3     	or	ra, a5, a4
     10e: 66c2         	ld	a3, 0x10(sp)
     110: fc3e         	sd	a5, 0x38(sp)
     112: 97b6         	add	a5, a5, a3
     114: 65e2         	ld	a1, 0x18(sp)
     116: 95aa         	add	a1, a1, a0
     118: f92e         	sd	a1, 0xb0(sp)
     11a: 8e89         	sub	a3, a3, a0
     11c: f536         	sd	a3, 0xa8(sp)
     11e: 00178513     	addi	a0, a5, 0x1
     122: e9aa         	sd	a0, 0xd0(sp)
     124: edbe         	sd	a5, 0xd8(sp)
     126: 0789         	addi	a5, a5, 0x2
     128: e5be         	sd	a5, 0xc8(sp)
     12a: f826         	sd	s1, 0x30(sp)
     12c: 8526         	mv	a0, s1
     12e: fc86         	sd	ra, 0x78(sp)
     130: a001         	j	0x130 <dse_is_nchw_conv2_2_scheduled_spatial_u3_m2_ld+0x130>
     132: 76ea         	ld	a3, 0xb8(sp)
     134: 00168513     	addi	a0, a3, 0x1
     138: 75ca         	ld	a1, 0xb0(sp)
     13a: 00b6f063     	bgeu	a3, a1, 0x13a <dse_is_nchw_conv2_2_scheduled_spatial_u3_m2_ld+0x13a>
     13e: 00a0e5b3     	or	a1, ra, a0
     142: 7d2a         	ld	s10, 0xa8(sp)
     144: fd2a         	sd	a0, 0xb8(sp)
     146: 9d2a         	add	s10, s10, a0
     148: 008b9713     	slli	a4, s7, 0x8
     14c: 00bb9793     	slli	a5, s7, 0xb
     150: 656e         	ld	a0, 0xd8(sp)
     152: 00251693     	slli	a3, a0, 0x2
     156: 00451413     	slli	s0, a0, 0x4
     15a: 00ab9b13     	slli	s6, s7, 0xa
     15e: 82ce         	mv	t0, s3
     160: 007e6063     	bltu	t3, t2, 0x160 <dse_is_nchw_conv2_2_scheduled_spatial_u3_m2_ld+0x160>
     164: f12e         	sd	a1, 0xa0(sp)
     166: 0125f833     	and	a6, a1, s2
     16a: e93a         	sd	a4, 0x90(sp)
     16c: e13e         	sd	a5, 0x80(sp)
     16e: 00e78533     	add	a0, a5, a4
     172: 01be85b3     	add	a1, t4, s11
     176: ed36         	sd	a3, 0x98(sp)
     178: e522         	sd	s0, 0x88(sp)
     17a: 40d404b3     	sub	s1, s0, a3
     17e: 002d1413     	slli	s0, s10, 0x2
     182: 952e         	add	a0, a0, a1
     184: 001d0593     	addi	a1, s10, 0x1
     188: fdae         	sd	a1, 0xf8(sp)
     18a: 9426         	add	s0, s0, s1
     18c: 008500b3     	add	ra, a0, s0
     190: 002d0513     	addi	a0, s10, 0x2
     194: f9aa         	sd	a0, 0xf0(sp)
     196: 7286         	ld	t0, 0x60(sp)
     198: a001         	j	0x198 <dse_is_nchw_conv2_2_scheduled_spatial_u3_m2_ld+0x198>
     19a: 028d         	addi	t0, t0, 0x3
     19c: 005ae063     	bltu	s5, t0, 0x19c <dse_is_nchw_conv2_2_scheduled_spatial_u3_m2_ld+0x19c>
     1a0: 4f81         	li	t6, 0x0
     1a2: 00128513     	addi	a0, t0, 0x1
     1a6: e22a         	sd	a0, 0x100(sp)
     1a8: 00228e93     	addi	t4, t0, 0x2
     1ac: 636e         	ld	t1, 0xd8(sp)
     1ae: 9316         	add	t1, t1, t0
     1b0: 6c4e         	ld	s8, 0xd0(sp)
     1b2: 9c16         	add	s8, s8, t0
     1b4: 6a2e         	ld	s4, 0xc8(sp)
     1b6: 9a16         	add	s4, s4, t0
     1b8: a001         	j	0x1b8 <dse_is_nchw_conv2_2_scheduled_spatial_u3_m2_ld+0x1b8>
     1ba: 00000db7     	lui	s11, 0x0
     1be: 000d8d93     	mv	s11, s11
     1c2: 016d8533     	add	a0, s11, s6
     1c6: 002f9493     	slli	s1, t6, 0x2
     1ca: 001f8693     	addi	a3, t6, 0x1
     1ce: 00750733     	add	a4, a0, t2
     1d2: 012507b3     	add	a5, a0, s2
     1d6: 954e         	add	a0, a0, s3
     1d8: 009705b3     	add	a1, a4, s1
     1dc: 0ac5e007     	vlse32.v	v0, (a1), a2
     1e0: 009785b3     	add	a1, a5, s1
     1e4: 0ac5e107     	vlse32.v	v2, (a1), a2
     1e8: 00269413     	slli	s0, a3, 0x2
     1ec: 94aa         	add	s1, s1, a0
     1ee: 0ac4e207     	vlse32.v	v4, (s1), a2
     1f2: 008705b3     	add	a1, a4, s0
     1f6: 0ac5e307     	vlse32.v	v6, (a1), a2
     1fa: 008785b3     	add	a1, a5, s0
     1fe: 0ac5e407     	vlse32.v	v8, (a1), a2
     202: 002f8493     	addi	s1, t6, 0x2
     206: 942a         	add	s0, s0, a0
     208: 0ac46507     	vlse32.v	v10, (s0), a2
     20c: 00249593     	slli	a1, s1, 0x2
     210: 972e         	add	a4, a4, a1
     212: 97ae         	add	a5, a5, a1
     214: 0ac76607     	vlse32.v	v12, (a4), a2
     218: 0ac7e707     	vlse32.v	v14, (a5), a2
     21c: 952e         	add	a0, a0, a1
     21e: 0ac56807     	vlse32.v	v16, (a0), a2
     222: 01af8533     	add	a0, t6, s10
     226: 04800713     	li	a4, 0x48
     22a: 02e30e33     	mul	t3, t1, a4
     22e: 9e46         	add	t3, t3, a7
     230: 050a         	slli	a0, a0, 0x2
     232: 00ae05b3     	add	a1, t3, a0
     236: 0ac5e907     	vlse32.v	v18, (a1), a2
     23a: 0000a787     	flw	fa5, 0x0(ra)
     23e: 02ec0bb3     	mul	s7, s8, a4
     242: 9bc6         	add	s7, s7, a7
     244: 00ab85b3     	add	a1, s7, a0
     248: b327d057     	vfmacc.vf	v0, fa5, v18
     24c: 0ac5e907     	vlse32.v	v18, (a1), a2
     250: 0000a787     	flw	fa5, 0x0(ra)
     254: 04800f13     	li	t5, 0x48
     258: 02ea0cb3     	mul	s9, s4, a4
     25c: 9cc6         	add	s9, s9, a7
     25e: 9566         	add	a0, a0, s9
     260: b327d157     	vfmacc.vf	v2, fa5, v18
     264: 0ac56907     	vlse32.v	v18, (a0), a2
     268: 0000a787     	flw	fa5, 0x0(ra)
     26c: 756e         	ld	a0, 0xf8(sp)
     26e: 00af853b     	addw	a0, t6, a0
     272: 050a         	slli	a0, a0, 0x2
     274: 00ae05b3     	add	a1, t3, a0
     278: b327d257     	vfmacc.vf	v4, fa5, v18
     27c: 0ac5e907     	vlse32.v	v18, (a1), a2
     280: 0000a787     	flw	fa5, 0x0(ra)
     284: 00ab85b3     	add	a1, s7, a0
     288: b327d357     	vfmacc.vf	v6, fa5, v18
     28c: 0ac5e907     	vlse32.v	v18, (a1), a2
     290: 0000a787     	flw	fa5, 0x0(ra)
     294: 9566         	add	a0, a0, s9
     296: b327d457     	vfmacc.vf	v8, fa5, v18
     29a: 0ac56907     	vlse32.v	v18, (a0), a2
     29e: 0000a787     	flw	fa5, 0x0(ra)
     2a2: 754e         	ld	a0, 0xf0(sp)
     2a4: 00af853b     	addw	a0, t6, a0
     2a8: 050a         	slli	a0, a0, 0x2
     2aa: 00ae05b3     	add	a1, t3, a0
     2ae: b327d557     	vfmacc.vf	v10, fa5, v18
     2b2: 0ac5e907     	vlse32.v	v18, (a1), a2
     2b6: 0000a787     	flw	fa5, 0x0(ra)
     2ba: 016d85b3     	add	a1, s11, s6
     2be: 00ab8733     	add	a4, s7, a0
     2c2: b327d657     	vfmacc.vf	v12, fa5, v18
     2c6: 0ac76907     	vlse32.v	v18, (a4), a2
     2ca: 002f9713     	slli	a4, t6, 0x2
     2ce: 068a         	slli	a3, a3, 0x2
     2d0: 048a         	slli	s1, s1, 0x2
     2d2: 93ae         	add	t2, t2, a1
     2d4: 0000a787     	flw	fa5, 0x0(ra)
     2d8: 992e         	add	s2, s2, a1
     2da: 99ae         	add	s3, s3, a1
     2dc: 9566         	add	a0, a0, s9
     2de: b327d757     	vfmacc.vf	v14, fa5, v18
     2e2: 0ac56907     	vlse32.v	v18, (a0), a2
     2e6: 0000a787     	flw	fa5, 0x0(ra)
     2ea: 00e38533     	add	a0, t2, a4
     2ee: 00e905b3     	add	a1, s2, a4
     2f2: 974e         	add	a4, a4, s3
     2f4: b327d857     	vfmacc.vf	v16, fa5, v18
     2f8: 0ac56027     	vsse32.v	v0, (a0), a2
     2fc: 00d38533     	add	a0, t2, a3
     300: 0ac5e127     	vsse32.v	v2, (a1), a2
     304: 00d905b3     	add	a1, s2, a3
     308: 96ce         	add	a3, a3, s3
     30a: 0ac76227     	vsse32.v	v4, (a4), a2
     30e: 00938733     	add	a4, t2, s1
     312: 0ac56327     	vsse32.v	v6, (a0), a2
     316: 00990533     	add	a0, s2, s1
     31a: 94ce         	add	s1, s1, s3
     31c: 0ac5e427     	vsse32.v	v8, (a1), a2
     320: 0ac6e527     	vsse32.v	v10, (a3), a2
     324: 0ac76627     	vsse32.v	v12, (a4), a2
     328: 0ac56727     	vsse32.v	v14, (a0), a2
     32c: 0ac4e827     	vsse32.v	v16, (s1), a2
     330: 001a9513     	slli	a0, s5, 0x1
     334: 9fd6         	add	t6, t6, s5
     336: 01f50fbb     	addw	t6, a0, t6
     33a: 4539         	li	a0, 0xe
     33c: 00afd063     	bge	t6, a0, 0x33c <dse_is_nchw_conv2_2_scheduled_spatial_u3_m2_ld+0x33c>
     340: 4535         	li	a0, 0xd
     342: 41f5053b     	subw	a0, a0, t6
     346: 00629393     	slli	t2, t0, 0x6
     34a: 6912         	ld	s2, 0x100(sp)
     34c: 091a         	slli	s2, s2, 0x6
     34e: 1502         	slli	a0, a0, 0x20
     350: 75ae         	ld	a1, 0xe8(sp)
     352: 02b53533     	mulhu	a0, a0, a1
     356: 9105         	srli	a0, a0, 0x21
     358: 2505         	addiw	a0, a0, 0x1
     35a: 0d157ad7     	vsetvli	s5, a0, e32, m2, ta, ma
     35e: 006e9993     	slli	s3, t4, 0x6
     362: 00081063     	bnez	a6, 0x362 <dse_is_nchw_conv2_2_scheduled_spatial_u3_m2_ld+0x362>
     366: 750e         	ld	a0, 0xe0(sp)
     368: 00052787     	flw	fa5, 0x0(a0)
     36c: 001f869b     	addiw	a3, t6, 0x1
     370: 5e07d057     	vfmv.v.f	v0, fa5
     374: 5e000157     	vmv.v.v	v2, v0
     378: 5e010257     	vmv.v.v	v4, v2
     37c: 5e020357     	vmv.v.v	v6, v4
     380: 5e030457     	vmv.v.v	v8, v6
     384: 5e040557     	vmv.v.v	v10, v8
     388: 5e050657     	vmv.v.v	v12, v10
     38c: 5e060757     	vmv.v.v	v14, v12
     390: 5e070857     	vmv.v.v	v16, v14
     394: 002f849b     	addiw	s1, t6, 0x2
     398: 00000db7     	lui	s11, 0x0
     39c: 000d8d93     	mv	s11, s11
     3a0: a001         	j	0x3a0 <dse_is_nchw_conv2_2_scheduled_spatial_u3_m2_ld+0x3a0>
     3a2: 4a41         	li	s4, 0x10
     3a4: 453d         	li	a0, 0xf
     3a6: 6a8e         	ld	s5, 0xc0(sp)
     3a8: 01f57063     	bgeu	a0, t6, 0x3a8 <dse_is_nchw_conv2_2_scheduled_spatial_u3_m2_ld+0x3a8>
     3ac: a001         	j	0x3ac <dse_is_nchw_conv2_2_scheduled_spatial_u3_m2_ld+0x3ac>
     3ae: 002f9513     	slli	a0, t6, 0x2
     3b2: 00a386b3     	add	a3, t2, a0
     3b6: 0206e007     	vle32.v	v0, (a3)
     3ba: 00a906b3     	add	a3, s2, a0
     3be: 0206e107     	vle32.v	v2, (a3)
     3c2: 954e         	add	a0, a0, s3
     3c4: 02056207     	vle32.v	v4, (a0)
     3c8: 01af8533     	add	a0, t6, s10
     3cc: 050a         	slli	a0, a0, 0x2
     3ce: 00ae06b3     	add	a3, t3, a0
     3d2: 0206e307     	vle32.v	v6, (a3)
     3d6: 0000a787     	flw	fa5, 0x0(ra)
     3da: 00ab86b3     	add	a3, s7, a0
     3de: b267d057     	vfmacc.vf	v0, fa5, v6
     3e2: 0206e307     	vle32.v	v6, (a3)
     3e6: 0000a787     	flw	fa5, 0x0(ra)
     3ea: 9566         	add	a0, a0, s9
     3ec: b267d157     	vfmacc.vf	v2, fa5, v6
     3f0: 02056307     	vle32.v	v6, (a0)
     3f4: 0000a787     	flw	fa5, 0x0(ra)
     3f8: 002f9513     	slli	a0, t6, 0x2
     3fc: 00a386b3     	add	a3, t2, a0
     400: b267d257     	vfmacc.vf	v4, fa5, v6
     404: 0206e027     	vse32.v	v0, (a3)
     408: 00a906b3     	add	a3, s2, a0
     40c: 0206e127     	vse32.v	v2, (a3)
     410: 954e         	add	a0, a0, s3
     412: 02056227     	vse32.v	v4, (a0)
     416: 00bf8fbb     	addw	t6, t6, a1
     41a: 014fd063     	bge	t6, s4, 0x41a <dse_is_nchw_conv2_2_scheduled_spatial_u3_m2_ld+0x41a>
     41e: 41fa053b     	subw	a0, s4, t6
     422: 0d1575d7     	vsetvli	a1, a0, e32, m2, ta, ma
     426: 00081063     	bnez	a6, 0x426 <dse_is_nchw_conv2_2_scheduled_spatial_u3_m2_ld+0x426>
     42a: 750e         	ld	a0, 0xe0(sp)
     42c: 00052787     	flw	fa5, 0x0(a0)
     430: 5e07d057     	vfmv.v.f	v0, fa5
     434: 5e000157     	vmv.v.v	v2, v0
     438: 5e010257     	vmv.v.v	v4, v2
     43c: a001         	j	0x43c <dse_is_nchw_conv2_2_scheduled_spatial_u3_m2_ld+0x43c>
     43e: 63e6         	ld	t2, 0x58(sp)
     440: 4e11         	li	t3, 0x4
     442: 00000eb7     	lui	t4, 0x0
     446: 000e8e93     	mv	t4, t4
     44a: 00000fb7     	lui	t6, 0x0
     44e: 000f8f93     	mv	t6, t6
     452: 6906         	ld	s2, 0x40(sp)
     454: 69c6         	ld	s3, 0x50(sp)
     456: 7ba6         	ld	s7, 0x68(sp)
     458: 6c26         	ld	s8, 0x48(sp)
     45a: 7c8e         	ld	s9, 0xe0(sp)
     45c: 7dc6         	ld	s11, 0x70(sp)
     45e: 70e6         	ld	ra, 0x78(sp)
     460: 758a         	ld	a1, 0xa0(sp)
     462: 66ea         	ld	a3, 0x98(sp)
     464: 674a         	ld	a4, 0x90(sp)
     466: 642a         	ld	s0, 0x88(sp)
     468: 678a         	ld	a5, 0x80(sp)
     46a: 2281         	sext.w	t0, t0
     46c: 000c051b     	sext.w	a0, s8
     470: 00556063     	bltu	a0, t0, 0x470 <dse_is_nchw_conv2_2_scheduled_spatial_u3_m2_ld+0x470>
     474: 0125f833     	and	a6, a1, s2
     478: 00e785b3     	add	a1, a5, a4
     47c: 01be84b3     	add	s1, t4, s11
     480: 8c15         	sub	s0, s0, a3
     482: 002d1513     	slli	a0, s10, 0x2
     486: 95a6         	add	a1, a1, s1
     488: 9522         	add	a0, a0, s0
     48a: 00a58333     	add	t1, a1, a0
     48e: 00080063     	beqz	a6, 0x48e <dse_is_nchw_conv2_2_scheduled_spatial_u3_m2_ld+0x48e>
     492: 4401         	li	s0, 0x0
     494: 8496         	mv	s1, t0
     496: 656e         	ld	a0, 0xd8(sp)
     498: 00a2853b     	addw	a0, t0, a0
     49c: 03e50533     	mul	a0, a0, t5
     4a0: 408a06bb     	subw	a3, s4, s0
     4a4: 016f8733     	add	a4, t6, s6
     4a8: 00649793     	slli	a5, s1, 0x6
     4ac: 00241593     	slli	a1, s0, 0x2
     4b0: 973e         	add	a4, a4, a5
     4b2: 008d07b3     	add	a5, s10, s0
     4b6: 95ba         	add	a1, a1, a4
     4b8: 00a88733     	add	a4, a7, a0
     4bc: 0d16f6d7     	vsetvli	a3, a3, e32, m2, ta, ma
     4c0: 078a         	slli	a5, a5, 0x2
     4c2: 973e         	add	a4, a4, a5
     4c4: 0205e007     	vle32.v	v0, (a1)
     4c8: 02076107     	vle32.v	v2, (a4)
     4cc: 00032787     	flw	fa5, 0x0(t1)
     4d0: b227d057     	vfmacc.vf	v0, fa5, v2
     4d4: 0205e027     	vse32.v	v0, (a1)
     4d8: 9c35         	addw	s0, s0, a3
     4da: 01444063     	blt	s0, s4, 0x4da <dse_is_nchw_conv2_2_scheduled_spatial_u3_m2_ld+0x4da>
     4de: 00148293     	addi	t0, s1, 0x1
     4e2: 0184e063     	bltu	s1, s8, 0x4e2 <dse_is_nchw_conv2_2_scheduled_spatial_u3_m2_ld+0x4e2>
     4e6: a001         	j	0x4e6 <dse_is_nchw_conv2_2_scheduled_spatial_u3_m2_ld+0x4e6>
     4e8: 4681         	li	a3, 0x0
     4ea: 8816         	mv	a6, t0
     4ec: 656e         	ld	a0, 0xd8(sp)
     4ee: 00a2853b     	addw	a0, t0, a0
     4f2: 03e50533     	mul	a0, a0, t5
     4f6: 9546         	add	a0, a0, a7
     4f8: 40da07bb     	subw	a5, s4, a3
     4fc: 00dd0733     	add	a4, s10, a3
     500: 0d17f7d7     	vsetvli	a5, a5, e32, m2, ta, ma
     504: 000ca787     	flw	fa5, 0x0(s9)
     508: 016f8433     	add	s0, t6, s6
     50c: 070a         	slli	a4, a4, 0x2
     50e: 972a         	add	a4, a4, a0
     510: 5e07d057     	vfmv.v.f	v0, fa5
     514: 02076107     	vle32.v	v2, (a4)
     518: 00681713     	slli	a4, a6, 0x6
     51c: 00032787     	flw	fa5, 0x0(t1)
     520: 9722         	add	a4, a4, s0
     522: 00269493     	slli	s1, a3, 0x2
     526: 9726         	add	a4, a4, s1
     528: b227d057     	vfmacc.vf	v0, fa5, v2
     52c: 02076027     	vse32.v	v0, (a4)
     530: 9ebd         	addw	a3, a3, a5
     532: 0146c063     	blt	a3, s4, 0x532 <dse_is_nchw_conv2_2_scheduled_spatial_u3_m2_ld+0x532>
     536: 00180293     	addi	t0, a6, 0x1
     53a: 01886063     	bltu	a6, s8, 0x53a <dse_is_nchw_conv2_2_scheduled_spatial_u3_m2_ld+0x53a>
     53e: a001         	j	0x53e <dse_is_nchw_conv2_2_scheduled_spatial_u3_m2_ld+0x53e>
     540: 70b6         	ld	ra, 0x168(sp)
     542: 7416         	ld	s0, 0x160(sp)
     544: 64f6         	ld	s1, 0x158(sp)
     546: 6956         	ld	s2, 0x150(sp)
     548: 69b6         	ld	s3, 0x148(sp)
     54a: 6a16         	ld	s4, 0x140(sp)
     54c: 7af2         	ld	s5, 0x138(sp)
     54e: 7b52         	ld	s6, 0x130(sp)
     550: 7bb2         	ld	s7, 0x128(sp)
     552: 7c12         	ld	s8, 0x120(sp)
     554: 6cf2         	ld	s9, 0x118(sp)
     556: 6d52         	ld	s10, 0x110(sp)
     558: 6db2         	ld	s11, 0x108(sp)
     55a: 6175         	addi	sp, sp, 0x170
     55c: 8082         	ret
