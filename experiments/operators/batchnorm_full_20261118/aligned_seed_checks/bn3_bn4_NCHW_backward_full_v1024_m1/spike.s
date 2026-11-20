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
	sd	a7, 160(sp)                     # 8-byte Folded Spill
	sd	a6, 104(sp)                     # 8-byte Folded Spill
	sd	a5, 96(sp)                      # 8-byte Folded Spill
	sd	a4, 208(sp)                     # 8-byte Folded Spill
	sd	a3, 80(sp)                      # 8-byte Folded Spill
	sd	a2, 88(sp)                      # 8-byte Folded Spill
	sd	a1, 200(sp)                     # 8-byte Folded Spill
	mv	t5, a0
	li	a0, 0
	li	s5, 0
	li	s0, 0
	li	a3, 8
	sd	a3, 168(sp)                     # 8-byte Folded Spill
	ld	a5, 336(sp)
	ld	a3, 328(sp)
	sd	a3, 72(sp)                      # 8-byte Folded Spill
	ld	a3, 320(sp)
	sd	a3, 152(sp)                     # 8-byte Folded Spill
	li	t6, 256
	fmv.w.x	fa5, zero
	li	ra, 257
	lui	t2, 16
	lui	a3, 260096
	fmv.w.x	fa4, a3
	lui	a3, 233472
	fmv.w.x	fa3, a3
	sd	a5, 112(sp)                     # 8-byte Folded Spill
	sd	a5, 64(sp)                      # 8-byte Folded Spill
	mv	a5, a1
	mv	a3, t5
	mv	t4, t5
	j	.LBB0_2
