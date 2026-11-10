
/home/stavros/pluto_work/conv/input_stationary/compiler_probes/is_nchw_conv2_2_preserved_channel_u3_m1_ld.o:	file format elf64-littleriscv

Disassembly of section .text:

0000000000000000 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld>:
       0: 7169         	addi	sp, sp, -0x130
       2: f606         	sd	ra, 0x128(sp)
       4: f222         	sd	s0, 0x120(sp)
       6: ee26         	sd	s1, 0x118(sp)
       8: ea4a         	sd	s2, 0x110(sp)
       a: e64e         	sd	s3, 0x108(sp)
       c: e252         	sd	s4, 0x100(sp)
       e: fdd6         	sd	s5, 0xf8(sp)
      10: f9da         	sd	s6, 0xf0(sp)
      12: f5de         	sd	s7, 0xe8(sp)
      14: f1e2         	sd	s8, 0xe0(sp)
      16: ede6         	sd	s9, 0xd8(sp)
      18: e9ea         	sd	s10, 0xd0(sp)
      1a: e5ee         	sd	s11, 0xc8(sp)
      1c: 4681         	li	a3, 0x0
      1e: 00000537     	lui	a0, 0x0
      22: 00050513     	mv	a0, a0
      26: 00000937     	lui	s2, 0x0
      2a: 00090913     	mv	s2, s2
      2e: aaaab5b7     	lui	a1, 0xaaaab
      32: 47b1         	li	a5, 0xc
      34: 470d         	li	a4, 0x3
      36: 466d         	li	a2, 0x1b
      38: 00450493     	addi	s1, a0, 0x4
      3c: 00850413     	addi	s0, a0, 0x8
      40: 04090513     	addi	a0, s2, 0x40
      44: ec2a         	sd	a0, 0x18(sp)
      46: 08090513     	addi	a0, s2, 0x80
      4a: e82a         	sd	a0, 0x10(sp)
      4c: aab58513     	addi	a0, a1, -0x555
      50: 072a         	slli	a4, a4, 0xa
      52: f4ba         	sd	a4, 0x68(sp)
      54: 00861b93     	slli	s7, a2, 0x8
      58: 1502         	slli	a0, a0, 0x20
      5a: fd2a         	sd	a0, 0xb8(sp)
      5c: f0de         	sd	s7, 0x60(sp)
      5e: a001         	j	0x5e <dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld+0x5e>
      60: 0685         	addi	a3, a3, 0x1
      62: 64a2         	ld	s1, 0x8(sp)
      64: 02448493     	addi	s1, s1, 0x24
      68: 6402         	ld	s0, 0x0(sp)
      6a: 02440413     	addi	s0, s0, 0x24
      6e: 04000513     	li	a0, 0x40
      72: 00a68063     	beq	a3, a0, 0x72 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld+0x72>
      76: 4a01         	li	s4, 0x0
      78: 51000513     	li	a0, 0x510
      7c: 02a68c33     	mul	s8, a3, a0
      80: 00000537     	lui	a0, 0x0
      84: 00050513     	mv	a0, a0
      88: 9c2a         	add	s8, s8, a0
      8a: e022         	sd	s0, 0x0(sp)
      8c: 8b22         	mv	s6, s0
      8e: e426         	sd	s1, 0x8(sp)
      90: fc26         	sd	s1, 0x38(sp)
      92: f036         	sd	a3, 0x20(sp)
      94: a001         	j	0x94 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld+0x94>
      96: 0a05         	addi	s4, s4, 0x1
      98: 7562         	ld	a0, 0x38(sp)
      9a: 0531         	addi	a0, a0, 0xc
      9c: fc2a         	sd	a0, 0x38(sp)
      9e: 0b31         	addi	s6, s6, 0xc
      a0: 7682         	ld	a3, 0x20(sp)
      a2: 450d         	li	a0, 0x3
      a4: 00aa0063     	beq	s4, a0, 0xa4 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld+0xa4>
      a8: f45a         	sd	s6, 0x28(sp)
      aa: 4501         	li	a0, 0x0
      ac: 00da65b3     	or	a1, s4, a3
      b0: e1ae         	sd	a1, 0xc0(sp)
      b2: 6642         	ld	a2, 0x10(sp)
      b4: 68e2         	ld	a7, 0x18(sp)
      b6: f852         	sd	s4, 0x30(sp)
      b8: a001         	j	0xb8 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld+0xb8>
      ba: 6706         	ld	a4, 0x40(sp)
      bc: 00370513     	addi	a0, a4, 0x3
      c0: 6926         	ld	s2, 0x48(sp)
      c2: 0c090913     	addi	s2, s2, 0xc0
      c6: 68c6         	ld	a7, 0x50(sp)
      c8: 0c088893     	addi	a7, a7, 0xc0
      cc: 6666         	ld	a2, 0x58(sp)
      ce: 0c060613     	addi	a2, a2, 0xc0
      d2: 45ad         	li	a1, 0xb
      d4: 7a42         	ld	s4, 0x30(sp)
      d6: 00b77063     	bgeu	a4, a1, 0xd6 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld+0xd6>
      da: 4701         	li	a4, 0x0
      dc: 4401         	li	s0, 0x0
      de: 4681         	li	a3, 0x0
      e0: e0aa         	sd	a0, 0x40(sp)
      e2: 01450833     	add	a6, a0, s4
      e6: 00180a13     	addi	s4, a6, 0x1
      ea: 00280b13     	addi	s6, a6, 0x2
      ee: 557d         	li	a0, -0x1
      f0: f12a         	sd	a0, 0xa0(sp)
      f2: ecb2         	sd	a2, 0x58(sp)
      f4: 8e32         	mv	t3, a2
      f6: e8c6         	sd	a7, 0x50(sp)
      f8: 8ec6         	mv	t4, a7
      fa: 7562         	ld	a0, 0x38(sp)
      fc: f92a         	sd	a0, 0xb0(sp)
      fe: 00000537     	lui	a0, 0x0
     102: 00050513     	mv	a0, a0
     106: ed2a         	sd	a0, 0x98(sp)
     108: e4ca         	sd	s2, 0x48(sp)
     10a: f54a         	sd	s2, 0xa8(sp)
     10c: a001         	j	0x10c <dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld+0x10c>
     10e: 668a         	ld	a3, 0x80(sp)
     110: 2685         	addiw	a3, a3, 0x1
     112: 642a         	ld	s0, 0x88(sp)
     114: 040d         	addi	s0, s0, 0x3
     116: 750a         	ld	a0, 0xa0(sp)
     118: 050d         	addi	a0, a0, 0x3
     11a: f12a         	sd	a0, 0xa0(sp)
     11c: 7526         	ld	a0, 0x68(sp)
     11e: 75aa         	ld	a1, 0xa8(sp)
     120: 95aa         	add	a1, a1, a0
     122: f52e         	sd	a1, 0xa8(sp)
     124: 65ea         	ld	a1, 0x98(sp)
     126: 05b1         	addi	a1, a1, 0xc
     128: ed2e         	sd	a1, 0x98(sp)
     12a: 7b86         	ld	s7, 0x60(sp)
     12c: 75ca         	ld	a1, 0xb0(sp)
     12e: 95de         	add	a1, a1, s7
     130: f92e         	sd	a1, 0xb0(sp)
     132: 9eaa         	add	t4, t4, a0
     134: 9e2a         	add	t3, t3, a0
     136: 674a         	ld	a4, 0x90(sp)
     138: 0705         	addi	a4, a4, 0x1
     13a: 4ad9         	li	s5, 0x16
     13c: 01568063     	beq	a3, s5, 0x13c <dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld+0x13c>
     140: 03d00593     	li	a1, 0x3d
     144: 8522         	mv	a0, s0
     146: e522         	sd	s0, 0x88(sp)
     148: 00b46063     	bltu	s0, a1, 0x148 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld+0x148>
     14c: 03d00513     	li	a0, 0x3d
     150: f8f6         	sd	t4, 0x70(sp)
     152: fcf2         	sd	t3, 0x78(sp)
     154: 00169613     	slli	a2, a3, 0x1
     158: e136         	sd	a3, 0x80(sp)
     15a: 00d608bb     	addw	a7, a2, a3
     15e: 83c6         	mv	t2, a7
     160: 00b8e063     	bltu	a7, a1, 0x160 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld+0x160>
     164: 03d00393     	li	t2, 0x3d
     168: 4d81         	li	s11, 0x0
     16a: 00271593     	slli	a1, a4, 0x2
     16e: 00471613     	slli	a2, a4, 0x4
     172: 8e0d         	sub	a2, a2, a1
     174: 00171593     	slli	a1, a4, 0x1
     178: e93a         	sd	a4, 0x90(sp)
     17a: 8d19         	sub	a0, a0, a4
     17c: 8d0d         	sub	a0, a0, a1
     17e: 000005b7     	lui	a1, 0x0
     182: 00058593     	mv	a1, a1
     186: 962e         	add	a2, a2, a1
     188: 050a         	slli	a0, a0, 0x2
     18a: 9532         	add	a0, a0, a2
     18c: 00c50293     	addi	t0, a0, 0xc
     190: 0389         	addi	t2, t2, 0x2
     192: a001         	j	0x192 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld+0x192>
     194: 00199513     	slli	a0, s3, 0x1
     198: 99ee         	add	s3, s3, s11
     19a: 01350dbb     	addw	s11, a0, s3
     19e: 4539         	li	a0, 0xe
     1a0: 00add063     	bge	s11, a0, 0x1a0 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld+0x1a0>
     1a4: 4535         	li	a0, 0xd
     1a6: 41b5053b     	subw	a0, a0, s11
     1aa: 04800593     	li	a1, 0x48
     1ae: 02b80433     	mul	s0, a6, a1
     1b2: 002d9e13     	slli	t3, s11, 0x2
     1b6: 001d861b     	addiw	a2, s11, 0x1
     1ba: 002d809b     	addiw	ra, s11, 0x2
     1be: 02ba0bb3     	mul	s7, s4, a1
     1c2: 02bb0ab3     	mul	s5, s6, a1
     1c6: 1502         	slli	a0, a0, 0x20
     1c8: 9462         	add	s0, s0, s8
     1ca: 060a         	slli	a2, a2, 0x2
     1cc: 008a         	slli	ra, ra, 0x2
     1ce: 9be2         	add	s7, s7, s8
     1d0: 9ae2         	add	s5, s5, s8
     1d2: 00ce0593     	addi	a1, t3, 0xc
     1d6: 010e0693     	addi	a3, t3, 0x10
     1da: 776a         	ld	a4, 0xb8(sp)
     1dc: 02e53533     	mulhu	a0, a0, a4
     1e0: 01c40733     	add	a4, s0, t3
     1e4: 9105         	srli	a0, a0, 0x21
     1e6: 2505         	addiw	a0, a0, 0x1
     1e8: 0d0579d7     	vsetvli	s3, a0, e32, m1, ta, ma
     1ec: 0af76007     	vlse32.v	v0, (a4), a5
     1f0: 00c40733     	add	a4, s0, a2
     1f4: 0af76087     	vlse32.v	v1, (a4), a5
     1f8: 00140733     	add	a4, s0, ra
     1fc: 0af76107     	vlse32.v	v2, (a4), a5
     200: 01cb8733     	add	a4, s7, t3
     204: 0af76187     	vlse32.v	v3, (a4), a5
     208: 00cb8733     	add	a4, s7, a2
     20c: 0af76207     	vlse32.v	v4, (a4), a5
     210: 001b8733     	add	a4, s7, ra
     214: 0af76287     	vlse32.v	v5, (a4), a5
     218: 01ca8733     	add	a4, s5, t3
     21c: 0af76307     	vlse32.v	v6, (a4), a5
     220: 00ca8733     	add	a4, s5, a2
     224: 0af76387     	vlse32.v	v7, (a4), a5
     228: 001a8733     	add	a4, s5, ra
     22c: 0af76407     	vlse32.v	v8, (a4), a5
     230: 00b40733     	add	a4, s0, a1
     234: 0af76487     	vlse32.v	v9, (a4), a5
     238: 00bb8733     	add	a4, s7, a1
     23c: 95d6         	add	a1, a1, s5
     23e: 0af76507     	vlse32.v	v10, (a4), a5
     242: 00d40733     	add	a4, s0, a3
     246: 0af5e587     	vlse32.v	v11, (a1), a5
     24a: 00db85b3     	add	a1, s7, a3
     24e: 0af76607     	vlse32.v	v12, (a4), a5
     252: 0af5e687     	vlse32.v	v13, (a1), a5
     256: 96d6         	add	a3, a3, s5
     258: 0af6e707     	vlse32.v	v14, (a3), a5
     25c: 0003891b     	sext.w	s2, t2
     260: 448e         	lw	s1, 0xc0(sp)
     262: 01196063     	bltu	s2, a7, 0x262 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld+0x262>
     266: 7d4a         	ld	s10, 0xb0(sp)
     268: 6eea         	ld	t4, 0x98(sp)
     26a: 732a         	ld	t1, 0xa8(sp)
     26c: 7f0a         	ld	t5, 0xa0(sp)
     26e: a001         	j	0x26e <dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld+0x26e>
     270: 0afce787     	vlse32.v	v15, (s9), a5
     274: 040c8593     	addi	a1, s9, 0x40
     278: 0af5e807     	vlse32.v	v16, (a1), a5
     27c: 080c8593     	addi	a1, s9, 0x80
     280: 0af5e887     	vlse32.v	v17, (a1), a5
     284: 040f8593     	addi	a1, t6, 0x40
     288: 0affe907     	vlse32.v	v18, (t6), a5
     28c: 0af5e987     	vlse32.v	v19, (a1), a5
     290: 080f8593     	addi	a1, t6, 0x80
     294: 0af5ea07     	vlse32.v	v20, (a1), a5
     298: 04068593     	addi	a1, a3, 0x40
     29c: 0af6ea87     	vlse32.v	v21, (a3), a5
     2a0: 0af5eb07     	vlse32.v	v22, (a1), a5
     2a4: 08068593     	addi	a1, a3, 0x80
     2a8: 0af5eb87     	vlse32.v	v23, (a1), a5
     2ac: ffcd2787     	flw	fa5, -0x4(s10)
     2b0: b207d7d7     	vfmacc.vf	v15, fa5, v0
     2b4: 000d2787     	flw	fa5, 0x0(s10)
     2b8: b217d7d7     	vfmacc.vf	v15, fa5, v1
     2bc: 004d2787     	flw	fa5, 0x4(s10)
     2c0: b227d7d7     	vfmacc.vf	v15, fa5, v2
     2c4: ffcd2787     	flw	fa5, -0x4(s10)
     2c8: b237d857     	vfmacc.vf	v16, fa5, v3
     2cc: 000d2787     	flw	fa5, 0x0(s10)
     2d0: b247d857     	vfmacc.vf	v16, fa5, v4
     2d4: 004d2787     	flw	fa5, 0x4(s10)
     2d8: b257d857     	vfmacc.vf	v16, fa5, v5
     2dc: ffcd2787     	flw	fa5, -0x4(s10)
     2e0: b267d8d7     	vfmacc.vf	v17, fa5, v6
     2e4: 000d2787     	flw	fa5, 0x0(s10)
     2e8: b277d8d7     	vfmacc.vf	v17, fa5, v7
     2ec: 004d2787     	flw	fa5, 0x4(s10)
     2f0: b287d8d7     	vfmacc.vf	v17, fa5, v8
     2f4: ffcd2787     	flw	fa5, -0x4(s10)
     2f8: b217d957     	vfmacc.vf	v18, fa5, v1
     2fc: 000d2787     	flw	fa5, 0x0(s10)
     300: b227d957     	vfmacc.vf	v18, fa5, v2
     304: 004d2787     	flw	fa5, 0x4(s10)
     308: b297d957     	vfmacc.vf	v18, fa5, v9
     30c: ffcd2787     	flw	fa5, -0x4(s10)
     310: b247d9d7     	vfmacc.vf	v19, fa5, v4
     314: 000d2787     	flw	fa5, 0x0(s10)
     318: b257d9d7     	vfmacc.vf	v19, fa5, v5
     31c: 004d2787     	flw	fa5, 0x4(s10)
     320: b2a7d9d7     	vfmacc.vf	v19, fa5, v10
     324: ffcd2787     	flw	fa5, -0x4(s10)
     328: b277da57     	vfmacc.vf	v20, fa5, v7
     32c: 000d2787     	flw	fa5, 0x0(s10)
     330: b287da57     	vfmacc.vf	v20, fa5, v8
     334: 004d2787     	flw	fa5, 0x4(s10)
     338: b2b7da57     	vfmacc.vf	v20, fa5, v11
     33c: ffcd2787     	flw	fa5, -0x4(s10)
     340: b227dad7     	vfmacc.vf	v21, fa5, v2
     344: 000d2787     	flw	fa5, 0x0(s10)
     348: b297dad7     	vfmacc.vf	v21, fa5, v9
     34c: 004d2787     	flw	fa5, 0x4(s10)
     350: b2c7dad7     	vfmacc.vf	v21, fa5, v12
     354: ffcd2787     	flw	fa5, -0x4(s10)
     358: b257db57     	vfmacc.vf	v22, fa5, v5
     35c: 000d2787     	flw	fa5, 0x0(s10)
     360: b2a7db57     	vfmacc.vf	v22, fa5, v10
     364: 004d2787     	flw	fa5, 0x4(s10)
     368: b2d7db57     	vfmacc.vf	v22, fa5, v13
     36c: ffcd2787     	flw	fa5, -0x4(s10)
     370: b287dbd7     	vfmacc.vf	v23, fa5, v8
     374: 000d2787     	flw	fa5, 0x0(s10)
     378: b2b7dbd7     	vfmacc.vf	v23, fa5, v11
     37c: 004d2787     	flw	fa5, 0x4(s10)
     380: 040c8593     	addi	a1, s9, 0x40
     384: b2e7dbd7     	vfmacc.vf	v23, fa5, v14
     388: 0afce7a7     	vsse32.v	v15, (s9), a5
     38c: 080c8713     	addi	a4, s9, 0x80
     390: 0af5e827     	vsse32.v	v16, (a1), a5
     394: 040f8593     	addi	a1, t6, 0x40
     398: 0af768a7     	vsse32.v	v17, (a4), a5
     39c: 080f8713     	addi	a4, t6, 0x80
     3a0: 0affe927     	vsse32.v	v18, (t6), a5
     3a4: 04068513     	addi	a0, a3, 0x40
     3a8: 0af5e9a7     	vsse32.v	v19, (a1), a5
     3ac: 08068593     	addi	a1, a3, 0x80
     3b0: 0f05         	addi	t5, t5, 0x1
     3b2: 0af76a27     	vsse32.v	v20, (a4), a5
     3b6: 0af6eaa7     	vsse32.v	v21, (a3), a5
     3ba: 0af56b27     	vsse32.v	v22, (a0), a5
     3be: 0af5eba7     	vsse32.v	v23, (a1), a5
     3c2: 40030313     	addi	t1, t1, 0x400
     3c6: 0e91         	addi	t4, t4, 0x4
     3c8: 7ffd0513     	addi	a0, s10, 0x7ff
     3cc: 10150d13     	addi	s10, a0, 0x101
     3d0: 007f7063     	bgeu	t5, t2, 0x3d0 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld+0x3d0>
     3d4: 01c30cb3     	add	s9, t1, t3
     3d8: 00c30fb3     	add	t6, t1, a2
     3dc: 001306b3     	add	a3, t1, ra
     3e0: 00049063     	bnez	s1, 0x3e0 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld+0x3e0>
     3e4: 000ea787     	flw	fa5, 0x0(t4)
     3e8: 5e07d7d7     	vfmv.v.f	v15, fa5
     3ec: 5e078857     	vmv.v.v	v16, v15
     3f0: 5e0808d7     	vmv.v.v	v17, v16
     3f4: 5e088957     	vmv.v.v	v18, v17
     3f8: 5e0909d7     	vmv.v.v	v19, v18
     3fc: 5e098a57     	vmv.v.v	v20, v19
     400: 5e0a0ad7     	vmv.v.v	v21, v20
     404: 5e0a8b57     	vmv.v.v	v22, v21
     408: 5e0b0bd7     	vmv.v.v	v23, v22
     40c: a001         	j	0x40c <dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld+0x40c>
     40e: 453d         	li	a0, 0xf
     410: 49c1         	li	s3, 0x10
     412: 7e66         	ld	t3, 0x78(sp)
     414: 7ec6         	ld	t4, 0x70(sp)
     416: 01b57063     	bgeu	a0, s11, 0x416 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld+0x416>
     41a: a001         	j	0x41a <dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld+0x41a>
     41c: 006d8dbb     	addw	s11, s11, t1
     420: 013dd063     	bge	s11, s3, 0x420 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld+0x420>
     424: 41b9853b     	subw	a0, s3, s11
     428: 002d9593     	slli	a1, s11, 0x2
     42c: 0d057357     	vsetvli	t1, a0, e32, m1, ta, ma
     430: 00b40533     	add	a0, s0, a1
     434: 00458613     	addi	a2, a1, 0x4
     438: 00858693     	addi	a3, a1, 0x8
     43c: 02056007     	vle32.v	v0, (a0)
     440: 00c40533     	add	a0, s0, a2
     444: 02056087     	vle32.v	v1, (a0)
     448: 00d40533     	add	a0, s0, a3
     44c: 02056107     	vle32.v	v2, (a0)
     450: 00bb8533     	add	a0, s7, a1
     454: 02056187     	vle32.v	v3, (a0)
     458: 00cb8533     	add	a0, s7, a2
     45c: 02056207     	vle32.v	v4, (a0)
     460: 00db8533     	add	a0, s7, a3
     464: 02056287     	vle32.v	v5, (a0)
     468: 00ba8533     	add	a0, s5, a1
     46c: 9656         	add	a2, a2, s5
     46e: 02056307     	vle32.v	v6, (a0)
     472: 02066387     	vle32.v	v7, (a2)
     476: 96d6         	add	a3, a3, s5
     478: 0206e407     	vle32.v	v8, (a3)
     47c: 01196063     	bltu	s2, a7, 0x47c <dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld+0x47c>
     480: c081         	beqz	s1, 0x480 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld+0x480>
     482: 762a         	ld	a2, 0xa8(sp)
     484: 962e         	add	a2, a2, a1
     486: 00be86b3     	add	a3, t4, a1
     48a: 00be0733     	add	a4, t3, a1
     48e: 75ca         	ld	a1, 0xb0(sp)
     490: 750a         	ld	a0, 0xa0(sp)
     492: 02066487     	vle32.v	v9, (a2)
     496: 0206e507     	vle32.v	v10, (a3)
     49a: 02076587     	vle32.v	v11, (a4)
     49e: ffc5a787     	flw	fa5, -0x4(a1)
     4a2: b207d4d7     	vfmacc.vf	v9, fa5, v0
     4a6: 0005a787     	flw	fa5, 0x0(a1)
     4aa: b217d4d7     	vfmacc.vf	v9, fa5, v1
     4ae: 0045a787     	flw	fa5, 0x4(a1)
     4b2: b227d4d7     	vfmacc.vf	v9, fa5, v2
     4b6: ffc5a787     	flw	fa5, -0x4(a1)
     4ba: b237d557     	vfmacc.vf	v10, fa5, v3
     4be: 0005a787     	flw	fa5, 0x0(a1)
     4c2: b247d557     	vfmacc.vf	v10, fa5, v4
     4c6: 0045a787     	flw	fa5, 0x4(a1)
     4ca: b257d557     	vfmacc.vf	v10, fa5, v5
     4ce: ffc5a787     	flw	fa5, -0x4(a1)
     4d2: b267d5d7     	vfmacc.vf	v11, fa5, v6
     4d6: 0005a787     	flw	fa5, 0x0(a1)
     4da: b277d5d7     	vfmacc.vf	v11, fa5, v7
     4de: 0045a787     	flw	fa5, 0x4(a1)
     4e2: 0505         	addi	a0, a0, 0x1
     4e4: b287d5d7     	vfmacc.vf	v11, fa5, v8
     4e8: 020664a7     	vse32.v	v9, (a2)
     4ec: 40060613     	addi	a2, a2, 0x400
     4f0: 0206e527     	vse32.v	v10, (a3)
     4f4: 020765a7     	vse32.v	v11, (a4)
     4f8: 40068693     	addi	a3, a3, 0x400
     4fc: 40070713     	addi	a4, a4, 0x400
     500: 7ff58593     	addi	a1, a1, 0x7ff
     504: 10158593     	addi	a1, a1, 0x101
     508: 00756063     	bltu	a0, t2, 0x508 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld+0x508>
     50c: a001         	j	0x50c <dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld+0x50c>
     50e: 00be0633     	add	a2, t3, a1
     512: 76aa         	ld	a3, 0xa8(sp)
     514: 96ae         	add	a3, a3, a1
     516: 95f6         	add	a1, a1, t4
     518: 754a         	ld	a0, 0xb0(sp)
     51a: 676a         	ld	a4, 0x98(sp)
     51c: 00072787     	flw	fa5, 0x0(a4)
     520: 0711         	addi	a4, a4, 0x4
     522: 5e07d4d7     	vfmv.v.f	v9, fa5
     526: 5e048557     	vmv.v.v	v10, v9
     52a: 5e0505d7     	vmv.v.v	v11, v10
     52e: ffc52787     	flw	fa5, -0x4(a0)
     532: b207d4d7     	vfmacc.vf	v9, fa5, v0
     536: 00052787     	flw	fa5, 0x0(a0)
     53a: b217d4d7     	vfmacc.vf	v9, fa5, v1
     53e: 00452787     	flw	fa5, 0x4(a0)
     542: b227d4d7     	vfmacc.vf	v9, fa5, v2
     546: ffc52787     	flw	fa5, -0x4(a0)
     54a: b237d557     	vfmacc.vf	v10, fa5, v3
     54e: 00052787     	flw	fa5, 0x0(a0)
     552: b247d557     	vfmacc.vf	v10, fa5, v4
     556: 00452787     	flw	fa5, 0x4(a0)
     55a: b257d557     	vfmacc.vf	v10, fa5, v5
     55e: ffc52787     	flw	fa5, -0x4(a0)
     562: b267d5d7     	vfmacc.vf	v11, fa5, v6
     566: 00052787     	flw	fa5, 0x0(a0)
     56a: b277d5d7     	vfmacc.vf	v11, fa5, v7
     56e: 00452787     	flw	fa5, 0x4(a0)
     572: b287d5d7     	vfmacc.vf	v11, fa5, v8
     576: 0206e4a7     	vse32.v	v9, (a3)
     57a: 0205e527     	vse32.v	v10, (a1)
     57e: 020665a7     	vse32.v	v11, (a2)
     582: 40060613     	addi	a2, a2, 0x400
     586: 7ff50513     	addi	a0, a0, 0x7ff
     58a: 10150513     	addi	a0, a0, 0x101
     58e: 40068693     	addi	a3, a3, 0x400
     592: 40058593     	addi	a1, a1, 0x400
     596: 00571063     	bne	a4, t0, 0x596 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld+0x596>
     59a: a001         	j	0x59a <dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld+0x59a>
     59c: 00fa0513     	addi	a0, s4, 0xf
     5a0: 04800593     	li	a1, 0x48
     5a4: 02b50833     	mul	a6, a0, a1
     5a8: 4281         	li	t0, 0x0
     5aa: 00000937     	lui	s2, 0x0
     5ae: 00090913     	mv	s2, s2
     5b2: c081         	beqz	s1, 0x5b2 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld+0x5b2>
     5b4: 7b22         	ld	s6, 0x28(sp)
     5b6: a001         	j	0x5b6 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld+0x5b6>
     5b8: 011282bb     	addw	t0, t0, a7
     5bc: 0132d063     	bge	t0, s3, 0x5bc <dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld+0x5bc>
     5c0: 4581         	li	a1, 0x0
     5c2: 4059853b     	subw	a0, s3, t0
     5c6: 010c0e33     	add	t3, s8, a6
     5ca: 00229613     	slli	a2, t0, 0x2
     5ce: 0d0578d7     	vsetvli	a7, a0, e32, m1, ta, ma
     5d2: 9e32         	add	t3, t3, a2
     5d4: 964a         	add	a2, a2, s2
     5d6: 004e0313     	addi	t1, t3, 0x4
     5da: 008e0393     	addi	t2, t3, 0x8
     5de: 3c060e93     	addi	t4, a2, 0x3c0
     5e2: 56fd         	li	a3, -0x1
     5e4: 845a         	mv	s0, s6
     5e6: a001         	j	0x5e6 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld+0x5e6>
     5e8: 2585         	addiw	a1, a1, 0x1
     5ea: 068d         	addi	a3, a3, 0x3
     5ec: 7ffe8513     	addi	a0, t4, 0x7ff
     5f0: 40150e93     	addi	t4, a0, 0x401
     5f4: 945e         	add	s0, s0, s7
     5f6: 01558063     	beq	a1, s5, 0x5f6 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld+0x5f6>
     5fa: 00159513     	slli	a0, a1, 0x1
     5fe: 9d2d         	addw	a0, a0, a1
     600: 03d00713     	li	a4, 0x3d
     604: 862a         	mv	a2, a0
     606: 00e56063     	bltu	a0, a4, 0x606 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld+0x606>
     60a: 03d00613     	li	a2, 0x3d
     60e: 020e6007     	vle32.v	v0, (t3)
     612: 02036087     	vle32.v	v1, (t1)
     616: 0203e107     	vle32.v	v2, (t2)
     61a: 0609         	addi	a2, a2, 0x2
     61c: 00a66063     	bltu	a2, a0, 0x61c <dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld+0x61c>
     620: 0006071b     	sext.w	a4, a2
     624: 84a2         	mv	s1, s0
     626: 8676         	mv	a2, t4
     628: 8536         	mv	a0, a3
     62a: 02066187     	vle32.v	v3, (a2)
     62e: ff84a787     	flw	fa5, -0x8(s1)
     632: b207d1d7     	vfmacc.vf	v3, fa5, v0
     636: ffc4a787     	flw	fa5, -0x4(s1)
     63a: b217d1d7     	vfmacc.vf	v3, fa5, v1
     63e: 0004a787     	flw	fa5, 0x0(s1)
     642: b227d1d7     	vfmacc.vf	v3, fa5, v2
     646: 020661a7     	vse32.v	v3, (a2)
     64a: 0505         	addi	a0, a0, 0x1
     64c: 40060613     	addi	a2, a2, 0x400
     650: 7ff48493     	addi	s1, s1, 0x7ff
     654: 10148493     	addi	s1, s1, 0x101
     658: 00e56063     	bltu	a0, a4, 0x658 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld+0x658>
     65c: a001         	j	0x65c <dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld+0x65c>
     65e: 7b22         	ld	s6, 0x28(sp)
     660: a001         	j	0x660 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld+0x660>
     662: 011282bb     	addw	t0, t0, a7
     666: 0132d063     	bge	t0, s3, 0x666 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld+0x666>
     66a: 4f81         	li	t6, 0x0
     66c: 4601         	li	a2, 0x0
     66e: 4681         	li	a3, 0x0
     670: 4059853b     	subw	a0, s3, t0
     674: 010c0e33     	add	t3, s8, a6
     678: 00229593     	slli	a1, t0, 0x2
     67c: 0d0578d7     	vsetvli	a7, a0, e32, m1, ta, ma
     680: 9e2e         	add	t3, t3, a1
     682: 95ca         	add	a1, a1, s2
     684: 004e0313     	addi	t1, t3, 0x4
     688: 008e0393     	addi	t2, t3, 0x8
     68c: 3c058e93     	addi	t4, a1, 0x3c0
     690: 00000f37     	lui	t5, 0x0
     694: 000f0f13     	mv	t5, t5
     698: 85da         	mv	a1, s6
     69a: a001         	j	0x69a <dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld+0x69a>
     69c: 2685         	addiw	a3, a3, 0x1
     69e: 060d         	addi	a2, a2, 0x3
     6a0: 95de         	add	a1, a1, s7
     6a2: 7ffe8513     	addi	a0, t4, 0x7ff
     6a6: 0f31         	addi	t5, t5, 0xc
     6a8: 40150e93     	addi	t4, a0, 0x401
     6ac: 0f85         	addi	t6, t6, 0x1
     6ae: 01568063     	beq	a3, s5, 0x6ae <dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld+0x6ae>
     6b2: 03d00413     	li	s0, 0x3d
     6b6: 8532         	mv	a0, a2
     6b8: 00867063     	bgeu	a2, s0, 0x6b8 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld+0x6b8>
     6bc: 00169713     	slli	a4, a3, 0x1
     6c0: 9f35         	addw	a4, a4, a3
     6c2: 84ba         	mv	s1, a4
     6c4: 00877063     	bgeu	a4, s0, 0x6c4 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld+0x6c4>
     6c8: 020e6007     	vle32.v	v0, (t3)
     6cc: 02036087     	vle32.v	v1, (t1)
     6d0: 0203e107     	vle32.v	v2, (t2)
     6d4: 0489         	addi	s1, s1, 0x2
     6d6: 00e4e063     	bltu	s1, a4, 0x6d6 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld+0x6d6>
     6da: a001         	j	0x6da <dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld+0x6da>
     6dc: 03d00513     	li	a0, 0x3d
     6e0: 00169713     	slli	a4, a3, 0x1
     6e4: 9f35         	addw	a4, a4, a3
     6e6: 84ba         	mv	s1, a4
     6e8: 00876063     	bltu	a4, s0, 0x6e8 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld+0x6e8>
     6ec: 03d00493     	li	s1, 0x3d
     6f0: 020e6007     	vle32.v	v0, (t3)
     6f4: 02036087     	vle32.v	v1, (t1)
     6f8: 0203e107     	vle32.v	v2, (t2)
     6fc: 0489         	addi	s1, s1, 0x2
     6fe: 00e4e063     	bltu	s1, a4, 0x6fe <dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld+0x6fe>
     702: 002f9713     	slli	a4, t6, 0x2
     706: 004f9413     	slli	s0, t6, 0x4
     70a: 001f9493     	slli	s1, t6, 0x1
     70e: 41f50533     	sub	a0, a0, t6
     712: 8c19         	sub	s0, s0, a4
     714: 8d05         	sub	a0, a0, s1
     716: 00000737     	lui	a4, 0x0
     71a: 00070713     	mv	a4, a4
     71e: 943a         	add	s0, s0, a4
     720: 050a         	slli	a0, a0, 0x2
     722: 9522         	add	a0, a0, s0
     724: 00c50713     	addi	a4, a0, 0xc
     728: 857a         	mv	a0, t5
     72a: 84f6         	mv	s1, t4
     72c: 842e         	mv	s0, a1
     72e: 00052787     	flw	fa5, 0x0(a0)
     732: 5e07d1d7     	vfmv.v.f	v3, fa5
     736: ff842787     	flw	fa5, -0x8(s0)
     73a: b207d1d7     	vfmacc.vf	v3, fa5, v0
     73e: ffc42787     	flw	fa5, -0x4(s0)
     742: b217d1d7     	vfmacc.vf	v3, fa5, v1
     746: 00042787     	flw	fa5, 0x0(s0)
     74a: b227d1d7     	vfmacc.vf	v3, fa5, v2
     74e: 0204e1a7     	vse32.v	v3, (s1)
     752: 7ff40413     	addi	s0, s0, 0x7ff
     756: 10140413     	addi	s0, s0, 0x101
     75a: 0511         	addi	a0, a0, 0x4
     75c: 40048493     	addi	s1, s1, 0x400
     760: 00e51063     	bne	a0, a4, 0x760 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld+0x760>
     764: a001         	j	0x764 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_ld+0x764>
     766: 70b2         	ld	ra, 0x128(sp)
     768: 7412         	ld	s0, 0x120(sp)
     76a: 64f2         	ld	s1, 0x118(sp)
     76c: 6952         	ld	s2, 0x110(sp)
     76e: 69b2         	ld	s3, 0x108(sp)
     770: 6a12         	ld	s4, 0x100(sp)
     772: 7aee         	ld	s5, 0xf8(sp)
     774: 7b4e         	ld	s6, 0xf0(sp)
     776: 7bae         	ld	s7, 0xe8(sp)
     778: 7c0e         	ld	s8, 0xe0(sp)
     77a: 6cee         	ld	s9, 0xd8(sp)
     77c: 6d4e         	ld	s10, 0xd0(sp)
     77e: 6dae         	ld	s11, 0xc8(sp)
     780: 6155         	addi	sp, sp, 0x130
     782: 8082         	ret
