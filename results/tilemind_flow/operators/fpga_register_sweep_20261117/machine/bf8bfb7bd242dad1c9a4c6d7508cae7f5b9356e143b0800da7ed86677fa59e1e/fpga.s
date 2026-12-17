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
	addi	sp, sp, -96
	sd	ra, 88(sp)                      # 8-byte Folded Spill
	sd	s0, 80(sp)                      # 8-byte Folded Spill
	sd	s1, 72(sp)                      # 8-byte Folded Spill
	sd	s2, 64(sp)                      # 8-byte Folded Spill
	sd	s3, 56(sp)                      # 8-byte Folded Spill
	sd	s4, 48(sp)                      # 8-byte Folded Spill
	sd	s5, 40(sp)                      # 8-byte Folded Spill
	sd	s6, 32(sp)                      # 8-byte Folded Spill
	sd	s7, 24(sp)                      # 8-byte Folded Spill
	sd	s8, 16(sp)                      # 8-byte Folded Spill
	sd	s9, 8(sp)                       # 8-byte Folded Spill
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(.L_MergedGlobals)
.Lpcrel_hi1:
	auipc	a1, %pcrel_hi(.LCPI0_0)
	addi	s5, a0, %pcrel_lo(.Lpcrel_hi0)
	ld	s2, %pcrel_lo(.Lpcrel_hi1)(a1)
	addi	s0, s5, 256
	lui	a0, 260096
	fmv.w.x	fa5, a0
	fsw	fa5, 4(sp)                      # 4-byte Folded Spill
	addi	s6, s5, 384
.LBB0_1:                                # =>This Inner Loop Header: Depth=1
	lw	a0, -256(s0)
	call	__extendsfdf2
	mv	a1, s2
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_3
# %bb.2:                                #   in Loop: Header=BB0_1 Depth=1
	flw	fa4, 4(sp)                      # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 0(s0)
	addi	s0, s0, 4
	bne	s0, s6, .LBB0_1
	j	.LBB0_4
.LBB0_3:                                #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	flw	fa4, 4(sp)                      # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 0(s0)
	addi	s0, s0, 4
	bne	s0, s6, .LBB0_1
.LBB0_4:
	li	t3, 0
.Lpcrel_hi2:
	auipc	a0, %pcrel_hi(I)
	lui	t2, 256
.Lpcrel_hi3:
	auipc	a2, %pcrel_hi(Y)
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	lui	a1, 16
	lui	t5, 1
	addi	a7, a0, %pcrel_lo(.Lpcrel_hi2)
	addi	t0, a2, %pcrel_lo(.Lpcrel_hi3)
	add	t1, a7, t2
	add	t2, t2, t0
	li	t4, 16
	li	a6, 32
.LBB0_5:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_6 Depth 2
                                        #       Child Loop BB0_7 Depth 3
	li	t6, 0
	slli	s1, t3, 2
	add	s1, s1, s5
	mv	s3, t2
	mv	s4, t1
	mv	s7, t0
	mv	a3, a7
.LBB0_6:                                #   Parent Loop BB0_5 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_7 Depth 3
	li	s0, 8
	mv	a4, s3
	mv	a2, s4
	mv	a5, s7
	mv	a0, a3
.LBB0_7:                                #   Parent Loop BB0_5 Depth=1
                                        #     Parent Loop BB0_6 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	flw	fa5, 512(s1)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vlse32.v	v2, (a0), a1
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
	vsse32.v	v2, (a5), a1
	#NO_APP
	flw	fa5, 512(s1)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vlse32.v	v2, (a2), a1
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
	addi	a0, a0, 256
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a4), a1
	#NO_APP
	addi	a5, a5, 256
	addi	a2, a2, 256
	addi	s0, s0, -1
	addi	a4, a4, 256
	bnez	s0, .LBB0_7
# %bb.8:                                #   in Loop: Header=BB0_6 Depth=2
	addi	t6, t6, 1
	add	a3, a3, t5
	add	s7, s7, t5
	add	s4, s4, t5
	add	s3, s3, t5
	bne	t6, t4, .LBB0_6
# %bb.9:                                #   in Loop: Header=BB0_5 Depth=1
	addi	t3, t3, 1
	addi	a7, a7, 4
	addi	t0, t0, 4
	addi	t1, t1, 4
	addi	t2, t2, 4
	bne	t3, a6, .LBB0_5
# %bb.10:
	li	a7, 0
.Lpcrel_hi4:
	auipc	a0, %pcrel_hi(Y)
	lui	a2, 257
