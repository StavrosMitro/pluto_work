	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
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
	.quad	0x3ee4f8b588e368f1              # double 1.0000000000000001E-5
	.section	.text.kernel,"ax",@progbits
	.globl	kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
# %bb.0:
	addi	sp, sp, -256
	sd	ra, 248(sp)                     # 8-byte Folded Spill
	sd	s0, 240(sp)                     # 8-byte Folded Spill
	sd	s1, 232(sp)                     # 8-byte Folded Spill
	sd	s2, 224(sp)                     # 8-byte Folded Spill
	sd	s3, 216(sp)                     # 8-byte Folded Spill
	sd	s4, 208(sp)                     # 8-byte Folded Spill
	sd	s5, 200(sp)                     # 8-byte Folded Spill
	sd	s6, 192(sp)                     # 8-byte Folded Spill
	sd	s7, 184(sp)                     # 8-byte Folded Spill
	sd	s8, 176(sp)                     # 8-byte Folded Spill
	sd	s9, 168(sp)                     # 8-byte Folded Spill
	sd	s10, 160(sp)                    # 8-byte Folded Spill
	sd	s11, 152(sp)                    # 8-byte Folded Spill
	mv	t4, a7
	mv	s4, a5
	mv	s8, a0
	li	s9, 0
	li	s1, 0
	ld	s11, 280(sp)
	ld	ra, 272(sp)
	ld	s0, 264(sp)
	ld	a0, 256(sp)
	sd	a0, 128(sp)                     # 8-byte Folded Spill
	lui	t6, 16
	li	s2, 2
	li	t5, 256
	li	s3, 32
	lui	a7, 233472
	li	s7, 63
	lui	a5, 260096
	add	a0, s8, t6
	sd	a0, 120(sp)                     # 8-byte Folded Spill
	add	a0, a2, t6
	sd	a0, 112(sp)                     # 8-byte Folded Spill
	add	a0, a1, t6
	sd	a0, 104(sp)                     # 8-byte Folded Spill
	fmv.w.x	fa5, a7
	fmv.w.x	fa4, a5
	li	s10, 94
	li	a0, 1
	slli	a0, a0, 11
	sd	a0, 0(sp)                       # 8-byte Folded Spill
	sd	s11, 96(sp)                     # 8-byte Folded Spill
	sd	ra, 88(sp)                      # 8-byte Folded Spill
	sd	a6, 16(sp)                      # 8-byte Folded Spill
	sd	a6, 136(sp)                     # 8-byte Folded Spill
	sd	s0, 144(sp)                     # 8-byte Folded Spill
	sd	s0, 80(sp)                      # 8-byte Folded Spill
	mv	s0, s4
	sd	ra, 8(sp)                       # 8-byte Folded Spill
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
	sd	s0, 72(sp)                      # 8-byte Folded Spill
	sd	s1, 32(sp)                      # 8-byte Folded Spill
	slli	a0, s1, 3
	addi	t0, a0, 8
	ld	a5, 144(sp)                     # 8-byte Folded Reload
	add	a5, a5, a0
	add	a0, a0, ra
	ld	a6, 16(sp)                      # 8-byte Folded Reload
	add	a6, a6, t0
	add	t2, s11, t0
	add	t0, t0, s4
	sw	zero, 0(a0)
	sw	zero, 4(a0)
	sw	zero, 0(a5)
	sw	zero, 4(a5)
	#APP
	vsetvli	a7, t5, e32, m8, ta, ma
	#NO_APP
	slli	s0, a7, 2
	mv	t3, s8
	mv	s5, s9
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
	li	s6, 0
	slli	t1, s5, 2
	ld	a0, 144(sp)                     # 8-byte Folded Reload
	add	t1, t1, a0
	flw	fa3, 0(t1)
	#APP
	vfmv.s.f	v31, fa3

	#NO_APP
	mv	s1, t3
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_4 Depth 4
	li	a0, 0
	mv	a5, s1
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a5)

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a0, a0, a7
	add	a5, a5, s0
	bltu	a0, t5, .LBB0_4
