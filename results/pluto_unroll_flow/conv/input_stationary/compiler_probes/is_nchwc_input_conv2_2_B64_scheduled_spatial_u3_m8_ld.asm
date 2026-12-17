
/home/stavros/pluto_work/conv/input_stationary/compiler_probes/is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_ld.o:	file format elf64-littleriscv

Disassembly of section .text:

0000000000000000 <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_ld>:
       0: 716d         	addi	sp, sp, -0x110
       2: e606         	sd	ra, 0x108(sp)
       4: e222         	sd	s0, 0x100(sp)
       6: fda6         	sd	s1, 0xf8(sp)
       8: f9ca         	sd	s2, 0xf0(sp)
       a: f5ce         	sd	s3, 0xe8(sp)
       c: f1d2         	sd	s4, 0xe0(sp)
       e: edd6         	sd	s5, 0xd8(sp)
      10: e9da         	sd	s6, 0xd0(sp)
      12: e5de         	sd	s7, 0xc8(sp)
      14: e1e2         	sd	s8, 0xc0(sp)
      16: fd66         	sd	s9, 0xb8(sp)
      18: f96a         	sd	s10, 0xb0(sp)
      1a: f56e         	sd	s11, 0xa8(sp)
      1c: f002         	sd	zero, 0x20(sp)
      1e: 4f81         	li	t6, 0x0
      20: 4911         	li	s2, 0x4
      22: 04000b13     	li	s6, 0x40
      26: 000009b7     	lui	s3, 0x0
      2a: 00098993     	mv	s3, s3
      2e: 00000cb7     	lui	s9, 0x0
      32: 000c8c93     	mv	s9, s9
      36: 10000a13     	li	s4, 0x100
      3a: aaaab537     	lui	a0, 0xaaaab
      3e: 30000c13     	li	s8, 0x300
      42: 4ea5         	li	t4, 0x9
      44: 4331         	li	t1, 0xc
      46: aab50513     	addi	a0, a0, -0x555
      4a: 0ea6         	slli	t4, t4, 0x9
      4c: 1502         	slli	a0, a0, 0x20
      4e: e52a         	sd	a0, 0x88(sp)
      50: a001         	j	0x50 <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_ld+0x50>
      52: 2f85         	addiw	t6, t6, 0x1
      54: 7502         	ld	a0, 0x20(sp)
      56: 050d         	addi	a0, a0, 0x3
      58: f02a         	sd	a0, 0x20(sp)
      5a: 4519         	li	a0, 0x6
      5c: 00af8063     	beq	t6, a0, 0x5c <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_ld+0x5c>
      60: 001f9513     	slli	a0, t6, 0x1
      64: 01f50abb     	addw	s5, a0, t6
      68: 4535         	li	a0, 0xd
      6a: 8bd6         	mv	s7, s5
      6c: 00aae063     	bltu	s5, a0, 0x6c <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_ld+0x6c>
      70: 4bb5         	li	s7, 0xd
      72: 4d01         	li	s10, 0x0
      74: 002b8513     	addi	a0, s7, 0x2
      78: e8aa         	sd	a0, 0x50(sp)
      7a: 2501         	sext.w	a0, a0
      7c: f82a         	sd	a0, 0x30(sp)
      7e: ec7e         	sd	t6, 0x18(sp)
      80: e856         	sd	s5, 0x10(sp)
      82: ecde         	sd	s7, 0x58(sp)
      84: a001         	j	0x84 <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_ld+0x84>
      86: 0d05         	addi	s10, s10, 0x1
      88: 4541         	li	a0, 0x10
      8a: 00ad0063     	beq	s10, a0, 0x8a <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_ld+0x8a>
      8e: 4501         	li	a0, 0x0
      90: f46a         	sd	s10, 0x28(sp)
      92: a001         	j	0x92 <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_ld+0x92>
      94: 6502         	ld	a0, 0x0(sp)
      96: 0505         	addi	a0, a0, 0x1
      98: 01650063     	beq	a0, s6, 0x98 <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_ld+0x98>
      9c: 4601         	li	a2, 0x0
      9e: 4581         	li	a1, 0x0
      a0: e02a         	sd	a0, 0x0(sp)
      a2: 00251893     	slli	a7, a0, 0x2
      a6: 00000db7     	lui	s11, 0x0
      aa: 000d8d93     	mv	s11, s11
      ae: 9dc6         	add	s11, s11, a7
      b0: 450d         	li	a0, 0x3
      b2: e0aa         	sd	a0, 0x40(sp)
      b4: a001         	j	0xb4 <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_ld+0xb4>
      b6: 65a2         	ld	a1, 0x8(sp)
      b8: 0589         	addi	a1, a1, 0x2
      ba: 6506         	ld	a0, 0x40(sp)
      bc: 0509         	addi	a0, a0, 0x2
      be: e0aa         	sd	a0, 0x40(sp)
      c0: 76a6         	ld	a3, 0x68(sp)
      c2: 8636         	mv	a2, a3
      c4: 450d         	li	a0, 0x3
      c6: 00a68063     	beq	a3, a0, 0xc6 <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_ld+0xc6>
      ca: 00161513     	slli	a0, a2, 0x1
      ce: fc2a         	sd	a0, 0x38(sp)
      d0: 00160513     	addi	a0, a2, 0x1
      d4: f4aa         	sd	a0, 0x68(sp)
      d6: 00260513     	addi	a0, a2, 0x2
      da: f0aa         	sd	a0, 0x60(sp)
      dc: e42e         	sd	a1, 0x8(sp)
      de: fcb2         	sd	a2, 0x78(sp)
      e0: a001         	j	0xe0 <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_ld+0xe0>
      e2: 65a6         	ld	a1, 0x48(sp)
      e4: 0585         	addi	a1, a1, 0x1
      e6: 6506         	ld	a0, 0x40(sp)
      e8: 00a58063     	beq	a1, a0, 0xe8 <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_ld+0xe8>
      ec: 00c5e3b3     	or	t2, a1, a2
      f0: 7562         	ld	a0, 0x38(sp)
      f2: e4ae         	sd	a1, 0x48(sp)
      f4: 40a58e33     	sub	t3, a1, a0
      f8: 008d1513     	slli	a0, s10, 0x8
      fc: e12a         	sd	a0, 0x80(sp)
      fe: 00e61093     	slli	ra, a2, 0xe
     102: 01061293     	slli	t0, a2, 0x10
     106: 8456         	mv	s0, s5
     108: 01f96063     	bltu	s2, t6, 0x108 <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_ld+0x108>
     10c: 9d72         	add	s10, s10, t3
     10e: e96a         	sd	s10, 0x90(sp)
     110: 7402         	ld	s0, 0x20(sp)
     112: a001         	j	0x112 <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_ld+0x112>
     114: 7446         	ld	s0, 0x70(sp)
     116: 040d         	addi	s0, s0, 0x3
     118: 000009b7     	lui	s3, 0x0
     11c: 00098993     	mv	s3, s3
     120: 6be6         	ld	s7, 0x58(sp)
     122: 7666         	ld	a2, 0x78(sp)
     124: 008be063     	bltu	s7, s0, 0x124 <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_ld+0x124>
     128: 4a81         	li	s5, 0x0
     12a: 00c41693     	slli	a3, s0, 0xc
     12e: 670a         	ld	a4, 0x80(sp)
     130: 01170833     	add	a6, a4, a7
     134: 00140513     	addi	a0, s0, 0x1
     138: 00e987b3     	add	a5, s3, a4
     13c: 00240593     	addi	a1, s0, 0x2
     140: 974e         	add	a4, a4, s3
     142: 96ce         	add	a3, a3, s3
     144: 9836         	add	a6, a6, a3
     146: 9622         	add	a2, a2, s0
     148: f132         	sd	a2, 0xa0(sp)
     14a: 0532         	slli	a0, a0, 0xc
     14c: 97c6         	add	a5, a5, a7
     14e: 00a789b3     	add	s3, a5, a0
     152: 7526         	ld	a0, 0x68(sp)
     154: 9522         	add	a0, a0, s0
     156: ed2a         	sd	a0, 0x98(sp)
     158: 05b2         	slli	a1, a1, 0xc
     15a: 9746         	add	a4, a4, a7
     15c: 00b70d33     	add	s10, a4, a1
     160: 7586         	ld	a1, 0x60(sp)
     162: f8a2         	sd	s0, 0x70(sp)
     164: 95a2         	add	a1, a1, s0
     166: a001         	j	0x166 <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_ld+0x166>
     168: 0007a687     	flw	fa3, 0x0(a5)
     16c: 0006a787     	flw	fa5, 0x0(a3)
     170: 00072707     	flw	fa4, 0x0(a4)
     174: 401286b3     	sub	a3, t0, ra
     178: 00ee1b93     	slli	s7, t3, 0xe
     17c: 008a9713     	slli	a4, s5, 0x8
     180: 750a         	ld	a0, 0xa0(sp)
     182: 03d507b3     	mul	a5, a0, t4
     186: 6fca         	ld	t6, 0x90(sp)
     188: 0fa2         	slli	t6, t6, 0x8
     18a: 002a9413     	slli	s0, s5, 0x2
     18e: 656a         	ld	a0, 0x98(sp)
     190: 03d50633     	mul	a2, a0, t4
     194: 96e6         	add	a3, a3, s9
     196: 9bb6         	add	s7, s7, a3
     198: 03d586b3     	mul	a3, a1, t4
     19c: 9746         	add	a4, a4, a7
     19e: 00000537     	lui	a0, 0x0
     1a2: 00050513     	mv	a0, a0
     1a6: 97aa         	add	a5, a5, a0
     1a8: 962a         	add	a2, a2, a0
     1aa: 96aa         	add	a3, a3, a0
     1ac: 01f78f33     	add	t5, a5, t6
     1b0: 01f60a33     	add	s4, a2, t6
     1b4: 9fb6         	add	t6, t6, a3
     1b6: 975e         	add	a4, a4, s7
     1b8: 008f0533     	add	a0, t5, s0
     1bc: 0b876007     	vlse32.v	v0, (a4), s8
     1c0: 0a656407     	vlse32.v	v8, (a0), t1
     1c4: 008a0533     	add	a0, s4, s0
     1c8: 92041057     	vfmul.vv	v0, v0, v8
     1cc: 4206dfd7     	vfmv.s.f	v31, fa3
     1d0: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     1d4: 43f016d7     	vfmv.f.s	fa3, v31
     1d8: 0b876007     	vlse32.v	v0, (a4), s8
     1dc: 0a656407     	vlse32.v	v8, (a0), t1
     1e0: 001a8b13     	addi	s6, s5, 0x1
     1e4: 92041057     	vfmul.vv	v0, v0, v8
     1e8: 4207dfd7     	vfmv.s.f	v31, fa5
     1ec: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     1f0: 43f017d7     	vfmv.f.s	fa5, v31
     1f4: 0b876007     	vlse32.v	v0, (a4), s8
     1f8: 008b1513     	slli	a0, s6, 0x8
     1fc: 0b0a         	slli	s6, s6, 0x2
     1fe: 947e         	add	s0, s0, t6
     200: 955e         	add	a0, a0, s7
     202: 0a646407     	vlse32.v	v8, (s0), t1
     206: 016f06b3     	add	a3, t5, s6
     20a: 8766         	mv	a4, s9
     20c: 01150cb3     	add	s9, a0, a7
     210: 92041057     	vfmul.vv	v0, v0, v8
     214: 42075fd7     	vfmv.s.f	v31, fa4
     218: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     21c: 43f01757     	vfmv.f.s	fa4, v31
     220: 0b8ce007     	vlse32.v	v0, (s9), s8
     224: 0a66e407     	vlse32.v	v8, (a3), t1
     228: 016a0533     	add	a0, s4, s6
     22c: 92041057     	vfmul.vv	v0, v0, v8
     230: 4206dfd7     	vfmv.s.f	v31, fa3
     234: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     238: 43f016d7     	vfmv.f.s	fa3, v31
     23c: 0b8ce007     	vlse32.v	v0, (s9), s8
     240: 0a656407     	vlse32.v	v8, (a0), t1
     244: 002a8513     	addi	a0, s5, 0x2
     248: 9aca         	add	s5, s5, s2
     24a: 0906         	slli	s2, s2, 0x1
     24c: 92041057     	vfmul.vv	v0, v0, v8
     250: 4207dfd7     	vfmv.s.f	v31, fa5
     254: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     258: 43f017d7     	vfmv.f.s	fa5, v31
     25c: 0b8ce007     	vlse32.v	v0, (s9), s8
     260: 8cba         	mv	s9, a4
     262: 00851693     	slli	a3, a0, 0x8
     266: 050a         	slli	a0, a0, 0x2
     268: 9b7e         	add	s6, s6, t6
     26a: 96de         	add	a3, a3, s7
     26c: 0a6b6407     	vlse32.v	v8, (s6), t1
     270: 00af0733     	add	a4, t5, a0
     274: 96c6         	add	a3, a3, a7
     276: 92041057     	vfmul.vv	v0, v0, v8
     27a: 42075fd7     	vfmv.s.f	v31, fa4
     27e: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     282: 43f01757     	vfmv.f.s	fa4, v31
     286: 0b86e007     	vlse32.v	v0, (a3), s8
     28a: 0a676407     	vlse32.v	v8, (a4), t1
     28e: 00aa0733     	add	a4, s4, a0
     292: 957e         	add	a0, a0, t6
     294: 92041057     	vfmul.vv	v0, v0, v8
     298: 4206dfd7     	vfmv.s.f	v31, fa3
     29c: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     2a0: 43f016d7     	vfmv.f.s	fa3, v31
     2a4: 0b86e007     	vlse32.v	v0, (a3), s8
     2a8: 0a676407     	vlse32.v	v8, (a4), t1
     2ac: 92041057     	vfmul.vv	v0, v0, v8
     2b0: 4207dfd7     	vfmv.s.f	v31, fa5
     2b4: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     2b8: 43f017d7     	vfmv.f.s	fa5, v31
     2bc: 0b86e007     	vlse32.v	v0, (a3), s8
     2c0: 0a656407     	vlse32.v	v8, (a0), t1
     2c4: 92041057     	vfmul.vv	v0, v0, v8
     2c8: 42075fd7     	vfmv.s.f	v31, fa4
     2cc: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     2d0: 43f01757     	vfmv.f.s	fa4, v31
     2d4: 01590abb     	addw	s5, s2, s5
     2d8: 00d82027     	fsw	fa3, 0x0(a6)
     2dc: 00f9a027     	fsw	fa5, 0x0(s3)
     2e0: 00ed2027     	fsw	fa4, 0x0(s10)
     2e4: 03e00513     	li	a0, 0x3e
     2e8: 00aad063     	bge	s5, a0, 0x2e8 <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_ld+0x2e8>
     2ec: 03d00513     	li	a0, 0x3d
     2f0: 415506bb     	subw	a3, a0, s5
     2f4: 007ae733     	or	a4, s5, t2
     2f8: 1682         	slli	a3, a3, 0x20
     2fa: 652a         	ld	a0, 0x88(sp)
     2fc: 02a6b6b3     	mulhu	a3, a3, a0
     300: 9285         	srli	a3, a3, 0x21
     302: 2685         	addiw	a3, a3, 0x1
     304: 0007041b     	sext.w	s0, a4
     308: 0d36f957     	vsetvli	s2, a3, e32, m8, ta, ma
     30c: 86ee         	mv	a3, s11
     30e: 87ee         	mv	a5, s11
     310: 876e         	mv	a4, s11
     312: 00040063     	beqz	s0, 0x312 <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_ld+0x312>
     316: 86ce         	mv	a3, s3
     318: 87c2         	mv	a5, a6
     31a: 876a         	mv	a4, s10
     31c: a001         	j	0x31c <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_ld+0x31c>
     31e: 04000b13     	li	s6, 0x40
     322: 03f00513     	li	a0, 0x3f
     326: 01557063     	bgeu	a0, s5, 0x326 <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_ld+0x326>
     32a: a001         	j	0x32a <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_ld+0x32a>
     32c: 00072787     	flw	fa5, 0x0(a4)
     330: 0006a707     	flw	fa4, 0x0(a3)
     334: 0007a687     	flw	fa3, 0x0(a5)
     338: 008a9513     	slli	a0, s5, 0x8
     33c: 011b86b3     	add	a3, s7, a7
     340: 002a9713     	slli	a4, s5, 0x2
     344: 9536         	add	a0, a0, a3
     346: 00ef06b3     	add	a3, t5, a4
     34a: 10000593     	li	a1, 0x100
     34e: 0ab56007     	vlse32.v	v0, (a0), a1
     352: 0206e407     	vle32.v	v8, (a3)
     356: 00ea06b3     	add	a3, s4, a4
     35a: 977e         	add	a4, a4, t6
     35c: 92041057     	vfmul.vv	v0, v0, v8
     360: 4207dfd7     	vfmv.s.f	v31, fa5
     364: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     368: 43f017d7     	vfmv.f.s	fa5, v31
     36c: 0ab56007     	vlse32.v	v0, (a0), a1
     370: 0206e407     	vle32.v	v8, (a3)
     374: 92041057     	vfmul.vv	v0, v0, v8
     378: 42075fd7     	vfmv.s.f	v31, fa4
     37c: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     380: 43f01757     	vfmv.f.s	fa4, v31
     384: 0ab56007     	vlse32.v	v0, (a0), a1
     388: 02076407     	vle32.v	v8, (a4)
     38c: 92041057     	vfmul.vv	v0, v0, v8
     390: 4206dfd7     	vfmv.s.f	v31, fa3
     394: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     398: 43f016d7     	vfmv.f.s	fa3, v31
     39c: 008a8abb     	addw	s5, s5, s0
     3a0: 00f82027     	fsw	fa5, 0x0(a6)
     3a4: 00e9a027     	fsw	fa4, 0x0(s3)
     3a8: 00dd2027     	fsw	fa3, 0x0(s10)
     3ac: 016ad063     	bge	s5, s6, 0x3ac <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_ld+0x3ac>
     3b0: 415b053b     	subw	a0, s6, s5
     3b4: 007ae6b3     	or	a3, s5, t2
     3b8: 0006849b     	sext.w	s1, a3
     3bc: 0d357457     	vsetvli	s0, a0, e32, m8, ta, ma
     3c0: 86ee         	mv	a3, s11
     3c2: 876e         	mv	a4, s11
     3c4: 87ee         	mv	a5, s11
     3c6: c081         	beqz	s1, 0x3c6 <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_ld+0x3c6>
     3c8: 86ce         	mv	a3, s3
     3ca: 8742         	mv	a4, a6
     3cc: 87ea         	mv	a5, s10
     3ce: a001         	j	0x3ce <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_ld+0x3ce>
     3d0: 6fe2         	ld	t6, 0x18(sp)
     3d2: 4911         	li	s2, 0x4
     3d4: 10000a13     	li	s4, 0x100
     3d8: 6ac2         	ld	s5, 0x10(sp)
     3da: 7d22         	ld	s10, 0x28(sp)
     3dc: 0004051b     	sext.w	a0, s0
     3e0: 75c2         	ld	a1, 0x30(sp)
     3e2: 00a5e063     	bltu	a1, a0, 0x3e2 <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_ld+0x3e2>
     3e6: 01ae0433     	add	s0, t3, s10
     3ea: 00841f13     	slli	t5, s0, 0x8
     3ee: a001         	j	0x3ee <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_ld+0x3ee>
     3f0: 00180513     	addi	a0, a6, 0x1
     3f4: 65c6         	ld	a1, 0x50(sp)
     3f6: 7666         	ld	a2, 0x78(sp)
     3f8: 00b87063     	bgeu	a6, a1, 0x3f8 <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_ld+0x3f8>
     3fc: 4681         	li	a3, 0x0
     3fe: 882a         	mv	a6, a0
     400: 0532         	slli	a0, a0, 0xc
     402: 678a         	ld	a5, 0x80(sp)
     404: 97c6         	add	a5, a5, a7
     406: 954e         	add	a0, a0, s3
     408: 97aa         	add	a5, a5, a0
     40a: 00c80433     	add	s0, a6, a2
     40e: a001         	j	0x40e <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_ld+0x40e>
     410: 00072787     	flw	fa5, 0x0(a4)
     414: 40128733     	sub	a4, t0, ra
     418: 00941513     	slli	a0, s0, 0x9
     41c: 00c41593     	slli	a1, s0, 0xc
     420: 952e         	add	a0, a0, a1
     422: 00ee1593     	slli	a1, t3, 0xe
     426: 9766         	add	a4, a4, s9
     428: 95ba         	add	a1, a1, a4
     42a: 00000737     	lui	a4, 0x0
     42e: 00070713     	mv	a4, a4
     432: 977a         	add	a4, a4, t5
     434: 953a         	add	a0, a0, a4
     436: 00869713     	slli	a4, a3, 0x8
     43a: 9746         	add	a4, a4, a7
     43c: 95ba         	add	a1, a1, a4
     43e: 00269713     	slli	a4, a3, 0x2
     442: 953a         	add	a0, a0, a4
     444: 0b45e007     	vlse32.v	v0, (a1), s4
     448: 02056407     	vle32.v	v8, (a0)
     44c: 92041057     	vfmul.vv	v0, v0, v8
     450: 4207dfd7     	vfmv.s.f	v31, fa5
     454: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     458: 43f017d7     	vfmv.f.s	fa5, v31
     45c: 9eb1         	addw	a3, a3, a2
     45e: 00f7a027     	fsw	fa5, 0x0(a5)
     462: 0166d063     	bge	a3, s6, 0x462 <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_ld+0x462>
     466: 40db073b     	subw	a4, s6, a3
     46a: 0076e4b3     	or	s1, a3, t2
     46e: 2481         	sext.w	s1, s1
     470: 0d377657     	vsetvli	a2, a4, e32, m8, ta, ma
     474: 876e         	mv	a4, s11
     476: c081         	beqz	s1, 0x476 <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_ld+0x476>
     478: 873e         	mv	a4, a5
     47a: a001         	j	0x47a <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_ld+0x47a>
     47c: 60b2         	ld	ra, 0x108(sp)
     47e: 6412         	ld	s0, 0x100(sp)
     480: 74ee         	ld	s1, 0xf8(sp)
     482: 794e         	ld	s2, 0xf0(sp)
     484: 79ae         	ld	s3, 0xe8(sp)
     486: 7a0e         	ld	s4, 0xe0(sp)
     488: 6aee         	ld	s5, 0xd8(sp)
     48a: 6b4e         	ld	s6, 0xd0(sp)
     48c: 6bae         	ld	s7, 0xc8(sp)
     48e: 6c0e         	ld	s8, 0xc0(sp)
     490: 7cea         	ld	s9, 0xb8(sp)
     492: 7d4a         	ld	s10, 0xb0(sp)
     494: 7daa         	ld	s11, 0xa8(sp)
     496: 6151         	addi	sp, sp, 0x110
     498: 8082         	ret
