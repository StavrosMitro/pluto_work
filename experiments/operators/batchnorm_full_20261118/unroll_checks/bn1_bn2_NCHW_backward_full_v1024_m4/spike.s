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
	addi	sp, sp, -320
	sd	ra, 312(sp)                     # 8-byte Folded Spill
	sd	s0, 304(sp)                     # 8-byte Folded Spill
	sd	s1, 296(sp)                     # 8-byte Folded Spill
	sd	s2, 288(sp)                     # 8-byte Folded Spill
	sd	s3, 280(sp)                     # 8-byte Folded Spill
	sd	s4, 272(sp)                     # 8-byte Folded Spill
	sd	s5, 264(sp)                     # 8-byte Folded Spill
	sd	s6, 256(sp)                     # 8-byte Folded Spill
	sd	s7, 248(sp)                     # 8-byte Folded Spill
	sd	s8, 240(sp)                     # 8-byte Folded Spill
	sd	s9, 232(sp)                     # 8-byte Folded Spill
	sd	s10, 224(sp)                    # 8-byte Folded Spill
	sd	s11, 216(sp)                    # 8-byte Folded Spill
	sd	a7, 152(sp)                     # 8-byte Folded Spill
	sd	a6, 96(sp)                      # 8-byte Folded Spill
	sd	a5, 88(sp)                      # 8-byte Folded Spill
	sd	a3, 72(sp)                      # 8-byte Folded Spill
	sd	a2, 80(sp)                      # 8-byte Folded Spill
	mv	t3, a1
	mv	t4, a0
	li	a0, 0
	li	s11, 0
	li	a6, 0
	li	a1, 2
	sd	a1, 160(sp)                     # 8-byte Folded Spill
	ld	a1, 336(sp)
	ld	a3, 328(sp)
	sd	a3, 64(sp)                      # 8-byte Folded Spill
	ld	a3, 320(sp)
	sd	a3, 144(sp)                     # 8-byte Folded Spill
	li	t6, 1024
	fmv.w.x	fa5, zero
	lui	a3, 260096
	fmv.w.x	fa4, a3
	lui	a3, 229376
	fmv.w.x	fa3, a3
	sd	a1, 104(sp)                     # 8-byte Folded Spill
	sd	a1, 56(sp)                      # 8-byte Folded Spill
	mv	a5, a4
	mv	a3, t3
	mv	s1, t4
	sd	a4, 208(sp)                     # 8-byte Folded Spill
	sd	t3, 200(sp)                     # 8-byte Folded Spill
	sd	t4, 168(sp)                     # 8-byte Folded Spill
	j	.LBB0_2
