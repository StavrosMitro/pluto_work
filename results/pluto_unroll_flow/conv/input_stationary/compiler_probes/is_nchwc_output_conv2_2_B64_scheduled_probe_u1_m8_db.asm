
/home/stavros/pluto_work/conv/input_stationary/compiler_probes/is_nchwc_output_conv2_2_B64_scheduled_probe_u1_m8_db.o:	file format elf64-littleriscv

Disassembly of section .text:

0000000000000000 <dse_is_nchwc_output_conv2_2_B64_scheduled_probe_u1_m8_db>:
       0: 712d         	addi	sp, sp, -0x120
       2: ee06         	sd	ra, 0x118(sp)
       4: ea22         	sd	s0, 0x110(sp)
       6: e626         	sd	s1, 0x108(sp)
       8: e24a         	sd	s2, 0x100(sp)
       a: fdce         	sd	s3, 0xf8(sp)
       c: f9d2         	sd	s4, 0xf0(sp)
       e: f5d6         	sd	s5, 0xe8(sp)
      10: f1da         	sd	s6, 0xe0(sp)
      12: edde         	sd	s7, 0xd8(sp)
      14: e9e2         	sd	s8, 0xd0(sp)
      16: e5e6         	sd	s9, 0xc8(sp)
      18: e1ea         	sd	s10, 0xc0(sp)
      1a: fd6e         	sd	s11, 0xb8(sp)
      1c: 4681         	li	a3, 0x0
      1e: 6509         	lui	a0, 0x2
      20: 00000337     	lui	t1, 0x0
      24: 00030313     	mv	t1, t1
      28: 45a5         	li	a1, 0x9
      2a: 484d         	li	a6, 0x13
      2c: 4795         	li	a5, 0x5
      2e: 02000713     	li	a4, 0x20
      32: 5005049b     	addiw	s1, a0, 0x500
      36: 00959413     	slli	s0, a1, 0x9
      3a: 00881513     	slli	a0, a6, 0x8
      3e: 07aa         	slli	a5, a5, 0xa
      40: 05aa         	slli	a1, a1, 0xa
      42: 0826         	slli	a6, a6, 0x9
      44: 10030a13     	addi	s4, t1, 0x100
      48: 20030993     	addi	s3, t1, 0x200
      4c: 00830fb3     	add	t6, t1, s0
      50: 00a30d33     	add	s10, t1, a0
      54: 00f30cb3     	add	s9, t1, a5
      58: 00b30c33     	add	s8, t1, a1
      5c: f0a6         	sd	s1, 0x60(sp)
      5e: 00930bb3     	add	s7, t1, s1
      62: 010308b3     	add	a7, t1, a6
      66: eca2         	sd	s0, 0x58(sp)
      68: 4781         	li	a5, 0x0
      6a: 028684b3     	mul	s1, a3, s0
      6e: 20048813     	addi	a6, s1, 0x200
      72: 10048293     	addi	t0, s1, 0x100
      76: 7606         	ld	a2, 0x60(sp)
      78: 00c48533     	add	a0, s1, a2
      7c: ed2a         	sd	a0, 0x98(sp)
      7e: 30048513     	addi	a0, s1, 0x300
      82: 00c805b3     	add	a1, a6, a2
      86: e52e         	sd	a1, 0x88(sp)
      88: 9616         	add	a2, a2, t0
      8a: e132         	sd	a2, 0x80(sp)
      8c: e92a         	sd	a0, 0x90(sp)
      8e: 9522         	add	a0, a0, s0
      90: fcaa         	sd	a0, 0x78(sp)
      92: f542         	sd	a6, 0xa8(sp)
      94: 9822         	add	a6, a6, s0
      96: f8c2         	sd	a6, 0x70(sp)
      98: f116         	sd	t0, 0xa0(sp)
      9a: 92a2         	add	t0, t0, s0
      9c: f496         	sd	t0, 0x68(sp)
      9e: 00168513     	addi	a0, a3, 0x1
      a2: e42a         	sd	a0, 0x8(sp)
      a4: ec46         	sd	a7, 0x18(sp)
      a6: f05e         	sd	s7, 0x20(sp)
      a8: f462         	sd	s8, 0x28(sp)
      aa: f866         	sd	s9, 0x30(sp)
      ac: fc6a         	sd	s10, 0x38(sp)
      ae: e0fe         	sd	t6, 0x40(sp)
      b0: e4ce         	sd	s3, 0x48(sp)
      b2: e8d2         	sd	s4, 0x50(sp)
      b4: e81a         	sd	t1, 0x10(sp)
      b6: 861a         	mv	a2, t1
      b8: 4b01         	li	s6, 0x0
      ba: 00879813     	slli	a6, a5, 0x8
      be: 62aa         	ld	t0, 0x88(sp)
      c0: 92c2         	add	t0, t0, a6
      c2: 608a         	ld	ra, 0x80(sp)
      c4: 90c2         	add	ra, ra, a6
      c6: 6dea         	ld	s11, 0x98(sp)
      c8: 9dc2         	add	s11, s11, a6
      ca: 7f66         	ld	t5, 0x78(sp)
      cc: 9f42         	add	t5, t5, a6
      ce: 7ec6         	ld	t4, 0x70(sp)
      d0: 9ec2         	add	t4, t4, a6
      d2: 7326         	ld	t1, 0x68(sp)
      d4: 9342         	add	t1, t1, a6
      d6: 63ca         	ld	t2, 0x90(sp)
      d8: 93c2         	add	t2, t2, a6
      da: 792a         	ld	s2, 0xa8(sp)
      dc: 9942         	add	s2, s2, a6
      de: 7e0a         	ld	t3, 0xa0(sp)
      e0: 9e42         	add	t3, t3, a6
      e2: 00000537     	lui	a0, 0x0
      e6: 00050513     	mv	a0, a0
      ea: 92aa         	add	t0, t0, a0
      ec: 90aa         	add	ra, ra, a0
      ee: 9daa         	add	s11, s11, a0
      f0: 9f2a         	add	t5, t5, a0
      f2: 9eaa         	add	t4, t4, a0
      f4: 932a         	add	t1, t1, a0
      f6: 93aa         	add	t2, t2, a0
      f8: 992a         	add	s2, s2, a0
      fa: 9e2a         	add	t3, t3, a0
      fc: 0785         	addi	a5, a5, 0x1
      fe: f93e         	sd	a5, 0xb0(sp)
     100: 4167053b     	subw	a0, a4, s6
     104: 002b1593     	slli	a1, s6, 0x2
     108: 0d3574d7     	vsetvli	s1, a0, e32, m8, ta, ma
     10c: 00000537     	lui	a0, 0x0
     110: 00050513     	mv	a0, a0
     114: 952e         	add	a0, a0, a1
     116: 02056807     	vle32.v	v16, (a0)
     11a: 00000537     	lui	a0, 0x0
     11e: 00050513     	mv	a0, a0
     122: 952e         	add	a0, a0, a1
     124: 8ab2         	mv	s5, a2
     126: 02056007     	vle32.v	v0, (a0)
     12a: 000aa787     	flw	fa5, 0x0(s5)
     12e: 0a91         	addi	s5, s5, 0x4
     130: b207d857     	vfmacc.vf	v16, fa5, v0
     134: 10050513     	addi	a0, a0, 0x100
     138: 01ca9063     	bne	s5, t3, 0x138 <dse_is_nchwc_output_conv2_2_B64_scheduled_probe_u1_m8_db+0x138>
     13c: 000007b7     	lui	a5, 0x0
     140: 00078793     	mv	a5, a5
     144: 97ae         	add	a5, a5, a1
     146: 6511         	lui	a0, 0x4
     148: 953e         	add	a0, a0, a5
     14a: 8452         	mv	s0, s4
     14c: 02056007     	vle32.v	v0, (a0)
     150: 00042787     	flw	fa5, 0x0(s0)
     154: 0411         	addi	s0, s0, 0x4
     156: b207d857     	vfmacc.vf	v16, fa5, v0
     15a: 10050513     	addi	a0, a0, 0x100
     15e: 01241063     	bne	s0, s2, 0x15e <dse_is_nchwc_output_conv2_2_B64_scheduled_probe_u1_m8_db+0x15e>
     162: 6521         	lui	a0, 0x8
     164: 953e         	add	a0, a0, a5
     166: 844e         	mv	s0, s3
     168: 02056007     	vle32.v	v0, (a0)
     16c: 00042787     	flw	fa5, 0x0(s0)
     170: 0411         	addi	s0, s0, 0x4
     172: b207d857     	vfmacc.vf	v16, fa5, v0
     176: 10050513     	addi	a0, a0, 0x100
     17a: 00741063     	bne	s0, t2, 0x17a <dse_is_nchwc_output_conv2_2_B64_scheduled_probe_u1_m8_db+0x17a>
     17e: 6531         	lui	a0, 0xc
     180: 953e         	add	a0, a0, a5
     182: 847e         	mv	s0, t6
     184: 02056007     	vle32.v	v0, (a0)
     188: 00042787     	flw	fa5, 0x0(s0)
     18c: 0411         	addi	s0, s0, 0x4
     18e: b207d857     	vfmacc.vf	v16, fa5, v0
     192: 10050513     	addi	a0, a0, 0x100
     196: 00641063     	bne	s0, t1, 0x196 <dse_is_nchwc_output_conv2_2_B64_scheduled_probe_u1_m8_db+0x196>
     19a: 6541         	lui	a0, 0x10
     19c: 953e         	add	a0, a0, a5
     19e: 846a         	mv	s0, s10
     1a0: 02056007     	vle32.v	v0, (a0)
     1a4: 00042787     	flw	fa5, 0x0(s0)
     1a8: 0411         	addi	s0, s0, 0x4
     1aa: b207d857     	vfmacc.vf	v16, fa5, v0
     1ae: 10050513     	addi	a0, a0, 0x100
     1b2: 01d41063     	bne	s0, t4, 0x1b2 <dse_is_nchwc_output_conv2_2_B64_scheduled_probe_u1_m8_db+0x1b2>
     1b6: 6551         	lui	a0, 0x14
     1b8: 953e         	add	a0, a0, a5
     1ba: 8466         	mv	s0, s9
     1bc: 02056007     	vle32.v	v0, (a0)
     1c0: 00042787     	flw	fa5, 0x0(s0)
     1c4: 0411         	addi	s0, s0, 0x4
     1c6: b207d857     	vfmacc.vf	v16, fa5, v0
     1ca: 10050513     	addi	a0, a0, 0x100
     1ce: 01e41063     	bne	s0, t5, 0x1ce <dse_is_nchwc_output_conv2_2_B64_scheduled_probe_u1_m8_db+0x1ce>
     1d2: 6561         	lui	a0, 0x18
     1d4: 953e         	add	a0, a0, a5
     1d6: 8462         	mv	s0, s8
     1d8: 02056007     	vle32.v	v0, (a0)
     1dc: 00042787     	flw	fa5, 0x0(s0)
     1e0: 0411         	addi	s0, s0, 0x4
     1e2: b207d857     	vfmacc.vf	v16, fa5, v0
     1e6: 10050513     	addi	a0, a0, 0x100
     1ea: 01b41063     	bne	s0, s11, 0x1ea <dse_is_nchwc_output_conv2_2_B64_scheduled_probe_u1_m8_db+0x1ea>
     1ee: 6571         	lui	a0, 0x1c
     1f0: 953e         	add	a0, a0, a5
     1f2: 845e         	mv	s0, s7
     1f4: 02056007     	vle32.v	v0, (a0)
     1f8: 00042787     	flw	fa5, 0x0(s0)
     1fc: 0411         	addi	s0, s0, 0x4
     1fe: b207d857     	vfmacc.vf	v16, fa5, v0
     202: 10050513     	addi	a0, a0, 0x100
     206: 00141063     	bne	s0, ra, 0x206 <dse_is_nchwc_output_conv2_2_B64_scheduled_probe_u1_m8_db+0x206>
     20a: 00020537     	lui	a0, 0x20
     20e: 97aa         	add	a5, a5, a0
     210: 8546         	mv	a0, a7
     212: 0207e007     	vle32.v	v0, (a5)
     216: 00052787     	flw	fa5, 0x0(a0)
     21a: 0511         	addi	a0, a0, 0x4
     21c: b207d857     	vfmacc.vf	v16, fa5, v0
     220: 10078793     	addi	a5, a5, 0x100
     224: 00551063     	bne	a0, t0, 0x224 <dse_is_nchwc_output_conv2_2_B64_scheduled_probe_u1_m8_db+0x224>
     228: 00c69513     	slli	a0, a3, 0xc
     22c: 000007b7     	lui	a5, 0x0
     230: 00078793     	mv	a5, a5
     234: 953e         	add	a0, a0, a5
     236: 95c2         	add	a1, a1, a6
     238: 952e         	add	a0, a0, a1
     23a: 02056827     	vse32.v	v16, (a0)
     23e: 009b0b3b     	addw	s6, s6, s1
     242: 00eb4063     	blt	s6, a4, 0x242 <dse_is_nchwc_output_conv2_2_B64_scheduled_probe_u1_m8_db+0x242>
     246: 10060613     	addi	a2, a2, 0x100
     24a: 100a0a13     	addi	s4, s4, 0x100
     24e: 10098993     	addi	s3, s3, 0x100
     252: 100f8f93     	addi	t6, t6, 0x100
     256: 100d0d13     	addi	s10, s10, 0x100
     25a: 100c8c93     	addi	s9, s9, 0x100
     25e: 100c0c13     	addi	s8, s8, 0x100
     262: 100b8b93     	addi	s7, s7, 0x100
     266: 10088893     	addi	a7, a7, 0x100
     26a: 4541         	li	a0, 0x10
     26c: 77ca         	ld	a5, 0xb0(sp)
     26e: 00a79063     	bne	a5, a0, 0x26e <dse_is_nchwc_output_conv2_2_B64_scheduled_probe_u1_m8_db+0x26e>
     272: 6466         	ld	s0, 0x58(sp)
     274: 6342         	ld	t1, 0x10(sp)
     276: 9322         	add	t1, t1, s0
     278: 6a46         	ld	s4, 0x50(sp)
     27a: 9a22         	add	s4, s4, s0
     27c: 69a6         	ld	s3, 0x48(sp)
     27e: 99a2         	add	s3, s3, s0
     280: 6f86         	ld	t6, 0x40(sp)
     282: 9fa2         	add	t6, t6, s0
     284: 7d62         	ld	s10, 0x38(sp)
     286: 9d22         	add	s10, s10, s0
     288: 7cc2         	ld	s9, 0x30(sp)
     28a: 9ca2         	add	s9, s9, s0
     28c: 7c22         	ld	s8, 0x28(sp)
     28e: 9c22         	add	s8, s8, s0
     290: 7b82         	ld	s7, 0x20(sp)
     292: 9ba2         	add	s7, s7, s0
     294: 68e2         	ld	a7, 0x18(sp)
     296: 98a2         	add	a7, a7, s0
     298: 65a2         	ld	a1, 0x8(sp)
     29a: 86ae         	mv	a3, a1
     29c: 4541         	li	a0, 0x10
     29e: 00a59063     	bne	a1, a0, 0x29e <dse_is_nchwc_output_conv2_2_B64_scheduled_probe_u1_m8_db+0x29e>
     2a2: 4681         	li	a3, 0x0
     2a4: 00000c37     	lui	s8, 0x0
     2a8: 000c0c13     	mv	s8, s8
     2ac: 48a5         	li	a7, 0x9
     2ae: 44cd         	li	s1, 0x13
     2b0: 4615         	li	a2, 0x5
     2b2: 6809         	lui	a6, 0x2
     2b4: 04000713     	li	a4, 0x40
     2b8: 00020eb7     	lui	t4, 0x20
     2bc: 00989793     	slli	a5, a7, 0x9
     2c0: 00849593     	slli	a1, s1, 0x8
     2c4: 062a         	slli	a2, a2, 0xa
     2c6: 08aa         	slli	a7, a7, 0xa
     2c8: 5008081b     	addiw	a6, a6, 0x500
     2cc: 00949293     	slli	t0, s1, 0x9
     2d0: 100c0313     	addi	t1, s8, 0x100
     2d4: 200c0b93     	addi	s7, s8, 0x200
     2d8: e03e         	sd	a5, 0x0(sp)
     2da: 00fc0b33     	add	s6, s8, a5
     2de: 00bc0a33     	add	s4, s8, a1
     2e2: 00cc03b3     	add	t2, s8, a2
     2e6: 011c00b3     	add	ra, s8, a7
     2ea: 010c0db3     	add	s11, s8, a6
     2ee: 005c0cb3     	add	s9, s8, t0
     2f2: 4781         	li	a5, 0x0
     2f4: 028684b3     	mul	s1, a3, s0
     2f8: 20048813     	addi	a6, s1, 0x200
     2fc: 10048893     	addi	a7, s1, 0x100
     300: 7606         	ld	a2, 0x60(sp)
     302: 00c48533     	add	a0, s1, a2
     306: ed2a         	sd	a0, 0x98(sp)
     308: 30048513     	addi	a0, s1, 0x300
     30c: 00c805b3     	add	a1, a6, a2
     310: e52e         	sd	a1, 0x88(sp)
     312: 9646         	add	a2, a2, a7
     314: e132         	sd	a2, 0x80(sp)
     316: e92a         	sd	a0, 0x90(sp)
     318: 9522         	add	a0, a0, s0
     31a: fcaa         	sd	a0, 0x78(sp)
     31c: f542         	sd	a6, 0xa8(sp)
     31e: 9822         	add	a6, a6, s0
     320: f8c2         	sd	a6, 0x70(sp)
     322: f146         	sd	a7, 0xa0(sp)
     324: 98a2         	add	a7, a7, s0
     326: f4c6         	sd	a7, 0x68(sp)
     328: 00168513     	addi	a0, a3, 0x1
     32c: e42a         	sd	a0, 0x8(sp)
     32e: ec66         	sd	s9, 0x18(sp)
     330: f06e         	sd	s11, 0x20(sp)
     332: f406         	sd	ra, 0x28(sp)
     334: f81e         	sd	t2, 0x30(sp)
     336: 861e         	mv	a2, t2
     338: fc52         	sd	s4, 0x38(sp)
     33a: e0da         	sd	s6, 0x40(sp)
     33c: e4de         	sd	s7, 0x48(sp)
     33e: e89a         	sd	t1, 0x50(sp)
     340: 889a         	mv	a7, t1
     342: e862         	sd	s8, 0x10(sp)
     344: 00879493     	slli	s1, a5, 0x8
     348: 0785         	addi	a5, a5, 0x1
     34a: f93e         	sd	a5, 0xb0(sp)
     34c: 62aa         	ld	t0, 0x88(sp)
     34e: 92a6         	add	t0, t0, s1
     350: 678a         	ld	a5, 0x80(sp)
     352: 97a6         	add	a5, a5, s1
     354: 6aea         	ld	s5, 0x98(sp)
     356: 9aa6         	add	s5, s5, s1
     358: 7866         	ld	a6, 0x78(sp)
     35a: 9826         	add	a6, a6, s1
     35c: 7546         	ld	a0, 0x70(sp)
     35e: 9526         	add	a0, a0, s1
     360: 79a6         	ld	s3, 0x68(sp)
     362: 99a6         	add	s3, s3, s1
     364: 6d4a         	ld	s10, 0x90(sp)
     366: 9d26         	add	s10, s10, s1
     368: 732a         	ld	t1, 0xa8(sp)
     36a: 9326         	add	t1, t1, s1
     36c: 738a         	ld	t2, 0xa0(sp)
     36e: 93a6         	add	t2, t2, s1
     370: 000005b7     	lui	a1, 0x0
     374: 00058593     	mv	a1, a1
     378: 92ae         	add	t0, t0, a1
     37a: 97ae         	add	a5, a5, a1
     37c: 9aae         	add	s5, s5, a1
     37e: 982e         	add	a6, a6, a1
     380: 952e         	add	a0, a0, a1
     382: 99ae         	add	s3, s3, a1
     384: 9d2e         	add	s10, s10, a1
     386: 932e         	add	t1, t1, a1
     388: 93ae         	add	t2, t2, a1
     38a: 02000e13     	li	t3, 0x20
     38e: 41c705bb     	subw	a1, a4, t3
     392: 002e1913     	slli	s2, t3, 0x2
     396: 0d35ff57     	vsetvli	t5, a1, e32, m8, ta, ma
     39a: 000005b7     	lui	a1, 0x0
     39e: 00058593     	mv	a1, a1
     3a2: 95ca         	add	a1, a1, s2
     3a4: 0205e807     	vle32.v	v16, (a1)
     3a8: 000005b7     	lui	a1, 0x0
     3ac: 00058593     	mv	a1, a1
     3b0: 95ca         	add	a1, a1, s2
     3b2: 8462         	mv	s0, s8
     3b4: 0205e007     	vle32.v	v0, (a1)
     3b8: 00042787     	flw	fa5, 0x0(s0)
     3bc: 0411         	addi	s0, s0, 0x4
     3be: b207d857     	vfmacc.vf	v16, fa5, v0
     3c2: 10058593     	addi	a1, a1, 0x100
     3c6: 00741063     	bne	s0, t2, 0x3c6 <dse_is_nchwc_output_conv2_2_B64_scheduled_probe_u1_m8_db+0x3c6>
     3ca: 00000fb7     	lui	t6, 0x0
     3ce: 000f8f93     	mv	t6, t6
     3d2: 9fca         	add	t6, t6, s2
     3d4: 6591         	lui	a1, 0x4
     3d6: 95fe         	add	a1, a1, t6
     3d8: 8446         	mv	s0, a7
     3da: 0205e007     	vle32.v	v0, (a1)
     3de: 00042787     	flw	fa5, 0x0(s0)
     3e2: 0411         	addi	s0, s0, 0x4
     3e4: b207d857     	vfmacc.vf	v16, fa5, v0
     3e8: 10058593     	addi	a1, a1, 0x100
     3ec: 00641063     	bne	s0, t1, 0x3ec <dse_is_nchwc_output_conv2_2_B64_scheduled_probe_u1_m8_db+0x3ec>
     3f0: 65a1         	lui	a1, 0x8
     3f2: 95fe         	add	a1, a1, t6
     3f4: 845e         	mv	s0, s7
     3f6: 0205e007     	vle32.v	v0, (a1)
     3fa: 00042787     	flw	fa5, 0x0(s0)
     3fe: 0411         	addi	s0, s0, 0x4
     400: b207d857     	vfmacc.vf	v16, fa5, v0
     404: 10058593     	addi	a1, a1, 0x100
     408: 01a41063     	bne	s0, s10, 0x408 <dse_is_nchwc_output_conv2_2_B64_scheduled_probe_u1_m8_db+0x408>
     40c: 65b1         	lui	a1, 0xc
     40e: 95fe         	add	a1, a1, t6
     410: 845a         	mv	s0, s6
     412: 0205e007     	vle32.v	v0, (a1)
     416: 00042787     	flw	fa5, 0x0(s0)
     41a: 0411         	addi	s0, s0, 0x4
     41c: b207d857     	vfmacc.vf	v16, fa5, v0
     420: 10058593     	addi	a1, a1, 0x100
     424: 01341063     	bne	s0, s3, 0x424 <dse_is_nchwc_output_conv2_2_B64_scheduled_probe_u1_m8_db+0x424>
     428: 65c1         	lui	a1, 0x10
     42a: 95fe         	add	a1, a1, t6
     42c: 8452         	mv	s0, s4
     42e: 0205e007     	vle32.v	v0, (a1)
     432: 00042787     	flw	fa5, 0x0(s0)
     436: 0411         	addi	s0, s0, 0x4
     438: b207d857     	vfmacc.vf	v16, fa5, v0
     43c: 10058593     	addi	a1, a1, 0x100
     440: 00a41063     	bne	s0, a0, 0x440 <dse_is_nchwc_output_conv2_2_B64_scheduled_probe_u1_m8_db+0x440>
     444: 65d1         	lui	a1, 0x14
     446: 95fe         	add	a1, a1, t6
     448: 8432         	mv	s0, a2
     44a: 0205e007     	vle32.v	v0, (a1)
     44e: 00042787     	flw	fa5, 0x0(s0)
     452: 0411         	addi	s0, s0, 0x4
     454: b207d857     	vfmacc.vf	v16, fa5, v0
     458: 10058593     	addi	a1, a1, 0x100
     45c: 01041063     	bne	s0, a6, 0x45c <dse_is_nchwc_output_conv2_2_B64_scheduled_probe_u1_m8_db+0x45c>
     460: 65e1         	lui	a1, 0x18
     462: 95fe         	add	a1, a1, t6
     464: 8406         	mv	s0, ra
     466: 0205e007     	vle32.v	v0, (a1)
     46a: 00042787     	flw	fa5, 0x0(s0)
     46e: 0411         	addi	s0, s0, 0x4
     470: b207d857     	vfmacc.vf	v16, fa5, v0
     474: 10058593     	addi	a1, a1, 0x100
     478: 01541063     	bne	s0, s5, 0x478 <dse_is_nchwc_output_conv2_2_B64_scheduled_probe_u1_m8_db+0x478>
     47c: 65f1         	lui	a1, 0x1c
     47e: 95fe         	add	a1, a1, t6
     480: 846e         	mv	s0, s11
     482: 0205e007     	vle32.v	v0, (a1)
     486: 00042787     	flw	fa5, 0x0(s0)
     48a: 0411         	addi	s0, s0, 0x4
     48c: b207d857     	vfmacc.vf	v16, fa5, v0
     490: 10058593     	addi	a1, a1, 0x100
     494: 00f41063     	bne	s0, a5, 0x494 <dse_is_nchwc_output_conv2_2_B64_scheduled_probe_u1_m8_db+0x494>
     498: 9ff6         	add	t6, t6, t4
     49a: 85e6         	mv	a1, s9
     49c: 020fe007     	vle32.v	v0, (t6)
     4a0: 0005a787     	flw	fa5, 0x0(a1)
     4a4: 0591         	addi	a1, a1, 0x4
     4a6: b207d857     	vfmacc.vf	v16, fa5, v0
     4aa: 100f8f93     	addi	t6, t6, 0x100
     4ae: 00559063     	bne	a1, t0, 0x4ae <dse_is_nchwc_output_conv2_2_B64_scheduled_probe_u1_m8_db+0x4ae>
     4b2: 00c69593     	slli	a1, a3, 0xc
     4b6: 00000437     	lui	s0, 0x0
     4ba: 00040413     	mv	s0, s0
     4be: 95a2         	add	a1, a1, s0
     4c0: 9926         	add	s2, s2, s1
     4c2: 95ca         	add	a1, a1, s2
     4c4: 0205e827     	vse32.v	v16, (a1)
     4c8: 01ee0e3b     	addw	t3, t3, t5
     4cc: 00ee4063     	blt	t3, a4, 0x4cc <dse_is_nchwc_output_conv2_2_B64_scheduled_probe_u1_m8_db+0x4cc>
     4d0: 100c0c13     	addi	s8, s8, 0x100
     4d4: 10088893     	addi	a7, a7, 0x100
     4d8: 100b8b93     	addi	s7, s7, 0x100
     4dc: 100b0b13     	addi	s6, s6, 0x100
     4e0: 100a0a13     	addi	s4, s4, 0x100
     4e4: 10060613     	addi	a2, a2, 0x100
     4e8: 10008093     	addi	ra, ra, 0x100
     4ec: 100d8d93     	addi	s11, s11, 0x100
     4f0: 100c8c93     	addi	s9, s9, 0x100
     4f4: 4541         	li	a0, 0x10
     4f6: 77ca         	ld	a5, 0xb0(sp)
     4f8: 00a79063     	bne	a5, a0, 0x4f8 <dse_is_nchwc_output_conv2_2_B64_scheduled_probe_u1_m8_db+0x4f8>
     4fc: 6502         	ld	a0, 0x0(sp)
     4fe: 6c42         	ld	s8, 0x10(sp)
     500: 9c2a         	add	s8, s8, a0
     502: 6346         	ld	t1, 0x50(sp)
     504: 932a         	add	t1, t1, a0
     506: 6ba6         	ld	s7, 0x48(sp)
     508: 9baa         	add	s7, s7, a0
     50a: 6b06         	ld	s6, 0x40(sp)
     50c: 9b2a         	add	s6, s6, a0
     50e: 7a62         	ld	s4, 0x38(sp)
     510: 9a2a         	add	s4, s4, a0
     512: 73c2         	ld	t2, 0x30(sp)
     514: 93aa         	add	t2, t2, a0
     516: 70a2         	ld	ra, 0x28(sp)
     518: 90aa         	add	ra, ra, a0
     51a: 7d82         	ld	s11, 0x20(sp)
     51c: 9daa         	add	s11, s11, a0
     51e: 6ce2         	ld	s9, 0x18(sp)
     520: 9caa         	add	s9, s9, a0
     522: 65a2         	ld	a1, 0x8(sp)
     524: 86ae         	mv	a3, a1
     526: 6466         	ld	s0, 0x58(sp)
     528: 4541         	li	a0, 0x10
     52a: 00a59063     	bne	a1, a0, 0x52a <dse_is_nchwc_output_conv2_2_B64_scheduled_probe_u1_m8_db+0x52a>
     52e: 60f2         	ld	ra, 0x118(sp)
     530: 6452         	ld	s0, 0x110(sp)
     532: 64b2         	ld	s1, 0x108(sp)
     534: 6912         	ld	s2, 0x100(sp)
     536: 79ee         	ld	s3, 0xf8(sp)
     538: 7a4e         	ld	s4, 0xf0(sp)
     53a: 7aae         	ld	s5, 0xe8(sp)
     53c: 7b0e         	ld	s6, 0xe0(sp)
     53e: 6bee         	ld	s7, 0xd8(sp)
     540: 6c4e         	ld	s8, 0xd0(sp)
     542: 6cae         	ld	s9, 0xc8(sp)
     544: 6d0e         	ld	s10, 0xc0(sp)
     546: 7dea         	ld	s11, 0xb8(sp)
     548: 6115         	addi	sp, sp, 0x120
     54a: 8082         	ret
