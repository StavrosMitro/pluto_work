	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"rvv.c"
	.section	.text.kernel,"ax",@progbits
	.globl	kernel                          # -- Begin function kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
# %bb.0:
	addi	sp, sp, -384
	sd	ra, 376(sp)                     # 8-byte Folded Spill
	sd	s0, 368(sp)                     # 8-byte Folded Spill
	sd	s1, 360(sp)                     # 8-byte Folded Spill
	sd	s2, 352(sp)                     # 8-byte Folded Spill
	sd	s3, 344(sp)                     # 8-byte Folded Spill
	sd	s4, 336(sp)                     # 8-byte Folded Spill
	sd	s5, 328(sp)                     # 8-byte Folded Spill
	sd	s6, 320(sp)                     # 8-byte Folded Spill
	sd	s7, 312(sp)                     # 8-byte Folded Spill
	sd	s8, 304(sp)                     # 8-byte Folded Spill
	sd	s9, 296(sp)                     # 8-byte Folded Spill
	sd	s10, 288(sp)                    # 8-byte Folded Spill
	sd	s11, 280(sp)                    # 8-byte Folded Spill
	li	a5, 0
	li	s0, 0
	li	a2, 128
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(I)
	lui	a6, 1
	lui	a1, 3
	lui	a3, 27
	li	a4, 17
	#APP
	vsetvli	s1, a2, e32, m1, tu, ma
	#NO_APP
	addi	s1, a0, %pcrel_lo(.Lpcrel_hi0)
	addiw	a0, a6, 4
	#APP
	vmv.s.x	v0, zero
	#NO_APP
	addiw	t2, a1, 1608
	addiw	a3, a3, 576
	slli	a4, a4, 8
	sd	a4, 16(sp)                      # 8-byte Folded Spill
	add	a6, a6, s1
	sd	a6, 104(sp)                     # 8-byte Folded Spill
	add	a0, a0, s1
	sd	a0, 96(sp)                      # 8-byte Folded Spill
	addi	a0, s1, -4
	sd	a0, 88(sp)                      # 8-byte Folded Spill
	sd	s1, 112(sp)                     # 8-byte Folded Spill
	addi	a0, s1, 2047
	addi	a4, a0, 1
	sd	a4, 80(sp)                      # 8-byte Folded Spill
	addi	a4, a0, 5
	sd	a4, 72(sp)                      # 8-byte Folded Spill
	addi	a4, a0, 513
	sd	a4, 64(sp)                      # 8-byte Folded Spill
	addi	a4, a0, 517
	sd	a4, 56(sp)                      # 8-byte Folded Spill
	addi	a4, a0, 1025
	sd	a4, 48(sp)                      # 8-byte Folded Spill
	addi	a4, a0, 1029
	sd	a4, 40(sp)                      # 8-byte Folded Spill
	addi	a4, a0, 1537
	sd	a4, 32(sp)                      # 8-byte Folded Spill
	addi	a0, a0, 1541
	sd	a0, 24(sp)                      # 8-byte Folded Spill
	sd	a3, 224(sp)                     # 8-byte Folded Spill
	j	.LBB0_2
