	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_c2p0_zicsr2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zve32f1p0_zve32x1p0_zve64f1p0_zve64x1p0_zvl32b1p0_zvl64b1p0"
	.file	"simple.c"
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
	mv	ra, a0
	li	t4, 0
	li	s1, 0
	ld	s10, 328(sp)
	ld	t5, 320(sp)
	ld	t6, 312(sp)
	ld	a0, 304(sp)
	sd	a0, 176(sp)                     # 8-byte Folded Spill
	lui	s5, 16
	li	s6, 2
	li	s3, 256
	li	s9, 32
	lui	a0, 233472
	li	s7, 63
	lui	a5, 260096
	add	s11, ra, s5
	add	s0, a2, s5
	sd	s0, 168(sp)                     # 8-byte Folded Spill
	add	s0, a1, s5
	sd	s0, 160(sp)                     # 8-byte Folded Spill
	fmv.w.x	fa3, a0
	fmv.w.x	fa1, a5
	li	s8, 94
	li	a0, 1
	slli	a0, a0, 11
	sd	a0, 8(sp)                       # 8-byte Folded Spill
	sd	s10, 152(sp)                    # 8-byte Folded Spill
	sd	t5, 144(sp)                     # 8-byte Folded Spill
	sd	a6, 56(sp)                      # 8-byte Folded Spill
	sd	a6, 184(sp)                     # 8-byte Folded Spill
	sd	t6, 136(sp)                     # 8-byte Folded Spill
	mv	s0, s4
	sd	a4, 48(sp)                      # 8-byte Folded Spill
	sd	a3, 40(sp)                      # 8-byte Folded Spill
	sd	t5, 32(sp)                      # 8-byte Folded Spill
	sd	t6, 24(sp)                      # 8-byte Folded Spill
	fsw	fa3, 20(sp)                     # 4-byte Folded Spill
	fsw	fa1, 196(sp)                    # 4-byte Folded Spill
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
	sd	s0, 120(sp)                     # 8-byte Folded Spill
	sd	s11, 72(sp)                     # 8-byte Folded Spill
	sd	a1, 96(sp)                      # 8-byte Folded Spill
	sd	s1, 80(sp)                      # 8-byte Folded Spill
	slli	a0, s1, 3
	addi	a6, a0, 8
	add	a1, t6, a0
	add	a0, a0, t5
	ld	s11, 56(sp)                     # 8-byte Folded Reload
	add	s11, s11, a6
	add	s2, s10, a6
	add	a6, a6, s4
	sw	zero, 0(a0)
	sw	zero, 4(a0)
	sw	zero, 0(a1)
	sw	zero, 4(a1)
	#APP
	vsetvli	s0, s3, e32, m1, ta, ma
	#NO_APP
	slli	a1, s0, 2
	mv	t1, ra
	mv	t2, t4
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
	li	t3, 0
	slli	t0, t2, 2
	add	t0, t0, t6
	flw	fa5, 0(t0)
	mv	a5, t1
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_4 Depth 4
	li	a0, 0
	mv	s1, a5
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v1, (s1)
	vfmv.s.f	v31, fa5
	vfredosum.vs	v31, v1, v31
	vfmv.f.s	fa5, v31

	#NO_APP
	add	a0, a0, s0
	add	s1, s1, a1
	bltu	a0, s3, .LBB0_4
# %bb.5:                                #   in Loop: Header=BB0_3 Depth=3
	addi	t3, t3, 1
	add	a5, a5, s5
	bne	t3, s9, .LBB0_3
# %bb.6:                                #   in Loop: Header=BB0_2 Depth=2
	fsw	fa5, 0(t0)
	addi	t2, t2, 1
	addi	t1, t1, 1024
	bne	t2, s6, .LBB0_2
# %bb.7:                                #   in Loop: Header=BB0_1 Depth=1
	ld	a0, 136(sp)                     # 8-byte Folded Reload
	ld	s1, 120(sp)                     # 8-byte Folded Reload
	mv	a5, s1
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
.LBB0_10:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa5, 0(a5)
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(.LCPI0_0)
	flw	fa4, 0(s1)
	flw	fa2, %pcrel_lo(.Lpcrel_hi0)(a0)
.Lpcrel_hi1:
	auipc	a0, %pcrel_hi(.LCPI0_1)
	flw	fa0, %pcrel_lo(.Lpcrel_hi1)(a0)
	addi	s1, s1, 4
	fmul.s	fa5, fa5, fa2
	fmul.s	fa4, fa4, fa0
	fadd.s	fa5, fa5, fa4
	fsw	fa5, 0(a5)
	addi	a5, a5, 4
	bne	s1, a6, .LBB0_10
