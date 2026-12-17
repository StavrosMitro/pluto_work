	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_c2p0_zicsr2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zve32f1p0_zve32x1p0_zve64f1p0_zve64x1p0_zvl32b1p0_zvl64b1p0"
	.file	"source.c"
	.section	.rodata.cst4,"aM",@progbits,4
	.p2align	2, 0x0                          # -- Begin function kernel
.LCPI0_0:
	.word	0x3f666666                      # float 0.899999976
.LCPI0_1:
	.word	0x3dcccccd                      # float 0.100000001
.LCPI0_3:
	.word	0x3f842108                      # float 1.03225803
	.section	.rodata.cst8,"aM",@progbits,8
	.p2align	3, 0x0
.LCPI0_2:
	.quad	4532020583610935537             # 0x3ee4f8b588e368f1
	.section	.text.kernel,"ax",@progbits
	.globl	kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
# %bb.0:
	addi	sp, sp, -64
	sd	ra, 56(sp)                      # 8-byte Folded Spill
	sd	s0, 48(sp)                      # 8-byte Folded Spill
	sd	s1, 40(sp)                      # 8-byte Folded Spill
	sd	s2, 32(sp)                      # 8-byte Folded Spill
	sd	s3, 24(sp)                      # 8-byte Folded Spill
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	fmv.w.x	fa5, zero
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(bn_sqsum)
.Lpcrel_hi1:
	auipc	a1, %pcrel_hi(bn_sum)
.Lpcrel_hi2:
	auipc	a2, %pcrel_hi(I)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	s1, a1, %pcrel_lo(.Lpcrel_hi1)
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi2)
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	addi	a3, a0, 64
	addi	a4, a0, 128
	addi	a5, a0, 192
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 256
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, a0, 320
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	addi	a5, a0, 384
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 448
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, a0, 512
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	addi	a5, a0, 576
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 640
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, a0, 704
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	addi	a5, a0, 768
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 832
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, a0, 896
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	addi	a5, a0, 960
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 1024
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, a0, 1088
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	addi	a5, a0, 1152
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 1216
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, a0, 1280
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	addi	a5, a0, 1344
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 1408
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, a0, 1472
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	addi	a5, a0, 1536
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 1600
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, a0, 1664
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	addi	a5, a0, 1728
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 1792
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, a0, 1856
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	addi	a5, a0, 1920
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 1984
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, s1, 64
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	addi	a5, s1, 128
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, s1, 192
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (s1)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, s1, 256
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	addi	a5, s1, 320
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, s1, 384
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, s1, 448
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	addi	a5, s1, 512
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, s1, 576
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, s1, 640
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	addi	a5, s1, 704
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, s1, 768
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, s1, 832
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	addi	a5, s1, 896
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, s1, 960
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, s1, 1024
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	addi	a5, s1, 1088
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, s1, 1152
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, s1, 1216
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	addi	a5, s1, 1280
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, s1, 1344
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, s1, 1408
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	addi	a5, s1, 1472
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, s1, 1536
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, s1, 1600
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	addi	a5, s1, 1664
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, s1, 1728
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, s1, 1792
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	addi	a5, s1, 1856
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, s1, 1920
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, s1, 1984
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	lui	a3, 8
	add	a3, a3, a2
	li	a4, 1
	slli	a4, a4, 11
	mv	a5, s1
.LBB0_1:                                # =>This Inner Loop Header: Depth=1
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	flw	fa5, 0(a5)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	#APP
	vlse32.v	v1, (a2), a4
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a3), a4
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	addi	a3, a3, 4
	fsw	fa5, 0(a5)
	addi	a5, a5, 4
	add	a1, s1, a4
	addi	a2, a2, 4
	bne	a5, a1, .LBB0_1
# %bb.2:
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a1, -16
.Lpcrel_hi3:
	auipc	a2, %pcrel_hi(bn_mean)
