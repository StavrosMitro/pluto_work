
/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/artifacts/fc/fc1_update_policies_20261114/fpga/cache_first/m2.o:	file format elf64-littleriscv

Disassembly of section .text.fc1_update_kernel:

0000000000000000 <fc1_update_kernel>:
       0: 7179         	addi	sp, sp, -0x30
       2: f422         	sd	s0, 0x28(sp)
       4: f026         	sd	s1, 0x20(sp)
       6: ec4a         	sd	s2, 0x18(sp)
       8: e84e         	sd	s3, 0x10(sp)
       a: e452         	sd	s4, 0x8(sp)
       c: e056         	sd	s5, 0x0(sp)

000000000000000e <.Lpcrel_hi0>:
       e: 00000517     	auipc	a0, 0x0
      12: 02000593     	li	a1, 0x20
      16: 00052787     	flw	fa5, 0x0(a0)
      1a: 0d15f6d7     	vsetvli	a3, a1, e32, m2, ta, ma

000000000000001e <.Lpcrel_hi1>:
      1e: 00000817     	auipc	a6, 0x0
      22: 02d5f2b3     	remu	t0, a1, a3
      26: 40558533     	sub	a0, a1, t0

000000000000002a <.Lpcrel_hi2>:
      2a: 00000897     	auipc	a7, 0x0
      2e: 0ab28663     	beq	t0, a1, 0xda <.Lpcrel_hi5+0x9e>
      32: 4301         	li	t1, 0x0

0000000000000034 <.Lpcrel_hi3>:
      34: 00000597     	auipc	a1, 0x0

0000000000000038 <.Lpcrel_hi4>:
      38: 00000617     	auipc	a2, 0x0

000000000000003c <.Lpcrel_hi5>:
      3c: 00000797     	auipc	a5, 0x0
      40: 00269713     	slli	a4, a3, 0x2
      44: 00082707     	flw	fa4, 0x0(a6)
      48: 0008a687     	flw	fa3, 0x0(a7)
      4c: bf8004b7     	lui	s1, 0xbf800
      50: 3f800437     	lui	s0, 0x3f800
      54: 4905         	li	s2, 0x1
      56: 00058393     	mv	t2, a1
      5a: 00060e13     	mv	t3, a2
      5e: 00078f13     	mv	t5, a5
      62: f0048653     	fmv.w.x	fa2, s1
      66: f00405d3     	fmv.w.x	fa1, s0
      6a: 092e         	slli	s2, s2, 0xb
      6c: 6f85         	lui	t6, 0x1
      6e: 4ec1         	li	t4, 0x10
      70: 4981         	li	s3, 0x0
      72: 8a1e         	mv	s4, t2
      74: 8af2         	mv	s5, t3
      76: 87fa         	mv	a5, t5
      78: 4581         	li	a1, 0x0
      7a: 8652         	mv	a2, s4
      7c: 8456         	mv	s0, s5
      7e: 84be         	mv	s1, a5
      80: 02046407     	vle32.v	v8, (s0)
      84: 0204e807     	vle32.v	v16, (s1)
      88: 02066c07     	vle32.v	v24, (a2)
      8c: b3875857     	vfmacc.vf	v16, fa4, v24
      90: 9286d457     	vfmul.vf	v8, v8, fa3
      94: bf07d457     	vfnmsac.vf	v8, fa5, v16
      98: 1a865457     	vfmax.vf	v8, v8, fa2
      9c: 1285d457     	vfmin.vf	v8, v8, fa1
      a0: 03841c57     	vfadd.vv	v24, v24, v8
      a4: 02046427     	vse32.v	v8, (s0)
      a8: 02066c27     	vse32.v	v24, (a2)
      ac: 95b6         	add	a1, a1, a3
      ae: 94ba         	add	s1, s1, a4
      b0: 943a         	add	s0, s0, a4
      b2: 963a         	add	a2, a2, a4
      b4: fca5e6e3     	bltu	a1, a0, 0x80 <.Lpcrel_hi5+0x44>
      b8: 0985         	addi	s3, s3, 0x1
      ba: 97ca         	add	a5, a5, s2
      bc: 9aca         	add	s5, s5, s2
      be: 9a4a         	add	s4, s4, s2
      c0: fbf99ce3     	bne	s3, t6, 0x78 <.Lpcrel_hi5+0x3c>
      c4: 0305         	addi	t1, t1, 0x1
      c6: 080f0f13     	addi	t5, t5, 0x80
      ca: 080e0e13     	addi	t3, t3, 0x80
      ce: 08038393     	addi	t2, t2, 0x80
      d2: f9d31fe3     	bne	t1, t4, 0x70 <.Lpcrel_hi5+0x34>
      d6: 08028a63     	beqz	t0, 0x16a <.Lpcrel_hi8+0x7e>
      da: 4301         	li	t1, 0x0
      dc: 0d12f657     	vsetvli	a2, t0, e32, m2, ta, ma

