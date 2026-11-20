	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"kernel.c"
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
	sd	a6, 104(sp)                     # 8-byte Folded Spill
	sd	a5, 96(sp)                      # 8-byte Folded Spill
	sd	a2, 88(sp)                      # 8-byte Folded Spill
	mv	s3, a1
	li	a2, 0
	li	s9, 0
	li	a6, 0
	li	s10, 2
	ld	s11, 288(sp)
	ld	a1, 280(sp)
	sd	a1, 80(sp)                      # 8-byte Folded Spill
	ld	a1, 272(sp)
	sd	a1, 160(sp)                     # 8-byte Folded Spill
	li	t6, 1024
	fmv.w.x	fa5, zero
	li	s2, 1025
	lui	ra, 32
	lui	a1, 260096
	fmv.w.x	fa4, a1
	lui	a1, 229376
	fmv.w.x	fa3, a1
	sd	s11, 72(sp)                     # 8-byte Folded Spill
	mv	s1, a4
	mv	s0, s3
	mv	a5, a0
	sd	a7, 112(sp)                     # 8-byte Folded Spill
	sd	s11, 0(sp)                      # 8-byte Folded Spill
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
	sd	a3, 48(sp)                      # 8-byte Folded Spill
	sd	a6, 16(sp)                      # 8-byte Folded Spill
	sd	a2, 40(sp)                      # 8-byte Folded Spill
	slli	a2, a2, 3
	add	a2, a2, s11
	addi	a2, a2, 8
	sd	a2, 8(sp)                       # 8-byte Folded Spill
	sd	s1, 64(sp)                      # 8-byte Folded Spill
	mv	t5, s1
	sd	s0, 56(sp)                      # 8-byte Folded Spill
	sd	a5, 24(sp)                      # 8-byte Folded Spill
	mv	s5, a5
	sd	s9, 32(sp)                      # 8-byte Folded Spill
	mv	t1, s9
	sd	s10, 120(sp)                    # 8-byte Folded Spill
	j	.LBB0_3
.LBB0_2:                                #   in Loop: Header=BB0_3 Depth=2
	#APP
	vfmv.f.s	fa2, v24
	vfmv.f.s	fa1, v26
	vfmv.f.s	fa0, v28
	vfmv.f.s	ft0, v30

	#NO_APP
	ld	a1, 96(sp)                      # 8-byte Folded Reload
	ld	a3, 128(sp)                     # 8-byte Folded Reload
	add	a1, a1, a3
	fsw	fa2, 0(a1)
	ld	a1, 104(sp)                     # 8-byte Folded Reload
	add	a1, a1, a3
	fsw	fa1, 0(a1)
	ld	a7, 112(sp)                     # 8-byte Folded Reload
	add	a1, a7, a3
	ld	a2, 160(sp)                     # 8-byte Folded Reload
	add	a2, a2, a3
	addi	t1, t1, 1
	lui	a3, 1
	ld	s5, 136(sp)                     # 8-byte Folded Reload
	add	s5, s5, a3
	ld	s0, 144(sp)                     # 8-byte Folded Reload
	add	s0, s0, a3
	fsw	fa0, 0(a1)
	fsw	ft0, 0(a2)
	ld	t5, 152(sp)                     # 8-byte Folded Reload
	add	t5, t5, a3
	ld	s10, 120(sp)                    # 8-byte Folded Reload
	beq	t1, s10, .LBB0_14
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_11 Depth 3
                                        #         Child Loop BB0_12 Depth 4
                                        #       Child Loop BB0_6 Depth 3
                                        #         Child Loop BB0_7 Depth 4
                                        #         Child Loop BB0_9 Depth 4
	#APP
	vsetvli	t4, t6, e32, m2, ta, ma
	#NO_APP
	#APP
	vfmv.s.f	v24, fa5
	vfmv.s.f	v26, fa5
	vfmv.s.f	v28, fa5
	vfmv.s.f	v30, fa5

	#NO_APP
	slli	t2, t4, 2
	slli	a1, t1, 2
	ld	s4, 88(sp)                      # 8-byte Folded Reload
	sd	a1, 128(sp)                     # 8-byte Folded Spill
	add	s4, s4, a1
	sd	t5, 152(sp)                     # 8-byte Folded Spill
	sd	s0, 144(sp)                     # 8-byte Folded Spill
	sd	s5, 136(sp)                     # 8-byte Folded Spill
	li	t0, 0
	bgeu	t2, s2, .LBB0_10
# %bb.4:                                #   in Loop: Header=BB0_3 Depth=2
	slli	s8, t4, 1
	slli	s7, t4, 4
	add	t3, s8, t4
	add	s11, t5, s7
	add	s9, s0, s7
	add	s10, s5, s7
	slli	t3, t3, 2
	j	.LBB0_6
