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
	.word	0x3f800400                      # float 1.00012207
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
	addi	sp, sp, -304
	sd	ra, 296(sp)                     # 8-byte Folded Spill
	sd	s0, 288(sp)                     # 8-byte Folded Spill
	sd	s1, 280(sp)                     # 8-byte Folded Spill
	sd	s2, 272(sp)                     # 8-byte Folded Spill
	sd	s3, 264(sp)                     # 8-byte Folded Spill
	sd	s4, 256(sp)                     # 8-byte Folded Spill
	sd	s5, 248(sp)                     # 8-byte Folded Spill
	sd	s6, 240(sp)                     # 8-byte Folded Spill
	sd	s7, 232(sp)                     # 8-byte Folded Spill
	sd	s8, 224(sp)                     # 8-byte Folded Spill
	sd	s9, 216(sp)                     # 8-byte Folded Spill
	sd	s10, 208(sp)                    # 8-byte Folded Spill
	sd	s11, 200(sp)                    # 8-byte Folded Spill
	mv	s4, a5
	mv	t4, a0
	li	t5, 0
	li	s1, 0
	ld	ra, 328(sp)
	ld	t6, 320(sp)
	ld	s10, 312(sp)
	ld	a0, 304(sp)
	sd	a0, 160(sp)                     # 8-byte Folded Spill
	lui	s5, 16
	li	s6, 2
	li	s3, 256
	li	s9, 32
	lui	t0, 233472
	li	s7, 63
	lui	a5, 260096
	add	a0, t4, s5
	sd	a0, 152(sp)                     # 8-byte Folded Spill
	add	a0, a2, s5
	sd	a0, 144(sp)                     # 8-byte Folded Spill
	sd	a1, 168(sp)                     # 8-byte Folded Spill
	add	a1, a1, s5
	sd	a1, 136(sp)                     # 8-byte Folded Spill
	fmv.w.x	fa3, t0
	fmv.w.x	fa2, a5
	li	s8, 94
	li	a0, 1
	slli	a0, a0, 11
	sd	a0, 0(sp)                       # 8-byte Folded Spill
	sd	ra, 192(sp)                     # 8-byte Folded Spill
	sd	t6, 128(sp)                     # 8-byte Folded Spill
	sd	a6, 48(sp)                      # 8-byte Folded Spill
	sd	a6, 176(sp)                     # 8-byte Folded Spill
	sd	s10, 120(sp)                    # 8-byte Folded Spill
	mv	a5, s4
	sd	a4, 40(sp)                      # 8-byte Folded Spill
	sd	a3, 32(sp)                      # 8-byte Folded Spill
	sd	t6, 24(sp)                      # 8-byte Folded Spill
	sd	s10, 16(sp)                     # 8-byte Folded Spill
	fsw	fa3, 12(sp)                     # 4-byte Folded Spill
	fsw	fa2, 188(sp)                    # 4-byte Folded Spill
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #     Child Loop BB0_8 Depth 2
                                        #     Child Loop BB0_10 Depth 2
                                        #     Child Loop BB0_12 Depth 2
                                        #       Child Loop BB0_13 Depth 3
                                        #         Child Loop BB0_14 Depth 4
                                        #     Child Loop BB0_18 Depth 2
                                        #     Child Loop BB0_20 Depth 2
                                        #     Child Loop BB0_22 Depth 2
                                        #       Child Loop BB0_23 Depth 3
                                        #     Child Loop BB0_26 Depth 2
                                        #     Child Loop BB0_28 Depth 2
                                        #       Child Loop BB0_29 Depth 3
                                        #         Child Loop BB0_30 Depth 4
	sd	a5, 96(sp)                      # 8-byte Folded Spill
	sd	s1, 72(sp)                      # 8-byte Folded Spill
	slli	a0, s1, 3
	addi	a6, a0, 8
	add	a1, s10, a0
	add	a0, a0, t6
	ld	s11, 48(sp)                     # 8-byte Folded Reload
	add	s11, s11, a6
	ld	s2, 192(sp)                     # 8-byte Folded Reload
	add	s2, s2, a6
	add	a6, a6, s4
	sw	zero, 0(a0)
	sw	zero, 4(a0)
	sw	zero, 0(a1)
	sw	zero, 4(a1)
	#APP
	vsetvli	s1, s3, e32, m8, ta, ma
	#NO_APP
	slli	a1, s1, 2
	mv	t1, t4
	mv	t2, t5
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
	li	t3, 0
	slli	t0, t2, 2
	add	t0, t0, s10
	flw	fa5, 0(t0)
	#APP
	vfmv.s.f	v24, fa5

	#NO_APP
	mv	a5, t1
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_4 Depth 4
	li	s0, 0
	mv	a0, a5
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a0)

	#NO_APP
	#APP
	vfredosum.vs	v24, v0, v24

	#NO_APP
	add	s0, s0, s1
	add	a0, a0, a1
	bltu	s0, s3, .LBB0_4
