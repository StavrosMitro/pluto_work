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
	addi	sp, sp, -48
	sd	s0, 40(sp)                      # 8-byte Folded Spill
	sd	s1, 32(sp)                      # 8-byte Folded Spill
	sd	s2, 24(sp)                      # 8-byte Folded Spill
	sd	s3, 16(sp)                      # 8-byte Folded Spill
	sd	s4, 8(sp)                       # 8-byte Folded Spill
	sd	s5, 0(sp)                       # 8-byte Folded Spill
	li	s5, 0
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(total)
	li	t0, 32
.Lpcrel_hi1:
	auipc	a2, %pcrel_hi(I)
.Lpcrel_hi2:
	auipc	a3, %pcrel_hi(.LCPI0_0)
.Lpcrel_hi3:
	auipc	a4, %pcrel_hi(.LCPI0_1)
.Lpcrel_hi4:
	auipc	a5, %pcrel_hi(.LCPI0_2)
	lui	s1, 260096
	flw	fa5, %pcrel_lo(.Lpcrel_hi2)(a3)
	lui	a3, 258840
	flw	fa4, %pcrel_lo(.Lpcrel_hi3)(a4)
.Lpcrel_hi5:
	auipc	a4, %pcrel_hi(.LCPI0_3)
	flw	fa3, %pcrel_lo(.Lpcrel_hi4)(a5)
.Lpcrel_hi6:
	auipc	a5, %pcrel_hi(.LCPI0_4)
	fmv.w.x	ft3, s1
.Lpcrel_hi7:
	auipc	s1, %pcrel_hi(.LCPI0_5)
	fmv.w.x	ft4, a3
.Lpcrel_hi8:
	auipc	a3, %pcrel_hi(.LCPI0_6)
	flw	fa2, %pcrel_lo(.Lpcrel_hi5)(a4)
.Lpcrel_hi9:
	auipc	a4, %pcrel_hi(.LCPI0_7)
	flw	fa1, %pcrel_lo(.Lpcrel_hi6)(a5)
.Lpcrel_hi10:
	auipc	s0, %pcrel_hi(.LCPI0_8)
	flw	fa0, %pcrel_lo(.Lpcrel_hi7)(s1)
	lui	s1, 258048
	flw	ft0, %pcrel_lo(.Lpcrel_hi8)(a3)
	li	a5, 127
	addi	a6, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	t1, a2, %pcrel_lo(.Lpcrel_hi1)
	flw	ft1, %pcrel_lo(.Lpcrel_hi9)(a4)
	flw	ft2, %pcrel_lo(.Lpcrel_hi10)(s0)
	fmv.w.x	ft5, s1
	addi	a4, a6, 4
.Lpcrel_hi11:
	auipc	a0, %pcrel_hi(Y)
	addi	t2, a0, %pcrel_lo(.Lpcrel_hi11)
	addi	a7, a6, 124
