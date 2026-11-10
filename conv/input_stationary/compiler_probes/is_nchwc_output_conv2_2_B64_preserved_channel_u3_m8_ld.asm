
/home/stavros/pluto_work/conv/input_stationary/compiler_probes/is_nchwc_output_conv2_2_B64_preserved_channel_u3_m8_ld.o:	file format elf64-littleriscv

Disassembly of section .text:

0000000000000000 <dse_is_nchwc_output_conv2_2_B64_preserved_channel_u3_m8_ld>:
       0: 7171         	addi	sp, sp, -0xb0
       2: f506         	sd	ra, 0xa8(sp)
       4: f122         	sd	s0, 0xa0(sp)
       6: ed26         	sd	s1, 0x98(sp)
       8: e94a         	sd	s2, 0x90(sp)
       a: e54e         	sd	s3, 0x88(sp)
       c: e152         	sd	s4, 0x80(sp)
       e: fcd6         	sd	s5, 0x78(sp)
      10: f8da         	sd	s6, 0x70(sp)
      12: f4de         	sd	s7, 0x68(sp)
      14: f0e2         	sd	s8, 0x60(sp)
      16: ece6         	sd	s9, 0x58(sp)
      18: e8ea         	sd	s10, 0x50(sp)
      1a: e4ee         	sd	s11, 0x48(sp)
      1c: 4d81         	li	s11, 0x0
      1e: 4525         	li	a0, 0x9
      20: 000002b7     	lui	t0, 0x0
      24: 00028293     	mv	t0, t0
      28: 04000c13     	li	s8, 0x40
      2c: 00000b37     	lui	s6, 0x0
      30: 000b0b13     	mv	s6, s6
      34: 00000bb7     	lui	s7, 0x0
      38: 000b8b93     	mv	s7, s7
      3c: 000007b7     	lui	a5, 0x0
      40: 00078793     	mv	a5, a5
      44: 6591         	lui	a1, 0x4
      46: 0526         	slli	a0, a0, 0x9
      48: ec2a         	sd	a0, 0x18(sp)
      4a: f005889b     	addiw	a7, a1, -0x100
      4e: e046         	sd	a7, 0x0(sp)
      50: 4c81         	li	s9, 0x0
      52: 00fd8393     	addi	t2, s11, 0xf
      56: e41e         	sd	t2, 0x8(sp)
      58: 4581         	li	a1, 0x0
      5a: 01bce533     	or	a0, s9, s11
      5e: e82a         	sd	a0, 0x10(sp)
      60: a001         	j	0x60 <dse_is_nchwc_output_conv2_2_B64_preserved_channel_u3_m8_ld+0x60>
      62: 003d0593     	addi	a1, s10, 0x3
      66: 03b00513     	li	a0, 0x3b
      6a: 00ad7063     	bgeu	s10, a0, 0x6a <dse_is_nchwc_output_conv2_2_B64_preserved_channel_u3_m8_ld+0x6a>
      6e: 4501         	li	a0, 0x0
      70: 8d2e         	mv	s10, a1
      72: 00158093     	addi	ra, a1, 0x1
      76: 00258a93     	addi	s5, a1, 0x2
      7a: 65c2         	ld	a1, 0x10(sp)
      7c: 01a5e633     	or	a2, a1, s10
      80: 002d1593     	slli	a1, s10, 0x2
      84: e0ae         	sd	a1, 0x40(sp)
      86: 00209593     	slli	a1, ra, 0x2
      8a: fc2e         	sd	a1, 0x38(sp)
      8c: 002a9f93     	slli	t6, s5, 0x2
      90: 0006099b     	sext.w	s3, a2
      94: a001         	j	0x94 <dse_is_nchwc_output_conv2_2_B64_preserved_channel_u3_m8_ld+0x94>
      96: 003a0513     	addi	a0, s4, 0x3
      9a: 000002b7     	lui	t0, 0x0
      9e: 00028293     	mv	t0, t0
      a2: 45ad         	li	a1, 0xb
      a4: 00ba7063     	bgeu	s4, a1, 0xa4 <dse_is_nchwc_output_conv2_2_B64_preserved_channel_u3_m8_ld+0xa4>
      a8: 4f01         	li	t5, 0x0
      aa: 8a2a         	mv	s4, a0
      ac: 956e         	add	a0, a0, s11
      ae: 001a0813     	addi	a6, s4, 0x1
      b2: 002a0e93     	addi	t4, s4, 0x2
      b6: 01b805b3     	add	a1, a6, s11
      ba: 01be8733     	add	a4, t4, s11
      be: 6662         	ld	a2, 0x18(sp)
      c0: 02c50533     	mul	a0, a0, a2
      c4: 9516         	add	a0, a0, t0
      c6: f82a         	sd	a0, 0x30(sp)
      c8: 02c58533     	mul	a0, a1, a2
      cc: 02c705b3     	mul	a1, a4, a2
      d0: 9516         	add	a0, a0, t0
      d2: f42a         	sd	a0, 0x28(sp)
      d4: 9596         	add	a1, a1, t0
      d6: f02e         	sd	a1, 0x20(sp)
      d8: a001         	j	0xd8 <dse_is_nchwc_output_conv2_2_B64_preserved_channel_u3_m8_ld+0xd8>
      da: 0f05         	addi	t5, t5, 0x1
      dc: 4541         	li	a0, 0x10
      de: 00af0063     	beq	t5, a0, 0xde <dse_is_nchwc_output_conv2_2_B64_preserved_channel_u3_m8_ld+0xde>
      e2: 019f0533     	add	a0, t5, s9
      e6: 0522         	slli	a0, a0, 0x8
      e8: 75c2         	ld	a1, 0x30(sp)
      ea: 95aa         	add	a1, a1, a0
      ec: 7722         	ld	a4, 0x28(sp)
      ee: 972a         	add	a4, a4, a0
      f0: 7602         	ld	a2, 0x20(sp)
      f2: 9532         	add	a0, a0, a2
      f4: 6386         	ld	t2, 0x40(sp)
      f6: 00758433     	add	s0, a1, t2
      fa: 7662         	ld	a2, 0x38(sp)
      fc: 00c588b3     	add	a7, a1, a2
     100: 95fe         	add	a1, a1, t6
     102: 007702b3     	add	t0, a4, t2
     106: 00c70333     	add	t1, a4, a2
     10a: 977e         	add	a4, a4, t6
     10c: 93aa         	add	t2, t2, a0
     10e: 00042787     	flw	fa5, 0x0(s0)
     112: 0008a707     	flw	fa4, 0x0(a7)
     116: 0005a687     	flw	fa3, 0x0(a1)
     11a: 0002a607     	flw	fa2, 0x0(t0)
     11e: 00c505b3     	add	a1, a0, a2
     122: 957e         	add	a0, a0, t6
     124: 00032587     	flw	fa1, 0x0(t1)
     128: 00072507     	flw	fa0, 0x0(a4)
     12c: 0003a007     	flw	ft0, 0x0(t2)
     130: 0005a087     	flw	ft1, 0x0(a1)
     134: 00052107     	flw	ft2, 0x0(a0)
     138: 4281         	li	t0, 0x0
     13a: a001         	j	0x13a <dse_is_nchwc_output_conv2_2_B64_preserved_channel_u3_m8_ld+0x13a>
     13c: 008786b3     	add	a3, a5, s0
     140: 96ba         	add	a3, a3, a4
     142: 969e         	add	a3, a3, t2
     144: 0206e407     	vle32.v	v8, (a3)
     148: 00b786b3     	add	a3, a5, a1
     14c: 96ba         	add	a3, a3, a4
     14e: 969e         	add	a3, a3, t2
     150: 0206e807     	vle32.v	v16, (a3)
     154: 00a786b3     	add	a3, a5, a0
     158: 96ba         	add	a3, a3, a4
     15a: 969e         	add	a3, a3, t2
     15c: 0206ec07     	vle32.v	v24, (a3)
     160: 00ed9693     	slli	a3, s11, 0xe
     164: 010d9613     	slli	a2, s11, 0x10
     168: 00ec9493     	slli	s1, s9, 0xe
     16c: 008d1313     	slli	t1, s10, 0x8
     170: 00809913     	slli	s2, ra, 0x8
     174: 008a9893     	slli	a7, s5, 0x8
     178: 943e         	add	s0, s0, a5
     17a: 95be         	add	a1, a1, a5
     17c: 953e         	add	a0, a0, a5
     17e: 8e15         	sub	a2, a2, a3
     180: 94de         	add	s1, s1, s7
     182: 00e406b3     	add	a3, s0, a4
     186: 95ba         	add	a1, a1, a4
     188: 953a         	add	a0, a0, a4
     18a: 00c48433     	add	s0, s1, a2
     18e: 969e         	add	a3, a3, t2
     190: 959e         	add	a1, a1, t2
     192: 9322         	add	t1, t1, s0
     194: 9922         	add	s2, s2, s0
     196: 98a2         	add	a7, a7, s0
     198: 00730633     	add	a2, t1, t2
     19c: 00790733     	add	a4, s2, t2
     1a0: 007884b3     	add	s1, a7, t2
     1a4: 02066007     	vle32.v	v0, (a2)
     1a8: b207d457     	vfmacc.vf	v8, fa5, v0
     1ac: 02076007     	vle32.v	v0, (a4)
     1b0: b2075457     	vfmacc.vf	v8, fa4, v0
     1b4: 0204e007     	vle32.v	v0, (s1)
     1b8: b206d457     	vfmacc.vf	v8, fa3, v0
     1bc: 02066007     	vle32.v	v0, (a2)
     1c0: b2065857     	vfmacc.vf	v16, fa2, v0
     1c4: 02076007     	vle32.v	v0, (a4)
     1c8: b205d857     	vfmacc.vf	v16, fa1, v0
     1cc: 0204e007     	vle32.v	v0, (s1)
     1d0: b2055857     	vfmacc.vf	v16, fa0, v0
     1d4: 02066007     	vle32.v	v0, (a2)
     1d8: b2005c57     	vfmacc.vf	v24, ft0, v0
     1dc: 02076007     	vle32.v	v0, (a4)
     1e0: b200dc57     	vfmacc.vf	v24, ft1, v0
     1e4: 0204e007     	vle32.v	v0, (s1)
     1e8: b2015c57     	vfmacc.vf	v24, ft2, v0
     1ec: 0206e427     	vse32.v	v8, (a3)
     1f0: 0205e827     	vse32.v	v16, (a1)
     1f4: 951e         	add	a0, a0, t2
     1f6: 02056c27     	vse32.v	v24, (a0)
     1fa: 01c282bb     	addw	t0, t0, t3
     1fe: 0182d063     	bge	t0, s8, 0x1fe <dse_is_nchwc_output_conv2_2_B64_preserved_channel_u3_m8_ld+0x1fe>
     202: 405c053b     	subw	a0, s8, t0
     206: 00229393     	slli	t2, t0, 0x2
     20a: 00ca1413     	slli	s0, s4, 0xc
     20e: 008f1713     	slli	a4, t5, 0x8
     212: 00c81593     	slli	a1, a6, 0xc
     216: 0d357e57     	vsetvli	t3, a0, e32, m8, ta, ma
     21a: 00ce9513     	slli	a0, t4, 0xc
     21e: 00099063     	bnez	s3, 0x21e <dse_is_nchwc_output_conv2_2_B64_preserved_channel_u3_m8_ld+0x21e>
     222: 007b06b3     	add	a3, s6, t2
     226: 0206e407     	vle32.v	v8, (a3)
     22a: 5e040857     	vmv.v.v	v16, v8
     22e: 5e080c57     	vmv.v.v	v24, v16
     232: a001         	j	0x232 <dse_is_nchwc_output_conv2_2_B64_preserved_channel_u3_m8_ld+0x232>
     234: 4501         	li	a0, 0x0
     236: 00098063     	beqz	s3, 0x236 <dse_is_nchwc_output_conv2_2_B64_preserved_channel_u3_m8_ld+0x236>
     23a: 683d         	lui	a6, 0xf
     23c: 63a2         	ld	t2, 0x8(sp)
     23e: 019505b3     	add	a1, a0, s9
     242: 00939613     	slli	a2, t2, 0x9
     246: 00c39693     	slli	a3, t2, 0xc
     24a: 9636         	add	a2, a2, a3
     24c: 05a2         	slli	a1, a1, 0x8
     24e: 9616         	add	a2, a2, t0
     250: 95b2         	add	a1, a1, a2
     252: 6606         	ld	a2, 0x40(sp)
     254: 962e         	add	a2, a2, a1
     256: 76e2         	ld	a3, 0x38(sp)
     258: 96ae         	add	a3, a3, a1
     25a: 95fe         	add	a1, a1, t6
     25c: 00062787     	flw	fa5, 0x0(a2)
     260: 0006a707     	flw	fa4, 0x0(a3)
     264: 0005a687     	flw	fa3, 0x0(a1)
     268: 4581         	li	a1, 0x0
     26a: 40bc063b     	subw	a2, s8, a1
     26e: 00851693     	slli	a3, a0, 0x8
     272: 00259713     	slli	a4, a1, 0x2
     276: 0d367657     	vsetvli	a2, a2, e32, m8, ta, ma
     27a: 96be         	add	a3, a3, a5
     27c: 00e304b3     	add	s1, t1, a4
     280: 96ba         	add	a3, a3, a4
     282: 96c2         	add	a3, a3, a6
     284: 0206e407     	vle32.v	v8, (a3)
     288: 0204e007     	vle32.v	v0, (s1)
     28c: 00e904b3     	add	s1, s2, a4
     290: 9746         	add	a4, a4, a7
     292: b207d457     	vfmacc.vf	v8, fa5, v0
     296: 0204e007     	vle32.v	v0, (s1)
     29a: b2075457     	vfmacc.vf	v8, fa4, v0
     29e: 02076007     	vle32.v	v0, (a4)
     2a2: b206d457     	vfmacc.vf	v8, fa3, v0
     2a6: 0206e427     	vse32.v	v8, (a3)
     2aa: 9db1         	addw	a1, a1, a2
     2ac: 0185c063     	blt	a1, s8, 0x2ac <dse_is_nchwc_output_conv2_2_B64_preserved_channel_u3_m8_ld+0x2ac>
     2b0: 0505         	addi	a0, a0, 0x1
     2b2: 45c1         	li	a1, 0x10
     2b4: 00b51063     	bne	a0, a1, 0x2b4 <dse_is_nchwc_output_conv2_2_B64_preserved_channel_u3_m8_ld+0x2b4>
     2b8: a001         	j	0x2b8 <dse_is_nchwc_output_conv2_2_B64_preserved_channel_u3_m8_ld+0x2b8>
     2ba: 64bd         	lui	s1, 0xf
     2bc: 63a2         	ld	t2, 0x8(sp)
     2be: 019505b3     	add	a1, a0, s9
     2c2: 00939613     	slli	a2, t2, 0x9
     2c6: 00c39693     	slli	a3, t2, 0xc
     2ca: 9636         	add	a2, a2, a3
     2cc: 05a2         	slli	a1, a1, 0x8
     2ce: 9616         	add	a2, a2, t0
     2d0: 95b2         	add	a1, a1, a2
     2d2: 6606         	ld	a2, 0x40(sp)
     2d4: 962e         	add	a2, a2, a1
     2d6: 76e2         	ld	a3, 0x38(sp)
     2d8: 96ae         	add	a3, a3, a1
     2da: 95fe         	add	a1, a1, t6
     2dc: 00062787     	flw	fa5, 0x0(a2)
     2e0: 0006a707     	flw	fa4, 0x0(a3)
     2e4: 0005a687     	flw	fa3, 0x0(a1)
     2e8: 4581         	li	a1, 0x0
     2ea: 40bc063b     	subw	a2, s8, a1
     2ee: 00259693     	slli	a3, a1, 0x2
     2f2: 0d367657     	vsetvli	a2, a2, e32, m8, ta, ma
     2f6: 00db0733     	add	a4, s6, a3
     2fa: 02076407     	vle32.v	v8, (a4)
     2fe: 00d30733     	add	a4, t1, a3
     302: 02076007     	vle32.v	v0, (a4)
     306: 00d90733     	add	a4, s2, a3
     30a: b207d457     	vfmacc.vf	v8, fa5, v0
     30e: 02076007     	vle32.v	v0, (a4)
     312: 00851713     	slli	a4, a0, 0x8
     316: 973e         	add	a4, a4, a5
     318: 9736         	add	a4, a4, a3
     31a: 96c6         	add	a3, a3, a7
     31c: b2075457     	vfmacc.vf	v8, fa4, v0
     320: 0206e007     	vle32.v	v0, (a3)
     324: b206d457     	vfmacc.vf	v8, fa3, v0
     328: 9726         	add	a4, a4, s1
     32a: 02076427     	vse32.v	v8, (a4)
     32e: 9db1         	addw	a1, a1, a2
     330: 0185c063     	blt	a1, s8, 0x330 <dse_is_nchwc_output_conv2_2_B64_preserved_channel_u3_m8_ld+0x330>
     334: 0505         	addi	a0, a0, 0x1
     336: 45c1         	li	a1, 0x10
     338: 00b51063     	bne	a0, a1, 0x338 <dse_is_nchwc_output_conv2_2_B64_preserved_channel_u3_m8_ld+0x338>
     33c: a001         	j	0x33c <dse_is_nchwc_output_conv2_2_B64_preserved_channel_u3_m8_ld+0x33c>
     33e: 4501         	li	a0, 0x0
     340: 6882         	ld	a7, 0x0(sp)
     342: 4481         	li	s1, 0x0
     344: 01b50833     	add	a6, a0, s11
     348: 019486b3     	add	a3, s1, s9
     34c: 00981713     	slli	a4, a6, 0x9
     350: 00c81613     	slli	a2, a6, 0xc
     354: 963a         	add	a2, a2, a4
     356: 9616         	add	a2, a2, t0
     358: 06a2         	slli	a3, a3, 0x8
     35a: 9636         	add	a2, a2, a3
     35c: 0fc62787     	flw	fa5, 0xfc(a2)
     360: 4681         	li	a3, 0x0
     362: 40dc063b     	subw	a2, s8, a3
     366: 00c51713     	slli	a4, a0, 0xc
     36a: 00849593     	slli	a1, s1, 0x8
     36e: 973e         	add	a4, a4, a5
     370: 95ba         	add	a1, a1, a4
     372: 00269713     	slli	a4, a3, 0x2
     376: 0d367657     	vsetvli	a2, a2, e32, m8, ta, ma
     37a: 95ba         	add	a1, a1, a4
     37c: 9722         	add	a4, a4, s0
     37e: 9746         	add	a4, a4, a7
     380: 0205e407     	vle32.v	v8, (a1)
     384: 02076007     	vle32.v	v0, (a4)
     388: b207d457     	vfmacc.vf	v8, fa5, v0
     38c: 0205e427     	vse32.v	v8, (a1)
     390: 9eb1         	addw	a3, a3, a2
     392: 0186c063     	blt	a3, s8, 0x392 <dse_is_nchwc_output_conv2_2_B64_preserved_channel_u3_m8_ld+0x392>
     396: 0485         	addi	s1, s1, 0x1
     398: 45c1         	li	a1, 0x10
     39a: 00b49063     	bne	s1, a1, 0x39a <dse_is_nchwc_output_conv2_2_B64_preserved_channel_u3_m8_ld+0x39a>
     39e: 0505         	addi	a0, a0, 0x1
     3a0: 45c1         	li	a1, 0x10
     3a2: 00b51063     	bne	a0, a1, 0x3a2 <dse_is_nchwc_output_conv2_2_B64_preserved_channel_u3_m8_ld+0x3a2>
     3a6: 0c85         	addi	s9, s9, 0x1
     3a8: 450d         	li	a0, 0x3
     3aa: 00ac9063     	bne	s9, a0, 0x3aa <dse_is_nchwc_output_conv2_2_B64_preserved_channel_u3_m8_ld+0x3aa>
     3ae: 0d85         	addi	s11, s11, 0x1
     3b0: 450d         	li	a0, 0x3
     3b2: 00ad9063     	bne	s11, a0, 0x3b2 <dse_is_nchwc_output_conv2_2_B64_preserved_channel_u3_m8_ld+0x3b2>
     3b6: 70aa         	ld	ra, 0xa8(sp)
     3b8: 740a         	ld	s0, 0xa0(sp)
     3ba: 64ea         	ld	s1, 0x98(sp)
     3bc: 694a         	ld	s2, 0x90(sp)
     3be: 69aa         	ld	s3, 0x88(sp)
     3c0: 6a0a         	ld	s4, 0x80(sp)
     3c2: 7ae6         	ld	s5, 0x78(sp)
     3c4: 7b46         	ld	s6, 0x70(sp)
     3c6: 7ba6         	ld	s7, 0x68(sp)
     3c8: 7c06         	ld	s8, 0x60(sp)
     3ca: 6ce6         	ld	s9, 0x58(sp)
     3cc: 6d46         	ld	s10, 0x50(sp)
     3ce: 6da6         	ld	s11, 0x48(sp)
     3d0: 614d         	addi	sp, sp, 0xb0
     3d2: 8082         	ret
