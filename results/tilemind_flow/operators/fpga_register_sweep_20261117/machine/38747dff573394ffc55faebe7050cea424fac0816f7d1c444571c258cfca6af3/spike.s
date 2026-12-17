	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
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
	.quad	0x3ee4f8b588e368f1              # double 1.0000000000000001E-5
	.section	.text.kernel,"ax",@progbits
	.globl	kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
# %bb.0:
	addi	sp, sp, -80
	sd	ra, 72(sp)                      # 8-byte Folded Spill
	sd	s0, 64(sp)                      # 8-byte Folded Spill
	sd	s1, 56(sp)                      # 8-byte Folded Spill
	sd	s2, 48(sp)                      # 8-byte Folded Spill
	sd	s3, 40(sp)                      # 8-byte Folded Spill
	sd	s4, 32(sp)                      # 8-byte Folded Spill
	fsd	fs0, 24(sp)                     # 8-byte Folded Spill
	fsd	fs1, 16(sp)                     # 8-byte Folded Spill
	fsd	fs2, 8(sp)                      # 8-byte Folded Spill
	fsd	fs3, 0(sp)                      # 8-byte Folded Spill
	li	a1, 64
	fmv.w.x	fa5, zero
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(bn_sqsum)
.Lpcrel_hi1:
	auipc	a2, %pcrel_hi(bn_sum)
.Lpcrel_hi2:
	auipc	a3, %pcrel_hi(I)
	#APP
	vsetvli	zero, a1, e32, m1, ta, ma
	#NO_APP
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi1)
	addi	a3, a3, %pcrel_lo(.Lpcrel_hi2)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a4, a0, 256
	addi	a5, a0, 512
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, a0, 768
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	addi	a5, a0, 1024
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
	addi	a5, a0, 1536
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, a0, 1792
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	addi	a5, a2, 256
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, a2, 512
	#APP
	vsetvli	zero, a1, e32, m1, ta, ma
	#NO_APP
	addi	a1, a2, 768
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	addi	a5, a2, 1024
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, a2, 1280
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	addi	a1, a2, 1536
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	addi	a5, a2, 1792
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	li	a1, 32
	li	a4, 1
	slli	a4, a4, 11
	add	a5, a2, a4
.LBB0_1:                                # =>This Inner Loop Header: Depth=1
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	flw	fa5, 0(a2)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	#APP
	vsetvli	zero, a1, e32, m1, ta, ma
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
	fsw	fa5, 0(a2)
	addi	a2, a2, 4
	addi	a3, a3, 4
	bne	a2, a5, .LBB0_1
# %bb.2:
	li	t0, 64
.Lpcrel_hi3:
	auipc	a1, %pcrel_hi(bn_sum)
	lui	a2, 249856
.Lpcrel_hi4:
	auipc	a3, %pcrel_hi(bn_mean)
.Lpcrel_hi5:
	auipc	a4, %pcrel_hi(.LCPI0_0)
.Lpcrel_hi6:
	auipc	s1, %pcrel_hi(running_mean)
	#APP
	vsetvli	zero, t0, e32, m1, ta, ma
	#NO_APP
	addi	a5, a1, %pcrel_lo(.Lpcrel_hi3)
	fmv.w.x	fa5, a2
	addi	s0, a3, %pcrel_lo(.Lpcrel_hi4)
	flw	fs0, %pcrel_lo(.Lpcrel_hi5)(a4)
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	addi	a3, a5, 256
	addi	a1, s0, 256
	addi	a4, a5, 512
	addi	t3, s0, 512
	addi	a2, a5, 768
	addi	a7, s0, 768
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (s0)
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a3, a5, 1024
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addi	a6, s0, 1024
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (t3)
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a5, 1280
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a7)
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	t1, s0, 1280
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a6)
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a5, 1536
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (t1)
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	t2, s0, 1536
	addi	a2, a5, 1792
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (t2)
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
.Lpcrel_hi7:
	auipc	a2, %pcrel_hi(.LCPI0_1)
	addi	a4, s1, %pcrel_lo(.Lpcrel_hi6)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	flw	fs1, %pcrel_lo(.Lpcrel_hi7)(a2)
	addi	a3, s0, 1792
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a3)
	#NO_APP
	#APP
	vsetvli	zero, t0, e32, m1, ta, ma
	#NO_APP
	addi	s1, a4, 256
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	#APP
	vle32.v	v2, (a4)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmv.v.f	v1, fs1
	#NO_APP
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	#APP
	vfmul.vv	v4, v1, v2
	#NO_APP
	#APP
	vfadd.vv	v1, v3, v4
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	#APP
	vle32.v	v2, (s1)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmv.v.f	v1, fs1
	#NO_APP
	#APP
	vle32.v	v2, (a1)
	#NO_APP
