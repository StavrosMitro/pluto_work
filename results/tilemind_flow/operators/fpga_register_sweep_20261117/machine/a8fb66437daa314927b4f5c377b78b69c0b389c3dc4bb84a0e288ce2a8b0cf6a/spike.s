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
	addi	sp, sp, -144
	sd	ra, 136(sp)                     # 8-byte Folded Spill
	sd	s0, 128(sp)                     # 8-byte Folded Spill
	sd	s1, 120(sp)                     # 8-byte Folded Spill
	sd	s2, 112(sp)                     # 8-byte Folded Spill
	sd	s3, 104(sp)                     # 8-byte Folded Spill
	sd	s4, 96(sp)                      # 8-byte Folded Spill
	sd	s5, 88(sp)                      # 8-byte Folded Spill
	sd	s6, 80(sp)                      # 8-byte Folded Spill
	sd	s7, 72(sp)                      # 8-byte Folded Spill
	sd	s8, 64(sp)                      # 8-byte Folded Spill
	sd	s9, 56(sp)                      # 8-byte Folded Spill
	sd	s10, 48(sp)                     # 8-byte Folded Spill
	sd	s11, 40(sp)                     # 8-byte Folded Spill
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(total)
	addi	s2, a0, %pcrel_lo(.Lpcrel_hi0)
	li	a2, 92
	mv	a0, s2
	li	a1, 0
	call	memset
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	flw	fa5, 0(s2)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	flw	fa5, 4(s2)
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	flw	fa5, 8(s2)
	#APP
	vfmv.s.f	v29, fa5
	#NO_APP
	flw	fa5, 12(s2)
	#APP
	vfmv.s.f	v28, fa5
	#NO_APP
	flw	fa5, 16(s2)
	#APP
	vfmv.s.f	v27, fa5
	#NO_APP
	flw	fa5, 20(s2)
	#APP
	vfmv.s.f	v26, fa5
	#NO_APP
	flw	fa5, 24(s2)
	#APP
	vfmv.s.f	v25, fa5
	#NO_APP
	flw	fa5, 28(s2)
	#APP
	vfmv.s.f	v24, fa5
	#NO_APP
	flw	fa5, 32(s2)
	#APP
	vfmv.s.f	v23, fa5
	#NO_APP
	flw	fa5, 36(s2)
	#APP
	vfmv.s.f	v22, fa5
	#NO_APP
	flw	fa5, 40(s2)
	#APP
	vfmv.s.f	v21, fa5
	#NO_APP
	flw	fa5, 44(s2)
	#APP
	vfmv.s.f	v20, fa5
	#NO_APP
	flw	fa5, 48(s2)
	#APP
	vfmv.s.f	v19, fa5
	#NO_APP
	flw	fa5, 52(s2)
.Lpcrel_hi1:
	auipc	t1, %pcrel_hi(I)
	li	a0, 12
	#APP
	vfmv.s.f	v18, fa5
	#NO_APP
	flw	fa5, 56(s2)
.Lpcrel_hi2:
	auipc	a3, %pcrel_hi(.LCPI0_0)
.Lpcrel_hi3:
	auipc	t2, %pcrel_hi(.LCPI0_1)
.Lpcrel_hi4:
	auipc	t3, %pcrel_hi(.LCPI0_2)
	#APP
	vfmv.s.f	v17, fa5
	#NO_APP
	flw	fa5, 60(s2)
	lui	t0, 260096
	lui	a7, 258840
.Lpcrel_hi5:
	auipc	t4, %pcrel_hi(.LCPI0_3)
	#APP
	vfmv.s.f	v16, fa5
	#NO_APP
	flw	fa5, 64(s2)
.Lpcrel_hi6:
	auipc	s3, %pcrel_hi(.LCPI0_4)
.Lpcrel_hi7:
	auipc	t5, %pcrel_hi(.LCPI0_5)
.Lpcrel_hi8:
	auipc	a4, %pcrel_hi(.LCPI0_6)
	#APP
	vfmv.s.f	v15, fa5
	#NO_APP
	flw	fa5, 68(s2)
.Lpcrel_hi9:
	auipc	a5, %pcrel_hi(.LCPI0_7)
.Lpcrel_hi10:
	auipc	s0, %pcrel_hi(.LCPI0_8)
	lui	a6, 258048
	#APP
	vfmv.s.f	v14, fa5
	#NO_APP
	flw	fa5, 72(s2)
	li	a2, 127
	lui	a1, 1
	li	t6, 25
	#APP
	vfmv.s.f	v13, fa5
	#NO_APP
	flw	fa4, 76(s2)
	flw	fa5, %pcrel_lo(.Lpcrel_hi2)(a3)
	lui	s1, 2
	addi	a3, t1, %pcrel_lo(.Lpcrel_hi1)
	#APP
	vfmv.s.f	v12, fa4
	#NO_APP
	flw	fa2, 80(s2)
	flw	fa4, %pcrel_lo(.Lpcrel_hi3)(t2)
	flw	fa3, %pcrel_lo(.Lpcrel_hi4)(t3)
	fmv.w.x	ft3, t0
	#APP
	vfmv.s.f	v11, fa2
	#NO_APP
	flw	fa0, 84(s2)
	fmv.w.x	ft4, a7
	flw	fa2, %pcrel_lo(.Lpcrel_hi5)(t4)
	flw	fa1, %pcrel_lo(.Lpcrel_hi6)(s3)
	#APP
	vfmv.s.f	v10, fa0
	#NO_APP
	flw	ft2, 88(s2)
	flw	fa0, %pcrel_lo(.Lpcrel_hi7)(t5)
	flw	ft0, %pcrel_lo(.Lpcrel_hi8)(a4)
	flw	ft1, %pcrel_lo(.Lpcrel_hi9)(a5)
	#APP
	vfmv.s.f	v9, ft2
	#NO_APP
	flw	ft2, %pcrel_lo(.Lpcrel_hi10)(s0)
	addiw	a7, a1, 1504
	addiw	t0, a1, 304
	addiw	t1, a1, 704
	addiw	t2, a1, 1104
	addiw	t3, a1, 1904
	slli	t4, t6, 8
	addiw	t5, s1, -1392
	addiw	t6, s1, -992
	addiw	s4, s1, -592
	addiw	s5, s1, -192
	addiw	a5, s1, 208
	addiw	s1, s1, 608
	li	s3, 100
.LBB0_1:                                # =>This Inner Loop Header: Depth=1
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	fmv.w.x	ft5, a6
	addi	s0, a3, 400
	addi	a1, a3, 800
	addi	a4, a3, 1200
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a3, 1600
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v30, v2, v30
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a3, 2000
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v29, v2, v29
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addi	a4, a3, 2047
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v28, v2, v28
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	add	s0, a3, a7
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v27, v2, v27
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a4, 353
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v26, v2, v26
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a4, 753
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v25, v2, v25
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a4, 1153
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v24, v2, v24
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a4, 1553
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v23, v2, v23
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, a3, t0
	addi	a4, a4, 1953
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v22, v2, v22
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	add	a4, a3, t1
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v21, v2, v21
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, a3, t2
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v20, v2, v20
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	add	a4, a3, t3
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v19, v2, v19
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, a3, t4
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v18, v2, v18
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	add	s0, a3, t5
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v17, v2, v17
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	add	a4, a3, t6
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v16, v2, v16
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, a3, s4
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v15, v2, v15
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	add	s0, a3, s5
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v14, v2, v14
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	add	a4, a3, a5
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v13, v2, v13
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v12, v2, v12
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v11, v2, v11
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
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v10, v2, v10
	#NO_APP
	add	a1, a3, s1
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v9, v2, v9
	#NO_APP
	addi	a0, a0, 16
	addi	a3, a3, 64
	bltu	a0, s3, .LBB0_1
# %bb.2:
	li	s3, 0
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
.Lpcrel_hi11:
	auipc	a0, %pcrel_hi(I)
	lui	a1, 260096
	lui	a3, 258840
	lui	a4, 258048
	li	t5, 127
	lui	ra, 1
	lui	t6, 2
	addi	t3, a0, %pcrel_lo(.Lpcrel_hi11)
	fmv.w.x	ft3, a1
	fmv.w.x	ft4, a3
	fmv.w.x	ft5, a4
	addiw	a0, ra, 288
	addi	a3, t3, 384
	addi	s1, t3, 784
	addi	a5, t3, 1184
	addi	a4, t3, 1584
	addi	a2, t3, 1984
	addi	a1, t3, 2047
	sd	a3, 0(sp)                       # 8-byte Folded Spill
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a3, a1, 337
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, t5
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	sd	s1, 8(sp)                       # 8-byte Folded Spill
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, t5
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v30, v2, v30
	#NO_APP
	sd	a5, 16(sp)                      # 8-byte Folded Spill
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
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, t5
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v29, v2, v29
	#NO_APP
	sd	a4, 24(sp)                      # 8-byte Folded Spill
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
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, t5
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v28, v2, v28
	#NO_APP
	sd	a2, 32(sp)                      # 8-byte Folded Spill
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, t5
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v27, v2, v27
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a3, a1, 737
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, t5
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v26, v2, v26
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a3, a1, 1137
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, t5
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v25, v2, v25
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a3, a1, 1537
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, t5
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v24, v2, v24
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addiw	a3, ra, 688
	addi	a1, a1, 1937
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, t5
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v23, v2, v23
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, ra, 1088
	add	a0, a0, t3
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, t5
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v22, v2, v22
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, ra, 1488
	add	a3, a3, t3
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, t5
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v21, v2, v21
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addiw	a3, ra, 1888
	add	a1, a1, t3
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, t5
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v20, v2, v20
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, t6, -1808
	add	a0, a0, t3
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, t5
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v19, v2, v19
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, t6, -1408
	add	a3, a3, t3
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, t5
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v18, v2, v18
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addiw	a3, t6, -1008
	add	a1, a1, t3
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, t5
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v17, v2, v17
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, t6, -608
	add	a0, a0, t3
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, t5
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v16, v2, v16
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, t6, -208
	add	a3, a3, t3
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, t5
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v15, v2, v15
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addiw	a3, t6, 192
	add	a1, a1, t3
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, t5
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v14, v2, v14
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, t6, 592
	add	a0, a0, t3
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, t5
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v13, v2, v13
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, t6, 992
	add	a3, a3, t3
	add	a1, a1, t3
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, t5
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v12, v2, v12
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, t5
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v11, v2, v11
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, t5
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v10, v2, v10
	#NO_APP
	add	a0, a0, t3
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
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, t5
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v9, v2, v9
	#NO_APP
	#APP
	vfmv.f.s	ft6, v31
	#NO_APP
	fsw	ft6, 0(s2)
	#APP
	vfmv.f.s	ft6, v30
	#NO_APP
	fsw	ft6, 4(s2)
	#APP
	vfmv.f.s	ft6, v29
	#NO_APP
	fsw	ft6, 8(s2)
	#APP
	vfmv.f.s	ft6, v28
	#NO_APP
	fsw	ft6, 12(s2)
	#APP
	vfmv.f.s	ft6, v27
	#NO_APP
	fsw	ft6, 16(s2)
	#APP
	vfmv.f.s	ft6, v26
	#NO_APP
	fsw	ft6, 20(s2)
	#APP
	vfmv.f.s	ft6, v25
	#NO_APP
	fsw	ft6, 24(s2)
	#APP
	vfmv.f.s	ft6, v24
	#NO_APP
	fsw	ft6, 28(s2)
	#APP
	vfmv.f.s	ft6, v23
	#NO_APP
	fsw	ft6, 32(s2)
	#APP
	vfmv.f.s	ft6, v22
	#NO_APP
	fsw	ft6, 36(s2)
	#APP
	vfmv.f.s	ft6, v21
	#NO_APP
	fsw	ft6, 40(s2)
	#APP
	vfmv.f.s	ft6, v20
	#NO_APP
	fsw	ft6, 44(s2)
	#APP
	vfmv.f.s	ft6, v19
	#NO_APP
	fsw	ft6, 48(s2)
	#APP
	vfmv.f.s	ft6, v18
	#NO_APP
	fsw	ft6, 52(s2)
	#APP
	vfmv.f.s	ft6, v17
	#NO_APP
	fsw	ft6, 56(s2)
	#APP
	vfmv.f.s	ft6, v16
	#NO_APP
	fsw	ft6, 60(s2)
	#APP
	vfmv.f.s	ft6, v15
	#NO_APP
	fsw	ft6, 64(s2)
	#APP
	vfmv.f.s	ft6, v14
	#NO_APP
	fsw	ft6, 68(s2)
	#APP
	vfmv.f.s	ft6, v13
	#NO_APP
	fsw	ft6, 72(s2)
	#APP
	vfmv.f.s	ft6, v12
	#NO_APP
	fsw	ft6, 76(s2)
	#APP
	vfmv.f.s	ft6, v11
	#NO_APP
	fsw	ft6, 80(s2)
	#APP
	vfmv.f.s	ft6, v10
	#NO_APP
	fsw	ft6, 84(s2)
	#APP
	vfmv.f.s	ft6, v9
	#NO_APP
	fsw	ft6, 88(s2)
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a0, 12
	li	t4, 25
