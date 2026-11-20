	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"simple.c"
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
	addi	sp, sp, -80
	sd	s0, 72(sp)                      # 8-byte Folded Spill
	sd	s1, 64(sp)                      # 8-byte Folded Spill
	sd	s2, 56(sp)                      # 8-byte Folded Spill
	sd	s3, 48(sp)                      # 8-byte Folded Spill
	sd	s4, 40(sp)                      # 8-byte Folded Spill
	sd	s5, 32(sp)                      # 8-byte Folded Spill
	sd	s6, 24(sp)                      # 8-byte Folded Spill
	sd	s7, 16(sp)                      # 8-byte Folded Spill
	sd	s8, 8(sp)                       # 8-byte Folded Spill
	li	t3, 0
	ld	t0, 96(sp)
	ld	t1, 88(sp)
	ld	t2, 80(sp)
	li	t4, 32
	fmv.w.x	fa5, zero
	li	s6, 1
	#APP
	vsetvli	t5, t4, e32, m1, ta, ma
	#NO_APP
	slli	t6, t5, 11
	slli	s6, s6, 11
	li	s2, 512
	mv	s3, a4
	mv	s4, a1
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
	li	s7, 0
	#APP
	vfmv.s.f	v28, fa5
	vfmv.s.f	v29, fa5
	vfmv.s.f	v30, fa5
	vfmv.s.f	v31, fa5

	#NO_APP
	slli	s5, t3, 2
	add	s0, a2, s5
	flw	fa4, 0(s0)
	mv	s8, s3
	mv	s1, s4
	mv	s0, a0
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	#APP
	vlse32.v	v0, (s0), s6
	vlse32.v	v1, (s1), s6
	vfmul.vv	v2, v1, v0
	vfredosum.vs	v28, v2, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa4
	vsse32.v	v0, (s8), s6
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v2, v0, v1
	vfredosum.vs	v31, v2, v31

	#NO_APP
	add	s7, s7, t5
	add	s0, s0, t6
	add	s1, s1, t6
	add	s8, s8, t6
	bltu	s7, t4, .LBB0_2
# %bb.3:                                #   in Loop: Header=BB0_1 Depth=1
	#APP
	vfmv.f.s	fa4, v28
	vfmv.f.s	fa3, v29
	vfmv.f.s	fa2, v30
	vfmv.f.s	fa1, v31

	#NO_APP
	add	s0, a5, s5
	fsw	fa4, 0(s0)
	add	s0, a6, s5
	fsw	fa3, 0(s0)
	add	s0, a7, s5
	add	s5, s5, t2
	addi	t3, t3, 1
	addi	a0, a0, 4
	addi	s4, s4, 4
	fsw	fa2, 0(s0)
	fsw	fa1, 0(s5)
	addi	s3, s3, 4
	bne	t3, s2, .LBB0_1
# %bb.4:
	addi	a0, t0, 2047
.Lpcrel_hi0:
	auipc	a2, %pcrel_hi(.LCPI0_0)
	fld	fa5, %pcrel_lo(.Lpcrel_hi0)(a2)
	addi	a0, a0, 1
	lui	a2, 260096
	fmv.w.x	fa4, a2
	mv	a2, t0
.LBB0_5:                                # =>This Inner Loop Header: Depth=1
	flw	fa3, 0(a3)
	fcvt.d.s	fa3, fa3
	fadd.d	fa3, fa3, fa5
	fcvt.s.d	fa3, fa3
	fsqrt.s	fa3, fa3
	fdiv.s	fa3, fa4, fa3
	fsw	fa3, 0(a2)
	addi	a2, a2, 4
	addi	a3, a3, 4
	bne	a2, a0, .LBB0_5
# %bb.6:
	li	t3, 0
	li	t4, 32
	lui	a0, 249856
	li	a5, 1
	#APP
	vsetvli	t5, t4, e32, m1, ta, ma
	#NO_APP
	fmv.w.x	fa5, a0
	slli	a5, a5, 11
	slli	a2, t5, 11
	li	a6, 512
.LBB0_7:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_8 Depth 2
	li	s1, 0
	slli	a0, t3, 2
	add	a3, a7, a0
	add	s0, t2, a0
	add	a0, a0, t0
	flw	fa4, 0(a3)
	flw	fa3, 0(s0)
	flw	fa2, 0(a0)
	mv	a3, t1
	mv	s0, a1
	mv	a0, a4
.LBB0_8:                                #   Parent Loop BB0_7 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	#APP
	vlse32.v	v0, (a0), a5
	vlse32.v	v1, (s0), a5
	vfmul.vf	v1, v1, fa3
	vfadd.vf	v1, v1, fa4
	vfmul.vf	v1, v1, fa5
	vfsub.vv	v0, v0, v1
	vfmul.vf	v0, v0, fa2
	vsse32.v	v0, (a3), a5

	#NO_APP
	add	s1, s1, t5
	add	a0, a0, a2
	add	s0, s0, a2
	add	a3, a3, a2
	bltu	s1, t4, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_7 Depth=1
	addi	t3, t3, 1
	addi	a4, a4, 4
	addi	a1, a1, 4
	addi	t1, t1, 4
	bne	t3, a6, .LBB0_7
# %bb.10:
	ld	s0, 72(sp)                      # 8-byte Folded Reload
	ld	s1, 64(sp)                      # 8-byte Folded Reload
	ld	s2, 56(sp)                      # 8-byte Folded Reload
	ld	s3, 48(sp)                      # 8-byte Folded Reload
	ld	s4, 40(sp)                      # 8-byte Folded Reload
	ld	s5, 32(sp)                      # 8-byte Folded Reload
	ld	s6, 24(sp)                      # 8-byte Folded Reload
	ld	s7, 16(sp)                      # 8-byte Folded Reload
	ld	s8, 8(sp)                       # 8-byte Folded Reload
	addi	sp, sp, 80
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
