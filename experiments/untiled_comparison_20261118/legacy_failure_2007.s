	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"source.c"
	.section	.text.initialize_data,"ax",@progbits
	.globl	initialize_data                 # -- Begin function initialize_data
	.p2align	1
	.type	initialize_data,@function
initialize_data:                        # @initialize_data
# %bb.0:
	addi	sp, sp, -80
	sd	s0, 72(sp)                      # 8-byte Folded Spill
	sd	s1, 64(sp)                      # 8-byte Folded Spill
	sd	s2, 56(sp)                      # 8-byte Folded Spill
	sd	s3, 48(sp)                      # 8-byte Folded Spill
	sd	s4, 40(sp)                      # 8-byte Folded Spill
	sd	s5, 32(sp)                      # 8-byte Folded Spill
	sd	s6, 24(sp)                      # 8-byte Folded Spill
	sd	s7, 16(sp)                      # 8-byte Folded Spill
	sd	s8, 8(sp)                       # 8-byte Folded Spill
	li	t0, 0
	slli	a6, a0, 1
.Lpcrel_hi0:
	auipc	a1, %pcrel_hi(input)
	lui	a2, 190650
	li	a3, 11
	li	s3, 32
	addw	a7, a6, a0
	addi	s4, a1, %pcrel_lo(.Lpcrel_hi0)
	addiw	a5, a2, 745
	lui	t3, 1
	lui	t1, 32
	mv	t2, s4
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
	li	s2, 0
	slli	a1, t0, 17
	addi	t4, a1, 128
	mv	t5, a7
	mv	t6, t2
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
	li	s7, 0
	slli	s5, s2, 12
	add	s5, s5, t4
	mv	s6, t5
	mv	s8, t6
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_4 Depth 4
	slli	a1, s7, 7
	add	a1, a1, s5
	add	a1, a1, s4
	mv	a2, s6
	mv	a4, s8
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mul	s0, a2, a5
	srli	s1, s0, 63
	srai	s0, s0, 33
	add	s0, s0, s1
	mul	s0, s0, a3
	subw	s0, a2, s0
	addi	s0, s0, -5
	fcvt.s.w	fa5, s0
	fsw	fa5, 0(a4)
	addi	a4, a4, 4
	addiw	a2, a2, 2
	bne	a4, a1, .LBB0_4
# %bb.5:                                #   in Loop: Header=BB0_3 Depth=3
	addi	s7, s7, 1
	addi	s8, s8, 128
	addiw	s6, s6, 7
	bne	s7, s3, .LBB0_3
# %bb.6:                                #   in Loop: Header=BB0_2 Depth=2
	addi	s2, s2, 1
	add	t6, t6, t3
	addiw	t5, t5, 5
	bne	s2, s3, .LBB0_2
# %bb.7:                                #   in Loop: Header=BB0_1 Depth=1
	addi	t0, t0, 1
	add	t2, t2, t1
	addiw	a7, a7, 3
	bne	t0, s3, .LBB0_1
# %bb.8:
	li	t0, 0
	addw	a6, a6, a0
.Lpcrel_hi1:
	auipc	a0, %pcrel_hi(W)
	lui	a2, 190650
	li	a1, 11
	li	s2, 32
	addi	s3, a0, %pcrel_lo(.Lpcrel_hi1)
	addiw	a5, a2, 745
	lui	t2, 1
	lui	a7, 32
	mv	t1, s3
.LBB0_9:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_10 Depth 2
                                        #       Child Loop BB0_11 Depth 3
                                        #         Child Loop BB0_12 Depth 4
	li	t6, 0
	slli	a0, t0, 17
	addi	t3, a0, 128
	mv	t4, a6
	mv	t5, t1
.LBB0_10:                               #   Parent Loop BB0_9 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_11 Depth 3
                                        #         Child Loop BB0_12 Depth 4
	li	s6, 0
	slli	s4, t6, 12
	add	s4, s4, t3
	mv	s5, t4
	mv	s1, t5
.LBB0_11:                               #   Parent Loop BB0_9 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_12 Depth 4
	slli	a0, s6, 7
	add	a0, a0, s4
	add	a4, s3, a0
	mv	a0, s5
	mv	a2, s1
.LBB0_12:                               #   Parent Loop BB0_9 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mul	a3, a0, a5
	srli	s0, a3, 63
	srai	a3, a3, 33
	add	a3, a3, s0
	mul	a3, a3, a1
	subw	a3, a0, a3
	addi	a3, a3, -5
	fcvt.s.w	fa5, a3
	fsw	fa5, 0(a2)
	addi	a2, a2, 4
	addiw	a0, a0, 2
	bne	a2, a4, .LBB0_12
