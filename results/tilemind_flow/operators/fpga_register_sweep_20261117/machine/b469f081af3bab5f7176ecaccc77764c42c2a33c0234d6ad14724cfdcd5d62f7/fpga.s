	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_c2p0_zicsr2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zve32f1p0_zve32x1p0_zve64f1p0_zve64x1p0_zvl32b1p0_zvl64b1p0"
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
	.quad	4532020583610935537             # 0x3ee4f8b588e368f1
	.section	.text.kernel,"ax",@progbits
	.globl	kernel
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
	li	t3, 0
	li	a6, 0
	li	s1, 0
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(I)
	lui	t4, 1
	lui	s8, 2
	lui	s6, 3
.Lpcrel_hi1:
	auipc	a1, %pcrel_hi(Xnorm)
.Lpcrel_hi2:
	auipc	a2, %pcrel_hi(Y)
	fmv.w.x	fa5, zero
	fsw	fa5, 132(sp)                    # 4-byte Folded Spill
.Lpcrel_hi3:
	auipc	a3, %pcrel_hi(.L_MergedGlobals)
	lui	t5, 32
	li	s2, 3
	li	t6, 17
	li	s9, 9
	li	s5, 19
	li	s10, 5
	li	ra, 21
	li	s0, 11
	li	s7, 23
	li	t2, 25
	li	t1, 27
	li	s4, 7
	li	t0, 29
	li	a7, 15
	li	a4, 31
	lui	a5, 229376
	fmv.w.x	fa4, a5
	lui	a5, 260096
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	a1, a1, %pcrel_lo(.Lpcrel_hi1)
	sd	a1, 256(sp)                     # 8-byte Folded Spill
	addi	a1, a2, %pcrel_lo(.Lpcrel_hi2)
	sd	a1, 248(sp)                     # 8-byte Folded Spill
	addi	a3, a3, %pcrel_lo(.Lpcrel_hi3)
	slli	s2, s2, 11
	sd	s2, 120(sp)                     # 8-byte Folded Spill
	fmv.w.x	fa3, a5
	mv	a5, a0
	addi	a0, a0, 2047
	addi	a2, a0, 1
	addiw	s11, t4, 64
	addiw	s2, s8, 64
	addiw	s3, s6, 64
	slli	a1, t6, 8
	sd	a1, 112(sp)                     # 8-byte Folded Spill
	slli	a1, s9, 9
	sd	a1, 104(sp)                     # 8-byte Folded Spill
	slli	a1, s5, 8
	sd	a1, 96(sp)                      # 8-byte Folded Spill
	slli	t6, s10, 10
	slli	a0, ra, 8
	sd	a0, 80(sp)                      # 8-byte Folded Spill
	slli	a0, s0, 9
	sd	a0, 72(sp)                      # 8-byte Folded Spill
	slli	a0, s7, 8
	sd	a0, 64(sp)                      # 8-byte Folded Spill
	slli	a0, t2, 8
	sd	a0, 56(sp)                      # 8-byte Folded Spill
	li	ra, 13
	slli	ra, ra, 9
	slli	t1, t1, 8
	slli	s7, s4, 10
	slli	s4, t0, 8
	slli	s5, a7, 9
	mv	s0, a3
	slli	s10, a4, 8
	add	a0, a5, s11
	sd	a0, 240(sp)                     # 8-byte Folded Spill
	add	a0, a5, s2
	sd	a0, 232(sp)                     # 8-byte Folded Spill
	add	a0, a5, s3
	sd	a0, 224(sp)                     # 8-byte Folded Spill
	addi	a0, a3, 128
	sd	a0, 0(sp)                       # 8-byte Folded Spill
	fsw	fa4, 128(sp)                    # 4-byte Folded Spill
	sd	a3, 208(sp)                     # 8-byte Folded Spill
	fsw	fa3, 276(sp)                    # 4-byte Folded Spill
	sd	t6, 88(sp)                      # 8-byte Folded Spill
	sd	ra, 48(sp)                      # 8-byte Folded Spill
	sd	t1, 40(sp)                      # 8-byte Folded Spill
	sd	s7, 32(sp)                      # 8-byte Folded Spill
	sd	s4, 24(sp)                      # 8-byte Folded Spill
	sd	s5, 16(sp)                      # 8-byte Folded Spill
	sd	s10, 8(sp)                      # 8-byte Folded Spill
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
	sd	t3, 200(sp)                     # 8-byte Folded Spill
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	slli	t1, a6, 4
	slli	s4, s1, 2
	flw	fa5, 132(sp)                    # 4-byte Folded Reload
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	add	a0, s0, t1
	ld	a1, 0(sp)                       # 8-byte Folded Reload
	add	t1, t1, a1
	sd	a0, 168(sp)                     # 8-byte Folded Spill
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	sd	t1, 160(sp)                     # 8-byte Folded Spill
	#APP
	vse32.v	v1, (t1)
	#NO_APP
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	add	a1, a1, s4
	flw	fa5, 0(a1)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	sd	a6, 192(sp)                     # 8-byte Folded Spill
	slli	a6, a6, 2
	sd	a6, 152(sp)                     # 8-byte Folded Spill
	li	a3, 32
	sd	a2, 184(sp)                     # 8-byte Folded Spill
	mv	a4, a2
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
	add	a4, a4, t5
	bnez	a3, .LBB0_2
