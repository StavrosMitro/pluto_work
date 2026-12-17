	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_c2p0_zicsr2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zve32f1p0_zve32x1p0_zve64f1p0_zve64x1p0_zvl32b1p0_zvl64b1p0"
	.file	"source.c"
	.section	.rodata.cst8,"aM",@progbits,8
	.p2align	3, 0x0                          # -- Begin function kernel
.LCPI0_0:
	.quad	4532020583610935537             # 0x3ee4f8b588e368f1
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
	li	a5, 0
	li	s6, 0
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(.L_MergedGlobals)
	li	s3, 1
.Lpcrel_hi1:
	auipc	a1, %pcrel_hi(I)
.Lpcrel_hi2:
	auipc	a2, %pcrel_hi(Y)
.Lpcrel_hi3:
	auipc	a3, %pcrel_hi(.LCPI0_0)
	lui	a4, 260096
	lui	s0, 16
	addi	s10, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	s7, a1, %pcrel_lo(.Lpcrel_hi1)
	addi	s8, a2, %pcrel_lo(.Lpcrel_hi2)
	ld	s5, %pcrel_lo(.Lpcrel_hi3)(a3)
	fmv.w.x	fa5, a4
	fsw	fa5, 20(sp)                     # 4-byte Folded Spill
	addi	s2, s10, 256
	lui	s4, 1
	li	s11, 32
	li	a1, 1
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #     Child Loop BB0_6 Depth 2
                                        #       Child Loop BB0_7 Depth 3
                                        #         Child Loop BB0_8 Depth 4
	sd	a1, 0(sp)                       # 8-byte Folded Spill
	sd	a5, 8(sp)                       # 8-byte Folded Spill
	slli	a0, a5, 7
	add	a0, a0, s10
	addi	s1, a0, 384
	mv	s9, s2
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	lw	a0, -256(s9)
	call	__extendsfdf2
	mv	a1, s5
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_4
# %bb.3:                                #   in Loop: Header=BB0_2 Depth=2
	flw	fa4, 20(sp)                     # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 0(s9)
	addi	s9, s9, 4
	bne	s9, s1, .LBB0_2
	j	.LBB0_5
.LBB0_4:                                #   in Loop: Header=BB0_2 Depth=2
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	flw	fa4, 20(sp)                     # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 0(s9)
	addi	s9, s9, 4
	bne	s9, s1, .LBB0_2
.LBB0_5:                                #   in Loop: Header=BB0_1 Depth=1
	li	a0, 32
	#APP
	vsetvli	zero, a0, e32, m1, ta, ma
	#NO_APP
	li	a6, 1
	mv	a7, s8
	mv	t0, s7
.LBB0_6:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_7 Depth 3
                                        #         Child Loop BB0_8 Depth 4
	mv	t2, a7
	mv	a1, t0
	mv	t1, s6
.LBB0_7:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_6 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_8 Depth 4
	li	s1, 0
	slli	a2, t1, 2
	add	a2, a2, s10
	li	a0, 16
