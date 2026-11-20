
/home/stavros/pluto_work/conv/input_stationary/compiler_probes/is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_ld.o:	file format elf64-littleriscv

Disassembly of section .text:

0000000000000000 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_ld>:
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
      30: aab50393     	addi	t2, a0, -0x555
      34: 1382         	slli	t2, t2, 0x20
      36: 30000413     	li	s0, 0x300
      3a: a001         	j	0x3a <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_ld+0x3a>
      3c: 7522         	ld	a0, 0x28(sp)
      3e: 0505         	addi	a0, a0, 0x1
      40: 6d02         	ld	s10, 0x0(sp)
      42: 6585         	lui	a1, 0x1
      44: 9d2e         	add	s10, s10, a1
      46: f42a         	sd	a0, 0x28(sp)
      48: 45c1         	li	a1, 0x10
      4a: 00b50063     	beq	a0, a1, 0x4a <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_ld+0x4a>
      4e: e482         	sd	zero, 0x48(sp)
      50: e06a         	sd	s10, 0x0(sp)
      52: a001         	j	0x52 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_ld+0x52>
      54: 65a6         	ld	a1, 0x48(sp)
      56: 0585         	addi	a1, a1, 0x1
      58: 6d22         	ld	s10, 0x8(sp)
      5a: 100d0d13     	addi	s10, s10, 0x100
      5e: 4541         	li	a0, 0x10
      60: e4ae         	sd	a1, 0x48(sp)
      62: 00a58063     	beq	a1, a0, 0x62 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_ld+0x62>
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
      84: a001         	j	0x84 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_ld+0x84>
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
      a4: 00a48063     	beq	s1, a0, 0xa4 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_ld+0xa4>
      a8: 03d00713     	li	a4, 0x3d
      ac: 853e         	mv	a0, a5
      ae: 00e7f063     	bgeu	a5, a4, 0xae <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_ld+0xae>
      b2: 0509         	addi	a0, a0, 0x2
      b4: 863e         	mv	a2, a5
      b6: 00f57063     	bgeu	a0, a5, 0xb6 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_ld+0xb6>
      ba: ec3e         	sd	a5, 0x18(sp)
      bc: 00149513     	slli	a0, s1, 0x1
      c0: e826         	sd	s1, 0x10(sp)
      c2: 9d25         	addw	a0, a0, s1
      c4: 88aa         	mv	a7, a0
      c6: 00e56063     	bltu	a0, a4, 0xc6 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_ld+0xc6>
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
     104: a001         	j	0x104 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_ld+0x104>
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
     11a: 00a90063     	beq	s2, a0, 0x11a <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_ld+0x11a>
     11e: 00191513     	slli	a0, s2, 0x1
     122: f0aa         	sd	a0, 0x60(sp)
     124: 7322         	ld	t1, 0x28(sp)
     126: 934a         	add	t1, t1, s2
     128: 7fc2         	ld	t6, 0x30(sp)
     12a: fc6e         	sd	s11, 0x38(sp)
     12c: e0c2         	sd	a6, 0x40(sp)
     12e: a001         	j	0x12e <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_ld+0x12e>
     130: 0805         	addi	a6, a6, 0x1
     132: 6511         	lui	a0, 0x4
     134: 9daa         	add	s11, s11, a0
     136: 9faa         	add	t6, t6, a0
     138: 6546         	ld	a0, 0x50(sp)
     13a: 00a80063     	beq	a6, a0, 0x13a <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_ld+0x13a>
     13e: 4b01         	li	s6, 0x0
     140: 7506         	ld	a0, 0x60(sp)
     142: 40a80a33     	sub	s4, a6, a0
     146: 6526         	ld	a0, 0x48(sp)
     148: 9a2a         	add	s4, s4, a0
     14a: a001         	j	0x14a <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_ld+0x14a>
     14c: 001b9513     	slli	a0, s7, 0x1
     150: 9b5e         	add	s6, s6, s7
     152: 01650b3b     	addw	s6, a0, s6
     156: 03e00513     	li	a0, 0x3e
     15a: 00ab5063     	bge	s6, a0, 0x15a <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_ld+0x15a>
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
     190: 02773733     	mulhu	a4, a4, t2
     194: 9305         	srli	a4, a4, 0x21
     196: 94f6         	add	s1, s1, t4
     198: 2705         	addiw	a4, a4, 0x1
     19a: 0d277bd7     	vsetvli	s7, a4, e32, m4, ta, ma
     19e: 0a14e207     	vlse32.v	v4, (s1), ra
     1a2: 00251713     	slli	a4, a0, 0x2
     1a6: 9776         	add	a4, a4, t4
     1a8: 0a176407     	vlse32.v	v8, (a4), ra
     1ac: 00261713     	slli	a4, a2, 0x2
     1b0: 9776         	add	a4, a4, t4
     1b2: 0a176607     	vlse32.v	v12, (a4), ra
     1b6: 00099063     	bnez	s3, 0x1b6 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_ld+0x1b6>
     1ba: 008b1713     	slli	a4, s6, 0x8
     1be: 0522         	slli	a0, a0, 0x8
     1c0: 00861793     	slli	a5, a2, 0x8
     1c4: 00090063     	beqz	s2, 0x1c4 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_ld+0x1c4>
     1c8: 00ed8633     	add	a2, s11, a4
     1cc: 00ad8733     	add	a4, s11, a0
     1d0: 97ee         	add	a5, a5, s11
     1d2: 856a         	mv	a0, s10
     1d4: 84e6         	mv	s1, s9
     1d6: 00052787     	flw	fa5, 0x0(a0)
     1da: 0a866007     	vlse32.v	v0, (a2), s0
     1de: 92021057     	vfmul.vv	v0, v0, v4
     1e2: 0485         	addi	s1, s1, 0x1
     1e4: 0611         	addi	a2, a2, 0x4
     1e6: 4207dfd7     	vfmv.s.f	v31, fa5
     1ea: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     1ee: 43f017d7     	vfmv.f.s	fa5, v31
     1f2: 0a876007     	vlse32.v	v0, (a4), s0
     1f6: 92041057     	vfmul.vv	v0, v0, v8
     1fa: 4207dfd7     	vfmv.s.f	v31, fa5
     1fe: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     202: 43f017d7     	vfmv.f.s	fa5, v31
     206: 0a87e007     	vlse32.v	v0, (a5), s0
     20a: 92061057     	vfmul.vv	v0, v0, v12
     20e: 4207dfd7     	vfmv.s.f	v31, fa5
     212: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     216: 43f017d7     	vfmv.f.s	fa5, v31
     21a: 00f52027     	fsw	fa5, 0x0(a0)
     21e: 0511         	addi	a0, a0, 0x4
     220: 0711         	addi	a4, a4, 0x4
     222: 0791         	addi	a5, a5, 0x4
     224: 0114e063     	bltu	s1, a7, 0x224 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_ld+0x224>
     228: a001         	j	0x228 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_ld+0x228>
     22a: 7586         	ld	a1, 0x60(sp)
     22c: 00b844b3     	xor	s1, a6, a1
     230: 00ef8633     	add	a2, t6, a4
     234: 00af82b3     	add	t0, t6, a0
     238: 0164e533     	or	a0, s1, s6
     23c: 00153f13     	seqz	t5, a0
     240: 00ff8e33     	add	t3, t6, a5
     244: 87ea         	mv	a5, s10
     246: 6c66         	ld	s8, 0x58(sp)
     248: 8766         	mv	a4, s9
     24a: a001         	j	0x24a <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_ld+0x24a>
     24c: 00052787     	flw	fa5, 0x0(a0)
     250: 0a866007     	vlse32.v	v0, (a2), s0
     254: 92021057     	vfmul.vv	v0, v0, v4
     258: 0705         	addi	a4, a4, 0x1
     25a: 0611         	addi	a2, a2, 0x4
     25c: 4207dfd7     	vfmv.s.f	v31, fa5
     260: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     264: 43f017d7     	vfmv.f.s	fa5, v31
     268: 0a82e007     	vlse32.v	v0, (t0), s0
     26c: 92041057     	vfmul.vv	v0, v0, v8
     270: 0291         	addi	t0, t0, 0x4
     272: 4207dfd7     	vfmv.s.f	v31, fa5
     276: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     27a: 43f017d7     	vfmv.f.s	fa5, v31
     27e: 0a8e6007     	vlse32.v	v0, (t3), s0
     282: 92061057     	vfmul.vv	v0, v0, v12
     286: 0e11         	addi	t3, t3, 0x4
     288: 4207dfd7     	vfmv.s.f	v31, fa5
     28c: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     290: 43f017d7     	vfmv.f.s	fa5, v31
     294: 00f7a027     	fsw	fa5, 0x0(a5)
     298: 0c11         	addi	s8, s8, 0x4
     29a: 0791         	addi	a5, a5, 0x4
     29c: 01177063     	bgeu	a4, a7, 0x29c <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_ld+0x29c>
     2a0: 8562         	mv	a0, s8
     2a2: 000f1063     	bnez	t5, 0x2a2 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_ld+0x2a2>
     2a6: 853e         	mv	a0, a5
     2a8: a001         	j	0x2a8 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_ld+0x2a8>
     2aa: 03f00513     	li	a0, 0x3f
     2ae: 04000593     	li	a1, 0x40
     2b2: 01656063     	bltu	a0, s6, 0x2b2 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_ld+0x2b2>
     2b6: 00098063     	beqz	s3, 0x2b6 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_ld+0x2b6>
     2ba: 4165853b     	subw	a0, a1, s6
     2be: 002b1613     	slli	a2, s6, 0x2
     2c2: 0d257557     	vsetvli	a0, a0, e32, m4, ta, ma
     2c6: 9676         	add	a2, a2, t4
     2c8: 02066207     	vle32.v	v4, (a2)
     2cc: 00ab0b3b     	addw	s6, s6, a0
     2d0: 00bb4063     	blt	s6, a1, 0x2d0 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_ld+0x2d0>
     2d4: a001         	j	0x2d4 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_ld+0x2d4>
     2d6: 00090063     	beqz	s2, 0x2d6 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_ld+0x2d6>
     2da: 4165853b     	subw	a0, a1, s6
     2de: 002b1613     	slli	a2, s6, 0x2
     2e2: 0d257557     	vsetvli	a0, a0, e32, m4, ta, ma
     2e6: 9676         	add	a2, a2, t4
     2e8: 02066207     	vle32.v	v4, (a2)
     2ec: 008b1613     	slli	a2, s6, 0x8
     2f0: 966e         	add	a2, a2, s11
     2f2: 876a         	mv	a4, s10
     2f4: 87e6         	mv	a5, s9
     2f6: 00072787     	flw	fa5, 0x0(a4)
     2fa: 0ad66007     	vlse32.v	v0, (a2), a3
     2fe: 92021057     	vfmul.vv	v0, v0, v4
     302: 0785         	addi	a5, a5, 0x1
     304: 4207dfd7     	vfmv.s.f	v31, fa5
     308: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     30c: 43f017d7     	vfmv.f.s	fa5, v31
     310: 00f72027     	fsw	fa5, 0x0(a4)
     314: 0711         	addi	a4, a4, 0x4
     316: 0611         	addi	a2, a2, 0x4
     318: 0117e063     	bltu	a5, a7, 0x318 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_ld+0x318>
     31c: 00ab0b3b     	addw	s6, s6, a0
     320: 00bb4063     	blt	s6, a1, 0x320 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_ld+0x320>
     324: a001         	j	0x324 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_ld+0x324>
     326: 00cb0b3b     	addw	s6, s6, a2
     32a: 00bb5063     	bge	s6, a1, 0x32a <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_ld+0x32a>
     32e: 4165853b     	subw	a0, a1, s6
     332: 002b1713     	slli	a4, s6, 0x2
     336: 0d257657     	vsetvli	a2, a0, e32, m4, ta, ma
     33a: 9776         	add	a4, a4, t4
     33c: 02076207     	vle32.v	v4, (a4)
     340: 008b1513     	slli	a0, s6, 0x8
     344: 7706         	ld	a4, 0x60(sp)
     346: 00e81063     	bne	a6, a4, 0x346 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_ld+0x346>
     34a: 000b1063     	bnez	s6, 0x34a <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_ld+0x34a>
     34e: 957e         	add	a0, a0, t6
     350: 6766         	ld	a4, 0x58(sp)
     352: 87ea         	mv	a5, s10
     354: 00072787     	flw	fa5, 0x0(a4)
     358: 0ad56007     	vlse32.v	v0, (a0), a3
     35c: 92021057     	vfmul.vv	v0, v0, v4
     360: 0511         	addi	a0, a0, 0x4
     362: 0711         	addi	a4, a4, 0x4
     364: 4207dfd7     	vfmv.s.f	v31, fa5
     368: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     36c: 43f017d7     	vfmv.f.s	fa5, v31
     370: 00f7a027     	fsw	fa5, 0x0(a5)
     374: 0791         	addi	a5, a5, 0x4
     376: 01571063     	bne	a4, s5, 0x376 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_ld+0x376>
     37a: a001         	j	0x37a <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_ld+0x37a>
     37c: 957e         	add	a0, a0, t6
     37e: 876a         	mv	a4, s10
     380: 87e6         	mv	a5, s9
     382: 00072787     	flw	fa5, 0x0(a4)
     386: 0ad56007     	vlse32.v	v0, (a0), a3
     38a: 92021057     	vfmul.vv	v0, v0, v4
     38e: 0785         	addi	a5, a5, 0x1
     390: 0511         	addi	a0, a0, 0x4
     392: 4207dfd7     	vfmv.s.f	v31, fa5
     396: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     39a: 43f017d7     	vfmv.f.s	fa5, v31
     39e: 00f72027     	fsw	fa5, 0x0(a4)
     3a2: 0711         	addi	a4, a4, 0x4
     3a4: 0117e063     	bltu	a5, a7, 0x3a4 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_ld+0x3a4>
     3a8: a001         	j	0x3a8 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_ld+0x3a8>
     3aa: 03d00513     	li	a0, 0x3d
     3ae: 0509         	addi	a0, a0, 0x2
     3b0: 863e         	mv	a2, a5
     3b2: 00f56063     	bltu	a0, a5, 0x3b2 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_ld+0x3b2>
     3b6: 862a         	mv	a2, a0
     3b8: ec3e         	sd	a5, 0x18(sp)
     3ba: 00149513     	slli	a0, s1, 0x1
     3be: e826         	sd	s1, 0x10(sp)
     3c0: 9d25         	addw	a0, a0, s1
     3c2: 88aa         	mv	a7, a0
     3c4: 00e57063     	bgeu	a0, a4, 0x3c4 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_ld+0x3c4>
     3c8: a001         	j	0x3c8 <dse_is_nchwc_input_conv2_2_B64_scheduled_channel_u3_m4_ld+0x3c8>
     3ca: 60ae         	ld	ra, 0xc8(sp)
     3cc: 640e         	ld	s0, 0xc0(sp)
     3ce: 74ea         	ld	s1, 0xb8(sp)
     3d0: 794a         	ld	s2, 0xb0(sp)
     3d2: 79aa         	ld	s3, 0xa8(sp)
     3d4: 7a0a         	ld	s4, 0xa0(sp)
     3d6: 6aea         	ld	s5, 0x98(sp)
     3d8: 6b4a         	ld	s6, 0x90(sp)
     3da: 6baa         	ld	s7, 0x88(sp)
     3dc: 6c0a         	ld	s8, 0x80(sp)
     3de: 7ce6         	ld	s9, 0x78(sp)
     3e0: 7d46         	ld	s10, 0x70(sp)
     3e2: 7da6         	ld	s11, 0x68(sp)
     3e4: 6169         	addi	sp, sp, 0xd0
     3e6: 8082         	ret
