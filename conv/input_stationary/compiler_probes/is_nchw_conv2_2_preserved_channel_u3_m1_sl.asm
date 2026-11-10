
/home/stavros/pluto_work/conv/input_stationary/compiler_probes/is_nchw_conv2_2_preserved_channel_u3_m1_sl.o:	file format elf64-littleriscv

Disassembly of section .text:

0000000000000000 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_sl>:
       0: 7129         	addi	sp, sp, -0x140
       2: fe06         	sd	ra, 0x138(sp)
       4: fa22         	sd	s0, 0x130(sp)
       6: f626         	sd	s1, 0x128(sp)
       8: f24a         	sd	s2, 0x120(sp)
       a: ee4e         	sd	s3, 0x118(sp)
       c: ea52         	sd	s4, 0x110(sp)
       e: e656         	sd	s5, 0x108(sp)
      10: e25a         	sd	s6, 0x100(sp)
      12: fdde         	sd	s7, 0xf8(sp)
      14: f9e2         	sd	s8, 0xf0(sp)
      16: f5e6         	sd	s9, 0xe8(sp)
      18: f1ea         	sd	s10, 0xe0(sp)
      1a: edee         	sd	s11, 0xd8(sp)
      1c: 4681         	li	a3, 0x0
      1e: 00000537     	lui	a0, 0x0
      22: 00050513     	mv	a0, a0
      26: 00000fb7     	lui	t6, 0x0
      2a: 000f8f93     	mv	t6, t6
      2e: aaaab5b7     	lui	a1, 0xaaaab
      32: 47b1         	li	a5, 0xc
      34: 470d         	li	a4, 0x3
      36: 466d         	li	a2, 0x1b
      38: 00450493     	addi	s1, a0, 0x4
      3c: 00850413     	addi	s0, a0, 0x8
      40: 040f8513     	addi	a0, t6, 0x40
      44: f02a         	sd	a0, 0x20(sp)
      46: 080f8513     	addi	a0, t6, 0x80
      4a: ec2a         	sd	a0, 0x18(sp)
      4c: aab58513     	addi	a0, a1, -0x555
      50: 072a         	slli	a4, a4, 0xa
      52: f8ba         	sd	a4, 0x70(sp)
      54: 00861a93     	slli	s5, a2, 0x8
      58: 1502         	slli	a0, a0, 0x20
      5a: e1aa         	sd	a0, 0xc0(sp)
      5c: f4d6         	sd	s5, 0x68(sp)
      5e: a001         	j	0x5e <dse_is_nchw_conv2_2_preserved_channel_u3_m1_sl+0x5e>
      60: 0685         	addi	a3, a3, 0x1
      62: 64c2         	ld	s1, 0x10(sp)
      64: 02448493     	addi	s1, s1, 0x24
      68: 6422         	ld	s0, 0x8(sp)
      6a: 02440413     	addi	s0, s0, 0x24
      6e: 04000513     	li	a0, 0x40
      72: 00a68063     	beq	a3, a0, 0x72 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_sl+0x72>
      76: 4b01         	li	s6, 0x0
      78: 51000513     	li	a0, 0x510
      7c: 02a68c33     	mul	s8, a3, a0
      80: 000009b7     	lui	s3, 0x0
      84: 00098993     	mv	s3, s3
      88: 99e2         	add	s3, s3, s8
      8a: e422         	sd	s0, 0x8(sp)
      8c: e0a2         	sd	s0, 0x40(sp)
      8e: e826         	sd	s1, 0x10(sp)
      90: fc26         	sd	s1, 0x38(sp)
      92: f436         	sd	a3, 0x28(sp)
      94: a001         	j	0x94 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_sl+0x94>
      96: 0b05         	addi	s6, s6, 0x1
      98: 7562         	ld	a0, 0x38(sp)
      9a: 0531         	addi	a0, a0, 0xc
      9c: fc2a         	sd	a0, 0x38(sp)
      9e: 6506         	ld	a0, 0x40(sp)
      a0: 0531         	addi	a0, a0, 0xc
      a2: e0aa         	sd	a0, 0x40(sp)
      a4: 76a2         	ld	a3, 0x28(sp)
      a6: 450d         	li	a0, 0x3
      a8: 00ab0063     	beq	s6, a0, 0xa8 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_sl+0xa8>
      ac: 4501         	li	a0, 0x0
      ae: 00db65b3     	or	a1, s6, a3
      b2: e5ae         	sd	a1, 0xc8(sp)
      b4: 6662         	ld	a2, 0x18(sp)
      b6: 7882         	ld	a7, 0x20(sp)
      b8: f85a         	sd	s6, 0x30(sp)
      ba: a001         	j	0xba <dse_is_nchw_conv2_2_preserved_channel_u3_m1_sl+0xba>
      bc: 6726         	ld	a4, 0x48(sp)
      be: 00370513     	addi	a0, a4, 0x3
      c2: 6fc6         	ld	t6, 0x50(sp)
      c4: 0c0f8f93     	addi	t6, t6, 0xc0
      c8: 68e6         	ld	a7, 0x58(sp)
      ca: 0c088893     	addi	a7, a7, 0xc0
      ce: 7606         	ld	a2, 0x60(sp)
      d0: 0c060613     	addi	a2, a2, 0xc0
      d4: 45ad         	li	a1, 0xb
      d6: 7b42         	ld	s6, 0x30(sp)
      d8: 00b77063     	bgeu	a4, a1, 0xd8 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_sl+0xd8>
      dc: 4701         	li	a4, 0x0
      de: 4401         	li	s0, 0x0
      e0: 4681         	li	a3, 0x0
      e2: e4aa         	sd	a0, 0x48(sp)
      e4: 01650833     	add	a6, a0, s6
      e8: 00180513     	addi	a0, a6, 0x1
      ec: e9aa         	sd	a0, 0xd0(sp)
      ee: 00280b13     	addi	s6, a6, 0x2
      f2: 557d         	li	a0, -0x1
      f4: f52a         	sd	a0, 0xa8(sp)
      f6: f0b2         	sd	a2, 0x60(sp)
      f8: 8e32         	mv	t3, a2
      fa: ecc6         	sd	a7, 0x58(sp)
      fc: 8ec6         	mv	t4, a7
      fe: 7562         	ld	a0, 0x38(sp)
     100: fd2a         	sd	a0, 0xb8(sp)
     102: 00000537     	lui	a0, 0x0
     106: 00050513     	mv	a0, a0
     10a: f12a         	sd	a0, 0xa0(sp)
     10c: e8fe         	sd	t6, 0x50(sp)
     10e: f97e         	sd	t6, 0xb0(sp)
     110: a001         	j	0x110 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_sl+0x110>
     112: 66aa         	ld	a3, 0x88(sp)
     114: 2685         	addiw	a3, a3, 0x1
     116: 644a         	ld	s0, 0x90(sp)
     118: 040d         	addi	s0, s0, 0x3
     11a: 752a         	ld	a0, 0xa8(sp)
     11c: 050d         	addi	a0, a0, 0x3
     11e: f52a         	sd	a0, 0xa8(sp)
     120: 7546         	ld	a0, 0x70(sp)
     122: 75ca         	ld	a1, 0xb0(sp)
     124: 95aa         	add	a1, a1, a0
     126: f92e         	sd	a1, 0xb0(sp)
     128: 758a         	ld	a1, 0xa0(sp)
     12a: 05b1         	addi	a1, a1, 0xc
     12c: f12e         	sd	a1, 0xa0(sp)
     12e: 7aa6         	ld	s5, 0x68(sp)
     130: 75ea         	ld	a1, 0xb8(sp)
     132: 95d6         	add	a1, a1, s5
     134: fd2e         	sd	a1, 0xb8(sp)
     136: 9eaa         	add	t4, t4, a0
     138: 9e2a         	add	t3, t3, a0
     13a: 676a         	ld	a4, 0x98(sp)
     13c: 0705         	addi	a4, a4, 0x1
     13e: 4959         	li	s2, 0x16
     140: 01268063     	beq	a3, s2, 0x140 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_sl+0x140>
     144: 03d00593     	li	a1, 0x3d
     148: 8522         	mv	a0, s0
     14a: e922         	sd	s0, 0x90(sp)
     14c: 00b46063     	bltu	s0, a1, 0x14c <dse_is_nchw_conv2_2_preserved_channel_u3_m1_sl+0x14c>
     150: 03d00513     	li	a0, 0x3d
     154: fcf6         	sd	t4, 0x78(sp)
     156: e172         	sd	t3, 0x80(sp)
     158: 00169613     	slli	a2, a3, 0x1
     15c: e536         	sd	a3, 0x88(sp)
     15e: 00d608bb     	addw	a7, a2, a3
     162: 83c6         	mv	t2, a7
     164: 00b8e063     	bltu	a7, a1, 0x164 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_sl+0x164>
     168: 03d00393     	li	t2, 0x3d
     16c: 4d81         	li	s11, 0x0
     16e: 00271593     	slli	a1, a4, 0x2
     172: 00471613     	slli	a2, a4, 0x4
     176: 8e0d         	sub	a2, a2, a1
     178: 00171593     	slli	a1, a4, 0x1
     17c: ed3a         	sd	a4, 0x98(sp)
     17e: 8d19         	sub	a0, a0, a4
     180: 8d0d         	sub	a0, a0, a1
     182: 000005b7     	lui	a1, 0x0
     186: 00058593     	mv	a1, a1
     18a: 962e         	add	a2, a2, a1
     18c: 050a         	slli	a0, a0, 0x2
     18e: 9532         	add	a0, a0, a2
     190: 00c50293     	addi	t0, a0, 0xc
     194: 0389         	addi	t2, t2, 0x2
     196: a001         	j	0x196 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_sl+0x196>
     198: 001a1513     	slli	a0, s4, 0x1
     19c: 9a6e         	add	s4, s4, s11
     19e: 01450dbb     	addw	s11, a0, s4
     1a2: 4539         	li	a0, 0xe
     1a4: 00add063     	bge	s11, a0, 0x1a4 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_sl+0x1a4>
     1a8: 4535         	li	a0, 0xd
     1aa: 41b5053b     	subw	a0, a0, s11
     1ae: 04800593     	li	a1, 0x48
     1b2: 02b80433     	mul	s0, a6, a1
     1b6: 002d9e13     	slli	t3, s11, 0x2
     1ba: 001d861b     	addiw	a2, s11, 0x1
     1be: 002d809b     	addiw	ra, s11, 0x2
     1c2: 66ce         	ld	a3, 0xd0(sp)
     1c4: 02b68bb3     	mul	s7, a3, a1
     1c8: 02bb0ab3     	mul	s5, s6, a1
     1cc: 1502         	slli	a0, a0, 0x20
     1ce: 00898c33     	add	s8, s3, s0
     1d2: 060a         	slli	a2, a2, 0x2
     1d4: 008a         	slli	ra, ra, 0x2
     1d6: 9bce         	add	s7, s7, s3
     1d8: 9ace         	add	s5, s5, s3
     1da: 00ce0413     	addi	s0, t3, 0xc
     1de: 658e         	ld	a1, 0xc0(sp)
     1e0: 02b53533     	mulhu	a0, a0, a1
     1e4: 01cc06b3     	add	a3, s8, t3
     1e8: 00cc0733     	add	a4, s8, a2
     1ec: 001c05b3     	add	a1, s8, ra
     1f0: 01cb84b3     	add	s1, s7, t3
     1f4: 9105         	srli	a0, a0, 0x21
     1f6: 2505         	addiw	a0, a0, 0x1
     1f8: 0d057a57     	vsetvli	s4, a0, e32, m1, ta, ma
     1fc: 0af6e007     	vlse32.v	v0, (a3), a5
     200: 00cb86b3     	add	a3, s7, a2
     204: 0af76087     	vlse32.v	v1, (a4), a5
     208: 002a1713     	slli	a4, s4, 0x2
     20c: 0af5e107     	vlse32.v	v2, (a1), a5
     210: 004a1513     	slli	a0, s4, 0x4
     214: 8d19         	sub	a0, a0, a4
     216: 001b8733     	add	a4, s7, ra
     21a: 0af4e187     	vlse32.v	v3, (s1), a5
     21e: 01ca84b3     	add	s1, s5, t3
     222: 0af6e207     	vlse32.v	v4, (a3), a5
     226: 00ca86b3     	add	a3, s5, a2
     22a: 0af76287     	vlse32.v	v5, (a4), a5
     22e: 001a8733     	add	a4, s5, ra
     232: 0af4e307     	vlse32.v	v6, (s1), a5
     236: 008c05b3     	add	a1, s8, s0
     23a: 1551         	addi	a0, a0, -0xc
     23c: 95aa         	add	a1, a1, a0
     23e: 0af6e387     	vlse32.v	v7, (a3), a5
     242: 0af76407     	vlse32.v	v8, (a4), a5
     246: 0005a787     	flw	fa5, 0x0(a1)
     24a: 008b85b3     	add	a1, s7, s0
     24e: 95aa         	add	a1, a1, a0
     250: 3e07d4d7     	vfslide1down.vf	v9, v0, fa5
     254: 0005a787     	flw	fa5, 0x0(a1)
     258: 9456         	add	s0, s0, s5
     25a: 942a         	add	s0, s0, a0
     25c: 3e37d557     	vfslide1down.vf	v10, v3, fa5
     260: 00042787     	flw	fa5, 0x0(s0)
     264: 010e0593     	addi	a1, t3, 0x10
     268: 00bc06b3     	add	a3, s8, a1
     26c: 96aa         	add	a3, a3, a0
     26e: 3e67d5d7     	vfslide1down.vf	v11, v6, fa5
     272: 0006a787     	flw	fa5, 0x0(a3)
     276: 00bb86b3     	add	a3, s7, a1
     27a: 96aa         	add	a3, a3, a0
     27c: 3e17d657     	vfslide1down.vf	v12, v1, fa5
     280: 0006a787     	flw	fa5, 0x0(a3)
     284: 95d6         	add	a1, a1, s5
     286: 952e         	add	a0, a0, a1
     288: 3e47d6d7     	vfslide1down.vf	v13, v4, fa5
     28c: 00052787     	flw	fa5, 0x0(a0)
     290: 0003891b     	sext.w	s2, t2
     294: 3e77d757     	vfslide1down.vf	v14, v7, fa5
     298: 44ae         	lw	s1, 0xc8(sp)
     29a: 01196063     	bltu	s2, a7, 0x29a <dse_is_nchw_conv2_2_preserved_channel_u3_m1_sl+0x29a>
     29e: 7d6a         	ld	s10, 0xb8(sp)
     2a0: 7e8a         	ld	t4, 0xa0(sp)
     2a2: 734a         	ld	t1, 0xb0(sp)
     2a4: 7f2a         	ld	t5, 0xa8(sp)
     2a6: a001         	j	0x2a6 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_sl+0x2a6>
     2a8: 0afce787     	vlse32.v	v15, (s9), a5
     2ac: 040c8513     	addi	a0, s9, 0x40
     2b0: 0af56807     	vlse32.v	v16, (a0), a5
     2b4: 080c8513     	addi	a0, s9, 0x80
     2b8: 0af56887     	vlse32.v	v17, (a0), a5
     2bc: 040f8513     	addi	a0, t6, 0x40
     2c0: 0affe907     	vlse32.v	v18, (t6), a5
     2c4: 0af56987     	vlse32.v	v19, (a0), a5
     2c8: 080f8513     	addi	a0, t6, 0x80
     2cc: 0af56a07     	vlse32.v	v20, (a0), a5
     2d0: 04068513     	addi	a0, a3, 0x40
     2d4: 0af6ea87     	vlse32.v	v21, (a3), a5
     2d8: 0af56b07     	vlse32.v	v22, (a0), a5
     2dc: 08068513     	addi	a0, a3, 0x80
     2e0: 0af56b87     	vlse32.v	v23, (a0), a5
     2e4: ffcd2787     	flw	fa5, -0x4(s10)
     2e8: b207d7d7     	vfmacc.vf	v15, fa5, v0
     2ec: 000d2787     	flw	fa5, 0x0(s10)
     2f0: b217d7d7     	vfmacc.vf	v15, fa5, v1
     2f4: 004d2787     	flw	fa5, 0x4(s10)
     2f8: b227d7d7     	vfmacc.vf	v15, fa5, v2
     2fc: ffcd2787     	flw	fa5, -0x4(s10)
     300: b237d857     	vfmacc.vf	v16, fa5, v3
     304: 000d2787     	flw	fa5, 0x0(s10)
     308: b247d857     	vfmacc.vf	v16, fa5, v4
     30c: 004d2787     	flw	fa5, 0x4(s10)
     310: b257d857     	vfmacc.vf	v16, fa5, v5
     314: ffcd2787     	flw	fa5, -0x4(s10)
     318: b267d8d7     	vfmacc.vf	v17, fa5, v6
     31c: 000d2787     	flw	fa5, 0x0(s10)
     320: b277d8d7     	vfmacc.vf	v17, fa5, v7
     324: 004d2787     	flw	fa5, 0x4(s10)
     328: b287d8d7     	vfmacc.vf	v17, fa5, v8
     32c: ffcd2787     	flw	fa5, -0x4(s10)
     330: b217d957     	vfmacc.vf	v18, fa5, v1
     334: 000d2787     	flw	fa5, 0x0(s10)
     338: b227d957     	vfmacc.vf	v18, fa5, v2
     33c: 004d2787     	flw	fa5, 0x4(s10)
     340: b297d957     	vfmacc.vf	v18, fa5, v9
     344: ffcd2787     	flw	fa5, -0x4(s10)
     348: b247d9d7     	vfmacc.vf	v19, fa5, v4
     34c: 000d2787     	flw	fa5, 0x0(s10)
     350: b257d9d7     	vfmacc.vf	v19, fa5, v5
     354: 004d2787     	flw	fa5, 0x4(s10)
     358: b2a7d9d7     	vfmacc.vf	v19, fa5, v10
     35c: ffcd2787     	flw	fa5, -0x4(s10)
     360: b277da57     	vfmacc.vf	v20, fa5, v7
     364: 000d2787     	flw	fa5, 0x0(s10)
     368: b287da57     	vfmacc.vf	v20, fa5, v8
     36c: 004d2787     	flw	fa5, 0x4(s10)
     370: b2b7da57     	vfmacc.vf	v20, fa5, v11
     374: ffcd2787     	flw	fa5, -0x4(s10)
     378: b227dad7     	vfmacc.vf	v21, fa5, v2
     37c: 000d2787     	flw	fa5, 0x0(s10)
     380: b297dad7     	vfmacc.vf	v21, fa5, v9
     384: 004d2787     	flw	fa5, 0x4(s10)
     388: b2c7dad7     	vfmacc.vf	v21, fa5, v12
     38c: ffcd2787     	flw	fa5, -0x4(s10)
     390: b257db57     	vfmacc.vf	v22, fa5, v5
     394: 000d2787     	flw	fa5, 0x0(s10)
     398: b2a7db57     	vfmacc.vf	v22, fa5, v10
     39c: 004d2787     	flw	fa5, 0x4(s10)
     3a0: b2d7db57     	vfmacc.vf	v22, fa5, v13
     3a4: ffcd2787     	flw	fa5, -0x4(s10)
     3a8: b287dbd7     	vfmacc.vf	v23, fa5, v8
     3ac: 000d2787     	flw	fa5, 0x0(s10)
     3b0: b2b7dbd7     	vfmacc.vf	v23, fa5, v11
     3b4: 004d2787     	flw	fa5, 0x4(s10)
     3b8: 040c8513     	addi	a0, s9, 0x40
     3bc: b2e7dbd7     	vfmacc.vf	v23, fa5, v14
     3c0: 0afce7a7     	vsse32.v	v15, (s9), a5
     3c4: 080c8593     	addi	a1, s9, 0x80
     3c8: 0af56827     	vsse32.v	v16, (a0), a5
     3cc: 040f8513     	addi	a0, t6, 0x40
     3d0: 0af5e8a7     	vsse32.v	v17, (a1), a5
     3d4: 080f8593     	addi	a1, t6, 0x80
     3d8: 0affe927     	vsse32.v	v18, (t6), a5
     3dc: 04068713     	addi	a4, a3, 0x40
     3e0: 0af569a7     	vsse32.v	v19, (a0), a5
     3e4: 08068513     	addi	a0, a3, 0x80
     3e8: 0f05         	addi	t5, t5, 0x1
     3ea: 0af5ea27     	vsse32.v	v20, (a1), a5
     3ee: 0af6eaa7     	vsse32.v	v21, (a3), a5
     3f2: 0af76b27     	vsse32.v	v22, (a4), a5
     3f6: 0af56ba7     	vsse32.v	v23, (a0), a5
     3fa: 40030313     	addi	t1, t1, 0x400
     3fe: 0e91         	addi	t4, t4, 0x4
     400: 7ffd0513     	addi	a0, s10, 0x7ff
     404: 10150d13     	addi	s10, a0, 0x101
     408: 007f7063     	bgeu	t5, t2, 0x408 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_sl+0x408>
     40c: 01c30cb3     	add	s9, t1, t3
     410: 00c30fb3     	add	t6, t1, a2
     414: 001306b3     	add	a3, t1, ra
     418: 00049063     	bnez	s1, 0x418 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_sl+0x418>
     41c: 000ea787     	flw	fa5, 0x0(t4)
     420: 5e07d7d7     	vfmv.v.f	v15, fa5
     424: 5e078857     	vmv.v.v	v16, v15
     428: 5e0808d7     	vmv.v.v	v17, v16
     42c: 5e088957     	vmv.v.v	v18, v17
     430: 5e0909d7     	vmv.v.v	v19, v18
     434: 5e098a57     	vmv.v.v	v20, v19
     438: 5e0a0ad7     	vmv.v.v	v21, v20
     43c: 5e0a8b57     	vmv.v.v	v22, v21
     440: 5e0b0bd7     	vmv.v.v	v23, v22
     444: a001         	j	0x444 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_sl+0x444>
     446: 453d         	li	a0, 0xf
     448: 4a41         	li	s4, 0x10
     44a: 6e0a         	ld	t3, 0x80(sp)
     44c: 7ee6         	ld	t4, 0x78(sp)
     44e: 01b57063     	bgeu	a0, s11, 0x44e <dse_is_nchw_conv2_2_preserved_channel_u3_m1_sl+0x44e>
     452: a001         	j	0x452 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_sl+0x452>
     454: 006d8dbb     	addw	s11, s11, t1
     458: 014dd063     	bge	s11, s4, 0x458 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_sl+0x458>
     45c: 41ba053b     	subw	a0, s4, s11
     460: 002d9593     	slli	a1, s11, 0x2
     464: 0d057357     	vsetvli	t1, a0, e32, m1, ta, ma
     468: 00bc0533     	add	a0, s8, a1
     46c: 00458613     	addi	a2, a1, 0x4
     470: 02056007     	vle32.v	v0, (a0)
     474: 00cc0533     	add	a0, s8, a2
     478: 00231693     	slli	a3, t1, 0x2
     47c: 16f1         	addi	a3, a3, -0x4
     47e: 9536         	add	a0, a0, a3
     480: 00052787     	flw	fa5, 0x0(a0)
     484: 00858513     	addi	a0, a1, 0x8
     488: 00ac0733     	add	a4, s8, a0
     48c: 9736         	add	a4, a4, a3
     48e: 3e07d0d7     	vfslide1down.vf	v1, v0, fa5
     492: 00072787     	flw	fa5, 0x0(a4)
     496: 00bb8733     	add	a4, s7, a1
     49a: 3e17d157     	vfslide1down.vf	v2, v1, fa5
     49e: 02076187     	vle32.v	v3, (a4)
     4a2: 00cb8733     	add	a4, s7, a2
     4a6: 9736         	add	a4, a4, a3
     4a8: 00072787     	flw	fa5, 0x0(a4)
     4ac: 00ab8733     	add	a4, s7, a0
     4b0: 9736         	add	a4, a4, a3
     4b2: 3e37d257     	vfslide1down.vf	v4, v3, fa5
     4b6: 00072787     	flw	fa5, 0x0(a4)
     4ba: 00ba8733     	add	a4, s5, a1
     4be: 9656         	add	a2, a2, s5
     4c0: 9636         	add	a2, a2, a3
     4c2: 3e47d2d7     	vfslide1down.vf	v5, v4, fa5
     4c6: 02076307     	vle32.v	v6, (a4)
     4ca: 00062787     	flw	fa5, 0x0(a2)
     4ce: 9556         	add	a0, a0, s5
     4d0: 9536         	add	a0, a0, a3
     4d2: 3e67d3d7     	vfslide1down.vf	v7, v6, fa5
     4d6: 00052787     	flw	fa5, 0x0(a0)
     4da: 3e77d457     	vfslide1down.vf	v8, v7, fa5
     4de: 01196063     	bltu	s2, a7, 0x4de <dse_is_nchw_conv2_2_preserved_channel_u3_m1_sl+0x4de>
     4e2: c081         	beqz	s1, 0x4e2 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_sl+0x4e2>
     4e4: 764a         	ld	a2, 0xb0(sp)
     4e6: 962e         	add	a2, a2, a1
     4e8: 00be86b3     	add	a3, t4, a1
     4ec: 95f2         	add	a1, a1, t3
     4ee: 776a         	ld	a4, 0xb8(sp)
     4f0: 752a         	ld	a0, 0xa8(sp)
     4f2: 02066487     	vle32.v	v9, (a2)
     4f6: 0206e507     	vle32.v	v10, (a3)
     4fa: 0205e587     	vle32.v	v11, (a1)
     4fe: ffc72787     	flw	fa5, -0x4(a4)
     502: b207d4d7     	vfmacc.vf	v9, fa5, v0
     506: 00072787     	flw	fa5, 0x0(a4)
     50a: b217d4d7     	vfmacc.vf	v9, fa5, v1
     50e: 00472787     	flw	fa5, 0x4(a4)
     512: b227d4d7     	vfmacc.vf	v9, fa5, v2
     516: ffc72787     	flw	fa5, -0x4(a4)
     51a: b237d557     	vfmacc.vf	v10, fa5, v3
     51e: 00072787     	flw	fa5, 0x0(a4)
     522: b247d557     	vfmacc.vf	v10, fa5, v4
     526: 00472787     	flw	fa5, 0x4(a4)
     52a: b257d557     	vfmacc.vf	v10, fa5, v5
     52e: ffc72787     	flw	fa5, -0x4(a4)
     532: b267d5d7     	vfmacc.vf	v11, fa5, v6
     536: 00072787     	flw	fa5, 0x0(a4)
     53a: b277d5d7     	vfmacc.vf	v11, fa5, v7
     53e: 00472787     	flw	fa5, 0x4(a4)
     542: 0505         	addi	a0, a0, 0x1
     544: b287d5d7     	vfmacc.vf	v11, fa5, v8
     548: 020664a7     	vse32.v	v9, (a2)
     54c: 40060613     	addi	a2, a2, 0x400
     550: 0206e527     	vse32.v	v10, (a3)
     554: 0205e5a7     	vse32.v	v11, (a1)
     558: 40068693     	addi	a3, a3, 0x400
     55c: 40058593     	addi	a1, a1, 0x400
     560: 7ff70713     	addi	a4, a4, 0x7ff
     564: 10170713     	addi	a4, a4, 0x101
     568: 00756063     	bltu	a0, t2, 0x568 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_sl+0x568>
     56c: a001         	j	0x56c <dse_is_nchw_conv2_2_preserved_channel_u3_m1_sl+0x56c>
     56e: 00be0633     	add	a2, t3, a1
     572: 76ca         	ld	a3, 0xb0(sp)
     574: 96ae         	add	a3, a3, a1
     576: 95f6         	add	a1, a1, t4
     578: 756a         	ld	a0, 0xb8(sp)
     57a: 770a         	ld	a4, 0xa0(sp)
     57c: 00072787     	flw	fa5, 0x0(a4)
     580: 0711         	addi	a4, a4, 0x4
     582: 5e07d4d7     	vfmv.v.f	v9, fa5
     586: 5e048557     	vmv.v.v	v10, v9
     58a: 5e0505d7     	vmv.v.v	v11, v10
     58e: ffc52787     	flw	fa5, -0x4(a0)
     592: b207d4d7     	vfmacc.vf	v9, fa5, v0
     596: 00052787     	flw	fa5, 0x0(a0)
     59a: b217d4d7     	vfmacc.vf	v9, fa5, v1
     59e: 00452787     	flw	fa5, 0x4(a0)
     5a2: b227d4d7     	vfmacc.vf	v9, fa5, v2
     5a6: ffc52787     	flw	fa5, -0x4(a0)
     5aa: b237d557     	vfmacc.vf	v10, fa5, v3
     5ae: 00052787     	flw	fa5, 0x0(a0)
     5b2: b247d557     	vfmacc.vf	v10, fa5, v4
     5b6: 00452787     	flw	fa5, 0x4(a0)
     5ba: b257d557     	vfmacc.vf	v10, fa5, v5
     5be: ffc52787     	flw	fa5, -0x4(a0)
     5c2: b267d5d7     	vfmacc.vf	v11, fa5, v6
     5c6: 00052787     	flw	fa5, 0x0(a0)
     5ca: b277d5d7     	vfmacc.vf	v11, fa5, v7
     5ce: 00452787     	flw	fa5, 0x4(a0)
     5d2: b287d5d7     	vfmacc.vf	v11, fa5, v8
     5d6: 0206e4a7     	vse32.v	v9, (a3)
     5da: 0205e527     	vse32.v	v10, (a1)
     5de: 020665a7     	vse32.v	v11, (a2)
     5e2: 40060613     	addi	a2, a2, 0x400
     5e6: 7ff50513     	addi	a0, a0, 0x7ff
     5ea: 10150513     	addi	a0, a0, 0x101
     5ee: 40068693     	addi	a3, a3, 0x400
     5f2: 40058593     	addi	a1, a1, 0x400
     5f6: 00571063     	bne	a4, t0, 0x5f6 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_sl+0x5f6>
     5fa: a001         	j	0x5fa <dse_is_nchw_conv2_2_preserved_channel_u3_m1_sl+0x5fa>
     5fc: 00fb0513     	addi	a0, s6, 0xf
     600: 04800593     	li	a1, 0x48
     604: 02b50833     	mul	a6, a0, a1
     608: 4281         	li	t0, 0x0
     60a: 00000fb7     	lui	t6, 0x0
     60e: 000f8f93     	mv	t6, t6
     612: e081         	bnez	s1, 0x612 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_sl+0x612>
     614: a001         	j	0x614 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_sl+0x614>
     616: 011282bb     	addw	t0, t0, a7
     61a: 0142d063     	bge	t0, s4, 0x61a <dse_is_nchw_conv2_2_preserved_channel_u3_m1_sl+0x61a>
     61e: 4581         	li	a1, 0x0
     620: 405a053b     	subw	a0, s4, t0
     624: 01098333     	add	t1, s3, a6
     628: 00229613     	slli	a2, t0, 0x2
     62c: 0d0578d7     	vsetvli	a7, a0, e32, m1, ta, ma
     630: 9332         	add	t1, t1, a2
     632: 967e         	add	a2, a2, t6
     634: 00289393     	slli	t2, a7, 0x2
     638: 3c060e13     	addi	t3, a2, 0x3c0
     63c: 939a         	add	t2, t2, t1
     63e: 56fd         	li	a3, -0x1
     640: 6486         	ld	s1, 0x40(sp)
     642: a001         	j	0x642 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_sl+0x642>
     644: 2585         	addiw	a1, a1, 0x1
     646: 068d         	addi	a3, a3, 0x3
     648: 7ffe0513     	addi	a0, t3, 0x7ff
     64c: 40150e13     	addi	t3, a0, 0x401
     650: 94d6         	add	s1, s1, s5
     652: 01258063     	beq	a1, s2, 0x652 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_sl+0x652>
     656: 00159513     	slli	a0, a1, 0x1
     65a: 9d2d         	addw	a0, a0, a1
     65c: 03d00713     	li	a4, 0x3d
     660: 862a         	mv	a2, a0
     662: 00e56063     	bltu	a0, a4, 0x662 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_sl+0x662>
     666: 03d00613     	li	a2, 0x3d
     66a: 02036007     	vle32.v	v0, (t1)
     66e: 0003a787     	flw	fa5, 0x0(t2)
     672: 3e07d0d7     	vfslide1down.vf	v1, v0, fa5
     676: 0043a787     	flw	fa5, 0x4(t2)
     67a: 0609         	addi	a2, a2, 0x2
     67c: 3e17d157     	vfslide1down.vf	v2, v1, fa5
     680: 00a66063     	bltu	a2, a0, 0x680 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_sl+0x680>
     684: 0006071b     	sext.w	a4, a2
     688: 8526         	mv	a0, s1
     68a: 8472         	mv	s0, t3
     68c: 8636         	mv	a2, a3
     68e: 02046187     	vle32.v	v3, (s0)
     692: ff852787     	flw	fa5, -0x8(a0)
     696: b207d1d7     	vfmacc.vf	v3, fa5, v0
     69a: ffc52787     	flw	fa5, -0x4(a0)
     69e: b217d1d7     	vfmacc.vf	v3, fa5, v1
     6a2: 00052787     	flw	fa5, 0x0(a0)
     6a6: b227d1d7     	vfmacc.vf	v3, fa5, v2
     6aa: 020461a7     	vse32.v	v3, (s0)
     6ae: 0605         	addi	a2, a2, 0x1
     6b0: 40040413     	addi	s0, s0, 0x400
     6b4: 7ff50513     	addi	a0, a0, 0x7ff
     6b8: 10150513     	addi	a0, a0, 0x101
     6bc: 00e66063     	bltu	a2, a4, 0x6bc <dse_is_nchw_conv2_2_preserved_channel_u3_m1_sl+0x6bc>
     6c0: a001         	j	0x6c0 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_sl+0x6c0>
     6c2: 011282bb     	addw	t0, t0, a7
     6c6: 0142d063     	bge	t0, s4, 0x6c6 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_sl+0x6c6>
     6ca: 4581         	li	a1, 0x0
     6cc: 4601         	li	a2, 0x0
     6ce: 4481         	li	s1, 0x0
     6d0: 405a053b     	subw	a0, s4, t0
     6d4: 01098333     	add	t1, s3, a6
     6d8: 00229693     	slli	a3, t0, 0x2
     6dc: 0d0578d7     	vsetvli	a7, a0, e32, m1, ta, ma
     6e0: 9336         	add	t1, t1, a3
     6e2: 96fe         	add	a3, a3, t6
     6e4: 00289393     	slli	t2, a7, 0x2
     6e8: 939a         	add	t2, t2, t1
     6ea: 3c068e13     	addi	t3, a3, 0x3c0
     6ee: 00000eb7     	lui	t4, 0x0
     6f2: 000e8e93     	mv	t4, t4
     6f6: 6f06         	ld	t5, 0x40(sp)
     6f8: a001         	j	0x6f8 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_sl+0x6f8>
     6fa: 2485         	addiw	s1, s1, 0x1
     6fc: 060d         	addi	a2, a2, 0x3
     6fe: 9f56         	add	t5, t5, s5
     700: 7ffe0513     	addi	a0, t3, 0x7ff
     704: 0eb1         	addi	t4, t4, 0xc
     706: 40150e13     	addi	t3, a0, 0x401
     70a: 0585         	addi	a1, a1, 0x1
     70c: 01248063     	beq	s1, s2, 0x70c <dse_is_nchw_conv2_2_preserved_channel_u3_m1_sl+0x70c>
     710: 03d00693     	li	a3, 0x3d
     714: 8732         	mv	a4, a2
     716: 00d66063     	bltu	a2, a3, 0x716 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_sl+0x716>
     71a: 03d00713     	li	a4, 0x3d
     71e: 00149513     	slli	a0, s1, 0x1
     722: 9d25         	addw	a0, a0, s1
     724: 842a         	mv	s0, a0
     726: 00d56063     	bltu	a0, a3, 0x726 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_sl+0x726>
     72a: 03d00413     	li	s0, 0x3d
     72e: 02036007     	vle32.v	v0, (t1)
     732: 0003a787     	flw	fa5, 0x0(t2)
     736: 3e07d0d7     	vfslide1down.vf	v1, v0, fa5
     73a: 0043a787     	flw	fa5, 0x4(t2)
     73e: 0409         	addi	s0, s0, 0x2
     740: 3e17d157     	vfslide1down.vf	v2, v1, fa5
     744: 00a46063     	bltu	s0, a0, 0x744 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_sl+0x744>
     748: 00259513     	slli	a0, a1, 0x2
     74c: 00459693     	slli	a3, a1, 0x4
     750: 00159413     	slli	s0, a1, 0x1
     754: 8f0d         	sub	a4, a4, a1
     756: 8e89         	sub	a3, a3, a0
     758: 8f01         	sub	a4, a4, s0
     75a: 00000537     	lui	a0, 0x0
     75e: 00050513     	mv	a0, a0
     762: 96aa         	add	a3, a3, a0
     764: 070a         	slli	a4, a4, 0x2
     766: 96ba         	add	a3, a3, a4
     768: 00c68713     	addi	a4, a3, 0xc
     76c: 8476         	mv	s0, t4
     76e: 8572         	mv	a0, t3
     770: 86fa         	mv	a3, t5
     772: 00042787     	flw	fa5, 0x0(s0)
     776: 5e07d1d7     	vfmv.v.f	v3, fa5
     77a: ff86a787     	flw	fa5, -0x8(a3)
     77e: b207d1d7     	vfmacc.vf	v3, fa5, v0
     782: ffc6a787     	flw	fa5, -0x4(a3)
     786: b217d1d7     	vfmacc.vf	v3, fa5, v1
     78a: 0006a787     	flw	fa5, 0x0(a3)
     78e: b227d1d7     	vfmacc.vf	v3, fa5, v2
     792: 020561a7     	vse32.v	v3, (a0)
     796: 7ff68693     	addi	a3, a3, 0x7ff
     79a: 10168693     	addi	a3, a3, 0x101
     79e: 0411         	addi	s0, s0, 0x4
     7a0: 40050513     	addi	a0, a0, 0x400
     7a4: 00e41063     	bne	s0, a4, 0x7a4 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_sl+0x7a4>
     7a8: a001         	j	0x7a8 <dse_is_nchw_conv2_2_preserved_channel_u3_m1_sl+0x7a8>
     7aa: 70f2         	ld	ra, 0x138(sp)
     7ac: 7452         	ld	s0, 0x130(sp)
     7ae: 74b2         	ld	s1, 0x128(sp)
     7b0: 7912         	ld	s2, 0x120(sp)
     7b2: 69f2         	ld	s3, 0x118(sp)
     7b4: 6a52         	ld	s4, 0x110(sp)
     7b6: 6ab2         	ld	s5, 0x108(sp)
     7b8: 6b12         	ld	s6, 0x100(sp)
     7ba: 7bee         	ld	s7, 0xf8(sp)
     7bc: 7c4e         	ld	s8, 0xf0(sp)
     7be: 7cae         	ld	s9, 0xe8(sp)
     7c0: 7d0e         	ld	s10, 0xe0(sp)
     7c2: 6dee         	ld	s11, 0xd8(sp)
     7c4: 6131         	addi	sp, sp, 0x140
     7c6: 8082         	ret