.LBB0_3:                                # =>This Inner Loop Header: Depth=1
	add	a3, t3, s3
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, t5
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	flw	ft6, 0(s2)
	addi	a1, a3, 400
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v3, v2, v1
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfmin.vf	v4, v1, fa5
	vfmax.vf	v4, v4, fa4
	vfmul.vf	v5, v4, fa3
	vfadd.vf	v5, v5, ft5
	vfcvt.rtz.x.f.v	v9, v5
	vfcvt.f.x.v	v6, v9
	vmflt.vv	v0, v5, v6
	vfsub.vf	v7, v6, ft3
	vmerge.vvm	v5, v6, v7, v0
	vfmul.vf	v6, v5, ft4
	vfsub.vv	v4, v4, v6
	vfmul.vf	v6, v5, fa2
	vfsub.vv	v4, v4, v6
	vfmul.vv	v7, v4, v4
	vfmv.v.f	v8, fa1
	vfmul.vv	v8, v8, v4
	vfadd.vf	v8, v8, fa0
	vfmul.vv	v8, v8, v4
	vfadd.vf	v8, v8, ft0
	vfmul.vv	v8, v8, v4
	vfadd.vf	v8, v8, ft1
	vfmul.vv	v8, v8, v4
	vfadd.vf	v8, v8, ft2
	vfmul.vv	v8, v8, v4
	vfadd.vf	v8, v8, ft5
	vfmul.vv	v8, v8, v7
	vfadd.vv	v8, v8, v4
	vfadd.vf	v8, v8, ft3
	vfcvt.rtz.x.f.v	v9, v5
	vadd.vx	v9, v9, t5
	vsll.vi	v9, v9, 23
	vfmul.vv	v2, v8, v9
	#NO_APP
	flw	ft6, 4(s2)
	addi	a1, a3, 800
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v4, v2, v1
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfmin.vf	v5, v1, fa5
	vfmax.vf	v5, v5, fa4
	vfmul.vf	v6, v5, fa3
	vfadd.vf	v6, v6, ft5
	vfcvt.rtz.x.f.v	v10, v6
	vfcvt.f.x.v	v7, v10
	vmflt.vv	v0, v6, v7
	vfsub.vf	v8, v7, ft3
	vmerge.vvm	v6, v7, v8, v0
	vfmul.vf	v7, v6, ft4
	vfsub.vv	v5, v5, v7
	vfmul.vf	v7, v6, fa2
	vfsub.vv	v5, v5, v7
	vfmul.vv	v8, v5, v5
	vfmv.v.f	v9, fa1
	vfmul.vv	v9, v9, v5
	vfadd.vf	v9, v9, fa0
	vfmul.vv	v9, v9, v5
	vfadd.vf	v9, v9, ft0
	vfmul.vv	v9, v9, v5
	vfadd.vf	v9, v9, ft1
	vfmul.vv	v9, v9, v5
	vfadd.vf	v9, v9, ft2
	vfmul.vv	v9, v9, v5
	vfadd.vf	v9, v9, ft5
	vfmul.vv	v9, v9, v8
	vfadd.vv	v9, v9, v5
	vfadd.vf	v9, v9, ft3
	vfcvt.rtz.x.f.v	v10, v6
	vadd.vx	v10, v10, t5
	vsll.vi	v10, v10, 23
	vfmul.vv	v2, v9, v10
	#NO_APP
	flw	ft6, 8(s2)
	addi	a1, a3, 1200
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v5, v2, v1
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfmin.vf	v6, v1, fa5
	vfmax.vf	v6, v6, fa4
	vfmul.vf	v7, v6, fa3
	vfadd.vf	v7, v7, ft5
	vfcvt.rtz.x.f.v	v11, v7
	vfcvt.f.x.v	v8, v11
	vmflt.vv	v0, v7, v8
	vfsub.vf	v9, v8, ft3
	vmerge.vvm	v7, v8, v9, v0
	vfmul.vf	v8, v7, ft4
	vfsub.vv	v6, v6, v8
	vfmul.vf	v8, v7, fa2
	vfsub.vv	v6, v6, v8
	vfmul.vv	v9, v6, v6
	vfmv.v.f	v10, fa1
	vfmul.vv	v10, v10, v6
	vfadd.vf	v10, v10, fa0
	vfmul.vv	v10, v10, v6
	vfadd.vf	v10, v10, ft0
	vfmul.vv	v10, v10, v6
	vfadd.vf	v10, v10, ft1
	vfmul.vv	v10, v10, v6
	vfadd.vf	v10, v10, ft2
	vfmul.vv	v10, v10, v6
	vfadd.vf	v10, v10, ft5
	vfmul.vv	v10, v10, v9
	vfadd.vv	v10, v10, v6
	vfadd.vf	v10, v10, ft3
	vfcvt.rtz.x.f.v	v11, v7
	vadd.vx	v11, v11, t5
	vsll.vi	v11, v11, 23
	vfmul.vv	v2, v10, v11
	#NO_APP
	flw	ft6, 12(s2)
	addi	a1, a3, 1600
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v6, v2, v1
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfmin.vf	v7, v1, fa5
	vfmax.vf	v7, v7, fa4
	vfmul.vf	v8, v7, fa3
	vfadd.vf	v8, v8, ft5
	vfcvt.rtz.x.f.v	v12, v8
	vfcvt.f.x.v	v9, v12
	vmflt.vv	v0, v8, v9
	vfsub.vf	v10, v9, ft3
	vmerge.vvm	v8, v9, v10, v0
	vfmul.vf	v9, v8, ft4
	vfsub.vv	v7, v7, v9
	vfmul.vf	v9, v8, fa2
	vfsub.vv	v7, v7, v9
	vfmul.vv	v10, v7, v7
	vfmv.v.f	v11, fa1
	vfmul.vv	v11, v11, v7
	vfadd.vf	v11, v11, fa0
	vfmul.vv	v11, v11, v7
	vfadd.vf	v11, v11, ft0
	vfmul.vv	v11, v11, v7
	vfadd.vf	v11, v11, ft1
	vfmul.vv	v11, v11, v7
	vfadd.vf	v11, v11, ft2
	vfmul.vv	v11, v11, v7
	vfadd.vf	v11, v11, ft5
	vfmul.vv	v11, v11, v10
	vfadd.vv	v11, v11, v7
	vfadd.vf	v11, v11, ft3
	vfcvt.rtz.x.f.v	v12, v8
	vadd.vx	v12, v12, t5
	vsll.vi	v12, v12, 23
	vfmul.vv	v2, v11, v12
	#NO_APP
	flw	ft6, 16(s2)
	addi	a1, a3, 2000
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v7, v2, v1
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfmin.vf	v8, v1, fa5
	vfmax.vf	v8, v8, fa4
	vfmul.vf	v9, v8, fa3
	vfadd.vf	v9, v9, ft5
	vfcvt.rtz.x.f.v	v13, v9
	vfcvt.f.x.v	v10, v13
	vmflt.vv	v0, v9, v10
	vfsub.vf	v11, v10, ft3
	vmerge.vvm	v9, v10, v11, v0
	vfmul.vf	v10, v9, ft4
	vfsub.vv	v8, v8, v10
	vfmul.vf	v10, v9, fa2
	vfsub.vv	v8, v8, v10
	vfmul.vv	v11, v8, v8
	vfmv.v.f	v12, fa1
	vfmul.vv	v12, v12, v8
	vfadd.vf	v12, v12, fa0
	vfmul.vv	v12, v12, v8
	vfadd.vf	v12, v12, ft0
	vfmul.vv	v12, v12, v8
	vfadd.vf	v12, v12, ft1
	vfmul.vv	v12, v12, v8
	vfadd.vf	v12, v12, ft2
	vfmul.vv	v12, v12, v8
	vfadd.vf	v12, v12, ft5
	vfmul.vv	v12, v12, v11
	vfadd.vv	v12, v12, v8
	vfadd.vf	v12, v12, ft3
	vfcvt.rtz.x.f.v	v13, v9
	vadd.vx	v13, v13, t5
	vsll.vi	v13, v13, 23
	vfmul.vv	v2, v12, v13
	#NO_APP
	flw	ft6, 20(s2)
	addiw	s4, ra, -1696
	add	a1, a3, s4
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v8, v2, v1
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfmin.vf	v9, v1, fa5
	vfmax.vf	v9, v9, fa4
	vfmul.vf	v10, v9, fa3
	vfadd.vf	v10, v10, ft5
	vfcvt.rtz.x.f.v	v14, v10
	vfcvt.f.x.v	v11, v14
	vmflt.vv	v0, v10, v11
	vfsub.vf	v12, v11, ft3
	vmerge.vvm	v10, v11, v12, v0
	vfmul.vf	v11, v10, ft4
	vfsub.vv	v9, v9, v11
	vfmul.vf	v11, v10, fa2
	vfsub.vv	v9, v9, v11
	vfmul.vv	v12, v9, v9
	vfmv.v.f	v13, fa1
	vfmul.vv	v13, v13, v9
	vfadd.vf	v13, v13, fa0
	vfmul.vv	v13, v13, v9
	vfadd.vf	v13, v13, ft0
	vfmul.vv	v13, v13, v9
	vfadd.vf	v13, v13, ft1
	vfmul.vv	v13, v13, v9
	vfadd.vf	v13, v13, ft2
	vfmul.vv	v13, v13, v9
	vfadd.vf	v13, v13, ft5
	vfmul.vv	v13, v13, v12
	vfadd.vv	v13, v13, v9
	vfadd.vf	v13, v13, ft3
	vfcvt.rtz.x.f.v	v14, v10
	vadd.vx	v14, v14, t5
	vsll.vi	v14, v14, 23
	vfmul.vv	v2, v13, v14
	#NO_APP
	flw	ft6, 24(s2)
	addiw	s5, ra, -1296
	add	a1, a3, s5
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v9, v2, v1
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfmin.vf	v10, v1, fa5
	vfmax.vf	v10, v10, fa4
	vfmul.vf	v11, v10, fa3
	vfadd.vf	v11, v11, ft5
	vfcvt.rtz.x.f.v	v15, v11
	vfcvt.f.x.v	v12, v15
	vmflt.vv	v0, v11, v12
	vfsub.vf	v13, v12, ft3
	vmerge.vvm	v11, v12, v13, v0
	vfmul.vf	v12, v11, ft4
	vfsub.vv	v10, v10, v12
	vfmul.vf	v12, v11, fa2
	vfsub.vv	v10, v10, v12
	vfmul.vv	v13, v10, v10
	vfmv.v.f	v14, fa1
	vfmul.vv	v14, v14, v10
	vfadd.vf	v14, v14, fa0
	vfmul.vv	v14, v14, v10
	vfadd.vf	v14, v14, ft0
	vfmul.vv	v14, v14, v10
	vfadd.vf	v14, v14, ft1
	vfmul.vv	v14, v14, v10
	vfadd.vf	v14, v14, ft2
	vfmul.vv	v14, v14, v10
	vfadd.vf	v14, v14, ft5
	vfmul.vv	v14, v14, v13
	vfadd.vv	v14, v14, v10
	vfadd.vf	v14, v14, ft3
	vfcvt.rtz.x.f.v	v15, v11
	vadd.vx	v15, v15, t5
	vsll.vi	v15, v15, 23
	vfmul.vv	v2, v14, v15
	#NO_APP
	flw	ft6, 28(s2)
	slli	s6, t4, 7
	add	a1, a3, s6
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v10, v2, v1
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfmin.vf	v11, v1, fa5
	vfmax.vf	v11, v11, fa4
	vfmul.vf	v12, v11, fa3
	vfadd.vf	v12, v12, ft5
	vfcvt.rtz.x.f.v	v16, v12
	vfcvt.f.x.v	v13, v16
	vmflt.vv	v0, v12, v13
	vfsub.vf	v14, v13, ft3
	vmerge.vvm	v12, v13, v14, v0
	vfmul.vf	v13, v12, ft4
	vfsub.vv	v11, v11, v13
	vfmul.vf	v13, v12, fa2
	vfsub.vv	v11, v11, v13
	vfmul.vv	v14, v11, v11
	vfmv.v.f	v15, fa1
	vfmul.vv	v15, v15, v11
	vfadd.vf	v15, v15, fa0
	vfmul.vv	v15, v15, v11
	vfadd.vf	v15, v15, ft0
	vfmul.vv	v15, v15, v11
	vfadd.vf	v15, v15, ft1
	vfmul.vv	v15, v15, v11
	vfadd.vf	v15, v15, ft2
	vfmul.vv	v15, v15, v11
	vfadd.vf	v15, v15, ft5
	vfmul.vv	v15, v15, v14
	vfadd.vv	v15, v15, v11
	vfadd.vf	v15, v15, ft3
	vfcvt.rtz.x.f.v	v16, v12
	vadd.vx	v16, v16, t5
	vsll.vi	v16, v16, 23
	vfmul.vv	v2, v15, v16
	#NO_APP
	flw	ft6, 32(s2)
	addiw	s7, ra, -496
	add	a1, a3, s7
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v11, v2, v1
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfmin.vf	v12, v1, fa5
	vfmax.vf	v12, v12, fa4
	vfmul.vf	v13, v12, fa3
	vfadd.vf	v13, v13, ft5
	vfcvt.rtz.x.f.v	v17, v13
	vfcvt.f.x.v	v14, v17
	vmflt.vv	v0, v13, v14
	vfsub.vf	v15, v14, ft3
	vmerge.vvm	v13, v14, v15, v0
	vfmul.vf	v14, v13, ft4
	vfsub.vv	v12, v12, v14
	vfmul.vf	v14, v13, fa2
	vfsub.vv	v12, v12, v14
	vfmul.vv	v15, v12, v12
	vfmv.v.f	v16, fa1
	vfmul.vv	v16, v16, v12
	vfadd.vf	v16, v16, fa0
	vfmul.vv	v16, v16, v12
	vfadd.vf	v16, v16, ft0
	vfmul.vv	v16, v16, v12
	vfadd.vf	v16, v16, ft1
	vfmul.vv	v16, v16, v12
	vfadd.vf	v16, v16, ft2
	vfmul.vv	v16, v16, v12
	vfadd.vf	v16, v16, ft5
	vfmul.vv	v16, v16, v15
	vfadd.vv	v16, v16, v12
	vfadd.vf	v16, v16, ft3
	vfcvt.rtz.x.f.v	v17, v13
	vadd.vx	v17, v17, t5
	vsll.vi	v17, v17, 23
	vfmul.vv	v2, v16, v17
	#NO_APP
	flw	ft6, 36(s2)
	addiw	s8, ra, -96
	add	a1, a3, s8
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v12, v2, v1
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfmin.vf	v13, v1, fa5
	vfmax.vf	v13, v13, fa4
	vfmul.vf	v14, v13, fa3
	vfadd.vf	v14, v14, ft5
	vfcvt.rtz.x.f.v	v18, v14
	vfcvt.f.x.v	v15, v18
	vmflt.vv	v0, v14, v15
	vfsub.vf	v16, v15, ft3
	vmerge.vvm	v14, v15, v16, v0
	vfmul.vf	v15, v14, ft4
	vfsub.vv	v13, v13, v15
	vfmul.vf	v15, v14, fa2
	vfsub.vv	v13, v13, v15
	vfmul.vv	v16, v13, v13
	vfmv.v.f	v17, fa1
	vfmul.vv	v17, v17, v13
	vfadd.vf	v17, v17, fa0
	vfmul.vv	v17, v17, v13
	vfadd.vf	v17, v17, ft0
	vfmul.vv	v17, v17, v13
	vfadd.vf	v17, v17, ft1
	vfmul.vv	v17, v17, v13
	vfadd.vf	v17, v17, ft2
	vfmul.vv	v17, v17, v13
	vfadd.vf	v17, v17, ft5
	vfmul.vv	v17, v17, v16
	vfadd.vv	v17, v17, v13
	vfadd.vf	v17, v17, ft3
	vfcvt.rtz.x.f.v	v18, v14
	vadd.vx	v18, v18, t5
	vsll.vi	v18, v18, 23
	vfmul.vv	v2, v17, v18
	#NO_APP
	flw	ft6, 40(s2)
	addiw	s9, ra, 304
	add	a1, a3, s9
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v13, v2, v1
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfmin.vf	v14, v1, fa5
	vfmax.vf	v14, v14, fa4
	vfmul.vf	v15, v14, fa3
	vfadd.vf	v15, v15, ft5
	vfcvt.rtz.x.f.v	v19, v15
	vfcvt.f.x.v	v16, v19
	vmflt.vv	v0, v15, v16
	vfsub.vf	v17, v16, ft3
	vmerge.vvm	v15, v16, v17, v0
	vfmul.vf	v16, v15, ft4
	vfsub.vv	v14, v14, v16
	vfmul.vf	v16, v15, fa2
	vfsub.vv	v14, v14, v16
	vfmul.vv	v17, v14, v14
	vfmv.v.f	v18, fa1
	vfmul.vv	v18, v18, v14
	vfadd.vf	v18, v18, fa0
	vfmul.vv	v18, v18, v14
	vfadd.vf	v18, v18, ft0
	vfmul.vv	v18, v18, v14
	vfadd.vf	v18, v18, ft1
	vfmul.vv	v18, v18, v14
	vfadd.vf	v18, v18, ft2
	vfmul.vv	v18, v18, v14
	vfadd.vf	v18, v18, ft5
	vfmul.vv	v18, v18, v17
	vfadd.vv	v18, v18, v14
	vfadd.vf	v18, v18, ft3
	vfcvt.rtz.x.f.v	v19, v15
	vadd.vx	v19, v19, t5
	vsll.vi	v19, v19, 23
	vfmul.vv	v2, v18, v19
	#NO_APP
	flw	ft6, 44(s2)
	addiw	s10, ra, 704
	add	a1, a3, s10
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v14, v2, v1
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfmin.vf	v15, v1, fa5
	vfmax.vf	v15, v15, fa4
	vfmul.vf	v16, v15, fa3
	vfadd.vf	v16, v16, ft5
	vfcvt.rtz.x.f.v	v20, v16
	vfcvt.f.x.v	v17, v20
	vmflt.vv	v0, v16, v17
	vfsub.vf	v18, v17, ft3
	vmerge.vvm	v16, v17, v18, v0
	vfmul.vf	v17, v16, ft4
	vfsub.vv	v15, v15, v17
	vfmul.vf	v17, v16, fa2
	vfsub.vv	v15, v15, v17
	vfmul.vv	v18, v15, v15
	vfmv.v.f	v19, fa1
	vfmul.vv	v19, v19, v15
	vfadd.vf	v19, v19, fa0
	vfmul.vv	v19, v19, v15
	vfadd.vf	v19, v19, ft0
	vfmul.vv	v19, v19, v15
	vfadd.vf	v19, v19, ft1
	vfmul.vv	v19, v19, v15
	vfadd.vf	v19, v19, ft2
	vfmul.vv	v19, v19, v15
	vfadd.vf	v19, v19, ft5
	vfmul.vv	v19, v19, v18
	vfadd.vv	v19, v19, v15
	vfadd.vf	v19, v19, ft3
	vfcvt.rtz.x.f.v	v20, v16
	vadd.vx	v20, v20, t5
	vsll.vi	v20, v20, 23
	vfmul.vv	v2, v19, v20
	#NO_APP
	flw	ft6, 48(s2)
	addiw	s11, ra, 1104
	add	a1, a3, s11
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v15, v2, v1
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfmin.vf	v16, v1, fa5
	vfmax.vf	v16, v16, fa4
	vfmul.vf	v17, v16, fa3
	vfadd.vf	v17, v17, ft5
	vfcvt.rtz.x.f.v	v21, v17
	vfcvt.f.x.v	v18, v21
	vmflt.vv	v0, v17, v18
	vfsub.vf	v19, v18, ft3
	vmerge.vvm	v17, v18, v19, v0
	vfmul.vf	v18, v17, ft4
	vfsub.vv	v16, v16, v18
	vfmul.vf	v18, v17, fa2
	vfsub.vv	v16, v16, v18
	vfmul.vv	v19, v16, v16
	vfmv.v.f	v20, fa1
	vfmul.vv	v20, v20, v16
	vfadd.vf	v20, v20, fa0
	vfmul.vv	v20, v20, v16
	vfadd.vf	v20, v20, ft0
	vfmul.vv	v20, v20, v16
	vfadd.vf	v20, v20, ft1
	vfmul.vv	v20, v20, v16
	vfadd.vf	v20, v20, ft2
	vfmul.vv	v20, v20, v16
	vfadd.vf	v20, v20, ft5
	vfmul.vv	v20, v20, v19
	vfadd.vv	v20, v20, v16
	vfadd.vf	v20, v20, ft3
	vfcvt.rtz.x.f.v	v21, v17
	vadd.vx	v21, v21, t5
	vsll.vi	v21, v21, 23
	vfmul.vv	v2, v20, v21
	#NO_APP
	flw	ft6, 52(s2)
	addiw	s1, ra, 1504
	add	a1, a3, s1
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v16, v2, v1
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfmin.vf	v17, v1, fa5
	vfmax.vf	v17, v17, fa4
	vfmul.vf	v18, v17, fa3
	vfadd.vf	v18, v18, ft5
	vfcvt.rtz.x.f.v	v22, v18
	vfcvt.f.x.v	v19, v22
	vmflt.vv	v0, v18, v19
	vfsub.vf	v20, v19, ft3
	vmerge.vvm	v18, v19, v20, v0
	vfmul.vf	v19, v18, ft4
	vfsub.vv	v17, v17, v19
	vfmul.vf	v19, v18, fa2
	vfsub.vv	v17, v17, v19
	vfmul.vv	v20, v17, v17
	vfmv.v.f	v21, fa1
	vfmul.vv	v21, v21, v17
	vfadd.vf	v21, v21, fa0
	vfmul.vv	v21, v21, v17
	vfadd.vf	v21, v21, ft0
	vfmul.vv	v21, v21, v17
	vfadd.vf	v21, v21, ft1
	vfmul.vv	v21, v21, v17
	vfadd.vf	v21, v21, ft2
	vfmul.vv	v21, v21, v17
	vfadd.vf	v21, v21, ft5
	vfmul.vv	v21, v21, v20
	vfadd.vv	v21, v21, v17
	vfadd.vf	v21, v21, ft3
	vfcvt.rtz.x.f.v	v22, v18
	vadd.vx	v22, v22, t5
	vsll.vi	v22, v22, 23
	vfmul.vv	v2, v21, v22
	#NO_APP
	flw	ft6, 56(s2)
	addiw	a4, ra, 1904
	add	a1, a3, a4
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v17, v2, v1
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfmin.vf	v18, v1, fa5
	vfmax.vf	v18, v18, fa4
	vfmul.vf	v19, v18, fa3
	vfadd.vf	v19, v19, ft5
	vfcvt.rtz.x.f.v	v23, v19
	vfcvt.f.x.v	v20, v23
	vmflt.vv	v0, v19, v20
	vfsub.vf	v21, v20, ft3
	vmerge.vvm	v19, v20, v21, v0
	vfmul.vf	v20, v19, ft4
	vfsub.vv	v18, v18, v20
	vfmul.vf	v20, v19, fa2
	vfsub.vv	v18, v18, v20
	vfmul.vv	v21, v18, v18
	vfmv.v.f	v22, fa1
	vfmul.vv	v22, v22, v18
	vfadd.vf	v22, v22, fa0
	vfmul.vv	v22, v22, v18
	vfadd.vf	v22, v22, ft0
	vfmul.vv	v22, v22, v18
	vfadd.vf	v22, v22, ft1
	vfmul.vv	v22, v22, v18
	vfadd.vf	v22, v22, ft2
	vfmul.vv	v22, v22, v18
	vfadd.vf	v22, v22, ft5
	vfmul.vv	v22, v22, v21
	vfadd.vv	v22, v22, v18
	vfadd.vf	v22, v22, ft3
	vfcvt.rtz.x.f.v	v23, v19
	vadd.vx	v23, v23, t5
	vsll.vi	v23, v23, 23
	vfmul.vv	v2, v22, v23
	#NO_APP
	flw	ft6, 60(s2)
	slli	a5, t4, 8
	add	a1, a3, a5
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v18, v2, v1
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfmin.vf	v19, v1, fa5
	vfmax.vf	v19, v19, fa4
	vfmul.vf	v20, v19, fa3
	vfadd.vf	v20, v20, ft5
	vfcvt.rtz.x.f.v	v24, v20
	vfcvt.f.x.v	v21, v24
	vmflt.vv	v0, v20, v21
	vfsub.vf	v22, v21, ft3
	vmerge.vvm	v20, v21, v22, v0
	vfmul.vf	v21, v20, ft4
	vfsub.vv	v19, v19, v21
	vfmul.vf	v21, v20, fa2
	vfsub.vv	v19, v19, v21
	vfmul.vv	v22, v19, v19
	vfmv.v.f	v23, fa1
	vfmul.vv	v23, v23, v19
	vfadd.vf	v23, v23, fa0
	vfmul.vv	v23, v23, v19
	vfadd.vf	v23, v23, ft0
	vfmul.vv	v23, v23, v19
	vfadd.vf	v23, v23, ft1
	vfmul.vv	v23, v23, v19
	vfadd.vf	v23, v23, ft2
	vfmul.vv	v23, v23, v19
	vfadd.vf	v23, v23, ft5
	vfmul.vv	v23, v23, v22
	vfadd.vv	v23, v23, v19
	vfadd.vf	v23, v23, ft3
	vfcvt.rtz.x.f.v	v24, v20
	vadd.vx	v24, v24, t5
	vsll.vi	v24, v24, 23
	vfmul.vv	v2, v23, v24
	#NO_APP
	flw	ft6, 64(s2)
	addiw	a1, t6, -1392
	add	s0, a3, a1
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v19, v2, v1
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	#APP
	vfmin.vf	v20, v1, fa5
	vfmax.vf	v20, v20, fa4
	vfmul.vf	v21, v20, fa3
	vfadd.vf	v21, v21, ft5
	vfcvt.rtz.x.f.v	v25, v21
	vfcvt.f.x.v	v22, v25
	vmflt.vv	v0, v21, v22
	vfsub.vf	v23, v22, ft3
	vmerge.vvm	v21, v22, v23, v0
	vfmul.vf	v22, v21, ft4
	vfsub.vv	v20, v20, v22
	vfmul.vf	v22, v21, fa2
	vfsub.vv	v20, v20, v22
	vfmul.vv	v23, v20, v20
	vfmv.v.f	v24, fa1
	vfmul.vv	v24, v24, v20
	vfadd.vf	v24, v24, fa0
	vfmul.vv	v24, v24, v20
	vfadd.vf	v24, v24, ft0
	vfmul.vv	v24, v24, v20
	vfadd.vf	v24, v24, ft1
	vfmul.vv	v24, v24, v20
	vfadd.vf	v24, v24, ft2
	vfmul.vv	v24, v24, v20
	vfadd.vf	v24, v24, ft5
	vfmul.vv	v24, v24, v23
	vfadd.vv	v24, v24, v20
	vfadd.vf	v24, v24, ft3
	vfcvt.rtz.x.f.v	v25, v21
	vadd.vx	v25, v25, t5
	vsll.vi	v25, v25, 23
	vfmul.vv	v2, v24, v25
	#NO_APP
	flw	ft6, 68(s2)
	addiw	s0, t6, -992
	add	a2, a3, s0
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v20, v2, v1
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfmin.vf	v21, v1, fa5
	vfmax.vf	v21, v21, fa4
	vfmul.vf	v22, v21, fa3
	vfadd.vf	v22, v22, ft5
	vfcvt.rtz.x.f.v	v26, v22
	vfcvt.f.x.v	v23, v26
	vmflt.vv	v0, v22, v23
	vfsub.vf	v24, v23, ft3
	vmerge.vvm	v22, v23, v24, v0
	vfmul.vf	v23, v22, ft4
	vfsub.vv	v21, v21, v23
	vfmul.vf	v23, v22, fa2
	vfsub.vv	v21, v21, v23
	vfmul.vv	v24, v21, v21
	vfmv.v.f	v25, fa1
	vfmul.vv	v25, v25, v21
	vfadd.vf	v25, v25, fa0
	vfmul.vv	v25, v25, v21
	vfadd.vf	v25, v25, ft0
	vfmul.vv	v25, v25, v21
	vfadd.vf	v25, v25, ft1
	vfmul.vv	v25, v25, v21
	vfadd.vf	v25, v25, ft2
	vfmul.vv	v25, v25, v21
	vfadd.vf	v25, v25, ft5
	vfmul.vv	v25, v25, v24
	vfadd.vv	v25, v25, v21
	vfadd.vf	v25, v25, ft3
	vfcvt.rtz.x.f.v	v26, v22
	vadd.vx	v26, v26, t5
	vsll.vi	v26, v26, 23
	vfmul.vv	v2, v25, v26
	#NO_APP
	flw	ft6, 72(s2)
	addiw	a6, t6, -592
	add	a2, a3, a6
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v21, v2, v1
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfmin.vf	v22, v1, fa5
	vfmax.vf	v22, v22, fa4
	vfmul.vf	v23, v22, fa3
	vfadd.vf	v23, v23, ft5
	vfcvt.rtz.x.f.v	v27, v23
	vfcvt.f.x.v	v24, v27
	vmflt.vv	v0, v23, v24
	vfsub.vf	v25, v24, ft3
	vmerge.vvm	v23, v24, v25, v0
	vfmul.vf	v24, v23, ft4
	vfsub.vv	v22, v22, v24
	vfmul.vf	v24, v23, fa2
	vfsub.vv	v22, v22, v24
	vfmul.vv	v25, v22, v22
	vfmv.v.f	v26, fa1
	vfmul.vv	v26, v26, v22
	vfadd.vf	v26, v26, fa0
	vfmul.vv	v26, v26, v22
	vfadd.vf	v26, v26, ft0
	vfmul.vv	v26, v26, v22
	vfadd.vf	v26, v26, ft1
	vfmul.vv	v26, v26, v22
	vfadd.vf	v26, v26, ft2
	vfmul.vv	v26, v26, v22
	vfadd.vf	v26, v26, ft5
	vfmul.vv	v26, v26, v25
	vfadd.vv	v26, v26, v22
	vfadd.vf	v26, v26, ft3
	vfcvt.rtz.x.f.v	v27, v23
	vadd.vx	v27, v27, t5
	vsll.vi	v27, v27, 23
	vfmul.vv	v2, v26, v27
	#NO_APP
	flw	ft6, 76(s2)
	addiw	a7, t6, -192
	add	a2, a3, a7
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v22, v2, v1
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfmin.vf	v23, v1, fa5
	vfmax.vf	v23, v23, fa4
	vfmul.vf	v24, v23, fa3
	vfadd.vf	v24, v24, ft5
	vfcvt.rtz.x.f.v	v28, v24
	vfcvt.f.x.v	v25, v28
	vmflt.vv	v0, v24, v25
	vfsub.vf	v26, v25, ft3
	vmerge.vvm	v24, v25, v26, v0
	vfmul.vf	v25, v24, ft4
	vfsub.vv	v23, v23, v25
	vfmul.vf	v25, v24, fa2
	vfsub.vv	v23, v23, v25
	vfmul.vv	v26, v23, v23
	vfmv.v.f	v27, fa1
	vfmul.vv	v27, v27, v23
	vfadd.vf	v27, v27, fa0
	vfmul.vv	v27, v27, v23
	vfadd.vf	v27, v27, ft0
	vfmul.vv	v27, v27, v23
	vfadd.vf	v27, v27, ft1
	vfmul.vv	v27, v27, v23
	vfadd.vf	v27, v27, ft2
	vfmul.vv	v27, v27, v23
	vfadd.vf	v27, v27, ft5
	vfmul.vv	v27, v27, v26
	vfadd.vv	v27, v27, v23
	vfadd.vf	v27, v27, ft3
	vfcvt.rtz.x.f.v	v28, v24
	vadd.vx	v28, v28, t5
	vsll.vi	v28, v28, 23
	vfmul.vv	v2, v27, v28
	#NO_APP
	flw	ft6, 80(s2)
	addiw	t1, t6, 208
	add	a2, a3, t1
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v23, v2, v1
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfmin.vf	v24, v1, fa5
	vfmax.vf	v24, v24, fa4
	vfmul.vf	v25, v24, fa3
	vfadd.vf	v25, v25, ft5
	vfcvt.rtz.x.f.v	v29, v25
	vfcvt.f.x.v	v26, v29
	vmflt.vv	v0, v25, v26
	vfsub.vf	v27, v26, ft3
	vmerge.vvm	v25, v26, v27, v0
	vfmul.vf	v26, v25, ft4
	vfsub.vv	v24, v24, v26
	vfmul.vf	v26, v25, fa2
	vfsub.vv	v24, v24, v26
	vfmul.vv	v27, v24, v24
	vfmv.v.f	v28, fa1
	vfmul.vv	v28, v28, v24
	vfadd.vf	v28, v28, fa0
	vfmul.vv	v28, v28, v24
	vfadd.vf	v28, v28, ft0
	vfmul.vv	v28, v28, v24
	vfadd.vf	v28, v28, ft1
	vfmul.vv	v28, v28, v24
	vfadd.vf	v28, v28, ft2
	vfmul.vv	v28, v28, v24
	vfadd.vf	v28, v28, ft5
	vfmul.vv	v28, v28, v27
	vfadd.vv	v28, v28, v24
	vfadd.vf	v28, v28, ft3
	vfcvt.rtz.x.f.v	v29, v25
	vadd.vx	v29, v29, t5
	vsll.vi	v29, v29, 23
	vfmul.vv	v2, v28, v29
	#NO_APP
	flw	ft6, 84(s2)
	addiw	t2, t6, 608