# %bb.5:                                #   in Loop: Header=BB0_3 Depth=3
	addi	t3, t3, 1
	add	a5, a5, s5
	bne	t3, s9, .LBB0_3
# %bb.6:                                #   in Loop: Header=BB0_2 Depth=2
	#APP
	vfmv.f.s	fa5, v24

	#NO_APP
	addi	t2, t2, 1
	fsw	fa5, 0(t0)
	addi	t1, t1, 1024
	bne	t2, s6, .LBB0_2
# %bb.7:                                #   in Loop: Header=BB0_1 Depth=1
	ld	a0, 120(sp)                     # 8-byte Folded Reload
	ld	s0, 96(sp)                      # 8-byte Folded Reload
	mv	a5, s0
.LBB0_8:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa5, 0(a0)
	fmul.s	fa5, fa5, fa3
	fsw	fa5, 0(a5)
	addi	a5, a5, 4
	addi	a0, a0, 4
	bne	a5, a6, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_1 Depth=1
	mv	a5, a7
	mv	a0, s0
.LBB0_10:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa5, 0(a5)
.Lpcrel_hi0:
	auipc	s0, %pcrel_hi(.LCPI0_0)
	flw	fa4, 0(a0)
	flw	fa1, %pcrel_lo(.Lpcrel_hi0)(s0)
.Lpcrel_hi1:
	auipc	s0, %pcrel_hi(.LCPI0_1)
	flw	fa0, %pcrel_lo(.Lpcrel_hi1)(s0)
	addi	a0, a0, 4
	fmul.s	fa5, fa5, fa1
	fmul.s	fa4, fa4, fa0
	fadd.s	fa5, fa5, fa4
	fsw	fa5, 0(a5)
	addi	a5, a5, 4
	bne	a0, a6, .LBB0_10
# %bb.11:                               #   in Loop: Header=BB0_1 Depth=1
	sd	a2, 80(sp)                      # 8-byte Folded Spill
	mv	t0, t4
	mv	t1, t5
.LBB0_12:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_13 Depth 3
                                        #         Child Loop BB0_14 Depth 4
	slli	a5, t1, 2
	add	a6, t6, a5
	flw	fa5, 0(a6)
	#APP
	vfmv.s.f	v24, fa5

	#NO_APP
	add	a5, a5, s4
	li	a3, 31
	mv	s0, t0
.LBB0_13:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_12 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_14 Depth 4
	li	a0, 0
	mv	a2, s0
.LBB0_14:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_12 Depth=2
                                        #       Parent Loop BB0_13 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a2)

	#NO_APP
	flw	fa5, 0(a5)
	#APP
	vfsub.vf	v0, v0, fa5
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfredosum.vs	v24, v0, v24

	#NO_APP
	add	a0, a0, s1
	add	a2, a2, a1
	bltu	a0, s3, .LBB0_14
# %bb.15:                               #   in Loop: Header=BB0_13 Depth=3
	addi	a3, a3, 1
	add	s0, s0, s5
	bne	a3, s7, .LBB0_13
# %bb.16:                               #   in Loop: Header=BB0_12 Depth=2
	#APP
	vfmv.f.s	fa5, v24

	#NO_APP
	addi	t1, t1, 1
	fsw	fa5, 0(a6)
	addi	t0, t0, 1024
	bne	t1, s6, .LBB0_12
# %bb.17:                               #   in Loop: Header=BB0_1 Depth=1
	fsw	fa0, 56(sp)                     # 4-byte Folded Spill
	fsw	fa1, 60(sp)                     # 4-byte Folded Spill
	sd	t5, 104(sp)                     # 8-byte Folded Spill
	sd	t4, 112(sp)                     # 8-byte Folded Spill
	sd	a7, 88(sp)                      # 8-byte Folded Spill
	ld	a0, 128(sp)                     # 8-byte Folded Reload
	ld	a1, 176(sp)                     # 8-byte Folded Reload
