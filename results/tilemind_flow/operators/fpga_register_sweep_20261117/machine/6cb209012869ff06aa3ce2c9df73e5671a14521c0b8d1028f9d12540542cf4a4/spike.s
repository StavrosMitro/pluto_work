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
	li	a2, 0
.Lpcrel_hi0:
	auipc	a6, %pcrel_hi(total)
.Lpcrel_hi1:
	auipc	a3, %pcrel_hi(I)
.Lpcrel_hi2:
	auipc	a1, %pcrel_hi(.LCPI0_0)
.Lpcrel_hi3:
	auipc	a4, %pcrel_hi(.LCPI0_1)
.Lpcrel_hi4:
	auipc	a5, %pcrel_hi(.LCPI0_2)
	flw	fa5, %pcrel_lo(.Lpcrel_hi2)(a1)
	lui	a1, 260096
	flw	fa4, %pcrel_lo(.Lpcrel_hi3)(a4)
	lui	a4, 258840
	flw	fa3, %pcrel_lo(.Lpcrel_hi4)(a5)
.Lpcrel_hi5:
	auipc	a5, %pcrel_hi(.LCPI0_3)
	fmv.w.x	fa2, a1
.Lpcrel_hi6:
	auipc	a1, %pcrel_hi(.LCPI0_4)
	fmv.w.x	fa1, a4
.Lpcrel_hi7:
	auipc	a4, %pcrel_hi(.LCPI0_5)
	flw	fa0, %pcrel_lo(.Lpcrel_hi5)(a5)
.Lpcrel_hi8:
	auipc	a5, %pcrel_hi(.LCPI0_6)
	flw	ft0, %pcrel_lo(.Lpcrel_hi6)(a1)
.Lpcrel_hi9:
	auipc	a0, %pcrel_hi(.LCPI0_7)
	flw	ft1, %pcrel_lo(.Lpcrel_hi7)(a4)
.Lpcrel_hi10:
	auipc	a4, %pcrel_hi(.LCPI0_8)
	flw	ft2, %pcrel_lo(.Lpcrel_hi8)(a5)
	lui	a5, 258048
	addi	a1, a6, %pcrel_lo(.Lpcrel_hi0)
	addi	a6, a3, %pcrel_lo(.Lpcrel_hi1)
	flw	ft3, %pcrel_lo(.Lpcrel_hi9)(a0)
	flw	ft4, %pcrel_lo(.Lpcrel_hi10)(a4)
	fmv.w.x	ft5, a5
	li	a3, 127
.Lpcrel_hi11:
	auipc	a0, %pcrel_hi(Y)
	addi	a7, a0, %pcrel_lo(.Lpcrel_hi11)
	addi	t0, a1, 128
.LBB0_1:                                # =>This Inner Loop Header: Depth=1
	sw	zero, 0(a1)
	add	a0, a6, a2
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	addi	a5, a0, 64
	addi	a4, a0, 128
	addi	t4, a0, 192
	flw	ft6, 0(a1)
	addi	t3, a0, 256
	addi	t2, a0, 320
	addi	t1, a0, 384
	#APP
	vfmv.s.f	v31, ft6
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, fa2
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, fa1
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa0
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft4
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa2
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a3
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, fa2
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, fa1
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa0
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft4
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa2
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a3
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, fa2
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, fa1
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa0
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft4
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa2
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a3
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	#APP
	vle32.v	v1, (t4)
	#NO_APP
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, fa2
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, fa1
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa0
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft4
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa2
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a3
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	#APP
	vle32.v	v1, (t3)
	#NO_APP
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, fa2
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, fa1
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa0
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft4
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa2
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a3
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	#APP
	vle32.v	v1, (t2)
	#NO_APP
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, fa2
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, fa1
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa0
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft4
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa2
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a3
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (t1)
	#NO_APP
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, fa2
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, fa1
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa0
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft4
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa2
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a3
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	#APP
	vfmv.f.s	ft6, v31
	#NO_APP
	fsw	ft6, 0(a1)
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, fa2
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, fa1
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa0
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft4
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa2
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a3
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	flw	ft6, 0(a1)
	add	a0, a7, a2
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, fa2
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, fa1
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa0
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft4
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa2
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a3
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	flw	ft6, 0(a1)
	addi	a5, a0, 64
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a5)
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, fa2
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, fa1
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa0
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft4
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa2
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a3
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	flw	ft6, 0(a1)
	addi	a4, a0, 128
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a4)
	#NO_APP
	#APP
	vle32.v	v1, (t4)
	#NO_APP
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, fa2
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, fa1
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa0
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft4
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa2
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a3
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	flw	ft6, 0(a1)
	addi	a4, a0, 192
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a4)
	#NO_APP
	#APP
	vle32.v	v1, (t3)
	#NO_APP
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, fa2
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, fa1
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa0
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft4
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa2
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a3
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	flw	ft6, 0(a1)
	addi	a4, a0, 256
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a4)
	#NO_APP
	#APP
	vle32.v	v1, (t2)
	#NO_APP
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, fa2
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, fa1
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa0
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft4
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa2
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a3
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	flw	ft6, 0(a1)
	addi	a4, a0, 320
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a4)
	#NO_APP
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (t1)
	#NO_APP
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, fa2
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, fa1
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa0
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft4
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa2
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a3
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	flw	ft6, 0(a1)
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v3, v2, v1
	#NO_APP
	addi	a0, a0, 384
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	addi	a1, a1, 4
	addi	a2, a2, 400
	bne	a1, t0, .LBB0_1
# %bb.2:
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
