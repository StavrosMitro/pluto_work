	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_c2p0_zicsr2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zve32f1p0_zve32x1p0_zve64f1p0_zve64x1p0_zvl32b1p0_zvl64b1p0"
	.file	"kernel.c"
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
	sd	a6, 120(sp)                     # 8-byte Folded Spill
	sd	a5, 112(sp)                     # 8-byte Folded Spill
	mv	s7, a4
	mv	s4, a3
	sd	a2, 104(sp)                     # 8-byte Folded Spill
	mv	s3, a1
	mv	s5, a0
	li	a2, 0
	li	s6, 0
	li	s1, 0
	li	s9, 2
	ld	a3, 320(sp)
	ld	s10, 312(sp)
	ld	a1, 304(sp)
	sd	a1, 184(sp)                     # 8-byte Folded Spill
	li	s8, 1024
	fmv.w.x	fa1, zero
	li	t0, 1025
	lui	s11, 32
	li	ra, 32
	lui	a1, 260096
	fmv.w.x	fa0, a1
	lui	a1, 229376
	fmv.w.x	fa2, a1
	sd	a3, 144(sp)                     # 8-byte Folded Spill
	sd	a3, 88(sp)                      # 8-byte Folded Spill
	mv	a3, a4
	mv	a4, s3
	mv	a5, a0
	sd	a7, 128(sp)                     # 8-byte Folded Spill
	fsw	fa1, 12(sp)                     # 4-byte Folded Spill
	fsw	fa0, 100(sp)                    # 4-byte Folded Spill
	fsw	fa2, 8(sp)                      # 4-byte Folded Spill
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_3 Depth 2
                                        #       Child Loop BB0_11 Depth 3
                                        #         Child Loop BB0_12 Depth 4
                                        #       Child Loop BB0_6 Depth 3
                                        #         Child Loop BB0_7 Depth 4
                                        #         Child Loop BB0_9 Depth 4
                                        #     Child Loop BB0_15 Depth 2
                                        #     Child Loop BB0_17 Depth 2
                                        #       Child Loop BB0_18 Depth 3
                                        #         Child Loop BB0_19 Depth 4
	sd	s10, 40(sp)                     # 8-byte Folded Spill
	sd	s4, 64(sp)                      # 8-byte Folded Spill
	sd	s1, 24(sp)                      # 8-byte Folded Spill
	sd	a2, 56(sp)                      # 8-byte Folded Spill
	slli	a0, a2, 3
	ld	a1, 144(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	addi	a0, a0, 8
	sd	a0, 16(sp)                      # 8-byte Folded Spill
	sd	a3, 80(sp)                      # 8-byte Folded Spill
	sd	a4, 72(sp)                      # 8-byte Folded Spill
	mv	s0, a4
	sd	a5, 32(sp)                      # 8-byte Folded Spill
	sd	s6, 48(sp)                      # 8-byte Folded Spill
	mv	t5, s6
	sd	s9, 136(sp)                     # 8-byte Folded Spill
	j	.LBB0_3
.LBB0_2:                                #   in Loop: Header=BB0_3 Depth=2
	#APP
	vfmv.f.s	fa5, v24
	vfmv.f.s	fa4, v26
	vfmv.f.s	fa3, v28
	vfmv.f.s	fa2, v30

	#NO_APP
	ld	a0, 112(sp)                     # 8-byte Folded Reload
	ld	a2, 152(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	fsw	fa5, 0(a0)
	ld	a0, 120(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	fsw	fa4, 0(a0)
	ld	s2, 128(sp)                     # 8-byte Folded Reload
	add	a0, s2, a2
	ld	a1, 184(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	addi	t5, t5, 1
	lui	a2, 1
	ld	a5, 160(sp)                     # 8-byte Folded Reload
	add	a5, a5, a2
	ld	s0, 168(sp)                     # 8-byte Folded Reload
	add	s0, s0, a2
	fsw	fa3, 0(a0)
	fsw	fa2, 0(a1)
	ld	a3, 176(sp)                     # 8-byte Folded Reload
	add	a3, a3, a2
	ld	s9, 136(sp)                     # 8-byte Folded Reload
	beq	t5, s9, .LBB0_14
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_11 Depth 3
                                        #         Child Loop BB0_12 Depth 4
                                        #       Child Loop BB0_6 Depth 3
                                        #         Child Loop BB0_7 Depth 4
                                        #         Child Loop BB0_9 Depth 4
	#APP
	vsetvli	a6, s8, e32, m2, ta, ma
	#NO_APP
	#APP
	vfmv.s.f	v24, fa1
	vfmv.s.f	v26, fa1
	vfmv.s.f	v28, fa1
	vfmv.s.f	v30, fa1

	#NO_APP
	slli	s2, a6, 2
	slli	a0, t5, 2
	ld	t3, 104(sp)                     # 8-byte Folded Reload
	sd	a0, 152(sp)                     # 8-byte Folded Spill
	add	t3, t3, a0
	sd	a3, 176(sp)                     # 8-byte Folded Spill
	sd	s0, 168(sp)                     # 8-byte Folded Spill
	sd	a5, 160(sp)                     # 8-byte Folded Spill
	bgeu	s2, t0, .LBB0_10
# %bb.4:                                #   in Loop: Header=BB0_3 Depth=2
	li	s9, 0
	slli	a7, a6, 1
	slli	a4, a6, 4
	add	s1, a7, a6
	add	a0, a3, a4
	add	t2, s0, a4
	add	t4, a5, a4
	slli	s1, s1, 2
	j	.LBB0_6
.LBB0_5:                                #   in Loop: Header=BB0_6 Depth=3
	addi	s9, s9, 1
	lui	s11, 32
	ld	a0, 192(sp)                     # 8-byte Folded Reload
	add	a0, a0, s11
	add	t2, t2, s11
	add	t4, t4, s11
	li	ra, 32
	beq	s9, ra, .LBB0_2
.LBB0_6:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_3 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_7 Depth 4
                                        #         Child Loop BB0_9 Depth 4
	li	t6, 0
	li	a2, 0
	mv	a3, t4
	mv	s0, t2
	sd	a0, 192(sp)                     # 8-byte Folded Spill
	mv	a5, a0
.LBB0_7:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_3 Depth=2
                                        #       Parent Loop BB0_6 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	s11, a5
	mv	s10, s0
	mv	ra, a3
	add	t6, t6, s2
	slli	a3, s9, 17
	slli	a5, t5, 12
	slli	a2, a2, 2
	slli	s0, a7, 2
	add	s4, s5, a3
	add	t0, a5, a2
	add	s6, s3, a3
	add	t1, a5, a2
	add	a3, a3, s7
	add	a2, a2, a5
	add	t0, t0, s4
	add	t1, t1, s6
	add	a2, a2, a3
	#APP
	vle32.v	v0, (t0)
	vle32.v	v2, (t1)

	#NO_APP
	add	a3, t0, s2
	add	a5, t1, s2
	add	a1, t0, s0
	add	a0, t1, s0
	add	t0, t0, s1
	add	t1, t1, s1
	#APP
	vle32.v	v4, (a3)
	vle32.v	v6, (a5)

	#NO_APP
	#APP
	vle32.v	v8, (a1)
	vle32.v	v10, (a0)

	#NO_APP
	#APP
	vle32.v	v12, (t0)
	vle32.v	v14, (t1)

	#NO_APP
	li	t0, 1025
	flw	fa5, 0(t3)
	add	a0, a2, s2
	add	s0, s0, a2
	add	a1, a2, s1
	#APP
	vfmul.vv	v16, v2, v0
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v0, v26
	vfmul.vf	v0, v0, fa5
	vse32.v	v0, (a2)
	vfredosum.vs	v28, v0, v28
	vfmul.vv	v16, v0, v2
	vfredosum.vs	v30, v16, v30

	#NO_APP
	#APP
	vfmul.vv	v16, v6, v4
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v4, v26
	vfmul.vf	v4, v4, fa5
	vse32.v	v4, (a0)
	vfredosum.vs	v28, v4, v28
	vfmul.vv	v16, v4, v6
	vfredosum.vs	v30, v16, v30

	#NO_APP
	#APP
	vfmul.vv	v16, v10, v8
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v8, v26
	vfmul.vf	v8, v8, fa5
	vse32.v	v8, (s0)
	vfredosum.vs	v28, v8, v28
	vfmul.vv	v16, v8, v10
	vfredosum.vs	v30, v16, v30

	#NO_APP
	#APP
	vfmul.vv	v16, v14, v12
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v12, v26
	vfmul.vf	v12, v12, fa5
	vse32.v	v12, (a1)
	vfredosum.vs	v28, v12, v28
	vfmul.vv	v16, v12, v14
	vfredosum.vs	v30, v16, v30

	#NO_APP
	add	a0, s2, t6
	add	a5, s11, a4
	add	s0, s10, a4
	add	a3, ra, a4
	mv	a2, t6
	bltu	a0, t0, .LBB0_7
# %bb.8:                                #   in Loop: Header=BB0_6 Depth=3
	li	a0, 1023
	bltu	a0, t6, .LBB0_5
.LBB0_9:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_3 Depth=2
                                        #       Parent Loop BB0_6 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (ra)
	vle32.v	v2, (s10)

	#NO_APP
	#APP
	vfmul.vv	v4, v2, v0
	vfredosum.vs	v24, v4, v24
	vfredosum.vs	v26, v0, v26
	vfmul.vf	v0, v0, fa5
	vse32.v	v0, (s11)
	vfredosum.vs	v28, v0, v28
	vfmul.vv	v4, v0, v2
	vfredosum.vs	v30, v4, v30

	#NO_APP
	add	t6, t6, a6
	add	s11, s11, s2
	add	s10, s10, s2
	add	ra, ra, s2
	bltu	t6, s8, .LBB0_9
	j	.LBB0_5
.LBB0_10:                               #   in Loop: Header=BB0_3 Depth=2
	li	t2, 0
	mv	s1, a3
	mv	a1, a5
.LBB0_11:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_3 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_12 Depth 4
	li	a5, 0
	mv	a2, s1
	mv	a3, s0
	mv	a4, a1
.LBB0_12:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_3 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a4)
	vle32.v	v2, (a3)

	#NO_APP
	flw	fa5, 0(t3)
	#APP
	vfmul.vv	v4, v2, v0
	vfredosum.vs	v24, v4, v24
	vfredosum.vs	v26, v0, v26
	vfmul.vf	v0, v0, fa5
	vse32.v	v0, (a2)
	vfredosum.vs	v28, v0, v28
	vfmul.vv	v4, v0, v2
	vfredosum.vs	v30, v4, v30

	#NO_APP
	add	a5, a5, a6
	add	a4, a4, s2
	add	a3, a3, s2
	add	a2, a2, s2
	bltu	a5, s8, .LBB0_12
# %bb.13:                               #   in Loop: Header=BB0_11 Depth=3
	addi	t2, t2, 1
	add	a1, a1, s11
	add	s0, s0, s11
	add	s1, s1, s11
	bne	t2, ra, .LBB0_11
	j	.LBB0_2
.LBB0_14:                               #   in Loop: Header=BB0_1 Depth=1
	ld	s4, 64(sp)                      # 8-byte Folded Reload
	mv	s0, s4
	ld	s1, 88(sp)                      # 8-byte Folded Reload
	ld	s6, 16(sp)                      # 8-byte Folded Reload
.LBB0_15:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	lw	a0, 0(s0)
	call	__extendsfdf2
.Lpcrel_hi0:
	auipc	a1, %pcrel_hi(.LCPI0_0)
	ld	a1, %pcrel_lo(.Lpcrel_hi0)(a1)
	call	__adddf3
	call	__truncdfsf2
	flw	fa0, 100(sp)                    # 4-byte Folded Reload
	fmv.w.x	fa5, a0
	fsqrt.s	fa5, fa5
	fdiv.s	fa5, fa0, fa5
	fsw	fa5, 0(s1)
	addi	s1, s1, 4
	addi	s0, s0, 4
	bne	s1, s6, .LBB0_15
# %bb.16:                               #   in Loop: Header=BB0_1 Depth=1
	ld	s10, 40(sp)                     # 8-byte Folded Reload
	mv	a6, s10
	ld	a7, 72(sp)                      # 8-byte Folded Reload
	ld	t0, 80(sp)                      # 8-byte Folded Reload
	ld	s6, 48(sp)                      # 8-byte Folded Reload
	mv	t1, s6
	flw	fa1, 12(sp)                     # 4-byte Folded Reload
	li	ra, 32
	flw	fa2, 8(sp)                      # 4-byte Folded Reload
.LBB0_17:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_18 Depth 3
                                        #         Child Loop BB0_19 Depth 4
	li	t2, 0
	#APP
	vsetvli	t6, s8, e32, m8, ta, ma
	#NO_APP
	slli	a0, t1, 2
	add	s1, s2, a0
	ld	s0, 184(sp)                     # 8-byte Folded Reload
	add	s0, s0, a0
	ld	a1, 144(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	slli	a4, t6, 2
	mv	t3, a6
	mv	t4, a7
	mv	t5, t0
.LBB0_18:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_17 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_19 Depth 4
	li	a1, 0
	mv	a5, t3
	mv	a2, t4
	mv	a3, t5
.LBB0_19:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_17 Depth=2
                                        #       Parent Loop BB0_18 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a3)
	vle32.v	v8, (a2)

	#NO_APP
	flw	fa5, 0(s1)
	flw	fa4, 0(s0)
	flw	fa3, 0(a0)
	#APP
	vfmul.vf	v8, v8, fa4
	vfadd.vf	v8, v8, fa5
	vfmul.vf	v8, v8, fa2
	vfsub.vv	v0, v0, v8
	vfmul.vf	v0, v0, fa3
	vse32.v	v0, (a5)

	#NO_APP
	add	a1, a1, t6
	add	a3, a3, a4
	add	a2, a2, a4
	add	a5, a5, a4
	bltu	a1, s8, .LBB0_19
# %bb.20:                               #   in Loop: Header=BB0_18 Depth=3
	addi	t2, t2, 1
	add	t5, t5, s11
	add	t4, t4, s11
	add	t3, t3, s11
	bne	t2, ra, .LBB0_18
# %bb.21:                               #   in Loop: Header=BB0_17 Depth=2
	addi	t1, t1, 1
	lui	a0, 1
	add	t0, t0, a0
	add	a7, a7, a0
	add	a6, a6, a0
	bne	t1, s9, .LBB0_17
# %bb.22:                               #   in Loop: Header=BB0_1 Depth=1
	ld	a0, 24(sp)                      # 8-byte Folded Reload
	addiw	s1, a0, 2
	addi	s6, s6, 2
	addi	s9, s9, 2
	lui	a1, 2
	ld	a5, 32(sp)                      # 8-byte Folded Reload
	add	a5, a5, a1
	ld	a4, 72(sp)                      # 8-byte Folded Reload
	add	a4, a4, a1
	ld	a3, 80(sp)                      # 8-byte Folded Reload
	add	a3, a3, a1
	ld	a2, 88(sp)                      # 8-byte Folded Reload
	addi	a2, a2, 8
	sd	a2, 88(sp)                      # 8-byte Folded Spill
	addi	s4, s4, 8
	ld	a2, 56(sp)                      # 8-byte Folded Reload
	addi	a2, a2, 1
	add	s10, s10, a1
	li	t0, 1025
	li	a1, 29
	bgeu	a1, a0, .LBB0_1
# %bb.23:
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