.LBB0_18:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa5, 0(a0)
	fmul.s	fa5, fa5, fa3
	fsw	fa5, 0(a1)
	addi	a1, a1, 4
	addi	a0, a0, 4
	bne	a1, s11, .LBB0_18
# %bb.19:                               #   in Loop: Header=BB0_1 Depth=1
	ld	s1, 176(sp)                     # 8-byte Folded Reload
	sd	ra, 64(sp)                      # 8-byte Folded Spill
	mv	s10, ra
.LBB0_20:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	lw	a0, 0(s1)
	call	__extendsfdf2
.Lpcrel_hi2:
	auipc	a1, %pcrel_hi(.LCPI0_2)
	ld	a1, %pcrel_lo(.Lpcrel_hi2)(a1)
	call	__adddf3
	call	__truncdfsf2
	flw	fa2, 188(sp)                    # 4-byte Folded Reload
	fmv.w.x	fa5, a0
	fsqrt.s	fa5, fa5
	fdiv.s	fa5, fa2, fa5
	fsw	fa5, 0(s10)
	addi	s10, s10, 4
	addi	s1, s1, 4
	bne	s10, s2, .LBB0_20
# %bb.21:                               #   in Loop: Header=BB0_1 Depth=1
	#APP
	vsetvli	t6, s3, e32, m8, ta, ma
	#NO_APP
	slli	s0, t6, 2
	ld	a6, 168(sp)                     # 8-byte Folded Reload
	ld	a2, 80(sp)                      # 8-byte Folded Reload
	mv	a7, a2
	ld	t0, 112(sp)                     # 8-byte Folded Reload
	ld	s2, 104(sp)                     # 8-byte Folded Reload
	mv	t1, s2
	ld	a4, 40(sp)                      # 8-byte Folded Reload
	ld	a3, 32(sp)                      # 8-byte Folded Reload
	flw	fa1, 60(sp)                     # 4-byte Folded Reload
	flw	fa0, 56(sp)                     # 4-byte Folded Reload
.LBB0_22:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_23 Depth 3
	li	a5, 0
	slli	a0, t1, 2
	add	t2, s4, a0
	ld	t3, 192(sp)                     # 8-byte Folded Reload
	add	t3, t3, a0
	add	t4, a3, a0
	add	t5, a4, a0
	mv	a1, a6
	mv	s1, a7
	mv	a0, t0
.LBB0_23:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_22 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a0)

	#NO_APP
	flw	fa5, 0(t2)
	flw	fa4, 0(t3)
	#APP
	vfsub.vf	v0, v0, fa5
	vfmul.vf	v0, v0, fa4

	#NO_APP
	#APP
	vse32.v	v0, (s1)

	#NO_APP
	flw	fa5, 0(t4)
	flw	fa4, 0(t5)
	#APP
	vfmul.vf	v0, v0, fa5
	vfadd.vf	v0, v0, fa4

	#NO_APP
	#APP
	vse32.v	v0, (a1)

	#NO_APP
	add	a5, a5, t6
	add	a0, a0, s0
	add	s1, s1, s0
	add	a1, a1, s0
	bltu	a5, s3, .LBB0_23
# %bb.24:                               #   in Loop: Header=BB0_22 Depth=2
	addi	t1, t1, 1
	addi	t0, t0, 1024
	addi	a7, a7, 1024
	addi	a6, a6, 1024
	bne	t1, s6, .LBB0_22
# %bb.25:                               #   in Loop: Header=BB0_1 Depth=1
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	ld	a1, 176(sp)                     # 8-byte Folded Reload
.LBB0_26:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa5, 0(a0)
	flw	fa4, 0(a1)
.Lpcrel_hi3:
	auipc	a5, %pcrel_hi(.LCPI0_3)
	flw	fa3, %pcrel_lo(.Lpcrel_hi3)(a5)
	addi	a1, a1, 4
	fmul.s	fa5, fa5, fa1
	fmul.s	fa4, fa4, fa3
	fmul.s	fa4, fa4, fa0
	fadd.s	fa5, fa5, fa4
	fsw	fa5, 0(a0)
	addi	a0, a0, 4
	bne	a1, s11, .LBB0_26
# %bb.27:                               #   in Loop: Header=BB0_1 Depth=1
	ld	a6, 136(sp)                     # 8-byte Folded Reload
	ld	a7, 144(sp)                     # 8-byte Folded Reload
	ld	t0, 152(sp)                     # 8-byte Folded Reload
	mv	t1, s2
	flw	fa3, 12(sp)                     # 4-byte Folded Reload
