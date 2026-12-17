	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"source.c"
	.section	.rodata.cst4,"aM",@progbits,4
	.p2align	2, 0x0                          # -- Begin function kernel
.LCPI0_0:
	.word	0x3f666666                      # float 0.899999976
.LCPI0_1:
	.word	0x3dcccccd                      # float 0.100000001
.LCPI0_3:
	.word	0x3f800100                      # float 1.00003052
	.section	.rodata.cst8,"aM",@progbits,8
	.p2align	3, 0x0
.LCPI0_2:
	.quad	0x3ee4f8b588e368f1              # double 1.0000000000000001E-5
	.section	.text.kernel,"ax",@progbits
	.globl	kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
# %bb.0:
	addi	sp, sp, -416
	sd	ra, 408(sp)                     # 8-byte Folded Spill
	sd	s0, 400(sp)                     # 8-byte Folded Spill
	sd	s1, 392(sp)                     # 8-byte Folded Spill
	sd	s2, 384(sp)                     # 8-byte Folded Spill
	sd	s3, 376(sp)                     # 8-byte Folded Spill
	sd	s4, 368(sp)                     # 8-byte Folded Spill
	sd	s5, 360(sp)                     # 8-byte Folded Spill
	sd	s6, 352(sp)                     # 8-byte Folded Spill
	sd	s7, 344(sp)                     # 8-byte Folded Spill
	sd	s8, 336(sp)                     # 8-byte Folded Spill
	sd	s9, 328(sp)                     # 8-byte Folded Spill
	sd	s10, 320(sp)                    # 8-byte Folded Spill
	sd	s11, 312(sp)                    # 8-byte Folded Spill
	fsd	fs0, 304(sp)                    # 8-byte Folded Spill
	fsd	fs1, 296(sp)                    # 8-byte Folded Spill
	fsd	fs2, 288(sp)                    # 8-byte Folded Spill
	fsd	fs3, 280(sp)                    # 8-byte Folded Spill
	fsd	fs4, 272(sp)                    # 8-byte Folded Spill
	fsd	fs5, 264(sp)                    # 8-byte Folded Spill
	sd	zero, 248(sp)                   # 8-byte Folded Spill
	sd	zero, 208(sp)                   # 8-byte Folded Spill
	sd	zero, 256(sp)                   # 8-byte Folded Spill
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(I)
	lui	t6, 1
	lui	s3, 2
	lui	s5, 3
.Lpcrel_hi1:
	auipc	a4, %pcrel_hi(Xnorm)
.Lpcrel_hi2:
	auipc	a2, %pcrel_hi(Y)
	fmv.w.x	fs0, zero
