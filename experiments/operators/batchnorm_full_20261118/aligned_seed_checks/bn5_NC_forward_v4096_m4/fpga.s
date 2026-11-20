	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_c2p0_zicsr2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zve32f1p0_zve32x1p0_zve64f1p0_zve64x1p0_zvl32b1p0_zvl64b1p0"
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
	mv	s6, a6
	mv	s4, a5
	mv	s3, a3
	mv	s5, a2
	mv	s10, a1
	mv	s11, a0
	li	t2, 0
	ld	s2, 152(sp)
	ld	a6, 144(sp)
	ld	t1, 136(sp)
	ld	s9, 128(sp)
	li	a5, 32
	fmv.w.x	fa5, zero
	li	a0, 1
	#APP
	vsetvli	s1, a5, e32, m1, ta, ma
	#NO_APP
	slli	a2, s1, 11
	slli	a0, a0, 11
	li	t0, 512
	mv	a1, s11
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
	li	a3, 0
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	mv	s0, a1
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	#APP
	vlse32.v	v0, (s0), a0
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a3, a3, s1
	add	s0, s0, a2
	bltu	a3, a5, .LBB0_2
# %bb.3:                                #   in Loop: Header=BB0_1 Depth=1
	#APP
	vfmv.f.s	fa4, v31
	#NO_APP
	slli	a3, t2, 2
	addi	t2, t2, 1
	add	a3, a3, t1
	fsw	fa4, 0(a3)
	addi	a1, a1, 4
	bne	t2, t0, .LBB0_1
# %bb.4:
	sd	a4, 8(sp)                       # 8-byte Folded Spill
	addi	a0, a7, 2047
.Lpcrel_hi0:
	auipc	a1, %pcrel_hi(.LCPI0_0)
	flw	fa1, %pcrel_lo(.Lpcrel_hi0)(a1)
.Lpcrel_hi1:
	auipc	a1, %pcrel_hi(.LCPI0_1)
	flw	fa0, %pcrel_lo(.Lpcrel_hi1)(a1)
	addi	a0, a0, 1
	lui	a1, 249856
	fmv.w.x	fa4, a1
	mv	a4, s4
.LBB0_5:                                # =>This Inner Loop Header: Depth=1
	flw	fa3, 0(t1)
	flw	fa2, 0(a7)
	fmul.s	fa3, fa3, fa4
	fmul.s	fa2, fa2, fa1
	fsw	fa3, 0(a4)
	fmul.s	fa3, fa3, fa0
	fadd.s	fa3, fa3, fa2
	fsw	fa3, 0(a7)
	addi	a7, a7, 4
	addi	a4, a4, 4
	addi	t1, t1, 4
	bne	a7, a0, .LBB0_5
# %bb.6:
	li	s0, 0
	li	a5, 1
	li	a4, 32
	lui	a0, 249856
	slli	a5, a5, 11
	fmv.w.x	fa4, a0
	li	a7, 512
	mv	a0, s11
.LBB0_7:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_8 Depth 2
	li	a1, 0
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	slli	t0, s0, 2
	add	a3, s4, t0
	flw	fa3, 0(a3)
	mv	a3, a0
.LBB0_8:                                #   Parent Loop BB0_7 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	#APP
	vlse32.v	v0, (a3), a5
	vfsub.vf	v0, v0, fa3
	vfmul.vv	v0, v0, v0
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a1, a1, s1
	add	a3, a3, a2
	bltu	a1, a4, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_7 Depth=1
	#APP
	vfmv.f.s	fa3, v31
	#NO_APP
	add	a1, a6, t0
	add	t0, t0, s6
	addi	s0, s0, 1
	fsw	fa3, 0(a1)
	fmul.s	fa3, fa3, fa4
	fsw	fa3, 0(t0)
	addi	a0, a0, 4
	bne	s0, a7, .LBB0_7
# %bb.10:
	fsw	fa0, 0(sp)                      # 4-byte Folded Spill
	fsw	fa1, 4(sp)                      # 4-byte Folded Spill
	addi	s0, s2, 2047
.Lpcrel_hi2:
	auipc	a0, %pcrel_hi(.LCPI0_2)
	ld	s7, %pcrel_lo(.Lpcrel_hi2)(a0)
	addi	s0, s0, 1
	lui	a0, 260096
	fmv.w.x	fa5, a0
	fsw	fa5, 20(sp)                     # 4-byte Folded Spill
	mv	s1, s6
	mv	s8, s2