00000000000000e0 <.Lpcrel_hi6>:
      e0: 00000617     	auipc	a2, 0x0

00000000000000e4 <.Lpcrel_hi7>:
      e4: 00000697     	auipc	a3, 0x0
      e8: 00082707     	flw	fa4, 0x0(a6)

00000000000000ec <.Lpcrel_hi8>:
      ec: 00000717     	auipc	a4, 0x0
      f0: 0008a687     	flw	fa3, 0x0(a7)
      f4: bf8007b7     	lui	a5, 0xbf800
      f8: 00060893     	mv	a7, a2
      fc: 00068293     	mv	t0, a3
     100: 00070713     	mv	a4, a4
     104: f0078653     	fmv.w.x	fa2, a5
     108: 3f8007b7     	lui	a5, 0x3f800
     10c: f00785d3     	fmv.w.x	fa1, a5
     110: 4841         	li	a6, 0x10
     112: 4581         	li	a1, 0x0
     114: 00531793     	slli	a5, t1, 0x5
     118: 97aa         	add	a5, a5, a0
     11a: 6405         	lui	s0, 0x1
     11c: 078a         	slli	a5, a5, 0x2
     11e: 00b59493     	slli	s1, a1, 0xb
     122: 00988633     	add	a2, a7, s1
     126: 009286b3     	add	a3, t0, s1
     12a: 94ba         	add	s1, s1, a4
     12c: 963e         	add	a2, a2, a5
     12e: 96be         	add	a3, a3, a5
     130: 94be         	add	s1, s1, a5
     132: 0206e407     	vle32.v	v8, (a3)
     136: 0204e807     	vle32.v	v16, (s1)
     13a: 02066c07     	vle32.v	v24, (a2)
     13e: b3875857     	vfmacc.vf	v16, fa4, v24
     142: 9286d457     	vfmul.vf	v8, v8, fa3
     146: bf07d457     	vfnmsac.vf	v8, fa5, v16
     14a: 1a865457     	vfmax.vf	v8, v8, fa2
     14e: 1285d457     	vfmin.vf	v8, v8, fa1
     152: 03841c57     	vfadd.vv	v24, v24, v8
     156: 0206e427     	vse32.v	v8, (a3)
     15a: 02066c27     	vse32.v	v24, (a2)
     15e: 147d         	addi	s0, s0, -0x1
     160: 0585         	addi	a1, a1, 0x1
     162: fc55         	bnez	s0, 0x11e <.Lpcrel_hi8+0x32>
     164: 0305         	addi	t1, t1, 0x1
     166: fb0316e3     	bne	t1, a6, 0x112 <.Lpcrel_hi8+0x26>
     16a: 7422         	ld	s0, 0x28(sp)
     16c: 7482         	ld	s1, 0x20(sp)
     16e: 6962         	ld	s2, 0x18(sp)
     170: 69c2         	ld	s3, 0x10(sp)
     172: 6a22         	ld	s4, 0x8(sp)
     174: 6a82         	ld	s5, 0x0(sp)
     176: 6145         	addi	sp, sp, 0x30
     178: 8082         	ret