# %bb.3:                                #   in Loop: Header=BB0_1 Depth=1
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 0(a1)
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	sd	s4, 176(sp)                     # 8-byte Folded Spill
	add	s4, s4, s0
	flw	fa5, 132(s4)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	sd	s1, 216(sp)                     # 8-byte Folded Spill
	addi	s1, s1, 1
	sd	s1, 144(sp)                     # 8-byte Folded Spill
	li	a1, 32
	mv	s0, a5
	mv	a3, a5
	ld	a6, 120(sp)                     # 8-byte Folded Reload
	ld	t1, 112(sp)                     # 8-byte Folded Reload
	ld	t0, 104(sp)                     # 8-byte Folded Reload
	ld	t3, 96(sp)                      # 8-byte Folded Reload
	ld	t2, 88(sp)                      # 8-byte Folded Reload
	ld	a0, 80(sp)                      # 8-byte Folded Reload
	ld	a7, 72(sp)                      # 8-byte Folded Reload
	ld	a5, 64(sp)                      # 8-byte Folded Reload
	ld	ra, 56(sp)                      # 8-byte Folded Reload
	ld	t6, 48(sp)                      # 8-byte Folded Reload
	ld	s7, 40(sp)                      # 8-byte Folded Reload
	ld	s10, 32(sp)                     # 8-byte Folded Reload
	ld	s5, 24(sp)                      # 8-byte Folded Reload
	ld	s9, 16(sp)                      # 8-byte Folded Reload
	ld	s1, 8(sp)                       # 8-byte Folded Reload
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	add	a2, a3, a6
	add	a4, a3, t4
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	add	a4, a3, s11
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, t4, 128
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, t4, 192
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	add	a4, a3, t1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, t4, 320
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, t4, 384
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, t4, 448
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	add	a4, a3, t0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, t4, 576
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, t4, 640
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, t4, 704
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
	addiw	a4, t4, 832
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, t4, 896
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, t4, 960
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	add	a4, a3, t2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, t4, 1088
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, t4, 1152
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, t4, 1216
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	add	a4, a3, a0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, t4, 1344
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, t4, 1408
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, t4, 1472
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	add	a4, a3, a7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, t4, 1600
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, t4, 1664
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, t4, 1728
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
	addiw	a4, t4, 1856
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, t4, 1920
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, t4, 1984
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, s8, -1984
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s8, -1920
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, s8, -1856
	add	a2, a2, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	add	a2, a3, ra
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, s8, -1728
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s8, -1664
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, s8, -1600
	add	a2, a2, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	add	a2, a3, t6
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, s8, -1472
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s8, -1408
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, s8, -1344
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
	addiw	a4, s8, -1216
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s8, -1152
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, s8, -1088
	add	a2, a2, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	add	a2, a3, s10
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, s8, -960
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s8, -896
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, s8, -832
	add	a2, a2, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	add	a2, a3, s5
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, s8, -704
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s8, -640
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, s8, -576
	add	a2, a2, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	add	a2, a3, s9
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, s8, -448
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s8, -384
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, s8, -320
	add	a2, a2, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	add	a2, a3, s1
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, s8, -192
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s8, -128
	add	a4, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, s8, -64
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
	addi	a1, a1, -1
	add	a3, a3, t5
	bnez	a1, .LBB0_4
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
	ld	t6, 216(sp)                     # 8-byte Folded Reload
	addi	t4, t6, 2
	li	a3, 32
	mv	a6, s0
	mv	a4, s0
	li	a7, 17
	li	t0, 19
	li	t1, 23
	li	s0, 9
	li	a0, 5
	li	a5, 21
	li	s1, 11
