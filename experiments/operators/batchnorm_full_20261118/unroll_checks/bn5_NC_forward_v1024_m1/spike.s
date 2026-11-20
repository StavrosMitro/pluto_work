	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"kernel.c"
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
	addi	sp, sp, -128
	sd	ra, 120(sp)                     # 8-byte Folded Spill
	sd	s0, 112(sp)                     # 8-byte Folded Spill
	sd	s1, 104(sp)                     # 8-byte Folded Spill
	sd	s2, 96(sp)                      # 8-byte Folded Spill
	sd	s3, 88(sp)                      # 8-byte Folded Spill
	sd	s4, 80(sp)                      # 8-byte Folded Spill
	sd	s5, 72(sp)                      # 8-byte Folded Spill
	sd	s6, 64(sp)                      # 8-byte Folded Spill
	sd	s7, 56(sp)                      # 8-byte Folded Spill
	sd	s8, 48(sp)                      # 8-byte Folded Spill
	sd	s9, 40(sp)                      # 8-byte Folded Spill
	sd	s10, 32(sp)                     # 8-byte Folded Spill
	sd	s11, 24(sp)                     # 8-byte Folded Spill
	mv	t0, a5
	li	t4, 0
	ld	s7, 152(sp)
	ld	t2, 144(sp)
	ld	t3, 136(sp)
	ld	t1, 128(sp)
	li	t5, 32
	fmv.w.x	fa3, zero
	li	s5, 1
	#APP
	vsetvli	t6, t5, e32, m1, ta, ma
	#NO_APP
	slli	s4, t6, 11
	slli	s5, s5, 11
	li	s2, 512
	mv	s3, a0
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
	li	s0, 0
	#APP
	vfmv.s.f	v31, fa3
	#NO_APP
	mv	s1, s3
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	#APP
	vlse32.v	v0, (s1), s5
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	s0, s0, t6
	add	s1, s1, s4
	bltu	s0, t5, .LBB0_2
# %bb.3:                                #   in Loop: Header=BB0_1 Depth=1
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	slli	s0, t4, 2
	addi	t4, t4, 1
	add	s0, s0, t3
	fsw	fa5, 0(s0)
	addi	s3, s3, 4
	bne	t4, s2, .LBB0_1
# %bb.4:
	addi	t4, a7, 2047
.Lpcrel_hi0:
	auipc	s1, %pcrel_hi(.LCPI0_0)
	flw	fa5, %pcrel_lo(.Lpcrel_hi0)(s1)
.Lpcrel_hi1:
	auipc	s1, %pcrel_hi(.LCPI0_1)
	flw	fa4, %pcrel_lo(.Lpcrel_hi1)(s1)
	addi	t4, t4, 1
	lui	s1, 249856
	fmv.w.x	fa2, s1
	mv	s1, t0
.LBB0_5:                                # =>This Inner Loop Header: Depth=1
	flw	fa1, 0(t3)
	flw	fa0, 0(a7)
	fmul.s	fa1, fa1, fa2
	fmul.s	fa0, fa0, fa5
	fsw	fa1, 0(s1)
	fmul.s	fa1, fa1, fa4
	fadd.s	fa1, fa1, fa0
	fsw	fa1, 0(a7)
	addi	a7, a7, 4
	addi	s1, s1, 4
	addi	t3, t3, 4
	bne	a7, t4, .LBB0_5
# %bb.6:
	li	a7, 0
	li	s3, 1
	li	t3, 32
	lui	s1, 249856
	slli	s3, s3, 11
	fmv.w.x	fa2, s1
	li	t4, 512
	mv	t5, a0
.LBB0_7:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_8 Depth 2
	li	s0, 0
	#APP
	vfmv.s.f	v31, fa3
	#NO_APP
	slli	s2, a7, 2
	add	s1, t0, s2
	flw	fa1, 0(s1)
	mv	s1, t5
.LBB0_8:                                #   Parent Loop BB0_7 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	#APP
	vlse32.v	v0, (s1), s3
	vfsub.vf	v0, v0, fa1
	vfmul.vv	v0, v0, v0
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	s0, s0, t6
	add	s1, s1, s4
	bltu	s0, t3, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_7 Depth=1
	#APP
	vfmv.f.s	fa1, v31
	#NO_APP
	add	s0, t2, s2
	add	s2, s2, a6
	addi	a7, a7, 1
	fsw	fa1, 0(s0)
	fmul.s	fa1, fa1, fa2
	fsw	fa1, 0(s2)
	addi	t5, t5, 4
	bne	a7, t4, .LBB0_7