.Lpcrel_hi8:
	auipc	a1, %pcrel_hi(I)
	#APP
	vfmul.vv	v4, v1, v2
	#NO_APP
	#APP
	vfadd.vv	v1, v3, v4
	#NO_APP
	#APP
	vse32.v	v1, (s1)
	#NO_APP
	addi	a2, a4, 512
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmv.v.f	v1, fs1
	#NO_APP
	#APP
	vle32.v	v2, (t3)
	#NO_APP
	addi	a5, a4, 768
	#APP
	vfmul.vv	v4, v1, v2
	#NO_APP
	#APP
	vfadd.vv	v1, v3, v4
	#NO_APP
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, 1024
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	#APP
	vle32.v	v2, (a5)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmv.v.f	v1, fs1
	#NO_APP
	#APP
	vle32.v	v2, (a7)
	#NO_APP
	addi	s1, a4, 1280
	#APP
	vfmul.vv	v4, v1, v2
	#NO_APP
	#APP
	vfadd.vv	v1, v3, v4
	#NO_APP
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	addi	a5, a4, 1536
	addi	a4, a4, 1792
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmv.v.f	v1, fs1
	#NO_APP
	#APP
	vle32.v	v2, (a6)
	#NO_APP
	#APP
	vfmul.vv	v4, v1, v2
	#NO_APP
	#APP
	vfadd.vv	v1, v3, v4
	#NO_APP
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	#APP
	vle32.v	v2, (s1)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmv.v.f	v1, fs1
	#NO_APP
	#APP
	vle32.v	v2, (t1)
	#NO_APP
	#APP
	vfmul.vv	v4, v1, v2
	#NO_APP
	#APP
	vfadd.vv	v1, v3, v4
	#NO_APP
	#APP
	vse32.v	v1, (s1)
	#NO_APP
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	#APP
	vle32.v	v2, (a5)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmv.v.f	v1, fs1
	#NO_APP
	#APP
	vle32.v	v2, (t2)
	#NO_APP
	#APP
	vfmul.vv	v4, v1, v2
	#NO_APP
	#APP
	vfadd.vv	v1, v3, v4
	#NO_APP
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	#APP
	vle32.v	v2, (a4)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmv.v.f	v1, fs1
	#NO_APP
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	#APP
	vfmul.vv	v4, v1, v2
	#NO_APP
	#APP
	vfadd.vv	v1, v3, v4
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a2, a1, %pcrel_lo(.Lpcrel_hi8)
	li	a3, 32
	li	a4, 1
	slli	a4, a4, 11
	mv	a5, s0
.LBB0_3:                                # =>This Inner Loop Header: Depth=1
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	flw	fa5, 0(a0)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	#APP
	vsetvli	zero, a3, e32, m1, ta, ma
	#NO_APP
	#APP
	vlse32.v	v1, (a2), a4
	#NO_APP
	flw	fa5, 0(a5)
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
	add	a1, s0, a4
	addi	a2, a2, 4
	addi	a5, a5, 4
	fsw	fa5, 0(a0)
	addi	a0, a0, 4
	bne	a5, a1, .LBB0_3
# %bb.4:
	li	a1, 64
.Lpcrel_hi9:
	auipc	a0, %pcrel_hi(bn_sqsum)
	lui	a2, 249856
	#APP
	vsetvli	zero, a1, e32, m1, ta, ma
	#NO_APP
.Lpcrel_hi10:
	auipc	a1, %pcrel_hi(bn_var)
	fmv.w.x	fa5, a2
.Lpcrel_hi12:
	auipc	a2, %pcrel_hi(.LCPI0_2)
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi9)
	addi	s0, a1, %pcrel_lo(.Lpcrel_hi10)
	fld	fs2, %pcrel_lo(.Lpcrel_hi12)(a2)
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a1, a0, 256
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (s0)
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 256
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	addi	a1, a0, 512
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 512
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	addi	a1, a0, 768
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 768
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	addi	a1, a0, 1024
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 1024
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	addi	a1, a0, 1280
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 1280
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	addi	a1, a0, 1536
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 1536
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a1)
	#NO_APP
.Lpcrel_hi11:
	auipc	a1, %pcrel_hi(invstd)
	addi	s1, a1, %pcrel_lo(.Lpcrel_hi11)
	addi	a0, a0, 1792
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 1792
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	lui	a0, 260096
	fmv.w.x	fs3, a0
	addi	s2, s1, 2047
	addi	s2, s2, 1
.LBB0_5:                                # =>This Inner Loop Header: Depth=1
	flw	fa5, 0(s0)
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs2
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a0, fa0, fa0
	beqz	a0, .LBB0_7
# %bb.6:                                #   in Loop: Header=BB0_5 Depth=1
	fdiv.s	fa5, fs3, fa0
	fsw	fa5, 0(s1)
	addi	s1, s1, 4
	addi	s0, s0, 4
	bne	s1, s2, .LBB0_5
	j	.LBB0_8