# %bb.5:                                #   in Loop: Header=BB0_3 Depth=3
	addi	s6, s6, 1
	add	s1, s1, t6
	bne	s6, s3, .LBB0_3
# %bb.6:                                #   in Loop: Header=BB0_2 Depth=2
	#APP
	vfmv.f.s	fa3, v31

	#NO_APP
	addi	s5, s5, 1
	fsw	fa3, 0(t1)
	addi	t3, t3, 1024
	bne	s5, s2, .LBB0_2
# %bb.7:                                #   in Loop: Header=BB0_1 Depth=1
	ld	a5, 80(sp)                      # 8-byte Folded Reload
	ld	s1, 72(sp)                      # 8-byte Folded Reload
	mv	a0, s1
.LBB0_8:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa3, 0(a5)
	fmul.s	fa3, fa3, fa5
	fsw	fa3, 0(a0)
	addi	a0, a0, 4
	addi	a5, a5, 4
	bne	a0, t0, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_1 Depth=1
	mv	a5, t4
.LBB0_10:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa1, 0(a5)
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(.LCPI0_0)
	flw	fa0, 0(s1)
	flw	fa3, %pcrel_lo(.Lpcrel_hi0)(a0)
.Lpcrel_hi1:
	auipc	a0, %pcrel_hi(.LCPI0_1)
	flw	fa2, %pcrel_lo(.Lpcrel_hi1)(a0)
	addi	s1, s1, 4
	fmul.s	fa1, fa1, fa3
	fmul.s	fa0, fa0, fa2
	fadd.s	fa1, fa1, fa0
	fsw	fa1, 0(a5)
	addi	a5, a5, 4
	bne	s1, t0, .LBB0_10
# %bb.11:                               #   in Loop: Header=BB0_1 Depth=1
	mv	t0, s8
	mv	t3, s9
.LBB0_12:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_13 Depth 3
                                        #         Child Loop BB0_14 Depth 4
	slli	s1, t3, 2
	add	t1, ra, s1
	flw	fa1, 0(t1)
	#APP
	vfmv.s.f	v31, fa1

	#NO_APP
	add	s1, s1, s4
	li	s5, 31
	mv	s6, t0
.LBB0_13:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_12 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_14 Depth 4
	li	a0, 0
	mv	a5, s6
.LBB0_14:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_12 Depth=2
                                        #       Parent Loop BB0_13 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a5)

	#NO_APP
	flw	fa1, 0(s1)
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a0, a0, a7
	add	a5, a5, s0
	bltu	a0, t5, .LBB0_14
# %bb.15:                               #   in Loop: Header=BB0_13 Depth=3
	addi	s5, s5, 1
	add	s6, s6, t6
	bne	s5, s7, .LBB0_13
# %bb.16:                               #   in Loop: Header=BB0_12 Depth=2
	#APP
	vfmv.f.s	fa1, v31

	#NO_APP
	addi	t3, t3, 1
	fsw	fa1, 0(t1)
	addi	t0, t0, 1024
	bne	t3, s2, .LBB0_12
# %bb.17:                               #   in Loop: Header=BB0_1 Depth=1
	ld	a0, 88(sp)                      # 8-byte Folded Reload
	ld	a5, 136(sp)                     # 8-byte Folded Reload
.LBB0_18:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa1, 0(a0)
	fmul.s	fa1, fa1, fa5
	fsw	fa1, 0(a5)
	addi	a5, a5, 4
	addi	a0, a0, 4
	bne	a5, a6, .LBB0_18
# %bb.19:                               #   in Loop: Header=BB0_1 Depth=1
	sd	t4, 64(sp)                      # 8-byte Folded Spill
	ld	a0, 136(sp)                     # 8-byte Folded Reload
	ld	s1, 96(sp)                      # 8-byte Folded Reload
