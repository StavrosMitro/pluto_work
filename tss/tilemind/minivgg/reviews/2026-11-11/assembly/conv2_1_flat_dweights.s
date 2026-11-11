	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"rvv.c"
	.section	.text.kernel,"ax",@progbits
	.globl	kernel                          # -- Begin function kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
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
	li	s0, 0
	li	a1, 64
.Lpcrel_hi0:
	auipc	a2, %pcrel_hi(I)
	li	s7, 1
.Lpcrel_hi1:
	auipc	a3, %pcrel_hi(W)
	lui	a5, 163
	li	s5, 1304
	li	s6, 36
.Lpcrel_hi2:
	auipc	a4, %pcrel_hi(O)
	li	a0, 32
	lui	a7, 10
	#APP
	vsetvli	s1, a1, e32, m2, tu, ma
	#NO_APP
	#APP
	vmv.s.x	v0, zero
	#NO_APP
	addi	a6, a2, %pcrel_lo(.Lpcrel_hi0)
	addi	ra, a3, %pcrel_lo(.Lpcrel_hi1)
	addiw	a2, a5, 1168
	sd	a2, 8(sp)                       # 8-byte Folded Spill
	addi	a2, a4, %pcrel_lo(.Lpcrel_hi2)
	sd	a2, 32(sp)                      # 8-byte Folded Spill
	addi	a2, a6, 1104
	sd	a2, 64(sp)                      # 8-byte Folded Spill
	addi	a2, a6, 1168
	sd	a2, 56(sp)                      # 8-byte Folded Spill
	addi	a2, a6, 1176
	sd	a2, 48(sp)                      # 8-byte Folded Spill
	addiw	t2, a7, 768
	lui	t0, 18
	sd	a6, 40(sp)                      # 8-byte Folded Spill
	j	.LBB0_2
.LBB0_1:                                #   in Loop: Header=BB0_2 Depth=1
	li	s7, 0
	lui	a5, 163
	ld	a2, 40(sp)                      # 8-byte Folded Reload
	add	a2, a2, a5
	sd	a2, 40(sp)                      # 8-byte Folded Spill
	ld	ra, 16(sp)                      # 8-byte Folded Reload
	lui	a2, 288
	add	ra, ra, a2
	ld	s0, 24(sp)                      # 8-byte Folded Reload
	addi	s0, s0, 1
	ld	a2, 64(sp)                      # 8-byte Folded Reload
	add	a2, a2, a5
	sd	a2, 64(sp)                      # 8-byte Folded Spill
	ld	a2, 56(sp)                      # 8-byte Folded Reload
	add	a2, a2, a5
	sd	a2, 56(sp)                      # 8-byte Folded Spill
	ld	a2, 48(sp)                      # 8-byte Folded Reload
	add	a2, a2, a5
	sd	a2, 48(sp)                      # 8-byte Folded Spill
	beqz	s2, .LBB0_32
.LBB0_2:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_4 Depth 2
                                        #       Child Loop BB0_6 Depth 3
                                        #         Child Loop BB0_7 Depth 4
                                        #         Child Loop BB0_17 Depth 4
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_29 Depth 4
	li	s4, 0
	sd	s0, 24(sp)                      # 8-byte Folded Spill
	mul	s9, s0, a5
	ld	s8, 8(sp)                       # 8-byte Folded Reload
	add	s8, s8, s9
	add	s9, s9, a5
	sd	ra, 16(sp)                      # 8-byte Folded Spill
	j	.LBB0_4
.LBB0_3:                                #   in Loop: Header=BB0_4 Depth=2
	addi	s4, s4, 1
	addi	ra, ra, 1152
	beq	s4, a1, .LBB0_1
.LBB0_4:                                #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_6 Depth 3
                                        #         Child Loop BB0_7 Depth 4
                                        #         Child Loop BB0_17 Depth 4
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_29 Depth 4
	li	a7, 0
	li	a2, 1152
	mul	t3, s4, a2
	ld	a2, 32(sp)                      # 8-byte Folded Reload
	add	t3, t3, a2
	ld	t6, 48(sp)                      # 8-byte Folded Reload
	ld	t5, 56(sp)                      # 8-byte Folded Reload
	ld	t4, 64(sp)                      # 8-byte Folded Reload
	ld	s3, 40(sp)                      # 8-byte Folded Reload
	j	.LBB0_6