# %bb.10:
	addi	a7, s7, 2047
.Lpcrel_hi2:
	auipc	s1, %pcrel_hi(.LCPI0_2)
	fld	fa3, %pcrel_lo(.Lpcrel_hi2)(s1)
	addi	a7, a7, 1
	lui	s1, 260096
	fmv.w.x	fa2, s1
	mv	s0, a6
	mv	s1, s7
.LBB0_11:                               # =>This Inner Loop Header: Depth=1
	flw	fa1, 0(s0)
	fcvt.d.s	fa1, fa1
	fadd.d	fa1, fa1, fa3
	fcvt.s.d	fa1, fa1
	fsqrt.s	fa1, fa1
	fdiv.s	fa1, fa2, fa1
	fsw	fa1, 0(s1)
	addi	s1, s1, 4
	addi	s0, s0, 4
	bne	s1, a7, .LBB0_11
# %bb.12:
	li	a5, 512
	#APP
	vsetvli	t2, a5, e32, m1, ta, ma
	#NO_APP
	slli	t5, t2, 4
	slli	t3, t2, 2
	li	t4, 0
	bltu	a5, t5, .LBB0_16
# %bb.13:
	slli	t6, t2, 6
	mv	s3, a1
	sd	a4, 16(sp)                      # 8-byte Folded Spill
	mv	s4, a4
	sd	a3, 8(sp)                       # 8-byte Folded Spill
	mv	s5, a3
	li	a3, 513
	mv	s6, a2
	sd	s7, 0(sp)                       # 8-byte Folded Spill
	mv	a5, t0
	mv	s1, a0