.Lpcrel_hi4:
	auipc	a3, %pcrel_hi(bn_sum)
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi3)
	addi	a3, a3, %pcrel_lo(.Lpcrel_hi4)
	lui	a4, 249856
	fmv.w.x	fa5, a4
	li	a4, 496
.LBB0_3:                                # =>This Inner Loop Header: Depth=1
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a2)
	#NO_APP
	addi	a1, a1, 16
	addi	a2, a2, 64
	addi	a3, a3, 64
	bltu	a1, a4, .LBB0_3
# %bb.4:
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a1, -16
.Lpcrel_hi5:
	auipc	a2, %pcrel_hi(bn_mean)
.Lpcrel_hi7:
	auipc	a3, %pcrel_hi(.LCPI0_0)
.Lpcrel_hi8:
	auipc	a4, %pcrel_hi(.LCPI0_1)
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi5)
	flw	fa4, %pcrel_lo(.Lpcrel_hi7)(a3)
	flw	fa3, %pcrel_lo(.Lpcrel_hi8)(a4)
.Lpcrel_hi6:
	auipc	a3, %pcrel_hi(running_mean)
	addi	a3, a3, %pcrel_lo(.Lpcrel_hi6)
	li	a4, 496
.LBB0_5:                                # =>This Inner Loop Header: Depth=1
	#APP
	vfmv.v.f	v1, fa4
	#NO_APP
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmv.v.f	v1, fa3
	#NO_APP
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	#APP
	vfmul.vv	v4, v1, v2
	#NO_APP
	#APP
	vfadd.vv	v1, v3, v4
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a1, a1, 16
	addi	a2, a2, 64
	addi	a3, a3, 64
	bltu	a1, a4, .LBB0_5
# %bb.6:
.Lpcrel_hi9:
	auipc	a1, %pcrel_hi(I)
	lui	a4, 8
.Lpcrel_hi10:
	auipc	a2, %pcrel_hi(bn_mean)
	li	a3, 1
	addi	a1, a1, %pcrel_lo(.Lpcrel_hi9)
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi10)
	slli	a3, a3, 11
	add	a4, a4, a1
	add	a5, a2, a3
.LBB0_7:                                # =>This Inner Loop Header: Depth=1
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	flw	fa5, 0(a0)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	#APP
	vlse32.v	v1, (a1), a3
	#NO_APP
	flw	fa5, 0(a2)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmul.vv	v1, v3, v3
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a4), a3
	#NO_APP
	flw	fa5, 0(a2)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmul.vv	v1, v3, v3
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	addi	a4, a4, 4
	addi	a2, a2, 4
	fsw	fa5, 0(a0)
	addi	a0, a0, 4
	addi	a1, a1, 4
	bne	a2, a5, .LBB0_7
# %bb.8:
	fsw	fa3, 12(sp)                     # 4-byte Folded Spill
	fsw	fa4, 16(sp)                     # 4-byte Folded Spill
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a0, -16
.Lpcrel_hi11:
	auipc	a1, %pcrel_hi(bn_var)
.Lpcrel_hi12:
	auipc	a2, %pcrel_hi(bn_sqsum)
	addi	a1, a1, %pcrel_lo(.Lpcrel_hi11)
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi12)
	lui	a3, 249856
	fmv.w.x	fa5, a3
	li	a3, 496
.LBB0_9:                                # =>This Inner Loop Header: Depth=1
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	addi	a0, a0, 16
	addi	a1, a1, 64
	addi	a2, a2, 64
	bltu	a0, a3, .LBB0_9
# %bb.10:
.Lpcrel_hi13:
	auipc	a0, %pcrel_hi(invstd)
.Lpcrel_hi14:
	auipc	a1, %pcrel_hi(bn_var)