.LBB0_5:                                #   in Loop: Header=BB0_6 Depth=3
	addi	t0, t0, 1
	lui	ra, 32
	add	s11, s11, ra
	add	s9, s9, ra
	add	s10, s10, ra
	li	a1, 32
	beq	t0, a1, .LBB0_2
.LBB0_6:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_3 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_7 Depth 4
                                        #         Child Loop BB0_9 Depth 4
	li	a3, 0
	li	a5, 0
	mv	s0, s10
	mv	s6, s9
	mv	s5, s11
.LBB0_7:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_3 Depth=2
                                        #       Parent Loop BB0_6 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	a7, s5
	mv	t5, s6
	mv	ra, s0
	add	a3, a3, t2
	slli	s0, t0, 17
	slli	s1, t1, 12
	slli	a5, a5, 2
	slli	a2, s8, 2
	add	s5, a0, s0
	add	s6, s1, a5
	add	a1, s3, s0
	add	a6, s1, a5
	add	s0, s0, a4
	add	a5, a5, s1
	add	s5, s5, s6
	add	a1, a1, a6
	add	a5, a5, s0
	#APP
	vle32.v	v0, (s5)
	vle32.v	v2, (a1)

	#NO_APP
	add	a6, s5, t2
	add	s6, a1, t2
	add	s1, s5, a2
	add	s0, a1, a2
	add	s5, s5, t3
	add	a1, a1, t3
	#APP
	vle32.v	v4, (a6)
	vle32.v	v6, (s6)

	#NO_APP
	#APP
	vle32.v	v8, (s1)
	vle32.v	v10, (s0)

	#NO_APP
	#APP
	vle32.v	v12, (s5)
	vle32.v	v14, (a1)

	#NO_APP
	flw	fa2, 0(s4)
	add	a1, a5, t2
	add	a2, a2, a5
	add	s1, a5, t3
	#APP
	vfmul.vv	v16, v2, v0
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v0, v26
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (a5)
	vfredosum.vs	v28, v0, v28
	vfmul.vv	v16, v0, v2
	vfredosum.vs	v30, v16, v30

	#NO_APP
	#APP
	vfmul.vv	v16, v6, v4
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v4, v26
	vfmul.vf	v4, v4, fa2
	vse32.v	v4, (a1)
	vfredosum.vs	v28, v4, v28
	vfmul.vv	v16, v4, v6
	vfredosum.vs	v30, v16, v30

	#NO_APP
	#APP
	vfmul.vv	v16, v10, v8
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v8, v26
	vfmul.vf	v8, v8, fa2
	vse32.v	v8, (a2)
	vfredosum.vs	v28, v8, v28
	vfmul.vv	v16, v8, v10
	vfredosum.vs	v30, v16, v30

	#NO_APP
	#APP
	vfmul.vv	v16, v14, v12
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v12, v26
	vfmul.vf	v12, v12, fa2
	vse32.v	v12, (s1)
	vfredosum.vs	v28, v12, v28
	vfmul.vv	v16, v12, v14
	vfredosum.vs	v30, v16, v30

	#NO_APP
	add	a1, t2, a3
	add	s5, a7, s7
	add	s6, t5, s7
	add	s0, ra, s7
	mv	a5, a3
	bltu	a1, s2, .LBB0_7
# %bb.8:                                #   in Loop: Header=BB0_6 Depth=3
	li	a1, 1023
	bltu	a1, a3, .LBB0_5
.LBB0_9:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_3 Depth=2
                                        #       Parent Loop BB0_6 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (ra)
	vle32.v	v2, (t5)

	#NO_APP
	#APP
	vfmul.vv	v4, v2, v0
	vfredosum.vs	v24, v4, v24
	vfredosum.vs	v26, v0, v26
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (a7)
	vfredosum.vs	v28, v0, v28
	vfmul.vv	v4, v0, v2
	vfredosum.vs	v30, v4, v30

	#NO_APP
	add	a3, a3, t4
	add	a7, a7, t2
	add	t5, t5, t2
	add	ra, ra, t2
	bltu	a3, t6, .LBB0_9
	j	.LBB0_5
.LBB0_10:                               #   in Loop: Header=BB0_3 Depth=2
	mv	t3, s0
.LBB0_11:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_3 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_12 Depth 4
	li	a3, 0
	mv	a5, t5
	mv	s1, t3
	mv	s0, s5
.LBB0_12:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_3 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s0)
	vle32.v	v2, (s1)

	#NO_APP
	flw	fa2, 0(s4)
	#APP
	vfmul.vv	v4, v2, v0
	vfredosum.vs	v24, v4, v24
	vfredosum.vs	v26, v0, v26
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (a5)
	vfredosum.vs	v28, v0, v28
	vfmul.vv	v4, v0, v2
	vfredosum.vs	v30, v4, v30

	#NO_APP
	add	a3, a3, t4
	add	s0, s0, t2
	add	s1, s1, t2
	add	a5, a5, t2
	bltu	a3, t6, .LBB0_12