.LBB0_5:                                #   in Loop: Header=BB0_6 Depth=3
	fsw	fa5, 32(s10)
	addi	a7, a7, 1
	addi	s3, s3, 1304
	addi	t4, t4, 1304
	addi	t5, t5, 1304
	addi	t6, t6, 1304
	beq	a7, a0, .LBB0_3
.LBB0_6:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_7 Depth 4
                                        #         Child Loop BB0_17 Depth 4
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_29 Depth 4
	mul	a5, a7, s5
	mul	s10, a7, s6
	#APP
	vsetvli	s0, a1, e32, m2, tu, ma
	#NO_APP
	#APP
	vmv.v.i	v2, 0
	#NO_APP
	#APP
	vmv.v.i	v4, 0
	#NO_APP
	#APP
	vmv.v.i	v6, 0
	#NO_APP
	#APP
	vmv.v.i	v8, 0
	#NO_APP
	#APP
	vmv.v.i	v10, 0
	#NO_APP
	#APP
	vmv.v.i	v12, 0
	#NO_APP
	#APP
	vmv.v.i	v14, 0
	#NO_APP
	#APP
	vmv.v.i	v16, 0
	#NO_APP
	#APP
	vmv.v.i	v18, 0
	#NO_APP
	#APP
	vmv.v.i	v20, 0
	#NO_APP
	add	s11, s8, a5
	add	a5, a5, s9
	add	s10, s10, t3
	add	s11, s11, a6
	add	a5, a5, a6
	#APP
	vmv.v.i	v22, 0
	#NO_APP
	#APP
	vmv.v.i	v24, 0
	#NO_APP
	mv	s1, ra
	mv	s0, s3
