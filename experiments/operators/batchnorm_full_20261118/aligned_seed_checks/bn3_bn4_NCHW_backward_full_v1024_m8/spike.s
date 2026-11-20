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
	li	a2, 0
	li	s3, 0
	li	a6, 0
	li	s10, 8
	ld	s11, 288(sp)
	ld	ra, 280(sp)
	ld	a5, 272(sp)
	sd	a5, 160(sp)                     # 8-byte Folded Spill
	li	t6, 256
	fmv.w.x	fa5, zero
	li	t2, 257
	lui	a5, 260096
	fmv.w.x	fa4, a5
	lui	a5, 233472
	fmv.w.x	fa3, a5
	sd	s11, 80(sp)                     # 8-byte Folded Spill
	mv	s0, a4
	mv	s1, a1
	mv	t0, a0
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
	sd	ra, 32(sp)                      # 8-byte Folded Spill
	sd	a3, 56(sp)                      # 8-byte Folded Spill
	sd	a6, 16(sp)                      # 8-byte Folded Spill
	sd	a2, 48(sp)                      # 8-byte Folded Spill
	slli	a2, a2, 5
	add	a2, a2, s11
	addi	a2, a2, 32
	sd	a2, 8(sp)                       # 8-byte Folded Spill
	sd	s0, 72(sp)                      # 8-byte Folded Spill
	mv	t3, s0
	sd	s1, 64(sp)                      # 8-byte Folded Spill
	mv	t4, s1
	sd	t0, 24(sp)                      # 8-byte Folded Spill
	mv	s1, t0
	sd	s3, 40(sp)                      # 8-byte Folded Spill
	mv	t1, s3
	sd	s10, 120(sp)                    # 8-byte Folded Spill
	j	.LBB0_3
.LBB0_2:                                #   in Loop: Header=BB0_3 Depth=2
	#APP
	vfmv.f.s	fa2, v24
	vfmv.f.s	fa1, v26
	vfmv.f.s	fa0, v28
	vfmv.f.s	ft0, v30

	#NO_APP
	ld	a2, 96(sp)                      # 8-byte Folded Reload
	ld	a5, 128(sp)                     # 8-byte Folded Reload
	add	a2, a2, a5
	fsw	fa2, 0(a2)
	ld	a2, 104(sp)                     # 8-byte Folded Reload
	add	a2, a2, a5
	fsw	fa1, 0(a2)
	ld	a7, 112(sp)                     # 8-byte Folded Reload
	add	a2, a7, a5
	ld	a3, 160(sp)                     # 8-byte Folded Reload
	add	a3, a3, a5
	addi	t1, t1, 1
	ld	s1, 136(sp)                     # 8-byte Folded Reload
	addi	s1, s1, 1024
	ld	t4, 144(sp)                     # 8-byte Folded Reload
	addi	t4, t4, 1024
	fsw	fa0, 0(a2)
	fsw	ft0, 0(a3)
	ld	t3, 152(sp)                     # 8-byte Folded Reload
	addi	t3, t3, 1024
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
	vsetvli	t0, t6, e32, m2, ta, ma
	#NO_APP
	#APP
	vfmv.s.f	v24, fa5
	vfmv.s.f	v26, fa5
	vfmv.s.f	v28, fa5
	vfmv.s.f	v30, fa5

	#NO_APP
	slli	s2, t0, 2
	slli	a2, t1, 2
	ld	s8, 88(sp)                      # 8-byte Folded Reload
	sd	a2, 128(sp)                     # 8-byte Folded Spill
	add	s8, s8, a2
	sd	t3, 152(sp)                     # 8-byte Folded Spill
	sd	t4, 144(sp)                     # 8-byte Folded Spill
	sd	s1, 136(sp)                     # 8-byte Folded Spill
	bgeu	s2, t2, .LBB0_10
# %bb.4:                                #   in Loop: Header=BB0_3 Depth=2
	li	s5, 0
	slli	ra, t0, 1
	slli	a6, t0, 4
	add	a5, ra, t0
	add	s3, t3, a6
	add	s4, t4, a6
	add	s6, s1, a6
	slli	s9, a5, 2
	j	.LBB0_6