.LBB0_1:                                #   in Loop: Header=BB0_2 Depth=1
	ld	s0, 232(sp)                     # 8-byte Folded Reload
	addiw	s0, s0, 1
	ld	a0, 112(sp)                     # 8-byte Folded Reload
	ld	a3, 224(sp)                     # 8-byte Folded Reload
	add	a0, a0, a3
	sd	a0, 112(sp)                     # 8-byte Folded Spill
	ld	a5, 8(sp)                       # 8-byte Folded Reload
	lui	a0, 272
	add	a5, a5, a0
	ld	a0, 88(sp)                      # 8-byte Folded Reload
	add	a0, a0, a3
	sd	a0, 88(sp)                      # 8-byte Folded Spill
	ld	a0, 80(sp)                      # 8-byte Folded Reload
	add	a0, a0, a3
	sd	a0, 80(sp)                      # 8-byte Folded Spill
	ld	a0, 72(sp)                      # 8-byte Folded Reload
	add	a0, a0, a3
	sd	a0, 72(sp)                      # 8-byte Folded Spill
	ld	a0, 64(sp)                      # 8-byte Folded Reload
	add	a0, a0, a3
	sd	a0, 64(sp)                      # 8-byte Folded Spill
	ld	a0, 56(sp)                      # 8-byte Folded Reload
	add	a0, a0, a3
	sd	a0, 56(sp)                      # 8-byte Folded Spill
	ld	a0, 48(sp)                      # 8-byte Folded Reload
	add	a0, a0, a3
	sd	a0, 48(sp)                      # 8-byte Folded Spill
	ld	a0, 40(sp)                      # 8-byte Folded Reload
	add	a0, a0, a3
	sd	a0, 40(sp)                      # 8-byte Folded Spill
	ld	a0, 32(sp)                      # 8-byte Folded Reload
	add	a0, a0, a3
	sd	a0, 32(sp)                      # 8-byte Folded Spill
	ld	a0, 24(sp)                      # 8-byte Folded Reload
	add	a0, a0, a3
	sd	a0, 24(sp)                      # 8-byte Folded Spill
	ld	a0, 104(sp)                     # 8-byte Folded Reload
	add	a0, a0, a3
	sd	a0, 104(sp)                     # 8-byte Folded Spill
	ld	a0, 96(sp)                      # 8-byte Folded Reload
	add	a0, a0, a3
	sd	a0, 96(sp)                      # 8-byte Folded Spill
	li	a0, 4
	beq	s0, a0, .LBB0_17
.LBB0_2:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_4 Depth 2
                                        #       Child Loop BB0_6 Depth 3
                                        #         Child Loop BB0_8 Depth 4
                                        #           Child Loop BB0_9 Depth 5
	sd	s0, 232(sp)                     # 8-byte Folded Spill
	li	a3, 0
	sd	a5, 8(sp)                       # 8-byte Folded Spill
	sd	a5, 248(sp)                     # 8-byte Folded Spill
	j	.LBB0_4
.LBB0_3:                                #   in Loop: Header=BB0_4 Depth=2
	ld	a3, 120(sp)                     # 8-byte Folded Reload
	addi	a3, a3, 1
	ld	a0, 16(sp)                      # 8-byte Folded Reload
	ld	a4, 248(sp)                     # 8-byte Folded Reload
	add	a4, a4, a0
	sd	a4, 248(sp)                     # 8-byte Folded Spill
	li	a0, 32
	beq	a3, a0, .LBB0_1
.LBB0_4:                                #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_6 Depth 3
                                        #         Child Loop BB0_8 Depth 4
                                        #           Child Loop BB0_9 Depth 5
	li	a4, 0
	li	a0, 108
	sd	a3, 120(sp)                     # 8-byte Folded Spill
	mul	a7, a3, a0
	ld	s3, 96(sp)                      # 8-byte Folded Reload
	ld	s2, 104(sp)                     # 8-byte Folded Reload
	ld	s0, 24(sp)                      # 8-byte Folded Reload
	ld	s1, 32(sp)                      # 8-byte Folded Reload
	ld	s10, 40(sp)                     # 8-byte Folded Reload
	ld	s9, 48(sp)                      # 8-byte Folded Reload
	ld	s8, 56(sp)                      # 8-byte Folded Reload
	ld	s7, 64(sp)                      # 8-byte Folded Reload
	ld	s6, 72(sp)                      # 8-byte Folded Reload
	ld	s5, 80(sp)                      # 8-byte Folded Reload
	ld	a0, 88(sp)                      # 8-byte Folded Reload
	sd	a0, 264(sp)                     # 8-byte Folded Spill
	ld	t3, 112(sp)                     # 8-byte Folded Reload
	sd	a7, 240(sp)                     # 8-byte Folded Spill
	j	.LBB0_6