.LBB0_20:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa1, 0(a0)
.Lpcrel_hi2:
	auipc	a5, %pcrel_hi(.LCPI0_2)
	fld	fa0, %pcrel_lo(.Lpcrel_hi2)(a5)
	fcvt.d.s	fa1, fa1
	fadd.d	fa1, fa1, fa0
	fcvt.s.d	fa1, fa1
	fsqrt.s	fa1, fa1
	fdiv.s	fa1, fa4, fa1
	fsw	fa1, 0(s1)
	addi	s1, s1, 4
	addi	a0, a0, 4
	bne	s1, t2, .LBB0_20
# %bb.21:                               #   in Loop: Header=BB0_1 Depth=1
	#APP
	vsetvli	a7, t5, e32, m8, ta, ma
	#NO_APP
	slli	s0, a7, 2
	sd	a1, 56(sp)                      # 8-byte Folded Spill
	mv	t1, a1
	mv	t2, a2
	sd	s8, 48(sp)                      # 8-byte Folded Spill
	mv	s5, s8
	mv	s8, s9
.LBB0_22:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_23 Depth 3
	li	a0, 0
	slli	a5, s8, 2
	add	t0, s4, a5
	add	t3, s11, a5
	add	t4, a3, a5
	add	s6, a4, a5
	mv	a1, t1
	mv	s1, t2
	mv	a5, s5
.LBB0_23:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_22 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a5)

	#NO_APP
	flw	fa1, 0(t0)
	flw	fa0, 0(t3)
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vf	v0, v0, fa0

	#NO_APP
	#APP
	vse32.v	v0, (s1)

	#NO_APP
	flw	fa1, 0(t4)
	flw	fa0, 0(s6)
	#APP
	vfmul.vf	v0, v0, fa1
	vfadd.vf	v0, v0, fa0

	#NO_APP
	#APP
	vse32.v	v0, (a1)

	#NO_APP
	add	a0, a0, a7
	add	a5, a5, s0
	add	s1, s1, s0
	add	a1, a1, s0
	bltu	a0, t5, .LBB0_23
# %bb.24:                               #   in Loop: Header=BB0_22 Depth=2
	addi	s8, s8, 1
	addi	s5, s5, 1024
	addi	t2, t2, 1024
	addi	t1, t1, 1024
	bne	s8, s2, .LBB0_22
# %bb.25:                               #   in Loop: Header=BB0_1 Depth=1
	sd	a2, 40(sp)                      # 8-byte Folded Spill
	ld	a0, 128(sp)                     # 8-byte Folded Reload
	ld	a1, 136(sp)                     # 8-byte Folded Reload
.LBB0_26:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa1, 0(a0)
	flw	fa0, 0(a1)
.Lpcrel_hi3:
	auipc	a5, %pcrel_hi(.LCPI0_3)
	flw	ft0, %pcrel_lo(.Lpcrel_hi3)(a5)
	addi	a1, a1, 4
	fmul.s	fa1, fa1, fa3
	fmul.s	fa0, fa0, ft0
	fmul.s	fa0, fa0, fa2
	fadd.s	fa1, fa1, fa0
	fsw	fa1, 0(a0)
	addi	a0, a0, 4
	bne	a1, a6, .LBB0_26
# %bb.27:                               #   in Loop: Header=BB0_1 Depth=1
	ld	t0, 104(sp)                     # 8-byte Folded Reload
	ld	t3, 112(sp)                     # 8-byte Folded Reload
	ld	t4, 120(sp)                     # 8-byte Folded Reload
	sd	s9, 24(sp)                      # 8-byte Folded Spill
	mv	a1, s9
.LBB0_28:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_29 Depth 3
                                        #         Child Loop BB0_30 Depth 4
	slli	a0, a1, 2
	add	s8, s4, a0
	mv	a2, s11
	add	s9, s11, a0
	mv	s1, a3
	add	a3, a3, a0
	mv	s6, a4
	add	a4, a4, a0
	li	ra, 63
	mv	t1, t0
	mv	s5, t3
	mv	s11, t4