.LBB0_7:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_6 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vsetvli	a3, a1, e32, m2, tu, ma
	#NO_APP
	#APP
	vle32.v	v28, (s0)
	#NO_APP
	#APP
	vle32.v	v26, (s1)
	#NO_APP
	#APP
	vfmacc.vv	v2, v28, v26
	#NO_APP
	slli	a3, a3, 2
	add	a3, a3, s0
	flw	fa5, 0(a3)
	addi	a2, s0, 72
	#APP
	vfslide1down.vf	v28, v28, fa5
	#NO_APP
	#APP
	vfmacc.vv	v4, v28, v26
	#NO_APP
	#APP
	vle32.v	v28, (a2)
	#NO_APP
	#APP
	vfmacc.vv	v6, v28, v26
	#NO_APP
	flw	fa5, 72(a3)
	addi	a2, s0, 256
	#APP
	vfslide1down.vf	v28, v28, fa5
	#NO_APP
	#APP
	vfmacc.vv	v8, v28, v26
	#NO_APP
	#APP
	vle32.v	v28, (a2)
	#NO_APP
	addi	a2, s1, 256
	#APP
	vle32.v	v26, (a2)
	#NO_APP
	#APP
	vfmacc.vv	v10, v28, v26
	#NO_APP
	flw	fa5, 256(a3)
	addi	a2, s0, 328
	#APP
	vfslide1down.vf	v28, v28, fa5
	#NO_APP
	#APP
	vfmacc.vv	v12, v28, v26
	#NO_APP
	#APP
	vle32.v	v28, (a2)
	#NO_APP
	#APP
	vfmacc.vv	v14, v28, v26
	#NO_APP
	flw	fa5, 328(a3)
	addi	a2, s0, 512
	#APP
	vfslide1down.vf	v28, v28, fa5
	#NO_APP
	#APP
	vfmacc.vv	v16, v28, v26
	#NO_APP
	#APP
	vle32.v	v28, (a2)
	#NO_APP
	addi	a2, s1, 512
	#APP
	vle32.v	v26, (a2)
	#NO_APP
	#APP
	vfmacc.vv	v18, v28, v26
	#NO_APP
	flw	fa5, 512(a3)
	addi	a2, s0, 584
	#APP
	vfslide1down.vf	v28, v28, fa5
	#NO_APP
	#APP
	vfmacc.vv	v20, v28, v26
	#NO_APP
	#APP
	vle32.v	v28, (a2)
	#NO_APP
	#APP
	vfmacc.vv	v22, v28, v26
	#NO_APP
	flw	fa5, 584(a3)
	addi	a2, s0, 768
	#APP
	vfslide1down.vf	v28, v28, fa5
	#NO_APP
	#APP
	vfmacc.vv	v24, v28, v26
	#NO_APP
	#APP
	vsetvli	a3, a1, e32, m2, tu, ma
	#NO_APP
	#APP
	vle32.v	v28, (a2)
	#NO_APP
	addi	a2, s1, 768
	#APP
	vle32.v	v26, (a2)
	#NO_APP
	#APP
	vfmacc.vv	v2, v28, v26
	#NO_APP
	slli	a3, a3, 2
	add	a3, a3, s0
	flw	fa5, 768(a3)
	addi	a2, s0, 840
	#APP
	vfslide1down.vf	v28, v28, fa5
	#NO_APP
	#APP
	vfmacc.vv	v4, v28, v26
	#NO_APP
	#APP
	vle32.v	v28, (a2)
	#NO_APP
	#APP
	vfmacc.vv	v6, v28, v26
	#NO_APP
	flw	fa5, 840(a3)
	addi	a2, s0, 1024
	#APP
	vfslide1down.vf	v28, v28, fa5
	#NO_APP
	#APP
	vfmacc.vv	v8, v28, v26
	#NO_APP
	#APP
	vsetvli	a3, a0, e32, m2, tu, ma
	#NO_APP
	#APP
	vle32.v	v28, (a2)
	#NO_APP
	addi	a2, s1, 1024
	#APP
	vle32.v	v26, (a2)
	#NO_APP
	#APP
	vfmacc.vv	v10, v28, v26
	#NO_APP
	slli	a3, a3, 2
	add	a3, a3, s0
	flw	fa5, 1024(a3)
	addi	a2, s0, 1096
	#APP
	vfslide1down.vf	v28, v28, fa5
	#NO_APP
	#APP
	vfmacc.vv	v12, v28, v26
	#NO_APP
	#APP
	vle32.v	v28, (a2)
	#NO_APP
	#APP
	vfmacc.vv	v14, v28, v26
	#NO_APP
	flw	fa5, 1096(a3)
	add	s0, s0, t2
	#APP
	vfslide1down.vf	v28, v28, fa5
	#NO_APP
	#APP
	vfmacc.vv	v16, v28, v26
	#NO_APP
	add	s1, s1, t0
	bne	s0, a5, .LBB0_7
# %bb.8:                                #   in Loop: Header=BB0_6 Depth=3
	#APP
	vsetvli	a2, a1, e32, m2, tu, ma
	#NO_APP
	#APP
	vfredusum.vs	v28, v2, v0
	vfmv.f.s	fa5, v28
	#NO_APP
	#APP
	vfredusum.vs	v28, v10, v0
	vfmv.f.s	fa4, v28
	#NO_APP
	fadd.s	fa5, fa4, fa5
	#APP
	vfredusum.vs	v28, v18, v0
	vfmv.f.s	fa4, v28
	#NO_APP
	andi	s2, s7, 1
	fadd.s	fa5, fa5, fa4
	bnez	s2, .LBB0_10
# %bb.9:                                #   in Loop: Header=BB0_6 Depth=3
	flw	fa4, 0(s10)
	fadd.s	fa5, fa4, fa5
.LBB0_10:                               #   in Loop: Header=BB0_6 Depth=3
	fsw	fa5, 0(s10)
	#APP
	vfredusum.vs	v28, v4, v0
	vfmv.f.s	fa5, v28
	#NO_APP
	#APP
	vfredusum.vs	v28, v12, v0
	vfmv.f.s	fa4, v28
	#NO_APP
	fadd.s	fa5, fa4, fa5
	#APP
	vfredusum.vs	v28, v20, v0
	vfmv.f.s	fa4, v28
	#NO_APP
	fadd.s	fa5, fa5, fa4
	bnez	s2, .LBB0_12
