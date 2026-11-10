
/home/stavros/pluto_work/conv/input_stationary/compiler_probes/is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_db.o:	file format elf64-littleriscv

Disassembly of section .text:

0000000000000000 <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_db>:
       0: 714d         	addi	sp, sp, -0x150
       2: e686         	sd	ra, 0x148(sp)
       4: e2a2         	sd	s0, 0x140(sp)
       6: fe26         	sd	s1, 0x138(sp)
       8: fa4a         	sd	s2, 0x130(sp)
       a: f64e         	sd	s3, 0x128(sp)
       c: f252         	sd	s4, 0x120(sp)
       e: ee56         	sd	s5, 0x118(sp)
      10: ea5a         	sd	s6, 0x110(sp)
      12: e65e         	sd	s7, 0x108(sp)
      14: e262         	sd	s8, 0x100(sp)
      16: fde6         	sd	s9, 0xf8(sp)
      18: f9ea         	sd	s10, 0xf0(sp)
      1a: f5ee         	sd	s11, 0xe8(sp)
      1c: fd02         	sd	zero, 0xb8(sp)
      1e: 00000437     	lui	s0, 0x0
      22: 00040413     	mv	s0, s0
      26: 6811         	lui	a6, 0x4
      28: 65a1         	lui	a1, 0x8
      2a: 653d         	lui	a0, 0xf
      2c: 00000fb7     	lui	t6, 0x0
      30: 000f8f93     	mv	t6, t6
      34: 6605         	lui	a2, 0x1
      36: 6689         	lui	a3, 0x2
      38: aaaab7b7     	lui	a5, 0xaaaab
      3c: 44a5         	li	s1, 0x9
      3e: 30000713     	li	a4, 0x300
      42: 10000c13     	li	s8, 0x100
      46: 9822         	add	a6, a6, s0
      48: edc2         	sd	a6, 0xd8(sp)
      4a: f1a2         	sd	s0, 0xe0(sp)
      4c: 95a2         	add	a1, a1, s0
      4e: f92e         	sd	a1, 0xb0(sp)
      50: 1005091b     	addiw	s2, a0, 0x100
      54: 967e         	add	a2, a2, t6
      56: e432         	sd	a2, 0x8(sp)
      58: 96fe         	add	a3, a3, t6
      5a: e036         	sd	a3, 0x0(sp)
      5c: aab78513     	addi	a0, a5, -0x555
      60: 04a6         	slli	s1, s1, 0x9
      62: eca6         	sd	s1, 0x58(sp)
      64: 1502         	slli	a0, a0, 0x20
      66: fc2a         	sd	a0, 0x38(sp)
      68: e84a         	sd	s2, 0x10(sp)
      6a: a001         	j	0x6a <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_db+0x6a>
      6c: 756a         	ld	a0, 0xb8(sp)
      6e: 0505         	addi	a0, a0, 0x1
      70: 758e         	ld	a1, 0xe0(sp)
      72: 6631         	lui	a2, 0xc
      74: 95b2         	add	a1, a1, a2
      76: f1ae         	sd	a1, 0xe0(sp)
      78: 65ee         	ld	a1, 0xd8(sp)
      7a: 95b2         	add	a1, a1, a2
      7c: edae         	sd	a1, 0xd8(sp)
      7e: 75ca         	ld	a1, 0xb0(sp)
      80: 95b2         	add	a1, a1, a2
      82: f92e         	sd	a1, 0xb0(sp)
      84: fd2a         	sd	a0, 0xb8(sp)
      86: 458d         	li	a1, 0x3
      88: 00b50063     	beq	a0, a1, 0x88 <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_db+0x88>
      8c: 4501         	li	a0, 0x0
      8e: 6902         	ld	s2, 0x0(sp)
      90: 68a2         	ld	a7, 0x8(sp)
      92: 887e         	mv	a6, t6
      94: a001         	j	0x94 <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_db+0x94>
      96: 6662         	ld	a2, 0x18(sp)
      98: 00360513     	addi	a0, a2, 0x3
      9c: 658d         	lui	a1, 0x3
      9e: 7802         	ld	a6, 0x20(sp)
      a0: 982e         	add	a6, a6, a1
      a2: 78a2         	ld	a7, 0x28(sp)
      a4: 98ae         	add	a7, a7, a1
      a6: 7942         	ld	s2, 0x30(sp)
      a8: 992e         	add	s2, s2, a1
      aa: 45ad         	li	a1, 0xb
      ac: 00b67063     	bgeu	a2, a1, 0xac <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_db+0xac>
      b0: 4e81         	li	t4, 0x0
      b2: 85aa         	mv	a1, a0
      b4: 756a         	ld	a0, 0xb8(sp)
      b6: ec2e         	sd	a1, 0x18(sp)
      b8: 952e         	add	a0, a0, a1
      ba: 00150593     	addi	a1, a0, 0x1
      be: e8ae         	sd	a1, 0x50(sp)
      c0: 00250593     	addi	a1, a0, 0x2
      c4: e4ae         	sd	a1, 0x48(sp)
      c6: 65e6         	ld	a1, 0x58(sp)
      c8: 02b50533     	mul	a0, a0, a1
      cc: 000005b7     	lui	a1, 0x0
      d0: 00058593     	mv	a1, a1
      d4: 952e         	add	a0, a0, a1
      d6: e0aa         	sd	a0, 0x40(sp)
      d8: f84a         	sd	s2, 0x30(sp)
      da: f446         	sd	a7, 0x28(sp)
      dc: f042         	sd	a6, 0x20(sp)
      de: a001         	j	0xde <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_db+0xde>
      e0: 10080813     	addi	a6, a6, 0x100
      e4: 10088893     	addi	a7, a7, 0x100
      e8: 10090913     	addi	s2, s2, 0x100
      ec: 4541         	li	a0, 0x10
      ee: 00ae8063     	beq	t4, a0, 0xee <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_db+0xee>
      f2: 4a01         	li	s4, 0x0
      f4: 8576         	mv	a0, t4
      f6: 0e85         	addi	t4, t4, 0x1
      f8: f4aa         	sd	a0, 0x68(sp)
      fa: 0509         	addi	a0, a0, 0x2
      fc: f0aa         	sd	a0, 0x60(sp)
      fe: ed76         	sd	t4, 0x98(sp)
     100: a001         	j	0x100 <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_db+0x100>
     102: 65ae         	ld	a1, 0xc8(sp)
     104: 00159513     	slli	a0, a1, 0x1
     108: 952e         	add	a0, a0, a1
     10a: 6a4e         	ld	s4, 0xd0(sp)
     10c: 01450a3b     	addw	s4, a0, s4
     110: 03e00513     	li	a0, 0x3e
     114: 6eea         	ld	t4, 0x98(sp)
     116: 00aa5063     	bge	s4, a0, 0x116 <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_db+0x116>
     11a: 4a81         	li	s5, 0x0
     11c: 03d00513     	li	a0, 0x3d
     120: 414506bb     	subw	a3, a0, s4
     124: 7e26         	ld	t3, 0x68(sp)
     126: 0e22         	slli	t3, t3, 0x8
     128: 002a1b93     	slli	s7, s4, 0x2
     12c: 0ea2         	slli	t4, t4, 0x8
     12e: 7f06         	ld	t5, 0x60(sp)
     130: 0f22         	slli	t5, t5, 0x8
     132: 6566         	ld	a0, 0x58(sp)
     134: 65c6         	ld	a1, 0x50(sp)
     136: 02a584b3     	mul	s1, a1, a0
     13a: 65a6         	ld	a1, 0x48(sp)
     13c: 02a58633     	mul	a2, a1, a0
     140: 001a031b     	addiw	t1, s4, 0x1
     144: 002a0d1b     	addiw	s10, s4, 0x2
     148: 756a         	ld	a0, 0xb8(sp)
     14a: 00aa6533     	or	a0, s4, a0
     14e: e1aa         	sd	a0, 0xc0(sp)
     150: e9d2         	sd	s4, 0xd0(sp)
     152: 008a1593     	slli	a1, s4, 0x8
     156: 02069b13     	slli	s6, a3, 0x20
     15a: 6506         	ld	a0, 0x40(sp)
     15c: 01c502b3     	add	t0, a0, t3
     160: 01d50fb3     	add	t6, a0, t4
     164: 01e509b3     	add	s3, a0, t5
     168: 000007b7     	lui	a5, 0x0
     16c: 00078793     	mv	a5, a5
     170: 94be         	add	s1, s1, a5
     172: 00c780b3     	add	ra, a5, a2
     176: 00231513     	slli	a0, t1, 0x2
     17a: 002d1693     	slli	a3, s10, 0x2
     17e: 740e         	ld	s0, 0xe0(sp)
     180: 942e         	add	s0, s0, a1
     182: 666e         	ld	a2, 0xd8(sp)
     184: 962e         	add	a2, a2, a1
     186: 7dca         	ld	s11, 0xb0(sp)
     188: 95ee         	add	a1, a1, s11
     18a: 00831c93     	slli	s9, t1, 0x8
     18e: 0d22         	slli	s10, s10, 0x8
     190: 77e2         	ld	a5, 0x38(sp)
     192: 02fb3b33     	mulhu	s6, s6, a5
     196: 01c48333     	add	t1, s1, t3
     19a: 87f6         	mv	a5, t4
     19c: 01d48a33     	add	s4, s1, t4
     1a0: 01e483b3     	add	t2, s1, t5
     1a4: 01c08eb3     	add	t4, ra, t3
     1a8: 00f08e33     	add	t3, ra, a5
     1ac: 90fa         	add	ra, ra, t5
     1ae: 017287b3     	add	a5, t0, s7
     1b2: 021b5493     	srli	s1, s6, 0x21
     1b6: 2485         	addiw	s1, s1, 0x1
     1b8: 0d04f4d7     	vsetvli	s1, s1, e32, m1, ta, ma
     1bc: e5a6         	sd	s1, 0xc8(sp)
     1be: 44b1         	li	s1, 0xc
     1c0: 0a97e107     	vlse32.v	v2, (a5), s1
     1c4: 017f87b3     	add	a5, t6, s7
     1c8: 0a97e187     	vlse32.v	v3, (a5), s1
     1cc: 017987b3     	add	a5, s3, s7
     1d0: 0a97e207     	vlse32.v	v4, (a5), s1
     1d4: 017307b3     	add	a5, t1, s7
     1d8: 0a97e287     	vlse32.v	v5, (a5), s1
     1dc: 017a07b3     	add	a5, s4, s7
     1e0: 0a97e307     	vlse32.v	v6, (a5), s1
     1e4: 017387b3     	add	a5, t2, s7
     1e8: 0a97e387     	vlse32.v	v7, (a5), s1
     1ec: 017e87b3     	add	a5, t4, s7
     1f0: 0a97e407     	vlse32.v	v8, (a5), s1
     1f4: 017e07b3     	add	a5, t3, s7
     1f8: 0a97e487     	vlse32.v	v9, (a5), s1
     1fc: 00a287b3     	add	a5, t0, a0
     200: 9b86         	add	s7, s7, ra
     202: 0a9be507     	vlse32.v	v10, (s7), s1
     206: 00af8f33     	add	t5, t6, a0
     20a: 0a97e587     	vlse32.v	v11, (a5), s1
     20e: 00a987b3     	add	a5, s3, a0
     212: 0a9f6607     	vlse32.v	v12, (t5), s1
     216: 8f4e         	mv	t5, s3
     218: e916         	sd	t0, 0x90(sp)
     21a: 92b6         	add	t0, t0, a3
     21c: 0a97e687     	vlse32.v	v13, (a5), s1
     220: 00a307b3     	add	a5, t1, a0
     224: 0a97e707     	vlse32.v	v14, (a5), s1
     228: 00aa07b3     	add	a5, s4, a0
     22c: 0a97e787     	vlse32.v	v15, (a5), s1
     230: 00a387b3     	add	a5, t2, a0
     234: 0a97e807     	vlse32.v	v16, (a5), s1
     238: 00ae87b3     	add	a5, t4, a0
     23c: 0a97e887     	vlse32.v	v17, (a5), s1
     240: 00ae07b3     	add	a5, t3, a0
     244: 0a97e907     	vlse32.v	v18, (a5), s1
     248: e57e         	sd	t6, 0x88(sp)
     24a: 9fb6         	add	t6, t6, a3
     24c: 9506         	add	a0, a0, ra
     24e: 0a956987     	vlse32.v	v19, (a0), s1
     252: 00d98533     	add	a0, s3, a3
     256: 0a92ea07     	vlse32.v	v20, (t0), s1
     25a: 798e         	ld	s3, 0xe0(sp)
     25c: 019982b3     	add	t0, s3, s9
     260: 0a9fea87     	vlse32.v	v21, (t6), s1
     264: 67ee         	ld	a5, 0xd8(sp)
     266: 01978b33     	add	s6, a5, s9
     26a: 019d8bb3     	add	s7, s11, s9
     26e: 0a956b07     	vlse32.v	v22, (a0), s1
     272: e11a         	sd	t1, 0x80(sp)
     274: 00d30533     	add	a0, t1, a3
     278: 0a956b87     	vlse32.v	v23, (a0), s1
     27c: fcd2         	sd	s4, 0x78(sp)
     27e: 00da0533     	add	a0, s4, a3
     282: 0a956c07     	vlse32.v	v24, (a0), s1
     286: f89e         	sd	t2, 0x70(sp)
     288: 00d38533     	add	a0, t2, a3
     28c: 0a956c87     	vlse32.v	v25, (a0), s1
     290: f576         	sd	t4, 0xa8(sp)
     292: 00de8533     	add	a0, t4, a3
     296: 0a956d07     	vlse32.v	v26, (a0), s1
     29a: f172         	sd	t3, 0xa0(sp)
     29c: 00de0533     	add	a0, t3, a3
     2a0: 8e06         	mv	t3, ra
     2a2: 9686         	add	a3, a3, ra
     2a4: 0a956d87     	vlse32.v	v27, (a0), s1
     2a8: 0a96ee07     	vlse32.v	v28, (a3), s1
     2ac: 01a983b3     	add	t2, s3, s10
     2b0: 01a78cb3     	add	s9, a5, s10
     2b4: 01ad8fb3     	add	t6, s11, s10
     2b8: 430e         	lw	t1, 0xc0(sp)
     2ba: a001         	j	0x2ba <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_db+0x2ba>
     2bc: 856e         	mv	a0, s11
     2be: 8686         	mv	a3, ra
     2c0: 87ea         	mv	a5, s10
     2c2: 0006a707     	flw	fa4, 0x0(a3)
     2c6: 00052687     	flw	fa3, 0x0(a0)
     2ca: 0007a787     	flw	fa5, 0x0(a5)
     2ce: 01540533     	add	a0, s0, s5
     2d2: 015606b3     	add	a3, a2, s5
     2d6: 015587b3     	add	a5, a1, s5
     2da: 0ae56007     	vlse32.v	v0, (a0), a4
     2de: 0ae6e087     	vlse32.v	v1, (a3), a4
     2e2: 92011057     	vfmul.vv	v0, v0, v2
     2e6: 42075fd7     	vfmv.s.f	v31, fa4
     2ea: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     2ee: 43f01757     	vfmv.f.s	fa4, v31
     2f2: 0ae7e007     	vlse32.v	v0, (a5), a4
     2f6: 921190d7     	vfmul.vv	v1, v1, v3
     2fa: 42075fd7     	vfmv.s.f	v31, fa4
     2fe: 0e1f9fd7     	vfredosum.vs	v31, v1, v31
     302: 43f01757     	vfmv.f.s	fa4, v31
     306: 0ae56087     	vlse32.v	v1, (a0), a4
     30a: 92021057     	vfmul.vv	v0, v0, v4
     30e: 42075fd7     	vfmv.s.f	v31, fa4
     312: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     316: 43f01757     	vfmv.f.s	fa4, v31
     31a: 0ae6e007     	vlse32.v	v0, (a3), a4
     31e: 921290d7     	vfmul.vv	v1, v1, v5
     322: 4206dfd7     	vfmv.s.f	v31, fa3
     326: 0e1f9fd7     	vfredosum.vs	v31, v1, v31
     32a: 43f016d7     	vfmv.f.s	fa3, v31
     32e: 0ae7e087     	vlse32.v	v1, (a5), a4
     332: 92031057     	vfmul.vv	v0, v0, v6
     336: 4206dfd7     	vfmv.s.f	v31, fa3
     33a: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     33e: 43f016d7     	vfmv.f.s	fa3, v31
     342: 0ae56007     	vlse32.v	v0, (a0), a4
     346: 015289b3     	add	s3, t0, s5
     34a: 921390d7     	vfmul.vv	v1, v1, v7
     34e: 4206dfd7     	vfmv.s.f	v31, fa3
     352: 0e1f9fd7     	vfredosum.vs	v31, v1, v31
     356: 43f016d7     	vfmv.f.s	fa3, v31
     35a: 0ae6e087     	vlse32.v	v1, (a3), a4
     35e: 015b06b3     	add	a3, s6, s5
     362: 92041057     	vfmul.vv	v0, v0, v8
     366: 4207dfd7     	vfmv.s.f	v31, fa5
     36a: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     36e: 43f017d7     	vfmv.f.s	fa5, v31
     372: 0ae7e007     	vlse32.v	v0, (a5), a4
     376: 015b87b3     	add	a5, s7, s5
     37a: 921490d7     	vfmul.vv	v1, v1, v9
     37e: 4207dfd7     	vfmv.s.f	v31, fa5
     382: 0e1f9fd7     	vfredosum.vs	v31, v1, v31
     386: 43f017d7     	vfmv.f.s	fa5, v31
     38a: 0ae9e087     	vlse32.v	v1, (s3), a4
     38e: 92051057     	vfmul.vv	v0, v0, v10
     392: 4207dfd7     	vfmv.s.f	v31, fa5
     396: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     39a: 43f017d7     	vfmv.f.s	fa5, v31
     39e: 0ae6e007     	vlse32.v	v0, (a3), a4
     3a2: 921590d7     	vfmul.vv	v1, v1, v11
     3a6: 42075fd7     	vfmv.s.f	v31, fa4
     3aa: 0e1f9fd7     	vfredosum.vs	v31, v1, v31
     3ae: 43f01757     	vfmv.f.s	fa4, v31
     3b2: 0ae7e087     	vlse32.v	v1, (a5), a4
     3b6: 92061057     	vfmul.vv	v0, v0, v12
     3ba: 42075fd7     	vfmv.s.f	v31, fa4
     3be: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     3c2: 43f01757     	vfmv.f.s	fa4, v31
     3c6: 0ae9e007     	vlse32.v	v0, (s3), a4
     3ca: 921690d7     	vfmul.vv	v1, v1, v13
     3ce: 42075fd7     	vfmv.s.f	v31, fa4
     3d2: 0e1f9fd7     	vfredosum.vs	v31, v1, v31
     3d6: 43f01757     	vfmv.f.s	fa4, v31
     3da: 0ae6e087     	vlse32.v	v1, (a3), a4
     3de: 92071057     	vfmul.vv	v0, v0, v14
     3e2: 4206dfd7     	vfmv.s.f	v31, fa3
     3e6: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     3ea: 43f016d7     	vfmv.f.s	fa3, v31
     3ee: 0ae7e007     	vlse32.v	v0, (a5), a4
     3f2: 921790d7     	vfmul.vv	v1, v1, v15
     3f6: 4206dfd7     	vfmv.s.f	v31, fa3
     3fa: 0e1f9fd7     	vfredosum.vs	v31, v1, v31
     3fe: 43f016d7     	vfmv.f.s	fa3, v31
     402: 0ae9e087     	vlse32.v	v1, (s3), a4
     406: 01538533     	add	a0, t2, s5
     40a: 92081057     	vfmul.vv	v0, v0, v16
     40e: 4206dfd7     	vfmv.s.f	v31, fa3
     412: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     416: 43f016d7     	vfmv.f.s	fa3, v31
     41a: 0ae6e007     	vlse32.v	v0, (a3), a4
     41e: 015c86b3     	add	a3, s9, s5
     422: 921890d7     	vfmul.vv	v1, v1, v17
     426: 4207dfd7     	vfmv.s.f	v31, fa5
     42a: 0e1f9fd7     	vfredosum.vs	v31, v1, v31
     42e: 43f017d7     	vfmv.f.s	fa5, v31
     432: 0ae7e087     	vlse32.v	v1, (a5), a4
     436: 015f87b3     	add	a5, t6, s5
     43a: 92091057     	vfmul.vv	v0, v0, v18
     43e: 4207dfd7     	vfmv.s.f	v31, fa5
     442: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     446: 43f017d7     	vfmv.f.s	fa5, v31
     44a: 0ae56007     	vlse32.v	v0, (a0), a4
     44e: 921990d7     	vfmul.vv	v1, v1, v19
     452: 4207dfd7     	vfmv.s.f	v31, fa5
     456: 0e1f9fd7     	vfredosum.vs	v31, v1, v31
     45a: 43f017d7     	vfmv.f.s	fa5, v31
     45e: 0ae6e087     	vlse32.v	v1, (a3), a4
     462: 920a1057     	vfmul.vv	v0, v0, v20
     466: 42075fd7     	vfmv.s.f	v31, fa4
     46a: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     46e: 43f01757     	vfmv.f.s	fa4, v31
     472: 0ae7e007     	vlse32.v	v0, (a5), a4
     476: 921a90d7     	vfmul.vv	v1, v1, v21
     47a: 42075fd7     	vfmv.s.f	v31, fa4
     47e: 0e1f9fd7     	vfredosum.vs	v31, v1, v31
     482: 43f01757     	vfmv.f.s	fa4, v31
     486: 0ae56087     	vlse32.v	v1, (a0), a4
     48a: 920b1057     	vfmul.vv	v0, v0, v22
     48e: 42075fd7     	vfmv.s.f	v31, fa4
     492: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     496: 43f01757     	vfmv.f.s	fa4, v31
     49a: 0ae6e007     	vlse32.v	v0, (a3), a4
     49e: 921b90d7     	vfmul.vv	v1, v1, v23
     4a2: 4206dfd7     	vfmv.s.f	v31, fa3
     4a6: 0e1f9fd7     	vfredosum.vs	v31, v1, v31
     4aa: 43f016d7     	vfmv.f.s	fa3, v31
     4ae: 0ae7e087     	vlse32.v	v1, (a5), a4
     4b2: 920c1057     	vfmul.vv	v0, v0, v24
     4b6: 4206dfd7     	vfmv.s.f	v31, fa3
     4ba: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     4be: 43f016d7     	vfmv.f.s	fa3, v31
     4c2: 0ae56007     	vlse32.v	v0, (a0), a4
     4c6: 921c90d7     	vfmul.vv	v1, v1, v25
     4ca: 4206dfd7     	vfmv.s.f	v31, fa3
     4ce: 0e1f9fd7     	vfredosum.vs	v31, v1, v31
     4d2: 43f016d7     	vfmv.f.s	fa3, v31
     4d6: 0ae6e087     	vlse32.v	v1, (a3), a4
     4da: 920d1057     	vfmul.vv	v0, v0, v26
     4de: 4207dfd7     	vfmv.s.f	v31, fa5
     4e2: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     4e6: 43f017d7     	vfmv.f.s	fa5, v31
     4ea: 0ae7e007     	vlse32.v	v0, (a5), a4
     4ee: 921d90d7     	vfmul.vv	v1, v1, v27
     4f2: 4207dfd7     	vfmv.s.f	v31, fa5
     4f6: 0e1f9fd7     	vfredosum.vs	v31, v1, v31
     4fa: 43f017d7     	vfmv.f.s	fa5, v31
     4fe: 920e1057     	vfmul.vv	v0, v0, v28
     502: 4207dfd7     	vfmv.s.f	v31, fa5
     506: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     50a: 43f017d7     	vfmv.f.s	fa5, v31
     50e: 00e0a027     	fsw	fa4, 0x0(ra)
     512: 00dda027     	fsw	fa3, 0x0(s11)
     516: 0a91         	addi	s5, s5, 0x4
     518: 00fd2027     	fsw	fa5, 0x0(s10)
     51c: 018a8063     	beq	s5, s8, 0x51c <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_db+0x51c>
     520: 015800b3     	add	ra, a6, s5
     524: 01588db3     	add	s11, a7, s5
     528: 01590d33     	add	s10, s2, s5
     52c: 00031063     	bnez	t1, 0x52c <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_db+0x52c>
     530: 00000537     	lui	a0, 0x0
     534: 00050513     	mv	a0, a0
     538: 9556         	add	a0, a0, s5
     53a: 86aa         	mv	a3, a0
     53c: 87aa         	mv	a5, a0
     53e: a001         	j	0x53e <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_db+0x53e>
     540: 03f00513     	li	a0, 0x3f
     544: 04000a93     	li	s5, 0x40
     548: 6b4a         	ld	s6, 0x90(sp)
     54a: 6baa         	ld	s7, 0x88(sp)
     54c: 6c8a         	ld	s9, 0x80(sp)
     54e: 7d66         	ld	s10, 0x78(sp)
     550: 7dc6         	ld	s11, 0x70(sp)
     552: 01457063     	bgeu	a0, s4, 0x552 <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_db+0x552>
     556: a001         	j	0x556 <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_db+0x556>
     558: 006a0a3b     	addw	s4, s4, t1
     55c: 015a5063     	bge	s4, s5, 0x55c <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_db+0x55c>
     560: 4501         	li	a0, 0x0
     562: 414a85bb     	subw	a1, s5, s4
     566: 002a1613     	slli	a2, s4, 0x2
     56a: 76ea         	ld	a3, 0xb8(sp)
     56c: 00da69b3     	or	s3, s4, a3
     570: 008a1393     	slli	t2, s4, 0x8
     574: 0d05f357     	vsetvli	t1, a1, e32, m1, ta, ma
     578: 00cb05b3     	add	a1, s6, a2
     57c: 0205e107     	vle32.v	v2, (a1)
     580: 00cb85b3     	add	a1, s7, a2
     584: 0205e187     	vle32.v	v3, (a1)
     588: 00cf05b3     	add	a1, t5, a2
     58c: 0205e207     	vle32.v	v4, (a1)
     590: 00cc85b3     	add	a1, s9, a2
     594: 0205e287     	vle32.v	v5, (a1)
     598: 00cd05b3     	add	a1, s10, a2
     59c: 0205e307     	vle32.v	v6, (a1)
     5a0: 00cd85b3     	add	a1, s11, a2
     5a4: 0205e387     	vle32.v	v7, (a1)
     5a8: 75aa         	ld	a1, 0xa8(sp)
     5aa: 95b2         	add	a1, a1, a2
     5ac: 0205e407     	vle32.v	v8, (a1)
     5b0: 758a         	ld	a1, 0xa0(sp)
     5b2: 95b2         	add	a1, a1, a2
     5b4: 9672         	add	a2, a2, t3
     5b6: 0205e487     	vle32.v	v9, (a1)
     5ba: 02066507     	vle32.v	v10, (a2)
     5be: 7f8e         	ld	t6, 0xe0(sp)
     5c0: 9f9e         	add	t6, t6, t2
     5c2: 62ee         	ld	t0, 0xd8(sp)
     5c4: 929e         	add	t0, t0, t2
     5c6: 75ca         	ld	a1, 0xb0(sp)
     5c8: 93ae         	add	t2, t2, a1
     5ca: 2981         	sext.w	s3, s3
     5cc: a001         	j	0x5cc <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_db+0x5cc>
     5ce: 84a2         	mv	s1, s0
     5d0: 87ae         	mv	a5, a1
     5d2: 8636         	mv	a2, a3
     5d4: 0007a787     	flw	fa5, 0x0(a5)
     5d8: 0004a707     	flw	fa4, 0x0(s1)
     5dc: 00062687     	flw	fa3, 0x0(a2)
     5e0: 00af8633     	add	a2, t6, a0
     5e4: 00a287b3     	add	a5, t0, a0
     5e8: 00a384b3     	add	s1, t2, a0
     5ec: 0b866007     	vlse32.v	v0, (a2), s8
     5f0: 0b87e087     	vlse32.v	v1, (a5), s8
     5f4: 92011057     	vfmul.vv	v0, v0, v2
     5f8: 4207dfd7     	vfmv.s.f	v31, fa5
     5fc: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     600: 43f017d7     	vfmv.f.s	fa5, v31
     604: 0b84e007     	vlse32.v	v0, (s1), s8
     608: 921190d7     	vfmul.vv	v1, v1, v3
     60c: 4207dfd7     	vfmv.s.f	v31, fa5
     610: 0e1f9fd7     	vfredosum.vs	v31, v1, v31
     614: 43f017d7     	vfmv.f.s	fa5, v31
     618: 0b866087     	vlse32.v	v1, (a2), s8
     61c: 92021057     	vfmul.vv	v0, v0, v4
     620: 4207dfd7     	vfmv.s.f	v31, fa5
     624: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     628: 43f017d7     	vfmv.f.s	fa5, v31
     62c: 0b87e007     	vlse32.v	v0, (a5), s8
     630: 921290d7     	vfmul.vv	v1, v1, v5
     634: 42075fd7     	vfmv.s.f	v31, fa4
     638: 0e1f9fd7     	vfredosum.vs	v31, v1, v31
     63c: 43f01757     	vfmv.f.s	fa4, v31
     640: 0b84e087     	vlse32.v	v1, (s1), s8
     644: 92031057     	vfmul.vv	v0, v0, v6
     648: 42075fd7     	vfmv.s.f	v31, fa4
     64c: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     650: 43f01757     	vfmv.f.s	fa4, v31
     654: 0b866007     	vlse32.v	v0, (a2), s8
     658: 921390d7     	vfmul.vv	v1, v1, v7
     65c: 42075fd7     	vfmv.s.f	v31, fa4
     660: 0e1f9fd7     	vfredosum.vs	v31, v1, v31
     664: 43f01757     	vfmv.f.s	fa4, v31
     668: 0b87e087     	vlse32.v	v1, (a5), s8
     66c: 92041057     	vfmul.vv	v0, v0, v8
     670: 4206dfd7     	vfmv.s.f	v31, fa3
     674: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     678: 43f016d7     	vfmv.f.s	fa3, v31
     67c: 0b84e007     	vlse32.v	v0, (s1), s8
     680: 921490d7     	vfmul.vv	v1, v1, v9
     684: 4206dfd7     	vfmv.s.f	v31, fa3
     688: 0e1f9fd7     	vfredosum.vs	v31, v1, v31
     68c: 43f016d7     	vfmv.f.s	fa3, v31
     690: 92051057     	vfmul.vv	v0, v0, v10
     694: 4206dfd7     	vfmv.s.f	v31, fa3
     698: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     69c: 43f016d7     	vfmv.f.s	fa3, v31
     6a0: 00f5a027     	fsw	fa5, 0x0(a1)
     6a4: 00e42027     	fsw	fa4, 0x0(s0)
     6a8: 0511         	addi	a0, a0, 0x4
     6aa: 00d6a027     	fsw	fa3, 0x0(a3)
     6ae: 01850063     	beq	a0, s8, 0x6ae <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_db+0x6ae>
     6b2: 00a805b3     	add	a1, a6, a0
     6b6: 00a88433     	add	s0, a7, a0
     6ba: 00a906b3     	add	a3, s2, a0
     6be: 00099063     	bnez	s3, 0x6be <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_db+0x6be>
     6c2: 000004b7     	lui	s1, 0x0
     6c6: 00048493     	mv	s1, s1
     6ca: 94aa         	add	s1, s1, a0
     6cc: 87a6         	mv	a5, s1
     6ce: 8626         	mv	a2, s1
     6d0: a001         	j	0x6d0 <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_db+0x6d0>
     6d2: 4801         	li	a6, 0x0
     6d4: 633d         	lui	t1, 0xf
     6d6: 00000fb7     	lui	t6, 0x0
     6da: 000f8f93     	mv	t6, t6
     6de: 937e         	add	t1, t1, t6
     6e0: 73ea         	ld	t2, 0xb8(sp)
     6e2: 03bd         	addi	t2, t2, 0xf
     6e4: 6942         	ld	s2, 0x10(sp)
     6e6: a001         	j	0x6e6 <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_db+0x6e6>
     6e8: 10030313     	addi	t1, t1, 0x100
     6ec: 4541         	li	a0, 0x10
     6ee: 00a80063     	beq	a6, a0, 0x6ee <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_db+0x6ee>
     6f2: 4401         	li	s0, 0x0
     6f4: 00881893     	slli	a7, a6, 0x8
     6f8: 00280293     	addi	t0, a6, 0x2
     6fc: 0805         	addi	a6, a6, 0x1
     6fe: 012884b3     	add	s1, a7, s2
     702: 94fe         	add	s1, s1, t6
     704: 02a2         	slli	t0, t0, 0x8
     706: a001         	j	0x706 <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_db+0x706>
     708: 01d4043b     	addw	s0, s0, t4
     70c: 01545063     	bge	s0, s5, 0x70c <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_db+0x70c>
     710: 408a853b     	subw	a0, s5, s0
     714: 00939593     	slli	a1, t2, 0x9
     718: 00c39613     	slli	a2, t2, 0xc
     71c: 00241693     	slli	a3, s0, 0x2
     720: 0d057ed7     	vsetvli	t4, a0, e32, m1, ta, ma
     724: 95b2         	add	a1, a1, a2
     726: 00d88533     	add	a0, a7, a3
     72a: 00000637     	lui	a2, 0x0
     72e: 00060613     	mv	a2, a2
     732: 95b2         	add	a1, a1, a2
     734: 952e         	add	a0, a0, a1
     736: 02056107     	vle32.v	v2, (a0)
     73a: 00881513     	slli	a0, a6, 0x8
     73e: 9536         	add	a0, a0, a3
     740: 9696         	add	a3, a3, t0
     742: 952e         	add	a0, a0, a1
     744: 02056187     	vle32.v	v3, (a0)
     748: 95b6         	add	a1, a1, a3
     74a: 0205e207     	vle32.v	v4, (a1)
     74e: 756a         	ld	a0, 0xb8(sp)
     750: 8d41         	or	a0, a0, s0
     752: 0005059b     	sext.w	a1, a0
     756: 00841513     	slli	a0, s0, 0x8
     75a: c181         	beqz	a1, 0x75a <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_db+0x75a>
     75c: 760e         	ld	a2, 0xe0(sp)
     75e: 962a         	add	a2, a2, a0
     760: 65ee         	ld	a1, 0xd8(sp)
     762: 95aa         	add	a1, a1, a0
     764: 76ca         	ld	a3, 0xb0(sp)
     766: 9536         	add	a0, a0, a3
     768: 869a         	mv	a3, t1
     76a: 0006a787     	flw	fa5, 0x0(a3)
     76e: 0b866007     	vlse32.v	v0, (a2), s8
     772: 0611         	addi	a2, a2, 0x4
     774: 0b85e087     	vlse32.v	v1, (a1), s8
     778: 92011057     	vfmul.vv	v0, v0, v2
     77c: 4207dfd7     	vfmv.s.f	v31, fa5
     780: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     784: 43f017d7     	vfmv.f.s	fa5, v31
     788: 0b856007     	vlse32.v	v0, (a0), s8
     78c: 921190d7     	vfmul.vv	v1, v1, v3
     790: 4207dfd7     	vfmv.s.f	v31, fa5
     794: 0e1f9fd7     	vfredosum.vs	v31, v1, v31
     798: 43f017d7     	vfmv.f.s	fa5, v31
     79c: 92021057     	vfmul.vv	v0, v0, v4
     7a0: 4207dfd7     	vfmv.s.f	v31, fa5
     7a4: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     7a8: 43f017d7     	vfmv.f.s	fa5, v31
     7ac: 00f6a027     	fsw	fa5, 0x0(a3)
     7b0: 0691         	addi	a3, a3, 0x4
     7b2: 0591         	addi	a1, a1, 0x4
     7b4: 0511         	addi	a0, a0, 0x4
     7b6: 00969063     	bne	a3, s1, 0x7b6 <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_db+0x7b6>
     7ba: a001         	j	0x7ba <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_db+0x7ba>
     7bc: 760e         	ld	a2, 0xe0(sp)
     7be: 962a         	add	a2, a2, a0
     7c0: 66ee         	ld	a3, 0xd8(sp)
     7c2: 96aa         	add	a3, a3, a0
     7c4: 77ca         	ld	a5, 0xb0(sp)
     7c6: 97aa         	add	a5, a5, a0
     7c8: 000005b7     	lui	a1, 0x0
     7cc: 00058593     	mv	a1, a1
     7d0: 851a         	mv	a0, t1
     7d2: 0005a787     	flw	fa5, 0x0(a1)
     7d6: 0b866007     	vlse32.v	v0, (a2), s8
     7da: 0611         	addi	a2, a2, 0x4
     7dc: 0b86e087     	vlse32.v	v1, (a3), s8
     7e0: 92011057     	vfmul.vv	v0, v0, v2
     7e4: 0691         	addi	a3, a3, 0x4
     7e6: 4207dfd7     	vfmv.s.f	v31, fa5
     7ea: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     7ee: 43f017d7     	vfmv.f.s	fa5, v31
     7f2: 0b87e007     	vlse32.v	v0, (a5), s8
     7f6: 921190d7     	vfmul.vv	v1, v1, v3
     7fa: 0791         	addi	a5, a5, 0x4
     7fc: 4207dfd7     	vfmv.s.f	v31, fa5
     800: 0e1f9fd7     	vfredosum.vs	v31, v1, v31
     804: 43f017d7     	vfmv.f.s	fa5, v31
     808: 92021057     	vfmul.vv	v0, v0, v4
     80c: 4207dfd7     	vfmv.s.f	v31, fa5
     810: 0e0f9fd7     	vfredosum.vs	v31, v0, v31
     814: 43f017d7     	vfmv.f.s	fa5, v31
     818: 00f52027     	fsw	fa5, 0x0(a0)
     81c: 0511         	addi	a0, a0, 0x4
     81e: 0591         	addi	a1, a1, 0x4
     820: 00951063     	bne	a0, s1, 0x820 <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_db+0x820>
     824: a001         	j	0x824 <dse_is_nchwc_input_conv2_2_B64_preserved_channel_u3_m1_db+0x824>
     826: 60b6         	ld	ra, 0x148(sp)
     828: 6416         	ld	s0, 0x140(sp)
     82a: 74f2         	ld	s1, 0x138(sp)
     82c: 7952         	ld	s2, 0x130(sp)
     82e: 79b2         	ld	s3, 0x128(sp)
     830: 7a12         	ld	s4, 0x120(sp)
     832: 6af2         	ld	s5, 0x118(sp)
     834: 6b52         	ld	s6, 0x110(sp)
     836: 6bb2         	ld	s7, 0x108(sp)
     838: 6c12         	ld	s8, 0x100(sp)
     83a: 7cee         	ld	s9, 0xf8(sp)
     83c: 7d4e         	ld	s10, 0xf0(sp)
     83e: 7dae         	ld	s11, 0xe8(sp)
     840: 6171         	addi	sp, sp, 0x150
     842: 8082         	ret
