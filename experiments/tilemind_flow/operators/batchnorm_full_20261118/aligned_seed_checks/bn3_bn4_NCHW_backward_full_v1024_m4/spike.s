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
	addi	sp, sp, -288
	sd	ra, 280(sp)                     # 8-byte Folded Spill
	sd	s0, 272(sp)                     # 8-byte Folded Spill
	sd	s1, 264(sp)                     # 8-byte Folded Spill
	sd	s2, 256(sp)                     # 8-byte Folded Spill
	sd	s3, 248(sp)                     # 8-byte Folded Spill
	sd	s4, 240(sp)                     # 8-byte Folded Spill
	sd	s5, 232(sp)                     # 8-byte Folded Spill
	sd	s6, 224(sp)                     # 8-byte Folded Spill
	sd	s7, 216(sp)                     # 8-byte Folded Spill
	sd	s8, 208(sp)                     # 8-byte Folded Spill
	sd	s9, 200(sp)                     # 8-byte Folded Spill
	sd	s10, 192(sp)                    # 8-byte Folded Spill
	sd	s11, 184(sp)                    # 8-byte Folded Spill
	sd	a7, 144(sp)                     # 8-byte Folded Spill
	sd	a6, 88(sp)                      # 8-byte Folded Spill
	sd	a5, 80(sp)                      # 8-byte Folded Spill
	sd	a3, 64(sp)                      # 8-byte Folded Spill
	sd	a2, 72(sp)                      # 8-byte Folded Spill
	mv	s6, a1
	mv	s5, a0
	li	a0, 0
	li	t1, 0
	li	a6, 0
	li	a1, 8
	sd	a1, 152(sp)                     # 8-byte Folded Spill
	ld	a1, 304(sp)
	ld	a3, 296(sp)
	sd	a3, 56(sp)                      # 8-byte Folded Spill
	ld	a3, 288(sp)
	sd	a3, 136(sp)                     # 8-byte Folded Spill
	li	t6, 256
	fmv.w.x	fa5, zero
	li	s10, 257
	lui	s8, 16
	lui	a3, 260096
	fmv.w.x	fa4, a3
	lui	a3, 233472
	fmv.w.x	fa3, a3
	sd	a1, 96(sp)                      # 8-byte Folded Spill
	sd	a1, 48(sp)                      # 8-byte Folded Spill
	mv	a5, a4
	mv	a3, s6
	mv	s1, s5
	j	.LBB0_2
