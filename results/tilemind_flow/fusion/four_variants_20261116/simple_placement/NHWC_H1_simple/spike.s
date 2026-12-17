	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"source.c"
	.section	.rodata.cst4,"aM",@progbits,4
	.p2align	2, 0x0                          # -- Begin function forward_relu_bn_pool
.LCPI0_0:
	.word	0x3f666666                      # float 0.899999976
.LCPI0_1:
	.word	0x3dcccccd                      # float 0.100000001
.LCPI0_3:
	.word	0x3f800400                      # float 1.00012207
	.section	.rodata.cst8,"aM",@progbits,8
	.p2align	3, 0x0
.LCPI0_2:
	.quad	0x3ee4f8b588e368f1              # double 1.0000000000000001E-5
	.section	.text.forward_relu_bn_pool,"ax",@progbits
	.globl	forward_relu_bn_pool
	.p2align	1
	.type	forward_relu_bn_pool,@function
forward_relu_bn_pool:                   # @forward_relu_bn_pool
.Lfunc_begin0:
	.file	0 "/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/fusion/four_variants_20261116/validation_simple_placement/NHWC_H1_simple" "source.c" md5 0xc86dfb50e5b3fb9ac1265806f83f0dbf
	.loc	0 27 0                          # source.c:27:0
	.cfi_sections .debug_frame
	.cfi_startproc
# %bb.0:
	addi	sp, sp, -1360
	.cfi_def_cfa_offset 1360
	sd	ra, 1352(sp)                    # 8-byte Folded Spill
	sd	s0, 1344(sp)                    # 8-byte Folded Spill
	sd	s1, 1336(sp)                    # 8-byte Folded Spill
	sd	s2, 1328(sp)                    # 8-byte Folded Spill
	sd	s3, 1320(sp)                    # 8-byte Folded Spill
	sd	s4, 1312(sp)                    # 8-byte Folded Spill
	sd	s5, 1304(sp)                    # 8-byte Folded Spill
	sd	s6, 1296(sp)                    # 8-byte Folded Spill
	sd	s7, 1288(sp)                    # 8-byte Folded Spill
	sd	s8, 1280(sp)                    # 8-byte Folded Spill
	sd	s9, 1272(sp)                    # 8-byte Folded Spill
	sd	s10, 1264(sp)                   # 8-byte Folded Spill
	sd	s11, 1256(sp)                   # 8-byte Folded Spill
	fsd	fs0, 1248(sp)                   # 8-byte Folded Spill
	fsd	fs1, 1240(sp)                   # 8-byte Folded Spill
	fsd	fs2, 1232(sp)                   # 8-byte Folded Spill
	fsd	fs3, 1224(sp)                   # 8-byte Folded Spill
	fsd	fs4, 1216(sp)                   # 8-byte Folded Spill
	.cfi_offset ra, -8
	.cfi_offset s0, -16
	.cfi_offset s1, -24
	.cfi_offset s2, -32
	.cfi_offset s3, -40
	.cfi_offset s4, -48
	.cfi_offset s5, -56
	.cfi_offset s6, -64
	.cfi_offset s7, -72
	.cfi_offset s8, -80
	.cfi_offset s9, -88
	.cfi_offset s10, -96
	.cfi_offset s11, -104
	.cfi_offset fs0, -112
	.cfi_offset fs1, -120
	.cfi_offset fs2, -128
	.cfi_offset fs3, -136
	.cfi_offset fs4, -144
.Lpcrel_hi0:
	auipc	a7, %pcrel_hi(W)
.Lpcrel_hi1:
	auipc	t6, %pcrel_hi(R)
	lui	a6, 1048080
	lui	t2, 1048546
.Lpcrel_hi2:
	auipc	s2, %pcrel_hi(Xnorm)
.Lpcrel_hi3:
	auipc	s4, %pcrel_hi(Y)
	lui	s6, 1047584
	lui	t4, 1047592
	lui	t0, 1047585
.Lpcrel_hi4:
	auipc	a5, %pcrel_hi(PoolIdx)
	lui	t1, 1048328
.Lpcrel_hi5:
	auipc	s1, %pcrel_hi(P)
	li	t5, 17
	lui	t3, 1047593
.Lpcrel_hi6:
	auipc	s9, %pcrel_hi(.L_MergedGlobals)
.Lpcrel_hi7:
	auipc	s10, %pcrel_hi(O)