.LBB0_28:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_29 Depth 3
                                        #         Child Loop BB0_30 Depth 4
	slli	ra, t1, 2
	add	s2, s4, ra
	ld	s10, 192(sp)                    # 8-byte Folded Reload
	add	s10, s10, ra
	add	s11, a3, ra
	add	ra, ra, a4
	li	t2, 63
	mv	t3, a6
	mv	t4, a7
	mv	t5, t0
.LBB0_29:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_28 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_30 Depth 4
	li	a0, 0
	mv	a1, t3
	mv	s1, t4
	mv	a5, t5
.LBB0_30:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_28 Depth=2
                                        #       Parent Loop BB0_29 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a5)

	#NO_APP
	flw	fa5, 0(s2)
	flw	fa4, 0(s10)
	#APP
	vfsub.vf	v0, v0, fa5
	vfmul.vf	v0, v0, fa4

	#NO_APP
	#APP
	vse32.v	v0, (s1)

	#NO_APP
	flw	fa5, 0(s11)
	flw	fa4, 0(ra)
	#APP
	vfmul.vf	v0, v0, fa5
	vfadd.vf	v0, v0, fa4

	#NO_APP
	#APP
	vse32.v	v0, (a1)

	#NO_APP
	add	a0, a0, t6
	add	a5, a5, s0
	add	s1, s1, s0
	add	a1, a1, s0
	bltu	a0, s3, .LBB0_30
# %bb.31:                               #   in Loop: Header=BB0_29 Depth=3
	addi	t2, t2, 1
	add	t5, t5, s5
	add	t4, t4, s5
	add	t3, t3, s5
	bne	t2, s8, .LBB0_29
# %bb.32:                               #   in Loop: Header=BB0_28 Depth=2
	addi	t1, t1, 1
	addi	t0, t0, 1024
	addi	a7, a7, 1024
	addi	a6, a6, 1024
	bne	t1, s6, .LBB0_28
# %bb.33:                               #   in Loop: Header=BB0_1 Depth=1
	ld	s1, 72(sp)                      # 8-byte Folded Reload
	addi	s1, s1, 1
	ld	t5, 104(sp)                     # 8-byte Folded Reload
	addi	t5, t5, 2
	addi	s6, s6, 2
	ld	t4, 112(sp)                     # 8-byte Folded Reload
	ld	a1, 0(sp)                       # 8-byte Folded Reload
	add	t4, t4, a1
	ld	a5, 96(sp)                      # 8-byte Folded Reload
	addi	a5, a5, 8
	ld	a0, 120(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 120(sp)                     # 8-byte Folded Spill
	ld	a7, 88(sp)                      # 8-byte Folded Reload
	addi	a7, a7, 8
	ld	a0, 176(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 176(sp)                     # 8-byte Folded Spill
	ld	a0, 128(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 128(sp)                     # 8-byte Folded Spill
	ld	ra, 64(sp)                      # 8-byte Folded Reload
	addi	ra, ra, 8
	add	a2, a2, a1
	ld	a0, 168(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 168(sp)                     # 8-byte Folded Spill
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 160(sp)                     # 8-byte Folded Spill
	ld	a0, 152(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 152(sp)                     # 8-byte Folded Spill
	ld	a0, 144(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 144(sp)                     # 8-byte Folded Spill
	ld	a0, 136(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 136(sp)                     # 8-byte Folded Spill
	ld	t6, 24(sp)                      # 8-byte Folded Reload
	ld	s10, 16(sp)                     # 8-byte Folded Reload
	bne	s1, s9, .LBB0_1
# %bb.34:
	ld	ra, 296(sp)                     # 8-byte Folded Reload
	ld	s0, 288(sp)                     # 8-byte Folded Reload
	ld	s1, 280(sp)                     # 8-byte Folded Reload
	ld	s2, 272(sp)                     # 8-byte Folded Reload
	ld	s3, 264(sp)                     # 8-byte Folded Reload
	ld	s4, 256(sp)                     # 8-byte Folded Reload
	ld	s5, 248(sp)                     # 8-byte Folded Reload
	ld	s6, 240(sp)                     # 8-byte Folded Reload
	ld	s7, 232(sp)                     # 8-byte Folded Reload
	ld	s8, 224(sp)                     # 8-byte Folded Reload
	ld	s9, 216(sp)                     # 8-byte Folded Reload
	ld	s10, 208(sp)                    # 8-byte Folded Reload
	ld	s11, 200(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 304
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
