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
	fsd	fs0, 8(sp)                      # 8-byte Folded Spill
	fsd	fs1, 0(sp)                      # 8-byte Folded Spill
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(.L_MergedGlobals)
.Lpcrel_hi1:
	auipc	a1, %pcrel_hi(.LCPI0_0)
	addi	s4, a0, %pcrel_lo(.Lpcrel_hi0)
	fld	fs0, %pcrel_lo(.Lpcrel_hi1)(a1)
	addi	s0, s4, 256
	lui	a0, 260096
	fmv.w.x	fs1, a0
	addi	s1, s4, 512
.LBB0_1:                                # =>This Inner Loop Header: Depth=1
	flw	fa5, -256(s0)
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs0
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a0, fa0, fa0
	beqz	a0, .LBB0_3
# %bb.2:                                #   in Loop: Header=BB0_1 Depth=1
	fdiv.s	fa5, fs1, fa0
	fsw	fa5, 0(s0)
	addi	s0, s0, 4
	bne	s0, s1, .LBB0_1
	j	.LBB0_4
.LBB0_3:                                #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	call	sqrtf
	fdiv.s	fa5, fs1, fa0
	fsw	fa5, 0(s0)
	addi	s0, s0, 4
	bne	s0, s1, .LBB0_1
.LBB0_4:
	li	a6, 0
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
.Lpcrel_hi2:
	auipc	a0, %pcrel_hi(Y)
.Lpcrel_hi3:
	auipc	a2, %pcrel_hi(I)
	lui	a1, 16
	addi	t1, a0, %pcrel_lo(.Lpcrel_hi2)
	addi	t4, a2, %pcrel_lo(.Lpcrel_hi3)
	addi	a7, t1, 64
	addi	t0, t4, 64
	addi	t2, t1, 128
	addi	t5, t4, 128
	addi	t6, t1, 192
	addi	s2, t4, 192
	li	s3, 64
	li	t3, 4
.LBB0_5:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_6 Depth 2
                                        #       Child Loop BB0_7 Depth 3
                                        #       Child Loop BB0_9 Depth 3
                                        #       Child Loop BB0_11 Depth 3
                                        #       Child Loop BB0_13 Depth 3
	li	a3, 0
	mv	s5, s2
	mv	s6, t6
	mv	s7, t5
	mv	s8, t2
	mv	s9, t0
	mv	s10, a7
	mv	a0, t1
	mv	s0, t4
.LBB0_6:                                #   Parent Loop BB0_5 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_7 Depth 3
                                        #       Child Loop BB0_9 Depth 3
                                        #       Child Loop BB0_11 Depth 3
                                        #       Child Loop BB0_13 Depth 3
	slli	s1, a3, 2
	add	s1, s1, s4
	li	a4, 32
	mv	a2, a0
	mv	a5, s0
.LBB0_7:                                #   Parent Loop BB0_5 Depth=1
                                        #     Parent Loop BB0_6 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	flw	fa5, 512(s1)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vle32.v	v2, (a5)
	#NO_APP
	flw	fa5, 768(s1)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vfsub.vv	v4, v2, v3
	#NO_APP
	#APP
	vfmul.vv	v2, v1, v4
	#NO_APP
	flw	fa5, 256(s1)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v2, v1
	#NO_APP
	flw	fa5, 1024(s1)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	add	a5, a5, a1
	addi	a4, a4, -1
	add	a2, a2, a1
	bnez	a4, .LBB0_7
# %bb.8:                                #   in Loop: Header=BB0_6 Depth=2
	li	a4, 32
	mv	a2, s9
	mv	a5, s10
.LBB0_9:                                #   Parent Loop BB0_5 Depth=1
                                        #     Parent Loop BB0_6 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	flw	fa5, 512(s1)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	flw	fa5, 768(s1)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vfsub.vv	v4, v2, v3
	#NO_APP
	#APP
	vfmul.vv	v2, v1, v4
	#NO_APP
	flw	fa5, 256(s1)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v2, v1
	#NO_APP
	flw	fa5, 1024(s1)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (a5)
	#NO_APP
	addi	a4, a4, -1
	add	a5, a5, a1
	add	a2, a2, a1
	bnez	a4, .LBB0_9
# %bb.10:                               #   in Loop: Header=BB0_6 Depth=2
	li	a4, 32
	mv	a2, s7
	mv	a5, s8
.LBB0_11:                               #   Parent Loop BB0_5 Depth=1
                                        #     Parent Loop BB0_6 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	flw	fa5, 512(s1)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	flw	fa5, 768(s1)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vfsub.vv	v4, v2, v3
	#NO_APP
	#APP
	vfmul.vv	v2, v1, v4
	#NO_APP
	flw	fa5, 256(s1)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v2, v1
	#NO_APP
	flw	fa5, 1024(s1)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (a5)
	#NO_APP
	addi	a4, a4, -1
	add	a5, a5, a1
	add	a2, a2, a1
	bnez	a4, .LBB0_11
# %bb.12:                               #   in Loop: Header=BB0_6 Depth=2
	li	a4, 32
	mv	a2, s5
	mv	a5, s6
