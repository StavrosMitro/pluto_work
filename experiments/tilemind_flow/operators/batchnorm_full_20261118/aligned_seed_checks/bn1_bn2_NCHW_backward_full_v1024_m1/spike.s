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
	addi	sp, sp, -608
	sd	ra, 600(sp)                     # 8-byte Folded Spill
	sd	s0, 592(sp)                     # 8-byte Folded Spill
	sd	s1, 584(sp)                     # 8-byte Folded Spill
	sd	s2, 576(sp)                     # 8-byte Folded Spill
	sd	s3, 568(sp)                     # 8-byte Folded Spill
	sd	s4, 560(sp)                     # 8-byte Folded Spill
	sd	s5, 552(sp)                     # 8-byte Folded Spill
	sd	s6, 544(sp)                     # 8-byte Folded Spill
	sd	s7, 536(sp)                     # 8-byte Folded Spill
	sd	s8, 528(sp)                     # 8-byte Folded Spill
	sd	s9, 520(sp)                     # 8-byte Folded Spill
	sd	s10, 512(sp)                    # 8-byte Folded Spill
	sd	s11, 504(sp)                    # 8-byte Folded Spill
	sd	a7, 136(sp)                     # 8-byte Folded Spill
	sd	a6, 88(sp)                      # 8-byte Folded Spill
	sd	a5, 80(sp)                      # 8-byte Folded Spill
	sd	a3, 64(sp)                      # 8-byte Folded Spill
	sd	a2, 72(sp)                      # 8-byte Folded Spill
	sd	a1, 488(sp)                     # 8-byte Folded Spill
	mv	t6, a0
	sd	a0, 256(sp)                     # 8-byte Folded Spill
	li	a3, 0
	li	a7, 0
	li	a6, 0
	li	a5, 2
	sd	a5, 144(sp)                     # 8-byte Folded Spill
	ld	a5, 624(sp)
	ld	t2, 616(sp)
	ld	s1, 608(sp)
	sd	s1, 128(sp)                     # 8-byte Folded Spill
	li	ra, 1024
	fmv.w.x	fa5, zero
	li	s1, 1025
	lui	t1, 32
	li	t4, 32
	sd	t2, 56(sp)                      # 8-byte Folded Spill
	sd	a5, 96(sp)                      # 8-byte Folded Spill
	sd	a5, 48(sp)                      # 8-byte Folded Spill
	mv	a5, a4
	mv	a2, a1
	sd	a4, 496(sp)                     # 8-byte Folded Spill
	sd	t2, 440(sp)                     # 8-byte Folded Spill
	j	.LBB0_2
