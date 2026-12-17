	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"source.c"
	.section	.rodata.cst8,"aM",@progbits,8
	.p2align	3, 0x0                          # -- Begin function kernel
.LCPI0_0:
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
	fsd	fs0, 16(sp)                     # 8-byte Folded Spill
	fsd	fs1, 8(sp)                      # 8-byte Folded Spill
	li	s3, 0
	li	t1, 0
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(Y)
	lui	s4, 1
.Lpcrel_hi1:
	auipc	a1, %pcrel_hi(I)
	li	s7, 8
.Lpcrel_hi2:
	auipc	a2, %pcrel_hi(.L_MergedGlobals)
.Lpcrel_hi3:
	auipc	a3, %pcrel_hi(.LCPI0_0)
	lui	a4, 260096
	lui	s2, 32
	addi	t2, a0, %pcrel_lo(.Lpcrel_hi0)
	addiw	s9, s4, -1984
	addi	s6, a1, %pcrel_lo(.Lpcrel_hi1)
	addi	s10, a2, %pcrel_lo(.Lpcrel_hi2)
	fld	fs0, %pcrel_lo(.Lpcrel_hi3)(a3)
	fmv.w.x	fs1, a4
	add	s8, t2, s9
	add	s9, s9, s6
	li	s5, 32
	lui	t3, 8
	li	t4, 4
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_10 Depth 2
                                        #       Child Loop BB0_11 Depth 3
                                        #         Child Loop BB0_12 Depth 4
                                        #     Child Loop BB0_16 Depth 2
                                        #       Child Loop BB0_17 Depth 3
                                        #         Child Loop BB0_18 Depth 4
	slli	s11, s3, 2
	add	s11, s11, s10
	flw	fa5, 0(s11)
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs0
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a0, fa0, fa0
	beqz	a0, .LBB0_22
.LBB0_2:                                #   in Loop: Header=BB0_1 Depth=1
	flw	fa5, 4(s11)
	fdiv.s	fa4, fs1, fa0
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs0
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a0, fa0, fa0
	fsw	fa4, 128(s11)
	beqz	a0, .LBB0_23
.LBB0_3:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a0, s3, 1
	flw	fa5, 8(s11)
	fdiv.s	fa4, fs1, fa0
	slli	a0, a0, 2
	add	a0, a0, s10
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs0
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a1, fa0, fa0
	fsw	fa4, 128(a0)
	beqz	a1, .LBB0_24
.LBB0_4:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a0, s3, 2
	flw	fa5, 12(s11)
	fdiv.s	fa4, fs1, fa0
	slli	a0, a0, 2
	add	a0, a0, s10
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs0
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a1, fa0, fa0
	fsw	fa4, 128(a0)
	beqz	a1, .LBB0_25
.LBB0_5:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a0, s3, 3
	flw	fa5, 16(s11)
	fdiv.s	fa4, fs1, fa0
	slli	a0, a0, 2
	add	a0, a0, s10
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs0
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a1, fa0, fa0
	fsw	fa4, 128(a0)
	beqz	a1, .LBB0_26
.LBB0_6:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a0, s3, 4
	flw	fa5, 20(s11)
	fdiv.s	fa4, fs1, fa0
	slli	a0, a0, 2
	add	a0, a0, s10
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs0
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a1, fa0, fa0
	fsw	fa4, 128(a0)
	beqz	a1, .LBB0_27
.LBB0_7:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a0, s3, 5
	flw	fa5, 24(s11)
	fdiv.s	fa4, fs1, fa0
	slli	a0, a0, 2
	add	a0, a0, s10
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs0
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a1, fa0, fa0
	fsw	fa4, 128(a0)
	beqz	a1, .LBB0_28
.LBB0_8:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a0, s3, 6
	flw	fa5, 28(s11)
	fdiv.s	fa4, fs1, fa0
	slli	a0, a0, 2
	add	a0, a0, s10
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs0
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a1, fa0, fa0
	fsw	fa4, 128(a0)
	beqz	a1, .LBB0_29
.LBB0_9:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a0, s3, 7
	fdiv.s	fa5, fs1, fa0
	slli	a0, a0, 2
	add	a0, a0, s10
	fsw	fa5, 128(a0)
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	mv	a6, t2
	mv	a7, s6
	mv	t0, s3
.LBB0_10:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_11 Depth 3
                                        #         Child Loop BB0_12 Depth 4
	li	a3, 0
	slli	a4, t0, 2
	add	a4, a4, s10
	mv	s1, a6
	mv	s0, a7
.LBB0_11:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_12 Depth 4
	li	a0, 16
	mv	a5, s1
	mv	a1, s0