.LBB0_5:                                #   in Loop: Header=BB0_6 Depth=3
	ld	a4, 216(sp)                     # 8-byte Folded Reload
	addi	a4, a4, 1
	lui	a0, 1
	addiw	a0, a0, 536
	ld	t3, 128(sp)                     # 8-byte Folded Reload
	add	t3, t3, a0
	ld	a3, 264(sp)                     # 8-byte Folded Reload
	add	a3, a3, a0
	sd	a3, 264(sp)                     # 8-byte Folded Spill
	ld	s5, 136(sp)                     # 8-byte Folded Reload
	add	s5, s5, a0
	ld	s6, 144(sp)                     # 8-byte Folded Reload
	add	s6, s6, a0
	ld	s7, 152(sp)                     # 8-byte Folded Reload
	add	s7, s7, a0
	ld	s8, 160(sp)                     # 8-byte Folded Reload
	add	s8, s8, a0
	ld	s9, 168(sp)                     # 8-byte Folded Reload
	add	s9, s9, a0
	ld	s10, 176(sp)                    # 8-byte Folded Reload
	add	s10, s10, a0
	ld	s1, 184(sp)                     # 8-byte Folded Reload
	add	s1, s1, a0
	ld	s0, 192(sp)                     # 8-byte Folded Reload
	add	s0, s0, a0
	ld	s2, 200(sp)                     # 8-byte Folded Reload
	add	s2, s2, a0
	ld	s3, 208(sp)                     # 8-byte Folded Reload
	add	s3, s3, a0
	li	a0, 3
	beq	a4, a0, .LBB0_3
.LBB0_6:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_8 Depth 4
                                        #           Child Loop BB0_9 Depth 5
	li	t0, 0
	li	a0, 36
	sd	a4, 216(sp)                     # 8-byte Folded Spill
	mul	t1, a4, a0
	sd	s3, 208(sp)                     # 8-byte Folded Spill
	sd	s2, 200(sp)                     # 8-byte Folded Spill
	sd	s0, 192(sp)                     # 8-byte Folded Spill
	sd	s1, 184(sp)                     # 8-byte Folded Spill
	sd	s10, 176(sp)                    # 8-byte Folded Spill
	sd	s9, 168(sp)                     # 8-byte Folded Spill
	sd	s8, 160(sp)                     # 8-byte Folded Spill
	sd	s7, 152(sp)                     # 8-byte Folded Spill
	sd	s6, 144(sp)                     # 8-byte Folded Spill
	sd	s5, 136(sp)                     # 8-byte Folded Spill
	sd	t3, 128(sp)                     # 8-byte Folded Spill
	sd	t1, 256(sp)                     # 8-byte Folded Spill
	j	.LBB0_8
.LBB0_7:                                #   in Loop: Header=BB0_8 Depth=4
	fsw	fa5, 8(a0)
	addi	t0, t0, 1
	addi	t3, t3, 136
	addi	s5, s5, 136
	addi	s6, s6, 136
	addi	s7, s7, 136
	addi	s8, s8, 136
	addi	s9, s9, 136
	addi	s10, s10, 136
	addi	s1, s1, 136
	addi	s0, s0, 136
	addi	s2, s2, 136
	addi	s3, s3, 136
	li	a0, 3
	beq	t0, a0, .LBB0_5
.LBB0_8:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_6 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_9 Depth 5
	li	a4, 0
	#APP
	vsetvli	a0, a2, e32, m1, tu, ma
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
	li	a0, 34
	sd	t0, 272(sp)                     # 8-byte Folded Spill
	mul	a0, t0, a0
	slli	a3, a0, 2
	ori	a5, a0, 513
	ori	a1, a0, 641
	ori	a6, a0, 769
	ori	t0, a0, 897
	ori	a0, a0, 1025
	ori	s4, a3, 516
	ori	s11, a3, 1028
	ori	ra, a3, 1540
	slli	a5, a5, 2
	slli	a1, a1, 2
	slli	a6, a6, 2
	slli	t0, t0, 2
	slli	a0, a0, 2
	ld	t6, 264(sp)                     # 8-byte Folded Reload
	add	s4, s4, t6
	add	s11, s11, t6
	add	ra, ra, t6
	add	t1, t6, a5
	add	t4, t6, a1
	add	a6, a6, t6
	add	t0, t0, t6
	add	t6, t6, a0
	ld	t5, 248(sp)                     # 8-byte Folded Reload
	ld	a7, 224(sp)                     # 8-byte Folded Reload
