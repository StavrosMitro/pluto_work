
/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/artifacts/fc/fc1_update_policies_20261114/fpga/vector_aware/m2.o:	file format elf64-littleriscv

Disassembly of section .text.fc1_update_kernel:

0000000000000000 <fc1_update_kernel>:
       0: 1141         	addi	sp, sp, -0x10
       2: e422         	sd	s0, 0x8(sp)
       4: e026         	sd	s1, 0x0(sp)

0000000000000006 <.Lpcrel_hi0>:
       6: 00000517     	auipc	a0, 0x0
       a: 000202b7     	lui	t0, 0x20

000000000000000e <.Lpcrel_hi1>:
       e: 00000617     	auipc	a2, 0x0

0000000000000012 <.Lpcrel_hi2>:
      12: 00000697     	auipc	a3, 0x0

0000000000000016 <.Lpcrel_hi3>:
      16: 00000717     	auipc	a4, 0x0

000000000000001a <.Lpcrel_hi4>:
      1a: 00000817     	auipc	a6, 0x0
      1e: 00052787     	flw	fa5, 0x0(a0)
      22: 0d12f5d7     	vsetvli	a1, t0, e32, m2, ta, ma
      26: 00060f13     	mv	t5, a2
      2a: 00068e93     	mv	t4, a3
      2e: 00070e13     	mv	t3, a4
      32: 02b2f3b3     	remu	t2, t0, a1
      36: 407287b3     	sub	a5, t0, t2