.LBB0_1:                                #   in Loop: Header=BB0_2 Depth=1
	ld	a2, 16(sp)                      # 8-byte Folded Reload
	addiw	s0, a2, 8
	ld	s5, 56(sp)                      # 8-byte Folded Reload
	addi	s5, s5, 8
	ld	a0, 168(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 168(sp)                     # 8-byte Folded Spill
	lui	s1, 2
	ld	a3, 24(sp)                      # 8-byte Folded Reload
	add	a3, a3, s1
	ld	a5, 40(sp)                      # 8-byte Folded Reload
	add	a5, a5, s1
	ld	a4, 48(sp)                      # 8-byte Folded Reload
	add	a4, a4, s1
	ld	a0, 64(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 64(sp)                      # 8-byte Folded Spill
	ld	a0, 80(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 80(sp)                      # 8-byte Folded Spill
	ld	a0, 32(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 1
	ld	a1, 72(sp)                      # 8-byte Folded Reload
	add	a1, a1, s1
	sd	a1, 72(sp)                      # 8-byte Folded Spill
	li	a1, 55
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
	sd	s0, 16(sp)                      # 8-byte Folded Spill
	sd	a0, 32(sp)                      # 8-byte Folded Spill
	slli	a2, a0, 5
	ld	a0, 112(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	addi	a0, a2, 32
	sd	a0, 8(sp)                       # 8-byte Folded Spill
	sd	a4, 48(sp)                      # 8-byte Folded Spill
	mv	t0, a4
	sd	a5, 40(sp)                      # 8-byte Folded Spill
	sd	a3, 24(sp)                      # 8-byte Folded Spill
	mv	a2, a3
	sd	s5, 56(sp)                      # 8-byte Folded Spill
	j	.LBB0_4
.LBB0_3:                                #   in Loop: Header=BB0_4 Depth=2
	#APP
	vfmv.f.s	fa2, v28
	vfmv.f.s	fa1, v29
	vfmv.f.s	fa0, v30
	vfmv.f.s	ft0, v31

	#NO_APP
	ld	a0, 96(sp)                      # 8-byte Folded Reload
	ld	a2, 120(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	fsw	fa2, 0(a0)
	ld	a0, 104(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	fsw	fa1, 0(a0)
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	ld	a1, 152(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	addi	s5, s5, 1
	ld	a2, 128(sp)                     # 8-byte Folded Reload
	addi	a2, a2, 1024
	ld	a5, 136(sp)                     # 8-byte Folded Reload
	addi	a5, a5, 1024
	fsw	fa0, 0(a0)
	fsw	ft0, 0(a1)
	ld	t0, 144(sp)                     # 8-byte Folded Reload
	addi	t0, t0, 1024
	ld	a0, 168(sp)                     # 8-byte Folded Reload
	beq	s5, a0, .LBB0_15
.LBB0_4:                                #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_12 Depth 3
                                        #         Child Loop BB0_13 Depth 4
                                        #       Child Loop BB0_7 Depth 3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	#APP
	vsetvli	s7, t6, e32, m1, ta, ma
	#NO_APP
	#APP
	vfmv.s.f	v28, fa5
	vfmv.s.f	v29, fa5
	vfmv.s.f	v30, fa5
	vfmv.s.f	v31, fa5

	#NO_APP
	slli	s4, s7, 3
	slli	a0, s5, 2
	ld	s10, 88(sp)                     # 8-byte Folded Reload
	sd	a0, 120(sp)                     # 8-byte Folded Spill
	add	s10, s10, a0
	slli	t1, s7, 2
	sd	t0, 144(sp)                     # 8-byte Folded Spill
	sd	a5, 136(sp)                     # 8-byte Folded Spill
	sd	a2, 128(sp)                     # 8-byte Folded Spill
	bgeu	s4, ra, .LBB0_11
# %bb.5:                                #   in Loop: Header=BB0_4 Depth=2
	li	s9, 0
	slli	a6, s7, 1
	add	t3, t1, s7
	sub	s11, s4, s7
	slli	s2, s7, 5
	add	s3, a6, s7
	sub	a7, s4, a6
	add	s0, t0, s2
	add	a1, a5, s2
	add	s1, a2, s2
	slli	t3, t3, 2
	slli	s3, s3, 2
	slli	a7, a7, 2
	slli	s11, s11, 2
	j	.LBB0_7
.LBB0_6:                                #   in Loop: Header=BB0_7 Depth=3
	addi	s9, s9, 1
	lui	t2, 16
	ld	s0, 192(sp)                     # 8-byte Folded Reload
	add	s0, s0, t2
	ld	a1, 184(sp)                     # 8-byte Folded Reload
	add	a1, a1, t2
	ld	s1, 176(sp)                     # 8-byte Folded Reload
	add	s1, s1, t2
	li	a0, 32
	beq	s9, a0, .LBB0_3
.LBB0_7:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	li	a5, 0
	li	a3, 0
	sd	s1, 176(sp)                     # 8-byte Folded Spill
	sd	a1, 184(sp)                     # 8-byte Folded Spill
	mv	a2, a1
	sd	s0, 192(sp)                     # 8-byte Folded Spill
.LBB0_8:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	s6, s0
	mv	t2, a2
	mv	t0, s1
	add	a5, a5, s4
	slli	a2, s9, 16
	slli	s0, s5, 10
	slli	s8, a3, 2
	slli	s1, a6, 2
	slli	ra, t1, 2
	add	a0, t5, a2
	add	a3, s0, s8
	add	t5, s0, s8
	add	s0, s0, s8
	ld	a4, 200(sp)                     # 8-byte Folded Reload
	add	a4, a4, a2
	ld	a1, 208(sp)                     # 8-byte Folded Reload
	add	a2, a2, a1
	add	a0, a0, a3
	add	a4, a4, t5
	mv	t5, t4
	add	a2, a2, s0
	#APP
	vle32.v	v0, (a0)
	vle32.v	v1, (a4)

	#NO_APP
	add	a3, a0, t1
	add	s0, a4, t1
	add	a1, a0, s1
	#APP
	vle32.v	v2, (a3)
	vle32.v	v3, (s0)

	#NO_APP
	add	a3, a4, s1
	add	s0, a0, s3
	#APP
	vle32.v	v4, (a1)
	vle32.v	v5, (a3)

	#NO_APP
	add	a1, a4, s3
	#APP
	vle32.v	v6, (s0)
	vle32.v	v7, (a1)

	#NO_APP
	flw	fa2, 0(s10)
	add	a1, a2, t1
	add	a3, a0, ra
	add	s0, a4, ra
	#APP
	vfmul.vv	v8, v1, v0
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (a2)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v8, v0, v1
	vfredosum.vs	v31, v8, v31

	#NO_APP
	#APP
	vfmul.vv	v8, v3, v2
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v2, v29
	vfmul.vf	v2, v2, fa2
	vse32.v	v2, (a1)
	vfredosum.vs	v30, v2, v30
	vfmul.vv	v8, v2, v3
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	a1, a0, t3
	#APP
	vle32.v	v0, (a3)
	vle32.v	v1, (s0)

	#NO_APP
	add	a3, a4, t3
	add	s1, s1, a2
	add	s0, a2, s3
	#APP
	vle32.v	v2, (a1)
	vle32.v	v3, (a3)

	#NO_APP
	add	a1, a0, a7
	add	a3, a4, a7
	add	a0, a0, s11
	add	a4, a4, s11
	add	ra, ra, a2
	#APP
	vfmul.vv	v8, v5, v4
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v4, v29
	vfmul.vf	v4, v4, fa2
	vse32.v	v4, (s1)
	vfredosum.vs	v30, v4, v30
	vfmul.vv	v8, v4, v5
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	s1, a2, t3
	#APP
	vfmul.vv	v8, v7, v6
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v6, v29
	vfmul.vf	v6, v6, fa2
	vse32.v	v6, (s0)
	vfredosum.vs	v30, v6, v30
	vfmul.vv	v8, v6, v7
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	s0, a2, a7
	add	a2, a2, s11
	#APP
	vle32.v	v4, (a1)
	vle32.v	v5, (a3)

	#NO_APP
	#APP
	vle32.v	v6, (a0)
	vle32.v	v7, (a4)

	#NO_APP
	#APP
	vfmul.vv	v8, v1, v0
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (ra)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v8, v0, v1
	vfredosum.vs	v31, v8, v31

	#NO_APP
	li	ra, 257
	#APP
	vfmul.vv	v8, v3, v2
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v2, v29
	vfmul.vf	v2, v2, fa2
	vse32.v	v2, (s1)
	vfredosum.vs	v30, v2, v30
	vfmul.vv	v8, v2, v3
	vfredosum.vs	v31, v8, v31

	#NO_APP
	#APP
	vfmul.vv	v8, v5, v4
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v4, v29
	vfmul.vf	v4, v4, fa2
	vse32.v	v4, (s0)
	vfredosum.vs	v30, v4, v30
	vfmul.vv	v8, v4, v5
	vfredosum.vs	v31, v8, v31

	#NO_APP
	#APP
	vfmul.vv	v8, v7, v6
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v6, v29
	vfmul.vf	v6, v6, fa2
	vse32.v	v6, (a2)
	vfredosum.vs	v30, v6, v30
	vfmul.vv	v8, v6, v7
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	a0, s4, a5
	add	s0, s6, s2
	add	a2, t2, s2
	add	s1, t0, s2
	mv	a3, a5
	bltu	a0, ra, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_7 Depth=3
	li	a0, 255
	bltu	a0, a5, .LBB0_6
.LBB0_10:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (t0)
	vle32.v	v1, (t2)

	#NO_APP
	#APP
	vfmul.vv	v2, v1, v0
	vfredosum.vs	v28, v2, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (s6)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v2, v0, v1
	vfredosum.vs	v31, v2, v31

	#NO_APP
	add	a5, a5, s7
	add	s6, s6, t1
	add	t2, t2, t1
	add	t0, t0, t1
	bltu	a5, t6, .LBB0_10
	j	.LBB0_6
.LBB0_11:                               #   in Loop: Header=BB0_4 Depth=2
	li	a7, 0
	mv	a6, a5
.LBB0_12:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_13 Depth 4
	li	s0, 0
	mv	a3, t0
	mv	a5, a6
	mv	s1, a2
.LBB0_13:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_12 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s1)
	vle32.v	v1, (a5)

	#NO_APP
	flw	fa2, 0(s10)
	#APP
	vfmul.vv	v2, v1, v0
	vfredosum.vs	v28, v2, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (a3)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v2, v0, v1
	vfredosum.vs	v31, v2, v31

	#NO_APP
	add	s0, s0, s7
	add	s1, s1, t1
	add	a5, a5, t1
	add	a3, a3, t1
	bltu	s0, t6, .LBB0_13
# %bb.14:                               #   in Loop: Header=BB0_12 Depth=3
	addi	a7, a7, 1
	add	a2, a2, t2
	add	a6, a6, t2
	add	t0, t0, t2
	li	a0, 32
	bne	a7, a0, .LBB0_12
	j	.LBB0_3
.LBB0_15:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a2, 80(sp)                      # 8-byte Folded Reload
	ld	a3, 64(sp)                      # 8-byte Folded Reload
	ld	a1, 8(sp)                       # 8-byte Folded Reload
.LBB0_16:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa2, 0(a2)
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(.LCPI0_0)
	fld	fa1, %pcrel_lo(.Lpcrel_hi0)(a0)
	fcvt.d.s	fa2, fa2
	fadd.d	fa2, fa2, fa1
	fcvt.s.d	fa2, fa2
	fsqrt.s	fa2, fa2
	fdiv.s	fa2, fa4, fa2
	fsw	fa2, 0(a3)
	addi	a3, a3, 4
	addi	a2, a2, 4
	bne	a3, a1, .LBB0_16
# %bb.17:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a7, 72(sp)                      # 8-byte Folded Reload
	ld	t0, 40(sp)                      # 8-byte Folded Reload
	ld	s7, 48(sp)                      # 8-byte Folded Reload
	ld	a1, 56(sp)                      # 8-byte Folded Reload
	j	.LBB0_19
.LBB0_18:                               #   in Loop: Header=BB0_19 Depth=2
	ld	a1, 128(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 1
	ld	s7, 136(sp)                     # 8-byte Folded Reload
	addi	s7, s7, 1024
	ld	t0, 144(sp)                     # 8-byte Folded Reload
	addi	t0, t0, 1024
	ld	a7, 176(sp)                     # 8-byte Folded Reload
	addi	a7, a7, 1024
	ld	a0, 168(sp)                     # 8-byte Folded Reload
	beq	a1, a0, .LBB0_1
.LBB0_19:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_27 Depth 3
                                        #         Child Loop BB0_28 Depth 4
                                        #       Child Loop BB0_22 Depth 3
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_25 Depth 4
	#APP
	vsetvli	s4, t6, e32, m1, ta, ma
	#NO_APP
	sd	a1, 128(sp)                     # 8-byte Folded Spill
	slli	s1, a1, 2
	slli	s6, s4, 3
	ld	s3, 160(sp)                     # 8-byte Folded Reload
	add	s3, s3, s1
	ld	s10, 152(sp)                    # 8-byte Folded Reload
	add	s10, s10, s1
	ld	a0, 112(sp)                     # 8-byte Folded Reload
	add	s1, s1, a0
	slli	s5, s4, 2
	sd	a7, 176(sp)                     # 8-byte Folded Spill
	sd	t0, 144(sp)                     # 8-byte Folded Spill
	sd	s7, 136(sp)                     # 8-byte Folded Spill
	bgeu	s6, ra, .LBB0_26
# %bb.20:                               #   in Loop: Header=BB0_19 Depth=2
	li	a1, 0
	slli	s9, s4, 5
	add	a5, a7, s9
	add	s8, t0, s9
	add	t3, s7, s9
	mv	a6, t0
	mv	t1, a7
	j	.LBB0_22
.LBB0_21:                               #   in Loop: Header=BB0_22 Depth=3
	ld	a1, 192(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 1
	lui	t2, 16
	add	t1, t1, t2
	add	a6, a6, t2
	add	s7, s7, t2
	ld	a5, 184(sp)                     # 8-byte Folded Reload
	add	a5, a5, t2
	add	s8, s8, t2
	add	t3, t3, t2
	mv	t5, t4
	li	a0, 32
	beq	a1, a0, .LBB0_18
.LBB0_22:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_25 Depth 4
	sd	a1, 192(sp)                     # 8-byte Folded Spill
	li	a2, 0
	mv	s0, t3
	mv	a3, s8
	sd	a5, 184(sp)                     # 8-byte Folded Spill
	mv	a7, s7
	mv	t2, a6
	mv	s11, t1
.LBB0_23:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_22 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	t0, a5
	mv	s2, a3
	mv	t5, s0
	#APP
	vle32.v	v0, (a7)
	vle32.v	v1, (t2)

	#NO_APP
	add	a1, a7, s5
	add	a3, t2, s5
	add	ra, s11, s5
	#APP
	vle32.v	v2, (a1)
	vle32.v	v3, (a3)

	#NO_APP
	add	a1, a1, s5
	add	a3, a3, s5
	#APP
	vle32.v	v4, (a1)
	vle32.v	v5, (a3)

	#NO_APP
	add	a1, a1, s5
	add	a3, a3, s5
	#APP
	vle32.v	v6, (a1)
	vle32.v	v7, (a3)

	#NO_APP
	flw	fa2, 0(s3)
	flw	fa1, 0(s10)
	flw	fa0, 0(s1)
	add	a2, a2, s6
	add	t2, t2, s9
	add	a4, ra, s5
	#APP
	vfmul.vf	v1, v1, fa1
	vfadd.vf	v1, v1, fa2
	vfmul.vf	v1, v1, fa3
	vfsub.vv	v0, v0, v1
	vfmul.vf	v0, v0, fa0
	vse32.v	v0, (s11)

	#NO_APP
	#APP
	vfmul.vf	v3, v3, fa1
	vfadd.vf	v3, v3, fa2
	vfmul.vf	v3, v3, fa3
	vfsub.vv	v2, v2, v3
	vfmul.vf	v2, v2, fa0
	vse32.v	v2, (ra)

	#NO_APP
	li	ra, 257
	add	a0, s6, a2
	add	a1, a1, s5
	add	a3, a3, s5
	#APP
	vle32.v	v0, (a1)
	vle32.v	v1, (a3)

	#NO_APP
	add	a1, a1, s5
	add	a3, a3, s5
	#APP
	vle32.v	v2, (a1)
	vle32.v	v3, (a3)

	#NO_APP
	#APP
	vfmul.vf	v5, v5, fa1
	vfadd.vf	v5, v5, fa2
	vfmul.vf	v5, v5, fa3
	vfsub.vv	v4, v4, v5
	vfmul.vf	v4, v4, fa0
	vse32.v	v4, (a4)

	#NO_APP
	add	a4, a4, s5
	#APP
	vfmul.vf	v7, v7, fa1
	vfadd.vf	v7, v7, fa2
	vfmul.vf	v7, v7, fa3
	vfsub.vv	v6, v6, v7
	vfmul.vf	v6, v6, fa0
	vse32.v	v6, (a4)

	#NO_APP
	add	a4, a4, s5
	add	a1, a1, s5
	add	a3, a3, s5
	#APP
	vle32.v	v4, (a1)
	vle32.v	v5, (a3)

	#NO_APP
	add	a1, a1, s5
	add	a3, a3, s5
	#APP
	vle32.v	v6, (a1)
	vle32.v	v7, (a3)

	#NO_APP
	add	a1, a4, s5
	add	a3, a1, s5
	#APP
	vfmul.vf	v1, v1, fa1
	vfadd.vf	v1, v1, fa2
	vfmul.vf	v1, v1, fa3
	vfsub.vv	v0, v0, v1
	vfmul.vf	v0, v0, fa0
	vse32.v	v0, (a4)

	#NO_APP
	add	a4, a3, s5
	add	s11, s11, s9
	#APP
	vfmul.vf	v3, v3, fa1
	vfadd.vf	v3, v3, fa2
	vfmul.vf	v3, v3, fa3
	vfsub.vv	v2, v2, v3
	vfmul.vf	v2, v2, fa0
	vse32.v	v2, (a1)

	#NO_APP
	#APP
	vfmul.vf	v5, v5, fa1
	vfadd.vf	v5, v5, fa2
	vfmul.vf	v5, v5, fa3
	vfsub.vv	v4, v4, v5
	vfmul.vf	v4, v4, fa0
	vse32.v	v4, (a3)

	#NO_APP
	#APP
	vfmul.vf	v7, v7, fa1
	vfadd.vf	v7, v7, fa2
	vfmul.vf	v7, v7, fa3
	vfsub.vv	v6, v6, v7
	vfmul.vf	v6, v6, fa0
	vse32.v	v6, (a4)

	#NO_APP
	add	a7, a7, s9
	add	a5, a5, s9
	add	a3, s2, s9
	add	s0, s0, s9
	bltu	a0, ra, .LBB0_23
# %bb.24:                               #   in Loop: Header=BB0_22 Depth=3
	li	a0, 255
	bltu	a0, a2, .LBB0_21
.LBB0_25:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_22 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (t5)
	vle32.v	v1, (s2)

	#NO_APP
	#APP
	vfmul.vf	v1, v1, fa1
	vfadd.vf	v1, v1, fa2
	vfmul.vf	v1, v1, fa3
	vfsub.vv	v0, v0, v1
	vfmul.vf	v0, v0, fa0
	vse32.v	v0, (t0)

	#NO_APP
	add	a2, a2, s4
	add	t0, t0, s5
	add	s2, s2, s5
	add	t5, t5, s5
	bltu	a2, t6, .LBB0_25
	j	.LBB0_21
.LBB0_26:                               #   in Loop: Header=BB0_19 Depth=2
	li	a6, 0
.LBB0_27:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_28 Depth 4
	li	a2, 0
	mv	a5, a7
	mv	s0, t0
	mv	a3, s7
.LBB0_28:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_27 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a3)
	vle32.v	v1, (s0)

	#NO_APP
	flw	fa2, 0(s3)
	flw	fa1, 0(s10)
	flw	fa0, 0(s1)
	#APP
	vfmul.vf	v1, v1, fa1
	vfadd.vf	v1, v1, fa2
	vfmul.vf	v1, v1, fa3
	vfsub.vv	v0, v0, v1
	vfmul.vf	v0, v0, fa0
	vse32.v	v0, (a5)

	#NO_APP
	add	a2, a2, s4
	add	a3, a3, s5
	add	s0, s0, s5
	add	a5, a5, s5
	bltu	a2, t6, .LBB0_28
# %bb.29:                               #   in Loop: Header=BB0_27 Depth=3
	addi	a6, a6, 1
	add	s7, s7, t2
	add	t0, t0, t2
	add	a7, a7, t2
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