# %bb.11:                               #   in Loop: Header=BB0_6 Depth=3
	flw	fa4, 4(s10)
	fadd.s	fa5, fa4, fa5
.LBB0_12:                               #   in Loop: Header=BB0_6 Depth=3
	fsw	fa5, 4(s10)
	#APP
	vfredusum.vs	v28, v6, v0
	vfmv.f.s	fa5, v28
	#NO_APP
	#APP
	vfredusum.vs	v28, v14, v0
	vfmv.f.s	fa4, v28
	#NO_APP
	fadd.s	fa5, fa4, fa5
	#APP
	vfredusum.vs	v28, v22, v0
	vfmv.f.s	fa4, v28
	#NO_APP
	fadd.s	fa5, fa5, fa4
	bnez	s2, .LBB0_14
# %bb.13:                               #   in Loop: Header=BB0_6 Depth=3
	flw	fa4, 12(s10)
	fadd.s	fa5, fa4, fa5
.LBB0_14:                               #   in Loop: Header=BB0_6 Depth=3
	fsw	fa5, 12(s10)
	#APP
	vfredusum.vs	v28, v8, v0
	vfmv.f.s	fa5, v28
	#NO_APP
	#APP
	vfredusum.vs	v28, v16, v0
	vfmv.f.s	fa4, v28
	#NO_APP
	fadd.s	fa5, fa4, fa5
	#APP
	vfredusum.vs	v28, v24, v0
	vfmv.f.s	fa4, v28
	#NO_APP
	fadd.s	fa5, fa5, fa4
	bnez	s2, .LBB0_16
# %bb.15:                               #   in Loop: Header=BB0_6 Depth=3
	flw	fa4, 16(s10)
	fadd.s	fa5, fa4, fa5
.LBB0_16:                               #   in Loop: Header=BB0_6 Depth=3
	fsw	fa5, 16(s10)
	#APP
	vsetvli	a2, a1, e32, m2, tu, ma
	#NO_APP
	#APP
	vmv.v.i	v2, 0
	#NO_APP
	#APP
	vmv.v.i	v4, 0
	#NO_APP
	#APP
	vmv.v.i	v6, 0
	#NO_APP
	#APP
	vmv.v.i	v8, 0
	#NO_APP
	#APP
	vmv.v.i	v10, 0
	#NO_APP
	#APP
	vmv.v.i	v12, 0
	#NO_APP
	li	a5, 16
	mv	s0, ra
	mv	s1, t4
.LBB0_17:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_6 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vsetvli	a2, a1, e32, m2, tu, ma
	#NO_APP
	addi	a2, s1, -1096
	addi	a3, s1, -1024
	addi	t1, s1, -840
	#APP
	vle32.v	v16, (a2)
	#NO_APP
	addi	a2, s0, 256
	#APP
	vle32.v	v14, (s0)
	#NO_APP
	#APP
	vfmacc.vv	v2, v16, v14
	#NO_APP
	#APP
	vle32.v	v18, (a3)
	#NO_APP
	addi	a3, s1, -768
	#APP
	vfmacc.vv	v4, v18, v14
	#NO_APP
	#APP
	vle32.v	v16, (t1)
	#NO_APP
	addi	a4, s1, -584
	#APP
	vle32.v	v14, (a2)
	#NO_APP
	addi	a2, s0, 512
	#APP
	vfmacc.vv	v6, v16, v14
	#NO_APP
	#APP
	vle32.v	v18, (a3)
	#NO_APP
	addi	a3, s1, -512
	#APP
	vfmacc.vv	v8, v18, v14
	#NO_APP
	#APP
	vle32.v	v16, (a4)
	#NO_APP
	addi	a4, s1, -328
	#APP
	vle32.v	v14, (a2)
	#NO_APP
	addi	a2, s0, 768
	#APP
	vfmacc.vv	v10, v16, v14
	#NO_APP
	#APP
	vle32.v	v18, (a3)
	#NO_APP
	#APP
	vfmacc.vv	v12, v18, v14
	#NO_APP
	#APP
	vsetvli	a3, a1, e32, m2, tu, ma
	#NO_APP
	#APP
	vle32.v	v16, (a4)
	#NO_APP
	addi	a3, s1, -256
	#APP
	vle32.v	v14, (a2)
	#NO_APP
	addi	a2, s1, -72
	#APP
	vfmacc.vv	v2, v16, v14
	#NO_APP
	#APP
	vle32.v	v18, (a3)
	#NO_APP
	#APP
	vfmacc.vv	v4, v18, v14
	#NO_APP
	#APP
	vsetvli	a3, a0, e32, m2, tu, ma
	#NO_APP
	#APP
	vle32.v	v16, (a2)
	#NO_APP
	addi	a2, s0, 1024
	#APP
	vle32.v	v14, (a2)
	#NO_APP
	#APP
	vfmacc.vv	v6, v16, v14
	#NO_APP
	#APP
	vle32.v	v18, (s1)
	#NO_APP
	#APP
	vfmacc.vv	v8, v18, v14
	#NO_APP
	add	s1, s1, t2
	addi	a5, a5, -1
	add	s0, s0, t0
	bnez	a5, .LBB0_17
