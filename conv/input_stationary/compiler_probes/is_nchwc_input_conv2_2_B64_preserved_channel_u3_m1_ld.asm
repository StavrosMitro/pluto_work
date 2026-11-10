
/home/stavros/pluto_work/conv/input_stationary/compiler_probes/is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_ld.o:	file format elf64-littleriscv

Disassembly of section .text:

0000000000000000 <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_ld>:
       0: 710d         	addi	sp, sp, -0x160
       2: ee86         	sd	ra, 0x158(sp)
       4: eaa2         	sd	s0, 0x150(sp)
       6: e6a6         	sd	s1, 0x148(sp)
       8: e2ca         	sd	s2, 0x140(sp)
       a: fe4e         	sd	s3, 0x138(sp)
       c: fa52         	sd	s4, 0x130(sp)
       e: f656         	sd	s5, 0x128(sp)
      10: f25a         	sd	s6, 0x120(sp)
      12: ee5e         	sd	s7, 0x118(sp)
      14: ea62         	sd	s8, 0x110(sp)
      16: e666         	sd	s9, 0x108(sp)
      18: e26a         	sd	s10, 0x100(sp)
      1a: fdee         	sd	s11, 0xf8(sp)
      1c: e982         	sd	zero, 0xd0(sp)
      1e: 00000437     	lui	s0, 0x0
      22: 00040413     	mv	s0, s0
      26: 6811         	lui	a6, 0x4
      28: 65a1         	lui	a1, 0x8
      2a: 653d         	lui	a0, 0xf
      2c: 00000e37     	lui	t3, 0x0
      30: 000e0e13     	mv	t3, t3
      34: 6605         	lui	a2, 0x1
      36: 6689         	lui	a3, 0x2
      38: aaaab7b7     	lui	a5, 0xaaaab
      3c: 44a5         	li	s1, 0x9
      3e: 30000713     	li	a4, 0x300
      42: 10000c13     	li	s8, 0x100
      46: 9822         	add	a6, a6, s0
      48: f9c2         	sd	a6, 0xf0(sp)
      4a: e5a2         	sd	s0, 0xc8(sp)
      4c: 95a2         	add	a1, a1, s0
      4e: e1ae         	sd	a1, 0xc0(sp)
      50: 10050f9b     	addiw	t6, a0, 0x100
      54: 9672         	add	a2, a2, t3
      56: e832         	sd	a2, 0x10(sp)
      58: 96f2         	add	a3, a3, t3
      5a: e436         	sd	a3, 0x8(sp)
      5c: aab78513     	addi	a0, a5, -0x555
      60: 04a6         	slli	s1, s1, 0x9
      62: f0a6         	sd	s1, 0x60(sp)
      64: 1502         	slli	a0, a0, 0x20
      66: e0aa         	sd	a0, 0x40(sp)
      68: ec7e         	sd	t6, 0x18(sp)
      6a: a001         	j	0x6a <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_ld+0x6a>
      6c: 654e         	ld	a0, 0xd0(sp)
      6e: 0505         	addi	a0, a0, 0x1
      70: 65ae         	ld	a1, 0xc8(sp)
      72: 6631         	lui	a2, 0xc
      74: 95b2         	add	a1, a1, a2
      76: e5ae         	sd	a1, 0xc8(sp)
      78: 75ce         	ld	a1, 0xf0(sp)
      7a: 95b2         	add	a1, a1, a2
      7c: f9ae         	sd	a1, 0xf0(sp)
      7e: 658e         	ld	a1, 0xc0(sp)
      80: 95b2         	add	a1, a1, a2
      82: e1ae         	sd	a1, 0xc0(sp)
      84: e9aa         	sd	a0, 0xd0(sp)
      86: 458d         	li	a1, 0x3
      88: 00b50063     	beq	a0, a1, 0x88 <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_ld+0x88>
      8c: 4501         	li	a0, 0x0
      8e: 6922         	ld	s2, 0x8(sp)
      90: 68c2         	ld	a7, 0x10(sp)
      92: 8872         	mv	a6, t3
      94: a001         	j	0x94 <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_ld+0x94>
      96: 7602         	ld	a2, 0x20(sp)
      98: 00360513     	addi	a0, a2, 0x3
      9c: 658d         	lui	a1, 0x3
      9e: 7822         	ld	a6, 0x28(sp)
      a0: 982e         	add	a6, a6, a1
      a2: 78c2         	ld	a7, 0x30(sp)
      a4: 98ae         	add	a7, a7, a1
      a6: 7962         	ld	s2, 0x38(sp)
      a8: 992e         	add	s2, s2, a1
      aa: 45ad         	li	a1, 0xb
      ac: 00b67063     	bgeu	a2, a1, 0xac <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_ld+0xac>
      b0: 4e01         	li	t3, 0x0
      b2: 85aa         	mv	a1, a0
      b4: 654e         	ld	a0, 0xd0(sp)
      b6: f02e         	sd	a1, 0x20(sp)
      b8: 952e         	add	a0, a0, a1
      ba: 00150593     	addi	a1, a0, 0x1
      be: ecae         	sd	a1, 0x58(sp)
      c0: 00250593     	addi	a1, a0, 0x2
      c4: e8ae         	sd	a1, 0x50(sp)
      c6: 7586         	ld	a1, 0x60(sp)
      c8: 02b50533     	mul	a0, a0, a1
      cc: 000005b7     	lui	a1, 0x0
      d0: 00058593     	mv	a1, a1
      d4: 952e         	add	a0, a0, a1
      d6: e4aa         	sd	a0, 0x48(sp)
      d8: fc4a         	sd	s2, 0x38(sp)
      da: f846         	sd	a7, 0x30(sp)
      dc: f442         	sd	a6, 0x28(sp)
      de: a001         	j	0xde <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_ld+0xde>
      e0: 10080813     	addi	a6, a6, 0x100
      e4: 10088893     	addi	a7, a7, 0x100
      e8: 10090913     	addi	s2, s2, 0x100
      ec: 4541         	li	a0, 0x10
      ee: 00ae0063     	beq	t3, a0, 0xee <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_ld+0xee>
      f2: 4a01         	li	s4, 0x0
      f4: 8572         	mv	a0, t3
      f6: 0e05         	addi	t3, t3, 0x1
      f8: f8aa         	sd	a0, 0x70(sp)
      fa: 0509         	addi	a0, a0, 0x2
      fc: f4aa         	sd	a0, 0x68(sp)
      fe: f172         	sd	t3, 0xa0(sp)
     100: a001         	j	0x100 <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_ld+0x100>
     102: 758e         	ld	a1, 0xe0(sp)
     104: 00159513     	slli	a0, a1, 0x1
     108: 952e         	add	a0, a0, a1
     10a: 7a2e         	ld	s4, 0xe8(sp)
     10c: 01450a3b     	addw	s4, a0, s4
     110: 03e00513     	li	a0, 0x3e
     114: 7e0a         	ld	t3, 0xa0(sp)
     116: 00aa5063     	bge	s4, a0, 0x116 <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_ld+0x116>
     11a: 4a81         	li	s5, 0x0
     11c: 03d00513     	li	a0, 0x3d
     120: 41450b3b     	subw	s6, a0, s4
     124: 7546         	ld	a0, 0x70(sp)
     126: 00851393     	slli	t2, a0, 0x8
     12a: 002a1b93     	slli	s7, s4, 0x2
     12e: 008e1313     	slli	t1, t3, 0x8
     132: 7526         	ld	a0, 0x68(sp)
     134: 00851793     	slli	a5, a0, 0x8
     138: 7506         	ld	a0, 0x60(sp)
     13a: 6666         	ld	a2, 0x58(sp)
     13c: 02a606b3     	mul	a3, a2, a0
     140: 6646         	ld	a2, 0x50(sp)
     142: 02a60433     	mul	s0, a2, a0
     146: 001a099b     	addiw	s3, s4, 0x1
     14a: 002a0d1b     	addiw	s10, s4, 0x2
     14e: 654e         	ld	a0, 0xd0(sp)
     150: 00aa6533     	or	a0, s4, a0
     154: edaa         	sd	a0, 0xd8(sp)
     156: f5d2         	sd	s4, 0xe8(sp)
     158: 008a1493     	slli	s1, s4, 0x8
     15c: 1b02         	slli	s6, s6, 0x20
     15e: 6526         	ld	a0, 0x48(sp)
     160: 007500b3     	add	ra, a0, t2
     164: 006502b3     	add	t0, a0, t1
     168: 85be         	mv	a1, a5
     16a: 00f50fb3     	add	t6, a0, a5
     16e: 00000537     	lui	a0, 0x0
     172: 00050513     	mv	a0, a0
     176: 00d507b3     	add	a5, a0, a3
     17a: 942a         	add	s0, s0, a0
     17c: 00299613     	slli	a2, s3, 0x2
     180: 002d1693     	slli	a3, s10, 0x2
     184: 6cae         	ld	s9, 0xc8(sp)
     186: 009c8e33     	add	t3, s9, s1
     18a: 7ece         	ld	t4, 0xf0(sp)
     18c: 9ea6         	add	t4, t4, s1
     18e: 6d8e         	ld	s11, 0xc0(sp)
     190: 94ee         	add	s1, s1, s11
     192: 09a2         	slli	s3, s3, 0x8
     194: 0d22         	slli	s10, s10, 0x8
     196: 6506         	ld	a0, 0x40(sp)
     198: 02ab3533     	mulhu	a0, s6, a0
     19c: 00778b33     	add	s6, a5, t2
     1a0: 8a1e         	mv	s4, t2
     1a2: 00678f33     	add	t5, a5, t1
     1a6: 00b783b3     	add	t2, a5, a1
     1aa: 9a22         	add	s4, s4, s0
     1ac: 9322         	add	t1, t1, s0
     1ae: 95a2         	add	a1, a1, s0
     1b0: 017087b3     	add	a5, ra, s7
     1b4: 9105         	srli	a0, a0, 0x21
     1b6: 2505         	addiw	a0, a0, 0x1
     1b8: 0d057557     	vsetvli	a0, a0, e32, m1, ta, ma
     1bc: f1aa         	sd	a0, 0xe0(sp)
     1be: 4431         	li	s0, 0xc
     1c0: 0a87e087     	vlse32.v	v1, (a5), s0
     1c4: 01728533     	add	a0, t0, s7
     1c8: 0a856107     	vlse32.v	v2, (a0), s0
     1cc: 017f8533     	add	a0, t6, s7
     1d0: 0a856187     	vlse32.v	v3, (a0), s0
     1d4: 017b0533     	add	a0, s6, s7
     1d8: 0a856207     	vlse32.v	v4, (a0), s0
     1dc: 017f0533     	add	a0, t5, s7
     1e0: 0a856287     	vlse32.v	v5, (a0), s0
     1e4: 01738533     	add	a0, t2, s7
     1e8: 0a856307     	vlse32.v	v6, (a0), s0
     1ec: 017a0533     	add	a0, s4, s7
     1f0: 0a856387     	vlse32.v	v7, (a0), s0
     1f4: 01730533     	add	a0, t1, s7
     1f8: 0a856407     	vlse32.v	v8, (a0), s0
     1fc: 00c08533     	add	a0, ra, a2
     200: 9bae         	add	s7, s7, a1
     202: 0a8be487     	vlse32.v	v9, (s7), s0
     206: 00c287b3     	add	a5, t0, a2
     20a: 0a856507     	vlse32.v	v10, (a0), s0
     20e: 00cf8533     	add	a0, t6, a2
     212: 0a87e587     	vlse32.v	v11, (a5), s0
     216: ed06         	sd	ra, 0x98(sp)
     218: 90b6         	add	ra, ra, a3
     21a: 0a856607     	vlse32.v	v12, (a0), s0
     21e: 00cb0533     	add	a0, s6, a2
     222: 0a856687     	vlse32.v	v13, (a0), s0
     226: 00cf0533     	add	a0, t5, a2
     22a: 0a856707     	vlse32.v	v14, (a0), s0
     22e: 00c38533     	add	a0, t2, a2
     232: 0a856787     	vlse32.v	v15, (a0), s0
     236: 00ca0533     	add	a0, s4, a2
     23a: 0a856807     	vlse32.v	v16, (a0), s0
     23e: 00c30533     	add	a0, t1, a2
     242: 0a856887     	vlse32.v	v17, (a0), s0
     246: e916         	sd	t0, 0x90(sp)
     248: 00d287b3     	add	a5, t0, a3
     24c: 962e         	add	a2, a2, a1
     24e: 0a866907     	vlse32.v	v18, (a2), s0
     252: e57e         	sd	t6, 0x88(sp)
     254: 00df8633     	add	a2, t6, a3
     258: 855a         	mv	a0, s6
     25a: 0a80e987     	vlse32.v	v19, (ra), s0
     25e: 013c82b3     	add	t0, s9, s3
     262: 0a87ea07     	vlse32.v	v20, (a5), s0
     266: 77ce         	ld	a5, 0xf0(sp)
     268: 01378b33     	add	s6, a5, s3
     26c: 013d8bb3     	add	s7, s11, s3
     270: 0a866a87     	vlse32.v	v21, (a2), s0
     274: f52a         	sd	a0, 0xa8(sp)
     276: 9536         	add	a0, a0, a3
     278: 0a856b07     	vlse32.v	v22, (a0), s0
     27c: e17a         	sd	t5, 0x80(sp)
     27e: 00df0533     	add	a0, t5, a3
     282: 0a856b87     	vlse32.v	v23, (a0), s0
     286: fc9e         	sd	t2, 0x78(sp)
     288: 00d38533     	add	a0, t2, a3
     28c: 0a856c07     	vlse32.v	v24, (a0), s0
     290: 8f52         	mv	t5, s4
     292: 00da0533     	add	a0, s4, a3
     296: 0a856c87     	vlse32.v	v25, (a0), s0
     29a: fd1a         	sd	t1, 0xb8(sp)
     29c: 00d30533     	add	a0, t1, a3
     2a0: f92e         	sd	a1, 0xb0(sp)
     2a2: 96ae         	add	a3, a3, a1
     2a4: 0a856d07     	vlse32.v	v26, (a0), s0
     2a8: 0a86ed87     	vlse32.v	v27, (a3), s0
     2ac: 01ac83b3     	add	t2, s9, s10
     2b0: 01a78cb3     	add	s9, a5, s10
     2b4: 01ad8fb3     	add	t6, s11, s10
     2b8: 436e         	lw	t1, 0xd8(sp)
     2ba: a001         	j	0x2ba <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_ld+0x2ba>
     2bc: 856e         	mv	a0, s11
     2be: 8686         	mv	a3, ra
     2c0: 87ea         	mv	a5, s10
     2c2: 0006a707     	flw	fa4, 0x0(a3)
     2c6: 00052687     	flw	fa3, 0x0(a0)
     2ca: 0007a787     	flw	fa5, 0x0(a5)
     2ce: 015e0633     	add	a2, t3, s5
     2d2: 015e8533     	add	a0, t4, s5
     2d6: 015487b3     	add	a5, s1, s5
     2da: 0ae66007     	vlse32.v	v0, (a2), a4
     2de: 92009057     	vfmul.vv	v0, v0, v1
     2e2: 42075fd7     	vfmv.s.f	v31, fa4
     2e6: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     2ea: 43f01757     	vfmv.f.s	fa4, v31
     2ee: 0ae56007     	vlse32.v	v0, (a0), a4
     2f2: 92011057     	vfmul.vv	v0, v0, v2
     2f6: 42075fd7     	vfmv.s.f	v31, fa4
     2fa: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     2fe: 43f01757     	vfmv.f.s	fa4, v31
     302: 0ae7e007     	vlse32.v	v0, (a5), a4
     306: 92019057     	vfmul.vv	v0, v0, v3
     30a: 42075fd7     	vfmv.s.f	v31, fa4
     30e: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     312: 43f01757     	vfmv.f.s	fa4, v31
     316: 0ae66007     	vlse32.v	v0, (a2), a4
     31a: 92021057     	vfmul.vv	v0, v0, v4
     31e: 4206dfd7     	vfmv.s.f	v31, fa3
     322: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     326: 43f016d7     	vfmv.f.s	fa3, v31
     32a: 0ae56007     	vlse32.v	v0, (a0), a4
     32e: 92029057     	vfmul.vv	v0, v0, v5
     332: 4206dfd7     	vfmv.s.f	v31, fa3
     336: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     33a: 43f016d7     	vfmv.f.s	fa3, v31
     33e: 0ae7e007     	vlse32.v	v0, (a5), a4
     342: 92031057     	vfmul.vv	v0, v0, v6
     346: 4206dfd7     	vfmv.s.f	v31, fa3
     34a: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     34e: 43f016d7     	vfmv.f.s	fa3, v31
     352: 0ae66007     	vlse32.v	v0, (a2), a4
     356: 015289b3     	add	s3, t0, s5
     35a: 92039057     	vfmul.vv	v0, v0, v7
     35e: 4207dfd7     	vfmv.s.f	v31, fa5
     362: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     366: 43f017d7     	vfmv.f.s	fa5, v31
     36a: 0ae56007     	vlse32.v	v0, (a0), a4
     36e: 015b06b3     	add	a3, s6, s5
     372: 92041057     	vfmul.vv	v0, v0, v8
     376: 4207dfd7     	vfmv.s.f	v31, fa5
     37a: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     37e: 43f017d7     	vfmv.f.s	fa5, v31
     382: 0ae7e007     	vlse32.v	v0, (a5), a4
     386: 015b87b3     	add	a5, s7, s5
     38a: 92049057     	vfmul.vv	v0, v0, v9
     38e: 4207dfd7     	vfmv.s.f	v31, fa5
     392: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     396: 43f017d7     	vfmv.f.s	fa5, v31
     39a: 0ae9e007     	vlse32.v	v0, (s3), a4
     39e: 92051057     	vfmul.vv	v0, v0, v10
     3a2: 42075fd7     	vfmv.s.f	v31, fa4
     3a6: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     3aa: 43f01757     	vfmv.f.s	fa4, v31
     3ae: 0ae6e007     	vlse32.v	v0, (a3), a4
     3b2: 92059057     	vfmul.vv	v0, v0, v11
     3b6: 42075fd7     	vfmv.s.f	v31, fa4
     3ba: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     3be: 43f01757     	vfmv.f.s	fa4, v31
     3c2: 0ae7e007     	vlse32.v	v0, (a5), a4
     3c6: 92061057     	vfmul.vv	v0, v0, v12
     3ca: 42075fd7     	vfmv.s.f	v31, fa4
     3ce: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     3d2: 43f01757     	vfmv.f.s	fa4, v31
     3d6: 0ae9e007     	vlse32.v	v0, (s3), a4
     3da: 92069057     	vfmul.vv	v0, v0, v13
     3de: 4206dfd7     	vfmv.s.f	v31, fa3
     3e2: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     3e6: 43f016d7     	vfmv.f.s	fa3, v31
     3ea: 0ae6e007     	vlse32.v	v0, (a3), a4
     3ee: 92071057     	vfmul.vv	v0, v0, v14
     3f2: 4206dfd7     	vfmv.s.f	v31, fa3
     3f6: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     3fa: 43f016d7     	vfmv.f.s	fa3, v31
     3fe: 0ae7e007     	vlse32.v	v0, (a5), a4
     402: 92079057     	vfmul.vv	v0, v0, v15
     406: 4206dfd7     	vfmv.s.f	v31, fa3
     40a: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     40e: 43f016d7     	vfmv.f.s	fa3, v31
     412: 0ae9e007     	vlse32.v	v0, (s3), a4
     416: 01538533     	add	a0, t2, s5
     41a: 92081057     	vfmul.vv	v0, v0, v16
     41e: 4207dfd7     	vfmv.s.f	v31, fa5
     422: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     426: 43f017d7     	vfmv.f.s	fa5, v31
     42a: 0ae6e007     	vlse32.v	v0, (a3), a4
     42e: 015c8633     	add	a2, s9, s5
     432: 92089057     	vfmul.vv	v0, v0, v17
     436: 4207dfd7     	vfmv.s.f	v31, fa5
     43a: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     43e: 43f017d7     	vfmv.f.s	fa5, v31
     442: 0ae7e007     	vlse32.v	v0, (a5), a4
     446: 015f86b3     	add	a3, t6, s5
     44a: 92091057     	vfmul.vv	v0, v0, v18
     44e: 4207dfd7     	vfmv.s.f	v31, fa5
     452: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     456: 43f017d7     	vfmv.f.s	fa5, v31
     45a: 0ae56007     	vlse32.v	v0, (a0), a4
     45e: 92099057     	vfmul.vv	v0, v0, v19
     462: 42075fd7     	vfmv.s.f	v31, fa4
     466: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     46a: 43f01757     	vfmv.f.s	fa4, v31
     46e: 0ae66007     	vlse32.v	v0, (a2), a4
     472: 920a1057     	vfmul.vv	v0, v0, v20
     476: 42075fd7     	vfmv.s.f	v31, fa4
     47a: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     47e: 43f01757     	vfmv.f.s	fa4, v31
     482: 0ae6e007     	vlse32.v	v0, (a3), a4
     486: 920a9057     	vfmul.vv	v0, v0, v21
     48a: 42075fd7     	vfmv.s.f	v31, fa4
     48e: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     492: 43f01757     	vfmv.f.s	fa4, v31
     496: 0ae56007     	vlse32.v	v0, (a0), a4
     49a: 920b1057     	vfmul.vv	v0, v0, v22
     49e: 4206dfd7     	vfmv.s.f	v31, fa3
     4a2: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     4a6: 43f016d7     	vfmv.f.s	fa3, v31
     4aa: 0ae66007     	vlse32.v	v0, (a2), a4
     4ae: 920b9057     	vfmul.vv	v0, v0, v23
     4b2: 4206dfd7     	vfmv.s.f	v31, fa3
     4b6: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     4ba: 43f016d7     	vfmv.f.s	fa3, v31
     4be: 0ae6e007     	vlse32.v	v0, (a3), a4
     4c2: 920c1057     	vfmul.vv	v0, v0, v24
     4c6: 4206dfd7     	vfmv.s.f	v31, fa3
     4ca: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     4ce: 43f016d7     	vfmv.f.s	fa3, v31
     4d2: 0ae56007     	vlse32.v	v0, (a0), a4
     4d6: 920c9057     	vfmul.vv	v0, v0, v25
     4da: 4207dfd7     	vfmv.s.f	v31, fa5
     4de: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     4e2: 43f017d7     	vfmv.f.s	fa5, v31
     4e6: 0ae66007     	vlse32.v	v0, (a2), a4
     4ea: 920d1057     	vfmul.vv	v0, v0, v26
     4ee: 4207dfd7     	vfmv.s.f	v31, fa5
     4f2: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     4f6: 43f017d7     	vfmv.f.s	fa5, v31
     4fa: 0ae6e007     	vlse32.v	v0, (a3), a4
     4fe: 920d9057     	vfmul.vv	v0, v0, v27
     502: 4207dfd7     	vfmv.s.f	v31, fa5
     506: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     50a: 43f017d7     	vfmv.f.s	fa5, v31
     50e: 00e0a027     	fsw	fa4, 0x0(ra)
     512: 00dda027     	fsw	fa3, 0x0(s11)
     516: 0a91         	addi	s5, s5, 0x4
     518: 00fd2027     	fsw	fa5, 0x0(s10)
     51c: 018a8063     	beq	s5, s8, 0x51c <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_ld+0x51c>
     520: 015800b3     	add	ra, a6, s5
     524: 01588db3     	add	s11, a7, s5
     528: 01590d33     	add	s10, s2, s5
     52c: 00031063     	bnez	t1, 0x52c <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_ld+0x52c>
     530: 00000537     	lui	a0, 0x0
     534: 00050513     	mv	a0, a0
     538: 9556         	add	a0, a0, s5
     53a: 86aa         	mv	a3, a0
     53c: 87aa         	mv	a5, a0
     53e: a001         	j	0x53e <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_ld+0x53e>
     540: 03f00513     	li	a0, 0x3f
     544: 04000a93     	li	s5, 0x40
     548: 6b6a         	ld	s6, 0x98(sp)
     54a: 6bca         	ld	s7, 0x90(sp)
     54c: 6d2a         	ld	s10, 0x88(sp)
     54e: 6c8a         	ld	s9, 0x80(sp)
     550: 7de6         	ld	s11, 0x78(sp)
     552: 01457063     	bgeu	a0, s4, 0x552 <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_ld+0x552>
     556: a001         	j	0x556 <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_ld+0x556>
     558: 006a0a3b     	addw	s4, s4, t1
     55c: 015a5063     	bge	s4, s5, 0x55c <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_ld+0x55c>
     560: 4501         	li	a0, 0x0
     562: 414a85bb     	subw	a1, s5, s4
     566: 002a1613     	slli	a2, s4, 0x2
     56a: 66ce         	ld	a3, 0xd0(sp)
     56c: 00da69b3     	or	s3, s4, a3
     570: 008a1393     	slli	t2, s4, 0x8
     574: 0d05f357     	vsetvli	t1, a1, e32, m1, ta, ma
     578: 00cb05b3     	add	a1, s6, a2
     57c: 0205e087     	vle32.v	v1, (a1)
     580: 00cb85b3     	add	a1, s7, a2
     584: 0205e107     	vle32.v	v2, (a1)
     588: 00cd05b3     	add	a1, s10, a2
     58c: 0205e187     	vle32.v	v3, (a1)
     590: 75aa         	ld	a1, 0xa8(sp)
     592: 95b2         	add	a1, a1, a2
     594: 0205e207     	vle32.v	v4, (a1)
     598: 00cc85b3     	add	a1, s9, a2
     59c: 0205e287     	vle32.v	v5, (a1)
     5a0: 00cd85b3     	add	a1, s11, a2
     5a4: 0205e307     	vle32.v	v6, (a1)
     5a8: 00cf05b3     	add	a1, t5, a2
     5ac: 0205e387     	vle32.v	v7, (a1)
     5b0: 75ea         	ld	a1, 0xb8(sp)
     5b2: 95b2         	add	a1, a1, a2
     5b4: 76ca         	ld	a3, 0xb0(sp)
     5b6: 9636         	add	a2, a2, a3
     5b8: 0205e407     	vle32.v	v8, (a1)
     5bc: 02066487     	vle32.v	v9, (a2)
     5c0: 6fae         	ld	t6, 0xc8(sp)
     5c2: 9f9e         	add	t6, t6, t2
     5c4: 72ce         	ld	t0, 0xf0(sp)
     5c6: 929e         	add	t0, t0, t2
     5c8: 658e         	ld	a1, 0xc0(sp)
     5ca: 93ae         	add	t2, t2, a1
     5cc: 2981         	sext.w	s3, s3
     5ce: a001         	j	0x5ce <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_ld+0x5ce>
     5d0: 84a2         	mv	s1, s0
     5d2: 87ae         	mv	a5, a1
     5d4: 8636         	mv	a2, a3
     5d6: 0007a787     	flw	fa5, 0x0(a5)
     5da: 0004a707     	flw	fa4, 0x0(s1)
     5de: 00062687     	flw	fa3, 0x0(a2)
     5e2: 00af8633     	add	a2, t6, a0
     5e6: 00a287b3     	add	a5, t0, a0
     5ea: 00a384b3     	add	s1, t2, a0
     5ee: 0b866007     	vlse32.v	v0, (a2), s8
     5f2: 92009057     	vfmul.vv	v0, v0, v1
     5f6: 4207dfd7     	vfmv.s.f	v31, fa5
     5fa: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     5fe: 43f017d7     	vfmv.f.s	fa5, v31
     602: 0b87e007     	vlse32.v	v0, (a5), s8
     606: 92011057     	vfmul.vv	v0, v0, v2
     60a: 4207dfd7     	vfmv.s.f	v31, fa5
     60e: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     612: 43f017d7     	vfmv.f.s	fa5, v31
     616: 0b84e007     	vlse32.v	v0, (s1), s8
     61a: 92019057     	vfmul.vv	v0, v0, v3
     61e: 4207dfd7     	vfmv.s.f	v31, fa5
     622: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     626: 43f017d7     	vfmv.f.s	fa5, v31
     62a: 0b866007     	vlse32.v	v0, (a2), s8
     62e: 92021057     	vfmul.vv	v0, v0, v4
     632: 42075fd7     	vfmv.s.f	v31, fa4
     636: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     63a: 43f01757     	vfmv.f.s	fa4, v31
     63e: 0b87e007     	vlse32.v	v0, (a5), s8
     642: 92029057     	vfmul.vv	v0, v0, v5
     646: 42075fd7     	vfmv.s.f	v31, fa4
     64a: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     64e: 43f01757     	vfmv.f.s	fa4, v31
     652: 0b84e007     	vlse32.v	v0, (s1), s8
     656: 92031057     	vfmul.vv	v0, v0, v6
     65a: 42075fd7     	vfmv.s.f	v31, fa4
     65e: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     662: 43f01757     	vfmv.f.s	fa4, v31
     666: 0b866007     	vlse32.v	v0, (a2), s8
     66a: 92039057     	vfmul.vv	v0, v0, v7
     66e: 4206dfd7     	vfmv.s.f	v31, fa3
     672: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     676: 43f016d7     	vfmv.f.s	fa3, v31
     67a: 0b87e007     	vlse32.v	v0, (a5), s8
     67e: 92041057     	vfmul.vv	v0, v0, v8
     682: 4206dfd7     	vfmv.s.f	v31, fa3
     686: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     68a: 43f016d7     	vfmv.f.s	fa3, v31
     68e: 0b84e007     	vlse32.v	v0, (s1), s8
     692: 92049057     	vfmul.vv	v0, v0, v9
     696: 4206dfd7     	vfmv.s.f	v31, fa3
     69a: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     69e: 43f016d7     	vfmv.f.s	fa3, v31
     6a2: 00f5a027     	fsw	fa5, 0x0(a1)
     6a6: 00e42027     	fsw	fa4, 0x0(s0)
     6aa: 0511         	addi	a0, a0, 0x4
     6ac: 00d6a027     	fsw	fa3, 0x0(a3)
     6b0: 01850063     	beq	a0, s8, 0x6b0 <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_ld+0x6b0>
     6b4: 00a805b3     	add	a1, a6, a0
     6b8: 00a88433     	add	s0, a7, a0
     6bc: 00a906b3     	add	a3, s2, a0
     6c0: 00099063     	bnez	s3, 0x6c0 <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_ld+0x6c0>
     6c4: 000004b7     	lui	s1, 0x0
     6c8: 00048493     	mv	s1, s1
     6cc: 94aa         	add	s1, s1, a0
     6ce: 87a6         	mv	a5, s1
     6d0: 8626         	mv	a2, s1
     6d2: a001         	j	0x6d2 <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_ld+0x6d2>
     6d4: 4801         	li	a6, 0x0
     6d6: 633d         	lui	t1, 0xf
     6d8: 00000e37     	lui	t3, 0x0
     6dc: 000e0e13     	mv	t3, t3
     6e0: 9372         	add	t1, t1, t3
     6e2: 63ce         	ld	t2, 0xd0(sp)
     6e4: 03bd         	addi	t2, t2, 0xf
     6e6: 6fe2         	ld	t6, 0x18(sp)
     6e8: a001         	j	0x6e8 <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_ld+0x6e8>
     6ea: 10030313     	addi	t1, t1, 0x100
     6ee: 4541         	li	a0, 0x10
     6f0: 00a80063     	beq	a6, a0, 0x6f0 <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_ld+0x6f0>
     6f4: 4401         	li	s0, 0x0
     6f6: 00881893     	slli	a7, a6, 0x8
     6fa: 00280293     	addi	t0, a6, 0x2
     6fe: 0805         	addi	a6, a6, 0x1
     700: 01f884b3     	add	s1, a7, t6
     704: 94f2         	add	s1, s1, t3
     706: 02a2         	slli	t0, t0, 0x8
     708: a001         	j	0x708 <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_ld+0x708>
     70a: 01d4043b     	addw	s0, s0, t4
     70e: 01545063     	bge	s0, s5, 0x70e <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_ld+0x70e>
     712: 408a853b     	subw	a0, s5, s0
     716: 00939593     	slli	a1, t2, 0x9
     71a: 00c39613     	slli	a2, t2, 0xc
     71e: 00241693     	slli	a3, s0, 0x2
     722: 0d057ed7     	vsetvli	t4, a0, e32, m1, ta, ma
     726: 95b2         	add	a1, a1, a2
     728: 00d88533     	add	a0, a7, a3
     72c: 00000637     	lui	a2, 0x0
     730: 00060613     	mv	a2, a2
     734: 95b2         	add	a1, a1, a2
     736: 952e         	add	a0, a0, a1
     738: 02056087     	vle32.v	v1, (a0)
     73c: 00881513     	slli	a0, a6, 0x8
     740: 9536         	add	a0, a0, a3
     742: 9696         	add	a3, a3, t0
     744: 952e         	add	a0, a0, a1
     746: 02056107     	vle32.v	v2, (a0)
     74a: 95b6         	add	a1, a1, a3
     74c: 0205e187     	vle32.v	v3, (a1)
     750: 654e         	ld	a0, 0xd0(sp)
     752: 8d41         	or	a0, a0, s0
     754: 0005059b     	sext.w	a1, a0
     758: 00841513     	slli	a0, s0, 0x8
     75c: c181         	beqz	a1, 0x75c <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_ld+0x75c>
     75e: 662e         	ld	a2, 0xc8(sp)
     760: 962a         	add	a2, a2, a0
     762: 75ce         	ld	a1, 0xf0(sp)
     764: 95aa         	add	a1, a1, a0
     766: 668e         	ld	a3, 0xc0(sp)
     768: 9536         	add	a0, a0, a3
     76a: 869a         	mv	a3, t1
     76c: 0006a787     	flw	fa5, 0x0(a3)
     770: 0b866007     	vlse32.v	v0, (a2), s8
     774: 92009057     	vfmul.vv	v0, v0, v1
     778: 0611         	addi	a2, a2, 0x4
     77a: 4207dfd7     	vfmv.s.f	v31, fa5
     77e: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     782: 43f017d7     	vfmv.f.s	fa5, v31
     786: 0b85e007     	vlse32.v	v0, (a1), s8
     78a: 92011057     	vfmul.vv	v0, v0, v2
     78e: 4207dfd7     	vfmv.s.f	v31, fa5
     792: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     796: 43f017d7     	vfmv.f.s	fa5, v31
     79a: 0b856007     	vlse32.v	v0, (a0), s8
     79e: 92019057     	vfmul.vv	v0, v0, v3
     7a2: 4207dfd7     	vfmv.s.f	v31, fa5
     7a6: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     7aa: 43f017d7     	vfmv.f.s	fa5, v31
     7ae: 00f6a027     	fsw	fa5, 0x0(a3)
     7b2: 0691         	addi	a3, a3, 0x4
     7b4: 0591         	addi	a1, a1, 0x4
     7b6: 0511         	addi	a0, a0, 0x4
     7b8: 00969063     	bne	a3, s1, 0x7b8 <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_ld+0x7b8>
     7bc: a001         	j	0x7bc <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_ld+0x7bc>
     7be: 662e         	ld	a2, 0xc8(sp)
     7c0: 962a         	add	a2, a2, a0
     7c2: 76ce         	ld	a3, 0xf0(sp)
     7c4: 96aa         	add	a3, a3, a0
     7c6: 678e         	ld	a5, 0xc0(sp)
     7c8: 97aa         	add	a5, a5, a0
     7ca: 000005b7     	lui	a1, 0x0
     7ce: 00058593     	mv	a1, a1
     7d2: 851a         	mv	a0, t1
     7d4: 0005a787     	flw	fa5, 0x0(a1)
     7d8: 0b866007     	vlse32.v	v0, (a2), s8
     7dc: 92009057     	vfmul.vv	v0, v0, v1
     7e0: 0611         	addi	a2, a2, 0x4
     7e2: 4207dfd7     	vfmv.s.f	v31, fa5
     7e6: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     7ea: 43f017d7     	vfmv.f.s	fa5, v31
     7ee: 0b86e007     	vlse32.v	v0, (a3), s8
     7f2: 92011057     	vfmul.vv	v0, v0, v2
     7f6: 0691         	addi	a3, a3, 0x4
     7f8: 4207dfd7     	vfmv.s.f	v31, fa5
     7fc: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     800: 43f017d7     	vfmv.f.s	fa5, v31
     804: 0b87e007     	vlse32.v	v0, (a5), s8
     808: 92019057     	vfmul.vv	v0, v0, v3
     80c: 0791         	addi	a5, a5, 0x4
     80e: 4207dfd7     	vfmv.s.f	v31, fa5
     812: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     816: 43f017d7     	vfmv.f.s	fa5, v31
     81a: 00f52027     	fsw	fa5, 0x0(a0)
     81e: 0511         	addi	a0, a0, 0x4
     820: 0591         	addi	a1, a1, 0x4
     822: 00951063     	bne	a0, s1, 0x822 <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_ld+0x822>
     826: a001         	j	0x826 <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_ld+0x826>
     828: 60f6         	ld	ra, 0x158(sp)
     82a: 6456         	ld	s0, 0x150(sp)
     82c: 64b6         	ld	s1, 0x148(sp)
     82e: 6916         	ld	s2, 0x140(sp)
     830: 79f2         	ld	s3, 0x138(sp)
     832: 7a52         	ld	s4, 0x130(sp)
     834: 7ab2         	ld	s5, 0x128(sp)
     836: 7b12         	ld	s6, 0x120(sp)
     838: 6bf2         	ld	s7, 0x118(sp)
     83a: 6c52         	ld	s8, 0x110(sp)
     83c: 6cb2         	ld	s9, 0x108(sp)
     83e: 6d12         	ld	s10, 0x100(sp)
     840: 7dee         	ld	s11, 0xf8(sp)
     842: 6135         	addi	sp, sp, 0x160
     844: 8082         	ret