.LBB0_9:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_6 Depth=3
                                        #         Parent Loop BB0_8 Depth=4
                                        # =>        This Inner Loop Header: Depth=5
	#APP
	vsetvli	a1, a2, e32, m1, tu, ma
	#NO_APP
	add	a3, t3, a4
.Lpcrel_hi1:
	auipc	a0, %pcrel_hi(W)
	add	a5, t3, a4
	#APP
	vle32.v	v29, (a3)
	#NO_APP
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi1)
	add	a0, a0, t5
	#APP
	vle32.v	v28, (a0)
	#NO_APP
	#APP
	vfmacc.vv	v1, v29, v28
	#NO_APP
	slli	a1, a1, 2
	add	a1, a1, a5
	flw	fa5, 0(a1)
	#APP
	vfslide1down.vf	v29, v29, fa5
	#NO_APP
	#APP
	vfmacc.vv	v2, v29, v28
	#NO_APP
	flw	fa5, 4(a1)
	addi	a1, a3, 512
	#APP
	vfslide1down.vf	v29, v29, fa5
	#NO_APP
	#APP
	vfmacc.vv	v3, v29, v28
	#NO_APP
	#APP
	vsetvli	a5, a2, e32, m1, tu, ma
	#NO_APP
	#APP
	vle32.v	v29, (a1)
	#NO_APP
	addi	a1, a0, 512
	#APP
	vle32.v	v28, (a1)
	#NO_APP
	#APP
	vfmacc.vv	v4, v29, v28
	#NO_APP
	slli	a5, a5, 2
	add	a5, a5, a4
	add	a1, s4, a5
	flw	fa5, 0(a1)
	add	a5, a5, t3
	#APP
	vfslide1down.vf	v29, v29, fa5
	#NO_APP
	#APP
	vfmacc.vv	v5, v29, v28
	#NO_APP
	flw	fa5, 516(a5)
	addi	a1, a3, 1024
	#APP
	vfslide1down.vf	v29, v29, fa5
	#NO_APP
	#APP
	vfmacc.vv	v6, v29, v28
	#NO_APP
	#APP
	vsetvli	a5, a2, e32, m1, tu, ma
	#NO_APP
	#APP
	vle32.v	v29, (a1)
	#NO_APP
	addi	a1, a0, 1024
	#APP
	vle32.v	v28, (a1)
	#NO_APP
	#APP
	vfmacc.vv	v7, v29, v28
	#NO_APP
	slli	a5, a5, 2
	add	a5, a5, a4
	add	a1, s11, a5
	flw	fa5, 0(a1)
	add	a5, a5, t3
	#APP
	vfslide1down.vf	v29, v29, fa5
	#NO_APP
	#APP
	vfmacc.vv	v8, v29, v28
	#NO_APP
	flw	fa5, 1028(a5)
	addi	a1, a3, 1536
	addi	a3, a0, 1536
	#APP
	vfslide1down.vf	v29, v29, fa5
	#NO_APP
	#APP
	vfmacc.vv	v9, v29, v28
	#NO_APP
	#APP
	vsetvli	a5, a2, e32, m1, tu, ma
	#NO_APP
	#APP
	vle32.v	v29, (a1)
	#NO_APP
	#APP
	vle32.v	v28, (a3)
	#NO_APP
	#APP
	vfmacc.vv	v10, v29, v28
	#NO_APP
	slli	a5, a5, 2
	add	a5, a5, a4
	add	a1, ra, a5
	flw	fa5, 0(a1)
	add	a5, a5, t3
	#APP
	vfslide1down.vf	v29, v29, fa5
	#NO_APP
	#APP
	vfmacc.vv	v11, v29, v28
	#NO_APP
	flw	fa5, 1540(a5)
	add	a1, s5, a4
	addi	a3, a0, 2047
	#APP
	vfslide1down.vf	v29, v29, fa5
	#NO_APP
	#APP
	vfmacc.vv	v12, v29, v28
	#NO_APP
	#APP
	vsetvli	a5, a2, e32, m1, tu, ma
	#NO_APP
	#APP
	vle32.v	v29, (a1)
	#NO_APP
	addi	a1, a3, 1
	#APP
	vle32.v	v28, (a1)
	#NO_APP
	#APP
	vfmacc.vv	v13, v29, v28
	#NO_APP
	slli	a5, a5, 2
	add	a5, a5, a4
	add	a1, t1, a5
	flw	fa5, 0(a1)
	add	a5, a5, s6
	#APP
	vfslide1down.vf	v29, v29, fa5
	#NO_APP
	#APP
	vfmacc.vv	v14, v29, v28
	#NO_APP
	flw	fa5, 0(a5)
	add	a1, s7, a4
	#APP
	vfslide1down.vf	v29, v29, fa5
	#NO_APP
	#APP
	vfmacc.vv	v15, v29, v28
	#NO_APP
	#APP
	vsetvli	a5, a2, e32, m1, tu, ma
	#NO_APP
	#APP
	vle32.v	v29, (a1)
	#NO_APP
	addi	a1, a3, 513
	#APP
	vle32.v	v28, (a1)
	#NO_APP
	#APP
	vfmacc.vv	v16, v29, v28
	#NO_APP
	slli	a5, a5, 2
	add	a5, a5, a4
	add	a1, t4, a5
	flw	fa5, 0(a1)
	add	a5, a5, s8
	#APP
	vfslide1down.vf	v29, v29, fa5
	#NO_APP
	#APP
	vfmacc.vv	v17, v29, v28
	#NO_APP
	flw	fa5, 0(a5)
	add	a1, s9, a4
	#APP
	vfslide1down.vf	v29, v29, fa5
	#NO_APP
	#APP
	vfmacc.vv	v18, v29, v28
	#NO_APP
	#APP
	vsetvli	a5, a2, e32, m1, tu, ma
	#NO_APP
	#APP
	vle32.v	v29, (a1)
	#NO_APP
	addi	a1, a3, 1025
	#APP
	vle32.v	v28, (a1)
	#NO_APP
	#APP
	vfmacc.vv	v19, v29, v28
	#NO_APP
	slli	a5, a5, 2
	add	a5, a5, a4
	add	a1, a6, a5
	flw	fa5, 0(a1)
	add	a5, a5, s10
	#APP
	vfslide1down.vf	v29, v29, fa5
	#NO_APP
	#APP
	vfmacc.vv	v20, v29, v28
	#NO_APP
	flw	fa5, 0(a5)
	add	a1, s1, a4
	#APP
	vfslide1down.vf	v29, v29, fa5
	#NO_APP
	#APP
	vfmacc.vv	v21, v29, v28
	#NO_APP
	#APP
	vsetvli	a5, a2, e32, m1, tu, ma
	#NO_APP
	#APP
	vle32.v	v29, (a1)
	#NO_APP
	addi	a1, a3, 1537
	#APP
	vle32.v	v28, (a1)
	#NO_APP
	#APP
	vfmacc.vv	v22, v29, v28
	#NO_APP
	slli	a5, a5, 2
	add	a5, a5, a4
	add	a1, t0, a5
	flw	fa5, 0(a1)
	add	a5, a5, s0
	#APP
	vfslide1down.vf	v29, v29, fa5
	#NO_APP
	#APP
	vfmacc.vv	v23, v29, v28
	#NO_APP
	flw	fa5, 0(a5)
	add	a1, s2, a4
	#APP
	vfslide1down.vf	v29, v29, fa5
	#NO_APP
	#APP
	vfmacc.vv	v24, v29, v28
	#NO_APP
	li	a3, 64
	#APP
	vsetvli	a3, a3, e32, m1, tu, ma
	#NO_APP
	#APP
	vle32.v	v29, (a1)
	#NO_APP
	lui	a1, 1
	add	a0, a0, a1
	#APP
	vle32.v	v28, (a0)
	#NO_APP
	#APP
	vfmacc.vv	v25, v29, v28
	#NO_APP
	slli	a3, a3, 2
	add	a3, a3, a4
	add	a0, t6, a3
	flw	fa5, 0(a0)
	add	a3, a3, s3
	#APP
	vfslide1down.vf	v29, v29, fa5
	#NO_APP
	#APP
	vfmacc.vv	v26, v29, v28
	#NO_APP
	flw	fa5, 0(a3)
	add	a4, a4, t2
	#APP
	vfslide1down.vf	v29, v29, fa5
	#NO_APP
	#APP
	vfmacc.vv	v27, v29, v28
	#NO_APP
	lui	a0, 34
	add	t5, t5, a0
	bne	a4, a7, .LBB0_9