.Lpcrel_hi5:
	auipc	a3, %pcrel_hi(I)
	li	a4, 1
	lui	a1, 16
	lui	t5, 1
	li	t4, 16
	addi	s3, a0, %pcrel_lo(.Lpcrel_hi4)
	addiw	t1, a2, -2048
	addi	s4, a3, %pcrel_lo(.Lpcrel_hi5)
	slli	a4, a4, 11
	add	t0, s3, t1
	add	t1, t1, s4
	add	t2, s3, a4
	add	t3, s4, a4
	li	a6, 32
.LBB0_11:                               # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_12 Depth 2
                                        #       Child Loop BB0_13 Depth 3
	li	t6, 0
	slli	a4, a7, 2
	add	a4, a4, s5
	mv	s7, t3
	mv	s8, t2
	mv	s9, t1
	mv	a0, t0
.LBB0_12:                               #   Parent Loop BB0_11 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_13 Depth 3
	li	a3, 8
	mv	s0, s7
	mv	s1, s8
	mv	a2, s9
	mv	a5, a0
.LBB0_13:                               #   Parent Loop BB0_11 Depth=1
                                        #     Parent Loop BB0_12 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	flw	fa5, 512(a4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vlse32.v	v2, (s0), a1
	#NO_APP
	flw	fa5, 768(a4)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vfsub.vv	v4, v2, v3
	#NO_APP
	#APP
	vfmul.vv	v2, v1, v4
	#NO_APP
	flw	fa5, 256(a4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v2, v1
	#NO_APP
	flw	fa5, 1024(a4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (s1), a1
	#NO_APP
	flw	fa5, 512(a4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vlse32.v	v2, (a2), a1
	#NO_APP
	flw	fa5, 768(a4)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vfsub.vv	v4, v2, v3
	#NO_APP
	#APP
	vfmul.vv	v2, v1, v4
	#NO_APP
	flw	fa5, 256(a4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v2, v1
	#NO_APP
	flw	fa5, 1024(a4)
	addi	a3, a3, -1
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a5), a1
	#NO_APP
	addi	a5, a5, 256
	addi	a2, a2, 256
	addi	s1, s1, 256
	addi	s0, s0, 256
	bnez	a3, .LBB0_13
# %bb.14:                               #   in Loop: Header=BB0_12 Depth=2
	addi	t6, t6, 1
	add	a0, a0, t5
	add	s9, s9, t5
	add	s8, s8, t5
	add	s7, s7, t5
	bne	t6, t4, .LBB0_12
# %bb.15:                               #   in Loop: Header=BB0_11 Depth=1
	addi	a7, a7, 1
	addi	t0, t0, 4
	addi	t1, t1, 4
	addi	t2, t2, 4
	addi	t3, t3, 4
	bne	a7, a6, .LBB0_11
# %bb.16:
	lui	a0, 260096
	fmv.w.x	fa5, a0
	fsw	fa5, 4(sp)                      # 4-byte Folded Spill
	addi	s0, s5, 512
.LBB0_17:                               # =>This Inner Loop Header: Depth=1
	lw	a0, -256(s6)
	call	__extendsfdf2
	mv	a1, s2
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_19
# %bb.18:                               #   in Loop: Header=BB0_17 Depth=1
	flw	fa4, 4(sp)                      # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 0(s6)
	addi	s6, s6, 4
	bne	s6, s0, .LBB0_17
	j	.LBB0_20
.LBB0_19:                               #   in Loop: Header=BB0_17 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	flw	fa4, 4(sp)                      # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 0(s6)
	addi	s6, s6, 4
	bne	s6, s0, .LBB0_17
.LBB0_20:
	lui	a0, 256
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	addi	a7, s3, 128
	addi	t0, s4, 128
	li	t3, 32
	lui	a3, 16
	lui	t5, 1
	addiw	t2, a0, 128
	add	t1, s3, t2
	add	t2, t2, s4
	li	t4, 16
	li	a6, 64
.LBB0_21:                               # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_22 Depth 2
                                        #       Child Loop BB0_23 Depth 3
	li	t6, 0
	slli	a1, t3, 2
	add	a1, a1, s5
	mv	s2, t0
	mv	s6, a7
	mv	s7, t2
	mv	a0, t1
.LBB0_22:                               #   Parent Loop BB0_21 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_23 Depth 3
	li	s0, 8
	mv	a4, s2
	mv	a5, s6
	mv	s1, s7
	mv	a2, a0
.LBB0_23:                               #   Parent Loop BB0_21 Depth=1
                                        #     Parent Loop BB0_22 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	flw	fa5, 512(a1)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vlse32.v	v2, (a4), a3
	#NO_APP
	flw	fa5, 768(a1)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vfsub.vv	v4, v2, v3
	#NO_APP
	#APP
	vfmul.vv	v2, v1, v4
	#NO_APP
	flw	fa5, 256(a1)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v2, v1
	#NO_APP
	flw	fa5, 1024(a1)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a5), a3
	#NO_APP
	flw	fa5, 512(a1)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vlse32.v	v2, (s1), a3
	#NO_APP
	flw	fa5, 768(a1)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vfsub.vv	v4, v2, v3
	#NO_APP
	#APP
	vfmul.vv	v2, v1, v4
	#NO_APP
	flw	fa5, 256(a1)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v2, v1
	#NO_APP
	flw	fa5, 1024(a1)
	addi	s0, s0, -1
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a2), a3
	#NO_APP
	addi	a2, a2, 256
	addi	s1, s1, 256
	addi	a5, a5, 256
	addi	a4, a4, 256
	bnez	s0, .LBB0_23
# %bb.24:                               #   in Loop: Header=BB0_22 Depth=2
	addi	t6, t6, 1
	add	a0, a0, t5
	add	s7, s7, t5
	add	s6, s6, t5
	add	s2, s2, t5
	bne	t6, t4, .LBB0_22
# %bb.25:                               #   in Loop: Header=BB0_21 Depth=1
	addi	t3, t3, 1
	addi	t1, t1, 4
	addi	t2, t2, 4
	addi	a7, a7, 4
	addi	t0, t0, 4
	bne	t3, a6, .LBB0_21
# %bb.26:
	lui	a0, 257
	li	a2, 17
	li	t1, 32
	lui	a1, 16
	lui	t3, 1
	li	t2, 16
	addiw	t0, a0, -1920
	slli	a2, a2, 7
	add	a7, s3, t0
	add	t0, t0, s4
	add	s3, s3, a2
	add	s4, s4, a2
	li	a6, 64
.LBB0_27:                               # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_28 Depth 2
                                        #       Child Loop BB0_29 Depth 3
	li	t4, 0
	slli	s1, t1, 2
	add	s1, s1, s5
	mv	t5, s4
	mv	t6, s3
	mv	s2, t0
	mv	s0, a7
.LBB0_28:                               #   Parent Loop BB0_27 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_29 Depth 3
	li	a3, 8
	mv	a2, t5
	mv	a4, t6
	mv	a5, s2
	mv	a0, s0
.LBB0_29:                               #   Parent Loop BB0_27 Depth=1
                                        #     Parent Loop BB0_28 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	flw	fa5, 512(s1)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vlse32.v	v2, (a2), a1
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
	vsse32.v	v2, (a4), a1
	#NO_APP
	flw	fa5, 512(s1)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vlse32.v	v2, (a5), a1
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
	addi	a3, a3, -1
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a0), a1
	#NO_APP
	addi	a0, a0, 256
	addi	a5, a5, 256
	addi	a4, a4, 256
	addi	a2, a2, 256
	bnez	a3, .LBB0_29