# %bb.11:                               #   in Loop: Header=BB0_1 Depth=1
	sd	a2, 104(sp)                     # 8-byte Folded Spill
	mv	a4, ra
	mv	a3, t4
.LBB0_12:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_13 Depth 3
                                        #         Child Loop BB0_14 Depth 4
	slli	a0, a3, 2
	add	a6, t5, a0
	add	a0, a0, s4
	flw	fa5, 0(a6)
	flw	fa4, 0(a0)
	li	a5, 31
	mv	a0, a4
.LBB0_13:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_12 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_14 Depth 4
	li	s1, 0
	mv	a2, a0
.LBB0_14:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_12 Depth=2
                                        #       Parent Loop BB0_13 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v1, (a2)
	vfsub.vf	v1, v1, fa4
	vfmul.vv	v1, v1, v1
	vfmv.s.f	v31, fa5
	vfredosum.vs	v31, v1, v31
	vfmv.f.s	fa5, v31

	#NO_APP
	add	s1, s1, s0
	add	a2, a2, a1
	bltu	s1, s3, .LBB0_14
# %bb.15:                               #   in Loop: Header=BB0_13 Depth=3
	addi	a5, a5, 1
	add	a0, a0, s5
	bne	a5, s7, .LBB0_13
# %bb.16:                               #   in Loop: Header=BB0_12 Depth=2
	fsw	fa5, 0(a6)
	addi	a3, a3, 1
	addi	a4, a4, 1024
	bne	a3, s6, .LBB0_12
# %bb.17:                               #   in Loop: Header=BB0_1 Depth=1
	fsw	fa0, 64(sp)                     # 4-byte Folded Spill
	fsw	fa2, 68(sp)                     # 4-byte Folded Spill
	sd	t4, 128(sp)                     # 8-byte Folded Spill
	sd	ra, 88(sp)                      # 8-byte Folded Spill
	sd	a7, 112(sp)                     # 8-byte Folded Spill
	ld	a0, 144(sp)                     # 8-byte Folded Reload
	ld	a1, 184(sp)                     # 8-byte Folded Reload
.LBB0_18:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa5, 0(a0)
	fmul.s	fa5, fa5, fa3
	fsw	fa5, 0(a1)
	addi	a1, a1, 4
	addi	a0, a0, 4
	bne	a1, s11, .LBB0_18
# %bb.19:                               #   in Loop: Header=BB0_1 Depth=1
	ld	s0, 184(sp)                     # 8-byte Folded Reload
	ld	s1, 152(sp)                     # 8-byte Folded Reload
.LBB0_20:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	lw	a0, 0(s0)
	call	__extendsfdf2
.Lpcrel_hi2:
	auipc	a1, %pcrel_hi(.LCPI0_2)
	ld	a1, %pcrel_lo(.Lpcrel_hi2)(a1)
	call	__adddf3
	call	__truncdfsf2
	flw	fa1, 196(sp)                    # 4-byte Folded Reload
	fmv.w.x	fa5, a0
	fsqrt.s	fa5, fa5
	fdiv.s	fa5, fa1, fa5
	fsw	fa5, 0(s1)
	addi	s1, s1, 4
	addi	s0, s0, 4
	bne	s1, s2, .LBB0_20
# %bb.21:                               #   in Loop: Header=BB0_1 Depth=1
	#APP
	vsetvli	t6, s3, e32, m1, ta, ma
	#NO_APP
	slli	s2, t6, 2
	ld	a1, 96(sp)                      # 8-byte Folded Reload
	mv	a6, a1
	ld	a2, 104(sp)                     # 8-byte Folded Reload
	mv	a7, a2
	ld	ra, 88(sp)                      # 8-byte Folded Reload
	mv	t0, ra
	ld	t2, 128(sp)                     # 8-byte Folded Reload
	mv	t1, t2
	ld	a4, 48(sp)                      # 8-byte Folded Reload
	ld	a3, 40(sp)                      # 8-byte Folded Reload
	flw	fa0, 64(sp)                     # 4-byte Folded Reload
.LBB0_22:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_23 Depth 3
	li	s0, 0
	slli	a0, t1, 2
	add	s1, s4, a0
	add	a5, s10, a0
	flw	fa5, 0(s1)
	add	s1, a3, a0
	add	a0, a0, a4
	flw	fa4, 0(a5)
	flw	fa3, 0(s1)
	flw	fa2, 0(a0)
	mv	a0, a6
	mv	a5, a7
	mv	s1, t0