.LBB0_11:                               # =>This Inner Loop Header: Depth=1
	lw	a0, 0(s1)
	call	__extendsfdf2
	mv	a1, s7
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa5, a0
	fsqrt.s	fa5, fa5
	flw	fa4, 20(sp)                     # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 0(s8)
	addi	s8, s8, 4
	addi	s1, s1, 4
	bne	s8, s0, .LBB0_11
# %bb.12:
	li	t0, 0
	li	a6, 512
	#APP
	vsetvli	a7, a6, e32, m4, ta, ma
	#NO_APP
	slli	s0, a7, 2
	mv	a4, s11
	mv	a5, s4
	mv	a3, s2
	mv	a2, s5
	mv	a1, s3
	ld	t4, 8(sp)                       # 8-byte Folded Reload
	mv	s1, t4
	mv	a0, s10
.LBB0_13:                               # =>This Inner Loop Header: Depth=1
	#APP
	vle32.v	v0, (a4)

	#NO_APP
	add	t0, t0, a7
	#APP
	vle32.v	v4, (a5)
	vfsub.vv	v0, v0, v4
	vle32.v	v4, (a3)
	vfmul.vv	v0, v0, v4
	vse32.v	v0, (a2)
	vle32.v	v4, (a1)
	vfmul.vv	v0, v0, v4
	vle32.v	v4, (s1)
	vfadd.vv	v0, v0, v4
	vse32.v	v0, (a0)

	#NO_APP
	add	a0, a0, s0
	add	s1, s1, s0
	add	a1, a1, s0
	add	a2, a2, s0
	add	a3, a3, s0
	add	a5, a5, s0
	add	a4, a4, s0
	bltu	t0, a6, .LBB0_13
# %bb.14:
.Lpcrel_hi3:
	auipc	a0, %pcrel_hi(.LCPI0_3)
	flw	fa5, %pcrel_lo(.Lpcrel_hi3)(a0)
	addi	a0, s6, 2047
	addi	a0, a0, 1
	flw	fa2, 4(sp)                      # 4-byte Folded Reload
	flw	fa1, 0(sp)                      # 4-byte Folded Reload
.LBB0_15:                               # =>This Inner Loop Header: Depth=1
	flw	fa4, 0(s9)
	flw	fa3, 0(s6)
	addi	s6, s6, 4
	fmul.s	fa4, fa4, fa2
	fmul.s	fa3, fa3, fa5
	fmul.s	fa3, fa3, fa1
	fadd.s	fa4, fa4, fa3
	fsw	fa4, 0(s9)
	addi	s9, s9, 4
	bne	s6, a0, .LBB0_15
# %bb.16:
	li	a7, 0
	li	t0, 32
	li	a2, 1
	slli	t1, a2, 11
	li	a6, 512
.LBB0_17:                               # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_18 Depth 2
	slli	a4, a7, 2
	add	t2, s4, a4
	add	t3, s2, a4
	add	s0, s3, a4
	add	a3, t4, a4
	li	a0, 1
.LBB0_18:                               #   Parent Loop BB0_17 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	sub	a1, t0, a0
	slli	a2, a0, 11
	#APP
	vsetvli	a1, a1, e32, m1, ta, ma
	#NO_APP
	add	a5, s11, a2
	add	s1, s5, a2
	flw	fa5, 0(t2)
	flw	fa4, 0(t3)
	flw	fa3, 0(s0)
	flw	fa2, 0(a3)
	add	a5, a5, a4
	add	s1, s1, a4
	add	a2, a2, s10
	add	a2, a2, a4
	#APP
	vlse32.v	v0, (a5), t1
	vfsub.vf	v0, v0, fa5
	vfmul.vf	v0, v0, fa4
	vsse32.v	v0, (s1), t1
	vfmul.vf	v0, v0, fa3
	vfadd.vf	v0, v0, fa2
	vsse32.v	v0, (a2), t1

	#NO_APP
	add	a0, a0, a1
	bltu	a0, t0, .LBB0_18
# %bb.19:                               #   in Loop: Header=BB0_17 Depth=1
	addi	a7, a7, 1
	bne	a7, a6, .LBB0_17
# %bb.20:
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