.LBB0_5:                                #   in Loop: Header=BB0_6 Depth=3
	addi	s5, s5, 1
	lui	a2, 16
	add	s3, s3, a2
	add	s4, s4, a2
	add	s6, s6, a2
	li	a2, 32
	beq	s5, a2, .LBB0_2
.LBB0_6:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_3 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_7 Depth 4
                                        #         Child Loop BB0_9 Depth 4
	li	t4, 0
	li	s0, 0
	mv	t3, s6
	mv	s7, s4
	mv	s10, s3
.LBB0_7:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_3 Depth=2
                                        #       Parent Loop BB0_6 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	a7, s10
	mv	t5, s7
	mv	s11, t3
	add	t4, t4, s2
	slli	s1, s5, 16
	slli	a2, t1, 10
	slli	s0, s0, 2
	slli	a3, ra, 2
	add	t3, a0, s1
	add	s10, a2, s0
	add	s7, a1, s1
	add	a5, a2, s0
	add	s1, s1, a4
	add	a2, a2, s0
	add	t3, t3, s10
	add	a5, a5, s7
	add	a2, a2, s1
	#APP
	vle32.v	v0, (t3)
	vle32.v	v2, (a5)

	#NO_APP
	add	s7, t3, s2
	add	s1, a5, s2
	add	s10, t3, a3
	add	s0, a5, a3
	add	t3, t3, s9
	add	a5, a5, s9
	#APP
	vle32.v	v4, (s7)
	vle32.v	v6, (s1)

	#NO_APP
	#APP
	vle32.v	v8, (s10)
	vle32.v	v10, (s0)

	#NO_APP
	#APP
	vle32.v	v12, (t3)
	vle32.v	v14, (a5)

	#NO_APP
	flw	fa2, 0(s8)
	add	a5, a2, s2
	add	a3, a3, a2
	add	s1, a2, s9
	#APP
	vfmul.vv	v16, v2, v0
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v0, v26
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (a2)
	vfredosum.vs	v28, v0, v28
	vfmul.vv	v16, v0, v2
	vfredosum.vs	v30, v16, v30

	#NO_APP
	#APP
	vfmul.vv	v16, v6, v4
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v4, v26
	vfmul.vf	v4, v4, fa2
	vse32.v	v4, (a5)
	vfredosum.vs	v28, v4, v28
	vfmul.vv	v16, v4, v6
	vfredosum.vs	v30, v16, v30

	#NO_APP
	#APP
	vfmul.vv	v16, v10, v8
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v8, v26
	vfmul.vf	v8, v8, fa2
	vse32.v	v8, (a3)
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
	add	a2, s2, t4
	add	s10, a7, a6
	add	s7, t5, a6
	add	t3, s11, a6
	mv	s0, t4
	bltu	a2, t2, .LBB0_7
# %bb.8:                                #   in Loop: Header=BB0_6 Depth=3
	li	a2, 255
	bltu	a2, t4, .LBB0_5
.LBB0_9:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_3 Depth=2
                                        #       Parent Loop BB0_6 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s11)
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
	add	t4, t4, t0
	add	a7, a7, s2
	add	t5, t5, s2
	add	s11, s11, s2
	bltu	t4, t6, .LBB0_9
	j	.LBB0_5
.LBB0_10:                               #   in Loop: Header=BB0_3 Depth=2
	li	a7, 0
	mv	s4, s1
.LBB0_11:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_3 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_12 Depth 4
	li	a3, 0
	mv	a5, t3
	mv	s1, t4
	mv	s0, s4
.LBB0_12:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_3 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s0)
	vle32.v	v2, (s1)

	#NO_APP
	flw	fa2, 0(s8)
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
	add	a3, a3, t0
	add	s0, s0, s2
	add	s1, s1, s2
	add	a5, a5, s2
	bltu	a3, t6, .LBB0_12
# %bb.13:                               #   in Loop: Header=BB0_11 Depth=3
	addi	a7, a7, 1
	lui	a2, 16
	add	s4, s4, a2
	add	t4, t4, a2
	add	t3, t3, a2
	li	a2, 32
	bne	a7, a2, .LBB0_11
	j	.LBB0_2