.LBB0_1:                                #   in Loop: Header=BB0_2 Depth=1
	ld	t0, 0(sp)                       # 8-byte Folded Reload
	addiw	a6, t0, 2
	ld	a7, 40(sp)                      # 8-byte Folded Reload
	addi	a7, a7, 2
	ld	a0, 144(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 2
	sd	a0, 144(sp)                     # 8-byte Folded Spill
	lui	a0, 2
	ld	t6, 8(sp)                       # 8-byte Folded Reload
	add	t6, t6, a0
	ld	a2, 24(sp)                      # 8-byte Folded Reload
	add	a2, a2, a0
	ld	a5, 32(sp)                      # 8-byte Folded Reload
	add	a5, a5, a0
	ld	a1, 48(sp)                      # 8-byte Folded Reload
	addi	a1, a1, 8
	sd	a1, 48(sp)                      # 8-byte Folded Spill
	ld	a1, 64(sp)                      # 8-byte Folded Reload
	addi	a1, a1, 8
	sd	a1, 64(sp)                      # 8-byte Folded Spill
	ld	a3, 16(sp)                      # 8-byte Folded Reload
	addi	a3, a3, 1
	ld	a1, 56(sp)                      # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 56(sp)                      # 8-byte Folded Spill
	li	a0, 29
	bgeu	a0, t0, .LBB0_2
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
	sd	a6, 0(sp)                       # 8-byte Folded Spill
	sd	a3, 16(sp)                      # 8-byte Folded Spill
	slli	a0, a3, 3
	ld	a1, 96(sp)                      # 8-byte Folded Reload
	add	a0, a0, a1
	addi	a0, a0, 8
	sd	a0, 160(sp)                     # 8-byte Folded Spill
	sd	a5, 32(sp)                      # 8-byte Folded Spill
	mv	t0, a5
	sd	a2, 24(sp)                      # 8-byte Folded Spill
	mv	a3, a2
	sd	t6, 8(sp)                       # 8-byte Folded Spill
	sd	a7, 40(sp)                      # 8-byte Folded Spill
	mv	s0, a7
	j	.LBB0_4
.LBB0_3:                                #   in Loop: Header=BB0_4 Depth=2
	#APP
	vfmv.f.s	fa4, v28
	vfmv.f.s	fa3, v29
	vfmv.f.s	fa2, v30
	vfmv.f.s	fa1, v31

	#NO_APP
	ld	a0, 80(sp)                      # 8-byte Folded Reload
	ld	a2, 168(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	fsw	fa4, 0(a0)
	ld	a0, 88(sp)                      # 8-byte Folded Reload
	add	a0, a0, a2
	fsw	fa3, 0(a0)
	ld	a0, 136(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	ld	a1, 128(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	addi	s0, s0, 1
	lui	a2, 1
	ld	t6, 176(sp)                     # 8-byte Folded Reload
	add	t6, t6, a2
	ld	a3, 184(sp)                     # 8-byte Folded Reload
	add	a3, a3, a2
	fsw	fa2, 0(a0)
	fsw	fa1, 0(a1)
	ld	t0, 192(sp)                     # 8-byte Folded Reload
	add	t0, t0, a2
	ld	a0, 144(sp)                     # 8-byte Folded Reload
	beq	s0, a0, .LBB0_15
.LBB0_4:                                #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_12 Depth 3
                                        #         Child Loop BB0_13 Depth 4
                                        #       Child Loop BB0_7 Depth 3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	#APP
	vsetvli	s2, ra, e32, m1, ta, ma
	#NO_APP
	#APP
	vfmv.s.f	v28, fa5
	vfmv.s.f	v29, fa5
	vfmv.s.f	v30, fa5
	vfmv.s.f	v31, fa5

	#NO_APP
	slli	s3, s2, 5
	slli	a1, s0, 2
	ld	a0, 72(sp)                      # 8-byte Folded Reload
	sd	a1, 168(sp)                     # 8-byte Folded Spill
	add	t5, a0, a1
	slli	a6, s2, 2
	sd	t0, 192(sp)                     # 8-byte Folded Spill
	sd	a3, 184(sp)                     # 8-byte Folded Spill
	sd	t6, 176(sp)                     # 8-byte Folded Spill
	bgeu	s3, s1, .LBB0_11
# %bb.5:                                #   in Loop: Header=BB0_4 Depth=2
	sd	zero, 280(sp)                   # 8-byte Folded Spill
	slli	a5, s2, 1
	add	a0, a6, s2
	sd	a0, 464(sp)                     # 8-byte Folded Spill
	slli	t1, s2, 3
	li	a0, 10
	mul	a0, s2, a0
	sd	a0, 456(sp)                     # 8-byte Folded Spill
	li	a0, 11
	mul	a0, s2, a0
	sd	a0, 424(sp)                     # 8-byte Folded Spill
	slli	a4, s2, 4
	li	a0, 13
	mul	ra, s2, a0
	li	a0, 18
	mul	t0, s2, a0
	li	a0, 19
	mul	s8, s2, a0
	li	a0, 20
	mul	a7, s2, a0
	li	a0, 21
	mul	a3, s2, a0
	li	a1, 22
	mul	a1, s2, a1
	li	a2, 23
	mul	a2, s2, a2
	li	s1, 25
	mul	s11, s2, s1
	li	s1, 26
	mul	t2, s2, s1
	li	s1, 27
	mul	t3, s2, s1
	sub	t4, s3, a6
	li	s1, 29
	sd	t5, 480(sp)                     # 8-byte Folded Spill
	mul	s6, s2, s1
	sub	t5, s3, s2
	add	s9, a5, s2
	sub	s1, t1, a5
	sd	s0, 472(sp)                     # 8-byte Folded Spill
	sd	s2, 248(sp)                     # 8-byte Folded Spill
	ld	s0, 248(sp)                     # 8-byte Folded Reload
	sub	s2, t1, s0
	ld	s10, 248(sp)                    # 8-byte Folded Reload
	add	s10, s10, t1
	mv	a0, s3
	sub	s3, a4, a6
	sub	s7, a4, a5
	ld	s0, 248(sp)                     # 8-byte Folded Reload
	sub	s4, a4, s0
	ld	s5, 248(sp)                     # 8-byte Folded Reload
	sd	a4, 448(sp)                     # 8-byte Folded Spill
	add	s5, s5, a4
	ld	a4, 464(sp)                     # 8-byte Folded Reload
	slli	a4, a4, 2
	sd	a4, 432(sp)                     # 8-byte Folded Spill
	ld	a4, 456(sp)                     # 8-byte Folded Reload
	slli	a4, a4, 2
	sd	a4, 240(sp)                     # 8-byte Folded Spill
	ld	a4, 424(sp)                     # 8-byte Folded Reload
	slli	a4, a4, 2
	sd	a4, 424(sp)                     # 8-byte Folded Spill
	slli	ra, ra, 2
	sd	ra, 232(sp)                     # 8-byte Folded Spill
	slli	t0, t0, 2
	sd	t0, 416(sp)                     # 8-byte Folded Spill
	slli	s8, s8, 2
	sd	s8, 224(sp)                     # 8-byte Folded Spill
	slli	a7, a7, 2
	sd	a7, 408(sp)                     # 8-byte Folded Spill
	slli	a4, a3, 2
	sd	a4, 216(sp)                     # 8-byte Folded Spill
	slli	a1, a1, 2
	sd	a1, 400(sp)                     # 8-byte Folded Spill
	slli	a2, a2, 2
	sd	a2, 392(sp)                     # 8-byte Folded Spill
	slli	s11, s11, 2
	sd	s11, 384(sp)                    # 8-byte Folded Spill
	slli	t2, t2, 2
	sd	t2, 376(sp)                     # 8-byte Folded Spill
	slli	t3, t3, 2
	sd	t3, 368(sp)                     # 8-byte Folded Spill
	slli	t4, t4, 2
	sd	t4, 208(sp)                     # 8-byte Folded Spill
	slli	s6, s6, 2
	sd	s6, 360(sp)                     # 8-byte Folded Spill
	slli	t5, t5, 2
	slli	s9, s9, 2
	sd	s9, 200(sp)                     # 8-byte Folded Spill
	slli	s1, s1, 2
	sd	s1, 352(sp)                     # 8-byte Folded Spill
	slli	s2, s2, 2
	sd	s2, 344(sp)                     # 8-byte Folded Spill
	ld	s0, 472(sp)                     # 8-byte Folded Reload
	slli	s10, s10, 2
	sd	s10, 336(sp)                    # 8-byte Folded Spill
	slli	s3, s3, 2
	sd	s3, 328(sp)                     # 8-byte Folded Spill
	slli	s7, s7, 2
	sd	s7, 320(sp)                     # 8-byte Folded Spill
	slli	s4, s4, 2
	sd	s4, 312(sp)                     # 8-byte Folded Spill
	slli	s5, s5, 2
	sd	s5, 304(sp)                     # 8-byte Folded Spill
	sd	t1, 456(sp)                     # 8-byte Folded Spill
	sub	s4, a0, t1
	slli	s4, s4, 2
	sd	s4, 296(sp)                     # 8-byte Folded Spill
	sd	a0, 464(sp)                     # 8-byte Folded Spill
	mv	t2, a5
	sub	s8, a0, a5
	ld	a4, 280(sp)                     # 8-byte Folded Reload
	slli	a7, s8, 2
	ld	s9, 248(sp)                     # 8-byte Folded Reload
	slli	a3, s9, 7
	ld	a1, 192(sp)                     # 8-byte Folded Reload
	add	a1, a1, a3
	ld	s9, 184(sp)                     # 8-byte Folded Reload
	add	s9, s9, a3
	add	s6, t6, a3
	sd	a3, 288(sp)                     # 8-byte Folded Spill
	j	.LBB0_7
.LBB0_6:                                #   in Loop: Header=BB0_7 Depth=3
	addi	a4, a4, 1
	lui	t1, 32
	ld	a1, 280(sp)                     # 8-byte Folded Reload
	add	a1, a1, t1
	ld	s9, 272(sp)                     # 8-byte Folded Reload
	add	s9, s9, t1
	ld	s6, 264(sp)                     # 8-byte Folded Reload
	add	s6, s6, t1
	li	t4, 32
	beq	a4, t4, .LBB0_3
.LBB0_7:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	li	t4, 0
	li	a0, 0
	sd	s6, 264(sp)                     # 8-byte Folded Spill
	sd	s9, 272(sp)                     # 8-byte Folded Spill
	sd	a1, 280(sp)                     # 8-byte Folded Spill
	mv	ra, a1
	ld	s10, 240(sp)                    # 8-byte Folded Reload
	ld	s7, 232(sp)                     # 8-byte Folded Reload
	ld	s3, 224(sp)                     # 8-byte Folded Reload
	ld	s8, 216(sp)                     # 8-byte Folded Reload
	ld	t3, 208(sp)                     # 8-byte Folded Reload
	ld	s4, 200(sp)                     # 8-byte Folded Reload
.LBB0_8:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	slli	a1, a4, 17
	slli	s1, s0, 12
	mv	s0, a4
	slli	a4, a0, 2
	slli	a5, t2, 2
	ld	t0, 256(sp)                     # 8-byte Folded Reload
	add	t0, t0, a1
	add	a0, s1, a4
	ld	t6, 488(sp)                     # 8-byte Folded Reload
	add	t6, t6, a1
	add	a2, s1, a4
	add	t0, t0, a0
	add	t6, t6, a2
	#APP
	vle32.v	v0, (t0)
	vle32.v	v1, (t6)

	#NO_APP
	add	a0, t0, a6
	add	a2, t6, a6
	#APP
	vle32.v	v2, (a0)
	vle32.v	v3, (a2)

	#NO_APP
	add	a0, t0, a5
	add	a2, t6, a5
	#APP
	vle32.v	v4, (a0)
	vle32.v	v5, (a2)

	#NO_APP
	add	a0, t0, s4
	add	a2, t6, s4
	#APP
	vle32.v	v6, (a0)
	vle32.v	v7, (a2)

	#NO_APP
	slli	a0, a6, 2
	ld	a2, 496(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	add	a4, a4, s1
	ld	a2, 480(sp)                     # 8-byte Folded Reload
	flw	fa4, 0(a2)
	add	s2, a1, a4
	mv	a4, s0
	add	a1, s2, a6
	add	a2, t0, a0
	#APP
	vfmul.vv	v8, v1, v0
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa4
	vse32.v	v0, (s2)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v8, v0, v1
	vfredosum.vs	v31, v8, v31

	#NO_APP
	#APP
	vfmul.vv	v8, v3, v2
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v2, v29
	vfmul.vf	v2, v2, fa4
	vse32.v	v2, (a1)
	vfredosum.vs	v30, v2, v30
	vfmul.vv	v8, v2, v3
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	a1, t6, a0
	#APP
	vle32.v	v0, (a2)
	vle32.v	v1, (a1)

	#NO_APP
	ld	s1, 432(sp)                     # 8-byte Folded Reload
	add	a1, t0, s1
	add	a2, t6, s1
	#APP
	vle32.v	v2, (a1)
	vle32.v	v3, (a2)

	#NO_APP
	add	a5, a5, s2
	add	a1, s2, s4
	#APP
	vfmul.vv	v8, v5, v4
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v4, v29
	vfmul.vf	v4, v4, fa4
	vse32.v	v4, (a5)
	vfredosum.vs	v30, v4, v30
	vfmul.vv	v8, v4, v5
	vfredosum.vs	v31, v8, v31

	#NO_APP
	ld	a3, 352(sp)                     # 8-byte Folded Reload
	add	a2, t0, a3
	#APP
	vfmul.vv	v8, v7, v6
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v6, v29
	vfmul.vf	v6, v6, fa4
	vse32.v	v6, (a1)
	vfredosum.vs	v30, v6, v30
	vfmul.vv	v8, v6, v7
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	a1, t6, a3
	#APP
	vle32.v	v4, (a2)
	vle32.v	v5, (a1)

	#NO_APP
	ld	s0, 344(sp)                     # 8-byte Folded Reload
	add	a1, t0, s0
	add	a2, t6, s0
	#APP
	vle32.v	v6, (a1)
	vle32.v	v7, (a2)

	#NO_APP
	ld	a1, 456(sp)                     # 8-byte Folded Reload
	slli	a1, a1, 2
	add	a0, a0, s2
	add	a2, s2, s1
	#APP
	vfmul.vv	v8, v1, v0
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa4
	vse32.v	v0, (a0)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v8, v0, v1
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	a0, t0, a1
	#APP
	vfmul.vv	v8, v3, v2
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v2, v29
	vfmul.vf	v2, v2, fa4
	vse32.v	v2, (a2)
	vfredosum.vs	v30, v2, v30
	vfmul.vv	v8, v2, v3
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	a2, t6, a1
	#APP
	vle32.v	v0, (a0)
	vle32.v	v1, (a2)

	#NO_APP
	ld	a5, 336(sp)                     # 8-byte Folded Reload
	add	a0, t0, a5
	add	a2, t6, a5
	#APP
	vle32.v	v2, (a0)
	vle32.v	v3, (a2)

	#NO_APP
	add	a0, s2, a3
	add	a2, s2, s0
	#APP
	vfmul.vv	v8, v5, v4
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v4, v29
	vfmul.vf	v4, v4, fa4
	vse32.v	v4, (a0)
	vfredosum.vs	v30, v4, v30
	vfmul.vv	v8, v4, v5
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	a0, t0, s10
	#APP
	vfmul.vv	v8, v7, v6
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v6, v29
	vfmul.vf	v6, v6, fa4
	vse32.v	v6, (a2)
	vfredosum.vs	v30, v6, v30
	vfmul.vv	v8, v6, v7
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	a2, t6, s10
	#APP
	vle32.v	v4, (a0)
	vle32.v	v5, (a2)

	#NO_APP
	ld	a3, 424(sp)                     # 8-byte Folded Reload
	add	a0, t0, a3
	add	a2, t6, a3
	#APP
	vle32.v	v6, (a0)
	vle32.v	v7, (a2)

	#NO_APP
	ld	a0, 448(sp)                     # 8-byte Folded Reload
	slli	a0, a0, 2
	add	a1, a1, s2
	add	a2, s2, a5
	#APP
	vfmul.vv	v8, v1, v0
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa4
	vse32.v	v0, (a1)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v8, v0, v1
	vfredosum.vs	v31, v8, v31

	#NO_APP
	ld	a5, 328(sp)                     # 8-byte Folded Reload
	add	a1, t0, a5
	#APP
	vfmul.vv	v8, v3, v2
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v2, v29
	vfmul.vf	v2, v2, fa4
	vse32.v	v2, (a2)
	vfredosum.vs	v30, v2, v30
	vfmul.vv	v8, v2, v3
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	a2, t6, a5
	#APP
	vle32.v	v0, (a1)
	vle32.v	v1, (a2)

	#NO_APP
	add	a1, t0, s7
	add	a2, t6, s7
	#APP
	vle32.v	v2, (a1)
	vle32.v	v3, (a2)

	#NO_APP
	add	a1, s2, s10
	add	a2, s2, a3
	#APP
	vfmul.vv	v8, v5, v4
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v4, v29
	vfmul.vf	v4, v4, fa4
	vse32.v	v4, (a1)
	vfredosum.vs	v30, v4, v30
	vfmul.vv	v8, v4, v5
	vfredosum.vs	v31, v8, v31

	#NO_APP
	ld	a3, 320(sp)                     # 8-byte Folded Reload
	add	a1, t0, a3
	#APP
	vfmul.vv	v8, v7, v6
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v6, v29
	vfmul.vf	v6, v6, fa4
	vse32.v	v6, (a2)
	vfredosum.vs	v30, v6, v30
	vfmul.vv	v8, v6, v7
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	a2, t6, a3
	#APP
	vle32.v	v4, (a1)
	vle32.v	v5, (a2)

	#NO_APP
	ld	a1, 312(sp)                     # 8-byte Folded Reload
	add	s1, t0, a1
	add	a2, t6, a1
	#APP
	vle32.v	v6, (s1)
	vle32.v	v7, (a2)

	#NO_APP
	add	a5, a5, s2
	add	a2, s2, s7
	#APP
	vfmul.vv	v8, v1, v0
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa4
	vse32.v	v0, (a5)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v8, v0, v1
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	a5, t0, a0
	#APP
	vfmul.vv	v8, v3, v2
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v2, v29
	vfmul.vf	v2, v2, fa4
	vse32.v	v2, (a2)
	vfredosum.vs	v30, v2, v30
	vfmul.vv	v8, v2, v3
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	a2, t6, a0
	#APP
	vle32.v	v0, (a5)
	vle32.v	v1, (a2)

	#NO_APP
	ld	s1, 304(sp)                     # 8-byte Folded Reload
	add	a5, t0, s1
	add	a2, t6, s1
	#APP
	vle32.v	v2, (a5)
	vle32.v	v3, (a2)

	#NO_APP
	add	a3, a3, s2
	add	a2, s2, a1
	#APP
	vfmul.vv	v8, v5, v4
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v4, v29
	vfmul.vf	v4, v4, fa4
	vse32.v	v4, (a3)
	vfredosum.vs	v30, v4, v30
	vfmul.vv	v8, v4, v5
	vfredosum.vs	v31, v8, v31

	#NO_APP
	ld	s0, 416(sp)                     # 8-byte Folded Reload
	add	a1, t0, s0
	#APP
	vfmul.vv	v8, v7, v6
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v6, v29
	vfmul.vf	v6, v6, fa4
	vse32.v	v6, (a2)
	vfredosum.vs	v30, v6, v30
	vfmul.vv	v8, v6, v7
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	a2, t6, s0
	#APP
	vle32.v	v4, (a1)
	vle32.v	v5, (a2)

	#NO_APP
	add	a1, t0, s3
	add	a2, t6, s3
	#APP
	vle32.v	v6, (a1)
	vle32.v	v7, (a2)

	#NO_APP
	mv	s11, ra
	mv	s5, s9
	mv	t1, s6
	ld	a5, 464(sp)                     # 8-byte Folded Reload
	add	t4, t4, a5
	add	a0, a0, s2
	add	a1, s2, s1
	#APP
	vfmul.vv	v8, v1, v0
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa4
	vse32.v	v0, (a0)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v8, v0, v1
	vfredosum.vs	v31, v8, v31

	#NO_APP
	ld	a3, 408(sp)                     # 8-byte Folded Reload
	add	a0, t0, a3
	#APP
	vfmul.vv	v8, v3, v2
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v2, v29
	vfmul.vf	v2, v2, fa4
	vse32.v	v2, (a1)
	vfredosum.vs	v30, v2, v30
	vfmul.vv	v8, v2, v3
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	a1, t6, a3
	#APP
	vle32.v	v0, (a0)
	vle32.v	v1, (a1)

	#NO_APP
	add	a0, t0, s8
	add	a1, t6, s8
	#APP
	vle32.v	v2, (a0)
	vle32.v	v3, (a1)

	#NO_APP
	add	a0, s2, s0
	add	a1, s2, s3
	#APP
	vfmul.vv	v8, v5, v4
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v4, v29
	vfmul.vf	v4, v4, fa4
	vse32.v	v4, (a0)
	vfredosum.vs	v30, v4, v30
	vfmul.vv	v8, v4, v5
	vfredosum.vs	v31, v8, v31

	#NO_APP
	ld	s0, 400(sp)                     # 8-byte Folded Reload
	add	a0, t0, s0
	#APP
	vfmul.vv	v8, v7, v6
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v6, v29
	vfmul.vf	v6, v6, fa4
	vse32.v	v6, (a1)
	vfredosum.vs	v30, v6, v30
	vfmul.vv	v8, v6, v7
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	a1, t6, s0
	#APP
	vle32.v	v4, (a0)
	vle32.v	v5, (a1)

	#NO_APP
	ld	a2, 392(sp)                     # 8-byte Folded Reload
	add	a0, t0, a2
	add	a1, t6, a2
	#APP
	vle32.v	v6, (a0)
	vle32.v	v7, (a1)

	#NO_APP
	add	a0, s2, a3
	add	a1, s2, s8
	#APP
	vfmul.vv	v8, v1, v0
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa4
	vse32.v	v0, (a0)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v8, v0, v1
	vfredosum.vs	v31, v8, v31

	#NO_APP
	ld	s1, 296(sp)                     # 8-byte Folded Reload
	add	a0, t0, s1
	#APP
	vfmul.vv	v8, v3, v2
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v2, v29
	vfmul.vf	v2, v2, fa4
	vse32.v	v2, (a1)
	vfredosum.vs	v30, v2, v30
	vfmul.vv	v8, v2, v3
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	a1, t6, s1
	#APP
	vle32.v	v0, (a0)
	vle32.v	v1, (a1)

	#NO_APP
	ld	a3, 384(sp)                     # 8-byte Folded Reload
	add	a0, t0, a3
	add	a1, t6, a3
	#APP
	vle32.v	v2, (a0)
	vle32.v	v3, (a1)

	#NO_APP
	add	a0, s2, s0
	add	a1, s2, a2
	#APP
	vfmul.vv	v8, v5, v4
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v4, v29
	vfmul.vf	v4, v4, fa4
	vse32.v	v4, (a0)
	vfredosum.vs	v30, v4, v30
	vfmul.vv	v8, v4, v5
	vfredosum.vs	v31, v8, v31

	#NO_APP
	ld	a2, 376(sp)                     # 8-byte Folded Reload
	add	a0, t0, a2
	#APP
	vfmul.vv	v8, v7, v6
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v6, v29
	vfmul.vf	v6, v6, fa4
	vse32.v	v6, (a1)
	vfredosum.vs	v30, v6, v30
	vfmul.vv	v8, v6, v7
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	a1, t6, a2
	#APP
	vle32.v	v4, (a0)
	vle32.v	v5, (a1)

	#NO_APP
	ld	s0, 368(sp)                     # 8-byte Folded Reload
	add	a0, t0, s0
	add	a1, t6, s0
	#APP
	vle32.v	v6, (a0)
	vle32.v	v7, (a1)

	#NO_APP
	add	a0, s2, s1
	add	a1, s2, a3
	#APP
	vfmul.vv	v8, v1, v0
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa4
	vse32.v	v0, (a0)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v8, v0, v1
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	a0, t0, t3
	#APP
	vfmul.vv	v8, v3, v2
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v2, v29
	vfmul.vf	v2, v2, fa4
	vse32.v	v2, (a1)
	vfredosum.vs	v30, v2, v30
	vfmul.vv	v8, v2, v3
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	a1, t6, t3
	#APP
	vle32.v	v0, (a0)
	vle32.v	v1, (a1)

	#NO_APP
	ld	a3, 360(sp)                     # 8-byte Folded Reload
	add	a0, t0, a3
	add	a1, t6, a3
	#APP
	vle32.v	v2, (a0)
	vle32.v	v3, (a1)

	#NO_APP
	add	a0, s2, a2
	add	a1, s2, s0
	#APP
	vfmul.vv	v8, v5, v4
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v4, v29
	vfmul.vf	v4, v4, fa4
	vse32.v	v4, (a0)
	vfredosum.vs	v30, v4, v30
	vfmul.vv	v8, v4, v5
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	a0, t0, a7
	#APP
	vfmul.vv	v8, v7, v6
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v6, v29
	vfmul.vf	v6, v6, fa4
	vse32.v	v6, (a1)
	vfredosum.vs	v30, v6, v30
	vfmul.vv	v8, v6, v7
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	a1, t6, a7
	add	t0, t0, t5
	add	t6, t6, t5
	#APP
	vle32.v	v4, (a0)
	vle32.v	v5, (a1)

	#NO_APP
	add	a0, s2, t3
	add	a1, s2, a3
	#APP
	vle32.v	v6, (t0)
	vle32.v	v7, (t6)

	#NO_APP
	ld	a3, 288(sp)                     # 8-byte Folded Reload
	li	s1, 1025
	add	a2, s2, a7
	add	s2, s2, t5
	#APP
	vfmul.vv	v8, v1, v0
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa4
	vse32.v	v0, (a0)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v8, v0, v1
	vfredosum.vs	v31, v8, v31

	#NO_APP
	#APP
	vfmul.vv	v8, v3, v2
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v2, v29
	vfmul.vf	v2, v2, fa4
	vse32.v	v2, (a1)
	vfredosum.vs	v30, v2, v30
	vfmul.vv	v8, v2, v3
	vfredosum.vs	v31, v8, v31

	#NO_APP
	#APP
	vfmul.vv	v8, v5, v4
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v4, v29
	vfmul.vf	v4, v4, fa4
	vse32.v	v4, (a2)
	vfredosum.vs	v30, v4, v30
	vfmul.vv	v8, v4, v5
	vfredosum.vs	v31, v8, v31

	#NO_APP
	#APP
	vfmul.vv	v8, v7, v6
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v6, v29
	vfmul.vf	v6, v6, fa4
	vse32.v	v6, (s2)
	vfredosum.vs	v30, v6, v30
	vfmul.vv	v8, v6, v7
	vfredosum.vs	v31, v8, v31

	#NO_APP
	ld	s0, 472(sp)                     # 8-byte Folded Reload
	add	a1, a5, t4
	add	ra, ra, a3
	add	s9, s9, a3
	add	s6, s6, a3
	mv	a0, t4
	bltu	a1, s1, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_7 Depth=3
	li	ra, 1024
	li	a0, 1023
	ld	a1, 248(sp)                     # 8-byte Folded Reload
	ld	a2, 480(sp)                     # 8-byte Folded Reload
	bltu	a0, t4, .LBB0_6
.LBB0_10:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (t1)
	vle32.v	v1, (s5)

	#NO_APP
	flw	fa4, 0(a2)
	#APP
	vfmul.vv	v2, v1, v0
	vfredosum.vs	v28, v2, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa4
	vse32.v	v0, (s11)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v2, v0, v1
	vfredosum.vs	v31, v2, v31

	#NO_APP
	add	t4, t4, a1
	add	s11, s11, a6
	add	s5, s5, a6
	add	t1, t1, a6
	bltu	t4, ra, .LBB0_10
	j	.LBB0_6
.LBB0_11:                               #   in Loop: Header=BB0_4 Depth=2
	li	a7, 0
	mv	a1, a3
.LBB0_12:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_13 Depth 4
	li	a4, 0
	mv	a5, t0
	mv	a2, a1
	mv	a3, t6
.LBB0_13:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_12 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a3)
	vle32.v	v1, (a2)

	#NO_APP
	flw	fa4, 0(t5)
	#APP
	vfmul.vv	v2, v1, v0
	vfredosum.vs	v28, v2, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa4
	vse32.v	v0, (a5)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v2, v0, v1
	vfredosum.vs	v31, v2, v31

	#NO_APP
	add	a4, a4, s2
	add	a3, a3, a6
	add	a2, a2, a6
	add	a5, a5, a6
	bltu	a4, ra, .LBB0_13
# %bb.14:                               #   in Loop: Header=BB0_12 Depth=3
	addi	a7, a7, 1
	add	t6, t6, t1
	add	a1, a1, t1
	add	t0, t0, t1
	bne	a7, t4, .LBB0_12
	j	.LBB0_3
.LBB0_15:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a0, 64(sp)                      # 8-byte Folded Reload
	ld	a1, 48(sp)                      # 8-byte Folded Reload
	lui	a3, 260096
	ld	a4, 160(sp)                     # 8-byte Folded Reload
.LBB0_16:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa4, 0(a0)
.Lpcrel_hi0:
	auipc	a2, %pcrel_hi(.LCPI0_0)
	fld	fa3, %pcrel_lo(.Lpcrel_hi0)(a2)
	fcvt.d.s	fa4, fa4
	fadd.d	fa4, fa4, fa3
	fmv.w.x	fa3, a3
	fcvt.s.d	fa4, fa4
	fsqrt.s	fa4, fa4
	fdiv.s	fa4, fa3, fa4
	fsw	fa4, 0(a1)
	addi	a1, a1, 4
	addi	a0, a0, 4
	bne	a1, a4, .LBB0_16
# %bb.17:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a2, 56(sp)                      # 8-byte Folded Reload
	ld	a3, 24(sp)                      # 8-byte Folded Reload
	ld	a4, 32(sp)                      # 8-byte Folded Reload
	ld	s0, 40(sp)                      # 8-byte Folded Reload
	j	.LBB0_19
.LBB0_18:                               #   in Loop: Header=BB0_19 Depth=2
	addi	s0, s0, 1
	lui	a0, 1
	ld	a4, 104(sp)                     # 8-byte Folded Reload
	add	a4, a4, a0
	ld	a3, 112(sp)                     # 8-byte Folded Reload
	add	a3, a3, a0
	ld	a2, 120(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	ld	a0, 144(sp)                     # 8-byte Folded Reload
	li	s1, 1025
	beq	s0, a0, .LBB0_1
.LBB0_19:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_27 Depth 3
                                        #         Child Loop BB0_28 Depth 4
                                        #       Child Loop BB0_22 Depth 3
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_25 Depth 4
	#APP
	vsetvli	t0, ra, e32, m1, ta, ma
	#NO_APP
	slli	a0, s0, 2
	slli	a5, t0, 5
	ld	a1, 136(sp)                     # 8-byte Folded Reload
	add	t3, a1, a0
	ld	a1, 128(sp)                     # 8-byte Folded Reload
	add	t5, a1, a0
	ld	a1, 96(sp)                      # 8-byte Folded Reload
	add	t6, a1, a0
	slli	a6, t0, 2
	lui	a0, 229376
	fmv.w.x	fa4, a0
	sd	a2, 120(sp)                     # 8-byte Folded Spill
	sd	a3, 112(sp)                     # 8-byte Folded Spill
	sd	a4, 104(sp)                     # 8-byte Folded Spill
	bgeu	a5, s1, .LBB0_26
# %bb.20:                               #   in Loop: Header=BB0_19 Depth=2
	li	s3, 0
	slli	t4, t0, 1
	add	a0, a6, t0
	sd	a0, 480(sp)                     # 8-byte Folded Spill
	slli	t1, t0, 3
	li	a0, 10
	sd	t0, 224(sp)                     # 8-byte Folded Spill
	ld	a1, 224(sp)                     # 8-byte Folded Reload
	sd	t3, 472(sp)                     # 8-byte Folded Spill
	mul	a0, a1, a0
	sd	a0, 432(sp)                     # 8-byte Folded Spill
	li	a0, 11
	ld	a1, 224(sp)                     # 8-byte Folded Reload
	mul	a0, a1, a0
	sd	a0, 424(sp)                     # 8-byte Folded Spill
	ld	a0, 224(sp)                     # 8-byte Folded Reload
	slli	s4, a0, 4
	li	a0, 13
	mv	s1, a3
	sd	s0, 448(sp)                     # 8-byte Folded Spill
	ld	a1, 224(sp)                     # 8-byte Folded Reload
	mul	ra, a1, a0
	li	a0, 18
	mv	t3, a4
	ld	a1, 224(sp)                     # 8-byte Folded Reload
	mul	a4, a1, a0
	li	a0, 19
	ld	a1, 224(sp)                     # 8-byte Folded Reload
	mul	a3, a1, a0
	li	a0, 20
	ld	a1, 224(sp)                     # 8-byte Folded Reload
	mul	a0, a1, a0
	sd	a0, 416(sp)                     # 8-byte Folded Spill
	li	a0, 21
	ld	a1, 224(sp)                     # 8-byte Folded Reload
	mul	s11, a1, a0
	li	a1, 22
	ld	a0, 224(sp)                     # 8-byte Folded Reload
	mul	t0, a0, a1
	mv	a0, a2
	li	a2, 23
	ld	a1, 224(sp)                     # 8-byte Folded Reload
	sd	t5, 464(sp)                     # 8-byte Folded Spill
	sd	t6, 456(sp)                     # 8-byte Folded Spill
	mul	s10, a1, a2
	li	s0, 25
	ld	a1, 224(sp)                     # 8-byte Folded Reload
	mul	a1, a1, s0
	sd	a1, 360(sp)                     # 8-byte Folded Spill
	li	s0, 26
	ld	a1, 224(sp)                     # 8-byte Folded Reload
	mul	t2, a1, s0
	li	s0, 27
	ld	a1, 224(sp)                     # 8-byte Folded Reload
	mul	s5, a1, s0
	sub	a1, a5, a6
	sd	a1, 344(sp)                     # 8-byte Folded Spill
	li	s0, 29
	ld	a1, 224(sp)                     # 8-byte Folded Reload
	mul	t6, a1, s0
	ld	a1, 224(sp)                     # 8-byte Folded Reload
	sub	s9, a5, a1
	ld	a7, 224(sp)                     # 8-byte Folded Reload
	add	a7, a7, t4
	sub	t5, t1, t4
	ld	a1, 224(sp)                     # 8-byte Folded Reload
	sub	s7, t1, a1
	ld	s2, 224(sp)                     # 8-byte Folded Reload
	add	s2, s2, t1
	sub	a1, s4, a6
	sd	a1, 320(sp)                     # 8-byte Folded Spill
	sub	s8, s4, t4
	ld	a1, 224(sp)                     # 8-byte Folded Reload
	sub	a1, s4, a1
	sd	a1, 296(sp)                     # 8-byte Folded Spill
	ld	s6, 224(sp)                     # 8-byte Folded Reload
	sd	s4, 408(sp)                     # 8-byte Folded Spill
	add	s6, s6, s4
	ld	a2, 480(sp)                     # 8-byte Folded Reload
	slli	a2, a2, 2
	sd	a2, 216(sp)                     # 8-byte Folded Spill
	ld	a2, 432(sp)                     # 8-byte Folded Reload
	slli	a2, a2, 2
	sd	a2, 400(sp)                     # 8-byte Folded Spill
	ld	s0, 424(sp)                     # 8-byte Folded Reload
	slli	s0, s0, 2
	sd	s0, 208(sp)                     # 8-byte Folded Spill
	slli	ra, ra, 2
	sd	ra, 392(sp)                     # 8-byte Folded Spill
	ld	s0, 448(sp)                     # 8-byte Folded Reload
	slli	a4, a4, 2
	sd	a4, 200(sp)                     # 8-byte Folded Spill
	slli	a3, a3, 2
	sd	a3, 384(sp)                     # 8-byte Folded Spill
	ld	a3, 416(sp)                     # 8-byte Folded Reload
	slli	a3, a3, 2
	sd	a3, 192(sp)                     # 8-byte Folded Spill
	slli	s11, s11, 2
	sd	s11, 376(sp)                    # 8-byte Folded Spill
	slli	t0, t0, 2
	sd	t0, 184(sp)                     # 8-byte Folded Spill
	slli	s10, s10, 2
	sd	s10, 368(sp)                    # 8-byte Folded Spill
	ld	a1, 360(sp)                     # 8-byte Folded Reload
	slli	a1, a1, 2
	sd	a1, 360(sp)                     # 8-byte Folded Spill
	slli	t2, t2, 2
	sd	t2, 352(sp)                     # 8-byte Folded Spill
	ld	t2, 440(sp)                     # 8-byte Folded Reload
	ld	s11, 496(sp)                    # 8-byte Folded Reload
	slli	s5, s5, 2
	sd	s5, 176(sp)                     # 8-byte Folded Spill
	ld	a1, 344(sp)                     # 8-byte Folded Reload
	slli	a1, a1, 2
	sd	a1, 344(sp)                     # 8-byte Folded Spill
	slli	t6, t6, 2
	sd	t6, 168(sp)                     # 8-byte Folded Spill
	slli	s9, s9, 2
	sd	s9, 152(sp)                     # 8-byte Folded Spill
	slli	a7, a7, 2
	sd	a7, 304(sp)                     # 8-byte Folded Spill
	slli	t5, t5, 2
	sd	t5, 336(sp)                     # 8-byte Folded Spill
	slli	s7, s7, 2
	sd	s7, 160(sp)                     # 8-byte Folded Spill
	slli	s2, s2, 2
	sd	s2, 328(sp)                     # 8-byte Folded Spill
	ld	a1, 320(sp)                     # 8-byte Folded Reload
	slli	a1, a1, 2
	sd	a1, 320(sp)                     # 8-byte Folded Spill
	slli	s8, s8, 2
	sd	s8, 312(sp)                     # 8-byte Folded Spill
	ld	a1, 296(sp)                     # 8-byte Folded Reload
	slli	a1, a1, 2
	sd	a1, 296(sp)                     # 8-byte Folded Spill
	slli	s6, s6, 2
	sd	s6, 288(sp)                     # 8-byte Folded Spill
	sd	t1, 416(sp)                     # 8-byte Folded Spill
	sub	a7, a5, t1
	slli	a7, a7, 2
	sd	a7, 280(sp)                     # 8-byte Folded Spill
	sd	a5, 432(sp)                     # 8-byte Folded Spill
	sd	t4, 424(sp)                     # 8-byte Folded Spill
	sub	t5, a5, t4
	slli	t5, t5, 2
	sd	t5, 272(sp)                     # 8-byte Folded Spill
	ld	s2, 224(sp)                     # 8-byte Folded Reload
	slli	s2, s2, 7
	add	s10, a0, s2
	add	a7, s1, s2
	sd	s2, 264(sp)                     # 8-byte Folded Spill
	add	t3, t3, s2
	j	.LBB0_22
.LBB0_21:                               #   in Loop: Header=BB0_22 Depth=3
	addi	s1, s1, 1
	lui	t1, 32
	ld	s10, 248(sp)                    # 8-byte Folded Reload
	add	s10, s10, t1
	ld	a7, 240(sp)                     # 8-byte Folded Reload
	add	a7, a7, t1
	ld	t3, 232(sp)                     # 8-byte Folded Reload
	add	t3, t3, t1
	li	t4, 32
	mv	s3, s1
	beq	s1, t4, .LBB0_18
.LBB0_22:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_25 Depth 4
	sd	s3, 480(sp)                     # 8-byte Folded Spill
	li	a5, 0
	li	a0, 0
	sd	t3, 232(sp)                     # 8-byte Folded Spill
	mv	t1, t3
	sd	a7, 240(sp)                     # 8-byte Folded Spill
	sd	s10, 248(sp)                    # 8-byte Folded Spill
	ld	t0, 216(sp)                     # 8-byte Folded Reload
	ld	s5, 208(sp)                     # 8-byte Folded Reload
	ld	s8, 200(sp)                     # 8-byte Folded Reload
	ld	s9, 192(sp)                     # 8-byte Folded Reload
	ld	t5, 184(sp)                     # 8-byte Folded Reload
	ld	t6, 176(sp)                     # 8-byte Folded Reload
	ld	s2, 168(sp)                     # 8-byte Folded Reload
	ld	s4, 160(sp)                     # 8-byte Folded Reload
	ld	s7, 152(sp)                     # 8-byte Folded Reload
.LBB0_23:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_22 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	ld	a4, 480(sp)                     # 8-byte Folded Reload
	slli	a4, a4, 17
	slli	s0, s0, 12
	slli	a3, a0, 2
	ld	a2, 424(sp)                     # 8-byte Folded Reload
	slli	a2, a2, 2
	add	s11, s11, a4
	add	a0, s0, a3
	ld	ra, 488(sp)                     # 8-byte Folded Reload
	add	ra, ra, a4
	add	a1, s0, a3
	add	s11, s11, a0
	add	ra, ra, a1
	#APP
	vle32.v	v0, (s11)
	vle32.v	v1, (ra)

	#NO_APP
	add	a0, s11, a6
	add	a1, ra, a6
	#APP
	vle32.v	v2, (a0)
	vle32.v	v3, (a1)

	#NO_APP
	add	a0, s11, a2
	add	a1, ra, a2
	#APP
	vle32.v	v4, (a0)
	vle32.v	v5, (a1)

	#NO_APP
	ld	s1, 304(sp)                     # 8-byte Folded Reload
	add	a0, s11, s1
	add	a1, ra, s1
	#APP
	vle32.v	v6, (a0)
	vle32.v	v7, (a1)

	#NO_APP
	slli	a1, a6, 2
	add	a4, a4, t2
	add	a3, a3, s0
	ld	a0, 472(sp)                     # 8-byte Folded Reload
	flw	fa3, 0(a0)
	ld	a0, 464(sp)                     # 8-byte Folded Reload
	flw	fa2, 0(a0)
	ld	a0, 456(sp)                     # 8-byte Folded Reload
	flw	fa1, 0(a0)
	add	t2, a4, a3
	add	a0, t2, a6
	add	a3, s11, a1
	#APP
	vfmul.vf	v1, v1, fa2
	vfadd.vf	v1, v1, fa3
	vfmul.vf	v1, v1, fa4
	vfsub.vv	v0, v0, v1
	vfmul.vf	v0, v0, fa1
	vse32.v	v0, (t2)

	#NO_APP
	#APP
	vfmul.vf	v3, v3, fa2
	vfadd.vf	v3, v3, fa3
	vfmul.vf	v3, v3, fa4
	vfsub.vv	v2, v2, v3
	vfmul.vf	v2, v2, fa1
	vse32.v	v2, (a0)

	#NO_APP
	add	a0, ra, a1
	#APP
	vle32.v	v0, (a3)
	vle32.v	v1, (a0)

	#NO_APP
	add	a0, s11, t0
	add	a3, ra, t0
	#APP
	vle32.v	v2, (a0)
	vle32.v	v3, (a3)

	#NO_APP
	add	a2, a2, t2
	add	a0, t2, s1
	#APP
	vfmul.vf	v5, v5, fa2
	vfadd.vf	v5, v5, fa3
	vfmul.vf	v5, v5, fa4
	vfsub.vv	v4, v4, v5
	vfmul.vf	v4, v4, fa1
	vse32.v	v4, (a2)

	#NO_APP
	ld	a3, 336(sp)                     # 8-byte Folded Reload
	add	a2, s11, a3
	#APP
	vfmul.vf	v7, v7, fa2
	vfadd.vf	v7, v7, fa3
	vfmul.vf	v7, v7, fa4
	vfsub.vv	v6, v6, v7
	vfmul.vf	v6, v6, fa1
	vse32.v	v6, (a0)

	#NO_APP
	add	a0, ra, a3
	#APP
	vle32.v	v4, (a2)
	vle32.v	v5, (a0)

	#NO_APP
	add	a0, s11, s4
	add	a2, ra, s4
	#APP
	vle32.v	v6, (a0)
	vle32.v	v7, (a2)

	#NO_APP
	ld	a0, 416(sp)                     # 8-byte Folded Reload
	slli	a0, a0, 2
	add	a1, a1, t2
	add	a2, t2, t0
	#APP
	vfmul.vf	v1, v1, fa2
	vfadd.vf	v1, v1, fa3
	vfmul.vf	v1, v1, fa4
	vfsub.vv	v0, v0, v1
	vfmul.vf	v0, v0, fa1
	vse32.v	v0, (a1)

	#NO_APP
	add	a1, s11, a0
	#APP
	vfmul.vf	v3, v3, fa2
	vfadd.vf	v3, v3, fa3
	vfmul.vf	v3, v3, fa4
	vfsub.vv	v2, v2, v3
	vfmul.vf	v2, v2, fa1
	vse32.v	v2, (a2)

	#NO_APP
	add	a2, ra, a0
	#APP
	vle32.v	v0, (a1)
	vle32.v	v1, (a2)

	#NO_APP
	ld	a4, 328(sp)                     # 8-byte Folded Reload
	add	a1, s11, a4
	add	a2, ra, a4
	#APP
	vle32.v	v2, (a1)
	vle32.v	v3, (a2)

	#NO_APP
	add	a1, t2, a3
	add	a2, t2, s4
	#APP
	vfmul.vf	v5, v5, fa2
	vfadd.vf	v5, v5, fa3
	vfmul.vf	v5, v5, fa4
	vfsub.vv	v4, v4, v5
	vfmul.vf	v4, v4, fa1
	vse32.v	v4, (a1)

	#NO_APP
	ld	a3, 400(sp)                     # 8-byte Folded Reload
	add	a1, s11, a3
	#APP
	vfmul.vf	v7, v7, fa2
	vfadd.vf	v7, v7, fa3
	vfmul.vf	v7, v7, fa4
	vfsub.vv	v6, v6, v7
	vfmul.vf	v6, v6, fa1
	vse32.v	v6, (a2)

	#NO_APP
	add	a2, ra, a3
	#APP
	vle32.v	v4, (a1)
	vle32.v	v5, (a2)

	#NO_APP
	add	a1, s11, s5
	add	a2, ra, s5
	#APP
	vle32.v	v6, (a1)
	vle32.v	v7, (a2)

	#NO_APP
	ld	t4, 408(sp)                     # 8-byte Folded Reload
	slli	t4, t4, 2
	add	a0, a0, t2
	add	a1, t2, a4
	#APP
	vfmul.vf	v1, v1, fa2
	vfadd.vf	v1, v1, fa3
	vfmul.vf	v1, v1, fa4
	vfsub.vv	v0, v0, v1
	vfmul.vf	v0, v0, fa1
	vse32.v	v0, (a0)

	#NO_APP
	ld	a4, 320(sp)                     # 8-byte Folded Reload
	add	a0, s11, a4
	#APP
	vfmul.vf	v3, v3, fa2
	vfadd.vf	v3, v3, fa3
	vfmul.vf	v3, v3, fa4
	vfsub.vv	v2, v2, v3
	vfmul.vf	v2, v2, fa1
	vse32.v	v2, (a1)

	#NO_APP
	add	a1, ra, a4
	#APP
	vle32.v	v0, (a0)
	vle32.v	v1, (a1)

	#NO_APP
	ld	a2, 392(sp)                     # 8-byte Folded Reload
	add	a0, s11, a2
	add	a1, ra, a2
	#APP
	vle32.v	v2, (a0)
	vle32.v	v3, (a1)

	#NO_APP
	add	a0, t2, a3
	add	a1, t2, s5
	#APP
	vfmul.vf	v5, v5, fa2
	vfadd.vf	v5, v5, fa3
	vfmul.vf	v5, v5, fa4
	vfsub.vv	v4, v4, v5
	vfmul.vf	v4, v4, fa1
	vse32.v	v4, (a0)

	#NO_APP
	ld	a0, 312(sp)                     # 8-byte Folded Reload
	add	a3, s11, a0
	#APP
	vfmul.vf	v7, v7, fa2
	vfadd.vf	v7, v7, fa3
	vfmul.vf	v7, v7, fa4
	vfsub.vv	v6, v6, v7
	vfmul.vf	v6, v6, fa1
	vse32.v	v6, (a1)

	#NO_APP
	add	a1, ra, a0
	#APP
	vle32.v	v4, (a3)
	vle32.v	v5, (a1)

	#NO_APP
	ld	a3, 296(sp)                     # 8-byte Folded Reload
	add	s1, s11, a3
	add	a1, ra, a3
	#APP
	vle32.v	v6, (s1)
	vle32.v	v7, (a1)

	#NO_APP
	add	a4, a4, t2
	add	a1, t2, a2
	#APP
	vfmul.vf	v1, v1, fa2
	vfadd.vf	v1, v1, fa3
	vfmul.vf	v1, v1, fa4
	vfsub.vv	v0, v0, v1
	vfmul.vf	v0, v0, fa1
	vse32.v	v0, (a4)

	#NO_APP
	add	a2, s11, t4
	#APP
	vfmul.vf	v3, v3, fa2
	vfadd.vf	v3, v3, fa3
	vfmul.vf	v3, v3, fa4
	vfsub.vv	v2, v2, v3
	vfmul.vf	v2, v2, fa1
	vse32.v	v2, (a1)

	#NO_APP
	add	a1, ra, t4
	#APP
	vle32.v	v0, (a2)
	vle32.v	v1, (a1)

	#NO_APP
	ld	s0, 288(sp)                     # 8-byte Folded Reload
	add	a2, s11, s0
	add	a1, ra, s0
	#APP
	vle32.v	v2, (a2)
	vle32.v	v3, (a1)

	#NO_APP
	add	a0, a0, t2
	add	a1, t2, a3
	#APP
	vfmul.vf	v5, v5, fa2
	vfadd.vf	v5, v5, fa3
	vfmul.vf	v5, v5, fa4
	vfsub.vv	v4, v4, v5
	vfmul.vf	v4, v4, fa1
	vse32.v	v4, (a0)

	#NO_APP
	add	a0, s11, s8
	#APP
	vfmul.vf	v7, v7, fa2
	vfadd.vf	v7, v7, fa3
	vfmul.vf	v7, v7, fa4
	vfsub.vv	v6, v6, v7
	vfmul.vf	v6, v6, fa1
	vse32.v	v6, (a1)

	#NO_APP
	add	a1, ra, s8
	#APP
	vle32.v	v4, (a0)
	vle32.v	v5, (a1)

	#NO_APP
	ld	a2, 384(sp)                     # 8-byte Folded Reload
	add	a0, s11, a2
	add	a1, ra, a2
	#APP
	vle32.v	v6, (a0)
	vle32.v	v7, (a1)

	#NO_APP
	mv	s6, s10
	mv	s3, a7
	mv	t3, t1
	ld	a4, 432(sp)                     # 8-byte Folded Reload
	add	a5, a5, a4
	add	t4, t4, t2
	add	a0, t2, s0
	#APP
	vfmul.vf	v1, v1, fa2
	vfadd.vf	v1, v1, fa3
	vfmul.vf	v1, v1, fa4
	vfsub.vv	v0, v0, v1
	vfmul.vf	v0, v0, fa1
	vse32.v	v0, (t4)

	#NO_APP
	add	a1, s11, s9
	#APP
	vfmul.vf	v3, v3, fa2
	vfadd.vf	v3, v3, fa3
	vfmul.vf	v3, v3, fa4
	vfsub.vv	v2, v2, v3
	vfmul.vf	v2, v2, fa1
	vse32.v	v2, (a0)

	#NO_APP
	add	a0, ra, s9
	#APP
	vle32.v	v0, (a1)
	vle32.v	v1, (a0)

	#NO_APP
	ld	a3, 376(sp)                     # 8-byte Folded Reload
	add	a0, s11, a3
	add	a1, ra, a3
	#APP
	vle32.v	v2, (a0)
	vle32.v	v3, (a1)

	#NO_APP
	add	a0, t2, s8
	add	a1, t2, a2
	#APP
	vfmul.vf	v5, v5, fa2
	vfadd.vf	v5, v5, fa3
	vfmul.vf	v5, v5, fa4
	vfsub.vv	v4, v4, v5
	vfmul.vf	v4, v4, fa1
	vse32.v	v4, (a0)

	#NO_APP
	add	a0, s11, t5
	#APP
	vfmul.vf	v7, v7, fa2
	vfadd.vf	v7, v7, fa3
	vfmul.vf	v7, v7, fa4
	vfsub.vv	v6, v6, v7
	vfmul.vf	v6, v6, fa1
	vse32.v	v6, (a1)

	#NO_APP
	add	a1, ra, t5
	#APP
	vle32.v	v4, (a0)
	vle32.v	v5, (a1)

	#NO_APP
	ld	a2, 368(sp)                     # 8-byte Folded Reload
	add	a0, s11, a2
	add	a1, ra, a2
	#APP
	vle32.v	v6, (a0)
	vle32.v	v7, (a1)

	#NO_APP
	add	a0, t2, s9
	add	a1, t2, a3
	#APP
	vfmul.vf	v1, v1, fa2
	vfadd.vf	v1, v1, fa3
	vfmul.vf	v1, v1, fa4
	vfsub.vv	v0, v0, v1
	vfmul.vf	v0, v0, fa1
	vse32.v	v0, (a0)

	#NO_APP
	ld	a0, 280(sp)                     # 8-byte Folded Reload
	add	a3, s11, a0
	#APP
	vfmul.vf	v3, v3, fa2
	vfadd.vf	v3, v3, fa3
	vfmul.vf	v3, v3, fa4
	vfsub.vv	v2, v2, v3
	vfmul.vf	v2, v2, fa1
	vse32.v	v2, (a1)

	#NO_APP
	add	a1, ra, a0
	#APP
	vle32.v	v0, (a3)
	vle32.v	v1, (a1)

	#NO_APP
	ld	a3, 360(sp)                     # 8-byte Folded Reload
	add	s1, s11, a3
	add	a1, ra, a3
	#APP
	vle32.v	v2, (s1)
	vle32.v	v3, (a1)

	#NO_APP
	add	s1, t2, t5
	add	a1, t2, a2
	#APP
	vfmul.vf	v5, v5, fa2
	vfadd.vf	v5, v5, fa3
	vfmul.vf	v5, v5, fa4
	vfsub.vv	v4, v4, v5
	vfmul.vf	v4, v4, fa1
	vse32.v	v4, (s1)

	#NO_APP
	ld	a2, 352(sp)                     # 8-byte Folded Reload
	add	s1, s11, a2
	#APP
	vfmul.vf	v7, v7, fa2
	vfadd.vf	v7, v7, fa3
	vfmul.vf	v7, v7, fa4
	vfsub.vv	v6, v6, v7
	vfmul.vf	v6, v6, fa1
	vse32.v	v6, (a1)

	#NO_APP
	add	a1, ra, a2
	#APP
	vle32.v	v4, (s1)
	vle32.v	v5, (a1)

	#NO_APP
	add	s1, s11, t6
	add	a1, ra, t6
	#APP
	vle32.v	v6, (s1)
	vle32.v	v7, (a1)

	#NO_APP
	add	a0, a0, t2
	add	a1, t2, a3
	#APP
	vfmul.vf	v1, v1, fa2
	vfadd.vf	v1, v1, fa3
	vfmul.vf	v1, v1, fa4
	vfsub.vv	v0, v0, v1
	vfmul.vf	v0, v0, fa1
	vse32.v	v0, (a0)

	#NO_APP
	ld	a3, 344(sp)                     # 8-byte Folded Reload
	add	a0, s11, a3
	#APP
	vfmul.vf	v3, v3, fa2
	vfadd.vf	v3, v3, fa3
	vfmul.vf	v3, v3, fa4
	vfsub.vv	v2, v2, v3
	vfmul.vf	v2, v2, fa1
	vse32.v	v2, (a1)

	#NO_APP
	add	a1, ra, a3
	#APP
	vle32.v	v0, (a0)
	vle32.v	v1, (a1)

	#NO_APP
	add	a0, s11, s2
	add	a1, ra, s2
	#APP
	vle32.v	v2, (a0)
	vle32.v	v3, (a1)

	#NO_APP
	add	a0, t2, a2
	add	a1, t2, t6
	#APP
	vfmul.vf	v5, v5, fa2
	vfadd.vf	v5, v5, fa3
	vfmul.vf	v5, v5, fa4
	vfsub.vv	v4, v4, v5
	vfmul.vf	v4, v4, fa1
	vse32.v	v4, (a0)

	#NO_APP
	ld	a2, 272(sp)                     # 8-byte Folded Reload
	add	a0, s11, a2
	#APP
	vfmul.vf	v7, v7, fa2
	vfadd.vf	v7, v7, fa3
	vfmul.vf	v7, v7, fa4
	vfsub.vv	v6, v6, v7
	vfmul.vf	v6, v6, fa1
	vse32.v	v6, (a1)

	#NO_APP
	add	a1, ra, a2
	add	s11, s11, s7
	add	ra, ra, s7
	#APP
	vle32.v	v4, (a0)
	vle32.v	v5, (a1)

	#NO_APP
	add	a0, t2, a3
	add	a1, t2, s2
	#APP
	vle32.v	v6, (s11)
	vle32.v	v7, (ra)

	#NO_APP
	ld	s0, 448(sp)                     # 8-byte Folded Reload
	add	a2, a2, t2
	add	t2, t2, s7
	#APP
	vfmul.vf	v1, v1, fa2
	vfadd.vf	v1, v1, fa3
	vfmul.vf	v1, v1, fa4
	vfsub.vv	v0, v0, v1
	vfmul.vf	v0, v0, fa1
	vse32.v	v0, (a0)

	#NO_APP
	#APP
	vfmul.vf	v3, v3, fa2
	vfadd.vf	v3, v3, fa3
	vfmul.vf	v3, v3, fa4
	vfsub.vv	v2, v2, v3
	vfmul.vf	v2, v2, fa1
	vse32.v	v2, (a1)

	#NO_APP
	#APP
	vfmul.vf	v5, v5, fa2
	vfadd.vf	v5, v5, fa3
	vfmul.vf	v5, v5, fa4
	vfsub.vv	v4, v4, v5
	vfmul.vf	v4, v4, fa1
	vse32.v	v4, (a2)

	#NO_APP
	#APP
	vfmul.vf	v7, v7, fa2
	vfadd.vf	v7, v7, fa3
	vfmul.vf	v7, v7, fa4
	vfsub.vv	v6, v6, v7
	vfmul.vf	v6, v6, fa1
	vse32.v	v6, (t2)

	#NO_APP
	ld	t2, 440(sp)                     # 8-byte Folded Reload
	ld	s11, 496(sp)                    # 8-byte Folded Reload
	add	a1, a4, a5
	ld	t1, 264(sp)                     # 8-byte Folded Reload
	add	s10, s10, t1
	add	a7, a7, t1
	add	t1, t1, t3
	mv	a0, a5
	li	a2, 1025
	bltu	a1, a2, .LBB0_23
# %bb.24:                               #   in Loop: Header=BB0_22 Depth=3
	li	ra, 1024
	li	a0, 1023
	ld	a1, 224(sp)                     # 8-byte Folded Reload
	ld	a2, 472(sp)                     # 8-byte Folded Reload
	ld	a4, 464(sp)                     # 8-byte Folded Reload
	ld	a3, 456(sp)                     # 8-byte Folded Reload
	ld	s1, 480(sp)                     # 8-byte Folded Reload
	bltu	a0, a5, .LBB0_21
.LBB0_25:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_22 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (t3)
	vle32.v	v1, (s3)

	#NO_APP
	flw	fa3, 0(a2)
	flw	fa2, 0(a4)
	flw	fa1, 0(a3)
	#APP
	vfmul.vf	v1, v1, fa2
	vfadd.vf	v1, v1, fa3
	vfmul.vf	v1, v1, fa4
	vfsub.vv	v0, v0, v1
	vfmul.vf	v0, v0, fa1
	vse32.v	v0, (s6)

	#NO_APP
	add	a5, a5, a1
	add	s6, s6, a6
	add	s3, s3, a6
	add	t3, t3, a6
	bltu	a5, ra, .LBB0_25
	j	.LBB0_21
.LBB0_26:                               #   in Loop: Header=BB0_19 Depth=2
	li	a7, 0
	mv	a1, a2
	mv	s1, a3
	mv	a0, a4
.LBB0_27:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_28 Depth 4
	li	a4, 0
	mv	a5, a1
	mv	a2, s1
	mv	a3, a0
.LBB0_28:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_27 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a3)
	vle32.v	v1, (a2)

	#NO_APP
	flw	fa3, 0(t3)
	flw	fa2, 0(t5)
	flw	fa1, 0(t6)
	#APP
	vfmul.vf	v1, v1, fa2
	vfadd.vf	v1, v1, fa3
	vfmul.vf	v1, v1, fa4
	vfsub.vv	v0, v0, v1
	vfmul.vf	v0, v0, fa1
	vse32.v	v0, (a5)

	#NO_APP
	add	a4, a4, t0
	add	a3, a3, a6
	add	a2, a2, a6
	add	a5, a5, a6
	bltu	a4, ra, .LBB0_28
# %bb.29:                               #   in Loop: Header=BB0_27 Depth=3
	addi	a7, a7, 1
	add	a0, a0, t1
	add	s1, s1, t1
	add	a1, a1, t1
	bne	a7, t4, .LBB0_27
	j	.LBB0_18
.LBB0_30:
	ld	ra, 600(sp)                     # 8-byte Folded Reload
	ld	s0, 592(sp)                     # 8-byte Folded Reload
	ld	s1, 584(sp)                     # 8-byte Folded Reload
	ld	s2, 576(sp)                     # 8-byte Folded Reload
	ld	s3, 568(sp)                     # 8-byte Folded Reload
	ld	s4, 560(sp)                     # 8-byte Folded Reload
	ld	s5, 552(sp)                     # 8-byte Folded Reload
	ld	s6, 544(sp)                     # 8-byte Folded Reload
	ld	s7, 536(sp)                     # 8-byte Folded Reload
	ld	s8, 528(sp)                     # 8-byte Folded Reload
	ld	s9, 520(sp)                     # 8-byte Folded Reload
	ld	s10, 512(sp)                    # 8-byte Folded Reload
	ld	s11, 504(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 608
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
