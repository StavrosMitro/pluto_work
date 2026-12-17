
/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/artifacts/fc/fc1_update_rvv_20261114/fpga/m4.o:	file format elf64-littleriscv

Disassembly of section .text.fc1_update_kernel:

0000000000000000 <fc1_update_kernel>:
       0: 7139         	addi	sp, sp, -0x40
       2: fc22         	sd	s0, 0x38(sp)
       4: f826         	sd	s1, 0x30(sp)
       6: f44a         	sd	s2, 0x28(sp)
       8: f04e         	sd	s3, 0x20(sp)
       a: ec52         	sd	s4, 0x18(sp)
       c: e856         	sd	s5, 0x10(sp)
       e: e45a         	sd	s6, 0x8(sp)
      10: e05e         	sd	s7, 0x0(sp)

0000000000000012 <.Lpcrel_hi0>:
      12: 00000517     	auipc	a0, 0x0
      16: 20000593     	li	a1, 0x200
      1a: 00052787     	flw	fa5, 0x0(a0)
      1e: 0d25f7d7     	vsetvli	a5, a1, e32, m4, ta, ma

0000000000000022 <.Lpcrel_hi1>:
      22: 00000817     	auipc	a6, 0x0
      26: 02f5f2b3     	remu	t0, a1, a5
      2a: 40558633     	sub	a2, a1, t0

000000000000002e <.Lpcrel_hi2>:
      2e: 00000897     	auipc	a7, 0x0
      32: 0ab28b63     	beq	t0, a1, 0xe8 <.Lpcrel_hi5+0xa6>
      36: 4381         	li	t2, 0x0
      38: 4301         	li	t1, 0x0

000000000000003a <.Lpcrel_hi3>:
      3a: 00000517     	auipc	a0, 0x0

000000000000003e <.Lpcrel_hi4>:
      3e: 00000597     	auipc	a1, 0x0

0000000000000042 <.Lpcrel_hi5>:
      42: 00000697     	auipc	a3, 0x0
      46: 00279713     	slli	a4, a5, 0x2
      4a: 10000993     	li	s3, 0x100
      4e: 00082707     	flw	fa4, 0x0(a6)
      52: 0008a687     	flw	fa3, 0x0(a7)
      56: bf8004b7     	lui	s1, 0xbf800
      5a: 3f800437     	lui	s0, 0x3f800
      5e: 4a05         	li	s4, 0x1
      60: 00050e13     	mv	t3, a0
      64: 00058e93     	mv	t4, a1
      68: 00068913     	mv	s2, a3
      6c: f0048653     	fmv.w.x	fa2, s1
      70: f00405d3     	fmv.w.x	fa1, s0
      74: 0a2e         	slli	s4, s4, 0xb
      76: 00080f37     	lui	t5, 0x80
      7a: 4fc1         	li	t6, 0x10
      7c: 8af2         	mv	s5, t3
      7e: 8b76         	mv	s6, t4
      80: 8bca         	mv	s7, s2
      82: 869e         	mv	a3, t2
      84: 4581         	li	a1, 0x0
      86: 8456         	mv	s0, s5
      88: 84da         	mv	s1, s6
      8a: 855e         	mv	a0, s7
      8c: 0204e407     	vle32.v	v8, (s1)
      90: 02056807     	vle32.v	v16, (a0)
      94: 02046c07     	vle32.v	v24, (s0)
      98: b3875857     	vfmacc.vf	v16, fa4, v24
      9c: 9286d457     	vfmul.vf	v8, v8, fa3
      a0: bf07d457     	vfnmsac.vf	v8, fa5, v16
      a4: 1a865457     	vfmax.vf	v8, v8, fa2
      a8: 1285d457     	vfmin.vf	v8, v8, fa1
      ac: 03841c57     	vfadd.vv	v24, v24, v8
      b0: 0204e427     	vse32.v	v8, (s1)
      b4: 02046c27     	vse32.v	v24, (s0)
      b8: 95be         	add	a1, a1, a5
      ba: 953a         	add	a0, a0, a4
      bc: 94ba         	add	s1, s1, a4
      be: 943a         	add	s0, s0, a4
      c0: fcc5e6e3     	bltu	a1, a2, 0x8c <.Lpcrel_hi5+0x4a>
      c4: 0685         	addi	a3, a3, 0x1
      c6: 9bd2         	add	s7, s7, s4
      c8: 9b52         	add	s6, s6, s4
      ca: 9ad2         	add	s5, s5, s4
      cc: fb369ce3     	bne	a3, s3, 0x84 <.Lpcrel_hi5+0x42>
      d0: 2305         	addiw	t1, t1, 0x1
      d2: 10038393     	addi	t2, t2, 0x100
      d6: 10098993     	addi	s3, s3, 0x100
      da: 997a         	add	s2, s2, t5
      dc: 9efa         	add	t4, t4, t5
      de: 9e7a         	add	t3, t3, t5
      e0: f9f31ee3     	bne	t1, t6, 0x7c <.Lpcrel_hi5+0x3a>
      e4: 08028b63     	beqz	t0, 0x17a <.Lpcrel_hi8+0x7c>
      e8: 4301         	li	t1, 0x0
      ea: 4381         	li	t2, 0x0
      ec: 0d22f557     	vsetvli	a0, t0, e32, m4, ta, ma