# %bb.30:                               #   in Loop: Header=BB0_28 Depth=2
	addi	t4, t4, 1
	add	s0, s0, t3
	add	s2, s2, t3
	add	t6, t6, t3
	add	t5, t5, t3
	bne	t4, t2, .LBB0_28
# %bb.31:                               #   in Loop: Header=BB0_27 Depth=1
	addi	t1, t1, 1
	addi	a7, a7, 4
	addi	t0, t0, 4
	addi	s3, s3, 4
	addi	s4, s4, 4
	bne	t1, a6, .LBB0_27
# %bb.32:
	ld	ra, 88(sp)                      # 8-byte Folded Reload
	ld	s0, 80(sp)                      # 8-byte Folded Reload
	ld	s1, 72(sp)                      # 8-byte Folded Reload
	ld	s2, 64(sp)                      # 8-byte Folded Reload
	ld	s3, 56(sp)                      # 8-byte Folded Reload
	ld	s4, 48(sp)                      # 8-byte Folded Reload
	ld	s5, 40(sp)                      # 8-byte Folded Reload
	ld	s6, 32(sp)                      # 8-byte Folded Reload
	ld	s7, 24(sp)                      # 8-byte Folded Reload
	ld	s8, 16(sp)                      # 8-byte Folded Reload
	ld	s9, 8(sp)                       # 8-byte Folded Reload
	addi	sp, sp, 96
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
