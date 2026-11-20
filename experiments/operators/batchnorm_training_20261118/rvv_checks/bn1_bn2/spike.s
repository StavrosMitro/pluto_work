	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"simple.c"
	.section	.rodata.cst4,"aM",@progbits,4
	.p2align	2, 0x0                          # -- Begin function kernel
.LCPI0_0:
	.word	0x3f666666                      # float 0.899999976
.LCPI0_1:
	.word	0x3dcccccd                      # float 0.100000001
.LCPI0_3:
	.word	0x3f800100                      # float 1.00003052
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
	addi	sp, sp, -160
	sd	ra, 152(sp)                     # 8-byte Folded Spill
	sd	s0, 144(sp)                     # 8-byte Folded Spill
	sd	s1, 136(sp)                     # 8-byte Folded Spill
	sd	s2, 128(sp)                     # 8-byte Folded Spill
	sd	s3, 120(sp)                     # 8-byte Folded Spill
	sd	s4, 112(sp)                     # 8-byte Folded Spill
	sd	s5, 104(sp)                     # 8-byte Folded Spill
	sd	s6, 96(sp)                      # 8-byte Folded Spill
	sd	s7, 88(sp)                      # 8-byte Folded Spill
	sd	s8, 80(sp)                      # 8-byte Folded Spill
	sd	s9, 72(sp)                      # 8-byte Folded Spill
	sd	s10, 64(sp)                     # 8-byte Folded Spill
	sd	s11, 56(sp)                     # 8-byte Folded Spill
	sd	a7, 48(sp)                      # 8-byte Folded Spill
	sd	a6, 40(sp)                      # 8-byte Folded Spill
	sd	a5, 32(sp)                      # 8-byte Folded Spill
	sd	a4, 24(sp)                      # 8-byte Folded Spill
	sd	a3, 16(sp)                      # 8-byte Folded Spill
	mv	a4, a2
	mv	a7, a1
	mv	a3, a0
	li	t0, 0
	ld	a0, 184(sp)
	sd	a0, 8(sp)                       # 8-byte Folded Spill
	ld	a0, 176(sp)
	sd	a0, 0(sp)                       # 8-byte Folded Spill
	ld	t3, 168(sp)
	ld	t4, 160(sp)
	lui	t5, 32
	li	t6, 1024
	fmv.w.x	fa5, zero
	li	s7, 32
	lui	a0, 229376
	li	s6, 63
	lui	a1, 260096
	add	s8, a3, t5
	add	s4, a2, t5
	add	s5, a7, t5
	fmv.w.x	fa4, a0
	fmv.w.x	fa3, a1
	li	s11, 8
	li	ra, 94
	lui	t2, 1
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
                                        #     Child Loop BB0_6 Depth 2
                                        #       Child Loop BB0_7 Depth 3
                                        #     Child Loop BB0_10 Depth 2
                                        #       Child Loop BB0_11 Depth 3
                                        #     Child Loop BB0_14 Depth 2
                                        #       Child Loop BB0_15 Depth 3
	li	s2, 0
	slli	s9, t0, 2
	#APP
	vsetvli	s0, t6, e32, m1, ta, ma
	#NO_APP
	ld	s10, 0(sp)                      # 8-byte Folded Reload
	add	s10, s10, s9
	add	s3, t3, s9
	slli	s1, s0, 2
	mv	a0, a3
	fmv.s	fa2, fa5
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
	li	a5, 0
	mv	a1, a0
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v1, (a1)
	vfmv.s.f	v31, fa2
	vfredosum.vs	v31, v1, v31
	vfmv.f.s	fa2, v31

	#NO_APP
	add	a5, a5, s0
	add	a1, a1, s1
	bltu	a5, t6, .LBB0_3
# %bb.4:                                #   in Loop: Header=BB0_2 Depth=2
	addi	s2, s2, 1
	add	a0, a0, t5
	bne	s2, s7, .LBB0_2
# %bb.5:                                #   in Loop: Header=BB0_1 Depth=1
	fsw	fa2, 0(s3)
	fmul.s	fa2, fa2, fa4
	ld	a0, 48(sp)                      # 8-byte Folded Reload
	add	a0, a0, s9
.Lpcrel_hi0:
	auipc	a1, %pcrel_hi(.LCPI0_0)
	flw	fa1, %pcrel_lo(.Lpcrel_hi0)(a1)
.Lpcrel_hi1:
	auipc	a1, %pcrel_hi(.LCPI0_1)
	flw	ft0, 0(a0)
	flw	fa0, %pcrel_lo(.Lpcrel_hi1)(a1)
	ld	a1, 32(sp)                      # 8-byte Folded Reload
	add	a1, a1, s9
	fsw	fa2, 0(a1)
	fmul.s	ft0, ft0, fa1
	fmul.s	ft1, fa2, fa0
	fadd.s	ft0, ft1, ft0
	fsw	ft0, 0(a0)
	li	s2, 31
	mv	a0, a3
	fmv.s	ft0, fa5
.LBB0_6:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_7 Depth 3
	li	a5, 0
	mv	a1, a0
.LBB0_7:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_6 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v1, (a1)
	vfsub.vf	v1, v1, fa2
	vfmul.vv	v1, v1, v1
	vfmv.s.f	v31, ft0
	vfredosum.vs	v31, v1, v31
	vfmv.f.s	ft0, v31

	#NO_APP
	add	a5, a5, s0
	add	a1, a1, s1
	bltu	a5, t6, .LBB0_7
