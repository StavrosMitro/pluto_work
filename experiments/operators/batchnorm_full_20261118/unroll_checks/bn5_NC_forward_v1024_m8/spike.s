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
	mv	s8, a3
	li	t6, 0
	ld	t0, 136(sp)
	ld	t2, 128(sp)
	ld	t5, 120(sp)
	ld	t1, 112(sp)
	li	s4, 32
	fmv.w.x	fa3, zero
	li	s5, 1
	#APP
	vsetvli	t3, s4, e32, m1, ta, ma
	#NO_APP
	slli	t4, t3, 11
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
	add	s0, s0, t3
	add	s1, s1, t4
	bltu	s0, s4, .LBB0_2
# %bb.3:                                #   in Loop: Header=BB0_1 Depth=1
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	slli	s0, t6, 2
	addi	t6, t6, 1
	add	s0, s0, t5
	fsw	fa5, 0(s0)
	addi	s3, s3, 4
	bne	t6, s2, .LBB0_1
# %bb.4:
	addi	s1, a7, 2047
.Lpcrel_hi0:
	auipc	s0, %pcrel_hi(.LCPI0_0)
	flw	fa5, %pcrel_lo(.Lpcrel_hi0)(s0)
.Lpcrel_hi1:
	auipc	s0, %pcrel_hi(.LCPI0_1)
	flw	fa4, %pcrel_lo(.Lpcrel_hi1)(s0)
	addi	s1, s1, 1
	lui	s0, 249856
	fmv.w.x	fa2, s0
	mv	s0, a5
.LBB0_5:                                # =>This Inner Loop Header: Depth=1
	flw	fa1, 0(t5)
	flw	fa0, 0(a7)
	fmul.s	fa1, fa1, fa2
	fmul.s	fa0, fa0, fa5
	fsw	fa1, 0(s0)
	fmul.s	fa1, fa1, fa4
	fadd.s	fa1, fa1, fa0
	fsw	fa1, 0(a7)
	addi	a7, a7, 4
	addi	s0, s0, 4
	addi	t5, t5, 4
	bne	a7, s1, .LBB0_5
# %bb.6:
	li	a7, 0
	li	s4, 1
	li	s3, 32
	lui	s1, 249856
	slli	s4, s4, 11
	fmv.w.x	fa2, s1
	li	t5, 512
	mv	t6, a0
.LBB0_7:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_8 Depth 2
	li	s0, 0
	#APP
	vfmv.s.f	v31, fa3
	#NO_APP
	slli	s2, a7, 2
	add	s1, a5, s2
	flw	fa1, 0(s1)
	mv	s1, t6
.LBB0_8:                                #   Parent Loop BB0_7 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	#APP
	vlse32.v	v0, (s1), s4
	vfsub.vf	v0, v0, fa1
	vfmul.vv	v0, v0, v0
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	s0, s0, t3
	add	s1, s1, t4
	bltu	s0, s3, .LBB0_8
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
	addi	t6, t6, 4
	bne	a7, t5, .LBB0_7
# %bb.10:
	addi	a7, t0, 2047
.Lpcrel_hi2:
	auipc	s1, %pcrel_hi(.LCPI0_2)
	fld	fa3, %pcrel_lo(.Lpcrel_hi2)(s1)
	addi	a7, a7, 1
	lui	s1, 260096
	fmv.w.x	fa2, s1
	mv	s0, a6
	mv	s1, t0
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
	li	a3, 512
	#APP
	vsetvli	t2, a3, e32, m8, ta, ma
	#NO_APP
	slli	t5, t2, 1
	slli	t3, t2, 2
	bltu	a3, t5, .LBB0_16
# %bb.13:
	li	t6, 0
	li	t4, 0
	add	s2, a0, t3
	slli	s3, t2, 3
	add	s4, a5, t3
	add	s5, t0, t3
	add	s6, a2, t3
	add	s7, s8, t3
	add	s9, a4, t3
	add	s10, a1, t3