# %bb.13:                               #   in Loop: Header=BB0_11 Depth=3
	addi	s6, s6, 1
	addi	s1, s1, 128
	addiw	s5, s5, 7
	bne	s6, s2, .LBB0_11
# %bb.14:                               #   in Loop: Header=BB0_10 Depth=2
	addi	t6, t6, 1
	add	t5, t5, t2
	addiw	t4, t4, 5
	bne	t6, s2, .LBB0_10
# %bb.15:                               #   in Loop: Header=BB0_9 Depth=1
	addi	t0, t0, 1
	add	t1, t1, a7
	addiw	a6, a6, 3
	bne	t0, s2, .LBB0_9
# %bb.16:
	ld	s0, 72(sp)                      # 8-byte Folded Reload
	ld	s1, 64(sp)                      # 8-byte Folded Reload
	ld	s2, 56(sp)                      # 8-byte Folded Reload
	ld	s3, 48(sp)                      # 8-byte Folded Reload
	ld	s4, 40(sp)                      # 8-byte Folded Reload
	ld	s5, 32(sp)                      # 8-byte Folded Reload
	ld	s6, 24(sp)                      # 8-byte Folded Reload
	ld	s7, 16(sp)                      # 8-byte Folded Reload
	ld	s8, 8(sp)                       # 8-byte Folded Reload
	addi	sp, sp, 80
	ret
.Lfunc_end0:
	.size	initialize_data, .Lfunc_end0-initialize_data
                                        # -- End function
	.section	.text.dweight,"ax",@progbits
	.globl	dweight                         # -- Begin function dweight
	.p2align	1
	.type	dweight,@function
dweight:                                # @dweight
# %bb.0:
	addi	sp, sp, -176
	sd	ra, 168(sp)                     # 8-byte Folded Spill
	sd	s0, 160(sp)                     # 8-byte Folded Spill
	sd	s1, 152(sp)                     # 8-byte Folded Spill
	sd	s2, 144(sp)                     # 8-byte Folded Spill
	sd	s3, 136(sp)                     # 8-byte Folded Spill
	sd	s4, 128(sp)                     # 8-byte Folded Spill
	sd	s5, 120(sp)                     # 8-byte Folded Spill
	sd	s6, 112(sp)                     # 8-byte Folded Spill
	sd	s7, 104(sp)                     # 8-byte Folded Spill
	sd	s8, 96(sp)                      # 8-byte Folded Spill
	sd	s9, 88(sp)                      # 8-byte Folded Spill
	sd	s10, 80(sp)                     # 8-byte Folded Spill
	sd	s11, 72(sp)                     # 8-byte Folded Spill
.Lpcrel_hi2:
	auipc	a0, %pcrel_hi(D)
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi2)
	lui	a2, 9
	sd	a0, 16(sp)                      # 8-byte Folded Spill
	li	a1, 0
	call	memset
	li	a0, 0
	li	s6, 32
.Lpcrel_hi3:
	auipc	a1, %pcrel_hi(I)
.Lpcrel_hi4:
	auipc	s1, %pcrel_hi(W)
	lui	a4, 2
	lui	a2, 1
	lui	a5, 36
	lui	s10, 32
	#APP
	vsetvli	t2, s6, e32, m1, tu, ma
	#NO_APP
	addi	a3, a1, %pcrel_lo(.Lpcrel_hi3)
	addi	s1, s1, %pcrel_lo(.Lpcrel_hi4)
	addiw	s11, a5, 512
	slli	a1, t2, 2
	add	a4, a4, s1
	sd	a4, 56(sp)                      # 8-byte Folded Spill
	sd	s1, 64(sp)                      # 8-byte Folded Spill
	add	a2, a2, s1
	sd	a2, 48(sp)                      # 8-byte Folded Spill
	sd	a3, 8(sp)                       # 8-byte Folded Spill
	add	a3, a3, a1
	addi	a2, a3, 140
	sd	a2, 0(sp)                       # 8-byte Folded Spill
.LBB1_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB1_2 Depth 2
                                        #       Child Loop BB1_3 Depth 3
                                        #         Child Loop BB1_4 Depth 4
                                        #           Child Loop BB1_5 Depth 5
	li	s9, 0
	mv	a3, a0
	addi	a0, a0, 1
	sd	a3, 40(sp)                      # 8-byte Folded Spill
	addi	a3, a3, 2
	li	a2, 1152
	mul	a0, a0, a2
	sd	a0, 32(sp)                      # 8-byte Folded Spill
	mul	a0, a3, a2
	sd	a0, 24(sp)                      # 8-byte Folded Spill
	ld	s4, 0(sp)                       # 8-byte Folded Reload
	ld	s3, 8(sp)                       # 8-byte Folded Reload