.LBB0_14:                               # =>This Inner Loop Header: Depth=1
	#APP
	vle32.v	v0, (s1)

	#NO_APP
	add	s8, s1, t3
	add	s9, a5, t3
	add	s10, s7, t3
	add	s11, s6, t3
	add	ra, s5, t3
	add	s2, s4, t3
	add	a7, s3, t3
	add	t4, t4, t5
	add	s1, s1, t6
	#APP
	vle32.v	v1, (s8)

	#NO_APP
	add	s8, s8, t3
	#APP
	vle32.v	v2, (s8)

	#NO_APP
	add	s8, s8, t3
	#APP
	vle32.v	v3, (s8)

	#NO_APP
	#APP
	vle32.v	v4, (a5)
	vfsub.vv	v0, v0, v4
	vle32.v	v4, (s7)
	vfmul.vv	v0, v0, v4
	vse32.v	v0, (s6)
	vle32.v	v4, (s5)
	vfmul.vv	v0, v0, v4
	vle32.v	v4, (s4)
	vfadd.vv	v0, v0, v4
	vse32.v	v0, (s3)

	#NO_APP
	#APP
	vle32.v	v4, (s9)
	vfsub.vv	v1, v1, v4
	vle32.v	v4, (s10)
	vfmul.vv	v1, v1, v4
	vse32.v	v1, (s11)
	vle32.v	v4, (ra)
	vfmul.vv	v1, v1, v4
	vle32.v	v4, (s2)
	vfadd.vv	v1, v1, v4
	vse32.v	v1, (a7)

	#NO_APP
	add	s9, s9, t3
	add	s10, s10, t3
	add	s11, s11, t3
	add	ra, ra, t3
	add	s2, s2, t3
	add	a7, a7, t3
	add	s8, s8, t3
	#APP
	vle32.v	v0, (s8)

	#NO_APP
	add	s8, s8, t3
	#APP
	vle32.v	v1, (s8)

	#NO_APP
	#APP
	vle32.v	v4, (s9)
	vfsub.vv	v2, v2, v4
	vle32.v	v4, (s10)
	vfmul.vv	v2, v2, v4
	vse32.v	v2, (s11)
	vle32.v	v4, (ra)
	vfmul.vv	v2, v2, v4
	vle32.v	v4, (s2)
	vfadd.vv	v2, v2, v4
	vse32.v	v2, (a7)

	#NO_APP
	add	s9, s9, t3
	add	s10, s10, t3
	add	s11, s11, t3
	add	ra, ra, t3
	add	s2, s2, t3
	add	a7, a7, t3
	#APP
	vle32.v	v4, (s9)
	vfsub.vv	v3, v3, v4
	vle32.v	v4, (s10)
	vfmul.vv	v3, v3, v4
	vse32.v	v3, (s11)
	vle32.v	v4, (ra)
	vfmul.vv	v3, v3, v4
	vle32.v	v4, (s2)
	vfadd.vv	v3, v3, v4
	vse32.v	v3, (a7)

	#NO_APP
	add	s9, s9, t3
	add	s10, s10, t3
	add	s11, s11, t3
	add	ra, ra, t3
	add	s2, s2, t3
	add	a7, a7, t3
	add	s8, s8, t3
	#APP
	vle32.v	v2, (s8)

	#NO_APP
	add	s8, s8, t3
	#APP
	vle32.v	v3, (s8)

	#NO_APP
	#APP
	vle32.v	v4, (s9)
	vfsub.vv	v0, v0, v4
	vle32.v	v4, (s10)
	vfmul.vv	v0, v0, v4
	vse32.v	v0, (s11)
	vle32.v	v4, (ra)
	vfmul.vv	v0, v0, v4
	vle32.v	v4, (s2)
	vfadd.vv	v0, v0, v4
	vse32.v	v0, (a7)

	#NO_APP
	add	s9, s9, t3
	add	s10, s10, t3
	add	s11, s11, t3
	add	ra, ra, t3
	add	s2, s2, t3
	add	a7, a7, t3
	#APP
	vle32.v	v4, (s9)
	vfsub.vv	v1, v1, v4
	vle32.v	v4, (s10)
	vfmul.vv	v1, v1, v4
	vse32.v	v1, (s11)
	vle32.v	v4, (ra)
	vfmul.vv	v1, v1, v4
	vle32.v	v4, (s2)
	vfadd.vv	v1, v1, v4
	vse32.v	v1, (a7)

	#NO_APP
	add	s9, s9, t3
	add	s10, s10, t3
	add	s11, s11, t3
	add	ra, ra, t3
	add	s2, s2, t3
	add	a7, a7, t3
	add	s8, s8, t3
	#APP
	vle32.v	v0, (s8)

	#NO_APP
	add	s8, s8, t3
	#APP
	vle32.v	v1, (s8)

	#NO_APP
	#APP
	vle32.v	v4, (s9)
	vfsub.vv	v2, v2, v4
	vle32.v	v4, (s10)
	vfmul.vv	v2, v2, v4
	vse32.v	v2, (s11)
	vle32.v	v4, (ra)
	vfmul.vv	v2, v2, v4
	vle32.v	v4, (s2)
	vfadd.vv	v2, v2, v4
	vse32.v	v2, (a7)

	#NO_APP
	add	s9, s9, t3
	add	s10, s10, t3
	add	s11, s11, t3
	add	ra, ra, t3
	add	s2, s2, t3
	add	a7, a7, t3
	#APP
	vle32.v	v4, (s9)
	vfsub.vv	v3, v3, v4
	vle32.v	v4, (s10)
	vfmul.vv	v3, v3, v4
	vse32.v	v3, (s11)
	vle32.v	v4, (ra)
	vfmul.vv	v3, v3, v4
	vle32.v	v4, (s2)
	vfadd.vv	v3, v3, v4
	vse32.v	v3, (a7)

	#NO_APP
	add	s9, s9, t3
	add	s10, s10, t3
	add	s11, s11, t3
	add	ra, ra, t3
	add	s2, s2, t3
	add	a7, a7, t3
	add	s8, s8, t3
	#APP
	vle32.v	v2, (s8)

	#NO_APP
	add	s8, s8, t3
	#APP
	vle32.v	v3, (s8)

	#NO_APP
	#APP
	vle32.v	v4, (s9)
	vfsub.vv	v0, v0, v4
	vle32.v	v4, (s10)
	vfmul.vv	v0, v0, v4
	vse32.v	v0, (s11)
	vle32.v	v4, (ra)
	vfmul.vv	v0, v0, v4
	vle32.v	v4, (s2)
	vfadd.vv	v0, v0, v4
	vse32.v	v0, (a7)

	#NO_APP
	add	s9, s9, t3
	add	s10, s10, t3
	add	s11, s11, t3
	add	ra, ra, t3
	add	s2, s2, t3
	add	a7, a7, t3
	#APP
	vle32.v	v4, (s9)
	vfsub.vv	v1, v1, v4
	vle32.v	v4, (s10)
	vfmul.vv	v1, v1, v4
	vse32.v	v1, (s11)
	vle32.v	v4, (ra)
	vfmul.vv	v1, v1, v4
	vle32.v	v4, (s2)
	vfadd.vv	v1, v1, v4
	vse32.v	v1, (a7)

	#NO_APP
	add	s9, s9, t3
	add	s10, s10, t3
	add	s11, s11, t3
	add	ra, ra, t3
	add	s2, s2, t3
	add	a7, a7, t3
	add	s8, s8, t3
	#APP
	vle32.v	v0, (s8)

	#NO_APP
	add	s8, s8, t3
	#APP
	vle32.v	v1, (s8)

	#NO_APP
	#APP
	vle32.v	v4, (s9)
	vfsub.vv	v2, v2, v4
	vle32.v	v4, (s10)
	vfmul.vv	v2, v2, v4
	vse32.v	v2, (s11)
	vle32.v	v4, (ra)
	vfmul.vv	v2, v2, v4
	vle32.v	v4, (s2)
	vfadd.vv	v2, v2, v4
	vse32.v	v2, (a7)

	#NO_APP
	add	s9, s9, t3
	add	s10, s10, t3
	add	s11, s11, t3
	add	ra, ra, t3
	add	s2, s2, t3
	add	a7, a7, t3
	add	s8, s8, t3
	#APP
	vle32.v	v4, (s9)
	vfsub.vv	v3, v3, v4
	vle32.v	v4, (s10)
	vfmul.vv	v3, v3, v4
	vse32.v	v3, (s11)
	vle32.v	v4, (ra)
	vfmul.vv	v3, v3, v4
	vle32.v	v4, (s2)
	vfadd.vv	v3, v3, v4
	vse32.v	v3, (a7)

	#NO_APP
	#APP
	vle32.v	v2, (s8)

	#NO_APP
	add	s8, s8, t3
	#APP
	vle32.v	v3, (s8)

	#NO_APP
	add	s0, t5, t4
	add	a5, a5, t6
	add	s7, s7, t6
	add	s9, s9, t3
	add	s10, s10, t3
	add	s11, s11, t3
	add	ra, ra, t3
	add	s2, s2, t3
	add	a7, a7, t3
	#APP
	vle32.v	v4, (s9)
	vfsub.vv	v0, v0, v4
	vle32.v	v4, (s10)
	vfmul.vv	v0, v0, v4
	vse32.v	v0, (s11)
	vle32.v	v4, (ra)
	vfmul.vv	v0, v0, v4
	vle32.v	v4, (s2)
	vfadd.vv	v0, v0, v4
	vse32.v	v0, (a7)

	#NO_APP
	add	s9, s9, t3
	add	s10, s10, t3
	add	s11, s11, t3
	add	ra, ra, t3
	add	s2, s2, t3
	add	a7, a7, t3
	#APP
	vle32.v	v4, (s9)
	vfsub.vv	v1, v1, v4
	vle32.v	v4, (s10)
	vfmul.vv	v1, v1, v4
	vse32.v	v1, (s11)
	vle32.v	v4, (ra)
	vfmul.vv	v1, v1, v4
	vle32.v	v4, (s2)
	vfadd.vv	v1, v1, v4
	vse32.v	v1, (a7)

	#NO_APP
	add	s9, s9, t3
	add	s10, s10, t3
	add	s11, s11, t3
	add	ra, ra, t3
	add	s2, s2, t3
	add	a7, a7, t3
	#APP
	vle32.v	v4, (s9)
	vfsub.vv	v2, v2, v4
	vle32.v	v4, (s10)
	vfmul.vv	v2, v2, v4
	vse32.v	v2, (s11)
	vle32.v	v4, (ra)
	vfmul.vv	v2, v2, v4
	vle32.v	v4, (s2)
	vfadd.vv	v2, v2, v4
	vse32.v	v2, (a7)

	#NO_APP
	add	s9, s9, t3
	add	s10, s10, t3
	add	s11, s11, t3
	add	ra, ra, t3
	add	s2, s2, t3
	add	a7, a7, t3
	#APP
	vle32.v	v4, (s9)
	vfsub.vv	v3, v3, v4
	vle32.v	v4, (s10)
	vfmul.vv	v3, v3, v4
	vse32.v	v3, (s11)
	vle32.v	v4, (ra)
	vfmul.vv	v3, v3, v4
	vle32.v	v4, (s2)
	vfadd.vv	v3, v3, v4
	vse32.v	v3, (a7)

	#NO_APP
	add	s6, s6, t6
	add	s5, s5, t6
	add	s4, s4, t6
	add	s3, s3, t6
	bltu	s0, a3, .LBB0_14