.LBB0_1:                                # =>This Inner Loop Header: Depth=1
	sw	zero, -4(a4)
	sw	zero, 0(a4)
	sw	zero, 4(a4)
	add	a2, t1, s5
	#APP
	vsetvli	zero, t0, e32, m2, ta, ma
	#NO_APP
	addi	a3, a2, 400
	addi	a0, a2, 800
	flw	ft6, -4(a4)
	addi	s1, a2, 128
	addi	s0, a2, 528
	addi	s4, a2, 928
	#APP
	vfmv.s.f	v31, ft6
	#NO_APP
	flw	ft6, 0(a4)
	addi	t6, a2, 256
	addi	s2, a2, 656
	addi	s3, a2, 1056
	#APP
	vfmv.s.f	v30, ft6
	#NO_APP
	flw	ft6, 4(a4)
	addi	t5, a2, 384
	addi	t3, a2, 784
	addi	t4, a2, 1184
	#APP
	vfmv.s.f	v29, ft6
	#NO_APP
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	#APP
	vfmin.vf	v6, v2, fa5
	vfmax.vf	v6, v6, fa4
	vfmul.vf	v8, v6, fa3
	vfadd.vf	v8, v8, ft5
	vfcvt.rtz.x.f.v	v16, v8
	vfcvt.f.x.v	v10, v16
	vmflt.vv	v0, v8, v10
	vfsub.vf	v12, v10, ft3
	vmerge.vvm	v8, v10, v12, v0
	vfmul.vf	v10, v8, ft4
	vfsub.vv	v6, v6, v10
	vfmul.vf	v10, v8, fa2
	vfsub.vv	v6, v6, v10
	vfmul.vv	v12, v6, v6
	vfmv.v.f	v14, fa1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, fa0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft2
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft5
	vfmul.vv	v14, v14, v12
	vfadd.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft3
	vfcvt.rtz.x.f.v	v16, v8
	vadd.vx	v16, v16, a5
	vsll.vi	v16, v16, 23
	vfmul.vv	v4, v14, v16
	#NO_APP
	#APP
	vfredosum.vs	v31, v4, v31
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
	vfsub.vf	v12, v10, ft3
	vmerge.vvm	v8, v10, v12, v0
	vfmul.vf	v10, v8, ft4
	vfsub.vv	v6, v6, v10
	vfmul.vf	v10, v8, fa2
	vfsub.vv	v6, v6, v10
	vfmul.vv	v12, v6, v6
	vfmv.v.f	v14, fa1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, fa0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft2
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft5
	vfmul.vv	v14, v14, v12
	vfadd.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft3
	vfcvt.rtz.x.f.v	v16, v8
	vadd.vx	v16, v16, a5
	vsll.vi	v16, v16, 23
	vfmul.vv	v4, v14, v16
	#NO_APP
	#APP
	vfredosum.vs	v30, v4, v30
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
	vfsub.vf	v12, v10, ft3
	vmerge.vvm	v8, v10, v12, v0
	vfmul.vf	v10, v8, ft4
	vfsub.vv	v6, v6, v10
	vfmul.vf	v10, v8, fa2
	vfsub.vv	v6, v6, v10
	vfmul.vv	v12, v6, v6
	vfmv.v.f	v14, fa1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, fa0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft2
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft5
	vfmul.vv	v14, v14, v12
	vfadd.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft3
	vfcvt.rtz.x.f.v	v16, v8
	vadd.vx	v16, v16, a5
	vsll.vi	v16, v16, 23
	vfmul.vv	v4, v14, v16
	#NO_APP
	#APP
	vfredosum.vs	v29, v4, v29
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
	vfsub.vf	v12, v10, ft3
	vmerge.vvm	v8, v10, v12, v0
	vfmul.vf	v10, v8, ft4
	vfsub.vv	v6, v6, v10
	vfmul.vf	v10, v8, fa2
	vfsub.vv	v6, v6, v10
	vfmul.vv	v12, v6, v6
	vfmv.v.f	v14, fa1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, fa0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft2
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft5
	vfmul.vv	v14, v14, v12
	vfadd.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft3
	vfcvt.rtz.x.f.v	v16, v8
	vadd.vx	v16, v16, a5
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
	vfsub.vf	v12, v10, ft3
	vmerge.vvm	v8, v10, v12, v0
	vfmul.vf	v10, v8, ft4
	vfsub.vv	v6, v6, v10
	vfmul.vf	v10, v8, fa2
	vfsub.vv	v6, v6, v10
	vfmul.vv	v12, v6, v6
	vfmv.v.f	v14, fa1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, fa0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft2
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft5
	vfmul.vv	v14, v14, v12
	vfadd.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft3
	vfcvt.rtz.x.f.v	v16, v8
	vadd.vx	v16, v16, a5
	vsll.vi	v16, v16, 23
	vfmul.vv	v4, v14, v16
	#NO_APP
	#APP
	vfredosum.vs	v30, v4, v30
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
	vfsub.vf	v12, v10, ft3
	vmerge.vvm	v8, v10, v12, v0
	vfmul.vf	v10, v8, ft4
	vfsub.vv	v6, v6, v10
	vfmul.vf	v10, v8, fa2
	vfsub.vv	v6, v6, v10
	vfmul.vv	v12, v6, v6
	vfmv.v.f	v14, fa1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, fa0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft2
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft5
	vfmul.vv	v14, v14, v12
	vfadd.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft3
	vfcvt.rtz.x.f.v	v16, v8
	vadd.vx	v16, v16, a5
	vsll.vi	v16, v16, 23
	vfmul.vv	v4, v14, v16
	#NO_APP
	#APP
	vfredosum.vs	v29, v4, v29
	#NO_APP
	#APP
	vle32.v	v2, (t6)
	#NO_APP
	#APP
	vfmin.vf	v6, v2, fa5
	vfmax.vf	v6, v6, fa4
	vfmul.vf	v8, v6, fa3
	vfadd.vf	v8, v8, ft5
	vfcvt.rtz.x.f.v	v16, v8
	vfcvt.f.x.v	v10, v16
	vmflt.vv	v0, v8, v10
	vfsub.vf	v12, v10, ft3
	vmerge.vvm	v8, v10, v12, v0
	vfmul.vf	v10, v8, ft4
	vfsub.vv	v6, v6, v10
	vfmul.vf	v10, v8, fa2
	vfsub.vv	v6, v6, v10
	vfmul.vv	v12, v6, v6
	vfmv.v.f	v14, fa1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, fa0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft2
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft5
	vfmul.vv	v14, v14, v12
	vfadd.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft3
	vfcvt.rtz.x.f.v	v16, v8
	vadd.vx	v16, v16, a5
	vsll.vi	v16, v16, 23
	vfmul.vv	v4, v14, v16
	#NO_APP
	#APP
	vfredosum.vs	v31, v4, v31
	#NO_APP
	#APP
	vle32.v	v2, (s2)
	#NO_APP
	#APP
	vfmin.vf	v6, v2, fa5
	vfmax.vf	v6, v6, fa4
	vfmul.vf	v8, v6, fa3
	vfadd.vf	v8, v8, ft5
	vfcvt.rtz.x.f.v	v16, v8
	vfcvt.f.x.v	v10, v16
	vmflt.vv	v0, v8, v10
	vfsub.vf	v12, v10, ft3
	vmerge.vvm	v8, v10, v12, v0
	vfmul.vf	v10, v8, ft4
	vfsub.vv	v6, v6, v10
	vfmul.vf	v10, v8, fa2
	vfsub.vv	v6, v6, v10
	vfmul.vv	v12, v6, v6
	vfmv.v.f	v14, fa1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, fa0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft2
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft5
	vfmul.vv	v14, v14, v12
	vfadd.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft3
	vfcvt.rtz.x.f.v	v16, v8
	vadd.vx	v16, v16, a5
	vsll.vi	v16, v16, 23
	vfmul.vv	v4, v14, v16
	#NO_APP
	#APP
	vfredosum.vs	v30, v4, v30
	#NO_APP
	#APP
	vle32.v	v2, (s3)
	#NO_APP
	#APP
	vfmin.vf	v6, v2, fa5
	vfmax.vf	v6, v6, fa4
	vfmul.vf	v8, v6, fa3
	vfadd.vf	v8, v8, ft5
	vfcvt.rtz.x.f.v	v16, v8
	vfcvt.f.x.v	v10, v16
	vmflt.vv	v0, v8, v10
	vfsub.vf	v12, v10, ft3
	vmerge.vvm	v8, v10, v12, v0
	vfmul.vf	v10, v8, ft4
	vfsub.vv	v6, v6, v10
	vfmul.vf	v10, v8, fa2
	vfsub.vv	v6, v6, v10
	vfmul.vv	v12, v6, v6
	vfmv.v.f	v14, fa1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, fa0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft2
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft5
	vfmul.vv	v14, v14, v12
	vfadd.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft3
	vfcvt.rtz.x.f.v	v16, v8
	vadd.vx	v16, v16, a5
	vsll.vi	v16, v16, 23
	vfmul.vv	v4, v14, v16
	#NO_APP
	#APP
	vfredosum.vs	v29, v4, v29
	#NO_APP
	#APP
	vsetivli	zero, 4, e32, m2, ta, ma
	#NO_APP
	#APP
	vle32.v	v2, (t5)
	#NO_APP
	#APP
	vfmin.vf	v6, v2, fa5
	vfmax.vf	v6, v6, fa4
	vfmul.vf	v8, v6, fa3
	vfadd.vf	v8, v8, ft5
	vfcvt.rtz.x.f.v	v16, v8
	vfcvt.f.x.v	v10, v16
	vmflt.vv	v0, v8, v10
	vfsub.vf	v12, v10, ft3
	vmerge.vvm	v8, v10, v12, v0
	vfmul.vf	v10, v8, ft4
	vfsub.vv	v6, v6, v10
	vfmul.vf	v10, v8, fa2
	vfsub.vv	v6, v6, v10
	vfmul.vv	v12, v6, v6
	vfmv.v.f	v14, fa1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, fa0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft2
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft5
	vfmul.vv	v14, v14, v12
	vfadd.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft3
	vfcvt.rtz.x.f.v	v16, v8
	vadd.vx	v16, v16, a5
	vsll.vi	v16, v16, 23
	vfmul.vv	v4, v14, v16
	#NO_APP
	#APP
	vfredosum.vs	v31, v4, v31
	#NO_APP
	#APP
	vle32.v	v2, (t3)
	#NO_APP
	#APP
	vfmin.vf	v6, v2, fa5
	vfmax.vf	v6, v6, fa4
	vfmul.vf	v8, v6, fa3
	vfadd.vf	v8, v8, ft5
	vfcvt.rtz.x.f.v	v16, v8
	vfcvt.f.x.v	v10, v16
	vmflt.vv	v0, v8, v10
	vfsub.vf	v12, v10, ft3
	vmerge.vvm	v8, v10, v12, v0
	vfmul.vf	v10, v8, ft4
	vfsub.vv	v6, v6, v10
	vfmul.vf	v10, v8, fa2
	vfsub.vv	v6, v6, v10
	vfmul.vv	v12, v6, v6
	vfmv.v.f	v14, fa1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, fa0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft2
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft5
	vfmul.vv	v14, v14, v12
	vfadd.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft3
	vfcvt.rtz.x.f.v	v16, v8
	vadd.vx	v16, v16, a5
	vsll.vi	v16, v16, 23
	vfmul.vv	v4, v14, v16
	#NO_APP
	#APP
	vfredosum.vs	v30, v4, v30
	#NO_APP
	#APP
	vle32.v	v2, (t4)
	#NO_APP
	#APP
	vfmin.vf	v6, v2, fa5
	vfmax.vf	v6, v6, fa4
	vfmul.vf	v8, v6, fa3
	vfadd.vf	v8, v8, ft5
	vfcvt.rtz.x.f.v	v16, v8
	vfcvt.f.x.v	v10, v16
	vmflt.vv	v0, v8, v10
	vfsub.vf	v12, v10, ft3
	vmerge.vvm	v8, v10, v12, v0
	vfmul.vf	v10, v8, ft4
	vfsub.vv	v6, v6, v10
	vfmul.vf	v10, v8, fa2
	vfsub.vv	v6, v6, v10
	vfmul.vv	v12, v6, v6
	vfmv.v.f	v14, fa1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, fa0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft2
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft5
	vfmul.vv	v14, v14, v12
	vfadd.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft3
	vfcvt.rtz.x.f.v	v16, v8
	vadd.vx	v16, v16, a5
	vsll.vi	v16, v16, 23
	vfmul.vv	v4, v14, v16
	#NO_APP
	#APP
	vfredosum.vs	v29, v4, v29
	#NO_APP
	#APP
	vfmv.f.s	ft6, v31
	#NO_APP
	fsw	ft6, -4(a4)
	#APP
	vfmv.f.s	ft6, v30
	#NO_APP
	fsw	ft6, 0(a4)
	#APP
	vfmv.f.s	ft6, v29
	#NO_APP
	fsw	ft6, 4(a4)
	#APP
	vsetvli	zero, t0, e32, m2, ta, ma
	#NO_APP
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	#APP
	vfmin.vf	v6, v2, fa5
	vfmax.vf	v6, v6, fa4
	vfmul.vf	v8, v6, fa3
	vfadd.vf	v8, v8, ft5
	vfcvt.rtz.x.f.v	v16, v8
	vfcvt.f.x.v	v10, v16
	vmflt.vv	v0, v8, v10
	vfsub.vf	v12, v10, ft3
	vmerge.vvm	v8, v10, v12, v0
	vfmul.vf	v10, v8, ft4
	vfsub.vv	v6, v6, v10
	vfmul.vf	v10, v8, fa2
	vfsub.vv	v6, v6, v10
	vfmul.vv	v12, v6, v6
	vfmv.v.f	v14, fa1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, fa0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft2
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft5
	vfmul.vv	v14, v14, v12
	vfadd.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft3
	vfcvt.rtz.x.f.v	v16, v8
	vadd.vx	v16, v16, a5
	vsll.vi	v16, v16, 23
	vfmul.vv	v4, v14, v16
	#NO_APP
	flw	ft6, -4(a4)
	#APP
	vfmv.v.f	v2, ft6
	#NO_APP
	#APP
	vfdiv.vv	v6, v4, v2
	#NO_APP
	#APP
	vle32.v	v4, (a3)
	#NO_APP
	#APP
	vfmin.vf	v10, v4, fa5
	vfmax.vf	v10, v10, fa4
	vfmul.vf	v12, v10, fa3
	vfadd.vf	v12, v12, ft5
	vfcvt.rtz.x.f.v	v20, v12
	vfcvt.f.x.v	v14, v20
	vmflt.vv	v0, v12, v14
	vfsub.vf	v16, v14, ft3
	vmerge.vvm	v12, v14, v16, v0
	vfmul.vf	v14, v12, ft4
	vfsub.vv	v10, v10, v14
	vfmul.vf	v14, v12, fa2
	vfsub.vv	v10, v10, v14
	vfmul.vv	v16, v10, v10
	vfmv.v.f	v18, fa1
	vfmul.vv	v18, v18, v10
	vfadd.vf	v18, v18, fa0
	vfmul.vv	v18, v18, v10
	vfadd.vf	v18, v18, ft0
	vfmul.vv	v18, v18, v10
	vfadd.vf	v18, v18, ft1
	vfmul.vv	v18, v18, v10
	vfadd.vf	v18, v18, ft2
	vfmul.vv	v18, v18, v10
	vfadd.vf	v18, v18, ft5
	vfmul.vv	v18, v18, v16
	vfadd.vv	v18, v18, v10
	vfadd.vf	v18, v18, ft3
	vfcvt.rtz.x.f.v	v20, v12
	vadd.vx	v20, v20, a5
	vsll.vi	v20, v20, 23
	vfmul.vv	v8, v18, v20
	#NO_APP
	flw	ft6, 0(a4)
	#APP
	vfmv.v.f	v4, ft6
	#NO_APP
	#APP
	vfdiv.vv	v10, v8, v4
	#NO_APP
	#APP
	vle32.v	v8, (a0)
	#NO_APP
	#APP
	vfmin.vf	v14, v8, fa5
	vfmax.vf	v14, v14, fa4
	vfmul.vf	v16, v14, fa3
	vfadd.vf	v16, v16, ft5
	vfcvt.rtz.x.f.v	v24, v16
	vfcvt.f.x.v	v18, v24
	vmflt.vv	v0, v16, v18
	vfsub.vf	v20, v18, ft3
	vmerge.vvm	v16, v18, v20, v0
	vfmul.vf	v18, v16, ft4
	vfsub.vv	v14, v14, v18
	vfmul.vf	v18, v16, fa2
	vfsub.vv	v14, v14, v18
	vfmul.vv	v20, v14, v14
	vfmv.v.f	v22, fa1
	vfmul.vv	v22, v22, v14
	vfadd.vf	v22, v22, fa0
	vfmul.vv	v22, v22, v14
	vfadd.vf	v22, v22, ft0
	vfmul.vv	v22, v22, v14
	vfadd.vf	v22, v22, ft1
	vfmul.vv	v22, v22, v14
	vfadd.vf	v22, v22, ft2
	vfmul.vv	v22, v22, v14
	vfadd.vf	v22, v22, ft5
	vfmul.vv	v22, v22, v20
	vfadd.vv	v22, v22, v14
	vfadd.vf	v22, v22, ft3
	vfcvt.rtz.x.f.v	v24, v16
	vadd.vx	v24, v24, a5
	vsll.vi	v24, v24, 23
	vfmul.vv	v12, v22, v24
	#NO_APP
	flw	ft6, 4(a4)
	add	a0, t2, s5
	addi	a2, a0, 400
	addi	a3, a0, 800
	#APP
	vfmv.v.f	v8, ft6
	#NO_APP
	#APP
	vfdiv.vv	v14, v12, v8
	#NO_APP
	#APP
	vle32.v	v12, (s1)
	#NO_APP
	addi	s1, a0, 128
	#APP
	vfmin.vf	v18, v12, fa5
	vfmax.vf	v18, v18, fa4
	vfmul.vf	v20, v18, fa3
	vfadd.vf	v20, v20, ft5
	vfcvt.rtz.x.f.v	v28, v20
	vfcvt.f.x.v	v22, v28
	vmflt.vv	v0, v20, v22
	vfsub.vf	v24, v22, ft3
	vmerge.vvm	v20, v22, v24, v0
	vfmul.vf	v22, v20, ft4
	vfsub.vv	v18, v18, v22
	vfmul.vf	v22, v20, fa2
	vfsub.vv	v18, v18, v22
	vfmul.vv	v24, v18, v18
	vfmv.v.f	v26, fa1
	vfmul.vv	v26, v26, v18
	vfadd.vf	v26, v26, fa0
	vfmul.vv	v26, v26, v18
	vfadd.vf	v26, v26, ft0
	vfmul.vv	v26, v26, v18
	vfadd.vf	v26, v26, ft1
	vfmul.vv	v26, v26, v18
	vfadd.vf	v26, v26, ft2
	vfmul.vv	v26, v26, v18
	vfadd.vf	v26, v26, ft5
	vfmul.vv	v26, v26, v24
	vfadd.vv	v26, v26, v18
	vfadd.vf	v26, v26, ft3
	vfcvt.rtz.x.f.v	v28, v20
	vadd.vx	v28, v28, a5
	vsll.vi	v28, v28, 23
	vfmul.vv	v16, v26, v28
	#NO_APP
	#APP
	vfdiv.vv	v12, v16, v2
	#NO_APP
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	addi	s0, a0, 528
	#APP
	vfmin.vf	v18, v2, fa5
	vfmax.vf	v18, v18, fa4
	vfmul.vf	v20, v18, fa3
	vfadd.vf	v20, v20, ft5
	vfcvt.rtz.x.f.v	v28, v20
	vfcvt.f.x.v	v22, v28
	vmflt.vv	v0, v20, v22
	vfsub.vf	v24, v22, ft3
	vmerge.vvm	v20, v22, v24, v0
	vfmul.vf	v22, v20, ft4
	vfsub.vv	v18, v18, v22
	vfmul.vf	v22, v20, fa2
	vfsub.vv	v18, v18, v22
	vfmul.vv	v24, v18, v18
	vfmv.v.f	v26, fa1
	vfmul.vv	v26, v26, v18
	vfadd.vf	v26, v26, fa0
	vfmul.vv	v26, v26, v18
	vfadd.vf	v26, v26, ft0
	vfmul.vv	v26, v26, v18
	vfadd.vf	v26, v26, ft1
	vfmul.vv	v26, v26, v18
	vfadd.vf	v26, v26, ft2
	vfmul.vv	v26, v26, v18
	vfadd.vf	v26, v26, ft5
	vfmul.vv	v26, v26, v24
	vfadd.vv	v26, v26, v18
	vfadd.vf	v26, v26, ft3
	vfcvt.rtz.x.f.v	v28, v20
	vadd.vx	v28, v28, a5
	vsll.vi	v28, v28, 23
	vfmul.vv	v16, v26, v28
	#NO_APP
	#APP
	vfdiv.vv	v2, v16, v4
	#NO_APP
	#APP
	vle32.v	v4, (s4)
	#NO_APP
	addi	a1, a0, 928
	#APP
	vfmin.vf	v18, v4, fa5
	vfmax.vf	v18, v18, fa4
	vfmul.vf	v20, v18, fa3
	vfadd.vf	v20, v20, ft5
	vfcvt.rtz.x.f.v	v28, v20
	vfcvt.f.x.v	v22, v28
	vmflt.vv	v0, v20, v22
	vfsub.vf	v24, v22, ft3
	vmerge.vvm	v20, v22, v24, v0
	vfmul.vf	v22, v20, ft4
	vfsub.vv	v18, v18, v22
	vfmul.vf	v22, v20, fa2
	vfsub.vv	v18, v18, v22
	vfmul.vv	v24, v18, v18
	vfmv.v.f	v26, fa1
	vfmul.vv	v26, v26, v18
	vfadd.vf	v26, v26, fa0
	vfmul.vv	v26, v26, v18
	vfadd.vf	v26, v26, ft0
	vfmul.vv	v26, v26, v18
	vfadd.vf	v26, v26, ft1
	vfmul.vv	v26, v26, v18
	vfadd.vf	v26, v26, ft2
	vfmul.vv	v26, v26, v18
	vfadd.vf	v26, v26, ft5
	vfmul.vv	v26, v26, v24
	vfadd.vv	v26, v26, v18
	vfadd.vf	v26, v26, ft3
	vfcvt.rtz.x.f.v	v28, v20
	vadd.vx	v28, v28, a5
	vsll.vi	v28, v28, 23
	vfmul.vv	v16, v26, v28
	#NO_APP
	#APP
	vfdiv.vv	v4, v16, v8
	#NO_APP
	#APP
	vse32.v	v6, (a0)
	#NO_APP
	#APP
	vse32.v	v10, (a2)
	#NO_APP
	#APP
	vse32.v	v14, (a3)
	#NO_APP
	#APP
	vse32.v	v12, (s1)
	#NO_APP
	#APP
	vse32.v	v2, (s0)
	#NO_APP
	#APP
	vse32.v	v4, (a1)
	#NO_APP
	#APP
	vsetvli	zero, t0, e32, m2, ta, ma
	#NO_APP
	#APP
	vle32.v	v2, (t6)
	#NO_APP
	#APP
	vfmin.vf	v6, v2, fa5
	vfmax.vf	v6, v6, fa4
	vfmul.vf	v8, v6, fa3
	vfadd.vf	v8, v8, ft5
	vfcvt.rtz.x.f.v	v16, v8
	vfcvt.f.x.v	v10, v16
	vmflt.vv	v0, v8, v10
	vfsub.vf	v12, v10, ft3
	vmerge.vvm	v8, v10, v12, v0
	vfmul.vf	v10, v8, ft4
	vfsub.vv	v6, v6, v10
	vfmul.vf	v10, v8, fa2
	vfsub.vv	v6, v6, v10
	vfmul.vv	v12, v6, v6
	vfmv.v.f	v14, fa1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, fa0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft2
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft5
	vfmul.vv	v14, v14, v12
	vfadd.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft3
	vfcvt.rtz.x.f.v	v16, v8
	vadd.vx	v16, v16, a5
	vsll.vi	v16, v16, 23
	vfmul.vv	v4, v14, v16
	#NO_APP
	flw	ft6, -4(a4)
	#APP
	vfmv.v.f	v2, ft6
	#NO_APP
	#APP
	vfdiv.vv	v6, v4, v2
	#NO_APP
	#APP
	vle32.v	v2, (s2)
	#NO_APP
	#APP
	vfmin.vf	v8, v2, fa5
	vfmax.vf	v8, v8, fa4
	vfmul.vf	v10, v8, fa3
	vfadd.vf	v10, v10, ft5
	vfcvt.rtz.x.f.v	v18, v10
	vfcvt.f.x.v	v12, v18
	vmflt.vv	v0, v10, v12
	vfsub.vf	v14, v12, ft3
	vmerge.vvm	v10, v12, v14, v0
	vfmul.vf	v12, v10, ft4
	vfsub.vv	v8, v8, v12
	vfmul.vf	v12, v10, fa2
	vfsub.vv	v8, v8, v12
	vfmul.vv	v14, v8, v8
	vfmv.v.f	v16, fa1
	vfmul.vv	v16, v16, v8
	vfadd.vf	v16, v16, fa0
	vfmul.vv	v16, v16, v8
	vfadd.vf	v16, v16, ft0
	vfmul.vv	v16, v16, v8
	vfadd.vf	v16, v16, ft1
	vfmul.vv	v16, v16, v8
	vfadd.vf	v16, v16, ft2
	vfmul.vv	v16, v16, v8
	vfadd.vf	v16, v16, ft5
	vfmul.vv	v16, v16, v14
	vfadd.vv	v16, v16, v8
	vfadd.vf	v16, v16, ft3
	vfcvt.rtz.x.f.v	v18, v10
	vadd.vx	v18, v18, a5
	vsll.vi	v18, v18, 23
	vfmul.vv	v4, v16, v18
	#NO_APP
	flw	ft6, 0(a4)
	#APP
	vfmv.v.f	v2, ft6
	#NO_APP
	#APP
	vfdiv.vv	v8, v4, v2
	#NO_APP
	#APP
	vle32.v	v2, (s3)
	#NO_APP
	#APP
	vfmin.vf	v10, v2, fa5
	vfmax.vf	v10, v10, fa4
	vfmul.vf	v12, v10, fa3
	vfadd.vf	v12, v12, ft5
	vfcvt.rtz.x.f.v	v20, v12
	vfcvt.f.x.v	v14, v20
	vmflt.vv	v0, v12, v14
	vfsub.vf	v16, v14, ft3
	vmerge.vvm	v12, v14, v16, v0
	vfmul.vf	v14, v12, ft4
	vfsub.vv	v10, v10, v14
	vfmul.vf	v14, v12, fa2
	vfsub.vv	v10, v10, v14
	vfmul.vv	v16, v10, v10
	vfmv.v.f	v18, fa1
	vfmul.vv	v18, v18, v10
	vfadd.vf	v18, v18, fa0
	vfmul.vv	v18, v18, v10
	vfadd.vf	v18, v18, ft0
	vfmul.vv	v18, v18, v10
	vfadd.vf	v18, v18, ft1
	vfmul.vv	v18, v18, v10
	vfadd.vf	v18, v18, ft2
	vfmul.vv	v18, v18, v10
	vfadd.vf	v18, v18, ft5
	vfmul.vv	v18, v18, v16
	vfadd.vv	v18, v18, v10
	vfadd.vf	v18, v18, ft3
	vfcvt.rtz.x.f.v	v20, v12
	vadd.vx	v20, v20, a5
	vsll.vi	v20, v20, 23
	vfmul.vv	v4, v18, v20
	#NO_APP
	flw	ft6, 4(a4)
	addi	a1, a0, 256
	addi	a2, a0, 656
	addi	a3, a0, 1056
	#APP
	vfmv.v.f	v2, ft6
	#NO_APP
	#APP
	vfdiv.vv	v10, v4, v2
	#NO_APP
	#APP
	vse32.v	v6, (a1)
	#NO_APP
	#APP
	vse32.v	v8, (a2)
	#NO_APP
	#APP
	vse32.v	v10, (a3)
	#NO_APP
	#APP
	vsetivli	zero, 4, e32, m2, ta, ma
	#NO_APP
	#APP
	vle32.v	v2, (t5)
	#NO_APP
	#APP
	vfmin.vf	v6, v2, fa5
	vfmax.vf	v6, v6, fa4
	vfmul.vf	v8, v6, fa3
	vfadd.vf	v8, v8, ft5
	vfcvt.rtz.x.f.v	v16, v8
	vfcvt.f.x.v	v10, v16
	vmflt.vv	v0, v8, v10
	vfsub.vf	v12, v10, ft3
	vmerge.vvm	v8, v10, v12, v0
	vfmul.vf	v10, v8, ft4
	vfsub.vv	v6, v6, v10
	vfmul.vf	v10, v8, fa2
	vfsub.vv	v6, v6, v10
	vfmul.vv	v12, v6, v6
	vfmv.v.f	v14, fa1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, fa0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft2
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft5
	vfmul.vv	v14, v14, v12
	vfadd.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft3
	vfcvt.rtz.x.f.v	v16, v8
	vadd.vx	v16, v16, a5
	vsll.vi	v16, v16, 23
	vfmul.vv	v4, v14, v16
	#NO_APP
	flw	ft6, -4(a4)
	#APP
	vfmv.v.f	v2, ft6
	#NO_APP
	#APP
	vfdiv.vv	v6, v4, v2
	#NO_APP
	#APP
	vle32.v	v2, (t3)
	#NO_APP
	#APP
	vfmin.vf	v8, v2, fa5
	vfmax.vf	v8, v8, fa4
	vfmul.vf	v10, v8, fa3
	vfadd.vf	v10, v10, ft5
	vfcvt.rtz.x.f.v	v18, v10
	vfcvt.f.x.v	v12, v18
	vmflt.vv	v0, v10, v12
	vfsub.vf	v14, v12, ft3
	vmerge.vvm	v10, v12, v14, v0
	vfmul.vf	v12, v10, ft4
	vfsub.vv	v8, v8, v12
	vfmul.vf	v12, v10, fa2
	vfsub.vv	v8, v8, v12
	vfmul.vv	v14, v8, v8
	vfmv.v.f	v16, fa1
	vfmul.vv	v16, v16, v8
	vfadd.vf	v16, v16, fa0
	vfmul.vv	v16, v16, v8
	vfadd.vf	v16, v16, ft0
	vfmul.vv	v16, v16, v8
	vfadd.vf	v16, v16, ft1
	vfmul.vv	v16, v16, v8
	vfadd.vf	v16, v16, ft2
	vfmul.vv	v16, v16, v8
	vfadd.vf	v16, v16, ft5
	vfmul.vv	v16, v16, v14
	vfadd.vv	v16, v16, v8
	vfadd.vf	v16, v16, ft3
	vfcvt.rtz.x.f.v	v18, v10
	vadd.vx	v18, v18, a5
	vsll.vi	v18, v18, 23
	vfmul.vv	v4, v16, v18
	#NO_APP
	flw	ft6, 0(a4)
	#APP
	vfmv.v.f	v2, ft6
	#NO_APP
	#APP
	vfdiv.vv	v8, v4, v2
	#NO_APP
	#APP
	vle32.v	v2, (t4)
	#NO_APP
	#APP
	vfmin.vf	v10, v2, fa5
	vfmax.vf	v10, v10, fa4
	vfmul.vf	v12, v10, fa3
	vfadd.vf	v12, v12, ft5
	vfcvt.rtz.x.f.v	v20, v12
	vfcvt.f.x.v	v14, v20
	vmflt.vv	v0, v12, v14
	vfsub.vf	v16, v14, ft3
	vmerge.vvm	v12, v14, v16, v0
	vfmul.vf	v14, v12, ft4
	vfsub.vv	v10, v10, v14
	vfmul.vf	v14, v12, fa2
	vfsub.vv	v10, v10, v14
	vfmul.vv	v16, v10, v10
	vfmv.v.f	v18, fa1
	vfmul.vv	v18, v18, v10
	vfadd.vf	v18, v18, fa0
	vfmul.vv	v18, v18, v10
	vfadd.vf	v18, v18, ft0
	vfmul.vv	v18, v18, v10
	vfadd.vf	v18, v18, ft1
	vfmul.vv	v18, v18, v10
	vfadd.vf	v18, v18, ft2
	vfmul.vv	v18, v18, v10
	vfadd.vf	v18, v18, ft5
	vfmul.vv	v18, v18, v16
	vfadd.vv	v18, v18, v10
	vfadd.vf	v18, v18, ft3
	vfcvt.rtz.x.f.v	v20, v12
	vadd.vx	v20, v20, a5
	vsll.vi	v20, v20, 23
	vfmul.vv	v4, v18, v20
	#NO_APP
	flw	ft6, 4(a4)
	addi	a1, a0, 384
	addi	a2, a0, 784
	#APP
	vfmv.v.f	v2, ft6
	#NO_APP
	#APP
	vfdiv.vv	v10, v4, v2
	#NO_APP
	#APP
	vse32.v	v6, (a1)
	#NO_APP
	#APP
	vse32.v	v8, (a2)
	#NO_APP
	addi	a0, a0, 1184
	#APP
	vse32.v	v10, (a0)
	#NO_APP
	addi	a4, a4, 12
	addi	s5, s5, 1200
	bne	a4, a7, .LBB0_1
