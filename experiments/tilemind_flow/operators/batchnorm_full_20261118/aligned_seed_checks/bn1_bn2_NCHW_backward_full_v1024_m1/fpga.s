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
	addi	sp, sp, -624
	sd	ra, 616(sp)                     # 8-byte Folded Spill
	sd	s0, 608(sp)                     # 8-byte Folded Spill
	sd	s1, 600(sp)                     # 8-byte Folded Spill
	sd	s2, 592(sp)                     # 8-byte Folded Spill
	sd	s3, 584(sp)                     # 8-byte Folded Spill
	sd	s4, 576(sp)                     # 8-byte Folded Spill
	sd	s5, 568(sp)                     # 8-byte Folded Spill
	sd	s6, 560(sp)                     # 8-byte Folded Spill
	sd	s7, 552(sp)                     # 8-byte Folded Spill
	sd	s8, 544(sp)                     # 8-byte Folded Spill
	sd	s9, 536(sp)                     # 8-byte Folded Spill
	sd	s10, 528(sp)                    # 8-byte Folded Spill
	sd	s11, 520(sp)                    # 8-byte Folded Spill
	sd	a7, 136(sp)                     # 8-byte Folded Spill
	sd	a6, 104(sp)                     # 8-byte Folded Spill
	sd	a5, 96(sp)                      # 8-byte Folded Spill
	sd	a3, 80(sp)                      # 8-byte Folded Spill
	sd	a2, 88(sp)                      # 8-byte Folded Spill
	sd	a1, 504(sp)                     # 8-byte Folded Spill
	sd	a0, 288(sp)                     # 8-byte Folded Spill
	li	t1, 0
	li	t0, 0
	li	a7, 0
	li	s1, 2
	sd	s1, 144(sp)                     # 8-byte Folded Spill
	ld	a6, 640(sp)
	ld	s5, 632(sp)
	ld	s0, 624(sp)
	sd	s0, 128(sp)                     # 8-byte Folded Spill
	li	s7, 1024
	fmv.w.x	fa1, zero
	li	s1, 1025
	sd	s5, 72(sp)                      # 8-byte Folded Spill
	sd	a6, 112(sp)                     # 8-byte Folded Spill
	sd	a6, 64(sp)                      # 8-byte Folded Spill
	mv	a2, a4
	mv	a5, a1
	mv	a3, a0
	sd	a4, 512(sp)                     # 8-byte Folded Spill
	sd	s5, 456(sp)                     # 8-byte Folded Spill
	fsw	fa1, 12(sp)                     # 4-byte Folded Spill
	j	.LBB0_2