.LBB0_14:                               # =>This Inner Loop Header: Depth=1
	add	s0, a0, t6
	add	s1, s2, t6
	add	s11, a5, t6
	add	ra, t0, t6
	add	a7, a2, t6
	add	a3, s8, t6
	#APP
	vle32.v	v0, (s0)

	#NO_APP
	add	s0, a4, t6
	#APP
	vle32.v	v8, (s1)

	#NO_APP
	add	s1, a1, t6
	#APP
	vle32.v	v16, (s11)
	vfsub.vv	v0, v0, v16
	vle32.v	v16, (ra)
	vfmul.vv	v0, v0, v16
	vse32.v	v0, (a7)
	vle32.v	v16, (a3)
	vfmul.vv	v0, v0, v16
	vle32.v	v16, (s0)
	vfadd.vv	v0, v0, v16
	vse32.v	v0, (s1)

	#NO_APP
	add	a7, s4, t6
	add	s11, s5, t6
	add	ra, s6, t6
	add	a3, s7, t6
	add	s1, s9, t6
	add	s0, s10, t6
	#APP
	vle32.v	v16, (a7)
	vfsub.vv	v8, v8, v16
	vle32.v	v16, (s11)
	vfmul.vv	v8, v8, v16
	vse32.v	v8, (ra)
	vle32.v	v16, (a3)
	vfmul.vv	v8, v8, v16
	vle32.v	v16, (s1)
	vfadd.vv	v8, v8, v16
	vse32.v	v8, (s0)

	#NO_APP
	add	t4, t4, t5
	add	a3, t5, t4
	add	t6, t6, s3
	li	s1, 513
	bltu	a3, s1, .LBB0_14
# %bb.15:
	li	s1, 511
	li	a3, 512
	bgeu	s1, t4, .LBB0_17
	j	.LBB0_19
.LBB0_16:
	li	t4, 0
.LBB0_17:
	slli	s1, t4, 2
	add	t5, a1, s1
	add	t6, a4, s1
	add	s2, s8, s1
	add	s3, a2, s1
	add	s4, t0, s1
	add	s0, a5, s1
	add	s1, s1, a0
.LBB0_18:                               # =>This Inner Loop Header: Depth=1
	#APP
	vle32.v	v0, (s1)

	#NO_APP
	add	t4, t4, t2
	#APP
	vle32.v	v8, (s0)
	vfsub.vv	v0, v0, v8
	vle32.v	v8, (s4)
	vfmul.vv	v0, v0, v8
	vse32.v	v0, (s3)
	vle32.v	v8, (s2)
	vfmul.vv	v0, v0, v8
	vle32.v	v8, (t6)
	vfadd.vv	v0, v0, v8
	vse32.v	v0, (t5)

	#NO_APP
	add	t5, t5, t3
	add	t6, t6, t3
	add	s2, s2, t3
	add	s3, s3, t3
	add	s4, s4, t3
	add	s0, s0, t3
	add	s1, s1, t3
	bltu	t4, a3, .LBB0_18
.LBB0_19:
.Lpcrel_hi3:
	auipc	a3, %pcrel_hi(.LCPI0_3)
	flw	fa3, %pcrel_lo(.Lpcrel_hi3)(a3)
	addi	s1, a6, 2047
	addi	s1, s1, 1
.LBB0_20:                               # =>This Inner Loop Header: Depth=1
	flw	fa2, 0(t1)
	flw	fa1, 0(a6)
	addi	a6, a6, 4
	fmul.s	fa2, fa2, fa5
	fmul.s	fa1, fa1, fa3
	fmul.s	fa1, fa1, fa4
	fadd.s	fa2, fa2, fa1
	fsw	fa2, 0(t1)
	addi	t1, t1, 4
	bne	a6, s1, .LBB0_20
# %bb.21:
	li	a6, 0
	li	t1, 32
	li	t2, 1
	slli	t2, t2, 11
	li	a7, 512
.LBB0_22:                               # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_23 Depth 2
	slli	s2, a6, 2
	add	t3, a5, s2
	add	t4, t0, s2
	add	t5, s8, s2
	add	t6, a4, s2
	li	s1, 1
.LBB0_23:                               #   Parent Loop BB0_22 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	sub	a3, t1, s1
	slli	s0, s1, 11
	#APP
	vsetvli	s3, a3, e32, m1, ta, ma
	#NO_APP
	add	s4, a0, s0
	add	a3, a2, s0
	flw	fa5, 0(t3)
	flw	fa4, 0(t4)
	flw	fa3, 0(t5)
	flw	fa2, 0(t6)
	add	s4, s4, s2
	add	a3, a3, s2
	add	s0, s0, a1
	add	s0, s0, s2
	#APP
	vlse32.v	v0, (s4), t2
	vfsub.vf	v0, v0, fa5
	vfmul.vf	v0, v0, fa4
	vsse32.v	v0, (a3), t2
	vfmul.vf	v0, v0, fa3
	vfadd.vf	v0, v0, fa2
	vsse32.v	v0, (s0), t2

	#NO_APP
	add	s1, s1, s3
	bltu	s1, t1, .LBB0_23
# %bb.24:                               #   in Loop: Header=BB0_22 Depth=1
	addi	a6, a6, 1
	bne	a6, a7, .LBB0_22
# %bb.25:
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
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
