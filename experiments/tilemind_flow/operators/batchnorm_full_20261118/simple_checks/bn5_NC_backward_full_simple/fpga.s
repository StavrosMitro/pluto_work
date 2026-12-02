	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_c2p0_zicsr2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zve32f1p0_zve32x1p0_zve64f1p0_zve64x1p0_zvl32b1p0_zvl64b1p0"
	.file	"simple.c"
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
	mv	s2, a7
	mv	s3, a4
	mv	s9, a3
	mv	s6, a1
	li	t0, 0
	ld	s5, 112(sp)
	ld	s8, 104(sp)
	ld	s7, 96(sp)
	li	t4, 32
	fmv.w.x	fa5, zero
	li	t6, 1
	#APP
	vsetvli	t5, t4, e32, m1, ta, ma
	#NO_APP
	slli	s1, t5, 11
	slli	t6, t6, 11
	li	a7, 512
	mv	t1, a4
	mv	t2, a1
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
	li	s0, 0
	#APP
	vfmv.s.f	v28, fa5
	vfmv.s.f	v29, fa5
	vfmv.s.f	v30, fa5
	vfmv.s.f	v31, fa5

	#NO_APP
	slli	t3, t0, 2
	add	a1, a2, t3
	flw	fa4, 0(a1)
	mv	a4, t1
	mv	a1, t2
	mv	a3, a0
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	#APP
	vlse32.v	v0, (a3), t6
	vlse32.v	v1, (a1), t6
	vfmul.vv	v2, v1, v0
	vfredosum.vs	v28, v2, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa4
	vsse32.v	v0, (a4), t6
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v2, v0, v1
	vfredosum.vs	v31, v2, v31

	#NO_APP
	add	s0, s0, t5
	add	a3, a3, s1
	add	a1, a1, s1
	add	a4, a4, s1
	bltu	s0, t4, .LBB0_2
# %bb.3:                                #   in Loop: Header=BB0_1 Depth=1
	#APP
	vfmv.f.s	fa4, v28
	vfmv.f.s	fa3, v29
	vfmv.f.s	fa2, v30
	vfmv.f.s	fa1, v31

	#NO_APP
	add	a1, a5, t3
	fsw	fa4, 0(a1)
	add	a1, a6, t3
	fsw	fa3, 0(a1)
	add	a1, s2, t3
	add	t3, t3, s7
	addi	t0, t0, 1
	addi	a0, a0, 4
	addi	t2, t2, 4
	fsw	fa2, 0(a1)
	fsw	fa1, 0(t3)
	addi	t1, t1, 4
	bne	t0, a7, .LBB0_1
# %bb.4:
	addi	s0, s5, 2047
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(.LCPI0_0)
	ld	s4, %pcrel_lo(.Lpcrel_hi0)(a0)
	addi	s0, s0, 1
	lui	a0, 260096
	fmv.w.x	fa5, a0
	fsw	fa5, 4(sp)                      # 4-byte Folded Spill
	mv	s1, s5
.LBB0_5:                                # =>This Inner Loop Header: Depth=1
	lw	a0, 0(s9)
	call	__extendsfdf2
	mv	a1, s4
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa5, a0
	fsqrt.s	fa5, fa5
	flw	fa4, 4(sp)                      # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 0(s1)
	addi	s1, s1, 4
	addi	s9, s9, 4
	bne	s1, s0, .LBB0_5
# %bb.6:
	li	a7, 0
	li	a1, 32
	lui	a2, 249856
	li	a3, 1
	#APP
	vsetvli	a0, a1, e32, m1, ta, ma
	#NO_APP
	fmv.w.x	fa5, a2
	slli	a3, a3, 11
	slli	a5, a0, 11
	li	a6, 512
.LBB0_7:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_8 Depth 2
	li	a2, 0
	slli	a4, a7, 2
	add	s1, s2, a4
	add	s0, s7, a4
	add	a4, a4, s5
	flw	fa4, 0(s1)
	flw	fa3, 0(s0)
	flw	fa2, 0(a4)
	mv	a4, s8
	mv	s1, s6
	mv	s0, s3
.LBB0_8:                                #   Parent Loop BB0_7 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	#APP
	vlse32.v	v0, (s0), a3
	vlse32.v	v1, (s1), a3
	vfmul.vf	v1, v1, fa3
	vfadd.vf	v1, v1, fa4
	vfmul.vf	v1, v1, fa5
	vfsub.vv	v0, v0, v1
	vfmul.vf	v0, v0, fa2
	vsse32.v	v0, (a4), a3

	#NO_APP
	add	a2, a2, a0
	add	s0, s0, a5
	add	s1, s1, a5
	add	a4, a4, a5
	bltu	a2, a1, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_7 Depth=1
	addi	a7, a7, 1
	addi	s3, s3, 4
	addi	s6, s6, 4
	addi	s8, s8, 4
	bne	a7, a6, .LBB0_7
# %bb.10:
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
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