.LBB0_12:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, 256(a4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	flw	fa5, 384(a4)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vfsub.vv	v4, v2, v3
	#NO_APP
	#APP
	vfmul.vv	v2, v1, v4
	#NO_APP
	flw	fa5, 128(a4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v2, v1
	#NO_APP
	flw	fa5, 512(a4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (a5)
	#NO_APP
	flw	fa5, 256(a4)
	addi	a2, a1, 64
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	flw	fa5, 384(a4)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vfsub.vv	v4, v2, v3
	#NO_APP
	#APP
	vfmul.vv	v2, v1, v4
	#NO_APP
	flw	fa5, 128(a4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v2, v1
	#NO_APP
	flw	fa5, 512(a4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	addi	a2, a5, 64
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	addi	a1, a1, 128
	addi	a0, a0, -1
	addi	a5, a5, 128
	bnez	a0, .LBB0_12
# %bb.13:                               #   in Loop: Header=BB0_11 Depth=3
	addi	a3, a3, 1
	add	s0, s0, s2
	add	s1, s1, s2
	bne	a3, s5, .LBB0_11
# %bb.14:                               #   in Loop: Header=BB0_10 Depth=2
	addi	t0, t0, 1
	add	a7, a7, s4
	add	a6, a6, s4
	bne	t0, s7, .LBB0_10
# %bb.15:                               #   in Loop: Header=BB0_1 Depth=1
	mv	a6, s9
	mv	a7, s8
	mv	t0, s3
.LBB0_16:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_17 Depth 3
                                        #         Child Loop BB0_18 Depth 4
	li	a3, 0
	slli	a4, t0, 2
	add	a4, a4, s10
	mv	s1, a6
	mv	s0, a7
.LBB0_17:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_16 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_18 Depth 4
	li	a0, 16
	mv	a5, s1
	mv	a1, s0
.LBB0_18:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_16 Depth=2
                                        #       Parent Loop BB0_17 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, 256(a4)
	addi	a2, a5, -64
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	flw	fa5, 384(a4)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vfsub.vv	v4, v2, v3
	#NO_APP
	#APP
	vfmul.vv	v2, v1, v4
	#NO_APP
	flw	fa5, 128(a4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v2, v1
	#NO_APP
	flw	fa5, 512(a4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	addi	a2, a1, -64
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	flw	fa5, 256(a4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vle32.v	v2, (a5)
	#NO_APP
	flw	fa5, 384(a4)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vfsub.vv	v4, v2, v3
	#NO_APP
	#APP
	vfmul.vv	v2, v1, v4
	#NO_APP
	flw	fa5, 128(a4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v2, v1
	#NO_APP
	flw	fa5, 512(a4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	addi	a0, a0, -1
	addi	a1, a1, 128
	addi	a5, a5, 128
	bnez	a0, .LBB0_18
# %bb.19:                               #   in Loop: Header=BB0_17 Depth=3
	addi	a3, a3, 1
	add	s0, s0, s2
	add	s1, s1, s2
	bne	a3, s5, .LBB0_17
# %bb.20:                               #   in Loop: Header=BB0_16 Depth=2
	addi	t0, t0, 1
	add	a7, a7, s4
	add	a6, a6, s4
	bne	t0, s7, .LBB0_16
# %bb.21:                               #   in Loop: Header=BB0_1 Depth=1
	addiw	t1, t1, 1
	addi	s3, s3, 8
	addi	s7, s7, 8
	add	s6, s6, t3
	add	t2, t2, t3
	add	s8, s8, t3
	add	s9, s9, t3
	bne	t1, t4, .LBB0_1
	j	.LBB0_30
.LBB0_22:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	mv	s0, t1
	mv	s1, t2
	call	sqrtf
	li	t4, 4
	lui	t3, 8
	mv	t2, s1
	mv	t1, s0
	j	.LBB0_2
.LBB0_23:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	mv	s0, t1
	mv	s1, t2
	call	sqrtf
	li	t4, 4
	lui	t3, 8
	mv	t2, s1
	mv	t1, s0
	j	.LBB0_3
.LBB0_24:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	mv	s0, t1
	mv	s1, t2
	call	sqrtf
	li	t4, 4
	lui	t3, 8
	mv	t2, s1
	mv	t1, s0
	j	.LBB0_4
.LBB0_25:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	mv	s0, t1
	mv	s1, t2
	call	sqrtf
	li	t4, 4
	lui	t3, 8
	mv	t2, s1
	mv	t1, s0
	j	.LBB0_5
.LBB0_26:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	mv	s0, t1
	mv	s1, t2
	call	sqrtf
	li	t4, 4
	lui	t3, 8
	mv	t2, s1
	mv	t1, s0
	j	.LBB0_6
.LBB0_27:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	mv	s0, t1
	mv	s1, t2
	call	sqrtf
	li	t4, 4
	lui	t3, 8
	mv	t2, s1
	mv	t1, s0
	j	.LBB0_7
.LBB0_28:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	mv	s0, t1
	mv	s1, t2
	call	sqrtf
	li	t4, 4
	lui	t3, 8
	mv	t2, s1
	mv	t1, s0
	j	.LBB0_8
.LBB0_29:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	mv	s0, t1
	mv	s1, t2
	call	sqrtf
	li	t4, 4
	lui	t3, 8
	mv	t2, s1
	mv	t1, s0
	j	.LBB0_9
.LBB0_30:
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
	fld	fs0, 16(sp)                     # 8-byte Folded Reload
	fld	fs1, 8(sp)                      # 8-byte Folded Reload
	addi	sp, sp, 128
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.type	I,@object                       # @I
	.section	.bss.I,"aw",@nobits
	.globl	I
	.p2align	2, 0x0
I:
	.zero	4194304
	.size	I, 4194304

	.type	Y,@object                       # @Y
	.section	.bss.Y,"aw",@nobits
	.globl	Y
	.p2align	2, 0x0
Y:
	.zero	4194304
	.size	Y, 4194304

	.type	Xnorm,@object                   # @Xnorm
	.section	.bss.Xnorm,"aw",@nobits
	.globl	Xnorm
	.p2align	2, 0x0
Xnorm:
	.zero	4194304
	.size	Xnorm, 4194304

	.type	DY,@object                      # @DY
	.section	.bss.DY,"aw",@nobits
	.globl	DY
	.p2align	2, 0x0
DY:
	.zero	4194304
	.size	DY, 4194304

	.type	DX,@object                      # @DX
	.section	.bss.DX,"aw",@nobits
	.globl	DX
	.p2align	2, 0x0
DX:
	.zero	4194304
	.size	DX, 4194304

	.type	DXnorm,@object                  # @DXnorm
	.section	.bss.DXnorm,"aw",@nobits
	.globl	DXnorm
	.p2align	2, 0x0
DXnorm:
	.zero	4194304
	.size	DXnorm, 4194304

	.type	bn_mean,@object                 # @bn_mean
	.section	.bss.bn_mean,"aw",@nobits
	.globl	bn_mean
	.p2align	2, 0x0
bn_mean:
	.zero	128
	.size	bn_mean, 128

	.type	bn_var,@object                  # @bn_var
	.section	.bss.bn_var,"aw",@nobits
	.globl	bn_var
	.p2align	2, 0x0
bn_var:
	.zero	128
	.size	bn_var, 128

	.type	bn_sum,@object                  # @bn_sum
	.section	.bss.bn_sum,"aw",@nobits
	.globl	bn_sum
	.p2align	2, 0x0
bn_sum:
	.zero	128
	.size	bn_sum, 128

	.type	bn_sqsum,@object                # @bn_sqsum
	.section	.bss.bn_sqsum,"aw",@nobits
	.globl	bn_sqsum
	.p2align	2, 0x0
bn_sqsum:
	.zero	128
	.size	bn_sqsum, 128

	.type	DG,@object                      # @DG
	.section	.bss.DG,"aw",@nobits
	.globl	DG
	.p2align	2, 0x0
DG:
	.zero	128
	.size	DG, 128

	.type	DB,@object                      # @DB
	.section	.bss.DB,"aw",@nobits
	.globl	DB
	.p2align	2, 0x0
DB:
	.zero	128
	.size	DB, 128

	.type	S1,@object                      # @S1
	.section	.bss.S1,"aw",@nobits
	.globl	S1
	.p2align	2, 0x0
S1:
	.zero	128
	.size	S1, 128

	.type	S2,@object                      # @S2
	.section	.bss.S2,"aw",@nobits
	.globl	S2
	.p2align	2, 0x0
S2:
	.zero	128
	.size	S2, 128

	.type	.L_MergedGlobals,@object        # @_MergedGlobals
	.section	.bss..L_MergedGlobals,"aw",@nobits
	.p2align	2, 0x0
.L_MergedGlobals:
	.zero	640
	.size	.L_MergedGlobals, 640

	.globl	running_var
.set running_var, .L_MergedGlobals
	.size	running_var, 128
	.globl	invstd
.set invstd, .L_MergedGlobals+128
	.size	invstd, 128
	.globl	bn_gamma
.set bn_gamma, .L_MergedGlobals+256
	.size	bn_gamma, 128
	.globl	running_mean
.set running_mean, .L_MergedGlobals+384
	.size	running_mean, 128
	.globl	bn_beta
.set bn_beta, .L_MergedGlobals+512
	.size	bn_beta, 128
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
	.addrsig_sym I
	.addrsig_sym Y
	.addrsig_sym .L_MergedGlobals
