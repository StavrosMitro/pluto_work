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
	.word	0x3f800100                      # float 1.00003052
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
	addi	sp, sp, -240
	sd	ra, 232(sp)                     # 8-byte Folded Spill
	sd	s0, 224(sp)                     # 8-byte Folded Spill
	sd	s1, 216(sp)                     # 8-byte Folded Spill
	sd	s2, 208(sp)                     # 8-byte Folded Spill
	sd	s3, 200(sp)                     # 8-byte Folded Spill
	sd	s4, 192(sp)                     # 8-byte Folded Spill
	sd	s5, 184(sp)                     # 8-byte Folded Spill
	sd	s6, 176(sp)                     # 8-byte Folded Spill
	sd	s7, 168(sp)                     # 8-byte Folded Spill
	sd	s8, 160(sp)                     # 8-byte Folded Spill
	sd	s9, 152(sp)                     # 8-byte Folded Spill
	sd	s10, 144(sp)                    # 8-byte Folded Spill
	sd	s11, 136(sp)                    # 8-byte Folded Spill
	sd	a7, 88(sp)                      # 8-byte Folded Spill
	sd	a6, 80(sp)                      # 8-byte Folded Spill
	sd	a5, 72(sp)                      # 8-byte Folded Spill
	sd	a4, 64(sp)                      # 8-byte Folded Spill
	sd	a3, 56(sp)                      # 8-byte Folded Spill
	mv	s9, a0
	li	s7, 0
	ld	a0, 264(sp)
	sd	a0, 48(sp)                      # 8-byte Folded Spill
	ld	a0, 256(sp)
	sd	a0, 40(sp)                      # 8-byte Folded Spill
	ld	a0, 248(sp)
	sd	a0, 32(sp)                      # 8-byte Folded Spill
	ld	a0, 240(sp)
	sd	a0, 24(sp)                      # 8-byte Folded Spill
	lui	s3, 32
	li	s4, 1024
	fmv.w.x	fa3, zero
	li	s5, 32
	lui	a0, 229376
	li	s6, 63
	lui	a3, 260096
	add	t2, s9, s3
	add	t3, a2, s3
	add	s8, a1, s3
	fmv.w.x	fa2, a0
	fmv.w.x	fa5, a3
	fsw	fa5, 12(sp)                     # 4-byte Folded Spill
	li	s2, 8
	li	s10, 94
	fsw	fa3, 20(sp)                     # 4-byte Folded Spill
	fsw	fa2, 16(sp)                     # 4-byte Folded Spill
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
                                        #     Child Loop BB0_6 Depth 2
                                        #       Child Loop BB0_7 Depth 3
                                        #     Child Loop BB0_10 Depth 2
                                        #       Child Loop BB0_11 Depth 3
                                        #     Child Loop BB0_14 Depth 2
                                        #       Child Loop BB0_15 Depth 3
	li	a3, 0
	slli	s11, s7, 2
	ld	a6, 40(sp)                      # 8-byte Folded Reload
	add	a6, a6, s11
	sw	zero, 0(a6)
	#APP
	vsetvli	a4, s4, e32, m8, ta, ma
	#NO_APP
	#APP
	vfmv.s.f	v31, fa3

	#NO_APP
	ld	a7, 32(sp)                      # 8-byte Folded Reload
	add	a7, a7, s11
	slli	s1, a4, 2
	mv	s0, s9
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
	li	a0, 0
	mv	a5, s0
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a5)

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a0, a0, a4
	add	a5, a5, s1
	bltu	a0, s4, .LBB0_3
# %bb.4:                                #   in Loop: Header=BB0_2 Depth=2
	addi	a3, a3, 1
	add	s0, s0, s3
	bne	a3, s5, .LBB0_2
# %bb.5:                                #   in Loop: Header=BB0_1 Depth=1
	sd	t3, 112(sp)                     # 8-byte Folded Spill
	sd	t2, 120(sp)                     # 8-byte Folded Spill
	mv	s0, a1
	sd	a2, 128(sp)                     # 8-byte Folded Spill
	#APP
	vfmv.f.s	fa5, v31

	#NO_APP