# %bb.18:                               #   in Loop: Header=BB0_6 Depth=3
	#APP
	vsetvli	a2, a1, e32, m2, tu, ma
	#NO_APP
	#APP
	vfredusum.vs	v16, v2, v0
	vfmv.f.s	fa5, v16
	#NO_APP
	#APP
	vfredusum.vs	v16, v6, v0
	vfmv.f.s	fa4, v16
	#NO_APP
	fadd.s	fa5, fa4, fa5
	#APP
	vfredusum.vs	v16, v10, v0
	vfmv.f.s	fa4, v16
	#NO_APP
	fadd.s	fa5, fa5, fa4
	bnez	s2, .LBB0_20
# %bb.19:                               #   in Loop: Header=BB0_6 Depth=3
	flw	fa4, 8(s10)
	fadd.s	fa5, fa4, fa5
.LBB0_20:                               #   in Loop: Header=BB0_6 Depth=3
	fsw	fa5, 8(s10)
	#APP
	vfredusum.vs	v16, v4, v0
	vfmv.f.s	fa5, v16
	#NO_APP
	#APP
	vfredusum.vs	v16, v8, v0
	vfmv.f.s	fa4, v16
	#NO_APP
	fadd.s	fa5, fa4, fa5
	#APP
	vfredusum.vs	v16, v12, v0
	vfmv.f.s	fa4, v16
	#NO_APP
	fadd.s	fa5, fa5, fa4
	bnez	s2, .LBB0_22
# %bb.21:                               #   in Loop: Header=BB0_6 Depth=3
	flw	fa4, 20(s10)
	fadd.s	fa5, fa4, fa5
.LBB0_22:                               #   in Loop: Header=BB0_6 Depth=3
	fsw	fa5, 20(s10)
	#APP
	vsetvli	a2, a1, e32, m2, tu, ma
	#NO_APP
	#APP
	vmv.v.i	v2, 0
	#NO_APP
	#APP
	vmv.v.i	v4, 0
	#NO_APP
	#APP
	vmv.v.i	v6, 0
	#NO_APP
	#APP
	vmv.v.i	v8, 0
	#NO_APP
	#APP
	vmv.v.i	v10, 0
	#NO_APP
	#APP
	vmv.v.i	v12, 0
	#NO_APP
	mv	a5, ra
	mv	s0, t5