.LBB0_29:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_28 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_30 Depth 4
	li	a0, 0
	mv	a6, t1
	mv	t2, s5
	mv	a5, s11
.LBB0_30:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_28 Depth=2
                                        #       Parent Loop BB0_29 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a5)

	#NO_APP
	flw	fa3, 0(s8)
	flw	fa2, 0(s9)
	#APP
	vfsub.vf	v0, v0, fa3
	vfmul.vf	v0, v0, fa2

	#NO_APP
	#APP
	vse32.v	v0, (t2)

	#NO_APP
	flw	fa3, 0(a3)
	flw	fa2, 0(a4)
	#APP
	vfmul.vf	v0, v0, fa3
	vfadd.vf	v0, v0, fa2

	#NO_APP
	#APP
	vse32.v	v0, (a6)

	#NO_APP
	add	a0, a0, a7
	add	a5, a5, s0
	add	t2, t2, s0
	add	a6, a6, s0
	bltu	a0, t5, .LBB0_30
# %bb.31:                               #   in Loop: Header=BB0_29 Depth=3
	addi	ra, ra, 1
	add	s11, s11, t6
	add	s5, s5, t6
	add	t1, t1, t6
	bne	ra, s10, .LBB0_29
# %bb.32:                               #   in Loop: Header=BB0_28 Depth=2
	addi	a1, a1, 1
	addi	t4, t4, 1024
	addi	t3, t3, 1024
	addi	t0, t0, 1024
	mv	a4, s6
	mv	a3, s1
	mv	s11, a2
	bne	a1, s2, .LBB0_28
# %bb.33:                               #   in Loop: Header=BB0_1 Depth=1
	ld	s1, 32(sp)                      # 8-byte Folded Reload
	addi	s1, s1, 1
	ld	s9, 24(sp)                      # 8-byte Folded Reload
	addi	s9, s9, 2
	addi	s2, s2, 2
	ld	s8, 48(sp)                      # 8-byte Folded Reload
	ld	a5, 0(sp)                       # 8-byte Folded Reload
	add	s8, s8, a5
	ld	s0, 72(sp)                      # 8-byte Folded Reload
	addi	s0, s0, 8
	ld	a0, 80(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 80(sp)                      # 8-byte Folded Spill
	ld	t4, 64(sp)                      # 8-byte Folded Reload
	addi	t4, t4, 8
	ld	a0, 136(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 136(sp)                     # 8-byte Folded Spill
	ld	a0, 88(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 88(sp)                      # 8-byte Folded Spill
	ld	a0, 96(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 96(sp)                      # 8-byte Folded Spill
	ld	a2, 40(sp)                      # 8-byte Folded Reload
	add	a2, a2, a5
	ld	a1, 56(sp)                      # 8-byte Folded Reload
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
	ld	ra, 8(sp)                       # 8-byte Folded Reload
	bne	s1, s3, .LBB0_1
# %bb.34:
	ld	ra, 248(sp)                     # 8-byte Folded Reload
	ld	s0, 240(sp)                     # 8-byte Folded Reload
	ld	s1, 232(sp)                     # 8-byte Folded Reload
	ld	s2, 224(sp)                     # 8-byte Folded Reload
	ld	s3, 216(sp)                     # 8-byte Folded Reload
	ld	s4, 208(sp)                     # 8-byte Folded Reload
	ld	s5, 200(sp)                     # 8-byte Folded Reload
	ld	s6, 192(sp)                     # 8-byte Folded Reload
	ld	s7, 184(sp)                     # 8-byte Folded Reload
	ld	s8, 176(sp)                     # 8-byte Folded Reload
	ld	s9, 168(sp)                     # 8-byte Folded Reload
	ld	s10, 160(sp)                    # 8-byte Folded Reload
	ld	s11, 152(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 256
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
