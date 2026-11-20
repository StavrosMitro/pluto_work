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
	addi	sp, sp, -272
	sd	ra, 264(sp)                     # 8-byte Folded Spill
	sd	s0, 256(sp)                     # 8-byte Folded Spill
	sd	s1, 248(sp)                     # 8-byte Folded Spill
	sd	s2, 240(sp)                     # 8-byte Folded Spill
	sd	s3, 232(sp)                     # 8-byte Folded Spill
	sd	s4, 224(sp)                     # 8-byte Folded Spill
	sd	s5, 216(sp)                     # 8-byte Folded Spill
	sd	s6, 208(sp)                     # 8-byte Folded Spill
	sd	s7, 200(sp)                     # 8-byte Folded Spill
	sd	s8, 192(sp)                     # 8-byte Folded Spill
	sd	s9, 184(sp)                     # 8-byte Folded Spill
	sd	s10, 176(sp)                    # 8-byte Folded Spill
	sd	s11, 168(sp)                    # 8-byte Folded Spill
	sd	a7, 88(sp)                      # 8-byte Folded Spill
	sd	a6, 80(sp)                      # 8-byte Folded Spill
	sd	a5, 72(sp)                      # 8-byte Folded Spill
	sd	a4, 64(sp)                      # 8-byte Folded Spill
	sd	a3, 56(sp)                      # 8-byte Folded Spill
	mv	ra, a2
	mv	s8, a1
	mv	s11, a0
	sd	zero, 152(sp)                   # 8-byte Folded Spill
	li	s2, 0
	ld	a0, 296(sp)
	sd	a0, 48(sp)                      # 8-byte Folded Spill
	ld	a0, 288(sp)
	sd	a0, 40(sp)                      # 8-byte Folded Spill
	ld	a0, 280(sp)
	sd	a0, 32(sp)                      # 8-byte Folded Spill
	ld	a0, 272(sp)
	sd	a0, 24(sp)                      # 8-byte Folded Spill
	lui	s7, 1047584
	lui	s9, 32
	li	s5, 1024
	fmv.w.x	fa3, zero
	li	s6, 1025
	li	s10, 1023
	li	t3, 32
	lui	a0, 229376
	li	t4, 63
	lui	a1, 260096
	add	s7, s7, s11
	add	s3, s11, s9
	add	s4, a2, s9
	sd	s8, 160(sp)                     # 8-byte Folded Spill
	add	s8, s8, s9
	fmv.w.x	fa2, a0
	fmv.w.x	fa5, a1
	fsw	fa5, 12(sp)                     # 4-byte Folded Spill
	sd	s8, 144(sp)                     # 8-byte Folded Spill
	sd	s4, 136(sp)                     # 8-byte Folded Spill
	sd	s3, 128(sp)                     # 8-byte Folded Spill
	mv	t5, s11
	fsw	fa3, 20(sp)                     # 4-byte Folded Spill
	fsw	fa2, 16(sp)                     # 4-byte Folded Spill
	j	.LBB0_2