.Lpcrel_hi3:
	auipc	a3, %pcrel_hi(.L_MergedGlobals)
	lui	ra, 32
	li	s8, 3
	li	t0, 17
	li	a6, 9
	li	a7, 19
	li	t3, 5
	li	t4, 21
	li	t5, 11
	li	t2, 23
	li	s2, 25
	li	s6, 13
	li	t1, 27
	li	s7, 7
	li	s4, 29
	li	a1, 15
	li	s0, 31
	lui	a5, 229376
	fmv.w.x	fs1, a5
	lui	a5, 260096
	addi	s1, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	a4, a4, %pcrel_lo(.Lpcrel_hi1)
	sd	a4, 232(sp)                     # 8-byte Folded Spill
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi2)
	sd	a2, 224(sp)                     # 8-byte Folded Spill
	addi	a2, a3, %pcrel_lo(.Lpcrel_hi3)
	slli	s8, s8, 11
	sd	s8, 128(sp)                     # 8-byte Folded Spill
	fmv.w.x	fs2, a5
	addi	a0, s1, 2047
	addi	a4, a0, 1
	addiw	s8, t6, 64
	addiw	s9, s3, 64
	addiw	s10, s5, 64
	slli	a0, t0, 8
	sd	a0, 120(sp)                     # 8-byte Folded Spill
	slli	a0, a6, 9
	sd	a0, 112(sp)                     # 8-byte Folded Spill
	slli	a0, a7, 8
	sd	a0, 104(sp)                     # 8-byte Folded Spill
	slli	a0, t3, 10
	sd	a0, 96(sp)                      # 8-byte Folded Spill
	slli	a0, t4, 8
	sd	a0, 88(sp)                      # 8-byte Folded Spill
	slli	t4, t5, 9
	slli	t3, t2, 8
	slli	t5, s2, 8
	slli	a0, s6, 9
	sd	a0, 56(sp)                      # 8-byte Folded Spill
	slli	s6, t1, 8
	slli	s7, s7, 10
	slli	s4, s4, 8
	slli	s2, a1, 9
	slli	s0, s0, 8
	sd	s0, 16(sp)                      # 8-byte Folded Spill
	add	a0, s1, s8
	sd	a0, 200(sp)                     # 8-byte Folded Spill
	add	a0, s1, s9
	sd	a0, 192(sp)                     # 8-byte Folded Spill
	add	a0, s1, s10
	sd	a0, 184(sp)                     # 8-byte Folded Spill
	sd	a2, 216(sp)                     # 8-byte Folded Spill
	addi	a0, a2, 128
	sd	a0, 8(sp)                       # 8-byte Folded Spill
	sd	t4, 80(sp)                      # 8-byte Folded Spill
	sd	t3, 72(sp)                      # 8-byte Folded Spill
	sd	t5, 64(sp)                      # 8-byte Folded Spill
	sd	s6, 48(sp)                      # 8-byte Folded Spill
	sd	s7, 40(sp)                      # 8-byte Folded Spill
	sd	s4, 32(sp)                      # 8-byte Folded Spill
	sd	s2, 24(sp)                      # 8-byte Folded Spill
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #     Child Loop BB0_4 Depth 2
                                        #     Child Loop BB0_6 Depth 2
                                        #     Child Loop BB0_8 Depth 2
                                        #     Child Loop BB0_10 Depth 2
                                        #       Child Loop BB0_11 Depth 3
                                        #     Child Loop BB0_14 Depth 2
                                        #       Child Loop BB0_15 Depth 3
                                        #     Child Loop BB0_18 Depth 2
                                        #       Child Loop BB0_19 Depth 3
                                        #     Child Loop BB0_22 Depth 2
                                        #       Child Loop BB0_23 Depth 3
                                        #     Child Loop BB0_30 Depth 2
                                        #       Child Loop BB0_31 Depth 3
                                        #     Child Loop BB0_34 Depth 2
                                        #       Child Loop BB0_35 Depth 3
                                        #     Child Loop BB0_38 Depth 2
                                        #       Child Loop BB0_39 Depth 3
                                        #     Child Loop BB0_42 Depth 2
                                        #       Child Loop BB0_43 Depth 3
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	ld	a1, 208(sp)                     # 8-byte Folded Reload
	slli	t1, a1, 4
	ld	a0, 256(sp)                     # 8-byte Folded Reload
	slli	a5, a0, 2
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	ld	a0, 216(sp)                     # 8-byte Folded Reload
	add	a2, a0, t1
	ld	a0, 8(sp)                       # 8-byte Folded Reload
	add	t1, t1, a0
	sd	a2, 168(sp)                     # 8-byte Folded Spill
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	sd	t1, 152(sp)                     # 8-byte Folded Spill
	#APP
	vse32.v	v1, (t1)
	#NO_APP
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	add	a0, a0, a5
	flw	fa5, 0(a0)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	slli	a1, a1, 2
	sd	a1, 144(sp)                     # 8-byte Folded Spill
	li	a3, 32
	sd	a4, 176(sp)                     # 8-byte Folded Spill
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	addi	a2, a4, -2048
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, -1984
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, -1920
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, -1856
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, -1792
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, -1728
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, -1664
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, -1600
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, -1536
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, -1472
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, -1408
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, -1344
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, -1280
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, -1216
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, -1152
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, -1088
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, -1024
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, -960
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, -896
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, -832
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, -768
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, -704
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, -640
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, -576
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, -512
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, -448
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, -384
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, -320
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, -256
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, -192
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, -128
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, -64
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, 64
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, 128
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, 192
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, 256
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, 320
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, 384
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, 448
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, 512
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, 576
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, 640
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, 704
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, 768
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, 832
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, 896
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, 960
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, 1024
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, 1088
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, 1152
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, 1216
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, 1280
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, 1344
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, 1408
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, 1472
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, 1536
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, 1600
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, 1664
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, 1728
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, 1792
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, 1856
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, 1920
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	addi	a2, a4, 1984
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	addi	a3, a3, -1
	add	a4, a4, ra
	bnez	a3, .LBB0_2