# %bb.2:
	li	a4, 0
	addi	a1, a6, 120
	li	a7, 32
	lui	t0, 3
	lui	a3, 260096
	lui	a0, 258840
	fmv.w.x	ft3, a3
	lui	a3, 258048
	fmv.w.x	ft4, a0
	li	t3, 127
	fmv.w.x	ft5, a3
	li	a6, 800
.LBB0_3:                                # =>This Inner Loop Header: Depth=1
	sw	zero, 0(a1)
	add	a0, t1, a4
	addiw	t4, t0, -288
	addiw	t6, t0, -160
	addiw	s0, t0, -32
	addiw	t5, t0, 96
	#APP
	vsetvli	zero, a7, e32, m2, ta, ma
	#NO_APP
	add	s1, a0, t4
	flw	ft6, 0(a1)
	add	a5, a0, t6
	add	a3, a0, s0
	add	a0, a0, t5
	#APP
	vfmv.s.f	v31, ft6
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
	vfsub.vf	v12, v10, ft3
	vmerge.vvm	v8, v10, v12, v0
	vfmul.vf	v10, v8, ft4
	vfsub.vv	v6, v6, v10
	vfmul.vf	v10, v8, fa2
	vfsub.vv	v6, v6, v10
	vfmul.vv	v12, v6, v6
	vfmv.v.f	v14, fa1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, fa0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft2
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft5
	vfmul.vv	v14, v14, v12
	vfadd.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft3
	vfcvt.rtz.x.f.v	v16, v8
	vadd.vx	v16, v16, t3
	vsll.vi	v16, v16, 23
	vfmul.vv	v4, v14, v16
	#NO_APP
	#APP
	vfredosum.vs	v31, v4, v31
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
	vfsub.vf	v12, v10, ft3
	vmerge.vvm	v8, v10, v12, v0
	vfmul.vf	v10, v8, ft4
	vfsub.vv	v6, v6, v10
	vfmul.vf	v10, v8, fa2
	vfsub.vv	v6, v6, v10
	vfmul.vv	v12, v6, v6
	vfmv.v.f	v14, fa1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, fa0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft2
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft5
	vfmul.vv	v14, v14, v12
	vfadd.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft3
	vfcvt.rtz.x.f.v	v16, v8
	vadd.vx	v16, v16, t3
	vsll.vi	v16, v16, 23
	vfmul.vv	v4, v14, v16
	#NO_APP
	#APP
	vfredosum.vs	v31, v4, v31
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
	vfsub.vf	v12, v10, ft3
	vmerge.vvm	v8, v10, v12, v0
	vfmul.vf	v10, v8, ft4
	vfsub.vv	v6, v6, v10
	vfmul.vf	v10, v8, fa2
	vfsub.vv	v6, v6, v10
	vfmul.vv	v12, v6, v6
	vfmv.v.f	v14, fa1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, fa0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft2
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft5
	vfmul.vv	v14, v14, v12
	vfadd.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft3
	vfcvt.rtz.x.f.v	v16, v8
	vadd.vx	v16, v16, t3
	vsll.vi	v16, v16, 23
	vfmul.vv	v4, v14, v16
	#NO_APP
	#APP
	vfredosum.vs	v31, v4, v31
	#NO_APP
	#APP
	vsetivli	zero, 4, e32, m2, ta, ma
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
	vfsub.vf	v12, v10, ft3
	vmerge.vvm	v8, v10, v12, v0
	vfmul.vf	v10, v8, ft4
	vfsub.vv	v6, v6, v10
	vfmul.vf	v10, v8, fa2
	vfsub.vv	v6, v6, v10
	vfmul.vv	v12, v6, v6
	vfmv.v.f	v14, fa1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, fa0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft2
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft5
	vfmul.vv	v14, v14, v12
	vfadd.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft3
	vfcvt.rtz.x.f.v	v16, v8
	vadd.vx	v16, v16, t3
	vsll.vi	v16, v16, 23
	vfmul.vv	v4, v14, v16
	#NO_APP
	#APP
	vfredosum.vs	v31, v4, v31
	#NO_APP
	#APP
	vfmv.f.s	ft6, v31
	#NO_APP
	fsw	ft6, 0(a1)
	#APP
	vsetvli	zero, a7, e32, m2, ta, ma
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
	vfsub.vf	v12, v10, ft3
	vmerge.vvm	v8, v10, v12, v0
	vfmul.vf	v10, v8, ft4
	vfsub.vv	v6, v6, v10
	vfmul.vf	v10, v8, fa2
	vfsub.vv	v6, v6, v10
	vfmul.vv	v12, v6, v6
	vfmv.v.f	v14, fa1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, fa0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft2
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft5
	vfmul.vv	v14, v14, v12
	vfadd.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft3
	vfcvt.rtz.x.f.v	v16, v8
	vadd.vx	v16, v16, t3
	vsll.vi	v16, v16, 23
	vfmul.vv	v4, v14, v16
	#NO_APP
	flw	ft6, 0(a1)
	add	a2, t2, a4
	add	t4, t4, a2
	add	t6, t6, a2
	#APP
	vfmv.v.f	v2, ft6
	#NO_APP
	#APP
	vfdiv.vv	v6, v4, v2
	#NO_APP
	#APP
	vle32.v	v4, (a5)
	#NO_APP
	#APP
	vfmin.vf	v10, v4, fa5
	vfmax.vf	v10, v10, fa4
	vfmul.vf	v12, v10, fa3
	vfadd.vf	v12, v12, ft5
	vfcvt.rtz.x.f.v	v20, v12
	vfcvt.f.x.v	v14, v20
	vmflt.vv	v0, v12, v14
	vfsub.vf	v16, v14, ft3
	vmerge.vvm	v12, v14, v16, v0
	vfmul.vf	v14, v12, ft4
	vfsub.vv	v10, v10, v14
	vfmul.vf	v14, v12, fa2
	vfsub.vv	v10, v10, v14
	vfmul.vv	v16, v10, v10
	vfmv.v.f	v18, fa1
	vfmul.vv	v18, v18, v10
	vfadd.vf	v18, v18, fa0
	vfmul.vv	v18, v18, v10
	vfadd.vf	v18, v18, ft0
	vfmul.vv	v18, v18, v10
	vfadd.vf	v18, v18, ft1
	vfmul.vv	v18, v18, v10
	vfadd.vf	v18, v18, ft2
	vfmul.vv	v18, v18, v10
	vfadd.vf	v18, v18, ft5
	vfmul.vv	v18, v18, v16
	vfadd.vv	v18, v18, v10
	vfadd.vf	v18, v18, ft3
	vfcvt.rtz.x.f.v	v20, v12
	vadd.vx	v20, v20, t3
	vsll.vi	v20, v20, 23
	vfmul.vv	v8, v18, v20
	#NO_APP
	#APP
	vfdiv.vv	v4, v8, v2
	#NO_APP
	#APP
	vse32.v	v6, (t4)
	#NO_APP
	#APP
	vse32.v	v4, (t6)
	#NO_APP
	#APP
	vsetvli	zero, a7, e32, m2, ta, ma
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
	vfsub.vf	v12, v10, ft3
	vmerge.vvm	v8, v10, v12, v0
	vfmul.vf	v10, v8, ft4
	vfsub.vv	v6, v6, v10
	vfmul.vf	v10, v8, fa2
	vfsub.vv	v6, v6, v10
	vfmul.vv	v12, v6, v6
	vfmv.v.f	v14, fa1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, fa0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft2
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft5
	vfmul.vv	v14, v14, v12
	vfadd.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft3
	vfcvt.rtz.x.f.v	v16, v8
	vadd.vx	v16, v16, t3
	vsll.vi	v16, v16, 23
	vfmul.vv	v4, v14, v16
	#NO_APP
	flw	ft6, 0(a1)
	add	s0, s0, a2
	#APP
	vfmv.v.f	v2, ft6
	#NO_APP
	#APP
	vfdiv.vv	v6, v4, v2
	#NO_APP
	#APP
	vse32.v	v6, (s0)
	#NO_APP
	#APP
	vsetivli	zero, 4, e32, m2, ta, ma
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
	vfsub.vf	v12, v10, ft3
	vmerge.vvm	v8, v10, v12, v0
	vfmul.vf	v10, v8, ft4
	vfsub.vv	v6, v6, v10
	vfmul.vf	v10, v8, fa2
	vfsub.vv	v6, v6, v10
	vfmul.vv	v12, v6, v6
	vfmv.v.f	v14, fa1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, fa0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft0
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft1
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft2
	vfmul.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft5
	vfmul.vv	v14, v14, v12
	vfadd.vv	v14, v14, v6
	vfadd.vf	v14, v14, ft3
	vfcvt.rtz.x.f.v	v16, v8
	vadd.vx	v16, v16, t3
	vsll.vi	v16, v16, 23
	vfmul.vv	v4, v14, v16
	#NO_APP
	flw	ft6, 0(a1)
	#APP
	vfmv.v.f	v2, ft6
	#NO_APP
	#APP
	vfdiv.vv	v6, v4, v2
	#NO_APP
	add	a2, a2, t5
	#APP
	vse32.v	v6, (a2)
	#NO_APP
	addi	a4, a4, 400
	addi	a1, a1, 4
	bne	a4, a6, .LBB0_3
# %bb.4:
	ld	s0, 40(sp)                      # 8-byte Folded Reload
	ld	s1, 32(sp)                      # 8-byte Folded Reload
	ld	s2, 24(sp)                      # 8-byte Folded Reload
	ld	s3, 16(sp)                      # 8-byte Folded Reload
	ld	s4, 8(sp)                       # 8-byte Folded Reload
	ld	s5, 0(sp)                       # 8-byte Folded Reload
	addi	sp, sp, 48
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