.Lpcrel_hi15:
	auipc	a2, %pcrel_hi(.LCPI0_2)
	addi	s1, a0, %pcrel_lo(.Lpcrel_hi13)
	addi	s0, a1, %pcrel_lo(.Lpcrel_hi14)
	ld	s2, %pcrel_lo(.Lpcrel_hi15)(a2)
	lui	a0, 260096
	fmv.w.x	fa5, a0
	fsw	fa5, 20(sp)                     # 4-byte Folded Spill
	addi	s3, s1, 2047
	addi	s3, s3, 1
.LBB0_11:                               # =>This Inner Loop Header: Depth=1
	lw	a0, 0(s0)
	call	__extendsfdf2
	mv	a1, s2
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_13
# %bb.12:                               #   in Loop: Header=BB0_11 Depth=1
	flw	fa4, 20(sp)                     # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 0(s1)
	addi	s1, s1, 4
	addi	s0, s0, 4
	bne	s1, s3, .LBB0_11
	j	.LBB0_14
.LBB0_13:                               #   in Loop: Header=BB0_11 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	flw	fa4, 20(sp)                     # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 0(s1)
	addi	s1, s1, 4
	addi	s0, s0, 4
	bne	s1, s3, .LBB0_11
.LBB0_14:
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a0, -16
.Lpcrel_hi16:
	auipc	a1, %pcrel_hi(Xnorm)
.Lpcrel_hi17:
	auipc	a2, %pcrel_hi(invstd)
.Lpcrel_hi18:
	auipc	a3, %pcrel_hi(bn_mean)
	addi	a1, a1, %pcrel_lo(.Lpcrel_hi16)
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi17)
	addi	a3, a3, %pcrel_lo(.Lpcrel_hi18)
.Lpcrel_hi19:
	auipc	a4, %pcrel_hi(I)
	addi	a4, a4, %pcrel_lo(.Lpcrel_hi19)
	li	a5, 496
.LBB0_15:                               # =>This Inner Loop Header: Depth=1
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addi	a0, a0, 16
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	addi	a1, a1, 64
	addi	a2, a2, 64
	addi	a3, a3, 64
	addi	a4, a4, 64
	bltu	a0, a5, .LBB0_15
# %bb.16:
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a0, -16
.Lpcrel_hi20:
	auipc	a1, %pcrel_hi(Y)
.Lpcrel_hi21:
	auipc	a2, %pcrel_hi(bn_beta)
.Lpcrel_hi22:
	auipc	a3, %pcrel_hi(Xnorm)
	addi	a1, a1, %pcrel_lo(.Lpcrel_hi20)
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi21)
	addi	a3, a3, %pcrel_lo(.Lpcrel_hi22)
.Lpcrel_hi23:
	auipc	a4, %pcrel_hi(bn_gamma)
	addi	a4, a4, %pcrel_lo(.Lpcrel_hi23)
	li	a5, 496
	flw	fa4, 16(sp)                     # 4-byte Folded Reload
	flw	fa3, 12(sp)                     # 4-byte Folded Reload
.LBB0_17:                               # =>This Inner Loop Header: Depth=1
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addi	a0, a0, 16
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	addi	a1, a1, 64
	addi	a2, a2, 64
	addi	a3, a3, 64
	addi	a4, a4, 64
	bltu	a0, a5, .LBB0_17
# %bb.18:
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a0, -16
.Lpcrel_hi24:
	auipc	a1, %pcrel_hi(bn_var)
.Lpcrel_hi26:
	auipc	a2, %pcrel_hi(.LCPI0_3)
	addi	a1, a1, %pcrel_lo(.Lpcrel_hi24)
	flw	fa5, %pcrel_lo(.Lpcrel_hi26)(a2)
.Lpcrel_hi25:
	auipc	a2, %pcrel_hi(running_var)
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi25)
	li	a3, 496
.LBB0_19:                               # =>This Inner Loop Header: Depth=1
	#APP
	vfmv.v.f	v1, fa4
	#NO_APP
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmv.v.f	v1, fa3
	#NO_APP
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	#APP
	vfmv.v.f	v4, fa5
	#NO_APP
	#APP
	vfmul.vv	v5, v2, v4
	#NO_APP
	#APP
	vfmul.vv	v2, v1, v5
	#NO_APP
	#APP
	vfadd.vv	v1, v3, v2
	#NO_APP
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	addi	a0, a0, 16
	addi	a1, a1, 64
	addi	a2, a2, 64
	bltu	a0, a3, .LBB0_19
