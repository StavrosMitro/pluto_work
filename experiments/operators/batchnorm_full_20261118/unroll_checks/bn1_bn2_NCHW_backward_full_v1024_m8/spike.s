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
	addi	sp, sp, -336
	sd	ra, 328(sp)                     # 8-byte Folded Spill
	sd	s0, 320(sp)                     # 8-byte Folded Spill
	sd	s1, 312(sp)                     # 8-byte Folded Spill
	sd	s2, 304(sp)                     # 8-byte Folded Spill
	sd	s3, 296(sp)                     # 8-byte Folded Spill
	sd	s4, 288(sp)                     # 8-byte Folded Spill
	sd	s5, 280(sp)                     # 8-byte Folded Spill
	sd	s6, 272(sp)                     # 8-byte Folded Spill
	sd	s7, 264(sp)                     # 8-byte Folded Spill
	sd	s8, 256(sp)                     # 8-byte Folded Spill
	sd	s9, 248(sp)                     # 8-byte Folded Spill
	sd	s10, 240(sp)                    # 8-byte Folded Spill
	sd	s11, 232(sp)                    # 8-byte Folded Spill
	sd	a6, 96(sp)                      # 8-byte Folded Spill
	sd	a5, 88(sp)                      # 8-byte Folded Spill
	sd	a3, 72(sp)                      # 8-byte Folded Spill
	sd	a2, 80(sp)                      # 8-byte Folded Spill
	sd	a1, 216(sp)                     # 8-byte Folded Spill
	mv	s8, a0
	li	a3, 0
	li	t1, 0
	li	a6, 0
	li	a0, 2
	sd	a0, 160(sp)                     # 8-byte Folded Spill
	ld	a5, 352(sp)
	ld	a0, 344(sp)
	sd	a0, 64(sp)                      # 8-byte Folded Spill
	ld	a0, 336(sp)
	sd	a0, 144(sp)                     # 8-byte Folded Spill
	fmv.w.x	fa5, zero
	li	s9, 1025
	lui	a0, 260096
	fmv.w.x	fa4, a0
	lui	a0, 229376
	fmv.w.x	fa3, a0
	sd	a5, 104(sp)                     # 8-byte Folded Spill
	sd	a5, 56(sp)                      # 8-byte Folded Spill
	mv	a5, a4
	mv	s1, a1
	mv	s0, s8
	sd	s8, 224(sp)                     # 8-byte Folded Spill
	sd	a7, 152(sp)                     # 8-byte Folded Spill
	sd	a4, 168(sp)                     # 8-byte Folded Spill
	j	.LBB0_2