# %bb.3:                                #   in Loop: Header=BB0_1 Depth=1
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 0(a0)
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	ld	s4, 216(sp)                     # 8-byte Folded Reload
	sd	a5, 160(sp)                     # 8-byte Folded Spill
	add	s4, s4, a5
	flw	fa5, 132(s4)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	ld	a0, 256(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 1
	sd	a0, 136(sp)                     # 8-byte Folded Spill
	li	a0, 32
	sd	s1, 240(sp)                     # 8-byte Folded Spill
	mv	a3, s1
	ld	t1, 128(sp)                     # 8-byte Folded Reload
	ld	s0, 120(sp)                     # 8-byte Folded Reload
	ld	a1, 112(sp)                     # 8-byte Folded Reload
	ld	s1, 104(sp)                     # 8-byte Folded Reload
	ld	a5, 96(sp)                      # 8-byte Folded Reload
	ld	t4, 88(sp)                      # 8-byte Folded Reload
	ld	t3, 80(sp)                      # 8-byte Folded Reload
	ld	t5, 72(sp)                      # 8-byte Folded Reload
	ld	a7, 64(sp)                      # 8-byte Folded Reload
	ld	s6, 56(sp)                      # 8-byte Folded Reload
	ld	s7, 48(sp)                      # 8-byte Folded Reload
	ld	s2, 40(sp)                      # 8-byte Folded Reload
	ld	s11, 32(sp)                     # 8-byte Folded Reload
	ld	a6, 24(sp)                      # 8-byte Folded Reload
	ld	t0, 16(sp)                      # 8-byte Folded Reload
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	add	a2, a3, t1
	add	a4, a3, t6
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	add	a4, a3, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, t6, 128
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, t6, 192
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	add	a4, a3, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, t6, 320
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, t6, 384
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, t6, 448
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	add	a4, a3, a1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, t6, 576
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, t6, 640
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, t6, 704
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	add	a4, a3, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, t6, 832
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, t6, 896
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, t6, 960
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	add	a4, a3, a5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, t6, 1088
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, t6, 1152
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, t6, 1216
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	add	a4, a3, t4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, t6, 1344
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, t6, 1408
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, t6, 1472
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	add	a4, a3, t3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, t6, 1600
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, t6, 1664
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, t6, 1728
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	add	a4, a3, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, t6, 1856
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, t6, 1920
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, t6, 1984
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, s3, -1984
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s3, -1920
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, s3, -1856
	add	a2, a2, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	add	a2, a3, a7
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, s3, -1728
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s3, -1664
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, s3, -1600
	add	a2, a2, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	add	a2, a3, s6
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, s3, -1472
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s3, -1408
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, s3, -1344
	add	a2, a2, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	add	a2, a3, s7
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, s3, -1216
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s3, -1152
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, s3, -1088
	add	a2, a2, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	add	a2, a3, s2
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, s3, -960
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s3, -896
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, s3, -832
	add	a2, a2, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	add	a2, a3, s11
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, s3, -704
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s3, -640
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, s3, -576
	add	a2, a2, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	add	a2, a3, a6
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, s3, -448
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s3, -384
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, s3, -320
	add	a2, a2, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	add	a2, a3, t0
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, s3, -192
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s3, -128
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, s3, -64
	add	a2, a2, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	add	a4, a4, a3
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	addi	a0, a0, -1
	add	a3, a3, ra
	bnez	a0, .LBB0_4
# %bb.5:                                #   in Loop: Header=BB0_1 Depth=1
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 132(s4)
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	flw	fa5, 136(s4)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	ld	t1, 256(sp)                     # 8-byte Folded Reload
	addi	t1, t1, 2
	li	a3, 32
	ld	a6, 240(sp)                     # 8-byte Folded Reload
	mv	a4, a6
	li	a7, 9
	li	t0, 19
	li	s1, 17
	li	s0, 5
	li	a1, 21
	li	a5, 11
.LBB0_6:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	slli	a0, s0, 11
	add	a2, a4, s3
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	add	a2, a4, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s3, 128
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s3, 192
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s3, 256
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s3, 320
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s3, 384
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s3, 448
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	slli	a2, s1, 9
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s3, 576
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s3, 640
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s3, 704
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s3, 768
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s3, 832
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s3, 896
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s3, 960
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	slli	a2, a7, 10
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s3, 1088
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s3, 1152
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s3, 1216
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s3, 1280
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s3, 1344
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s3, 1408
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s3, 1472
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	slli	a2, t0, 9
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s3, 1600
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s3, 1664
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s3, 1728
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s3, 1792
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s3, 1856
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s3, 1920
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s3, 1984
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s5, -1984
	add	a0, a0, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, s5, -1920
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s5, -1856
	add	a0, a0, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, s5, -1792
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s5, -1728
	add	a0, a0, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, s5, -1664
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s5, -1600
	add	a0, a0, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	slli	a0, a1, 9
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s5, -1472
	add	a0, a0, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, s5, -1408
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s5, -1344
	add	a0, a0, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, s5, -1280
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s5, -1216
	add	a0, a0, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, s5, -1152
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s5, -1088
	add	a0, a0, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	slli	a0, a5, 10
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s5, -960
	add	a0, a0, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, s5, -896
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s5, -832
	add	a0, a0, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, s5, -768
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s5, -704
	add	a0, a0, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, s5, -640
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s5, -576
	add	a0, a0, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	slli	a0, t2, 9
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s5, -448
	add	a0, a0, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, s5, -384
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s5, -320
	add	a0, a0, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, s5, -256
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s5, -192
	add	a0, a0, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, s5, -128
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s5, -64
	add	a0, a0, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	add	a2, a2, a4
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	addi	a3, a3, -1
	add	a4, a4, ra
	bnez	a3, .LBB0_6
# %bb.7:                                #   in Loop: Header=BB0_1 Depth=1
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 136(s4)
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	flw	fa5, 140(s4)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	ld	s11, 256(sp)                    # 8-byte Folded Reload
	addi	s11, s11, 3
	li	a4, 32
	mv	s1, a6
	li	s2, 25
	li	s6, 13
	li	s7, 27
	li	a3, 7
	li	a1, 29
	li	s0, 15
	li	a5, 31
	lui	a6, 4
	ld	t0, 160(sp)                     # 8-byte Folded Reload
.LBB0_8:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	slli	a2, a3, 11
	add	a0, s1, s5
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s1, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, s5, 128
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, s5, 192
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, s5, 256
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, s5, 320
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, s5, 384
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, s5, 448
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	slli	a0, s2, 9
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, s5, 576
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, s5, 640
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, s5, 704
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, s5, 768
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, s5, 832
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, s5, 896
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, s5, 960
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	slli	a0, s6, 10
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, s5, 1088
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, s5, 1152
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, s5, 1216
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, s5, 1280
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, s5, 1344
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, s5, 1408
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, s5, 1472
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	slli	a0, s7, 9
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, s5, 1600
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, s5, 1664
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, s5, 1728
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, s5, 1792
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, s5, 1856
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, s5, 1920
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, s5, 1984
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, a6, -1984
	add	a2, a2, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, a6, -1920
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, a6, -1856
	add	a2, a2, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, a6, -1792
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, a6, -1728
	add	a2, a2, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, a6, -1664
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, a6, -1600
	add	a2, a2, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	slli	a2, a1, 9
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, a6, -1472
	add	a2, a2, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, a6, -1408
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, a6, -1344
	add	a2, a2, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, a6, -1280
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, a6, -1216
	add	a2, a2, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, a6, -1152
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, a6, -1088
	add	a2, a2, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	slli	a2, s0, 10
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, a6, -960
	add	a2, a2, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, a6, -896
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, a6, -832
	add	a2, a2, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, a6, -768
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, a6, -704
	add	a2, a2, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, a6, -640
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, a6, -576
	add	a2, a2, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	slli	a2, a5, 9
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, a6, -448
	add	a2, a2, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, a6, -384
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, a6, -320
	add	a2, a2, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, a6, -256
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, a6, -192
	add	a2, a2, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, a6, -128
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, a6, -64
	add	a2, a2, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	add	a0, a0, s1
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	addi	a4, a4, -1
	add	s1, s1, ra
	bnez	a4, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_1 Depth=1
	li	a0, 0
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	ld	a6, 144(sp)                     # 8-byte Folded Reload
	slli	a6, a6, 2
	ld	a1, 216(sp)                     # 8-byte Folded Reload
	addi	s6, a1, 256
.Lpcrel_hi4:
	auipc	a2, %pcrel_hi(.LCPI0_0)
.Lpcrel_hi5:
	auipc	a4, %pcrel_hi(.LCPI0_1)
	flw	fs4, %pcrel_lo(.Lpcrel_hi4)(a2)
	add	a2, s6, a6
	flw	fs3, %pcrel_lo(.Lpcrel_hi5)(a4)
	add	a4, a1, a6
	fsw	fa5, 140(s4)
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	ld	a3, 152(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	#APP
	vfmv.v.f	v2, fs1
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a2)
	#NO_APP
	#APP
	vfmv.v.f	v1, fs4
	#NO_APP
	sd	a4, 152(sp)                     # 8-byte Folded Spill
	addi	a4, a4, 384
	#APP
	vle32.v	v2, (a4)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmv.v.f	v1, fs3
	#NO_APP
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	#APP
	vfmul.vv	v4, v1, v2
	#NO_APP
	#APP
	vfadd.vv	v1, v3, v4
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	flw	fa5, 0(s4)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	add	s6, s6, t0
	ld	s1, 240(sp)                     # 8-byte Folded Reload
	li	a3, 32
.LBB0_10:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_11 Depth 3
	li	a4, 32
	mv	a2, s1
.LBB0_11:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	flw	fa5, 0(s6)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmul.vv	v1, v3, v3
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	addi	s0, a2, 64
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	flw	fa5, 0(s6)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmul.vv	v1, v3, v3
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	addi	a4, a4, -1
	addi	a2, a2, 128
	bnez	a4, .LBB0_11
# %bb.12:                               #   in Loop: Header=BB0_10 Depth=2
	addi	a0, a0, 1
	add	s1, s1, ra
	bne	a0, a3, .LBB0_10
# %bb.13:                               #   in Loop: Header=BB0_1 Depth=1
	li	a0, 0
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	ld	a7, 136(sp)                     # 8-byte Folded Reload
	slli	a7, a7, 2
	fsw	fa5, 0(s4)
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	add	s7, a1, a7
	li	a7, 32
	flw	fa5, 0(s7)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	ld	s1, 200(sp)                     # 8-byte Folded Reload
.LBB0_14:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_15 Depth 3
	li	a4, 32
	mv	a2, s1
.LBB0_15:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_14 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	addi	s0, a2, -64
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	flw	fa5, 256(s7)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmul.vv	v1, v3, v3
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	flw	fa5, 256(s7)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmul.vv	v1, v3, v3
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	addi	a4, a4, -1
	addi	a2, a2, 128
	bnez	a4, .LBB0_15
# %bb.16:                               #   in Loop: Header=BB0_14 Depth=2
	addi	a0, a0, 1
	add	s1, s1, ra
	bne	a0, a7, .LBB0_14
# %bb.17:                               #   in Loop: Header=BB0_1 Depth=1
	li	a0, 0
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	slli	a5, t1, 2
	fsw	fa5, 0(s7)
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	add	s2, a1, a5
	flw	fa5, 0(s2)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	ld	a2, 192(sp)                     # 8-byte Folded Reload
.LBB0_18:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_19 Depth 3
	li	a4, 32
	mv	a5, a2
.LBB0_19:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_18 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	addi	s1, a5, -64
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	flw	fa5, 256(s2)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmul.vv	v1, v3, v3
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	flw	fa5, 256(s2)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmul.vv	v1, v3, v3
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	addi	a4, a4, -1
	addi	a5, a5, 128
	bnez	a4, .LBB0_19
# %bb.20:                               #   in Loop: Header=BB0_18 Depth=2
	addi	a0, a0, 1
	add	a2, a2, ra
	bne	a0, a7, .LBB0_18
# %bb.21:                               #   in Loop: Header=BB0_1 Depth=1
	li	a0, 0
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	slli	a3, s11, 2
	fsw	fa5, 0(s2)
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	add	s11, a1, a3
	flw	fa5, 0(s11)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	ld	a2, 184(sp)                     # 8-byte Folded Reload
.LBB0_22:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_23 Depth 3
	li	a3, 32
	mv	a4, a2
.LBB0_23:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_22 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	addi	a5, a4, -64
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	flw	fa5, 256(s11)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmul.vv	v1, v3, v3
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	flw	fa5, 256(s11)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmul.vv	v1, v3, v3
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	addi	a3, a3, -1
	addi	a4, a4, 128
	bnez	a3, .LBB0_23
# %bb.24:                               #   in Loop: Header=BB0_22 Depth=2
	addi	a0, a0, 1
	add	a2, a2, ra
	bne	a0, a7, .LBB0_22
# %bb.25:                               #   in Loop: Header=BB0_1 Depth=1
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	addi	a0, a1, 512
	add	a6, a6, a0
	add	a0, a0, t0
	fsw	fa5, 0(s11)
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	ld	a1, 168(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfmv.v.f	v2, fs1
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	sd	a6, 168(sp)                     # 8-byte Folded Spill
	#APP
	vse32.v	v3, (a6)
	#NO_APP
	flw	fa5, 0(a0)
.Lpcrel_hi6:
	auipc	a0, %pcrel_hi(.LCPI0_2)
	fld	fs5, %pcrel_lo(.Lpcrel_hi6)(a0)
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs5
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a0, fa0, fa0
	beqz	a0, .LBB0_46
.LBB0_26:                               #   in Loop: Header=BB0_1 Depth=1
	flw	fa5, 512(s7)
	fdiv.s	fa4, fs2, fa0
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs5
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a0, fa0, fa0
	fsw	fa4, 640(s4)
	ld	a2, 240(sp)                     # 8-byte Folded Reload
	beqz	a0, .LBB0_47
.LBB0_27:                               #   in Loop: Header=BB0_1 Depth=1
	flw	fa5, 512(s2)
	fdiv.s	fa4, fs2, fa0
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs5
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a0, fa0, fa0
	fsw	fa4, 640(s7)
	beqz	a0, .LBB0_48
.LBB0_28:                               #   in Loop: Header=BB0_1 Depth=1
	flw	fa5, 512(s11)
	fdiv.s	fa4, fs2, fa0
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs5
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a0, fa0, fa0
	fsw	fa4, 640(s2)
	beqz	a0, .LBB0_49
.LBB0_29:                               #   in Loop: Header=BB0_1 Depth=1
	li	a6, 0
	fdiv.s	fa5, fs2, fa0
	fsw	fa5, 640(s11)
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	ld	a1, 224(sp)                     # 8-byte Folded Reload
	ld	s1, 232(sp)                     # 8-byte Folded Reload
	mv	s0, a2
.LBB0_30:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_31 Depth 3
	li	a4, 32
	mv	a5, a1
	mv	a2, s1
	mv	a3, s0
.LBB0_31:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_30 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	flw	fa5, 0(s6)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 640(s4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 768(s4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 896(s4)
	addi	a0, a3, 64
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	#APP
	vse32.v	v4, (a5)
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	flw	fa5, 0(s6)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 640(s4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 768(s4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 896(s4)
	addi	a0, a2, 64
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (a0)
	#NO_APP
	addi	a0, a5, 64
	#APP
	vse32.v	v4, (a0)
	#NO_APP
	addi	a3, a3, 128
	addi	a2, a2, 128
	addi	a4, a4, -1
	addi	a5, a5, 128
	bnez	a4, .LBB0_31
# %bb.32:                               #   in Loop: Header=BB0_30 Depth=2
	addi	a6, a6, 1
	add	s0, s0, ra
	add	s1, s1, ra
	add	a1, a1, ra
	bne	a6, a7, .LBB0_30
# %bb.33:                               #   in Loop: Header=BB0_1 Depth=1
	li	s0, 32
	li	a6, 0
	ld	a7, 248(sp)                     # 8-byte Folded Reload
.LBB0_34:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_35 Depth 3
	li	a5, 32
	mv	a4, a7
.LBB0_35:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_34 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
.Lpcrel_hi7:
	auipc	a0, %pcrel_hi(I)
	addi	t0, a0, %pcrel_lo(.Lpcrel_hi7)
	add	a0, t0, a4
	add	a1, a0, t6
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	flw	fa5, 256(s7)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 640(s7)
.Lpcrel_hi8:
	auipc	a1, %pcrel_hi(Xnorm)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 768(s7)
.Lpcrel_hi9:
	auipc	a2, %pcrel_hi(Y)
	addi	t1, a1, %pcrel_lo(.Lpcrel_hi8)
	addi	t2, a2, %pcrel_lo(.Lpcrel_hi9)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 896(s7)
	add	a3, t1, a4
	add	a2, t2, a4
	add	a1, a3, t6
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	add	a1, a2, t6
	add	a0, a0, s8
	#APP
	vse32.v	v4, (a1)
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	flw	fa5, 256(s7)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 640(s7)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 768(s7)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 896(s7)
	add	a3, a3, s8
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (a3)
	#NO_APP
	add	a2, a2, s8
	#APP
	vse32.v	v4, (a2)
	#NO_APP
	addi	a5, a5, -1
	addi	a4, a4, 128
	bnez	a5, .LBB0_35
# %bb.36:                               #   in Loop: Header=BB0_34 Depth=2
	addi	a6, a6, 1
	add	a7, a7, ra
	bne	a6, s0, .LBB0_34
# %bb.37:                               #   in Loop: Header=BB0_1 Depth=1
	li	a6, 0
	ld	a1, 248(sp)                     # 8-byte Folded Reload
	li	a7, 32
.LBB0_38:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_39 Depth 3
	li	a5, 32
	mv	a4, a1
.LBB0_39:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_38 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	a2, t0, a4
	add	a3, a2, s3
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	flw	fa5, 256(s2)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 640(s2)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 768(s2)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 896(s2)
	add	a0, t1, a4
	add	s1, t2, a4
	add	a3, a0, s3
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (a3)
	#NO_APP
	add	a3, s1, s3
	add	a2, a2, s9
	#APP
	vse32.v	v4, (a3)
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	flw	fa5, 256(s2)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 640(s2)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 768(s2)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 896(s2)
	add	a0, a0, s9
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (a0)
	#NO_APP
	add	s1, s1, s9
	#APP
	vse32.v	v4, (s1)
	#NO_APP
	addi	a5, a5, -1
	addi	a4, a4, 128
	bnez	a5, .LBB0_39
# %bb.40:                               #   in Loop: Header=BB0_38 Depth=2
	addi	a6, a6, 1
	add	a1, a1, ra
	bne	a6, a7, .LBB0_38
# %bb.41:                               #   in Loop: Header=BB0_1 Depth=1
	li	a0, 0
	ld	a1, 248(sp)                     # 8-byte Folded Reload
	lui	a6, 4
.LBB0_42:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_43 Depth 3
	li	a5, 32
	mv	a4, a1
.LBB0_43:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_42 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	a2, t0, a4
	add	a3, a2, s5
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	flw	fa5, 256(s11)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 640(s11)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 768(s11)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 896(s11)
	add	s1, t1, a4
	add	s0, t2, a4
	add	a3, s1, s5
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (a3)
	#NO_APP
	add	a3, s0, s5
	add	a2, a2, s10
	#APP
	vse32.v	v4, (a3)
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	flw	fa5, 256(s11)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 640(s11)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 768(s11)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 896(s11)
	add	s1, s1, s10
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (s1)
	#NO_APP
	add	s0, s0, s10
	#APP
	vse32.v	v4, (s0)
	#NO_APP
	addi	a5, a5, -1
	addi	a4, a4, 128
	bnez	a5, .LBB0_43
# %bb.44:                               #   in Loop: Header=BB0_42 Depth=2
	addi	a0, a0, 1
	add	a1, a1, ra
	bne	a0, a7, .LBB0_42
# %bb.45:                               #   in Loop: Header=BB0_1 Depth=1
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
.Lpcrel_hi10:
	auipc	a0, %pcrel_hi(.LCPI0_3)
	#APP
	vfmv.v.f	v1, fs4
	#NO_APP
	flw	fa5, %pcrel_lo(.Lpcrel_hi10)(a0)
	ld	a0, 152(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 1024
	ld	a1, 208(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 1
	ld	a2, 256(sp)                     # 8-byte Folded Reload
	addi	a2, a2, 4
	sd	a2, 256(sp)                     # 8-byte Folded Spill
	ld	a4, 176(sp)                     # 8-byte Folded Reload
	add	a4, a4, a6
	ld	s1, 240(sp)                     # 8-byte Folded Reload
	add	s1, s1, a6
	ld	a2, 200(sp)                     # 8-byte Folded Reload
	add	a2, a2, a6
	sd	a2, 200(sp)                     # 8-byte Folded Spill
	ld	a2, 192(sp)                     # 8-byte Folded Reload
	add	a2, a2, a6
	sd	a2, 192(sp)                     # 8-byte Folded Spill
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmv.v.f	v1, fs3
	#NO_APP
	ld	a2, 168(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	#APP
	vfmv.v.f	v4, fa5
	#NO_APP
	#APP
	vfmul.vv	v5, v2, v4
	#NO_APP
	#APP
	vfmul.vv	v2, v1, v5
	#NO_APP
	#APP
	vfadd.vv	v1, v3, v2
	#NO_APP
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	ld	a0, 184(sp)                     # 8-byte Folded Reload
	add	a0, a0, a6
	sd	a0, 184(sp)                     # 8-byte Folded Spill
	ld	a0, 232(sp)                     # 8-byte Folded Reload
	add	a0, a0, a6
	sd	a0, 232(sp)                     # 8-byte Folded Spill
	ld	a0, 224(sp)                     # 8-byte Folded Reload
	add	a0, a0, a6
	sd	a0, 224(sp)                     # 8-byte Folded Spill
	ld	a0, 248(sp)                     # 8-byte Folded Reload
	add	a0, a0, a6
	sd	a0, 248(sp)                     # 8-byte Folded Spill
	li	t2, 23
	sd	a1, 208(sp)                     # 8-byte Folded Spill
	li	a0, 8
	beq	a1, a0, .LBB0_50
	j	.LBB0_1
.LBB0_46:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	call	sqrtf
	li	a7, 32
	lui	ra, 32
	lui	t6, 1
	j	.LBB0_26
.LBB0_47:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	call	sqrtf
	li	a7, 32
	ld	a2, 240(sp)                     # 8-byte Folded Reload
	lui	ra, 32
	lui	t6, 1
	j	.LBB0_27
.LBB0_48:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	call	sqrtf
	li	a7, 32
	ld	a2, 240(sp)                     # 8-byte Folded Reload
	lui	ra, 32
	lui	t6, 1
	j	.LBB0_28
.LBB0_49:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	call	sqrtf
	li	a7, 32
	ld	a2, 240(sp)                     # 8-byte Folded Reload
	lui	ra, 32
	lui	t6, 1
	j	.LBB0_29
.LBB0_50:
	ld	ra, 408(sp)                     # 8-byte Folded Reload
	ld	s0, 400(sp)                     # 8-byte Folded Reload
	ld	s1, 392(sp)                     # 8-byte Folded Reload
	ld	s2, 384(sp)                     # 8-byte Folded Reload
	ld	s3, 376(sp)                     # 8-byte Folded Reload
	ld	s4, 368(sp)                     # 8-byte Folded Reload
	ld	s5, 360(sp)                     # 8-byte Folded Reload
	ld	s6, 352(sp)                     # 8-byte Folded Reload
	ld	s7, 344(sp)                     # 8-byte Folded Reload
	ld	s8, 336(sp)                     # 8-byte Folded Reload
	ld	s9, 328(sp)                     # 8-byte Folded Reload
	ld	s10, 320(sp)                    # 8-byte Folded Reload
	ld	s11, 312(sp)                    # 8-byte Folded Reload
	fld	fs0, 304(sp)                    # 8-byte Folded Reload
	fld	fs1, 296(sp)                    # 8-byte Folded Reload
	fld	fs2, 288(sp)                    # 8-byte Folded Reload
	fld	fs3, 280(sp)                    # 8-byte Folded Reload
	fld	fs4, 272(sp)                    # 8-byte Folded Reload
	fld	fs5, 264(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 416
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.type	I,@object                       # @I
	.section	.bss.I,"aw",@nobits
	.globl	I
	.p2align	2, 0x0
I:
	.zero	4194304
	.size	I, 4194304

	.type	Xnorm,@object                   # @Xnorm
	.section	.bss.Xnorm,"aw",@nobits
	.globl	Xnorm
	.p2align	2, 0x0
Xnorm:
	.zero	4194304
	.size	Xnorm, 4194304

	.type	Y,@object                       # @Y
	.section	.bss.Y,"aw",@nobits
	.globl	Y
	.p2align	2, 0x0
Y:
	.zero	4194304
	.size	Y, 4194304

	.type	DY,@object                      # @DY
	.section	.bss.DY,"aw",@nobits
	.globl	DY
	.p2align	2, 0x0
DY:
	.zero	4194304
	.size	DY, 4194304

	.type	DX,@object                      # @DX
	.section	.bss.DX,"aw",@nobits
	.globl	DX
	.p2align	2, 0x0
DX:
	.zero	4194304
	.size	DX, 4194304

	.type	DXnorm,@object                  # @DXnorm
	.section	.bss.DXnorm,"aw",@nobits
	.globl	DXnorm
	.p2align	2, 0x0
DXnorm:
	.zero	4194304
	.size	DXnorm, 4194304

	.type	DG,@object                      # @DG
	.section	.bss.DG,"aw",@nobits
	.globl	DG
	.p2align	2, 0x0
DG:
	.zero	128
	.size	DG, 128

	.type	DB,@object                      # @DB
	.section	.bss.DB,"aw",@nobits
	.globl	DB
	.p2align	2, 0x0
DB:
	.zero	128
	.size	DB, 128

	.type	S1,@object                      # @S1
	.section	.bss.S1,"aw",@nobits
	.globl	S1
	.p2align	2, 0x0
S1:
	.zero	128
	.size	S1, 128

	.type	S2,@object                      # @S2
	.section	.bss.S2,"aw",@nobits
	.globl	S2
	.p2align	2, 0x0
S2:
	.zero	128
	.size	S2, 128

	.type	.L_MergedGlobals,@object        # @_MergedGlobals
	.section	.bss..L_MergedGlobals,"aw",@nobits
	.p2align	2, 0x0
.L_MergedGlobals:
	.zero	1152
	.size	.L_MergedGlobals, 1152

	.globl	bn_sqsum
.set bn_sqsum, .L_MergedGlobals
	.size	bn_sqsum, 128
	.globl	bn_sum
.set bn_sum, .L_MergedGlobals+128
	.size	bn_sum, 128
	.globl	bn_mean
.set bn_mean, .L_MergedGlobals+256
	.size	bn_mean, 128
	.globl	running_mean
.set running_mean, .L_MergedGlobals+384
	.size	running_mean, 128
	.globl	bn_var
.set bn_var, .L_MergedGlobals+512
	.size	bn_var, 128
	.globl	invstd
.set invstd, .L_MergedGlobals+640
	.size	invstd, 128
	.globl	bn_gamma
.set bn_gamma, .L_MergedGlobals+768
	.size	bn_gamma, 128
	.globl	bn_beta
.set bn_beta, .L_MergedGlobals+896
	.size	bn_beta, 128
	.globl	running_var
.set running_var, .L_MergedGlobals+1024
	.size	running_var, 128
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
	.addrsig_sym I
	.addrsig_sym Xnorm
	.addrsig_sym Y
	.addrsig_sym .L_MergedGlobals