.LBB0_6:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	slli	a1, a0, 11
	add	a2, a4, s8
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	add	a2, a4, s2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s8, 128
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s8, 192
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s8, 256
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s8, 320
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s8, 384
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s8, 448
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	slli	a2, a7, 9
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s8, 576
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s8, 640
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s8, 704
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s8, 768
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s8, 832
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s8, 896
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s8, 960
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	slli	a2, s0, 10
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s8, 1088
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s8, 1152
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s8, 1216
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s8, 1280
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s8, 1344
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s8, 1408
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s8, 1472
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
	addiw	a2, s8, 1600
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s8, 1664
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s8, 1728
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s8, 1792
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s8, 1856
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s8, 1920
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s8, 1984
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s6, -1984
	add	a1, a1, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, s6, -1920
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s6, -1856
	add	a1, a1, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, s6, -1792
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s6, -1728
	add	a1, a1, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, s6, -1664
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s6, -1600
	add	a1, a1, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	slli	a1, a5, 9
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s6, -1472
	add	a1, a1, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, s6, -1408
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s6, -1344
	add	a1, a1, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, s6, -1280
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s6, -1216
	add	a1, a1, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, s6, -1152
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s6, -1088
	add	a1, a1, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	slli	a1, s1, 10
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s6, -960
	add	a1, a1, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, s6, -896
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s6, -832
	add	a1, a1, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, s6, -768
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s6, -704
	add	a1, a1, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, s6, -640
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s6, -576
	add	a1, a1, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	slli	a1, t1, 9
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s6, -448
	add	a1, a1, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, s6, -384
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s6, -320
	add	a1, a1, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, s6, -256
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s6, -192
	add	a1, a1, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, s6, -128
	add	a2, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, s6, -64
	add	a1, a1, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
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
	add	a4, a4, t5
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
	addi	t6, t6, 3
	li	a4, 32
	sd	a6, 264(sp)                     # 8-byte Folded Spill
	mv	s1, a6
	li	s5, 13
	li	s7, 27
	li	s9, 7
	li	a6, 29
	li	s0, 15
	li	a5, 31
	lui	a0, 4
	li	a3, 25
	ld	t0, 176(sp)                     # 8-byte Folded Reload