.LBB0_23:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_6 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vsetvli	a2, a1, e32, m2, tu, ma
	#NO_APP
	addi	a3, s0, -1024
	#APP
	vle32.v	v16, (a3)
	#NO_APP
	#APP
	vle32.v	v14, (a5)
	#NO_APP
	#APP
	vfmacc.vv	v2, v16, v14
	#NO_APP
	slli	a2, a2, 2
	add	a2, a2, s0
	flw	fa5, -1024(a2)
	addi	a3, s0, -768
	#APP
	vfslide1down.vf	v16, v16, fa5
	#NO_APP
	#APP
	vfmacc.vv	v4, v16, v14
	#NO_APP
	#APP
	vle32.v	v16, (a3)
	#NO_APP
	addi	a3, a5, 256
	#APP
	vle32.v	v14, (a3)
	#NO_APP
	#APP
	vfmacc.vv	v6, v16, v14
	#NO_APP
	flw	fa5, -768(a2)
	addi	a3, s0, -512
	#APP
	vfslide1down.vf	v16, v16, fa5
	#NO_APP
	#APP
	vfmacc.vv	v8, v16, v14
	#NO_APP
	#APP
	vle32.v	v16, (a3)
	#NO_APP
	addi	a3, a5, 512
	#APP
	vle32.v	v14, (a3)
	#NO_APP
	#APP
	vfmacc.vv	v10, v16, v14
	#NO_APP
	flw	fa5, -512(a2)
	addi	a2, s0, -256
	#APP
	vfslide1down.vf	v16, v16, fa5
	#NO_APP
	#APP
	vfmacc.vv	v12, v16, v14
	#NO_APP
	#APP
	vsetvli	a3, a1, e32, m2, tu, ma
	#NO_APP
	#APP
	vle32.v	v16, (a2)
	#NO_APP
	addi	a2, a5, 768
	#APP
	vle32.v	v14, (a2)
	#NO_APP
	#APP
	vfmacc.vv	v2, v16, v14
	#NO_APP
	slli	a3, a3, 2
	add	a3, a3, s0
	flw	fa5, -256(a3)
	addi	a2, a5, 1024
	#APP
	vfslide1down.vf	v16, v16, fa5
	#NO_APP
	#APP
	vfmacc.vv	v4, v16, v14
	#NO_APP
	#APP
	vsetvli	a3, a0, e32, m2, tu, ma
	#NO_APP
	#APP
	vle32.v	v16, (s0)
	#NO_APP
	#APP
	vle32.v	v14, (a2)
	#NO_APP
	#APP
	vfmacc.vv	v6, v16, v14
	#NO_APP
	slli	a3, a3, 2
	add	a3, a3, s0
	flw	fa5, 0(a3)
	add	s0, s0, t2
	#APP
	vfslide1down.vf	v16, v16, fa5
	#NO_APP
	#APP
	vfmacc.vv	v8, v16, v14
	#NO_APP
	add	a5, a5, t0
	bne	s0, s11, .LBB0_23
# %bb.24:                               #   in Loop: Header=BB0_6 Depth=3
	#APP
	vsetvli	a2, a1, e32, m2, tu, ma
	#NO_APP
	#APP
	vfredusum.vs	v16, v2, v0
	vfmv.f.s	fa5, v16
	#NO_APP
	#APP
	vfredusum.vs	v16, v6, v0
	vfmv.f.s	fa4, v16
	#NO_APP
	fadd.s	fa5, fa4, fa5
	#APP
	vfredusum.vs	v16, v10, v0
	vfmv.f.s	fa4, v16
	#NO_APP
	fadd.s	fa5, fa5, fa4
	bnez	s2, .LBB0_26
# %bb.25:                               #   in Loop: Header=BB0_6 Depth=3
	flw	fa4, 24(s10)
	fadd.s	fa5, fa4, fa5
.LBB0_26:                               #   in Loop: Header=BB0_6 Depth=3
	fsw	fa5, 24(s10)
	#APP
	vfredusum.vs	v16, v4, v0
	vfmv.f.s	fa5, v16
	#NO_APP
	#APP
	vfredusum.vs	v16, v8, v0
	vfmv.f.s	fa4, v16
	#NO_APP
	fadd.s	fa5, fa4, fa5
	#APP
	vfredusum.vs	v16, v12, v0
	vfmv.f.s	fa4, v16
	#NO_APP
	fadd.s	fa5, fa5, fa4
	bnez	s2, .LBB0_28
# %bb.27:                               #   in Loop: Header=BB0_6 Depth=3
	flw	fa4, 28(s10)
	fadd.s	fa5, fa4, fa5