.Lpcrel_hi12:
	auipc	a2, %pcrel_hi(Y)
	add	a3, a3, t2
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v24, v2, v1
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	#APP
	vfmin.vf	v25, v1, fa5
	vfmax.vf	v25, v25, fa4
	vfmul.vf	v26, v25, fa3
	vfadd.vf	v26, v26, ft5
	vfcvt.rtz.x.f.v	v30, v26
	vfcvt.f.x.v	v27, v30
	vmflt.vv	v0, v26, v27
	vfsub.vf	v28, v27, ft3
	vmerge.vvm	v26, v27, v28, v0
	vfmul.vf	v27, v26, ft4
	vfsub.vv	v25, v25, v27
	vfmul.vf	v27, v26, fa2
	vfsub.vv	v25, v25, v27
	vfmul.vv	v28, v25, v25
	vfmv.v.f	v29, fa1
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, fa0
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft0
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft1
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft2
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft5
	vfmul.vv	v29, v29, v28
	vfadd.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft3
	vfcvt.rtz.x.f.v	v30, v26
	vadd.vx	v30, v30, t5
	vsll.vi	v30, v30, 23
	vfmul.vv	v2, v29, v30
	#NO_APP
	flw	ft6, 88(s2)
	addi	t0, a2, %pcrel_lo(.Lpcrel_hi12)
	add	a3, t0, s3
	addi	a2, a3, 400
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v25, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a3)
	#NO_APP
	#APP
	vse32.v	v4, (a2)
	#NO_APP
	addi	a2, a3, 800
	#APP
	vse32.v	v5, (a2)
	#NO_APP
	addi	a2, a3, 1200
	#APP
	vse32.v	v6, (a2)
	#NO_APP
	addi	a2, a3, 1600
	#APP
	vse32.v	v7, (a2)
	#NO_APP
	addi	a2, a3, 2000
	#APP
	vse32.v	v8, (a2)
	#NO_APP
	add	s4, s4, a3
	#APP
	vse32.v	v9, (s4)
	#NO_APP
	add	s5, s5, a3
	#APP
	vse32.v	v10, (s5)
	#NO_APP
	add	s6, s6, a3
	#APP
	vse32.v	v11, (s6)
	#NO_APP
	add	s7, s7, a3
	#APP
	vse32.v	v12, (s7)
	#NO_APP
	add	s8, s8, a3
	#APP
	vse32.v	v13, (s8)
	#NO_APP
	add	s9, s9, a3
	#APP
	vse32.v	v14, (s9)
	#NO_APP
	add	s10, s10, a3
	#APP
	vse32.v	v15, (s10)
	#NO_APP
	add	s11, s11, a3
	#APP
	vse32.v	v16, (s11)
	#NO_APP
	add	s1, s1, a3
	#APP
	vse32.v	v17, (s1)
	#NO_APP
	add	a4, a4, a3
	#APP
	vse32.v	v18, (a4)
	#NO_APP
	add	a5, a5, a3
	#APP
	vse32.v	v19, (a5)
	#NO_APP
	add	a1, a1, a3
	#APP
	vse32.v	v20, (a1)
	#NO_APP
	add	s0, s0, a3
	#APP
	vse32.v	v21, (s0)
	#NO_APP
	add	a6, a6, a3
	#APP
	vse32.v	v22, (a6)
	#NO_APP
	add	a7, a7, a3
	#APP
	vse32.v	v23, (a7)
	#NO_APP
	add	t1, t1, a3
	#APP
	vse32.v	v24, (t1)
	#NO_APP
	add	a3, a3, t2
	#APP
	vse32.v	v25, (a3)
	#NO_APP
	addi	a0, a0, 16
	addi	s3, s3, 64
	li	a1, 100
	bltu	a0, a1, .LBB0_3
