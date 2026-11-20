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
	sd	a7, 72(sp)                      # 8-byte Folded Spill
	sd	a6, 64(sp)                      # 8-byte Folded Spill
	sd	a5, 56(sp)                      # 8-byte Folded Spill
	sd	a4, 48(sp)                      # 8-byte Folded Spill
	sd	a3, 40(sp)                      # 8-byte Folded Spill
	mv	s10, a2
	mv	ra, a1
	sd	zero, 128(sp)                   # 8-byte Folded Spill
	li	t3, 0
	ld	a1, 264(sp)
	sd	a1, 32(sp)                      # 8-byte Folded Spill
	ld	a1, 256(sp)
	sd	a1, 24(sp)                      # 8-byte Folded Spill
	ld	a1, 248(sp)
	sd	a1, 16(sp)                      # 8-byte Folded Spill
	ld	a1, 240(sp)
	sd	a1, 8(sp)                       # 8-byte Folded Spill
	lui	s6, 1047584
	lui	a7, 32
	li	t5, 1024
	fmv.w.x	fa5, zero
	li	a6, 1025
	li	s2, 1023
	li	s3, 32
	lui	a1, 229376
	li	s4, 63
	lui	a2, 260096
	add	s6, s6, a0
	add	s7, a0, a7
	add	s8, s10, a7
	add	s9, ra, a7
	fmv.w.x	fa4, a1
	fmv.w.x	fa3, a2
	li	s11, 94
	sd	s9, 120(sp)                     # 8-byte Folded Spill
	sd	s8, 112(sp)                     # 8-byte Folded Spill
	sd	s7, 104(sp)                     # 8-byte Folded Spill
	mv	s5, a0
	j	.LBB0_2
