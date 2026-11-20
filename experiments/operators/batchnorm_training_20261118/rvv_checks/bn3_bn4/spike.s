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
	.word	0x3f800400                      # float 1.00012207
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
	mv	s8, a5
	mv	ra, a0
	li	s10, 0
	li	s1, 0
	ld	s9, 264(sp)
	ld	t3, 256(sp)
	ld	t4, 248(sp)
	ld	a0, 240(sp)
	sd	a0, 128(sp)                     # 8-byte Folded Spill
	lui	t6, 16
	li	s2, 2
	li	t1, 256
	li	s3, 32
	lui	a0, 233472
	li	s7, 63
	lui	a5, 260096
	add	s0, ra, t6
	sd	s0, 120(sp)                     # 8-byte Folded Spill
	add	s0, a2, t6
	sd	s0, 112(sp)                     # 8-byte Folded Spill
	add	s0, a1, t6
	sd	s0, 104(sp)                     # 8-byte Folded Spill
	fmv.w.x	fa5, a0
	fmv.w.x	fa4, a5
	li	s5, 94
	li	a0, 1
	slli	a0, a0, 11
	sd	a0, 8(sp)                       # 8-byte Folded Spill
	sd	s9, 96(sp)                      # 8-byte Folded Spill
	sd	t3, 88(sp)                      # 8-byte Folded Spill
	sd	a6, 16(sp)                      # 8-byte Folded Spill
	sd	t4, 80(sp)                      # 8-byte Folded Spill
	mv	s0, s8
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
	sd	s0, 56(sp)                      # 8-byte Folded Spill
	sd	a6, 64(sp)                      # 8-byte Folded Spill
	sd	s1, 24(sp)                      # 8-byte Folded Spill
	slli	a0, s1, 3
	addi	t0, a0, 8
	add	a5, t4, a0
	add	a0, a0, t3
	ld	a6, 16(sp)                      # 8-byte Folded Reload
	add	a6, a6, t0
	add	t2, s9, t0
	add	t0, t0, s8
	sw	zero, 0(a0)
	sw	zero, 4(a0)
	sw	zero, 0(a5)
	sw	zero, 4(a5)
	#APP
	vsetvli	s11, t1, e32, m1, ta, ma
	#NO_APP
	slli	s0, s11, 2
	mv	t5, ra
	sd	s10, 72(sp)                     # 8-byte Folded Spill
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
	li	s4, 0
	slli	s6, s10, 2
	add	s6, s6, t4
	flw	fa3, 0(s6)
	mv	a0, t5
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_4 Depth 4
	li	s1, 0
	mv	a5, a0
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v1, (a5)
	vfmv.s.f	v31, fa3
	vfredosum.vs	v31, v1, v31
	vfmv.f.s	fa3, v31

	#NO_APP
	add	s1, s1, s11
	add	a5, a5, s0
	bltu	s1, t1, .LBB0_4
# %bb.5:                                #   in Loop: Header=BB0_3 Depth=3
	addi	s4, s4, 1
	add	a0, a0, t6
	bne	s4, s3, .LBB0_3
# %bb.6:                                #   in Loop: Header=BB0_2 Depth=2
	fsw	fa3, 0(s6)
	addi	s10, s10, 1
	addi	t5, t5, 1024
	bne	s10, s2, .LBB0_2
# %bb.7:                                #   in Loop: Header=BB0_1 Depth=1
	ld	a0, 80(sp)                      # 8-byte Folded Reload
	ld	t5, 56(sp)                      # 8-byte Folded Reload
	mv	a5, t5
.LBB0_8:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa3, 0(a0)
	fmul.s	fa3, fa3, fa5
	fsw	fa3, 0(a5)
	addi	a5, a5, 4
	addi	a0, a0, 4
	bne	a5, t0, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_1 Depth=1
	mv	s1, a7
	mv	a5, t5
	ld	s10, 72(sp)                     # 8-byte Folded Reload
.LBB0_10:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa1, 0(s1)
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(.LCPI0_0)
	flw	fa0, 0(a5)
	flw	fa3, %pcrel_lo(.Lpcrel_hi0)(a0)
.Lpcrel_hi1:
	auipc	a0, %pcrel_hi(.LCPI0_1)
	flw	fa2, %pcrel_lo(.Lpcrel_hi1)(a0)
	addi	a5, a5, 4
	fmul.s	fa1, fa1, fa3
	fmul.s	fa0, fa0, fa2
	fadd.s	fa1, fa1, fa0
	fsw	fa1, 0(s1)
	addi	s1, s1, 4
	bne	a5, t0, .LBB0_10