# %bb.10:                               #   in Loop: Header=BB0_8 Depth=4
	#APP
	vsetvli	a0, a2, e32, m1, tu, ma
	#NO_APP
	#APP
	vfredusum.vs	v29, v1, v0
	vfmv.f.s	fa5, v29
	#NO_APP
	#APP
	vfredusum.vs	v29, v4, v0
	vfmv.f.s	fa4, v29
	#NO_APP
	#APP
	vfredusum.vs	v29, v7, v0
	vfmv.f.s	fa3, v29
	#NO_APP
	#APP
	vfredusum.vs	v29, v10, v0
	vfmv.f.s	fa2, v29
	#NO_APP
	#APP
	vfredusum.vs	v29, v13, v0
	vfmv.f.s	fa1, v29
	#NO_APP
	#APP
	vfredusum.vs	v29, v16, v0
	vfmv.f.s	fa0, v29
	#NO_APP
	fadd.s	fa5, fa4, fa5
	#APP
	vfredusum.vs	v29, v19, v0
	vfmv.f.s	fa4, v29
	#NO_APP
	fadd.s	fa3, fa3, fa2
	#APP
	vfredusum.vs	v29, v22, v0
	vfmv.f.s	fa2, v29
	#NO_APP
	fadd.s	fa1, fa1, fa0
	#APP
	vfredusum.vs	v29, v25, v0
	vfmv.f.s	fa0, v29
	#NO_APP
	fadd.s	fa2, fa2, fa0
	fadd.s	fa5, fa5, fa3
	fadd.s	fa4, fa1, fa4