.LBB0_1:                                #   in Loop: Header=BB0_2 Depth=1
	addi	t3, t3, 1
	lui	a2, 1
	ld	s5, 96(sp)                      # 8-byte Folded Reload
	add	s5, s5, a2
	ld	s10, 88(sp)                     # 8-byte Folded Reload
	add	s10, s10, a2
	ld	ra, 80(sp)                      # 8-byte Folded Reload
	add	ra, ra, a2
	ld	a1, 128(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	sd	a1, 128(sp)                     # 8-byte Folded Spill
	ld	a1, 104(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	sd	a1, 104(sp)                     # 8-byte Folded Spill
	ld	a1, 112(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	sd	a1, 112(sp)                     # 8-byte Folded Spill
	ld	a1, 120(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	sd	a1, 120(sp)                     # 8-byte Folded Spill
	li	s4, 63
	beq	t3, s3, .LBB0_30
.LBB0_2:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_4 Depth 2
                                        #       Child Loop BB0_6 Depth 3
                                        #       Child Loop BB0_9 Depth 3
                                        #     Child Loop BB0_12 Depth 2
                                        #       Child Loop BB0_14 Depth 3
                                        #       Child Loop BB0_17 Depth 3
                                        #     Child Loop BB0_19 Depth 2
                                        #       Child Loop BB0_20 Depth 3
                                        #     Child Loop BB0_24 Depth 2
                                        #       Child Loop BB0_26 Depth 3
                                        #       Child Loop BB0_29 Depth 3
	li	a2, 0
	slli	t2, t3, 2
	ld	t0, 24(sp)                      # 8-byte Folded Reload
	add	t0, t0, t2
	sw	zero, 0(t0)
	#APP
	vsetvli	t4, t5, e32, m4, ta, ma
	#NO_APP
	#APP
	vfmv.s.f	v28, fa5

	#NO_APP
	ld	t6, 16(sp)                      # 8-byte Folded Reload
	add	t6, t6, t2
	slli	s0, t4, 1
	slli	a4, t4, 2
	mv	a1, s5
	j	.LBB0_4
.LBB0_3:                                #   in Loop: Header=BB0_4 Depth=2
	addi	a2, a2, 1
	add	a1, a1, a7
	beq	a2, s3, .LBB0_10
.LBB0_4:                                #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_6 Depth 3
                                        #       Child Loop BB0_9 Depth 3
	slli	t1, t3, 12
	li	a3, 0
	bltu	t5, s0, .LBB0_8
# %bb.5:                                #   in Loop: Header=BB0_4 Depth=2
	li	a5, 0
.LBB0_6:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	slli	s1, a2, 17
	slli	a5, a5, 2
	add	s1, s1, a0
	add	a5, a5, t1
	add	a5, a5, s1
	#APP
	vle32.v	v0, (a5)

	#NO_APP
	add	a5, a5, a4
	#APP
	vle32.v	v4, (a5)

	#NO_APP
	#APP
	vfredosum.vs	v28, v0, v28

	#NO_APP
	#APP
	vfredosum.vs	v28, v4, v28

	#NO_APP
	add	a3, a3, s0
	add	s1, s0, a3
	mv	a5, a3
	bltu	s1, a6, .LBB0_6
# %bb.7:                                #   in Loop: Header=BB0_4 Depth=2
	bltu	s2, a3, .LBB0_3
.LBB0_8:                                #   in Loop: Header=BB0_4 Depth=2
	slli	a5, a3, 2
	add	a5, a5, a1
.LBB0_9:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a5)

	#NO_APP
	#APP
	vfredosum.vs	v28, v0, v28

	#NO_APP
	add	a3, a3, t4
	add	a5, a5, a4
	bltu	a3, t5, .LBB0_9
	j	.LBB0_3
.LBB0_10:                               #   in Loop: Header=BB0_2 Depth=1
	#APP
	vfmv.f.s	fa2, v28

	#NO_APP
.Lpcrel_hi0:
	auipc	a1, %pcrel_hi(.LCPI0_0)
	flw	fa0, %pcrel_lo(.Lpcrel_hi0)(a1)
.Lpcrel_hi1:
	auipc	a1, %pcrel_hi(.LCPI0_1)
	flw	ft0, %pcrel_lo(.Lpcrel_hi1)(a1)
	ld	a1, 72(sp)                      # 8-byte Folded Reload
	add	a1, a1, t2
	flw	fa1, 0(a1)
	fsw	fa2, 0(t6)
	ld	a2, 56(sp)                      # 8-byte Folded Reload
	add	a2, a2, t2
	fmul.s	fa2, fa2, fa4
	fsw	fa2, 0(a2)
	fmul.s	fa1, fa1, fa0
	fmul.s	ft1, fa2, ft0
	fadd.s	fa1, ft1, fa1
	fsw	fa1, 0(a1)
	#APP
	vfmv.s.f	v28, fa5

	#NO_APP
	li	s1, 31
	sd	s5, 96(sp)                      # 8-byte Folded Spill
	mv	a2, s5
	j	.LBB0_12
.LBB0_11:                               #   in Loop: Header=BB0_12 Depth=2
	addi	s1, s1, 1
	add	a2, a2, a7
	beq	s1, s4, .LBB0_18
.LBB0_12:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_14 Depth 3
                                        #       Child Loop BB0_17 Depth 3
	li	a3, 0
	bltu	t5, s0, .LBB0_16
# %bb.13:                               #   in Loop: Header=BB0_12 Depth=2
	li	a5, 0
.LBB0_14:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_12 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	slli	a1, s1, 17
	slli	a5, a5, 2
	add	a1, a1, s6
	add	a5, a5, t1
	add	a1, a1, a5
	#APP
	vle32.v	v0, (a1)

	#NO_APP
	add	a1, a1, a4
	#APP
	vle32.v	v4, (a1)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfredosum.vs	v28, v0, v28

	#NO_APP
	#APP
	vfsub.vf	v4, v4, fa2
	vfmul.vv	v4, v4, v4

	#NO_APP
	#APP
	vfredosum.vs	v28, v4, v28

	#NO_APP
	add	a3, a3, s0
	add	a1, s0, a3
	mv	a5, a3
	bltu	a1, a6, .LBB0_14
# %bb.15:                               #   in Loop: Header=BB0_12 Depth=2
	bltu	s2, a3, .LBB0_11
.LBB0_16:                               #   in Loop: Header=BB0_12 Depth=2
	slli	a5, a3, 2
	add	a5, a5, a2
.LBB0_17:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_12 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a5)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfredosum.vs	v28, v0, v28

	#NO_APP
	add	a3, a3, t4
	add	a5, a5, a4
	bltu	a3, t5, .LBB0_17
	j	.LBB0_11
.LBB0_18:                               #   in Loop: Header=BB0_2 Depth=1
	li	t1, 0
	#APP
	vfmv.f.s	fa1, v28

	#NO_APP
	ld	a1, 64(sp)                      # 8-byte Folded Reload
	add	a1, a1, t2
.Lpcrel_hi2:
	auipc	a2, %pcrel_hi(.LCPI0_2)
	ld	a3, 32(sp)                      # 8-byte Folded Reload
	add	a3, a3, t2
	ld	s4, 40(sp)                      # 8-byte Folded Reload
	add	s4, s4, t2
	fld	ft1, %pcrel_lo(.Lpcrel_hi2)(a2)
	fsw	fa1, 0(t0)
	fmul.s	ft3, fa1, fa4
	fsw	ft3, 0(a1)
	fcvt.d.s	fa1, ft3
	fadd.d	fa1, fa1, ft1
	fcvt.s.d	fa1, fa1
	fsqrt.s	fa1, fa1
	fdiv.s	fa1, fa3, fa1
	fsw	fa1, 0(a3)
	li	a1, 128
	#APP
	vsetvli	s5, a1, e32, m1, ta, ma
	#NO_APP
	ld	a4, 48(sp)                      # 8-byte Folded Reload
	add	a4, a4, t2
	slli	a1, s5, 2
	mv	t0, ra
	mv	t4, s10
	ld	t6, 96(sp)                      # 8-byte Folded Reload
.LBB0_19:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_20 Depth 3
	slli	s1, t1, 7
	addi	a5, s1, 128
	mv	a2, t0
	mv	s0, t4
	mv	a3, t6
.LBB0_20:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a3)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vf	v0, v0, fa1

	#NO_APP
	#APP
	vse32.v	v0, (s0)

	#NO_APP
	flw	ft1, 0(s4)
	flw	ft2, 0(a4)
	#APP
	vfmul.vf	v0, v0, ft1
	vfadd.vf	v0, v0, ft2

	#NO_APP
	#APP
	vse32.v	v0, (a2)

	#NO_APP
	add	s1, s1, s5
	add	a3, a3, a1
	add	s0, s0, a1
	add	a2, a2, a1
	bltu	s1, a5, .LBB0_20
# %bb.21:                               #   in Loop: Header=BB0_19 Depth=2
	addi	t1, t1, 1
	addi	t6, t6, 512
	addi	t4, t4, 512
	addi	t0, t0, 512
	li	a2, 8
	bne	t1, a2, .LBB0_19
# %bb.22:                               #   in Loop: Header=BB0_2 Depth=1
	sd	ra, 80(sp)                      # 8-byte Folded Spill
	sd	s10, 88(sp)                     # 8-byte Folded Spill
	ld	a1, 8(sp)                       # 8-byte Folded Reload
	add	t2, t2, a1
.Lpcrel_hi3:
	auipc	a1, %pcrel_hi(.LCPI0_3)
	flw	ft4, 0(t2)
	flw	ft5, %pcrel_lo(.Lpcrel_hi3)(a1)
	fmul.s	fa0, ft4, fa0
	fmul.s	ft3, ft3, ft5
	fmul.s	ft0, ft3, ft0
	fadd.s	fa0, ft0, fa0
	fsw	fa0, 0(t2)
	#APP
	vsetvli	s4, t5, e32, m4, ta, ma
	#NO_APP
	slli	a5, s4, 1
	slli	s10, s4, 3
	slli	a1, s4, 2
	add	t4, s7, a1
	add	s1, s8, a1
	add	s0, s9, a1
	li	t0, 63
	ld	ra, 120(sp)                     # 8-byte Folded Reload
	ld	s5, 112(sp)                     # 8-byte Folded Reload
	ld	t2, 104(sp)                     # 8-byte Folded Reload
	ld	t6, 128(sp)                     # 8-byte Folded Reload
	j	.LBB0_24
.LBB0_23:                               #   in Loop: Header=BB0_24 Depth=2
	addi	t0, t0, 1
	add	t6, t6, a7
	add	t2, t2, a7
	add	s5, s5, a7
	add	ra, ra, a7
	beq	t0, s11, .LBB0_1
.LBB0_24:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_26 Depth 3
                                        #       Child Loop BB0_29 Depth 3
	li	a4, 0
	bltu	t5, a5, .LBB0_28
# %bb.25:                               #   in Loop: Header=BB0_24 Depth=2
	mv	a2, t6
.LBB0_26:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_24 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	a3, s7, a2
	#APP
	vle32.v	v0, (a3)

	#NO_APP
	add	a3, t4, a2
	#APP
	vle32.v	v4, (a3)

	#NO_APP
	add	a3, s8, a2
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vf	v0, v0, fa1

	#NO_APP
	#APP
	vse32.v	v0, (a3)

	#NO_APP
	add	a3, s9, a2
	#APP
	vfmul.vf	v0, v0, ft1
	vfadd.vf	v0, v0, ft2

	#NO_APP
	#APP
	vse32.v	v0, (a3)

	#NO_APP
	add	a3, s1, a2
	#APP
	vfsub.vf	v4, v4, fa2
	vfmul.vf	v4, v4, fa1

	#NO_APP
	#APP
	vse32.v	v4, (a3)

	#NO_APP
	#APP
	vfmul.vf	v4, v4, ft1
	vfadd.vf	v4, v4, ft2

	#NO_APP
	add	a3, s0, a2
	#APP
	vse32.v	v4, (a3)

	#NO_APP
	add	a4, a4, a5
	add	a3, a5, a4
	add	a2, a2, s10
	bltu	a3, a6, .LBB0_26
# %bb.27:                               #   in Loop: Header=BB0_24 Depth=2
	bltu	s2, a4, .LBB0_23
.LBB0_28:                               #   in Loop: Header=BB0_24 Depth=2
	slli	t1, a4, 2
	add	a2, t2, t1
	add	a3, s5, t1
	add	t1, t1, ra
.LBB0_29:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_24 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a2)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vf	v0, v0, fa1

	#NO_APP
	#APP
	vse32.v	v0, (a3)

	#NO_APP
	#APP
	vfmul.vf	v0, v0, ft1
	vfadd.vf	v0, v0, ft2

	#NO_APP
	#APP
	vse32.v	v0, (t1)

	#NO_APP
	add	a4, a4, s4
	add	a2, a2, a1
	add	a3, a3, a1
	add	t1, t1, a1
	bltu	a4, t5, .LBB0_29
	j	.LBB0_23
.LBB0_30:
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
