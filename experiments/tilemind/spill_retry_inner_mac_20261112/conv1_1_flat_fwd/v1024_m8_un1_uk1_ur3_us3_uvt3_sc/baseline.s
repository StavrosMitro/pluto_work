	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"rvv.c"
	.section	.text.kernel,"ax",@progbits
	.globl	kernel                          # -- Begin function kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
# %bb.0:
	addi	sp, sp, -496
	sd	ra, 488(sp)                     # 8-byte Folded Spill
	sd	s0, 480(sp)                     # 8-byte Folded Spill
	sd	s1, 472(sp)                     # 8-byte Folded Spill
	sd	s2, 464(sp)                     # 8-byte Folded Spill
	sd	s3, 456(sp)                     # 8-byte Folded Spill
	sd	s4, 448(sp)                     # 8-byte Folded Spill
	sd	s5, 440(sp)                     # 8-byte Folded Spill
	sd	s6, 432(sp)                     # 8-byte Folded Spill
	sd	s7, 424(sp)                     # 8-byte Folded Spill
	sd	s8, 416(sp)                     # 8-byte Folded Spill
	sd	s9, 408(sp)                     # 8-byte Folded Spill
	sd	s10, 400(sp)                    # 8-byte Folded Spill
	sd	s11, 392(sp)                    # 8-byte Folded Spill
	li	a2, 0
	sd	zero, 160(sp)                   # 8-byte Folded Spill
	li	a3, 0
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(W)
	li	a1, 8
	sd	a1, 184(sp)                     # 8-byte Folded Spill