.Lpcrel_hi2:
	auipc	a1, %pcrel_hi(O)
	ld	t0, 272(sp)                     # 8-byte Folded Reload
	slli	a0, t0, 2
	addi	a3, a1, %pcrel_lo(.Lpcrel_hi2)
	fadd.s	fa5, fa5, fa4
	fadd.s	fa5, fa5, fa2
	slli	a4, t0, 4
	ld	a6, 232(sp)                     # 8-byte Folded Reload
	beqz	a6, .LBB0_12
# %bb.11:                               #   in Loop: Header=BB0_8 Depth=4
	ld	a7, 240(sp)                     # 8-byte Folded Reload
	add	a1, a3, a7
	ld	t1, 256(sp)                     # 8-byte Folded Reload
	add	a1, a1, t1
	sub	a5, a4, a0
	add	a1, a1, a5
	flw	fa4, 0(a1)
	fadd.s	fa5, fa4, fa5
	j	.LBB0_13
.LBB0_12:                               #   in Loop: Header=BB0_8 Depth=4
	ld	a7, 240(sp)                     # 8-byte Folded Reload
	ld	t1, 256(sp)                     # 8-byte Folded Reload
.LBB0_13:                               #   in Loop: Header=BB0_8 Depth=4
	add	a3, a3, a7
	sub	a0, a4, a0
	add	a3, a3, t1
	add	a0, a0, a3
	fsw	fa5, 0(a0)
	#APP
	vfredusum.vs	v29, v2, v0
	vfmv.f.s	fa5, v29
	#NO_APP
	#APP
	vfredusum.vs	v29, v5, v0
	vfmv.f.s	fa4, v29
	#NO_APP
	#APP
	vfredusum.vs	v29, v8, v0
	vfmv.f.s	fa3, v29
	#NO_APP
	#APP
	vfredusum.vs	v29, v11, v0
	vfmv.f.s	fa2, v29
	#NO_APP
	fadd.s	fa5, fa4, fa5
	#APP
	vfredusum.vs	v29, v14, v0
	vfmv.f.s	fa4, v29
	#NO_APP
	fadd.s	fa3, fa3, fa2
	#APP
	vfredusum.vs	v29, v17, v0
	vfmv.f.s	fa2, v29
	#NO_APP
	fadd.s	fa4, fa4, fa2
	fadd.s	fa5, fa5, fa3
	#APP
	vfredusum.vs	v29, v20, v0
	vfmv.f.s	fa3, v29
	#NO_APP
	fadd.s	fa4, fa4, fa3
	#APP
	vfredusum.vs	v29, v23, v0
	vfmv.f.s	fa3, v29
	#NO_APP
	fadd.s	fa5, fa5, fa4
	#APP
	vfredusum.vs	v29, v26, v0
	vfmv.f.s	fa4, v29
	#NO_APP
	fadd.s	fa4, fa3, fa4
	fadd.s	fa5, fa5, fa4
	beqz	a6, .LBB0_15