.LBB0_1:                                #   in Loop: Header=BB0_2 Depth=1
	addi	s2, s2, 1
	lui	a1, 1
	ld	t5, 120(sp)                     # 8-byte Folded Reload
	add	t5, t5, a1
	add	ra, ra, a1
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 160(sp)                     # 8-byte Folded Spill
	ld	a0, 152(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 152(sp)                     # 8-byte Folded Spill
	ld	a0, 128(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 128(sp)                     # 8-byte Folded Spill
	ld	a0, 136(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 136(sp)                     # 8-byte Folded Spill
	ld	a0, 144(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 144(sp)                     # 8-byte Folded Spill
	flw	fa3, 20(sp)                     # 4-byte Folded Reload
	li	t3, 32
	li	t4, 63
	beq	s2, t3, .LBB0_30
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
	li	s1, 0
	slli	t6, s2, 2
	ld	a6, 40(sp)                      # 8-byte Folded Reload
	add	a6, a6, t6
	ld	t0, 32(sp)                      # 8-byte Folded Reload
	add	t0, t0, t6
	sw	zero, 0(a6)
	#APP
	vsetvli	a5, s5, e32, m8, ta, ma
	#NO_APP
	#APP
	vfmv.s.f	v31, fa3

	#NO_APP
	slli	a2, a5, 1
	add	a3, a2, a5
	slli	a7, a5, 3
	slli	a4, a5, 2
	mv	t1, t5
	j	.LBB0_4
.LBB0_3:                                #   in Loop: Header=BB0_4 Depth=2
	addi	s1, s1, 1
	add	t1, t1, s9
	beq	s1, t3, .LBB0_10
.LBB0_4:                                #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_6 Depth 3
                                        #       Child Loop BB0_9 Depth 3
	slli	t2, s2, 12
	li	a1, 0
	bltu	s5, a3, .LBB0_8
# %bb.5:                                #   in Loop: Header=BB0_4 Depth=2
	li	a0, 0
.LBB0_6:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	slli	s0, s1, 17
	slli	a0, a0, 2
	add	s0, s0, s11
	add	a0, a0, t2
	add	s0, s0, a0
	#APP
	vle32.v	v0, (s0)

	#NO_APP
	add	a0, s0, a4
	#APP
	vle32.v	v8, (a0)

	#NO_APP
	add	s0, s0, a7
	#APP
	vle32.v	v16, (s0)

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v8, v31
	vfredosum.vs	v31, v16, v31

	#NO_APP
	add	a1, a1, a3
	add	a2, a3, a1
	mv	a0, a1
	bltu	a2, s6, .LBB0_6
# %bb.7:                                #   in Loop: Header=BB0_4 Depth=2
	bltu	s10, a1, .LBB0_3
.LBB0_8:                                #   in Loop: Header=BB0_4 Depth=2
	slli	a0, a1, 2
	add	a0, a0, t1
.LBB0_9:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a0)

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a1, a1, a5
	add	a0, a0, a4
	bltu	a1, s5, .LBB0_9
	j	.LBB0_3
.LBB0_10:                               #   in Loop: Header=BB0_2 Depth=1
	sd	ra, 112(sp)                     # 8-byte Folded Spill
	#APP
	vfmv.f.s	fa5, v31

	#NO_APP
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(.LCPI0_0)
	flw	fa0, %pcrel_lo(.Lpcrel_hi0)(a0)
.Lpcrel_hi1:
	auipc	a0, %pcrel_hi(.LCPI0_1)
	flw	ft0, %pcrel_lo(.Lpcrel_hi1)(a0)
	ld	a0, 88(sp)                      # 8-byte Folded Reload
	add	a0, a0, t6
	flw	fa4, 0(a0)
	fsw	fa5, 0(t0)
	ld	a1, 72(sp)                      # 8-byte Folded Reload
	add	a1, a1, t6
	fmul.s	fa1, fa5, fa2
	fsw	fa1, 0(a1)
	fsw	fa0, 104(sp)                    # 4-byte Folded Spill
	fmul.s	fa5, fa4, fa0
	fsw	ft0, 100(sp)                    # 4-byte Folded Spill
	fmul.s	fa4, fa1, ft0
	fadd.s	fa5, fa4, fa5
	fsw	fa5, 0(a0)
	#APP
	vfmv.s.f	v31, fa3

	#NO_APP
	li	s1, 31
	sd	t5, 120(sp)                     # 8-byte Folded Spill
	mv	s0, t5
	j	.LBB0_12
.LBB0_11:                               #   in Loop: Header=BB0_12 Depth=2
	addi	s1, s1, 1
	add	s0, s0, s9
	beq	s1, t4, .LBB0_18
.LBB0_12:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_14 Depth 3
                                        #       Child Loop BB0_17 Depth 3
	li	a0, 0
	bltu	s5, a3, .LBB0_16
# %bb.13:                               #   in Loop: Header=BB0_12 Depth=2
	li	a1, 0
.LBB0_14:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_12 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	slli	a2, s1, 17
	slli	a1, a1, 2
	add	a2, a2, s7
	add	a1, a1, t2
	add	a1, a1, a2
	#APP
	vle32.v	v0, (a1)

	#NO_APP
	add	a2, a1, a4
	#APP
	vle32.v	v8, (a2)

	#NO_APP
	add	a1, a1, a7
	#APP
	vle32.v	v16, (a1)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfsub.vf	v8, v8, fa1
	vfmul.vv	v8, v8, v8

	#NO_APP
	#APP
	vfsub.vf	v16, v16, fa1
	vfmul.vv	v16, v16, v16

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v8, v31
	vfredosum.vs	v31, v16, v31

	#NO_APP
	add	a0, a0, a3
	add	a2, a3, a0
	mv	a1, a0
	bltu	a2, s6, .LBB0_14
# %bb.15:                               #   in Loop: Header=BB0_12 Depth=2
	bltu	s10, a0, .LBB0_11
.LBB0_16:                               #   in Loop: Header=BB0_12 Depth=2
	slli	a1, a0, 2
	add	a1, a1, s0
.LBB0_17:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_12 Depth=2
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
	add	a0, a0, a5
	add	a1, a1, a4
	bltu	a0, s5, .LBB0_17
	j	.LBB0_11
.LBB0_18:                               #   in Loop: Header=BB0_2 Depth=1
	#APP
	vfmv.f.s	fa5, v31

	#NO_APP
	fsw	fa5, 0(a6)
	ld	a0, 80(sp)                      # 8-byte Folded Reload
	add	a0, a0, t6
	fmul.s	fa5, fa5, fa2
	fsw	fa5, 0(a0)
	fsw	fa5, 96(sp)                     # 4-byte Folded Spill
	fmv.x.w	a0, fa5
	fsw	fa1, 108(sp)                    # 4-byte Folded Spill
	mv	s0, t6
	call	__extendsfdf2
.Lpcrel_hi2:
	auipc	a1, %pcrel_hi(.LCPI0_2)
	ld	a1, %pcrel_lo(.Lpcrel_hi2)(a1)
	call	__adddf3
	call	__truncdfsf2
	mv	t4, s0
	flw	fa0, 108(sp)                    # 4-byte Folded Reload
	li	a6, 0
	fmv.w.x	fa5, a0
	ld	a0, 48(sp)                      # 8-byte Folded Reload
	add	a0, a0, s0
	ld	t2, 56(sp)                      # 8-byte Folded Reload
	add	t2, t2, s0
	fsqrt.s	fa5, fa5
	flw	fa4, 12(sp)                     # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 0(a0)
	li	a0, 128
	#APP
	vsetvli	a0, a0, e32, m4, ta, ma
	#NO_APP
	ld	a3, 64(sp)                      # 8-byte Folded Reload
	add	a3, a3, s0
	slli	s0, a0, 2
	ld	a7, 160(sp)                     # 8-byte Folded Reload
	ld	ra, 112(sp)                     # 8-byte Folded Reload
	mv	t0, ra
	ld	t1, 120(sp)                     # 8-byte Folded Reload
	li	t3, 8
.LBB0_19:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_20 Depth 3
	slli	a1, a6, 7
	addi	a5, a1, 128
	mv	a4, a7
	mv	a2, t0
	mv	s1, t1
.LBB0_20:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (s1)

	#NO_APP
	flw	fa4, 0(t2)
	flw	fa3, 0(a3)
	#APP
	vfsub.vf	v0, v0, fa0
	vfmul.vf	v0, v0, fa5
	vfmul.vf	v4, v0, fa4
	vfadd.vf	v4, v4, fa3

	#NO_APP
	#APP
	vse32.v	v0, (a2)

	#NO_APP
	#APP
	vse32.v	v4, (a4)

	#NO_APP
	add	a1, a1, a0
	add	s1, s1, s0
	add	a2, a2, s0
	add	a4, a4, s0
	bltu	a1, a5, .LBB0_20
# %bb.21:                               #   in Loop: Header=BB0_19 Depth=2
	addi	a6, a6, 1
	addi	t1, t1, 512
	addi	t0, t0, 512
	addi	a7, a7, 512
	bne	a6, t3, .LBB0_19
# %bb.22:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a0, 24(sp)                      # 8-byte Folded Reload
	add	a0, a0, t4
.Lpcrel_hi3:
	auipc	a1, %pcrel_hi(.LCPI0_3)
	flw	fa2, 0(a0)
	flw	fa1, %pcrel_lo(.Lpcrel_hi3)(a1)
	flw	ft0, 104(sp)                    # 4-byte Folded Reload
	fmul.s	fa2, fa2, ft0
	flw	ft0, 96(sp)                     # 4-byte Folded Reload
	fmul.s	fa1, ft0, fa1
	flw	ft0, 100(sp)                    # 4-byte Folded Reload
	fmul.s	fa1, fa1, ft0
	fadd.s	fa2, fa1, fa2
	fsw	fa2, 0(a0)
	#APP
	vsetvli	s0, s5, e32, m8, ta, ma
	#NO_APP
	slli	a1, s0, 1
	slli	t3, s0, 3
	slli	a5, s0, 2
	add	t4, s3, a5
	add	t5, s4, a5
	add	t6, s8, a5
	li	t2, 63
	ld	a6, 144(sp)                     # 8-byte Folded Reload
	ld	a7, 136(sp)                     # 8-byte Folded Reload
	ld	t0, 128(sp)                     # 8-byte Folded Reload
	ld	t1, 152(sp)                     # 8-byte Folded Reload
	flw	fa2, 16(sp)                     # 4-byte Folded Reload
	j	.LBB0_24
.LBB0_23:                               #   in Loop: Header=BB0_24 Depth=2
	addi	t2, t2, 1
	add	t1, t1, s9
	add	t0, t0, s9
	add	a7, a7, s9
	add	a6, a6, s9
	li	a0, 94
	beq	t2, a0, .LBB0_1
.LBB0_24:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_26 Depth 3
                                        #       Child Loop BB0_29 Depth 3
	li	a0, 0
	bltu	s5, a1, .LBB0_28
# %bb.25:                               #   in Loop: Header=BB0_24 Depth=2
	mv	s1, t1
.LBB0_26:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_24 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	a2, s3, s1
	#APP
	vle32.v	v0, (a2)

	#NO_APP
	add	a2, t4, s1
	#APP
	vle32.v	v8, (a2)

	#NO_APP
	add	a2, s4, s1
	#APP
	vfsub.vf	v0, v0, fa0
	vfmul.vf	v0, v0, fa5
	vfmul.vf	v16, v0, fa4
	vfadd.vf	v16, v16, fa3

	#NO_APP
	#APP
	vfsub.vf	v8, v8, fa0
	vfmul.vf	v8, v8, fa5
	vfmul.vf	v24, v8, fa4
	vfadd.vf	v24, v24, fa3

	#NO_APP
	#APP
	vse32.v	v0, (a2)

	#NO_APP
	add	a2, s8, s1
	#APP
	vse32.v	v16, (a2)

	#NO_APP
	add	a2, t5, s1
	#APP
	vse32.v	v8, (a2)

	#NO_APP
	add	a2, t6, s1
	#APP
	vse32.v	v24, (a2)

	#NO_APP
	add	a0, a0, a1
	add	a2, a1, a0
	add	s1, s1, t3
	bltu	a2, s6, .LBB0_26
# %bb.27:                               #   in Loop: Header=BB0_24 Depth=2
	bltu	s10, a0, .LBB0_23
.LBB0_28:                               #   in Loop: Header=BB0_24 Depth=2
	slli	a4, a0, 2
	add	a3, t0, a4
	add	a2, a7, a4
	add	a4, a4, a6
.LBB0_29:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_24 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a3)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa0
	vfmul.vf	v0, v0, fa5
	vfmul.vf	v8, v0, fa4
	vfadd.vf	v8, v8, fa3

	#NO_APP
	#APP
	vse32.v	v0, (a2)

	#NO_APP
	#APP
	vse32.v	v8, (a4)

	#NO_APP
	add	a0, a0, s0
	add	a3, a3, a5
	add	a2, a2, a5
	add	a4, a4, a5
	bltu	a0, s5, .LBB0_29
	j	.LBB0_23
.LBB0_30:
	ld	ra, 264(sp)                     # 8-byte Folded Reload
	ld	s0, 256(sp)                     # 8-byte Folded Reload
	ld	s1, 248(sp)                     # 8-byte Folded Reload
	ld	s2, 240(sp)                     # 8-byte Folded Reload
	ld	s3, 232(sp)                     # 8-byte Folded Reload
	ld	s4, 224(sp)                     # 8-byte Folded Reload
	ld	s5, 216(sp)                     # 8-byte Folded Reload
	ld	s6, 208(sp)                     # 8-byte Folded Reload
	ld	s7, 200(sp)                     # 8-byte Folded Reload
	ld	s8, 192(sp)                     # 8-byte Folded Reload
	ld	s9, 184(sp)                     # 8-byte Folded Reload
	ld	s10, 176(sp)                    # 8-byte Folded Reload
	ld	s11, 168(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 272
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
