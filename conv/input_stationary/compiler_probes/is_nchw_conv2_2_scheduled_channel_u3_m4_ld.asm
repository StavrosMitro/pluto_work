
/home/stavros/pluto_work/conv/input_stationary/compiler_probes/is_nchw_conv2_2_scheduled_channel_u3_m4_ld.o:	file format elf64-littleriscv

Disassembly of section .text:

0000000000000000 <dse_is_nchw_conv2_2_scheduled_channel_u3_m4_ld>:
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
      1c: e482         	sd	zero, 0x48(sp)
      1e: 00000e37     	lui	t3, 0x0
      22: 000e0e13     	mv	t3, t3
      26: 4525         	li	a0, 0x9
      28: 45ed         	li	a1, 0x1b
      2a: 4d35         	li	s10, 0xd
      2c: aaaab637     	lui	a2, 0xaaaab
      30: 46b1         	li	a3, 0xc
      32: 4bb9         	li	s7, 0xe
      34: 4fc1         	li	t6, 0x10
      36: 0522         	slli	a0, a0, 0x8
      38: e82a         	sd	a0, 0x10(sp)
      3a: 00859313     	slli	t1, a1, 0x8
      3e: aab60413     	addi	s0, a2, -0x555
      42: 1402         	slli	s0, s0, 0x20
      44: e41a         	sd	t1, 0x8(sp)
      46: a001         	j	0x46 <dse_is_nchw_conv2_2_scheduled_channel_u3_m4_ld+0x46>
      48: 6526         	ld	a0, 0x48(sp)
      4a: 0505         	addi	a0, a0, 0x1
      4c: 6e02         	ld	t3, 0x0(sp)
      4e: 040e0e13     	addi	t3, t3, 0x40
      52: e4aa         	sd	a0, 0x48(sp)
      54: 01f50063     	beq	a0, t6, 0x54 <dse_is_nchw_conv2_2_scheduled_channel_u3_m4_ld+0x54>
      58: 4481         	li	s1, 0x0
      5a: 4781         	li	a5, 0x0
      5c: 4701         	li	a4, 0x0
      5e: 50fd         	li	ra, -0x1
      60: 00000db7     	lui	s11, 0x0
      64: 000d8d93     	mv	s11, s11
      68: 00000c37     	lui	s8, 0x0
      6c: 000c0c13     	mv	s8, s8
      70: e072         	sd	t3, 0x0(sp)
      72: a001         	j	0x72 <dse_is_nchw_conv2_2_scheduled_channel_u3_m4_ld+0x72>
      74: 6762         	ld	a4, 0x18(sp)
      76: 2705         	addiw	a4, a4, 0x1
      78: 7782         	ld	a5, 0x20(sp)
      7a: 078d         	addi	a5, a5, 0x3
      7c: 008d         	addi	ra, ra, 0x3
      7e: 7ffe0513     	addi	a0, t3, 0x7ff
      82: 6322         	ld	t1, 0x8(sp)
      84: 9c1a         	add	s8, s8, t1
      86: 0db1         	addi	s11, s11, 0xc
      88: 40150e13     	addi	t3, a0, 0x401
      8c: 74a2         	ld	s1, 0x28(sp)
      8e: 0485         	addi	s1, s1, 0x1
      90: 4559         	li	a0, 0x16
      92: 00a70063     	beq	a4, a0, 0x92 <dse_is_nchw_conv2_2_scheduled_channel_u3_m4_ld+0x92>
      96: 03d00893     	li	a7, 0x3d
      9a: 853e         	mv	a0, a5
      9c: 0117f063     	bgeu	a5, a7, 0x9c <dse_is_nchw_conv2_2_scheduled_channel_u3_m4_ld+0x9c>
      a0: 0509         	addi	a0, a0, 0x2
      a2: 83be         	mv	t2, a5
      a4: f03e         	sd	a5, 0x20(sp)
      a6: 00f57063     	bgeu	a0, a5, 0xa6 <dse_is_nchw_conv2_2_scheduled_channel_u3_m4_ld+0xa6>
      aa: 00171513     	slli	a0, a4, 0x1
      ae: ec3a         	sd	a4, 0x18(sp)
      b0: 9d39         	addw	a0, a0, a4
      b2: 882a         	mv	a6, a0
      b4: 01156063     	bltu	a0, a7, 0xb4 <dse_is_nchw_conv2_2_scheduled_channel_u3_m4_ld+0xb4>
      b8: 03d00813     	li	a6, 0x3d
      bc: 4601         	li	a2, 0x0
      be: 4701         	li	a4, 0x0
      c0: 4e81         	li	t4, 0x0
      c2: 00249793     	slli	a5, s1, 0x2
      c6: 00449593     	slli	a1, s1, 0x4
      ca: 00149293     	slli	t0, s1, 0x1
      ce: 409383b3     	sub	t2, t2, s1
      d2: 40f588b3     	sub	a7, a1, a5
      d6: f426         	sd	s1, 0x28(sp)
      d8: 026487b3     	mul	a5, s1, t1
      dc: 00280493     	addi	s1, a6, 0x2
      e0: 405383b3     	sub	t2, t2, t0
      e4: 65c2         	ld	a1, 0x10(sp)
      e6: 00b782b3     	add	t0, a5, a1
      ea: 00a4b833     	sltu	a6, s1, a0
      ee: 00000537     	lui	a0, 0x0
      f2: 00050513     	mv	a0, a0
      f6: 00a88333     	add	t1, a7, a0
      fa: 00239513     	slli	a0, t2, 0x2
      fe: 000007b7     	lui	a5, 0x0
     102: 00078793     	mv	a5, a5
     106: 9796         	add	a5, a5, t0
     108: 02b388b3     	mul	a7, t2, a1
     10c: 951a         	add	a0, a0, t1
     10e: 98be         	add	a7, a7, a5
     110: 00450913     	addi	s2, a0, 0x4
     114: 450d         	li	a0, 0x3
     116: f8aa         	sd	a0, 0x70(sp)
     118: 8f62         	mv	t5, s8
     11a: a001         	j	0x11a <dse_is_nchw_conv2_2_scheduled_channel_u3_m4_ld+0x11a>
     11c: 0605         	addi	a2, a2, 0x1
     11e: 7ee2         	ld	t4, 0x38(sp)
     120: 0e99         	addi	t4, t4, 0x6
     122: 6706         	ld	a4, 0x40(sp)
     124: 0709         	addi	a4, a4, 0x2
     126: 7546         	ld	a0, 0x70(sp)
     128: 0509         	addi	a0, a0, 0x2
     12a: f8aa         	sd	a0, 0x70(sp)
     12c: 7f42         	ld	t5, 0x30(sp)
     12e: 024f0f13     	addi	t5, t5, 0x24
     132: 04000513     	li	a0, 0x40
     136: 00a60063     	beq	a2, a0, 0x136 <dse_is_nchw_conv2_2_scheduled_channel_u3_m4_ld+0x136>
     13a: 00161293     	slli	t0, a2, 0x1
     13e: 51000593     	li	a1, 0x510
     142: 02b605b3     	mul	a1, a2, a1
     146: 00228513     	addi	a0, t0, 0x2
     14a: f0aa         	sd	a0, 0x60(sp)
     14c: 40500533     	neg	a0, t0
     150: ecaa         	sd	a0, 0x58(sp)
     152: 00000537     	lui	a0, 0x0
     156: 00050513     	mv	a0, a0
     15a: 952e         	add	a0, a0, a1
     15c: e8aa         	sd	a0, 0x50(sp)
     15e: f87a         	sd	t5, 0x30(sp)
     160: e0ba         	sd	a4, 0x40(sp)
     162: fc76         	sd	t4, 0x38(sp)
     164: f4b2         	sd	a2, 0x68(sp)
     166: a001         	j	0x166 <dse_is_nchw_conv2_2_scheduled_channel_u3_m4_ld+0x166>
     168: 670a         	ld	a4, 0x80(sp)
     16a: 0705         	addi	a4, a4, 0x1
     16c: 7ee6         	ld	t4, 0x78(sp)
     16e: 0e89         	addi	t4, t4, 0x2
     170: 6f2a         	ld	t5, 0x88(sp)
     172: 0f31         	addi	t5, t5, 0xc
     174: 7626         	ld	a2, 0x68(sp)
     176: 7546         	ld	a0, 0x70(sp)
     178: 00a70063     	beq	a4, a0, 0x178 <dse_is_nchw_conv2_2_scheduled_channel_u3_m4_ld+0x178>
     17c: 67e6         	ld	a5, 0x58(sp)
     17e: 00f70533     	add	a0, a4, a5
     182: e13a         	sd	a4, 0x80(sp)
     184: 00171593     	slli	a1, a4, 0x1
     188: 8e49         	or	a2, a2, a0
     18a: 7706         	ld	a4, 0x60(sp)
     18c: 972e         	add	a4, a4, a1
     18e: e93a         	sd	a4, 0x90(sp)
     190: 6726         	ld	a4, 0x48(sp)
     192: 953a         	add	a0, a0, a4
     194: 40b78ab3     	sub	s5, a5, a1
     198: 00163993     	seqz	s3, a2
     19c: 04800593     	li	a1, 0x48
     1a0: 02b503b3     	mul	t2, a0, a1
     1a4: 6546         	ld	a0, 0x50(sp)
     1a6: 93aa         	add	t2, t2, a0
     1a8: e57a         	sd	t5, 0x88(sp)
     1aa: fcf6         	sd	t4, 0x78(sp)
     1ac: 8576         	mv	a0, t4
     1ae: a001         	j	0x1ae <dse_is_nchw_conv2_2_scheduled_channel_u3_m4_ld+0x1ae>
     1b0: 001b0513     	addi	a0, s6, 0x1
     1b4: 0f11         	addi	t5, t5, 0x4
     1b6: 65ca         	ld	a1, 0x90(sp)
     1b8: 00bb7063     	bgeu	s6, a1, 0x1b8 <dse_is_nchw_conv2_2_scheduled_channel_u3_m4_ld+0x1b8>
     1bc: 4e81         	li	t4, 0x0
     1be: 8b2a         	mv	s6, a0
     1c0: 01550333     	add	t1, a0, s5
     1c4: 00133513     	seqz	a0, t1
     1c8: 00a9fcb3     	and	s9, s3, a0
     1cc: a001         	j	0x1cc <dse_is_nchw_conv2_2_scheduled_channel_u3_m4_ld+0x1cc>
     1ce: 00129513     	slli	a0, t0, 0x1
     1d2: 92f6         	add	t0, t0, t4
     1d4: 00550ebb     	addw	t4, a0, t0
     1d8: 017ed063     	bge	t4, s7, 0x1d8 <dse_is_nchw_conv2_2_scheduled_channel_u3_m4_ld+0x1d8>
     1dc: 41dd063b     	subw	a2, s10, t4
     1e0: 01d30733     	add	a4, t1, t4
     1e4: 001e851b     	addiw	a0, t4, 0x1
     1e8: 002e859b     	addiw	a1, t4, 0x2
     1ec: 1602         	slli	a2, a2, 0x20
     1ee: 070a         	slli	a4, a4, 0x2
     1f0: 02863633     	mulhu	a2, a2, s0
     1f4: 971e         	add	a4, a4, t2
     1f6: 9205         	srli	a2, a2, 0x21
     1f8: 2605         	addiw	a2, a2, 0x1
     1fa: 0d2672d7     	vsetvli	t0, a2, e32, m4, ta, ma
     1fe: 0ad76007     	vlse32.v	v0, (a4), a3
     202: 00a30633     	add	a2, t1, a0
     206: 060a         	slli	a2, a2, 0x2
     208: 961e         	add	a2, a2, t2
     20a: 0ad66207     	vlse32.v	v4, (a2), a3
     20e: 00b30633     	add	a2, t1, a1
     212: 060a         	slli	a2, a2, 0x2
     214: 961e         	add	a2, a2, t2
     216: 0ad66407     	vlse32.v	v8, (a2), a3
     21a: 00081063     	bnez	a6, 0x21a <dse_is_nchw_conv2_2_scheduled_channel_u3_m4_ld+0x21a>
     21e: 002e9613     	slli	a2, t4, 0x2
     222: 050a         	slli	a0, a0, 0x2
     224: 058a         	slli	a1, a1, 0x2
     226: 9672         	add	a2, a2, t3
     228: 000c8063     	beqz	s9, 0x228 <dse_is_nchw_conv2_2_scheduled_channel_u3_m4_ld+0x228>
     22c: 00ae0a33     	add	s4, t3, a0
     230: 00be0533     	add	a0, t3, a1
     234: 876e         	mv	a4, s11
     236: 85e2         	mv	a1, s8
     238: 00072787     	flw	fa5, 0x0(a4)
     23c: 5e07d657     	vfmv.v.f	v12, fa5
     240: 5e060857     	vmv.v.v	v16, v12
     244: 5e080a57     	vmv.v.v	v20, v16
     248: 0005a787     	flw	fa5, 0x0(a1)
     24c: b207d657     	vfmacc.vf	v12, fa5, v0
     250: 0005a787     	flw	fa5, 0x0(a1)
     254: b247d857     	vfmacc.vf	v16, fa5, v4
     258: 0005a787     	flw	fa5, 0x0(a1)
     25c: 7ff58593     	addi	a1, a1, 0x7ff
     260: 10158593     	addi	a1, a1, 0x101
     264: b287da57     	vfmacc.vf	v20, fa5, v8
     268: 0ad66627     	vsse32.v	v12, (a2), a3
     26c: 0ada6827     	vsse32.v	v16, (s4), a3
     270: 0ad56a27     	vsse32.v	v20, (a0), a3
     274: 40060613     	addi	a2, a2, 0x400
     278: 400a0a13     	addi	s4, s4, 0x400
     27c: 40050513     	addi	a0, a0, 0x400
     280: 0711         	addi	a4, a4, 0x4
     282: 01159063     	bne	a1, a7, 0x282 <dse_is_nchw_conv2_2_scheduled_channel_u3_m4_ld+0x282>
     286: a001         	j	0x286 <dse_is_nchw_conv2_2_scheduled_channel_u3_m4_ld+0x286>
     288: 9572         	add	a0, a0, t3
     28a: 00be0733     	add	a4, t3, a1
     28e: 85fa         	mv	a1, t5
     290: 8786         	mv	a5, ra
     292: 0ad66607     	vlse32.v	v12, (a2), a3
     296: 0ad56807     	vlse32.v	v16, (a0), a3
     29a: 0ad76a07     	vlse32.v	v20, (a4), a3
     29e: 0005a787     	flw	fa5, 0x0(a1)
     2a2: b207d657     	vfmacc.vf	v12, fa5, v0
     2a6: 0005a787     	flw	fa5, 0x0(a1)
     2aa: b247d857     	vfmacc.vf	v16, fa5, v4
     2ae: 0005a787     	flw	fa5, 0x0(a1)
     2b2: 0785         	addi	a5, a5, 0x1
     2b4: b287da57     	vfmacc.vf	v20, fa5, v8
     2b8: 0ad66627     	vsse32.v	v12, (a2), a3
     2bc: 40060613     	addi	a2, a2, 0x400
     2c0: 0ad56827     	vsse32.v	v16, (a0), a3
     2c4: 0ad76a27     	vsse32.v	v20, (a4), a3
     2c8: 40050513     	addi	a0, a0, 0x400
     2cc: 40070713     	addi	a4, a4, 0x400
     2d0: 7ff58593     	addi	a1, a1, 0x7ff
     2d4: 10158593     	addi	a1, a1, 0x101
     2d8: 0097e063     	bltu	a5, s1, 0x2d8 <dse_is_nchw_conv2_2_scheduled_channel_u3_m4_ld+0x2d8>
     2dc: a001         	j	0x2dc <dse_is_nchw_conv2_2_scheduled_channel_u3_m4_ld+0x2dc>
     2de: 453d         	li	a0, 0xf
     2e0: 01d56063     	bltu	a0, t4, 0x2e0 <dse_is_nchw_conv2_2_scheduled_channel_u3_m4_ld+0x2e0>
     2e4: 00080063     	beqz	a6, 0x2e4 <dse_is_nchw_conv2_2_scheduled_channel_u3_m4_ld+0x2e4>
     2e8: 41df853b     	subw	a0, t6, t4
     2ec: 01d305b3     	add	a1, t1, t4
     2f0: 0d257557     	vsetvli	a0, a0, e32, m4, ta, ma
     2f4: 058a         	slli	a1, a1, 0x2
     2f6: 959e         	add	a1, a1, t2
     2f8: 0205e007     	vle32.v	v0, (a1)
     2fc: 00ae8ebb     	addw	t4, t4, a0
     300: 01fec063     	blt	t4, t6, 0x300 <dse_is_nchw_conv2_2_scheduled_channel_u3_m4_ld+0x300>
     304: a001         	j	0x304 <dse_is_nchw_conv2_2_scheduled_channel_u3_m4_ld+0x304>
     306: 000c8063     	beqz	s9, 0x306 <dse_is_nchw_conv2_2_scheduled_channel_u3_m4_ld+0x306>
     30a: 41df853b     	subw	a0, t6, t4
     30e: 01d305b3     	add	a1, t1, t4
     312: 0d257557     	vsetvli	a0, a0, e32, m4, ta, ma
     316: 058a         	slli	a1, a1, 0x2
     318: 959e         	add	a1, a1, t2
     31a: 0205e007     	vle32.v	v0, (a1)
     31e: 002e9593     	slli	a1, t4, 0x2
     322: 95f2         	add	a1, a1, t3
     324: 866e         	mv	a2, s11
     326: 877a         	mv	a4, t5
     328: 00062787     	flw	fa5, 0x0(a2)
     32c: 5e07d257     	vfmv.v.f	v4, fa5
     330: 00072787     	flw	fa5, 0x0(a4)
     334: b207d257     	vfmacc.vf	v4, fa5, v0
     338: 0205e227     	vse32.v	v4, (a1)
     33c: 7ff70713     	addi	a4, a4, 0x7ff
     340: 10170713     	addi	a4, a4, 0x101
     344: 0611         	addi	a2, a2, 0x4
     346: 40058593     	addi	a1, a1, 0x400
     34a: 01261063     	bne	a2, s2, 0x34a <dse_is_nchw_conv2_2_scheduled_channel_u3_m4_ld+0x34a>
     34e: 00ae8ebb     	addw	t4, t4, a0
     352: 01fec063     	blt	t4, t6, 0x352 <dse_is_nchw_conv2_2_scheduled_channel_u3_m4_ld+0x352>
     356: a001         	j	0x356 <dse_is_nchw_conv2_2_scheduled_channel_u3_m4_ld+0x356>
     358: 41df853b     	subw	a0, t6, t4
     35c: 01d305b3     	add	a1, t1, t4
     360: 0d257557     	vsetvli	a0, a0, e32, m4, ta, ma
     364: 058a         	slli	a1, a1, 0x2
     366: 959e         	add	a1, a1, t2
     368: 0205e007     	vle32.v	v0, (a1)
     36c: 002e9593     	slli	a1, t4, 0x2
     370: 95f2         	add	a1, a1, t3
     372: 867a         	mv	a2, t5
     374: 8706         	mv	a4, ra
     376: 0205e207     	vle32.v	v4, (a1)
     37a: 00062787     	flw	fa5, 0x0(a2)
     37e: b207d257     	vfmacc.vf	v4, fa5, v0
     382: 0205e227     	vse32.v	v4, (a1)
     386: 0705         	addi	a4, a4, 0x1
     388: 40058593     	addi	a1, a1, 0x400
     38c: 7ff60613     	addi	a2, a2, 0x7ff
     390: 10160613     	addi	a2, a2, 0x101
     394: 00976063     	bltu	a4, s1, 0x394 <dse_is_nchw_conv2_2_scheduled_channel_u3_m4_ld+0x394>
     398: 00ae8ebb     	addw	t4, t4, a0
     39c: 01fec063     	blt	t4, t6, 0x39c <dse_is_nchw_conv2_2_scheduled_channel_u3_m4_ld+0x39c>
     3a0: a001         	j	0x3a0 <dse_is_nchw_conv2_2_scheduled_channel_u3_m4_ld+0x3a0>
     3a2: 03d00513     	li	a0, 0x3d
     3a6: 0509         	addi	a0, a0, 0x2
     3a8: 83be         	mv	t2, a5
     3aa: f03e         	sd	a5, 0x20(sp)
     3ac: 00f56063     	bltu	a0, a5, 0x3ac <dse_is_nchw_conv2_2_scheduled_channel_u3_m4_ld+0x3ac>
     3b0: 83aa         	mv	t2, a0
     3b2: 00171513     	slli	a0, a4, 0x1
     3b6: ec3a         	sd	a4, 0x18(sp)
     3b8: 9d39         	addw	a0, a0, a4
     3ba: 882a         	mv	a6, a0
     3bc: 01157063     	bgeu	a0, a7, 0x3bc <dse_is_nchw_conv2_2_scheduled_channel_u3_m4_ld+0x3bc>
     3c0: a001         	j	0x3c0 <dse_is_nchw_conv2_2_scheduled_channel_u3_m4_ld+0x3c0>
     3c2: 70ee         	ld	ra, 0xf8(sp)
     3c4: 744e         	ld	s0, 0xf0(sp)
     3c6: 74ae         	ld	s1, 0xe8(sp)
     3c8: 790e         	ld	s2, 0xe0(sp)
     3ca: 69ee         	ld	s3, 0xd8(sp)
     3cc: 6a4e         	ld	s4, 0xd0(sp)
     3ce: 6aae         	ld	s5, 0xc8(sp)
     3d0: 6b0e         	ld	s6, 0xc0(sp)
     3d2: 7bea         	ld	s7, 0xb8(sp)
     3d4: 7c4a         	ld	s8, 0xb0(sp)
     3d6: 7caa         	ld	s9, 0xa8(sp)
     3d8: 7d0a         	ld	s10, 0xa0(sp)
     3da: 6dea         	ld	s11, 0x98(sp)
     3dc: 6111         	addi	sp, sp, 0x100
     3de: 8082         	ret