# %bb.11:                               #   in Loop: Header=BB0_1 Depth=1
	mv	t5, ra
	mv	s6, s10
.LBB0_12:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_13 Depth 3
                                        #         Child Loop BB0_14 Depth 4
	slli	a0, s6, 2
	add	t0, t3, a0
	add	a0, a0, s8
	flw	fa1, 0(t0)
	flw	fa0, 0(a0)
	li	s1, 31
	mv	s4, t5
.LBB0_13:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_12 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_14 Depth 4
	li	a5, 0
	mv	a0, s4
.LBB0_14:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_12 Depth=2
                                        #       Parent Loop BB0_13 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v1, (a0)
	vfsub.vf	v1, v1, fa0
	vfmul.vv	v1, v1, v1
	vfmv.s.f	v31, fa1
	vfredosum.vs	v31, v1, v31
	vfmv.f.s	fa1, v31

	#NO_APP
	add	a5, a5, s11
	add	a0, a0, s0
	bltu	a5, t1, .LBB0_14
# %bb.15:                               #   in Loop: Header=BB0_13 Depth=3
	addi	s1, s1, 1
	add	s4, s4, t6
	bne	s1, s7, .LBB0_13
# %bb.16:                               #   in Loop: Header=BB0_12 Depth=2
	fsw	fa1, 0(t0)
	addi	s6, s6, 1
	addi	t5, t5, 1024
	bne	s6, s2, .LBB0_12
# %bb.17:                               #   in Loop: Header=BB0_1 Depth=1
	ld	a0, 88(sp)                      # 8-byte Folded Reload
	ld	s11, 64(sp)                     # 8-byte Folded Reload
	mv	a5, s11
.LBB0_18:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa1, 0(a0)
	fmul.s	fa1, fa1, fa5
	fsw	fa1, 0(a5)
	addi	a5, a5, 4
	addi	a0, a0, 4
	bne	a5, a6, .LBB0_18
# %bb.19:                               #   in Loop: Header=BB0_1 Depth=1
	sd	a7, 32(sp)                      # 8-byte Folded Spill
	mv	s1, s11
	ld	a5, 96(sp)                      # 8-byte Folded Reload
.LBB0_20:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa1, 0(s1)
.Lpcrel_hi2:
	auipc	a0, %pcrel_hi(.LCPI0_2)
	fld	fa0, %pcrel_lo(.Lpcrel_hi2)(a0)
	fcvt.d.s	fa1, fa1
	fadd.d	fa1, fa1, fa0
	fcvt.s.d	fa1, fa1
	fsqrt.s	fa1, fa1
	fdiv.s	fa1, fa4, fa1
	fsw	fa1, 0(a5)
	addi	a5, a5, 4
	addi	s1, s1, 4
	bne	a5, t2, .LBB0_20
# %bb.21:                               #   in Loop: Header=BB0_1 Depth=1
	#APP
	vsetvli	a5, t1, e32, m1, ta, ma
	#NO_APP
	slli	s0, a5, 2
	mv	t2, a1
	sd	a2, 48(sp)                      # 8-byte Folded Spill
	mv	t5, a2
	mv	s6, ra
	mv	t0, s10
.LBB0_22:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_23 Depth 3
	li	s4, 0
	slli	a0, t0, 2
	add	s1, s8, a0
	add	a2, s9, a0
	flw	fa1, 0(s1)
	add	s1, a3, a0
	add	a0, a0, a4
	flw	fa0, 0(a2)
	flw	ft0, 0(s1)
	flw	ft1, 0(a0)
	mv	s1, t2
	mv	a0, t5
	mv	a2, s6
.LBB0_23:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_22 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v1, (a2)
	vfsub.vf	v1, v1, fa1
	vfmul.vf	v1, v1, fa0
	vse32.v	v1, (a0)
	vfmul.vf	v1, v1, ft0
	vfadd.vf	v1, v1, ft1
	vse32.v	v1, (s1)

	#NO_APP
	add	s4, s4, a5
	add	a2, a2, s0
	add	a0, a0, s0
	add	s1, s1, s0
	bltu	s4, t1, .LBB0_23
# %bb.24:                               #   in Loop: Header=BB0_22 Depth=2
	addi	t0, t0, 1
	addi	s6, s6, 1024
	addi	t5, t5, 1024
	addi	t2, t2, 1024
	bne	t0, s2, .LBB0_22
# %bb.25:                               #   in Loop: Header=BB0_1 Depth=1
	mv	a7, ra
	sd	a1, 40(sp)                      # 8-byte Folded Spill
	ld	a1, 128(sp)                     # 8-byte Folded Reload
	mv	a2, s11