# %bb.15:
	li	s1, 511
	ld	a4, 16(sp)                      # 8-byte Folded Reload
	ld	a3, 8(sp)                       # 8-byte Folded Reload
	ld	s7, 0(sp)                       # 8-byte Folded Reload
	li	a5, 512
	bltu	s1, t4, .LBB0_18
.LBB0_16:
	slli	s1, t4, 2
	add	a7, a1, s1
	add	t5, a4, s1
	add	t6, a3, s1
	add	s2, a2, s1
	add	s3, s7, s1
	add	s0, t0, s1
	add	s1, s1, a0
.LBB0_17:                               # =>This Inner Loop Header: Depth=1
	#APP
	vle32.v	v0, (s1)

	#NO_APP
	add	t4, t4, t2
	#APP
	vle32.v	v1, (s0)
	vfsub.vv	v0, v0, v1
	vle32.v	v1, (s3)
	vfmul.vv	v0, v0, v1
	vse32.v	v0, (s2)
	vle32.v	v1, (t6)
	vfmul.vv	v0, v0, v1
	vle32.v	v1, (t5)
	vfadd.vv	v0, v0, v1
	vse32.v	v0, (a7)

	#NO_APP
	add	a7, a7, t3
	add	t5, t5, t3
	add	t6, t6, t3
	add	s2, s2, t3
	add	s3, s3, t3
	add	s0, s0, t3
	add	s1, s1, t3
	bltu	t4, a5, .LBB0_17