.LBB0_1:                                #   in Loop: Header=BB0_2 Depth=1
	ld	a2, 0(sp)                       # 8-byte Folded Reload
	addiw	a6, a2, 8
	ld	t1, 40(sp)                      # 8-byte Folded Reload
	addi	t1, t1, 8
	ld	a0, 152(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 152(sp)                     # 8-byte Folded Spill
	lui	s0, 2
	ld	s1, 8(sp)                       # 8-byte Folded Reload
	add	s1, s1, s0
	ld	a3, 24(sp)                      # 8-byte Folded Reload
	add	a3, a3, s0
	ld	a5, 32(sp)                      # 8-byte Folded Reload
	add	a5, a5, s0
	ld	a0, 48(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 48(sp)                      # 8-byte Folded Spill
	ld	a0, 64(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 64(sp)                      # 8-byte Folded Spill
	ld	a0, 16(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 1
	ld	a1, 56(sp)                      # 8-byte Folded Reload
	add	a1, a1, s0
	sd	a1, 56(sp)                      # 8-byte Folded Spill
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
	sd	a6, 0(sp)                       # 8-byte Folded Spill
	sd	a0, 16(sp)                      # 8-byte Folded Spill
	slli	a2, a0, 5
	ld	a0, 96(sp)                      # 8-byte Folded Reload
	add	a2, a2, a0
	addi	a0, a2, 32
	sd	a0, 120(sp)                     # 8-byte Folded Spill
	sd	a5, 32(sp)                      # 8-byte Folded Spill
	mv	t3, a5
	sd	a3, 24(sp)                      # 8-byte Folded Spill
	mv	t4, a3
	sd	s1, 8(sp)                       # 8-byte Folded Spill
	mv	a5, s1
	sd	t1, 40(sp)                      # 8-byte Folded Spill
	j	.LBB0_4
.LBB0_3:                                #   in Loop: Header=BB0_4 Depth=2
	#APP
	vfmv.f.s	fa2, v24
	vfmv.f.s	fa1, v26
	vfmv.f.s	fa0, v28
	vfmv.f.s	ft0, v30

	#NO_APP
	ld	a0, 80(sp)                      # 8-byte Folded Reload
	ld	a2, 128(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	fsw	fa2, 0(a0)
	ld	a0, 88(sp)                      # 8-byte Folded Reload
	add	a0, a0, a2
	fsw	fa1, 0(a0)
	ld	a0, 144(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	ld	a1, 136(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	addi	t1, t1, 1
	ld	a5, 160(sp)                     # 8-byte Folded Reload
	addi	a5, a5, 1024
	ld	t4, 168(sp)                     # 8-byte Folded Reload
	addi	t4, t4, 1024
	fsw	fa0, 0(a0)
	fsw	ft0, 0(a1)
	ld	t3, 176(sp)                     # 8-byte Folded Reload
	addi	t3, t3, 1024
	ld	a0, 152(sp)                     # 8-byte Folded Reload
	beq	t1, a0, .LBB0_15
.LBB0_4:                                #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_12 Depth 3
                                        #         Child Loop BB0_13 Depth 4
                                        #       Child Loop BB0_7 Depth 3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	#APP
	vsetvli	a7, t6, e32, m2, ta, ma
	#NO_APP
	#APP
	vfmv.s.f	v24, fa5
	vfmv.s.f	v26, fa5
	vfmv.s.f	v28, fa5
	vfmv.s.f	v30, fa5

	#NO_APP
	slli	s7, a7, 2
	slli	a0, t1, 2
	ld	t2, 72(sp)                      # 8-byte Folded Reload
	sd	a0, 128(sp)                     # 8-byte Folded Spill
	add	t2, t2, a0
	sd	t3, 176(sp)                     # 8-byte Folded Spill
	sd	t4, 168(sp)                     # 8-byte Folded Spill
	sd	a5, 160(sp)                     # 8-byte Folded Spill
	bgeu	s7, s10, .LBB0_11
# %bb.5:                                #   in Loop: Header=BB0_4 Depth=2
	li	t5, 0
	slli	s11, a7, 1
	slli	a6, a7, 4
	add	s2, s11, a7
	add	ra, t3, a6
	add	s4, t4, a6
	add	s9, a5, a6
	slli	s2, s2, 2
	j	.LBB0_7
.LBB0_6:                                #   in Loop: Header=BB0_7 Depth=3
	addi	t5, t5, 1
	lui	s8, 16
	add	ra, ra, s8
	add	s4, s4, s8
	add	s9, s9, s8
	li	a0, 32
	beq	t5, a0, .LBB0_3
.LBB0_7:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	li	a2, 0
	li	s1, 0
	mv	a3, s9
	mv	a5, s4
	mv	s0, ra
.LBB0_8:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	s3, s0
	mv	t4, a5
	mv	t3, a3
	add	a2, a2, s7
	slli	a3, t5, 16
	slli	a5, t1, 10
	slli	s1, s1, 2
	slli	s0, s11, 2
	add	a0, s5, a3
	add	t0, a5, s1
	add	a1, s6, a3
	add	s8, a5, s1
	add	a3, a3, a4
	add	a5, a5, s1
	add	a0, a0, t0
	add	a1, a1, s8
	add	a3, a3, a5
	#APP
	vle32.v	v0, (a0)
	vle32.v	v2, (a1)

	#NO_APP
	add	t0, a0, s7
	add	s1, a1, s7
	add	s8, a0, s0
	add	a5, a1, s0
	add	a0, a0, s2
	add	a1, a1, s2
	#APP
	vle32.v	v4, (t0)
	vle32.v	v6, (s1)

	#NO_APP
	#APP
	vle32.v	v8, (s8)
	vle32.v	v10, (a5)

	#NO_APP
	#APP
	vle32.v	v12, (a0)
	vle32.v	v14, (a1)

	#NO_APP
	flw	fa2, 0(t2)
	add	a0, a3, s7
	add	s0, s0, a3
	add	a1, a3, s2
	#APP
	vfmul.vv	v16, v2, v0
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v0, v26
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (a3)
	vfredosum.vs	v28, v0, v28
	vfmul.vv	v16, v0, v2
	vfredosum.vs	v30, v16, v30

	#NO_APP
	#APP
	vfmul.vv	v16, v6, v4
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v4, v26
	vfmul.vf	v4, v4, fa2
	vse32.v	v4, (a0)
	vfredosum.vs	v28, v4, v28
	vfmul.vv	v16, v4, v6
	vfredosum.vs	v30, v16, v30

	#NO_APP
	#APP
	vfmul.vv	v16, v10, v8
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v8, v26
	vfmul.vf	v8, v8, fa2
	vse32.v	v8, (s0)
	vfredosum.vs	v28, v8, v28
	vfmul.vv	v16, v8, v10
	vfredosum.vs	v30, v16, v30

	#NO_APP
	#APP
	vfmul.vv	v16, v14, v12
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v12, v26
	vfmul.vf	v12, v12, fa2
	vse32.v	v12, (a1)
	vfredosum.vs	v28, v12, v28
	vfmul.vv	v16, v12, v14
	vfredosum.vs	v30, v16, v30

	#NO_APP
	add	a0, s7, a2
	add	s0, s3, a6
	add	a5, t4, a6
	add	a3, t3, a6
	mv	s1, a2
	bltu	a0, s10, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_7 Depth=3
	li	a0, 255
	bltu	a0, a2, .LBB0_6
.LBB0_10:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (t3)
	vle32.v	v2, (t4)

	#NO_APP
	#APP
	vfmul.vv	v4, v2, v0
	vfredosum.vs	v24, v4, v24
	vfredosum.vs	v26, v0, v26
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (s3)
	vfredosum.vs	v28, v0, v28
	vfmul.vv	v4, v0, v2
	vfredosum.vs	v30, v4, v30

	#NO_APP
	add	a2, a2, a7
	add	s3, s3, s7
	add	t4, t4, s7
	add	t3, t3, s7
	bltu	a2, t6, .LBB0_10
	j	.LBB0_6
.LBB0_11:                               #   in Loop: Header=BB0_4 Depth=2
	li	a6, 0
.LBB0_12:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_13 Depth 4
	li	a3, 0
	mv	a2, t3
	mv	s1, t4
	mv	s0, a5
.LBB0_13:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_12 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s0)
	vle32.v	v2, (s1)

	#NO_APP
	flw	fa2, 0(t2)
	#APP
	vfmul.vv	v4, v2, v0
	vfredosum.vs	v24, v4, v24
	vfredosum.vs	v26, v0, v26
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (a2)
	vfredosum.vs	v28, v0, v28
	vfmul.vv	v4, v0, v2
	vfredosum.vs	v30, v4, v30

	#NO_APP
	add	a3, a3, a7
	add	s0, s0, s7
	add	s1, s1, s7
	add	a2, a2, s7
	bltu	a3, t6, .LBB0_13
# %bb.14:                               #   in Loop: Header=BB0_12 Depth=3
	addi	a6, a6, 1
	add	a5, a5, s8
	add	t4, t4, s8
	add	t3, t3, s8
	li	a0, 32
	bne	a6, a0, .LBB0_12
	j	.LBB0_3
.LBB0_15:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a2, 64(sp)                      # 8-byte Folded Reload
	ld	a3, 48(sp)                      # 8-byte Folded Reload
	ld	a1, 120(sp)                     # 8-byte Folded Reload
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
	ld	s3, 56(sp)                      # 8-byte Folded Reload
	ld	t1, 24(sp)                      # 8-byte Folded Reload
	ld	s9, 32(sp)                      # 8-byte Folded Reload
	ld	a1, 40(sp)                      # 8-byte Folded Reload
	j	.LBB0_19
.LBB0_18:                               #   in Loop: Header=BB0_19 Depth=2
	ld	a1, 104(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 1
	ld	s9, 112(sp)                     # 8-byte Folded Reload
	addi	s9, s9, 1024
	ld	t1, 120(sp)                     # 8-byte Folded Reload
	addi	t1, t1, 1024
	ld	s3, 128(sp)                     # 8-byte Folded Reload
	addi	s3, s3, 1024
	ld	a0, 152(sp)                     # 8-byte Folded Reload
	beq	a1, a0, .LBB0_1
.LBB0_19:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_27 Depth 3
                                        #         Child Loop BB0_28 Depth 4
                                        #       Child Loop BB0_22 Depth 3
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_25 Depth 4
	#APP
	vsetvli	s4, t6, e32, m4, ta, ma
	#NO_APP
	sd	a1, 104(sp)                     # 8-byte Folded Spill
	slli	s0, a1, 2
	slli	s1, s4, 1
	ld	t4, 144(sp)                     # 8-byte Folded Reload
	add	t4, t4, s0
	ld	a7, 136(sp)                     # 8-byte Folded Reload
	add	a7, a7, s0
	ld	a0, 96(sp)                      # 8-byte Folded Reload
	add	s0, s0, a0
	slli	s11, s4, 2
	sd	s3, 128(sp)                     # 8-byte Folded Spill
	sd	t1, 120(sp)                     # 8-byte Folded Spill
	sd	s9, 112(sp)                     # 8-byte Folded Spill
	bgeu	s1, s10, .LBB0_26
# %bb.20:                               #   in Loop: Header=BB0_19 Depth=2
	li	a1, 0
	slli	a5, s4, 3
	add	a2, s3, a5
	add	t0, t1, a5
	add	s7, s9, a5
	mv	a6, t1
	j	.LBB0_22
.LBB0_21:                               #   in Loop: Header=BB0_22 Depth=3
	ld	a1, 176(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 1
	lui	s8, 16
	add	s3, s3, s8
	add	a6, a6, s8
	add	s9, s9, s8
	ld	a2, 168(sp)                     # 8-byte Folded Reload
	add	a2, a2, s8
	ld	t0, 160(sp)                     # 8-byte Folded Reload
	add	t0, t0, s8
	add	s7, s7, s8
	li	a0, 32
	beq	a1, a0, .LBB0_18
.LBB0_22:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_25 Depth 4
	sd	a1, 176(sp)                     # 8-byte Folded Spill
	li	a3, 0
	mv	t2, s7
	sd	t0, 160(sp)                     # 8-byte Folded Spill
	sd	a2, 168(sp)                     # 8-byte Folded Spill
	mv	ra, s9
	mv	s8, a6
	mv	t1, s3
.LBB0_23:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_22 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	t3, a2
	mv	t5, t0
	mv	s2, t2
	#APP
	vle32.v	v0, (ra)
	vle32.v	v4, (s8)

	#NO_APP
	add	a2, ra, s11
	add	a0, s8, s11
	add	a1, t1, s11
	#APP
	vle32.v	v8, (a2)
	vle32.v	v12, (a0)

	#NO_APP
	flw	fa2, 0(t4)
	flw	fa1, 0(a7)
	flw	fa0, 0(s0)
	add	a3, a3, s1
	add	s8, s8, a5
	add	a0, s1, a3
	#APP
	vfmul.vf	v4, v4, fa1
	vfadd.vf	v4, v4, fa2
	vfmul.vf	v4, v4, fa3
	vfsub.vv	v0, v0, v4
	vfmul.vf	v0, v0, fa0
	vse32.v	v0, (t1)

	#NO_APP
	add	t1, t1, a5
	#APP
	vfmul.vf	v12, v12, fa1
	vfadd.vf	v12, v12, fa2
	vfmul.vf	v12, v12, fa3
	vfsub.vv	v8, v8, v12
	vfmul.vf	v8, v8, fa0
	vse32.v	v8, (a1)

	#NO_APP
	add	ra, ra, a5
	add	a2, t3, a5
	add	t0, t0, a5
	add	t2, t2, a5
	bltu	a0, s10, .LBB0_23
# %bb.24:                               #   in Loop: Header=BB0_22 Depth=3
	li	a0, 255
	bltu	a0, a3, .LBB0_21
.LBB0_25:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_22 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s2)
	vle32.v	v4, (t5)

	#NO_APP
	#APP
	vfmul.vf	v4, v4, fa1
	vfadd.vf	v4, v4, fa2
	vfmul.vf	v4, v4, fa3
	vfsub.vv	v0, v0, v4
	vfmul.vf	v0, v0, fa0
	vse32.v	v0, (t3)

	#NO_APP
	add	a3, a3, s4
	add	t3, t3, s11
	add	t5, t5, s11
	add	s2, s2, s11
	bltu	a3, t6, .LBB0_25
	j	.LBB0_21
.LBB0_26:                               #   in Loop: Header=BB0_19 Depth=2
	li	a6, 0
.LBB0_27:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_28 Depth 4
	li	a2, 0
	mv	a3, s3
	mv	a5, t1
	mv	s1, s9
.LBB0_28:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_27 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s1)
	vle32.v	v4, (a5)

	#NO_APP
	flw	fa2, 0(t4)
	flw	fa1, 0(a7)
	flw	fa0, 0(s0)
	#APP
	vfmul.vf	v4, v4, fa1
	vfadd.vf	v4, v4, fa2
	vfmul.vf	v4, v4, fa3
	vfsub.vv	v0, v0, v4
	vfmul.vf	v0, v0, fa0
	vse32.v	v0, (a3)

	#NO_APP
	add	a2, a2, s4
	add	s1, s1, s11
	add	a5, a5, s11
	add	a3, a3, s11
	bltu	a2, t6, .LBB0_28
# %bb.29:                               #   in Loop: Header=BB0_27 Depth=3
	addi	a6, a6, 1
	add	s9, s9, s8
	add	t1, t1, s8
	add	s3, s3, s8
	li	a0, 32
	bne	a6, a0, .LBB0_27
	j	.LBB0_18
.LBB0_30:
	ld	ra, 280(sp)                     # 8-byte Folded Reload
	ld	s0, 272(sp)                     # 8-byte Folded Reload
	ld	s1, 264(sp)                     # 8-byte Folded Reload
	ld	s2, 256(sp)                     # 8-byte Folded Reload
	ld	s3, 248(sp)                     # 8-byte Folded Reload
	ld	s4, 240(sp)                     # 8-byte Folded Reload
	ld	s5, 232(sp)                     # 8-byte Folded Reload
	ld	s6, 224(sp)                     # 8-byte Folded Reload
	ld	s7, 216(sp)                     # 8-byte Folded Reload
	ld	s8, 208(sp)                     # 8-byte Folded Reload
	ld	s9, 200(sp)                     # 8-byte Folded Reload
	ld	s10, 192(sp)                    # 8-byte Folded Reload
	ld	s11, 184(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 288
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