.LBB0_26:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa1, 0(a1)
	flw	fa0, 0(a2)
.Lpcrel_hi3:
	auipc	a0, %pcrel_hi(.LCPI0_3)
	flw	ft0, %pcrel_lo(.Lpcrel_hi3)(a0)
	addi	a2, a2, 4
	fmul.s	fa1, fa1, fa3
	fmul.s	fa0, fa0, ft0
	fmul.s	fa0, fa0, fa2
	fadd.s	fa1, fa1, fa0
	fsw	fa1, 0(a1)
	addi	a1, a1, 4
	bne	a2, a6, .LBB0_26
# %bb.27:                               #   in Loop: Header=BB0_1 Depth=1
	ld	s6, 104(sp)                     # 8-byte Folded Reload
	ld	s4, 112(sp)                     # 8-byte Folded Reload
	ld	s11, 120(sp)                    # 8-byte Folded Reload
	mv	a1, s10
.LBB0_28:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_29 Depth 3
                                        #         Child Loop BB0_30 Depth 4
	slli	a0, a1, 2
	add	a6, s8, a0
	add	s1, s9, a0
	add	a2, a3, a0
	add	a0, a0, a4
	flw	fa3, 0(a6)
	flw	fa2, 0(s1)
	flw	fa1, 0(a2)
	flw	fa0, 0(a0)
	li	ra, 63
	mv	a6, s6
	mv	t5, s4
	mv	s10, s11
.LBB0_29:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_28 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_30 Depth 4
	li	a2, 0
	mv	s1, a6
	mv	t2, t5
	mv	t0, s10
.LBB0_30:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_28 Depth=2
                                        #       Parent Loop BB0_29 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v1, (t0)
	vfsub.vf	v1, v1, fa3
	vfmul.vf	v1, v1, fa2
	vse32.v	v1, (t2)
	vfmul.vf	v1, v1, fa1
	vfadd.vf	v1, v1, fa0
	vse32.v	v1, (s1)

	#NO_APP
	add	a2, a2, a5
	add	t0, t0, s0
	add	t2, t2, s0
	add	s1, s1, s0
	bltu	a2, t1, .LBB0_30
# %bb.31:                               #   in Loop: Header=BB0_29 Depth=3
	addi	ra, ra, 1
	add	s10, s10, t6
	add	t5, t5, t6
	add	a6, a6, t6
	bne	ra, s5, .LBB0_29
# %bb.32:                               #   in Loop: Header=BB0_28 Depth=2
	addi	a1, a1, 1
	addi	s11, s11, 1024
	addi	s4, s4, 1024
	addi	s6, s6, 1024
	bne	a1, s2, .LBB0_28
# %bb.33:                               #   in Loop: Header=BB0_1 Depth=1
	ld	s1, 24(sp)                      # 8-byte Folded Reload
	addi	s1, s1, 1
	ld	s10, 72(sp)                     # 8-byte Folded Reload
	addi	s10, s10, 2
	addi	s2, s2, 2
	ld	a5, 8(sp)                       # 8-byte Folded Reload
	add	ra, a7, a5
	ld	s0, 56(sp)                      # 8-byte Folded Reload
	addi	s0, s0, 8
	ld	a0, 80(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 80(sp)                      # 8-byte Folded Spill
	ld	a7, 32(sp)                      # 8-byte Folded Reload
	addi	a7, a7, 8
	ld	a6, 64(sp)                      # 8-byte Folded Reload
	addi	a6, a6, 8
	ld	a0, 88(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 88(sp)                      # 8-byte Folded Spill
	ld	a0, 96(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 96(sp)                      # 8-byte Folded Spill
	ld	a2, 48(sp)                      # 8-byte Folded Reload
	add	a2, a2, a5
	ld	a1, 40(sp)                      # 8-byte Folded Reload
	add	a1, a1, a5
	ld	a0, 128(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 128(sp)                     # 8-byte Folded Spill
	ld	a0, 120(sp)                     # 8-byte Folded Reload
	add	a0, a0, a5
	sd	a0, 120(sp)                     # 8-byte Folded Spill
	ld	a0, 112(sp)                     # 8-byte Folded Reload
	add	a0, a0, a5
	sd	a0, 112(sp)                     # 8-byte Folded Spill
	ld	a0, 104(sp)                     # 8-byte Folded Reload
	add	a0, a0, a5
	sd	a0, 104(sp)                     # 8-byte Folded Spill
	bne	s1, s3, .LBB0_1
# %bb.34:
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