.LBB0_28:                               #   in Loop: Header=BB0_6 Depth=3
	fsw	fa5, 28(s10)
	#APP
	vsetvli	a2, a1, e32, m2, tu, ma
	#NO_APP
	#APP
	vmv.v.i	v2, 0
	#NO_APP
	#APP
	vmv.v.i	v4, 0
	#NO_APP
	#APP
	vmv.v.i	v6, 0
	#NO_APP
	li	a5, 16
	mv	s0, ra
	mv	s1, t6
.LBB0_29:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_6 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vsetvli	a2, a1, e32, m2, tu, ma
	#NO_APP
	addi	a2, s1, -1024
	addi	a3, s1, -768
	addi	a4, s0, 256
	#APP
	vle32.v	v10, (a2)
	#NO_APP
	addi	a2, s1, -512
	#APP
	vle32.v	v8, (s0)
	#NO_APP
	#APP
	vfmacc.vv	v2, v10, v8
	#NO_APP
	#APP
	vle32.v	v10, (a3)
	#NO_APP
	addi	a3, s0, 512
	#APP
	vle32.v	v8, (a4)
	#NO_APP
	addi	a4, s1, -256
	#APP
	vfmacc.vv	v4, v10, v8
	#NO_APP
	#APP
	vle32.v	v10, (a2)
	#NO_APP
	addi	a2, s0, 768
	#APP
	vle32.v	v8, (a3)
	#NO_APP
	#APP
	vfmacc.vv	v6, v10, v8
	#NO_APP
	#APP
	vsetvli	a3, a1, e32, m2, tu, ma
	#NO_APP
	#APP
	vle32.v	v10, (a4)
	#NO_APP
	addi	a3, s0, 1024
	#APP
	vle32.v	v8, (a2)
	#NO_APP
	#APP
	vfmacc.vv	v2, v10, v8
	#NO_APP
	#APP
	vsetvli	a2, a0, e32, m2, tu, ma
	#NO_APP
	#APP
	vle32.v	v10, (s1)
	#NO_APP
	#APP
	vle32.v	v8, (a3)
	#NO_APP
	#APP
	vfmacc.vv	v4, v10, v8
	#NO_APP
	add	s1, s1, t2
	addi	a5, a5, -1
	add	s0, s0, t0
	bnez	a5, .LBB0_29
# %bb.30:                               #   in Loop: Header=BB0_6 Depth=3
	#APP
	vsetvli	a2, a1, e32, m2, tu, ma
	#NO_APP
	#APP
	vfredusum.vs	v10, v2, v0
	vfmv.f.s	fa5, v10
	#NO_APP
	#APP
	vfredusum.vs	v10, v4, v0
	vfmv.f.s	fa4, v10
	#NO_APP
	fadd.s	fa5, fa4, fa5
	#APP
	vfredusum.vs	v10, v6, v0
	vfmv.f.s	fa4, v10
	#NO_APP
	fadd.s	fa5, fa5, fa4
	bnez	s2, .LBB0_5
# %bb.31:                               #   in Loop: Header=BB0_6 Depth=3
	flw	fa4, 32(s10)
	fadd.s	fa5, fa4, fa5
	j	.LBB0_5
.LBB0_32:
	ld	ra, 168(sp)                     # 8-byte Folded Reload
	ld	s0, 160(sp)                     # 8-byte Folded Reload
	ld	s1, 152(sp)                     # 8-byte Folded Reload
	ld	s2, 144(sp)                     # 8-byte Folded Reload
	ld	s3, 136(sp)                     # 8-byte Folded Reload
	ld	s4, 128(sp)                     # 8-byte Folded Reload
	ld	s5, 120(sp)                     # 8-byte Folded Reload
	ld	s6, 112(sp)                     # 8-byte Folded Reload
	ld	s7, 104(sp)                     # 8-byte Folded Reload
	ld	s8, 96(sp)                      # 8-byte Folded Reload
	ld	s9, 88(sp)                      # 8-byte Folded Reload
	ld	s10, 80(sp)                     # 8-byte Folded Reload
	ld	s11, 72(sp)                     # 8-byte Folded Reload
	addi	sp, sp, 176
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
	.addrsig_sym I
	.addrsig_sym W
