
/home/stavros/pluto_work/conv/input_stationary/compiler_probes/is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_db.o:	file format elf64-littleriscv

Disassembly of section .text:

0000000000000000 <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_db>:
       0: 7111         	addi	sp, sp, -0x100
       2: fd86         	sd	ra, 0xf8(sp)
       4: f9a2         	sd	s0, 0xf0(sp)
       6: f5a6         	sd	s1, 0xe8(sp)
       8: f1ca         	sd	s2, 0xe0(sp)
       a: edce         	sd	s3, 0xd8(sp)
       c: e9d2         	sd	s4, 0xd0(sp)
       e: e5d6         	sd	s5, 0xc8(sp)
      10: e1da         	sd	s6, 0xc0(sp)
      12: fd5e         	sd	s7, 0xb8(sp)
      14: f962         	sd	s8, 0xb0(sp)
      16: f566         	sd	s9, 0xa8(sp)
      18: f16a         	sd	s10, 0xa0(sp)
      1a: ed6e         	sd	s11, 0x98(sp)
      1c: f002         	sd	zero, 0x20(sp)
      1e: 4f01         	li	t5, 0x0
      20: 4f91         	li	t6, 0x4
      22: 04000913     	li	s2, 0x40
      26: 000009b7     	lui	s3, 0x0
      2a: 00098993     	mv	s3, s3
      2e: 00000b37     	lui	s6, 0x0
      32: 000b0b13     	mv	s6, s6
      36: 10000a13     	li	s4, 0x100
      3a: aaaab537     	lui	a0, 0xaaaab
      3e: 30000893     	li	a7, 0x300
      42: 4ea5         	li	t4, 0x9
      44: 4c31         	li	s8, 0xc
      46: aab50513     	addi	a0, a0, -0x555
      4a: 0ea6         	slli	t4, t4, 0x9
      4c: 1502         	slli	a0, a0, 0x20
      4e: e52a         	sd	a0, 0x88(sp)
      50: a001         	j	0x50 <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_db+0x50>
      52: 2f05         	addiw	t5, t5, 0x1
      54: 7502         	ld	a0, 0x20(sp)
      56: 050d         	addi	a0, a0, 0x3
      58: f02a         	sd	a0, 0x20(sp)
      5a: 4519         	li	a0, 0x6
      5c: 00af0063     	beq	t5, a0, 0x5c <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_db+0x5c>
      60: 001f1513     	slli	a0, t5, 0x1
      64: 01e50abb     	addw	s5, a0, t5
      68: 4535         	li	a0, 0xd
      6a: 8bd6         	mv	s7, s5
      6c: 00aae063     	bltu	s5, a0, 0x6c <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_db+0x6c>
      70: 4bb5         	li	s7, 0xd
      72: 4d01         	li	s10, 0x0
      74: 002b8513     	addi	a0, s7, 0x2
      78: e8aa         	sd	a0, 0x50(sp)
      7a: 2501         	sext.w	a0, a0
      7c: f82a         	sd	a0, 0x30(sp)
      7e: ec7a         	sd	t5, 0x18(sp)
      80: e856         	sd	s5, 0x10(sp)
      82: ecde         	sd	s7, 0x58(sp)
      84: a001         	j	0x84 <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_db+0x84>
      86: 0d05         	addi	s10, s10, 0x1
      88: 4541         	li	a0, 0x10
      8a: 00ad0063     	beq	s10, a0, 0x8a <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_db+0x8a>
      8e: 4501         	li	a0, 0x0
      90: f46a         	sd	s10, 0x28(sp)
      92: a001         	j	0x92 <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_db+0x92>
      94: 6502         	ld	a0, 0x0(sp)
      96: 0505         	addi	a0, a0, 0x1
      98: 01250063     	beq	a0, s2, 0x98 <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_db+0x98>
      9c: 4601         	li	a2, 0x0
      9e: 4581         	li	a1, 0x0
      a0: e02a         	sd	a0, 0x0(sp)
      a2: 00251d93     	slli	s11, a0, 0x2
      a6: 00000cb7     	lui	s9, 0x0
      aa: 000c8c93     	mv	s9, s9
      ae: 9cee         	add	s9, s9, s11
      b0: 450d         	li	a0, 0x3
      b2: e0aa         	sd	a0, 0x40(sp)
      b4: a001         	j	0xb4 <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_db+0xb4>
      b6: 65a2         	ld	a1, 0x8(sp)
      b8: 0589         	addi	a1, a1, 0x2
      ba: 6506         	ld	a0, 0x40(sp)
      bc: 0509         	addi	a0, a0, 0x2
      be: e0aa         	sd	a0, 0x40(sp)
      c0: 76a6         	ld	a3, 0x68(sp)
      c2: 8636         	mv	a2, a3
      c4: 450d         	li	a0, 0x3
      c6: 00a68063     	beq	a3, a0, 0xc6 <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_db+0xc6>
      ca: 00161513     	slli	a0, a2, 0x1
      ce: fc2a         	sd	a0, 0x38(sp)
      d0: 00160513     	addi	a0, a2, 0x1
      d4: f4aa         	sd	a0, 0x68(sp)
      d6: 00260513     	addi	a0, a2, 0x2
      da: f0aa         	sd	a0, 0x60(sp)
      dc: e42e         	sd	a1, 0x8(sp)
      de: fcb2         	sd	a2, 0x78(sp)
      e0: a001         	j	0xe0 <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_db+0xe0>
      e2: 65a6         	ld	a1, 0x48(sp)
      e4: 0585         	addi	a1, a1, 0x1
      e6: 6506         	ld	a0, 0x40(sp)
      e8: 00a58063     	beq	a1, a0, 0xe8 <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_db+0xe8>
      ec: 00c5e3b3     	or	t2, a1, a2
      f0: 7562         	ld	a0, 0x38(sp)
      f2: e4ae         	sd	a1, 0x48(sp)
      f4: 40a58e33     	sub	t3, a1, a0
      f8: 008d1513     	slli	a0, s10, 0x8
      fc: e12a         	sd	a0, 0x80(sp)
      fe: 00e61093     	slli	ra, a2, 0xe
     102: 01061293     	slli	t0, a2, 0x10
     106: 8556         	mv	a0, s5
     108: 01efe063     	bltu	t6, t5, 0x108 <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_db+0x108>
     10c: 9d72         	add	s10, s10, t3
     10e: e96a         	sd	s10, 0x90(sp)
     110: 7502         	ld	a0, 0x20(sp)
     112: a001         	j	0x112 <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_db+0x112>
     114: 7546         	ld	a0, 0x70(sp)
     116: 050d         	addi	a0, a0, 0x3
     118: 000009b7     	lui	s3, 0x0
     11c: 00098993     	mv	s3, s3
     120: 6be6         	ld	s7, 0x58(sp)
     122: 00abe063     	bltu	s7, a0, 0x122 <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_db+0x122>
     126: 4a81         	li	s5, 0x0
     128: 00c51693     	slli	a3, a0, 0xc
     12c: 640a         	ld	s0, 0x80(sp)
     12e: 01b40833     	add	a6, s0, s11
     132: 00150713     	addi	a4, a0, 0x1
     136: 008987b3     	add	a5, s3, s0
     13a: 00250493     	addi	s1, a0, 0x2
     13e: 944e         	add	s0, s0, s3
     140: 96ce         	add	a3, a3, s3
     142: 9836         	add	a6, a6, a3
     144: 962a         	add	a2, a2, a0
     146: 0732         	slli	a4, a4, 0xc
     148: 97ee         	add	a5, a5, s11
     14a: 00e789b3     	add	s3, a5, a4
     14e: 75a6         	ld	a1, 0x68(sp)
     150: 95aa         	add	a1, a1, a0
     152: 04b2         	slli	s1, s1, 0xc
     154: 946e         	add	s0, s0, s11
     156: 00940d33     	add	s10, s0, s1
     15a: 7306         	ld	t1, 0x60(sp)
     15c: f8aa         	sd	a0, 0x70(sp)
     15e: 932a         	add	t1, t1, a0
     160: a001         	j	0x160 <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_db+0x160>
     162: 0007a687     	flw	fa3, 0x0(a5)
     166: 0006a707     	flw	fa4, 0x0(a3)
     16a: 00072787     	flw	fa5, 0x0(a4)
     16e: 40128733     	sub	a4, t0, ra
     172: 00ee1b93     	slli	s7, t3, 0xe
     176: 008a9793     	slli	a5, s5, 0x8
     17a: 03d604b3     	mul	s1, a2, t4
     17e: 6fca         	ld	t6, 0x90(sp)
     180: 0fa2         	slli	t6, t6, 0x8
     182: 002a9693     	slli	a3, s5, 0x2
     186: 03d58433     	mul	s0, a1, t4
     18a: 975a         	add	a4, a4, s6
     18c: 9bba         	add	s7, s7, a4
     18e: 03d30733     	mul	a4, t1, t4
     192: 97ee         	add	a5, a5, s11
     194: 00000537     	lui	a0, 0x0
     198: 00050513     	mv	a0, a0
     19c: 00950f33     	add	t5, a0, s1
     1a0: 942a         	add	s0, s0, a0
     1a2: 972a         	add	a4, a4, a0
     1a4: 9f7e         	add	t5, t5, t6
     1a6: 01f40a33     	add	s4, s0, t6
     1aa: 9fba         	add	t6, t6, a4
     1ac: 97de         	add	a5, a5, s7
     1ae: 00df0733     	add	a4, t5, a3
     1b2: 0b17e007     	vlse32.v	v0, (a5), a7
     1b6: 0b876807     	vlse32.v	v16, (a4), s8
     1ba: 00da0733     	add	a4, s4, a3
     1be: 0b17e407     	vlse32.v	v8, (a5), a7
     1c2: 92081057     	vfmul.vv	v0, v0, v16
     1c6: 4206dfd7     	vfmv.s.f	v31, fa3
     1ca: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     1ce: 43f016d7     	vfmv.f.s	fa3, v31
     1d2: 0b876807     	vlse32.v	v16, (a4), s8
     1d6: 84da         	mv	s1, s6
     1d8: 001a8b13     	addi	s6, s5, 0x1
     1dc: 0b17e007     	vlse32.v	v0, (a5), a7
     1e0: 008b1713     	slli	a4, s6, 0x8
     1e4: 0b0a         	slli	s6, s6, 0x2
     1e6: 96fe         	add	a3, a3, t6
     1e8: 975e         	add	a4, a4, s7
     1ea: 92881457     	vfmul.vv	v8, v8, v16
     1ee: 42075fd7     	vfmv.s.f	v31, fa4
     1f2: 0e8f9fd7     	vfredosum.vs	v31, v8, v31
     1f6: 43f01757     	vfmv.f.s	fa4, v31
     1fa: 0b86e807     	vlse32.v	v16, (a3), s8
     1fe: 016f06b3     	add	a3, t5, s6
     202: 01b70433     	add	s0, a4, s11
     206: 0b146407     	vlse32.v	v8, (s0), a7
     20a: 92081057     	vfmul.vv	v0, v0, v16
     20e: 4207dfd7     	vfmv.s.f	v31, fa5
     212: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     216: 43f017d7     	vfmv.f.s	fa5, v31
     21a: 0b86e807     	vlse32.v	v16, (a3), s8
     21e: 016a06b3     	add	a3, s4, s6
     222: 0b146007     	vlse32.v	v0, (s0), a7
     226: 92881457     	vfmul.vv	v8, v8, v16
     22a: 4206dfd7     	vfmv.s.f	v31, fa3
     22e: 0e8f9fd7     	vfredosum.vs	v31, v8, v31
     232: 43f016d7     	vfmv.f.s	fa3, v31
     236: 0b86e807     	vlse32.v	v16, (a3), s8
     23a: 002a8693     	addi	a3, s5, 0x2
     23e: 9aca         	add	s5, s5, s2
     240: 0906         	slli	s2, s2, 0x1
     242: 0b146407     	vlse32.v	v8, (s0), a7
     246: 00869713     	slli	a4, a3, 0x8
     24a: 068a         	slli	a3, a3, 0x2
     24c: 9b7e         	add	s6, s6, t6
     24e: 975e         	add	a4, a4, s7
     250: 92081057     	vfmul.vv	v0, v0, v16
     254: 42075fd7     	vfmv.s.f	v31, fa4
     258: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     25c: 43f01757     	vfmv.f.s	fa4, v31
     260: 0b8b6807     	vlse32.v	v16, (s6), s8
     264: 8b26         	mv	s6, s1
     266: 00df07b3     	add	a5, t5, a3
     26a: 976e         	add	a4, a4, s11
     26c: 0b176007     	vlse32.v	v0, (a4), a7
     270: 92881457     	vfmul.vv	v8, v8, v16
     274: 4207dfd7     	vfmv.s.f	v31, fa5
     278: 0e8f9fd7     	vfredosum.vs	v31, v8, v31
     27c: 43f017d7     	vfmv.f.s	fa5, v31
     280: 0b87e807     	vlse32.v	v16, (a5), s8
     284: 00da07b3     	add	a5, s4, a3
     288: 96fe         	add	a3, a3, t6
     28a: 0b176407     	vlse32.v	v8, (a4), a7
     28e: 92081057     	vfmul.vv	v0, v0, v16
     292: 4206dfd7     	vfmv.s.f	v31, fa3
     296: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     29a: 43f016d7     	vfmv.f.s	fa3, v31
     29e: 0b87e807     	vlse32.v	v16, (a5), s8
     2a2: 0b176007     	vlse32.v	v0, (a4), a7
     2a6: 92881457     	vfmul.vv	v8, v8, v16
     2aa: 42075fd7     	vfmv.s.f	v31, fa4
     2ae: 0e8f9fd7     	vfredosum.vs	v31, v8, v31
     2b2: 43f01757     	vfmv.f.s	fa4, v31
     2b6: 0b86e807     	vlse32.v	v16, (a3), s8
     2ba: 92081057     	vfmul.vv	v0, v0, v16
     2be: 4207dfd7     	vfmv.s.f	v31, fa5
     2c2: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     2c6: 43f017d7     	vfmv.f.s	fa5, v31
     2ca: 01590abb     	addw	s5, s2, s5
     2ce: 00d82027     	fsw	fa3, 0x0(a6)
     2d2: 00e9a027     	fsw	fa4, 0x0(s3)
     2d6: 00fd2027     	fsw	fa5, 0x0(s10)
     2da: 03e00513     	li	a0, 0x3e
     2de: 00aad063     	bge	s5, a0, 0x2de <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_db+0x2de>
     2e2: 03d00513     	li	a0, 0x3d
     2e6: 415506bb     	subw	a3, a0, s5
     2ea: 007ae733     	or	a4, s5, t2
     2ee: 1682         	slli	a3, a3, 0x20
     2f0: 652a         	ld	a0, 0x88(sp)
     2f2: 02a6b6b3     	mulhu	a3, a3, a0
     2f6: 9285         	srli	a3, a3, 0x21
     2f8: 2685         	addiw	a3, a3, 0x1
     2fa: 0007049b     	sext.w	s1, a4
     2fe: 0d36f957     	vsetvli	s2, a3, e32, m8, ta, ma
     302: 86e6         	mv	a3, s9
     304: 87e6         	mv	a5, s9
     306: 8766         	mv	a4, s9
     308: 00048063     	beqz	s1, 0x308 <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_db+0x308>
     30c: 86ce         	mv	a3, s3
     30e: 87c2         	mv	a5, a6
     310: 876a         	mv	a4, s10
     312: a001         	j	0x312 <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_db+0x312>
     314: 04000913     	li	s2, 0x40
     318: 03f00513     	li	a0, 0x3f
     31c: 7666         	ld	a2, 0x78(sp)
     31e: 01557063     	bgeu	a0, s5, 0x31e <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_db+0x31e>
     322: a001         	j	0x322 <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_db+0x322>
     324: 00072787     	flw	fa5, 0x0(a4)
     328: 0006a707     	flw	fa4, 0x0(a3)
     32c: 0007a687     	flw	fa3, 0x0(a5)
     330: 008a9693     	slli	a3, s5, 0x8
     334: 01bb8733     	add	a4, s7, s11
     338: 002a9793     	slli	a5, s5, 0x2
     33c: 96ba         	add	a3, a3, a4
     33e: 00ff0733     	add	a4, t5, a5
     342: 10000593     	li	a1, 0x100
     346: 0ab6e007     	vlse32.v	v0, (a3), a1
     34a: 02076807     	vle32.v	v16, (a4)
     34e: 00fa0733     	add	a4, s4, a5
     352: 97fe         	add	a5, a5, t6
     354: 0ab6e407     	vlse32.v	v8, (a3), a1
     358: 92081057     	vfmul.vv	v0, v0, v16
     35c: 4207dfd7     	vfmv.s.f	v31, fa5
     360: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     364: 43f017d7     	vfmv.f.s	fa5, v31
     368: 02076807     	vle32.v	v16, (a4)
     36c: 0ab6e007     	vlse32.v	v0, (a3), a1
     370: 92881457     	vfmul.vv	v8, v8, v16
     374: 42075fd7     	vfmv.s.f	v31, fa4
     378: 0e8f9fd7     	vfredosum.vs	v31, v8, v31
     37c: 43f01757     	vfmv.f.s	fa4, v31
     380: 0207e807     	vle32.v	v16, (a5)
     384: 92081057     	vfmul.vv	v0, v0, v16
     388: 4206dfd7     	vfmv.s.f	v31, fa3
     38c: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     390: 43f016d7     	vfmv.f.s	fa3, v31
     394: 008a8abb     	addw	s5, s5, s0
     398: 00f82027     	fsw	fa5, 0x0(a6)
     39c: 00e9a027     	fsw	fa4, 0x0(s3)
     3a0: 00dd2027     	fsw	fa3, 0x0(s10)
     3a4: 012ad063     	bge	s5, s2, 0x3a4 <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_db+0x3a4>
     3a8: 415906bb     	subw	a3, s2, s5
     3ac: 007ae733     	or	a4, s5, t2
     3b0: 0007049b     	sext.w	s1, a4
     3b4: 0d36f457     	vsetvli	s0, a3, e32, m8, ta, ma
     3b8: 86e6         	mv	a3, s9
     3ba: 8766         	mv	a4, s9
     3bc: 87e6         	mv	a5, s9
     3be: c081         	beqz	s1, 0x3be <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_db+0x3be>
     3c0: 86ce         	mv	a3, s3
     3c2: 8742         	mv	a4, a6
     3c4: 87ea         	mv	a5, s10
     3c6: a001         	j	0x3c6 <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_db+0x3c6>
     3c8: 6f62         	ld	t5, 0x18(sp)
     3ca: 4f91         	li	t6, 0x4
     3cc: 10000a13     	li	s4, 0x100
     3d0: 6ac2         	ld	s5, 0x10(sp)
     3d2: 7d22         	ld	s10, 0x28(sp)
     3d4: 2501         	sext.w	a0, a0
     3d6: 75c2         	ld	a1, 0x30(sp)
     3d8: 00a5e063     	bltu	a1, a0, 0x3d8 <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_db+0x3d8>
     3dc: 01ae0433     	add	s0, t3, s10
     3e0: 00841313     	slli	t1, s0, 0x8
     3e4: a001         	j	0x3e4 <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_db+0x3e4>
     3e6: 00180513     	addi	a0, a6, 0x1
     3ea: 65c6         	ld	a1, 0x50(sp)
     3ec: 7666         	ld	a2, 0x78(sp)
     3ee: 00b87063     	bgeu	a6, a1, 0x3ee <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_db+0x3ee>
     3f2: 4681         	li	a3, 0x0
     3f4: 882a         	mv	a6, a0
     3f6: 0532         	slli	a0, a0, 0xc
     3f8: 678a         	ld	a5, 0x80(sp)
     3fa: 97ee         	add	a5, a5, s11
     3fc: 954e         	add	a0, a0, s3
     3fe: 97aa         	add	a5, a5, a0
     400: 00c80433     	add	s0, a6, a2
     404: a001         	j	0x404 <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_db+0x404>
     406: 00072787     	flw	fa5, 0x0(a4)
     40a: 40128733     	sub	a4, t0, ra
     40e: 00941513     	slli	a0, s0, 0x9
     412: 00c41593     	slli	a1, s0, 0xc
     416: 952e         	add	a0, a0, a1
     418: 00ee1593     	slli	a1, t3, 0xe
     41c: 975a         	add	a4, a4, s6
     41e: 95ba         	add	a1, a1, a4
     420: 00000737     	lui	a4, 0x0
     424: 00070713     	mv	a4, a4
     428: 971a         	add	a4, a4, t1
     42a: 953a         	add	a0, a0, a4
     42c: 00869713     	slli	a4, a3, 0x8
     430: 976e         	add	a4, a4, s11
     432: 95ba         	add	a1, a1, a4
     434: 00269713     	slli	a4, a3, 0x2
     438: 953a         	add	a0, a0, a4
     43a: 0b45e007     	vlse32.v	v0, (a1), s4
     43e: 02056807     	vle32.v	v16, (a0)
     442: 92081057     	vfmul.vv	v0, v0, v16
     446: 4207dfd7     	vfmv.s.f	v31, fa5
     44a: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     44e: 43f017d7     	vfmv.f.s	fa5, v31
     452: 9eb1         	addw	a3, a3, a2
     454: 00f7a027     	fsw	fa5, 0x0(a5)
     458: 0126d063     	bge	a3, s2, 0x458 <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_db+0x458>
     45c: 40d9073b     	subw	a4, s2, a3
     460: 0076e4b3     	or	s1, a3, t2
     464: 2481         	sext.w	s1, s1
     466: 0d377657     	vsetvli	a2, a4, e32, m8, ta, ma
     46a: 8766         	mv	a4, s9
     46c: c081         	beqz	s1, 0x46c <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_db+0x46c>
     46e: 873e         	mv	a4, a5
     470: a001         	j	0x470 <dse_is_nchwc_input_conv2_2_B64_scheduled_spatial_u3_m8_db+0x470>
     472: 70ee         	ld	ra, 0xf8(sp)
     474: 744e         	ld	s0, 0xf0(sp)
     476: 74ae         	ld	s1, 0xe8(sp)
     478: 790e         	ld	s2, 0xe0(sp)
     47a: 69ee         	ld	s3, 0xd8(sp)
     47c: 6a4e         	ld	s4, 0xd0(sp)
     47e: 6aae         	ld	s5, 0xc8(sp)
     480: 6b0e         	ld	s6, 0xc0(sp)
     482: 7bea         	ld	s7, 0xb8(sp)
     484: 7c4a         	ld	s8, 0xb0(sp)
     486: 7caa         	ld	s9, 0xa8(sp)
     488: 7d0a         	ld	s10, 0xa0(sp)
     48a: 6dea         	ld	s11, 0x98(sp)
     48c: 6111         	addi	sp, sp, 0x100
     48e: 8082         	ret