.LBB0_1:                                #   in Loop: Header=BB0_2 Depth=1
	ld	a2, 8(sp)                       # 8-byte Folded Reload
	addiw	a6, a2, 2
	ld	s11, 48(sp)                     # 8-byte Folded Reload
	addi	s11, s11, 2
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 2
	sd	a0, 160(sp)                     # 8-byte Folded Spill
	lui	s0, 2
	ld	s1, 16(sp)                      # 8-byte Folded Reload
	add	s1, s1, s0
	ld	a3, 32(sp)                      # 8-byte Folded Reload
	add	a3, a3, s0
	ld	a5, 40(sp)                      # 8-byte Folded Reload
	add	a5, a5, s0
	ld	a0, 56(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 56(sp)                      # 8-byte Folded Spill
	ld	a1, 72(sp)                      # 8-byte Folded Reload
	addi	a1, a1, 8
	sd	a1, 72(sp)                      # 8-byte Folded Spill
	ld	a0, 24(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 1
	ld	a1, 64(sp)                      # 8-byte Folded Reload
	add	a1, a1, s0
	sd	a1, 64(sp)                      # 8-byte Folded Spill
	ld	t3, 200(sp)                     # 8-byte Folded Reload
	li	a1, 29
	bltu	a1, a2, .LBB0_30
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
	sd	a0, 24(sp)                      # 8-byte Folded Spill
	slli	a2, a0, 3
	ld	a0, 104(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	addi	a2, a2, 8
	sd	a2, 0(sp)                       # 8-byte Folded Spill
	sd	a5, 40(sp)                      # 8-byte Folded Spill
	mv	t0, a5
	sd	a3, 32(sp)                      # 8-byte Folded Spill
	mv	a7, a3
	sd	s1, 16(sp)                      # 8-byte Folded Spill
	sd	s11, 48(sp)                     # 8-byte Folded Spill
	j	.LBB0_4
.LBB0_3:                                #   in Loop: Header=BB0_4 Depth=2
	#APP
	vfmv.f.s	fa2, v28
	vfmv.f.s	fa1, v29
	vfmv.f.s	fa0, v30
	vfmv.f.s	ft0, v31

	#NO_APP
	ld	a1, 88(sp)                      # 8-byte Folded Reload
	ld	a0, 112(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	fsw	fa2, 0(a1)
	ld	a1, 96(sp)                      # 8-byte Folded Reload
	add	a1, a1, a0
	fsw	fa1, 0(a1)
	ld	a1, 152(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	ld	a2, 144(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	addi	s11, s11, 1
	lui	a0, 1
	ld	s1, 120(sp)                     # 8-byte Folded Reload
	add	s1, s1, a0
	ld	a7, 128(sp)                     # 8-byte Folded Reload
	add	a7, a7, a0
	fsw	fa0, 0(a1)
	fsw	ft0, 0(a2)
	ld	t0, 136(sp)                     # 8-byte Folded Reload
	add	t0, t0, a0
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	beq	s11, a0, .LBB0_15
.LBB0_4:                                #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_12 Depth 3
                                        #         Child Loop BB0_13 Depth 4
                                        #       Child Loop BB0_7 Depth 3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	#APP
	vsetvli	s8, t6, e32, m4, ta, ma
	#NO_APP
	#APP
	vfmv.s.f	v28, fa5
	vfmv.s.f	v29, fa5
	vfmv.s.f	v30, fa5
	vfmv.s.f	v31, fa5

	#NO_APP
	slli	s6, s8, 3
	slli	a0, s11, 2
	ld	s5, 80(sp)                      # 8-byte Folded Reload
	sd	a0, 112(sp)                     # 8-byte Folded Spill
	add	s5, s5, a0
	slli	t1, s8, 2
	li	a0, 1025
	sd	t0, 136(sp)                     # 8-byte Folded Spill
	sd	a7, 128(sp)                     # 8-byte Folded Spill
	sd	s1, 120(sp)                     # 8-byte Folded Spill
	bgeu	s6, a0, .LBB0_11
# %bb.5:                                #   in Loop: Header=BB0_4 Depth=2
	li	s4, 0
	slli	s9, s8, 1
	add	t2, t1, s8
	sub	ra, s6, s8
	slli	s2, s8, 5
	add	s3, s9, s8
	sub	a3, s6, s9
	add	s0, t0, s2
	add	a2, a7, s2
	add	s1, s1, s2
	slli	t2, t2, 2
	slli	s3, s3, 2
	slli	t5, a3, 2
	slli	ra, ra, 2
	j	.LBB0_7
.LBB0_6:                                #   in Loop: Header=BB0_7 Depth=3
	addi	s4, s4, 1
	lui	a0, 32
	ld	s0, 192(sp)                     # 8-byte Folded Reload
	add	s0, s0, a0
	ld	a2, 184(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	ld	s1, 176(sp)                     # 8-byte Folded Reload
	add	s1, s1, a0
	li	a0, 32
	beq	s4, a0, .LBB0_3
.LBB0_7:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	li	t0, 0
	li	a5, 0
	sd	s1, 176(sp)                     # 8-byte Folded Spill
	sd	a2, 184(sp)                     # 8-byte Folded Spill
	sd	s0, 192(sp)                     # 8-byte Folded Spill
	ld	a0, 168(sp)                     # 8-byte Folded Reload
	li	s7, 1025
.LBB0_8:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	s10, s0
	mv	a7, a2
	mv	a6, s1
	add	t0, t0, s6
	slli	a2, s4, 17
	slli	s0, s11, 12
	slli	t4, a5, 2
	add	a5, a0, a2
	add	s1, s0, t4
	add	a1, t3, a2
	add	t3, s0, t4
	add	a5, a5, s1
	add	t3, t3, a1
	#APP
	vle32.v	v0, (a5)
	vle32.v	v4, (t3)

	#NO_APP
	add	a1, a5, t1
	add	s1, t3, t1
	#APP
	vle32.v	v8, (a1)
	vle32.v	v12, (s1)

	#NO_APP
	slli	a1, s9, 2
	slli	s1, t1, 2
	add	a2, a2, a4
	add	t4, t4, s0
	flw	fa2, 0(s5)
	add	a2, a2, t4
	add	s0, a5, a1
	add	a4, t3, a1
	#APP
	vfmul.vv	v16, v4, v0
	vfredosum.vs	v28, v16, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (a2)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v16, v0, v4
	vfredosum.vs	v31, v16, v31

	#NO_APP
	#APP
	vle32.v	v0, (s0)
	vle32.v	v4, (a4)

	#NO_APP
	add	a4, a2, t1
	add	s0, a5, s3
	#APP
	vfmul.vv	v16, v12, v8
	vfredosum.vs	v28, v16, v28
	vfredosum.vs	v29, v8, v29
	vfmul.vf	v8, v8, fa2
	vse32.v	v8, (a4)
	vfredosum.vs	v30, v8, v30
	vfmul.vv	v16, v8, v12
	vfredosum.vs	v31, v16, v31

	#NO_APP
	add	a4, t3, s3
	add	a1, a1, a2
	#APP
	vle32.v	v8, (s0)
	vle32.v	v12, (a4)

	#NO_APP
	add	a4, a5, s1
	add	s0, t3, s1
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
	add	a1, a2, s3
	#APP
	vle32.v	v0, (a4)
	vle32.v	v4, (s0)

	#NO_APP
	add	a4, a5, t2
	add	s0, t3, t2
	add	s1, s1, a2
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
	add	a1, a5, t5
	#APP
	vle32.v	v8, (a4)
	vle32.v	v12, (s0)

	#NO_APP
	add	a4, t3, t5
	add	s0, a2, t2
	add	a5, a5, ra
	add	t3, t3, ra
	#APP
	vfmul.vv	v16, v4, v0
	vfredosum.vs	v28, v16, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (s1)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v16, v0, v4
	vfredosum.vs	v31, v16, v31

	#NO_APP
	add	a3, a2, t5
	add	a2, a2, ra
	#APP
	vle32.v	v0, (a1)
	vle32.v	v4, (a4)

	#NO_APP
	ld	a4, 208(sp)                     # 8-byte Folded Reload
	#APP
	vfmul.vv	v16, v12, v8
	vfredosum.vs	v28, v16, v28
	vfredosum.vs	v29, v8, v29
	vfmul.vf	v8, v8, fa2
	vse32.v	v8, (s0)
	vfredosum.vs	v30, v8, v30
	vfmul.vv	v16, v8, v12
	vfredosum.vs	v31, v16, v31

	#NO_APP
	#APP
	vle32.v	v8, (a5)
	vle32.v	v12, (t3)

	#NO_APP
	ld	t3, 200(sp)                     # 8-byte Folded Reload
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
	#APP
	vfmul.vv	v16, v12, v8
	vfredosum.vs	v28, v16, v28
	vfredosum.vs	v29, v8, v29
	vfmul.vf	v8, v8, fa2
	vse32.v	v8, (a2)
	vfredosum.vs	v30, v8, v30
	vfmul.vv	v16, v8, v12
	vfredosum.vs	v31, v16, v31

	#NO_APP
	add	a1, s6, t0
	add	s0, s10, s2
	add	a2, a7, s2
	add	s1, a6, s2
	mv	a5, t0
	bltu	a1, s7, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_7 Depth=3
	li	a0, 1023
	bltu	a0, t0, .LBB0_6
.LBB0_10:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a6)
	vle32.v	v4, (a7)

	#NO_APP
	#APP
	vfmul.vv	v8, v4, v0
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (s10)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v8, v0, v4
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	t0, t0, s8
	add	s10, s10, t1
	add	a7, a7, t1
	add	a6, a6, t1
	bltu	t0, t6, .LBB0_10
	j	.LBB0_6
.LBB0_11:                               #   in Loop: Header=BB0_4 Depth=2
	li	a6, 0
	mv	a2, s1
.LBB0_12:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_13 Depth 4
	li	s0, 0
	mv	a3, t0
	mv	a5, a7
	mv	s1, a2
.LBB0_13:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_12 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s1)
	vle32.v	v4, (a5)

	#NO_APP
	flw	fa2, 0(s5)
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
	add	s0, s0, s8
	add	s1, s1, t1
	add	a5, a5, t1
	add	a3, a3, t1
	bltu	s0, t6, .LBB0_13
# %bb.14:                               #   in Loop: Header=BB0_12 Depth=3
	addi	a6, a6, 1
	lui	a0, 32
	add	a2, a2, a0
	add	a7, a7, a0
	add	t0, t0, a0
	li	a0, 32
	bne	a6, a0, .LBB0_12
	j	.LBB0_3
.LBB0_15:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a2, 72(sp)                      # 8-byte Folded Reload
	ld	a3, 56(sp)                      # 8-byte Folded Reload
	ld	a0, 0(sp)                       # 8-byte Folded Reload
.LBB0_16:                               #   Parent Loop BB0_2 Depth=1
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
	fsw	fa2, 0(a3)
	addi	a3, a3, 4
	addi	a2, a2, 4
	bne	a3, a0, .LBB0_16
# %bb.17:                               #   in Loop: Header=BB0_2 Depth=1
	ld	s3, 64(sp)                      # 8-byte Folded Reload
	ld	t2, 32(sp)                      # 8-byte Folded Reload
	ld	s8, 40(sp)                      # 8-byte Folded Reload
	ld	a1, 48(sp)                      # 8-byte Folded Reload
	j	.LBB0_19
.LBB0_18:                               #   in Loop: Header=BB0_19 Depth=2
	ld	a1, 128(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 1
	lui	a0, 1
	ld	s8, 136(sp)                     # 8-byte Folded Reload
	add	s8, s8, a0
	ld	t2, 176(sp)                     # 8-byte Folded Reload
	add	t2, t2, a0
	ld	s3, 184(sp)                     # 8-byte Folded Reload
	add	s3, s3, a0
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	beq	a1, a0, .LBB0_1
.LBB0_19:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_27 Depth 3
                                        #         Child Loop BB0_28 Depth 4
                                        #       Child Loop BB0_22 Depth 3
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_25 Depth 4
	#APP
	vsetvli	s5, t6, e32, m4, ta, ma
	#NO_APP
	sd	a1, 128(sp)                     # 8-byte Folded Spill
	slli	s1, a1, 2
	slli	s10, s5, 3
	ld	t1, 152(sp)                     # 8-byte Folded Reload
	add	t1, t1, s1
	ld	s6, 144(sp)                     # 8-byte Folded Reload
	add	s6, s6, s1
	ld	a0, 104(sp)                     # 8-byte Folded Reload
	add	s1, s1, a0
	slli	s11, s5, 2
	li	a0, 1025
	sd	s3, 184(sp)                     # 8-byte Folded Spill
	sd	t2, 176(sp)                     # 8-byte Folded Spill
	sd	s8, 136(sp)                     # 8-byte Folded Spill
	bgeu	s10, a0, .LBB0_26
# %bb.20:                               #   in Loop: Header=BB0_19 Depth=2
	li	s7, 0
	slli	t0, s5, 5
	add	a2, s3, t0
	add	t3, t2, t0
	add	a6, s8, t0
	j	.LBB0_22
.LBB0_21:                               #   in Loop: Header=BB0_22 Depth=3
	addi	s7, s7, 1
	lui	a1, 32
	add	s3, s3, a1
	add	t2, t2, a1
	add	s8, s8, a1
	ld	a2, 192(sp)                     # 8-byte Folded Reload
	add	a2, a2, a1
	add	t3, t3, a1
	add	a6, a6, a1
	ld	a4, 208(sp)                     # 8-byte Folded Reload
	li	a1, 32
	beq	s7, a1, .LBB0_18
.LBB0_22:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_25 Depth 4
	li	a5, 0
	mv	s0, a6
	mv	a3, t3
	sd	a2, 192(sp)                     # 8-byte Folded Spill
	mv	a7, s8
	mv	s9, t2
	mv	ra, s3
.LBB0_23:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_22 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	t4, a2
	mv	s2, a3
	mv	t5, s0
	#APP
	vle32.v	v0, (a7)
	vle32.v	v4, (s9)

	#NO_APP
	add	a1, a7, s11
	add	a2, s9, s11
	add	s4, ra, s11
	#APP
	vle32.v	v8, (a1)
	vle32.v	v12, (a2)

	#NO_APP
	add	a1, a1, s11
	add	a2, a2, s11
	#APP
	vle32.v	v16, (a1)
	vle32.v	v20, (a2)

	#NO_APP
	add	a1, a1, s11
	add	a2, a2, s11
	#APP
	vle32.v	v24, (a1)
	vle32.v	v28, (a2)

	#NO_APP
	flw	fa2, 0(t1)
	flw	fa1, 0(s6)
	flw	fa0, 0(s1)
	add	a5, a5, s10
	add	s9, s9, t0
	add	a3, s4, s11
	#APP
	vfmul.vf	v4, v4, fa1
	vfadd.vf	v4, v4, fa2
	vfmul.vf	v4, v4, fa3
	vfsub.vv	v0, v0, v4
	vfmul.vf	v0, v0, fa0
	vse32.v	v0, (ra)

	#NO_APP
	#APP
	vfmul.vf	v12, v12, fa1
	vfadd.vf	v12, v12, fa2
	vfmul.vf	v12, v12, fa3
	vfsub.vv	v8, v8, v12
	vfmul.vf	v8, v8, fa0
	vse32.v	v8, (s4)

	#NO_APP
	add	a4, s10, a5
	add	a1, a1, s11
	add	a2, a2, s11
	#APP
	vle32.v	v0, (a1)
	vle32.v	v4, (a2)

	#NO_APP
	add	a1, a1, s11
	add	a2, a2, s11
	#APP
	vle32.v	v8, (a1)
	vle32.v	v12, (a2)

	#NO_APP
	#APP
	vfmul.vf	v20, v20, fa1
	vfadd.vf	v20, v20, fa2
	vfmul.vf	v20, v20, fa3
	vfsub.vv	v16, v16, v20
	vfmul.vf	v16, v16, fa0
	vse32.v	v16, (a3)

	#NO_APP
	add	a3, a3, s11
	#APP
	vfmul.vf	v28, v28, fa1
	vfadd.vf	v28, v28, fa2
	vfmul.vf	v28, v28, fa3
	vfsub.vv	v24, v24, v28
	vfmul.vf	v24, v24, fa0
	vse32.v	v24, (a3)

	#NO_APP
	add	a3, a3, s11
	add	a1, a1, s11
	add	a2, a2, s11
	#APP
	vle32.v	v16, (a1)
	vle32.v	v20, (a2)

	#NO_APP
	add	a1, a1, s11
	add	a2, a2, s11
	#APP
	vle32.v	v24, (a1)
	vle32.v	v28, (a2)

	#NO_APP
	add	a1, a3, s11
	add	a2, a1, s11
	#APP
	vfmul.vf	v4, v4, fa1
	vfadd.vf	v4, v4, fa2
	vfmul.vf	v4, v4, fa3
	vfsub.vv	v0, v0, v4
	vfmul.vf	v0, v0, fa0
	vse32.v	v0, (a3)

	#NO_APP
	add	a3, a2, s11
	add	ra, ra, t0
	#APP
	vfmul.vf	v12, v12, fa1
	vfadd.vf	v12, v12, fa2
	vfmul.vf	v12, v12, fa3
	vfsub.vv	v8, v8, v12
	vfmul.vf	v8, v8, fa0
	vse32.v	v8, (a1)

	#NO_APP
	#APP
	vfmul.vf	v20, v20, fa1
	vfadd.vf	v20, v20, fa2
	vfmul.vf	v20, v20, fa3
	vfsub.vv	v16, v16, v20
	vfmul.vf	v16, v16, fa0
	vse32.v	v16, (a2)

	#NO_APP
	#APP
	vfmul.vf	v28, v28, fa1
	vfadd.vf	v28, v28, fa2
	vfmul.vf	v28, v28, fa3
	vfsub.vv	v24, v24, v28
	vfmul.vf	v24, v24, fa0
	vse32.v	v24, (a3)

	#NO_APP
	add	a7, a7, t0
	add	a2, t4, t0
	add	a3, s2, t0
	add	s0, s0, t0
	bltu	a4, a0, .LBB0_23
# %bb.24:                               #   in Loop: Header=BB0_22 Depth=3
	li	a1, 1023
	bltu	a1, a5, .LBB0_21
.LBB0_25:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_22 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (t5)
	vle32.v	v4, (s2)

	#NO_APP
	#APP
	vfmul.vf	v4, v4, fa1
	vfadd.vf	v4, v4, fa2
	vfmul.vf	v4, v4, fa3
	vfsub.vv	v0, v0, v4
	vfmul.vf	v0, v0, fa0
	vse32.v	v0, (t4)

	#NO_APP
	add	a5, a5, s5
	add	t4, t4, s11
	add	s2, s2, s11
	add	t5, t5, s11
	bltu	a5, t6, .LBB0_25
	j	.LBB0_21
.LBB0_26:                               #   in Loop: Header=BB0_19 Depth=2
	li	a6, 0
	mv	t0, t2
.LBB0_27:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_28 Depth 4
	li	a2, 0
	mv	a5, s3
	mv	a3, t0
	mv	s0, s8
.LBB0_28:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_27 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s0)
	vle32.v	v4, (a3)

	#NO_APP
	flw	fa2, 0(t1)
	flw	fa1, 0(s6)
	flw	fa0, 0(s1)
	#APP
	vfmul.vf	v4, v4, fa1
	vfadd.vf	v4, v4, fa2
	vfmul.vf	v4, v4, fa3
	vfsub.vv	v0, v0, v4
	vfmul.vf	v0, v0, fa0
	vse32.v	v0, (a5)

	#NO_APP
	add	a2, a2, s5
	add	s0, s0, s11
	add	a3, a3, s11
	add	a5, a5, s11
	bltu	a2, t6, .LBB0_28
# %bb.29:                               #   in Loop: Header=BB0_27 Depth=3
	addi	a6, a6, 1
	lui	a0, 32
	add	s8, s8, a0
	add	t0, t0, a0
	add	s3, s3, a0
	li	a0, 32
	bne	a6, a0, .LBB0_27
	j	.LBB0_18
.LBB0_30:
	ld	ra, 312(sp)                     # 8-byte Folded Reload
	ld	s0, 304(sp)                     # 8-byte Folded Reload
	ld	s1, 296(sp)                     # 8-byte Folded Reload
	ld	s2, 288(sp)                     # 8-byte Folded Reload
	ld	s3, 280(sp)                     # 8-byte Folded Reload
	ld	s4, 272(sp)                     # 8-byte Folded Reload
	ld	s5, 264(sp)                     # 8-byte Folded Reload
	ld	s6, 256(sp)                     # 8-byte Folded Reload
	ld	s7, 248(sp)                     # 8-byte Folded Reload
	ld	s8, 240(sp)                     # 8-byte Folded Reload
	ld	s9, 232(sp)                     # 8-byte Folded Reload
	ld	s10, 224(sp)                    # 8-byte Folded Reload
	ld	s11, 216(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 320
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