.LBB0_8:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_6 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, 512(a2)
	add	a4, a1, s1
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vlse32.v	v2, (a4), s0
	#NO_APP
	flw	fa5, 768(a2)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vfsub.vv	v4, v2, v3
	#NO_APP
	#APP
	vfmul.vv	v2, v1, v4
	#NO_APP
	flw	fa5, 256(a2)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v2, v1
	#NO_APP
	flw	fa5, 1024(a2)
	add	a3, t2, s1
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a3), s0
	#NO_APP
	flw	fa5, 512(a2)
	addi	a5, a4, 256
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vlse32.v	v2, (a5), s0
	#NO_APP
	flw	fa5, 768(a2)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vfsub.vv	v4, v2, v3
	#NO_APP
	#APP
	vfmul.vv	v2, v1, v4
	#NO_APP
	flw	fa5, 256(a2)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v2, v1
	#NO_APP
	flw	fa5, 1024(a2)
	addi	a5, a3, 256
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a5), s0
	#NO_APP
	flw	fa5, 512(a2)
	addi	a5, a4, 512
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vlse32.v	v2, (a5), s0
	#NO_APP
	flw	fa5, 768(a2)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vfsub.vv	v4, v2, v3
	#NO_APP
	#APP
	vfmul.vv	v2, v1, v4
	#NO_APP
	flw	fa5, 256(a2)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v2, v1
	#NO_APP
	flw	fa5, 1024(a2)
	addi	a5, a3, 512
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a5), s0
	#NO_APP
	flw	fa5, 512(a2)
	addi	a5, a4, 768
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vlse32.v	v2, (a5), s0
	#NO_APP
	flw	fa5, 768(a2)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vfsub.vv	v4, v2, v3
	#NO_APP
	#APP
	vfmul.vv	v2, v1, v4
	#NO_APP
	flw	fa5, 256(a2)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v2, v1
	#NO_APP
	flw	fa5, 1024(a2)
	addi	a5, a3, 768
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a5), s0
	#NO_APP
	flw	fa5, 512(a2)
	addi	a5, a4, 1024
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vlse32.v	v2, (a5), s0
	#NO_APP
	flw	fa5, 768(a2)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vfsub.vv	v4, v2, v3
	#NO_APP
	#APP
	vfmul.vv	v2, v1, v4
	#NO_APP
	flw	fa5, 256(a2)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v2, v1
	#NO_APP
	flw	fa5, 1024(a2)
	addi	a5, a3, 1024
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a5), s0
	#NO_APP
	flw	fa5, 512(a2)
	addi	a5, a4, 1280
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vlse32.v	v2, (a5), s0
	#NO_APP
	flw	fa5, 768(a2)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vfsub.vv	v4, v2, v3
	#NO_APP
	#APP
	vfmul.vv	v2, v1, v4
	#NO_APP
	flw	fa5, 256(a2)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v2, v1
	#NO_APP
	flw	fa5, 1024(a2)
	addi	a5, a3, 1280
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a5), s0
	#NO_APP
	flw	fa5, 512(a2)
	addi	a5, a4, 1536
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vlse32.v	v2, (a5), s0
	#NO_APP
	flw	fa5, 768(a2)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vfsub.vv	v4, v2, v3
	#NO_APP
	#APP
	vfmul.vv	v2, v1, v4
	#NO_APP
	flw	fa5, 256(a2)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v2, v1
	#NO_APP
	flw	fa5, 1024(a2)
	addi	a5, a3, 1536
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a5), s0
	#NO_APP
	flw	fa5, 512(a2)
	addi	a4, a4, 1792
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vlse32.v	v2, (a4), s0
	#NO_APP
	flw	fa5, 768(a2)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vfsub.vv	v4, v2, v3
	#NO_APP
	#APP
	vfmul.vv	v2, v1, v4
	#NO_APP
	flw	fa5, 256(a2)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v2, v1
	#NO_APP
	flw	fa5, 1024(a2)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	addi	a3, a3, 1792
	#APP
	vsse32.v	v2, (a3), s0
	#NO_APP
	addi	a0, a0, -1
	add	s1, s1, s4
	bnez	a0, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_7 Depth=3
	addi	t1, t1, 1
	addi	a1, a1, 4
	addi	t2, t2, 4
	bne	t1, s11, .LBB0_7
# %bb.10:                               #   in Loop: Header=BB0_6 Depth=2
	slli	a0, s3, 11
	andi	a1, a6, 1
	add	t0, t0, a0
	add	a7, a7, a0
	li	a6, 0
	bnez	a1, .LBB0_6
# %bb.11:                               #   in Loop: Header=BB0_1 Depth=1
	addi	s6, s6, 32
	addi	s11, s11, 32
	addi	s2, s2, 128
	ld	a5, 8(sp)                       # 8-byte Folded Reload
	addi	a5, a5, 1
	addi	s7, s7, 128
	ld	a0, 0(sp)                       # 8-byte Folded Reload
	andi	a0, a0, 1
	addi	s8, s8, 128
	bnez	a0, .LBB0_1
# %bb.12:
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