.Lpcrel_hi0:
	auipc	a1, %pcrel_hi(.LCPI0_0)
	flw	fa0, %pcrel_lo(.Lpcrel_hi0)(a1)
.Lpcrel_hi1:
	auipc	a1, %pcrel_hi(.LCPI0_1)
	flw	ft0, %pcrel_lo(.Lpcrel_hi1)(a1)
	ld	a1, 88(sp)                      # 8-byte Folded Reload
	add	a1, a1, s11
	flw	fa4, 0(a1)
	fsw	fa5, 0(a7)
	ld	a3, 72(sp)                      # 8-byte Folded Reload
	add	a3, a3, s11
	fmul.s	fa1, fa5, fa2
	fsw	fa1, 0(a3)
	fsw	fa0, 104(sp)                    # 4-byte Folded Spill
	fmul.s	fa5, fa4, fa0
	fsw	ft0, 100(sp)                    # 4-byte Folded Spill
	fmul.s	fa4, fa1, ft0
	fadd.s	fa5, fa4, fa5
	fsw	fa5, 0(a1)
	#APP
	vfmv.s.f	v31, fa3

	#NO_APP
	li	a3, 31
	mv	a0, s9
.LBB0_6:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_7 Depth 3
	li	a5, 0
	mv	a1, a0
.LBB0_7:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_6 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a1)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a5, a5, a4
	add	a1, a1, s1
	bltu	a5, s4, .LBB0_7
# %bb.8:                                #   in Loop: Header=BB0_6 Depth=2
	addi	a3, a3, 1
	add	a0, a0, s3
	bne	a3, s6, .LBB0_6
# %bb.9:                                #   in Loop: Header=BB0_1 Depth=1
	#APP
	vfmv.f.s	fa5, v31

	#NO_APP
	fsw	fa5, 0(a6)
	ld	a0, 80(sp)                      # 8-byte Folded Reload
	add	a0, a0, s11
	fmul.s	fa5, fa5, fa2
	fsw	fa5, 0(a0)
	fsw	fa5, 96(sp)                     # 4-byte Folded Spill
	fmv.x.w	a0, fa5
	fsw	fa1, 108(sp)                    # 4-byte Folded Spill
	call	__extendsfdf2
.Lpcrel_hi2:
	auipc	a1, %pcrel_hi(.LCPI0_2)
	ld	a1, %pcrel_lo(.Lpcrel_hi2)(a1)
	call	__adddf3
	call	__truncdfsf2
	flw	fa0, 108(sp)                    # 4-byte Folded Reload
	li	a6, 0
	fmv.w.x	fa5, a0
	ld	a0, 48(sp)                      # 8-byte Folded Reload
	add	a0, a0, s11
	ld	t2, 56(sp)                      # 8-byte Folded Reload
	add	t2, t2, s11
	fsqrt.s	fa5, fa5
	flw	fa4, 12(sp)                     # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 0(a0)
	li	a0, 128
	#APP
	vsetvli	t3, a0, e32, m1, ta, ma
	#NO_APP
	ld	a3, 64(sp)                      # 8-byte Folded Reload
	add	t4, a3, s11
	slli	a0, t3, 2
	mv	a1, s0
	mv	a7, s0
	ld	a2, 128(sp)                     # 8-byte Folded Reload
	mv	t0, a2
	mv	t1, s9
.LBB0_10:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_11 Depth 3
	slli	a3, a6, 7
	addi	a5, a3, 128
	mv	a4, a7
	mv	s0, t0
	mv	s1, t1
.LBB0_11:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (s1)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa0
	vfmul.vf	v0, v0, fa5

	#NO_APP
	#APP
	vse32.v	v0, (s0)

	#NO_APP
	flw	fa4, 0(t2)
	flw	fa3, 0(t4)
	#APP
	vfmul.vf	v0, v0, fa4
	vfadd.vf	v0, v0, fa3

	#NO_APP
	#APP
	vse32.v	v0, (a4)

	#NO_APP
	add	a3, a3, t3
	add	s1, s1, a0
	add	s0, s0, a0
	add	a4, a4, a0
	bltu	a3, a5, .LBB0_11