.LBB0_13:                               #   Parent Loop BB0_5 Depth=1
                                        #     Parent Loop BB0_6 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	flw	fa5, 512(s1)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	flw	fa5, 768(s1)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vfsub.vv	v4, v2, v3
	#NO_APP
	#APP
	vfmul.vv	v2, v1, v4
	#NO_APP
	flw	fa5, 256(s1)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v2, v1
	#NO_APP
	flw	fa5, 1024(s1)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (a5)
	#NO_APP
	addi	a4, a4, -1
	add	a5, a5, a1
	add	a2, a2, a1
	bnez	a4, .LBB0_13
# %bb.14:                               #   in Loop: Header=BB0_6 Depth=2
	addi	a3, a3, 1
	addi	s0, s0, 1024
	addi	a0, a0, 1024
	addi	s10, s10, 1024
	addi	s9, s9, 1024
	addi	s8, s8, 1024
	addi	s7, s7, 1024
	addi	s6, s6, 1024
	addi	s5, s5, 1024
	bne	a3, s3, .LBB0_6
# %bb.15:                               #   in Loop: Header=BB0_5 Depth=1
	addiw	a6, a6, 1
	addi	t4, t4, 256
	addi	t1, t1, 256
	addi	a7, a7, 256
	addi	t0, t0, 256
	addi	t2, t2, 256
	addi	t5, t5, 256
	addi	t6, t6, 256
	addi	s2, s2, 256
	bne	a6, t3, .LBB0_5
# %bb.16:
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
	fld	fs0, 8(sp)                      # 8-byte Folded Reload
	fld	fs1, 0(sp)                      # 8-byte Folded Reload
	addi	sp, sp, 112
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.type	I,@object                       # @I
	.section	.bss.I,"aw",@nobits
	.globl	I
	.p2align	2, 0x0
I:
	.zero	2097152
	.size	I, 2097152

	.type	Y,@object                       # @Y
	.section	.bss.Y,"aw",@nobits
	.globl	Y
	.p2align	2, 0x0
Y:
	.zero	2097152
	.size	Y, 2097152

	.type	Xnorm,@object                   # @Xnorm
	.section	.bss.Xnorm,"aw",@nobits
	.globl	Xnorm
	.p2align	2, 0x0
Xnorm:
	.zero	2097152
	.size	Xnorm, 2097152

	.type	DY,@object                      # @DY
	.section	.bss.DY,"aw",@nobits
	.globl	DY
	.p2align	2, 0x0
DY:
	.zero	2097152
	.size	DY, 2097152

	.type	DX,@object                      # @DX
	.section	.bss.DX,"aw",@nobits
	.globl	DX
	.p2align	2, 0x0
DX:
	.zero	2097152
	.size	DX, 2097152

	.type	DXnorm,@object                  # @DXnorm
	.section	.bss.DXnorm,"aw",@nobits
	.globl	DXnorm
	.p2align	2, 0x0
DXnorm:
	.zero	2097152
	.size	DXnorm, 2097152

	.type	bn_mean,@object                 # @bn_mean
	.section	.bss.bn_mean,"aw",@nobits
	.globl	bn_mean
	.p2align	2, 0x0
bn_mean:
	.zero	256
	.size	bn_mean, 256

	.type	bn_var,@object                  # @bn_var
	.section	.bss.bn_var,"aw",@nobits
	.globl	bn_var
	.p2align	2, 0x0
bn_var:
	.zero	256
	.size	bn_var, 256

	.type	bn_sum,@object                  # @bn_sum
	.section	.bss.bn_sum,"aw",@nobits
	.globl	bn_sum
	.p2align	2, 0x0
bn_sum:
	.zero	256
	.size	bn_sum, 256

	.type	bn_sqsum,@object                # @bn_sqsum
	.section	.bss.bn_sqsum,"aw",@nobits
	.globl	bn_sqsum
	.p2align	2, 0x0
bn_sqsum:
	.zero	256
	.size	bn_sqsum, 256

	.type	DG,@object                      # @DG
	.section	.bss.DG,"aw",@nobits
	.globl	DG
	.p2align	2, 0x0
DG:
	.zero	256
	.size	DG, 256

	.type	DB,@object                      # @DB
	.section	.bss.DB,"aw",@nobits
	.globl	DB
	.p2align	2, 0x0
DB:
	.zero	256
	.size	DB, 256

	.type	S1,@object                      # @S1
	.section	.bss.S1,"aw",@nobits
	.globl	S1
	.p2align	2, 0x0
S1:
	.zero	256
	.size	S1, 256

	.type	S2,@object                      # @S2
	.section	.bss.S2,"aw",@nobits
	.globl	S2
	.p2align	2, 0x0
S2:
	.zero	256
	.size	S2, 256

	.type	.L_MergedGlobals,@object        # @_MergedGlobals
	.section	.bss..L_MergedGlobals,"aw",@nobits
	.p2align	2, 0x0
.L_MergedGlobals:
	.zero	1280
	.size	.L_MergedGlobals, 1280

	.globl	running_var
.set running_var, .L_MergedGlobals
	.size	running_var, 256
	.globl	invstd
.set invstd, .L_MergedGlobals+256
	.size	invstd, 256
	.globl	bn_gamma
.set bn_gamma, .L_MergedGlobals+512
	.size	bn_gamma, 256
	.globl	running_mean
.set running_mean, .L_MergedGlobals+768
	.size	running_mean, 256
	.globl	bn_beta
.set bn_beta, .L_MergedGlobals+1024
	.size	bn_beta, 256
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
	.addrsig_sym I
	.addrsig_sym Y
	.addrsig_sym .L_MergedGlobals