.LBB0_8:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	slli	a2, s9, 11
	add	a1, s1, s6
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s1, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, s6, 128
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, s6, 192
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, s6, 256
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, s6, 320
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, s6, 384
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, s6, 448
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	slli	a1, a3, 9
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, s6, 576
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, s6, 640
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, s6, 704
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, s6, 768
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, s6, 832
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, s6, 896
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, s6, 960
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	slli	a1, s5, 10
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, s6, 1088
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, s6, 1152
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, s6, 1216
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, s6, 1280
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, s6, 1344
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, s6, 1408
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, s6, 1472
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	slli	a1, s7, 9
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, s6, 1600
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, s6, 1664
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, s6, 1728
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, s6, 1792
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, s6, 1856
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, s6, 1920
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, s6, 1984
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, a0, -1984
	add	a2, a2, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, a0, -1920
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, a0, -1856
	add	a2, a2, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, a0, -1792
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, a0, -1728
	add	a2, a2, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, a0, -1664
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, a0, -1600
	add	a2, a2, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	slli	a2, a6, 9
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, a0, -1472
	add	a2, a2, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, a0, -1408
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, a0, -1344
	add	a2, a2, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, a0, -1280
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, a0, -1216
	add	a2, a2, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, a0, -1152
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, a0, -1088
	add	a2, a2, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	slli	a2, s0, 10
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, a0, -960
	add	a2, a2, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, a0, -896
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, a0, -832
	add	a2, a2, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, a0, -768
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, a0, -704
	add	a2, a2, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, a0, -640
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, a0, -576
	add	a2, a2, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	slli	a2, a5, 9
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, a0, -448
	add	a2, a2, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, a0, -384
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, a0, -320
	add	a2, a2, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, a0, -256
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, a0, -192
	add	a2, a2, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addiw	a2, a0, -128
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addiw	a1, a0, -64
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
	add	a1, a1, s1
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	addi	a4, a4, -1
	add	s1, s1, t5
	bnez	a4, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_1 Depth=1
	li	a1, 0
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	ld	a6, 152(sp)                     # 8-byte Folded Reload
	slli	a6, a6, 2
	ld	ra, 208(sp)                     # 8-byte Folded Reload
	addi	s7, ra, 256
.Lpcrel_hi4:
	auipc	a2, %pcrel_hi(.LCPI0_0)
.Lpcrel_hi5:
	auipc	a4, %pcrel_hi(.LCPI0_1)
	flw	fa1, %pcrel_lo(.Lpcrel_hi4)(a2)
	add	a2, s7, a6
	flw	fa2, %pcrel_lo(.Lpcrel_hi5)(a4)
	add	a3, ra, a6
	fsw	fa5, 140(s4)
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vfmv.v.f	v2, fa4
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a2)
	#NO_APP
	fsw	fa1, 152(sp)                    # 4-byte Folded Spill
	#APP
	vfmv.v.f	v1, fa1
	#NO_APP
	sd	a3, 136(sp)                     # 8-byte Folded Spill
	addi	a4, a3, 384
	#APP
	vle32.v	v2, (a4)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	fsw	fa2, 160(sp)                    # 4-byte Folded Spill
	#APP
	vfmv.v.f	v1, fa2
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
	add	s7, s7, t0
	ld	s1, 264(sp)                     # 8-byte Folded Reload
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
	flw	fa5, 0(s7)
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
	flw	fa5, 0(s7)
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
	addi	a1, a1, 1
	add	s1, s1, t5
	li	a0, 32
	bne	a1, a0, .LBB0_10
# %bb.13:                               #   in Loop: Header=BB0_1 Depth=1
	li	a1, 0
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	ld	a7, 144(sp)                     # 8-byte Folded Reload
	slli	a7, a7, 2
	fsw	fa5, 0(s4)
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	add	s10, ra, a7
	flw	fa5, 0(s10)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	ld	s1, 240(sp)                     # 8-byte Folded Reload
	li	a0, 32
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
	flw	fa5, 256(s10)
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
	flw	fa5, 256(s10)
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
	addi	a1, a1, 1
	add	s1, s1, t5
	bne	a1, a0, .LBB0_14
# %bb.17:                               #   in Loop: Header=BB0_1 Depth=1
	li	a1, 0
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	slli	a5, t4, 2
	fsw	fa5, 0(s10)
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	add	s5, ra, a5
	flw	fa5, 0(s5)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	ld	a2, 232(sp)                     # 8-byte Folded Reload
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
	flw	fa5, 256(s5)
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
	flw	fa5, 256(s5)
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
	addi	a1, a1, 1
	add	a2, a2, t5
	bne	a1, a0, .LBB0_18