# %bb.20:
	li	a0, 0
.Lpcrel_hi27:
	auipc	a1, %pcrel_hi(bn_mean)
.Lpcrel_hi28:
	auipc	s0, %pcrel_hi(invstd)
.Lpcrel_hi29:
	auipc	a3, %pcrel_hi(bn_gamma)
.Lpcrel_hi30:
	auipc	a4, %pcrel_hi(bn_beta)
.Lpcrel_hi31:
	auipc	a5, %pcrel_hi(I)
	li	t1, 1
.Lpcrel_hi32:
	auipc	s1, %pcrel_hi(Xnorm)
.Lpcrel_hi33:
	auipc	a2, %pcrel_hi(Y)
	li	t2, 17
	addi	a6, a1, %pcrel_lo(.Lpcrel_hi27)
	addi	a7, s0, %pcrel_lo(.Lpcrel_hi28)
	addi	t0, a3, %pcrel_lo(.Lpcrel_hi29)
	addi	t3, a4, %pcrel_lo(.Lpcrel_hi30)
	addi	t4, a5, %pcrel_lo(.Lpcrel_hi31)
	slli	s0, t1, 11
	addi	t1, s1, %pcrel_lo(.Lpcrel_hi32)
	addi	t5, a2, %pcrel_lo(.Lpcrel_hi33)
	slli	t2, t2, 11
.LBB0_21:                               # =>This Inner Loop Header: Depth=1
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	add	t6, a6, a0
	add	a4, t4, a0
	add	a5, a4, s0
	#APP
	vlse32.v	v1, (a5), s0
	#NO_APP
	flw	fa5, 0(t6)
	add	s2, a7, a0
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(s2)
	add	a1, t0, a0
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(a1)
	add	a2, t3, a0
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a2)
	add	a5, t1, a0
	add	s1, t5, a0
	add	a3, a5, s0
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a3), s0
	#NO_APP
	add	a3, s1, s0
	add	a4, a4, t2
	#APP
	vsse32.v	v4, (a3), s0
	#NO_APP
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	#APP
	vlse32.v	v1, (a4), s0
	#NO_APP
	flw	fa5, 0(t6)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(s2)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a2)
	add	a5, a5, t2
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a5), s0
	#NO_APP
	add	s1, s1, t2
	#APP
	vsse32.v	v4, (s1), s0
	#NO_APP
	addi	a0, a0, 4
	bne	a0, s0, .LBB0_21
# %bb.22:
	ld	ra, 56(sp)                      # 8-byte Folded Reload
	ld	s0, 48(sp)                      # 8-byte Folded Reload
	ld	s1, 40(sp)                      # 8-byte Folded Reload
	ld	s2, 32(sp)                      # 8-byte Folded Reload
	ld	s3, 24(sp)                      # 8-byte Folded Reload
	addi	sp, sp, 64
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.type	bn_sqsum,@object                # @bn_sqsum
	.section	.bss.bn_sqsum,"aw",@nobits
	.globl	bn_sqsum
	.p2align	2, 0x0
bn_sqsum:
	.zero	2048
	.size	bn_sqsum, 2048

	.type	bn_sum,@object                  # @bn_sum
	.section	.bss.bn_sum,"aw",@nobits
	.globl	bn_sum
	.p2align	2, 0x0
bn_sum:
	.zero	2048
	.size	bn_sum, 2048

	.type	I,@object                       # @I
	.section	.bss.I,"aw",@nobits
	.globl	I
	.p2align	2, 0x0