.Lpcrel_hi8:
	auipc	ra, %pcrel_hi(bn_invstd)
	fmv.w.x	fs0, zero
	li	s3, 5
	lui	s5, 233472
	lui	s8, 260096
	addi	s11, a7, %pcrel_lo(.Lpcrel_hi0)
	addi	t6, t6, %pcrel_lo(.Lpcrel_hi1)
	addi	a7, s2, %pcrel_lo(.Lpcrel_hi2)
	sd	a7, 32(sp)                      # 8-byte Folded Spill
	addi	a1, s4, %pcrel_lo(.Lpcrel_hi3)
	addi	a0, a5, %pcrel_lo(.Lpcrel_hi4)
	addi	s0, s1, %pcrel_lo(.Lpcrel_hi5)
	slli	a5, t5, 11
	slli	t5, t5, 8
	addiw	s1, t3, -2048
	addiw	a2, t0, 256
	addiw	a3, s6, 256
	addi	a4, s9, %pcrel_lo(.Lpcrel_hi6)
	sd	a4, 816(sp)                     # 8-byte Folded Spill
	addi	s10, s10, %pcrel_lo(.Lpcrel_hi7)
	addi	s2, ra, %pcrel_lo(.Lpcrel_hi8)
	slli	s3, s3, 10
	sd	s3, 840(sp)                     # 8-byte Folded Spill
	fmv.w.x	fs1, s5
	fmv.w.x	fs2, s8
	add	a6, a6, t6
	sd	a6, 632(sp)                     # 8-byte Folded Spill
	add	a4, t6, t2
	sd	a4, 624(sp)                     # 8-byte Folded Spill
	add	a4, a7, t2
	sd	a4, 616(sp)                     # 8-byte Folded Spill
	add	t2, t2, a1
	sd	t2, 608(sp)                     # 8-byte Folded Spill
	add	a4, t6, s6
	sd	a4, 600(sp)                     # 8-byte Folded Spill
	add	a4, a7, s6
	sd	a4, 592(sp)                     # 8-byte Folded Spill
	add	s6, s6, a1
	sd	s6, 584(sp)                     # 8-byte Folded Spill
	add	a4, t6, t4
	sd	a4, 576(sp)                     # 8-byte Folded Spill
	add	a4, a7, t4
	sd	a4, 568(sp)                     # 8-byte Folded Spill
	add	t4, t4, a1
	sd	t4, 560(sp)                     # 8-byte Folded Spill
	add	t0, t0, a1
	sd	t0, 552(sp)                     # 8-byte Folded Spill
	sd	a0, 464(sp)                     # 8-byte Folded Spill
	add	a0, a0, t1
	sd	a0, 544(sp)                     # 8-byte Folded Spill
	sd	s0, 456(sp)                     # 8-byte Folded Spill
	add	t1, t1, s0
	sd	t1, 536(sp)                     # 8-byte Folded Spill
	add	a0, t6, a5
	sd	a0, 448(sp)                     # 8-byte Folded Spill
	add	a0, a7, a5
	sd	a0, 440(sp)                     # 8-byte Folded Spill
	add	a5, a5, a1
	sd	a5, 432(sp)                     # 8-byte Folded Spill
	add	t5, t5, a1
	sd	t5, 424(sp)                     # 8-byte Folded Spill
	sd	t6, 656(sp)                     # 8-byte Folded Spill
	add	t6, t6, s1
	sd	t6, 528(sp)                     # 8-byte Folded Spill
	add	a7, a7, s1
	sd	a7, 520(sp)                     # 8-byte Folded Spill
	add	s1, s1, a1
	sd	s1, 512(sp)                     # 8-byte Folded Spill
	add	a2, a2, a1
	sd	a2, 504(sp)                     # 8-byte Folded Spill
	sd	a1, 472(sp)                     # 8-byte Folded Spill
	add	a1, a1, a3
	sd	a1, 496(sp)                     # 8-byte Folded Spill
	li	a0, 1
	slli	a0, a0, 32
	addi	a0, a0, -2
	sd	a0, 640(sp)                     # 8-byte Folded Spill
	lui	s1, 7
	lui	a4, 6
	lui	t2, 5
	lui	t3, 4
	lui	t4, 1
	lui	s4, 2
	lui	t1, 3
	lui	a5, 11
	lui	a6, 10
	lui	a7, 9
	lui	t0, 8
	lui	t6, 16
	lui	s3, 15
	lui	s5, 14
	lui	s8, 13
	lui	s0, 23
	li	s6, 256
	li	a2, 9
	li	a1, 19
	li	ra, 0
	li	a3, 32
	sd	a3, 824(sp)                     # 8-byte Folded Spill
	li	s9, 0
	slli	a2, a2, 9
	sd	a2, 1032(sp)                    # 8-byte Folded Spill
	slli	a1, a1, 8
	sd	a1, 832(sp)                     # 8-byte Folded Spill
	add	s1, s1, s11
	add	a1, s11, a4
	add	a4, s11, t2
	add	a0, s11, t3
	sd	a0, 416(sp)                     # 8-byte Folded Spill
	add	t2, s11, t4
	add	t3, s11, s4
	add	t5, s11, t1
	add	a5, a5, s11
	sd	a5, 408(sp)                     # 8-byte Folded Spill
	add	a6, a6, s11
	sd	a6, 400(sp)                     # 8-byte Folded Spill
	add	a7, a7, s11
	sd	a7, 392(sp)                     # 8-byte Folded Spill
	mv	a7, a1
	mv	t1, s1
	add	t0, t0, s11
	sd	t0, 384(sp)                     # 8-byte Folded Spill
	lui	a6, 19
	add	a6, a6, s11
	mv	s1, a4
	lui	a4, 18
	add	a4, a4, s11
	lui	a3, 17
	add	a3, a3, s11
	add	t6, t6, s11
	add	s3, s3, s11
	add	s5, s5, s11
	add	s8, s8, s11
	lui	a2, 12
	add	a2, a2, s11
	add	a1, s11, s0
	sd	a1, 376(sp)                     # 8-byte Folded Spill
	lui	a5, 22
	add	a5, a5, s11
	lui	a1, 21
	add	a1, a1, s11
	sd	a1, 368(sp)                     # 8-byte Folded Spill
	lui	a1, 20
	add	a1, a1, s11
	sd	a1, 360(sp)                     # 8-byte Folded Spill
	lui	a1, 31
	add	a1, a1, s11
	sd	a1, 352(sp)                     # 8-byte Folded Spill
	lui	a1, 30
	add	a1, a1, s11
	sd	a1, 344(sp)                     # 8-byte Folded Spill
	lui	a1, 29
	add	a1, a1, s11
	sd	a1, 336(sp)                     # 8-byte Folded Spill
	lui	a1, 28
	add	a1, a1, s11
	sd	a1, 328(sp)                     # 8-byte Folded Spill
	lui	t0, 27
	add	t0, t0, s11
	lui	a0, 26
	add	a0, a0, s11
	sd	a0, 320(sp)                     # 8-byte Folded Spill
	lui	a0, 25
	add	a0, a0, s11
	sd	a0, 312(sp)                     # 8-byte Folded Spill
	lui	a0, 24
	add	s0, s11, a0
	lui	a1, 35
	add	a1, a1, s11
	sd	a1, 304(sp)                     # 8-byte Folded Spill
	lui	a1, 34
	add	a1, a1, s11
	sd	a1, 296(sp)                     # 8-byte Folded Spill
	lui	a1, 33
	add	a1, a1, s11
	sd	a1, 288(sp)                     # 8-byte Folded Spill
	lui	a1, 32
	add	a1, a1, s11
	sd	a1, 280(sp)                     # 8-byte Folded Spill
	ld	a1, 816(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 1280
	sd	a1, 272(sp)                     # 8-byte Folded Spill
	sd	s2, 16(sp)                      # 8-byte Folded Spill
	sd	s2, 264(sp)                     # 8-byte Folded Spill
	mv	s2, t0
	sd	s10, 24(sp)                     # 8-byte Folded Spill
	sd	s10, 664(sp)                    # 8-byte Folded Spill
	li	a1, 1
	sd	zero, 864(sp)                   # 8-byte Folded Spill
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #     Child Loop BB0_4 Depth 2
                                        #     Child Loop BB0_6 Depth 2
                                        #     Child Loop BB0_8 Depth 2
                                        #     Child Loop BB0_10 Depth 2
                                        #     Child Loop BB0_12 Depth 2
                                        #     Child Loop BB0_14 Depth 2
                                        #       Child Loop BB0_18 Depth 3
                                        #         Child Loop BB0_19 Depth 4
                                        #     Child Loop BB0_23 Depth 2
                                        #       Child Loop BB0_27 Depth 3
                                        #         Child Loop BB0_28 Depth 4
                                        #           Child Loop BB0_29 Depth 5
                                        #     Child Loop BB0_34 Depth 2
                                        #       Child Loop BB0_38 Depth 3
                                        #         Child Loop BB0_39 Depth 4
                                        #           Child Loop BB0_40 Depth 5
                                        #             Child Loop BB0_41 Depth 6
                                        #     Child Loop BB0_48 Depth 2
                                        #       Child Loop BB0_56 Depth 3
                                        #         Child Loop BB0_58 Depth 4
                                        #           Child Loop BB0_59 Depth 5
                                        #     Child Loop BB0_62 Depth 2
                                        #     Child Loop BB0_66 Depth 2
                                        #       Child Loop BB0_69 Depth 3
                                        #         Child Loop BB0_70 Depth 4
                                        #     Child Loop BB0_74 Depth 2
                                        #       Child Loop BB0_77 Depth 3
                                        #         Child Loop BB0_78 Depth 4
                                        #     Child Loop BB0_82 Depth 2
                                        #       Child Loop BB0_83 Depth 3
                                        #         Child Loop BB0_84 Depth 4
                                        #     Child Loop BB0_88 Depth 2
                                        #       Child Loop BB0_91 Depth 3
                                        #         Child Loop BB0_92 Depth 4
                                        #           Child Loop BB0_93 Depth 5
                                        #           Child Loop BB0_95 Depth 5
	sd	a1, 80(sp)                      # 8-byte Folded Spill
	sd	a5, 192(sp)                     # 8-byte Folded Spill
	sd	a2, 200(sp)                     # 8-byte Folded Spill
	sd	s8, 208(sp)                     # 8-byte Folded Spill
	sd	a3, 240(sp)                     # 8-byte Folded Spill
	sd	a4, 248(sp)                     # 8-byte Folded Spill
	sd	a6, 256(sp)                     # 8-byte Folded Spill
	li	a1, 0
	sd	ra, 136(sp)                     # 8-byte Folded Spill
.Ltmp0:
	.loc	0 70 13 prologue_end            # source.c:70:13
	slli	ra, ra, 7
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 77 59                         # source.c:77:59
	slli	a4, s9, 2
	ld	a5, 816(sp)                     # 8-byte Folded Reload
	.loc	0 94 59                         # source.c:94:59
	addi	a2, a5, 256
	.loc	0 76 17                         # source.c:76:17
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	.loc	0 77 59                         # source.c:77:59
	add	a0, a5, a4
	addi	a3, a4, 64
	.loc	0 94 59                         # source.c:94:59
	add	a6, a2, a4
	sd	a0, 64(sp)                      # 8-byte Folded Spill
	.loc	0 77 17                         # source.c:77:17
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	.loc	0 77 59 is_stmt 0               # source.c:77:59
	add	a5, a5, a3
	.loc	0 76 17 is_stmt 1               # source.c:76:17
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	sd	a5, 72(sp)                      # 8-byte Folded Spill
	.loc	0 77 17                         # source.c:77:17
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	.loc	0 88 13                         # source.c:88:13
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 94 17                         # source.c:94:17
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	a0, 24(sp)                      # 8-byte Folded Reload
	sd	a4, 488(sp)                     # 8-byte Folded Spill
	.loc	0 95 59                         # source.c:95:59
	add	a4, a4, a0
	.loc	0 94 59                         # source.c:94:59
	add	a2, a2, a3
	sd	a4, 1208(sp)                    # 8-byte Folded Spill
	.loc	0 95 17                         # source.c:95:17
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	.loc	0 94 17                         # source.c:94:17
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 95 59                         # source.c:95:59
	add	a0, a0, a3
	sd	a0, 1200(sp)                    # 8-byte Folded Spill
	.loc	0 95 17 is_stmt 0               # source.c:95:17
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	.loc	0 105 11 is_stmt 1              # source.c:105:11
	#APP
	vsetivli	zero, 16, e32, m1, tu, ma
	#NO_APP
	ld	a2, 16(sp)                      # 8-byte Folded Reload
	.loc	0 70 13                         # source.c:70:13
	add	a0, ra, a2
	addi	a0, a0, 128
	sd	a0, 152(sp)                     # 8-byte Folded Spill
	.loc	0 71 44                         # source.c:71:44
	addi	a0, s9, 16
	sd	a0, 1192(sp)                    # 8-byte Folded Spill
	li	a6, 128
	ld	a5, 416(sp)                     # 8-byte Folded Reload
	ld	ra, 664(sp)                     # 8-byte Folded Reload
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	.loc	0 119 59                        # source.c:119:59
	add	a2, ra, a1
	flw	fa5, 0(a2)
.Lpcrel_hi9:
	.loc	0 122 21                        # source.c:122:21
	auipc	a3, %pcrel_hi(I)
	.loc	0 123 21                        # source.c:123:21
	add	a4, s11, a1
	.loc	0 122 21                        # source.c:122:21
	addi	a0, a3, %pcrel_lo(.Lpcrel_hi9)
	.loc	0 119 19                        # source.c:119:19
	#APP
	vfmv.s.f	v0, fa5
	#NO_APP
	.loc	0 122 21                        # source.c:122:21
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 123 21                        # source.c:123:21
	#APP
	vlse32.v	v2, (a4), s6
	#NO_APP
	.loc	0 122 21                        # source.c:122:21
	addi	a3, a0, 64
	.loc	0 124 21                        # source.c:124:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 125 21                        # source.c:125:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 122 21                        # source.c:122:21
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 123 21                        # source.c:123:21
	add	a3, t2, a1
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 122 21                        # source.c:122:21
	addi	a3, a0, 128
	.loc	0 124 21                        # source.c:124:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 125 21                        # source.c:125:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 122 21                        # source.c:122:21
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 123 21                        # source.c:123:21
	add	a3, t3, a1
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 122 21                        # source.c:122:21
	addi	a3, a0, 192
	.loc	0 124 21                        # source.c:124:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 125 21                        # source.c:125:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 122 21                        # source.c:122:21
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 123 21                        # source.c:123:21
	add	a3, t5, a1
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 124 21                        # source.c:124:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 125 21                        # source.c:125:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 128 19                        # source.c:128:19
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	.loc	0 122 21                        # source.c:122:21
	addi	a3, a0, 256
	.loc	0 128 19                        # source.c:128:19
	fsw	fa5, 0(a2)
	.loc	0 119 19                        # source.c:119:19
	#APP
	vfmv.s.f	v0, fa5
	#NO_APP
	.loc	0 122 21                        # source.c:122:21
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 123 21                        # source.c:123:21
	add	a3, a5, a1
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 122 21                        # source.c:122:21
	addi	a3, a0, 320
	.loc	0 124 21                        # source.c:124:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 125 21                        # source.c:125:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 122 21                        # source.c:122:21
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 123 21                        # source.c:123:21
	add	a3, s1, a1
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 122 21                        # source.c:122:21
	addi	a3, a0, 384
	.loc	0 124 21                        # source.c:124:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 125 21                        # source.c:125:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 122 21                        # source.c:122:21
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 123 21                        # source.c:123:21
	add	a3, a7, a1
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 122 21                        # source.c:122:21
	addi	a3, a0, 448
	.loc	0 124 21                        # source.c:124:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 125 21                        # source.c:125:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 122 21                        # source.c:122:21
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 123 21                        # source.c:123:21
	add	a3, t1, a1
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 124 21                        # source.c:124:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 125 21                        # source.c:125:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 128 19                        # source.c:128:19
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	.loc	0 109 35                        # source.c:109:35
	addi	a1, a1, 4
	.loc	0 128 19                        # source.c:128:19
	fsw	fa5, 0(a2)
	.loc	0 109 13                        # source.c:109:13
	bne	a1, a6, .LBB0_2
# %bb.3:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 13 is_stmt 0                # source.c:0:13
	sd	t3, 96(sp)                      # 8-byte Folded Spill
	sd	t2, 104(sp)                     # 8-byte Folded Spill
	sd	s0, 176(sp)                     # 8-byte Folded Spill
	sd	s2, 184(sp)                     # 8-byte Folded Spill
	sd	s5, 216(sp)                     # 8-byte Folded Spill
	sd	s3, 224(sp)                     # 8-byte Folded Spill
	sd	t6, 232(sp)                     # 8-byte Folded Spill
	sd	s1, 112(sp)                     # 8-byte Folded Spill
	sd	a7, 120(sp)                     # 8-byte Folded Spill
	sd	t1, 128(sp)                     # 8-byte Folded Spill
	sd	s11, 144(sp)                    # 8-byte Folded Spill
	li	a1, 0
	ld	t1, 832(sp)                     # 8-byte Folded Reload
	ld	t0, 408(sp)                     # 8-byte Folded Reload
	ld	a4, 400(sp)                     # 8-byte Folded Reload
	ld	a5, 392(sp)                     # 8-byte Folded Reload
	ld	s1, 384(sp)                     # 8-byte Folded Reload
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	.loc	0 119 59 is_stmt 1              # source.c:119:59
	add	a2, ra, a1
	flw	fa5, 0(a2)
	.loc	0 122 21                        # source.c:122:21
	addi	a3, a0, 512
	.loc	0 119 19                        # source.c:119:19
	#APP
	vfmv.s.f	v0, fa5
	#NO_APP
	.loc	0 122 21                        # source.c:122:21
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 123 21                        # source.c:123:21
	add	a3, s1, a1
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 122 21                        # source.c:122:21
	addi	a3, a0, 576
	.loc	0 124 21                        # source.c:124:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 125 21                        # source.c:125:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 122 21                        # source.c:122:21
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 123 21                        # source.c:123:21
	add	a3, a5, a1
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 122 21                        # source.c:122:21
	addi	a3, a0, 640
	.loc	0 124 21                        # source.c:124:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 125 21                        # source.c:125:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 122 21                        # source.c:122:21
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 123 21                        # source.c:123:21
	add	a3, a4, a1
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 122 21                        # source.c:122:21
	addi	a3, a0, 704
	.loc	0 124 21                        # source.c:124:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 125 21                        # source.c:125:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 122 21                        # source.c:122:21
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 123 21                        # source.c:123:21
	add	a3, t0, a1
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 124 21                        # source.c:124:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 125 21                        # source.c:125:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 128 19                        # source.c:128:19
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	.loc	0 109 35                        # source.c:109:35
	addi	a1, a1, 4
	.loc	0 128 19                        # source.c:128:19
	fsw	fa5, 0(a2)
	.loc	0 109 13                        # source.c:109:13
	bne	a1, a6, .LBB0_4
# %bb.5:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 141 11                        # source.c:141:11
	#APP
	vsetivli	zero, 16, e32, m1, tu, ma
	#NO_APP
	li	a1, 0
	ld	t6, 1032(sp)                    # 8-byte Folded Reload
	ld	s2, 256(sp)                     # 8-byte Folded Reload
	ld	s3, 248(sp)                     # 8-byte Folded Reload
	ld	s0, 240(sp)                     # 8-byte Folded Reload
	ld	s5, 232(sp)                     # 8-byte Folded Reload
	ld	s7, 224(sp)                     # 8-byte Folded Reload
	ld	s8, 216(sp)                     # 8-byte Folded Reload
	ld	s10, 208(sp)                    # 8-byte Folded Reload
	ld	t0, 200(sp)                     # 8-byte Folded Reload
	ld	s11, 320(sp)                    # 8-byte Folded Reload
.LBB0_6:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	.loc	0 155 59                        # source.c:155:59
	add	a2, ra, a1
	.loc	0 158 21                        # source.c:158:21
	add	a3, a0, t6
	.loc	0 159 21                        # source.c:159:21
	add	a4, t0, a1
	addiw	a7, t4, 576
	add	a5, s10, a1
	.loc	0 155 59                        # source.c:155:59
	flw	fa5, 0(a2)
	addiw	t2, t4, 640
	.loc	0 159 21                        # source.c:159:21
	add	s1, s8, a1
	addiw	t3, t4, 704
	.loc	0 155 19                        # source.c:155:19
	#APP
	vfmv.s.f	v0, fa5
	#NO_APP
	.loc	0 158 21                        # source.c:158:21
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 159 21                        # source.c:159:21
	add	a3, s7, a1
	#APP
	vlse32.v	v2, (a4), s6
	#NO_APP
	.loc	0 158 21                        # source.c:158:21
	add	a4, a0, a7
	.loc	0 160 21                        # source.c:160:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 161 21                        # source.c:161:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 158 21                        # source.c:158:21
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	add	a4, a0, t1
	.loc	0 159 21                        # source.c:159:21
	#APP
	vlse32.v	v2, (a5), s6
	#NO_APP
	.loc	0 158 21                        # source.c:158:21
	add	a5, a0, t2
	.loc	0 160 21                        # source.c:160:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 161 21                        # source.c:161:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 158 21                        # source.c:158:21
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	add	a5, a0, t3
	.loc	0 159 21                        # source.c:159:21
	#APP
	vlse32.v	v2, (s1), s6
	#NO_APP
	.loc	0 160 21                        # source.c:160:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 161 21                        # source.c:161:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 158 21                        # source.c:158:21
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	.loc	0 159 21                        # source.c:159:21
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 160 21                        # source.c:160:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 161 21                        # source.c:161:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 164 19                        # source.c:164:19
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	.loc	0 159 21                        # source.c:159:21
	add	a3, s5, a1
	addiw	s1, t4, 832
	add	a5, s0, a1
	.loc	0 164 19                        # source.c:164:19
	fsw	fa5, 0(a2)
	.loc	0 155 19                        # source.c:155:19
	#APP
	vfmv.s.f	v0, fa5
	#NO_APP
	.loc	0 158 21                        # source.c:158:21
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, t4, 896
	.loc	0 159 21                        # source.c:159:21
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 158 21                        # source.c:158:21
	add	a3, a0, s1
	.loc	0 160 21                        # source.c:160:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 161 21                        # source.c:161:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 158 21                        # source.c:158:21
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 159 21                        # source.c:159:21
	add	a3, s3, a1
	#APP
	vlse32.v	v2, (a5), s6
	#NO_APP
	mv	a5, a4
	.loc	0 158 21                        # source.c:158:21
	add	a4, a4, a0
	.loc	0 160 21                        # source.c:160:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 161 21                        # source.c:161:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 158 21                        # source.c:158:21
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, t4, 960
	.loc	0 159 21                        # source.c:159:21
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 158 21                        # source.c:158:21
	add	a3, a0, a4
	.loc	0 160 21                        # source.c:160:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 161 21                        # source.c:161:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 158 21                        # source.c:158:21
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 159 21                        # source.c:159:21
	add	a3, s2, a1
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 160 21                        # source.c:160:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 161 21                        # source.c:161:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 164 19                        # source.c:164:19
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	.loc	0 145 35                        # source.c:145:35
	addi	a1, a1, 4
	.loc	0 164 19                        # source.c:164:19
	fsw	fa5, 0(a2)
	.loc	0 145 13                        # source.c:145:13
	bne	a1, a6, .LBB0_6
# %bb.7:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 13 is_stmt 0                # source.c:0:13
	sd	t5, 88(sp)                      # 8-byte Folded Spill
	sd	a4, 784(sp)                     # 8-byte Folded Spill
	sd	a5, 880(sp)                     # 8-byte Folded Spill
	sd	s1, 888(sp)                     # 8-byte Folded Spill
	sd	t3, 896(sp)                     # 8-byte Folded Spill
	sd	t2, 904(sp)                     # 8-byte Folded Spill
	sd	a7, 912(sp)                     # 8-byte Folded Spill
	li	a1, 0
	ld	t1, 840(sp)                     # 8-byte Folded Reload
	ld	t6, 376(sp)                     # 8-byte Folded Reload
	ld	s2, 192(sp)                     # 8-byte Folded Reload
	ld	t0, 368(sp)                     # 8-byte Folded Reload
	ld	a7, 360(sp)                     # 8-byte Folded Reload
	mv	a5, a0
.LBB0_8:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	.loc	0 155 59 is_stmt 1              # source.c:155:59
	add	a2, ra, a1
	.loc	0 158 21                        # source.c:158:21
	add	a3, a5, t1
	.loc	0 155 59                        # source.c:155:59
	flw	fa5, 0(a2)
	.loc	0 159 21                        # source.c:159:21
	add	a4, a7, a1
	addiw	t2, t4, 1088
	add	a0, t0, a1
	.loc	0 155 19                        # source.c:155:19
	#APP
	vfmv.s.f	v0, fa5
	#NO_APP
	.loc	0 158 21                        # source.c:158:21
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addiw	s1, t4, 1152
	.loc	0 159 21                        # source.c:159:21
	#APP
	vlse32.v	v2, (a4), s6
	#NO_APP
	.loc	0 158 21                        # source.c:158:21
	add	a3, a5, t2
	.loc	0 160 21                        # source.c:160:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 161 21                        # source.c:161:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 158 21                        # source.c:158:21
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 159 21                        # source.c:159:21
	add	a3, s2, a1
	#APP
	vlse32.v	v2, (a0), s6
	#NO_APP
	.loc	0 158 21                        # source.c:158:21
	add	a4, a5, s1
	.loc	0 160 21                        # source.c:160:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 161 21                        # source.c:161:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 158 21                        # source.c:158:21
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a0, t4, 1216
	.loc	0 159 21                        # source.c:159:21
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 158 21                        # source.c:158:21
	add	a3, a5, a0
	.loc	0 160 21                        # source.c:160:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 161 21                        # source.c:161:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 158 21                        # source.c:158:21
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 159 21                        # source.c:159:21
	add	a3, t6, a1
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 160 21                        # source.c:160:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 161 21                        # source.c:161:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 164 19                        # source.c:164:19
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	.loc	0 145 35                        # source.c:145:35
	addi	a1, a1, 4
	.loc	0 164 19                        # source.c:164:19
	fsw	fa5, 0(a2)
	.loc	0 145 13                        # source.c:145:13
	bne	a1, a6, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 13 is_stmt 0                # source.c:0:13
	sd	a0, 768(sp)                     # 8-byte Folded Spill
	sd	s1, 776(sp)                     # 8-byte Folded Spill
	.loc	0 178 13 is_stmt 1              # source.c:178:13
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	ld	a1, 816(sp)                     # 8-byte Folded Reload
	.loc	0 185 59                        # source.c:185:59
	addi	a1, a1, 512
	ld	t0, 1192(sp)                    # 8-byte Folded Reload
	slli	t0, t0, 2
	.loc	0 184 17                        # source.c:184:17
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	ld	a0, 488(sp)                     # 8-byte Folded Reload
	.loc	0 185 59                        # source.c:185:59
	add	a0, a0, a1
	sd	a0, 160(sp)                     # 8-byte Folded Spill
	.loc	0 185 17 is_stmt 0              # source.c:185:17
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	.loc	0 184 17 is_stmt 1              # source.c:184:17
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	sd	t0, 480(sp)                     # 8-byte Folded Spill
	.loc	0 185 59                        # source.c:185:59
	add	a1, a1, t0
	sd	a1, 168(sp)                     # 8-byte Folded Spill
	.loc	0 185 17 is_stmt 0              # source.c:185:17
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	.loc	0 195 11 is_stmt 1              # source.c:195:11
	#APP
	vsetivli	zero, 16, e32, m1, tu, ma
	#NO_APP
	li	a0, 0
	ld	t0, 352(sp)                     # 8-byte Folded Reload
	ld	t1, 344(sp)                     # 8-byte Folded Reload
	ld	t6, 336(sp)                     # 8-byte Folded Reload
	ld	s2, 328(sp)                     # 8-byte Folded Reload
	ld	t5, 184(sp)                     # 8-byte Folded Reload
	ld	s0, 312(sp)                     # 8-byte Folded Reload
	ld	s5, 176(sp)                     # 8-byte Folded Reload
.LBB0_10:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	.loc	0 209 59                        # source.c:209:59
	add	s8, ra, a0
	li	s7, 9
	slli	s7, s7, 10
	.loc	0 213 21                        # source.c:213:21
	add	t3, s5, a0
	addiw	a7, s4, 1088
	add	a3, s0, a0
	addiw	a2, s4, 1152
	add	a4, s11, a0
	.loc	0 209 59                        # source.c:209:59
	flw	fa5, 0(s8)
	addiw	s10, s4, 1216
	.loc	0 213 21                        # source.c:213:21
	add	s3, t5, a0
	.loc	0 212 21                        # source.c:212:21
	add	s1, a5, s7
	.loc	0 209 19                        # source.c:209:19
	#APP
	vfmv.s.f	v0, fa5
	#NO_APP
	.loc	0 212 21                        # source.c:212:21
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	mv	s1, a2
	addiw	a1, s4, 1280
	.loc	0 213 21                        # source.c:213:21
	#APP
	vlse32.v	v2, (t3), s6
	#NO_APP
	.loc	0 212 21                        # source.c:212:21
	add	a2, a5, a7
	.loc	0 214 21                        # source.c:214:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 215 21                        # source.c:215:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 212 21                        # source.c:212:21
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 213 21                        # source.c:213:21
	add	t3, s2, a0
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 212 21                        # source.c:212:21
	add	a3, a5, s1
	.loc	0 214 21                        # source.c:214:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 215 21                        # source.c:215:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 212 21                        # source.c:212:21
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	add	a3, a5, s10
	.loc	0 213 21                        # source.c:213:21
	#APP
	vlse32.v	v2, (a4), s6
	#NO_APP
	.loc	0 214 21                        # source.c:214:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 215 21                        # source.c:215:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 212 21                        # source.c:212:21
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 213 21                        # source.c:213:21
	#APP
	vlse32.v	v2, (s3), s6
	#NO_APP
	.loc	0 214 21                        # source.c:214:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 215 21                        # source.c:215:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 218 19                        # source.c:218:19
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	addiw	a2, s4, 1344
	.loc	0 213 21                        # source.c:213:21
	add	a3, t6, a0
	.loc	0 212 21                        # source.c:212:21
	add	a4, a5, a1
	.loc	0 218 19                        # source.c:218:19
	fsw	fa5, 0(s8)
	.loc	0 209 19                        # source.c:209:19
	#APP
	vfmv.s.f	v0, fa5
	#NO_APP
	.loc	0 212 21                        # source.c:212:21
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	mv	a4, a2
	addiw	s3, s4, 1408
	.loc	0 213 21                        # source.c:213:21
	#APP
	vlse32.v	v2, (t3), s6
	#NO_APP
	.loc	0 212 21                        # source.c:212:21
	add	a2, a2, a5
	.loc	0 214 21                        # source.c:214:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 215 21                        # source.c:215:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 212 21                        # source.c:212:21
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 213 21                        # source.c:213:21
	add	a2, t1, a0
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 212 21                        # source.c:212:21
	add	a3, a5, s3
	.loc	0 214 21                        # source.c:214:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 215 21                        # source.c:215:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 212 21                        # source.c:212:21
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addiw	a3, s4, 1472
	.loc	0 213 21                        # source.c:213:21
	#APP
	vlse32.v	v2, (a2), s6
	#NO_APP
	.loc	0 212 21                        # source.c:212:21
	add	a2, a5, a3
	.loc	0 214 21                        # source.c:214:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 215 21                        # source.c:215:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 212 21                        # source.c:212:21
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 213 21                        # source.c:213:21
	add	a2, t0, a0
	#APP
	vlse32.v	v2, (a2), s6
	#NO_APP
	.loc	0 214 21                        # source.c:214:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 215 21                        # source.c:215:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 218 19                        # source.c:218:19
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	.loc	0 199 35                        # source.c:199:35
	addi	a0, a0, 4
	.loc	0 218 19                        # source.c:218:19
	fsw	fa5, 0(s8)
	.loc	0 199 13                        # source.c:199:13
	bne	a0, a6, .LBB0_10
# %bb.11:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 13 is_stmt 0                # source.c:0:13
	sd	a3, 712(sp)                     # 8-byte Folded Spill
	sd	a4, 728(sp)                     # 8-byte Folded Spill
	sd	a1, 736(sp)                     # 8-byte Folded Spill
	sd	s1, 752(sp)                     # 8-byte Folded Spill
	sd	a7, 760(sp)                     # 8-byte Folded Spill
	sd	s9, 672(sp)                     # 8-byte Folded Spill
	li	a0, 0
	li	a7, 19
	ld	t0, 304(sp)                     # 8-byte Folded Reload
	ld	t1, 296(sp)                     # 8-byte Folded Reload
	ld	t6, 288(sp)                     # 8-byte Folded Reload
	ld	t3, 280(sp)                     # 8-byte Folded Reload
.LBB0_12:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	.loc	0 209 59 is_stmt 1              # source.c:209:59
	add	a1, ra, a0
	slli	t5, a7, 9
	.loc	0 213 21                        # source.c:213:21
	add	a2, t3, a0
	.loc	0 209 59                        # source.c:209:59
	flw	fa5, 0(a1)
	addiw	s1, s4, 1600
	.loc	0 213 21                        # source.c:213:21
	add	a3, t6, a0
	.loc	0 212 21                        # source.c:212:21
	add	a4, a5, t5
	.loc	0 209 19                        # source.c:209:19
	#APP
	vfmv.s.f	v0, fa5
	#NO_APP
	.loc	0 212 21                        # source.c:212:21
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addiw	a4, s4, 1664
	.loc	0 213 21                        # source.c:213:21
	#APP
	vlse32.v	v2, (a2), s6
	#NO_APP
	.loc	0 212 21                        # source.c:212:21
	add	a2, a5, s1
	.loc	0 214 21                        # source.c:214:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 215 21                        # source.c:215:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 212 21                        # source.c:212:21
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 213 21                        # source.c:213:21
	add	a2, t1, a0
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 212 21                        # source.c:212:21
	add	a3, a5, a4
	.loc	0 214 21                        # source.c:214:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 215 21                        # source.c:215:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 212 21                        # source.c:212:21
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addiw	a3, s4, 1728
	.loc	0 213 21                        # source.c:213:21
	#APP
	vlse32.v	v2, (a2), s6
	#NO_APP
	.loc	0 212 21                        # source.c:212:21
	add	a2, a5, a3
	.loc	0 214 21                        # source.c:214:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 215 21                        # source.c:215:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 212 21                        # source.c:212:21
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 213 21                        # source.c:213:21
	add	a2, t0, a0
	#APP
	vlse32.v	v2, (a2), s6
	#NO_APP
	.loc	0 214 21                        # source.c:214:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 215 21                        # source.c:215:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 218 19                        # source.c:218:19
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	.loc	0 199 35                        # source.c:199:35
	addi	a0, a0, 4
	.loc	0 218 19                        # source.c:218:19
	fsw	fa5, 0(a1)
	.loc	0 199 13                        # source.c:199:13
	bne	a0, a6, .LBB0_12
# %bb.13:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 13 is_stmt 0                # source.c:0:13
	sd	a3, 680(sp)                     # 8-byte Folded Spill
	.loc	0 232 13 is_stmt 1              # source.c:232:13
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
.Lpcrel_hi10:
	.loc	0 240 59                        # source.c:240:59
	auipc	a0, %pcrel_hi(R)
	ld	a1, 1208(sp)                    # 8-byte Folded Reload
	.loc	0 238 17                        # source.c:238:17
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 240 59                        # source.c:240:59
	addi	a1, a0, %pcrel_lo(.Lpcrel_hi10)
	sd	a1, 56(sp)                      # 8-byte Folded Spill
	.loc	0 239 17                        # source.c:239:17
	#APP
	vfmax.vf	v1, v1, fs0
	#NO_APP
	ld	a0, 488(sp)                     # 8-byte Folded Reload
	.loc	0 240 59                        # source.c:240:59
	add	a2, a1, a0
	.loc	0 240 17 is_stmt 0              # source.c:240:17
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	ld	a0, 1200(sp)                    # 8-byte Folded Reload
	.loc	0 238 17 is_stmt 1              # source.c:238:17
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 239 17                        # source.c:239:17
	#APP
	vfmax.vf	v1, v1, fs0
	#NO_APP
	ld	a0, 480(sp)                     # 8-byte Folded Reload
	.loc	0 240 59                        # source.c:240:59
	add	a0, a0, a1
	.loc	0 240 17 is_stmt 0              # source.c:240:17
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	.loc	0 251 13 is_stmt 1              # source.c:251:13
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	sd	a2, 40(sp)                      # 8-byte Folded Spill
	.loc	0 257 17                        # source.c:257:17
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	ld	a1, 160(sp)                     # 8-byte Folded Reload
	.loc	0 258 17                        # source.c:258:17
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	.loc	0 259 17                        # source.c:259:17
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	.loc	0 260 17                        # source.c:260:17
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	sd	a0, 48(sp)                      # 8-byte Folded Spill
	.loc	0 257 17                        # source.c:257:17
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 168(sp)                     # 8-byte Folded Reload
	.loc	0 258 17                        # source.c:258:17
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	.loc	0 259 17                        # source.c:259:17
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	.loc	0 260 17                        # source.c:260:17
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	.loc	0 270 11                        # source.c:270:11
	#APP
	vsetivli	zero, 16, e32, m1, tu, ma
	#NO_APP
	li	a1, 0
	sd	s7, 1024(sp)                    # 8-byte Folded Spill
	sd	a5, 792(sp)                     # 8-byte Folded Spill
	sd	s10, 744(sp)                    # 8-byte Folded Spill
	sd	s3, 720(sp)                     # 8-byte Folded Spill
	sd	t5, 704(sp)                     # 8-byte Folded Spill
	sd	s1, 696(sp)                     # 8-byte Folded Spill
	sd	a4, 688(sp)                     # 8-byte Folded Spill
.LBB0_14:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_18 Depth 3
                                        #         Child Loop BB0_19 Depth 4
	.loc	0 0 11 is_stmt 0                # source.c:0:11
	slli	a5, a1, 1
	sd	a1, 648(sp)                     # 8-byte Folded Spill
	.loc	0 274 13 is_stmt 1              # source.c:274:13
	bnez	a1, .LBB0_16
# %bb.15:                               #   in Loop: Header=BB0_14 Depth=2
	.loc	0 0 13 is_stmt 0                # source.c:0:13
	li	a0, 1
	j	.LBB0_17
.LBB0_16:                               #   in Loop: Header=BB0_14 Depth=2
	ld	a0, 640(sp)                     # 8-byte Folded Reload
	.loc	0 274 13                        # source.c:274:13
	and	a0, a0, a5
.LBB0_17:                               #   in Loop: Header=BB0_14 Depth=2
	.loc	0 0 13                          # source.c:0:13
	ld	a1, 672(sp)                     # 8-byte Folded Reload
	ld	a6, 664(sp)                     # 8-byte Folded Reload
	.loc	0 274 13 is_stmt 1              # source.c:274:13
	slli	t1, a0, 8
	addi	a0, a0, -1
	sd	a0, 800(sp)                     # 8-byte Folded Spill
	ld	s0, 656(sp)                     # 8-byte Folded Reload
.LBB0_18:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_14 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_19 Depth 4
	.loc	0 0 13 is_stmt 0                # source.c:0:13
	sd	a1, 848(sp)                     # 8-byte Folded Spill
	slli	a2, a1, 2
.Lpcrel_hi11:
	auipc	a0, %pcrel_hi(W)
	ld	a1, 816(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi11)
	sd	a0, 808(sp)                     # 8-byte Folded Spill
	add	a2, a2, a0
	add	t4, t4, a2
	sd	t4, 1208(sp)                    # 8-byte Folded Spill
	add	s4, s4, a2
	sd	s4, 1200(sp)                    # 8-byte Folded Spill
	lui	a0, 3
	add	a0, a0, a2
	sd	a0, 1192(sp)                    # 8-byte Folded Spill
	lui	a0, 4
	add	a0, a0, a2
	sd	a0, 1184(sp)                    # 8-byte Folded Spill
	lui	a0, 5
	add	a0, a0, a2
	sd	a0, 1176(sp)                    # 8-byte Folded Spill
	lui	a0, 6
	add	a0, a0, a2
	sd	a0, 1168(sp)                    # 8-byte Folded Spill
	lui	a0, 7
	add	a0, a0, a2
	sd	a0, 1160(sp)                    # 8-byte Folded Spill
	lui	a0, 8
	add	a0, a0, a2
	sd	a0, 1152(sp)                    # 8-byte Folded Spill
	lui	a0, 9
	add	a0, a0, a2
	sd	a0, 1144(sp)                    # 8-byte Folded Spill
	lui	a0, 10
	add	a0, a0, a2
	sd	a0, 1136(sp)                    # 8-byte Folded Spill
	lui	a0, 11
	add	a0, a0, a2
	sd	a0, 1128(sp)                    # 8-byte Folded Spill
	lui	a0, 12
	add	a0, a0, a2
	sd	a0, 1120(sp)                    # 8-byte Folded Spill
	lui	a0, 13
	add	a0, a0, a2
	sd	a0, 1112(sp)                    # 8-byte Folded Spill
	lui	a0, 14
	add	a0, a0, a2
	sd	a0, 1104(sp)                    # 8-byte Folded Spill
	lui	a0, 15
	add	a0, a0, a2
	sd	a0, 1096(sp)                    # 8-byte Folded Spill
	lui	a0, 16
	add	a0, a0, a2
	sd	a0, 1088(sp)                    # 8-byte Folded Spill
	lui	a0, 17
	add	a0, a0, a2
	sd	a0, 1080(sp)                    # 8-byte Folded Spill
	lui	a0, 18
	add	a0, a0, a2
	sd	a0, 1072(sp)                    # 8-byte Folded Spill
	lui	a0, 19
	add	a0, a0, a2
	sd	a0, 1064(sp)                    # 8-byte Folded Spill
	lui	s1, 20
	add	s1, s1, a2
	sd	s1, 1056(sp)                    # 8-byte Folded Spill
	lui	t4, 21
	add	t4, t4, a2
	sd	t4, 1048(sp)                    # 8-byte Folded Spill
	lui	t5, 22
	add	t5, t5, a2
	sd	t5, 1040(sp)                    # 8-byte Folded Spill
	lui	t6, 23
	add	t6, t6, a2
	sd	t6, 1016(sp)                    # 8-byte Folded Spill
	lui	a4, 24
	add	a4, a4, a2
	sd	a4, 1008(sp)                    # 8-byte Folded Spill
	lui	a3, 25
	add	a3, a3, a2
	sd	a3, 1000(sp)                    # 8-byte Folded Spill
	lui	s3, 26
	add	s3, s3, a2
	sd	s3, 992(sp)                     # 8-byte Folded Spill
	lui	s5, 27
	add	s5, s5, a2
	sd	s5, 984(sp)                     # 8-byte Folded Spill
	lui	s7, 28
	add	s7, s7, a2
	sd	s7, 976(sp)                     # 8-byte Folded Spill
	lui	s8, 29
	add	s8, s8, a2
	sd	s8, 968(sp)                     # 8-byte Folded Spill
	lui	s9, 30
	add	s9, s9, a2
	sd	s9, 960(sp)                     # 8-byte Folded Spill
	lui	s2, 31
	add	s2, s2, a2
	sd	s2, 952(sp)                     # 8-byte Folded Spill
	lui	s4, 32
	add	s4, s4, a2
	sd	s4, 944(sp)                     # 8-byte Folded Spill
	lui	s10, 33
	add	s10, s10, a2
	sd	s10, 936(sp)                    # 8-byte Folded Spill
	lui	s11, 34
	add	s11, s11, a2
	sd	s11, 928(sp)                    # 8-byte Folded Spill
	lui	ra, 35
	add	ra, ra, a2
	sd	ra, 920(sp)                     # 8-byte Folded Spill
	sd	s0, 872(sp)                     # 8-byte Folded Spill
	mv	a0, s0
	sd	a6, 856(sp)                     # 8-byte Folded Spill
	ld	a7, 800(sp)                     # 8-byte Folded Reload
	ld	t0, 792(sp)                     # 8-byte Folded Reload
	ld	s7, 784(sp)                     # 8-byte Folded Reload
	ld	s8, 776(sp)                     # 8-byte Folded Reload
	ld	s9, 768(sp)                     # 8-byte Folded Reload
	ld	s2, 760(sp)                     # 8-byte Folded Reload
	ld	s4, 752(sp)                     # 8-byte Folded Reload
	ld	s10, 744(sp)                    # 8-byte Folded Reload
	ld	s11, 736(sp)                    # 8-byte Folded Reload
	ld	ra, 728(sp)                     # 8-byte Folded Reload
	ld	t3, 720(sp)                     # 8-byte Folded Reload
	ld	s5, 712(sp)                     # 8-byte Folded Reload
	ld	t4, 704(sp)                     # 8-byte Folded Reload
	ld	t5, 696(sp)                     # 8-byte Folded Reload
	ld	t6, 688(sp)                     # 8-byte Folded Reload
	ld	a4, 680(sp)                     # 8-byte Folded Reload
.LBB0_19:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_14 Depth=2
                                        #       Parent Loop BB0_18 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 285 61 is_stmt 1              # source.c:285:61
	flw	fa5, 256(a1)
	mv	a3, a5
	.loc	0 288 23                        # source.c:288:23
	add	a5, t0, t1
	mv	s0, t2
	addi	t2, a5, 64
	.loc	0 285 21                        # source.c:285:21
	#APP
	vfmv.v.f	v0, fa5
	#NO_APP
	.loc	0 288 23                        # source.c:288:23
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	.loc	0 289 23                        # source.c:289:23
	#APP
	vlse32.v	v2, (a2), s6
	#NO_APP
	.loc	0 290 23                        # source.c:290:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 291 23                        # source.c:291:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 288 23                        # source.c:288:23
	#APP
	vle32.v	v1, (t2)
	#NO_APP
	mv	t2, s0
	addi	s0, a5, 128
	ld	s3, 1208(sp)                    # 8-byte Folded Reload
	.loc	0 289 23                        # source.c:289:23
	#APP
	vlse32.v	v2, (s3), s6
	#NO_APP
	.loc	0 290 23                        # source.c:290:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 291 23                        # source.c:291:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 288 23                        # source.c:288:23
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a5, 192
	ld	s1, 1200(sp)                    # 8-byte Folded Reload
	.loc	0 289 23                        # source.c:289:23
	#APP
	vlse32.v	v2, (s1), s6
	#NO_APP
	.loc	0 290 23                        # source.c:290:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 291 23                        # source.c:291:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 288 23                        # source.c:288:23
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	.loc	0 296 23                        # source.c:296:23
	addi	s0, a5, 256
	ld	s1, 1192(sp)                    # 8-byte Folded Reload
	.loc	0 289 23                        # source.c:289:23
	#APP
	vlse32.v	v2, (s1), s6
	#NO_APP
	.loc	0 290 23                        # source.c:290:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 291 23                        # source.c:291:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 296 23                        # source.c:296:23
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a5, 320
	ld	s1, 1184(sp)                    # 8-byte Folded Reload
	.loc	0 297 23                        # source.c:297:23
	#APP
	vlse32.v	v2, (s1), s6
	#NO_APP
	.loc	0 298 23                        # source.c:298:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 299 23                        # source.c:299:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 296 23                        # source.c:296:23
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a5, 384
	ld	s1, 1176(sp)                    # 8-byte Folded Reload
	.loc	0 297 23                        # source.c:297:23
	#APP
	vlse32.v	v2, (s1), s6
	#NO_APP
	.loc	0 298 23                        # source.c:298:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 299 23                        # source.c:299:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 296 23                        # source.c:296:23
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a5, 448
	ld	s1, 1168(sp)                    # 8-byte Folded Reload
	.loc	0 297 23                        # source.c:297:23
	#APP
	vlse32.v	v2, (s1), s6
	#NO_APP
	.loc	0 298 23                        # source.c:298:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 299 23                        # source.c:299:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 296 23                        # source.c:296:23
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	.loc	0 304 23                        # source.c:304:23
	addi	s0, a5, 512
	ld	s1, 1160(sp)                    # 8-byte Folded Reload
	.loc	0 297 23                        # source.c:297:23
	#APP
	vlse32.v	v2, (s1), s6
	#NO_APP
	.loc	0 298 23                        # source.c:298:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 299 23                        # source.c:299:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 304 23                        # source.c:304:23
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a5, 576
	ld	s1, 1152(sp)                    # 8-byte Folded Reload
	.loc	0 305 23                        # source.c:305:23
	#APP
	vlse32.v	v2, (s1), s6
	#NO_APP
	.loc	0 306 23                        # source.c:306:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 307 23                        # source.c:307:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 304 23                        # source.c:304:23
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a5, 640
	ld	s1, 1144(sp)                    # 8-byte Folded Reload
	.loc	0 305 23                        # source.c:305:23
	#APP
	vlse32.v	v2, (s1), s6
	#NO_APP
	.loc	0 306 23                        # source.c:306:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 307 23                        # source.c:307:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 304 23                        # source.c:304:23
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a5, 704
	ld	s1, 1136(sp)                    # 8-byte Folded Reload
	.loc	0 305 23                        # source.c:305:23
	#APP
	vlse32.v	v2, (s1), s6
	#NO_APP
	.loc	0 306 23                        # source.c:306:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 307 23                        # source.c:307:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 304 23                        # source.c:304:23
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	ld	s0, 1032(sp)                    # 8-byte Folded Reload
	.loc	0 312 23                        # source.c:312:23
	add	s0, s0, a5
	ld	s1, 1128(sp)                    # 8-byte Folded Reload
	.loc	0 305 23                        # source.c:305:23
	#APP
	vlse32.v	v2, (s1), s6
	#NO_APP
	.loc	0 306 23                        # source.c:306:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 307 23                        # source.c:307:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 312 23                        # source.c:312:23
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	ld	s0, 912(sp)                     # 8-byte Folded Reload
	add	s0, s0, a5
	ld	s1, 1120(sp)                    # 8-byte Folded Reload
	.loc	0 313 23                        # source.c:313:23
	#APP
	vlse32.v	v2, (s1), s6
	#NO_APP
	.loc	0 314 23                        # source.c:314:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 315 23                        # source.c:315:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 312 23                        # source.c:312:23
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	ld	s0, 904(sp)                     # 8-byte Folded Reload
	add	s0, s0, a5
	ld	s1, 1112(sp)                    # 8-byte Folded Reload
	.loc	0 313 23                        # source.c:313:23
	#APP
	vlse32.v	v2, (s1), s6
	#NO_APP
	.loc	0 314 23                        # source.c:314:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 315 23                        # source.c:315:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 312 23                        # source.c:312:23
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	ld	s0, 896(sp)                     # 8-byte Folded Reload
	add	s0, s0, a5
	ld	s1, 1104(sp)                    # 8-byte Folded Reload
	.loc	0 313 23                        # source.c:313:23
	#APP
	vlse32.v	v2, (s1), s6
	#NO_APP
	.loc	0 314 23                        # source.c:314:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 315 23                        # source.c:315:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 312 23                        # source.c:312:23
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	ld	s0, 832(sp)                     # 8-byte Folded Reload
	.loc	0 320 23                        # source.c:320:23
	add	s0, s0, a5
	ld	s1, 1096(sp)                    # 8-byte Folded Reload
	.loc	0 313 23                        # source.c:313:23
	#APP
	vlse32.v	v2, (s1), s6
	#NO_APP
	.loc	0 314 23                        # source.c:314:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 315 23                        # source.c:315:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 320 23                        # source.c:320:23
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	ld	s0, 888(sp)                     # 8-byte Folded Reload
	add	s0, s0, a5
	ld	s1, 1088(sp)                    # 8-byte Folded Reload
	.loc	0 321 23                        # source.c:321:23
	#APP
	vlse32.v	v2, (s1), s6
	#NO_APP
	.loc	0 322 23                        # source.c:322:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 323 23                        # source.c:323:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 320 23                        # source.c:320:23
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	ld	s0, 880(sp)                     # 8-byte Folded Reload
	add	s0, s0, a5
	ld	s1, 1080(sp)                    # 8-byte Folded Reload
	.loc	0 321 23                        # source.c:321:23
	#APP
	vlse32.v	v2, (s1), s6
	#NO_APP
	.loc	0 322 23                        # source.c:322:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 323 23                        # source.c:323:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 320 23                        # source.c:320:23
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	add	s0, a5, s7
	ld	s1, 1072(sp)                    # 8-byte Folded Reload
	.loc	0 321 23                        # source.c:321:23
	#APP
	vlse32.v	v2, (s1), s6
	#NO_APP
	.loc	0 322 23                        # source.c:322:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 323 23                        # source.c:323:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 320 23                        # source.c:320:23
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	ld	s0, 840(sp)                     # 8-byte Folded Reload
	.loc	0 328 23                        # source.c:328:23
	add	s0, s0, a5
	ld	s1, 1064(sp)                    # 8-byte Folded Reload
	.loc	0 321 23                        # source.c:321:23
	#APP
	vlse32.v	v2, (s1), s6
	#NO_APP
	.loc	0 322 23                        # source.c:322:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 323 23                        # source.c:323:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 328 23                        # source.c:328:23
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	add	s0, a5, t2
	ld	s1, 1056(sp)                    # 8-byte Folded Reload
	.loc	0 329 23                        # source.c:329:23
	#APP
	vlse32.v	v2, (s1), s6
	#NO_APP
	.loc	0 330 23                        # source.c:330:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 331 23                        # source.c:331:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 328 23                        # source.c:328:23
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	add	s0, a5, s8
	ld	s1, 1048(sp)                    # 8-byte Folded Reload
	.loc	0 329 23                        # source.c:329:23
	#APP
	vlse32.v	v2, (s1), s6
	#NO_APP
	.loc	0 330 23                        # source.c:330:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 331 23                        # source.c:331:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 328 23                        # source.c:328:23
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	add	s0, a5, s9
	ld	s1, 1040(sp)                    # 8-byte Folded Reload
	.loc	0 329 23                        # source.c:329:23
	#APP
	vlse32.v	v2, (s1), s6
	#NO_APP
	.loc	0 330 23                        # source.c:330:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 331 23                        # source.c:331:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 328 23                        # source.c:328:23
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	ld	s0, 1024(sp)                    # 8-byte Folded Reload
	.loc	0 336 23                        # source.c:336:23
	add	s0, s0, a5
	ld	s1, 1016(sp)                    # 8-byte Folded Reload
	.loc	0 329 23                        # source.c:329:23
	#APP
	vlse32.v	v2, (s1), s6
	#NO_APP
	.loc	0 330 23                        # source.c:330:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 331 23                        # source.c:331:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 336 23                        # source.c:336:23
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	add	s0, a5, s2
	ld	s1, 1008(sp)                    # 8-byte Folded Reload
	.loc	0 337 23                        # source.c:337:23
	#APP
	vlse32.v	v2, (s1), s6
	#NO_APP
	.loc	0 338 23                        # source.c:338:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 339 23                        # source.c:339:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 336 23                        # source.c:336:23
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	add	s0, a5, s4
	ld	s1, 1000(sp)                    # 8-byte Folded Reload
	.loc	0 337 23                        # source.c:337:23
	#APP
	vlse32.v	v2, (s1), s6
	#NO_APP
	.loc	0 338 23                        # source.c:338:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 339 23                        # source.c:339:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 336 23                        # source.c:336:23
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	add	s0, a5, s10
	ld	s1, 992(sp)                     # 8-byte Folded Reload
	.loc	0 337 23                        # source.c:337:23
	#APP
	vlse32.v	v2, (s1), s6
	#NO_APP
	.loc	0 338 23                        # source.c:338:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 339 23                        # source.c:339:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 336 23                        # source.c:336:23
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	.loc	0 344 23                        # source.c:344:23
	add	s0, a5, s11
	ld	s1, 984(sp)                     # 8-byte Folded Reload
	.loc	0 337 23                        # source.c:337:23
	#APP
	vlse32.v	v2, (s1), s6
	#NO_APP
	.loc	0 338 23                        # source.c:338:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 339 23                        # source.c:339:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 344 23                        # source.c:344:23
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	add	s0, a5, ra
	ld	s1, 976(sp)                     # 8-byte Folded Reload
	.loc	0 345 23                        # source.c:345:23
	#APP
	vlse32.v	v2, (s1), s6
	#NO_APP
	.loc	0 346 23                        # source.c:346:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 347 23                        # source.c:347:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 344 23                        # source.c:344:23
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	add	s0, a5, t3
	ld	s1, 968(sp)                     # 8-byte Folded Reload
	.loc	0 345 23                        # source.c:345:23
	#APP
	vlse32.v	v2, (s1), s6
	#NO_APP
	.loc	0 346 23                        # source.c:346:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 347 23                        # source.c:347:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 344 23                        # source.c:344:23
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	add	s0, a5, s5
	ld	s1, 960(sp)                     # 8-byte Folded Reload
	.loc	0 345 23                        # source.c:345:23
	#APP
	vlse32.v	v2, (s1), s6
	#NO_APP
	.loc	0 346 23                        # source.c:346:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 347 23                        # source.c:347:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 344 23                        # source.c:344:23
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	.loc	0 352 23                        # source.c:352:23
	add	s0, a5, t4
	ld	s1, 952(sp)                     # 8-byte Folded Reload
	.loc	0 345 23                        # source.c:345:23
	#APP
	vlse32.v	v2, (s1), s6
	#NO_APP
	.loc	0 346 23                        # source.c:346:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 347 23                        # source.c:347:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 352 23                        # source.c:352:23
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	add	s0, a5, t5
	ld	s1, 944(sp)                     # 8-byte Folded Reload
	.loc	0 353 23                        # source.c:353:23
	#APP
	vlse32.v	v2, (s1), s6
	#NO_APP
	.loc	0 354 23                        # source.c:354:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 355 23                        # source.c:355:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 352 23                        # source.c:352:23
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	add	s0, a5, t6
	ld	s1, 936(sp)                     # 8-byte Folded Reload
	.loc	0 353 23                        # source.c:353:23
	#APP
	vlse32.v	v2, (s1), s6
	#NO_APP
	.loc	0 354 23                        # source.c:354:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 355 23                        # source.c:355:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 352 23                        # source.c:352:23
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	add	a5, a5, a4
	ld	s0, 928(sp)                     # 8-byte Folded Reload
	.loc	0 353 23                        # source.c:353:23
	#APP
	vlse32.v	v2, (s0), s6
	#NO_APP
	.loc	0 354 23                        # source.c:354:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 355 23                        # source.c:355:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 352 23                        # source.c:352:23
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	ld	a5, 920(sp)                     # 8-byte Folded Reload
	.loc	0 353 23                        # source.c:353:23
	#APP
	vlse32.v	v2, (a5), s6
	#NO_APP
	.loc	0 354 23                        # source.c:354:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 355 23                        # source.c:355:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 358 21                        # source.c:358:21
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	add	a5, a6, t1
	fsw	fa5, 0(a5)
	.loc	0 359 21                        # source.c:359:21
	#APP
	vfmax.vf	v0, v0, fs0
	#NO_APP
	.loc	0 360 21                        # source.c:360:21
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	add	a5, a0, t1
	fsw	fa5, 0(a5)
	mv	a5, a3
	.loc	0 362 30                        # source.c:362:30
	flw	fa4, 512(a1)
	.loc	0 277 46                        # source.c:277:46
	addi	t0, t0, 256
	addi	a7, a7, 1
	addi	a6, a6, 256
	.loc	0 362 30                        # source.c:362:30
	fadd.s	fa5, fa5, fa4
	fsw	fa5, 512(a1)
	.loc	0 277 46                        # source.c:277:46
	addi	a0, a0, 256
	.loc	0 277 17 is_stmt 0              # source.c:277:17
	bgeu	a3, a7, .LBB0_19
# %bb.20:                               #   in Loop: Header=BB0_18 Depth=3
	.loc	0 0 17                          # source.c:0:17
	ld	a1, 848(sp)                     # 8-byte Folded Reload
	.loc	0 274 58 is_stmt 1              # source.c:274:58
	addi	a1, a1, 1
	ld	a6, 856(sp)                     # 8-byte Folded Reload
	.loc	0 274 13 is_stmt 0              # source.c:274:13
	addi	a6, a6, 4
	ld	s0, 872(sp)                     # 8-byte Folded Reload
	addi	s0, s0, 4
	lui	t4, 1
	lui	s4, 2
	ld	a0, 824(sp)                     # 8-byte Folded Reload
	bne	a1, a0, .LBB0_18
# %bb.21:                               #   in Loop: Header=BB0_14 Depth=2
	.loc	0 0 13                          # source.c:0:13
	ld	a1, 648(sp)                     # 8-byte Folded Reload
	.loc	0 271 27 is_stmt 1              # source.c:271:27
	addi	a1, a1, 1
	.loc	0 271 9 is_stmt 0               # source.c:271:9
	li	a0, 8
	ld	s7, 1032(sp)                    # 8-byte Folded Reload
	ld	a3, 1024(sp)                    # 8-byte Folded Reload
	bne	a1, a0, .LBB0_14
# %bb.22:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 375 11 is_stmt 1              # source.c:375:11
	#APP
	vsetivli	zero, 16, e32, m1, tu, ma
	#NO_APP
	li	a1, 0
.LBB0_23:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_27 Depth 3
                                        #         Child Loop BB0_28 Depth 4
                                        #           Child Loop BB0_29 Depth 5
	.loc	0 0 11 is_stmt 0                # source.c:0:11
	slli	a2, a1, 1
	sd	a1, 792(sp)                     # 8-byte Folded Spill
	.loc	0 379 13 is_stmt 1              # source.c:379:13
	bnez	a1, .LBB0_25
# %bb.24:                               #   in Loop: Header=BB0_23 Depth=2
	.loc	0 0 13 is_stmt 0                # source.c:0:13
	li	s5, 1
	j	.LBB0_26
.LBB0_25:                               #   in Loop: Header=BB0_23 Depth=2
	ld	a0, 640(sp)                     # 8-byte Folded Reload
	.loc	0 379 13                        # source.c:379:13
	and	s5, a2, a0
.LBB0_26:                               #   in Loop: Header=BB0_23 Depth=2
	.loc	0 0 13                          # source.c:0:13
	ld	a4, 672(sp)                     # 8-byte Folded Reload
	ld	a5, 664(sp)                     # 8-byte Folded Reload
	.loc	0 379 13 is_stmt 1              # source.c:379:13
	slli	a0, s5, 9
	slli	a1, s5, 12
.Lpcrel_hi12:
	auipc	s1, %pcrel_hi(I)
	add	a0, a0, a1
	addi	s1, s1, %pcrel_lo(.Lpcrel_hi12)
	add	ra, a5, a1
	sd	s1, 760(sp)                     # 8-byte Folded Spill
	add	a0, a0, s1
	sd	a0, 800(sp)                     # 8-byte Folded Spill
	ld	a0, 656(sp)                     # 8-byte Folded Reload
	add	s11, a0, a1
	sd	a2, 888(sp)                     # 8-byte Folded Spill
	sd	s5, 848(sp)                     # 8-byte Folded Spill
.LBB0_27:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_23 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_28 Depth 4
                                        #           Child Loop BB0_29 Depth 5
	.loc	0 0 13 is_stmt 0                # source.c:0:13
	sd	a4, 856(sp)                     # 8-byte Folded Spill
	slli	a0, a4, 2
	ld	s1, 816(sp)                     # 8-byte Folded Reload
	add	s1, s1, a0
	ld	a1, 808(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	add	t4, t4, a1
	sd	t4, 1200(sp)                    # 8-byte Folded Spill
	add	s0, a1, s4
	sd	s0, 1192(sp)                    # 8-byte Folded Spill
	lui	a0, 3
	add	a0, a0, a1
	sd	a0, 1184(sp)                    # 8-byte Folded Spill
	lui	a0, 4
	add	a0, a0, a1
	sd	a0, 1176(sp)                    # 8-byte Folded Spill
	lui	a0, 5
	add	a0, a0, a1
	sd	a0, 1168(sp)                    # 8-byte Folded Spill
	lui	a0, 6
	add	a0, a0, a1
	sd	a0, 1160(sp)                    # 8-byte Folded Spill
	lui	a0, 7
	add	a0, a0, a1
	sd	a0, 1152(sp)                    # 8-byte Folded Spill
	lui	a0, 8
	add	a0, a0, a1
	sd	a0, 1144(sp)                    # 8-byte Folded Spill
	lui	a0, 9
	add	a0, a0, a1
	sd	a0, 1136(sp)                    # 8-byte Folded Spill
	lui	a0, 10
	add	a0, a0, a1
	sd	a0, 1128(sp)                    # 8-byte Folded Spill
	lui	a0, 11
	add	a0, a0, a1
	sd	a0, 1120(sp)                    # 8-byte Folded Spill
	lui	a0, 12
	add	a0, a0, a1
	sd	a0, 1112(sp)                    # 8-byte Folded Spill
	lui	a0, 13
	add	a0, a0, a1
	sd	a0, 1104(sp)                    # 8-byte Folded Spill
	lui	a0, 14
	add	a0, a0, a1
	sd	a0, 1096(sp)                    # 8-byte Folded Spill
	lui	a0, 15
	add	a0, a0, a1
	sd	a0, 1088(sp)                    # 8-byte Folded Spill
	lui	a0, 16
	add	a0, a0, a1
	sd	a0, 1080(sp)                    # 8-byte Folded Spill
	lui	a0, 17
	add	a0, a0, a1
	sd	a0, 1072(sp)                    # 8-byte Folded Spill
	lui	a0, 18
	add	a0, a0, a1
	sd	a0, 1064(sp)                    # 8-byte Folded Spill
	lui	a0, 19
	add	a0, a0, a1
	sd	a0, 1056(sp)                    # 8-byte Folded Spill
	lui	a0, 20
	add	a0, a0, a1
	sd	a0, 1048(sp)                    # 8-byte Folded Spill
	lui	a4, 21
	add	a4, a4, a1
	sd	a4, 1008(sp)                    # 8-byte Folded Spill
	lui	a5, 22
	add	a5, a5, a1
	sd	a5, 1000(sp)                    # 8-byte Folded Spill
	lui	a6, 23
	add	a6, a6, a1
	sd	a6, 992(sp)                     # 8-byte Folded Spill
	lui	a7, 24
	add	a7, a7, a1
	sd	a7, 984(sp)                     # 8-byte Folded Spill
	lui	t0, 25
	add	t0, t0, a1
	sd	t0, 976(sp)                     # 8-byte Folded Spill
	lui	t1, 26
	add	t1, t1, a1
	sd	t1, 968(sp)                     # 8-byte Folded Spill
	lui	t2, 27
	add	t2, t2, a1
	sd	t2, 960(sp)                     # 8-byte Folded Spill
	lui	t3, 28
	add	t3, t3, a1
	sd	t3, 952(sp)                     # 8-byte Folded Spill
	lui	t4, 29
	add	t4, t4, a1
	sd	t4, 944(sp)                     # 8-byte Folded Spill
	lui	t5, 30
	add	t5, t5, a1
	sd	t5, 936(sp)                     # 8-byte Folded Spill
	lui	t6, 31
	add	t6, t6, a1
	sd	t6, 928(sp)                     # 8-byte Folded Spill
	lui	s0, 32
	add	s0, s0, a1
	sd	s0, 920(sp)                     # 8-byte Folded Spill
	lui	s2, 33
	add	s2, s2, a1
	sd	s2, 912(sp)                     # 8-byte Folded Spill
	lui	s3, 34
	add	s3, s3, a1
	sd	s3, 904(sp)                     # 8-byte Folded Spill
	lui	s4, 35
	sd	a1, 1208(sp)                    # 8-byte Folded Spill
	add	a1, a1, s4
	sd	a1, 896(sp)                     # 8-byte Folded Spill
	sd	s11, 872(sp)                    # 8-byte Folded Spill
	sd	ra, 880(sp)                     # 8-byte Folded Spill
	ld	s10, 800(sp)                    # 8-byte Folded Reload
.LBB0_28:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_23 Depth=2
                                        #       Parent Loop BB0_27 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_29 Depth 5
	li	a0, 0
	sd	s5, 1016(sp)                    # 8-byte Folded Spill
	.loc	0 382 67 is_stmt 1              # source.c:382:67
	addi	a1, s5, 1
	sd	a1, 1040(sp)                    # 8-byte Folded Spill
	.loc	0 385 21                        # source.c:385:21
	add	s8, s10, a3
	add	s9, s10, s7
	ld	t2, 1008(sp)                    # 8-byte Folded Reload
	ld	t3, 1000(sp)                    # 8-byte Folded Reload
	ld	t4, 992(sp)                     # 8-byte Folded Reload
	ld	t5, 984(sp)                     # 8-byte Folded Reload
	ld	t6, 976(sp)                     # 8-byte Folded Reload
	ld	s0, 968(sp)                     # 8-byte Folded Reload
	ld	s2, 960(sp)                     # 8-byte Folded Reload
	ld	s3, 952(sp)                     # 8-byte Folded Reload
	ld	s4, 944(sp)                     # 8-byte Folded Reload
	ld	a4, 936(sp)                     # 8-byte Folded Reload
	ld	a5, 928(sp)                     # 8-byte Folded Reload
	ld	a6, 920(sp)                     # 8-byte Folded Reload
	ld	a7, 912(sp)                     # 8-byte Folded Reload
	ld	t0, 904(sp)                     # 8-byte Folded Reload
	ld	t1, 896(sp)                     # 8-byte Folded Reload
.LBB0_29:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_23 Depth=2
                                        #       Parent Loop BB0_27 Depth=3
                                        #         Parent Loop BB0_28 Depth=4
                                        # =>        This Inner Loop Header: Depth=5
	.loc	0 393 65                        # source.c:393:65
	flw	fa5, 256(s1)
	.loc	0 396 27                        # source.c:396:27
	add	s5, s10, a0
	.loc	0 420 27                        # source.c:420:27
	add	s7, s9, a0
	.loc	0 396 27                        # source.c:396:27
	addi	a1, s5, 64
	.loc	0 393 25                        # source.c:393:25
	#APP
	vfmv.v.f	v0, fa5
	#NO_APP
	.loc	0 396 27                        # source.c:396:27
	#APP
	vle32.v	v1, (s5)
	#NO_APP
	ld	a2, 1208(sp)                    # 8-byte Folded Reload
	.loc	0 397 27                        # source.c:397:27
	#APP
	vlse32.v	v2, (a2), s6
	#NO_APP
	.loc	0 398 27                        # source.c:398:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 399 27                        # source.c:399:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 396 27                        # source.c:396:27
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s5, 128
	ld	a2, 1200(sp)                    # 8-byte Folded Reload
	.loc	0 397 27                        # source.c:397:27
	#APP
	vlse32.v	v2, (a2), s6
	#NO_APP
	.loc	0 398 27                        # source.c:398:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 399 27                        # source.c:399:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 396 27                        # source.c:396:27
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s5, 192
	ld	a2, 1192(sp)                    # 8-byte Folded Reload
	.loc	0 397 27                        # source.c:397:27
	#APP
	vlse32.v	v2, (a2), s6
	#NO_APP
	.loc	0 398 27                        # source.c:398:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 399 27                        # source.c:399:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 396 27                        # source.c:396:27
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 404 27                        # source.c:404:27
	addi	a1, s5, 256
	ld	a2, 1184(sp)                    # 8-byte Folded Reload
	.loc	0 397 27                        # source.c:397:27
	#APP
	vlse32.v	v2, (a2), s6
	#NO_APP
	.loc	0 398 27                        # source.c:398:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 399 27                        # source.c:399:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 404 27                        # source.c:404:27
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s5, 320
	ld	a2, 1176(sp)                    # 8-byte Folded Reload
	.loc	0 405 27                        # source.c:405:27
	#APP
	vlse32.v	v2, (a2), s6
	#NO_APP
	.loc	0 406 27                        # source.c:406:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 407 27                        # source.c:407:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 404 27                        # source.c:404:27
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s5, 384
	ld	a2, 1168(sp)                    # 8-byte Folded Reload
	.loc	0 405 27                        # source.c:405:27
	#APP
	vlse32.v	v2, (a2), s6
	#NO_APP
	.loc	0 406 27                        # source.c:406:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 407 27                        # source.c:407:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 404 27                        # source.c:404:27
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s5, 448
	ld	a2, 1160(sp)                    # 8-byte Folded Reload
	.loc	0 405 27                        # source.c:405:27
	#APP
	vlse32.v	v2, (a2), s6
	#NO_APP
	.loc	0 406 27                        # source.c:406:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 407 27                        # source.c:407:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 404 27                        # source.c:404:27
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 412 27                        # source.c:412:27
	addi	a1, s5, 512
	ld	a2, 1152(sp)                    # 8-byte Folded Reload
	.loc	0 405 27                        # source.c:405:27
	#APP
	vlse32.v	v2, (a2), s6
	#NO_APP
	.loc	0 406 27                        # source.c:406:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 407 27                        # source.c:407:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 412 27                        # source.c:412:27
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s5, 576
	ld	a2, 1144(sp)                    # 8-byte Folded Reload
	.loc	0 413 27                        # source.c:413:27
	#APP
	vlse32.v	v2, (a2), s6
	#NO_APP
	.loc	0 414 27                        # source.c:414:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 415 27                        # source.c:415:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 412 27                        # source.c:412:27
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s5, 640
	ld	a2, 1136(sp)                    # 8-byte Folded Reload
	.loc	0 413 27                        # source.c:413:27
	#APP
	vlse32.v	v2, (a2), s6
	#NO_APP
	.loc	0 414 27                        # source.c:414:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 415 27                        # source.c:415:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 412 27                        # source.c:412:27
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 385 37                        # source.c:385:37
	addi	a2, a0, 256
	.loc	0 412 27                        # source.c:412:27
	addi	a1, s5, 704
	ld	a3, 1128(sp)                    # 8-byte Folded Reload
	.loc	0 413 27                        # source.c:413:27
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 414 27                        # source.c:414:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 415 27                        # source.c:415:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 412 27                        # source.c:412:27
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 420 27                        # source.c:420:27
	addi	a1, s7, 64
	ld	a3, 1120(sp)                    # 8-byte Folded Reload
	.loc	0 413 27                        # source.c:413:27
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 414 27                        # source.c:414:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 415 27                        # source.c:415:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 420 27                        # source.c:420:27
	#APP
	vle32.v	v1, (s7)
	#NO_APP
	ld	a3, 1112(sp)                    # 8-byte Folded Reload
	.loc	0 421 27                        # source.c:421:27
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 422 27                        # source.c:422:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 423 27                        # source.c:423:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 420 27                        # source.c:420:27
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s7, 128
	ld	a3, 1104(sp)                    # 8-byte Folded Reload
	.loc	0 421 27                        # source.c:421:27
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 422 27                        # source.c:422:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 423 27                        # source.c:423:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 420 27                        # source.c:420:27
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s7, 192
	ld	a3, 1096(sp)                    # 8-byte Folded Reload
	.loc	0 421 27                        # source.c:421:27
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 422 27                        # source.c:422:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 423 27                        # source.c:423:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 420 27                        # source.c:420:27
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 428 27                        # source.c:428:27
	add	a1, a2, s9
	ld	a3, 1088(sp)                    # 8-byte Folded Reload
	.loc	0 421 27                        # source.c:421:27
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 422 27                        # source.c:422:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 423 27                        # source.c:423:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 428 27                        # source.c:428:27
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s7, 320
	ld	a3, 1080(sp)                    # 8-byte Folded Reload
	.loc	0 429 27                        # source.c:429:27
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 430 27                        # source.c:430:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 431 27                        # source.c:431:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 428 27                        # source.c:428:27
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s7, 384
	ld	a3, 1072(sp)                    # 8-byte Folded Reload
	.loc	0 429 27                        # source.c:429:27
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 430 27                        # source.c:430:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 431 27                        # source.c:431:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 428 27                        # source.c:428:27
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s7, 448
	ld	a3, 1064(sp)                    # 8-byte Folded Reload
	.loc	0 429 27                        # source.c:429:27
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 430 27                        # source.c:430:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 431 27                        # source.c:431:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 428 27                        # source.c:428:27
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 436 27                        # source.c:436:27
	addi	a1, s7, 512
	ld	a3, 1056(sp)                    # 8-byte Folded Reload
	.loc	0 429 27                        # source.c:429:27
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 430 27                        # source.c:430:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 431 27                        # source.c:431:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 436 27                        # source.c:436:27
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s7, 576
	ld	a3, 1048(sp)                    # 8-byte Folded Reload
	.loc	0 437 27                        # source.c:437:27
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 438 27                        # source.c:438:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 439 27                        # source.c:439:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 436 27                        # source.c:436:27
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s7, 640
	.loc	0 437 27                        # source.c:437:27
	#APP
	vlse32.v	v2, (t2), s6
	#NO_APP
	.loc	0 438 27                        # source.c:438:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 439 27                        # source.c:439:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 436 27                        # source.c:436:27
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 444 27                        # source.c:444:27
	add	a1, s8, a0
	.loc	0 436 27                        # source.c:436:27
	addi	a3, s7, 704
	.loc	0 437 27                        # source.c:437:27
	#APP
	vlse32.v	v2, (t3), s6
	#NO_APP
	.loc	0 438 27                        # source.c:438:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 439 27                        # source.c:439:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 436 27                        # source.c:436:27
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 444 27                        # source.c:444:27
	addi	a3, a1, 64
	.loc	0 437 27                        # source.c:437:27
	#APP
	vlse32.v	v2, (t4), s6
	#NO_APP
	.loc	0 438 27                        # source.c:438:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 439 27                        # source.c:439:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 444 27                        # source.c:444:27
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 445 27                        # source.c:445:27
	#APP
	vlse32.v	v2, (t5), s6
	#NO_APP
	.loc	0 446 27                        # source.c:446:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 447 27                        # source.c:447:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 444 27                        # source.c:444:27
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a3, a1, 128
	.loc	0 445 27                        # source.c:445:27
	#APP
	vlse32.v	v2, (t6), s6
	#NO_APP
	.loc	0 446 27                        # source.c:446:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 447 27                        # source.c:447:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 444 27                        # source.c:444:27
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a3, a1, 192
	.loc	0 445 27                        # source.c:445:27
	#APP
	vlse32.v	v2, (s0), s6
	#NO_APP
	.loc	0 446 27                        # source.c:446:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 447 27                        # source.c:447:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 444 27                        # source.c:444:27
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 452 27                        # source.c:452:27
	add	a3, a2, s8
	.loc	0 445 27                        # source.c:445:27
	#APP
	vlse32.v	v2, (s2), s6
	#NO_APP
	.loc	0 446 27                        # source.c:446:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 447 27                        # source.c:447:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 452 27                        # source.c:452:27
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a3, a1, 320
	.loc	0 453 27                        # source.c:453:27
	#APP
	vlse32.v	v2, (s3), s6
	#NO_APP
	.loc	0 454 27                        # source.c:454:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 455 27                        # source.c:455:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 452 27                        # source.c:452:27
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a3, a1, 384
	.loc	0 453 27                        # source.c:453:27
	#APP
	vlse32.v	v2, (s4), s6
	#NO_APP
	.loc	0 454 27                        # source.c:454:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 455 27                        # source.c:455:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 452 27                        # source.c:452:27
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a3, a1, 448
	.loc	0 453 27                        # source.c:453:27
	#APP
	vlse32.v	v2, (a4), s6
	#NO_APP
	.loc	0 454 27                        # source.c:454:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 455 27                        # source.c:455:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 452 27                        # source.c:452:27
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 460 27                        # source.c:460:27
	addi	a3, a1, 512
	.loc	0 453 27                        # source.c:453:27
	#APP
	vlse32.v	v2, (a5), s6
	#NO_APP
	.loc	0 454 27                        # source.c:454:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 455 27                        # source.c:455:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 460 27                        # source.c:460:27
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a3, a1, 576
	.loc	0 461 27                        # source.c:461:27
	#APP
	vlse32.v	v2, (a6), s6
	#NO_APP
	.loc	0 462 27                        # source.c:462:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 463 27                        # source.c:463:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 460 27                        # source.c:460:27
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a3, a1, 640
	.loc	0 461 27                        # source.c:461:27
	#APP
	vlse32.v	v2, (a7), s6
	#NO_APP
	.loc	0 462 27                        # source.c:462:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 463 27                        # source.c:463:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 460 27                        # source.c:460:27
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 461 27                        # source.c:461:27
	#APP
	vlse32.v	v2, (t0), s6
	#NO_APP
	.loc	0 462 27                        # source.c:462:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 463 27                        # source.c:463:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 460 27                        # source.c:460:27
	addi	a1, a1, 704
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 461 27                        # source.c:461:27
	#APP
	vlse32.v	v2, (t1), s6
	#NO_APP
	.loc	0 462 27                        # source.c:462:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 463 27                        # source.c:463:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 466 25                        # source.c:466:25
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	add	a1, ra, a0
	fsw	fa5, 0(a1)
	.loc	0 467 25                        # source.c:467:25
	#APP
	vfmax.vf	v0, v0, fs0
	#NO_APP
	.loc	0 468 25                        # source.c:468:25
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	.loc	0 470 34                        # source.c:470:34
	flw	fa4, 512(s1)
	.loc	0 468 25                        # source.c:468:25
	add	a0, a0, s11
	fsw	fa5, 0(a0)
	.loc	0 470 34                        # source.c:470:34
	fadd.s	fa5, fa5, fa4
	fsw	fa5, 512(s1)
	mv	a0, a2
	.loc	0 385 21                        # source.c:385:21
	lui	a1, 1
	bne	a2, a1, .LBB0_29
# %bb.30:                               #   in Loop: Header=BB0_28 Depth=4
	.loc	0 0 21 is_stmt 0                # source.c:0:21
	lui	a0, 1
	.loc	0 382 17 is_stmt 1              # source.c:382:17
	add	ra, ra, a0
	add	s11, s11, a0
	mv	s10, s9
	ld	s7, 1032(sp)                    # 8-byte Folded Reload
	ld	a3, 1024(sp)                    # 8-byte Folded Reload
	ld	a2, 888(sp)                     # 8-byte Folded Reload
	ld	s5, 1040(sp)                    # 8-byte Folded Reload
	ld	a0, 1016(sp)                    # 8-byte Folded Reload
	bgeu	a2, a0, .LBB0_28
# %bb.31:                               #   in Loop: Header=BB0_27 Depth=3
	.loc	0 0 17 is_stmt 0                # source.c:0:17
	ld	a4, 856(sp)                     # 8-byte Folded Reload
	.loc	0 379 58 is_stmt 1              # source.c:379:58
	addi	a4, a4, 1
	ld	ra, 880(sp)                     # 8-byte Folded Reload
	.loc	0 379 13 is_stmt 0              # source.c:379:13
	addi	ra, ra, 4
	ld	s11, 872(sp)                    # 8-byte Folded Reload
	addi	s11, s11, 4
	lui	t4, 1
	lui	s4, 2
	ld	a0, 824(sp)                     # 8-byte Folded Reload
	ld	s5, 848(sp)                     # 8-byte Folded Reload
	bne	a4, a0, .LBB0_27
# %bb.32:                               #   in Loop: Header=BB0_23 Depth=2
	.loc	0 0 13                          # source.c:0:13
	ld	a1, 792(sp)                     # 8-byte Folded Reload
	.loc	0 376 27 is_stmt 1              # source.c:376:27
	addi	a1, a1, 1
	.loc	0 376 9 is_stmt 0               # source.c:376:9
	li	a0, 8
	bne	a1, a0, .LBB0_23
# %bb.33:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 486 11 is_stmt 1              # source.c:486:11
	#APP
	vsetivli	zero, 16, e32, m1, tu, ma
	#NO_APP
	li	a1, 0
.LBB0_34:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_38 Depth 3
                                        #         Child Loop BB0_39 Depth 4
                                        #           Child Loop BB0_40 Depth 5
                                        #             Child Loop BB0_41 Depth 6
	.loc	0 0 11 is_stmt 0                # source.c:0:11
	slli	t0, a1, 1
	sd	a1, 752(sp)                     # 8-byte Folded Spill
	.loc	0 490 13 is_stmt 1              # source.c:490:13
	bnez	a1, .LBB0_36
# %bb.35:                               #   in Loop: Header=BB0_34 Depth=2
	.loc	0 0 13 is_stmt 0                # source.c:0:13
	li	t1, 1
	j	.LBB0_37
.LBB0_36:                               #   in Loop: Header=BB0_34 Depth=2
	ld	a0, 640(sp)                     # 8-byte Folded Reload
	.loc	0 490 13                        # source.c:490:13
	and	t1, t0, a0
.LBB0_37:                               #   in Loop: Header=BB0_34 Depth=2
	.loc	0 0 13                          # source.c:0:13
	ld	a2, 672(sp)                     # 8-byte Folded Reload
	ld	a4, 664(sp)                     # 8-byte Folded Reload
	lui	a0, 20
	addiw	a1, a0, 1024
	.loc	0 490 13 is_stmt 1              # source.c:490:13
	slli	a0, t1, 16
	sd	a1, 848(sp)                     # 8-byte Folded Spill
	mul	a1, t1, a1
	add	t2, a4, a0
	ld	a4, 760(sp)                     # 8-byte Folded Reload
	add	a1, a1, a4
	sd	a1, 768(sp)                     # 8-byte Folded Spill
	ld	a1, 656(sp)                     # 8-byte Folded Reload
	add	t3, a1, a0
	sd	t0, 856(sp)                     # 8-byte Folded Spill
	sd	t1, 776(sp)                     # 8-byte Folded Spill
.LBB0_38:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_34 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_39 Depth 4
                                        #           Child Loop BB0_40 Depth 5
                                        #             Child Loop BB0_41 Depth 6
	.loc	0 0 13 is_stmt 0                # source.c:0:13
	sd	a2, 784(sp)                     # 8-byte Folded Spill
	slli	a1, a2, 2
	ld	a0, 816(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	ld	a2, 808(sp)                     # 8-byte Folded Reload
	add	t5, a2, a1
	add	t4, t4, t5
	sd	t4, 1200(sp)                    # 8-byte Folded Spill
	add	s0, t5, s4
	sd	s0, 1192(sp)                    # 8-byte Folded Spill
	lui	a1, 3
	add	a1, a1, t5
	sd	a1, 1184(sp)                    # 8-byte Folded Spill
	lui	a1, 4
	add	a1, a1, t5
	sd	a1, 1176(sp)                    # 8-byte Folded Spill
	lui	a1, 5
	add	a1, a1, t5
	sd	a1, 1168(sp)                    # 8-byte Folded Spill
	lui	a1, 6
	add	a1, a1, t5
	sd	a1, 1160(sp)                    # 8-byte Folded Spill
	lui	a1, 7
	add	a1, a1, t5
	sd	a1, 1152(sp)                    # 8-byte Folded Spill
	lui	a1, 8
	add	a1, a1, t5
	sd	a1, 1144(sp)                    # 8-byte Folded Spill
	lui	a1, 9
	add	a1, a1, t5
	sd	a1, 1136(sp)                    # 8-byte Folded Spill
	lui	a1, 10
	add	a1, a1, t5
	sd	a1, 1128(sp)                    # 8-byte Folded Spill
	lui	a1, 11
	add	a1, a1, t5
	sd	a1, 1120(sp)                    # 8-byte Folded Spill
	lui	a1, 12
	add	a1, a1, t5
	sd	a1, 1112(sp)                    # 8-byte Folded Spill
	lui	a1, 13
	add	a1, a1, t5
	sd	a1, 1104(sp)                    # 8-byte Folded Spill
	lui	a1, 14
	add	a1, a1, t5
	sd	a1, 1096(sp)                    # 8-byte Folded Spill
	lui	a1, 15
	add	a1, a1, t5
	sd	a1, 1088(sp)                    # 8-byte Folded Spill
	lui	a1, 16
	add	a1, a1, t5
	sd	a1, 1080(sp)                    # 8-byte Folded Spill
	lui	a1, 17
	add	a1, a1, t5
	sd	a1, 1072(sp)                    # 8-byte Folded Spill
	lui	a1, 18
	add	a1, a1, t5
	sd	a1, 1064(sp)                    # 8-byte Folded Spill
	lui	a1, 19
	add	a1, a1, t5
	sd	a1, 1056(sp)                    # 8-byte Folded Spill
	lui	a1, 20
	add	a1, a1, t5
	sd	a1, 1048(sp)                    # 8-byte Folded Spill
	lui	s5, 21
	add	s5, s5, t5
	sd	s5, 1016(sp)                    # 8-byte Folded Spill
	lui	s3, 22
	add	s3, s3, t5
	sd	s3, 1008(sp)                    # 8-byte Folded Spill
	lui	s9, 23
	add	s9, s9, t5
	sd	s9, 1000(sp)                    # 8-byte Folded Spill
	lui	s4, 24
	add	s4, s4, t5
	sd	s4, 992(sp)                     # 8-byte Folded Spill
	lui	ra, 25
	add	ra, ra, t5
	sd	ra, 984(sp)                     # 8-byte Folded Spill
	lui	s2, 26
	add	s2, s2, t5
	sd	s2, 976(sp)                     # 8-byte Folded Spill
	lui	s10, 27
	add	s10, s10, t5
	sd	s10, 968(sp)                    # 8-byte Folded Spill
	lui	s11, 28
	add	s11, s11, t5
	sd	s11, 960(sp)                    # 8-byte Folded Spill
	lui	a2, 29
	add	a2, a2, t5
	sd	a2, 952(sp)                     # 8-byte Folded Spill
	lui	a5, 30
	add	a5, a5, t5
	sd	a5, 944(sp)                     # 8-byte Folded Spill
	lui	s0, 31
	add	s0, s0, t5
	sd	s0, 936(sp)                     # 8-byte Folded Spill
	lui	s1, 32
	add	s1, s1, t5
	sd	s1, 928(sp)                     # 8-byte Folded Spill
	lui	a4, 33
	add	a4, a4, t5
	sd	a4, 920(sp)                     # 8-byte Folded Spill
	lui	a6, 34
	add	a6, a6, t5
	sd	a6, 912(sp)                     # 8-byte Folded Spill
	lui	a7, 35
	sd	t5, 1208(sp)                    # 8-byte Folded Spill
	add	a7, a7, t5
	sd	a7, 904(sp)                     # 8-byte Folded Spill
	sd	t3, 792(sp)                     # 8-byte Folded Spill
	sd	t2, 800(sp)                     # 8-byte Folded Spill
	ld	s8, 768(sp)                     # 8-byte Folded Reload
.LBB0_39:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_34 Depth=2
                                        #       Parent Loop BB0_38 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_40 Depth 5
                                        #             Child Loop BB0_41 Depth 6
	li	a2, 0
	sd	t1, 872(sp)                     # 8-byte Folded Spill
	sd	t3, 896(sp)                     # 8-byte Folded Spill
	mv	t0, t3
	sd	t2, 888(sp)                     # 8-byte Folded Spill
	mv	t1, t2
	sd	s8, 880(sp)                     # 8-byte Folded Spill
.LBB0_40:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_34 Depth=2
                                        #       Parent Loop BB0_38 Depth=3
                                        #         Parent Loop BB0_39 Depth=4
                                        # =>        This Loop Header: Depth=5
                                        #             Child Loop BB0_41 Depth 6
	li	t6, 0
	.loc	0 496 46 is_stmt 1              # source.c:496:46
	addi	a2, a2, 1
	sd	a2, 1040(sp)                    # 8-byte Folded Spill
	.loc	0 499 25                        # source.c:499:25
	add	t3, s8, a3
	add	t5, s8, s7
	ld	s10, 1016(sp)                   # 8-byte Folded Reload
	ld	s11, 1008(sp)                   # 8-byte Folded Reload
	ld	a2, 1000(sp)                    # 8-byte Folded Reload
	ld	a5, 992(sp)                     # 8-byte Folded Reload
	ld	s0, 984(sp)                     # 8-byte Folded Reload
	ld	s1, 976(sp)                     # 8-byte Folded Reload
	ld	a4, 968(sp)                     # 8-byte Folded Reload
	ld	a6, 960(sp)                     # 8-byte Folded Reload
	ld	a7, 952(sp)                     # 8-byte Folded Reload
	ld	s5, 944(sp)                     # 8-byte Folded Reload
	ld	s3, 936(sp)                     # 8-byte Folded Reload
	ld	s9, 928(sp)                     # 8-byte Folded Reload
	ld	s4, 920(sp)                     # 8-byte Folded Reload
	ld	ra, 912(sp)                     # 8-byte Folded Reload
	ld	s2, 904(sp)                     # 8-byte Folded Reload
.LBB0_41:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_34 Depth=2
                                        #       Parent Loop BB0_38 Depth=3
                                        #         Parent Loop BB0_39 Depth=4
                                        #           Parent Loop BB0_40 Depth=5
                                        # =>          This Inner Loop Header: Depth=6
	.loc	0 507 69                        # source.c:507:69
	flw	fa5, 256(a0)
	.loc	0 510 31                        # source.c:510:31
	add	t4, s8, t6
	.loc	0 534 31                        # source.c:534:31
	add	t2, t5, t6
	.loc	0 510 31                        # source.c:510:31
	addi	a1, t4, 64
	.loc	0 507 29                        # source.c:507:29
	#APP
	vfmv.v.f	v0, fa5
	#NO_APP
	.loc	0 510 31                        # source.c:510:31
	#APP
	vle32.v	v1, (t4)
	#NO_APP
	ld	a3, 1208(sp)                    # 8-byte Folded Reload
	.loc	0 511 31                        # source.c:511:31
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 512 31                        # source.c:512:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 513 31                        # source.c:513:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 510 31                        # source.c:510:31
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, t4, 128
	ld	a3, 1200(sp)                    # 8-byte Folded Reload
	.loc	0 511 31                        # source.c:511:31
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 512 31                        # source.c:512:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 513 31                        # source.c:513:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 510 31                        # source.c:510:31
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, t4, 192
	ld	a3, 1192(sp)                    # 8-byte Folded Reload
	.loc	0 511 31                        # source.c:511:31
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 512 31                        # source.c:512:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 513 31                        # source.c:513:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 510 31                        # source.c:510:31
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 518 31                        # source.c:518:31
	addi	a1, t4, 256
	ld	a3, 1184(sp)                    # 8-byte Folded Reload
	.loc	0 511 31                        # source.c:511:31
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 512 31                        # source.c:512:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 513 31                        # source.c:513:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 518 31                        # source.c:518:31
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, t4, 320
	ld	a3, 1176(sp)                    # 8-byte Folded Reload
	.loc	0 519 31                        # source.c:519:31
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 520 31                        # source.c:520:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 521 31                        # source.c:521:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 518 31                        # source.c:518:31
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, t4, 384
	ld	a3, 1168(sp)                    # 8-byte Folded Reload
	.loc	0 519 31                        # source.c:519:31
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 520 31                        # source.c:520:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 521 31                        # source.c:521:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 518 31                        # source.c:518:31
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, t4, 448
	ld	a3, 1160(sp)                    # 8-byte Folded Reload
	.loc	0 519 31                        # source.c:519:31
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 520 31                        # source.c:520:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 521 31                        # source.c:521:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 518 31                        # source.c:518:31
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 526 31                        # source.c:526:31
	addi	a1, t4, 512
	ld	a3, 1152(sp)                    # 8-byte Folded Reload
	.loc	0 519 31                        # source.c:519:31
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 520 31                        # source.c:520:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 521 31                        # source.c:521:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 526 31                        # source.c:526:31
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, t4, 576
	ld	a3, 1144(sp)                    # 8-byte Folded Reload
	.loc	0 527 31                        # source.c:527:31
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 528 31                        # source.c:528:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 529 31                        # source.c:529:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 526 31                        # source.c:526:31
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, t4, 640
	ld	a3, 1136(sp)                    # 8-byte Folded Reload
	.loc	0 527 31                        # source.c:527:31
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 528 31                        # source.c:528:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 529 31                        # source.c:529:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 526 31                        # source.c:526:31
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 499 43                        # source.c:499:43
	addi	s7, t6, 256
	.loc	0 526 31                        # source.c:526:31
	addi	a1, t4, 704
	lui	t4, 1
	ld	a3, 1128(sp)                    # 8-byte Folded Reload
	.loc	0 527 31                        # source.c:527:31
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 528 31                        # source.c:528:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 529 31                        # source.c:529:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 526 31                        # source.c:526:31
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 534 31                        # source.c:534:31
	addi	a1, t2, 64
	ld	a3, 1120(sp)                    # 8-byte Folded Reload
	.loc	0 527 31                        # source.c:527:31
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 528 31                        # source.c:528:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 529 31                        # source.c:529:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 534 31                        # source.c:534:31
	#APP
	vle32.v	v1, (t2)
	#NO_APP
	ld	a3, 1112(sp)                    # 8-byte Folded Reload
	.loc	0 535 31                        # source.c:535:31
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 536 31                        # source.c:536:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 537 31                        # source.c:537:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 534 31                        # source.c:534:31
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, t2, 128
	ld	a3, 1104(sp)                    # 8-byte Folded Reload
	.loc	0 535 31                        # source.c:535:31
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 536 31                        # source.c:536:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 537 31                        # source.c:537:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 534 31                        # source.c:534:31
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, t2, 192
	ld	a3, 1096(sp)                    # 8-byte Folded Reload
	.loc	0 535 31                        # source.c:535:31
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 536 31                        # source.c:536:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 537 31                        # source.c:537:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 534 31                        # source.c:534:31
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 542 31                        # source.c:542:31
	add	a1, s7, t5
	ld	a3, 1088(sp)                    # 8-byte Folded Reload
	.loc	0 535 31                        # source.c:535:31
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 536 31                        # source.c:536:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 537 31                        # source.c:537:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 542 31                        # source.c:542:31
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, t2, 320
	ld	a3, 1080(sp)                    # 8-byte Folded Reload
	.loc	0 543 31                        # source.c:543:31
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 544 31                        # source.c:544:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 545 31                        # source.c:545:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 542 31                        # source.c:542:31
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, t2, 384
	ld	a3, 1072(sp)                    # 8-byte Folded Reload
	.loc	0 543 31                        # source.c:543:31
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 544 31                        # source.c:544:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 545 31                        # source.c:545:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 542 31                        # source.c:542:31
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, t2, 448
	ld	a3, 1064(sp)                    # 8-byte Folded Reload
	.loc	0 543 31                        # source.c:543:31
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 544 31                        # source.c:544:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 545 31                        # source.c:545:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 542 31                        # source.c:542:31
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 550 31                        # source.c:550:31
	addi	a1, t2, 512
	ld	a3, 1056(sp)                    # 8-byte Folded Reload
	.loc	0 543 31                        # source.c:543:31
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 544 31                        # source.c:544:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 545 31                        # source.c:545:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 550 31                        # source.c:550:31
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, t2, 576
	ld	a3, 1048(sp)                    # 8-byte Folded Reload
	.loc	0 551 31                        # source.c:551:31
	#APP
	vlse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 552 31                        # source.c:552:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 553 31                        # source.c:553:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 550 31                        # source.c:550:31
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, t2, 640
	.loc	0 551 31                        # source.c:551:31
	#APP
	vlse32.v	v2, (s10), s6
	#NO_APP
	.loc	0 552 31                        # source.c:552:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 553 31                        # source.c:553:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 550 31                        # source.c:550:31
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 558 31                        # source.c:558:31
	add	a1, t3, t6
	.loc	0 550 31                        # source.c:550:31
	addi	a3, t2, 704
	.loc	0 551 31                        # source.c:551:31
	#APP
	vlse32.v	v2, (s11), s6
	#NO_APP
	.loc	0 552 31                        # source.c:552:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 553 31                        # source.c:553:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 550 31                        # source.c:550:31
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 558 31                        # source.c:558:31
	addi	a3, a1, 64
	.loc	0 551 31                        # source.c:551:31
	#APP
	vlse32.v	v2, (a2), s6
	#NO_APP
	.loc	0 552 31                        # source.c:552:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 553 31                        # source.c:553:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 558 31                        # source.c:558:31
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 559 31                        # source.c:559:31
	#APP
	vlse32.v	v2, (a5), s6
	#NO_APP
	.loc	0 560 31                        # source.c:560:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 561 31                        # source.c:561:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 558 31                        # source.c:558:31
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a3, a1, 128
	.loc	0 559 31                        # source.c:559:31
	#APP
	vlse32.v	v2, (s0), s6
	#NO_APP
	.loc	0 560 31                        # source.c:560:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 561 31                        # source.c:561:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 558 31                        # source.c:558:31
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a3, a1, 192
	.loc	0 559 31                        # source.c:559:31
	#APP
	vlse32.v	v2, (s1), s6
	#NO_APP
	.loc	0 560 31                        # source.c:560:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 561 31                        # source.c:561:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 558 31                        # source.c:558:31
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 566 31                        # source.c:566:31
	add	a3, s7, t3
	.loc	0 559 31                        # source.c:559:31
	#APP
	vlse32.v	v2, (a4), s6
	#NO_APP
	.loc	0 560 31                        # source.c:560:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 561 31                        # source.c:561:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 566 31                        # source.c:566:31
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a3, a1, 320
	.loc	0 567 31                        # source.c:567:31
	#APP
	vlse32.v	v2, (a6), s6
	#NO_APP
	.loc	0 568 31                        # source.c:568:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 569 31                        # source.c:569:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 566 31                        # source.c:566:31
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a3, a1, 384
	.loc	0 567 31                        # source.c:567:31
	#APP
	vlse32.v	v2, (a7), s6
	#NO_APP
	.loc	0 568 31                        # source.c:568:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 569 31                        # source.c:569:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 566 31                        # source.c:566:31
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a3, a1, 448
	.loc	0 567 31                        # source.c:567:31
	#APP
	vlse32.v	v2, (s5), s6
	#NO_APP
	.loc	0 568 31                        # source.c:568:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 569 31                        # source.c:569:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 566 31                        # source.c:566:31
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 574 31                        # source.c:574:31
	addi	a3, a1, 512
	.loc	0 567 31                        # source.c:567:31
	#APP
	vlse32.v	v2, (s3), s6
	#NO_APP
	.loc	0 568 31                        # source.c:568:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 569 31                        # source.c:569:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 574 31                        # source.c:574:31
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a3, a1, 576
	.loc	0 575 31                        # source.c:575:31
	#APP
	vlse32.v	v2, (s9), s6
	#NO_APP
	.loc	0 576 31                        # source.c:576:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 577 31                        # source.c:577:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 574 31                        # source.c:574:31
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a3, a1, 640
	.loc	0 575 31                        # source.c:575:31
	#APP
	vlse32.v	v2, (s4), s6
	#NO_APP
	.loc	0 576 31                        # source.c:576:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 577 31                        # source.c:577:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 574 31                        # source.c:574:31
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 575 31                        # source.c:575:31
	#APP
	vlse32.v	v2, (ra), s6
	#NO_APP
	.loc	0 576 31                        # source.c:576:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 577 31                        # source.c:577:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 574 31                        # source.c:574:31
	addi	a1, a1, 704
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 575 31                        # source.c:575:31
	#APP
	vlse32.v	v2, (s2), s6
	#NO_APP
	.loc	0 576 31                        # source.c:576:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 577 31                        # source.c:577:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 580 29                        # source.c:580:29
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	add	a1, t1, t6
	fsw	fa5, 0(a1)
	.loc	0 581 29                        # source.c:581:29
	#APP
	vfmax.vf	v0, v0, fs0
	#NO_APP
	.loc	0 582 29                        # source.c:582:29
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	.loc	0 584 38                        # source.c:584:38
	flw	fa4, 512(a0)
	.loc	0 582 29                        # source.c:582:29
	add	t6, t6, t0
	fsw	fa5, 0(t6)
	.loc	0 584 38                        # source.c:584:38
	fadd.s	fa5, fa5, fa4
	fsw	fa5, 512(a0)
	mv	t6, s7
	.loc	0 499 25                        # source.c:499:25
	bne	s7, t4, .LBB0_41
# %bb.42:                               #   in Loop: Header=BB0_40 Depth=5
	.loc	0 496 21                        # source.c:496:21
	add	t1, t1, t4
	add	t0, t0, t4
	mv	s8, t5
	li	a1, 16
	ld	s7, 1032(sp)                    # 8-byte Folded Reload
	ld	a3, 1024(sp)                    # 8-byte Folded Reload
	ld	a2, 1040(sp)                    # 8-byte Folded Reload
	bne	a2, a1, .LBB0_40
# %bb.43:                               #   in Loop: Header=BB0_39 Depth=4
	.loc	0 0 21 is_stmt 0                # source.c:0:21
	ld	a2, 872(sp)                     # 8-byte Folded Reload
	.loc	0 493 67 is_stmt 1              # source.c:493:67
	addi	t1, a2, 1
	ld	a1, 848(sp)                     # 8-byte Folded Reload
	ld	s8, 880(sp)                     # 8-byte Folded Reload
	.loc	0 493 17 is_stmt 0              # source.c:493:17
	add	s8, s8, a1
	lui	t0, 16
	ld	t2, 888(sp)                     # 8-byte Folded Reload
	add	t2, t2, t0
	ld	t3, 896(sp)                     # 8-byte Folded Reload
	add	t3, t3, t0
	ld	t0, 856(sp)                     # 8-byte Folded Reload
	bgeu	t0, a2, .LBB0_39
# %bb.44:                               #   in Loop: Header=BB0_38 Depth=3
	.loc	0 0 17                          # source.c:0:17
	ld	a2, 784(sp)                     # 8-byte Folded Reload
	.loc	0 490 58 is_stmt 1              # source.c:490:58
	addi	a2, a2, 1
	ld	t2, 800(sp)                     # 8-byte Folded Reload
	.loc	0 490 13 is_stmt 0              # source.c:490:13
	addi	t2, t2, 4
	ld	t3, 792(sp)                     # 8-byte Folded Reload
	addi	t3, t3, 4
	lui	s4, 2
	ld	a0, 824(sp)                     # 8-byte Folded Reload
	ld	t1, 776(sp)                     # 8-byte Folded Reload
	bne	a2, a0, .LBB0_38
# %bb.45:                               #   in Loop: Header=BB0_34 Depth=2
	.loc	0 0 13                          # source.c:0:13
	ld	a1, 752(sp)                     # 8-byte Folded Reload
	.loc	0 487 28 is_stmt 1              # source.c:487:28
	addi	a1, a1, 1
	.loc	0 487 9 is_stmt 0               # source.c:487:9
	li	a0, 16
	bne	a1, a0, .LBB0_34
# %bb.46:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 604 13 is_stmt 1              # source.c:604:13
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	ld	a1, 816(sp)                     # 8-byte Folded Reload
	.loc	0 613 59                        # source.c:613:59
	addi	s2, a1, 768
.Lpcrel_hi13:
	auipc	a0, %pcrel_hi(.LCPI0_0)
	.loc	0 631 59                        # source.c:631:59
	addi	a1, a1, 1024
	ld	a2, 160(sp)                     # 8-byte Folded Reload
	.loc	0 610 17                        # source.c:610:17
	#APP
	vle32.v	v1, (a2)
	#NO_APP
.Lpcrel_hi14:
	auipc	a2, %pcrel_hi(.LCPI0_1)
	flw	fs4, %pcrel_lo(.Lpcrel_hi13)(a0)
	ld	a0, 488(sp)                     # 8-byte Folded Reload
	.loc	0 613 59                        # source.c:613:59
	add	s3, s2, a0
	ld	a3, 480(sp)                     # 8-byte Folded Reload
	add	s2, s2, a3
	flw	fs3, %pcrel_lo(.Lpcrel_hi14)(a2)
	.loc	0 631 59                        # source.c:631:59
	add	a0, a0, a1
	.loc	0 611 17                        # source.c:611:17
	#APP
	vfmv.v.f	v2, fs1
	#NO_APP
	.loc	0 612 17                        # source.c:612:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 613 17                        # source.c:613:17
	#APP
	vse32.v	v3, (s3)
	#NO_APP
	ld	a2, 168(sp)                     # 8-byte Folded Reload
	.loc	0 610 17                        # source.c:610:17
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 611 17                        # source.c:611:17
	#APP
	vfmv.v.f	v2, fs1
	#NO_APP
	.loc	0 612 17                        # source.c:612:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 613 17                        # source.c:613:17
	#APP
	vse32.v	v3, (s2)
	#NO_APP
	.loc	0 624 13                        # source.c:624:13
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 630 17                        # source.c:630:17
	#APP
	vfmv.v.f	v1, fs4
	#NO_APP
	.loc	0 631 17                        # source.c:631:17
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	.loc	0 632 17                        # source.c:632:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 633 17                        # source.c:633:17
	#APP
	vfmv.v.f	v1, fs3
	#NO_APP
	.loc	0 634 17                        # source.c:634:17
	#APP
	vle32.v	v2, (s3)
	#NO_APP
	.loc	0 635 17                        # source.c:635:17
	#APP
	vfmul.vv	v4, v1, v2
	#NO_APP
	.loc	0 636 17                        # source.c:636:17
	#APP
	vfadd.vv	v1, v3, v4
	#NO_APP
	.loc	0 637 17                        # source.c:637:17
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	.loc	0 630 17                        # source.c:630:17
	#APP
	vfmv.v.f	v1, fs4
	#NO_APP
	.loc	0 631 59                        # source.c:631:59
	add	a1, a1, a3
	.loc	0 631 17 is_stmt 0              # source.c:631:17
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	.loc	0 632 17 is_stmt 1              # source.c:632:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 633 17                        # source.c:633:17
	#APP
	vfmv.v.f	v1, fs3
	#NO_APP
	.loc	0 634 17                        # source.c:634:17
	#APP
	vle32.v	v2, (s2)
	#NO_APP
	.loc	0 635 17                        # source.c:635:17
	#APP
	vfmul.vv	v4, v1, v2
	#NO_APP
	.loc	0 636 17                        # source.c:636:17
	#APP
	vfadd.vv	v1, v3, v4
	#NO_APP
	.loc	0 637 17                        # source.c:637:17
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	.loc	0 647 11                        # source.c:647:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a6, 15
	li	a7, 30
	ld	s9, 672(sp)                     # 8-byte Folded Reload
	j	.LBB0_48
.LBB0_47:                               #   in Loop: Header=BB0_48 Depth=2
	.loc	0 648 28                        # source.c:648:28
	addiw	a6, a6, 1
	.loc	0 648 9 is_stmt 0               # source.c:648:9
	addi	a7, a7, 2
	li	a0, 32
	beq	a6, a0, .LBB0_61
.LBB0_48:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_56 Depth 3
                                        #         Child Loop BB0_58 Depth 4
                                        #           Child Loop BB0_59 Depth 5
	.loc	0 0 9                           # source.c:0:9
	li	a0, 31
	mv	t0, a7
	bltu	a0, a7, .LBB0_50
# %bb.49:                               #   in Loop: Header=BB0_48 Depth=2
	li	t0, 31
.LBB0_50:                               #   in Loop: Header=BB0_48 Depth=2
	slliw	a4, a6, 1
	mv	t1, a4
	bltu	a0, a4, .LBB0_52
# %bb.51:                               #   in Loop: Header=BB0_48 Depth=2
	li	t1, 31
.LBB0_52:                               #   in Loop: Header=BB0_48 Depth=2
	addi	a4, a4, 1
	li	a0, 62
	bltu	a4, a0, .LBB0_54
# %bb.53:                               #   in Loop: Header=BB0_48 Depth=2
	li	a4, 62
.LBB0_54:                               #   in Loop: Header=BB0_48 Depth=2
	slli	a3, t0, 16
	ld	a0, 632(sp)                     # 8-byte Folded Reload
	add	a3, a3, a0
	mv	s1, s9
	j	.LBB0_56
.LBB0_55:                               #   in Loop: Header=BB0_56 Depth=3
	.loc	0 651 58 is_stmt 1              # source.c:651:58
	addi	s1, s1, 1
	.loc	0 651 13 is_stmt 0              # source.c:651:13
	addi	a3, a3, 4
	ld	a0, 824(sp)                     # 8-byte Folded Reload
	beq	s1, a0, .LBB0_47
.LBB0_56:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_48 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_58 Depth 4
                                        #           Child Loop BB0_59 Depth 5
	.loc	0 654 17 is_stmt 1              # source.c:654:17
	bltu	a4, t1, .LBB0_55
# %bb.57:                               #   in Loop: Header=BB0_56 Depth=3
	.loc	0 0 17 is_stmt 0                # source.c:0:17
	slli	s0, s1, 2
	ld	a0, 816(sp)                     # 8-byte Folded Reload
	add	s0, s0, a0
	.loc	0 661 59 is_stmt 1              # source.c:661:59
	flw	fa5, 0(s0)
	mv	a0, a3
	mv	a2, t0
.LBB0_58:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_48 Depth=2
                                        #       Parent Loop BB0_56 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_59 Depth 5
	.loc	0 661 19                        # source.c:661:19
	#APP
	vfmv.s.f	v0, fa5
	#NO_APP
	mv	a1, a2
	li	a2, 16
	mv	a5, a0
.LBB0_59:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_48 Depth=2
                                        #       Parent Loop BB0_56 Depth=3
                                        #         Parent Loop BB0_58 Depth=4
                                        # =>        This Inner Loop Header: Depth=5
	.loc	0 666 23                        # source.c:666:23
	#APP
	vlse32.v	v1, (a5), s6
	#NO_APP
	.loc	0 667 67                        # source.c:667:67
	flw	fa5, 768(s0)
	.loc	0 667 23 is_stmt 0              # source.c:667:23
	#APP
	vfsub.vf	v3, v1, fa5
	#NO_APP
	.loc	0 668 23 is_stmt 1              # source.c:668:23
	#APP
	vfmul.vv	v3, v3, v3
	#NO_APP
	.loc	0 669 23                        # source.c:669:23
	#APP
	vfredosum.vs	v0, v3, v0
	#NO_APP
	.loc	0 662 36                        # source.c:662:36
	addi	a2, a2, -1
	add	a5, a5, t4
	.loc	0 662 19 is_stmt 0              # source.c:662:19
	bnez	a2, .LBB0_59
# %bb.60:                               #   in Loop: Header=BB0_58 Depth=4
	.loc	0 674 19 is_stmt 1              # source.c:674:19
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	.loc	0 654 75                        # source.c:654:75
	addi	a2, a1, 1
	.loc	0 674 19                        # source.c:674:19
	fsw	fa5, 0(s0)
	.loc	0 654 17                        # source.c:654:17
	lui	a5, 16
	add	a0, a0, a5
	bltu	a1, a4, .LBB0_58
	j	.LBB0_55
.LBB0_61:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 688 13                        # source.c:688:13
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	ld	a0, 816(sp)                     # 8-byte Folded Reload
	.loc	0 697 59                        # source.c:697:59
	addi	s4, a0, 1280
	ld	a0, 64(sp)                      # 8-byte Folded Reload
	.loc	0 694 17                        # source.c:694:17
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s5, 488(sp)                     # 8-byte Folded Reload
	.loc	0 697 59                        # source.c:697:59
	add	s5, s5, s4
	.loc	0 695 17                        # source.c:695:17
	#APP
	vfmv.v.f	v2, fs1
	#NO_APP
	.loc	0 696 17                        # source.c:696:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 697 17                        # source.c:697:17
	#APP
	vse32.v	v3, (s5)
	#NO_APP
	ld	a0, 72(sp)                      # 8-byte Folded Reload
	.loc	0 694 17                        # source.c:694:17
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 695 17                        # source.c:695:17
	#APP
	vfmv.v.f	v2, fs1
	#NO_APP
	.loc	0 696 17                        # source.c:696:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	ld	a0, 480(sp)                     # 8-byte Folded Reload
	.loc	0 697 59                        # source.c:697:59
	add	s4, s4, a0
	.loc	0 697 17 is_stmt 0              # source.c:697:17
	#APP
	vse32.v	v3, (s4)
	#NO_APP
	ld	s0, 272(sp)                     # 8-byte Folded Reload
	ld	s1, 264(sp)                     # 8-byte Folded Reload
	ld	a1, 152(sp)                     # 8-byte Folded Reload
.LBB0_62:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	.loc	0 706 41 is_stmt 1              # source.c:706:41
	flw	fa5, 0(s0)
.Lpcrel_hi15:
	auipc	a0, %pcrel_hi(.LCPI0_2)
	fld	fa4, %pcrel_lo(.Lpcrel_hi15)(a0)
	fcvt.d.s	fa5, fa5
	.loc	0 706 52 is_stmt 0              # source.c:706:52
	fadd.d	fa5, fa5, fa4
	.loc	0 706 41                        # source.c:706:41
	fcvt.s.d	fa5, fa5
	.loc	0 706 35                        # source.c:706:35
	fsqrt.s	fa0, fa5
	.loc	0 706 33                        # source.c:706:33
	feq.s	a0, fa0, fa0
	beqz	a0, .LBB0_64
.LBB0_63:                               #   in Loop: Header=BB0_62 Depth=2
	fdiv.s	fa5, fs2, fa0
	.loc	0 706 26                        # source.c:706:26
	fsw	fa5, 0(s1)
	.loc	0 704 29 is_stmt 1              # source.c:704:29
	addi	s1, s1, 4
	addi	s0, s0, 4
	.loc	0 704 7 is_stmt 0               # source.c:704:7
	bne	s1, a1, .LBB0_62
	j	.LBB0_65
.LBB0_64:                               #   in Loop: Header=BB0_62 Depth=2
	.loc	0 706 33 is_stmt 1              # source.c:706:33
	fmv.s	fa0, fa5
	call	sqrtf
.Ltmp1:
	.loc	0 0 33 is_stmt 0                # source.c:0:33
	ld	a1, 152(sp)                     # 8-byte Folded Reload
	j	.LBB0_63
.LBB0_65:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 713 13 is_stmt 1              # source.c:713:13
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
.Lpcrel_hi16:
	.loc	0 722 59                        # source.c:722:59
	auipc	a0, %pcrel_hi(bn_invstd)
	ld	t4, 32(sp)                      # 8-byte Folded Reload
	ld	a5, 488(sp)                     # 8-byte Folded Reload
	.loc	0 724 59                        # source.c:724:59
	add	s1, t4, a5
	ld	a1, 40(sp)                      # 8-byte Folded Reload
	.loc	0 719 17                        # source.c:719:17
	#APP
	vle32.v	v1, (a1)
	#NO_APP
.Lpcrel_hi19:
	auipc	a2, %pcrel_hi(.LCPI0_3)
	flw	fa5, %pcrel_lo(.Lpcrel_hi19)(a2)
	ld	a1, 480(sp)                     # 8-byte Folded Reload
	.loc	0 724 59                        # source.c:724:59
	add	a2, t4, a1
	.loc	0 722 59                        # source.c:722:59
	addi	a4, a0, %pcrel_lo(.Lpcrel_hi16)
	.loc	0 720 17                        # source.c:720:17
	#APP
	vle32.v	v2, (s3)
	#NO_APP
	.loc	0 722 59                        # source.c:722:59
	add	a0, a4, a5
	.loc	0 721 17                        # source.c:721:17
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 722 17                        # source.c:722:17
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 816(sp)                     # 8-byte Folded Reload
	.loc	0 741 59                        # source.c:741:59
	addi	a3, a0, 1536
	.loc	0 723 17                        # source.c:723:17
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 724 17                        # source.c:724:17
	#APP
	vse32.v	v2, (s1)
	#NO_APP
	ld	a0, 48(sp)                      # 8-byte Folded Reload
	.loc	0 719 17                        # source.c:719:17
	#APP
	vle32.v	v1, (a0)
	#NO_APP
.Lpcrel_hi17:
	.loc	0 744 59                        # source.c:744:59
	auipc	a0, %pcrel_hi(.L_MergedGlobals.1)
	.loc	0 720 17                        # source.c:720:17
	#APP
	vle32.v	v2, (s2)
	#NO_APP
	sd	a4, 1168(sp)                    # 8-byte Folded Spill
	.loc	0 722 59                        # source.c:722:59
	add	a4, a4, a1
	.loc	0 721 17                        # source.c:721:17
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 722 17                        # source.c:722:17
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 741 59                        # source.c:741:59
	add	a4, a3, a5
	.loc	0 723 17                        # source.c:723:17
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 724 17                        # source.c:724:17
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	.loc	0 735 13                        # source.c:735:13
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 741 17                        # source.c:741:17
	#APP
	vle32.v	v1, (a4)
	#NO_APP
.Lpcrel_hi18:
	.loc	0 746 59                        # source.c:746:59
	auipc	a4, %pcrel_hi(Y)
	.loc	0 744 59                        # source.c:744:59
	addi	s8, a0, %pcrel_lo(.Lpcrel_hi17)
	.loc	0 746 59                        # source.c:746:59
	addi	t1, a4, %pcrel_lo(.Lpcrel_hi18)
	.loc	0 741 59                        # source.c:741:59
	add	a3, a3, a1
	.loc	0 742 17                        # source.c:742:17
	#APP
	vle32.v	v2, (s1)
	#NO_APP
	.loc	0 744 59                        # source.c:744:59
	add	a0, s8, a5
	.loc	0 743 17                        # source.c:743:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 744 17                        # source.c:744:17
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 746 59                        # source.c:746:59
	add	a0, t1, a5
	.loc	0 745 17                        # source.c:745:17
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 746 17                        # source.c:746:17
	#APP
	vse32.v	v2, (a0)
	#NO_APP
	.loc	0 744 59                        # source.c:744:59
	add	a0, s8, a1
	.loc	0 741 17                        # source.c:741:17
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 746 59                        # source.c:746:59
	add	a3, t1, a1
	.loc	0 742 17                        # source.c:742:17
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	.loc	0 764 59                        # source.c:764:59
	addi	a2, s8, 256
	add	a4, a2, a5
	.loc	0 743 17                        # source.c:743:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 744 17                        # source.c:744:17
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 745 17                        # source.c:745:17
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 746 17                        # source.c:746:17
	#APP
	vse32.v	v2, (a3)
	#NO_APP
	.loc	0 757 13                        # source.c:757:13
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 763 17                        # source.c:763:17
	#APP
	vfmv.v.f	v1, fs4
	#NO_APP
	.loc	0 764 17                        # source.c:764:17
	#APP
	vle32.v	v2, (a4)
	#NO_APP
	.loc	0 765 17                        # source.c:765:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 766 17                        # source.c:766:17
	#APP
	vfmv.v.f	v1, fs3
	#NO_APP
	.loc	0 767 17                        # source.c:767:17
	#APP
	vle32.v	v2, (s5)
	#NO_APP
	.loc	0 768 17                        # source.c:768:17
	#APP
	vfmv.v.f	v4, fa5
	#NO_APP
	.loc	0 769 17                        # source.c:769:17
	#APP
	vfmul.vv	v5, v2, v4
	#NO_APP
	.loc	0 770 17                        # source.c:770:17
	#APP
	vfmul.vv	v2, v1, v5
	#NO_APP
	.loc	0 771 17                        # source.c:771:17
	#APP
	vfadd.vv	v1, v3, v2
	#NO_APP
	.loc	0 772 17                        # source.c:772:17
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	.loc	0 763 17                        # source.c:763:17
	#APP
	vfmv.v.f	v1, fs4
	#NO_APP
	.loc	0 764 59                        # source.c:764:59
	add	a2, a2, a1
	.loc	0 764 17 is_stmt 0              # source.c:764:17
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	.loc	0 765 17 is_stmt 1              # source.c:765:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 766 17                        # source.c:766:17
	#APP
	vfmv.v.f	v1, fs3
	#NO_APP
	.loc	0 767 17                        # source.c:767:17
	#APP
	vle32.v	v2, (s4)
	#NO_APP
	.loc	0 768 17                        # source.c:768:17
	#APP
	vfmv.v.f	v4, fa5
	#NO_APP
	.loc	0 769 17                        # source.c:769:17
	#APP
	vfmul.vv	v5, v2, v4
	#NO_APP
	.loc	0 770 17                        # source.c:770:17
	#APP
	vfmul.vv	v2, v1, v5
	#NO_APP
	.loc	0 771 17                        # source.c:771:17
	#APP
	vfadd.vv	v1, v3, v2
	#NO_APP
	.loc	0 772 17                        # source.c:772:17
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	li	a6, 15
	ld	t5, 56(sp)                      # 8-byte Folded Reload
.LBB0_66:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_69 Depth 3
                                        #         Child Loop BB0_70 Depth 4
	.loc	0 0 17 is_stmt 0                # source.c:0:17
	slliw	a4, a6, 1
	li	a1, 31
	mv	a7, a4
	bltu	a1, a4, .LBB0_68
# %bb.67:                               #   in Loop: Header=BB0_66 Depth=2
	li	a7, 31
.LBB0_68:                               #   in Loop: Header=BB0_66 Depth=2
	addi	t2, a4, 1
	addi	t3, a4, 2
	mv	t0, s9
.LBB0_69:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_66 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_70 Depth 4
	slli	a1, t0, 2
	ld	s0, 816(sp)                     # 8-byte Folded Reload
	add	s0, s0, a1
	ld	a0, 1168(sp)                    # 8-byte Folded Reload
	add	a0, a0, a1
	add	a2, s8, a1
	mv	s1, a7
.LBB0_70:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_66 Depth=2
                                        #       Parent Loop BB0_69 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 788 123 is_stmt 1             # source.c:788:123
	subw	a4, t3, s1
	.loc	0 790 75                        # source.c:790:75
	addi	a3, s1, -30
	.loc	0 790 64 is_stmt 0              # source.c:790:64
	add	a5, t5, a1
	.loc	0 788 15 is_stmt 1              # source.c:788:15
	#APP
	vsetvli	a4, a4, e32, m1, ta, ma
	#NO_APP
	.loc	0 790 64                        # source.c:790:64
	slli	a3, a3, 8
	add	a5, a5, a3
	.loc	0 790 17 is_stmt 0              # source.c:790:17
	#APP
	vlse32.v	v1, (a5), s6
	#NO_APP
	.loc	0 791 65 is_stmt 1              # source.c:791:65
	flw	fa5, 768(s0)
	.loc	0 791 17 is_stmt 0              # source.c:791:17
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 792 17 is_stmt 1              # source.c:792:17
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 793 65                        # source.c:793:65
	flw	fa5, 0(a0)
	.loc	0 795 64                        # source.c:795:64
	add	a5, t4, a1
	add	a5, a5, a3
	.loc	0 793 17                        # source.c:793:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 794 17                        # source.c:794:17
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 795 17                        # source.c:795:17
	#APP
	vsse32.v	v2, (a5), s6
	#NO_APP
	.loc	0 796 65                        # source.c:796:65
	flw	fa5, 1536(s0)
	.loc	0 796 17 is_stmt 0              # source.c:796:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 797 17 is_stmt 1              # source.c:797:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 798 65                        # source.c:798:65
	flw	fa5, 0(a2)
	.loc	0 800 64                        # source.c:800:64
	add	a5, t1, a1
	.loc	0 798 17                        # source.c:798:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 799 17                        # source.c:799:17
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 800 64                        # source.c:800:64
	add	a3, a3, a5
	.loc	0 800 17 is_stmt 0              # source.c:800:17
	#APP
	vsse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 802 18 is_stmt 1              # source.c:802:18
	addw	s1, s1, a4
	.loc	0 785 13                        # source.c:785:13
	bge	t2, s1, .LBB0_70
# %bb.71:                               #   in Loop: Header=BB0_69 Depth=3
	.loc	0 781 54                        # source.c:781:54
	addi	t0, t0, 1
	ld	a0, 824(sp)                     # 8-byte Folded Reload
	.loc	0 781 9 is_stmt 0               # source.c:781:9
	bne	t0, a0, .LBB0_69
# %bb.72:                               #   in Loop: Header=BB0_66 Depth=2
	.loc	0 779 33 is_stmt 1              # source.c:779:33
	addiw	a6, a6, 1
	.loc	0 779 7 is_stmt 0               # source.c:779:7
	li	a0, 23
	bne	a6, a0, .LBB0_66
# %bb.73:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 813 11 is_stmt 1              # source.c:813:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a7, 30
	li	a6, 15
.LBB0_74:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_77 Depth 3
                                        #         Child Loop BB0_78 Depth 4
	.loc	0 0 11 is_stmt 0                # source.c:0:11
	li	a1, 31
	mv	a0, a7
	bltu	a1, a7, .LBB0_76
# %bb.75:                               #   in Loop: Header=BB0_74 Depth=2
	li	a0, 31
.LBB0_76:                               #   in Loop: Header=BB0_74 Depth=2
	addi	t0, a0, -1
	slli	a0, a0, 12
	ld	t1, 624(sp)                     # 8-byte Folded Reload
	add	t1, t1, a0
	ld	t2, 616(sp)                     # 8-byte Folded Reload
	add	t2, t2, a0
	ld	t3, 608(sp)                     # 8-byte Folded Reload
	add	t3, t3, a0
	slli	t5, a6, 1
	mv	t4, s9
.LBB0_77:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_74 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_78 Depth 4
	slli	a2, t4, 2
	ld	s1, 816(sp)                     # 8-byte Folded Reload
	add	s1, s1, a2
	ld	a0, 1168(sp)                    # 8-byte Folded Reload
	add	a0, a0, a2
	add	a2, a2, s8
	mv	a5, t3
	mv	a4, t2
	mv	a3, t1
	mv	s0, t0
	lui	a1, 1
.LBB0_78:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_74 Depth=2
                                        #       Parent Loop BB0_77 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 827 25 is_stmt 1              # source.c:827:25
	#APP
	vlse32.v	v1, (a3), s6
	#NO_APP
	.loc	0 828 73                        # source.c:828:73
	flw	fa5, 768(s1)
	.loc	0 828 25 is_stmt 0              # source.c:828:25
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 829 25 is_stmt 1              # source.c:829:25
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 830 73                        # source.c:830:73
	flw	fa5, 0(a0)
	.loc	0 830 25 is_stmt 0              # source.c:830:25
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 831 25 is_stmt 1              # source.c:831:25
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 832 25                        # source.c:832:25
	#APP
	vsse32.v	v2, (a4), s6
	#NO_APP
	.loc	0 833 73                        # source.c:833:73
	flw	fa5, 1536(s1)
	.loc	0 833 25 is_stmt 0              # source.c:833:25
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 834 25 is_stmt 1              # source.c:834:25
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 835 73                        # source.c:835:73
	flw	fa5, 0(a2)
	.loc	0 835 25 is_stmt 0              # source.c:835:25
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 836 25 is_stmt 1              # source.c:836:25
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 837 25                        # source.c:837:25
	#APP
	vsse32.v	v2, (a5), s6
	#NO_APP
	.loc	0 820 47                        # source.c:820:47
	addi	s0, s0, 1
	add	a3, a3, a1
	add	a4, a4, a1
	add	a5, a5, a1
	.loc	0 820 17 is_stmt 0              # source.c:820:17
	bgeu	t5, s0, .LBB0_78
# %bb.79:                               #   in Loop: Header=BB0_77 Depth=3
	.loc	0 817 58 is_stmt 1              # source.c:817:58
	addi	t4, t4, 1
	.loc	0 817 13 is_stmt 0              # source.c:817:13
	addi	t1, t1, 4
	addi	t2, t2, 4
	addi	t3, t3, 4
	ld	a0, 824(sp)                     # 8-byte Folded Reload
	bne	t4, a0, .LBB0_77
# %bb.80:                               #   in Loop: Header=BB0_74 Depth=2
	.loc	0 814 28 is_stmt 1              # source.c:814:28
	addi	a6, a6, 1
	.loc	0 814 9 is_stmt 0               # source.c:814:9
	addi	a7, a7, 2
	li	a0, 19
	bne	a6, a0, .LBB0_74
# %bb.81:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 854 11 is_stmt 1              # source.c:854:11
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	li	a1, 19
	ld	s2, 456(sp)                     # 8-byte Folded Reload
	ld	t3, 464(sp)                     # 8-byte Folded Reload
	ld	s3, 472(sp)                     # 8-byte Folded Reload
	ld	s4, 424(sp)                     # 8-byte Folded Reload
	ld	s5, 432(sp)                     # 8-byte Folded Reload
	ld	s7, 440(sp)                     # 8-byte Folded Reload
	ld	t6, 448(sp)                     # 8-byte Folded Reload
	sd	s8, 1056(sp)                    # 8-byte Folded Spill
.LBB0_82:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_83 Depth 3
                                        #         Child Loop BB0_84 Depth 4
	.loc	0 0 11 is_stmt 0                # source.c:0:11
	sd	a1, 1208(sp)                    # 8-byte Folded Spill
	sd	s2, 1200(sp)                    # 8-byte Folded Spill
	sd	t3, 1192(sp)                    # 8-byte Folded Spill
	sd	s3, 1184(sp)                    # 8-byte Folded Spill
	sd	s4, 1176(sp)                    # 8-byte Folded Spill
	sd	s5, 1160(sp)                    # 8-byte Folded Spill
	sd	s7, 1152(sp)                    # 8-byte Folded Spill
	sd	t6, 1144(sp)                    # 8-byte Folded Spill
.LBB0_83:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_82 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_84 Depth 4
	slli	s11, s9, 2
	ld	ra, 816(sp)                     # 8-byte Folded Reload
	add	ra, ra, s11
	ld	s10, 1168(sp)                   # 8-byte Folded Reload
	add	s10, s10, s11
	add	s11, s11, s8
	li	s1, 2
	mv	s0, s2
	mv	a0, t3
	mv	a1, s3
	mv	a4, s4
	mv	a5, s5
	mv	a3, s7
	mv	s8, t6
	ld	a7, 864(sp)                     # 8-byte Folded Reload
	li	t0, 1
	lui	t1, 1
	lui	t2, 2
	li	t4, 512
	li	t5, 2
	li	a6, 3
.LBB0_84:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_82 Depth=2
                                        #       Parent Loop BB0_83 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 868 25 is_stmt 1              # source.c:868:25
	addi	a2, s8, -2048
	#APP
	vlse32.v	v1, (a2), s6
	#NO_APP
	.loc	0 869 73                        # source.c:869:73
	flw	fa5, 768(ra)
	.loc	0 869 25 is_stmt 0              # source.c:869:25
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 870 25 is_stmt 1              # source.c:870:25
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 871 73                        # source.c:871:73
	flw	fa5, 0(s10)
	.loc	0 873 25                        # source.c:873:25
	addi	a2, a3, -2048
	.loc	0 871 25                        # source.c:871:25
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 872 25                        # source.c:872:25
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 873 25                        # source.c:873:25
	#APP
	vsse32.v	v2, (a2), s6
	#NO_APP
	.loc	0 874 73                        # source.c:874:73
	flw	fa5, 1536(ra)
	.loc	0 874 25 is_stmt 0              # source.c:874:25
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 875 25 is_stmt 1              # source.c:875:25
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 876 73                        # source.c:876:73
	flw	fa5, 0(s11)
	.loc	0 878 25                        # source.c:878:25
	addi	a2, a5, -2048
	.loc	0 876 25                        # source.c:876:25
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 877 25                        # source.c:877:25
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 878 25                        # source.c:878:25
	#APP
	vsse32.v	v2, (a2), s6
	#NO_APP
	.loc	0 888 25                        # source.c:888:25
	#APP
	vlse32.v	v1, (s8), s6
	#NO_APP
	.loc	0 889 73                        # source.c:889:73
	flw	fa5, 768(ra)
	.loc	0 889 25 is_stmt 0              # source.c:889:25
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 890 25 is_stmt 1              # source.c:890:25
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 891 73                        # source.c:891:73
	flw	fa5, 0(s10)
	.loc	0 891 25 is_stmt 0              # source.c:891:25
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 892 25 is_stmt 1              # source.c:892:25
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 893 25                        # source.c:893:25
	#APP
	vsse32.v	v2, (a3), s6
	#NO_APP
	.loc	0 894 73                        # source.c:894:73
	flw	fa5, 1536(ra)
	.loc	0 894 25 is_stmt 0              # source.c:894:25
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 895 25 is_stmt 1              # source.c:895:25
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 896 73                        # source.c:896:73
	flw	fa5, 0(s11)
	.loc	0 900 25                        # source.c:900:25
	addi	a2, a4, -256
	.loc	0 896 25                        # source.c:896:25
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 897 25                        # source.c:897:25
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 898 25                        # source.c:898:25
	#APP
	vsse32.v	v2, (a5), s6
	#NO_APP
	.loc	0 899 25                        # source.c:899:25
	#APP
	vlse32.v	v1, (a1), t4
	#NO_APP
	.loc	0 900 25                        # source.c:900:25
	#APP
	vlse32.v	v2, (a2), t4
	#NO_APP
	.loc	0 902 25                        # source.c:902:25
	addi	a2, a1, 256
	.loc	0 861 38                        # source.c:861:38
	add	s8, s8, t1
	add	a3, a3, t1
	add	a5, a5, t1
	add	a1, a1, t2
	.loc	0 901 25                        # source.c:901:25
	#APP
	vmfle.vv	v31, v2, v1
	#NO_APP
	.loc	0 902 25                        # source.c:902:25
	#APP
	vlse32.v	v3, (a2), t4
	#NO_APP
	.loc	0 903 25                        # source.c:903:25
	#APP
	vmfle.vv	v30, v3, v1
	#NO_APP
	.loc	0 904 25                        # source.c:904:25
	#APP
	vmand.mm	v29, v31, v30
	#NO_APP
	.loc	0 905 25                        # source.c:905:25
	#APP
	vlse32.v	v4, (a4), t4
	#NO_APP
	.loc	0 861 38                        # source.c:861:38
	add	a4, a4, t2
	.loc	0 906 25                        # source.c:906:25
	#APP
	vmfle.vv	v30, v4, v1
	#NO_APP
	.loc	0 907 25                        # source.c:907:25
	#APP
	vmand.mm	v28, v29, v30
	#NO_APP
	.loc	0 908 25                        # source.c:908:25
	#APP
	vmv.v.x	v5, a7
	#NO_APP
	.loc	0 909 25                        # source.c:909:25
	#APP
	vmfle.vv	v30, v3, v2
	#NO_APP
	.loc	0 910 25                        # source.c:910:25
	#APP
	vmfle.vv	v29, v4, v2
	#NO_APP
	.loc	0 911 25                        # source.c:911:25
	#APP
	vmand.mm	v27, v30, v29
	#NO_APP
	.loc	0 912 25                        # source.c:912:25
	#APP
	vmv.v.x	v6, t5
	#NO_APP
	.loc	0 913 25                        # source.c:913:25
	#APP
	vmfle.vv	v30, v4, v3
	#NO_APP
	.loc	0 914 25                        # source.c:914:25
	#APP
	vmv.v.x	v7, t0
	#NO_APP
	.loc	0 915 25                        # source.c:915:25
	#APP
	vmv.v.x	v8, a6
	#NO_APP
	.loc	0 916 25                        # source.c:916:25
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v9, v8, v7, v0
	#NO_APP
	.loc	0 917 25                        # source.c:917:25
	#APP
	vmmv.m	v0, v27
	vmerge.vvm	v7, v9, v6, v0
	#NO_APP
	.loc	0 918 25                        # source.c:918:25
	#APP
	vmmv.m	v0, v28
	vmerge.vvm	v6, v7, v5, v0
	#NO_APP
	.loc	0 919 25                        # source.c:919:25
	#APP
	vsse32.v	v6, (a0), s6
	#NO_APP
	.loc	0 920 25                        # source.c:920:25
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v5, v2, v1, v0
	#NO_APP
	.loc	0 921 25                        # source.c:921:25
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v1, v4, v3, v0
	#NO_APP
	.loc	0 922 25                        # source.c:922:25
	#APP
	vmfle.vv	v31, v1, v5
	#NO_APP
	.loc	0 923 25                        # source.c:923:25
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v5, v0
	#NO_APP
	.loc	0 924 25                        # source.c:924:25
	#APP
	vsse32.v	v2, (s0), s6
	#NO_APP
	slli	a2, t0, 11
	.loc	0 861 38                        # source.c:861:38
	add	a0, a0, a2
	addi	s1, s1, -1
	add	s0, s0, a2
	.loc	0 861 17 is_stmt 0              # source.c:861:17
	bnez	s1, .LBB0_84
# %bb.85:                               #   in Loop: Header=BB0_83 Depth=3
	.loc	0 858 58 is_stmt 1              # source.c:858:58
	addi	s9, s9, 1
	.loc	0 858 13 is_stmt 0              # source.c:858:13
	addi	t6, t6, 4
	addi	s7, s7, 4
	addi	s5, s5, 4
	addi	s4, s4, 4
	addi	s3, s3, 4
	addi	t3, t3, 4
	addi	s2, s2, 4
	ld	a0, 824(sp)                     # 8-byte Folded Reload
	ld	s8, 1056(sp)                    # 8-byte Folded Reload
	bne	s9, a0, .LBB0_83
# %bb.86:                               #   in Loop: Header=BB0_82 Depth=2
	.loc	0 0 13                          # source.c:0:13
	ld	a1, 1208(sp)                    # 8-byte Folded Reload
	.loc	0 855 28 is_stmt 1              # source.c:855:28
	addiw	a1, a1, 1
	lui	a0, 2
	ld	t6, 1144(sp)                    # 8-byte Folded Reload
	.loc	0 855 9 is_stmt 0               # source.c:855:9
	add	t6, t6, a0
	ld	s7, 1152(sp)                    # 8-byte Folded Reload
	add	s7, s7, a0
	ld	s5, 1160(sp)                    # 8-byte Folded Reload
	add	s5, s5, a0
	lui	a0, 4
	ld	s4, 1176(sp)                    # 8-byte Folded Reload
	add	s4, s4, a0
	ld	s3, 1184(sp)                    # 8-byte Folded Reload
	add	s3, s3, a0
	lui	a0, 1
	ld	t3, 1192(sp)                    # 8-byte Folded Reload
	add	t3, t3, a0
	ld	s2, 1200(sp)                    # 8-byte Folded Reload
	add	s2, s2, a0
	li	a0, 23
	ld	s9, 672(sp)                     # 8-byte Folded Reload
	bne	a1, a0, .LBB0_82
# %bb.87:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 9                           # source.c:0:9
	li	a1, 62
	li	a4, 31
	lui	t4, 1
.LBB0_88:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_91 Depth 3
                                        #         Child Loop BB0_92 Depth 4
                                        #           Child Loop BB0_93 Depth 5
                                        #           Child Loop BB0_95 Depth 5
	li	a0, 63
	mv	a5, a1
	sd	a1, 976(sp)                     # 8-byte Folded Spill
	bltu	a0, a1, .LBB0_90
# %bb.89:                               #   in Loop: Header=BB0_88 Depth=2
	li	a5, 63
.LBB0_90:                               #   in Loop: Header=BB0_88 Depth=2
	li	t2, 0
	slli	a0, a5, 16
	slli	a1, a5, 14
	ld	a3, 528(sp)                     # 8-byte Folded Reload
	add	a3, a3, a0
	sd	a3, 1144(sp)                    # 8-byte Folded Spill
	ld	a3, 576(sp)                     # 8-byte Folded Reload
	add	a3, a3, a0
	sd	a3, 1136(sp)                    # 8-byte Folded Spill
	ld	a3, 520(sp)                     # 8-byte Folded Reload
	add	a3, a3, a0
	sd	a3, 1128(sp)                    # 8-byte Folded Spill
	ld	a3, 568(sp)                     # 8-byte Folded Reload
	add	a3, a3, a0
	sd	a3, 1120(sp)                    # 8-byte Folded Spill
	ld	a3, 512(sp)                     # 8-byte Folded Reload
	add	a3, a3, a0
	sd	a3, 1112(sp)                    # 8-byte Folded Spill
	ld	a3, 560(sp)                     # 8-byte Folded Reload
	add	a3, a3, a0
	sd	a3, 1104(sp)                    # 8-byte Folded Spill
	ld	a3, 504(sp)                     # 8-byte Folded Reload
	add	a3, a3, a0
	sd	a3, 1096(sp)                    # 8-byte Folded Spill
	ld	a3, 552(sp)                     # 8-byte Folded Reload
	add	a3, a3, a0
	sd	a3, 1088(sp)                    # 8-byte Folded Spill
	ld	a3, 496(sp)                     # 8-byte Folded Reload
	add	a3, a3, a0
	sd	a3, 1080(sp)                    # 8-byte Folded Spill
	ld	a3, 584(sp)                     # 8-byte Folded Reload
	add	a6, a3, a0
	ld	a3, 544(sp)                     # 8-byte Folded Reload
	add	s2, a3, a1
	ld	a3, 536(sp)                     # 8-byte Folded Reload
	add	s3, a3, a1
	ld	a1, 600(sp)                     # 8-byte Folded Reload
	add	s4, a1, a0
	ld	a1, 592(sp)                     # 8-byte Folded Reload
	add	s1, a1, a0
	sd	a4, 968(sp)                     # 8-byte Folded Spill
	slli	a4, a4, 1
	sd	a4, 1064(sp)                    # 8-byte Folded Spill
	sd	a6, 1072(sp)                    # 8-byte Folded Spill
	sd	a5, 984(sp)                     # 8-byte Folded Spill
.LBB0_91:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_88 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_92 Depth 4
                                        #           Child Loop BB0_93 Depth 5
                                        #           Child Loop BB0_95 Depth 5
	sd	s9, 992(sp)                     # 8-byte Folded Spill
	slli	t1, s9, 2
	ld	a0, 1168(sp)                    # 8-byte Folded Reload
	add	a0, a0, t1
	sd	a0, 1152(sp)                    # 8-byte Folded Spill
	ld	a1, 816(sp)                     # 8-byte Folded Reload
	add	a1, a1, t1
	sd	t1, 1160(sp)                    # 8-byte Folded Spill
	add	t1, t1, s8
	sd	s3, 1024(sp)                    # 8-byte Folded Spill
	sd	s2, 1040(sp)                    # 8-byte Folded Spill
	sd	t2, 1048(sp)                    # 8-byte Folded Spill
	sd	a6, 1000(sp)                    # 8-byte Folded Spill
	mv	a4, a6
	sd	s1, 1008(sp)                    # 8-byte Folded Spill
	mv	s0, s1
	sd	s4, 1016(sp)                    # 8-byte Folded Spill
	mv	a3, a5
.LBB0_92:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_88 Depth=2
                                        #       Parent Loop BB0_91 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_93 Depth 5
                                        #           Child Loop BB0_95 Depth 5
	ld	a0, 1152(sp)                    # 8-byte Folded Reload
	.loc	0 944 38 is_stmt 1              # source.c:944:38
	flw	fa5, 0(a0)
	sd	a3, 1176(sp)                    # 8-byte Folded Spill
	.loc	0 944 26 is_stmt 0              # source.c:944:26
	addi	a3, a3, -62
	.loc	0 944 13                        # source.c:944:13
	slli	a3, a3, 8
	ld	t0, 1168(sp)                    # 8-byte Folded Reload
	ld	a0, 1160(sp)                    # 8-byte Folded Reload
	add	t0, t0, a0
	add	t0, t0, a3
	.loc	0 944 36                        # source.c:944:36
	fsw	fa5, 0(t0)
	.loc	0 948 17 is_stmt 1              # source.c:948:17
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a3, 8
	sd	a4, 1192(sp)                    # 8-byte Folded Spill
	sd	s0, 1184(sp)                    # 8-byte Folded Spill
	mv	a5, s4
.LBB0_93:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_88 Depth=2
                                        #       Parent Loop BB0_91 Depth=3
                                        #         Parent Loop BB0_92 Depth=4
                                        # =>        This Inner Loop Header: Depth=5
	.loc	0 956 23                        # source.c:956:23
	#APP
	vlse32.v	v1, (a5), s6
	#NO_APP
	.loc	0 957 71                        # source.c:957:71
	flw	fa5, 768(a1)
	.loc	0 957 23 is_stmt 0              # source.c:957:23
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 958 23 is_stmt 1              # source.c:958:23
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 959 71                        # source.c:959:71
	flw	fa5, 0(t0)
	.loc	0 959 23 is_stmt 0              # source.c:959:23
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 960 23 is_stmt 1              # source.c:960:23
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 961 23                        # source.c:961:23
	#APP
	vsse32.v	v2, (s0), s6
	#NO_APP
	.loc	0 962 71                        # source.c:962:71
	flw	fa5, 1536(a1)
	.loc	0 962 23 is_stmt 0              # source.c:962:23
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 963 23 is_stmt 1              # source.c:963:23
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 964 71                        # source.c:964:71
	flw	fa5, 0(t1)
	.loc	0 964 23 is_stmt 0              # source.c:964:23
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 965 23 is_stmt 1              # source.c:965:23
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 966 23                        # source.c:966:23
	#APP
	vsse32.v	v2, (a4), s6
	#NO_APP
	.loc	0 949 25                        # source.c:949:25
	add	a5, a5, t4
	add	s0, s0, t4
	addi	a3, a3, -1
	add	a4, a4, t4
	.loc	0 949 15 is_stmt 0              # source.c:949:15
	bnez	a3, .LBB0_93
# %bb.94:                               #   in Loop: Header=BB0_92 Depth=4
	.loc	0 977 17 is_stmt 1              # source.c:977:17
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	li	a6, 8
	sd	s3, 1208(sp)                    # 8-byte Folded Spill
	sd	s2, 1200(sp)                    # 8-byte Folded Spill
	ld	a3, 1072(sp)                    # 8-byte Folded Reload
	ld	a4, 1080(sp)                    # 8-byte Folded Reload
	ld	s0, 1088(sp)                    # 8-byte Folded Reload
	ld	ra, 1096(sp)                    # 8-byte Folded Reload
	ld	s11, 1104(sp)                   # 8-byte Folded Reload
	ld	s10, 1112(sp)                   # 8-byte Folded Reload
	ld	s7, 1120(sp)                    # 8-byte Folded Reload
	ld	t6, 1128(sp)                    # 8-byte Folded Reload
	ld	t5, 1136(sp)                    # 8-byte Folded Reload
	lui	a7, 1
	ld	t4, 1144(sp)                    # 8-byte Folded Reload
	ld	a0, 864(sp)                     # 8-byte Folded Reload
	li	s1, 1
	lui	s9, 2
	li	t3, 512
	li	s8, 2
	li	s5, 3
.LBB0_95:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_88 Depth=2
                                        #       Parent Loop BB0_91 Depth=3
                                        #         Parent Loop BB0_92 Depth=4
                                        # =>        This Inner Loop Header: Depth=5
	.loc	0 985 23                        # source.c:985:23
	add	a5, t5, t2
	#APP
	vlse32.v	v1, (a5), s6
	#NO_APP
	.loc	0 986 71                        # source.c:986:71
	flw	fa5, 768(a1)
	.loc	0 986 23 is_stmt 0              # source.c:986:23
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 987 23 is_stmt 1              # source.c:987:23
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 988 71                        # source.c:988:71
	flw	fa5, 0(t0)
	.loc	0 990 23                        # source.c:990:23
	add	a5, s7, t2
	.loc	0 988 23                        # source.c:988:23
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 989 23                        # source.c:989:23
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 990 23                        # source.c:990:23
	#APP
	vsse32.v	v2, (a5), s6
	#NO_APP
	.loc	0 991 71                        # source.c:991:71
	flw	fa5, 1536(a1)
	.loc	0 991 23 is_stmt 0              # source.c:991:23
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 992 23 is_stmt 1              # source.c:992:23
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 993 71                        # source.c:993:71
	flw	fa5, 0(t1)
	.loc	0 995 23                        # source.c:995:23
	add	a5, s11, t2
	.loc	0 993 23                        # source.c:993:23
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 994 23                        # source.c:994:23
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 995 23                        # source.c:995:23
	#APP
	vsse32.v	v2, (a5), s6
	#NO_APP
	.loc	0 1005 23                       # source.c:1005:23
	add	a5, t4, t2
	#APP
	vlse32.v	v1, (a5), s6
	#NO_APP
	.loc	0 1006 71                       # source.c:1006:71
	flw	fa5, 768(a1)
	.loc	0 1006 23 is_stmt 0             # source.c:1006:23
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 1007 23 is_stmt 1             # source.c:1007:23
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 1008 71                       # source.c:1008:71
	flw	fa5, 0(t0)
	.loc	0 1010 23                       # source.c:1010:23
	add	a5, t6, t2
	.loc	0 1008 23                       # source.c:1008:23
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 1009 23                       # source.c:1009:23
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 1010 23                       # source.c:1010:23
	#APP
	vsse32.v	v2, (a5), s6
	#NO_APP
	.loc	0 1011 71                       # source.c:1011:71
	flw	fa5, 1536(a1)
	.loc	0 1011 23 is_stmt 0             # source.c:1011:23
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 1012 23 is_stmt 1             # source.c:1012:23
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 1013 71                       # source.c:1013:71
	flw	fa5, 0(t1)
	.loc	0 1015 23                       # source.c:1015:23
	add	a5, s10, t2
	.loc	0 1013 23                       # source.c:1013:23
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 1014 23                       # source.c:1014:23
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 1015 23                       # source.c:1015:23
	#APP
	vsse32.v	v2, (a5), s6
	#NO_APP
	.loc	0 1016 23                       # source.c:1016:23
	add	a5, a3, t2
	#APP
	vlse32.v	v1, (a5), t3
	#NO_APP
	.loc	0 1017 23                       # source.c:1017:23
	add	a5, s0, t2
	#APP
	vlse32.v	v2, (a5), t3
	#NO_APP
	.loc	0 1019 23                       # source.c:1019:23
	add	a5, a4, t2
	.loc	0 1018 23                       # source.c:1018:23
	#APP
	vmfle.vv	v31, v2, v1
	#NO_APP
	.loc	0 1019 23                       # source.c:1019:23
	#APP
	vlse32.v	v3, (a5), t3
	#NO_APP
	.loc	0 1022 23                       # source.c:1022:23
	add	a5, ra, t2
	.loc	0 978 25                        # source.c:978:25
	add	t4, t4, a7
	add	t5, t5, a7
	add	t6, t6, a7
	add	s7, s7, a7
	add	s10, s10, a7
	add	s11, s11, a7
	add	ra, ra, s9
	add	s0, s0, s9
	add	a4, a4, s9
	.loc	0 1020 23                       # source.c:1020:23
	#APP
	vmfle.vv	v30, v3, v1
	#NO_APP
	.loc	0 1021 23                       # source.c:1021:23
	#APP
	vmand.mm	v29, v31, v30
	#NO_APP
	.loc	0 1022 23                       # source.c:1022:23
	#APP
	vlse32.v	v4, (a5), t3
	#NO_APP
	.loc	0 1023 23                       # source.c:1023:23
	#APP
	vmfle.vv	v30, v4, v1
	#NO_APP
	.loc	0 1024 23                       # source.c:1024:23
	#APP
	vmand.mm	v28, v29, v30
	#NO_APP
	.loc	0 1025 23                       # source.c:1025:23
	#APP
	vmv.v.x	v5, a0
	#NO_APP
	.loc	0 1026 23                       # source.c:1026:23
	#APP
	vmfle.vv	v30, v3, v2
	#NO_APP
	.loc	0 1027 23                       # source.c:1027:23
	#APP
	vmfle.vv	v29, v4, v2
	#NO_APP
	.loc	0 1028 23                       # source.c:1028:23
	#APP
	vmand.mm	v27, v30, v29
	#NO_APP
	.loc	0 1029 23                       # source.c:1029:23
	#APP
	vmv.v.x	v6, s8
	#NO_APP
	.loc	0 1030 23                       # source.c:1030:23
	#APP
	vmfle.vv	v30, v4, v3
	#NO_APP
	.loc	0 1031 23                       # source.c:1031:23
	#APP
	vmv.v.x	v7, s1
	#NO_APP
	.loc	0 1032 23                       # source.c:1032:23
	#APP
	vmv.v.x	v8, s5
	#NO_APP
	.loc	0 1033 23                       # source.c:1033:23
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v9, v8, v7, v0
	#NO_APP
	.loc	0 1034 23                       # source.c:1034:23
	#APP
	vmmv.m	v0, v27
	vmerge.vvm	v7, v9, v6, v0
	#NO_APP
	.loc	0 1035 23                       # source.c:1035:23
	#APP
	vmmv.m	v0, v28
	vmerge.vvm	v6, v7, v5, v0
	#NO_APP
	.loc	0 1036 23                       # source.c:1036:23
	#APP
	vsse32.v	v6, (s2), s6
	#NO_APP
	.loc	0 1037 23                       # source.c:1037:23
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v5, v2, v1, v0
	#NO_APP
	.loc	0 1038 23                       # source.c:1038:23
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v1, v4, v3, v0
	#NO_APP
	.loc	0 1039 23                       # source.c:1039:23
	#APP
	vmfle.vv	v31, v1, v5
	#NO_APP
	.loc	0 1040 23                       # source.c:1040:23
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v5, v0
	#NO_APP
	.loc	0 1041 23                       # source.c:1041:23
	#APP
	vsse32.v	v2, (s3), s6
	#NO_APP
	.loc	0 978 25                        # source.c:978:25
	add	a3, a3, s9
	add	s2, s2, a2
	addi	a6, a6, -1
	add	s3, s3, a2
	.loc	0 978 15 is_stmt 0              # source.c:978:15
	bnez	a6, .LBB0_95
# %bb.96:                               #   in Loop: Header=BB0_92 Depth=4
	.loc	0 0 15                          # source.c:0:15
	ld	a5, 1176(sp)                    # 8-byte Folded Reload
	.loc	0 942 62 is_stmt 1              # source.c:942:62
	addi	a3, a5, 1
	lui	a0, 16
	.loc	0 942 11 is_stmt 0              # source.c:942:11
	add	s4, s4, a0
	ld	s0, 1184(sp)                    # 8-byte Folded Reload
	add	s0, s0, a0
	ld	a4, 1192(sp)                    # 8-byte Folded Reload
	add	a4, a4, a0
	add	t2, t2, a0
	lui	a0, 4
	ld	s2, 1200(sp)                    # 8-byte Folded Reload
	add	s2, s2, a0
	ld	s3, 1208(sp)                    # 8-byte Folded Reload
	add	s3, s3, a0
	lui	t4, 1
	ld	a0, 1064(sp)                    # 8-byte Folded Reload
	bgeu	a0, a5, .LBB0_92
# %bb.97:                               #   in Loop: Header=BB0_91 Depth=3
	.loc	0 0 11                          # source.c:0:11
	ld	s9, 992(sp)                     # 8-byte Folded Reload
	.loc	0 940 54 is_stmt 1              # source.c:940:54
	addi	s9, s9, 1
	ld	s4, 1016(sp)                    # 8-byte Folded Reload
	.loc	0 940 9 is_stmt 0               # source.c:940:9
	addi	s4, s4, 4
	ld	s1, 1008(sp)                    # 8-byte Folded Reload
	addi	s1, s1, 4
	ld	a6, 1000(sp)                    # 8-byte Folded Reload
	addi	a6, a6, 4
	ld	t2, 1048(sp)                    # 8-byte Folded Reload
	addi	t2, t2, 4
	ld	s2, 1040(sp)                    # 8-byte Folded Reload
	addi	s2, s2, 4
	ld	s3, 1024(sp)                    # 8-byte Folded Reload
	addi	s3, s3, 4
	ld	a0, 824(sp)                     # 8-byte Folded Reload
	ld	s8, 1056(sp)                    # 8-byte Folded Reload
	ld	a5, 984(sp)                     # 8-byte Folded Reload
	bne	s9, a0, .LBB0_91
# %bb.98:                               #   in Loop: Header=BB0_88 Depth=2
	.loc	0 0 9                           # source.c:0:9
	ld	a4, 968(sp)                     # 8-byte Folded Reload
	.loc	0 938 33 is_stmt 1              # source.c:938:33
	addi	a4, a4, 1
	ld	a1, 976(sp)                     # 8-byte Folded Reload
	.loc	0 938 7 is_stmt 0               # source.c:938:7
	addi	a1, a1, 2
	li	a0, 47
	ld	s9, 672(sp)                     # 8-byte Folded Reload
	bne	a4, a0, .LBB0_88
# %bb.99:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 64 5 is_stmt 1                # source.c:64:5
	addi	s9, s9, 32
	ld	a0, 824(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 824(sp)                     # 8-byte Folded Spill
	ld	t1, 128(sp)                     # 8-byte Folded Reload
	addi	t1, t1, 128
	ld	a7, 120(sp)                     # 8-byte Folded Reload
	addi	a7, a7, 128
	ld	s1, 112(sp)                     # 8-byte Folded Reload
	addi	s1, s1, 128
	ld	a0, 416(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 416(sp)                     # 8-byte Folded Spill
	ld	a0, 664(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 664(sp)                     # 8-byte Folded Spill
	ld	s11, 144(sp)                    # 8-byte Folded Reload
	addi	s11, s11, 128
	ld	t2, 104(sp)                     # 8-byte Folded Reload
	addi	t2, t2, 128
	ld	t3, 96(sp)                      # 8-byte Folded Reload
	addi	t3, t3, 128
	ld	t5, 88(sp)                      # 8-byte Folded Reload
	addi	t5, t5, 128
	ld	a0, 408(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 408(sp)                     # 8-byte Folded Spill
	ld	a0, 400(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 400(sp)                     # 8-byte Folded Spill
	ld	a0, 392(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 392(sp)                     # 8-byte Folded Spill
	ld	a0, 384(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 384(sp)                     # 8-byte Folded Spill
	ld	a6, 256(sp)                     # 8-byte Folded Reload
	addi	a6, a6, 128
	ld	a4, 248(sp)                     # 8-byte Folded Reload
	addi	a4, a4, 128
	ld	a3, 240(sp)                     # 8-byte Folded Reload
	addi	a3, a3, 128
	ld	t6, 232(sp)                     # 8-byte Folded Reload
	addi	t6, t6, 128
	ld	s3, 224(sp)                     # 8-byte Folded Reload
	addi	s3, s3, 128
	ld	s5, 216(sp)                     # 8-byte Folded Reload
	addi	s5, s5, 128
	ld	s8, 208(sp)                     # 8-byte Folded Reload
	addi	s8, s8, 128
	ld	a2, 200(sp)                     # 8-byte Folded Reload
	addi	a2, a2, 128
	ld	a0, 376(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 376(sp)                     # 8-byte Folded Spill
	ld	a5, 192(sp)                     # 8-byte Folded Reload
	addi	a5, a5, 128
	ld	a0, 368(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 368(sp)                     # 8-byte Folded Spill
	ld	a0, 360(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 360(sp)                     # 8-byte Folded Spill
	ld	a0, 352(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 352(sp)                     # 8-byte Folded Spill
	ld	a0, 344(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 344(sp)                     # 8-byte Folded Spill
	ld	a0, 336(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 336(sp)                     # 8-byte Folded Spill
	ld	a0, 328(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 328(sp)                     # 8-byte Folded Spill
	ld	s2, 184(sp)                     # 8-byte Folded Reload
	addi	s2, s2, 128
	ld	a0, 320(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 320(sp)                     # 8-byte Folded Spill
	ld	a0, 312(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 312(sp)                     # 8-byte Folded Spill
	ld	s0, 176(sp)                     # 8-byte Folded Reload
	addi	s0, s0, 128
	ld	a0, 304(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 304(sp)                     # 8-byte Folded Spill
	ld	a0, 296(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 296(sp)                     # 8-byte Folded Spill
	ld	a0, 288(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 288(sp)                     # 8-byte Folded Spill
	ld	a0, 280(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 280(sp)                     # 8-byte Folded Spill
	ld	a0, 656(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 656(sp)                     # 8-byte Folded Spill
	ld	a0, 632(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 632(sp)                     # 8-byte Folded Spill
	ld	a0, 264(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 264(sp)                     # 8-byte Folded Spill
	ld	a0, 272(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 272(sp)                     # 8-byte Folded Spill
	ld	ra, 136(sp)                     # 8-byte Folded Reload
	addi	ra, ra, 1
	ld	a0, 624(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 624(sp)                     # 8-byte Folded Spill
	ld	a0, 616(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 616(sp)                     # 8-byte Folded Spill
	ld	a0, 608(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 608(sp)                     # 8-byte Folded Spill
	ld	a0, 448(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 448(sp)                     # 8-byte Folded Spill
	ld	a0, 440(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 440(sp)                     # 8-byte Folded Spill
	ld	a0, 432(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 432(sp)                     # 8-byte Folded Spill
	ld	a0, 424(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 424(sp)                     # 8-byte Folded Spill
	ld	a0, 472(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 472(sp)                     # 8-byte Folded Spill
	ld	a0, 464(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 464(sp)                     # 8-byte Folded Spill
	ld	a0, 456(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 456(sp)                     # 8-byte Folded Spill
	ld	a0, 600(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 600(sp)                     # 8-byte Folded Spill
	ld	a0, 592(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 592(sp)                     # 8-byte Folded Spill
	ld	a0, 584(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 584(sp)                     # 8-byte Folded Spill
	ld	a0, 528(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 528(sp)                     # 8-byte Folded Spill
	ld	a0, 576(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 576(sp)                     # 8-byte Folded Spill
	ld	a0, 520(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 520(sp)                     # 8-byte Folded Spill
	ld	a0, 568(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 568(sp)                     # 8-byte Folded Spill
	ld	a0, 512(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 512(sp)                     # 8-byte Folded Spill
	ld	a0, 560(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 560(sp)                     # 8-byte Folded Spill
	ld	a0, 504(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 504(sp)                     # 8-byte Folded Spill
	ld	a0, 552(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 552(sp)                     # 8-byte Folded Spill
	ld	a0, 496(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 496(sp)                     # 8-byte Folded Spill
	ld	a0, 544(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 544(sp)                     # 8-byte Folded Spill
	ld	a0, 80(sp)                      # 8-byte Folded Reload
	andi	a0, a0, 1
	ld	a1, 536(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 128
	sd	a1, 536(sp)                     # 8-byte Folded Spill
	li	a1, 0
	lui	s4, 2
	beqz	a0, .LBB0_100
	j	.LBB0_1
.LBB0_100:
	.loc	0 1058 1 epilogue_begin         # source.c:1058:1
	ld	ra, 1352(sp)                    # 8-byte Folded Reload
	ld	s0, 1344(sp)                    # 8-byte Folded Reload
	ld	s1, 1336(sp)                    # 8-byte Folded Reload
	ld	s2, 1328(sp)                    # 8-byte Folded Reload
	ld	s3, 1320(sp)                    # 8-byte Folded Reload
	ld	s4, 1312(sp)                    # 8-byte Folded Reload
	ld	s5, 1304(sp)                    # 8-byte Folded Reload
	ld	s6, 1296(sp)                    # 8-byte Folded Reload
	ld	s7, 1288(sp)                    # 8-byte Folded Reload
	ld	s8, 1280(sp)                    # 8-byte Folded Reload
	ld	s9, 1272(sp)                    # 8-byte Folded Reload
	ld	s10, 1264(sp)                   # 8-byte Folded Reload
	ld	s11, 1256(sp)                   # 8-byte Folded Reload
	fld	fs0, 1248(sp)                   # 8-byte Folded Reload
	fld	fs1, 1240(sp)                   # 8-byte Folded Reload
	fld	fs2, 1232(sp)                   # 8-byte Folded Reload
	fld	fs3, 1224(sp)                   # 8-byte Folded Reload
	fld	fs4, 1216(sp)                   # 8-byte Folded Reload
	.cfi_restore ra
	.cfi_restore s0
	.cfi_restore s1
	.cfi_restore s2
	.cfi_restore s3
	.cfi_restore s4
	.cfi_restore s5
	.cfi_restore s6
	.cfi_restore s7
	.cfi_restore s8
	.cfi_restore s9
	.cfi_restore s10
	.cfi_restore s11
	.cfi_restore fs0
	.cfi_restore fs1
	.cfi_restore fs2
	.cfi_restore fs3
	.cfi_restore fs4
	addi	sp, sp, 1360
	.cfi_def_cfa_offset 0
	ret
.Ltmp2:
.Lfunc_end0:
	.size	forward_relu_bn_pool, .Lfunc_end0-forward_relu_bn_pool
	.cfi_endproc
                                        # -- End function
	.type	O,@object                       # @O
	.section	.bss.O,"aw",@nobits
	.globl	O
	.p2align	2, 0x0
O:
	.zero	2097152
	.size	O, 2097152

	.type	I,@object                       # @I
	.section	.bss.I,"aw",@nobits
	.globl	I
	.p2align	2, 0x0
I:
	.zero	2654208
	.size	I, 2654208

	.type	W,@object                       # @W
	.section	.bss.W,"aw",@nobits
	.globl	W
	.p2align	2, 0x0
W:
	.zero	147456
	.size	W, 147456

	.type	R,@object                       # @R
	.section	.bss.R,"aw",@nobits
	.globl	R
	.p2align	2, 0x0
R:
	.zero	2097152
	.size	R, 2097152

	.type	bn_invstd,@object               # @bn_invstd
	.section	.bss.bn_invstd,"aw",@nobits
	.globl	bn_invstd
	.p2align	2, 0x0
bn_invstd:
	.zero	8192
	.size	bn_invstd, 8192

	.type	Xnorm,@object                   # @Xnorm
	.section	.bss.Xnorm,"aw",@nobits
	.globl	Xnorm
	.p2align	2, 0x0
Xnorm:
	.zero	2097152
	.size	Xnorm, 2097152

	.type	Y,@object                       # @Y
	.section	.bss.Y,"aw",@nobits
	.globl	Y
	.p2align	2, 0x0
Y:
	.zero	2097152
	.size	Y, 2097152

	.type	PoolIdx,@object                 # @PoolIdx
	.section	.bss.PoolIdx,"aw",@nobits
	.globl	PoolIdx
	.p2align	2, 0x0
PoolIdx:
	.zero	524288
	.size	PoolIdx, 524288

	.type	P,@object                       # @P
	.section	.bss.P,"aw",@nobits
	.globl	P
	.p2align	2, 0x0
P:
	.zero	524288
	.size	P, 524288

	.type	.L_MergedGlobals,@object        # @_MergedGlobals
	.section	.bss..L_MergedGlobals,"aw",@nobits
	.p2align	2, 0x0
.L_MergedGlobals:
	.zero	1792
	.size	.L_MergedGlobals, 1792

	.type	.L_MergedGlobals.1,@object      # @_MergedGlobals.1
	.section	.bss..L_MergedGlobals.1,"aw",@nobits
	.p2align	2, 0x0
.L_MergedGlobals.1:
	.zero	512
	.size	.L_MergedGlobals.1, 512

	.globl	bn_sqsum
.set bn_sqsum, .L_MergedGlobals
	.size	bn_sqsum, 256
	.globl	bias
.set bias, .L_MergedGlobals+256
	.size	bias, 256
	.globl	bn_sum
.set bn_sum, .L_MergedGlobals+512
	.size	bn_sum, 256
	.globl	bn_mean
.set bn_mean, .L_MergedGlobals+768
	.size	bn_mean, 256
	.globl	bn_running_mean
.set bn_running_mean, .L_MergedGlobals+1024
	.size	bn_running_mean, 256
	.globl	bn_var
.set bn_var, .L_MergedGlobals+1280
	.size	bn_var, 256
	.globl	bn_gamma
.set bn_gamma, .L_MergedGlobals+1536
	.size	bn_gamma, 256
	.globl	bn_beta
.set bn_beta, .L_MergedGlobals.1
	.size	bn_beta, 256
	.globl	bn_running_var
.set bn_running_var, .L_MergedGlobals.1+256
	.size	bn_running_var, 256
	.section	.debug_abbrev,"",@progbits
	.byte	1                               # Abbreviation Code
	.byte	17                              # DW_TAG_compile_unit
	.byte	0                               # DW_CHILDREN_no
	.byte	37                              # DW_AT_producer
	.byte	37                              # DW_FORM_strx1
	.byte	19                              # DW_AT_language
	.byte	5                               # DW_FORM_data2
	.byte	3                               # DW_AT_name
	.byte	37                              # DW_FORM_strx1
	.byte	114                             # DW_AT_str_offsets_base
	.byte	23                              # DW_FORM_sec_offset
	.byte	16                              # DW_AT_stmt_list
	.byte	23                              # DW_FORM_sec_offset
	.byte	27                              # DW_AT_comp_dir
	.byte	37                              # DW_FORM_strx1
	.byte	17                              # DW_AT_low_pc
	.byte	27                              # DW_FORM_addrx
	.byte	18                              # DW_AT_high_pc
	.byte	6                               # DW_FORM_data4
	.byte	115                             # DW_AT_addr_base
	.byte	23                              # DW_FORM_sec_offset
	.byte	0                               # EOM(1)
	.byte	0                               # EOM(2)
	.byte	0                               # EOM(3)
	.section	.debug_info,"",@progbits
.Lcu_begin0:
	.word	.Ldebug_info_end0-.Ldebug_info_start0 # Length of Unit
.Ldebug_info_start0:
	.half	5                               # DWARF version number
	.byte	1                               # DWARF Unit Type
	.byte	8                               # Address Size (in bytes)
	.word	.debug_abbrev                   # Offset Into Abbrev. Section
	.byte	1                               # Abbrev [1] 0xc:0x17 DW_TAG_compile_unit
	.byte	0                               # DW_AT_producer
	.half	12                              # DW_AT_language
	.byte	1                               # DW_AT_name
	.word	.Lstr_offsets_base0             # DW_AT_str_offsets_base
	.word	.Lline_table_start0             # DW_AT_stmt_list
	.byte	2                               # DW_AT_comp_dir
	.byte	0                               # DW_AT_low_pc
	.word	.Lfunc_end0-.Lfunc_begin0       # DW_AT_high_pc
	.word	.Laddr_table_base0              # DW_AT_addr_base
.Ldebug_info_end0:
	.section	.debug_str_offsets,"",@progbits
	.word	16                              # Length of String Offsets Set
	.half	5
	.half	0
.Lstr_offsets_base0:
	.section	.debug_str,"MS",@progbits,1
.Linfo_string0:
	.asciz	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)" # string offset=0
.Linfo_string1:
	.asciz	"source.c"                      # string offset=105
.Linfo_string2:
	.asciz	"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/fusion/four_variants_20261116/validation_simple_placement/NHWC_H1_simple" # string offset=114
	.section	.debug_str_offsets,"",@progbits
	.word	.Linfo_string0
	.word	.Linfo_string1
	.word	.Linfo_string2
	.section	.debug_addr,"",@progbits
	.word	.Ldebug_addr_end0-.Ldebug_addr_start0 # Length of contribution
.Ldebug_addr_start0:
	.half	5                               # DWARF version number
	.byte	8                               # Address size
	.byte	0                               # Segment selector size
.Laddr_table_base0:
	.quad	.Lfunc_begin0
.Ldebug_addr_end0:
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
	.addrsig_sym O
	.addrsig_sym I
	.addrsig_sym W
	.addrsig_sym R
	.addrsig_sym bn_invstd
	.addrsig_sym Xnorm
	.addrsig_sym Y
	.addrsig_sym PoolIdx
	.addrsig_sym P
	.addrsig_sym .L_MergedGlobals
	.addrsig_sym .L_MergedGlobals.1
	.section	.debug_line,"",@progbits
.Lline_table_start0:
