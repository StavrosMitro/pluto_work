	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"rvv.c"
	.section	.text.kernel,"ax",@progbits
	.globl	kernel                          # -- Begin function kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
# %bb.0:
	addi	sp, sp, -464
	sd	ra, 456(sp)                     # 8-byte Folded Spill
	sd	s0, 448(sp)                     # 8-byte Folded Spill
	sd	s1, 440(sp)                     # 8-byte Folded Spill
	sd	s2, 432(sp)                     # 8-byte Folded Spill
	sd	s3, 424(sp)                     # 8-byte Folded Spill
	sd	s4, 416(sp)                     # 8-byte Folded Spill
	sd	s5, 408(sp)                     # 8-byte Folded Spill
	sd	s6, 400(sp)                     # 8-byte Folded Spill
	sd	s7, 392(sp)                     # 8-byte Folded Spill
	sd	s8, 384(sp)                     # 8-byte Folded Spill
	sd	s9, 376(sp)                     # 8-byte Folded Spill
	sd	s10, 368(sp)                    # 8-byte Folded Spill
	sd	s11, 360(sp)                    # 8-byte Folded Spill
	li	a6, 0
	sd	zero, 344(sp)                   # 8-byte Folded Spill
	lui	a0, 10
	li	a3, 9
	li	a1, 8
.Lpcrel_hi0:
	auipc	a2, %pcrel_hi(I)
.Lpcrel_hi1:
	auipc	a4, %pcrel_hi(W)
	li	a5, 1
	sd	a5, 136(sp)                     # 8-byte Folded Spill
	li	s11, 16
	lui	a7, 162
	lui	a5, 9
	lui	s5, 1
	lui	s8, 2
	addiw	ra, a0, 512
	slli	s10, a3, 8
	#APP
	vsetvli	a0, a1, e32, m1, ta, ma
	#NO_APP
	addi	s9, a2, %pcrel_lo(.Lpcrel_hi0)
	addi	a0, a4, %pcrel_lo(.Lpcrel_hi1)
	addiw	a1, a5, 1272
	sd	a1, 0(sp)                       # 8-byte Folded Spill
	addi	a2, s9, 132
	addi	a1, a0, 416
	sd	a1, 312(sp)                     # 8-byte Folded Spill
	addi	a3, s9, 248
	addi	a4, s9, 392
	addi	a5, s9, 504
	addi	s0, s9, 1272
	sd	a0, 320(sp)                     # 8-byte Folded Spill
	addi	a0, a0, 2047
	addi	a0, a0, 161
	sd	a0, 144(sp)                     # 8-byte Folded Spill
	li	a0, 16
	sd	a0, 352(sp)                     # 8-byte Folded Spill
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_7 Depth 4
                                        #           Child Loop BB0_8 Depth 5
                                        #             Child Loop BB0_9 Depth 6
                                        #         Child Loop BB0_16 Depth 4
                                        #           Child Loop BB0_17 Depth 5
                                        #             Child Loop BB0_18 Depth 6
                                        #       Child Loop BB0_23 Depth 3
                                        #         Child Loop BB0_27 Depth 4
                                        #           Child Loop BB0_28 Depth 5
                                        #             Child Loop BB0_29 Depth 6
                                        #         Child Loop BB0_36 Depth 4
                                        #           Child Loop BB0_37 Depth 5
                                        #             Child Loop BB0_38 Depth 6
                                        #       Child Loop BB0_43 Depth 3
                                        #         Child Loop BB0_47 Depth 4
                                        #           Child Loop BB0_48 Depth 5
                                        #             Child Loop BB0_49 Depth 6
                                        #         Child Loop BB0_56 Depth 4
                                        #           Child Loop BB0_57 Depth 5
                                        #             Child Loop BB0_58 Depth 6
                                        #       Child Loop BB0_63 Depth 3
                                        #         Child Loop BB0_67 Depth 4
                                        #           Child Loop BB0_68 Depth 5
                                        #             Child Loop BB0_69 Depth 6
                                        #         Child Loop BB0_76 Depth 4
                                        #           Child Loop BB0_77 Depth 5
	li	s1, 0
	sd	a6, 48(sp)                      # 8-byte Folded Spill
	mul	a0, a6, a7
	ld	a1, 0(sp)                       # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 88(sp)                      # 8-byte Folded Spill
	or	a0, s10, a0
	addi	a1, a0, 248
	sd	a1, 80(sp)                      # 8-byte Folded Spill
	addi	a1, a0, 136
	sd	a1, 72(sp)                      # 8-byte Folded Spill
	addi	a1, a0, -8
	sd	a1, 64(sp)                      # 8-byte Folded Spill
	addi	a0, a0, -124
	sd	a0, 56(sp)                      # 8-byte Folded Spill
	sd	s0, 8(sp)                       # 8-byte Folded Spill
	sd	s0, 128(sp)                     # 8-byte Folded Spill
	sd	a5, 16(sp)                      # 8-byte Folded Spill
	sd	a5, 120(sp)                     # 8-byte Folded Spill
	sd	a4, 24(sp)                      # 8-byte Folded Spill
	sd	a4, 112(sp)                     # 8-byte Folded Spill
	sd	a3, 32(sp)                      # 8-byte Folded Spill
	sd	a3, 104(sp)                     # 8-byte Folded Spill
	sd	a2, 40(sp)                      # 8-byte Folded Spill
	mv	a4, a2
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_7 Depth 4
                                        #           Child Loop BB0_8 Depth 5
                                        #             Child Loop BB0_9 Depth 6
                                        #         Child Loop BB0_16 Depth 4
                                        #           Child Loop BB0_17 Depth 5
                                        #             Child Loop BB0_18 Depth 6
                                        #       Child Loop BB0_23 Depth 3
                                        #         Child Loop BB0_27 Depth 4
                                        #           Child Loop BB0_28 Depth 5
                                        #             Child Loop BB0_29 Depth 6
                                        #         Child Loop BB0_36 Depth 4
                                        #           Child Loop BB0_37 Depth 5
                                        #             Child Loop BB0_38 Depth 6
                                        #       Child Loop BB0_43 Depth 3
                                        #         Child Loop BB0_47 Depth 4
                                        #           Child Loop BB0_48 Depth 5
                                        #             Child Loop BB0_49 Depth 6
                                        #         Child Loop BB0_56 Depth 4
                                        #           Child Loop BB0_57 Depth 5
                                        #             Child Loop BB0_58 Depth 6
                                        #       Child Loop BB0_63 Depth 3
                                        #         Child Loop BB0_67 Depth 4
                                        #           Child Loop BB0_68 Depth 5
                                        #             Child Loop BB0_69 Depth 6
                                        #         Child Loop BB0_76 Depth 4
                                        #           Child Loop BB0_77 Depth 5
	li	a3, 0
	li	a0, 0
	sd	s1, 192(sp)                     # 8-byte Folded Spill
	mul	a1, s1, s10
	ld	a2, 88(sp)                      # 8-byte Folded Reload
	add	a2, a2, a1
	sd	a2, 184(sp)                     # 8-byte Folded Spill
	ld	a2, 80(sp)                      # 8-byte Folded Reload
	add	a2, a2, a1
	sd	a2, 176(sp)                     # 8-byte Folded Spill
	ld	a2, 72(sp)                      # 8-byte Folded Reload
	add	a2, a2, a1
	sd	a2, 168(sp)                     # 8-byte Folded Spill
	ld	a2, 64(sp)                      # 8-byte Folded Reload
	add	a2, a2, a1
	sd	a2, 160(sp)                     # 8-byte Folded Spill
	ld	a2, 56(sp)                      # 8-byte Folded Reload
	add	a1, a1, a2
	sd	a1, 152(sp)                     # 8-byte Folded Spill
	sd	a4, 96(sp)                      # 8-byte Folded Spill
	mv	t4, a4
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_7 Depth 4
                                        #           Child Loop BB0_8 Depth 5
                                        #             Child Loop BB0_9 Depth 6
                                        #         Child Loop BB0_16 Depth 4
                                        #           Child Loop BB0_17 Depth 5
                                        #             Child Loop BB0_18 Depth 6
	mv	t1, a0
	ld	a0, 136(sp)                     # 8-byte Folded Reload
	andi	a1, a0, 1
	ld	t2, 192(sp)                     # 8-byte Folded Reload
	slli	s3, t2, 13
	slli	t2, t2, 15
.Lpcrel_hi2:
	auipc	a0, %pcrel_hi(O)
	slli	a6, t1, 8
	addi	t3, t1, 1
	addi	s2, a0, %pcrel_lo(.Lpcrel_hi2)
	sd	t1, 296(sp)                     # 8-byte Folded Spill
	addi	t1, t1, 2
	sd	a1, 336(sp)                     # 8-byte Folded Spill
	beqz	a1, .LBB0_5
# %bb.4:                                #   in Loop: Header=BB0_3 Depth=3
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
	#APP
	vmv.v.i	v27, 0
	#NO_APP
	#APP
	vmv.v.i	v28, 0
	#NO_APP
	#APP
	vmv.v.i	v29, 0
	#NO_APP
	j	.LBB0_6
.LBB0_5:                                #   in Loop: Header=BB0_3 Depth=3
	sub	a1, t2, s3
	slli	a2, t3, 8
	slli	a4, t1, 8
	add	a1, a1, s2
	add	s1, a1, a6
	add	a0, a1, s8
	add	a5, a1, a2
	add	a1, a1, a4
	#APP
	vle32.v	v0, (s1)
	#NO_APP
	add	s0, a0, a6
	add	a2, a2, a0
	add	a0, a0, a4
	addi	a4, s1, 32
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	#APP
	vle32.v	v2, (a5)
	#NO_APP
	#APP
	vle32.v	v3, (a2)
	#NO_APP
	#APP
	vle32.v	v4, (a1)
	#NO_APP
	#APP
	vle32.v	v5, (a0)
	#NO_APP
	#APP
	vle32.v	v6, (a4)
	#NO_APP
	addi	a4, s0, 32
	#APP
	vle32.v	v7, (a4)
	#NO_APP
	addi	a4, a5, 32
	#APP
	vle32.v	v8, (a4)
	#NO_APP
	addi	a4, a2, 32
	#APP
	vle32.v	v9, (a4)
	#NO_APP
	addi	a4, a1, 32
	#APP
	vle32.v	v10, (a4)
	#NO_APP
	addi	a4, a0, 32
	#APP
	vle32.v	v11, (a4)
	#NO_APP
	addi	a4, s1, 64
	#APP
	vle32.v	v12, (a4)
	#NO_APP
	addi	a4, s0, 64
	#APP
	vle32.v	v13, (a4)
	#NO_APP
	addi	a4, a5, 64
	#APP
	vle32.v	v14, (a4)
	#NO_APP
	addi	a4, a2, 64
	#APP
	vle32.v	v15, (a4)
	#NO_APP
	addi	a4, a1, 64
	#APP
	vle32.v	v16, (a4)
	#NO_APP
	addi	a4, a0, 64
	#APP
	vle32.v	v17, (a4)
	#NO_APP
	addi	a4, s1, 96
	#APP
	vle32.v	v18, (a4)
	#NO_APP
	addi	a4, s0, 96
	#APP
	vle32.v	v19, (a4)
	#NO_APP
	addi	a4, a5, 96
	#APP
	vle32.v	v20, (a4)
	#NO_APP
	addi	a4, a2, 96
	#APP
	vle32.v	v21, (a4)
	#NO_APP
	addi	a4, a1, 96
	addi	s1, s1, 128
	addi	a5, a5, 128
	addi	a1, a1, 128
	#APP
	vle32.v	v22, (a4)
	#NO_APP
	addi	a4, a0, 96
	addi	s0, s0, 128
	addi	a2, a2, 128
	#APP
	vle32.v	v23, (a4)
	#NO_APP
	#APP
	vle32.v	v24, (s1)
	#NO_APP
	#APP
	vle32.v	v25, (s0)
	#NO_APP
	#APP
	vle32.v	v26, (a5)
	#NO_APP
	#APP
	vle32.v	v27, (a2)
	#NO_APP
	#APP
	vle32.v	v28, (a1)
	#NO_APP
	addi	a0, a0, 128
	#APP
	vle32.v	v29, (a0)
	#NO_APP
.LBB0_6:                                #   in Loop: Header=BB0_3 Depth=3
	li	a7, 0
	slli	a0, a3, 2
	sd	a3, 304(sp)                     # 8-byte Folded Spill
	slli	a1, a3, 4
	sub	a1, a1, a0
	ld	s7, 152(sp)                     # 8-byte Folded Reload
	add	s7, s7, a1
	mv	t0, t4
	ld	t5, 320(sp)                     # 8-byte Folded Reload
	ld	t6, 344(sp)                     # 8-byte Folded Reload
.LBB0_7:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_8 Depth 5
                                        #             Child Loop BB0_9 Depth 6
	li	s0, 0
	mul	a0, a7, ra
	add	a0, a0, s7
	mv	a2, t0
	mv	a5, t5
.LBB0_8:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        #         Parent Loop BB0_7 Depth=4
                                        # =>        This Loop Header: Depth=5
                                        #             Child Loop BB0_9 Depth 6
	mul	a1, s0, s10
	add	a1, a1, a0
	add	s1, s9, a1
	mv	a1, a2
	mv	a4, a5
.LBB0_9:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        #         Parent Loop BB0_7 Depth=4
                                        #           Parent Loop BB0_8 Depth=5
                                        # =>          This Inner Loop Header: Depth=6
	#APP
	vle32.v	v30, (a4)
	#NO_APP
	flw	fa5, -132(a1)
	addi	a3, a4, 256
	#APP
	vfmacc.vf	v0, fa5, v30
	#NO_APP
	#APP
	vle32.v	v31, (a3)
	#NO_APP
	flw	fa5, -4(a1)
	#APP
	vfmacc.vf	v1, fa5, v30
	#NO_APP
	flw	fa5, -128(a1)
	#APP
	vfmacc.vf	v2, fa5, v30
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfmacc.vf	v3, fa5, v30
	#NO_APP
	flw	fa5, -124(a1)
	#APP
	vfmacc.vf	v4, fa5, v30
	#NO_APP
	flw	fa5, 4(a1)
	#APP
	vfmacc.vf	v5, fa5, v30
	#NO_APP
	flw	fa5, -4(a1)
	#APP
	vfmacc.vf	v0, fa5, v31
	#NO_APP
	flw	fa5, 124(a1)
	#APP
	vfmacc.vf	v1, fa5, v31
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfmacc.vf	v2, fa5, v31
	#NO_APP
	flw	fa5, 128(a1)
	#APP
	vfmacc.vf	v3, fa5, v31
	#NO_APP
	flw	fa5, 4(a1)
	#APP
	vfmacc.vf	v4, fa5, v31
	#NO_APP
	flw	fa5, 132(a1)
	addi	a3, a4, 32
	#APP
	vfmacc.vf	v5, fa5, v31
	#NO_APP
	#APP
	vle32.v	v30, (a3)
	#NO_APP
	flw	fa5, -132(a1)
	addi	a3, a4, 288
	#APP
	vfmacc.vf	v6, fa5, v30
	#NO_APP
	#APP
	vle32.v	v31, (a3)
	#NO_APP
	flw	fa5, -4(a1)
	#APP
	vfmacc.vf	v7, fa5, v30
	#NO_APP
	flw	fa5, -128(a1)
	#APP
	vfmacc.vf	v8, fa5, v30
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfmacc.vf	v9, fa5, v30
	#NO_APP
	flw	fa5, -124(a1)
	#APP
	vfmacc.vf	v10, fa5, v30
	#NO_APP
	flw	fa5, 4(a1)
	#APP
	vfmacc.vf	v11, fa5, v30
	#NO_APP
	flw	fa5, -4(a1)
	#APP
	vfmacc.vf	v6, fa5, v31
	#NO_APP
	flw	fa5, 124(a1)
	#APP
	vfmacc.vf	v7, fa5, v31
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfmacc.vf	v8, fa5, v31
	#NO_APP
	flw	fa5, 128(a1)
	#APP
	vfmacc.vf	v9, fa5, v31
	#NO_APP
	flw	fa5, 4(a1)
	#APP
	vfmacc.vf	v10, fa5, v31
	#NO_APP
	flw	fa5, 132(a1)
	addi	a3, a4, 64
	#APP
	vfmacc.vf	v11, fa5, v31
	#NO_APP
	#APP
	vle32.v	v30, (a3)
	#NO_APP
	flw	fa5, -132(a1)
	addi	a3, a4, 320
	#APP
	vfmacc.vf	v12, fa5, v30
	#NO_APP
	#APP
	vle32.v	v31, (a3)
	#NO_APP
	flw	fa5, -4(a1)
	#APP
	vfmacc.vf	v13, fa5, v30
	#NO_APP
	flw	fa5, -128(a1)
	#APP
	vfmacc.vf	v14, fa5, v30
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfmacc.vf	v15, fa5, v30
	#NO_APP
	flw	fa5, -124(a1)
	#APP
	vfmacc.vf	v16, fa5, v30
	#NO_APP
	flw	fa5, 4(a1)
	#APP
	vfmacc.vf	v17, fa5, v30
	#NO_APP
	flw	fa5, -4(a1)
	#APP
	vfmacc.vf	v12, fa5, v31
	#NO_APP
	flw	fa5, 124(a1)
	#APP
	vfmacc.vf	v13, fa5, v31
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfmacc.vf	v14, fa5, v31
	#NO_APP
	flw	fa5, 128(a1)
	#APP
	vfmacc.vf	v15, fa5, v31
	#NO_APP
	flw	fa5, 4(a1)
	#APP
	vfmacc.vf	v16, fa5, v31
	#NO_APP
	flw	fa5, 132(a1)
	addi	a3, a4, 96
	#APP
	vfmacc.vf	v17, fa5, v31
	#NO_APP
	#APP
	vle32.v	v30, (a3)
	#NO_APP
	flw	fa5, -132(a1)
	addi	a3, a4, 352
	#APP
	vfmacc.vf	v18, fa5, v30
	#NO_APP
	#APP
	vle32.v	v31, (a3)
	#NO_APP
	flw	fa5, -4(a1)
	#APP
	vfmacc.vf	v19, fa5, v30
	#NO_APP
	flw	fa5, -128(a1)
	#APP
	vfmacc.vf	v20, fa5, v30
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfmacc.vf	v21, fa5, v30
	#NO_APP
	flw	fa5, -124(a1)
	#APP
	vfmacc.vf	v22, fa5, v30
	#NO_APP
	flw	fa5, 4(a1)
	#APP
	vfmacc.vf	v23, fa5, v30
	#NO_APP
	flw	fa5, -4(a1)
	#APP
	vfmacc.vf	v18, fa5, v31
	#NO_APP
	flw	fa5, 124(a1)
	#APP
	vfmacc.vf	v19, fa5, v31
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfmacc.vf	v20, fa5, v31
	#NO_APP
	flw	fa5, 128(a1)
	#APP
	vfmacc.vf	v21, fa5, v31
	#NO_APP
	flw	fa5, 4(a1)
	#APP
	vfmacc.vf	v22, fa5, v31
	#NO_APP
	flw	fa5, 132(a1)
	addi	a3, a4, 128
	#APP
	vfmacc.vf	v23, fa5, v31
	#NO_APP
	#APP
	vle32.v	v30, (a3)
	#NO_APP
	flw	fa5, -132(a1)
	addi	a3, a4, 384
	#APP
	vfmacc.vf	v24, fa5, v30
	#NO_APP
	#APP
	vle32.v	v31, (a3)
	#NO_APP
	flw	fa5, -4(a1)
	#APP
	vfmacc.vf	v25, fa5, v30
	#NO_APP
	flw	fa5, -128(a1)
	#APP
	vfmacc.vf	v26, fa5, v30
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfmacc.vf	v27, fa5, v30
	#NO_APP
	flw	fa5, -124(a1)
	#APP
	vfmacc.vf	v28, fa5, v30
	#NO_APP
	flw	fa5, 4(a1)
	#APP
	vfmacc.vf	v29, fa5, v30
	#NO_APP
	flw	fa5, -4(a1)
	#APP
	vfmacc.vf	v24, fa5, v31
	#NO_APP
	flw	fa5, 124(a1)
	#APP
	vfmacc.vf	v25, fa5, v31
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfmacc.vf	v26, fa5, v31
	#NO_APP
	flw	fa5, 128(a1)
	#APP
	vfmacc.vf	v27, fa5, v31
	#NO_APP
	flw	fa5, 4(a1)
	#APP
	vfmacc.vf	v28, fa5, v31
	#NO_APP
	flw	fa5, 132(a1)
	addi	a1, a1, 256
	#APP
	vfmacc.vf	v29, fa5, v31
	#NO_APP
	addi	a4, a4, 512
	bne	a1, s1, .LBB0_9
# %bb.10:                               #   in Loop: Header=BB0_8 Depth=5
	addi	s0, s0, 1
	add	a5, a5, s5
	addi	a1, a2, 2047
	addi	a2, a1, 257
	bne	s0, s11, .LBB0_8
# %bb.11:                               #   in Loop: Header=BB0_7 Depth=4
	addi	t6, t6, 1
	lui	a0, 16
	add	t5, t5, a0
	add	t0, t0, ra
	addi	a7, a7, 1
	ld	a0, 352(sp)                     # 8-byte Folded Reload
	bne	t6, a0, .LBB0_7
# %bb.12:                               #   in Loop: Header=BB0_3 Depth=3
	sd	t4, 224(sp)                     # 8-byte Folded Spill
	sub	a0, t2, s3
	slli	t3, t3, 8
	slli	t1, t1, 8
	add	a2, s2, a0
	add	a0, a2, a6
	add	s1, a2, s8
	add	a4, a2, t3
	sd	a2, 328(sp)                     # 8-byte Folded Spill
	add	a2, a2, t1
	#APP
	vse32.v	v0, (a0)
	#NO_APP
	add	a6, a6, s1
	add	s0, s1, t3
	add	s1, s1, t1
	addi	t4, a0, 32
	addi	a7, a4, 32
	addi	t0, a2, 32
	addi	t1, a0, 64
	addi	t3, a4, 64
	addi	t5, a2, 64
	addi	t2, a0, 96
	addi	t6, a4, 96
	addi	s2, a2, 96
	addi	s3, a0, 128
	addi	s4, a4, 128
	addi	s8, a2, 128
	#APP
	vse32.v	v1, (a6)
	#NO_APP
	#APP
	vse32.v	v2, (a4)
	#NO_APP
	#APP
	vse32.v	v3, (s0)
	#NO_APP
	#APP
	vse32.v	v4, (a2)
	#NO_APP
	#APP
	vse32.v	v5, (s1)
	#NO_APP
	#APP
	vse32.v	v6, (t4)
	#NO_APP
	addi	a3, a6, 32
	#APP
	vse32.v	v7, (a3)
	#NO_APP
	addi	s6, a0, 160
	#APP
	vse32.v	v8, (a7)
	#NO_APP
	addi	a3, s0, 32
	#APP
	vse32.v	v9, (a3)
	#NO_APP
	addi	t4, a4, 160
	#APP
	vse32.v	v10, (t0)
	#NO_APP
	addi	a3, s1, 32
	#APP
	vse32.v	v11, (a3)
	#NO_APP
	addi	t0, a2, 160
	#APP
	vse32.v	v12, (t1)
	#NO_APP
	addi	a3, a6, 64
	#APP
	vse32.v	v13, (a3)
	#NO_APP
	addi	t1, a0, 192
	#APP
	vse32.v	v14, (t3)
	#NO_APP
	addi	a3, s0, 64
	#APP
	vse32.v	v15, (a3)
	#NO_APP
	addi	a7, a4, 192
	#APP
	vse32.v	v16, (t5)
	#NO_APP
	addi	a3, s1, 64
	#APP
	vse32.v	v17, (a3)
	#NO_APP
	addi	t5, a2, 192
	addi	t3, a0, 224
	#APP
	vse32.v	v18, (t2)
	#NO_APP
	addi	a0, a6, 96
	#APP
	vse32.v	v19, (a0)
	#NO_APP
	addi	a0, s0, 96
	#APP
	vse32.v	v20, (t6)
	#NO_APP
	addi	a3, s1, 96
	#APP
	vse32.v	v21, (a0)
	#NO_APP
	addi	a0, a6, 128
	#APP
	vse32.v	v22, (s2)
	#NO_APP
	addi	a1, s0, 128
	#APP
	vse32.v	v23, (a3)
	#NO_APP
	addi	a3, s1, 128
	#APP
	vse32.v	v24, (s3)
	#NO_APP
	addi	s3, a6, 160
	#APP
	vse32.v	v25, (a0)
	#NO_APP
	addi	t6, s0, 160
	#APP
	vse32.v	v26, (s4)
	#NO_APP
	addi	a5, s1, 160
	#APP
	vse32.v	v27, (a1)
	#NO_APP
	addi	a0, a6, 192
	#APP
	vse32.v	v28, (s8)
	#NO_APP
	addi	a1, s0, 192
	#APP
	vse32.v	v29, (a3)
	#NO_APP
	addi	a3, s1, 192
	addi	a6, a6, 224
	addi	a4, a4, 224
	addi	s0, s0, 224
	addi	t2, a2, 224
	addi	s1, s1, 224
	ld	a2, 336(sp)                     # 8-byte Folded Reload
	sd	s6, 288(sp)                     # 8-byte Folded Spill
	sd	t0, 280(sp)                     # 8-byte Folded Spill
	sd	a7, 272(sp)                     # 8-byte Folded Spill
	sd	s1, 264(sp)                     # 8-byte Folded Spill
	sd	t2, 256(sp)                     # 8-byte Folded Spill
	sd	s0, 248(sp)                     # 8-byte Folded Spill
	sd	a4, 240(sp)                     # 8-byte Folded Spill
	sd	a3, 232(sp)                     # 8-byte Folded Spill
	sd	a1, 216(sp)                     # 8-byte Folded Spill
	sd	a0, 208(sp)                     # 8-byte Folded Spill
	sd	a5, 200(sp)                     # 8-byte Folded Spill
	beqz	a2, .LBB0_14
# %bb.13:                               #   in Loop: Header=BB0_3 Depth=3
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
	j	.LBB0_15
.LBB0_14:                               #   in Loop: Header=BB0_3 Depth=3
	#APP
	vle32.v	v0, (s6)
	#NO_APP
	#APP
	vle32.v	v1, (s3)
	#NO_APP
	#APP
	vle32.v	v2, (t4)
	#NO_APP
	#APP
	vle32.v	v3, (t6)
	#NO_APP
	#APP
	vle32.v	v4, (t0)
	#NO_APP
	#APP
	vle32.v	v5, (a5)
	#NO_APP
	#APP
	vle32.v	v6, (t1)
	#NO_APP
	#APP
	vle32.v	v7, (a0)
	#NO_APP
	#APP
	vle32.v	v8, (a7)
	#NO_APP
	#APP
	vle32.v	v9, (a1)
	#NO_APP
	#APP
	vle32.v	v10, (t5)
	#NO_APP
	#APP
	vle32.v	v11, (a3)
	#NO_APP
	#APP
	vle32.v	v12, (t3)
	#NO_APP
	#APP
	vle32.v	v13, (a6)
	#NO_APP
	#APP
	vle32.v	v14, (a4)
	#NO_APP
	#APP
	vle32.v	v15, (s0)
	#NO_APP
	#APP
	vle32.v	v16, (t2)
	#NO_APP
	#APP
	vle32.v	v17, (s1)
	#NO_APP
.LBB0_15:                               #   in Loop: Header=BB0_3 Depth=3
	mv	a5, t4
	mv	a1, t1
	mv	a7, t3
	li	t1, 0
	ld	s8, 224(sp)                     # 8-byte Folded Reload
	mv	t0, s8
	ld	a4, 312(sp)                     # 8-byte Folded Reload
	ld	a2, 344(sp)                     # 8-byte Folded Reload
.LBB0_16:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_17 Depth 5
                                        #             Child Loop BB0_18 Depth 6
	li	s1, 0
	mul	s6, t1, ra
	add	s6, s6, s7
	mv	t2, s8
	mv	s4, a4
.LBB0_17:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        #         Parent Loop BB0_16 Depth=4
                                        # =>        This Loop Header: Depth=5
                                        #             Child Loop BB0_18 Depth 6
	mul	a3, s1, s10
	add	a3, a3, s6
	add	t4, s9, a3
	mv	t3, t2
	mv	s2, s4
.LBB0_18:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        #         Parent Loop BB0_16 Depth=4
                                        #           Parent Loop BB0_17 Depth=5
                                        # =>          This Inner Loop Header: Depth=6
	addi	a3, s2, -256
	#APP
	vle32.v	v18, (a3)
	#NO_APP
	flw	fa5, -132(t3)
	#APP
	vfmacc.vf	v0, fa5, v18
	#NO_APP
	#APP
	vle32.v	v19, (s2)
	#NO_APP
	flw	fa5, -4(t3)
	#APP
	vfmacc.vf	v1, fa5, v18
	#NO_APP
	flw	fa5, -128(t3)
	#APP
	vfmacc.vf	v2, fa5, v18
	#NO_APP
	flw	fa5, 0(t3)
	#APP
	vfmacc.vf	v3, fa5, v18
	#NO_APP
	flw	fa5, -124(t3)
	#APP
	vfmacc.vf	v4, fa5, v18
	#NO_APP
	flw	fa5, 4(t3)
	#APP
	vfmacc.vf	v5, fa5, v18
	#NO_APP
	flw	fa5, -4(t3)
	#APP
	vfmacc.vf	v0, fa5, v19
	#NO_APP
	flw	fa5, 124(t3)
	#APP
	vfmacc.vf	v1, fa5, v19
	#NO_APP
	flw	fa5, 0(t3)
	#APP
	vfmacc.vf	v2, fa5, v19
	#NO_APP
	flw	fa5, 128(t3)
	#APP
	vfmacc.vf	v3, fa5, v19
	#NO_APP
	flw	fa5, 4(t3)
	#APP
	vfmacc.vf	v4, fa5, v19
	#NO_APP
	flw	fa5, 132(t3)
	addi	a3, s2, -224
	#APP
	vfmacc.vf	v5, fa5, v19
	#NO_APP
	#APP
	vle32.v	v18, (a3)
	#NO_APP
	flw	fa5, -132(t3)
	addi	a3, s2, 32
	#APP
	vfmacc.vf	v6, fa5, v18
	#NO_APP
	#APP
	vle32.v	v19, (a3)
	#NO_APP
	flw	fa5, -4(t3)
	#APP
	vfmacc.vf	v7, fa5, v18
	#NO_APP
	flw	fa5, -128(t3)
	#APP
	vfmacc.vf	v8, fa5, v18
	#NO_APP
	flw	fa5, 0(t3)
	#APP
	vfmacc.vf	v9, fa5, v18
	#NO_APP
	flw	fa5, -124(t3)
	#APP
	vfmacc.vf	v10, fa5, v18
	#NO_APP
	flw	fa5, 4(t3)
	#APP
	vfmacc.vf	v11, fa5, v18
	#NO_APP
	flw	fa5, -4(t3)
	#APP
	vfmacc.vf	v6, fa5, v19
	#NO_APP
	flw	fa5, 124(t3)
	#APP
	vfmacc.vf	v7, fa5, v19
	#NO_APP
	flw	fa5, 0(t3)
	#APP
	vfmacc.vf	v8, fa5, v19
	#NO_APP
	flw	fa5, 128(t3)
	#APP
	vfmacc.vf	v9, fa5, v19
	#NO_APP
	flw	fa5, 4(t3)
	#APP
	vfmacc.vf	v10, fa5, v19
	#NO_APP
	flw	fa5, 132(t3)
	addi	a3, s2, -192
	#APP
	vfmacc.vf	v11, fa5, v19
	#NO_APP
	#APP
	vle32.v	v18, (a3)
	#NO_APP
	flw	fa5, -132(t3)
	addi	a3, s2, 64
	#APP
	vfmacc.vf	v12, fa5, v18
	#NO_APP
	#APP
	vle32.v	v19, (a3)
	#NO_APP
	flw	fa5, -4(t3)
	#APP
	vfmacc.vf	v13, fa5, v18
	#NO_APP
	flw	fa5, -128(t3)
	#APP
	vfmacc.vf	v14, fa5, v18
	#NO_APP
	flw	fa5, 0(t3)
	#APP
	vfmacc.vf	v15, fa5, v18
	#NO_APP
	flw	fa5, -124(t3)
	#APP
	vfmacc.vf	v16, fa5, v18
	#NO_APP
	flw	fa5, 4(t3)
	#APP
	vfmacc.vf	v17, fa5, v18
	#NO_APP
	flw	fa5, -4(t3)
	#APP
	vfmacc.vf	v12, fa5, v19
	#NO_APP
	flw	fa5, 124(t3)
	#APP
	vfmacc.vf	v13, fa5, v19
	#NO_APP
	flw	fa5, 0(t3)
	#APP
	vfmacc.vf	v14, fa5, v19
	#NO_APP
	flw	fa5, 128(t3)
	#APP
	vfmacc.vf	v15, fa5, v19
	#NO_APP
	flw	fa5, 4(t3)
	#APP
	vfmacc.vf	v16, fa5, v19
	#NO_APP
	flw	fa5, 132(t3)
	addi	t3, t3, 256
	#APP
	vfmacc.vf	v17, fa5, v19
	#NO_APP
	addi	s2, s2, 512
	bne	t3, t4, .LBB0_18
# %bb.19:                               #   in Loop: Header=BB0_17 Depth=5
	addi	s1, s1, 1
	add	s4, s4, s5
	addi	a3, t2, 2047
	addi	t2, a3, 257
	bne	s1, s11, .LBB0_17
# %bb.20:                               #   in Loop: Header=BB0_16 Depth=4
	addi	a2, a2, 1
	lui	a3, 16
	add	a4, a4, a3
	add	s8, s8, ra
	addi	t1, t1, 1
	ld	a3, 352(sp)                     # 8-byte Folded Reload
	bne	a2, a3, .LBB0_16
# %bb.21:                               #   in Loop: Header=BB0_3 Depth=3
	ld	a2, 288(sp)                     # 8-byte Folded Reload
	#APP
	vse32.v	v0, (a2)
	#NO_APP
	#APP
	vse32.v	v1, (s3)
	#NO_APP
	#APP
	vse32.v	v2, (a5)
	#NO_APP
	#APP
	vse32.v	v3, (t6)
	#NO_APP
	ld	a2, 280(sp)                     # 8-byte Folded Reload
	#APP
	vse32.v	v4, (a2)
	#NO_APP
	ld	a0, 200(sp)                     # 8-byte Folded Reload
	#APP
	vse32.v	v5, (a0)
	#NO_APP
	#APP
	vse32.v	v6, (a1)
	#NO_APP
	ld	a0, 208(sp)                     # 8-byte Folded Reload
	#APP
	vse32.v	v7, (a0)
	#NO_APP
	ld	a0, 272(sp)                     # 8-byte Folded Reload
	#APP
	vse32.v	v8, (a0)
	#NO_APP
	ld	a0, 216(sp)                     # 8-byte Folded Reload
	#APP
	vse32.v	v9, (a0)
	#NO_APP
	#APP
	vse32.v	v10, (t5)
	#NO_APP
	ld	a0, 232(sp)                     # 8-byte Folded Reload
	#APP
	vse32.v	v11, (a0)
	#NO_APP
	#APP
	vse32.v	v12, (a7)
	#NO_APP
	#APP
	vse32.v	v13, (a6)
	#NO_APP
	ld	a0, 240(sp)                     # 8-byte Folded Reload
	#APP
	vse32.v	v14, (a0)
	#NO_APP
	ld	a0, 248(sp)                     # 8-byte Folded Reload
	#APP
	vse32.v	v15, (a0)
	#NO_APP
	ld	a0, 256(sp)                     # 8-byte Folded Reload
	#APP
	vse32.v	v16, (a0)
	#NO_APP
	ld	a0, 264(sp)                     # 8-byte Folded Reload
	#APP
	vse32.v	v17, (a0)
	#NO_APP
	ld	a2, 296(sp)                     # 8-byte Folded Reload
	addi	a0, a2, 3
	addi	t4, t0, 12
	ld	a3, 304(sp)                     # 8-byte Folded Reload
	addi	a3, a3, 1
	lui	s8, 2
	li	a1, 27
	bltu	a2, a1, .LBB0_3
# %bb.22:                               #   in Loop: Header=BB0_2 Depth=2
	li	t1, 0
	li	t2, 30
	ld	t6, 104(sp)                     # 8-byte Folded Reload
.LBB0_23:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_27 Depth 4
                                        #           Child Loop BB0_28 Depth 5
                                        #             Child Loop BB0_29 Depth 6
                                        #         Child Loop BB0_36 Depth 4
                                        #           Child Loop BB0_37 Depth 5
                                        #             Child Loop BB0_38 Depth 6
	slli	t5, t2, 8
	addiw	t3, s8, 32
	addiw	t0, s8, 64
	addiw	a7, s8, 96
	addiw	a6, s8, 128
	ld	a0, 336(sp)                     # 8-byte Folded Reload
	beqz	a0, .LBB0_25
# %bb.24:                               #   in Loop: Header=BB0_23 Depth=3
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
	j	.LBB0_26
.LBB0_25:                               #   in Loop: Header=BB0_23 Depth=3
	ld	a0, 328(sp)                     # 8-byte Folded Reload
	add	a0, a0, t5
	#APP
	vle32.v	v0, (a0)
	#NO_APP
	add	a1, a0, s8
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a0, 32
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	add	a1, a0, t3
	#APP
	vle32.v	v3, (a1)
	#NO_APP
	addi	a1, a0, 64
	#APP
	vle32.v	v4, (a1)
	#NO_APP
	add	a1, a0, t0
	#APP
	vle32.v	v5, (a1)
	#NO_APP
	addi	a1, a0, 96
	#APP
	vle32.v	v6, (a1)
	#NO_APP
	add	a1, a0, a7
	#APP
	vle32.v	v7, (a1)
	#NO_APP
	addi	a1, a0, 128
	#APP
	vle32.v	v8, (a1)
	#NO_APP
	add	a0, a0, a6
	#APP
	vle32.v	v9, (a0)
	#NO_APP
.LBB0_26:                               #   in Loop: Header=BB0_23 Depth=3
	li	s3, 0
	slli	s2, t1, 2
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	add	s2, s2, a0
	mv	t4, t6
	ld	s4, 320(sp)                     # 8-byte Folded Reload
	ld	s6, 344(sp)                     # 8-byte Folded Reload
.LBB0_27:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_23 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_28 Depth 5
                                        #             Child Loop BB0_29 Depth 6
	li	a4, 0
	mul	a0, s3, ra
	add	a0, a0, s2
	mv	a2, t4
	mv	a1, s4
.LBB0_28:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_23 Depth=3
                                        #         Parent Loop BB0_27 Depth=4
                                        # =>        This Loop Header: Depth=5
                                        #             Child Loop BB0_29 Depth 6
	mul	a3, a4, s10
	add	a3, a3, a0
	add	s0, s9, a3
	mv	a5, a2
	mv	s1, a1
.LBB0_29:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_23 Depth=3
                                        #         Parent Loop BB0_27 Depth=4
                                        #           Parent Loop BB0_28 Depth=5
                                        # =>          This Inner Loop Header: Depth=6
	#APP
	vle32.v	v10, (s1)
	#NO_APP
	flw	fa5, -128(a5)
	addi	a3, s1, 256
	#APP
	vfmacc.vf	v0, fa5, v10
	#NO_APP
	#APP
	vle32.v	v11, (a3)
	#NO_APP
	flw	fa5, 0(a5)
	#APP
	vfmacc.vf	v1, fa5, v10
	#NO_APP
	flw	fa5, 0(a5)
	#APP
	vfmacc.vf	v0, fa5, v11
	#NO_APP
	flw	fa5, 128(a5)
	addi	a3, s1, 32
	#APP
	vfmacc.vf	v1, fa5, v11
	#NO_APP
	#APP
	vle32.v	v10, (a3)
	#NO_APP
	flw	fa5, -128(a5)
	addi	a3, s1, 288
	#APP
	vfmacc.vf	v2, fa5, v10
	#NO_APP
	#APP
	vle32.v	v11, (a3)
	#NO_APP
	flw	fa5, 0(a5)
	#APP
	vfmacc.vf	v3, fa5, v10
	#NO_APP
	flw	fa5, 0(a5)
	#APP
	vfmacc.vf	v2, fa5, v11
	#NO_APP
	flw	fa5, 128(a5)
	addi	a3, s1, 64
	#APP
	vfmacc.vf	v3, fa5, v11
	#NO_APP
	#APP
	vle32.v	v10, (a3)
	#NO_APP
	flw	fa5, -128(a5)
	addi	a3, s1, 320
	#APP
	vfmacc.vf	v4, fa5, v10
	#NO_APP
	#APP
	vle32.v	v11, (a3)
	#NO_APP
	flw	fa5, 0(a5)
	#APP
	vfmacc.vf	v5, fa5, v10
	#NO_APP
	flw	fa5, 0(a5)
	#APP
	vfmacc.vf	v4, fa5, v11
	#NO_APP
	flw	fa5, 128(a5)
	addi	a3, s1, 96
	#APP
	vfmacc.vf	v5, fa5, v11
	#NO_APP
	#APP
	vle32.v	v10, (a3)
	#NO_APP
	flw	fa5, -128(a5)
	addi	a3, s1, 352
	#APP
	vfmacc.vf	v6, fa5, v10
	#NO_APP
	#APP
	vle32.v	v11, (a3)
	#NO_APP
	flw	fa5, 0(a5)
	#APP
	vfmacc.vf	v7, fa5, v10
	#NO_APP
	flw	fa5, 0(a5)
	#APP
	vfmacc.vf	v6, fa5, v11
	#NO_APP
	flw	fa5, 128(a5)
	addi	a3, s1, 128
	#APP
	vfmacc.vf	v7, fa5, v11
	#NO_APP
	#APP
	vle32.v	v10, (a3)
	#NO_APP
	flw	fa5, -128(a5)
	addi	a3, s1, 384
	#APP
	vfmacc.vf	v8, fa5, v10
	#NO_APP
	#APP
	vle32.v	v11, (a3)
	#NO_APP
	flw	fa5, 0(a5)
	#APP
	vfmacc.vf	v9, fa5, v10
	#NO_APP
	flw	fa5, 0(a5)
	#APP
	vfmacc.vf	v8, fa5, v11
	#NO_APP
	flw	fa5, 128(a5)
	addi	a5, a5, 256
	#APP
	vfmacc.vf	v9, fa5, v11
	#NO_APP
	addi	s1, s1, 512
	bne	a5, s0, .LBB0_29
# %bb.30:                               #   in Loop: Header=BB0_28 Depth=5
	addi	a4, a4, 1
	add	a1, a1, s5
	addi	a2, a2, 2047
	addi	a2, a2, 257
	bne	a4, s11, .LBB0_28
# %bb.31:                               #   in Loop: Header=BB0_27 Depth=4
	addi	s6, s6, 1
	lui	a0, 16
	add	s4, s4, a0
	add	t4, t4, ra
	addi	s3, s3, 1
	ld	a0, 352(sp)                     # 8-byte Folded Reload
	bne	s6, a0, .LBB0_27
# %bb.32:                               #   in Loop: Header=BB0_23 Depth=3
	ld	a0, 328(sp)                     # 8-byte Folded Reload
	add	a0, a0, t5
	#APP
	vse32.v	v0, (a0)
	#NO_APP
	add	a1, a0, s8
	addi	a2, a0, 32
	add	t3, t3, a0
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	addi	a2, a0, 64
	add	t0, t0, a0
	#APP
	vse32.v	v3, (t3)
	#NO_APP
	addi	a3, a0, 96
	add	a4, a0, a7
	#APP
	vse32.v	v4, (a2)
	#NO_APP
	addi	a2, a0, 128
	add	a6, a6, a0
	#APP
	vse32.v	v5, (t0)
	#NO_APP
	addi	a7, a0, 160
	#APP
	vse32.v	v6, (a3)
	#NO_APP
	addi	t0, a1, 160
	#APP
	vse32.v	v7, (a4)
	#NO_APP
	#APP
	vse32.v	v8, (a2)
	#NO_APP
	#APP
	vse32.v	v9, (a6)
	#NO_APP
	addi	t5, a0, 192
	addi	t4, a1, 192
	addi	t3, a0, 224
	addi	a6, a1, 224
	ld	a0, 336(sp)                     # 8-byte Folded Reload
	beqz	a0, .LBB0_34
# %bb.33:                               #   in Loop: Header=BB0_23 Depth=3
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
	j	.LBB0_35
.LBB0_34:                               #   in Loop: Header=BB0_23 Depth=3
	#APP
	vle32.v	v0, (a7)
	#NO_APP
	#APP
	vle32.v	v1, (t0)
	#NO_APP
	#APP
	vle32.v	v2, (t5)
	#NO_APP
	#APP
	vle32.v	v3, (t4)
	#NO_APP
	#APP
	vle32.v	v4, (t3)
	#NO_APP
	#APP
	vle32.v	v5, (a6)
	#NO_APP
.LBB0_35:                               #   in Loop: Header=BB0_23 Depth=3
	li	s3, 0
	mv	s4, t6
	ld	s6, 312(sp)                     # 8-byte Folded Reload
	ld	s7, 344(sp)                     # 8-byte Folded Reload
.LBB0_36:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_23 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_37 Depth 5
                                        #             Child Loop BB0_38 Depth 6
	li	a5, 0
	mul	s1, s3, ra
	add	s1, s1, s2
	mv	a0, s4
	mv	a4, s6
.LBB0_37:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_23 Depth=3
                                        #         Parent Loop BB0_36 Depth=4
                                        # =>        This Loop Header: Depth=5
                                        #             Child Loop BB0_38 Depth 6
	mul	a1, a5, s10
	add	a1, a1, s1
	add	a1, a1, s9
	mv	s0, a0
	mv	a2, a4
.LBB0_38:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_23 Depth=3
                                        #         Parent Loop BB0_36 Depth=4
                                        #           Parent Loop BB0_37 Depth=5
                                        # =>          This Inner Loop Header: Depth=6
	addi	a3, a2, -256
	#APP
	vle32.v	v6, (a3)
	#NO_APP
	flw	fa5, -128(s0)
	#APP
	vfmacc.vf	v0, fa5, v6
	#NO_APP
	#APP
	vle32.v	v7, (a2)
	#NO_APP
	flw	fa5, 0(s0)
	#APP
	vfmacc.vf	v1, fa5, v6
	#NO_APP
	flw	fa5, 0(s0)
	#APP
	vfmacc.vf	v0, fa5, v7
	#NO_APP
	flw	fa5, 128(s0)
	addi	a3, a2, -224
	#APP
	vfmacc.vf	v1, fa5, v7
	#NO_APP
	#APP
	vle32.v	v6, (a3)
	#NO_APP
	flw	fa5, -128(s0)
	addi	a3, a2, 32
	#APP
	vfmacc.vf	v2, fa5, v6
	#NO_APP
	#APP
	vle32.v	v7, (a3)
	#NO_APP
	flw	fa5, 0(s0)
	#APP
	vfmacc.vf	v3, fa5, v6
	#NO_APP
	flw	fa5, 0(s0)
	#APP
	vfmacc.vf	v2, fa5, v7
	#NO_APP
	flw	fa5, 128(s0)
	addi	a3, a2, -192
	#APP
	vfmacc.vf	v3, fa5, v7
	#NO_APP
	#APP
	vle32.v	v6, (a3)
	#NO_APP
	flw	fa5, -128(s0)
	addi	a3, a2, 64
	#APP
	vfmacc.vf	v4, fa5, v6
	#NO_APP
	#APP
	vle32.v	v7, (a3)
	#NO_APP
	flw	fa5, 0(s0)
	#APP
	vfmacc.vf	v5, fa5, v6
	#NO_APP
	flw	fa5, 0(s0)
	#APP
	vfmacc.vf	v4, fa5, v7
	#NO_APP
	flw	fa5, 128(s0)
	addi	s0, s0, 256
	#APP
	vfmacc.vf	v5, fa5, v7
	#NO_APP
	addi	a2, a2, 512
	bne	s0, a1, .LBB0_38
# %bb.39:                               #   in Loop: Header=BB0_37 Depth=5
	addi	a5, a5, 1
	add	a4, a4, s5
	addi	a0, a0, 2047
	addi	a0, a0, 257
	bne	a5, s11, .LBB0_37
# %bb.40:                               #   in Loop: Header=BB0_36 Depth=4
	addi	s7, s7, 1
	lui	a0, 16
	add	s6, s6, a0
	add	s4, s4, ra
	addi	s3, s3, 1
	ld	a0, 352(sp)                     # 8-byte Folded Reload
	bne	s7, a0, .LBB0_36
# %bb.41:                               #   in Loop: Header=BB0_23 Depth=3
	#APP
	vse32.v	v0, (a7)
	#NO_APP
	#APP
	vse32.v	v1, (t0)
	#NO_APP
	#APP
	vse32.v	v2, (t5)
	#NO_APP
	#APP
	vse32.v	v3, (t4)
	#NO_APP
	#APP
	vse32.v	v4, (t3)
	#NO_APP
	#APP
	vse32.v	v5, (a6)
	#NO_APP
	addi	t2, t2, 1
	addi	t6, t6, 4
	addi	t1, t1, 1
	li	a0, 32
	bne	t2, a0, .LBB0_23
# %bb.42:                               #   in Loop: Header=BB0_2 Depth=2
	li	a7, 0
	li	a0, 0
	ld	t3, 112(sp)                     # 8-byte Folded Reload
.LBB0_43:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_47 Depth 4
                                        #           Child Loop BB0_48 Depth 5
                                        #             Child Loop BB0_49 Depth 6
                                        #         Child Loop BB0_56 Depth 4
                                        #           Child Loop BB0_57 Depth 5
                                        #             Child Loop BB0_58 Depth 6
	slli	a6, a0, 8
	addi	t2, a0, 1
	sd	a0, 304(sp)                     # 8-byte Folded Spill
	addi	t0, a0, 2
	lui	t1, 4
	ld	a0, 336(sp)                     # 8-byte Folded Reload
	beqz	a0, .LBB0_45
# %bb.44:                               #   in Loop: Header=BB0_43 Depth=3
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
	j	.LBB0_46
.LBB0_45:                               #   in Loop: Header=BB0_43 Depth=3
	ld	a0, 328(sp)                     # 8-byte Folded Reload
	add	a0, a0, t1
	slli	a1, t2, 8
	slli	a2, t0, 8
	add	a3, a0, a6
	add	a1, a1, a0
	add	a0, a0, a2
	#APP
	vle32.v	v0, (a3)
	#NO_APP
	addi	a2, a3, 32
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	#APP
	vle32.v	v3, (a2)
	#NO_APP
	addi	a2, a1, 32
	#APP
	vle32.v	v4, (a2)
	#NO_APP
	addi	a2, a0, 32
	#APP
	vle32.v	v5, (a2)
	#NO_APP
	addi	a2, a3, 64
	#APP
	vle32.v	v6, (a2)
	#NO_APP
	addi	a2, a1, 64
	#APP
	vle32.v	v7, (a2)
	#NO_APP
	addi	a2, a0, 64
	#APP
	vle32.v	v8, (a2)
	#NO_APP
	addi	a2, a3, 96
	#APP
	vle32.v	v9, (a2)
	#NO_APP
	addi	a2, a1, 96
	#APP
	vle32.v	v10, (a2)
	#NO_APP
	addi	a2, a0, 96
	addi	a3, a3, 128
	addi	a1, a1, 128
	#APP
	vle32.v	v11, (a2)
	#NO_APP
	#APP
	vle32.v	v12, (a3)
	#NO_APP
	#APP
	vle32.v	v13, (a1)
	#NO_APP
	addi	a0, a0, 128
	#APP
	vle32.v	v14, (a0)
	#NO_APP
.LBB0_46:                               #   in Loop: Header=BB0_43 Depth=3
	li	t6, 0
	slli	a0, a7, 2
	slli	a1, a7, 4
	sub	a1, a1, a0
	ld	t5, 168(sp)                     # 8-byte Folded Reload
	add	t5, t5, a1
	mv	s2, t3
	ld	s3, 320(sp)                     # 8-byte Folded Reload
	ld	s4, 344(sp)                     # 8-byte Folded Reload
.LBB0_47:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_43 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_48 Depth 5
                                        #             Child Loop BB0_49 Depth 6
	li	a1, 0
	mul	s0, t6, ra
	add	s0, s0, t5
	mv	a2, s2
	mv	a0, s3
.LBB0_48:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_43 Depth=3
                                        #         Parent Loop BB0_47 Depth=4
                                        # =>        This Loop Header: Depth=5
                                        #             Child Loop BB0_49 Depth 6
	mul	a3, a1, s10
	add	a3, a3, s0
	add	a4, s9, a3
	mv	a5, a2
	mv	s1, a0
.LBB0_49:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_43 Depth=3
                                        #         Parent Loop BB0_47 Depth=4
                                        #           Parent Loop BB0_48 Depth=5
                                        # =>          This Inner Loop Header: Depth=6
	#APP
	vle32.v	v15, (s1)
	#NO_APP
	flw	fa5, -136(a5)
	addi	a3, s1, 256
	#APP
	vfmacc.vf	v0, fa5, v15
	#NO_APP
	#APP
	vle32.v	v16, (a3)
	#NO_APP
	flw	fa5, -132(a5)
	#APP
	vfmacc.vf	v1, fa5, v15
	#NO_APP
	flw	fa5, -128(a5)
	#APP
	vfmacc.vf	v2, fa5, v15
	#NO_APP
	flw	fa5, -8(a5)
	#APP
	vfmacc.vf	v0, fa5, v16
	#NO_APP
	flw	fa5, -4(a5)
	#APP
	vfmacc.vf	v1, fa5, v16
	#NO_APP
	flw	fa5, 0(a5)
	addi	a3, s1, 32
	#APP
	vfmacc.vf	v2, fa5, v16
	#NO_APP
	#APP
	vle32.v	v15, (a3)
	#NO_APP
	flw	fa5, -136(a5)
	addi	a3, s1, 288
	#APP
	vfmacc.vf	v3, fa5, v15
	#NO_APP
	#APP
	vle32.v	v16, (a3)
	#NO_APP
	flw	fa5, -132(a5)
	#APP
	vfmacc.vf	v4, fa5, v15
	#NO_APP
	flw	fa5, -128(a5)
	#APP
	vfmacc.vf	v5, fa5, v15
	#NO_APP
	flw	fa5, -8(a5)
	#APP
	vfmacc.vf	v3, fa5, v16
	#NO_APP
	flw	fa5, -4(a5)
	#APP
	vfmacc.vf	v4, fa5, v16
	#NO_APP
	flw	fa5, 0(a5)
	addi	a3, s1, 64
	#APP
	vfmacc.vf	v5, fa5, v16
	#NO_APP
	#APP
	vle32.v	v15, (a3)
	#NO_APP
	flw	fa5, -136(a5)
	addi	a3, s1, 320
	#APP
	vfmacc.vf	v6, fa5, v15
	#NO_APP
	#APP
	vle32.v	v16, (a3)
	#NO_APP
	flw	fa5, -132(a5)
	#APP
	vfmacc.vf	v7, fa5, v15
	#NO_APP
	flw	fa5, -128(a5)
	#APP
	vfmacc.vf	v8, fa5, v15
	#NO_APP
	flw	fa5, -8(a5)
	#APP
	vfmacc.vf	v6, fa5, v16
	#NO_APP
	flw	fa5, -4(a5)
	#APP
	vfmacc.vf	v7, fa5, v16
	#NO_APP
	flw	fa5, 0(a5)
	addi	a3, s1, 96
	#APP
	vfmacc.vf	v8, fa5, v16
	#NO_APP
	#APP
	vle32.v	v15, (a3)
	#NO_APP
	flw	fa5, -136(a5)
	addi	a3, s1, 352
	#APP
	vfmacc.vf	v9, fa5, v15
	#NO_APP
	#APP
	vle32.v	v16, (a3)
	#NO_APP
	flw	fa5, -132(a5)
	#APP
	vfmacc.vf	v10, fa5, v15
	#NO_APP
	flw	fa5, -128(a5)
	#APP
	vfmacc.vf	v11, fa5, v15
	#NO_APP
	flw	fa5, -8(a5)
	#APP
	vfmacc.vf	v9, fa5, v16
	#NO_APP
	flw	fa5, -4(a5)
	#APP
	vfmacc.vf	v10, fa5, v16
	#NO_APP
	flw	fa5, 0(a5)
	addi	a3, s1, 128
	#APP
	vfmacc.vf	v11, fa5, v16
	#NO_APP
	#APP
	vle32.v	v15, (a3)
	#NO_APP
	flw	fa5, -136(a5)
	addi	a3, s1, 384
	#APP
	vfmacc.vf	v12, fa5, v15
	#NO_APP
	#APP
	vle32.v	v16, (a3)
	#NO_APP
	flw	fa5, -132(a5)
	#APP
	vfmacc.vf	v13, fa5, v15
	#NO_APP
	flw	fa5, -128(a5)
	#APP
	vfmacc.vf	v14, fa5, v15
	#NO_APP
	flw	fa5, -8(a5)
	#APP
	vfmacc.vf	v12, fa5, v16
	#NO_APP
	flw	fa5, -4(a5)
	#APP
	vfmacc.vf	v13, fa5, v16
	#NO_APP
	flw	fa5, 0(a5)
	addi	a5, a5, 256
	#APP
	vfmacc.vf	v14, fa5, v16
	#NO_APP
	addi	s1, s1, 512
	bne	a5, a4, .LBB0_49
# %bb.50:                               #   in Loop: Header=BB0_48 Depth=5
	addi	a1, a1, 1
	add	a0, a0, s5
	addi	a2, a2, 2047
	addi	a2, a2, 257
	bne	a1, s11, .LBB0_48
# %bb.51:                               #   in Loop: Header=BB0_47 Depth=4
	addi	s4, s4, 1
	lui	a0, 16
	add	s3, s3, a0
	add	s2, s2, ra
	addi	t6, t6, 1
	ld	a0, 352(sp)                     # 8-byte Folded Reload
	bne	s4, a0, .LBB0_47
# %bb.52:                               #   in Loop: Header=BB0_43 Depth=3
	ld	a1, 328(sp)                     # 8-byte Folded Reload
	add	a1, a1, t1
	slli	a0, t2, 8
	slli	t0, t0, 8
	add	a6, a6, a1
	add	a0, a0, a1
	add	a1, a1, t0
	#APP
	vse32.v	v0, (a6)
	#NO_APP
	addi	a2, a6, 32
	addi	a3, a0, 32
	addi	a4, a1, 32
	addi	a5, a6, 64
	addi	s1, a0, 64
	addi	s0, a1, 64
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	#APP
	vse32.v	v3, (a2)
	#NO_APP
	addi	a2, a6, 96
	#APP
	vse32.v	v4, (a3)
	#NO_APP
	addi	a3, a0, 96
	#APP
	vse32.v	v5, (a4)
	#NO_APP
	addi	a4, a1, 96
	#APP
	vse32.v	v6, (a5)
	#NO_APP
	addi	a5, a6, 128
	#APP
	vse32.v	v7, (s1)
	#NO_APP
	addi	s1, a0, 128
	#APP
	vse32.v	v8, (s0)
	#NO_APP
	addi	s0, a1, 128
	#APP
	vse32.v	v9, (a2)
	#NO_APP
	addi	s4, a6, 160
	#APP
	vse32.v	v10, (a3)
	#NO_APP
	addi	t4, a0, 160
	#APP
	vse32.v	v11, (a4)
	#NO_APP
	addi	s6, a1, 160
	#APP
	vse32.v	v12, (a5)
	#NO_APP
	addi	t6, a6, 192
	#APP
	vse32.v	v13, (s1)
	#NO_APP
	addi	s2, a0, 192
	#APP
	vse32.v	v14, (s0)
	#NO_APP
	addi	s3, a1, 192
	addi	t2, a6, 224
	addi	t0, a0, 224
	addi	a1, a1, 224
	ld	a0, 336(sp)                     # 8-byte Folded Reload
	sd	a1, 296(sp)                     # 8-byte Folded Spill
	beqz	a0, .LBB0_54
# %bb.53:                               #   in Loop: Header=BB0_43 Depth=3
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
	j	.LBB0_55
.LBB0_54:                               #   in Loop: Header=BB0_43 Depth=3
	#APP
	vle32.v	v0, (s4)
	#NO_APP
	#APP
	vle32.v	v1, (t4)
	#NO_APP
	#APP
	vle32.v	v2, (s6)
	#NO_APP
	#APP
	vle32.v	v3, (t6)
	#NO_APP
	#APP
	vle32.v	v4, (s2)
	#NO_APP
	#APP
	vle32.v	v5, (s3)
	#NO_APP
	#APP
	vle32.v	v6, (t2)
	#NO_APP
	#APP
	vle32.v	v7, (t0)
	#NO_APP
	#APP
	vle32.v	v8, (a1)
	#NO_APP
.LBB0_55:                               #   in Loop: Header=BB0_43 Depth=3
	li	s7, 0
	mv	t1, t3
	ld	a6, 312(sp)                     # 8-byte Folded Reload
	ld	a2, 344(sp)                     # 8-byte Folded Reload
.LBB0_56:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_43 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_57 Depth 5
                                        #             Child Loop BB0_58 Depth 6
	li	a5, 0
	mul	s0, s7, ra
	add	s0, s0, t5
	mv	s8, t1
	mv	a4, a6
.LBB0_57:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_43 Depth=3
                                        #         Parent Loop BB0_56 Depth=4
                                        # =>        This Loop Header: Depth=5
                                        #             Child Loop BB0_58 Depth 6
	mul	a0, a5, s10
	add	a0, a0, s0
	add	s1, s9, a0
	mv	a0, s8
	mv	a1, a4
.LBB0_58:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_43 Depth=3
                                        #         Parent Loop BB0_56 Depth=4
                                        #           Parent Loop BB0_57 Depth=5
                                        # =>          This Inner Loop Header: Depth=6
	addi	a3, a1, -256
	#APP
	vle32.v	v9, (a3)
	#NO_APP
	flw	fa5, -136(a0)
	#APP
	vfmacc.vf	v0, fa5, v9
	#NO_APP
	#APP
	vle32.v	v10, (a1)
	#NO_APP
	flw	fa5, -132(a0)
	#APP
	vfmacc.vf	v1, fa5, v9
	#NO_APP
	flw	fa5, -128(a0)
	#APP
	vfmacc.vf	v2, fa5, v9
	#NO_APP
	flw	fa5, -8(a0)
	#APP
	vfmacc.vf	v0, fa5, v10
	#NO_APP
	flw	fa5, -4(a0)
	#APP
	vfmacc.vf	v1, fa5, v10
	#NO_APP
	flw	fa5, 0(a0)
	addi	a3, a1, -224
	#APP
	vfmacc.vf	v2, fa5, v10
	#NO_APP
	#APP
	vle32.v	v9, (a3)
	#NO_APP
	flw	fa5, -136(a0)
	addi	a3, a1, 32
	#APP
	vfmacc.vf	v3, fa5, v9
	#NO_APP
	#APP
	vle32.v	v10, (a3)
	#NO_APP
	flw	fa5, -132(a0)
	#APP
	vfmacc.vf	v4, fa5, v9
	#NO_APP
	flw	fa5, -128(a0)
	#APP
	vfmacc.vf	v5, fa5, v9
	#NO_APP
	flw	fa5, -8(a0)
	#APP
	vfmacc.vf	v3, fa5, v10
	#NO_APP
	flw	fa5, -4(a0)
	#APP
	vfmacc.vf	v4, fa5, v10
	#NO_APP
	flw	fa5, 0(a0)
	addi	a3, a1, -192
	#APP
	vfmacc.vf	v5, fa5, v10
	#NO_APP
	#APP
	vle32.v	v9, (a3)
	#NO_APP
	flw	fa5, -136(a0)
	addi	a3, a1, 64
	#APP
	vfmacc.vf	v6, fa5, v9
	#NO_APP
	#APP
	vle32.v	v10, (a3)
	#NO_APP
	flw	fa5, -132(a0)
	#APP
	vfmacc.vf	v7, fa5, v9
	#NO_APP
	flw	fa5, -128(a0)
	#APP
	vfmacc.vf	v8, fa5, v9
	#NO_APP
	flw	fa5, -8(a0)
	#APP
	vfmacc.vf	v6, fa5, v10
	#NO_APP
	flw	fa5, -4(a0)
	#APP
	vfmacc.vf	v7, fa5, v10
	#NO_APP
	flw	fa5, 0(a0)
	addi	a0, a0, 256
	#APP
	vfmacc.vf	v8, fa5, v10
	#NO_APP
	addi	a1, a1, 512
	bne	a0, s1, .LBB0_58
# %bb.59:                               #   in Loop: Header=BB0_57 Depth=5
	addi	a5, a5, 1
	add	a4, a4, s5
	addi	a0, s8, 2047
	addi	s8, a0, 257
	bne	a5, s11, .LBB0_57
# %bb.60:                               #   in Loop: Header=BB0_56 Depth=4
	addi	a2, a2, 1
	lui	a0, 16
	add	a6, a6, a0
	add	t1, t1, ra
	addi	s7, s7, 1
	ld	a0, 352(sp)                     # 8-byte Folded Reload
	bne	a2, a0, .LBB0_56
# %bb.61:                               #   in Loop: Header=BB0_43 Depth=3
	#APP
	vse32.v	v0, (s4)
	#NO_APP
	#APP
	vse32.v	v1, (t4)
	#NO_APP
	#APP
	vse32.v	v2, (s6)
	#NO_APP
	#APP
	vse32.v	v3, (t6)
	#NO_APP
	#APP
	vse32.v	v4, (s2)
	#NO_APP
	#APP
	vse32.v	v5, (s3)
	#NO_APP
	#APP
	vse32.v	v6, (t2)
	#NO_APP
	#APP
	vse32.v	v7, (t0)
	#NO_APP
	ld	a0, 296(sp)                     # 8-byte Folded Reload
	#APP
	vse32.v	v8, (a0)
	#NO_APP
	ld	a2, 304(sp)                     # 8-byte Folded Reload
	addi	a0, a2, 3
	addi	t3, t3, 12
	addi	a7, a7, 1
	li	a1, 27
	bltu	a2, a1, .LBB0_43
# %bb.62:                               #   in Loop: Header=BB0_2 Depth=2
	li	a6, 0
	li	s3, 30
	ld	a7, 128(sp)                     # 8-byte Folded Reload
	ld	t3, 120(sp)                     # 8-byte Folded Reload
.LBB0_63:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_67 Depth 4
                                        #           Child Loop BB0_68 Depth 5
                                        #             Child Loop BB0_69 Depth 6
                                        #         Child Loop BB0_76 Depth 4
                                        #           Child Loop BB0_77 Depth 5
	slli	t5, s3, 8
	lui	a1, 4
	addiw	t4, a1, 32
	addiw	t2, a1, 64
	addiw	t1, a1, 96
	addiw	t0, a1, 128
	ld	a0, 336(sp)                     # 8-byte Folded Reload
	beqz	a0, .LBB0_65
# %bb.64:                               #   in Loop: Header=BB0_63 Depth=3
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
	j	.LBB0_66
.LBB0_65:                               #   in Loop: Header=BB0_63 Depth=3
	ld	a0, 328(sp)                     # 8-byte Folded Reload
	add	a0, a0, t5
	add	a1, a1, a0
	#APP
	vle32.v	v0, (a1)
	#NO_APP
	add	a1, a0, t4
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, a0, t2
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	add	a1, a0, t1
	#APP
	vle32.v	v3, (a1)
	#NO_APP
	add	a0, a0, t0
	#APP
	vle32.v	v4, (a0)
	#NO_APP
.LBB0_66:                               #   in Loop: Header=BB0_63 Depth=3
	li	s2, 0
	slli	t6, a6, 2
	ld	s6, 184(sp)                     # 8-byte Folded Reload
	add	s6, s6, t6
	ld	a0, 176(sp)                     # 8-byte Folded Reload
	add	t6, t6, a0
	mv	s4, t3
	ld	s7, 320(sp)                     # 8-byte Folded Reload
	ld	s8, 344(sp)                     # 8-byte Folded Reload
.LBB0_67:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_63 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_68 Depth 5
                                        #             Child Loop BB0_69 Depth 6
	li	a4, 0
	mul	s0, s2, ra
	add	s0, s0, t6
	mv	s1, s4
	mv	a2, s7
.LBB0_68:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_63 Depth=3
                                        #         Parent Loop BB0_67 Depth=4
                                        # =>        This Loop Header: Depth=5
                                        #             Child Loop BB0_69 Depth 6
	mul	a0, a4, s10
	add	a0, a0, s0
	add	a5, s9, a0
	mv	a0, s1
	mv	a1, a2
.LBB0_69:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_63 Depth=3
                                        #         Parent Loop BB0_67 Depth=4
                                        #           Parent Loop BB0_68 Depth=5
                                        # =>          This Inner Loop Header: Depth=6
	#APP
	vle32.v	v5, (a1)
	#NO_APP
	flw	fa5, -128(a0)
	addi	a3, a1, 256
	#APP
	vfmacc.vf	v0, fa5, v5
	#NO_APP
	#APP
	vle32.v	v6, (a3)
	#NO_APP
	flw	fa5, 0(a0)
	addi	a3, a1, 32
	#APP
	vfmacc.vf	v0, fa5, v6
	#NO_APP
	#APP
	vle32.v	v5, (a3)
	#NO_APP
	flw	fa5, -128(a0)
	addi	a3, a1, 288
	#APP
	vfmacc.vf	v1, fa5, v5
	#NO_APP
	#APP
	vle32.v	v6, (a3)
	#NO_APP
	flw	fa5, 0(a0)
	addi	a3, a1, 64
	#APP
	vfmacc.vf	v1, fa5, v6
	#NO_APP
	#APP
	vle32.v	v5, (a3)
	#NO_APP
	flw	fa5, -128(a0)
	addi	a3, a1, 320
	#APP
	vfmacc.vf	v2, fa5, v5
	#NO_APP
	#APP
	vle32.v	v6, (a3)
	#NO_APP
	flw	fa5, 0(a0)
	addi	a3, a1, 96
	#APP
	vfmacc.vf	v2, fa5, v6
	#NO_APP
	#APP
	vle32.v	v5, (a3)
	#NO_APP
	flw	fa5, -128(a0)
	addi	a3, a1, 352
	#APP
	vfmacc.vf	v3, fa5, v5
	#NO_APP
	#APP
	vle32.v	v6, (a3)
	#NO_APP
	flw	fa5, 0(a0)
	addi	a3, a1, 128
	#APP
	vfmacc.vf	v3, fa5, v6
	#NO_APP
	#APP
	vle32.v	v5, (a3)
	#NO_APP
	flw	fa5, -128(a0)
	addi	a3, a1, 384
	#APP
	vfmacc.vf	v4, fa5, v5
	#NO_APP
	#APP
	vle32.v	v6, (a3)
	#NO_APP
	flw	fa5, 0(a0)
	addi	a0, a0, 256
	#APP
	vfmacc.vf	v4, fa5, v6
	#NO_APP
	addi	a1, a1, 512
	bne	a0, a5, .LBB0_69
# %bb.70:                               #   in Loop: Header=BB0_68 Depth=5
	addi	a4, a4, 1
	add	a2, a2, s5
	addi	a0, s1, 2047
	addi	s1, a0, 257
	bne	a4, s11, .LBB0_68
# %bb.71:                               #   in Loop: Header=BB0_67 Depth=4
	addi	s8, s8, 1
	lui	a0, 16
	add	s7, s7, a0
	add	s4, s4, ra
	addi	s2, s2, 1
	ld	a0, 352(sp)                     # 8-byte Folded Reload
	bne	s8, a0, .LBB0_67
# %bb.72:                               #   in Loop: Header=BB0_63 Depth=3
	ld	a0, 328(sp)                     # 8-byte Folded Reload
	add	t5, t5, a0
	lui	a0, 4
	add	a0, a0, t5
	add	t4, t4, t5
	add	t2, t2, t5
	add	t1, t1, t5
	#APP
	vse32.v	v0, (a0)
	#NO_APP
	#APP
	vse32.v	v1, (t4)
	#NO_APP
	#APP
	vse32.v	v2, (t2)
	#NO_APP
	#APP
	vse32.v	v3, (t1)
	#NO_APP
	add	t0, t0, t5
	#APP
	vse32.v	v4, (t0)
	#NO_APP
	addi	a2, a0, 160
	addi	t2, a0, 192
	addi	t1, a0, 224
	ld	a0, 336(sp)                     # 8-byte Folded Reload
	beqz	a0, .LBB0_74
# %bb.73:                               #   in Loop: Header=BB0_63 Depth=3
	#APP
	vmv.v.i	v0, 0
	#NO_APP
	#APP
	vmv.v.i	v1, 0
	#NO_APP
	#APP
	vmv.v.i	v2, 0
	#NO_APP
	j	.LBB0_75
.LBB0_74:                               #   in Loop: Header=BB0_63 Depth=3
	#APP
	vle32.v	v0, (a2)
	#NO_APP
	#APP
	vle32.v	v1, (t2)
	#NO_APP
	#APP
	vle32.v	v2, (t1)
	#NO_APP
.LBB0_75:                               #   in Loop: Header=BB0_63 Depth=3
	li	s7, 0
	mv	s8, a7
	ld	a4, 144(sp)                     # 8-byte Folded Reload
	ld	s1, 344(sp)                     # 8-byte Folded Reload
.LBB0_76:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_63 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_77 Depth 5
	mul	a0, s7, ra
	add	a0, a0, s6
	add	a1, s9, a0
	mv	a0, s8
	mv	s0, a4