.Lpcrel_hi1:
	auipc	a1, %pcrel_hi(I)
	lui	a5, 3
	lui	a4, 1
	lui	s1, 2
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	a1, a1, %pcrel_lo(.Lpcrel_hi1)
	sd	a1, 144(sp)                     # 8-byte Folded Spill
	addiw	a1, a5, 1608
	addiw	s0, s1, -488
	sd	s0, 128(sp)                     # 8-byte Folded Spill
	addiw	s0, s1, -484
	sd	s0, 120(sp)                     # 8-byte Folded Spill
	addiw	s0, s1, -352
	sd	s0, 112(sp)                     # 8-byte Folded Spill
	addiw	s0, s1, -348
	sd	s0, 104(sp)                     # 8-byte Folded Spill
	addiw	s0, s1, -216
	sd	s0, 96(sp)                      # 8-byte Folded Spill
	addiw	s1, s1, -212
	sd	s1, 88(sp)                      # 8-byte Folded Spill
	addiw	s1, a5, 48
	sd	s1, 80(sp)                      # 8-byte Folded Spill
	addiw	s1, a5, 52
	sd	s1, 72(sp)                      # 8-byte Folded Spill
	addiw	s1, a5, 184
	sd	s1, 64(sp)                      # 8-byte Folded Spill
	addiw	s1, a5, 188
	sd	s1, 56(sp)                      # 8-byte Folded Spill
	addiw	s1, a5, 320
	sd	s1, 48(sp)                      # 8-byte Folded Spill
	addiw	a5, a5, 324
	sd	a5, 40(sp)                      # 8-byte Folded Spill
	addiw	a5, a4, 4
	sd	a5, 32(sp)                      # 8-byte Folded Spill
	addiw	a5, a4, 136
	sd	a5, 24(sp)                      # 8-byte Folded Spill
	addiw	a5, a4, 140
	sd	a5, 16(sp)                      # 8-byte Folded Spill
	sd	a0, 376(sp)                     # 8-byte Folded Spill
	addi	a0, a0, 16
	sd	a0, 152(sp)                     # 8-byte Folded Spill
	sd	a1, 136(sp)                     # 8-byte Folded Spill
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
	sd	a3, 0(sp)                       # 8-byte Folded Spill
	li	a5, 0
	sd	a2, 8(sp)                       # 8-byte Folded Spill
	li	a0, 864
	mul	a0, a2, a0
	addi	a0, a0, 124
	sd	a0, 176(sp)                     # 8-byte Folded Spill
	ld	a0, 144(sp)                     # 8-byte Folded Reload
	sd	a0, 384(sp)                     # 8-byte Folded Spill
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
	li	s4, 0
	mul	a6, a5, a1
	addiw	t0, a4, 272
	addiw	a7, a4, 276
	lui	a0, 2
	addiw	t1, a0, 536
	addiw	t2, a0, 540
	addiw	s5, a0, 672
	addiw	t3, a0, 676
	addiw	t5, a0, 808
	addiw	t4, a0, 812
	lui	a1, 3
	addiw	s6, a1, 1072
	addiw	s1, a1, 1076
	addiw	s8, a1, 1208
	addiw	a0, a1, 1212
	addiw	s2, a1, 1344
	addiw	a1, a1, 1348
	ld	a3, 144(sp)                     # 8-byte Folded Reload
	add	a3, a3, a6
	add	a2, a3, a4
	sd	a2, 368(sp)                     # 8-byte Folded Spill
	addi	a2, a3, 2047
	ld	s0, 128(sp)                     # 8-byte Folded Reload
	add	s0, s0, a3
	sd	s0, 360(sp)                     # 8-byte Folded Spill
	ld	s0, 120(sp)                     # 8-byte Folded Reload
	add	s0, s0, a3
	sd	s0, 352(sp)                     # 8-byte Folded Spill
	ld	s0, 112(sp)                     # 8-byte Folded Reload
	add	s0, s0, a3
	sd	s0, 344(sp)                     # 8-byte Folded Spill
	ld	s0, 104(sp)                     # 8-byte Folded Reload
	add	s0, s0, a3
	sd	s0, 336(sp)                     # 8-byte Folded Spill
	ld	s0, 96(sp)                      # 8-byte Folded Reload
	add	s0, s0, a3
	sd	s0, 328(sp)                     # 8-byte Folded Spill
	ld	s0, 88(sp)                      # 8-byte Folded Reload
	add	s0, s0, a3
	sd	s0, 320(sp)                     # 8-byte Folded Spill
	ld	ra, 80(sp)                      # 8-byte Folded Reload
	add	ra, ra, a3
	ld	s0, 72(sp)                      # 8-byte Folded Reload
	add	s0, s0, a3
	sd	s0, 312(sp)                     # 8-byte Folded Spill
	ld	a6, 64(sp)                      # 8-byte Folded Reload
	add	a6, a6, a3
	ld	s0, 56(sp)                      # 8-byte Folded Reload
	add	s0, s0, a3
	sd	s0, 304(sp)                     # 8-byte Folded Spill
	add	t0, t0, a3
	add	a7, a7, a3
	sd	a7, 296(sp)                     # 8-byte Folded Spill
	add	t1, t1, a3
	add	t2, t2, a3
	sd	t2, 288(sp)                     # 8-byte Folded Spill
	add	s5, s5, a3
	add	t3, t3, a3
	sd	t3, 280(sp)                     # 8-byte Folded Spill
	li	s0, 108
	add	t5, t5, a3
	add	t4, t4, a3
	sd	t4, 272(sp)                     # 8-byte Folded Spill
	add	s6, s6, a3
	add	s1, s1, a3
	sd	s1, 264(sp)                     # 8-byte Folded Spill
	add	s8, s8, a3
	add	a0, a0, a3
	sd	a0, 256(sp)                     # 8-byte Folded Spill
	add	s2, s2, a3
	add	a1, a1, a3
	sd	a1, 248(sp)                     # 8-byte Folded Spill
	ld	s9, 48(sp)                      # 8-byte Folded Reload
	add	s9, s9, a3
	ld	a0, 40(sp)                      # 8-byte Folded Reload
	add	a0, a0, a3
	sd	a0, 240(sp)                     # 8-byte Folded Spill
	ld	a0, 32(sp)                      # 8-byte Folded Reload
	add	a0, a0, a3
	sd	a0, 232(sp)                     # 8-byte Folded Spill
	ld	a7, 24(sp)                      # 8-byte Folded Reload
	add	a7, a7, a3
	ld	a0, 16(sp)                      # 8-byte Folded Reload
	add	a0, a0, a3
	sd	a0, 224(sp)                     # 8-byte Folded Spill
	addi	t2, a2, 1025
	addi	a0, a2, 1029
	sd	a0, 216(sp)                     # 8-byte Folded Spill
	addi	t6, a2, 1161
	addi	a0, a2, 1165
	sd	a0, 208(sp)                     # 8-byte Folded Spill
	addi	s10, a2, 1297
	addi	a0, a2, 1301
	sd	a0, 200(sp)                     # 8-byte Folded Spill
	lui	a0, 34
	sd	a5, 168(sp)                     # 8-byte Folded Spill
	mul	a0, a5, a0
	sd	a0, 192(sp)                     # 8-byte Folded Spill
	ld	s11, 152(sp)                    # 8-byte Folded Reload
	ld	s1, 160(sp)                     # 8-byte Folded Reload
	ld	a3, 376(sp)                     # 8-byte Folded Reload
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_4 Depth 4
	li	a0, 256
	#APP
	vsetvli	t4, a0, e32, m8, ta, ma
	#NO_APP
	slli	s3, s1, 2