# %bb.21:                               #   in Loop: Header=BB0_1 Depth=1
	li	a1, 0
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	slli	a3, t6, 2
	fsw	fa5, 0(s5)
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	add	s9, ra, a3
	flw	fa5, 0(s9)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	ld	a2, 224(sp)                     # 8-byte Folded Reload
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
	flw	fa5, 256(s9)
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
	flw	fa5, 256(s9)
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
	addi	a1, a1, 1
	add	a2, a2, t5
	bne	a1, a0, .LBB0_22
# %bb.25:                               #   in Loop: Header=BB0_1 Depth=1
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 0(s9)
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	ld	a0, 168(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a1, ra, 512
	add	a6, a6, a1
	#APP
	vfmv.v.f	v2, fa4
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	sd	a6, 168(sp)                     # 8-byte Folded Spill
	#APP
	vse32.v	v3, (a6)
	#NO_APP
	add	a0, a1, t0
	lw	a0, 0(a0)
	call	__extendsfdf2
.Lpcrel_hi6:
	auipc	a1, %pcrel_hi(.LCPI0_2)
	ld	s0, %pcrel_lo(.Lpcrel_hi6)(a1)
	mv	a1, s0
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_46
.LBB0_26:                               #   in Loop: Header=BB0_1 Depth=1
	lw	a0, 512(s10)
	flw	fa4, 276(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 640(s4)
	call	__extendsfdf2
	mv	a1, s0
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_47
.LBB0_27:                               #   in Loop: Header=BB0_1 Depth=1
	lw	a0, 512(s5)
	flw	fa4, 276(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 640(s10)
	call	__extendsfdf2
	mv	a1, s0
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_48
.LBB0_28:                               #   in Loop: Header=BB0_1 Depth=1
	lw	a0, 512(s9)
	flw	fa4, 276(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 640(s5)
	call	__extendsfdf2
	mv	a1, s0
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_49
.LBB0_29:                               #   in Loop: Header=BB0_1 Depth=1
	li	a6, 0
	flw	fa3, 276(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa3, fa5
	fsw	fa5, 640(s9)
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	ld	a1, 248(sp)                     # 8-byte Folded Reload
	ld	s0, 256(sp)                     # 8-byte Folded Reload
	ld	s1, 264(sp)                     # 8-byte Folded Reload
	ld	t3, 200(sp)                     # 8-byte Folded Reload
	lui	t4, 1
	lui	t5, 32
	flw	fa4, 128(sp)                    # 4-byte Folded Reload
	li	a7, 32
.LBB0_30:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_31 Depth 3
	li	a4, 32
	mv	a5, a1
	mv	a2, s0
	mv	a3, s1
.LBB0_31:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_30 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	flw	fa5, 0(s7)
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
	flw	fa5, 0(s7)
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
	add	s1, s1, t5
	add	s0, s0, t5
	add	a1, a1, t5
	bne	a6, a7, .LBB0_30
# %bb.33:                               #   in Loop: Header=BB0_1 Depth=1
	li	s0, 32
	li	a6, 0
	mv	s1, t3
	mv	a7, t3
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
	add	a1, a0, t4
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	flw	fa5, 256(s10)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 640(s10)
.Lpcrel_hi8:
	auipc	a1, %pcrel_hi(Xnorm)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 768(s10)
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
	flw	fa5, 896(s10)
	add	a3, t1, a4
	add	a2, t2, a4
	add	a1, a3, t4
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	add	a1, a2, t4
	add	a0, a0, s11
	#APP
	vse32.v	v4, (a1)
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	flw	fa5, 256(s10)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 640(s10)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 768(s10)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 896(s10)
	add	a3, a3, s11
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (a3)
	#NO_APP
	add	a2, a2, s11
	#APP
	vse32.v	v4, (a2)
	#NO_APP
	addi	a5, a5, -1
	addi	a4, a4, 128
	bnez	a5, .LBB0_35
# %bb.36:                               #   in Loop: Header=BB0_34 Depth=2
	addi	a6, a6, 1
	add	a7, a7, t5
	bne	a6, s0, .LBB0_34
# %bb.37:                               #   in Loop: Header=BB0_1 Depth=1
	li	a6, 0
	mv	a1, s1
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
	add	a3, a2, s8
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	flw	fa5, 256(s5)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 640(s5)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 768(s5)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 896(s5)
	add	a0, t1, a4
	add	s0, t2, a4
	add	a3, a0, s8
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (a3)
	#NO_APP
	add	a3, s0, s8
	add	a2, a2, s2
	#APP
	vse32.v	v4, (a3)
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	flw	fa5, 256(s5)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 640(s5)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 768(s5)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 896(s5)
	add	a0, a0, s2
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (a0)
	#NO_APP
	add	s0, s0, s2
	#APP
	vse32.v	v4, (s0)
	#NO_APP
	addi	a5, a5, -1
	addi	a4, a4, 128
	bnez	a5, .LBB0_39
# %bb.40:                               #   in Loop: Header=BB0_38 Depth=2
	addi	a6, a6, 1
	add	a1, a1, t5
	bne	a6, a7, .LBB0_38
# %bb.41:                               #   in Loop: Header=BB0_1 Depth=1
	li	a0, 0
	mv	a1, s1
	ld	a6, 192(sp)                     # 8-byte Folded Reload
.LBB0_42:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_43 Depth 3
	li	a5, 32
	mv	a4, a1
.LBB0_43:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_42 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	a2, t0, a4
	add	a3, a2, s6
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	flw	fa5, 256(s9)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 640(s9)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 768(s9)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 896(s9)
	add	s0, t1, a4
	add	s1, t2, a4
	add	a3, s0, s6
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (a3)
	#NO_APP
	add	a3, s1, s6
	add	a2, a2, s3
	#APP
	vse32.v	v4, (a3)
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	flw	fa5, 256(s9)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 640(s9)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 768(s9)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 896(s9)
	add	s0, s0, s3
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (s0)
	#NO_APP
	add	s1, s1, s3
	#APP
	vse32.v	v4, (s1)
	#NO_APP
	addi	a5, a5, -1
	addi	a4, a4, 128
	bnez	a5, .LBB0_43
# %bb.44:                               #   in Loop: Header=BB0_42 Depth=2
	addi	a0, a0, 1
	add	a1, a1, t5
	bne	a0, a7, .LBB0_42
# %bb.45:                               #   in Loop: Header=BB0_1 Depth=1
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
.Lpcrel_hi10:
	auipc	a0, %pcrel_hi(.LCPI0_3)
	flw	fa5, 152(sp)                    # 4-byte Folded Reload
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	flw	fa5, %pcrel_lo(.Lpcrel_hi10)(a0)
	ld	a0, 136(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 1024
	addi	a6, a6, 1
	ld	s1, 216(sp)                     # 8-byte Folded Reload
	addi	s1, s1, 4
	lui	a1, 4
	ld	a2, 184(sp)                     # 8-byte Folded Reload
	add	a2, a2, a1
	ld	a5, 264(sp)                     # 8-byte Folded Reload
	add	a5, a5, a1
	ld	a3, 240(sp)                     # 8-byte Folded Reload
	add	a3, a3, a1
	sd	a3, 240(sp)                     # 8-byte Folded Spill
	ld	a3, 232(sp)                     # 8-byte Folded Reload
	add	a3, a3, a1
	sd	a3, 232(sp)                     # 8-byte Folded Spill
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa2, 160(sp)                    # 4-byte Folded Reload
	#APP
	vfmv.v.f	v1, fa2
	#NO_APP
	ld	a3, 168(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v2, (a3)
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
	ld	a0, 224(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 224(sp)                     # 8-byte Folded Spill
	ld	a0, 256(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 256(sp)                     # 8-byte Folded Spill
	ld	a0, 248(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 248(sp)                     # 8-byte Folded Spill
	add	t3, t3, a1
	ld	s0, 208(sp)                     # 8-byte Folded Reload
	li	a0, 8
	beq	a6, a0, .LBB0_50
	j	.LBB0_1
.LBB0_46:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_26
.LBB0_47:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_27
.LBB0_48:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_28
.LBB0_49:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_29
.LBB0_50:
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