.LBB0_77:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_63 Depth=3
                                        #         Parent Loop BB0_76 Depth=4
                                        # =>        This Inner Loop Header: Depth=5
	addi	a3, s0, -2048
	#APP
	vle32.v	v3, (a3)
	#NO_APP
	flw	fa5, -896(a0)
	addi	a3, s0, -1792
	#APP
	vfmacc.vf	v0, fa5, v3
	#NO_APP
	#APP
	vle32.v	v4, (a3)
	#NO_APP
	flw	fa5, -768(a0)
	addi	a3, s0, -2016
	#APP
	vfmacc.vf	v0, fa5, v4
	#NO_APP
	#APP
	vle32.v	v3, (a3)
	#NO_APP
	flw	fa5, -896(a0)
	addi	a3, s0, -1760
	#APP
	vfmacc.vf	v1, fa5, v3
	#NO_APP
	#APP
	vle32.v	v4, (a3)
	#NO_APP
	flw	fa5, -768(a0)
	addi	a3, s0, -1984
	#APP
	vfmacc.vf	v1, fa5, v4
	#NO_APP
	#APP
	vle32.v	v3, (a3)
	#NO_APP
	flw	fa5, -896(a0)
	addi	a3, s0, -1728
	#APP
	vfmacc.vf	v2, fa5, v3
	#NO_APP
	#APP
	vle32.v	v4, (a3)
	#NO_APP
	flw	fa5, -768(a0)
	addi	a3, s0, -1536
	#APP
	vfmacc.vf	v2, fa5, v4
	#NO_APP
	#APP
	vle32.v	v3, (a3)
	#NO_APP
	flw	fa5, -640(a0)
	addi	a3, s0, -1280
	#APP
	vfmacc.vf	v0, fa5, v3
	#NO_APP
	#APP
	vle32.v	v4, (a3)
	#NO_APP
	flw	fa5, -512(a0)
	addi	a3, s0, -1504
	#APP
	vfmacc.vf	v0, fa5, v4
	#NO_APP
	#APP
	vle32.v	v3, (a3)
	#NO_APP
	flw	fa5, -640(a0)
	addi	a3, s0, -1248
	#APP
	vfmacc.vf	v1, fa5, v3
	#NO_APP
	#APP
	vle32.v	v4, (a3)
	#NO_APP
	flw	fa5, -512(a0)
	addi	a3, s0, -1472
	#APP
	vfmacc.vf	v1, fa5, v4
	#NO_APP
	#APP
	vle32.v	v3, (a3)
	#NO_APP
	flw	fa5, -640(a0)
	addi	a3, s0, -1216
	#APP
	vfmacc.vf	v2, fa5, v3
	#NO_APP
	#APP
	vle32.v	v4, (a3)
	#NO_APP
	flw	fa5, -512(a0)
	addi	a3, s0, -1024
	#APP
	vfmacc.vf	v2, fa5, v4
	#NO_APP
	#APP
	vle32.v	v3, (a3)
	#NO_APP
	flw	fa5, -384(a0)
	addi	a3, s0, -768
	#APP
	vfmacc.vf	v0, fa5, v3
	#NO_APP
	#APP
	vle32.v	v4, (a3)
	#NO_APP
	flw	fa5, -256(a0)
	addi	a3, s0, -992
	#APP
	vfmacc.vf	v0, fa5, v4
	#NO_APP
	#APP
	vle32.v	v3, (a3)
	#NO_APP
	flw	fa5, -384(a0)
	addi	a3, s0, -736
	#APP
	vfmacc.vf	v1, fa5, v3
	#NO_APP
	#APP
	vle32.v	v4, (a3)
	#NO_APP
	flw	fa5, -256(a0)
	addi	a3, s0, -960
	#APP
	vfmacc.vf	v1, fa5, v4
	#NO_APP
	#APP
	vle32.v	v3, (a3)
	#NO_APP
	flw	fa5, -384(a0)
	addi	a3, s0, -704
	#APP
	vfmacc.vf	v2, fa5, v3
	#NO_APP
	#APP
	vle32.v	v4, (a3)
	#NO_APP
	flw	fa5, -256(a0)
	addi	a3, s0, -512
	#APP
	vfmacc.vf	v2, fa5, v4
	#NO_APP
	#APP
	vle32.v	v3, (a3)
	#NO_APP
	flw	fa5, -128(a0)
	addi	a3, s0, -256
	#APP
	vfmacc.vf	v0, fa5, v3
	#NO_APP
	#APP
	vle32.v	v4, (a3)
	#NO_APP
	flw	fa5, 0(a0)
	addi	a3, s0, -480
	#APP
	vfmacc.vf	v0, fa5, v4
	#NO_APP
	#APP
	vle32.v	v3, (a3)
	#NO_APP
	flw	fa5, -128(a0)
	addi	a3, s0, -224
	#APP
	vfmacc.vf	v1, fa5, v3
	#NO_APP
	#APP
	vle32.v	v4, (a3)
	#NO_APP
	flw	fa5, 0(a0)
	addi	a3, s0, -448
	#APP
	vfmacc.vf	v1, fa5, v4
	#NO_APP
	#APP
	vle32.v	v3, (a3)
	#NO_APP
	flw	fa5, -128(a0)
	addi	a3, s0, -192
	#APP
	vfmacc.vf	v2, fa5, v3
	#NO_APP
	#APP
	vle32.v	v4, (a3)
	#NO_APP
	flw	fa5, 0(a0)
	#APP
	vfmacc.vf	v2, fa5, v4
	#NO_APP
	#APP
	vle32.v	v3, (s0)
	#NO_APP
	flw	fa5, 128(a0)
	addi	a3, s0, 256
	#APP
	vfmacc.vf	v0, fa5, v3
	#NO_APP
	#APP
	vle32.v	v4, (a3)
	#NO_APP
	flw	fa5, 256(a0)
	addi	a3, s0, 32
	#APP
	vfmacc.vf	v0, fa5, v4
	#NO_APP
	#APP
	vle32.v	v3, (a3)
	#NO_APP
	flw	fa5, 128(a0)
	addi	a3, s0, 288
	#APP
	vfmacc.vf	v1, fa5, v3
	#NO_APP
	#APP
	vle32.v	v4, (a3)
	#NO_APP
	flw	fa5, 256(a0)
	addi	a3, s0, 64
	#APP
	vfmacc.vf	v1, fa5, v4
	#NO_APP
	#APP
	vle32.v	v3, (a3)
	#NO_APP
	flw	fa5, 128(a0)
	addi	a3, s0, 320
	#APP
	vfmacc.vf	v2, fa5, v3
	#NO_APP
	#APP
	vle32.v	v4, (a3)
	#NO_APP
	flw	fa5, 256(a0)
	addi	a3, s0, 512
	#APP
	vfmacc.vf	v2, fa5, v4
	#NO_APP
	#APP
	vle32.v	v3, (a3)
	#NO_APP
	flw	fa5, 384(a0)
	addi	a3, s0, 768
	#APP
	vfmacc.vf	v0, fa5, v3
	#NO_APP
	#APP
	vle32.v	v4, (a3)
	#NO_APP
	flw	fa5, 512(a0)
	addi	a3, s0, 544
	#APP
	vfmacc.vf	v0, fa5, v4
	#NO_APP
	#APP
	vle32.v	v3, (a3)
	#NO_APP
	flw	fa5, 384(a0)
	addi	a3, s0, 800
	#APP
	vfmacc.vf	v1, fa5, v3
	#NO_APP
	#APP
	vle32.v	v4, (a3)
	#NO_APP
	flw	fa5, 512(a0)
	addi	a3, s0, 576
	#APP
	vfmacc.vf	v1, fa5, v4
	#NO_APP
	#APP
	vle32.v	v3, (a3)
	#NO_APP
	flw	fa5, 384(a0)
	addi	a3, s0, 832
	#APP
	vfmacc.vf	v2, fa5, v3
	#NO_APP
	#APP
	vle32.v	v4, (a3)
	#NO_APP
	flw	fa5, 512(a0)
	addi	a3, s0, 1024
	#APP
	vfmacc.vf	v2, fa5, v4
	#NO_APP
	#APP
	vle32.v	v3, (a3)
	#NO_APP
	flw	fa5, 640(a0)
	addi	a3, s0, 1280
	#APP
	vfmacc.vf	v0, fa5, v3
	#NO_APP
	#APP
	vle32.v	v4, (a3)
	#NO_APP
	flw	fa5, 768(a0)
	addi	a3, s0, 1056
	#APP
	vfmacc.vf	v0, fa5, v4
	#NO_APP
	#APP
	vle32.v	v3, (a3)
	#NO_APP
	flw	fa5, 640(a0)
	addi	a3, s0, 1312
	#APP
	vfmacc.vf	v1, fa5, v3
	#NO_APP
	#APP
	vle32.v	v4, (a3)
	#NO_APP
	flw	fa5, 768(a0)
	addi	a3, s0, 1088
	#APP
	vfmacc.vf	v1, fa5, v4
	#NO_APP
	#APP
	vle32.v	v3, (a3)
	#NO_APP
	flw	fa5, 640(a0)
	addi	a3, s0, 1344
	#APP
	vfmacc.vf	v2, fa5, v3
	#NO_APP
	#APP
	vle32.v	v4, (a3)
	#NO_APP
	flw	fa5, 768(a0)
	addi	a3, s0, 1536
	#APP
	vfmacc.vf	v2, fa5, v4
	#NO_APP
	#APP
	vle32.v	v3, (a3)
	#NO_APP
	flw	fa5, 896(a0)
	addi	a3, s0, 1792
	#APP
	vfmacc.vf	v0, fa5, v3
	#NO_APP
	#APP
	vle32.v	v4, (a3)
	#NO_APP
	flw	fa5, 1024(a0)
	addi	a3, s0, 1568
	#APP
	vfmacc.vf	v0, fa5, v4
	#NO_APP
	#APP
	vle32.v	v3, (a3)
	#NO_APP
	flw	fa5, 896(a0)
	addi	a3, s0, 1824
	#APP
	vfmacc.vf	v1, fa5, v3
	#NO_APP
	#APP
	vle32.v	v4, (a3)
	#NO_APP
	flw	fa5, 1024(a0)
	addi	a3, s0, 1600
	#APP
	vfmacc.vf	v1, fa5, v4
	#NO_APP
	#APP
	vle32.v	v3, (a3)
	#NO_APP
	flw	fa5, 896(a0)
	addi	a3, s0, 1856
	#APP
	vfmacc.vf	v2, fa5, v3
	#NO_APP
	#APP
	vle32.v	v4, (a3)
	#NO_APP
	flw	fa5, 1024(a0)
	addi	a0, a0, 2047
	addi	a0, a0, 257
	#APP
	vfmacc.vf	v2, fa5, v4
	#NO_APP
	add	s0, s0, s5
	bne	a0, a1, .LBB0_77
# %bb.78:                               #   in Loop: Header=BB0_76 Depth=4
	addi	s1, s1, 1
	lui	a0, 16
	add	a4, a4, a0
	add	s8, s8, ra
	addi	s7, s7, 1
	ld	a0, 352(sp)                     # 8-byte Folded Reload
	bne	s1, a0, .LBB0_76
# %bb.79:                               #   in Loop: Header=BB0_63 Depth=3
	#APP
	vse32.v	v0, (a2)
	#NO_APP
	#APP
	vse32.v	v1, (t2)
	#NO_APP
	#APP
	vse32.v	v2, (t1)
	#NO_APP
	addi	s3, s3, 1
	addi	t3, t3, 4
	addi	a6, a6, 1
	addi	a7, a7, 4
	lui	s8, 2
	li	a0, 32
	bne	s3, a0, .LBB0_63
# %bb.80:                               #   in Loop: Header=BB0_2 Depth=2
	ld	s1, 192(sp)                     # 8-byte Folded Reload
	addi	s1, s1, 1
	ld	a4, 96(sp)                      # 8-byte Folded Reload
	add	a4, a4, s10
	ld	a0, 104(sp)                     # 8-byte Folded Reload
	add	a0, a0, s10
	sd	a0, 104(sp)                     # 8-byte Folded Spill
	ld	a0, 112(sp)                     # 8-byte Folded Reload
	add	a0, a0, s10
	sd	a0, 112(sp)                     # 8-byte Folded Spill
	ld	a0, 120(sp)                     # 8-byte Folded Reload
	add	a0, a0, s10
	sd	a0, 120(sp)                     # 8-byte Folded Spill
	ld	a0, 128(sp)                     # 8-byte Folded Reload
	add	a0, a0, s10
	sd	a0, 128(sp)                     # 8-byte Folded Spill
	li	a0, 3
	beq	s1, a0, .LBB0_81
	j	.LBB0_2
.LBB0_81:                               #   in Loop: Header=BB0_1 Depth=1
	sd	zero, 136(sp)                   # 8-byte Folded Spill
	ld	a0, 344(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 344(sp)                     # 8-byte Folded Spill
	ld	a0, 352(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 352(sp)                     # 8-byte Folded Spill
	ld	a0, 320(sp)                     # 8-byte Folded Reload
	lui	a1, 256
	add	a0, a0, a1
	sd	a0, 320(sp)                     # 8-byte Folded Spill
	lui	a7, 162
	ld	a2, 40(sp)                      # 8-byte Folded Reload
	add	a2, a2, a7
	ld	a6, 48(sp)                      # 8-byte Folded Reload
	addi	a6, a6, 1
	ld	a0, 312(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 312(sp)                     # 8-byte Folded Spill
	ld	a3, 32(sp)                      # 8-byte Folded Reload
	add	a3, a3, a7
	ld	a4, 24(sp)                      # 8-byte Folded Reload
	add	a4, a4, a7
	ld	a5, 16(sp)                      # 8-byte Folded Reload
	add	a5, a5, a7
	ld	a0, 144(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 144(sp)                     # 8-byte Folded Spill
	ld	s0, 8(sp)                       # 8-byte Folded Reload
	add	s0, s0, a7
	ld	a0, 336(sp)                     # 8-byte Folded Reload
	beqz	a0, .LBB0_82
	j	.LBB0_1
.LBB0_82:
	ld	ra, 456(sp)                     # 8-byte Folded Reload
	ld	s0, 448(sp)                     # 8-byte Folded Reload
	ld	s1, 440(sp)                     # 8-byte Folded Reload
	ld	s2, 432(sp)                     # 8-byte Folded Reload
	ld	s3, 424(sp)                     # 8-byte Folded Reload
	ld	s4, 416(sp)                     # 8-byte Folded Reload
	ld	s5, 408(sp)                     # 8-byte Folded Reload
	ld	s6, 400(sp)                     # 8-byte Folded Reload
	ld	s7, 392(sp)                     # 8-byte Folded Reload
	ld	s8, 384(sp)                     # 8-byte Folded Reload
	ld	s9, 376(sp)                     # 8-byte Folded Reload
	ld	s10, 368(sp)                    # 8-byte Folded Reload
	ld	s11, 360(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 464
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
	.addrsig_sym O
	.addrsig_sym W