I:
	.zero	65536
	.size	I, 65536

	.type	bn_mean,@object                 # @bn_mean
	.section	.bss.bn_mean,"aw",@nobits
	.globl	bn_mean
	.p2align	2, 0x0
bn_mean:
	.zero	2048
	.size	bn_mean, 2048

	.type	running_mean,@object            # @running_mean
	.section	.bss.running_mean,"aw",@nobits
	.globl	running_mean
	.p2align	2, 0x0
running_mean:
	.zero	2048
	.size	running_mean, 2048

	.type	bn_var,@object                  # @bn_var
	.section	.bss.bn_var,"aw",@nobits
	.globl	bn_var
	.p2align	2, 0x0
bn_var:
	.zero	2048
	.size	bn_var, 2048

	.type	invstd,@object                  # @invstd
	.section	.bss.invstd,"aw",@nobits
	.globl	invstd
	.p2align	2, 0x0
invstd:
	.zero	2048
	.size	invstd, 2048

	.type	Xnorm,@object                   # @Xnorm
	.section	.bss.Xnorm,"aw",@nobits
	.globl	Xnorm
	.p2align	2, 0x0
Xnorm:
	.zero	65536
	.size	Xnorm, 65536

	.type	bn_gamma,@object                # @bn_gamma
	.section	.bss.bn_gamma,"aw",@nobits
	.globl	bn_gamma
	.p2align	2, 0x0
bn_gamma:
	.zero	2048
	.size	bn_gamma, 2048

	.type	bn_beta,@object                 # @bn_beta
	.section	.bss.bn_beta,"aw",@nobits
	.globl	bn_beta
	.p2align	2, 0x0
bn_beta:
	.zero	2048
	.size	bn_beta, 2048

	.type	Y,@object                       # @Y
	.section	.bss.Y,"aw",@nobits
	.globl	Y
	.p2align	2, 0x0
Y:
	.zero	65536
	.size	Y, 65536

	.type	running_var,@object             # @running_var
	.section	.bss.running_var,"aw",@nobits
	.globl	running_var
	.p2align	2, 0x0
running_var:
	.zero	2048
	.size	running_var, 2048

	.type	DY,@object                      # @DY
	.section	.bss.DY,"aw",@nobits
	.globl	DY
	.p2align	2, 0x0
DY:
	.zero	65536
	.size	DY, 65536

	.type	DX,@object                      # @DX
	.section	.bss.DX,"aw",@nobits
	.globl	DX
	.p2align	2, 0x0
DX:
	.zero	65536
	.size	DX, 65536

	.type	DXnorm,@object                  # @DXnorm
	.section	.bss.DXnorm,"aw",@nobits
	.globl	DXnorm
	.p2align	2, 0x0
DXnorm:
	.zero	65536
	.size	DXnorm, 65536

	.type	DG,@object                      # @DG
	.section	.bss.DG,"aw",@nobits
	.globl	DG
	.p2align	2, 0x0
DG:
	.zero	2048
	.size	DG, 2048

	.type	DB,@object                      # @DB
	.section	.bss.DB,"aw",@nobits
	.globl	DB
	.p2align	2, 0x0
DB:
	.zero	2048
	.size	DB, 2048

	.type	S1,@object                      # @S1
	.section	.bss.S1,"aw",@nobits
	.globl	S1
	.p2align	2, 0x0
S1:
	.zero	2048
	.size	S1, 2048

	.type	S2,@object                      # @S2
	.section	.bss.S2,"aw",@nobits
	.globl	S2
	.p2align	2, 0x0
S2:
	.zero	2048
	.size	S2, 2048

	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
	.addrsig_sym bn_sqsum
	.addrsig_sym bn_sum
	.addrsig_sym I
	.addrsig_sym bn_mean
	.addrsig_sym running_mean
	.addrsig_sym bn_var
	.addrsig_sym invstd
	.addrsig_sym Xnorm
	.addrsig_sym bn_gamma
	.addrsig_sym bn_beta
	.addrsig_sym Y
	.addrsig_sym running_var