.LBB0_1:                                #   in Loop: Header=BB0_2 Depth=1
	ld	a2, 8(sp)                       # 8-byte Folded Reload
	addiw	a6, a2, 2
	ld	t1, 48(sp)                      # 8-byte Folded Reload
	addi	t1, t1, 2
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 2
	sd	a0, 160(sp)                     # 8-byte Folded Spill
	lui	a1, 2
	ld	s0, 16(sp)                      # 8-byte Folded Reload
	add	s0, s0, a1
	ld	s1, 32(sp)                      # 8-byte Folded Reload
	add	s1, s1, a1
	ld	a5, 40(sp)                      # 8-byte Folded Reload
	add	a5, a5, a1
	ld	a0, 56(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 56(sp)                      # 8-byte Folded Spill
	ld	a0, 72(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 72(sp)                      # 8-byte Folded Spill
	ld	a3, 24(sp)                      # 8-byte Folded Reload
	addi	a3, a3, 1
	ld	a0, 64(sp)                      # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 64(sp)                      # 8-byte Folded Spill
	ld	s8, 224(sp)                     # 8-byte Folded Reload
	li	a0, 29
	bltu	a0, a2, .LBB0_30
.LBB0_2:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_4 Depth 2
                                        #       Child Loop BB0_12 Depth 3
                                        #         Child Loop BB0_13 Depth 4
                                        #       Child Loop BB0_7 Depth 3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
                                        #     Child Loop BB0_16 Depth 2
                                        #     Child Loop BB0_19 Depth 2
                                        #       Child Loop BB0_27 Depth 3
                                        #         Child Loop BB0_28 Depth 4
                                        #       Child Loop BB0_22 Depth 3
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_25 Depth 4
	sd	a6, 8(sp)                       # 8-byte Folded Spill
	sd	a3, 24(sp)                      # 8-byte Folded Spill
	slli	a0, a3, 3
	ld	a1, 104(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	addi	a0, a0, 8
	sd	a0, 176(sp)                     # 8-byte Folded Spill
	sd	a5, 40(sp)                      # 8-byte Folded Spill
	mv	a2, a5
	sd	s1, 32(sp)                      # 8-byte Folded Spill
	mv	a4, s1
	sd	s0, 16(sp)                      # 8-byte Folded Spill
	sd	t1, 48(sp)                      # 8-byte Folded Spill
	j	.LBB0_4
.LBB0_3:                                #   in Loop: Header=BB0_4 Depth=2
	li	a3, 1024
	#APP
	vfmv.f.s	fa2, v28
	vfmv.f.s	fa1, v29
	vfmv.f.s	fa0, v30
	vfmv.f.s	ft0, v31

	#NO_APP
	ld	a0, 88(sp)                      # 8-byte Folded Reload
	ld	a2, 184(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	fsw	fa2, 0(a0)
	ld	a0, 96(sp)                      # 8-byte Folded Reload
	add	a0, a0, a2
	fsw	fa1, 0(a0)
	ld	a7, 152(sp)                     # 8-byte Folded Reload
	add	a0, a7, a2
	ld	a1, 144(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	addi	t1, t1, 1
	lui	a2, 1
	ld	s0, 192(sp)                     # 8-byte Folded Reload
	add	s0, s0, a2
	ld	a4, 200(sp)                     # 8-byte Folded Reload
	add	a4, a4, a2
	fsw	fa0, 0(a0)
	fsw	ft0, 0(a1)
	ld	a0, 208(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	beq	t1, a0, .LBB0_15
.LBB0_4:                                #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_12 Depth 3
                                        #         Child Loop BB0_13 Depth 4
                                        #       Child Loop BB0_7 Depth 3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	li	a0, 1024
	#APP
	vsetvli	ra, a0, e32, m4, ta, ma
	#NO_APP
	#APP
	vfmv.s.f	v28, fa5
	vfmv.s.f	v29, fa5
	vfmv.s.f	v30, fa5
	vfmv.s.f	v31, fa5

	#NO_APP
	slli	t2, ra, 3
	slli	a1, t1, 2
	ld	t4, 80(sp)                      # 8-byte Folded Reload
	sd	a1, 184(sp)                     # 8-byte Folded Spill
	add	t4, t4, a1
	slli	s2, ra, 2
	sd	a2, 208(sp)                     # 8-byte Folded Spill
	sd	a4, 200(sp)                     # 8-byte Folded Spill
	sd	s0, 192(sp)                     # 8-byte Folded Spill
	bgeu	t2, s9, .LBB0_11
# %bb.5:                                #   in Loop: Header=BB0_4 Depth=2
	li	s5, 0
	slli	t3, ra, 1
	add	s10, s2, ra
	sub	s1, t2, ra
	slli	t5, ra, 5
	add	s11, t3, ra
	sub	s3, t2, t3
	add	a7, a2, t5
	add	a6, a4, t5
	add	t6, s0, t5
	slli	s10, s10, 2
	slli	s11, s11, 2
	slli	s3, s3, 2
	slli	s7, s1, 2
	j	.LBB0_7
.LBB0_6:                                #   in Loop: Header=BB0_7 Depth=3
	addi	s5, s5, 1
	lui	a0, 32
	add	a7, a7, a0
	add	a6, a6, a0
	add	t6, t6, a0
	li	a0, 32
	beq	s5, a0, .LBB0_3
.LBB0_7:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	li	a2, 0
	li	s0, 0
	mv	a1, t6
	mv	a4, a6
	mv	a3, a7
	ld	s4, 168(sp)                     # 8-byte Folded Reload
.LBB0_8:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	s6, a3
	mv	a5, a4
	mv	t0, a1
	add	a2, a2, t2
	slli	a1, s5, 17
	slli	s1, t1, 12
	slli	s9, s0, 2
	add	s0, s8, a1
	add	a3, s1, s9
	ld	s8, 216(sp)                     # 8-byte Folded Reload
	add	s8, s8, a1
	add	a4, s1, s9
	add	s0, s0, a3
	add	s8, s8, a4
	#APP
	vle32.v	v0, (s0)
	vle32.v	v4, (s8)

	#NO_APP
	add	a3, s0, s2
	add	a4, s8, s2
	#APP
	vle32.v	v8, (a3)
	vle32.v	v12, (a4)

	#NO_APP
	slli	a3, t3, 2
	slli	a4, s2, 2
	add	a1, a1, s4
	add	s1, s1, s9
	li	s9, 1025
	flw	fa2, 0(t4)
	add	a1, a1, s1
	add	s1, s0, a3
	add	a0, s8, a3
	#APP
	vfmul.vv	v16, v4, v0
	vfredosum.vs	v28, v16, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (a1)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v16, v0, v4
	vfredosum.vs	v31, v16, v31

	#NO_APP
	#APP
	vle32.v	v0, (s1)
	vle32.v	v4, (a0)

	#NO_APP
	add	a0, a1, s2
	add	s1, s0, s11
	#APP
	vfmul.vv	v16, v12, v8
	vfredosum.vs	v28, v16, v28
	vfredosum.vs	v29, v8, v29
	vfmul.vf	v8, v8, fa2
	vse32.v	v8, (a0)
	vfredosum.vs	v30, v8, v30
	vfmul.vv	v16, v8, v12
	vfredosum.vs	v31, v16, v31

	#NO_APP
	add	a0, s8, s11
	add	a3, a3, a1
	#APP
	vle32.v	v8, (s1)
	vle32.v	v12, (a0)

	#NO_APP
	add	a0, s0, a4
	add	s1, s8, a4
	#APP
	vfmul.vv	v16, v4, v0
	vfredosum.vs	v28, v16, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (a3)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v16, v0, v4
	vfredosum.vs	v31, v16, v31

	#NO_APP
	add	a3, a1, s11
	#APP
	vle32.v	v0, (a0)
	vle32.v	v4, (s1)

	#NO_APP
	add	a0, s0, s10
	add	s1, s8, s10
	add	a4, a4, a1
	#APP
	vfmul.vv	v16, v12, v8
	vfredosum.vs	v28, v16, v28
	vfredosum.vs	v29, v8, v29
	vfmul.vf	v8, v8, fa2
	vse32.v	v8, (a3)
	vfredosum.vs	v30, v8, v30
	vfmul.vv	v16, v8, v12
	vfredosum.vs	v31, v16, v31

	#NO_APP
	add	a3, s0, s3
	#APP
	vle32.v	v8, (a0)
	vle32.v	v12, (s1)

	#NO_APP
	add	a0, s8, s3
	add	s1, a1, s10
	add	s0, s0, s7
	add	s8, s8, s7
	#APP
	vfmul.vv	v16, v4, v0
	vfredosum.vs	v28, v16, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (a4)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v16, v0, v4
	vfredosum.vs	v31, v16, v31

	#NO_APP
	add	a4, a1, s3
	add	a1, a1, s7
	#APP
	vle32.v	v0, (a3)
	vle32.v	v4, (a0)

	#NO_APP
	#APP
	vfmul.vv	v16, v12, v8
	vfredosum.vs	v28, v16, v28
	vfredosum.vs	v29, v8, v29
	vfmul.vf	v8, v8, fa2
	vse32.v	v8, (s1)
	vfredosum.vs	v30, v8, v30
	vfmul.vv	v16, v8, v12
	vfredosum.vs	v31, v16, v31

	#NO_APP
	#APP
	vle32.v	v8, (s0)
	vle32.v	v12, (s8)

	#NO_APP
	ld	s8, 224(sp)                     # 8-byte Folded Reload
	#APP
	vfmul.vv	v16, v4, v0
	vfredosum.vs	v28, v16, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (a4)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v16, v0, v4
	vfredosum.vs	v31, v16, v31

	#NO_APP
	#APP
	vfmul.vv	v16, v12, v8
	vfredosum.vs	v28, v16, v28
	vfredosum.vs	v29, v8, v29
	vfmul.vf	v8, v8, fa2
	vse32.v	v8, (a1)
	vfredosum.vs	v30, v8, v30
	vfmul.vv	v16, v8, v12
	vfredosum.vs	v31, v16, v31

	#NO_APP
	add	a0, t2, a2
	add	a3, s6, t5
	add	a4, a5, t5
	add	a1, t0, t5
	mv	s0, a2
	bltu	a0, s9, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_7 Depth=3
	li	a0, 1024
	li	a1, 1023
	bltu	a1, a2, .LBB0_6
.LBB0_10:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (t0)
	vle32.v	v4, (a5)

	#NO_APP
	#APP
	vfmul.vv	v8, v4, v0
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (s6)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v8, v0, v4
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	a2, a2, ra
	add	s6, s6, s2
	add	a5, a5, s2
	add	t0, t0, s2
	bltu	a2, a0, .LBB0_10
	j	.LBB0_6
.LBB0_11:                               #   in Loop: Header=BB0_4 Depth=2
	li	a6, 0
	mv	a1, s0
.LBB0_12:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_13 Depth 4
	li	s0, 0
	mv	a3, a2
	mv	a5, a4
	mv	s1, a1
.LBB0_13:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_12 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s1)
	vle32.v	v4, (a5)

	#NO_APP
	flw	fa2, 0(t4)
	#APP
	vfmul.vv	v8, v4, v0
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (a3)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v8, v0, v4
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	s0, s0, ra
	add	s1, s1, s2
	add	a5, a5, s2
	add	a3, a3, s2
	bltu	s0, a0, .LBB0_13
# %bb.14:                               #   in Loop: Header=BB0_12 Depth=3
	addi	a6, a6, 1
	lui	a3, 32
	add	a1, a1, a3
	add	a4, a4, a3
	add	a2, a2, a3
	li	a3, 32
	bne	a6, a3, .LBB0_12
	j	.LBB0_3
.LBB0_15:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a1, 72(sp)                      # 8-byte Folded Reload
	ld	a2, 56(sp)                      # 8-byte Folded Reload
	ld	a4, 176(sp)                     # 8-byte Folded Reload
.LBB0_16:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa2, 0(a1)
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(.LCPI0_0)
	fld	fa1, %pcrel_lo(.Lpcrel_hi0)(a0)
	fcvt.d.s	fa2, fa2
	fadd.d	fa2, fa2, fa1
	fcvt.s.d	fa2, fa2
	fsqrt.s	fa2, fa2
	fdiv.s	fa2, fa4, fa2
	fsw	fa2, 0(a2)
	addi	a2, a2, 4
	addi	a1, a1, 4
	bne	a2, a4, .LBB0_16
# %bb.17:                               #   in Loop: Header=BB0_2 Depth=1
	ld	s2, 64(sp)                      # 8-byte Folded Reload
	ld	s11, 32(sp)                     # 8-byte Folded Reload
	ld	t2, 40(sp)                      # 8-byte Folded Reload
	ld	a1, 48(sp)                      # 8-byte Folded Reload
	j	.LBB0_19
.LBB0_18:                               #   in Loop: Header=BB0_19 Depth=2
	li	a3, 1024
	ld	a1, 112(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 1
	lui	a0, 1
	ld	t2, 120(sp)                     # 8-byte Folded Reload
	add	t2, t2, a0
	ld	s11, 128(sp)                    # 8-byte Folded Reload
	add	s11, s11, a0
	ld	s2, 136(sp)                     # 8-byte Folded Reload
	add	s2, s2, a0
	ld	a7, 152(sp)                     # 8-byte Folded Reload
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	li	s9, 1025
	beq	a1, a0, .LBB0_1
.LBB0_19:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_27 Depth 3
                                        #         Child Loop BB0_28 Depth 4
                                        #       Child Loop BB0_22 Depth 3
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_25 Depth 4
	#APP
	vsetvli	t1, a3, e32, m8, ta, ma
	#NO_APP
	sd	a1, 112(sp)                     # 8-byte Folded Spill
	slli	t3, a1, 2
	slli	s6, t1, 2
	add	s7, a7, t3
	ld	a3, 144(sp)                     # 8-byte Folded Reload
	add	a3, a3, t3
	ld	a0, 104(sp)                     # 8-byte Folded Reload
	add	t3, t3, a0
	sd	s2, 136(sp)                     # 8-byte Folded Spill
	sd	s11, 128(sp)                    # 8-byte Folded Spill
	sd	t2, 120(sp)                     # 8-byte Folded Spill
	bgeu	s6, s9, .LBB0_26
# %bb.20:                               #   in Loop: Header=BB0_19 Depth=2
	li	s1, 0
	slli	s5, t1, 4
	slli	s4, t1, 3
	add	t6, s2, s6
	add	s8, s11, s6
	add	s9, t2, s6
	sub	a6, s5, s6
	add	a2, s2, s4
	add	a5, s11, s4
	add	s4, s4, t2
	add	t4, s2, s5
	add	s0, s11, s5
	add	t5, s2, a6
	add	a7, s11, a6
	add	a6, a6, t2
	add	a1, t2, s5
	sd	t1, 176(sp)                     # 8-byte Folded Spill
	j	.LBB0_22
.LBB0_21:                               #   in Loop: Header=BB0_22 Depth=3
	ld	s1, 208(sp)                     # 8-byte Folded Reload
	addi	s1, s1, 1
	lui	a0, 32
	add	t5, t5, a0
	add	a2, a2, a0
	add	t6, t6, a0
	add	s2, s2, a0
	add	a7, a7, a0
	add	a5, a5, a0
	add	s8, s8, a0
	add	s11, s11, a0
	add	a6, a6, a0
	add	s4, s4, a0
	add	s9, s9, a0
	add	t2, t2, a0
	ld	t4, 200(sp)                     # 8-byte Folded Reload
	add	t4, t4, a0
	ld	s0, 192(sp)                     # 8-byte Folded Reload
	add	s0, s0, a0
	ld	a1, 184(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	li	a0, 32
	beq	s1, a0, .LBB0_18
.LBB0_22:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_25 Depth 4
	sd	s1, 208(sp)                     # 8-byte Folded Spill
	li	ra, 0
	li	s1, 0
	sd	a1, 184(sp)                     # 8-byte Folded Spill
	sd	s0, 192(sp)                     # 8-byte Folded Spill
	mv	a4, s0
	sd	t4, 200(sp)                     # 8-byte Folded Spill
	mv	a0, t4
	li	s10, 1025
.LBB0_23:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_22 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	t4, a0
	mv	s3, a4
	mv	t0, a1
	add	a0, t2, ra
	add	a1, s11, ra
	add	a4, s9, ra
	add	s0, s8, ra
	#APP
	vle32.v	v0, (a0)
	vle32.v	v8, (a1)

	#NO_APP
	add	a0, s2, ra
	#APP
	vle32.v	v16, (a4)
	vle32.v	v24, (s0)

	#NO_APP
	flw	fa2, 0(s7)
	flw	fa1, 0(a3)
	flw	fa0, 0(t3)
	add	a1, s4, ra
	add	a4, a5, ra
	add	s0, t6, ra
	#APP
	vfmul.vf	v8, v8, fa1
	vfadd.vf	v8, v8, fa2
	vfmul.vf	v8, v8, fa3
	vfsub.vv	v0, v0, v8
	vfmul.vf	v0, v0, fa0
	vse32.v	v0, (a0)

	#NO_APP
	add	a0, a6, ra
	#APP
	vle32.v	v0, (a1)
	vle32.v	v8, (a4)

	#NO_APP
	add	a1, a7, ra
	add	a4, a2, ra
	#APP
	vfmul.vf	v24, v24, fa1
	vfadd.vf	v24, v24, fa2
	vfmul.vf	v24, v24, fa3
	vfsub.vv	v16, v16, v24
	vfmul.vf	v16, v16, fa0
	vse32.v	v16, (s0)

	#NO_APP
	add	s0, t5, ra
	add	s1, s1, s6
	#APP
	vle32.v	v16, (a0)
	vle32.v	v24, (a1)

	#NO_APP
	add	t1, s6, s1
	#APP
	vfmul.vf	v8, v8, fa1
	vfadd.vf	v8, v8, fa2
	vfmul.vf	v8, v8, fa3
	vfsub.vv	v0, v0, v8
	vfmul.vf	v0, v0, fa0
	vse32.v	v0, (a4)

	#NO_APP
	#APP
	vfmul.vf	v24, v24, fa1
	vfadd.vf	v24, v24, fa2
	vfmul.vf	v24, v24, fa3
	vfsub.vv	v16, v16, v24
	vfmul.vf	v16, v16, fa0
	vse32.v	v16, (s0)

	#NO_APP
	add	ra, ra, s5
	add	a0, t4, s5
	add	a4, s3, s5
	add	a1, t0, s5
	bltu	t1, s10, .LBB0_23
# %bb.24:                               #   in Loop: Header=BB0_22 Depth=3
	li	a0, 1024
	li	a1, 1023
	ld	t1, 176(sp)                     # 8-byte Folded Reload
	bltu	a1, s1, .LBB0_21
.LBB0_25:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_22 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (t0)
	vle32.v	v8, (s3)

	#NO_APP
	#APP
	vfmul.vf	v8, v8, fa1
	vfadd.vf	v8, v8, fa2
	vfmul.vf	v8, v8, fa3
	vfsub.vv	v0, v0, v8
	vfmul.vf	v0, v0, fa0
	vse32.v	v0, (t4)

	#NO_APP
	add	s1, s1, t1
	add	t4, t4, s6
	add	s3, s3, s6
	add	t0, t0, s6
	bltu	s1, a0, .LBB0_25
	j	.LBB0_21
.LBB0_26:                               #   in Loop: Header=BB0_19 Depth=2
	li	a6, 0
	li	a0, 1024
.LBB0_27:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_28 Depth 4
	li	a5, 0
	mv	s1, s2
	mv	a2, s11
	mv	s0, t2
.LBB0_28:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_27 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s0)
	vle32.v	v8, (a2)

	#NO_APP
	flw	fa2, 0(s7)
	flw	fa1, 0(a3)
	flw	fa0, 0(t3)
	#APP
	vfmul.vf	v8, v8, fa1
	vfadd.vf	v8, v8, fa2
	vfmul.vf	v8, v8, fa3
	vfsub.vv	v0, v0, v8
	vfmul.vf	v0, v0, fa0
	vse32.v	v0, (s1)

	#NO_APP
	add	a5, a5, t1
	add	s0, s0, s6
	add	a2, a2, s6
	add	s1, s1, s6
	bltu	a5, a0, .LBB0_28
# %bb.29:                               #   in Loop: Header=BB0_27 Depth=3
	addi	a6, a6, 1
	lui	a1, 32
	add	t2, t2, a1
	add	s11, s11, a1
	add	s2, s2, a1
	li	a1, 32
	bne	a6, a1, .LBB0_27
	j	.LBB0_18
.LBB0_30:
	ld	ra, 328(sp)                     # 8-byte Folded Reload
	ld	s0, 320(sp)                     # 8-byte Folded Reload
	ld	s1, 312(sp)                     # 8-byte Folded Reload
	ld	s2, 304(sp)                     # 8-byte Folded Reload
	ld	s3, 296(sp)                     # 8-byte Folded Reload
	ld	s4, 288(sp)                     # 8-byte Folded Reload
	ld	s5, 280(sp)                     # 8-byte Folded Reload
	ld	s6, 272(sp)                     # 8-byte Folded Reload
	ld	s7, 264(sp)                     # 8-byte Folded Reload
	ld	s8, 256(sp)                     # 8-byte Folded Reload
	ld	s9, 248(sp)                     # 8-byte Folded Reload
	ld	s10, 240(sp)                    # 8-byte Folded Reload
	ld	s11, 232(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 336
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