# %bb.12:                               #   in Loop: Header=BB0_10 Depth=2
	addi	a6, a6, 1
	addi	t1, t1, 512
	addi	t0, t0, 512
	addi	a7, a7, 512
	bne	a6, s2, .LBB0_10
# %bb.13:                               #   in Loop: Header=BB0_1 Depth=1
	ld	a0, 24(sp)                      # 8-byte Folded Reload
	add	s11, s11, a0
.Lpcrel_hi3:
	auipc	a0, %pcrel_hi(.LCPI0_3)
	flw	fa2, 0(s11)
	flw	fa1, %pcrel_lo(.Lpcrel_hi3)(a0)
	flw	ft0, 104(sp)                    # 4-byte Folded Reload
	fmul.s	fa2, fa2, ft0
	flw	ft0, 96(sp)                     # 4-byte Folded Reload
	fmul.s	fa1, ft0, fa1
	flw	ft0, 100(sp)                    # 4-byte Folded Reload
	fmul.s	fa1, fa1, ft0
	fadd.s	fa2, fa1, fa2
	fsw	fa2, 0(s11)
	#APP
	vsetvli	s0, s4, e32, m8, ta, ma
	#NO_APP
	slli	s1, s0, 2
	li	a6, 63
	mv	a7, s8
	ld	t3, 112(sp)                     # 8-byte Folded Reload
	mv	t0, t3
	ld	t2, 120(sp)                     # 8-byte Folded Reload
	mv	t1, t2
	flw	fa2, 16(sp)                     # 4-byte Folded Reload
.LBB0_14:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_15 Depth 3
	li	a0, 0
	mv	a3, a7
	mv	a4, t0
	mv	a5, t1
.LBB0_15:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_14 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a5)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa0
	vfmul.vf	v0, v0, fa5

	#NO_APP
	#APP
	vse32.v	v0, (a4)

	#NO_APP
	#APP
	vfmul.vf	v0, v0, fa4
	vfadd.vf	v0, v0, fa3

	#NO_APP
	#APP
	vse32.v	v0, (a3)

	#NO_APP
	add	a0, a0, s0
	add	a5, a5, s1
	add	a4, a4, s1
	add	a3, a3, s1
	bltu	a0, s4, .LBB0_15
# %bb.16:                               #   in Loop: Header=BB0_14 Depth=2
	addi	a6, a6, 1
	add	t1, t1, s3
	add	t0, t0, s3
	add	a7, a7, s3
	bne	a6, s10, .LBB0_14
# %bb.17:                               #   in Loop: Header=BB0_1 Depth=1
	addi	s7, s7, 1
	lui	a0, 1
	add	s9, s9, a0
	add	a2, a2, a0
	add	a1, a1, a0
	add	t2, t2, a0
	add	t3, t3, a0
	add	s8, s8, a0
	flw	fa3, 20(sp)                     # 4-byte Folded Reload
	bne	s7, s5, .LBB0_1
# %bb.18:
	ld	ra, 232(sp)                     # 8-byte Folded Reload
	ld	s0, 224(sp)                     # 8-byte Folded Reload
	ld	s1, 216(sp)                     # 8-byte Folded Reload
	ld	s2, 208(sp)                     # 8-byte Folded Reload
	ld	s3, 200(sp)                     # 8-byte Folded Reload
	ld	s4, 192(sp)                     # 8-byte Folded Reload
	ld	s5, 184(sp)                     # 8-byte Folded Reload
	ld	s6, 176(sp)                     # 8-byte Folded Reload
	ld	s7, 168(sp)                     # 8-byte Folded Reload
	ld	s8, 160(sp)                     # 8-byte Folded Reload
	ld	s9, 152(sp)                     # 8-byte Folded Reload
	ld	s10, 144(sp)                    # 8-byte Folded Reload
	ld	s11, 136(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 240
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