.LBB0_23:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_22 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v1, (s1)
	vfsub.vf	v1, v1, fa5
	vfmul.vf	v1, v1, fa4
	vse32.v	v1, (a5)
	vfmul.vf	v1, v1, fa3
	vfadd.vf	v1, v1, fa2
	vse32.v	v1, (a0)

	#NO_APP
	add	s0, s0, t6
	add	s1, s1, s2
	add	a5, a5, s2
	add	a0, a0, s2
	bltu	s0, s3, .LBB0_23
# %bb.24:                               #   in Loop: Header=BB0_22 Depth=2
	addi	t1, t1, 1
	addi	t0, t0, 1024
	addi	a7, a7, 1024
	addi	a6, a6, 1024
	bne	t1, s6, .LBB0_22
# %bb.25:                               #   in Loop: Header=BB0_1 Depth=1
	ld	a0, 176(sp)                     # 8-byte Folded Reload
	ld	a5, 184(sp)                     # 8-byte Folded Reload
	flw	fa2, 68(sp)                     # 4-byte Folded Reload
.LBB0_26:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa5, 0(a0)
	flw	fa4, 0(a5)
.Lpcrel_hi3:
	auipc	s1, %pcrel_hi(.LCPI0_3)
	flw	fa3, %pcrel_lo(.Lpcrel_hi3)(s1)
	addi	a5, a5, 4
	fmul.s	fa5, fa5, fa2
	fmul.s	fa4, fa4, fa3
	fmul.s	fa4, fa4, fa0
	fadd.s	fa5, fa5, fa4
	fsw	fa5, 0(a0)
	addi	a0, a0, 4
	bne	a5, s11, .LBB0_26
# %bb.27:                               #   in Loop: Header=BB0_1 Depth=1
	ld	a6, 160(sp)                     # 8-byte Folded Reload
	ld	a7, 168(sp)                     # 8-byte Folded Reload
	ld	s11, 72(sp)                     # 8-byte Folded Reload
	mv	t0, s11
	mv	t1, t2
.LBB0_28:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_29 Depth 3
                                        #         Child Loop BB0_30 Depth 4
	slli	a0, t1, 2
	add	s0, s4, a0
	add	s1, s10, a0
	add	a5, a3, a0
	add	a0, a0, a4
	flw	fa5, 0(s0)
	flw	fa4, 0(s1)
	flw	fa3, 0(a5)
	flw	fa2, 0(a0)
	li	t2, 63
	mv	t3, a6
	mv	t4, a7
	mv	t5, t0
.LBB0_29:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_28 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_30 Depth 4
	li	a0, 0
	mv	s0, t3
	mv	s1, t4
	mv	a5, t5
.LBB0_30:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_28 Depth=2
                                        #       Parent Loop BB0_29 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v1, (a5)
	vfsub.vf	v1, v1, fa5
	vfmul.vf	v1, v1, fa4
	vse32.v	v1, (s1)
	vfmul.vf	v1, v1, fa3
	vfadd.vf	v1, v1, fa2
	vse32.v	v1, (s0)

	#NO_APP
	add	a0, a0, t6
	add	a5, a5, s2
	add	s1, s1, s2
	add	s0, s0, s2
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
	ld	s1, 80(sp)                      # 8-byte Folded Reload
	addi	s1, s1, 1
	ld	t4, 128(sp)                     # 8-byte Folded Reload
	addi	t4, t4, 2
	addi	s6, s6, 2
	ld	a5, 8(sp)                       # 8-byte Folded Reload
	add	ra, ra, a5
	ld	s0, 120(sp)                     # 8-byte Folded Reload
	addi	s0, s0, 8
	ld	a0, 136(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 136(sp)                     # 8-byte Folded Spill
	ld	a7, 112(sp)                     # 8-byte Folded Reload
	addi	a7, a7, 8
	ld	a0, 184(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 184(sp)                     # 8-byte Folded Spill
	ld	a0, 144(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 144(sp)                     # 8-byte Folded Spill
	ld	a0, 152(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 152(sp)                     # 8-byte Folded Spill
	add	a2, a2, a5
	add	a1, a1, a5
	ld	a0, 176(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 176(sp)                     # 8-byte Folded Spill
	add	s11, s11, a5
	ld	a0, 168(sp)                     # 8-byte Folded Reload
	add	a0, a0, a5
	sd	a0, 168(sp)                     # 8-byte Folded Spill
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	add	a0, a0, a5
	sd	a0, 160(sp)                     # 8-byte Folded Spill
	ld	t5, 32(sp)                      # 8-byte Folded Reload
	ld	t6, 24(sp)                      # 8-byte Folded Reload
	flw	fa3, 20(sp)                     # 4-byte Folded Reload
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