.LBB0_18:
.Lpcrel_hi3:
	auipc	a5, %pcrel_hi(.LCPI0_3)
	flw	fa3, %pcrel_lo(.Lpcrel_hi3)(a5)
	addi	s1, a6, 2047
	addi	s1, s1, 1
.LBB0_19:                               # =>This Inner Loop Header: Depth=1
	flw	fa2, 0(t1)
	flw	fa1, 0(a6)
	addi	a6, a6, 4
	fmul.s	fa2, fa2, fa5
	fmul.s	fa1, fa1, fa3
	fmul.s	fa1, fa1, fa4
	fadd.s	fa2, fa2, fa1
	fsw	fa2, 0(t1)
	addi	t1, t1, 4
	bne	a6, s1, .LBB0_19
# %bb.20:
	li	a6, 0
	li	t1, 32
	li	t2, 1
	slli	t2, t2, 11
	li	a7, 512
.LBB0_21:                               # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_22 Depth 2
	slli	s3, a6, 2
	add	t3, t0, s3
	add	t4, s7, s3
	add	t5, a3, s3
	add	t6, a4, s3
	li	s1, 1
.LBB0_22:                               #   Parent Loop BB0_21 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	sub	s0, t1, s1
	slli	a5, s1, 11
	#APP
	vsetvli	s2, s0, e32, m1, ta, ma
	#NO_APP
	add	s0, a0, a5
	add	s4, a2, a5
	flw	fa5, 0(t3)
	flw	fa4, 0(t4)
	flw	fa3, 0(t5)
	flw	fa2, 0(t6)
	add	s0, s0, s3
	add	s4, s4, s3
	add	a5, a5, a1
	add	a5, a5, s3
	#APP
	vlse32.v	v0, (s0), t2
	vfsub.vf	v0, v0, fa5
	vfmul.vf	v0, v0, fa4
	vsse32.v	v0, (s4), t2
	vfmul.vf	v0, v0, fa3
	vfadd.vf	v0, v0, fa2
	vsse32.v	v0, (a5), t2

	#NO_APP
	add	s1, s1, s2
	bltu	s1, t1, .LBB0_22
# %bb.23:                               #   in Loop: Header=BB0_21 Depth=1
	addi	a6, a6, 1
	bne	a6, a7, .LBB0_21
# %bb.24:
	ld	ra, 120(sp)                     # 8-byte Folded Reload
	ld	s0, 112(sp)                     # 8-byte Folded Reload
	ld	s1, 104(sp)                     # 8-byte Folded Reload
	ld	s2, 96(sp)                      # 8-byte Folded Reload
	ld	s3, 88(sp)                      # 8-byte Folded Reload
	ld	s4, 80(sp)                      # 8-byte Folded Reload
	ld	s5, 72(sp)                      # 8-byte Folded Reload
	ld	s6, 64(sp)                      # 8-byte Folded Reload
	ld	s7, 56(sp)                      # 8-byte Folded Reload
	ld	s8, 48(sp)                      # 8-byte Folded Reload
	ld	s9, 40(sp)                      # 8-byte Folded Reload
	ld	s10, 32(sp)                     # 8-byte Folded Reload
	ld	s11, 24(sp)                     # 8-byte Folded Reload
	addi	sp, sp, 128
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