.Lpcrel_hi2:
	auipc	a0, %pcrel_hi(bias)
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi2)
	add	s3, s3, a0
	flw	fa5, 0(s3)
	#APP
	vfmv.v.f	v0, fa5
	#NO_APP
	flw	fa5, 0(s3)
	#APP
	vfmv.v.f	v8, fa5
	#NO_APP
	flw	fa5, 0(s3)
	mul	a0, s4, s0
	ld	a1, 176(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	add	a0, a0, a3
	#APP
	vfmv.v.f	v16, fa5
	#NO_APP
	slli	t4, t4, 2
	ld	a1, 384(sp)                     # 8-byte Folded Reload
	mv	s0, s11
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v24, (a1)
	#NO_APP
	flw	fa5, -16(s0)
	add	a2, a1, t4
	#APP
	vfmacc.vf	v0, fa5, v24
	#NO_APP
	flw	fa5, 0(a2)
	#APP
	vfslide1down.vf	v24, v24, fa5
	#NO_APP
	flw	fa5, -12(s0)
	#APP
	vfmacc.vf	v0, fa5, v24
	#NO_APP
	flw	fa5, 4(a2)
	#APP
	vfslide1down.vf	v24, v24, fa5
	#NO_APP
	flw	fa5, -8(s0)
	addi	a3, a1, 136
	#APP
	vfmacc.vf	v0, fa5, v24
	#NO_APP
	#APP
	vle32.v	v24, (a3)
	#NO_APP
	flw	fa5, -4(s0)
	#APP
	vfmacc.vf	v0, fa5, v24
	#NO_APP
	flw	fa5, 136(a2)
	#APP
	vfslide1down.vf	v24, v24, fa5
	#NO_APP
	flw	fa5, 0(s0)
	#APP
	vfmacc.vf	v0, fa5, v24
	#NO_APP
	flw	fa5, 140(a2)
	#APP
	vfslide1down.vf	v24, v24, fa5
	#NO_APP
	flw	fa5, 4(s0)
	addi	a3, a1, 272
	#APP
	vfmacc.vf	v0, fa5, v24
	#NO_APP
	#APP
	vle32.v	v24, (a3)
	#NO_APP
	flw	fa5, 8(s0)
	#APP
	vfmacc.vf	v0, fa5, v24
	#NO_APP
	flw	fa5, 272(a2)
	#APP
	vfslide1down.vf	v24, v24, fa5
	#NO_APP
	flw	fa5, 12(s0)
	#APP
	vfmacc.vf	v0, fa5, v24
	#NO_APP
	flw	fa5, 276(a2)
	#APP
	vfslide1down.vf	v24, v24, fa5
	#NO_APP
	flw	fa5, 16(s0)
	addi	a3, a1, 1024
	#APP
	vfmacc.vf	v0, fa5, v24
	#NO_APP
	#APP
	vle32.v	v24, (a3)
	#NO_APP
	flw	fa5, -16(s0)
	#APP
	vfmacc.vf	v8, fa5, v24
	#NO_APP
	flw	fa5, 1024(a2)
	#APP
	vfslide1down.vf	v24, v24, fa5
	#NO_APP
	flw	fa5, -12(s0)
	#APP
	vfmacc.vf	v8, fa5, v24
	#NO_APP
	flw	fa5, 1028(a2)
	#APP
	vfslide1down.vf	v24, v24, fa5
	#NO_APP
	flw	fa5, -8(s0)
	addi	a3, a1, 1160
	#APP
	vfmacc.vf	v8, fa5, v24
	#NO_APP
	#APP
	vle32.v	v24, (a3)
	#NO_APP
	flw	fa5, -4(s0)
	#APP
	vfmacc.vf	v8, fa5, v24
	#NO_APP
	flw	fa5, 1160(a2)
	#APP
	vfslide1down.vf	v24, v24, fa5
	#NO_APP
	flw	fa5, 0(s0)
	#APP
	vfmacc.vf	v8, fa5, v24
	#NO_APP
	flw	fa5, 1164(a2)
	#APP
	vfslide1down.vf	v24, v24, fa5
	#NO_APP
	flw	fa5, 4(s0)
	addi	a3, a1, 1296
	#APP
	vfmacc.vf	v8, fa5, v24
	#NO_APP
	#APP
	vle32.v	v24, (a3)
	#NO_APP
	flw	fa5, 8(s0)
	#APP
	vfmacc.vf	v8, fa5, v24
	#NO_APP
	flw	fa5, 1296(a2)
	#APP
	vfslide1down.vf	v24, v24, fa5
	#NO_APP
	flw	fa5, 12(s0)
	#APP
	vfmacc.vf	v8, fa5, v24
	#NO_APP
	flw	fa5, 1300(a2)
	#APP
	vfslide1down.vf	v24, v24, fa5
	#NO_APP
	flw	fa5, 16(s0)
	addi	a3, a1, 2047
	addi	a5, a3, 1
	#APP
	vfmacc.vf	v8, fa5, v24
	#NO_APP
	#APP
	vle32.v	v24, (a5)
	#NO_APP
	flw	fa5, -16(s0)
	addi	a2, a2, 2047
	#APP
	vfmacc.vf	v16, fa5, v24
	#NO_APP
	flw	fa5, 1(a2)
	#APP
	vfslide1down.vf	v24, v24, fa5
	#NO_APP
	flw	fa5, -12(s0)
	#APP
	vfmacc.vf	v16, fa5, v24
	#NO_APP
	flw	fa5, 5(a2)
	#APP
	vfslide1down.vf	v24, v24, fa5
	#NO_APP
	flw	fa5, -8(s0)
	addi	a5, a3, 137
	#APP
	vfmacc.vf	v16, fa5, v24
	#NO_APP
	#APP
	vle32.v	v24, (a5)
	#NO_APP
	flw	fa5, -4(s0)
	#APP
	vfmacc.vf	v16, fa5, v24
	#NO_APP
	flw	fa5, 137(a2)
	#APP
	vfslide1down.vf	v24, v24, fa5
	#NO_APP
	flw	fa5, 0(s0)
	#APP
	vfmacc.vf	v16, fa5, v24
	#NO_APP
	flw	fa5, 141(a2)
	#APP
	vfslide1down.vf	v24, v24, fa5
	#NO_APP
	flw	fa5, 4(s0)
	addi	a3, a3, 273
	#APP
	vfmacc.vf	v16, fa5, v24
	#NO_APP
	#APP
	vle32.v	v24, (a3)
	#NO_APP
	flw	fa5, 8(s0)
	#APP
	vfmacc.vf	v16, fa5, v24
	#NO_APP
	flw	fa5, 273(a2)
	#APP
	vfslide1down.vf	v24, v24, fa5
	#NO_APP
	flw	fa5, 12(s0)
	#APP
	vfmacc.vf	v16, fa5, v24
	#NO_APP
	flw	fa5, 277(a2)
	#APP
	vfslide1down.vf	v24, v24, fa5
	#NO_APP
	flw	fa5, 16(s0)
	addiw	a2, a4, 536
	addi	s0, s0, 36
	#APP
	vfmacc.vf	v16, fa5, v24
	#NO_APP
	add	a1, a1, a2
	bne	s0, a0, .LBB0_4
# %bb.5:                                #   in Loop: Header=BB0_3 Depth=3
	slli	a0, s1, 8
	slli	a1, s1, 12
.Lpcrel_hi3:
	auipc	a2, %pcrel_hi(O)
	add	a0, a0, a1
	addi	a1, a2, %pcrel_lo(.Lpcrel_hi3)
	ld	a2, 192(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	add	t3, a1, a0
	#APP
	vse32.v	v0, (t3)
	#NO_APP
	addi	a0, t3, 1024
	addi	s7, t3, 2047
	#APP
	vse32.v	v8, (a0)
	#NO_APP
	addi	a0, s7, 1
	#APP
	vse32.v	v16, (a0)
	#NO_APP
	flw	fa5, 0(s3)
	li	s0, 108
	mul	a0, s1, s0
	ld	a3, 376(sp)                     # 8-byte Folded Reload
	add	a0, a0, a3
	#APP
	vfmv.v.f	v0, fa5
	#NO_APP
	#APP
	vle32.v	v8, (t2)
	#NO_APP
	flw	fa5, 0(a0)
	add	a1, t2, t4
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfslide1down.vf	v8, v8, fa5
	#NO_APP
	flw	fa5, 4(a0)
	ld	a1, 216(sp)                     # 8-byte Folded Reload
	add	a1, a1, t4
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfslide1down.vf	v8, v8, fa5
	#NO_APP
	flw	fa5, 8(a0)
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	#APP
	vle32.v	v8, (t6)
	#NO_APP
	flw	fa5, 12(a0)
	add	a1, t6, t4
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfslide1down.vf	v8, v8, fa5
	#NO_APP
	flw	fa5, 16(a0)
	ld	a1, 208(sp)                     # 8-byte Folded Reload
	add	a1, a1, t4
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfslide1down.vf	v8, v8, fa5
	#NO_APP
	flw	fa5, 20(a0)
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	#APP
	vle32.v	v8, (s10)
	#NO_APP
	flw	fa5, 24(a0)
	add	a1, s10, t4
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfslide1down.vf	v8, v8, fa5
	#NO_APP
	flw	fa5, 28(a0)
	ld	a1, 200(sp)                     # 8-byte Folded Reload
	add	a1, a1, t4
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfslide1down.vf	v8, v8, fa5
	#NO_APP
	flw	fa5, 32(a0)
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	ld	a1, 360(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v8, (a1)
	#NO_APP
	flw	fa5, 36(a0)
	add	a1, a1, t4
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfslide1down.vf	v8, v8, fa5
	#NO_APP
	flw	fa5, 40(a0)
	ld	a1, 352(sp)                     # 8-byte Folded Reload
	add	a1, a1, t4
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfslide1down.vf	v8, v8, fa5
	#NO_APP
	flw	fa5, 44(a0)
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	ld	a1, 344(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v8, (a1)
	#NO_APP
	flw	fa5, 48(a0)
	add	a1, a1, t4
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfslide1down.vf	v8, v8, fa5
	#NO_APP
	flw	fa5, 52(a0)
	ld	a1, 336(sp)                     # 8-byte Folded Reload
	add	a1, a1, t4
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfslide1down.vf	v8, v8, fa5
	#NO_APP
	flw	fa5, 56(a0)
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	ld	a1, 328(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v8, (a1)
	#NO_APP
	flw	fa5, 60(a0)
	add	a1, a1, t4
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfslide1down.vf	v8, v8, fa5
	#NO_APP
	flw	fa5, 64(a0)
	ld	a1, 320(sp)                     # 8-byte Folded Reload
	add	a1, a1, t4
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfslide1down.vf	v8, v8, fa5
	#NO_APP
	flw	fa5, 68(a0)
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	#APP
	vle32.v	v8, (ra)
	#NO_APP
	flw	fa5, 72(a0)
	add	a1, ra, t4
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfslide1down.vf	v8, v8, fa5
	#NO_APP
	flw	fa5, 76(a0)
	ld	a1, 312(sp)                     # 8-byte Folded Reload
	add	a1, a1, t4
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfslide1down.vf	v8, v8, fa5
	#NO_APP
	flw	fa5, 80(a0)
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	#APP
	vle32.v	v8, (a6)
	#NO_APP
	flw	fa5, 84(a0)
	add	a1, a6, t4
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfslide1down.vf	v8, v8, fa5
	#NO_APP
	flw	fa5, 88(a0)
	ld	a1, 304(sp)                     # 8-byte Folded Reload
	add	a1, a1, t4
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfslide1down.vf	v8, v8, fa5
	#NO_APP
	flw	fa5, 92(a0)
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	#APP
	vle32.v	v8, (s9)
	#NO_APP
	flw	fa5, 96(a0)
	add	a1, s9, t4
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfslide1down.vf	v8, v8, fa5
	#NO_APP
	flw	fa5, 100(a0)
	ld	a1, 240(sp)                     # 8-byte Folded Reload
	add	t4, t4, a1
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	flw	fa5, 0(t4)
	#APP
	vfslide1down.vf	v8, v8, fa5
	#NO_APP
	flw	fa5, 104(a0)
	addi	a1, s7, 1025
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	#APP
	vse32.v	v0, (a1)
	#NO_APP
	li	a1, 64
	#APP
	vsetvli	a2, a1, e32, m8, ta, ma
	#NO_APP
	flw	fa5, 0(s3)
	#APP
	vfmv.v.f	v0, fa5
	#NO_APP
	ld	a1, 368(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v8, (a1)
	#NO_APP
	flw	fa5, 0(a0)
	slli	a2, a2, 2
	add	a1, a1, a2
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfslide1down.vf	v8, v8, fa5
	#NO_APP
	flw	fa5, 4(a0)
	ld	a1, 232(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfslide1down.vf	v8, v8, fa5
	#NO_APP
	flw	fa5, 8(a0)
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	#APP
	vle32.v	v8, (a7)
	#NO_APP
	flw	fa5, 12(a0)
	add	a1, a7, a2
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfslide1down.vf	v8, v8, fa5
	#NO_APP
	flw	fa5, 16(a0)
	ld	a1, 224(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfslide1down.vf	v8, v8, fa5
	#NO_APP
	flw	fa5, 20(a0)
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	#APP
	vle32.v	v8, (t0)
	#NO_APP
	flw	fa5, 24(a0)
	add	a1, t0, a2
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfslide1down.vf	v8, v8, fa5
	#NO_APP
	flw	fa5, 28(a0)
	ld	a1, 296(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfslide1down.vf	v8, v8, fa5
	#NO_APP
	flw	fa5, 32(a0)
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	#APP
	vle32.v	v8, (t1)
	#NO_APP
	flw	fa5, 36(a0)
	add	a1, t1, a2
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfslide1down.vf	v8, v8, fa5
	#NO_APP
	flw	fa5, 40(a0)
	ld	a1, 288(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfslide1down.vf	v8, v8, fa5
	#NO_APP
	flw	fa5, 44(a0)
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	#APP
	vle32.v	v8, (s5)
	#NO_APP
	flw	fa5, 48(a0)
	add	a1, s5, a2
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfslide1down.vf	v8, v8, fa5
	#NO_APP
	flw	fa5, 52(a0)
	ld	a1, 280(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfslide1down.vf	v8, v8, fa5
	#NO_APP
	flw	fa5, 56(a0)
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	#APP
	vle32.v	v8, (t5)
	#NO_APP
	flw	fa5, 60(a0)
	add	a1, t5, a2
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfslide1down.vf	v8, v8, fa5
	#NO_APP
	flw	fa5, 64(a0)
	ld	a1, 272(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfslide1down.vf	v8, v8, fa5
	#NO_APP
	flw	fa5, 68(a0)
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	#APP
	vle32.v	v8, (s6)
	#NO_APP
	flw	fa5, 72(a0)
	add	a1, s6, a2
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfslide1down.vf	v8, v8, fa5
	#NO_APP
	flw	fa5, 76(a0)
	ld	a1, 264(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfslide1down.vf	v8, v8, fa5
	#NO_APP
	flw	fa5, 80(a0)
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	#APP
	vle32.v	v8, (s8)
	#NO_APP
	flw	fa5, 84(a0)
	add	a1, s8, a2
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfslide1down.vf	v8, v8, fa5
	#NO_APP
	flw	fa5, 88(a0)
	ld	a1, 256(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfslide1down.vf	v8, v8, fa5
	#NO_APP
	flw	fa5, 92(a0)
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	#APP
	vle32.v	v8, (s2)
	#NO_APP
	flw	fa5, 96(a0)
	add	a1, s2, a2
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfslide1down.vf	v8, v8, fa5
	#NO_APP
	flw	fa5, 100(a0)
	ld	a1, 248(sp)                     # 8-byte Folded Reload
	add	a2, a2, a1
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	flw	fa5, 0(a2)
	#APP
	vfslide1down.vf	v8, v8, fa5
	#NO_APP
	flw	fa5, 104(a0)
	add	t3, t3, a4
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	#APP
	vse32.v	v0, (t3)
	#NO_APP
	addi	s1, s1, 1
	addi	s11, s11, 108
	addi	s4, s4, 1
	ld	a0, 184(sp)                     # 8-byte Folded Reload
	bne	s1, a0, .LBB0_3
# %bb.6:                                #   in Loop: Header=BB0_2 Depth=2
	ld	a5, 168(sp)                     # 8-byte Folded Reload
	addi	a5, a5, 1
	ld	a1, 136(sp)                     # 8-byte Folded Reload
	ld	a0, 384(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 384(sp)                     # 8-byte Folded Spill
	li	a0, 32
	bne	a5, a0, .LBB0_2
# %bb.7:                                #   in Loop: Header=BB0_1 Depth=1
	ld	a3, 0(sp)                       # 8-byte Folded Reload
	addiw	a3, a3, 1
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 160(sp)                     # 8-byte Folded Spill
	ld	a0, 184(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 184(sp)                     # 8-byte Folded Spill
	ld	a0, 152(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 864
	sd	a0, 152(sp)                     # 8-byte Folded Spill
	ld	a2, 8(sp)                       # 8-byte Folded Reload
	addi	a2, a2, 1
	li	a0, 4
	bne	a3, a0, .LBB0_1
# %bb.8:
	ld	ra, 488(sp)                     # 8-byte Folded Reload
	ld	s0, 480(sp)                     # 8-byte Folded Reload
	ld	s1, 472(sp)                     # 8-byte Folded Reload
	ld	s2, 464(sp)                     # 8-byte Folded Reload
	ld	s3, 456(sp)                     # 8-byte Folded Reload
	ld	s4, 448(sp)                     # 8-byte Folded Reload
	ld	s5, 440(sp)                     # 8-byte Folded Reload
	ld	s6, 432(sp)                     # 8-byte Folded Reload
	ld	s7, 424(sp)                     # 8-byte Folded Reload
	ld	s8, 416(sp)                     # 8-byte Folded Reload
	ld	s9, 408(sp)                     # 8-byte Folded Reload
	ld	s10, 400(sp)                    # 8-byte Folded Reload
	ld	s11, 392(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 496
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
	.addrsig_sym I
	.addrsig_sym O