.LBB0_14:                               #   in Loop: Header=BB0_1 Depth=1
	ld	a3, 56(sp)                      # 8-byte Folded Reload
	mv	a2, a3
	ld	s1, 80(sp)                      # 8-byte Folded Reload
	ld	s0, 8(sp)                       # 8-byte Folded Reload
.LBB0_15:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa2, 0(a2)
.Lpcrel_hi0:
	auipc	a5, %pcrel_hi(.LCPI0_0)
	fld	fa1, %pcrel_lo(.Lpcrel_hi0)(a5)
	fcvt.d.s	fa2, fa2
	fadd.d	fa2, fa2, fa1
	fcvt.s.d	fa2, fa2
	fsqrt.s	fa2, fa2
	fdiv.s	fa2, fa4, fa2
	fsw	fa2, 0(s1)
	addi	s1, s1, 4
	addi	a2, a2, 4
	bne	s1, s0, .LBB0_15
# %bb.16:                               #   in Loop: Header=BB0_1 Depth=1
	ld	ra, 32(sp)                      # 8-byte Folded Reload
	mv	a6, ra
	ld	t0, 64(sp)                      # 8-byte Folded Reload
	ld	t1, 72(sp)                      # 8-byte Folded Reload
	ld	s3, 40(sp)                      # 8-byte Folded Reload
	mv	t3, s3
	ld	s11, 0(sp)                      # 8-byte Folded Reload
.LBB0_17:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_18 Depth 3
                                        #         Child Loop BB0_19 Depth 4
	li	t4, 0
	#APP
	vsetvli	s6, t6, e32, m8, ta, ma
	#NO_APP
	slli	s9, t3, 2
	add	s7, a7, s9
	ld	s8, 160(sp)                     # 8-byte Folded Reload
	add	s8, s8, s9
	add	s9, s9, s11
	slli	s2, s6, 2
	mv	t5, a6
	mv	s4, t0
	mv	s5, t1
.LBB0_18:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_17 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_19 Depth 4
	li	a2, 0
	mv	s0, t5
	mv	a5, s4
	mv	s1, s5
.LBB0_19:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_17 Depth=2
                                        #       Parent Loop BB0_18 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s1)
	vle32.v	v8, (a5)

	#NO_APP
	flw	fa2, 0(s7)
	flw	fa1, 0(s8)
	flw	fa0, 0(s9)
	#APP
	vfmul.vf	v8, v8, fa1
	vfadd.vf	v8, v8, fa2
	vfmul.vf	v8, v8, fa3
	vfsub.vv	v0, v0, v8
	vfmul.vf	v0, v0, fa0
	vse32.v	v0, (s0)

	#NO_APP
	add	a2, a2, s6
	add	s1, s1, s2
	add	a5, a5, s2
	add	s0, s0, s2
	bltu	a2, t6, .LBB0_19
# %bb.20:                               #   in Loop: Header=BB0_18 Depth=3
	addi	t4, t4, 1
	lui	a2, 16
	add	s5, s5, a2
	add	s4, s4, a2
	add	t5, t5, a2
	li	a2, 32
	bne	t4, a2, .LBB0_18
# %bb.21:                               #   in Loop: Header=BB0_17 Depth=2
	addi	t3, t3, 1
	addi	t1, t1, 1024
	addi	t0, t0, 1024
	addi	a6, a6, 1024
	bne	t3, s10, .LBB0_17
# %bb.22:                               #   in Loop: Header=BB0_1 Depth=1
	ld	t1, 16(sp)                      # 8-byte Folded Reload
	addiw	a6, t1, 8
	addi	s3, s3, 8
	addi	s10, s10, 8
	lui	a5, 2
	ld	t0, 24(sp)                      # 8-byte Folded Reload
	add	t0, t0, a5
	ld	s1, 64(sp)                      # 8-byte Folded Reload
	add	s1, s1, a5
	ld	s0, 72(sp)                      # 8-byte Folded Reload
	add	s0, s0, a5
	ld	a2, 80(sp)                      # 8-byte Folded Reload
	addi	a2, a2, 32
	sd	a2, 80(sp)                      # 8-byte Folded Spill
	addi	a3, a3, 32
	ld	a2, 48(sp)                      # 8-byte Folded Reload
	addi	a2, a2, 1
	add	ra, ra, a5
	li	a5, 55
	bgeu	a5, t1, .LBB0_1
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