# %bb.8:                                #   in Loop: Header=BB0_6 Depth=2
	addi	s2, s2, 1
	add	a0, a0, t5
	bne	s2, s6, .LBB0_6
# %bb.9:                                #   in Loop: Header=BB0_1 Depth=1
	li	s2, 0
	fsw	ft0, 0(s10)
	fmul.s	ft3, ft0, fa4
	ld	a0, 40(sp)                      # 8-byte Folded Reload
	add	a0, a0, s9
.Lpcrel_hi2:
	auipc	a1, %pcrel_hi(.LCPI0_2)
	ld	a2, 8(sp)                       # 8-byte Folded Reload
	add	a2, a2, s9
	ld	a5, 16(sp)                      # 8-byte Folded Reload
	add	a5, a5, s9
	fld	ft0, %pcrel_lo(.Lpcrel_hi2)(a1)
	ld	a1, 24(sp)                      # 8-byte Folded Reload
	add	a1, a1, s9
	fsw	ft3, 0(a0)
	fcvt.d.s	ft1, ft3
	fadd.d	ft0, ft1, ft0
	fcvt.s.d	ft0, ft0
	fsqrt.s	ft0, ft0
	fdiv.s	ft0, fa3, ft0
	fsw	ft0, 0(a2)
	li	a0, 128
	#APP
	vsetvli	a6, a0, e32, m1, ta, ma
	#NO_APP
	flw	ft1, 0(a5)
	flw	ft2, 0(a1)
	slli	s1, a6, 2
	mv	a1, a7
	mv	a2, a4
	mv	t1, a3
.LBB0_10:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_11 Depth 3
	slli	s0, s2, 7
	addi	a5, s0, 128
	mv	s10, a1
	mv	s3, a2
	mv	a0, t1
.LBB0_11:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v1, (a0)
	vfsub.vf	v1, v1, fa2
	vfmul.vf	v1, v1, ft0
	vse32.v	v1, (s3)
	vfmul.vf	v1, v1, ft1
	vfadd.vf	v1, v1, ft2
	vse32.v	v1, (s10)

	#NO_APP
	add	s0, s0, a6
	add	a0, a0, s1
	add	s3, s3, s1
	add	s10, s10, s1
	bltu	s0, a5, .LBB0_11
# %bb.12:                               #   in Loop: Header=BB0_10 Depth=2
	addi	s2, s2, 1
	addi	t1, t1, 512
	addi	a2, a2, 512
	addi	a1, a1, 512
	bne	s2, s11, .LBB0_10
# %bb.13:                               #   in Loop: Header=BB0_1 Depth=1
	add	s9, s9, t4
.Lpcrel_hi3:
	auipc	a0, %pcrel_hi(.LCPI0_3)
	flw	ft4, 0(s9)
	flw	ft5, %pcrel_lo(.Lpcrel_hi3)(a0)
	fmul.s	fa1, ft4, fa1
	fmul.s	ft3, ft3, ft5
	fmul.s	fa0, ft3, fa0
	fadd.s	fa1, fa0, fa1
	fsw	fa1, 0(s9)
	#APP
	vsetvli	s0, t6, e32, m1, ta, ma
	#NO_APP
	slli	s1, s0, 2
	li	s2, 63
	mv	s9, s5
	mv	s10, s4
	mv	s3, s8
.LBB0_14:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_15 Depth 3
	li	a0, 0
	mv	a1, s9
	mv	a2, s10
	mv	a5, s3
.LBB0_15:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_14 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v1, (a5)
	vfsub.vf	v1, v1, fa2
	vfmul.vf	v1, v1, ft0
	vse32.v	v1, (a2)
	vfmul.vf	v1, v1, ft1
	vfadd.vf	v1, v1, ft2
	vse32.v	v1, (a1)

	#NO_APP
	add	a0, a0, s0
	add	a5, a5, s1
	add	a2, a2, s1
	add	a1, a1, s1
	bltu	a0, t6, .LBB0_15
# %bb.16:                               #   in Loop: Header=BB0_14 Depth=2
	addi	s2, s2, 1
	add	s3, s3, t5
	add	s10, s10, t5
	add	s9, s9, t5
	bne	s2, ra, .LBB0_14
# %bb.17:                               #   in Loop: Header=BB0_1 Depth=1
	addi	t0, t0, 1
	add	a3, a3, t2
	add	a4, a4, t2
	add	a7, a7, t2
	add	s8, s8, t2
	add	s4, s4, t2
	add	s5, s5, t2
	bne	t0, s7, .LBB0_1
# %bb.18:
	ld	ra, 152(sp)                     # 8-byte Folded Reload
	ld	s0, 144(sp)                     # 8-byte Folded Reload
	ld	s1, 136(sp)                     # 8-byte Folded Reload
	ld	s2, 128(sp)                     # 8-byte Folded Reload
	ld	s3, 120(sp)                     # 8-byte Folded Reload
	ld	s4, 112(sp)                     # 8-byte Folded Reload
	ld	s5, 104(sp)                     # 8-byte Folded Reload
	ld	s6, 96(sp)                      # 8-byte Folded Reload
	ld	s7, 88(sp)                      # 8-byte Folded Reload
	ld	s8, 80(sp)                      # 8-byte Folded Reload
	ld	s9, 72(sp)                      # 8-byte Folded Reload
	ld	s10, 64(sp)                     # 8-byte Folded Reload
	ld	s11, 56(sp)                     # 8-byte Folded Reload
	addi	sp, sp, 160
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
