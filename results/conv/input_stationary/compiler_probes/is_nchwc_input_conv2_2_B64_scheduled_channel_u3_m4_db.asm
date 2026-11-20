
/home/stavros/pluto_work/conv/input_stationary/compiler_probes/is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_db.o:	file format elf64-littleriscv

Disassembly of section .text:

0000000000000000 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_db>:
       0: 7155         	addi	sp, sp, -0xd0
       2: e586         	sd	ra, 0xc8(sp)
       4: e1a2         	sd	s0, 0xc0(sp)
       6: fd26         	sd	s1, 0xb8(sp)
       8: f94a         	sd	s2, 0xb0(sp)
       a: f54e         	sd	s3, 0xa8(sp)
       c: f152         	sd	s4, 0xa0(sp)
       e: ed56         	sd	s5, 0x98(sp)
      10: e95a         	sd	s6, 0x90(sp)
      12: e55e         	sd	s7, 0x88(sp)
      14: e162         	sd	s8, 0x80(sp)
      16: fce6         	sd	s9, 0x78(sp)
      18: f8ea         	sd	s10, 0x70(sp)
      1a: f4ee         	sd	s11, 0x68(sp)
      1c: f402         	sd	zero, 0x28(sp)
      1e: 00000d37     	lui	s10, 0x0
      22: 000d0d13     	mv	s10, s10
      26: aaaab537     	lui	a0, 0xaaaab
      2a: 40b1         	li	ra, 0xc
      2c: 10000693     	li	a3, 0x100
      30: aab50f13     	addi	t5, a0, -0x555
      34: 1f02         	slli	t5, t5, 0x20
      36: 30000413     	li	s0, 0x300
      3a: a001         	j	0x3a <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_db+0x3a>
      3c: 7522         	ld	a0, 0x28(sp)
      3e: 0505         	addi	a0, a0, 0x1
      40: 6d02         	ld	s10, 0x0(sp)
      42: 6585         	lui	a1, 0x1
      44: 9d2e         	add	s10, s10, a1
      46: f42a         	sd	a0, 0x28(sp)
      48: 45c1         	li	a1, 0x10
      4a: 00b50063     	beq	a0, a1, 0x4a <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_db+0x4a>
      4e: e482         	sd	zero, 0x48(sp)
      50: e06a         	sd	s10, 0x0(sp)
      52: a001         	j	0x52 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_db+0x52>
      54: 65a6         	ld	a1, 0x48(sp)
      56: 0585         	addi	a1, a1, 0x1
      58: 6d22         	ld	s10, 0x8(sp)
      5a: 100d0d13     	addi	s10, s10, 0x100
      5e: 4541         	li	a0, 0x10
      60: e4ae         	sd	a1, 0x48(sp)
      62: 00a58063     	beq	a1, a0, 0x62 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_db+0x62>
      66: 4581         	li	a1, 0x0
      68: 4781         	li	a5, 0x0
      6a: 4481         	li	s1, 0x0
      6c: 5cfd         	li	s9, -0x1
      6e: 00000537     	lui	a0, 0x0
      72: 00050513     	mv	a0, a0
      76: ecaa         	sd	a0, 0x58(sp)
      78: 00000537     	lui	a0, 0x0
      7c: 00050513     	mv	a0, a0
      80: f82a         	sd	a0, 0x30(sp)
      82: e46a         	sd	s10, 0x8(sp)
      84: a001         	j	0x84 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_db+0x84>
      86: 64c2         	ld	s1, 0x10(sp)
      88: 2485         	addiw	s1, s1, 0x1
      8a: 67e2         	ld	a5, 0x18(sp)
      8c: 078d         	addi	a5, a5, 0x3
      8e: 0c8d         	addi	s9, s9, 0x3
      90: 0d31         	addi	s10, s10, 0xc
      92: 7542         	ld	a0, 0x30(sp)
      94: 0531         	addi	a0, a0, 0xc
      96: f82a         	sd	a0, 0x30(sp)
      98: 6566         	ld	a0, 0x58(sp)
      9a: 0531         	addi	a0, a0, 0xc
      9c: ecaa         	sd	a0, 0x58(sp)
      9e: 7582         	ld	a1, 0x20(sp)
      a0: 0585         	addi	a1, a1, 0x1
      a2: 4559         	li	a0, 0x16
      a4: 00a48063     	beq	s1, a0, 0xa4 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_db+0xa4>
      a8: 03d00713     	li	a4, 0x3d
      ac: 853e         	mv	a0, a5
      ae: 00e7f063     	bgeu	a5, a4, 0xae <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_db+0xae>
      b2: 0509         	addi	a0, a0, 0x2
      b4: 863e         	mv	a2, a5
      b6: 00f57063     	bgeu	a0, a5, 0xb6 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_db+0xb6>
      ba: ec3e         	sd	a5, 0x18(sp)
      bc: 00149513     	slli	a0, s1, 0x1
      c0: e826         	sd	s1, 0x10(sp)
      c2: 9d25         	addw	a0, a0, s1
      c4: 88aa         	mv	a7, a0
      c6: 00e56063     	bltu	a0, a4, 0xc6 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_db+0xc6>
      ca: 03d00893     	li	a7, 0x3d
      ce: 4901         	li	s2, 0x0
      d0: 4801         	li	a6, 0x0
      d2: 00259713     	slli	a4, a1, 0x2
      d6: 00459793     	slli	a5, a1, 0x4
      da: 8f99         	sub	a5, a5, a4
      dc: 00159713     	slli	a4, a1, 0x1
      e0: f02e         	sd	a1, 0x20(sp)
      e2: 8e0d         	sub	a2, a2, a1
      e4: 0889         	addi	a7, a7, 0x2
      e6: 8e19         	sub	a2, a2, a4
      e8: 00a8b9b3     	sltu	s3, a7, a0
      ec: 00000537     	lui	a0, 0x0
      f0: 00050513     	mv	a0, a0
      f4: 97aa         	add	a5, a5, a0
      f6: 060a         	slli	a2, a2, 0x2
      f8: 963e         	add	a2, a2, a5
      fa: 00460a93     	addi	s5, a2, 0x4
      fe: 450d         	li	a0, 0x3
     100: e8aa         	sd	a0, 0x50(sp)
     102: 7dc2         	ld	s11, 0x30(sp)
     104: a001         	j	0x104 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_db+0x104>
     106: 0905         	addi	s2, s2, 0x1
     108: 6806         	ld	a6, 0x40(sp)
     10a: 0809         	addi	a6, a6, 0x2
     10c: 6546         	ld	a0, 0x50(sp)
     10e: 0509         	addi	a0, a0, 0x2
     110: e8aa         	sd	a0, 0x50(sp)
     112: 6531         	lui	a0, 0xc
     114: 7de2         	ld	s11, 0x38(sp)
     116: 9daa         	add	s11, s11, a0
     118: 450d         	li	a0, 0x3
     11a: 00a90063     	beq	s2, a0, 0x11a <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_db+0x11a>
     11e: 00191513     	slli	a0, s2, 0x1
     122: f0aa         	sd	a0, 0x60(sp)
     124: 7322         	ld	t1, 0x28(sp)
     126: 934a         	add	t1, t1, s2
     128: 7fc2         	ld	t6, 0x30(sp)
     12a: fc6e         	sd	s11, 0x38(sp)
     12c: e0c2         	sd	a6, 0x40(sp)
     12e: a001         	j	0x12e <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_db+0x12e>
     130: 0805         	addi	a6, a6, 0x1
     132: 6511         	lui	a0, 0x4
     134: 9daa         	add	s11, s11, a0
     136: 9faa         	add	t6, t6, a0
     138: 6546         	ld	a0, 0x50(sp)
     13a: 00a80063     	beq	a6, a0, 0x13a <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_db+0x13a>
     13e: 4b01         	li	s6, 0x0
     140: 7506         	ld	a0, 0x60(sp)
     142: 40a80a33     	sub	s4, a6, a0
     146: 6526         	ld	a0, 0x48(sp)
     148: 9a2a         	add	s4, s4, a0
     14a: a001         	j	0x14a <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_db+0x14a>
     14c: 001b9513     	slli	a0, s7, 0x1
     150: 9b5e         	add	s6, s6, s7
     152: 01650b3b     	addw	s6, a0, s6
     156: 03e00513     	li	a0, 0x3e
     15a: 00ab5063     	bge	s6, a0, 0x15a <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_db+0x15a>
     15e: 03d00513     	li	a0, 0x3d
     162: 4165073b     	subw	a4, a0, s6
     166: 00931513     	slli	a0, t1, 0x9
     16a: 00c31613     	slli	a2, t1, 0xc
     16e: 008a1593     	slli	a1, s4, 0x8
     172: 002b1493     	slli	s1, s6, 0x2
     176: 962a         	add	a2, a2, a0
     178: 001b051b     	addiw	a0, s6, 0x1
     17c: 000007b7     	lui	a5, 0x0
     180: 00078793     	mv	a5, a5
     184: 97ae         	add	a5, a5, a1
     186: 00c78eb3     	add	t4, a5, a2
     18a: 002b061b     	addiw	a2, s6, 0x2
     18e: 1702         	slli	a4, a4, 0x20
     190: 03e73733     	mulhu	a4, a4, t5
     194: 9305         	srli	a4, a4, 0x21
     196: 94f6         	add	s1, s1, t4
     198: 2705         	addiw	a4, a4, 0x1
     19a: 0d277bd7     	vsetvli	s7, a4, e32, m4, ta, ma
     19e: 0a14e407     	vlse32.v	v8, (s1), ra
     1a2: 00251713     	slli	a4, a0, 0x2
     1a6: 9776         	add	a4, a4, t4
     1a8: 0a176607     	vlse32.v	v12, (a4), ra
     1ac: 00261713     	slli	a4, a2, 0x2
     1b0: 9776         	add	a4, a4, t4
     1b2: 0a176807     	vlse32.v	v16, (a4), ra
     1b6: 00099063     	bnez	s3, 0x1b6 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_db+0x1b6>
     1ba: 008b1293     	slli	t0, s6, 0x8
     1be: 0522         	slli	a0, a0, 0x8
     1c0: 00861793     	slli	a5, a2, 0x8
     1c4: 00090063     	beqz	s2, 0x1c4 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_db+0x1c4>
     1c8: 005d8633     	add	a2, s11, t0
     1cc: 00ad8733     	add	a4, s11, a0
     1d0: 97ee         	add	a5, a5, s11
     1d2: 856a         	mv	a0, s10
     1d4: 84e6         	mv	s1, s9
     1d6: 00052787     	flw	fa5, 0x0(a0)
     1da: 0a866007     	vlse32.v	v0, (a2), s0
     1de: 0485         	addi	s1, s1, 0x1
     1e0: 0611         	addi	a2, a2, 0x4
     1e2: 0a876207     	vlse32.v	v4, (a4), s0
     1e6: 92041057     	vfmul.vv	v0, v0, v8
     1ea: 0711         	addi	a4, a4, 0x4
     1ec: 4207dfd7     	vfmv.s.f	v31, fa5
     1f0: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     1f4: 43f017d7     	vfmv.f.s	fa5, v31
     1f8: 0a87e007     	vlse32.v	v0, (a5), s0
     1fc: 92461257     	vfmul.vv	v4, v4, v12
     200: 4207dfd7     	vfmv.s.f	v31, fa5
     204: 0e4f9fd7     	vfredosum.vs	v31, v4, v31
     208: 43f017d7     	vfmv.f.s	fa5, v31
     20c: 92081057     	vfmul.vv	v0, v0, v16
     210: 4207dfd7     	vfmv.s.f	v31, fa5
     214: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     218: 43f017d7     	vfmv.f.s	fa5, v31
     21c: 00f52027     	fsw	fa5, 0x0(a0)
     220: 0511         	addi	a0, a0, 0x4
     222: 0791         	addi	a5, a5, 0x4
     224: 0114e063     	bltu	s1, a7, 0x224 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_db+0x224>
     228: a001         	j	0x228 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_db+0x228>
     22a: 7586         	ld	a1, 0x60(sp)
     22c: 00b84633     	xor	a2, a6, a1
     230: 92fe         	add	t0, t0, t6
     232: 00af8e33     	add	t3, t6, a0
     236: 01666533     	or	a0, a2, s6
     23a: 00153613     	seqz	a2, a0
     23e: 00ff83b3     	add	t2, t6, a5
     242: 87ea         	mv	a5, s10
     244: 6c66         	ld	s8, 0x58(sp)
     246: 8766         	mv	a4, s9
     248: a001         	j	0x248 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_db+0x248>
     24a: 00052787     	flw	fa5, 0x0(a0)
     24e: 0a82e007     	vlse32.v	v0, (t0), s0
     252: 0705         	addi	a4, a4, 0x1
     254: 0291         	addi	t0, t0, 0x4
     256: 0c11         	addi	s8, s8, 0x4
     258: 0a8e6207     	vlse32.v	v4, (t3), s0
     25c: 92041057     	vfmul.vv	v0, v0, v8
     260: 0e11         	addi	t3, t3, 0x4
     262: 4207dfd7     	vfmv.s.f	v31, fa5
     266: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     26a: 43f017d7     	vfmv.f.s	fa5, v31
     26e: 0a83e007     	vlse32.v	v0, (t2), s0
     272: 92461257     	vfmul.vv	v4, v4, v12
     276: 0391         	addi	t2, t2, 0x4
     278: 4207dfd7     	vfmv.s.f	v31, fa5
     27c: 0e4f9fd7     	vfredosum.vs	v31, v4, v31
     280: 43f017d7     	vfmv.f.s	fa5, v31
     284: 92081057     	vfmul.vv	v0, v0, v16
     288: 4207dfd7     	vfmv.s.f	v31, fa5
     28c: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     290: 43f017d7     	vfmv.f.s	fa5, v31
     294: 00f7a027     	fsw	fa5, 0x0(a5)
     298: 0791         	addi	a5, a5, 0x4
     29a: 01177063     	bgeu	a4, a7, 0x29a <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_db+0x29a>
     29e: 8562         	mv	a0, s8
     2a0: e201         	bnez	a2, 0x2a0 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_db+0x2a0>
     2a2: 853e         	mv	a0, a5
     2a4: a001         	j	0x2a4 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_db+0x2a4>
     2a6: 03f00513     	li	a0, 0x3f
     2aa: 04000593     	li	a1, 0x40
     2ae: 01656063     	bltu	a0, s6, 0x2ae <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_db+0x2ae>
     2b2: 00098063     	beqz	s3, 0x2b2 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_db+0x2b2>
     2b6: 4165853b     	subw	a0, a1, s6
     2ba: 002b1613     	slli	a2, s6, 0x2
     2be: 0d257557     	vsetvli	a0, a0, e32, m4, ta, ma
     2c2: 9676         	add	a2, a2, t4
     2c4: 02066407     	vle32.v	v8, (a2)
     2c8: 00ab0b3b     	addw	s6, s6, a0
     2cc: 00bb4063     	blt	s6, a1, 0x2cc <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_db+0x2cc>
     2d0: a001         	j	0x2d0 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_db+0x2d0>
     2d2: 00090063     	beqz	s2, 0x2d2 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_db+0x2d2>
     2d6: 4165853b     	subw	a0, a1, s6
     2da: 002b1613     	slli	a2, s6, 0x2
     2de: 0d257557     	vsetvli	a0, a0, e32, m4, ta, ma
     2e2: 9676         	add	a2, a2, t4
     2e4: 02066407     	vle32.v	v8, (a2)
     2e8: 008b1613     	slli	a2, s6, 0x8
     2ec: 966e         	add	a2, a2, s11
     2ee: 876a         	mv	a4, s10
     2f0: 87e6         	mv	a5, s9
     2f2: 00072787     	flw	fa5, 0x0(a4)
     2f6: 0ad66007     	vlse32.v	v0, (a2), a3
     2fa: 92041057     	vfmul.vv	v0, v0, v8
     2fe: 0785         	addi	a5, a5, 0x1
     300: 4207dfd7     	vfmv.s.f	v31, fa5
     304: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     308: 43f017d7     	vfmv.f.s	fa5, v31
     30c: 00f72027     	fsw	fa5, 0x0(a4)
     310: 0711         	addi	a4, a4, 0x4
     312: 0611         	addi	a2, a2, 0x4
     314: 0117e063     	bltu	a5, a7, 0x314 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_db+0x314>
     318: 00ab0b3b     	addw	s6, s6, a0
     31c: 00bb4063     	blt	s6, a1, 0x31c <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_db+0x31c>
     320: a001         	j	0x320 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_db+0x320>
     322: 00cb0b3b     	addw	s6, s6, a2
     326: 00bb5063     	bge	s6, a1, 0x326 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_db+0x326>
     32a: 4165853b     	subw	a0, a1, s6
     32e: 002b1713     	slli	a4, s6, 0x2
     332: 0d257657     	vsetvli	a2, a0, e32, m4, ta, ma
     336: 9776         	add	a4, a4, t4
     338: 02076407     	vle32.v	v8, (a4)
     33c: 008b1513     	slli	a0, s6, 0x8
     340: 7706         	ld	a4, 0x60(sp)
     342: 00e81063     	bne	a6, a4, 0x342 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_db+0x342>
     346: 000b1063     	bnez	s6, 0x346 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_db+0x346>
     34a: 957e         	add	a0, a0, t6
     34c: 6766         	ld	a4, 0x58(sp)
     34e: 87ea         	mv	a5, s10
     350: 00072787     	flw	fa5, 0x0(a4)
     354: 0ad56007     	vlse32.v	v0, (a0), a3
     358: 92041057     	vfmul.vv	v0, v0, v8
     35c: 0511         	addi	a0, a0, 0x4
     35e: 0711         	addi	a4, a4, 0x4
     360: 4207dfd7     	vfmv.s.f	v31, fa5
     364: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     368: 43f017d7     	vfmv.f.s	fa5, v31
     36c: 00f7a027     	fsw	fa5, 0x0(a5)
     370: 0791         	addi	a5, a5, 0x4
     372: 01571063     	bne	a4, s5, 0x372 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_db+0x372>
     376: a001         	j	0x376 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_db+0x376>
     378: 957e         	add	a0, a0, t6
     37a: 876a         	mv	a4, s10
     37c: 87e6         	mv	a5, s9
     37e: 00072787     	flw	fa5, 0x0(a4)
     382: 0ad56007     	vlse32.v	v0, (a0), a3
     386: 92041057     	vfmul.vv	v0, v0, v8
     38a: 0785         	addi	a5, a5, 0x1
     38c: 0511         	addi	a0, a0, 0x4
     38e: 4207dfd7     	vfmv.s.f	v31, fa5
     392: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     396: 43f017d7     	vfmv.f.s	fa5, v31
     39a: 00f72027     	fsw	fa5, 0x0(a4)
     39e: 0711         	addi	a4, a4, 0x4
     3a0: 0117e063     	bltu	a5, a7, 0x3a0 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_db+0x3a0>
     3a4: a001         	j	0x3a4 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_db+0x3a4>
     3a6: 03d00513     	li	a0, 0x3d
     3aa: 0509         	addi	a0, a0, 0x2
     3ac: 863e         	mv	a2, a5
     3ae: 00f56063     	bltu	a0, a5, 0x3ae <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_db+0x3ae>
     3b2: 862a         	mv	a2, a0
     3b4: ec3e         	sd	a5, 0x18(sp)
     3b6: 00149513     	slli	a0, s1, 0x1
     3ba: e826         	sd	s1, 0x10(sp)
     3bc: 9d25         	addw	a0, a0, s1
     3be: 88aa         	mv	a7, a0
     3c0: 00e57063     	bgeu	a0, a4, 0x3c0 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_db+0x3c0>
     3c4: a001         	j	0x3c4 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_db+0x3c4>
     3c6: 60ae         	ld	ra, 0xc8(sp)
     3c8: 640e         	ld	s0, 0xc0(sp)
     3ca: 74ea         	ld	s1, 0xb8(sp)
     3cc: 794a         	ld	s2, 0xb0(sp)
     3ce: 79aa         	ld	s3, 0xa8(sp)
     3d0: 7a0a         	ld	s4, 0xa0(sp)
     3d2: 6aea         	ld	s5, 0x98(sp)
     3d4: 6b4a         	ld	s6, 0x90(sp)
     3d6: 6baa         	ld	s7, 0x88(sp)
     3d8: 6c0a         	ld	s8, 0x80(sp)
     3da: 7ce6         	ld	s9, 0x78(sp)
     3dc: 7d46         	ld	s10, 0x70(sp)
     3de: 7da6         	ld	s11, 0x68(sp)
     3e0: 6169         	addi	sp, sp, 0xd0
     3e2: 8082         	ret