.LBB0_7:                                #   in Loop: Header=BB0_5 Depth=1
	fmv.s	fa0, fa5
	call	sqrtf
	fdiv.s	fa5, fs3, fa0
	fsw	fa5, 0(s1)
	addi	s1, s1, 4
	addi	s0, s0, 4
	bne	s1, s2, .LBB0_5
.LBB0_8:
	li	a6, 64
.Lpcrel_hi13:
	auipc	s0, %pcrel_hi(I)
.Lpcrel_hi14:
	auipc	a1, %pcrel_hi(bn_mean)
.Lpcrel_hi15:
	auipc	a2, %pcrel_hi(invstd)
.Lpcrel_hi16:
	auipc	a3, %pcrel_hi(Xnorm)
.Lpcrel_hi17:
	auipc	s1, %pcrel_hi(bn_gamma)
.Lpcrel_hi18:
	auipc	a5, %pcrel_hi(bn_beta)
.Lpcrel_hi19:
	auipc	a0, %pcrel_hi(Y)
.Lpcrel_hi22:
	auipc	a4, %pcrel_hi(.LCPI0_3)
	#APP
	vsetvli	zero, a6, e32, m1, ta, ma
	#NO_APP
	addi	a7, s0, %pcrel_lo(.Lpcrel_hi13)
	addi	a1, a1, %pcrel_lo(.Lpcrel_hi14)
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi15)
	addi	s4, a3, %pcrel_lo(.Lpcrel_hi16)
	addi	a3, s1, %pcrel_lo(.Lpcrel_hi17)
	addi	s0, a5, %pcrel_lo(.Lpcrel_hi18)
	addi	s2, a0, %pcrel_lo(.Lpcrel_hi19)
	flw	fa5, %pcrel_lo(.Lpcrel_hi22)(a4)
	#APP
	vle32.v	v1, (a7)
	#NO_APP
	addi	a5, a7, 256
	addi	s1, a1, 256
	addi	a4, a2, 256
	addi	s3, s4, 256
	addi	a0, a7, 512
	addi	t1, a1, 512
	addi	t2, a2, 512
	addi	t5, s4, 512
	#APP
	vle32.v	v2, (a1)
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
	vse32.v	v2, (s4)
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	addi	a5, a7, 768
	#APP
	vle32.v	v2, (s1)
	#NO_APP
	addi	s1, a1, 768
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addi	t3, a2, 768
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (s3)
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	t0, s4, 768
	#APP
	vle32.v	v2, (t1)
	#NO_APP
	addi	a0, a7, 1024
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (t2)
	#NO_APP
	addi	a4, a1, 1024
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (t5)
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	addi	a5, a2, 1024
	#APP
	vle32.v	v2, (s1)
	#NO_APP
	addi	t1, s4, 1024
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (t3)
	#NO_APP
	addi	s1, a7, 1280
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (t0)
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a1, 1280
	#APP
	vle32.v	v2, (a4)
	#NO_APP
	addi	a4, a2, 1280
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	addi	t2, s4, 1280
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (t1)
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	a5, a7, 1536
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	addi	a0, a1, 1536
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addi	a4, a2, 1536
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (t2)
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	addi	t3, s4, 1536
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	addi	a0, a7, 1792
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addi	a4, a1, 1792
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (t3)
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 1792
	#APP
	vle32.v	v2, (a4)
	#NO_APP
	addi	t4, s4, 1792
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 256
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (t4)
	#NO_APP
	#APP
	vsetvli	zero, a6, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	#APP
	vle32.v	v2, (s4)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (s2)
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
.Lpcrel_hi20:
	auipc	t6, %pcrel_hi(running_var)
	#APP
	vle32.v	v2, (s3)
	#NO_APP
	addi	a0, s0, 256
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s2, 256
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (a0)
	#NO_APP
	addi	a0, a3, 512
	#APP
	vle32.v	v1, (a0)
	#NO_APP