# %bb.14:                               #   in Loop: Header=BB0_8 Depth=4
	flw	fa4, 4(a0)
	fadd.s	fa5, fa4, fa5
.LBB0_15:                               #   in Loop: Header=BB0_8 Depth=4
	fsw	fa5, 4(a0)
	#APP
	vfredusum.vs	v29, v3, v0
	vfmv.f.s	fa5, v29
	#NO_APP
	#APP
	vfredusum.vs	v29, v6, v0
	vfmv.f.s	fa4, v29
	#NO_APP
	#APP
	vfredusum.vs	v29, v9, v0
	vfmv.f.s	fa3, v29
	#NO_APP
	#APP
	vfredusum.vs	v29, v12, v0
	vfmv.f.s	fa2, v29
	#NO_APP
	fadd.s	fa5, fa4, fa5
	#APP
	vfredusum.vs	v29, v15, v0
	vfmv.f.s	fa4, v29
	#NO_APP
	fadd.s	fa3, fa3, fa2
	#APP
	vfredusum.vs	v29, v18, v0
	vfmv.f.s	fa2, v29
	#NO_APP
	fadd.s	fa4, fa4, fa2
	fadd.s	fa5, fa5, fa3
	#APP
	vfredusum.vs	v29, v21, v0
	vfmv.f.s	fa3, v29
	#NO_APP
	fadd.s	fa4, fa4, fa3
	#APP
	vfredusum.vs	v29, v24, v0
	vfmv.f.s	fa3, v29
	#NO_APP
	fadd.s	fa5, fa5, fa4
	#APP
	vfredusum.vs	v29, v27, v0
	vfmv.f.s	fa4, v29
	#NO_APP
	fadd.s	fa4, fa3, fa4
	fadd.s	fa5, fa5, fa4
	beqz	a6, .LBB0_7
# %bb.16:                               #   in Loop: Header=BB0_8 Depth=4
	flw	fa4, 8(a0)
	fadd.s	fa5, fa4, fa5
	j	.LBB0_7
.LBB0_17:
	ld	ra, 376(sp)                     # 8-byte Folded Reload
	ld	s0, 368(sp)                     # 8-byte Folded Reload
	ld	s1, 360(sp)                     # 8-byte Folded Reload
	ld	s2, 352(sp)                     # 8-byte Folded Reload
	ld	s3, 344(sp)                     # 8-byte Folded Reload
	ld	s4, 336(sp)                     # 8-byte Folded Reload
	ld	s5, 328(sp)                     # 8-byte Folded Reload
	ld	s6, 320(sp)                     # 8-byte Folded Reload
	ld	s7, 312(sp)                     # 8-byte Folded Reload
	ld	s8, 304(sp)                     # 8-byte Folded Reload
	ld	s9, 296(sp)                     # 8-byte Folded Reload
	ld	s10, 288(sp)                    # 8-byte Folded Reload
	ld	s11, 280(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 384
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
	.addrsig_sym I
	.addrsig_sym W