.LBB0_1:                                #   in Loop: Header=BB0_2 Depth=1
	ld	a6, 16(sp)                      # 8-byte Folded Reload
	addiw	a7, a6, 2
	ld	t0, 56(sp)                      # 8-byte Folded Reload
	addi	t0, t0, 2
	ld	a0, 144(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 2
	sd	a0, 144(sp)                     # 8-byte Folded Spill
	lui	a0, 2
	ld	a3, 24(sp)                      # 8-byte Folded Reload
	add	a3, a3, a0
	ld	a5, 40(sp)                      # 8-byte Folded Reload
	add	a5, a5, a0
	ld	a2, 48(sp)                      # 8-byte Folded Reload
	add	a2, a2, a0
	ld	a1, 64(sp)                      # 8-byte Folded Reload
	addi	a1, a1, 8
	sd	a1, 64(sp)                      # 8-byte Folded Spill
	ld	a1, 80(sp)                      # 8-byte Folded Reload
	addi	a1, a1, 8
	sd	a1, 80(sp)                      # 8-byte Folded Spill
	ld	t1, 32(sp)                      # 8-byte Folded Reload
	addi	t1, t1, 1
	ld	a1, 72(sp)                      # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 72(sp)                      # 8-byte Folded Spill
	li	a0, 29
	bgeu	a0, a6, .LBB0_2
	j	.LBB0_30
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
	sd	a7, 16(sp)                      # 8-byte Folded Spill
	sd	t1, 32(sp)                      # 8-byte Folded Spill
	slli	a0, t1, 3
	ld	a1, 112(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	addi	a0, a0, 8
	sd	a0, 168(sp)                     # 8-byte Folded Spill
	sd	a2, 48(sp)                      # 8-byte Folded Spill
	mv	a7, a2
	sd	a5, 40(sp)                      # 8-byte Folded Spill
	mv	a4, a5
	sd	a3, 24(sp)                      # 8-byte Folded Spill
	sd	t0, 56(sp)                      # 8-byte Folded Spill
	mv	s4, t0
	j	.LBB0_4
.LBB0_3:                                #   in Loop: Header=BB0_4 Depth=2
	#APP
	vfmv.f.s	fa5, v28
	vfmv.f.s	fa4, v29
	vfmv.f.s	fa3, v30
	vfmv.f.s	fa2, v31

	#NO_APP
	ld	a0, 96(sp)                      # 8-byte Folded Reload
	ld	a2, 176(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	fsw	fa5, 0(a0)
	ld	a0, 104(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	fsw	fa4, 0(a0)
	ld	a0, 136(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	ld	a1, 128(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	addi	s4, s4, 1
	lui	a2, 1
	ld	a3, 184(sp)                     # 8-byte Folded Reload
	add	a3, a3, a2
	ld	a4, 192(sp)                     # 8-byte Folded Reload
	add	a4, a4, a2
	fsw	fa3, 0(a0)
	fsw	fa2, 0(a1)
	ld	a7, 200(sp)                     # 8-byte Folded Reload
	add	a7, a7, a2
	ld	a0, 144(sp)                     # 8-byte Folded Reload
	beq	s4, a0, .LBB0_15
.LBB0_4:                                #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_12 Depth 3
                                        #         Child Loop BB0_13 Depth 4
                                        #       Child Loop BB0_7 Depth 3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	#APP
	vsetvli	s0, s7, e32, m1, ta, ma
	#NO_APP
	#APP
	vfmv.s.f	v28, fa1
	vfmv.s.f	v29, fa1
	vfmv.s.f	v30, fa1
	vfmv.s.f	v31, fa1

	#NO_APP
	slli	t4, s0, 5
	slli	a1, s4, 2
	ld	a0, 88(sp)                      # 8-byte Folded Reload
	sd	a1, 176(sp)                     # 8-byte Folded Spill
	add	s8, a0, a1
	slli	t0, s0, 2
	sd	a7, 200(sp)                     # 8-byte Folded Spill
	sd	a4, 192(sp)                     # 8-byte Folded Spill
	sd	a3, 184(sp)                     # 8-byte Folded Spill
	bgeu	t4, s1, .LBB0_11
# %bb.5:                                #   in Loop: Header=BB0_4 Depth=2
	sd	zero, 296(sp)                   # 8-byte Folded Spill
	slli	s2, s0, 1
	add	a0, t0, s0
	sd	a0, 480(sp)                     # 8-byte Folded Spill
	slli	a5, s0, 3
	li	a0, 10
	mul	a0, s0, a0
	sd	a0, 464(sp)                     # 8-byte Folded Spill
	li	a0, 11
	mul	a0, s0, a0
	sd	a0, 448(sp)                     # 8-byte Folded Spill
	slli	s6, s0, 4
	li	a0, 13
	mul	ra, s0, a0
	li	a0, 18
	mv	s1, a3
	mv	a3, a4
	mul	a4, s0, a0
	li	a0, 19
	mul	a7, s0, a0
	li	a0, 20
	mul	a6, s0, a0
	li	a0, 21
	mul	s10, s0, a0
	li	a1, 22
	mul	s11, s0, a1
	li	a2, 23
	mul	a2, s0, a2
	li	a0, 25
	mul	t1, s0, a0
	li	a0, 26
	mul	t2, s0, a0
	li	a0, 27
	mul	t3, s0, a0
	mv	a1, t4
	sub	t4, t4, t0
	li	a0, 29
	mul	t5, s0, a0
	sub	t6, a1, s0
	add	a0, s2, s0
	sd	a0, 376(sp)                     # 8-byte Folded Spill
	sub	s3, a5, s2
	sd	s4, 496(sp)                     # 8-byte Folded Spill
	sd	s0, 264(sp)                     # 8-byte Folded Spill
	ld	a0, 264(sp)                     # 8-byte Folded Reload
	sub	s4, a5, a0
	ld	s5, 264(sp)                     # 8-byte Folded Reload
	add	s5, s5, a5
	sub	s0, s6, t0
	sub	s7, s6, s2
	ld	a0, 264(sp)                     # 8-byte Folded Reload
	sd	s8, 488(sp)                     # 8-byte Folded Spill
	sub	s8, s6, a0
	ld	s9, 264(sp)                     # 8-byte Folded Reload
	sd	s6, 472(sp)                     # 8-byte Folded Spill
	add	s9, s9, s6
	ld	a0, 480(sp)                     # 8-byte Folded Reload
	slli	a0, a0, 2
	sd	a0, 256(sp)                     # 8-byte Folded Spill
	ld	a0, 464(sp)                     # 8-byte Folded Reload
	slli	a0, a0, 2
	sd	a0, 464(sp)                     # 8-byte Folded Spill
	ld	a0, 448(sp)                     # 8-byte Folded Reload
	slli	a0, a0, 2
	sd	a0, 248(sp)                     # 8-byte Folded Spill
	slli	ra, ra, 2
	sd	ra, 448(sp)                     # 8-byte Folded Spill
	slli	a4, a4, 2
	sd	a4, 240(sp)                     # 8-byte Folded Spill
	slli	a7, a7, 2
	sd	a7, 440(sp)                     # 8-byte Folded Spill
	slli	a6, a6, 2
	sd	a6, 232(sp)                     # 8-byte Folded Spill
	slli	s10, s10, 2
	sd	s10, 432(sp)                    # 8-byte Folded Spill
	slli	s11, s11, 2
	sd	s11, 424(sp)                    # 8-byte Folded Spill
	slli	a2, a2, 2
	sd	a2, 416(sp)                     # 8-byte Folded Spill
	slli	t1, t1, 2
	sd	t1, 408(sp)                     # 8-byte Folded Spill
	slli	t2, t2, 2
	sd	t2, 400(sp)                     # 8-byte Folded Spill
	slli	t3, t3, 2
	sd	t3, 224(sp)                     # 8-byte Folded Spill
	slli	t4, t4, 2
	sd	t4, 392(sp)                     # 8-byte Folded Spill
	slli	t5, t5, 2
	sd	t5, 216(sp)                     # 8-byte Folded Spill
	slli	t6, t6, 2
	sd	t6, 384(sp)                     # 8-byte Folded Spill
	ld	a0, 376(sp)                     # 8-byte Folded Reload
	slli	a0, a0, 2
	sd	a0, 208(sp)                     # 8-byte Folded Spill
	mv	t2, a5
	slli	s3, s3, 2
	sd	s3, 376(sp)                     # 8-byte Folded Spill
	slli	s4, s4, 2
	sd	s4, 368(sp)                     # 8-byte Folded Spill
	ld	s4, 496(sp)                     # 8-byte Folded Reload
	slli	s5, s5, 2
	sd	s5, 360(sp)                     # 8-byte Folded Spill
	slli	s0, s0, 2
	sd	s0, 352(sp)                     # 8-byte Folded Spill
	slli	s7, s7, 2
	sd	s7, 344(sp)                     # 8-byte Folded Spill
	slli	s8, s8, 2
	sd	s8, 336(sp)                     # 8-byte Folded Spill
	ld	a2, 488(sp)                     # 8-byte Folded Reload
	slli	s9, s9, 2
	sd	s9, 328(sp)                     # 8-byte Folded Spill
	sub	s3, a1, a5
	slli	s3, s3, 2
	sd	s3, 320(sp)                     # 8-byte Folded Spill
	sd	a1, 480(sp)                     # 8-byte Folded Spill
	mv	a7, s2
	sub	s5, a1, s2
	slli	s5, s5, 2
	sd	s5, 312(sp)                     # 8-byte Folded Spill
	ld	a6, 264(sp)                     # 8-byte Folded Reload
	slli	a4, a6, 7
	ld	s11, 200(sp)                    # 8-byte Folded Reload
	add	s11, s11, a4
	add	ra, a3, a4
	ld	a3, 296(sp)                     # 8-byte Folded Reload
	add	a6, s1, a4
	sd	a4, 304(sp)                     # 8-byte Folded Spill
	j	.LBB0_7
.LBB0_6:                                #   in Loop: Header=BB0_7 Depth=3
	addi	a3, a3, 1
	lui	a0, 32
	ld	s11, 296(sp)                    # 8-byte Folded Reload
	add	s11, s11, a0
	ld	ra, 280(sp)                     # 8-byte Folded Reload
	add	ra, ra, a0
	ld	a6, 272(sp)                     # 8-byte Folded Reload
	add	a6, a6, a0
	li	a0, 32
	beq	a3, a0, .LBB0_3
.LBB0_7:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	li	s6, 0
	li	s0, 0
	sd	a6, 272(sp)                     # 8-byte Folded Spill
	sd	ra, 280(sp)                     # 8-byte Folded Spill
	sd	s11, 296(sp)                    # 8-byte Folded Spill
	ld	t1, 256(sp)                     # 8-byte Folded Reload
	ld	t3, 248(sp)                     # 8-byte Folded Reload
	ld	t5, 240(sp)                     # 8-byte Folded Reload
	ld	s3, 232(sp)                     # 8-byte Folded Reload
	ld	t4, 224(sp)                     # 8-byte Folded Reload
	ld	t6, 216(sp)                     # 8-byte Folded Reload
	ld	s5, 208(sp)                     # 8-byte Folded Reload
.LBB0_8:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	slli	s1, a3, 17
	mv	s2, a3
	slli	a3, s4, 12
	slli	s0, s0, 2
	slli	a4, a7, 2
	ld	s7, 288(sp)                     # 8-byte Folded Reload
	add	s7, s7, s1
	add	a0, a3, s0
	ld	s4, 504(sp)                     # 8-byte Folded Reload
	add	s4, s4, s1
	add	a1, a3, s0
	add	s7, s7, a0
	add	s4, s4, a1
	#APP
	vle32.v	v0, (s7)
	vle32.v	v1, (s4)

	#NO_APP
	add	a0, s7, t0
	add	a1, s4, t0
	#APP
	vle32.v	v2, (a0)
	vle32.v	v3, (a1)

	#NO_APP
	add	a0, s7, a4
	add	a1, s4, a4
	#APP
	vle32.v	v4, (a0)
	vle32.v	v5, (a1)

	#NO_APP
	add	a0, s7, s5
	add	a1, s4, s5
	#APP
	vle32.v	v6, (a0)
	vle32.v	v7, (a1)

	#NO_APP
	slli	a0, t0, 2
	ld	a1, 512(sp)                     # 8-byte Folded Reload
	add	s1, s1, a1
	add	a3, a3, s0
	flw	fa5, 0(a2)
	add	s8, s1, a3
	add	a1, s8, t0
	add	a3, s7, a0
	#APP
	vfmul.vv	v8, v1, v0
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa5
	vse32.v	v0, (s8)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v8, v0, v1
	vfredosum.vs	v31, v8, v31

	#NO_APP
	#APP
	vfmul.vv	v8, v3, v2
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v2, v29
	vfmul.vf	v2, v2, fa5
	vse32.v	v2, (a1)
	vfredosum.vs	v30, v2, v30
	vfmul.vv	v8, v2, v3
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	a1, s4, a0
	#APP
	vle32.v	v0, (a3)
	vle32.v	v1, (a1)

	#NO_APP
	add	a1, s7, t1
	add	a3, s4, t1
	#APP
	vle32.v	v2, (a1)
	vle32.v	v3, (a3)

	#NO_APP
	add	a4, a4, s8
	add	a1, s8, s5
	#APP
	vfmul.vv	v8, v5, v4
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v4, v29
	vfmul.vf	v4, v4, fa5
	vse32.v	v4, (a4)
	vfredosum.vs	v30, v4, v30
	vfmul.vv	v8, v4, v5
	vfredosum.vs	v31, v8, v31

	#NO_APP
	ld	a2, 376(sp)                     # 8-byte Folded Reload
	add	a3, s7, a2
	#APP
	vfmul.vv	v8, v7, v6
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v6, v29
	vfmul.vf	v6, v6, fa5
	vse32.v	v6, (a1)
	vfredosum.vs	v30, v6, v30
	vfmul.vv	v8, v6, v7
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	a1, s4, a2
	#APP
	vle32.v	v4, (a3)
	vle32.v	v5, (a1)

	#NO_APP
	ld	a5, 368(sp)                     # 8-byte Folded Reload
	add	a1, s7, a5
	add	a3, s4, a5
	#APP
	vle32.v	v6, (a1)
	vle32.v	v7, (a3)

	#NO_APP
	mv	a3, s2
	slli	s1, t2, 2
	add	a0, a0, s8
	add	a1, s8, t1
	#APP
	vfmul.vv	v8, v1, v0
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa5
	vse32.v	v0, (a0)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v8, v0, v1
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	a0, s7, s1
	#APP
	vfmul.vv	v8, v3, v2
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v2, v29
	vfmul.vf	v2, v2, fa5
	vse32.v	v2, (a1)
	vfredosum.vs	v30, v2, v30
	vfmul.vv	v8, v2, v3
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	a1, s4, s1
	#APP
	vle32.v	v0, (a0)
	vle32.v	v1, (a1)

	#NO_APP
	ld	a4, 360(sp)                     # 8-byte Folded Reload
	add	a0, s7, a4
	add	a1, s4, a4
	#APP
	vle32.v	v2, (a0)
	vle32.v	v3, (a1)

	#NO_APP
	add	a0, s8, a2
	add	a1, s8, a5
	#APP
	vfmul.vv	v8, v5, v4
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v4, v29
	vfmul.vf	v4, v4, fa5
	vse32.v	v4, (a0)
	vfredosum.vs	v30, v4, v30
	vfmul.vv	v8, v4, v5
	vfredosum.vs	v31, v8, v31

	#NO_APP
	ld	a2, 464(sp)                     # 8-byte Folded Reload
	add	a0, s7, a2
	#APP
	vfmul.vv	v8, v7, v6
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v6, v29
	vfmul.vf	v6, v6, fa5
	vse32.v	v6, (a1)
	vfredosum.vs	v30, v6, v30
	vfmul.vv	v8, v6, v7
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	a1, s4, a2
	#APP
	vle32.v	v4, (a0)
	vle32.v	v5, (a1)

	#NO_APP
	add	a0, s7, t3
	add	a1, s4, t3
	#APP
	vle32.v	v6, (a0)
	vle32.v	v7, (a1)

	#NO_APP
	ld	s0, 472(sp)                     # 8-byte Folded Reload
	slli	s0, s0, 2
	add	s1, s1, s8
	add	a0, s8, a4
	#APP
	vfmul.vv	v8, v1, v0
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa5
	vse32.v	v0, (s1)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v8, v0, v1
	vfredosum.vs	v31, v8, v31

	#NO_APP
	ld	a5, 352(sp)                     # 8-byte Folded Reload
	add	a1, s7, a5
	#APP
	vfmul.vv	v8, v3, v2
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v2, v29
	vfmul.vf	v2, v2, fa5
	vse32.v	v2, (a0)
	vfredosum.vs	v30, v2, v30
	vfmul.vv	v8, v2, v3
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	a0, s4, a5
	#APP
	vle32.v	v0, (a1)
	vle32.v	v1, (a0)

	#NO_APP
	ld	a4, 448(sp)                     # 8-byte Folded Reload
	add	a0, s7, a4
	add	a1, s4, a4
	#APP
	vle32.v	v2, (a0)
	vle32.v	v3, (a1)

	#NO_APP
	add	a0, s8, a2
	add	a1, s8, t3
	#APP
	vfmul.vv	v8, v5, v4
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v4, v29
	vfmul.vf	v4, v4, fa5
	vse32.v	v4, (a0)
	vfredosum.vs	v30, v4, v30
	vfmul.vv	v8, v4, v5
	vfredosum.vs	v31, v8, v31

	#NO_APP
	ld	a2, 344(sp)                     # 8-byte Folded Reload
	add	a0, s7, a2
	#APP
	vfmul.vv	v8, v7, v6
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v6, v29
	vfmul.vf	v6, v6, fa5
	vse32.v	v6, (a1)
	vfredosum.vs	v30, v6, v30
	vfmul.vv	v8, v6, v7
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	a1, s4, a2
	#APP
	vle32.v	v4, (a0)
	vle32.v	v5, (a1)

	#NO_APP
	ld	s1, 336(sp)                     # 8-byte Folded Reload
	add	a0, s7, s1
	add	a1, s4, s1
	#APP
	vle32.v	v6, (a0)
	vle32.v	v7, (a1)

	#NO_APP
	add	a0, s8, a5
	add	a1, s8, a4
	#APP
	vfmul.vv	v8, v1, v0
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa5
	vse32.v	v0, (a0)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v8, v0, v1
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	a0, s7, s0
	#APP
	vfmul.vv	v8, v3, v2
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v2, v29
	vfmul.vf	v2, v2, fa5
	vse32.v	v2, (a1)
	vfredosum.vs	v30, v2, v30
	vfmul.vv	v8, v2, v3
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	a1, s4, s0
	#APP
	vle32.v	v0, (a0)
	vle32.v	v1, (a1)

	#NO_APP
	ld	a4, 328(sp)                     # 8-byte Folded Reload
	add	a0, s7, a4
	add	a1, s4, a4
	#APP
	vle32.v	v2, (a0)
	vle32.v	v3, (a1)

	#NO_APP
	add	a0, s8, a2
	add	a1, s8, s1
	#APP
	vfmul.vv	v8, v5, v4
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v4, v29
	vfmul.vf	v4, v4, fa5
	vse32.v	v4, (a0)
	vfredosum.vs	v30, v4, v30
	vfmul.vv	v8, v4, v5
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	a0, s7, t5
	#APP
	vfmul.vv	v8, v7, v6
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v6, v29
	vfmul.vf	v6, v6, fa5
	vse32.v	v6, (a1)
	vfredosum.vs	v30, v6, v30
	vfmul.vv	v8, v6, v7
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	a1, s4, t5
	#APP
	vle32.v	v4, (a0)
	vle32.v	v5, (a1)

	#NO_APP
	ld	a2, 440(sp)                     # 8-byte Folded Reload
	add	a0, s7, a2
	add	a1, s4, a2
	#APP
	vle32.v	v6, (a0)
	vle32.v	v7, (a1)

	#NO_APP
	mv	s10, s11
	mv	s9, ra
	mv	s2, a6
	ld	a5, 480(sp)                     # 8-byte Folded Reload
	add	s6, s6, a5
	add	s0, s0, s8
	add	a0, s8, a4
	#APP
	vfmul.vv	v8, v1, v0
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa5
	vse32.v	v0, (s0)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v8, v0, v1
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	a1, s7, s3
	#APP
	vfmul.vv	v8, v3, v2
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v2, v29
	vfmul.vf	v2, v2, fa5
	vse32.v	v2, (a0)
	vfredosum.vs	v30, v2, v30
	vfmul.vv	v8, v2, v3
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	a0, s4, s3
	#APP
	vle32.v	v0, (a1)
	vle32.v	v1, (a0)

	#NO_APP
	ld	a4, 432(sp)                     # 8-byte Folded Reload
	add	a0, s7, a4
	add	a1, s4, a4
	#APP
	vle32.v	v2, (a0)
	vle32.v	v3, (a1)

	#NO_APP
	add	a0, s8, t5
	add	a1, s8, a2
	#APP
	vfmul.vv	v8, v5, v4
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v4, v29
	vfmul.vf	v4, v4, fa5
	vse32.v	v4, (a0)
	vfredosum.vs	v30, v4, v30
	vfmul.vv	v8, v4, v5
	vfredosum.vs	v31, v8, v31

	#NO_APP
	ld	a2, 424(sp)                     # 8-byte Folded Reload
	add	a0, s7, a2
	#APP
	vfmul.vv	v8, v7, v6
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v6, v29
	vfmul.vf	v6, v6, fa5
	vse32.v	v6, (a1)
	vfredosum.vs	v30, v6, v30
	vfmul.vv	v8, v6, v7
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	a1, s4, a2
	#APP
	vle32.v	v4, (a0)
	vle32.v	v5, (a1)

	#NO_APP
	ld	a0, 416(sp)                     # 8-byte Folded Reload
	add	s1, s7, a0
	add	a1, s4, a0
	#APP
	vle32.v	v6, (s1)
	vle32.v	v7, (a1)

	#NO_APP
	add	s1, s8, s3
	add	a1, s8, a4
	#APP
	vfmul.vv	v8, v1, v0
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa5
	vse32.v	v0, (s1)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v8, v0, v1
	vfredosum.vs	v31, v8, v31

	#NO_APP
	ld	s0, 320(sp)                     # 8-byte Folded Reload
	add	a4, s7, s0
	#APP
	vfmul.vv	v8, v3, v2
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v2, v29
	vfmul.vf	v2, v2, fa5
	vse32.v	v2, (a1)
	vfredosum.vs	v30, v2, v30
	vfmul.vv	v8, v2, v3
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	a1, s4, s0
	#APP
	vle32.v	v0, (a4)
	vle32.v	v1, (a1)

	#NO_APP
	ld	a4, 408(sp)                     # 8-byte Folded Reload
	add	s1, s7, a4
	add	a1, s4, a4
	#APP
	vle32.v	v2, (s1)
	vle32.v	v3, (a1)

	#NO_APP
	add	a2, a2, s8
	add	a1, s8, a0
	#APP
	vfmul.vv	v8, v5, v4
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v4, v29
	vfmul.vf	v4, v4, fa5
	vse32.v	v4, (a2)
	vfredosum.vs	v30, v4, v30
	vfmul.vv	v8, v4, v5
	vfredosum.vs	v31, v8, v31

	#NO_APP
	ld	a2, 400(sp)                     # 8-byte Folded Reload
	add	a0, s7, a2
	#APP
	vfmul.vv	v8, v7, v6
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v6, v29
	vfmul.vf	v6, v6, fa5
	vse32.v	v6, (a1)
	vfredosum.vs	v30, v6, v30
	vfmul.vv	v8, v6, v7
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	a1, s4, a2
	#APP
	vle32.v	v4, (a0)
	vle32.v	v5, (a1)

	#NO_APP
	add	a0, s7, t4
	add	a1, s4, t4
	#APP
	vle32.v	v6, (a0)
	vle32.v	v7, (a1)

	#NO_APP
	add	a0, s8, s0
	add	a1, s8, a4
	#APP
	vfmul.vv	v8, v1, v0
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa5
	vse32.v	v0, (a0)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v8, v0, v1
	vfredosum.vs	v31, v8, v31

	#NO_APP
	ld	a4, 392(sp)                     # 8-byte Folded Reload
	add	a0, s7, a4
	#APP
	vfmul.vv	v8, v3, v2
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v2, v29
	vfmul.vf	v2, v2, fa5
	vse32.v	v2, (a1)
	vfredosum.vs	v30, v2, v30
	vfmul.vv	v8, v2, v3
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	a1, s4, a4
	#APP
	vle32.v	v0, (a0)
	vle32.v	v1, (a1)

	#NO_APP
	add	a0, s7, t6
	add	a1, s4, t6
	#APP
	vle32.v	v2, (a0)
	vle32.v	v3, (a1)

	#NO_APP
	add	a0, s8, a2
	add	a1, s8, t4
	#APP
	vfmul.vv	v8, v5, v4
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v4, v29
	vfmul.vf	v4, v4, fa5
	vse32.v	v4, (a0)
	vfredosum.vs	v30, v4, v30
	vfmul.vv	v8, v4, v5
	vfredosum.vs	v31, v8, v31

	#NO_APP
	ld	a2, 312(sp)                     # 8-byte Folded Reload
	add	a0, s7, a2
	#APP
	vfmul.vv	v8, v7, v6
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v6, v29
	vfmul.vf	v6, v6, fa5
	vse32.v	v6, (a1)
	vfredosum.vs	v30, v6, v30
	vfmul.vv	v8, v6, v7
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	a1, s4, a2
	ld	s0, 384(sp)                     # 8-byte Folded Reload
	add	s7, s7, s0
	add	s4, s4, s0
	#APP
	vle32.v	v4, (a0)
	vle32.v	v5, (a1)

	#NO_APP
	add	a0, s8, a4
	add	a1, s8, t6
	#APP
	vle32.v	v6, (s7)
	vle32.v	v7, (s4)

	#NO_APP
	ld	s4, 496(sp)                     # 8-byte Folded Reload
	li	s1, 1025
	add	a2, a2, s8
	add	s8, s8, s0
	#APP
	vfmul.vv	v8, v1, v0
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa5
	vse32.v	v0, (a0)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v8, v0, v1
	vfredosum.vs	v31, v8, v31

	#NO_APP
	#APP
	vfmul.vv	v8, v3, v2
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v2, v29
	vfmul.vf	v2, v2, fa5
	vse32.v	v2, (a1)
	vfredosum.vs	v30, v2, v30
	vfmul.vv	v8, v2, v3
	vfredosum.vs	v31, v8, v31

	#NO_APP
	#APP
	vfmul.vv	v8, v5, v4
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v4, v29
	vfmul.vf	v4, v4, fa5
	vse32.v	v4, (a2)
	vfredosum.vs	v30, v4, v30
	vfmul.vv	v8, v4, v5
	vfredosum.vs	v31, v8, v31

	#NO_APP
	#APP
	vfmul.vv	v8, v7, v6
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v6, v29
	vfmul.vf	v6, v6, fa5
	vse32.v	v6, (s8)
	vfredosum.vs	v30, v6, v30
	vfmul.vv	v8, v6, v7
	vfredosum.vs	v31, v8, v31

	#NO_APP
	ld	a4, 304(sp)                     # 8-byte Folded Reload
	ld	a2, 488(sp)                     # 8-byte Folded Reload
	add	a0, a5, s6
	add	s11, s11, a4
	add	ra, ra, a4
	add	a6, a6, a4
	mv	s0, s6
	bltu	a0, s1, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_7 Depth=3
	li	s7, 1024
	li	a0, 1023
	ld	a1, 264(sp)                     # 8-byte Folded Reload
	bltu	a0, s6, .LBB0_6
.LBB0_10:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s2)
	vle32.v	v1, (s9)

	#NO_APP
	flw	fa5, 0(a2)
	#APP
	vfmul.vv	v2, v1, v0
	vfredosum.vs	v28, v2, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa5
	vse32.v	v0, (s10)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v2, v0, v1
	vfredosum.vs	v31, v2, v31

	#NO_APP
	add	s6, s6, a1
	add	s10, s10, t0
	add	s9, s9, t0
	add	s2, s2, t0
	bltu	s6, s7, .LBB0_10
	j	.LBB0_6
.LBB0_11:                               #   in Loop: Header=BB0_4 Depth=2
	li	a6, 0
	mv	t1, a4
	mv	a0, a3
.LBB0_12:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_13 Depth 4
	li	a4, 0
	mv	a1, a7
	mv	a2, t1
	mv	a3, a0
.LBB0_13:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_12 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a3)
	vle32.v	v1, (a2)

	#NO_APP
	flw	fa5, 0(s8)
	#APP
	vfmul.vv	v2, v1, v0
	vfredosum.vs	v28, v2, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa5
	vse32.v	v0, (a1)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v2, v0, v1
	vfredosum.vs	v31, v2, v31

	#NO_APP
	add	a4, a4, s0
	add	a3, a3, t0
	add	a2, a2, t0
	add	a1, a1, t0
	bltu	a4, s7, .LBB0_13
# %bb.14:                               #   in Loop: Header=BB0_12 Depth=3
	addi	a6, a6, 1
	lui	a1, 32
	add	a0, a0, a1
	add	t1, t1, a1
	add	a7, a7, a1
	li	a1, 32
	bne	a6, a1, .LBB0_12
	j	.LBB0_3
.LBB0_15:                               #   in Loop: Header=BB0_2 Depth=1
	ld	s2, 80(sp)                      # 8-byte Folded Reload
	ld	s3, 64(sp)                      # 8-byte Folded Reload
	lui	s4, 260096
	ld	s5, 168(sp)                     # 8-byte Folded Reload
.LBB0_16:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	lw	a0, 0(s2)
	call	__extendsfdf2
.Lpcrel_hi0:
	auipc	a1, %pcrel_hi(.LCPI0_0)
	ld	a1, %pcrel_lo(.Lpcrel_hi0)(a1)
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa5, a0
	fmv.w.x	fa4, s4
	fsqrt.s	fa5, fa5
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 0(s3)
	addi	s3, s3, 4
	addi	s2, s2, 4
	bne	s3, s5, .LBB0_16
# %bb.17:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a7, 72(sp)                      # 8-byte Folded Reload
	ld	a2, 40(sp)                      # 8-byte Folded Reload
	ld	a3, 48(sp)                      # 8-byte Folded Reload
	ld	a1, 56(sp)                      # 8-byte Folded Reload
	ld	a4, 512(sp)                     # 8-byte Folded Reload
	flw	fa1, 12(sp)                     # 4-byte Folded Reload
	j	.LBB0_19
.LBB0_18:                               #   in Loop: Header=BB0_19 Depth=2
	ld	a1, 464(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 1
	lui	a0, 1
	ld	a3, 152(sp)                     # 8-byte Folded Reload
	add	a3, a3, a0
	ld	a2, 120(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	ld	a7, 160(sp)                     # 8-byte Folded Reload
	add	a7, a7, a0
	ld	a0, 144(sp)                     # 8-byte Folded Reload
	li	s7, 1024
	li	s1, 1025
	beq	a1, a0, .LBB0_1
.LBB0_19:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_27 Depth 3
                                        #         Child Loop BB0_28 Depth 4
                                        #       Child Loop BB0_22 Depth 3
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_25 Depth 4
	#APP
	vsetvli	t2, s7, e32, m1, ta, ma
	#NO_APP
	sd	a1, 464(sp)                     # 8-byte Folded Spill
	slli	a0, a1, 2
	slli	t3, t2, 5
	ld	a1, 136(sp)                     # 8-byte Folded Reload
	add	s3, a1, a0
	ld	a1, 128(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 496(sp)                     # 8-byte Folded Spill
	ld	a1, 112(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 488(sp)                     # 8-byte Folded Spill
	slli	s2, t2, 2
	lui	a0, 229376
	fmv.w.x	fa5, a0
	sd	a7, 160(sp)                     # 8-byte Folded Spill
	sd	a2, 120(sp)                     # 8-byte Folded Spill
	sd	a3, 152(sp)                     # 8-byte Folded Spill
	bgeu	t3, s1, .LBB0_26
# %bb.20:                               #   in Loop: Header=BB0_19 Depth=2
	sd	zero, 480(sp)                   # 8-byte Folded Spill
	slli	s0, t2, 1
	add	a0, s2, t2
	sd	a0, 448(sp)                     # 8-byte Folded Spill
	slli	a6, t2, 3
	li	a0, 10
	mul	a0, t2, a0
	sd	a0, 432(sp)                     # 8-byte Folded Spill
	li	a0, 11
	sd	t2, 256(sp)                     # 8-byte Folded Spill
	ld	a1, 256(sp)                     # 8-byte Folded Reload
	mul	a0, a1, a0
	sd	a0, 408(sp)                     # 8-byte Folded Spill
	ld	a0, 256(sp)                     # 8-byte Folded Reload
	slli	a5, a0, 4
	li	a0, 13
	ld	a1, 256(sp)                     # 8-byte Folded Reload
	mul	a3, a1, a0
	li	a0, 18
	ld	a1, 256(sp)                     # 8-byte Folded Reload
	mul	t0, a1, a0
	li	a0, 19
	ld	a1, 256(sp)                     # 8-byte Folded Reload
	mul	s1, a1, a0
	li	a0, 20
	ld	a1, 256(sp)                     # 8-byte Folded Reload
	mul	s11, a1, a0
	li	a0, 21
	ld	a1, 256(sp)                     # 8-byte Folded Reload
	mul	s6, a1, a0
	li	a1, 22
	ld	a0, 256(sp)                     # 8-byte Folded Reload
	mul	a0, a0, a1
	sd	a0, 384(sp)                     # 8-byte Folded Spill
	mv	a1, a2
	li	a2, 23
	ld	a0, 256(sp)                     # 8-byte Folded Reload
	mul	a7, a0, a2
	li	a0, 25
	ld	a2, 256(sp)                     # 8-byte Folded Reload
	mul	t1, a2, a0
	li	a0, 26
	ld	a2, 256(sp)                     # 8-byte Folded Reload
	mul	s7, a2, a0
	li	a0, 27
	ld	a2, 256(sp)                     # 8-byte Folded Reload
	mul	s8, a2, a0
	sub	s5, t3, s2
	li	a0, 29
	ld	a2, 256(sp)                     # 8-byte Folded Reload
	mul	s9, a2, a0
	ld	a0, 256(sp)                     # 8-byte Folded Reload
	sub	s4, t3, a0
	ld	s10, 256(sp)                    # 8-byte Folded Reload
	add	s10, s10, s0
	sub	t2, a6, s0
	ld	a0, 256(sp)                     # 8-byte Folded Reload
	mv	a2, t3
	sub	t3, a6, a0
	ld	t4, 256(sp)                     # 8-byte Folded Reload
	add	t4, t4, a6
	sub	t5, a5, s2
	sub	t6, a5, s0
	ld	a0, 256(sp)                     # 8-byte Folded Reload
	sd	s3, 472(sp)                     # 8-byte Folded Spill
	sub	s3, a5, a0
	ld	ra, 256(sp)                     # 8-byte Folded Reload
	sd	a5, 424(sp)                     # 8-byte Folded Spill
	add	ra, ra, a5
	ld	a0, 448(sp)                     # 8-byte Folded Reload
	slli	a0, a0, 2
	sd	a0, 416(sp)                     # 8-byte Folded Spill
	ld	a0, 432(sp)                     # 8-byte Folded Reload
	slli	a0, a0, 2
	sd	a0, 248(sp)                     # 8-byte Folded Spill
	ld	a0, 408(sp)                     # 8-byte Folded Reload
	slli	a0, a0, 2
	sd	a0, 408(sp)                     # 8-byte Folded Spill
	slli	a3, a3, 2
	sd	a3, 240(sp)                     # 8-byte Folded Spill
	slli	t0, t0, 2
	sd	t0, 400(sp)                     # 8-byte Folded Spill
	slli	s1, s1, 2
	sd	s1, 232(sp)                     # 8-byte Folded Spill
	slli	s11, s11, 2
	sd	s11, 392(sp)                    # 8-byte Folded Spill
	slli	s6, s6, 2
	sd	s6, 224(sp)                     # 8-byte Folded Spill
	ld	a0, 384(sp)                     # 8-byte Folded Reload
	slli	a0, a0, 2
	sd	a0, 384(sp)                     # 8-byte Folded Spill
	slli	a7, a7, 2
	sd	a7, 216(sp)                     # 8-byte Folded Spill
	slli	t1, t1, 2
	sd	t1, 376(sp)                     # 8-byte Folded Spill
	slli	s7, s7, 2
	sd	s7, 208(sp)                     # 8-byte Folded Spill
	slli	s8, s8, 2
	sd	s8, 368(sp)                     # 8-byte Folded Spill
	slli	s5, s5, 2
	sd	s5, 360(sp)                     # 8-byte Folded Spill
	ld	s5, 456(sp)                     # 8-byte Folded Reload
	slli	s9, s9, 2
	sd	s9, 352(sp)                     # 8-byte Folded Spill
	slli	s4, s4, 2
	sd	s4, 200(sp)                     # 8-byte Folded Spill
	slli	s10, s10, 2
	sd	s10, 344(sp)                    # 8-byte Folded Spill
	slli	t2, t2, 2
	sd	t2, 192(sp)                     # 8-byte Folded Spill
	slli	t3, t3, 2
	sd	t3, 336(sp)                     # 8-byte Folded Spill
	slli	t4, t4, 2
	sd	t4, 184(sp)                     # 8-byte Folded Spill
	slli	t5, t5, 2
	sd	t5, 328(sp)                     # 8-byte Folded Spill
	slli	t6, t6, 2
	sd	t6, 176(sp)                     # 8-byte Folded Spill
	slli	s3, s3, 2
	sd	s3, 320(sp)                     # 8-byte Folded Spill
	slli	ra, ra, 2
	sd	ra, 168(sp)                     # 8-byte Folded Spill
	sd	a6, 432(sp)                     # 8-byte Folded Spill
	sub	a5, a2, a6
	slli	a5, a5, 2
	sd	a5, 312(sp)                     # 8-byte Folded Spill
	ld	a5, 480(sp)                     # 8-byte Folded Reload
	sd	a2, 448(sp)                     # 8-byte Folded Spill
	sub	a0, a2, s0
	slli	a0, a0, 2
	sd	a0, 304(sp)                     # 8-byte Folded Spill
	ld	s11, 256(sp)                    # 8-byte Folded Reload
	slli	s11, s11, 7
	ld	a7, 160(sp)                     # 8-byte Folded Reload
	add	a7, a7, s11
	add	t0, a1, s11
	sd	s11, 296(sp)                    # 8-byte Folded Spill
	ld	s3, 152(sp)                     # 8-byte Folded Reload
	add	s3, s3, s11
	sd	s0, 440(sp)                     # 8-byte Folded Spill
	j	.LBB0_22
.LBB0_21:                               #   in Loop: Header=BB0_22 Depth=3
	addi	a5, a5, 1
	lui	a0, 32
	ld	a7, 280(sp)                     # 8-byte Folded Reload
	add	a7, a7, a0
	ld	t0, 272(sp)                     # 8-byte Folded Reload
	add	t0, t0, a0
	ld	s3, 264(sp)                     # 8-byte Folded Reload
	add	s3, s3, a0
	li	a0, 32
	beq	a5, a0, .LBB0_18
.LBB0_22:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_25 Depth 4
	li	s9, 0
	li	a2, 0
	sd	s3, 264(sp)                     # 8-byte Folded Spill
	mv	t1, s3
	sd	t0, 272(sp)                     # 8-byte Folded Spill
	sd	a7, 280(sp)                     # 8-byte Folded Spill
	ld	s10, 248(sp)                    # 8-byte Folded Reload
	ld	t2, 240(sp)                     # 8-byte Folded Reload
	ld	t4, 232(sp)                     # 8-byte Folded Reload
	ld	t6, 224(sp)                     # 8-byte Folded Reload
	ld	s7, 216(sp)                     # 8-byte Folded Reload
	ld	s11, 208(sp)                    # 8-byte Folded Reload
	ld	t3, 200(sp)                     # 8-byte Folded Reload
	ld	t5, 192(sp)                     # 8-byte Folded Reload
	ld	s4, 184(sp)                     # 8-byte Folded Reload
	ld	s8, 176(sp)                     # 8-byte Folded Reload
	ld	ra, 168(sp)                     # 8-byte Folded Reload
	sd	a5, 480(sp)                     # 8-byte Folded Spill
.LBB0_23:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_22 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	slli	a1, a5, 17
	ld	a5, 464(sp)                     # 8-byte Folded Reload
	slli	a5, a5, 12
	slli	a3, a2, 2
	slli	s3, s0, 2
	add	s0, a4, a1
	add	a2, a5, a3
	ld	s1, 504(sp)                     # 8-byte Folded Reload
	add	s1, s1, a1
	add	a4, a5, a3
	add	s0, s0, a2
	add	s1, s1, a4
	#APP
	vle32.v	v0, (s0)
	vle32.v	v1, (s1)

	#NO_APP
	add	a2, s0, s2
	add	a4, s1, s2
	#APP
	vle32.v	v2, (a2)
	vle32.v	v3, (a4)

	#NO_APP
	add	a2, s0, s3
	add	a4, s1, s3
	#APP
	vle32.v	v4, (a2)
	vle32.v	v5, (a4)

	#NO_APP
	ld	a6, 344(sp)                     # 8-byte Folded Reload
	add	a2, s0, a6
	add	a4, s1, a6
	#APP
	vle32.v	v6, (a2)
	vle32.v	v7, (a4)

	#NO_APP
	slli	a4, s2, 2
	add	a1, a1, s5
	add	a2, a5, a3
	ld	a3, 472(sp)                     # 8-byte Folded Reload
	flw	fa4, 0(a3)
	ld	a3, 496(sp)                     # 8-byte Folded Reload
	flw	fa3, 0(a3)
	ld	a3, 488(sp)                     # 8-byte Folded Reload
	flw	fa2, 0(a3)
	add	a2, a2, a1
	add	a1, a2, s2
	add	a3, s0, a4
	#APP
	vfmul.vf	v1, v1, fa3
	vfadd.vf	v1, v1, fa4
	vfmul.vf	v1, v1, fa5
	vfsub.vv	v0, v0, v1
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (a2)

	#NO_APP
	#APP
	vfmul.vf	v3, v3, fa3
	vfadd.vf	v3, v3, fa4
	vfmul.vf	v3, v3, fa5
	vfsub.vv	v2, v2, v3
	vfmul.vf	v2, v2, fa2
	vse32.v	v2, (a1)

	#NO_APP
	add	a1, s1, a4
	#APP
	vle32.v	v0, (a3)
	vle32.v	v1, (a1)

	#NO_APP
	ld	a0, 416(sp)                     # 8-byte Folded Reload
	add	a1, s0, a0
	add	a3, s1, a0
	#APP
	vle32.v	v2, (a1)
	vle32.v	v3, (a3)

	#NO_APP
	add	s3, s3, a2
	add	a1, a2, a6
	#APP
	vfmul.vf	v5, v5, fa3
	vfadd.vf	v5, v5, fa4
	vfmul.vf	v5, v5, fa5
	vfsub.vv	v4, v4, v5
	vfmul.vf	v4, v4, fa2
	vse32.v	v4, (s3)

	#NO_APP
	add	a3, s0, t5
	#APP
	vfmul.vf	v7, v7, fa3
	vfadd.vf	v7, v7, fa4
	vfmul.vf	v7, v7, fa5
	vfsub.vv	v6, v6, v7
	vfmul.vf	v6, v6, fa2
	vse32.v	v6, (a1)

	#NO_APP
	add	a1, s1, t5
	#APP
	vle32.v	v4, (a3)
	vle32.v	v5, (a1)

	#NO_APP
	ld	a5, 336(sp)                     # 8-byte Folded Reload
	add	a3, s0, a5
	add	a1, s1, a5
	#APP
	vle32.v	v6, (a3)
	vle32.v	v7, (a1)

	#NO_APP
	ld	a1, 432(sp)                     # 8-byte Folded Reload
	slli	a1, a1, 2
	add	a4, a4, a2
	add	a0, a0, a2
	#APP
	vfmul.vf	v1, v1, fa3
	vfadd.vf	v1, v1, fa4
	vfmul.vf	v1, v1, fa5
	vfsub.vv	v0, v0, v1
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (a4)

	#NO_APP
	add	a3, s0, a1
	#APP
	vfmul.vf	v3, v3, fa3
	vfadd.vf	v3, v3, fa4
	vfmul.vf	v3, v3, fa5
	vfsub.vv	v2, v2, v3
	vfmul.vf	v2, v2, fa2
	vse32.v	v2, (a0)

	#NO_APP
	add	a0, s1, a1
	#APP
	vle32.v	v0, (a3)
	vle32.v	v1, (a0)

	#NO_APP
	add	a0, s0, s4
	add	a3, s1, s4
	#APP
	vle32.v	v2, (a0)
	vle32.v	v3, (a3)

	#NO_APP
	add	a0, a2, t5
	add	a3, a2, a5
	#APP
	vfmul.vf	v5, v5, fa3
	vfadd.vf	v5, v5, fa4
	vfmul.vf	v5, v5, fa5
	vfsub.vv	v4, v4, v5
	vfmul.vf	v4, v4, fa2
	vse32.v	v4, (a0)

	#NO_APP
	add	a0, s0, s10
	#APP
	vfmul.vf	v7, v7, fa3
	vfadd.vf	v7, v7, fa4
	vfmul.vf	v7, v7, fa5
	vfsub.vv	v6, v6, v7
	vfmul.vf	v6, v6, fa2
	vse32.v	v6, (a3)

	#NO_APP
	add	a3, s1, s10
	#APP
	vle32.v	v4, (a0)
	vle32.v	v5, (a3)

	#NO_APP
	ld	a4, 408(sp)                     # 8-byte Folded Reload
	add	a0, s0, a4
	add	a3, s1, a4
	#APP
	vle32.v	v6, (a0)
	vle32.v	v7, (a3)

	#NO_APP
	ld	s5, 424(sp)                     # 8-byte Folded Reload
	slli	s5, s5, 2
	add	a1, a1, a2
	add	a0, a2, s4
	#APP
	vfmul.vf	v1, v1, fa3
	vfadd.vf	v1, v1, fa4
	vfmul.vf	v1, v1, fa5
	vfsub.vv	v0, v0, v1
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (a1)

	#NO_APP
	ld	a3, 328(sp)                     # 8-byte Folded Reload
	add	a1, s0, a3
	#APP
	vfmul.vf	v3, v3, fa3
	vfadd.vf	v3, v3, fa4
	vfmul.vf	v3, v3, fa5
	vfsub.vv	v2, v2, v3
	vfmul.vf	v2, v2, fa2
	vse32.v	v2, (a0)

	#NO_APP
	add	a0, s1, a3
	#APP
	vle32.v	v0, (a1)
	vle32.v	v1, (a0)

	#NO_APP
	add	a0, s0, t2
	add	a1, s1, t2
	#APP
	vle32.v	v2, (a0)
	vle32.v	v3, (a1)

	#NO_APP
	add	a0, a2, s10
	add	a1, a2, a4
	#APP
	vfmul.vf	v5, v5, fa3
	vfadd.vf	v5, v5, fa4
	vfmul.vf	v5, v5, fa5
	vfsub.vv	v4, v4, v5
	vfmul.vf	v4, v4, fa2
	vse32.v	v4, (a0)

	#NO_APP
	add	a0, s0, s8
	#APP
	vfmul.vf	v7, v7, fa3
	vfadd.vf	v7, v7, fa4
	vfmul.vf	v7, v7, fa5
	vfsub.vv	v6, v6, v7
	vfmul.vf	v6, v6, fa2
	vse32.v	v6, (a1)

	#NO_APP
	add	a1, s1, s8
	#APP
	vle32.v	v4, (a0)
	vle32.v	v5, (a1)

	#NO_APP
	ld	a4, 320(sp)                     # 8-byte Folded Reload
	add	a0, s0, a4
	add	a1, s1, a4
	#APP
	vle32.v	v6, (a0)
	vle32.v	v7, (a1)

	#NO_APP
	add	a0, a2, a3
	add	a1, a2, t2
	#APP
	vfmul.vf	v1, v1, fa3
	vfadd.vf	v1, v1, fa4
	vfmul.vf	v1, v1, fa5
	vfsub.vv	v0, v0, v1
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (a0)

	#NO_APP
	add	a0, s0, s5
	#APP
	vfmul.vf	v3, v3, fa3
	vfadd.vf	v3, v3, fa4
	vfmul.vf	v3, v3, fa5
	vfsub.vv	v2, v2, v3
	vfmul.vf	v2, v2, fa2
	vse32.v	v2, (a1)

	#NO_APP
	add	a1, s1, s5
	#APP
	vle32.v	v0, (a0)
	vle32.v	v1, (a1)

	#NO_APP
	add	a0, s0, ra
	add	a1, s1, ra
	#APP
	vle32.v	v2, (a0)
	vle32.v	v3, (a1)

	#NO_APP
	add	a0, a2, s8
	add	a1, a2, a4
	#APP
	vfmul.vf	v5, v5, fa3
	vfadd.vf	v5, v5, fa4
	vfmul.vf	v5, v5, fa5
	vfsub.vv	v4, v4, v5
	vfmul.vf	v4, v4, fa2
	vse32.v	v4, (a0)

	#NO_APP
	ld	a5, 400(sp)                     # 8-byte Folded Reload
	add	a0, s0, a5
	#APP
	vfmul.vf	v7, v7, fa3
	vfadd.vf	v7, v7, fa4
	vfmul.vf	v7, v7, fa5
	vfsub.vv	v6, v6, v7
	vfmul.vf	v6, v6, fa2
	vse32.v	v6, (a1)

	#NO_APP
	add	a1, s1, a5
	#APP
	vle32.v	v4, (a0)
	vle32.v	v5, (a1)

	#NO_APP
	add	a0, s0, t4
	add	a1, s1, t4
	#APP
	vle32.v	v6, (a0)
	vle32.v	v7, (a1)

	#NO_APP
	mv	a6, a7
	mv	s6, t0
	mv	s3, t1
	ld	t0, 448(sp)                     # 8-byte Folded Reload
	add	s9, s9, t0
	add	s5, s5, a2
	add	a0, a2, ra
	#APP
	vfmul.vf	v1, v1, fa3
	vfadd.vf	v1, v1, fa4
	vfmul.vf	v1, v1, fa5
	vfsub.vv	v0, v0, v1
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (s5)

	#NO_APP
	ld	s5, 456(sp)                     # 8-byte Folded Reload
	ld	a4, 512(sp)                     # 8-byte Folded Reload
	ld	a1, 392(sp)                     # 8-byte Folded Reload
	add	a3, s0, a1
	#APP
	vfmul.vf	v3, v3, fa3
	vfadd.vf	v3, v3, fa4
	vfmul.vf	v3, v3, fa5
	vfsub.vv	v2, v2, v3
	vfmul.vf	v2, v2, fa2
	vse32.v	v2, (a0)

	#NO_APP
	add	a0, s1, a1
	#APP
	vle32.v	v0, (a3)
	vle32.v	v1, (a0)

	#NO_APP
	add	a0, s0, t6
	add	a3, s1, t6
	#APP
	vle32.v	v2, (a0)
	vle32.v	v3, (a3)

	#NO_APP
	add	a0, a2, a5
	add	a3, a2, t4
	#APP
	vfmul.vf	v5, v5, fa3
	vfadd.vf	v5, v5, fa4
	vfmul.vf	v5, v5, fa5
	vfsub.vv	v4, v4, v5
	vfmul.vf	v4, v4, fa2
	vse32.v	v4, (a0)

	#NO_APP
	ld	a5, 384(sp)                     # 8-byte Folded Reload
	add	a0, s0, a5
	#APP
	vfmul.vf	v7, v7, fa3
	vfadd.vf	v7, v7, fa4
	vfmul.vf	v7, v7, fa5
	vfsub.vv	v6, v6, v7
	vfmul.vf	v6, v6, fa2
	vse32.v	v6, (a3)

	#NO_APP
	add	a3, s1, a5
	#APP
	vle32.v	v4, (a0)
	vle32.v	v5, (a3)

	#NO_APP
	add	a0, s0, s7
	add	a3, s1, s7
	#APP
	vle32.v	v6, (a0)
	vle32.v	v7, (a3)

	#NO_APP
	add	a0, a2, a1
	add	a3, a2, t6
	#APP
	vfmul.vf	v1, v1, fa3
	vfadd.vf	v1, v1, fa4
	vfmul.vf	v1, v1, fa5
	vfsub.vv	v0, v0, v1
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (a0)

	#NO_APP
	ld	a0, 312(sp)                     # 8-byte Folded Reload
	add	a1, s0, a0
	#APP
	vfmul.vf	v3, v3, fa3
	vfadd.vf	v3, v3, fa4
	vfmul.vf	v3, v3, fa5
	vfsub.vv	v2, v2, v3
	vfmul.vf	v2, v2, fa2
	vse32.v	v2, (a3)

	#NO_APP
	add	a3, s1, a0
	#APP
	vle32.v	v0, (a1)
	vle32.v	v1, (a3)

	#NO_APP
	ld	a1, 376(sp)                     # 8-byte Folded Reload
	add	a7, s0, a1
	add	a3, s1, a1
	#APP
	vle32.v	v2, (a7)
	vle32.v	v3, (a3)

	#NO_APP
	add	a5, a5, a2
	add	a3, a2, s7
	#APP
	vfmul.vf	v5, v5, fa3
	vfadd.vf	v5, v5, fa4
	vfmul.vf	v5, v5, fa5
	vfsub.vv	v4, v4, v5
	vfmul.vf	v4, v4, fa2
	vse32.v	v4, (a5)

	#NO_APP
	add	a5, s0, s11
	#APP
	vfmul.vf	v7, v7, fa3
	vfadd.vf	v7, v7, fa4
	vfmul.vf	v7, v7, fa5
	vfsub.vv	v6, v6, v7
	vfmul.vf	v6, v6, fa2
	vse32.v	v6, (a3)

	#NO_APP
	add	a3, s1, s11
	#APP
	vle32.v	v4, (a5)
	vle32.v	v5, (a3)

	#NO_APP
	ld	a5, 368(sp)                     # 8-byte Folded Reload
	add	a7, s0, a5
	add	a3, s1, a5
	#APP
	vle32.v	v6, (a7)
	vle32.v	v7, (a3)

	#NO_APP
	add	a0, a0, a2
	add	a3, a2, a1
	#APP
	vfmul.vf	v1, v1, fa3
	vfadd.vf	v1, v1, fa4
	vfmul.vf	v1, v1, fa5
	vfsub.vv	v0, v0, v1
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (a0)

	#NO_APP
	ld	a1, 360(sp)                     # 8-byte Folded Reload
	add	a0, s0, a1
	#APP
	vfmul.vf	v3, v3, fa3
	vfadd.vf	v3, v3, fa4
	vfmul.vf	v3, v3, fa5
	vfsub.vv	v2, v2, v3
	vfmul.vf	v2, v2, fa2
	vse32.v	v2, (a3)

	#NO_APP
	add	a3, s1, a1
	#APP
	vle32.v	v0, (a0)
	vle32.v	v1, (a3)

	#NO_APP
	ld	a0, 352(sp)                     # 8-byte Folded Reload
	add	a7, s0, a0
	add	a3, s1, a0
	#APP
	vle32.v	v2, (a7)
	vle32.v	v3, (a3)

	#NO_APP
	add	a3, a2, s11
	add	a5, a5, a2
	#APP
	vfmul.vf	v5, v5, fa3
	vfadd.vf	v5, v5, fa4
	vfmul.vf	v5, v5, fa5
	vfsub.vv	v4, v4, v5
	vfmul.vf	v4, v4, fa2
	vse32.v	v4, (a3)

	#NO_APP
	ld	a3, 304(sp)                     # 8-byte Folded Reload
	add	a7, s0, a3
	#APP
	vfmul.vf	v7, v7, fa3
	vfadd.vf	v7, v7, fa4
	vfmul.vf	v7, v7, fa5
	vfsub.vv	v6, v6, v7
	vfmul.vf	v6, v6, fa2
	vse32.v	v6, (a5)

	#NO_APP
	add	a5, s1, a3
	add	s0, s0, t3
	add	s1, s1, t3
	#APP
	vle32.v	v4, (a7)
	vle32.v	v5, (a5)

	#NO_APP
	add	a1, a1, a2
	add	a0, a0, a2
	#APP
	vle32.v	v6, (s0)
	vle32.v	v7, (s1)

	#NO_APP
	ld	s0, 440(sp)                     # 8-byte Folded Reload
	add	a5, a2, a3
	add	a2, a2, t3
	#APP
	vfmul.vf	v1, v1, fa3
	vfadd.vf	v1, v1, fa4
	vfmul.vf	v1, v1, fa5
	vfsub.vv	v0, v0, v1
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (a1)

	#NO_APP
	#APP
	vfmul.vf	v3, v3, fa3
	vfadd.vf	v3, v3, fa4
	vfmul.vf	v3, v3, fa5
	vfsub.vv	v2, v2, v3
	vfmul.vf	v2, v2, fa2
	vse32.v	v2, (a0)

	#NO_APP
	#APP
	vfmul.vf	v5, v5, fa3
	vfadd.vf	v5, v5, fa4
	vfmul.vf	v5, v5, fa5
	vfsub.vv	v4, v4, v5
	vfmul.vf	v4, v4, fa2
	vse32.v	v4, (a5)

	#NO_APP
	ld	a5, 480(sp)                     # 8-byte Folded Reload
	#APP
	vfmul.vf	v7, v7, fa3
	vfadd.vf	v7, v7, fa4
	vfmul.vf	v7, v7, fa5
	vfsub.vv	v6, v6, v7
	vfmul.vf	v6, v6, fa2
	vse32.v	v6, (a2)

	#NO_APP
	add	a0, t0, s9
	ld	t1, 296(sp)                     # 8-byte Folded Reload
	add	a7, a6, t1
	add	t0, s6, t1
	add	t1, t1, s3
	mv	a2, s9
	li	a1, 1025
	bltu	a0, a1, .LBB0_23
# %bb.24:                               #   in Loop: Header=BB0_22 Depth=3
	li	a7, 1024
	li	a2, 1023
	ld	a3, 256(sp)                     # 8-byte Folded Reload
	ld	t1, 472(sp)                     # 8-byte Folded Reload
	ld	a0, 488(sp)                     # 8-byte Folded Reload
	ld	s1, 496(sp)                     # 8-byte Folded Reload
	bltu	a2, s9, .LBB0_21
.LBB0_25:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_22 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s3)
	vle32.v	v1, (s6)

	#NO_APP
	flw	fa4, 0(t1)
	flw	fa3, 0(s1)
	flw	fa2, 0(a0)
	#APP
	vfmul.vf	v1, v1, fa3
	vfadd.vf	v1, v1, fa4
	vfmul.vf	v1, v1, fa5
	vfsub.vv	v0, v0, v1
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (a6)

	#NO_APP
	add	s9, s9, a3
	add	a6, a6, s2
	add	s6, s6, s2
	add	s3, s3, s2
	bltu	s9, a7, .LBB0_25
	j	.LBB0_21
.LBB0_26:                               #   in Loop: Header=BB0_19 Depth=2
	li	a6, 0
	mv	t0, a2
	mv	t1, a3
.LBB0_27:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_28 Depth 4
	li	a5, 0
	mv	a1, a7
	mv	a2, t0
	mv	a3, t1
	li	s1, 1024
	ld	a0, 496(sp)                     # 8-byte Folded Reload
	ld	s0, 488(sp)                     # 8-byte Folded Reload
.LBB0_28:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_27 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a3)
	vle32.v	v1, (a2)

	#NO_APP
	flw	fa4, 0(s3)
	flw	fa3, 0(a0)
	flw	fa2, 0(s0)
	#APP
	vfmul.vf	v1, v1, fa3
	vfadd.vf	v1, v1, fa4
	vfmul.vf	v1, v1, fa5
	vfsub.vv	v0, v0, v1
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (a1)

	#NO_APP
	add	a5, a5, t2
	add	a3, a3, s2
	add	a2, a2, s2
	add	a1, a1, s2
	bltu	a5, s1, .LBB0_28
# %bb.29:                               #   in Loop: Header=BB0_27 Depth=3
	addi	a6, a6, 1
	lui	a1, 32
	add	t1, t1, a1
	add	t0, t0, a1
	add	a7, a7, a1
	li	a1, 32
	bne	a6, a1, .LBB0_27
	j	.LBB0_18
.LBB0_30:
	ld	ra, 616(sp)                     # 8-byte Folded Reload
	ld	s0, 608(sp)                     # 8-byte Folded Reload
	ld	s1, 600(sp)                     # 8-byte Folded Reload
	ld	s2, 592(sp)                     # 8-byte Folded Reload
	ld	s3, 584(sp)                     # 8-byte Folded Reload
	ld	s4, 576(sp)                     # 8-byte Folded Reload
	ld	s5, 568(sp)                     # 8-byte Folded Reload
	ld	s6, 560(sp)                     # 8-byte Folded Reload
	ld	s7, 552(sp)                     # 8-byte Folded Reload
	ld	s8, 544(sp)                     # 8-byte Folded Reload
	ld	s9, 536(sp)                     # 8-byte Folded Reload
	ld	s10, 528(sp)                    # 8-byte Folded Reload
	ld	s11, 520(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 624
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