.Lpcrel_hi21:
	auipc	a4, %pcrel_hi(bn_var)
	#APP
	vle32.v	v2, (t5)
	#NO_APP
	addi	a0, s0, 512
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s2, 512
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (a0)
	#NO_APP
	addi	a0, a3, 768
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	li	t5, 1
	addi	s1, t6, %pcrel_lo(.Lpcrel_hi20)
	addi	a4, a4, %pcrel_lo(.Lpcrel_hi21)
	#APP
	vle32.v	v2, (t0)
	#NO_APP
	addi	a0, s0, 768
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s2, 768
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (a0)
	#NO_APP
	addi	a0, a3, 1024
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 1024
	#APP
	vle32.v	v2, (t1)
	#NO_APP
	addi	a5, s2, 1024
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 1280
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (a5)
	#NO_APP
	addi	a5, s0, 1280
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s2, 1280
	#APP
	vle32.v	v2, (t2)
	#NO_APP
	addi	t0, a3, 1536
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	addi	a5, s0, 1536
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (a0)
	#NO_APP
	addi	a0, s2, 1536
	#APP
	vle32.v	v1, (t0)
	#NO_APP
	addi	t0, a3, 1792
	#APP
	vle32.v	v2, (t3)
	#NO_APP
	addi	t1, s0, 1792
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	addi	a5, s2, 1792
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (a0)
	#NO_APP
	addi	a0, s1, 256
	#APP
	vle32.v	v1, (t0)
	#NO_APP
	addi	t0, a4, 256
	#APP
	vle32.v	v2, (t4)
	#NO_APP
	addi	t2, s1, 512
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (t1)
	#NO_APP
	addi	t1, a4, 512
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (a5)
	#NO_APP
	addi	t3, s1, 768
	#APP
	vsetvli	zero, a6, e32, m1, ta, ma
	#NO_APP
	addi	a6, a4, 768
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	#APP
	vle32.v	v2, (s1)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmv.v.f	v1, fs1
	#NO_APP
	#APP
	vle32.v	v2, (a4)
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
	vse32.v	v1, (s1)
	#NO_APP
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmv.v.f	v1, fs1
	#NO_APP
	#APP
	vle32.v	v2, (t0)
	#NO_APP
	addi	t4, s1, 1024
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
	vse32.v	v1, (a0)
	#NO_APP
	addi	t0, a4, 1024
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	#APP
	vle32.v	v2, (t2)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmv.v.f	v1, fs1
	#NO_APP
	#APP
	vle32.v	v2, (t1)
	#NO_APP
	addi	a0, s1, 1280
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
	vse32.v	v1, (t2)
	#NO_APP
	addi	t1, a4, 1280
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	#APP
	vle32.v	v2, (t3)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmv.v.f	v1, fs1
	#NO_APP
	#APP
	vle32.v	v2, (a6)
	#NO_APP
	addi	a5, s1, 1536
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
	vse32.v	v1, (t3)
	#NO_APP
	addi	a6, a4, 1536
	addi	s1, s1, 1792
	addi	a4, a4, 1792
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	#APP
	vle32.v	v2, (t4)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmv.v.f	v1, fs1
	#NO_APP
	#APP
	vle32.v	v2, (t0)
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
	vse32.v	v1, (t4)
	#NO_APP
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmv.v.f	v1, fs1
	#NO_APP
	#APP
	vle32.v	v2, (t1)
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
	vse32.v	v1, (a0)
	#NO_APP
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	#APP
	vle32.v	v2, (a5)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmv.v.f	v1, fs1
	#NO_APP
	#APP
	vle32.v	v2, (a6)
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
	vse32.v	v1, (a5)
	#NO_APP
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	#APP
	vle32.v	v2, (s1)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmv.v.f	v1, fs1
	#NO_APP
	#APP
	vle32.v	v2, (a4)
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
	vse32.v	v1, (s1)
	#NO_APP
	slli	t5, t5, 11
	#APP
	vsetivli	zero, 31, e32, m1, ta, ma
	#NO_APP
	add	a5, s2, t5
	add	a0, s4, t5
	add	a7, a7, t5
	mv	a4, s0
.LBB0_9:                                # =>This Inner Loop Header: Depth=1
	#APP
	vlse32.v	v1, (a7), t5
	#NO_APP
	flw	fa5, 0(a1)
	addi	a1, a1, 4
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a2)
	addi	a2, a2, 4
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(a3)
	addi	a3, a3, 4
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a4)
	addi	a4, a4, 4
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a0), t5
	#NO_APP
	#APP
	vsse32.v	v4, (a5), t5
	#NO_APP
	addi	a5, a5, 4
	addi	a0, a0, 4
	add	s1, s0, t5
	addi	a7, a7, 4
	bne	a4, s1, .LBB0_9
# %bb.10:
	ld	ra, 72(sp)                      # 8-byte Folded Reload
	ld	s0, 64(sp)                      # 8-byte Folded Reload
	ld	s1, 56(sp)                      # 8-byte Folded Reload
	ld	s2, 48(sp)                      # 8-byte Folded Reload
	ld	s3, 40(sp)                      # 8-byte Folded Reload
	ld	s4, 32(sp)                      # 8-byte Folded Reload
	fld	fs0, 24(sp)                     # 8-byte Folded Reload
	fld	fs1, 16(sp)                     # 8-byte Folded Reload
	fld	fs2, 8(sp)                      # 8-byte Folded Reload
	fld	fs3, 0(sp)                      # 8-byte Folded Reload
	addi	sp, sp, 80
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