.LBB1_2:                                #   Parent Loop BB1_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB1_3 Depth 3
                                        #         Child Loop BB1_4 Depth 4
                                        #           Child Loop BB1_5 Depth 5
	li	ra, 0
	#APP
	vmv.v.i	v0, 0
	#NO_APP
	#APP
	vmv.v.i	v1, 0
	#NO_APP
	#APP
	vmv.v.i	v2, 0
	#NO_APP
	#APP
	vmv.v.i	v3, 0
	#NO_APP
	#APP
	vmv.v.i	v4, 0
	#NO_APP
	#APP
	vmv.v.i	v5, 0
	#NO_APP
	#APP
	vmv.v.i	v6, 0
	#NO_APP
	#APP
	vmv.v.i	v7, 0
	#NO_APP
	#APP
	vmv.v.i	v8, 0
	#NO_APP
	#APP
	vmv.v.i	v9, 0
	#NO_APP
	#APP
	vmv.v.i	v10, 0
	#NO_APP
	#APP
	vmv.v.i	v11, 0
	#NO_APP
	#APP
	vmv.v.i	v12, 0
	#NO_APP
	#APP
	vmv.v.i	v13, 0
	#NO_APP
	#APP
	vmv.v.i	v14, 0
	#NO_APP
	#APP
	vmv.v.i	v15, 0
	#NO_APP
	#APP
	vmv.v.i	v16, 0
	#NO_APP
	#APP
	vmv.v.i	v17, 0
	#NO_APP
	#APP
	vmv.v.i	v18, 0
	#NO_APP
	#APP
	vmv.v.i	v19, 0
	#NO_APP
	#APP
	vmv.v.i	v20, 0
	#NO_APP
	#APP
	vmv.v.i	v21, 0
	#NO_APP
	#APP
	vmv.v.i	v22, 0
	#NO_APP
	#APP
	vmv.v.i	v23, 0
	#NO_APP
	#APP
	vmv.v.i	v24, 0
	#NO_APP
	#APP
	vmv.v.i	v25, 0
	#NO_APP
	#APP
	vmv.v.i	v26, 0
	#NO_APP
	ld	t5, 64(sp)                      # 8-byte Folded Reload
	mv	t0, s4
	ld	a6, 48(sp)                      # 8-byte Folded Reload
	ld	a7, 56(sp)                      # 8-byte Folded Reload
	mv	t1, s3
.LBB1_3:                                #   Parent Loop BB1_1 Depth=1
                                        #     Parent Loop BB1_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB1_4 Depth 4
                                        #           Child Loop BB1_5 Depth 5
	li	t6, 0
	mv	t3, t5
	mv	s7, t0
	mv	s2, a6
	mv	t4, a7
	mv	s8, t1
.LBB1_4:                                #   Parent Loop BB1_1 Depth=1
                                        #     Parent Loop BB1_2 Depth=2
                                        #       Parent Loop BB1_3 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB1_5 Depth 5
	li	a0, 0
	addi	t6, t6, 1
	mv	a4, t3
	mv	a3, s7
	mv	s0, s2
	mv	a5, t4
	mv	s1, s8
.LBB1_5:                                #   Parent Loop BB1_1 Depth=1
                                        #     Parent Loop BB1_2 Depth=2
                                        #       Parent Loop BB1_3 Depth=3
                                        #         Parent Loop BB1_4 Depth=4
                                        # =>        This Inner Loop Header: Depth=5
	#APP
	vle32.v	v28, (a4)
	#NO_APP
	#APP
	vle32.v	v29, (s0)
	#NO_APP
	#APP
	vle32.v	v30, (a5)
	#NO_APP
	#APP
	vle32.v	v27, (s1)
	#NO_APP
	#APP
	vfmacc.vv	v0, v27, v28
	#NO_APP
	#APP
	vfmacc.vv	v1, v27, v29
	#NO_APP
	#APP
	vfmacc.vv	v2, v27, v30
	#NO_APP
	flw	fa5, -140(a3)
	#APP
	vfslide1down.vf	v27, v27, fa5
	#NO_APP
	#APP
	vfmacc.vv	v9, v27, v28
	#NO_APP
	#APP
	vfmacc.vv	v10, v27, v29
	#NO_APP
	#APP
	vfmacc.vv	v11, v27, v30
	#NO_APP
	flw	fa5, -136(a3)
	addi	s5, s1, 136
	#APP
	vfslide1down.vf	v27, v27, fa5
	#NO_APP
	#APP
	vfmacc.vv	v18, v27, v28
	#NO_APP
	#APP
	vfmacc.vv	v19, v27, v29
	#NO_APP
	#APP
	vfmacc.vv	v20, v27, v30
	#NO_APP
	#APP
	vle32.v	v27, (s5)
	#NO_APP
	#APP
	vfmacc.vv	v3, v27, v28
	#NO_APP
	#APP
	vfmacc.vv	v4, v27, v29
	#NO_APP
	#APP
	vfmacc.vv	v5, v27, v30
	#NO_APP
	flw	fa5, -4(a3)
	#APP
	vfslide1down.vf	v27, v27, fa5
	#NO_APP
	#APP
	vfmacc.vv	v12, v27, v28
	#NO_APP
	#APP
	vfmacc.vv	v13, v27, v29
	#NO_APP
	#APP
	vfmacc.vv	v14, v27, v30
	#NO_APP
	flw	fa5, 0(a3)
	addi	a2, s1, 272
	#APP
	vfslide1down.vf	v27, v27, fa5
	#NO_APP
	#APP
	vfmacc.vv	v21, v27, v28
	#NO_APP
	#APP
	vfmacc.vv	v22, v27, v29
	#NO_APP
	#APP
	vfmacc.vv	v23, v27, v30
	#NO_APP
	#APP
	vle32.v	v27, (a2)
	#NO_APP
	#APP
	vfmacc.vv	v6, v27, v28
	#NO_APP
	#APP
	vfmacc.vv	v7, v27, v29
	#NO_APP
	#APP
	vfmacc.vv	v8, v27, v30
	#NO_APP
	flw	fa5, 132(a3)
	add	a0, a0, t2
	add	s0, s0, a1
	#APP
	vfslide1down.vf	v27, v27, fa5
	#NO_APP
	#APP
	vfmacc.vv	v15, v27, v28
	#NO_APP
	#APP
	vfmacc.vv	v16, v27, v29
	#NO_APP
	#APP
	vfmacc.vv	v17, v27, v30
	#NO_APP
	flw	fa5, 136(a3)
	add	a5, a5, a1
	add	s1, s1, a1
	add	a3, a3, a1
	#APP
	vfslide1down.vf	v27, v27, fa5
	#NO_APP
	#APP
	vfmacc.vv	v24, v27, v28
	#NO_APP
	#APP
	vfmacc.vv	v25, v27, v29
	#NO_APP
	#APP
	vfmacc.vv	v26, v27, v30
	#NO_APP
	add	a4, a4, a1
	blt	a0, s6, .LBB1_5
# %bb.6:                                #   in Loop: Header=BB1_4 Depth=4
	addi	s8, s8, 136
	addi	t4, t4, 128
	addi	s2, s2, 128
	addi	s7, s7, 136
	addi	t3, t3, 128
	bne	t6, s6, .LBB1_4
# %bb.7:                                #   in Loop: Header=BB1_3 Depth=3
	addi	ra, ra, 1
	add	t1, t1, s11
	add	a7, a7, s10
	add	a6, a6, s10
	add	t0, t0, s11
	add	t5, t5, s10
	bne	ra, s6, .LBB1_3
# %bb.8:                                #   in Loop: Header=BB1_2 Depth=2
	#APP
	vmv.s.x	v27, zero
	#NO_APP
	#APP
	vfredusum.vs	v28, v0, v27
	vfmv.f.s	fa5, v28
	#NO_APP
	li	a0, 36
	mul	a4, s9, a0
	li	a0, 1152
	ld	a2, 40(sp)                      # 8-byte Folded Reload
	mul	a0, a2, a0
	ld	a2, 16(sp)                      # 8-byte Folded Reload
	add	a0, a0, a2
	add	a0, a0, a4
	flw	fa4, 0(a0)
	ld	a3, 32(sp)                      # 8-byte Folded Reload
	add	a3, a3, a2
	add	a3, a3, a4
	fadd.s	fa5, fa5, fa4
	fsw	fa5, 0(a0)
	#APP
	vfredusum.vs	v28, v1, v27
	vfmv.f.s	fa5, v28
	#NO_APP
	flw	fa4, 0(a3)
	ld	a5, 24(sp)                      # 8-byte Folded Reload
	add	a2, a2, a5
	add	a4, a4, a2
	fadd.s	fa5, fa5, fa4
	fsw	fa5, 0(a3)
	#APP
	vfredusum.vs	v28, v2, v27
	vfmv.f.s	fa5, v28
	#NO_APP
	flw	fa4, 0(a4)
	fadd.s	fa5, fa5, fa4
	fsw	fa5, 0(a4)
	#APP
	vfredusum.vs	v28, v3, v27
	vfmv.f.s	fa5, v28
	#NO_APP
	flw	fa4, 12(a0)
	fadd.s	fa5, fa5, fa4
	fsw	fa5, 12(a0)
	#APP
	vfredusum.vs	v28, v4, v27
	vfmv.f.s	fa5, v28
	#NO_APP
	flw	fa4, 12(a3)
	fadd.s	fa5, fa5, fa4
	fsw	fa5, 12(a3)
	#APP
	vfredusum.vs	v28, v5, v27
	vfmv.f.s	fa5, v28
	#NO_APP
	flw	fa4, 12(a4)
	fadd.s	fa5, fa5, fa4
	fsw	fa5, 12(a4)
	#APP
	vfredusum.vs	v28, v6, v27
	vfmv.f.s	fa5, v28
	#NO_APP
	flw	fa4, 24(a0)
	fadd.s	fa5, fa5, fa4
	fsw	fa5, 24(a0)
	#APP
	vfredusum.vs	v28, v7, v27
	vfmv.f.s	fa5, v28
	#NO_APP
	flw	fa4, 24(a3)
	fadd.s	fa5, fa5, fa4
	fsw	fa5, 24(a3)
	#APP
	vfredusum.vs	v28, v8, v27
	vfmv.f.s	fa5, v28
	#NO_APP
	flw	fa4, 24(a4)
	fadd.s	fa5, fa5, fa4
	fsw	fa5, 24(a4)
	#APP
	vfredusum.vs	v28, v9, v27
	vfmv.f.s	fa5, v28
	#NO_APP
	flw	fa4, 4(a0)
	fadd.s	fa5, fa5, fa4
	fsw	fa5, 4(a0)
	#APP
	vfredusum.vs	v28, v10, v27
	vfmv.f.s	fa5, v28
	#NO_APP
	flw	fa4, 4(a3)
	fadd.s	fa5, fa5, fa4
	fsw	fa5, 4(a3)
	#APP
	vfredusum.vs	v28, v11, v27
	vfmv.f.s	fa5, v28
	#NO_APP
	flw	fa4, 4(a4)
	fadd.s	fa5, fa5, fa4
	fsw	fa5, 4(a4)
	#APP
	vfredusum.vs	v28, v12, v27
	vfmv.f.s	fa5, v28
	#NO_APP
	flw	fa4, 16(a0)
	fadd.s	fa5, fa5, fa4
	fsw	fa5, 16(a0)
	#APP
	vfredusum.vs	v28, v13, v27
	vfmv.f.s	fa5, v28
	#NO_APP
	flw	fa4, 16(a3)
	fadd.s	fa5, fa5, fa4
	fsw	fa5, 16(a3)
	#APP
	vfredusum.vs	v28, v14, v27
	vfmv.f.s	fa5, v28
	#NO_APP
	flw	fa4, 16(a4)
	fadd.s	fa5, fa5, fa4
	fsw	fa5, 16(a4)
	#APP
	vfredusum.vs	v28, v15, v27
	vfmv.f.s	fa5, v28
	#NO_APP
	flw	fa4, 28(a0)
	fadd.s	fa5, fa5, fa4
	fsw	fa5, 28(a0)
	#APP
	vfredusum.vs	v28, v16, v27
	vfmv.f.s	fa5, v28
	#NO_APP
	flw	fa4, 28(a3)
	fadd.s	fa5, fa5, fa4
	fsw	fa5, 28(a3)
	#APP
	vfredusum.vs	v28, v17, v27
	vfmv.f.s	fa5, v28
	#NO_APP
	flw	fa4, 28(a4)
	fadd.s	fa5, fa5, fa4
	fsw	fa5, 28(a4)
	#APP
	vfredusum.vs	v28, v18, v27
	vfmv.f.s	fa5, v28
	#NO_APP
	flw	fa4, 8(a0)
	fadd.s	fa5, fa5, fa4
	fsw	fa5, 8(a0)
	#APP
	vfredusum.vs	v28, v19, v27
	vfmv.f.s	fa5, v28
	#NO_APP
	flw	fa4, 8(a3)
	fadd.s	fa5, fa5, fa4
	fsw	fa5, 8(a3)
	#APP
	vfredusum.vs	v28, v20, v27
	vfmv.f.s	fa5, v28
	#NO_APP
	flw	fa4, 8(a4)
	fadd.s	fa5, fa5, fa4
	fsw	fa5, 8(a4)
	#APP
	vfredusum.vs	v28, v21, v27
	vfmv.f.s	fa5, v28
	#NO_APP
	flw	fa4, 20(a0)
	fadd.s	fa5, fa5, fa4
	fsw	fa5, 20(a0)
	#APP
	vfredusum.vs	v28, v22, v27
	vfmv.f.s	fa5, v28
	#NO_APP
	flw	fa4, 20(a3)
	fadd.s	fa5, fa5, fa4
	fsw	fa5, 20(a3)
	#APP
	vfredusum.vs	v28, v23, v27
	vfmv.f.s	fa5, v28
	#NO_APP
	flw	fa4, 20(a4)
	fadd.s	fa5, fa5, fa4
	fsw	fa5, 20(a4)
	#APP
	vfredusum.vs	v28, v24, v27
	vfmv.f.s	fa5, v28
	#NO_APP
	flw	fa4, 32(a0)
	fadd.s	fa5, fa5, fa4
	fsw	fa5, 32(a0)
	#APP
	vfredusum.vs	v28, v25, v27
	vfmv.f.s	fa5, v28
	#NO_APP
	flw	fa4, 32(a3)
	fadd.s	fa5, fa5, fa4
	fsw	fa5, 32(a3)
	#APP
	vfredusum.vs	v28, v26, v27
	vfmv.f.s	fa5, v28
	#NO_APP
	flw	fa4, 32(a4)
	addi	s9, s9, 1
	lui	a0, 1
	addiw	a0, a0, 528
	add	s3, s3, a0
	fadd.s	fa5, fa5, fa4
	fsw	fa5, 32(a4)
	add	s4, s4, a0
	bne	s9, s6, .LBB1_2
# %bb.9:                                #   in Loop: Header=BB1_1 Depth=1
	ld	a4, 40(sp)                      # 8-byte Folded Reload
	addi	a0, a4, 3
	lui	a2, 3
	ld	a3, 56(sp)                      # 8-byte Folded Reload
	add	a3, a3, a2
	sd	a3, 56(sp)                      # 8-byte Folded Spill
	ld	a3, 48(sp)                      # 8-byte Folded Reload
	add	a3, a3, a2
	sd	a3, 48(sp)                      # 8-byte Folded Spill
	ld	a3, 64(sp)                      # 8-byte Folded Reload
	add	a3, a3, a2
	sd	a3, 64(sp)                      # 8-byte Folded Spill
	li	a2, 27
	bltu	a4, a2, .LBB1_1
# %bb.10:
	#APP
	vmv.v.i	v0, 0
	#NO_APP
	#APP
	vmv.v.i	v1, 0
	#NO_APP
	#APP
	vmv.v.i	v2, 0
	#NO_APP
	#APP
	vmv.v.i	v3, 0
	#NO_APP
	#APP
	vmv.v.i	v4, 0
	#NO_APP
	#APP
	vmv.v.i	v5, 0
	#NO_APP
	#APP
	vmv.v.i	v6, 0
	#NO_APP
	#APP
	vmv.v.i	v7, 0
	#NO_APP
	#APP
	vmv.v.i	v8, 0
	#NO_APP
.Lpcrel_hi5:
	auipc	a2, %pcrel_hi(I)
.Lpcrel_hi6:
	auipc	a3, %pcrel_hi(W+122880)
	li	a0, 32
	lui	a4, 36
	addi	t0, a2, %pcrel_lo(.Lpcrel_hi5)
	addi	t1, a3, %pcrel_lo(.Lpcrel_hi6)
	addiw	a7, a4, 512
	add	a2, a1, t0
	addi	t3, a2, 140
	lui	a6, 32
.LBB1_11:                               # =>This Loop Header: Depth=1
                                        #     Child Loop BB1_12 Depth 2
                                        #       Child Loop BB1_13 Depth 3
	li	t4, 0
	mv	t5, t3
	mv	t6, t1
	mv	a4, t0
.LBB1_12:                               #   Parent Loop BB1_11 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB1_13 Depth 3
	li	s1, 0
	addi	t4, t4, 1
	mv	a5, t5
	mv	a3, t6
	mv	a2, a4
.LBB1_13:                               #   Parent Loop BB1_11 Depth=1
                                        #     Parent Loop BB1_12 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v13, (a3)
	#NO_APP
	#APP
	vle32.v	v9, (a2)
	#NO_APP
	#APP
	vfmacc.vv	v0, v9, v13
	#NO_APP
	flw	fa5, -140(a5)
	#APP
	vfslide1down.vf	v10, v9, fa5
	#NO_APP
	flw	fa5, -136(a5)
	addi	s0, a2, 136
	#APP
	vfslide1down.vf	v11, v10, fa5
	#NO_APP
	#APP
	vle32.v	v12, (s0)
	#NO_APP
	#APP
	vfmacc.vv	v3, v10, v13
	#NO_APP
	#APP
	vfmacc.vv	v6, v11, v13
	#NO_APP
	#APP
	vfmacc.vv	v1, v12, v13
	#NO_APP
	flw	fa5, -4(a5)
	#APP
	vfslide1down.vf	v9, v12, fa5
	#NO_APP
	flw	fa5, 0(a5)
	addi	s0, a2, 272
	#APP
	vfslide1down.vf	v10, v9, fa5
	#NO_APP
	#APP
	vle32.v	v11, (s0)
	#NO_APP
	#APP
	vfmacc.vv	v4, v9, v13
	#NO_APP
	#APP
	vfmacc.vv	v7, v10, v13
	#NO_APP
	#APP
	vfmacc.vv	v2, v11, v13
	#NO_APP
	flw	fa5, 132(a5)
	#APP
	vfslide1down.vf	v9, v11, fa5
	#NO_APP
	flw	fa5, 136(a5)
	add	s1, s1, t2
	add	a3, a3, a1
	add	a2, a2, a1
	#APP
	vfslide1down.vf	v10, v9, fa5
	#NO_APP
	#APP
	vfmacc.vv	v5, v9, v13
	#NO_APP
	#APP
	vfmacc.vv	v8, v10, v13
	#NO_APP
	add	a5, a5, a1
	blt	s1, a0, .LBB1_13
# %bb.14:                               #   in Loop: Header=BB1_12 Depth=2
	addi	a4, a4, 136
	addi	t6, t6, 128
	addi	t5, t5, 136
	bne	t4, a0, .LBB1_12
# %bb.15:                               #   in Loop: Header=BB1_11 Depth=1
	add	t0, t0, a7
	add	t1, t1, a6
	add	t3, t3, a7
	j	.LBB1_11
.Lfunc_end1:
	.size	dweight, .Lfunc_end1-dweight
                                        # -- End function
	.section	.text.kernel,"ax",@progbits
	.globl	kernel                          # -- Begin function kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
# %bb.0:
	addi	sp, sp, -16
	sd	ra, 8(sp)                       # 8-byte Folded Spill
	call	prepare
	call	dweight
.Lfunc_end2:
	.size	kernel, .Lfunc_end2-kernel
                                        # -- End function
	.section	.text.prepare,"ax",@progbits
	.p2align	1                               # -- Begin function prepare
	.type	prepare,@function
prepare:                                # @prepare
# %bb.0:
	addi	sp, sp, -128
	sd	ra, 120(sp)                     # 8-byte Folded Spill
	sd	s0, 112(sp)                     # 8-byte Folded Spill
	sd	s1, 104(sp)                     # 8-byte Folded Spill
	sd	s2, 96(sp)                      # 8-byte Folded Spill
	sd	s3, 88(sp)                      # 8-byte Folded Spill
	sd	s4, 80(sp)                      # 8-byte Folded Spill
	sd	s5, 72(sp)                      # 8-byte Folded Spill
	sd	s6, 64(sp)                      # 8-byte Folded Spill
	sd	s7, 56(sp)                      # 8-byte Folded Spill
	sd	s8, 48(sp)                      # 8-byte Folded Spill
	sd	s9, 40(sp)                      # 8-byte Folded Spill
	sd	s10, 32(sp)                     # 8-byte Folded Spill
	sd	s11, 24(sp)                     # 8-byte Folded Spill
	call	zero
	li	a2, 0
.Lpcrel_hi7:
	auipc	a0, %pcrel_hi(I+140)
.Lpcrel_hi8:
	auipc	a1, %pcrel_hi(input)
	lui	s3, 1
	li	s4, 32
	addi	s6, a0, %pcrel_lo(.Lpcrel_hi7)
	addi	s9, a1, %pcrel_lo(.Lpcrel_hi8)
	addiw	s8, s3, 528
	lui	a0, 36
	addiw	a0, a0, 512
	sd	a0, 0(sp)                       # 8-byte Folded Spill
	mv	s2, s9
.LBB3_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB3_2 Depth 2
                                        #       Child Loop BB3_3 Depth 3
	li	s11, 0
	sd	a2, 16(sp)                      # 8-byte Folded Spill
	slli	a0, a2, 17
	or	s5, a0, s3
	sd	s6, 8(sp)                       # 8-byte Folded Spill
	mv	s10, s2
.LBB3_2:                                #   Parent Loop BB3_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB3_3 Depth 3
	slli	a0, s11, 12
	add	a0, a0, s5
	add	s7, s9, a0
	mv	s0, s6
	mv	s1, s10
.LBB3_3:                                #   Parent Loop BB3_1 Depth=1
                                        #     Parent Loop BB3_2 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	mv	a0, s0
	mv	a1, s1
	call	copy_row
	addi	s1, s1, 128
	addi	s0, s0, 136
	bne	s1, s7, .LBB3_3
# %bb.4:                                #   in Loop: Header=BB3_2 Depth=2
	addi	s11, s11, 1
	add	s10, s10, s3
	add	s6, s6, s8
	bne	s11, s4, .LBB3_2
# %bb.5:                                #   in Loop: Header=BB3_1 Depth=1
	ld	a2, 16(sp)                      # 8-byte Folded Reload
	addi	a2, a2, 1
	lui	a0, 32
	add	s2, s2, a0
	ld	s6, 8(sp)                       # 8-byte Folded Reload
	ld	a0, 0(sp)                       # 8-byte Folded Reload
	add	s6, s6, a0
	bne	a2, s4, .LBB3_1
# %bb.6:
	ld	ra, 120(sp)                     # 8-byte Folded Reload
	ld	s0, 112(sp)                     # 8-byte Folded Reload
	ld	s1, 104(sp)                     # 8-byte Folded Reload
	ld	s2, 96(sp)                      # 8-byte Folded Reload
	ld	s3, 88(sp)                      # 8-byte Folded Reload
	ld	s4, 80(sp)                      # 8-byte Folded Reload
	ld	s5, 72(sp)                      # 8-byte Folded Reload
	ld	s6, 64(sp)                      # 8-byte Folded Reload
	ld	s7, 56(sp)                      # 8-byte Folded Reload
	ld	s8, 48(sp)                      # 8-byte Folded Reload
	ld	s9, 40(sp)                      # 8-byte Folded Reload
	ld	s10, 32(sp)                     # 8-byte Folded Reload
	ld	s11, 24(sp)                     # 8-byte Folded Reload
	addi	sp, sp, 128
	ret
.Lfunc_end3:
	.size	prepare, .Lfunc_end3-prepare
                                        # -- End function
	.section	.text.observe,"ax",@progbits
	.globl	observe                         # -- Begin function observe
	.p2align	1
	.type	observe,@function
observe:                                # @observe
# %bb.0:
	slli	a0, a0, 2
.Lpcrel_hi9:
	auipc	a1, %pcrel_hi(D)
	addi	a1, a1, %pcrel_lo(.Lpcrel_hi9)
	add	a0, a0, a1
	flw	fa0, 0(a0)
	ret
.Lfunc_end4:
	.size	observe, .Lfunc_end4-observe
                                        # -- End function
	.section	.text.zero,"ax",@progbits
	.p2align	1                               # -- Begin function zero
	.type	zero,@function
zero:                                   # @zero
# %bb.0:
	lui	a0, 289
.Lpcrel_hi10:
	auipc	a1, %pcrel_hi(I)
	addi	a1, a1, %pcrel_lo(.Lpcrel_hi10)
.LBB5_1:                                # =>This Inner Loop Header: Depth=1
	#APP
	vsetvli	a2, a0, e32, m8, ta, ma
	#NO_APP
	#APP
	vmv.v.i	v24, 0
	vse32.v	v24, (a1)
	#NO_APP
	slli	a3, a2, 2
	sub	a0, a0, a2
	add	a1, a1, a3
	bnez	a0, .LBB5_1
# %bb.2:
	ret
.Lfunc_end5:
	.size	zero, .Lfunc_end5-zero
                                        # -- End function
	.section	.text.copy_row,"ax",@progbits
	.p2align	1                               # -- Begin function copy_row
	.type	copy_row,@function
copy_row:                               # @copy_row
# %bb.0:
	li	a2, 32
.LBB6_1:                                # =>This Inner Loop Header: Depth=1
	#APP
	vsetvli	a3, a2, e32, m8, ta, ma
	#NO_APP
	#APP
	vle32.v	v24, (a1)
	vse32.v	v24, (a0)
	#NO_APP
	slli	a4, a3, 2
	sub	a2, a2, a3
	add	a0, a0, a4
	add	a1, a1, a4
	bnez	a2, .LBB6_1
# %bb.2:
	ret
.Lfunc_end6:
	.size	copy_row, .Lfunc_end6-copy_row
                                        # -- End function
	.type	D,@object                       # @D
	.section	.bss.D,"aw",@nobits
	.globl	D
	.p2align	6, 0x0
D:
	.zero	36864
	.size	D, 36864

	.type	W,@object                       # @W
	.section	.bss.W,"aw",@nobits
	.globl	W
	.p2align	6, 0x0
W:
	.zero	4194304
	.size	W, 4194304

	.type	I,@object                       # @I
	.section	.bss.I,"aw",@nobits
	.globl	I
	.p2align	6, 0x0
I:
	.zero	4734976
	.size	I, 4734976

	.type	active_kernel,@object           # @active_kernel
	.section	.bss.active_kernel,"aw",@nobits
	.globl	active_kernel
	.p2align	2, 0x0
active_kernel:
	.word	0                               # 0x0
	.size	active_kernel, 4

	.type	input,@object                   # @input
	.section	.bss.input,"aw",@nobits
	.p2align	6, 0x0
input:
	.zero	4194304
	.size	input, 4194304

	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
	.addrsig_sym W
	.addrsig_sym I
	.addrsig_sym input