# %bb.13:                               #   in Loop: Header=BB0_11 Depth=3
	addi	t0, t0, 1
	add	s5, s5, ra
	add	t3, t3, ra
	add	t5, t5, ra
	li	a1, 32
	bne	t0, a1, .LBB0_11
	j	.LBB0_2
.LBB0_14:                               #   in Loop: Header=BB0_1 Depth=1
	ld	a3, 48(sp)                      # 8-byte Folded Reload
	mv	a2, a3
	ld	a5, 72(sp)                      # 8-byte Folded Reload
	ld	s1, 8(sp)                       # 8-byte Folded Reload
.LBB0_15:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa2, 0(a2)
.Lpcrel_hi0:
	auipc	a1, %pcrel_hi(.LCPI0_0)
	fld	fa1, %pcrel_lo(.Lpcrel_hi0)(a1)
	fcvt.d.s	fa2, fa2
	fadd.d	fa2, fa2, fa1
	fcvt.s.d	fa2, fa2
	fsqrt.s	fa2, fa2
	fdiv.s	fa2, fa4, fa2
	fsw	fa2, 0(a5)
	addi	a5, a5, 4
	addi	a2, a2, 4
	bne	a5, s1, .LBB0_15
# %bb.16:                               #   in Loop: Header=BB0_1 Depth=1
	ld	s8, 80(sp)                      # 8-byte Folded Reload
	ld	a6, 56(sp)                      # 8-byte Folded Reload
	ld	t0, 64(sp)                      # 8-byte Folded Reload
	ld	s9, 32(sp)                      # 8-byte Folded Reload
	mv	t1, s9
	ld	s11, 0(sp)                      # 8-byte Folded Reload
.LBB0_17:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_18 Depth 3
                                        #         Child Loop BB0_19 Depth 4
	li	t2, 0
	#APP
	vsetvli	s4, t6, e32, m8, ta, ma
	#NO_APP
	slli	s7, t1, 2
	add	s5, a7, s7
	ld	s6, 160(sp)                     # 8-byte Folded Reload
	add	s6, s6, s7
	add	s7, s7, s11
	slli	a1, s4, 2
	mv	t3, s8
	mv	t4, a6
	mv	t5, t0
.LBB0_18:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_17 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_19 Depth 4
	li	a2, 0
	mv	s0, t3
	mv	a5, t4
	mv	s1, t5
.LBB0_19:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_17 Depth=2
                                        #       Parent Loop BB0_18 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s1)
	vle32.v	v8, (a5)

	#NO_APP
	flw	fa2, 0(s5)
	flw	fa1, 0(s6)
	flw	fa0, 0(s7)
	#APP
	vfmul.vf	v8, v8, fa1
	vfadd.vf	v8, v8, fa2
	vfmul.vf	v8, v8, fa3
	vfsub.vv	v0, v0, v8
	vfmul.vf	v0, v0, fa0
	vse32.v	v0, (s0)

	#NO_APP
	add	a2, a2, s4
	add	s1, s1, a1
	add	a5, a5, a1
	add	s0, s0, a1
	bltu	a2, t6, .LBB0_19
# %bb.20:                               #   in Loop: Header=BB0_18 Depth=3
	addi	t2, t2, 1
	add	t5, t5, ra
	add	t4, t4, ra
	add	t3, t3, ra
	li	a2, 32
	bne	t2, a2, .LBB0_18
# %bb.21:                               #   in Loop: Header=BB0_17 Depth=2
	addi	t1, t1, 1
	lui	a1, 1
	add	t0, t0, a1
	add	a6, a6, a1
	add	s8, s8, a1
	bne	t1, s10, .LBB0_17
# %bb.22:                               #   in Loop: Header=BB0_1 Depth=1
	ld	t1, 16(sp)                      # 8-byte Folded Reload
	addiw	a6, t1, 2
	addi	s9, s9, 2
	addi	s10, s10, 2
	lui	t0, 2
	ld	a5, 24(sp)                      # 8-byte Folded Reload
	add	a5, a5, t0
	ld	s0, 56(sp)                      # 8-byte Folded Reload
	add	s0, s0, t0
	ld	s1, 64(sp)                      # 8-byte Folded Reload
	add	s1, s1, t0
	ld	a1, 72(sp)                      # 8-byte Folded Reload
	addi	a1, a1, 8
	sd	a1, 72(sp)                      # 8-byte Folded Spill
	addi	a3, a3, 8
	ld	a2, 40(sp)                      # 8-byte Folded Reload
	addi	a2, a2, 1
	ld	a1, 80(sp)                      # 8-byte Folded Reload
	add	a1, a1, t0
	sd	a1, 80(sp)                      # 8-byte Folded Spill
	li	a1, 29
	bgeu	a1, t1, .LBB0_1
# %bb.23:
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
