	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"source.c"
	.section	.rodata.cst4,"aM",@progbits,4
	.p2align	2, 0x0                          # -- Begin function kernel
.LCPI0_0:
	.word	0x42b0c0a5                      # float 88.3762589
.LCPI0_1:
	.word	0xc2b0c0a5                      # float -88.3762589
.LCPI0_2:
	.word	0x3fb8aa3b                      # float 1.44269502
.LCPI0_3:
	.word	0xb95e8083                      # float -2.12194442E-4
.LCPI0_4:
	.word	0x39506967                      # float 1.98756912E-4
.LCPI0_5:
	.word	0x3ab743ce                      # float 0.00139819994
.LCPI0_6:
	.word	0x3c088908                      # float 0.00833345205
.LCPI0_7:
	.word	0x3d2aa9c1                      # float 0.0416657962
.LCPI0_8:
	.word	0x3e2aaaaa                      # float 0.166666657
	.section	.text.kernel,"ax",@progbits
	.globl	kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
# %bb.0:
	addi	sp, sp, -112
	sd	ra, 104(sp)                     # 8-byte Folded Spill
	sd	s0, 96(sp)                      # 8-byte Folded Spill
	sd	s1, 88(sp)                      # 8-byte Folded Spill
	sd	s2, 80(sp)                      # 8-byte Folded Spill
	sd	s3, 72(sp)                      # 8-byte Folded Spill
	sd	s4, 64(sp)                      # 8-byte Folded Spill
	sd	s5, 56(sp)                      # 8-byte Folded Spill
	sd	s6, 48(sp)                      # 8-byte Folded Spill
	sd	s7, 40(sp)                      # 8-byte Folded Spill
	sd	s8, 32(sp)                      # 8-byte Folded Spill
	sd	s9, 24(sp)                      # 8-byte Folded Spill
	sd	s10, 16(sp)                     # 8-byte Folded Spill
	sd	s11, 8(sp)                      # 8-byte Folded Spill
	li	s3, 0
.Lpcrel_hi0:
	auipc	t0, %pcrel_hi(total)
.Lpcrel_hi1:
	auipc	t1, %pcrel_hi(I)
.Lpcrel_hi2:
	auipc	a2, %pcrel_hi(.LCPI0_0)
.Lpcrel_hi3:
	auipc	a3, %pcrel_hi(.LCPI0_1)
.Lpcrel_hi4:
	auipc	a4, %pcrel_hi(.LCPI0_2)
	lui	a7, 260096
	lui	a6, 258840
.Lpcrel_hi5:
	auipc	s0, %pcrel_hi(.LCPI0_3)
.Lpcrel_hi6:
	auipc	t3, %pcrel_hi(.LCPI0_4)
.Lpcrel_hi7:
	auipc	a5, %pcrel_hi(.LCPI0_5)
.Lpcrel_hi8:
	auipc	a0, %pcrel_hi(.LCPI0_6)
	flw	fa5, %pcrel_lo(.Lpcrel_hi2)(a2)
.Lpcrel_hi9:
	auipc	a1, %pcrel_hi(.LCPI0_7)
	flw	fa4, %pcrel_lo(.Lpcrel_hi3)(a3)
.Lpcrel_hi10:
	auipc	a3, %pcrel_hi(.LCPI0_8)
	flw	fa3, %pcrel_lo(.Lpcrel_hi4)(a4)
	lui	t2, 258048
	fmv.w.x	fa2, a7
	li	a2, 127
	fmv.w.x	fa1, a6
	lui	a4, 1
	flw	fa0, %pcrel_lo(.Lpcrel_hi5)(s0)
	addi	s0, t0, %pcrel_lo(.Lpcrel_hi0)
	addi	s1, t1, %pcrel_lo(.Lpcrel_hi1)
	sd	s1, 0(sp)                       # 8-byte Folded Spill
	flw	ft0, %pcrel_lo(.Lpcrel_hi6)(t3)
	flw	ft1, %pcrel_lo(.Lpcrel_hi7)(a5)
	flw	ft2, %pcrel_lo(.Lpcrel_hi8)(a0)
	flw	ft3, %pcrel_lo(.Lpcrel_hi9)(a1)
	flw	ft4, %pcrel_lo(.Lpcrel_hi10)(a3)
	fmv.w.x	ft5, t2
	addiw	t1, a4, -1696
	addiw	a6, a4, -1296
	addiw	t5, a4, -1840
	addiw	t6, a4, -1440
	addiw	s2, a4, -1040
	addi	a1, s0, 16
.Lpcrel_hi11:
	auipc	a0, %pcrel_hi(Y)
	addi	t3, a0, %pcrel_lo(.Lpcrel_hi11)
	addi	t4, s0, 144
	li	a7, 64
	li	t0, 36
.LBB0_1:                                # =>This Inner Loop Header: Depth=1
	sw	zero, -16(a1)
	sw	zero, -12(a1)
	sw	zero, -8(a1)
	sw	zero, -4(a1)
	sw	zero, 0(a1)
	sw	zero, 4(a1)
	sw	zero, 8(a1)
	sw	zero, 12(a1)
	#APP
	vsetvli	zero, a7, e32, m2, ta, ma
	#NO_APP
	flw	ft6, -16(a1)
	#APP
	vfmv.s.f	v31, ft6
	#NO_APP
	flw	ft6, -12(a1)
	#APP
	vfmv.s.f	v30, ft6
	#NO_APP
	flw	ft6, -8(a1)
	ld	a0, 0(sp)                       # 8-byte Folded Reload
	add	a0, a0, s3
	#APP
	vfmv.s.f	v29, ft6
	#NO_APP
	flw	ft6, -4(a1)
	addi	s0, a0, 400
	addi	s1, a0, 800
	addi	ra, a0, 1200
	#APP
	vfmv.s.f	v28, ft6
	#NO_APP
	flw	ft6, 0(a1)
	addi	a4, a0, 1600
	addi	a5, a0, 2000
	add	a3, a0, t1
	#APP
	vfmv.s.f	v27, ft6
	#NO_APP
	flw	ft6, 4(a1)
	add	t2, a0, a6
	addi	s4, a0, 256
	addi	s5, a0, 656
	#APP
	vfmv.s.f	v26, ft6
	#NO_APP
	flw	ft6, 8(a1)
	addi	s7, a0, 1056
	addi	s8, a0, 1456
	addi	s6, a0, 1856
	#APP
	vfmv.s.f	v25, ft6
	#NO_APP
	flw	ft6, 12(a1)
	add	s11, a0, t5
	add	s9, a0, t6
	add	s10, a0, s2
	#APP
	vfmv.s.f	v24, ft6
	#NO_APP
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	#APP
	vfmin.vf	v6, v2, fa5
	vfmax.vf	v6, v6, fa4
	vfmul.vf	v8, v6, fa3
	vfadd.vf	v8, v8, ft5
	vfcvt.rtz.x.f.v	v16, v8
	vfcvt.f.x.v	v10, v16
	vmflt.vv	v0, v8, v10
	vfsub.vf	v12, v10, fa2
	vmerge.vvm	v8, v10, v12, v0
	vfmul.vf	v10, v8, fa1
	vfsub.vv	v6, v6, v10
	vfmul.vf	v10, v8, fa0
	vfsub.vv	v6, v6, v10
	vfmul.vv	v12, v6, v6
	vfmv.v.f	v14, ft0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft2
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft3
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft4
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft5
	vfmul.vv	v14, v14, v12
	vfadd.vv	v14, v14, v6
	vfadd.vf	v14, v14, fa2
	vfcvt.rtz.x.f.v	v16, v8
	vadd.vx	v16, v16, a2
	vsll.vi	v16, v16, 23
	vfmul.vv	v4, v14, v16
	#NO_APP
	#APP
	vfredosum.vs	v31, v4, v31
	#NO_APP
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	#APP
	vfmin.vf	v6, v2, fa5
	vfmax.vf	v6, v6, fa4
	vfmul.vf	v8, v6, fa3
	vfadd.vf	v8, v8, ft5
	vfcvt.rtz.x.f.v	v16, v8
	vfcvt.f.x.v	v10, v16
	vmflt.vv	v0, v8, v10
	vfsub.vf	v12, v10, fa2
	vmerge.vvm	v8, v10, v12, v0
	vfmul.vf	v10, v8, fa1
	vfsub.vv	v6, v6, v10
	vfmul.vf	v10, v8, fa0
	vfsub.vv	v6, v6, v10
	vfmul.vv	v12, v6, v6
	vfmv.v.f	v14, ft0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft2
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft3
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft4
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft5
	vfmul.vv	v14, v14, v12
	vfadd.vv	v14, v14, v6
	vfadd.vf	v14, v14, fa2
	vfcvt.rtz.x.f.v	v16, v8
	vadd.vx	v16, v16, a2
	vsll.vi	v16, v16, 23
	vfmul.vv	v4, v14, v16
	#NO_APP
	#APP
	vfredosum.vs	v30, v4, v30
	#NO_APP
	#APP
	vle32.v	v2, (s1)
	#NO_APP
	#APP
	vfmin.vf	v6, v2, fa5
	vfmax.vf	v6, v6, fa4
	vfmul.vf	v8, v6, fa3
	vfadd.vf	v8, v8, ft5
	vfcvt.rtz.x.f.v	v16, v8
	vfcvt.f.x.v	v10, v16
	vmflt.vv	v0, v8, v10
	vfsub.vf	v12, v10, fa2
	vmerge.vvm	v8, v10, v12, v0
	vfmul.vf	v10, v8, fa1
	vfsub.vv	v6, v6, v10
	vfmul.vf	v10, v8, fa0
	vfsub.vv	v6, v6, v10
	vfmul.vv	v12, v6, v6
	vfmv.v.f	v14, ft0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft2
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft3
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft4
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft5
	vfmul.vv	v14, v14, v12
	vfadd.vv	v14, v14, v6
	vfadd.vf	v14, v14, fa2
	vfcvt.rtz.x.f.v	v16, v8
	vadd.vx	v16, v16, a2
	vsll.vi	v16, v16, 23
	vfmul.vv	v4, v14, v16
	#NO_APP
	#APP
	vfredosum.vs	v29, v4, v29
	#NO_APP
	#APP
	vle32.v	v2, (ra)
	#NO_APP
	#APP
	vfmin.vf	v6, v2, fa5
	vfmax.vf	v6, v6, fa4
	vfmul.vf	v8, v6, fa3
	vfadd.vf	v8, v8, ft5
	vfcvt.rtz.x.f.v	v16, v8
	vfcvt.f.x.v	v10, v16
	vmflt.vv	v0, v8, v10
	vfsub.vf	v12, v10, fa2
	vmerge.vvm	v8, v10, v12, v0
	vfmul.vf	v10, v8, fa1
	vfsub.vv	v6, v6, v10
	vfmul.vf	v10, v8, fa0
	vfsub.vv	v6, v6, v10
	vfmul.vv	v12, v6, v6
	vfmv.v.f	v14, ft0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft2
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft3
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft4
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft5
	vfmul.vv	v14, v14, v12
	vfadd.vv	v14, v14, v6
	vfadd.vf	v14, v14, fa2
	vfcvt.rtz.x.f.v	v16, v8
	vadd.vx	v16, v16, a2
	vsll.vi	v16, v16, 23
	vfmul.vv	v4, v14, v16
	#NO_APP
	#APP
	vfredosum.vs	v28, v4, v28
	#NO_APP
	#APP
	vle32.v	v2, (a4)
	#NO_APP
	#APP
	vfmin.vf	v6, v2, fa5
	vfmax.vf	v6, v6, fa4
	vfmul.vf	v8, v6, fa3
	vfadd.vf	v8, v8, ft5
	vfcvt.rtz.x.f.v	v16, v8
	vfcvt.f.x.v	v10, v16
	vmflt.vv	v0, v8, v10
	vfsub.vf	v12, v10, fa2
	vmerge.vvm	v8, v10, v12, v0
	vfmul.vf	v10, v8, fa1
	vfsub.vv	v6, v6, v10
	vfmul.vf	v10, v8, fa0
	vfsub.vv	v6, v6, v10
	vfmul.vv	v12, v6, v6
	vfmv.v.f	v14, ft0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft2
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft3
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft4
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft5
	vfmul.vv	v14, v14, v12
	vfadd.vv	v14, v14, v6
	vfadd.vf	v14, v14, fa2
	vfcvt.rtz.x.f.v	v16, v8
	vadd.vx	v16, v16, a2
	vsll.vi	v16, v16, 23
	vfmul.vv	v4, v14, v16
	#NO_APP
	#APP
	vfredosum.vs	v27, v4, v27
	#NO_APP
	#APP
	vle32.v	v2, (a5)
	#NO_APP
	#APP
	vfmin.vf	v6, v2, fa5
	vfmax.vf	v6, v6, fa4
	vfmul.vf	v8, v6, fa3
	vfadd.vf	v8, v8, ft5
	vfcvt.rtz.x.f.v	v16, v8
	vfcvt.f.x.v	v10, v16
	vmflt.vv	v0, v8, v10
	vfsub.vf	v12, v10, fa2
	vmerge.vvm	v8, v10, v12, v0
	vfmul.vf	v10, v8, fa1
	vfsub.vv	v6, v6, v10
	vfmul.vf	v10, v8, fa0
	vfsub.vv	v6, v6, v10
	vfmul.vv	v12, v6, v6
	vfmv.v.f	v14, ft0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft2
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft3
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft4
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft5
	vfmul.vv	v14, v14, v12
	vfadd.vv	v14, v14, v6
	vfadd.vf	v14, v14, fa2
	vfcvt.rtz.x.f.v	v16, v8
	vadd.vx	v16, v16, a2
	vsll.vi	v16, v16, 23
	vfmul.vv	v4, v14, v16
	#NO_APP
	#APP
	vfredosum.vs	v26, v4, v26
	#NO_APP
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	#APP
	vfmin.vf	v6, v2, fa5
	vfmax.vf	v6, v6, fa4
	vfmul.vf	v8, v6, fa3
	vfadd.vf	v8, v8, ft5
	vfcvt.rtz.x.f.v	v16, v8
	vfcvt.f.x.v	v10, v16
	vmflt.vv	v0, v8, v10
	vfsub.vf	v12, v10, fa2
	vmerge.vvm	v8, v10, v12, v0
	vfmul.vf	v10, v8, fa1
	vfsub.vv	v6, v6, v10
	vfmul.vf	v10, v8, fa0
	vfsub.vv	v6, v6, v10
	vfmul.vv	v12, v6, v6
	vfmv.v.f	v14, ft0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft2
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft3
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft4
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft5
	vfmul.vv	v14, v14, v12
	vfadd.vv	v14, v14, v6
	vfadd.vf	v14, v14, fa2
	vfcvt.rtz.x.f.v	v16, v8
	vadd.vx	v16, v16, a2
	vsll.vi	v16, v16, 23
	vfmul.vv	v4, v14, v16
	#NO_APP
	#APP
	vfredosum.vs	v25, v4, v25
	#NO_APP
	#APP
	vle32.v	v2, (t2)
	#NO_APP
	#APP
	vfmin.vf	v6, v2, fa5
	vfmax.vf	v6, v6, fa4
	vfmul.vf	v8, v6, fa3
	vfadd.vf	v8, v8, ft5
	vfcvt.rtz.x.f.v	v16, v8
	vfcvt.f.x.v	v10, v16
	vmflt.vv	v0, v8, v10
	vfsub.vf	v12, v10, fa2
	vmerge.vvm	v8, v10, v12, v0
	vfmul.vf	v10, v8, fa1
	vfsub.vv	v6, v6, v10
	vfmul.vf	v10, v8, fa0
	vfsub.vv	v6, v6, v10
	vfmul.vv	v12, v6, v6
	vfmv.v.f	v14, ft0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft2
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft3
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft4
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft5
	vfmul.vv	v14, v14, v12
	vfadd.vv	v14, v14, v6
	vfadd.vf	v14, v14, fa2
	vfcvt.rtz.x.f.v	v16, v8
	vadd.vx	v16, v16, a2
	vsll.vi	v16, v16, 23
	vfmul.vv	v4, v14, v16
	#NO_APP
	#APP
	vfredosum.vs	v24, v4, v24
	#NO_APP
	#APP
	vsetvli	zero, t0, e32, m2, ta, ma
	#NO_APP
	#APP
	vle32.v	v2, (s4)
	#NO_APP
	#APP
	vfmin.vf	v6, v2, fa5
	vfmax.vf	v6, v6, fa4
	vfmul.vf	v8, v6, fa3
	vfadd.vf	v8, v8, ft5
	vfcvt.rtz.x.f.v	v16, v8
	vfcvt.f.x.v	v10, v16
	vmflt.vv	v0, v8, v10
	vfsub.vf	v12, v10, fa2
	vmerge.vvm	v8, v10, v12, v0
	vfmul.vf	v10, v8, fa1
	vfsub.vv	v6, v6, v10
	vfmul.vf	v10, v8, fa0
	vfsub.vv	v6, v6, v10
	vfmul.vv	v12, v6, v6
	vfmv.v.f	v14, ft0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft2
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft3
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft4
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft5
	vfmul.vv	v14, v14, v12
	vfadd.vv	v14, v14, v6
	vfadd.vf	v14, v14, fa2
	vfcvt.rtz.x.f.v	v16, v8
	vadd.vx	v16, v16, a2
	vsll.vi	v16, v16, 23
	vfmul.vv	v4, v14, v16
	#NO_APP
	#APP
	vfredosum.vs	v31, v4, v31
	#NO_APP
	#APP
	vle32.v	v2, (s5)
	#NO_APP
	#APP
	vfmin.vf	v6, v2, fa5
	vfmax.vf	v6, v6, fa4
	vfmul.vf	v8, v6, fa3
	vfadd.vf	v8, v8, ft5
	vfcvt.rtz.x.f.v	v16, v8
	vfcvt.f.x.v	v10, v16
	vmflt.vv	v0, v8, v10
	vfsub.vf	v12, v10, fa2
	vmerge.vvm	v8, v10, v12, v0
	vfmul.vf	v10, v8, fa1
	vfsub.vv	v6, v6, v10
	vfmul.vf	v10, v8, fa0
	vfsub.vv	v6, v6, v10
	vfmul.vv	v12, v6, v6
	vfmv.v.f	v14, ft0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft2
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft3
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft4
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft5
	vfmul.vv	v14, v14, v12
	vfadd.vv	v14, v14, v6
	vfadd.vf	v14, v14, fa2
	vfcvt.rtz.x.f.v	v16, v8
	vadd.vx	v16, v16, a2
	vsll.vi	v16, v16, 23
	vfmul.vv	v4, v14, v16
	#NO_APP
	#APP
	vfredosum.vs	v30, v4, v30
	#NO_APP
	#APP
	vle32.v	v2, (s7)
	#NO_APP
	#APP
	vfmin.vf	v6, v2, fa5
	vfmax.vf	v6, v6, fa4
	vfmul.vf	v8, v6, fa3
	vfadd.vf	v8, v8, ft5
	vfcvt.rtz.x.f.v	v16, v8
	vfcvt.f.x.v	v10, v16
	vmflt.vv	v0, v8, v10
	vfsub.vf	v12, v10, fa2
	vmerge.vvm	v8, v10, v12, v0
	vfmul.vf	v10, v8, fa1
	vfsub.vv	v6, v6, v10
	vfmul.vf	v10, v8, fa0
	vfsub.vv	v6, v6, v10
	vfmul.vv	v12, v6, v6
	vfmv.v.f	v14, ft0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft2
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft3
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft4
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft5
	vfmul.vv	v14, v14, v12
	vfadd.vv	v14, v14, v6
	vfadd.vf	v14, v14, fa2
	vfcvt.rtz.x.f.v	v16, v8
	vadd.vx	v16, v16, a2
	vsll.vi	v16, v16, 23
	vfmul.vv	v4, v14, v16
	#NO_APP
	#APP
	vfredosum.vs	v29, v4, v29
	#NO_APP
	#APP
	vle32.v	v2, (s8)
	#NO_APP
	#APP
	vfmin.vf	v6, v2, fa5
	vfmax.vf	v6, v6, fa4
	vfmul.vf	v8, v6, fa3
	vfadd.vf	v8, v8, ft5
	vfcvt.rtz.x.f.v	v16, v8
	vfcvt.f.x.v	v10, v16
	vmflt.vv	v0, v8, v10
	vfsub.vf	v12, v10, fa2
	vmerge.vvm	v8, v10, v12, v0
	vfmul.vf	v10, v8, fa1
	vfsub.vv	v6, v6, v10
	vfmul.vf	v10, v8, fa0
	vfsub.vv	v6, v6, v10
	vfmul.vv	v12, v6, v6
	vfmv.v.f	v14, ft0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft2
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft3
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft4
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft5
	vfmul.vv	v14, v14, v12
	vfadd.vv	v14, v14, v6
	vfadd.vf	v14, v14, fa2
	vfcvt.rtz.x.f.v	v16, v8
	vadd.vx	v16, v16, a2
	vsll.vi	v16, v16, 23
	vfmul.vv	v4, v14, v16
	#NO_APP
	#APP
	vfredosum.vs	v28, v4, v28
	#NO_APP
	#APP
	vle32.v	v2, (s6)
	#NO_APP
	#APP
	vfmin.vf	v6, v2, fa5
	vfmax.vf	v6, v6, fa4
	vfmul.vf	v8, v6, fa3
	vfadd.vf	v8, v8, ft5
	vfcvt.rtz.x.f.v	v16, v8
	vfcvt.f.x.v	v10, v16
	vmflt.vv	v0, v8, v10
	vfsub.vf	v12, v10, fa2
	vmerge.vvm	v8, v10, v12, v0
	vfmul.vf	v10, v8, fa1
	vfsub.vv	v6, v6, v10
	vfmul.vf	v10, v8, fa0
	vfsub.vv	v6, v6, v10
	vfmul.vv	v12, v6, v6
	vfmv.v.f	v14, ft0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft2
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft3
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft4
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft5
	vfmul.vv	v14, v14, v12
	vfadd.vv	v14, v14, v6
	vfadd.vf	v14, v14, fa2
	vfcvt.rtz.x.f.v	v16, v8
	vadd.vx	v16, v16, a2
	vsll.vi	v16, v16, 23
	vfmul.vv	v4, v14, v16
	#NO_APP
	#APP
	vfredosum.vs	v27, v4, v27
	#NO_APP
	#APP
	vle32.v	v2, (s11)
	#NO_APP
	#APP
	vfmin.vf	v6, v2, fa5
	vfmax.vf	v6, v6, fa4
	vfmul.vf	v8, v6, fa3
	vfadd.vf	v8, v8, ft5
	vfcvt.rtz.x.f.v	v16, v8
	vfcvt.f.x.v	v10, v16
	vmflt.vv	v0, v8, v10
	vfsub.vf	v12, v10, fa2
	vmerge.vvm	v8, v10, v12, v0
	vfmul.vf	v10, v8, fa1
	vfsub.vv	v6, v6, v10
	vfmul.vf	v10, v8, fa0
	vfsub.vv	v6, v6, v10
	vfmul.vv	v12, v6, v6
	vfmv.v.f	v14, ft0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft2
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft3
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft4
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft5
	vfmul.vv	v14, v14, v12
	vfadd.vv	v14, v14, v6
	vfadd.vf	v14, v14, fa2
	vfcvt.rtz.x.f.v	v16, v8
	vadd.vx	v16, v16, a2
	vsll.vi	v16, v16, 23
	vfmul.vv	v4, v14, v16
	#NO_APP
	#APP
	vfredosum.vs	v26, v4, v26
	#NO_APP
	#APP
	vle32.v	v2, (s9)
	#NO_APP
	#APP
	vfmin.vf	v6, v2, fa5
	vfmax.vf	v6, v6, fa4
	vfmul.vf	v8, v6, fa3
	vfadd.vf	v8, v8, ft5
	vfcvt.rtz.x.f.v	v16, v8
	vfcvt.f.x.v	v10, v16
	vmflt.vv	v0, v8, v10
	vfsub.vf	v12, v10, fa2
	vmerge.vvm	v8, v10, v12, v0
	vfmul.vf	v10, v8, fa1
	vfsub.vv	v6, v6, v10
	vfmul.vf	v10, v8, fa0
	vfsub.vv	v6, v6, v10
	vfmul.vv	v12, v6, v6
	vfmv.v.f	v14, ft0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft2
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft3
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft4
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft5
	vfmul.vv	v14, v14, v12
	vfadd.vv	v14, v14, v6
	vfadd.vf	v14, v14, fa2
	vfcvt.rtz.x.f.v	v16, v8
	vadd.vx	v16, v16, a2
	vsll.vi	v16, v16, 23
	vfmul.vv	v4, v14, v16
	#NO_APP
	#APP
	vfredosum.vs	v25, v4, v25
	#NO_APP
	#APP
	vle32.v	v2, (s10)
	#NO_APP
	#APP
	vfmin.vf	v6, v2, fa5
	vfmax.vf	v6, v6, fa4
	vfmul.vf	v8, v6, fa3
	vfadd.vf	v8, v8, ft5
	vfcvt.rtz.x.f.v	v16, v8
	vfcvt.f.x.v	v10, v16
	vmflt.vv	v0, v8, v10
	vfsub.vf	v12, v10, fa2
	vmerge.vvm	v8, v10, v12, v0
	vfmul.vf	v10, v8, fa1
	vfsub.vv	v6, v6, v10
	vfmul.vf	v10, v8, fa0
	vfsub.vv	v6, v6, v10
	vfmul.vv	v12, v6, v6
	vfmv.v.f	v14, ft0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft2
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft3
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft4
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft5
	vfmul.vv	v14, v14, v12
	vfadd.vv	v14, v14, v6
	vfadd.vf	v14, v14, fa2
	vfcvt.rtz.x.f.v	v16, v8
	vadd.vx	v16, v16, a2
	vsll.vi	v16, v16, 23
	vfmul.vv	v4, v14, v16
	#NO_APP
	#APP
	vfredosum.vs	v24, v4, v24
	#NO_APP
	#APP
	vfmv.f.s	ft6, v31
	#NO_APP
	fsw	ft6, -16(a1)
	#APP
	vfmv.f.s	ft6, v30
	#NO_APP
	fsw	ft6, -12(a1)
	#APP
	vfmv.f.s	ft6, v29
	#NO_APP
	fsw	ft6, -8(a1)
	#APP
	vfmv.f.s	ft6, v28
	#NO_APP
	fsw	ft6, -4(a1)
	#APP
	vfmv.f.s	ft6, v27
	#NO_APP
	fsw	ft6, 0(a1)
	#APP
	vfmv.f.s	ft6, v26
	#NO_APP
	fsw	ft6, 4(a1)
	#APP
	vfmv.f.s	ft6, v25
	#NO_APP
	fsw	ft6, 8(a1)
	#APP
	vfmv.f.s	ft6, v24
	#NO_APP
	fsw	ft6, 12(a1)
	#APP
	vsetvli	zero, a7, e32, m2, ta, ma
	#NO_APP
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	#APP
	vfmin.vf	v6, v2, fa5
	vfmax.vf	v6, v6, fa4
	vfmul.vf	v8, v6, fa3
	vfadd.vf	v8, v8, ft5
	vfcvt.rtz.x.f.v	v16, v8
	vfcvt.f.x.v	v10, v16
	vmflt.vv	v0, v8, v10
	vfsub.vf	v12, v10, fa2
	vmerge.vvm	v8, v10, v12, v0
	vfmul.vf	v10, v8, fa1
	vfsub.vv	v6, v6, v10
	vfmul.vf	v10, v8, fa0
	vfsub.vv	v6, v6, v10
	vfmul.vv	v12, v6, v6
	vfmv.v.f	v14, ft0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft2
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft3
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft4
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft5
	vfmul.vv	v14, v14, v12
	vfadd.vv	v14, v14, v6
	vfadd.vf	v14, v14, fa2
	vfcvt.rtz.x.f.v	v16, v8
	vadd.vx	v16, v16, a2
	vsll.vi	v16, v16, 23
	vfmul.vv	v4, v14, v16
	#NO_APP
	flw	ft6, -16(a1)
	#APP
	vfmv.v.f	v2, ft6
	#NO_APP
	#APP
	vfdiv.vv	v6, v4, v2
	#NO_APP
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	#APP
	vfmin.vf	v8, v2, fa5
	vfmax.vf	v8, v8, fa4
	vfmul.vf	v10, v8, fa3
	vfadd.vf	v10, v10, ft5
	vfcvt.rtz.x.f.v	v18, v10
	vfcvt.f.x.v	v12, v18
	vmflt.vv	v0, v10, v12
	vfsub.vf	v14, v12, fa2
	vmerge.vvm	v10, v12, v14, v0
	vfmul.vf	v12, v10, fa1
	vfsub.vv	v8, v8, v12
	vfmul.vf	v12, v10, fa0
	vfsub.vv	v8, v8, v12
	vfmul.vv	v14, v8, v8
	vfmv.v.f	v16, ft0
	vfmul.vv	v16, v16, v8
	vfadd.vf	v16, v16, ft1
	vfmul.vv	v16, v16, v8
	vfadd.vf	v16, v16, ft2
	vfmul.vv	v16, v16, v8
	vfadd.vf	v16, v16, ft3
	vfmul.vv	v16, v16, v8
	vfadd.vf	v16, v16, ft4
	vfmul.vv	v16, v16, v8
	vfadd.vf	v16, v16, ft5
	vfmul.vv	v16, v16, v14
	vfadd.vv	v16, v16, v8
	vfadd.vf	v16, v16, fa2
	vfcvt.rtz.x.f.v	v18, v10
	vadd.vx	v18, v18, a2
	vsll.vi	v18, v18, 23
	vfmul.vv	v4, v16, v18
	#NO_APP
	flw	ft6, -12(a1)
	#APP
	vfmv.v.f	v2, ft6
	#NO_APP
	#APP
	vfdiv.vv	v8, v4, v2
	#NO_APP
	#APP
	vle32.v	v2, (s1)
	#NO_APP
	#APP
	vfmin.vf	v10, v2, fa5
	vfmax.vf	v10, v10, fa4
	vfmul.vf	v12, v10, fa3
	vfadd.vf	v12, v12, ft5
	vfcvt.rtz.x.f.v	v20, v12
	vfcvt.f.x.v	v14, v20
	vmflt.vv	v0, v12, v14
	vfsub.vf	v16, v14, fa2
	vmerge.vvm	v12, v14, v16, v0
	vfmul.vf	v14, v12, fa1
	vfsub.vv	v10, v10, v14
	vfmul.vf	v14, v12, fa0
	vfsub.vv	v10, v10, v14
	vfmul.vv	v16, v10, v10
	vfmv.v.f	v18, ft0
	vfmul.vv	v18, v18, v10
	vfadd.vf	v18, v18, ft1
	vfmul.vv	v18, v18, v10
	vfadd.vf	v18, v18, ft2
	vfmul.vv	v18, v18, v10
	vfadd.vf	v18, v18, ft3
	vfmul.vv	v18, v18, v10
	vfadd.vf	v18, v18, ft4
	vfmul.vv	v18, v18, v10
	vfadd.vf	v18, v18, ft5
	vfmul.vv	v18, v18, v16
	vfadd.vv	v18, v18, v10
	vfadd.vf	v18, v18, fa2
	vfcvt.rtz.x.f.v	v20, v12
	vadd.vx	v20, v20, a2
	vsll.vi	v20, v20, 23
	vfmul.vv	v4, v18, v20
	#NO_APP
	flw	ft6, -8(a1)
	#APP
	vfmv.v.f	v2, ft6
	#NO_APP
	#APP
	vfdiv.vv	v10, v4, v2
	#NO_APP
	#APP
	vle32.v	v2, (ra)
	#NO_APP
	#APP
	vfmin.vf	v12, v2, fa5
	vfmax.vf	v12, v12, fa4
	vfmul.vf	v14, v12, fa3
	vfadd.vf	v14, v14, ft5
	vfcvt.rtz.x.f.v	v22, v14
	vfcvt.f.x.v	v16, v22
	vmflt.vv	v0, v14, v16
	vfsub.vf	v18, v16, fa2
	vmerge.vvm	v14, v16, v18, v0
	vfmul.vf	v16, v14, fa1
	vfsub.vv	v12, v12, v16
	vfmul.vf	v16, v14, fa0
	vfsub.vv	v12, v12, v16
	vfmul.vv	v18, v12, v12
	vfmv.v.f	v20, ft0
	vfmul.vv	v20, v20, v12
	vfadd.vf	v20, v20, ft1
	vfmul.vv	v20, v20, v12
	vfadd.vf	v20, v20, ft2
	vfmul.vv	v20, v20, v12
	vfadd.vf	v20, v20, ft3
	vfmul.vv	v20, v20, v12
	vfadd.vf	v20, v20, ft4
	vfmul.vv	v20, v20, v12
	vfadd.vf	v20, v20, ft5
	vfmul.vv	v20, v20, v18
	vfadd.vv	v20, v20, v12
	vfadd.vf	v20, v20, fa2
	vfcvt.rtz.x.f.v	v22, v14
	vadd.vx	v22, v22, a2
	vsll.vi	v22, v22, 23
	vfmul.vv	v4, v20, v22
	#NO_APP
	flw	ft6, -4(a1)
	#APP
	vfmv.v.f	v2, ft6
	#NO_APP
	#APP
	vfdiv.vv	v12, v4, v2
	#NO_APP
	#APP
	vle32.v	v2, (a4)
	#NO_APP
	#APP
	vfmin.vf	v14, v2, fa5
	vfmax.vf	v14, v14, fa4
	vfmul.vf	v16, v14, fa3
	vfadd.vf	v16, v16, ft5
	vfcvt.rtz.x.f.v	v24, v16
	vfcvt.f.x.v	v18, v24
	vmflt.vv	v0, v16, v18
	vfsub.vf	v20, v18, fa2
	vmerge.vvm	v16, v18, v20, v0
	vfmul.vf	v18, v16, fa1
	vfsub.vv	v14, v14, v18
	vfmul.vf	v18, v16, fa0
	vfsub.vv	v14, v14, v18
	vfmul.vv	v20, v14, v14
	vfmv.v.f	v22, ft0
	vfmul.vv	v22, v22, v14
	vfadd.vf	v22, v22, ft1
	vfmul.vv	v22, v22, v14
	vfadd.vf	v22, v22, ft2
	vfmul.vv	v22, v22, v14
	vfadd.vf	v22, v22, ft3
	vfmul.vv	v22, v22, v14
	vfadd.vf	v22, v22, ft4
	vfmul.vv	v22, v22, v14
	vfadd.vf	v22, v22, ft5
	vfmul.vv	v22, v22, v20
	vfadd.vv	v22, v22, v14
	vfadd.vf	v22, v22, fa2
	vfcvt.rtz.x.f.v	v24, v16
	vadd.vx	v24, v24, a2
	vsll.vi	v24, v24, 23
	vfmul.vv	v4, v22, v24
	#NO_APP
	flw	ft6, 0(a1)
	#APP
	vfmv.v.f	v2, ft6
	#NO_APP
	#APP
	vfdiv.vv	v14, v4, v2
	#NO_APP
	#APP
	vle32.v	v2, (a5)
	#NO_APP
	#APP
	vfmin.vf	v16, v2, fa5
	vfmax.vf	v16, v16, fa4
	vfmul.vf	v18, v16, fa3
	vfadd.vf	v18, v18, ft5
	vfcvt.rtz.x.f.v	v26, v18
	vfcvt.f.x.v	v20, v26
	vmflt.vv	v0, v18, v20
	vfsub.vf	v22, v20, fa2
	vmerge.vvm	v18, v20, v22, v0
	vfmul.vf	v20, v18, fa1
	vfsub.vv	v16, v16, v20
	vfmul.vf	v20, v18, fa0
	vfsub.vv	v16, v16, v20
	vfmul.vv	v22, v16, v16
	vfmv.v.f	v24, ft0
	vfmul.vv	v24, v24, v16
	vfadd.vf	v24, v24, ft1
	vfmul.vv	v24, v24, v16
	vfadd.vf	v24, v24, ft2
	vfmul.vv	v24, v24, v16
	vfadd.vf	v24, v24, ft3
	vfmul.vv	v24, v24, v16
	vfadd.vf	v24, v24, ft4
	vfmul.vv	v24, v24, v16
	vfadd.vf	v24, v24, ft5
	vfmul.vv	v24, v24, v22
	vfadd.vv	v24, v24, v16
	vfadd.vf	v24, v24, fa2
	vfcvt.rtz.x.f.v	v26, v18
	vadd.vx	v26, v26, a2
	vsll.vi	v26, v26, 23
	vfmul.vv	v4, v24, v26
	#NO_APP
	flw	ft6, 4(a1)
	#APP
	vfmv.v.f	v2, ft6
	#NO_APP
	#APP
	vfdiv.vv	v16, v4, v2
	#NO_APP
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	#APP
	vfmin.vf	v18, v2, fa5
	vfmax.vf	v18, v18, fa4
	vfmul.vf	v20, v18, fa3
	vfadd.vf	v20, v20, ft5
	vfcvt.rtz.x.f.v	v28, v20
	vfcvt.f.x.v	v22, v28
	vmflt.vv	v0, v20, v22
	vfsub.vf	v24, v22, fa2
	vmerge.vvm	v20, v22, v24, v0
	vfmul.vf	v22, v20, fa1
	vfsub.vv	v18, v18, v22
	vfmul.vf	v22, v20, fa0
	vfsub.vv	v18, v18, v22
	vfmul.vv	v24, v18, v18
	vfmv.v.f	v26, ft0
	vfmul.vv	v26, v26, v18
	vfadd.vf	v26, v26, ft1
	vfmul.vv	v26, v26, v18
	vfadd.vf	v26, v26, ft2
	vfmul.vv	v26, v26, v18
	vfadd.vf	v26, v26, ft3
	vfmul.vv	v26, v26, v18
	vfadd.vf	v26, v26, ft4
	vfmul.vv	v26, v26, v18
	vfadd.vf	v26, v26, ft5
	vfmul.vv	v26, v26, v24
	vfadd.vv	v26, v26, v18
	vfadd.vf	v26, v26, fa2
	vfcvt.rtz.x.f.v	v28, v20
	vadd.vx	v28, v28, a2
	vsll.vi	v28, v28, 23
	vfmul.vv	v4, v26, v28
	#NO_APP
	flw	ft6, 8(a1)
	#APP
	vfmv.v.f	v2, ft6
	#NO_APP
	#APP
	vfdiv.vv	v18, v4, v2
	#NO_APP
	#APP
	vle32.v	v2, (t2)
	#NO_APP
	#APP
	vfmin.vf	v20, v2, fa5
	vfmax.vf	v20, v20, fa4
	vfmul.vf	v22, v20, fa3
	vfadd.vf	v22, v22, ft5
	vfcvt.rtz.x.f.v	v30, v22
	vfcvt.f.x.v	v24, v30
	vmflt.vv	v0, v22, v24
	vfsub.vf	v26, v24, fa2
	vmerge.vvm	v22, v24, v26, v0
	vfmul.vf	v24, v22, fa1
	vfsub.vv	v20, v20, v24
	vfmul.vf	v24, v22, fa0
	vfsub.vv	v20, v20, v24
	vfmul.vv	v26, v20, v20
	vfmv.v.f	v28, ft0
	vfmul.vv	v28, v28, v20
	vfadd.vf	v28, v28, ft1
	vfmul.vv	v28, v28, v20
	vfadd.vf	v28, v28, ft2
	vfmul.vv	v28, v28, v20
	vfadd.vf	v28, v28, ft3
	vfmul.vv	v28, v28, v20
	vfadd.vf	v28, v28, ft4
	vfmul.vv	v28, v28, v20
	vfadd.vf	v28, v28, ft5
	vfmul.vv	v28, v28, v26
	vfadd.vv	v28, v28, v20
	vfadd.vf	v28, v28, fa2
	vfcvt.rtz.x.f.v	v30, v22
	vadd.vx	v30, v30, a2
	vsll.vi	v30, v30, 23
	vfmul.vv	v4, v28, v30
	#NO_APP
	flw	ft6, 12(a1)
	add	a0, t3, s3
	addi	a3, a0, 400
	#APP
	vfmv.v.f	v2, ft6
	#NO_APP
	#APP
	vfdiv.vv	v20, v4, v2
	#NO_APP
	#APP
	vse32.v	v6, (a0)
	#NO_APP
	#APP
	vse32.v	v8, (a3)
	#NO_APP
	addi	a3, a0, 800
	#APP
	vse32.v	v10, (a3)
	#NO_APP
	addi	a3, a0, 1200
	#APP
	vse32.v	v12, (a3)
	#NO_APP
	addi	a3, a0, 1600
	#APP
	vse32.v	v14, (a3)
	#NO_APP
	addi	a3, a0, 2000
	#APP
	vse32.v	v16, (a3)
	#NO_APP
	add	a3, a0, t1
	#APP
	vse32.v	v18, (a3)
	#NO_APP
	add	a3, a0, a6
	#APP
	vse32.v	v20, (a3)
	#NO_APP
	#APP
	vsetvli	zero, t0, e32, m2, ta, ma
	#NO_APP
	#APP
	vle32.v	v2, (s4)
	#NO_APP
	#APP
	vfmin.vf	v6, v2, fa5
	vfmax.vf	v6, v6, fa4
	vfmul.vf	v8, v6, fa3
	vfadd.vf	v8, v8, ft5
	vfcvt.rtz.x.f.v	v16, v8
	vfcvt.f.x.v	v10, v16
	vmflt.vv	v0, v8, v10
	vfsub.vf	v12, v10, fa2
	vmerge.vvm	v8, v10, v12, v0
	vfmul.vf	v10, v8, fa1
	vfsub.vv	v6, v6, v10
	vfmul.vf	v10, v8, fa0
	vfsub.vv	v6, v6, v10
	vfmul.vv	v12, v6, v6
	vfmv.v.f	v14, ft0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft2
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft3
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft4
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft5
	vfmul.vv	v14, v14, v12
	vfadd.vv	v14, v14, v6
	vfadd.vf	v14, v14, fa2
	vfcvt.rtz.x.f.v	v16, v8
	vadd.vx	v16, v16, a2
	vsll.vi	v16, v16, 23
	vfmul.vv	v4, v14, v16
	#NO_APP
	flw	ft6, -16(a1)
	#APP
	vfmv.v.f	v2, ft6
	#NO_APP
	#APP
	vfdiv.vv	v6, v4, v2
	#NO_APP
	#APP
	vle32.v	v2, (s5)
	#NO_APP
	#APP
	vfmin.vf	v8, v2, fa5
	vfmax.vf	v8, v8, fa4
	vfmul.vf	v10, v8, fa3
	vfadd.vf	v10, v10, ft5
	vfcvt.rtz.x.f.v	v18, v10
	vfcvt.f.x.v	v12, v18
	vmflt.vv	v0, v10, v12
	vfsub.vf	v14, v12, fa2
	vmerge.vvm	v10, v12, v14, v0
	vfmul.vf	v12, v10, fa1
	vfsub.vv	v8, v8, v12
	vfmul.vf	v12, v10, fa0
	vfsub.vv	v8, v8, v12
	vfmul.vv	v14, v8, v8
	vfmv.v.f	v16, ft0
	vfmul.vv	v16, v16, v8
	vfadd.vf	v16, v16, ft1
	vfmul.vv	v16, v16, v8
	vfadd.vf	v16, v16, ft2
	vfmul.vv	v16, v16, v8
	vfadd.vf	v16, v16, ft3
	vfmul.vv	v16, v16, v8
	vfadd.vf	v16, v16, ft4
	vfmul.vv	v16, v16, v8
	vfadd.vf	v16, v16, ft5
	vfmul.vv	v16, v16, v14
	vfadd.vv	v16, v16, v8
	vfadd.vf	v16, v16, fa2
	vfcvt.rtz.x.f.v	v18, v10
	vadd.vx	v18, v18, a2
	vsll.vi	v18, v18, 23
	vfmul.vv	v4, v16, v18
	#NO_APP
	flw	ft6, -12(a1)
	#APP
	vfmv.v.f	v2, ft6
	#NO_APP
	#APP
	vfdiv.vv	v8, v4, v2
	#NO_APP
	#APP
	vle32.v	v2, (s7)
	#NO_APP
	#APP
	vfmin.vf	v10, v2, fa5
	vfmax.vf	v10, v10, fa4
	vfmul.vf	v12, v10, fa3
	vfadd.vf	v12, v12, ft5
	vfcvt.rtz.x.f.v	v20, v12
	vfcvt.f.x.v	v14, v20
	vmflt.vv	v0, v12, v14
	vfsub.vf	v16, v14, fa2
	vmerge.vvm	v12, v14, v16, v0
	vfmul.vf	v14, v12, fa1
	vfsub.vv	v10, v10, v14
	vfmul.vf	v14, v12, fa0
	vfsub.vv	v10, v10, v14
	vfmul.vv	v16, v10, v10
	vfmv.v.f	v18, ft0
	vfmul.vv	v18, v18, v10
	vfadd.vf	v18, v18, ft1
	vfmul.vv	v18, v18, v10
	vfadd.vf	v18, v18, ft2
	vfmul.vv	v18, v18, v10
	vfadd.vf	v18, v18, ft3
	vfmul.vv	v18, v18, v10
	vfadd.vf	v18, v18, ft4
	vfmul.vv	v18, v18, v10
	vfadd.vf	v18, v18, ft5
	vfmul.vv	v18, v18, v16
	vfadd.vv	v18, v18, v10
	vfadd.vf	v18, v18, fa2
	vfcvt.rtz.x.f.v	v20, v12
	vadd.vx	v20, v20, a2
	vsll.vi	v20, v20, 23
	vfmul.vv	v4, v18, v20
	#NO_APP
	flw	ft6, -8(a1)
	#APP
	vfmv.v.f	v2, ft6
	#NO_APP
	#APP
	vfdiv.vv	v10, v4, v2
	#NO_APP
	#APP
	vle32.v	v2, (s8)
	#NO_APP
	#APP
	vfmin.vf	v12, v2, fa5
	vfmax.vf	v12, v12, fa4
	vfmul.vf	v14, v12, fa3
	vfadd.vf	v14, v14, ft5
	vfcvt.rtz.x.f.v	v22, v14
	vfcvt.f.x.v	v16, v22
	vmflt.vv	v0, v14, v16
	vfsub.vf	v18, v16, fa2
	vmerge.vvm	v14, v16, v18, v0
	vfmul.vf	v16, v14, fa1
	vfsub.vv	v12, v12, v16
	vfmul.vf	v16, v14, fa0
	vfsub.vv	v12, v12, v16
	vfmul.vv	v18, v12, v12
	vfmv.v.f	v20, ft0
	vfmul.vv	v20, v20, v12
	vfadd.vf	v20, v20, ft1
	vfmul.vv	v20, v20, v12
	vfadd.vf	v20, v20, ft2
	vfmul.vv	v20, v20, v12
	vfadd.vf	v20, v20, ft3
	vfmul.vv	v20, v20, v12
	vfadd.vf	v20, v20, ft4
	vfmul.vv	v20, v20, v12
	vfadd.vf	v20, v20, ft5
	vfmul.vv	v20, v20, v18
	vfadd.vv	v20, v20, v12
	vfadd.vf	v20, v20, fa2
	vfcvt.rtz.x.f.v	v22, v14
	vadd.vx	v22, v22, a2
	vsll.vi	v22, v22, 23
	vfmul.vv	v4, v20, v22
	#NO_APP
	flw	ft6, -4(a1)
	#APP
	vfmv.v.f	v2, ft6
	#NO_APP
	#APP
	vfdiv.vv	v12, v4, v2
	#NO_APP
	#APP
	vle32.v	v2, (s6)
	#NO_APP
	#APP
	vfmin.vf	v14, v2, fa5
	vfmax.vf	v14, v14, fa4
	vfmul.vf	v16, v14, fa3
	vfadd.vf	v16, v16, ft5
	vfcvt.rtz.x.f.v	v24, v16
	vfcvt.f.x.v	v18, v24
	vmflt.vv	v0, v16, v18
	vfsub.vf	v20, v18, fa2
	vmerge.vvm	v16, v18, v20, v0
	vfmul.vf	v18, v16, fa1
	vfsub.vv	v14, v14, v18
	vfmul.vf	v18, v16, fa0
	vfsub.vv	v14, v14, v18
	vfmul.vv	v20, v14, v14
	vfmv.v.f	v22, ft0
	vfmul.vv	v22, v22, v14
	vfadd.vf	v22, v22, ft1
	vfmul.vv	v22, v22, v14
	vfadd.vf	v22, v22, ft2
	vfmul.vv	v22, v22, v14
	vfadd.vf	v22, v22, ft3
	vfmul.vv	v22, v22, v14
	vfadd.vf	v22, v22, ft4
	vfmul.vv	v22, v22, v14
	vfadd.vf	v22, v22, ft5
	vfmul.vv	v22, v22, v20
	vfadd.vv	v22, v22, v14
	vfadd.vf	v22, v22, fa2
	vfcvt.rtz.x.f.v	v24, v16
	vadd.vx	v24, v24, a2
	vsll.vi	v24, v24, 23
	vfmul.vv	v4, v22, v24
	#NO_APP
	flw	ft6, 0(a1)
	#APP
	vfmv.v.f	v2, ft6
	#NO_APP
	#APP
	vfdiv.vv	v14, v4, v2
	#NO_APP
	#APP
	vle32.v	v2, (s11)
	#NO_APP
	#APP
	vfmin.vf	v16, v2, fa5
	vfmax.vf	v16, v16, fa4
	vfmul.vf	v18, v16, fa3
	vfadd.vf	v18, v18, ft5
	vfcvt.rtz.x.f.v	v26, v18
	vfcvt.f.x.v	v20, v26
	vmflt.vv	v0, v18, v20
	vfsub.vf	v22, v20, fa2
	vmerge.vvm	v18, v20, v22, v0
	vfmul.vf	v20, v18, fa1
	vfsub.vv	v16, v16, v20
	vfmul.vf	v20, v18, fa0
	vfsub.vv	v16, v16, v20
	vfmul.vv	v22, v16, v16
	vfmv.v.f	v24, ft0
	vfmul.vv	v24, v24, v16
	vfadd.vf	v24, v24, ft1
	vfmul.vv	v24, v24, v16
	vfadd.vf	v24, v24, ft2
	vfmul.vv	v24, v24, v16
	vfadd.vf	v24, v24, ft3
	vfmul.vv	v24, v24, v16
	vfadd.vf	v24, v24, ft4
	vfmul.vv	v24, v24, v16
	vfadd.vf	v24, v24, ft5
	vfmul.vv	v24, v24, v22
	vfadd.vv	v24, v24, v16
	vfadd.vf	v24, v24, fa2
	vfcvt.rtz.x.f.v	v26, v18
	vadd.vx	v26, v26, a2
	vsll.vi	v26, v26, 23
	vfmul.vv	v4, v24, v26
	#NO_APP
	flw	ft6, 4(a1)
	#APP
	vfmv.v.f	v2, ft6
	#NO_APP
	#APP
	vfdiv.vv	v16, v4, v2
	#NO_APP
	#APP
	vle32.v	v2, (s9)
	#NO_APP
	#APP
	vfmin.vf	v18, v2, fa5
	vfmax.vf	v18, v18, fa4
	vfmul.vf	v20, v18, fa3
	vfadd.vf	v20, v20, ft5
	vfcvt.rtz.x.f.v	v28, v20
	vfcvt.f.x.v	v22, v28
	vmflt.vv	v0, v20, v22
	vfsub.vf	v24, v22, fa2
	vmerge.vvm	v20, v22, v24, v0
	vfmul.vf	v22, v20, fa1
	vfsub.vv	v18, v18, v22
	vfmul.vf	v22, v20, fa0
	vfsub.vv	v18, v18, v22
	vfmul.vv	v24, v18, v18
	vfmv.v.f	v26, ft0
	vfmul.vv	v26, v26, v18
	vfadd.vf	v26, v26, ft1
	vfmul.vv	v26, v26, v18
	vfadd.vf	v26, v26, ft2
	vfmul.vv	v26, v26, v18
	vfadd.vf	v26, v26, ft3
	vfmul.vv	v26, v26, v18
	vfadd.vf	v26, v26, ft4
	vfmul.vv	v26, v26, v18
	vfadd.vf	v26, v26, ft5
	vfmul.vv	v26, v26, v24
	vfadd.vv	v26, v26, v18
	vfadd.vf	v26, v26, fa2
	vfcvt.rtz.x.f.v	v28, v20
	vadd.vx	v28, v28, a2
	vsll.vi	v28, v28, 23
	vfmul.vv	v4, v26, v28
	#NO_APP
	flw	ft6, 8(a1)
	#APP
	vfmv.v.f	v2, ft6
	#NO_APP
	#APP
	vfdiv.vv	v18, v4, v2
	#NO_APP
	#APP
	vle32.v	v2, (s10)
	#NO_APP
	#APP
	vfmin.vf	v20, v2, fa5
	vfmax.vf	v20, v20, fa4
	vfmul.vf	v22, v20, fa3
	vfadd.vf	v22, v22, ft5
	vfcvt.rtz.x.f.v	v30, v22
	vfcvt.f.x.v	v24, v30
	vmflt.vv	v0, v22, v24
	vfsub.vf	v26, v24, fa2
	vmerge.vvm	v22, v24, v26, v0
	vfmul.vf	v24, v22, fa1
	vfsub.vv	v20, v20, v24
	vfmul.vf	v24, v22, fa0
	vfsub.vv	v20, v20, v24
	vfmul.vv	v26, v20, v20
	vfmv.v.f	v28, ft0
	vfmul.vv	v28, v28, v20
	vfadd.vf	v28, v28, ft1
	vfmul.vv	v28, v28, v20
	vfadd.vf	v28, v28, ft2
	vfmul.vv	v28, v28, v20
	vfadd.vf	v28, v28, ft3
	vfmul.vv	v28, v28, v20
	vfadd.vf	v28, v28, ft4
	vfmul.vv	v28, v28, v20
	vfadd.vf	v28, v28, ft5
	vfmul.vv	v28, v28, v26
	vfadd.vv	v28, v28, v20
	vfadd.vf	v28, v28, fa2
	vfcvt.rtz.x.f.v	v30, v22
	vadd.vx	v30, v30, a2
	vsll.vi	v30, v30, 23
	vfmul.vv	v4, v28, v30
	#NO_APP
	flw	ft6, 12(a1)
	addi	a3, a0, 256
	#APP
	vfmv.v.f	v2, ft6
	#NO_APP
	#APP
	vfdiv.vv	v20, v4, v2
	#NO_APP
	#APP
	vse32.v	v6, (a3)
	#NO_APP
	addi	a3, a0, 656
	#APP
	vse32.v	v8, (a3)
	#NO_APP
	addi	a3, a0, 1056
	#APP
	vse32.v	v10, (a3)
	#NO_APP
	addi	a3, a0, 1456
	#APP
	vse32.v	v12, (a3)
	#NO_APP
	addi	a3, a0, 1856
	#APP
	vse32.v	v14, (a3)
	#NO_APP
	add	a3, a0, t5
	#APP
	vse32.v	v16, (a3)
	#NO_APP
	add	a3, a0, t6
	#APP
	vse32.v	v18, (a3)
	#NO_APP
	add	a0, a0, s2
	#APP
	vse32.v	v20, (a0)
	#NO_APP
	addi	a0, s3, 2047
	addi	a1, a1, 32
	addi	s3, a0, 1153
	beq	a1, t4, .LBB0_2
	j	.LBB0_1
.LBB0_2:
	ld	ra, 104(sp)                     # 8-byte Folded Reload
	ld	s0, 96(sp)                      # 8-byte Folded Reload
	ld	s1, 88(sp)                      # 8-byte Folded Reload
	ld	s2, 80(sp)                      # 8-byte Folded Reload
	ld	s3, 72(sp)                      # 8-byte Folded Reload
	ld	s4, 64(sp)                      # 8-byte Folded Reload
	ld	s5, 56(sp)                      # 8-byte Folded Reload
	ld	s6, 48(sp)                      # 8-byte Folded Reload
	ld	s7, 40(sp)                      # 8-byte Folded Reload
	ld	s8, 32(sp)                      # 8-byte Folded Reload
	ld	s9, 24(sp)                      # 8-byte Folded Reload
	ld	s10, 16(sp)                     # 8-byte Folded Reload
	ld	s11, 8(sp)                      # 8-byte Folded Reload
	addi	sp, sp, 112
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.type	total,@object                   # @total
	.section	.bss.total,"aw",@nobits
	.globl	total
	.p2align	2, 0x0
total:
	.zero	128
	.size	total, 128

	.type	I,@object                       # @I
	.section	.bss.I,"aw",@nobits
	.globl	I
	.p2align	2, 0x0
I:
	.zero	12800
	.size	I, 12800

	.type	Y,@object                       # @Y
	.section	.bss.Y,"aw",@nobits
	.globl	Y
	.p2align	2, 0x0
Y:
	.zero	12800
	.size	Y, 12800

	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
	.addrsig_sym I
	.addrsig_sym Y