# %bb.4:
	li	s9, 0
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	lui	a0, 260096
	lui	a1, 258840
	lui	a2, 258048
	li	s8, 127
	ld	a3, 0(sp)                       # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	fmv.w.x	ft3, a0
	fmv.w.x	ft4, a1
	fmv.w.x	ft5, a2
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, s8
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	flw	ft6, 0(s2)
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v3, v2, v1
	#NO_APP
	ld	a0, 8(sp)                       # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vfmin.vf	v4, v1, fa5
	vfmax.vf	v4, v4, fa4
	vfmul.vf	v5, v4, fa3
	vfadd.vf	v5, v5, ft5
	vfcvt.rtz.x.f.v	v9, v5
	vfcvt.f.x.v	v6, v9
	vmflt.vv	v0, v5, v6
	vfsub.vf	v7, v6, ft3
	vmerge.vvm	v5, v6, v7, v0
	vfmul.vf	v6, v5, ft4
	vfsub.vv	v4, v4, v6
	vfmul.vf	v6, v5, fa2
	vfsub.vv	v4, v4, v6
	vfmul.vv	v7, v4, v4
	vfmv.v.f	v8, fa1
	vfmul.vv	v8, v8, v4
	vfadd.vf	v8, v8, fa0
	vfmul.vv	v8, v8, v4
	vfadd.vf	v8, v8, ft0
	vfmul.vv	v8, v8, v4
	vfadd.vf	v8, v8, ft1
	vfmul.vv	v8, v8, v4
	vfadd.vf	v8, v8, ft2
	vfmul.vv	v8, v8, v4
	vfadd.vf	v8, v8, ft5
	vfmul.vv	v8, v8, v7
	vfadd.vv	v8, v8, v4
	vfadd.vf	v8, v8, ft3
	vfcvt.rtz.x.f.v	v9, v5
	vadd.vx	v9, v9, s8
	vsll.vi	v9, v9, 23
	vfmul.vv	v2, v8, v9
	#NO_APP
	flw	ft6, 4(s2)
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v4, v2, v1
	#NO_APP
	ld	a0, 16(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vfmin.vf	v5, v1, fa5
	vfmax.vf	v5, v5, fa4
	vfmul.vf	v6, v5, fa3
	vfadd.vf	v6, v6, ft5
	vfcvt.rtz.x.f.v	v10, v6
	vfcvt.f.x.v	v7, v10
	vmflt.vv	v0, v6, v7
	vfsub.vf	v8, v7, ft3
	vmerge.vvm	v6, v7, v8, v0
	vfmul.vf	v7, v6, ft4
	vfsub.vv	v5, v5, v7
	vfmul.vf	v7, v6, fa2
	vfsub.vv	v5, v5, v7
	vfmul.vv	v8, v5, v5
	vfmv.v.f	v9, fa1
	vfmul.vv	v9, v9, v5
	vfadd.vf	v9, v9, fa0
	vfmul.vv	v9, v9, v5
	vfadd.vf	v9, v9, ft0
	vfmul.vv	v9, v9, v5
	vfadd.vf	v9, v9, ft1
	vfmul.vv	v9, v9, v5
	vfadd.vf	v9, v9, ft2
	vfmul.vv	v9, v9, v5
	vfadd.vf	v9, v9, ft5
	vfmul.vv	v9, v9, v8
	vfadd.vv	v9, v9, v5
	vfadd.vf	v9, v9, ft3
	vfcvt.rtz.x.f.v	v10, v6
	vadd.vx	v10, v10, s8
	vsll.vi	v10, v10, 23
	vfmul.vv	v2, v9, v10
	#NO_APP
	flw	ft6, 8(s2)
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v5, v2, v1
	#NO_APP
	ld	a0, 24(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vfmin.vf	v6, v1, fa5
	vfmax.vf	v6, v6, fa4
	vfmul.vf	v7, v6, fa3
	vfadd.vf	v7, v7, ft5
	vfcvt.rtz.x.f.v	v11, v7
	vfcvt.f.x.v	v8, v11
	vmflt.vv	v0, v7, v8
	vfsub.vf	v9, v8, ft3
	vmerge.vvm	v7, v8, v9, v0
	vfmul.vf	v8, v7, ft4
	vfsub.vv	v6, v6, v8
	vfmul.vf	v8, v7, fa2
	vfsub.vv	v6, v6, v8
	vfmul.vv	v9, v6, v6
	vfmv.v.f	v10, fa1
	vfmul.vv	v10, v10, v6
	vfadd.vf	v10, v10, fa0
	vfmul.vv	v10, v10, v6
	vfadd.vf	v10, v10, ft0
	vfmul.vv	v10, v10, v6
	vfadd.vf	v10, v10, ft1
	vfmul.vv	v10, v10, v6
	vfadd.vf	v10, v10, ft2
	vfmul.vv	v10, v10, v6
	vfadd.vf	v10, v10, ft5
	vfmul.vv	v10, v10, v9
	vfadd.vv	v10, v10, v6
	vfadd.vf	v10, v10, ft3
	vfcvt.rtz.x.f.v	v11, v7
	vadd.vx	v11, v11, s8
	vsll.vi	v11, v11, 23
	vfmul.vv	v2, v10, v11
	#NO_APP
	flw	ft6, 12(s2)
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v6, v2, v1
	#NO_APP
	ld	a0, 32(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vfmin.vf	v7, v1, fa5
	vfmax.vf	v7, v7, fa4
	vfmul.vf	v8, v7, fa3
	vfadd.vf	v8, v8, ft5
	vfcvt.rtz.x.f.v	v12, v8
	vfcvt.f.x.v	v9, v12
	vmflt.vv	v0, v8, v9
	vfsub.vf	v10, v9, ft3
	vmerge.vvm	v8, v9, v10, v0
	vfmul.vf	v9, v8, ft4
	vfsub.vv	v7, v7, v9
	vfmul.vf	v9, v8, fa2
	vfsub.vv	v7, v7, v9
	vfmul.vv	v10, v7, v7
	vfmv.v.f	v11, fa1
	vfmul.vv	v11, v11, v7
	vfadd.vf	v11, v11, fa0
	vfmul.vv	v11, v11, v7
	vfadd.vf	v11, v11, ft0
	vfmul.vv	v11, v11, v7
	vfadd.vf	v11, v11, ft1
	vfmul.vv	v11, v11, v7
	vfadd.vf	v11, v11, ft2
	vfmul.vv	v11, v11, v7
	vfadd.vf	v11, v11, ft5
	vfmul.vv	v11, v11, v10
	vfadd.vv	v11, v11, v7
	vfadd.vf	v11, v11, ft3
	vfcvt.rtz.x.f.v	v12, v8
	vadd.vx	v12, v12, s8
	vsll.vi	v12, v12, 23
	vfmul.vv	v2, v11, v12
	#NO_APP
	flw	ft6, 16(s2)
	lui	a0, 1
	addiw	a6, a0, -1712
	add	a1, t3, a6
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v7, v2, v1
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfmin.vf	v8, v1, fa5
	vfmax.vf	v8, v8, fa4
	vfmul.vf	v9, v8, fa3
	vfadd.vf	v9, v9, ft5
	vfcvt.rtz.x.f.v	v13, v9
	vfcvt.f.x.v	v10, v13
	vmflt.vv	v0, v9, v10
	vfsub.vf	v11, v10, ft3
	vmerge.vvm	v9, v10, v11, v0
	vfmul.vf	v10, v9, ft4
	vfsub.vv	v8, v8, v10
	vfmul.vf	v10, v9, fa2
	vfsub.vv	v8, v8, v10
	vfmul.vv	v11, v8, v8
	vfmv.v.f	v12, fa1
	vfmul.vv	v12, v12, v8
	vfadd.vf	v12, v12, fa0
	vfmul.vv	v12, v12, v8
	vfadd.vf	v12, v12, ft0
	vfmul.vv	v12, v12, v8
	vfadd.vf	v12, v12, ft1
	vfmul.vv	v12, v12, v8
	vfadd.vf	v12, v12, ft2
	vfmul.vv	v12, v12, v8
	vfadd.vf	v12, v12, ft5
	vfmul.vv	v12, v12, v11
	vfadd.vv	v12, v12, v8
	vfadd.vf	v12, v12, ft3
	vfcvt.rtz.x.f.v	v13, v9
	vadd.vx	v13, v13, s8
	vsll.vi	v13, v13, 23
	vfmul.vv	v2, v12, v13
	#NO_APP
	flw	ft6, 20(s2)
	addiw	a7, a0, -1312
	add	a1, t3, a7
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v8, v2, v1
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfmin.vf	v9, v1, fa5
	vfmax.vf	v9, v9, fa4
	vfmul.vf	v10, v9, fa3
	vfadd.vf	v10, v10, ft5
	vfcvt.rtz.x.f.v	v14, v10
	vfcvt.f.x.v	v11, v14
	vmflt.vv	v0, v10, v11
	vfsub.vf	v12, v11, ft3
	vmerge.vvm	v10, v11, v12, v0
	vfmul.vf	v11, v10, ft4
	vfsub.vv	v9, v9, v11
	vfmul.vf	v11, v10, fa2
	vfsub.vv	v9, v9, v11
	vfmul.vv	v12, v9, v9
	vfmv.v.f	v13, fa1
	vfmul.vv	v13, v13, v9
	vfadd.vf	v13, v13, fa0
	vfmul.vv	v13, v13, v9
	vfadd.vf	v13, v13, ft0
	vfmul.vv	v13, v13, v9
	vfadd.vf	v13, v13, ft1
	vfmul.vv	v13, v13, v9
	vfadd.vf	v13, v13, ft2
	vfmul.vv	v13, v13, v9
	vfadd.vf	v13, v13, ft5
	vfmul.vv	v13, v13, v12
	vfadd.vv	v13, v13, v9
	vfadd.vf	v13, v13, ft3
	vfcvt.rtz.x.f.v	v14, v10
	vadd.vx	v14, v14, s8
	vsll.vi	v14, v14, 23
	vfmul.vv	v2, v13, v14
	#NO_APP
	flw	ft6, 24(s2)
	addiw	s6, a0, -912
	add	a1, t3, s6
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v9, v2, v1
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfmin.vf	v10, v1, fa5
	vfmax.vf	v10, v10, fa4
	vfmul.vf	v11, v10, fa3
	vfadd.vf	v11, v11, ft5
	vfcvt.rtz.x.f.v	v15, v11
	vfcvt.f.x.v	v12, v15
	vmflt.vv	v0, v11, v12
	vfsub.vf	v13, v12, ft3
	vmerge.vvm	v11, v12, v13, v0
	vfmul.vf	v12, v11, ft4
	vfsub.vv	v10, v10, v12
	vfmul.vf	v12, v11, fa2
	vfsub.vv	v10, v10, v12
	vfmul.vv	v13, v10, v10
	vfmv.v.f	v14, fa1
	vfmul.vv	v14, v14, v10
	vfadd.vf	v14, v14, fa0
	vfmul.vv	v14, v14, v10
	vfadd.vf	v14, v14, ft0
	vfmul.vv	v14, v14, v10
	vfadd.vf	v14, v14, ft1
	vfmul.vv	v14, v14, v10
	vfadd.vf	v14, v14, ft2
	vfmul.vv	v14, v14, v10
	vfadd.vf	v14, v14, ft5
	vfmul.vv	v14, v14, v13
	vfadd.vv	v14, v14, v10
	vfadd.vf	v14, v14, ft3
	vfcvt.rtz.x.f.v	v15, v11
	vadd.vx	v15, v15, s8
	vsll.vi	v15, v15, 23
	vfmul.vv	v2, v14, v15
	#NO_APP
	flw	ft6, 28(s2)
	li	t1, 7
	slli	t1, t1, 9
	add	a1, t3, t1
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v10, v2, v1
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfmin.vf	v11, v1, fa5
	vfmax.vf	v11, v11, fa4
	vfmul.vf	v12, v11, fa3
	vfadd.vf	v12, v12, ft5
	vfcvt.rtz.x.f.v	v16, v12
	vfcvt.f.x.v	v13, v16
	vmflt.vv	v0, v12, v13
	vfsub.vf	v14, v13, ft3
	vmerge.vvm	v12, v13, v14, v0
	vfmul.vf	v13, v12, ft4
	vfsub.vv	v11, v11, v13
	vfmul.vf	v13, v12, fa2
	vfsub.vv	v11, v11, v13
	vfmul.vv	v14, v11, v11
	vfmv.v.f	v15, fa1
	vfmul.vv	v15, v15, v11
	vfadd.vf	v15, v15, fa0
	vfmul.vv	v15, v15, v11
	vfadd.vf	v15, v15, ft0
	vfmul.vv	v15, v15, v11
	vfadd.vf	v15, v15, ft1
	vfmul.vv	v15, v15, v11
	vfadd.vf	v15, v15, ft2
	vfmul.vv	v15, v15, v11
	vfadd.vf	v15, v15, ft5
	vfmul.vv	v15, v15, v14
	vfadd.vv	v15, v15, v11
	vfadd.vf	v15, v15, ft3
	vfcvt.rtz.x.f.v	v16, v12
	vadd.vx	v16, v16, s8
	vsll.vi	v16, v16, 23
	vfmul.vv	v2, v15, v16
	#NO_APP
	flw	ft6, 32(s2)
	addiw	t2, a0, -112
	add	a1, t3, t2
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v11, v2, v1
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfmin.vf	v12, v1, fa5
	vfmax.vf	v12, v12, fa4
	vfmul.vf	v13, v12, fa3
	vfadd.vf	v13, v13, ft5
	vfcvt.rtz.x.f.v	v17, v13
	vfcvt.f.x.v	v14, v17
	vmflt.vv	v0, v13, v14
	vfsub.vf	v15, v14, ft3
	vmerge.vvm	v13, v14, v15, v0
	vfmul.vf	v14, v13, ft4
	vfsub.vv	v12, v12, v14
	vfmul.vf	v14, v13, fa2
	vfsub.vv	v12, v12, v14
	vfmul.vv	v15, v12, v12
	vfmv.v.f	v16, fa1
	vfmul.vv	v16, v16, v12
	vfadd.vf	v16, v16, fa0
	vfmul.vv	v16, v16, v12
	vfadd.vf	v16, v16, ft0
	vfmul.vv	v16, v16, v12
	vfadd.vf	v16, v16, ft1
	vfmul.vv	v16, v16, v12
	vfadd.vf	v16, v16, ft2
	vfmul.vv	v16, v16, v12
	vfadd.vf	v16, v16, ft5
	vfmul.vv	v16, v16, v15
	vfadd.vv	v16, v16, v12
	vfadd.vf	v16, v16, ft3
	vfcvt.rtz.x.f.v	v17, v13
	vadd.vx	v17, v17, s8
	vsll.vi	v17, v17, 23
	vfmul.vv	v2, v16, v17
	#NO_APP
	flw	ft6, 36(s2)
	addiw	t4, a0, 288
	add	a1, t3, t4
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v12, v2, v1
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfmin.vf	v13, v1, fa5
	vfmax.vf	v13, v13, fa4
	vfmul.vf	v14, v13, fa3
	vfadd.vf	v14, v14, ft5
	vfcvt.rtz.x.f.v	v18, v14
	vfcvt.f.x.v	v15, v18
	vmflt.vv	v0, v14, v15
	vfsub.vf	v16, v15, ft3
	vmerge.vvm	v14, v15, v16, v0
	vfmul.vf	v15, v14, ft4
	vfsub.vv	v13, v13, v15
	vfmul.vf	v15, v14, fa2
	vfsub.vv	v13, v13, v15
	vfmul.vv	v16, v13, v13
	vfmv.v.f	v17, fa1
	vfmul.vv	v17, v17, v13
	vfadd.vf	v17, v17, fa0
	vfmul.vv	v17, v17, v13
	vfadd.vf	v17, v17, ft0
	vfmul.vv	v17, v17, v13
	vfadd.vf	v17, v17, ft1
	vfmul.vv	v17, v17, v13
	vfadd.vf	v17, v17, ft2
	vfmul.vv	v17, v17, v13
	vfadd.vf	v17, v17, ft5
	vfmul.vv	v17, v17, v16
	vfadd.vv	v17, v17, v13
	vfadd.vf	v17, v17, ft3
	vfcvt.rtz.x.f.v	v18, v14
	vadd.vx	v18, v18, s8
	vsll.vi	v18, v18, 23
	vfmul.vv	v2, v17, v18
	#NO_APP
	flw	ft6, 40(s2)
	addiw	t5, a0, 688
	add	a1, t3, t5
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v13, v2, v1
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfmin.vf	v14, v1, fa5
	vfmax.vf	v14, v14, fa4
	vfmul.vf	v15, v14, fa3
	vfadd.vf	v15, v15, ft5
	vfcvt.rtz.x.f.v	v19, v15
	vfcvt.f.x.v	v16, v19
	vmflt.vv	v0, v15, v16
	vfsub.vf	v17, v16, ft3
	vmerge.vvm	v15, v16, v17, v0
	vfmul.vf	v16, v15, ft4
	vfsub.vv	v14, v14, v16
	vfmul.vf	v16, v15, fa2
	vfsub.vv	v14, v14, v16
	vfmul.vv	v17, v14, v14
	vfmv.v.f	v18, fa1
	vfmul.vv	v18, v18, v14
	vfadd.vf	v18, v18, fa0
	vfmul.vv	v18, v18, v14
	vfadd.vf	v18, v18, ft0
	vfmul.vv	v18, v18, v14
	vfadd.vf	v18, v18, ft1
	vfmul.vv	v18, v18, v14
	vfadd.vf	v18, v18, ft2
	vfmul.vv	v18, v18, v14
	vfadd.vf	v18, v18, ft5
	vfmul.vv	v18, v18, v17
	vfadd.vv	v18, v18, v14
	vfadd.vf	v18, v18, ft3
	vfcvt.rtz.x.f.v	v19, v15
	vadd.vx	v19, v19, s8
	vsll.vi	v19, v19, 23
	vfmul.vv	v2, v18, v19
	#NO_APP
	flw	ft6, 44(s2)
	addiw	t6, a0, 1088
	add	a1, t3, t6
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v14, v2, v1
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfmin.vf	v15, v1, fa5
	vfmax.vf	v15, v15, fa4
	vfmul.vf	v16, v15, fa3
	vfadd.vf	v16, v16, ft5
	vfcvt.rtz.x.f.v	v20, v16
	vfcvt.f.x.v	v17, v20
	vmflt.vv	v0, v16, v17
	vfsub.vf	v18, v17, ft3
	vmerge.vvm	v16, v17, v18, v0
	vfmul.vf	v17, v16, ft4
	vfsub.vv	v15, v15, v17
	vfmul.vf	v17, v16, fa2
	vfsub.vv	v15, v15, v17
	vfmul.vv	v18, v15, v15
	vfmv.v.f	v19, fa1
	vfmul.vv	v19, v19, v15
	vfadd.vf	v19, v19, fa0
	vfmul.vv	v19, v19, v15
	vfadd.vf	v19, v19, ft0
	vfmul.vv	v19, v19, v15
	vfadd.vf	v19, v19, ft1
	vfmul.vv	v19, v19, v15
	vfadd.vf	v19, v19, ft2
	vfmul.vv	v19, v19, v15
	vfadd.vf	v19, v19, ft5
	vfmul.vv	v19, v19, v18
	vfadd.vv	v19, v19, v15
	vfadd.vf	v19, v19, ft3
	vfcvt.rtz.x.f.v	v20, v16
	vadd.vx	v20, v20, s8
	vsll.vi	v20, v20, 23
	vfmul.vv	v2, v19, v20
	#NO_APP
	flw	ft6, 48(s2)
	addiw	s3, a0, 1488
	add	a1, t3, s3
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v15, v2, v1
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfmin.vf	v16, v1, fa5
	vfmax.vf	v16, v16, fa4
	vfmul.vf	v17, v16, fa3
	vfadd.vf	v17, v17, ft5
	vfcvt.rtz.x.f.v	v21, v17
	vfcvt.f.x.v	v18, v21
	vmflt.vv	v0, v17, v18
	vfsub.vf	v19, v18, ft3
	vmerge.vvm	v17, v18, v19, v0
	vfmul.vf	v18, v17, ft4
	vfsub.vv	v16, v16, v18
	vfmul.vf	v18, v17, fa2
	vfsub.vv	v16, v16, v18
	vfmul.vv	v19, v16, v16
	vfmv.v.f	v20, fa1
	vfmul.vv	v20, v20, v16
	vfadd.vf	v20, v20, fa0
	vfmul.vv	v20, v20, v16
	vfadd.vf	v20, v20, ft0
	vfmul.vv	v20, v20, v16
	vfadd.vf	v20, v20, ft1
	vfmul.vv	v20, v20, v16
	vfadd.vf	v20, v20, ft2
	vfmul.vv	v20, v20, v16
	vfadd.vf	v20, v20, ft5
	vfmul.vv	v20, v20, v19
	vfadd.vv	v20, v20, v16
	vfadd.vf	v20, v20, ft3
	vfcvt.rtz.x.f.v	v21, v17
	vadd.vx	v21, v21, s8
	vsll.vi	v21, v21, 23
	vfmul.vv	v2, v20, v21
	#NO_APP
	flw	ft6, 52(s2)
	addiw	s4, a0, 1888
	add	a0, t3, s4
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v16, v2, v1
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vfmin.vf	v17, v1, fa5
	vfmax.vf	v17, v17, fa4
	vfmul.vf	v18, v17, fa3
	vfadd.vf	v18, v18, ft5
	vfcvt.rtz.x.f.v	v22, v18
	vfcvt.f.x.v	v19, v22
	vmflt.vv	v0, v18, v19
	vfsub.vf	v20, v19, ft3
	vmerge.vvm	v18, v19, v20, v0
	vfmul.vf	v19, v18, ft4
	vfsub.vv	v17, v17, v19
	vfmul.vf	v19, v18, fa2
	vfsub.vv	v17, v17, v19
	vfmul.vv	v20, v17, v17
	vfmv.v.f	v21, fa1
	vfmul.vv	v21, v21, v17
	vfadd.vf	v21, v21, fa0
	vfmul.vv	v21, v21, v17
	vfadd.vf	v21, v21, ft0
	vfmul.vv	v21, v21, v17
	vfadd.vf	v21, v21, ft1
	vfmul.vv	v21, v21, v17
	vfadd.vf	v21, v21, ft2
	vfmul.vv	v21, v21, v17
	vfadd.vf	v21, v21, ft5
	vfmul.vv	v21, v21, v20
	vfadd.vv	v21, v21, v17
	vfadd.vf	v21, v21, ft3
	vfcvt.rtz.x.f.v	v22, v18
	vadd.vx	v22, v22, s8
	vsll.vi	v22, v22, 23
	vfmul.vv	v2, v21, v22
	#NO_APP
	flw	ft6, 56(s2)
	lui	s7, 2
	addiw	s5, s7, -1808
	add	a0, t3, s5
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v17, v2, v1
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vfmin.vf	v18, v1, fa5
	vfmax.vf	v18, v18, fa4
	vfmul.vf	v19, v18, fa3
	vfadd.vf	v19, v19, ft5
	vfcvt.rtz.x.f.v	v23, v19
	vfcvt.f.x.v	v20, v23
	vmflt.vv	v0, v19, v20
	vfsub.vf	v21, v20, ft3
	vmerge.vvm	v19, v20, v21, v0
	vfmul.vf	v20, v19, ft4
	vfsub.vv	v18, v18, v20
	vfmul.vf	v20, v19, fa2
	vfsub.vv	v18, v18, v20
	vfmul.vv	v21, v18, v18
	vfmv.v.f	v22, fa1
	vfmul.vv	v22, v22, v18
	vfadd.vf	v22, v22, fa0
	vfmul.vv	v22, v22, v18
	vfadd.vf	v22, v22, ft0
	vfmul.vv	v22, v22, v18
	vfadd.vf	v22, v22, ft1
	vfmul.vv	v22, v22, v18
	vfadd.vf	v22, v22, ft2
	vfmul.vv	v22, v22, v18
	vfadd.vf	v22, v22, ft5
	vfmul.vv	v22, v22, v21
	vfadd.vv	v22, v22, v18
	vfadd.vf	v22, v22, ft3
	vfcvt.rtz.x.f.v	v23, v19
	vadd.vx	v23, v23, s8
	vsll.vi	v23, v23, 23
	vfmul.vv	v2, v22, v23
	#NO_APP
	flw	ft6, 60(s2)
	addiw	s1, s7, -1408
	add	a0, t3, s1
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v18, v2, v1
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vfmin.vf	v19, v1, fa5
	vfmax.vf	v19, v19, fa4
	vfmul.vf	v20, v19, fa3
	vfadd.vf	v20, v20, ft5
	vfcvt.rtz.x.f.v	v24, v20
	vfcvt.f.x.v	v21, v24
	vmflt.vv	v0, v20, v21
	vfsub.vf	v22, v21, ft3
	vmerge.vvm	v20, v21, v22, v0
	vfmul.vf	v21, v20, ft4
	vfsub.vv	v19, v19, v21
	vfmul.vf	v21, v20, fa2
	vfsub.vv	v19, v19, v21
	vfmul.vv	v22, v19, v19
	vfmv.v.f	v23, fa1
	vfmul.vv	v23, v23, v19
	vfadd.vf	v23, v23, fa0
	vfmul.vv	v23, v23, v19
	vfadd.vf	v23, v23, ft0
	vfmul.vv	v23, v23, v19
	vfadd.vf	v23, v23, ft1
	vfmul.vv	v23, v23, v19
	vfadd.vf	v23, v23, ft2
	vfmul.vv	v23, v23, v19
	vfadd.vf	v23, v23, ft5
	vfmul.vv	v23, v23, v22
	vfadd.vv	v23, v23, v19
	vfadd.vf	v23, v23, ft3
	vfcvt.rtz.x.f.v	v24, v20
	vadd.vx	v24, v24, s8
	vsll.vi	v24, v24, 23
	vfmul.vv	v2, v23, v24
	#NO_APP
	flw	ft6, 64(s2)
	addiw	s0, s7, -1008
	add	a0, t3, s0
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v19, v2, v1
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vfmin.vf	v20, v1, fa5
	vfmax.vf	v20, v20, fa4
	vfmul.vf	v21, v20, fa3
	vfadd.vf	v21, v21, ft5
	vfcvt.rtz.x.f.v	v25, v21
	vfcvt.f.x.v	v22, v25
	vmflt.vv	v0, v21, v22
	vfsub.vf	v23, v22, ft3
	vmerge.vvm	v21, v22, v23, v0
	vfmul.vf	v22, v21, ft4
	vfsub.vv	v20, v20, v22
	vfmul.vf	v22, v21, fa2
	vfsub.vv	v20, v20, v22
	vfmul.vv	v23, v20, v20
	vfmv.v.f	v24, fa1
	vfmul.vv	v24, v24, v20
	vfadd.vf	v24, v24, fa0
	vfmul.vv	v24, v24, v20
	vfadd.vf	v24, v24, ft0
	vfmul.vv	v24, v24, v20
	vfadd.vf	v24, v24, ft1
	vfmul.vv	v24, v24, v20
	vfadd.vf	v24, v24, ft2
	vfmul.vv	v24, v24, v20
	vfadd.vf	v24, v24, ft5
	vfmul.vv	v24, v24, v23
	vfadd.vv	v24, v24, v20
	vfadd.vf	v24, v24, ft3
	vfcvt.rtz.x.f.v	v25, v21
	vadd.vx	v25, v25, s8
	vsll.vi	v25, v25, 23
	vfmul.vv	v2, v24, v25
	#NO_APP
	flw	ft6, 68(s2)
	addiw	a0, s7, -608
	add	a1, t3, a0
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v20, v2, v1
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfmin.vf	v21, v1, fa5
	vfmax.vf	v21, v21, fa4
	vfmul.vf	v22, v21, fa3
	vfadd.vf	v22, v22, ft5
	vfcvt.rtz.x.f.v	v26, v22
	vfcvt.f.x.v	v23, v26
	vmflt.vv	v0, v22, v23
	vfsub.vf	v24, v23, ft3
	vmerge.vvm	v22, v23, v24, v0
	vfmul.vf	v23, v22, ft4
	vfsub.vv	v21, v21, v23
	vfmul.vf	v23, v22, fa2
	vfsub.vv	v21, v21, v23
	vfmul.vv	v24, v21, v21
	vfmv.v.f	v25, fa1
	vfmul.vv	v25, v25, v21
	vfadd.vf	v25, v25, fa0
	vfmul.vv	v25, v25, v21
	vfadd.vf	v25, v25, ft0
	vfmul.vv	v25, v25, v21
	vfadd.vf	v25, v25, ft1
	vfmul.vv	v25, v25, v21
	vfadd.vf	v25, v25, ft2
	vfmul.vv	v25, v25, v21
	vfadd.vf	v25, v25, ft5
	vfmul.vv	v25, v25, v24
	vfadd.vv	v25, v25, v21
	vfadd.vf	v25, v25, ft3
	vfcvt.rtz.x.f.v	v26, v22
	vadd.vx	v26, v26, s8
	vsll.vi	v26, v26, 23
	vfmul.vv	v2, v25, v26
	#NO_APP
	flw	ft6, 72(s2)
	addiw	a5, s7, -208
	add	a1, t3, a5
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v21, v2, v1
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfmin.vf	v22, v1, fa5
	vfmax.vf	v22, v22, fa4
	vfmul.vf	v23, v22, fa3
	vfadd.vf	v23, v23, ft5
	vfcvt.rtz.x.f.v	v27, v23
	vfcvt.f.x.v	v24, v27
	vmflt.vv	v0, v23, v24
	vfsub.vf	v25, v24, ft3
	vmerge.vvm	v23, v24, v25, v0
	vfmul.vf	v24, v23, ft4
	vfsub.vv	v22, v22, v24
	vfmul.vf	v24, v23, fa2
	vfsub.vv	v22, v22, v24
	vfmul.vv	v25, v22, v22
	vfmv.v.f	v26, fa1
	vfmul.vv	v26, v26, v22
	vfadd.vf	v26, v26, fa0
	vfmul.vv	v26, v26, v22
	vfadd.vf	v26, v26, ft0
	vfmul.vv	v26, v26, v22
	vfadd.vf	v26, v26, ft1
	vfmul.vv	v26, v26, v22
	vfadd.vf	v26, v26, ft2
	vfmul.vv	v26, v26, v22
	vfadd.vf	v26, v26, ft5
	vfmul.vv	v26, v26, v25
	vfadd.vv	v26, v26, v22
	vfadd.vf	v26, v26, ft3
	vfcvt.rtz.x.f.v	v27, v23
	vadd.vx	v27, v27, s8
	vsll.vi	v27, v27, 23
	vfmul.vv	v2, v26, v27
	#NO_APP
	flw	ft6, 76(s2)
	addiw	a4, s7, 192
	add	a1, t3, a4
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v22, v2, v1
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfmin.vf	v23, v1, fa5
	vfmax.vf	v23, v23, fa4
	vfmul.vf	v24, v23, fa3
	vfadd.vf	v24, v24, ft5
	vfcvt.rtz.x.f.v	v28, v24
	vfcvt.f.x.v	v25, v28
	vmflt.vv	v0, v24, v25
	vfsub.vf	v26, v25, ft3
	vmerge.vvm	v24, v25, v26, v0
	vfmul.vf	v25, v24, ft4
	vfsub.vv	v23, v23, v25
	vfmul.vf	v25, v24, fa2
	vfsub.vv	v23, v23, v25
	vfmul.vv	v26, v23, v23
	vfmv.v.f	v27, fa1
	vfmul.vv	v27, v27, v23
	vfadd.vf	v27, v27, fa0
	vfmul.vv	v27, v27, v23
	vfadd.vf	v27, v27, ft0
	vfmul.vv	v27, v27, v23
	vfadd.vf	v27, v27, ft1
	vfmul.vv	v27, v27, v23
	vfadd.vf	v27, v27, ft2
	vfmul.vv	v27, v27, v23
	vfadd.vf	v27, v27, ft5
	vfmul.vv	v27, v27, v26
	vfadd.vv	v27, v27, v23
	vfadd.vf	v27, v27, ft3
	vfcvt.rtz.x.f.v	v28, v24
	vadd.vx	v28, v28, s8
	vsll.vi	v28, v28, 23
	vfmul.vv	v2, v27, v28
	#NO_APP
	flw	ft6, 80(s2)
	addiw	a1, s7, 592
	add	a2, t3, a1
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v23, v2, v1
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfmin.vf	v24, v1, fa5
	vfmax.vf	v24, v24, fa4
	vfmul.vf	v25, v24, fa3
	vfadd.vf	v25, v25, ft5
	vfcvt.rtz.x.f.v	v29, v25
	vfcvt.f.x.v	v26, v29
	vmflt.vv	v0, v25, v26
	vfsub.vf	v27, v26, ft3
	vmerge.vvm	v25, v26, v27, v0
	vfmul.vf	v26, v25, ft4
	vfsub.vv	v24, v24, v26
	vfmul.vf	v26, v25, fa2
	vfsub.vv	v24, v24, v26
	vfmul.vv	v27, v24, v24
	vfmv.v.f	v28, fa1
	vfmul.vv	v28, v28, v24
	vfadd.vf	v28, v28, fa0
	vfmul.vv	v28, v28, v24
	vfadd.vf	v28, v28, ft0
	vfmul.vv	v28, v28, v24
	vfadd.vf	v28, v28, ft1
	vfmul.vv	v28, v28, v24
	vfadd.vf	v28, v28, ft2
	vfmul.vv	v28, v28, v24
	vfadd.vf	v28, v28, ft5
	vfmul.vv	v28, v28, v27
	vfadd.vv	v28, v28, v24
	vfadd.vf	v28, v28, ft3
	vfcvt.rtz.x.f.v	v29, v25
	vadd.vx	v29, v29, s8
	vsll.vi	v29, v29, 23
	vfmul.vv	v2, v28, v29
	#NO_APP
	flw	ft6, 84(s2)
	addiw	a3, s7, 992
	add	a2, t3, a3
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v24, v2, v1
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfmin.vf	v25, v1, fa5
	vfmax.vf	v25, v25, fa4
	vfmul.vf	v26, v25, fa3
	vfadd.vf	v26, v26, ft5
	vfcvt.rtz.x.f.v	v30, v26
	vfcvt.f.x.v	v27, v30
	vmflt.vv	v0, v26, v27
	vfsub.vf	v28, v27, ft3
	vmerge.vvm	v26, v27, v28, v0
	vfmul.vf	v27, v26, ft4
	vfsub.vv	v25, v25, v27
	vfmul.vf	v27, v26, fa2
	vfsub.vv	v25, v25, v27
	vfmul.vv	v28, v25, v25
	vfmv.v.f	v29, fa1
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, fa0
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft0
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft1
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft2
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft5
	vfmul.vv	v29, v29, v28
	vfadd.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft3
	vfcvt.rtz.x.f.v	v30, v26
	vadd.vx	v30, v30, s8
	vsll.vi	v30, v30, 23
	vfmul.vv	v2, v29, v30
	#NO_APP
	flw	ft6, 88(s2)
	addi	a2, t0, 384
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v25, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a2)
	#NO_APP
	addi	a2, t0, 784
	#APP
	vse32.v	v4, (a2)
	#NO_APP
	addi	a2, t0, 1184
	#APP
	vse32.v	v5, (a2)
	#NO_APP
	addi	a2, t0, 1584
	#APP
	vse32.v	v6, (a2)
	#NO_APP
	addi	a2, t0, 1984
	#APP
	vse32.v	v7, (a2)
	#NO_APP
	add	a6, a6, t0
	add	a7, a7, t0
	add	s6, s6, t0
	add	t1, t1, t0
	add	t2, t2, t0
	add	t4, t4, t0
	add	t5, t5, t0
	add	t6, t6, t0
	add	s3, s3, t0
	add	s4, s4, t0
	add	s5, s5, t0
	add	s1, s1, t0
	add	s0, s0, t0
	add	a0, a0, t0
	add	a5, a5, t0
	add	a4, a4, t0
	add	a1, a1, t0
	#APP
	vse32.v	v8, (a6)
	#NO_APP
	#APP
	vse32.v	v9, (a7)
	#NO_APP
	#APP
	vse32.v	v10, (s6)
	#NO_APP
	#APP
	vse32.v	v11, (t1)
	#NO_APP
	#APP
	vse32.v	v12, (t2)
	#NO_APP
	#APP
	vse32.v	v13, (t4)
	#NO_APP
	#APP
	vse32.v	v14, (t5)
	#NO_APP
	#APP
	vse32.v	v15, (t6)
	#NO_APP
	#APP
	vse32.v	v16, (s3)
	#NO_APP
	#APP
	vse32.v	v17, (s4)
	#NO_APP
	#APP
	vse32.v	v18, (s5)
	#NO_APP
	#APP
	vse32.v	v19, (s1)
	#NO_APP
	#APP
	vse32.v	v20, (s0)
	#NO_APP
	#APP
	vse32.v	v21, (a0)
	#NO_APP
	#APP
	vse32.v	v22, (a5)
	#NO_APP
	#APP
	vse32.v	v23, (a4)
	#NO_APP
	#APP
	vse32.v	v24, (a1)
	#NO_APP
	add	a3, a3, t0
	#APP
	vse32.v	v25, (a3)
	#NO_APP
	addi	a0, s2, 92
.LBB0_5:                                # =>This Inner Loop Header: Depth=1
	sw	zero, 0(a0)
	add	s1, t3, s9
	addiw	a6, s7, 1200
	addiw	t5, s7, 1008
	addiw	t4, s7, 1072
	addiw	t6, s7, 1136
	addiw	t2, s7, 1264
	addiw	t1, s7, 1328
	addiw	a7, s7, 1392
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	add	a1, s1, a6
	add	a4, s1, t5
	add	a2, s1, t4
	add	a5, s1, t6
	flw	ft6, 0(a0)
	add	a3, s1, t2
	add	s0, s1, t1
	add	s1, s1, a7
	#APP
	vfmv.s.f	v31, ft6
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
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, s8
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, s8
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
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, s8
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, s8
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, s8
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, s8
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
	vle32.v	v1, (s1)
	#NO_APP
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, s8
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	#APP
	vfmv.f.s	ft6, v31
	#NO_APP
	fsw	ft6, 0(a0)
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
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
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, s8
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	flw	ft6, 0(a0)
	add	a4, t0, s9
	add	t5, t5, a4
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (t5)
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, s8
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	flw	ft6, 0(a0)
	add	t4, t4, a4
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (t4)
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
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, s8
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	flw	ft6, 0(a0)
	add	t6, t6, a4
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (t6)
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, s8
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	flw	ft6, 0(a0)
	add	a6, a6, a4
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a6)
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, s8
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	flw	ft6, 0(a0)
	add	t2, t2, a4
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (t2)
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, s8
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	flw	ft6, 0(a0)
	add	t1, t1, a4
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (t1)
	#NO_APP
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, s8
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	flw	ft6, 0(a0)
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v3, v2, v1
	#NO_APP
	add	a4, a4, a7
	#APP
	vse32.v	v3, (a4)
	#NO_APP
	addi	a0, a0, 4
	addi	a1, s2, 128
	addi	s9, s9, 400
	bne	a0, a1, .LBB0_5
# %bb.6:
	ld	ra, 136(sp)                     # 8-byte Folded Reload
	ld	s0, 128(sp)                     # 8-byte Folded Reload
	ld	s1, 120(sp)                     # 8-byte Folded Reload
	ld	s2, 112(sp)                     # 8-byte Folded Reload
	ld	s3, 104(sp)                     # 8-byte Folded Reload
	ld	s4, 96(sp)                      # 8-byte Folded Reload
	ld	s5, 88(sp)                      # 8-byte Folded Reload
	ld	s6, 80(sp)                      # 8-byte Folded Reload
	ld	s7, 72(sp)                      # 8-byte Folded Reload
	ld	s8, 64(sp)                      # 8-byte Folded Reload
	ld	s9, 56(sp)                      # 8-byte Folded Reload
	ld	s10, 48(sp)                     # 8-byte Folded Reload
	ld	s11, 40(sp)                     # 8-byte Folded Reload
	addi	sp, sp, 144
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