000000000000003a <.Lpcrel_hi5>:
      3a: 00000897     	auipc	a7, 0x0
      3e: 08538063     	beq	t2, t0, 0xbe <.Lpcrel_hi5+0x84>
      42: 4601         	li	a2, 0x0
      44: 4f81         	li	t6, 0x0
      46: 00082707     	flw	fa4, 0x0(a6)
      4a: 0008a687     	flw	fa3, 0x0(a7)
      4e: bf8006b7     	lui	a3, 0xbf800
      52: f0068653     	fmv.w.x	fa2, a3
      56: 3f8006b7     	lui	a3, 0x3f800
      5a: f00685d3     	fmv.w.x	fa1, a3
      5e: 4341         	li	t1, 0x10
      60: 4681         	li	a3, 0x0
      62: 00d60733     	add	a4, a2, a3
      66: 03769513     	slli	a0, a3, 0x37
      6a: 8325         	srli	a4, a4, 0x9
      6c: 9155         	srli	a0, a0, 0x35
      6e: 072e         	slli	a4, a4, 0xb
      70: 00af0433     	add	s0, t5, a0
      74: 00ae84b3     	add	s1, t4, a0
      78: 9572         	add	a0, a0, t3
      7a: 943a         	add	s0, s0, a4
      7c: 94ba         	add	s1, s1, a4
      7e: 953a         	add	a0, a0, a4
      80: 0204e407     	vle32.v	v8, (s1)
      84: 02056807     	vle32.v	v16, (a0)
      88: 02046c07     	vle32.v	v24, (s0)
      8c: b3875857     	vfmacc.vf	v16, fa4, v24
      90: 9286d457     	vfmul.vf	v8, v8, fa3
      94: bf07d457     	vfnmsac.vf	v8, fa5, v16
      98: 1a865457     	vfmax.vf	v8, v8, fa2
      9c: 1285d457     	vfmin.vf	v8, v8, fa1
      a0: 03841c57     	vfadd.vv	v24, v24, v8
      a4: 0204e427     	vse32.v	v8, (s1)
      a8: 02046c27     	vse32.v	v24, (s0)
      ac: 96ae         	add	a3, a3, a1
      ae: faf6eae3     	bltu	a3, a5, 0x62 <.Lpcrel_hi5+0x28>
      b2: 0f85         	addi	t6, t6, 0x1
      b4: 9616         	add	a2, a2, t0
      b6: fa6f95e3     	bne	t6, t1, 0x60 <.Lpcrel_hi5+0x26>
      ba: 48038e63     	beqz	t2, 0x556 <.Lpcrel_hi5+0x51c>
      be: 0d13f557     	vsetvli	a0, t2, e32, m2, ta, ma
      c2: 1ff7f713     	andi	a4, a5, 0x1ff
      c6: 0097d513     	srli	a0, a5, 0x9
      ca: 00082707     	flw	fa4, 0x0(a6)
      ce: 0008a687     	flw	fa3, 0x0(a7)
      d2: bf8005b7     	lui	a1, 0xbf800
      d6: 3f800637     	lui	a2, 0x3f800
      da: 000406b7     	lui	a3, 0x40
      de: 000607b7     	lui	a5, 0x60
      e2: 00080837     	lui	a6, 0x80
      e6: 052e         	slli	a0, a0, 0xb
      e8: 070a         	slli	a4, a4, 0x2
      ea: f0058653     	fmv.w.x	fa2, a1
      ee: f00605d3     	fmv.w.x	fa1, a2
      f2: 00af05b3     	add	a1, t5, a0
      f6: 00ae8633     	add	a2, t4, a0
      fa: 9572         	add	a0, a0, t3
      fc: 95ba         	add	a1, a1, a4
      fe: 963a         	add	a2, a2, a4
     100: 953a         	add	a0, a0, a4
     102: 02066407     	vle32.v	v8, (a2)
     106: 02056807     	vle32.v	v16, (a0)
     10a: 0205ec07     	vle32.v	v24, (a1)
     10e: b3875857     	vfmacc.vf	v16, fa4, v24
     112: 9286d457     	vfmul.vf	v8, v8, fa3
     116: bf07d457     	vfnmsac.vf	v8, fa5, v16
     11a: 1a865457     	vfmax.vf	v8, v8, fa2
     11e: 1285d457     	vfmin.vf	v8, v8, fa1
     122: 03841c57     	vfadd.vv	v24, v24, v8
     126: 02066427     	vse32.v	v8, (a2)
     12a: 0205ec27     	vse32.v	v24, (a1)
     12e: 000a0337     	lui	t1, 0xa0
     132: 40768533     	sub	a0, a3, t2
     136: 8125         	srli	a0, a0, 0x9
     138: 052e         	slli	a0, a0, 0xb
     13a: 00af05b3     	add	a1, t5, a0
     13e: 00ae8633     	add	a2, t4, a0
     142: 9572         	add	a0, a0, t3
     144: 95ba         	add	a1, a1, a4
     146: 963a         	add	a2, a2, a4
     148: 953a         	add	a0, a0, a4
     14a: 02066407     	vle32.v	v8, (a2)
     14e: 02056807     	vle32.v	v16, (a0)
     152: 0205ec07     	vle32.v	v24, (a1)
     156: b3875857     	vfmacc.vf	v16, fa4, v24
     15a: 9286d457     	vfmul.vf	v8, v8, fa3
     15e: bf07d457     	vfnmsac.vf	v8, fa5, v16
     162: 1a865457     	vfmax.vf	v8, v8, fa2
     166: 1285d457     	vfmin.vf	v8, v8, fa1
     16a: 03841c57     	vfadd.vv	v24, v24, v8
     16e: 02066427     	vse32.v	v8, (a2)
     172: 0205ec27     	vse32.v	v24, (a1)
     176: 000c08b7     	lui	a7, 0xc0
     17a: 40778533     	sub	a0, a5, t2
     17e: 8125         	srli	a0, a0, 0x9
     180: 052e         	slli	a0, a0, 0xb
     182: 00af05b3     	add	a1, t5, a0
     186: 00ae8633     	add	a2, t4, a0
     18a: 9572         	add	a0, a0, t3
     18c: 95ba         	add	a1, a1, a4
     18e: 963a         	add	a2, a2, a4
     190: 953a         	add	a0, a0, a4
     192: 02066407     	vle32.v	v8, (a2)
     196: 02056807     	vle32.v	v16, (a0)
     19a: 0205ec07     	vle32.v	v24, (a1)
     19e: b3875857     	vfmacc.vf	v16, fa4, v24
     1a2: 9286d457     	vfmul.vf	v8, v8, fa3
     1a6: bf07d457     	vfnmsac.vf	v8, fa5, v16
     1aa: 1a865457     	vfmax.vf	v8, v8, fa2
     1ae: 1285d457     	vfmin.vf	v8, v8, fa1
     1b2: 03841c57     	vfadd.vv	v24, v24, v8
     1b6: 02066427     	vse32.v	v8, (a2)
     1ba: 0205ec27     	vse32.v	v24, (a1)
     1be: 000e02b7     	lui	t0, 0xe0
     1c2: 40780533     	sub	a0, a6, t2
     1c6: 8125         	srli	a0, a0, 0x9
     1c8: 052e         	slli	a0, a0, 0xb
     1ca: 00af05b3     	add	a1, t5, a0
     1ce: 00ae8633     	add	a2, t4, a0
     1d2: 9572         	add	a0, a0, t3
     1d4: 95ba         	add	a1, a1, a4
     1d6: 963a         	add	a2, a2, a4
     1d8: 953a         	add	a0, a0, a4
     1da: 02066407     	vle32.v	v8, (a2)
     1de: 02056807     	vle32.v	v16, (a0)
     1e2: 0205ec07     	vle32.v	v24, (a1)
     1e6: b3875857     	vfmacc.vf	v16, fa4, v24
     1ea: 9286d457     	vfmul.vf	v8, v8, fa3
     1ee: bf07d457     	vfnmsac.vf	v8, fa5, v16
     1f2: 1a865457     	vfmax.vf	v8, v8, fa2
     1f6: 1285d457     	vfmin.vf	v8, v8, fa1
     1fa: 03841c57     	vfadd.vv	v24, v24, v8
     1fe: 02066427     	vse32.v	v8, (a2)
     202: 0205ec27     	vse32.v	v24, (a1)
     206: 00100837     	lui	a6, 0x100
     20a: 40730533     	sub	a0, t1, t2
     20e: 8125         	srli	a0, a0, 0x9
     210: 052e         	slli	a0, a0, 0xb
     212: 00af05b3     	add	a1, t5, a0
     216: 00ae8633     	add	a2, t4, a0
     21a: 9572         	add	a0, a0, t3
     21c: 95ba         	add	a1, a1, a4
     21e: 963a         	add	a2, a2, a4
     220: 953a         	add	a0, a0, a4
     222: 02066407     	vle32.v	v8, (a2)
     226: 02056807     	vle32.v	v16, (a0)
     22a: 0205ec07     	vle32.v	v24, (a1)
     22e: b3875857     	vfmacc.vf	v16, fa4, v24
     232: 9286d457     	vfmul.vf	v8, v8, fa3
     236: bf07d457     	vfnmsac.vf	v8, fa5, v16
     23a: 1a865457     	vfmax.vf	v8, v8, fa2
     23e: 1285d457     	vfmin.vf	v8, v8, fa1
     242: 03841c57     	vfadd.vv	v24, v24, v8
     246: 02066427     	vse32.v	v8, (a2)
     24a: 0205ec27     	vse32.v	v24, (a1)
     24e: 001207b7     	lui	a5, 0x120
     252: 40788533     	sub	a0, a7, t2
     256: 8125         	srli	a0, a0, 0x9
     258: 052e         	slli	a0, a0, 0xb
     25a: 00af05b3     	add	a1, t5, a0
     25e: 00ae8633     	add	a2, t4, a0
     262: 9572         	add	a0, a0, t3
     264: 95ba         	add	a1, a1, a4
     266: 963a         	add	a2, a2, a4
     268: 953a         	add	a0, a0, a4
     26a: 02066407     	vle32.v	v8, (a2)
     26e: 02056807     	vle32.v	v16, (a0)
     272: 0205ec07     	vle32.v	v24, (a1)
     276: b3875857     	vfmacc.vf	v16, fa4, v24
     27a: 9286d457     	vfmul.vf	v8, v8, fa3
     27e: bf07d457     	vfnmsac.vf	v8, fa5, v16
     282: 1a865457     	vfmax.vf	v8, v8, fa2
     286: 1285d457     	vfmin.vf	v8, v8, fa1
     28a: 03841c57     	vfadd.vv	v24, v24, v8
     28e: 02066427     	vse32.v	v8, (a2)
     292: 0205ec27     	vse32.v	v24, (a1)
     296: 001408b7     	lui	a7, 0x140
     29a: 40728533     	sub	a0, t0, t2
     29e: 8125         	srli	a0, a0, 0x9
     2a0: 052e         	slli	a0, a0, 0xb
     2a2: 00af05b3     	add	a1, t5, a0
     2a6: 00ae8633     	add	a2, t4, a0
     2aa: 9572         	add	a0, a0, t3
     2ac: 95ba         	add	a1, a1, a4
     2ae: 963a         	add	a2, a2, a4
     2b0: 953a         	add	a0, a0, a4
     2b2: 02066407     	vle32.v	v8, (a2)
     2b6: 02056807     	vle32.v	v16, (a0)
     2ba: 0205ec07     	vle32.v	v24, (a1)
     2be: b3875857     	vfmacc.vf	v16, fa4, v24
     2c2: 9286d457     	vfmul.vf	v8, v8, fa3
     2c6: bf07d457     	vfnmsac.vf	v8, fa5, v16
     2ca: 1a865457     	vfmax.vf	v8, v8, fa2
     2ce: 1285d457     	vfmin.vf	v8, v8, fa1
     2d2: 03841c57     	vfadd.vv	v24, v24, v8
     2d6: 02066427     	vse32.v	v8, (a2)
     2da: 0205ec27     	vse32.v	v24, (a1)
     2de: 001602b7     	lui	t0, 0x160
     2e2: 40780533     	sub	a0, a6, t2
     2e6: 8125         	srli	a0, a0, 0x9
     2e8: 052e         	slli	a0, a0, 0xb
     2ea: 00af05b3     	add	a1, t5, a0
     2ee: 00ae8633     	add	a2, t4, a0
     2f2: 9572         	add	a0, a0, t3
     2f4: 95ba         	add	a1, a1, a4
     2f6: 963a         	add	a2, a2, a4
     2f8: 953a         	add	a0, a0, a4
     2fa: 02066407     	vle32.v	v8, (a2)
     2fe: 02056807     	vle32.v	v16, (a0)
     302: 0205ec07     	vle32.v	v24, (a1)
     306: b3875857     	vfmacc.vf	v16, fa4, v24
     30a: 9286d457     	vfmul.vf	v8, v8, fa3
     30e: bf07d457     	vfnmsac.vf	v8, fa5, v16
     312: 1a865457     	vfmax.vf	v8, v8, fa2
     316: 1285d457     	vfmin.vf	v8, v8, fa1
     31a: 03841c57     	vfadd.vv	v24, v24, v8
     31e: 02066427     	vse32.v	v8, (a2)
     322: 0205ec27     	vse32.v	v24, (a1)
     326: 00180837     	lui	a6, 0x180
     32a: 40778533     	sub	a0, a5, t2
     32e: 8125         	srli	a0, a0, 0x9
     330: 052e         	slli	a0, a0, 0xb
     332: 00af05b3     	add	a1, t5, a0
     336: 00ae8633     	add	a2, t4, a0
     33a: 9572         	add	a0, a0, t3
     33c: 95ba         	add	a1, a1, a4
     33e: 963a         	add	a2, a2, a4
     340: 953a         	add	a0, a0, a4
     342: 02066407     	vle32.v	v8, (a2)
     346: 02056807     	vle32.v	v16, (a0)
     34a: 0205ec07     	vle32.v	v24, (a1)
     34e: b3875857     	vfmacc.vf	v16, fa4, v24
     352: 9286d457     	vfmul.vf	v8, v8, fa3
     356: bf07d457     	vfnmsac.vf	v8, fa5, v16
     35a: 1a865457     	vfmax.vf	v8, v8, fa2
     35e: 1285d457     	vfmin.vf	v8, v8, fa1
     362: 03841c57     	vfadd.vv	v24, v24, v8
     366: 02066427     	vse32.v	v8, (a2)
     36a: 0205ec27     	vse32.v	v24, (a1)
     36e: 001a07b7     	lui	a5, 0x1a0
     372: 40788533     	sub	a0, a7, t2
     376: 8125         	srli	a0, a0, 0x9
     378: 052e         	slli	a0, a0, 0xb
     37a: 00af05b3     	add	a1, t5, a0
     37e: 00ae8633     	add	a2, t4, a0
     382: 9572         	add	a0, a0, t3
     384: 95ba         	add	a1, a1, a4
     386: 963a         	add	a2, a2, a4
     388: 953a         	add	a0, a0, a4
     38a: 02066407     	vle32.v	v8, (a2)
     38e: 02056807     	vle32.v	v16, (a0)
     392: 0205ec07     	vle32.v	v24, (a1)
     396: b3875857     	vfmacc.vf	v16, fa4, v24
     39a: 9286d457     	vfmul.vf	v8, v8, fa3
     39e: bf07d457     	vfnmsac.vf	v8, fa5, v16
     3a2: 1a865457     	vfmax.vf	v8, v8, fa2
     3a6: 1285d457     	vfmin.vf	v8, v8, fa1
     3aa: 03841c57     	vfadd.vv	v24, v24, v8
     3ae: 02066427     	vse32.v	v8, (a2)
     3b2: 0205ec27     	vse32.v	v24, (a1)
     3b6: 001c0537     	lui	a0, 0x1c0
     3ba: 407285b3     	sub	a1, t0, t2
     3be: 81a5         	srli	a1, a1, 0x9
     3c0: 05ae         	slli	a1, a1, 0xb
     3c2: 00bf0633     	add	a2, t5, a1
     3c6: 00be86b3     	add	a3, t4, a1
     3ca: 95f2         	add	a1, a1, t3
     3cc: 963a         	add	a2, a2, a4
     3ce: 96ba         	add	a3, a3, a4
     3d0: 95ba         	add	a1, a1, a4
     3d2: 0206e407     	vle32.v	v8, (a3)
     3d6: 0205e807     	vle32.v	v16, (a1)
     3da: 02066c07     	vle32.v	v24, (a2)
     3de: b3875857     	vfmacc.vf	v16, fa4, v24
     3e2: 9286d457     	vfmul.vf	v8, v8, fa3
     3e6: bf07d457     	vfnmsac.vf	v8, fa5, v16
     3ea: 1a865457     	vfmax.vf	v8, v8, fa2
     3ee: 1285d457     	vfmin.vf	v8, v8, fa1
     3f2: 03841c57     	vfadd.vv	v24, v24, v8
     3f6: 0206e427     	vse32.v	v8, (a3)
     3fa: 02066c27     	vse32.v	v24, (a2)
     3fe: 001e05b7     	lui	a1, 0x1e0
     402: 00200637     	lui	a2, 0x200
     406: 407806b3     	sub	a3, a6, t2
     40a: 407787b3     	sub	a5, a5, t2
     40e: 40750533     	sub	a0, a0, t2
     412: 407585b3     	sub	a1, a1, t2
     416: 40760633     	sub	a2, a2, t2
     41a: 82a5         	srli	a3, a3, 0x9
     41c: 83a5         	srli	a5, a5, 0x9
     41e: 8125         	srli	a0, a0, 0x9
     420: 81a5         	srli	a1, a1, 0x9
     422: 8225         	srli	a2, a2, 0x9
     424: 06ae         	slli	a3, a3, 0xb
     426: 07ae         	slli	a5, a5, 0xb
     428: 052e         	slli	a0, a0, 0xb
     42a: 05ae         	slli	a1, a1, 0xb
     42c: 062e         	slli	a2, a2, 0xb
     42e: 00df04b3     	add	s1, t5, a3
     432: 00de8433     	add	s0, t4, a3
     436: 96f2         	add	a3, a3, t3
     438: 94ba         	add	s1, s1, a4
     43a: 943a         	add	s0, s0, a4
     43c: 96ba         	add	a3, a3, a4
     43e: 02046407     	vle32.v	v8, (s0)
     442: 0206e807     	vle32.v	v16, (a3)
     446: 0204ec07     	vle32.v	v24, (s1)
     44a: b3875857     	vfmacc.vf	v16, fa4, v24
     44e: 9286d457     	vfmul.vf	v8, v8, fa3
     452: bf07d457     	vfnmsac.vf	v8, fa5, v16
     456: 1a865457     	vfmax.vf	v8, v8, fa2
     45a: 1285d457     	vfmin.vf	v8, v8, fa1
     45e: 03841c57     	vfadd.vv	v24, v24, v8
     462: 02046427     	vse32.v	v8, (s0)
     466: 0204ec27     	vse32.v	v24, (s1)
     46a: 00ff06b3     	add	a3, t5, a5
     46e: 00fe84b3     	add	s1, t4, a5
     472: 97f2         	add	a5, a5, t3
     474: 00af0433     	add	s0, t5, a0
     478: 96ba         	add	a3, a3, a4
     47a: 94ba         	add	s1, s1, a4
     47c: 97ba         	add	a5, a5, a4
     47e: 0204e407     	vle32.v	v8, (s1)
     482: 0207e807     	vle32.v	v16, (a5)
     486: 0206ec07     	vle32.v	v24, (a3)
     48a: b3875857     	vfmacc.vf	v16, fa4, v24
     48e: 9286d457     	vfmul.vf	v8, v8, fa3
     492: bf07d457     	vfnmsac.vf	v8, fa5, v16
     496: 1a865457     	vfmax.vf	v8, v8, fa2
     49a: 1285d457     	vfmin.vf	v8, v8, fa1
     49e: 03841c57     	vfadd.vv	v24, v24, v8
     4a2: 0204e427     	vse32.v	v8, (s1)
     4a6: 0206ec27     	vse32.v	v24, (a3)
     4aa: 00ae86b3     	add	a3, t4, a0
     4ae: 9572         	add	a0, a0, t3
     4b0: 00bf07b3     	add	a5, t5, a1
     4b4: 00be84b3     	add	s1, t4, a1
     4b8: 95f2         	add	a1, a1, t3
     4ba: 9f32         	add	t5, t5, a2
     4bc: 9eb2         	add	t4, t4, a2
     4be: 9672         	add	a2, a2, t3
     4c0: 943a         	add	s0, s0, a4
     4c2: 96ba         	add	a3, a3, a4
     4c4: 953a         	add	a0, a0, a4
     4c6: 97ba         	add	a5, a5, a4
     4c8: 94ba         	add	s1, s1, a4
     4ca: 95ba         	add	a1, a1, a4
     4cc: 9f3a         	add	t5, t5, a4
     4ce: 9eba         	add	t4, t4, a4
     4d0: 0206e407     	vle32.v	v8, (a3)
     4d4: 02056807     	vle32.v	v16, (a0)
     4d8: 02046c07     	vle32.v	v24, (s0)
     4dc: b3875857     	vfmacc.vf	v16, fa4, v24
     4e0: 9286d457     	vfmul.vf	v8, v8, fa3
     4e4: bf07d457     	vfnmsac.vf	v8, fa5, v16
     4e8: 1a865457     	vfmax.vf	v8, v8, fa2
     4ec: 1285d457     	vfmin.vf	v8, v8, fa1
     4f0: 03841c57     	vfadd.vv	v24, v24, v8
     4f4: 0206e427     	vse32.v	v8, (a3)
     4f8: 02046c27     	vse32.v	v24, (s0)
     4fc: 0204e407     	vle32.v	v8, (s1)
     500: 0205e807     	vle32.v	v16, (a1)
     504: 0207ec07     	vle32.v	v24, (a5)
     508: b3875857     	vfmacc.vf	v16, fa4, v24
     50c: 9286d457     	vfmul.vf	v8, v8, fa3
     510: bf07d457     	vfnmsac.vf	v8, fa5, v16
     514: 1a865457     	vfmax.vf	v8, v8, fa2
     518: 1285d457     	vfmin.vf	v8, v8, fa1
     51c: 03841c57     	vfadd.vv	v24, v24, v8
     520: 0204e427     	vse32.v	v8, (s1)
     524: 0207ec27     	vse32.v	v24, (a5)
     528: 963a         	add	a2, a2, a4
     52a: 020ee407     	vle32.v	v8, (t4)
     52e: 02066807     	vle32.v	v16, (a2)
     532: 020f6c07     	vle32.v	v24, (t5)
     536: b3875857     	vfmacc.vf	v16, fa4, v24
     53a: 9286d457     	vfmul.vf	v8, v8, fa3
     53e: bf07d457     	vfnmsac.vf	v8, fa5, v16
     542: 1a865457     	vfmax.vf	v8, v8, fa2
     546: 1285d457     	vfmin.vf	v8, v8, fa1
     54a: 03841c57     	vfadd.vv	v24, v24, v8
     54e: 020ee427     	vse32.v	v8, (t4)
     552: 020f6c27     	vse32.v	v24, (t5)
     556: 6422         	ld	s0, 0x8(sp)
     558: 6482         	ld	s1, 0x0(sp)
     55a: 0141         	addi	sp, sp, 0x10
     55c: 8082         	ret