00000000000000f0 <.Lpcrel_hi6>:
      f0: 00000517     	auipc	a0, 0x0
      f4: 060a         	slli	a2, a2, 0x2

00000000000000f6 <.Lpcrel_hi7>:
      f6: 00000717     	auipc	a4, 0x0
      fa: 00082707     	flw	fa4, 0x0(a6)

00000000000000fe <.Lpcrel_hi8>:
      fe: 00000797     	auipc	a5, 0x0
     102: 0008a687     	flw	fa3, 0x0(a7)
     106: bf800437     	lui	s0, 0xbf800
     10a: 00050893     	mv	a7, a0
     10e: 00070593     	mv	a1, a4
     112: 00078793     	mv	a5, a5
     116: f0040653     	fmv.w.x	fa2, s0
     11a: 3f800537     	lui	a0, 0x3f800
     11e: f00505d3     	fmv.w.x	fa1, a0
     122: 4841         	li	a6, 0x10
     124: 10000413     	li	s0, 0x100
     128: 851a         	mv	a0, t1
     12a: 00b51493     	slli	s1, a0, 0xb
     12e: 009886b3     	add	a3, a7, s1
     132: 00958733     	add	a4, a1, s1
     136: 94be         	add	s1, s1, a5
     138: 96b2         	add	a3, a3, a2
     13a: 9732         	add	a4, a4, a2
     13c: 94b2         	add	s1, s1, a2
     13e: 02076407     	vle32.v	v8, (a4)
     142: 0204e807     	vle32.v	v16, (s1)
     146: 0206ec07     	vle32.v	v24, (a3)
     14a: b3875857     	vfmacc.vf	v16, fa4, v24
     14e: 9286d457     	vfmul.vf	v8, v8, fa3
     152: bf07d457     	vfnmsac.vf	v8, fa5, v16
     156: 1a865457     	vfmax.vf	v8, v8, fa2
     15a: 1285d457     	vfmin.vf	v8, v8, fa1
     15e: 03841c57     	vfadd.vv	v24, v24, v8
     162: 02076427     	vse32.v	v8, (a4)
     166: 0206ec27     	vse32.v	v24, (a3)
     16a: 147d         	addi	s0, s0, -0x1
     16c: 0505         	addi	a0, a0, 0x1
     16e: fc55         	bnez	s0, 0x12a <.Lpcrel_hi8+0x2c>
     170: 2385         	addiw	t2, t2, 0x1
     172: 10030313     	addi	t1, t1, 0x100
     176: fb0397e3     	bne	t2, a6, 0x124 <.Lpcrel_hi8+0x26>
     17a: 7462         	ld	s0, 0x38(sp)
     17c: 74c2         	ld	s1, 0x30(sp)
     17e: 7922         	ld	s2, 0x28(sp)
     180: 7982         	ld	s3, 0x20(sp)
     182: 6a62         	ld	s4, 0x18(sp)
     184: 6ac2         	ld	s5, 0x10(sp)
     186: 6b22         	ld	s6, 0x8(sp)
     188: 6b82         	ld	s7, 0x0(sp)
     18a: 6121         	addi	sp, sp, 0x40
     18c: 8082         	ret
