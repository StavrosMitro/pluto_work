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
	.file	0 "/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/fusion/four_variants_20261116/validation_simple_placement/NHWC_H4_simple" "source.c" md5 0x7bd280e851a04ad5b5841b4e22205faf
	.loc	0 27 0                          # source.c:27:0
	.cfi_sections .debug_frame
	.cfi_startproc
# %bb.0:
	addi	sp, sp, -1216
	.cfi_def_cfa_offset 1216
	sd	ra, 1208(sp)                    # 8-byte Folded Spill
	sd	s0, 1200(sp)                    # 8-byte Folded Spill
	sd	s1, 1192(sp)                    # 8-byte Folded Spill
	sd	s2, 1184(sp)                    # 8-byte Folded Spill
	sd	s3, 1176(sp)                    # 8-byte Folded Spill
	sd	s4, 1168(sp)                    # 8-byte Folded Spill
	sd	s5, 1160(sp)                    # 8-byte Folded Spill
	sd	s6, 1152(sp)                    # 8-byte Folded Spill
	sd	s7, 1144(sp)                    # 8-byte Folded Spill
	sd	s8, 1136(sp)                    # 8-byte Folded Spill
	sd	s9, 1128(sp)                    # 8-byte Folded Spill
	sd	s10, 1120(sp)                   # 8-byte Folded Spill
	sd	s11, 1112(sp)                   # 8-byte Folded Spill
	fsd	fs0, 1104(sp)                   # 8-byte Folded Spill
	fsd	fs1, 1096(sp)                   # 8-byte Folded Spill
	fsd	fs2, 1088(sp)                   # 8-byte Folded Spill
	fsd	fs3, 1080(sp)                   # 8-byte Folded Spill
	fsd	fs4, 1072(sp)                   # 8-byte Folded Spill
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
	li	s8, 0
.Lpcrel_hi0:
	auipc	a7, %pcrel_hi(W)
	lui	s10, 1
	lui	s11, 2
.Lpcrel_hi1:
	auipc	a1, %pcrel_hi(R)
	lui	a6, 1048080
	lui	t1, 1048546
.Lpcrel_hi2:
	auipc	a4, %pcrel_hi(Xnorm)
.Lpcrel_hi3:
	auipc	a5, %pcrel_hi(Y)
	lui	s6, 1047584
.Lpcrel_hi4:
	auipc	s1, %pcrel_hi(.L_MergedGlobals)
	li	s7, 1
.Lpcrel_hi5:
	auipc	a2, %pcrel_hi(O)
.Lpcrel_hi6:
	auipc	a0, %pcrel_hi(bn_invstd)
	fmv.w.x	fs0, zero
	li	t0, 5
	lui	t2, 233472
	lui	a3, 260096
	addi	t4, a7, %pcrel_lo(.Lpcrel_hi0)
	addi	a1, a1, %pcrel_lo(.Lpcrel_hi1)
	addi	a4, a4, %pcrel_lo(.Lpcrel_hi2)
	addi	a5, a5, %pcrel_lo(.Lpcrel_hi3)
	sd	a5, 416(sp)                     # 8-byte Folded Spill
	addi	ra, s1, %pcrel_lo(.Lpcrel_hi4)
	addi	a7, a2, %pcrel_lo(.Lpcrel_hi5)
	li	a2, 0
	addi	s1, a0, %pcrel_lo(.Lpcrel_hi6)
	li	a0, 1
	sd	a0, 128(sp)                     # 8-byte Folded Spill
	slli	a0, s7, 32
	slli	t0, t0, 10
	sd	t0, 704(sp)                     # 8-byte Folded Spill
	fmv.w.x	fs1, t2
	fmv.w.x	fs2, a3
	add	a6, a6, a1
	sd	a6, 488(sp)                     # 8-byte Folded Spill
	add	a3, a1, t1
	sd	a3, 480(sp)                     # 8-byte Folded Spill
	add	a3, a4, t1
	sd	a3, 472(sp)                     # 8-byte Folded Spill
	add	t1, t1, a5
	sd	t1, 464(sp)                     # 8-byte Folded Spill
	sd	a1, 528(sp)                     # 8-byte Folded Spill
	add	a1, a1, s6
	sd	a1, 456(sp)                     # 8-byte Folded Spill
	sd	a4, 24(sp)                      # 8-byte Folded Spill
	add	a4, a4, s6
	sd	a4, 448(sp)                     # 8-byte Folded Spill
	add	a5, a5, s6
	sd	a5, 440(sp)                     # 8-byte Folded Spill
	addi	a0, a0, -2
	sd	a0, 496(sp)                     # 8-byte Folded Spill
	lui	a6, 16
	lui	t0, 15
	lui	t1, 14
	lui	t2, 13
	lui	s6, 23
	lui	s7, 22
	lui	t5, 20
	lui	t6, 31
	lui	s2, 30
	lui	s3, 29
	lui	s4, 28
	lui	s5, 27
	li	s9, 256
	li	a0, 9
	li	a1, 19
	slli	a0, a0, 9
	slli	a1, a1, 8
	sd	a1, 696(sp)                     # 8-byte Folded Spill
	lui	a3, 7
	add	a3, a3, t4
	lui	s0, 6
	add	s0, s0, t4
	lui	a1, 5
	add	a1, a1, t4
	lui	t3, 4
	add	t3, t3, t4
	sd	t3, 408(sp)                     # 8-byte Folded Spill
	add	a4, t4, s10
	sd	a4, 400(sp)                     # 8-byte Folded Spill
	add	a4, t4, s11
	lui	a5, 3
	add	a5, a5, t4
	sd	a5, 392(sp)                     # 8-byte Folded Spill
	lui	a5, 11
	add	a5, a5, t4
	sd	a5, 384(sp)                     # 8-byte Folded Spill
	lui	a5, 10
	add	a5, a5, t4
	sd	a5, 376(sp)                     # 8-byte Folded Spill
	lui	a5, 9
	add	a5, a5, t4
	sd	a5, 368(sp)                     # 8-byte Folded Spill
	lui	a5, 8
	add	a5, a5, t4
	sd	a5, 360(sp)                     # 8-byte Folded Spill
	lui	a5, 19
	add	a5, a5, t4
	sd	a5, 352(sp)                     # 8-byte Folded Spill
	lui	a5, 18
	add	a5, a5, t4
	sd	a5, 344(sp)                     # 8-byte Folded Spill
	lui	a5, 17
	add	a5, a5, t4
	sd	a5, 336(sp)                     # 8-byte Folded Spill
	add	a6, a6, t4
	add	t0, t0, t4
	add	t1, t1, t4
	sd	t1, 328(sp)                     # 8-byte Folded Spill
	mv	t1, a0
	add	t2, t2, t4
	lui	a0, 12
	add	a0, a0, t4
	sd	a0, 320(sp)                     # 8-byte Folded Spill
	add	s6, s6, t4
	sd	s6, 312(sp)                     # 8-byte Folded Spill
	add	s7, s7, t4
	sd	s7, 304(sp)                     # 8-byte Folded Spill
	lui	a0, 21
	add	a0, a0, t4
	sd	a0, 296(sp)                     # 8-byte Folded Spill
	add	t5, t5, t4
	sd	t5, 288(sp)                     # 8-byte Folded Spill
	add	t6, t6, t4
	sd	t6, 280(sp)                     # 8-byte Folded Spill
	add	s2, s2, t4
	sd	s2, 272(sp)                     # 8-byte Folded Spill
	mv	s2, t2
	add	s3, s3, t4
	sd	s3, 264(sp)                     # 8-byte Folded Spill
	add	s4, s4, t4
	sd	s4, 256(sp)                     # 8-byte Folded Spill
	add	s5, s5, t4
	sd	s5, 248(sp)                     # 8-byte Folded Spill
	lui	a0, 26
	add	a0, a0, t4
	sd	a0, 240(sp)                     # 8-byte Folded Spill
	lui	a0, 25
	add	a0, a0, t4
	sd	a0, 232(sp)                     # 8-byte Folded Spill
	lui	a0, 24
	add	a0, a0, t4
	sd	a0, 224(sp)                     # 8-byte Folded Spill
	lui	a0, 35
	add	a0, a0, t4
	sd	a0, 216(sp)                     # 8-byte Folded Spill
	lui	a0, 34
	add	a0, a0, t4
	sd	a0, 208(sp)                     # 8-byte Folded Spill
	lui	a0, 33
	add	a0, a0, t4
	sd	a0, 200(sp)                     # 8-byte Folded Spill
	lui	a0, 32
	add	a0, a0, t4
	sd	a0, 192(sp)                     # 8-byte Folded Spill
	addi	a0, ra, 1280
	sd	a0, 184(sp)                     # 8-byte Folded Spill
	sd	s1, 8(sp)                       # 8-byte Folded Spill
	sd	s1, 176(sp)                     # 8-byte Folded Spill
	sd	a7, 16(sp)                      # 8-byte Folded Spill
	mv	s5, a7
	mv	t5, a1
	mv	t2, s0
	mv	s1, a3
	li	a0, 32
	sd	a0, 688(sp)                     # 8-byte Folded Spill
	sd	ra, 680(sp)                     # 8-byte Folded Spill
	sd	t1, 880(sp)                     # 8-byte Folded Spill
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
                                        #       Child Loop BB0_85 Depth 3
                                        #         Child Loop BB0_86 Depth 4
                                        #           Child Loop BB0_87 Depth 5
	sd	t0, 160(sp)                     # 8-byte Folded Spill
	sd	a6, 168(sp)                     # 8-byte Folded Spill
	li	a1, 0
	sd	a2, 112(sp)                     # 8-byte Folded Spill
.Ltmp0:
	.loc	0 68 13 prologue_end            # source.c:68:13
	slli	a0, a2, 7
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 75 59                         # source.c:75:59
	slli	a6, s8, 2
	.loc	0 92 59                         # source.c:92:59
	addi	s0, ra, 256
	.loc	0 74 17                         # source.c:74:17
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	.loc	0 75 59                         # source.c:75:59
	add	a3, ra, a6
	addi	a2, a6, 64
	mv	t6, a4
	.loc	0 92 59                         # source.c:92:59
	add	a5, s0, a6
	sd	a3, 56(sp)                      # 8-byte Folded Spill
	.loc	0 75 17                         # source.c:75:17
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	.loc	0 75 59 is_stmt 0               # source.c:75:59
	add	a3, ra, a2
	.loc	0 74 17 is_stmt 1               # source.c:74:17
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	sd	a3, 64(sp)                      # 8-byte Folded Spill
	.loc	0 75 17                         # source.c:75:17
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	.loc	0 86 13                         # source.c:86:13
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 92 17                         # source.c:92:17
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	ld	a5, 16(sp)                      # 8-byte Folded Reload
	sd	a6, 432(sp)                     # 8-byte Folded Spill
	.loc	0 93 59                         # source.c:93:59
	add	a6, a6, a5
	.loc	0 92 59                         # source.c:92:59
	add	s0, s0, a2
	sd	a6, 1064(sp)                    # 8-byte Folded Spill
	.loc	0 93 17                         # source.c:93:17
	#APP
	vse32.v	v1, (a6)
	#NO_APP
	.loc	0 92 17                         # source.c:92:17
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	.loc	0 93 59                         # source.c:93:59
	add	a2, a2, a5
	sd	a2, 1056(sp)                    # 8-byte Folded Spill
	.loc	0 93 17 is_stmt 0               # source.c:93:17
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	.loc	0 103 11 is_stmt 1              # source.c:103:11
	#APP
	vsetivli	zero, 16, e32, m1, tu, ma
	#NO_APP
	ld	a2, 8(sp)                       # 8-byte Folded Reload
	.loc	0 68 13                         # source.c:68:13
	add	a0, a0, a2
	addi	a0, a0, 128
	sd	a0, 120(sp)                     # 8-byte Folded Spill
	.loc	0 69 44                         # source.c:69:44
	addi	a0, s8, 16
	sd	a0, 1048(sp)                    # 8-byte Folded Spill
	li	t3, 128
	ld	a0, 408(sp)                     # 8-byte Folded Reload
	ld	s0, 400(sp)                     # 8-byte Folded Reload
	ld	a4, 392(sp)                     # 8-byte Folded Reload
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	.loc	0 117 59                        # source.c:117:59
	add	a2, s5, a1
	flw	fa5, 0(a2)
.Lpcrel_hi7:
	.loc	0 120 21                        # source.c:120:21
	auipc	a3, %pcrel_hi(I)
	.loc	0 121 21                        # source.c:121:21
	add	a5, t4, a1
	.loc	0 120 21                        # source.c:120:21
	addi	a7, a3, %pcrel_lo(.Lpcrel_hi7)
	.loc	0 117 19                        # source.c:117:19
	#APP
	vfmv.s.f	v0, fa5
	#NO_APP
	.loc	0 120 21                        # source.c:120:21
	#APP
	vle32.v	v1, (a7)
	#NO_APP
	.loc	0 121 21                        # source.c:121:21
	#APP
	vlse32.v	v2, (a5), s9
	#NO_APP
	.loc	0 120 21                        # source.c:120:21
	addi	a3, a7, 64
	.loc	0 122 21                        # source.c:122:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 123 21                        # source.c:123:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 120 21                        # source.c:120:21
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 121 21                        # source.c:121:21
	add	a3, s0, a1
	#APP
	vlse32.v	v2, (a3), s9
	#NO_APP
	.loc	0 120 21                        # source.c:120:21
	addi	a3, a7, 128
	.loc	0 122 21                        # source.c:122:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 123 21                        # source.c:123:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 120 21                        # source.c:120:21
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 121 21                        # source.c:121:21
	add	a3, t6, a1
	#APP
	vlse32.v	v2, (a3), s9
	#NO_APP
	.loc	0 120 21                        # source.c:120:21
	addi	a3, a7, 192
	.loc	0 122 21                        # source.c:122:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 123 21                        # source.c:123:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 120 21                        # source.c:120:21
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 121 21                        # source.c:121:21
	add	a3, a4, a1
	#APP
	vlse32.v	v2, (a3), s9
	#NO_APP
	.loc	0 122 21                        # source.c:122:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 123 21                        # source.c:123:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 126 19                        # source.c:126:19
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	.loc	0 120 21                        # source.c:120:21
	addi	a3, a7, 256
	.loc	0 126 19                        # source.c:126:19
	fsw	fa5, 0(a2)
	.loc	0 117 19                        # source.c:117:19
	#APP
	vfmv.s.f	v0, fa5
	#NO_APP
	.loc	0 120 21                        # source.c:120:21
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 121 21                        # source.c:121:21
	add	a3, a0, a1
	#APP
	vlse32.v	v2, (a3), s9
	#NO_APP
	.loc	0 120 21                        # source.c:120:21
	addi	a3, a7, 320
	.loc	0 122 21                        # source.c:122:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 123 21                        # source.c:123:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 120 21                        # source.c:120:21
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 121 21                        # source.c:121:21
	add	a3, t5, a1
	#APP
	vlse32.v	v2, (a3), s9
	#NO_APP
	.loc	0 120 21                        # source.c:120:21
	addi	a3, a7, 384
	.loc	0 122 21                        # source.c:122:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 123 21                        # source.c:123:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 120 21                        # source.c:120:21
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 121 21                        # source.c:121:21
	add	a3, t2, a1
	#APP
	vlse32.v	v2, (a3), s9
	#NO_APP
	.loc	0 120 21                        # source.c:120:21
	addi	a3, a7, 448
	.loc	0 122 21                        # source.c:122:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 123 21                        # source.c:123:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 120 21                        # source.c:120:21
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 121 21                        # source.c:121:21
	add	a3, s1, a1
	#APP
	vlse32.v	v2, (a3), s9
	#NO_APP
	.loc	0 122 21                        # source.c:122:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 123 21                        # source.c:123:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 126 19                        # source.c:126:19
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	.loc	0 107 35                        # source.c:107:35
	addi	a1, a1, 4
	.loc	0 126 19                        # source.c:126:19
	fsw	fa5, 0(a2)
	.loc	0 107 13                        # source.c:107:13
	bne	a1, t3, .LBB0_2
# %bb.3:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 13 is_stmt 0                # source.c:0:13
	sd	s2, 152(sp)                     # 8-byte Folded Spill
	sd	t6, 72(sp)                      # 8-byte Folded Spill
	sd	t5, 80(sp)                      # 8-byte Folded Spill
	sd	t2, 88(sp)                      # 8-byte Folded Spill
	sd	s1, 96(sp)                      # 8-byte Folded Spill
	sd	t4, 104(sp)                     # 8-byte Folded Spill
	li	a1, 0
	ld	t2, 696(sp)                     # 8-byte Folded Reload
	ld	a4, 384(sp)                     # 8-byte Folded Reload
	ld	a5, 376(sp)                     # 8-byte Folded Reload
	ld	a0, 368(sp)                     # 8-byte Folded Reload
	ld	s0, 360(sp)                     # 8-byte Folded Reload
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	.loc	0 117 59 is_stmt 1              # source.c:117:59
	add	a2, s5, a1
	flw	fa5, 0(a2)
	.loc	0 120 21                        # source.c:120:21
	addi	a3, a7, 512
	.loc	0 117 19                        # source.c:117:19
	#APP
	vfmv.s.f	v0, fa5
	#NO_APP
	.loc	0 120 21                        # source.c:120:21
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 121 21                        # source.c:121:21
	add	a3, s0, a1
	#APP
	vlse32.v	v2, (a3), s9
	#NO_APP
	.loc	0 120 21                        # source.c:120:21
	addi	a3, a7, 576
	.loc	0 122 21                        # source.c:122:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 123 21                        # source.c:123:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 120 21                        # source.c:120:21
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 121 21                        # source.c:121:21
	add	a3, a0, a1
	#APP
	vlse32.v	v2, (a3), s9
	#NO_APP
	.loc	0 120 21                        # source.c:120:21
	addi	a3, a7, 640
	.loc	0 122 21                        # source.c:122:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 123 21                        # source.c:123:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 120 21                        # source.c:120:21
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 121 21                        # source.c:121:21
	add	a3, a5, a1
	#APP
	vlse32.v	v2, (a3), s9
	#NO_APP
	.loc	0 120 21                        # source.c:120:21
	addi	a3, a7, 704
	.loc	0 122 21                        # source.c:122:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 123 21                        # source.c:123:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 120 21                        # source.c:120:21
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 121 21                        # source.c:121:21
	add	a3, a4, a1
	#APP
	vlse32.v	v2, (a3), s9
	#NO_APP
	.loc	0 122 21                        # source.c:122:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 123 21                        # source.c:123:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 126 19                        # source.c:126:19
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	.loc	0 107 35                        # source.c:107:35
	addi	a1, a1, 4
	.loc	0 126 19                        # source.c:126:19
	fsw	fa5, 0(a2)
	.loc	0 107 13                        # source.c:107:13
	bne	a1, t3, .LBB0_4
# %bb.5:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 139 11                        # source.c:139:11
	#APP
	vsetivli	zero, 16, e32, m1, tu, ma
	#NO_APP
	li	a1, 0
	ld	t4, 352(sp)                     # 8-byte Folded Reload
	ld	t5, 344(sp)                     # 8-byte Folded Reload
	ld	t6, 336(sp)                     # 8-byte Folded Reload
	ld	s2, 168(sp)                     # 8-byte Folded Reload
	ld	s3, 160(sp)                     # 8-byte Folded Reload
	ld	s4, 328(sp)                     # 8-byte Folded Reload
	ld	s6, 152(sp)                     # 8-byte Folded Reload
	ld	a0, 320(sp)                     # 8-byte Folded Reload
.LBB0_6:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	.loc	0 153 59                        # source.c:153:59
	add	a2, s5, a1
	.loc	0 156 21                        # source.c:156:21
	add	a3, a7, t1
	.loc	0 157 21                        # source.c:157:21
	add	a5, a0, a1
	addiw	s7, s10, 576
	add	a4, s6, a1
	.loc	0 153 59                        # source.c:153:59
	flw	fa5, 0(a2)
	addiw	a6, s10, 640
	.loc	0 157 21                        # source.c:157:21
	add	s0, s4, a1
	addiw	t0, s10, 704
	.loc	0 153 19                        # source.c:153:19
	#APP
	vfmv.s.f	v0, fa5
	#NO_APP
	.loc	0 156 21                        # source.c:156:21
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 157 21                        # source.c:157:21
	add	a3, s3, a1
	#APP
	vlse32.v	v2, (a5), s9
	#NO_APP
	.loc	0 156 21                        # source.c:156:21
	add	a5, a7, s7
	.loc	0 158 21                        # source.c:158:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 159 21                        # source.c:159:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 156 21                        # source.c:156:21
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	add	a5, a7, t2
	.loc	0 157 21                        # source.c:157:21
	#APP
	vlse32.v	v2, (a4), s9
	#NO_APP
	.loc	0 156 21                        # source.c:156:21
	add	a4, a7, a6
	.loc	0 158 21                        # source.c:158:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 159 21                        # source.c:159:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 156 21                        # source.c:156:21
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	add	a4, a7, t0
	.loc	0 157 21                        # source.c:157:21
	#APP
	vlse32.v	v2, (s0), s9
	#NO_APP
	.loc	0 158 21                        # source.c:158:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 159 21                        # source.c:159:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 156 21                        # source.c:156:21
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 157 21                        # source.c:157:21
	#APP
	vlse32.v	v2, (a3), s9
	#NO_APP
	.loc	0 158 21                        # source.c:158:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 159 21                        # source.c:159:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 162 19                        # source.c:162:19
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	.loc	0 157 21                        # source.c:157:21
	add	a3, s2, a1
	addiw	s0, s10, 832
	add	a4, t6, a1
	.loc	0 162 19                        # source.c:162:19
	fsw	fa5, 0(a2)
	.loc	0 153 19                        # source.c:153:19
	#APP
	vfmv.s.f	v0, fa5
	#NO_APP
	.loc	0 156 21                        # source.c:156:21
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	addiw	a5, s10, 896
	.loc	0 157 21                        # source.c:157:21
	#APP
	vlse32.v	v2, (a3), s9
	#NO_APP
	.loc	0 156 21                        # source.c:156:21
	add	a3, a7, s0
	.loc	0 158 21                        # source.c:158:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 159 21                        # source.c:159:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 156 21                        # source.c:156:21
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 157 21                        # source.c:157:21
	add	a3, t5, a1
	#APP
	vlse32.v	v2, (a4), s9
	#NO_APP
	mv	a4, a5
	.loc	0 156 21                        # source.c:156:21
	add	a5, a5, a7
	.loc	0 158 21                        # source.c:158:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 159 21                        # source.c:159:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 156 21                        # source.c:156:21
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	addiw	a5, s10, 960
	.loc	0 157 21                        # source.c:157:21
	#APP
	vlse32.v	v2, (a3), s9
	#NO_APP
	.loc	0 156 21                        # source.c:156:21
	add	a3, a7, a5
	.loc	0 158 21                        # source.c:158:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 159 21                        # source.c:159:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 156 21                        # source.c:156:21
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 157 21                        # source.c:157:21
	add	a3, t4, a1
	#APP
	vlse32.v	v2, (a3), s9
	#NO_APP
	.loc	0 158 21                        # source.c:158:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 159 21                        # source.c:159:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 162 19                        # source.c:162:19
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	.loc	0 143 35                        # source.c:143:35
	addi	a1, a1, 4
	.loc	0 162 19                        # source.c:162:19
	fsw	fa5, 0(a2)
	.loc	0 143 13                        # source.c:143:13
	bne	a1, t3, .LBB0_6
# %bb.7:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 13 is_stmt 0                # source.c:0:13
	sd	s8, 520(sp)                     # 8-byte Folded Spill
	sd	a5, 728(sp)                     # 8-byte Folded Spill
	sd	a4, 736(sp)                     # 8-byte Folded Spill
	sd	s0, 744(sp)                     # 8-byte Folded Spill
	sd	t0, 752(sp)                     # 8-byte Folded Spill
	sd	a6, 760(sp)                     # 8-byte Folded Spill
	li	a1, 0
	ld	t2, 704(sp)                     # 8-byte Folded Reload
	ld	t4, 312(sp)                     # 8-byte Folded Reload
	ld	t5, 304(sp)                     # 8-byte Folded Reload
	ld	a6, 296(sp)                     # 8-byte Folded Reload
	ld	t0, 288(sp)                     # 8-byte Folded Reload
.LBB0_8:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	.loc	0 153 59 is_stmt 1              # source.c:153:59
	add	a2, s5, a1
	.loc	0 156 21                        # source.c:156:21
	add	a3, a7, t2
	.loc	0 153 59                        # source.c:153:59
	flw	fa5, 0(a2)
	.loc	0 157 21                        # source.c:157:21
	add	a5, t0, a1
	addiw	a4, s10, 1088
	add	s0, a6, a1
	.loc	0 153 19                        # source.c:153:19
	#APP
	vfmv.s.f	v0, fa5
	#NO_APP
	.loc	0 156 21                        # source.c:156:21
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addiw	a0, s10, 1152
	.loc	0 157 21                        # source.c:157:21
	#APP
	vlse32.v	v2, (a5), s9
	#NO_APP
	.loc	0 156 21                        # source.c:156:21
	add	a3, a7, a4
	.loc	0 158 21                        # source.c:158:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 159 21                        # source.c:159:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 156 21                        # source.c:156:21
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 157 21                        # source.c:157:21
	add	a3, t5, a1
	#APP
	vlse32.v	v2, (s0), s9
	#NO_APP
	.loc	0 156 21                        # source.c:156:21
	add	a5, a7, a0
	.loc	0 158 21                        # source.c:158:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 159 21                        # source.c:159:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 156 21                        # source.c:156:21
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	addiw	a5, s10, 1216
	.loc	0 157 21                        # source.c:157:21
	#APP
	vlse32.v	v2, (a3), s9
	#NO_APP
	.loc	0 156 21                        # source.c:156:21
	add	a3, a7, a5
	.loc	0 158 21                        # source.c:158:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 159 21                        # source.c:159:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 156 21                        # source.c:156:21
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 157 21                        # source.c:157:21
	add	a3, t4, a1
	#APP
	vlse32.v	v2, (a3), s9
	#NO_APP
	.loc	0 158 21                        # source.c:158:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 159 21                        # source.c:159:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 162 19                        # source.c:162:19
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	.loc	0 143 35                        # source.c:143:35
	addi	a1, a1, 4
	.loc	0 162 19                        # source.c:162:19
	fsw	fa5, 0(a2)
	.loc	0 143 13                        # source.c:143:13
	bne	a1, t3, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 13 is_stmt 0                # source.c:0:13
	sd	a5, 624(sp)                     # 8-byte Folded Spill
	sd	a0, 632(sp)                     # 8-byte Folded Spill
	sd	a4, 640(sp)                     # 8-byte Folded Spill
	.loc	0 176 13 is_stmt 1              # source.c:176:13
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 183 59                        # source.c:183:59
	addi	a1, ra, 512
	ld	t0, 1048(sp)                    # 8-byte Folded Reload
	slli	t0, t0, 2
	.loc	0 182 17                        # source.c:182:17
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	ld	a0, 432(sp)                     # 8-byte Folded Reload
	.loc	0 183 59                        # source.c:183:59
	add	a0, a0, a1
	sd	a0, 136(sp)                     # 8-byte Folded Spill
	.loc	0 183 17 is_stmt 0              # source.c:183:17
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	.loc	0 182 17 is_stmt 1              # source.c:182:17
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	sd	t0, 424(sp)                     # 8-byte Folded Spill
	.loc	0 183 59                        # source.c:183:59
	add	a1, a1, t0
	sd	a1, 144(sp)                     # 8-byte Folded Spill
	.loc	0 183 17 is_stmt 0              # source.c:183:17
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	.loc	0 193 11 is_stmt 1              # source.c:193:11
	#APP
	vsetivli	zero, 16, e32, m1, tu, ma
	#NO_APP
	li	a0, 0
	ld	t0, 280(sp)                     # 8-byte Folded Reload
	ld	t2, 272(sp)                     # 8-byte Folded Reload
	ld	t4, 264(sp)                     # 8-byte Folded Reload
	ld	t5, 256(sp)                     # 8-byte Folded Reload
	ld	s8, 248(sp)                     # 8-byte Folded Reload
	ld	s2, 240(sp)                     # 8-byte Folded Reload
	ld	s3, 232(sp)                     # 8-byte Folded Reload
	ld	s4, 224(sp)                     # 8-byte Folded Reload
.LBB0_10:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	.loc	0 207 59                        # source.c:207:59
	add	s6, s5, a0
	li	a6, 9
	slli	a6, a6, 10
	.loc	0 211 21                        # source.c:211:21
	add	a2, s4, a0
	addiw	s1, s11, 1088
	add	a3, s3, a0
	addiw	a4, s11, 1152
	add	a5, s2, a0
	.loc	0 207 59                        # source.c:207:59
	flw	fa5, 0(s6)
	addiw	a1, s11, 1216
	.loc	0 211 21                        # source.c:211:21
	add	t6, s8, a0
	.loc	0 210 21                        # source.c:210:21
	add	s0, a7, a6
	.loc	0 207 19                        # source.c:207:19
	#APP
	vfmv.s.f	v0, fa5
	#NO_APP
	.loc	0 210 21                        # source.c:210:21
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addiw	t3, s11, 1280
	.loc	0 211 21                        # source.c:211:21
	#APP
	vlse32.v	v2, (a2), s9
	#NO_APP
	.loc	0 210 21                        # source.c:210:21
	add	a2, a7, s1
	.loc	0 212 21                        # source.c:212:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 213 21                        # source.c:213:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 210 21                        # source.c:210:21
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 211 21                        # source.c:211:21
	add	a2, t5, a0
	#APP
	vlse32.v	v2, (a3), s9
	#NO_APP
	.loc	0 210 21                        # source.c:210:21
	add	a3, a7, a4
	.loc	0 212 21                        # source.c:212:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 213 21                        # source.c:213:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 210 21                        # source.c:210:21
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	add	a3, a7, a1
	.loc	0 211 21                        # source.c:211:21
	#APP
	vlse32.v	v2, (a5), s9
	#NO_APP
	.loc	0 212 21                        # source.c:212:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 213 21                        # source.c:213:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 210 21                        # source.c:210:21
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 211 21                        # source.c:211:21
	#APP
	vlse32.v	v2, (t6), s9
	#NO_APP
	.loc	0 212 21                        # source.c:212:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 213 21                        # source.c:213:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 216 19                        # source.c:216:19
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	addiw	s0, s11, 1344
	.loc	0 211 21                        # source.c:211:21
	add	a3, t4, a0
	.loc	0 210 21                        # source.c:210:21
	add	a5, a7, t3
	.loc	0 216 19                        # source.c:216:19
	fsw	fa5, 0(s6)
	.loc	0 207 19                        # source.c:207:19
	#APP
	vfmv.s.f	v0, fa5
	#NO_APP
	.loc	0 210 21                        # source.c:210:21
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	mv	a5, s0
	addiw	s0, s11, 1408
	.loc	0 211 21                        # source.c:211:21
	#APP
	vlse32.v	v2, (a2), s9
	#NO_APP
	.loc	0 210 21                        # source.c:210:21
	add	a2, a7, a5
	.loc	0 212 21                        # source.c:212:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 213 21                        # source.c:213:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 210 21                        # source.c:210:21
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 211 21                        # source.c:211:21
	add	a2, t2, a0
	#APP
	vlse32.v	v2, (a3), s9
	#NO_APP
	.loc	0 210 21                        # source.c:210:21
	add	a3, a7, s0
	.loc	0 212 21                        # source.c:212:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 213 21                        # source.c:213:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 210 21                        # source.c:210:21
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addiw	a3, s11, 1472
	.loc	0 211 21                        # source.c:211:21
	#APP
	vlse32.v	v2, (a2), s9
	#NO_APP
	.loc	0 210 21                        # source.c:210:21
	add	a2, a7, a3
	.loc	0 212 21                        # source.c:212:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 213 21                        # source.c:213:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 210 21                        # source.c:210:21
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 211 21                        # source.c:211:21
	add	a2, t0, a0
	#APP
	vlse32.v	v2, (a2), s9
	#NO_APP
	.loc	0 212 21                        # source.c:212:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 213 21                        # source.c:213:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 216 19                        # source.c:216:19
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	.loc	0 197 35                        # source.c:197:35
	addi	a0, a0, 4
	.loc	0 216 19                        # source.c:216:19
	fsw	fa5, 0(s6)
	.loc	0 197 13                        # source.c:197:13
	li	a2, 128
	bne	a0, a2, .LBB0_10
# %bb.11:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 13 is_stmt 0                # source.c:0:13
	sd	a3, 568(sp)                     # 8-byte Folded Spill
	sd	s0, 576(sp)                     # 8-byte Folded Spill
	sd	a5, 584(sp)                     # 8-byte Folded Spill
	sd	t3, 592(sp)                     # 8-byte Folded Spill
	sd	a1, 600(sp)                     # 8-byte Folded Spill
	sd	a4, 608(sp)                     # 8-byte Folded Spill
	sd	s1, 616(sp)                     # 8-byte Folded Spill
	sd	a6, 888(sp)                     # 8-byte Folded Spill
	li	a0, 0
	li	s1, 19
	ld	t0, 216(sp)                     # 8-byte Folded Reload
	ld	t2, 208(sp)                     # 8-byte Folded Reload
	ld	t3, 200(sp)                     # 8-byte Folded Reload
	ld	t4, 192(sp)                     # 8-byte Folded Reload
	li	a6, 128
.LBB0_12:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	.loc	0 207 59 is_stmt 1              # source.c:207:59
	add	a1, s5, a0
	slli	s0, s1, 9
	.loc	0 211 21                        # source.c:211:21
	add	a2, t4, a0
	.loc	0 207 59                        # source.c:207:59
	flw	fa5, 0(a1)
	addiw	a4, s11, 1600
	.loc	0 211 21                        # source.c:211:21
	add	a3, t3, a0
	.loc	0 210 21                        # source.c:210:21
	add	a5, a7, s0
	.loc	0 207 19                        # source.c:207:19
	#APP
	vfmv.s.f	v0, fa5
	#NO_APP
	.loc	0 210 21                        # source.c:210:21
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	addiw	a5, s11, 1664
	.loc	0 211 21                        # source.c:211:21
	#APP
	vlse32.v	v2, (a2), s9
	#NO_APP
	.loc	0 210 21                        # source.c:210:21
	add	a2, a7, a4
	.loc	0 212 21                        # source.c:212:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 213 21                        # source.c:213:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 210 21                        # source.c:210:21
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 211 21                        # source.c:211:21
	add	a2, t2, a0
	#APP
	vlse32.v	v2, (a3), s9
	#NO_APP
	.loc	0 210 21                        # source.c:210:21
	add	a3, a7, a5
	.loc	0 212 21                        # source.c:212:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 213 21                        # source.c:213:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 210 21                        # source.c:210:21
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addiw	a3, s11, 1728
	.loc	0 211 21                        # source.c:211:21
	#APP
	vlse32.v	v2, (a2), s9
	#NO_APP
	.loc	0 210 21                        # source.c:210:21
	add	a2, a7, a3
	.loc	0 212 21                        # source.c:212:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 213 21                        # source.c:213:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 210 21                        # source.c:210:21
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 211 21                        # source.c:211:21
	add	a2, t0, a0
	#APP
	vlse32.v	v2, (a2), s9
	#NO_APP
	.loc	0 212 21                        # source.c:212:21
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 213 21                        # source.c:213:21
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 216 19                        # source.c:216:19
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	.loc	0 197 35                        # source.c:197:35
	addi	a0, a0, 4
	.loc	0 216 19                        # source.c:216:19
	fsw	fa5, 0(a1)
	.loc	0 197 13                        # source.c:197:13
	bne	a0, a6, .LBB0_12
# %bb.13:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 13 is_stmt 0                # source.c:0:13
	sd	s5, 512(sp)                     # 8-byte Folded Spill
	.loc	0 230 13 is_stmt 1              # source.c:230:13
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
.Lpcrel_hi8:
	.loc	0 238 59                        # source.c:238:59
	auipc	a0, %pcrel_hi(R)
	ld	a1, 1064(sp)                    # 8-byte Folded Reload
	.loc	0 236 17                        # source.c:236:17
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 238 59                        # source.c:238:59
	addi	a1, a0, %pcrel_lo(.Lpcrel_hi8)
	sd	a1, 48(sp)                      # 8-byte Folded Spill
	.loc	0 237 17                        # source.c:237:17
	#APP
	vfmax.vf	v1, v1, fs0
	#NO_APP
	ld	a0, 432(sp)                     # 8-byte Folded Reload
	.loc	0 238 59                        # source.c:238:59
	add	a2, a1, a0
	.loc	0 238 17 is_stmt 0              # source.c:238:17
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	ld	a0, 1056(sp)                    # 8-byte Folded Reload
	.loc	0 236 17 is_stmt 1              # source.c:236:17
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 237 17                        # source.c:237:17
	#APP
	vfmax.vf	v1, v1, fs0
	#NO_APP
	ld	a0, 424(sp)                     # 8-byte Folded Reload
	.loc	0 238 59                        # source.c:238:59
	add	a0, a0, a1
	.loc	0 238 17 is_stmt 0              # source.c:238:17
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	.loc	0 249 13 is_stmt 1              # source.c:249:13
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	sd	a2, 32(sp)                      # 8-byte Folded Spill
	.loc	0 255 17                        # source.c:255:17
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	ld	a1, 136(sp)                     # 8-byte Folded Reload
	.loc	0 256 17                        # source.c:256:17
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	.loc	0 257 17                        # source.c:257:17
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	.loc	0 258 17                        # source.c:258:17
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	sd	a0, 40(sp)                      # 8-byte Folded Spill
	.loc	0 255 17                        # source.c:255:17
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 144(sp)                     # 8-byte Folded Reload
	.loc	0 256 17                        # source.c:256:17
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	.loc	0 257 17                        # source.c:257:17
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	.loc	0 258 17                        # source.c:258:17
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	.loc	0 268 11                        # source.c:268:11
	#APP
	vsetivli	zero, 16, e32, m1, tu, ma
	#NO_APP
	li	a1, 0
	sd	s7, 768(sp)                     # 8-byte Folded Spill
	sd	s0, 560(sp)                     # 8-byte Folded Spill
	sd	a4, 552(sp)                     # 8-byte Folded Spill
	sd	a5, 544(sp)                     # 8-byte Folded Spill
	sd	a3, 536(sp)                     # 8-byte Folded Spill
	sd	a7, 648(sp)                     # 8-byte Folded Spill
.LBB0_14:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_18 Depth 3
                                        #         Child Loop BB0_19 Depth 4
	.loc	0 0 11 is_stmt 0                # source.c:0:11
	slli	a4, a1, 1
	sd	a1, 504(sp)                     # 8-byte Folded Spill
	.loc	0 272 13 is_stmt 1              # source.c:272:13
	bnez	a1, .LBB0_16
# %bb.15:                               #   in Loop: Header=BB0_14 Depth=2
	.loc	0 0 13 is_stmt 0                # source.c:0:13
	li	a0, 1
	j	.LBB0_17
.LBB0_16:                               #   in Loop: Header=BB0_14 Depth=2
	ld	a0, 496(sp)                     # 8-byte Folded Reload
	.loc	0 272 13                        # source.c:272:13
	and	a0, a0, a4
.LBB0_17:                               #   in Loop: Header=BB0_14 Depth=2
	.loc	0 0 13                          # source.c:0:13
	ld	a1, 520(sp)                     # 8-byte Folded Reload
	ld	s1, 512(sp)                     # 8-byte Folded Reload
	.loc	0 272 13 is_stmt 1              # source.c:272:13
	slli	t0, a0, 8
	addi	a0, a0, -1
	sd	a0, 656(sp)                     # 8-byte Folded Spill
	ld	a3, 528(sp)                     # 8-byte Folded Reload
.LBB0_18:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_14 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_19 Depth 4
	.loc	0 0 13 is_stmt 0                # source.c:0:13
	sd	a1, 664(sp)                     # 8-byte Folded Spill
	slli	s6, a1, 2
.Lpcrel_hi9:
	auipc	a0, %pcrel_hi(W)
	add	s5, ra, s6
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi9)
	sd	a0, 672(sp)                     # 8-byte Folded Spill
	add	s6, s6, a0
	add	s10, s10, s6
	sd	s10, 1064(sp)                   # 8-byte Folded Spill
	add	s11, s11, s6
	sd	s11, 1056(sp)                   # 8-byte Folded Spill
	lui	a0, 3
	add	a0, a0, s6
	sd	a0, 1048(sp)                    # 8-byte Folded Spill
	lui	a0, 4
	add	a0, a0, s6
	sd	a0, 1040(sp)                    # 8-byte Folded Spill
	lui	a0, 5
	add	a0, a0, s6
	sd	a0, 1032(sp)                    # 8-byte Folded Spill
	lui	a0, 6
	add	a0, a0, s6
	sd	a0, 1024(sp)                    # 8-byte Folded Spill
	lui	a0, 7
	add	a0, a0, s6
	sd	a0, 1016(sp)                    # 8-byte Folded Spill
	lui	a0, 8
	add	a0, a0, s6
	sd	a0, 1008(sp)                    # 8-byte Folded Spill
	lui	a0, 9
	add	a0, a0, s6
	sd	a0, 1000(sp)                    # 8-byte Folded Spill
	lui	a0, 10
	add	a0, a0, s6
	sd	a0, 992(sp)                     # 8-byte Folded Spill
	lui	a0, 11
	add	a0, a0, s6
	sd	a0, 984(sp)                     # 8-byte Folded Spill
	lui	a0, 12
	add	a0, a0, s6
	sd	a0, 976(sp)                     # 8-byte Folded Spill
	lui	a0, 13
	add	a0, a0, s6
	sd	a0, 968(sp)                     # 8-byte Folded Spill
	lui	a0, 14
	add	a0, a0, s6
	sd	a0, 960(sp)                     # 8-byte Folded Spill
	lui	a0, 15
	add	a0, a0, s6
	sd	a0, 952(sp)                     # 8-byte Folded Spill
	lui	a0, 16
	add	a0, a0, s6
	sd	a0, 944(sp)                     # 8-byte Folded Spill
	lui	a0, 17
	add	a0, a0, s6
	sd	a0, 936(sp)                     # 8-byte Folded Spill
	lui	a0, 18
	add	a0, a0, s6
	sd	a0, 928(sp)                     # 8-byte Folded Spill
	lui	a0, 19
	add	a0, a0, s6
	sd	a0, 920(sp)                     # 8-byte Folded Spill
	lui	t3, 20
	add	t3, t3, s6
	sd	t3, 912(sp)                     # 8-byte Folded Spill
	lui	s3, 21
	add	s3, s3, s6
	sd	s3, 904(sp)                     # 8-byte Folded Spill
	lui	s2, 22
	add	s2, s2, s6
	sd	s2, 896(sp)                     # 8-byte Folded Spill
	lui	s4, 23
	add	s4, s4, s6
	sd	s4, 872(sp)                     # 8-byte Folded Spill
	lui	t2, 24
	add	t2, t2, s6
	sd	t2, 864(sp)                     # 8-byte Folded Spill
	lui	s8, 25
	add	s8, s8, s6
	sd	s8, 856(sp)                     # 8-byte Folded Spill
	lui	s10, 26
	add	s10, s10, s6
	sd	s10, 848(sp)                    # 8-byte Folded Spill
	lui	s11, 27
	add	s11, s11, s6
	sd	s11, 840(sp)                    # 8-byte Folded Spill
	lui	t4, 28
	add	t4, t4, s6
	sd	t4, 832(sp)                     # 8-byte Folded Spill
	lui	t5, 29
	add	t5, t5, s6
	sd	t5, 824(sp)                     # 8-byte Folded Spill
	lui	t6, 30
	add	t6, t6, s6
	sd	t6, 816(sp)                     # 8-byte Folded Spill
	lui	ra, 31
	add	ra, ra, s6
	sd	ra, 808(sp)                     # 8-byte Folded Spill
	lui	a5, 32
	add	a5, a5, s6
	sd	a5, 800(sp)                     # 8-byte Folded Spill
	lui	s0, 33
	add	s0, s0, s6
	sd	s0, 792(sp)                     # 8-byte Folded Spill
	lui	a1, 34
	add	a1, a1, s6
	sd	a1, 784(sp)                     # 8-byte Folded Spill
	lui	a2, 35
	add	a2, a2, s6
	sd	a2, 776(sp)                     # 8-byte Folded Spill
	sd	a3, 720(sp)                     # 8-byte Folded Spill
	sd	s1, 712(sp)                     # 8-byte Folded Spill
	mv	a0, s1
	ld	a6, 656(sp)                     # 8-byte Folded Reload
	ld	t4, 640(sp)                     # 8-byte Folded Reload
	ld	t5, 632(sp)                     # 8-byte Folded Reload
	ld	t6, 624(sp)                     # 8-byte Folded Reload
	ld	ra, 616(sp)                     # 8-byte Folded Reload
	ld	s11, 608(sp)                    # 8-byte Folded Reload
	ld	s0, 600(sp)                     # 8-byte Folded Reload
	ld	a1, 592(sp)                     # 8-byte Folded Reload
	ld	a2, 584(sp)                     # 8-byte Folded Reload
	ld	s7, 576(sp)                     # 8-byte Folded Reload
	ld	t3, 568(sp)                     # 8-byte Folded Reload
	ld	s3, 560(sp)                     # 8-byte Folded Reload
	ld	s2, 552(sp)                     # 8-byte Folded Reload
	ld	s4, 544(sp)                     # 8-byte Folded Reload
	ld	t2, 536(sp)                     # 8-byte Folded Reload
.LBB0_19:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_14 Depth=2
                                        #       Parent Loop BB0_18 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 283 61 is_stmt 1              # source.c:283:61
	flw	fa5, 256(s5)
	mv	s8, a4
	.loc	0 286 23                        # source.c:286:23
	add	a4, a7, t0
	addi	t1, a4, 64
	.loc	0 283 21                        # source.c:283:21
	#APP
	vfmv.v.f	v0, fa5
	#NO_APP
	.loc	0 286 23                        # source.c:286:23
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 287 23                        # source.c:287:23
	#APP
	vlse32.v	v2, (s6), s9
	#NO_APP
	.loc	0 288 23                        # source.c:288:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 289 23                        # source.c:289:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 286 23                        # source.c:286:23
	#APP
	vle32.v	v1, (t1)
	#NO_APP
	ld	t1, 880(sp)                     # 8-byte Folded Reload
	addi	s1, a4, 128
	ld	s10, 1064(sp)                   # 8-byte Folded Reload
	.loc	0 287 23                        # source.c:287:23
	#APP
	vlse32.v	v2, (s10), s9
	#NO_APP
	.loc	0 288 23                        # source.c:288:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 289 23                        # source.c:289:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 286 23                        # source.c:286:23
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a4, 192
	ld	a5, 1056(sp)                    # 8-byte Folded Reload
	.loc	0 287 23                        # source.c:287:23
	#APP
	vlse32.v	v2, (a5), s9
	#NO_APP
	.loc	0 288 23                        # source.c:288:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 289 23                        # source.c:289:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 286 23                        # source.c:286:23
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	.loc	0 294 23                        # source.c:294:23
	addi	s1, a4, 256
	ld	a5, 1048(sp)                    # 8-byte Folded Reload
	.loc	0 287 23                        # source.c:287:23
	#APP
	vlse32.v	v2, (a5), s9
	#NO_APP
	.loc	0 288 23                        # source.c:288:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 289 23                        # source.c:289:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 294 23                        # source.c:294:23
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a4, 320
	ld	a5, 1040(sp)                    # 8-byte Folded Reload
	.loc	0 295 23                        # source.c:295:23
	#APP
	vlse32.v	v2, (a5), s9
	#NO_APP
	.loc	0 296 23                        # source.c:296:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 297 23                        # source.c:297:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 294 23                        # source.c:294:23
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a4, 384
	ld	a5, 1032(sp)                    # 8-byte Folded Reload
	.loc	0 295 23                        # source.c:295:23
	#APP
	vlse32.v	v2, (a5), s9
	#NO_APP
	.loc	0 296 23                        # source.c:296:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 297 23                        # source.c:297:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 294 23                        # source.c:294:23
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a4, 448
	ld	a5, 1024(sp)                    # 8-byte Folded Reload
	.loc	0 295 23                        # source.c:295:23
	#APP
	vlse32.v	v2, (a5), s9
	#NO_APP
	.loc	0 296 23                        # source.c:296:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 297 23                        # source.c:297:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 294 23                        # source.c:294:23
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	.loc	0 302 23                        # source.c:302:23
	addi	s1, a4, 512
	ld	a5, 1016(sp)                    # 8-byte Folded Reload
	.loc	0 295 23                        # source.c:295:23
	#APP
	vlse32.v	v2, (a5), s9
	#NO_APP
	.loc	0 296 23                        # source.c:296:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 297 23                        # source.c:297:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 302 23                        # source.c:302:23
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a4, 576
	ld	a5, 1008(sp)                    # 8-byte Folded Reload
	.loc	0 303 23                        # source.c:303:23
	#APP
	vlse32.v	v2, (a5), s9
	#NO_APP
	.loc	0 304 23                        # source.c:304:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 305 23                        # source.c:305:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 302 23                        # source.c:302:23
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a4, 640
	ld	a5, 1000(sp)                    # 8-byte Folded Reload
	.loc	0 303 23                        # source.c:303:23
	#APP
	vlse32.v	v2, (a5), s9
	#NO_APP
	.loc	0 304 23                        # source.c:304:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 305 23                        # source.c:305:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 302 23                        # source.c:302:23
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a4, 704
	ld	a5, 992(sp)                     # 8-byte Folded Reload
	.loc	0 303 23                        # source.c:303:23
	#APP
	vlse32.v	v2, (a5), s9
	#NO_APP
	.loc	0 304 23                        # source.c:304:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 305 23                        # source.c:305:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 302 23                        # source.c:302:23
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	.loc	0 310 23                        # source.c:310:23
	add	s1, a4, t1
	ld	a5, 984(sp)                     # 8-byte Folded Reload
	.loc	0 303 23                        # source.c:303:23
	#APP
	vlse32.v	v2, (a5), s9
	#NO_APP
	.loc	0 304 23                        # source.c:304:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 305 23                        # source.c:305:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 310 23                        # source.c:310:23
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	ld	s1, 768(sp)                     # 8-byte Folded Reload
	add	s1, s1, a4
	ld	a5, 976(sp)                     # 8-byte Folded Reload
	.loc	0 311 23                        # source.c:311:23
	#APP
	vlse32.v	v2, (a5), s9
	#NO_APP
	.loc	0 312 23                        # source.c:312:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 313 23                        # source.c:313:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 310 23                        # source.c:310:23
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	ld	s1, 760(sp)                     # 8-byte Folded Reload
	add	s1, s1, a4
	ld	a5, 968(sp)                     # 8-byte Folded Reload
	.loc	0 311 23                        # source.c:311:23
	#APP
	vlse32.v	v2, (a5), s9
	#NO_APP
	.loc	0 312 23                        # source.c:312:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 313 23                        # source.c:313:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 310 23                        # source.c:310:23
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	ld	s1, 752(sp)                     # 8-byte Folded Reload
	add	s1, s1, a4
	ld	a5, 960(sp)                     # 8-byte Folded Reload
	.loc	0 311 23                        # source.c:311:23
	#APP
	vlse32.v	v2, (a5), s9
	#NO_APP
	.loc	0 312 23                        # source.c:312:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 313 23                        # source.c:313:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 310 23                        # source.c:310:23
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	ld	s1, 696(sp)                     # 8-byte Folded Reload
	.loc	0 318 23                        # source.c:318:23
	add	s1, s1, a4
	ld	a5, 952(sp)                     # 8-byte Folded Reload
	.loc	0 311 23                        # source.c:311:23
	#APP
	vlse32.v	v2, (a5), s9
	#NO_APP
	.loc	0 312 23                        # source.c:312:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 313 23                        # source.c:313:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 318 23                        # source.c:318:23
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	ld	s1, 744(sp)                     # 8-byte Folded Reload
	add	s1, s1, a4
	ld	a5, 944(sp)                     # 8-byte Folded Reload
	.loc	0 319 23                        # source.c:319:23
	#APP
	vlse32.v	v2, (a5), s9
	#NO_APP
	.loc	0 320 23                        # source.c:320:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 321 23                        # source.c:321:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 318 23                        # source.c:318:23
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	ld	s1, 736(sp)                     # 8-byte Folded Reload
	add	s1, s1, a4
	ld	a5, 936(sp)                     # 8-byte Folded Reload
	.loc	0 319 23                        # source.c:319:23
	#APP
	vlse32.v	v2, (a5), s9
	#NO_APP
	.loc	0 320 23                        # source.c:320:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 321 23                        # source.c:321:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 318 23                        # source.c:318:23
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	ld	s1, 728(sp)                     # 8-byte Folded Reload
	add	s1, s1, a4
	ld	a5, 928(sp)                     # 8-byte Folded Reload
	.loc	0 319 23                        # source.c:319:23
	#APP
	vlse32.v	v2, (a5), s9
	#NO_APP
	.loc	0 320 23                        # source.c:320:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 321 23                        # source.c:321:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 318 23                        # source.c:318:23
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	ld	s1, 704(sp)                     # 8-byte Folded Reload
	.loc	0 326 23                        # source.c:326:23
	add	s1, s1, a4
	ld	a5, 920(sp)                     # 8-byte Folded Reload
	.loc	0 319 23                        # source.c:319:23
	#APP
	vlse32.v	v2, (a5), s9
	#NO_APP
	.loc	0 320 23                        # source.c:320:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 321 23                        # source.c:321:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 326 23                        # source.c:326:23
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	add	s1, a4, t4
	ld	a5, 912(sp)                     # 8-byte Folded Reload
	.loc	0 327 23                        # source.c:327:23
	#APP
	vlse32.v	v2, (a5), s9
	#NO_APP
	.loc	0 328 23                        # source.c:328:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 329 23                        # source.c:329:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 326 23                        # source.c:326:23
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	add	s1, a4, t5
	ld	a5, 904(sp)                     # 8-byte Folded Reload
	.loc	0 327 23                        # source.c:327:23
	#APP
	vlse32.v	v2, (a5), s9
	#NO_APP
	.loc	0 328 23                        # source.c:328:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 329 23                        # source.c:329:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 326 23                        # source.c:326:23
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	add	s1, a4, t6
	ld	a5, 896(sp)                     # 8-byte Folded Reload
	.loc	0 327 23                        # source.c:327:23
	#APP
	vlse32.v	v2, (a5), s9
	#NO_APP
	.loc	0 328 23                        # source.c:328:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 329 23                        # source.c:329:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 326 23                        # source.c:326:23
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	ld	s1, 888(sp)                     # 8-byte Folded Reload
	.loc	0 334 23                        # source.c:334:23
	add	s1, s1, a4
	ld	a5, 872(sp)                     # 8-byte Folded Reload
	.loc	0 327 23                        # source.c:327:23
	#APP
	vlse32.v	v2, (a5), s9
	#NO_APP
	.loc	0 328 23                        # source.c:328:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 329 23                        # source.c:329:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 334 23                        # source.c:334:23
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	add	s1, a4, ra
	ld	a5, 864(sp)                     # 8-byte Folded Reload
	.loc	0 335 23                        # source.c:335:23
	#APP
	vlse32.v	v2, (a5), s9
	#NO_APP
	.loc	0 336 23                        # source.c:336:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 337 23                        # source.c:337:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 334 23                        # source.c:334:23
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	add	s1, a4, s11
	ld	a5, 856(sp)                     # 8-byte Folded Reload
	.loc	0 335 23                        # source.c:335:23
	#APP
	vlse32.v	v2, (a5), s9
	#NO_APP
	.loc	0 336 23                        # source.c:336:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 337 23                        # source.c:337:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 334 23                        # source.c:334:23
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	add	s1, a4, s0
	ld	a5, 848(sp)                     # 8-byte Folded Reload
	.loc	0 335 23                        # source.c:335:23
	#APP
	vlse32.v	v2, (a5), s9
	#NO_APP
	.loc	0 336 23                        # source.c:336:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 337 23                        # source.c:337:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 334 23                        # source.c:334:23
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	.loc	0 342 23                        # source.c:342:23
	add	s1, a4, a1
	ld	a5, 840(sp)                     # 8-byte Folded Reload
	.loc	0 335 23                        # source.c:335:23
	#APP
	vlse32.v	v2, (a5), s9
	#NO_APP
	.loc	0 336 23                        # source.c:336:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 337 23                        # source.c:337:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 342 23                        # source.c:342:23
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	add	s1, a4, a2
	ld	a5, 832(sp)                     # 8-byte Folded Reload
	.loc	0 343 23                        # source.c:343:23
	#APP
	vlse32.v	v2, (a5), s9
	#NO_APP
	.loc	0 344 23                        # source.c:344:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 345 23                        # source.c:345:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 342 23                        # source.c:342:23
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	add	s1, a4, s7
	ld	a5, 824(sp)                     # 8-byte Folded Reload
	.loc	0 343 23                        # source.c:343:23
	#APP
	vlse32.v	v2, (a5), s9
	#NO_APP
	.loc	0 344 23                        # source.c:344:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 345 23                        # source.c:345:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 342 23                        # source.c:342:23
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	add	s1, a4, t3
	ld	a5, 816(sp)                     # 8-byte Folded Reload
	.loc	0 343 23                        # source.c:343:23
	#APP
	vlse32.v	v2, (a5), s9
	#NO_APP
	.loc	0 344 23                        # source.c:344:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 345 23                        # source.c:345:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 342 23                        # source.c:342:23
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	.loc	0 350 23                        # source.c:350:23
	add	s1, a4, s3
	ld	a5, 808(sp)                     # 8-byte Folded Reload
	.loc	0 343 23                        # source.c:343:23
	#APP
	vlse32.v	v2, (a5), s9
	#NO_APP
	.loc	0 344 23                        # source.c:344:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 345 23                        # source.c:345:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 350 23                        # source.c:350:23
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	add	s1, a4, s2
	ld	a5, 800(sp)                     # 8-byte Folded Reload
	.loc	0 351 23                        # source.c:351:23
	#APP
	vlse32.v	v2, (a5), s9
	#NO_APP
	.loc	0 352 23                        # source.c:352:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 353 23                        # source.c:353:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 350 23                        # source.c:350:23
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	add	s1, a4, s4
	ld	a5, 792(sp)                     # 8-byte Folded Reload
	.loc	0 351 23                        # source.c:351:23
	#APP
	vlse32.v	v2, (a5), s9
	#NO_APP
	.loc	0 352 23                        # source.c:352:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 353 23                        # source.c:353:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 350 23                        # source.c:350:23
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	add	a4, a4, t2
	ld	a5, 784(sp)                     # 8-byte Folded Reload
	.loc	0 351 23                        # source.c:351:23
	#APP
	vlse32.v	v2, (a5), s9
	#NO_APP
	.loc	0 352 23                        # source.c:352:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 353 23                        # source.c:353:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 350 23                        # source.c:350:23
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	ld	a4, 776(sp)                     # 8-byte Folded Reload
	.loc	0 351 23                        # source.c:351:23
	#APP
	vlse32.v	v2, (a4), s9
	#NO_APP
	.loc	0 352 23                        # source.c:352:23
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 353 23                        # source.c:353:23
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 356 21                        # source.c:356:21
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	add	a4, a0, t0
	fsw	fa5, 0(a4)
	.loc	0 357 21                        # source.c:357:21
	#APP
	vfmax.vf	v0, v0, fs0
	#NO_APP
	.loc	0 358 21                        # source.c:358:21
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	add	a4, a3, t0
	fsw	fa5, 0(a4)
	mv	a4, s8
	.loc	0 360 30                        # source.c:360:30
	flw	fa4, 512(s5)
	.loc	0 275 46                        # source.c:275:46
	addi	a7, a7, 256
	addi	a6, a6, 1
	addi	a0, a0, 256
	.loc	0 360 30                        # source.c:360:30
	fadd.s	fa5, fa5, fa4
	fsw	fa5, 512(s5)
	.loc	0 275 46                        # source.c:275:46
	addi	a3, a3, 256
	.loc	0 275 17 is_stmt 0              # source.c:275:17
	bgeu	s8, a6, .LBB0_19
# %bb.20:                               #   in Loop: Header=BB0_18 Depth=3
	.loc	0 0 17                          # source.c:0:17
	ld	a1, 664(sp)                     # 8-byte Folded Reload
	.loc	0 272 58 is_stmt 1              # source.c:272:58
	addi	a1, a1, 1
	ld	s1, 712(sp)                     # 8-byte Folded Reload
	.loc	0 272 13 is_stmt 0              # source.c:272:13
	addi	s1, s1, 4
	ld	a3, 720(sp)                     # 8-byte Folded Reload
	addi	a3, a3, 4
	lui	s10, 1
	lui	s11, 2
	ld	ra, 680(sp)                     # 8-byte Folded Reload
	ld	a0, 688(sp)                     # 8-byte Folded Reload
	ld	a7, 648(sp)                     # 8-byte Folded Reload
	bne	a1, a0, .LBB0_18
# %bb.21:                               #   in Loop: Header=BB0_14 Depth=2
	.loc	0 0 13                          # source.c:0:13
	ld	a1, 504(sp)                     # 8-byte Folded Reload
	.loc	0 269 27 is_stmt 1              # source.c:269:27
	addi	a1, a1, 1
	.loc	0 269 9 is_stmt 0               # source.c:269:9
	li	a0, 8
	bne	a1, a0, .LBB0_14
# %bb.22:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 373 11 is_stmt 1              # source.c:373:11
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
	slli	a3, a1, 1
	sd	a1, 656(sp)                     # 8-byte Folded Spill
	.loc	0 377 13 is_stmt 1              # source.c:377:13
	bnez	a1, .LBB0_25
# %bb.24:                               #   in Loop: Header=BB0_23 Depth=2
	.loc	0 0 13 is_stmt 0                # source.c:0:13
	li	s5, 1
	j	.LBB0_26
.LBB0_25:                               #   in Loop: Header=BB0_23 Depth=2
	ld	a0, 496(sp)                     # 8-byte Folded Reload
	.loc	0 377 13                        # source.c:377:13
	and	s5, a3, a0
.LBB0_26:                               #   in Loop: Header=BB0_23 Depth=2
	.loc	0 0 13                          # source.c:0:13
	ld	a5, 520(sp)                     # 8-byte Folded Reload
	ld	a4, 512(sp)                     # 8-byte Folded Reload
	.loc	0 377 13 is_stmt 1              # source.c:377:13
	slli	a0, s5, 9
	slli	a1, s5, 12
.Lpcrel_hi10:
	auipc	s1, %pcrel_hi(I)
	add	a0, a0, a1
	addi	s1, s1, %pcrel_lo(.Lpcrel_hi10)
	add	s6, a4, a1
	sd	s1, 624(sp)                     # 8-byte Folded Spill
	add	a0, a0, s1
	sd	a0, 664(sp)                     # 8-byte Folded Spill
	ld	a0, 528(sp)                     # 8-byte Folded Reload
	add	a2, a0, a1
	sd	a3, 744(sp)                     # 8-byte Folded Spill
	sd	s5, 712(sp)                     # 8-byte Folded Spill
.LBB0_27:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_23 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_28 Depth 4
                                        #           Child Loop BB0_29 Depth 5
	.loc	0 0 13 is_stmt 0                # source.c:0:13
	sd	a5, 720(sp)                     # 8-byte Folded Spill
	slli	a0, a5, 2
	add	s1, ra, a0
	ld	a1, 672(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	add	s10, s10, a1
	sd	s10, 1056(sp)                   # 8-byte Folded Spill
	add	s11, s11, a1
	sd	s11, 1048(sp)                   # 8-byte Folded Spill
	lui	a0, 3
	add	a0, a0, a1
	sd	a0, 1040(sp)                    # 8-byte Folded Spill
	lui	a0, 4
	add	a0, a0, a1
	sd	a0, 1032(sp)                    # 8-byte Folded Spill
	lui	a0, 5
	add	a0, a0, a1
	sd	a0, 1024(sp)                    # 8-byte Folded Spill
	lui	a0, 6
	add	a0, a0, a1
	sd	a0, 1016(sp)                    # 8-byte Folded Spill
	lui	a0, 7
	add	a0, a0, a1
	sd	a0, 1008(sp)                    # 8-byte Folded Spill
	lui	a0, 8
	add	a0, a0, a1
	sd	a0, 1000(sp)                    # 8-byte Folded Spill
	lui	a0, 9
	add	a0, a0, a1
	sd	a0, 992(sp)                     # 8-byte Folded Spill
	lui	a0, 10
	add	a0, a0, a1
	sd	a0, 984(sp)                     # 8-byte Folded Spill
	lui	a0, 11
	add	a0, a0, a1
	sd	a0, 976(sp)                     # 8-byte Folded Spill
	lui	a0, 12
	add	a0, a0, a1
	sd	a0, 968(sp)                     # 8-byte Folded Spill
	lui	a0, 13
	add	a0, a0, a1
	sd	a0, 960(sp)                     # 8-byte Folded Spill
	lui	a0, 14
	add	a0, a0, a1
	sd	a0, 952(sp)                     # 8-byte Folded Spill
	lui	a0, 15
	add	a0, a0, a1
	sd	a0, 944(sp)                     # 8-byte Folded Spill
	lui	a0, 16
	add	a0, a0, a1
	sd	a0, 936(sp)                     # 8-byte Folded Spill
	lui	a0, 17
	add	a0, a0, a1
	sd	a0, 928(sp)                     # 8-byte Folded Spill
	lui	a0, 18
	add	a0, a0, a1
	sd	a0, 920(sp)                     # 8-byte Folded Spill
	lui	a0, 19
	add	a0, a0, a1
	sd	a0, 912(sp)                     # 8-byte Folded Spill
	lui	a0, 20
	add	a0, a0, a1
	sd	a0, 904(sp)                     # 8-byte Folded Spill
	lui	a4, 21
	add	a4, a4, a1
	sd	a4, 864(sp)                     # 8-byte Folded Spill
	lui	a5, 22
	add	a5, a5, a1
	sd	a5, 856(sp)                     # 8-byte Folded Spill
	lui	a6, 23
	add	a6, a6, a1
	sd	a6, 848(sp)                     # 8-byte Folded Spill
	lui	a7, 24
	add	a7, a7, a1
	sd	a7, 840(sp)                     # 8-byte Folded Spill
	lui	t0, 25
	add	t0, t0, a1
	sd	t0, 832(sp)                     # 8-byte Folded Spill
	lui	t1, 26
	add	t1, t1, a1
	sd	t1, 824(sp)                     # 8-byte Folded Spill
	lui	t2, 27
	add	t2, t2, a1
	sd	t2, 816(sp)                     # 8-byte Folded Spill
	lui	t3, 28
	add	t3, t3, a1
	sd	t3, 808(sp)                     # 8-byte Folded Spill
	lui	t4, 29
	add	t4, t4, a1
	sd	t4, 800(sp)                     # 8-byte Folded Spill
	lui	t5, 30
	add	t5, t5, a1
	sd	t5, 792(sp)                     # 8-byte Folded Spill
	lui	t6, 31
	add	t6, t6, a1
	sd	t6, 784(sp)                     # 8-byte Folded Spill
	lui	s0, 32
	add	s0, s0, a1
	sd	s0, 776(sp)                     # 8-byte Folded Spill
	lui	s2, 33
	add	s2, s2, a1
	sd	s2, 768(sp)                     # 8-byte Folded Spill
	lui	s3, 34
	add	s3, s3, a1
	sd	s3, 760(sp)                     # 8-byte Folded Spill
	lui	s4, 35
	sd	a1, 1064(sp)                    # 8-byte Folded Spill
	add	a1, a1, s4
	sd	a1, 752(sp)                     # 8-byte Folded Spill
	sd	a2, 728(sp)                     # 8-byte Folded Spill
	mv	s11, a2
	sd	s6, 736(sp)                     # 8-byte Folded Spill
	mv	ra, s6
	ld	s10, 664(sp)                    # 8-byte Folded Reload
.LBB0_28:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_23 Depth=2
                                        #       Parent Loop BB0_27 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_29 Depth 5
	li	a0, 0
	sd	s5, 872(sp)                     # 8-byte Folded Spill
	.loc	0 380 67 is_stmt 1              # source.c:380:67
	addi	a1, s5, 1
	sd	a1, 896(sp)                     # 8-byte Folded Spill
	ld	s7, 888(sp)                     # 8-byte Folded Reload
	.loc	0 383 21                        # source.c:383:21
	add	s7, s7, s10
	ld	s8, 880(sp)                     # 8-byte Folded Reload
	add	s8, s8, s10
	ld	t2, 864(sp)                     # 8-byte Folded Reload
	ld	t3, 856(sp)                     # 8-byte Folded Reload
	ld	t4, 848(sp)                     # 8-byte Folded Reload
	ld	t5, 840(sp)                     # 8-byte Folded Reload
	ld	t6, 832(sp)                     # 8-byte Folded Reload
	ld	s0, 824(sp)                     # 8-byte Folded Reload
	ld	s2, 816(sp)                     # 8-byte Folded Reload
	ld	s3, 808(sp)                     # 8-byte Folded Reload
	ld	s4, 800(sp)                     # 8-byte Folded Reload
	ld	a4, 792(sp)                     # 8-byte Folded Reload
	ld	a5, 784(sp)                     # 8-byte Folded Reload
	ld	a6, 776(sp)                     # 8-byte Folded Reload
	ld	a7, 768(sp)                     # 8-byte Folded Reload
	ld	t0, 760(sp)                     # 8-byte Folded Reload
	ld	t1, 752(sp)                     # 8-byte Folded Reload
.LBB0_29:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_23 Depth=2
                                        #       Parent Loop BB0_27 Depth=3
                                        #         Parent Loop BB0_28 Depth=4
                                        # =>        This Inner Loop Header: Depth=5
	.loc	0 391 65                        # source.c:391:65
	flw	fa5, 256(s1)
	.loc	0 394 27                        # source.c:394:27
	add	s5, s10, a0
	.loc	0 418 27                        # source.c:418:27
	add	s6, s8, a0
	.loc	0 394 27                        # source.c:394:27
	addi	a1, s5, 64
	.loc	0 391 25                        # source.c:391:25
	#APP
	vfmv.v.f	v0, fa5
	#NO_APP
	.loc	0 394 27                        # source.c:394:27
	#APP
	vle32.v	v1, (s5)
	#NO_APP
	ld	a2, 1064(sp)                    # 8-byte Folded Reload
	.loc	0 395 27                        # source.c:395:27
	#APP
	vlse32.v	v2, (a2), s9
	#NO_APP
	.loc	0 396 27                        # source.c:396:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 397 27                        # source.c:397:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 394 27                        # source.c:394:27
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s5, 128
	ld	a2, 1056(sp)                    # 8-byte Folded Reload
	.loc	0 395 27                        # source.c:395:27
	#APP
	vlse32.v	v2, (a2), s9
	#NO_APP
	.loc	0 396 27                        # source.c:396:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 397 27                        # source.c:397:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 394 27                        # source.c:394:27
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s5, 192
	ld	a2, 1048(sp)                    # 8-byte Folded Reload
	.loc	0 395 27                        # source.c:395:27
	#APP
	vlse32.v	v2, (a2), s9
	#NO_APP
	.loc	0 396 27                        # source.c:396:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 397 27                        # source.c:397:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 394 27                        # source.c:394:27
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 402 27                        # source.c:402:27
	addi	a1, s5, 256
	ld	a2, 1040(sp)                    # 8-byte Folded Reload
	.loc	0 395 27                        # source.c:395:27
	#APP
	vlse32.v	v2, (a2), s9
	#NO_APP
	.loc	0 396 27                        # source.c:396:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 397 27                        # source.c:397:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 402 27                        # source.c:402:27
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s5, 320
	ld	a2, 1032(sp)                    # 8-byte Folded Reload
	.loc	0 403 27                        # source.c:403:27
	#APP
	vlse32.v	v2, (a2), s9
	#NO_APP
	.loc	0 404 27                        # source.c:404:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 405 27                        # source.c:405:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 402 27                        # source.c:402:27
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s5, 384
	ld	a2, 1024(sp)                    # 8-byte Folded Reload
	.loc	0 403 27                        # source.c:403:27
	#APP
	vlse32.v	v2, (a2), s9
	#NO_APP
	.loc	0 404 27                        # source.c:404:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 405 27                        # source.c:405:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 402 27                        # source.c:402:27
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s5, 448
	ld	a2, 1016(sp)                    # 8-byte Folded Reload
	.loc	0 403 27                        # source.c:403:27
	#APP
	vlse32.v	v2, (a2), s9
	#NO_APP
	.loc	0 404 27                        # source.c:404:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 405 27                        # source.c:405:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 402 27                        # source.c:402:27
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 410 27                        # source.c:410:27
	addi	a1, s5, 512
	ld	a2, 1008(sp)                    # 8-byte Folded Reload
	.loc	0 403 27                        # source.c:403:27
	#APP
	vlse32.v	v2, (a2), s9
	#NO_APP
	.loc	0 404 27                        # source.c:404:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 405 27                        # source.c:405:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 410 27                        # source.c:410:27
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s5, 576
	ld	a2, 1000(sp)                    # 8-byte Folded Reload
	.loc	0 411 27                        # source.c:411:27
	#APP
	vlse32.v	v2, (a2), s9
	#NO_APP
	.loc	0 412 27                        # source.c:412:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 413 27                        # source.c:413:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 410 27                        # source.c:410:27
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s5, 640
	ld	a2, 992(sp)                     # 8-byte Folded Reload
	.loc	0 411 27                        # source.c:411:27
	#APP
	vlse32.v	v2, (a2), s9
	#NO_APP
	.loc	0 412 27                        # source.c:412:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 413 27                        # source.c:413:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 410 27                        # source.c:410:27
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 383 37                        # source.c:383:37
	addi	a2, a0, 256
	.loc	0 410 27                        # source.c:410:27
	addi	a1, s5, 704
	ld	a3, 984(sp)                     # 8-byte Folded Reload
	.loc	0 411 27                        # source.c:411:27
	#APP
	vlse32.v	v2, (a3), s9
	#NO_APP
	.loc	0 412 27                        # source.c:412:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 413 27                        # source.c:413:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 410 27                        # source.c:410:27
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 418 27                        # source.c:418:27
	addi	a1, s6, 64
	ld	a3, 976(sp)                     # 8-byte Folded Reload
	.loc	0 411 27                        # source.c:411:27
	#APP
	vlse32.v	v2, (a3), s9
	#NO_APP
	.loc	0 412 27                        # source.c:412:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 413 27                        # source.c:413:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 418 27                        # source.c:418:27
	#APP
	vle32.v	v1, (s6)
	#NO_APP
	ld	a3, 968(sp)                     # 8-byte Folded Reload
	.loc	0 419 27                        # source.c:419:27
	#APP
	vlse32.v	v2, (a3), s9
	#NO_APP
	.loc	0 420 27                        # source.c:420:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 421 27                        # source.c:421:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 418 27                        # source.c:418:27
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s6, 128
	ld	a3, 960(sp)                     # 8-byte Folded Reload
	.loc	0 419 27                        # source.c:419:27
	#APP
	vlse32.v	v2, (a3), s9
	#NO_APP
	.loc	0 420 27                        # source.c:420:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 421 27                        # source.c:421:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 418 27                        # source.c:418:27
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s6, 192
	ld	a3, 952(sp)                     # 8-byte Folded Reload
	.loc	0 419 27                        # source.c:419:27
	#APP
	vlse32.v	v2, (a3), s9
	#NO_APP
	.loc	0 420 27                        # source.c:420:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 421 27                        # source.c:421:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 418 27                        # source.c:418:27
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 426 27                        # source.c:426:27
	add	a1, a2, s8
	ld	a3, 944(sp)                     # 8-byte Folded Reload
	.loc	0 419 27                        # source.c:419:27
	#APP
	vlse32.v	v2, (a3), s9
	#NO_APP
	.loc	0 420 27                        # source.c:420:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 421 27                        # source.c:421:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 426 27                        # source.c:426:27
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s6, 320
	ld	a3, 936(sp)                     # 8-byte Folded Reload
	.loc	0 427 27                        # source.c:427:27
	#APP
	vlse32.v	v2, (a3), s9
	#NO_APP
	.loc	0 428 27                        # source.c:428:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 429 27                        # source.c:429:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 426 27                        # source.c:426:27
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s6, 384
	ld	a3, 928(sp)                     # 8-byte Folded Reload
	.loc	0 427 27                        # source.c:427:27
	#APP
	vlse32.v	v2, (a3), s9
	#NO_APP
	.loc	0 428 27                        # source.c:428:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 429 27                        # source.c:429:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 426 27                        # source.c:426:27
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s6, 448
	ld	a3, 920(sp)                     # 8-byte Folded Reload
	.loc	0 427 27                        # source.c:427:27
	#APP
	vlse32.v	v2, (a3), s9
	#NO_APP
	.loc	0 428 27                        # source.c:428:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 429 27                        # source.c:429:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 426 27                        # source.c:426:27
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 434 27                        # source.c:434:27
	addi	a1, s6, 512
	ld	a3, 912(sp)                     # 8-byte Folded Reload
	.loc	0 427 27                        # source.c:427:27
	#APP
	vlse32.v	v2, (a3), s9
	#NO_APP
	.loc	0 428 27                        # source.c:428:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 429 27                        # source.c:429:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 434 27                        # source.c:434:27
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s6, 576
	ld	a3, 904(sp)                     # 8-byte Folded Reload
	.loc	0 435 27                        # source.c:435:27
	#APP
	vlse32.v	v2, (a3), s9
	#NO_APP
	.loc	0 436 27                        # source.c:436:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 437 27                        # source.c:437:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 434 27                        # source.c:434:27
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s6, 640
	.loc	0 435 27                        # source.c:435:27
	#APP
	vlse32.v	v2, (t2), s9
	#NO_APP
	.loc	0 436 27                        # source.c:436:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 437 27                        # source.c:437:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 434 27                        # source.c:434:27
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 442 27                        # source.c:442:27
	add	a1, s7, a0
	.loc	0 434 27                        # source.c:434:27
	addi	a3, s6, 704
	.loc	0 435 27                        # source.c:435:27
	#APP
	vlse32.v	v2, (t3), s9
	#NO_APP
	.loc	0 436 27                        # source.c:436:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 437 27                        # source.c:437:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 434 27                        # source.c:434:27
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 442 27                        # source.c:442:27
	addi	a3, a1, 64
	.loc	0 435 27                        # source.c:435:27
	#APP
	vlse32.v	v2, (t4), s9
	#NO_APP
	.loc	0 436 27                        # source.c:436:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 437 27                        # source.c:437:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 442 27                        # source.c:442:27
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 443 27                        # source.c:443:27
	#APP
	vlse32.v	v2, (t5), s9
	#NO_APP
	.loc	0 444 27                        # source.c:444:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 445 27                        # source.c:445:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 442 27                        # source.c:442:27
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a3, a1, 128
	.loc	0 443 27                        # source.c:443:27
	#APP
	vlse32.v	v2, (t6), s9
	#NO_APP
	.loc	0 444 27                        # source.c:444:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 445 27                        # source.c:445:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 442 27                        # source.c:442:27
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a3, a1, 192
	.loc	0 443 27                        # source.c:443:27
	#APP
	vlse32.v	v2, (s0), s9
	#NO_APP
	.loc	0 444 27                        # source.c:444:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 445 27                        # source.c:445:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 442 27                        # source.c:442:27
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 450 27                        # source.c:450:27
	add	a3, a2, s7
	.loc	0 443 27                        # source.c:443:27
	#APP
	vlse32.v	v2, (s2), s9
	#NO_APP
	.loc	0 444 27                        # source.c:444:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 445 27                        # source.c:445:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 450 27                        # source.c:450:27
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a3, a1, 320
	.loc	0 451 27                        # source.c:451:27
	#APP
	vlse32.v	v2, (s3), s9
	#NO_APP
	.loc	0 452 27                        # source.c:452:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 453 27                        # source.c:453:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 450 27                        # source.c:450:27
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a3, a1, 384
	.loc	0 451 27                        # source.c:451:27
	#APP
	vlse32.v	v2, (s4), s9
	#NO_APP
	.loc	0 452 27                        # source.c:452:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 453 27                        # source.c:453:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 450 27                        # source.c:450:27
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a3, a1, 448
	.loc	0 451 27                        # source.c:451:27
	#APP
	vlse32.v	v2, (a4), s9
	#NO_APP
	.loc	0 452 27                        # source.c:452:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 453 27                        # source.c:453:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 450 27                        # source.c:450:27
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 458 27                        # source.c:458:27
	addi	a3, a1, 512
	.loc	0 451 27                        # source.c:451:27
	#APP
	vlse32.v	v2, (a5), s9
	#NO_APP
	.loc	0 452 27                        # source.c:452:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 453 27                        # source.c:453:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 458 27                        # source.c:458:27
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a3, a1, 576
	.loc	0 459 27                        # source.c:459:27
	#APP
	vlse32.v	v2, (a6), s9
	#NO_APP
	.loc	0 460 27                        # source.c:460:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 461 27                        # source.c:461:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 458 27                        # source.c:458:27
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a3, a1, 640
	.loc	0 459 27                        # source.c:459:27
	#APP
	vlse32.v	v2, (a7), s9
	#NO_APP
	.loc	0 460 27                        # source.c:460:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 461 27                        # source.c:461:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 458 27                        # source.c:458:27
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 459 27                        # source.c:459:27
	#APP
	vlse32.v	v2, (t0), s9
	#NO_APP
	.loc	0 460 27                        # source.c:460:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 461 27                        # source.c:461:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 458 27                        # source.c:458:27
	addi	a1, a1, 704
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 459 27                        # source.c:459:27
	#APP
	vlse32.v	v2, (t1), s9
	#NO_APP
	.loc	0 460 27                        # source.c:460:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 461 27                        # source.c:461:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 464 25                        # source.c:464:25
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	add	a1, ra, a0
	fsw	fa5, 0(a1)
	.loc	0 465 25                        # source.c:465:25
	#APP
	vfmax.vf	v0, v0, fs0
	#NO_APP
	.loc	0 466 25                        # source.c:466:25
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	.loc	0 468 34                        # source.c:468:34
	flw	fa4, 512(s1)
	.loc	0 466 25                        # source.c:466:25
	add	a0, a0, s11
	fsw	fa5, 0(a0)
	.loc	0 468 34                        # source.c:468:34
	fadd.s	fa5, fa5, fa4
	fsw	fa5, 512(s1)
	mv	a0, a2
	.loc	0 383 21                        # source.c:383:21
	lui	a1, 1
	bne	a2, a1, .LBB0_29
# %bb.30:                               #   in Loop: Header=BB0_28 Depth=4
	.loc	0 0 21 is_stmt 0                # source.c:0:21
	lui	a0, 1
	.loc	0 380 17 is_stmt 1              # source.c:380:17
	add	ra, ra, a0
	add	s11, s11, a0
	mv	s10, s8
	ld	a3, 744(sp)                     # 8-byte Folded Reload
	ld	s5, 896(sp)                     # 8-byte Folded Reload
	ld	a0, 872(sp)                     # 8-byte Folded Reload
	bgeu	a3, a0, .LBB0_28
# %bb.31:                               #   in Loop: Header=BB0_27 Depth=3
	.loc	0 0 17 is_stmt 0                # source.c:0:17
	ld	a5, 720(sp)                     # 8-byte Folded Reload
	.loc	0 377 58 is_stmt 1              # source.c:377:58
	addi	a5, a5, 1
	ld	s6, 736(sp)                     # 8-byte Folded Reload
	.loc	0 377 13 is_stmt 0              # source.c:377:13
	addi	s6, s6, 4
	ld	a2, 728(sp)                     # 8-byte Folded Reload
	addi	a2, a2, 4
	lui	s10, 1
	lui	s11, 2
	ld	ra, 680(sp)                     # 8-byte Folded Reload
	ld	a0, 688(sp)                     # 8-byte Folded Reload
	ld	s5, 712(sp)                     # 8-byte Folded Reload
	bne	a5, a0, .LBB0_27
# %bb.32:                               #   in Loop: Header=BB0_23 Depth=2
	.loc	0 0 13                          # source.c:0:13
	ld	a1, 656(sp)                     # 8-byte Folded Reload
	.loc	0 374 27 is_stmt 1              # source.c:374:27
	addi	a1, a1, 1
	.loc	0 374 9 is_stmt 0               # source.c:374:9
	li	a0, 8
	ld	a5, 888(sp)                     # 8-byte Folded Reload
	bne	a1, a0, .LBB0_23
# %bb.33:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 484 11 is_stmt 1              # source.c:484:11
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
	slli	a4, a1, 1
	sd	a1, 616(sp)                     # 8-byte Folded Spill
	.loc	0 488 13 is_stmt 1              # source.c:488:13
	bnez	a1, .LBB0_36
# %bb.35:                               #   in Loop: Header=BB0_34 Depth=2
	.loc	0 0 13 is_stmt 0                # source.c:0:13
	li	a6, 1
	j	.LBB0_37
.LBB0_36:                               #   in Loop: Header=BB0_34 Depth=2
	ld	a0, 496(sp)                     # 8-byte Folded Reload
	.loc	0 488 13                        # source.c:488:13
	and	a6, a4, a0
.LBB0_37:                               #   in Loop: Header=BB0_34 Depth=2
	.loc	0 0 13                          # source.c:0:13
	ld	s1, 520(sp)                     # 8-byte Folded Reload
	ld	a3, 512(sp)                     # 8-byte Folded Reload
	lui	a0, 20
	addiw	a1, a0, 1024
	.loc	0 488 13 is_stmt 1              # source.c:488:13
	slli	a0, a6, 16
	sd	a1, 712(sp)                     # 8-byte Folded Spill
	mul	a1, a6, a1
	add	a7, a3, a0
	ld	a3, 624(sp)                     # 8-byte Folded Reload
	add	a1, a1, a3
	sd	a1, 632(sp)                     # 8-byte Folded Spill
	ld	a1, 528(sp)                     # 8-byte Folded Reload
	add	t0, a1, a0
	sd	a4, 720(sp)                     # 8-byte Folded Spill
	sd	a6, 640(sp)                     # 8-byte Folded Spill
.LBB0_38:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_34 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_39 Depth 4
                                        #           Child Loop BB0_40 Depth 5
                                        #             Child Loop BB0_41 Depth 6
	.loc	0 0 13 is_stmt 0                # source.c:0:13
	sd	s1, 648(sp)                     # 8-byte Folded Spill
	slli	a0, s1, 2
	add	a3, ra, a0
	ld	a1, 672(sp)                     # 8-byte Folded Reload
	add	a2, a1, a0
	add	s10, s10, a2
	sd	s10, 1056(sp)                   # 8-byte Folded Spill
	add	s11, s11, a2
	sd	s11, 1048(sp)                   # 8-byte Folded Spill
	lui	a0, 3
	add	a0, a0, a2
	sd	a0, 1040(sp)                    # 8-byte Folded Spill
	lui	a0, 4
	add	a0, a0, a2
	sd	a0, 1032(sp)                    # 8-byte Folded Spill
	lui	a0, 5
	add	a0, a0, a2
	sd	a0, 1024(sp)                    # 8-byte Folded Spill
	lui	a0, 6
	add	a0, a0, a2
	sd	a0, 1016(sp)                    # 8-byte Folded Spill
	lui	a0, 7
	add	a0, a0, a2
	sd	a0, 1008(sp)                    # 8-byte Folded Spill
	lui	a0, 8
	add	a0, a0, a2
	sd	a0, 1000(sp)                    # 8-byte Folded Spill
	lui	a0, 9
	add	a0, a0, a2
	sd	a0, 992(sp)                     # 8-byte Folded Spill
	lui	a0, 10
	add	a0, a0, a2
	sd	a0, 984(sp)                     # 8-byte Folded Spill
	lui	a0, 11
	add	a0, a0, a2
	sd	a0, 976(sp)                     # 8-byte Folded Spill
	lui	a0, 12
	add	a0, a0, a2
	sd	a0, 968(sp)                     # 8-byte Folded Spill
	lui	a0, 13
	add	a0, a0, a2
	sd	a0, 960(sp)                     # 8-byte Folded Spill
	lui	a0, 14
	add	a0, a0, a2
	sd	a0, 952(sp)                     # 8-byte Folded Spill
	lui	a0, 15
	add	a0, a0, a2
	sd	a0, 944(sp)                     # 8-byte Folded Spill
	lui	a0, 16
	add	a0, a0, a2
	sd	a0, 936(sp)                     # 8-byte Folded Spill
	lui	a0, 17
	add	a0, a0, a2
	sd	a0, 928(sp)                     # 8-byte Folded Spill
	lui	a0, 18
	add	a0, a0, a2
	sd	a0, 920(sp)                     # 8-byte Folded Spill
	lui	a0, 19
	add	a0, a0, a2
	sd	a0, 912(sp)                     # 8-byte Folded Spill
	lui	a0, 20
	add	a0, a0, a2
	sd	a0, 904(sp)                     # 8-byte Folded Spill
	lui	t5, 21
	add	t5, t5, a2
	sd	t5, 872(sp)                     # 8-byte Folded Spill
	lui	t6, 22
	add	t6, t6, a2
	sd	t6, 864(sp)                     # 8-byte Folded Spill
	lui	s10, 23
	add	s10, s10, a2
	sd	s10, 856(sp)                    # 8-byte Folded Spill
	lui	s5, 24
	add	s5, s5, a2
	sd	s5, 848(sp)                     # 8-byte Folded Spill
	lui	s6, 25
	add	s6, s6, a2
	sd	s6, 840(sp)                     # 8-byte Folded Spill
	lui	s8, 26
	add	s8, s8, a2
	sd	s8, 832(sp)                     # 8-byte Folded Spill
	lui	s3, 27
	add	s3, s3, a2
	sd	s3, 824(sp)                     # 8-byte Folded Spill
	lui	s4, 28
	add	s4, s4, a2
	sd	s4, 816(sp)                     # 8-byte Folded Spill
	lui	s7, 29
	add	s7, s7, a2
	sd	s7, 808(sp)                     # 8-byte Folded Spill
	lui	ra, 30
	add	ra, ra, a2
	sd	ra, 800(sp)                     # 8-byte Folded Spill
	lui	t4, 31
	add	t4, t4, a2
	sd	t4, 792(sp)                     # 8-byte Folded Spill
	lui	s11, 32
	add	s11, s11, a2
	sd	s11, 784(sp)                    # 8-byte Folded Spill
	lui	s1, 33
	add	s1, s1, a2
	sd	s1, 776(sp)                     # 8-byte Folded Spill
	lui	s0, 34
	add	s0, s0, a2
	sd	s0, 768(sp)                     # 8-byte Folded Spill
	lui	a1, 35
	sd	a2, 1064(sp)                    # 8-byte Folded Spill
	add	a1, a1, a2
	sd	a1, 760(sp)                     # 8-byte Folded Spill
	sd	t0, 656(sp)                     # 8-byte Folded Spill
	sd	a7, 664(sp)                     # 8-byte Folded Spill
	ld	t3, 632(sp)                     # 8-byte Folded Reload
	mv	a0, a6
.LBB0_39:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_34 Depth=2
                                        #       Parent Loop BB0_38 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_40 Depth 5
                                        #             Child Loop BB0_41 Depth 6
	li	a1, 0
	sd	a0, 728(sp)                     # 8-byte Folded Spill
	sd	t0, 752(sp)                     # 8-byte Folded Spill
	mv	a0, t0
	sd	a7, 744(sp)                     # 8-byte Folded Spill
	mv	a2, a7
	sd	t3, 736(sp)                     # 8-byte Folded Spill
.LBB0_40:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_34 Depth=2
                                        #       Parent Loop BB0_38 Depth=3
                                        #         Parent Loop BB0_39 Depth=4
                                        # =>        This Loop Header: Depth=5
                                        #             Child Loop BB0_41 Depth 6
	li	t1, 0
	.loc	0 494 46 is_stmt 1              # source.c:494:46
	addi	a1, a1, 1
	sd	a1, 896(sp)                     # 8-byte Folded Spill
	.loc	0 497 25                        # source.c:497:25
	add	a6, t3, a5
	ld	s2, 880(sp)                     # 8-byte Folded Reload
	add	s2, s2, t3
	ld	s3, 872(sp)                     # 8-byte Folded Reload
	ld	s4, 864(sp)                     # 8-byte Folded Reload
	ld	s7, 856(sp)                     # 8-byte Folded Reload
	ld	ra, 848(sp)                     # 8-byte Folded Reload
	ld	t4, 840(sp)                     # 8-byte Folded Reload
	ld	s11, 832(sp)                    # 8-byte Folded Reload
	ld	s1, 824(sp)                     # 8-byte Folded Reload
	ld	s0, 816(sp)                     # 8-byte Folded Reload
	ld	a1, 808(sp)                     # 8-byte Folded Reload
	ld	t5, 800(sp)                     # 8-byte Folded Reload
	ld	t6, 792(sp)                     # 8-byte Folded Reload
	ld	s10, 784(sp)                    # 8-byte Folded Reload
	ld	s5, 776(sp)                     # 8-byte Folded Reload
	ld	s6, 768(sp)                     # 8-byte Folded Reload
	ld	s8, 760(sp)                     # 8-byte Folded Reload
.LBB0_41:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_34 Depth=2
                                        #       Parent Loop BB0_38 Depth=3
                                        #         Parent Loop BB0_39 Depth=4
                                        #           Parent Loop BB0_40 Depth=5
                                        # =>          This Inner Loop Header: Depth=6
	.loc	0 505 69                        # source.c:505:69
	flw	fa5, 256(a3)
	.loc	0 508 31                        # source.c:508:31
	add	t0, t3, t1
	.loc	0 532 31                        # source.c:532:31
	add	a7, s2, t1
	.loc	0 508 31                        # source.c:508:31
	addi	a5, t0, 64
	.loc	0 505 29                        # source.c:505:29
	#APP
	vfmv.v.f	v0, fa5
	#NO_APP
	.loc	0 508 31                        # source.c:508:31
	#APP
	vle32.v	v1, (t0)
	#NO_APP
	ld	a4, 1064(sp)                    # 8-byte Folded Reload
	.loc	0 509 31                        # source.c:509:31
	#APP
	vlse32.v	v2, (a4), s9
	#NO_APP
	.loc	0 510 31                        # source.c:510:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 511 31                        # source.c:511:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 508 31                        # source.c:508:31
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	addi	a5, t0, 128
	ld	a4, 1056(sp)                    # 8-byte Folded Reload
	.loc	0 509 31                        # source.c:509:31
	#APP
	vlse32.v	v2, (a4), s9
	#NO_APP
	.loc	0 510 31                        # source.c:510:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 511 31                        # source.c:511:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 508 31                        # source.c:508:31
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	addi	a5, t0, 192
	ld	a4, 1048(sp)                    # 8-byte Folded Reload
	.loc	0 509 31                        # source.c:509:31
	#APP
	vlse32.v	v2, (a4), s9
	#NO_APP
	.loc	0 510 31                        # source.c:510:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 511 31                        # source.c:511:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 508 31                        # source.c:508:31
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	.loc	0 516 31                        # source.c:516:31
	addi	a5, t0, 256
	ld	a4, 1040(sp)                    # 8-byte Folded Reload
	.loc	0 509 31                        # source.c:509:31
	#APP
	vlse32.v	v2, (a4), s9
	#NO_APP
	.loc	0 510 31                        # source.c:510:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 511 31                        # source.c:511:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 516 31                        # source.c:516:31
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	addi	a5, t0, 320
	ld	a4, 1032(sp)                    # 8-byte Folded Reload
	.loc	0 517 31                        # source.c:517:31
	#APP
	vlse32.v	v2, (a4), s9
	#NO_APP
	.loc	0 518 31                        # source.c:518:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 519 31                        # source.c:519:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 516 31                        # source.c:516:31
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	addi	a5, t0, 384
	ld	a4, 1024(sp)                    # 8-byte Folded Reload
	.loc	0 517 31                        # source.c:517:31
	#APP
	vlse32.v	v2, (a4), s9
	#NO_APP
	.loc	0 518 31                        # source.c:518:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 519 31                        # source.c:519:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 516 31                        # source.c:516:31
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	addi	a5, t0, 448
	ld	a4, 1016(sp)                    # 8-byte Folded Reload
	.loc	0 517 31                        # source.c:517:31
	#APP
	vlse32.v	v2, (a4), s9
	#NO_APP
	.loc	0 518 31                        # source.c:518:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 519 31                        # source.c:519:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 516 31                        # source.c:516:31
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	.loc	0 524 31                        # source.c:524:31
	addi	a5, t0, 512
	ld	a4, 1008(sp)                    # 8-byte Folded Reload
	.loc	0 517 31                        # source.c:517:31
	#APP
	vlse32.v	v2, (a4), s9
	#NO_APP
	.loc	0 518 31                        # source.c:518:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 519 31                        # source.c:519:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 524 31                        # source.c:524:31
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	addi	a5, t0, 576
	ld	a4, 1000(sp)                    # 8-byte Folded Reload
	.loc	0 525 31                        # source.c:525:31
	#APP
	vlse32.v	v2, (a4), s9
	#NO_APP
	.loc	0 526 31                        # source.c:526:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 527 31                        # source.c:527:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 524 31                        # source.c:524:31
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	addi	a5, t0, 640
	ld	a4, 992(sp)                     # 8-byte Folded Reload
	.loc	0 525 31                        # source.c:525:31
	#APP
	vlse32.v	v2, (a4), s9
	#NO_APP
	.loc	0 526 31                        # source.c:526:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 527 31                        # source.c:527:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 524 31                        # source.c:524:31
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	.loc	0 497 43                        # source.c:497:43
	addi	t2, t1, 256
	.loc	0 524 31                        # source.c:524:31
	addi	a5, t0, 704
	ld	a4, 984(sp)                     # 8-byte Folded Reload
	.loc	0 525 31                        # source.c:525:31
	#APP
	vlse32.v	v2, (a4), s9
	#NO_APP
	.loc	0 526 31                        # source.c:526:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 527 31                        # source.c:527:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 524 31                        # source.c:524:31
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	.loc	0 532 31                        # source.c:532:31
	addi	a5, a7, 64
	ld	a4, 976(sp)                     # 8-byte Folded Reload
	.loc	0 525 31                        # source.c:525:31
	#APP
	vlse32.v	v2, (a4), s9
	#NO_APP
	.loc	0 526 31                        # source.c:526:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 527 31                        # source.c:527:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 532 31                        # source.c:532:31
	#APP
	vle32.v	v1, (a7)
	#NO_APP
	ld	a4, 968(sp)                     # 8-byte Folded Reload
	.loc	0 533 31                        # source.c:533:31
	#APP
	vlse32.v	v2, (a4), s9
	#NO_APP
	.loc	0 534 31                        # source.c:534:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 535 31                        # source.c:535:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 532 31                        # source.c:532:31
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	addi	a5, a7, 128
	ld	a4, 960(sp)                     # 8-byte Folded Reload
	.loc	0 533 31                        # source.c:533:31
	#APP
	vlse32.v	v2, (a4), s9
	#NO_APP
	.loc	0 534 31                        # source.c:534:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 535 31                        # source.c:535:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 532 31                        # source.c:532:31
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	addi	a5, a7, 192
	ld	a4, 952(sp)                     # 8-byte Folded Reload
	.loc	0 533 31                        # source.c:533:31
	#APP
	vlse32.v	v2, (a4), s9
	#NO_APP
	.loc	0 534 31                        # source.c:534:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 535 31                        # source.c:535:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 532 31                        # source.c:532:31
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	.loc	0 540 31                        # source.c:540:31
	add	a5, t2, s2
	ld	a4, 944(sp)                     # 8-byte Folded Reload
	.loc	0 533 31                        # source.c:533:31
	#APP
	vlse32.v	v2, (a4), s9
	#NO_APP
	.loc	0 534 31                        # source.c:534:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 535 31                        # source.c:535:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 540 31                        # source.c:540:31
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	addi	a5, a7, 320
	ld	a4, 936(sp)                     # 8-byte Folded Reload
	.loc	0 541 31                        # source.c:541:31
	#APP
	vlse32.v	v2, (a4), s9
	#NO_APP
	.loc	0 542 31                        # source.c:542:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 543 31                        # source.c:543:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 540 31                        # source.c:540:31
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	addi	a5, a7, 384
	ld	a4, 928(sp)                     # 8-byte Folded Reload
	.loc	0 541 31                        # source.c:541:31
	#APP
	vlse32.v	v2, (a4), s9
	#NO_APP
	.loc	0 542 31                        # source.c:542:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 543 31                        # source.c:543:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 540 31                        # source.c:540:31
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	addi	a5, a7, 448
	ld	a4, 920(sp)                     # 8-byte Folded Reload
	.loc	0 541 31                        # source.c:541:31
	#APP
	vlse32.v	v2, (a4), s9
	#NO_APP
	.loc	0 542 31                        # source.c:542:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 543 31                        # source.c:543:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 540 31                        # source.c:540:31
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	.loc	0 548 31                        # source.c:548:31
	addi	a5, a7, 512
	ld	a4, 912(sp)                     # 8-byte Folded Reload
	.loc	0 541 31                        # source.c:541:31
	#APP
	vlse32.v	v2, (a4), s9
	#NO_APP
	.loc	0 542 31                        # source.c:542:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 543 31                        # source.c:543:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 548 31                        # source.c:548:31
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	addi	a5, a7, 576
	ld	a4, 904(sp)                     # 8-byte Folded Reload
	.loc	0 549 31                        # source.c:549:31
	#APP
	vlse32.v	v2, (a4), s9
	#NO_APP
	.loc	0 550 31                        # source.c:550:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 551 31                        # source.c:551:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 548 31                        # source.c:548:31
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	addi	a5, a7, 640
	.loc	0 549 31                        # source.c:549:31
	#APP
	vlse32.v	v2, (s3), s9
	#NO_APP
	.loc	0 550 31                        # source.c:550:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 551 31                        # source.c:551:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 548 31                        # source.c:548:31
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	.loc	0 556 31                        # source.c:556:31
	add	a5, a6, t1
	.loc	0 548 31                        # source.c:548:31
	addi	a4, a7, 704
	.loc	0 549 31                        # source.c:549:31
	#APP
	vlse32.v	v2, (s4), s9
	#NO_APP
	.loc	0 550 31                        # source.c:550:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 551 31                        # source.c:551:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 548 31                        # source.c:548:31
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 556 31                        # source.c:556:31
	addi	a4, a5, 64
	.loc	0 549 31                        # source.c:549:31
	#APP
	vlse32.v	v2, (s7), s9
	#NO_APP
	.loc	0 550 31                        # source.c:550:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 551 31                        # source.c:551:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 556 31                        # source.c:556:31
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	.loc	0 557 31                        # source.c:557:31
	#APP
	vlse32.v	v2, (ra), s9
	#NO_APP
	.loc	0 558 31                        # source.c:558:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 559 31                        # source.c:559:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 556 31                        # source.c:556:31
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addi	a4, a5, 128
	.loc	0 557 31                        # source.c:557:31
	#APP
	vlse32.v	v2, (t4), s9
	#NO_APP
	.loc	0 558 31                        # source.c:558:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 559 31                        # source.c:559:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 556 31                        # source.c:556:31
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addi	a4, a5, 192
	.loc	0 557 31                        # source.c:557:31
	#APP
	vlse32.v	v2, (s11), s9
	#NO_APP
	.loc	0 558 31                        # source.c:558:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 559 31                        # source.c:559:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 556 31                        # source.c:556:31
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 564 31                        # source.c:564:31
	add	a4, t2, a6
	.loc	0 557 31                        # source.c:557:31
	#APP
	vlse32.v	v2, (s1), s9
	#NO_APP
	.loc	0 558 31                        # source.c:558:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 559 31                        # source.c:559:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 564 31                        # source.c:564:31
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addi	a4, a5, 320
	.loc	0 565 31                        # source.c:565:31
	#APP
	vlse32.v	v2, (s0), s9
	#NO_APP
	.loc	0 566 31                        # source.c:566:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 567 31                        # source.c:567:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 564 31                        # source.c:564:31
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addi	a4, a5, 384
	.loc	0 565 31                        # source.c:565:31
	#APP
	vlse32.v	v2, (a1), s9
	#NO_APP
	.loc	0 566 31                        # source.c:566:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 567 31                        # source.c:567:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 564 31                        # source.c:564:31
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addi	a4, a5, 448
	.loc	0 565 31                        # source.c:565:31
	#APP
	vlse32.v	v2, (t5), s9
	#NO_APP
	.loc	0 566 31                        # source.c:566:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 567 31                        # source.c:567:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 564 31                        # source.c:564:31
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 572 31                        # source.c:572:31
	addi	a4, a5, 512
	.loc	0 565 31                        # source.c:565:31
	#APP
	vlse32.v	v2, (t6), s9
	#NO_APP
	.loc	0 566 31                        # source.c:566:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 567 31                        # source.c:567:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 572 31                        # source.c:572:31
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addi	a4, a5, 576
	.loc	0 573 31                        # source.c:573:31
	#APP
	vlse32.v	v2, (s10), s9
	#NO_APP
	.loc	0 574 31                        # source.c:574:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 575 31                        # source.c:575:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 572 31                        # source.c:572:31
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addi	a4, a5, 640
	.loc	0 573 31                        # source.c:573:31
	#APP
	vlse32.v	v2, (s5), s9
	#NO_APP
	.loc	0 574 31                        # source.c:574:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 575 31                        # source.c:575:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 572 31                        # source.c:572:31
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 573 31                        # source.c:573:31
	#APP
	vlse32.v	v2, (s6), s9
	#NO_APP
	.loc	0 574 31                        # source.c:574:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 575 31                        # source.c:575:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 572 31                        # source.c:572:31
	addi	a4, a5, 704
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 573 31                        # source.c:573:31
	#APP
	vlse32.v	v2, (s8), s9
	#NO_APP
	.loc	0 574 31                        # source.c:574:31
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 575 31                        # source.c:575:31
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 578 29                        # source.c:578:29
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	add	a4, a2, t1
	fsw	fa5, 0(a4)
	.loc	0 579 29                        # source.c:579:29
	#APP
	vfmax.vf	v0, v0, fs0
	#NO_APP
	.loc	0 580 29                        # source.c:580:29
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	.loc	0 582 38                        # source.c:582:38
	flw	fa4, 512(a3)
	.loc	0 580 29                        # source.c:580:29
	add	t1, t1, a0
	fsw	fa5, 0(t1)
	.loc	0 582 38                        # source.c:582:38
	fadd.s	fa5, fa5, fa4
	fsw	fa5, 512(a3)
	mv	t1, t2
	.loc	0 497 25                        # source.c:497:25
	lui	a4, 1
	bne	t2, a4, .LBB0_41
# %bb.42:                               #   in Loop: Header=BB0_40 Depth=5
	.loc	0 0 25 is_stmt 0                # source.c:0:25
	lui	a1, 1
	.loc	0 494 21 is_stmt 1              # source.c:494:21
	add	a2, a2, a1
	add	a0, a0, a1
	mv	t3, s2
	li	a4, 16
	ld	a5, 888(sp)                     # 8-byte Folded Reload
	ld	a1, 896(sp)                     # 8-byte Folded Reload
	bne	a1, a4, .LBB0_40
# %bb.43:                               #   in Loop: Header=BB0_39 Depth=4
	.loc	0 0 21 is_stmt 0                # source.c:0:21
	ld	a1, 728(sp)                     # 8-byte Folded Reload
	.loc	0 491 67 is_stmt 1              # source.c:491:67
	addi	a0, a1, 1
	ld	a2, 712(sp)                     # 8-byte Folded Reload
	ld	t3, 736(sp)                     # 8-byte Folded Reload
	.loc	0 491 17 is_stmt 0              # source.c:491:17
	add	t3, t3, a2
	lui	a2, 16
	ld	a7, 744(sp)                     # 8-byte Folded Reload
	add	a7, a7, a2
	ld	t0, 752(sp)                     # 8-byte Folded Reload
	add	t0, t0, a2
	ld	a4, 720(sp)                     # 8-byte Folded Reload
	bgeu	a4, a1, .LBB0_39
# %bb.44:                               #   in Loop: Header=BB0_38 Depth=3
	.loc	0 0 17                          # source.c:0:17
	ld	s1, 648(sp)                     # 8-byte Folded Reload
	.loc	0 488 58 is_stmt 1              # source.c:488:58
	addi	s1, s1, 1
	ld	a7, 664(sp)                     # 8-byte Folded Reload
	.loc	0 488 13 is_stmt 0              # source.c:488:13
	addi	a7, a7, 4
	ld	t0, 656(sp)                     # 8-byte Folded Reload
	addi	t0, t0, 4
	lui	s10, 1
	lui	s11, 2
	ld	ra, 680(sp)                     # 8-byte Folded Reload
	ld	a0, 688(sp)                     # 8-byte Folded Reload
	ld	a6, 640(sp)                     # 8-byte Folded Reload
	bne	s1, a0, .LBB0_38
# %bb.45:                               #   in Loop: Header=BB0_34 Depth=2
	.loc	0 0 13                          # source.c:0:13
	ld	a1, 616(sp)                     # 8-byte Folded Reload
	.loc	0 485 28 is_stmt 1              # source.c:485:28
	addi	a1, a1, 1
	.loc	0 485 9 is_stmt 0               # source.c:485:9
	li	a0, 16
	bne	a1, a0, .LBB0_34
# %bb.46:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 602 13 is_stmt 1              # source.c:602:13
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 611 59                        # source.c:611:59
	addi	s2, ra, 768
.Lpcrel_hi11:
	auipc	a0, %pcrel_hi(.LCPI0_0)
	.loc	0 629 59                        # source.c:629:59
	addi	a1, ra, 1024
	ld	a2, 136(sp)                     # 8-byte Folded Reload
	.loc	0 608 17                        # source.c:608:17
	#APP
	vle32.v	v1, (a2)
	#NO_APP
.Lpcrel_hi12:
	auipc	a2, %pcrel_hi(.LCPI0_1)
	flw	fs4, %pcrel_lo(.Lpcrel_hi11)(a0)
	ld	a0, 432(sp)                     # 8-byte Folded Reload
	.loc	0 611 59                        # source.c:611:59
	add	s3, s2, a0
	ld	a3, 424(sp)                     # 8-byte Folded Reload
	add	s2, s2, a3
	flw	fs3, %pcrel_lo(.Lpcrel_hi12)(a2)
	.loc	0 629 59                        # source.c:629:59
	add	a0, a0, a1
	.loc	0 609 17                        # source.c:609:17
	#APP
	vfmv.v.f	v2, fs1
	#NO_APP
	.loc	0 610 17                        # source.c:610:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 611 17                        # source.c:611:17
	#APP
	vse32.v	v3, (s3)
	#NO_APP
	ld	a2, 144(sp)                     # 8-byte Folded Reload
	.loc	0 608 17                        # source.c:608:17
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 609 17                        # source.c:609:17
	#APP
	vfmv.v.f	v2, fs1
	#NO_APP
	.loc	0 610 17                        # source.c:610:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 611 17                        # source.c:611:17
	#APP
	vse32.v	v3, (s2)
	#NO_APP
	.loc	0 622 13                        # source.c:622:13
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 628 17                        # source.c:628:17
	#APP
	vfmv.v.f	v1, fs4
	#NO_APP
	.loc	0 629 17                        # source.c:629:17
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	.loc	0 630 17                        # source.c:630:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 631 17                        # source.c:631:17
	#APP
	vfmv.v.f	v1, fs3
	#NO_APP
	.loc	0 632 17                        # source.c:632:17
	#APP
	vle32.v	v2, (s3)
	#NO_APP
	.loc	0 633 17                        # source.c:633:17
	#APP
	vfmul.vv	v4, v1, v2
	#NO_APP
	.loc	0 634 17                        # source.c:634:17
	#APP
	vfadd.vv	v1, v3, v4
	#NO_APP
	.loc	0 635 17                        # source.c:635:17
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	.loc	0 628 17                        # source.c:628:17
	#APP
	vfmv.v.f	v1, fs4
	#NO_APP
	.loc	0 629 59                        # source.c:629:59
	add	a1, a1, a3
	.loc	0 629 17 is_stmt 0              # source.c:629:17
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	.loc	0 630 17 is_stmt 1              # source.c:630:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 631 17                        # source.c:631:17
	#APP
	vfmv.v.f	v1, fs3
	#NO_APP
	.loc	0 632 17                        # source.c:632:17
	#APP
	vle32.v	v2, (s2)
	#NO_APP
	.loc	0 633 17                        # source.c:633:17
	#APP
	vfmul.vv	v4, v1, v2
	#NO_APP
	.loc	0 634 17                        # source.c:634:17
	#APP
	vfadd.vv	v1, v3, v4
	#NO_APP
	.loc	0 635 17                        # source.c:635:17
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	.loc	0 645 11                        # source.c:645:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a6, 15
	li	a7, 30
	ld	s8, 520(sp)                     # 8-byte Folded Reload
	j	.LBB0_48
.LBB0_47:                               #   in Loop: Header=BB0_48 Depth=2
	.loc	0 646 28                        # source.c:646:28
	addiw	a6, a6, 1
	.loc	0 646 9 is_stmt 0               # source.c:646:9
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
	ld	a0, 488(sp)                     # 8-byte Folded Reload
	add	a3, a3, a0
	mv	s1, s8
	j	.LBB0_56
.LBB0_55:                               #   in Loop: Header=BB0_56 Depth=3
	.loc	0 649 58 is_stmt 1              # source.c:649:58
	addi	s1, s1, 1
	.loc	0 649 13 is_stmt 0              # source.c:649:13
	addi	a3, a3, 4
	ld	a0, 688(sp)                     # 8-byte Folded Reload
	beq	s1, a0, .LBB0_47
.LBB0_56:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_48 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_58 Depth 4
                                        #           Child Loop BB0_59 Depth 5
	.loc	0 652 17 is_stmt 1              # source.c:652:17
	bltu	a4, t1, .LBB0_55
# %bb.57:                               #   in Loop: Header=BB0_56 Depth=3
	.loc	0 0 17 is_stmt 0                # source.c:0:17
	slli	s0, s1, 2
	add	s0, s0, ra
	.loc	0 659 59 is_stmt 1              # source.c:659:59
	flw	fa5, 0(s0)
	mv	a0, a3
	mv	a2, t0
.LBB0_58:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_48 Depth=2
                                        #       Parent Loop BB0_56 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_59 Depth 5
	.loc	0 659 19                        # source.c:659:19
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
	.loc	0 664 23                        # source.c:664:23
	#APP
	vlse32.v	v1, (a5), s9
	#NO_APP
	.loc	0 665 67                        # source.c:665:67
	flw	fa5, 768(s0)
	.loc	0 665 23 is_stmt 0              # source.c:665:23
	#APP
	vfsub.vf	v3, v1, fa5
	#NO_APP
	.loc	0 666 23 is_stmt 1              # source.c:666:23
	#APP
	vfmul.vv	v3, v3, v3
	#NO_APP
	.loc	0 667 23                        # source.c:667:23
	#APP
	vfredosum.vs	v0, v3, v0
	#NO_APP
	.loc	0 660 36                        # source.c:660:36
	addi	a2, a2, -1
	add	a5, a5, s10
	.loc	0 660 19 is_stmt 0              # source.c:660:19
	bnez	a2, .LBB0_59
# %bb.60:                               #   in Loop: Header=BB0_58 Depth=4
	.loc	0 672 19 is_stmt 1              # source.c:672:19
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	.loc	0 652 75                        # source.c:652:75
	addi	a2, a1, 1
	.loc	0 672 19                        # source.c:672:19
	fsw	fa5, 0(s0)
	.loc	0 652 17                        # source.c:652:17
	lui	a5, 16
	add	a0, a0, a5
	bltu	a1, a4, .LBB0_58
	j	.LBB0_55
.LBB0_61:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 686 13                        # source.c:686:13
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 695 59                        # source.c:695:59
	addi	s4, ra, 1280
	ld	a0, 56(sp)                      # 8-byte Folded Reload
	.loc	0 692 17                        # source.c:692:17
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s5, 432(sp)                     # 8-byte Folded Reload
	.loc	0 695 59                        # source.c:695:59
	add	s5, s5, s4
	.loc	0 693 17                        # source.c:693:17
	#APP
	vfmv.v.f	v2, fs1
	#NO_APP
	.loc	0 694 17                        # source.c:694:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 695 17                        # source.c:695:17
	#APP
	vse32.v	v3, (s5)
	#NO_APP
	ld	a0, 64(sp)                      # 8-byte Folded Reload
	.loc	0 692 17                        # source.c:692:17
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 693 17                        # source.c:693:17
	#APP
	vfmv.v.f	v2, fs1
	#NO_APP
	.loc	0 694 17                        # source.c:694:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	ld	a0, 424(sp)                     # 8-byte Folded Reload
	.loc	0 695 59                        # source.c:695:59
	add	s4, s4, a0
	.loc	0 695 17 is_stmt 0              # source.c:695:17
	#APP
	vse32.v	v3, (s4)
	#NO_APP
	ld	s0, 184(sp)                     # 8-byte Folded Reload
	ld	s1, 176(sp)                     # 8-byte Folded Reload
	ld	a1, 120(sp)                     # 8-byte Folded Reload
.LBB0_62:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	.loc	0 704 41 is_stmt 1              # source.c:704:41
	flw	fa5, 0(s0)
.Lpcrel_hi13:
	auipc	a0, %pcrel_hi(.LCPI0_2)
	fld	fa4, %pcrel_lo(.Lpcrel_hi13)(a0)
	fcvt.d.s	fa5, fa5
	.loc	0 704 52 is_stmt 0              # source.c:704:52
	fadd.d	fa5, fa5, fa4
	.loc	0 704 41                        # source.c:704:41
	fcvt.s.d	fa5, fa5
	.loc	0 704 35                        # source.c:704:35
	fsqrt.s	fa0, fa5
	.loc	0 704 33                        # source.c:704:33
	feq.s	a0, fa0, fa0
	beqz	a0, .LBB0_64
.LBB0_63:                               #   in Loop: Header=BB0_62 Depth=2
	fdiv.s	fa5, fs2, fa0
	.loc	0 704 26                        # source.c:704:26
	fsw	fa5, 0(s1)
	.loc	0 702 29 is_stmt 1              # source.c:702:29
	addi	s1, s1, 4
	addi	s0, s0, 4
	.loc	0 702 7 is_stmt 0               # source.c:702:7
	bne	s1, a1, .LBB0_62
	j	.LBB0_65
.LBB0_64:                               #   in Loop: Header=BB0_62 Depth=2
	.loc	0 704 33 is_stmt 1              # source.c:704:33
	fmv.s	fa0, fa5
	call	sqrtf
.Ltmp1:
	.loc	0 0 33 is_stmt 0                # source.c:0:33
	ld	a1, 120(sp)                     # 8-byte Folded Reload
	ld	ra, 680(sp)                     # 8-byte Folded Reload
	j	.LBB0_63
.LBB0_65:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 711 13 is_stmt 1              # source.c:711:13
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
.Lpcrel_hi14:
	.loc	0 720 59                        # source.c:720:59
	auipc	a0, %pcrel_hi(bn_invstd)
	ld	a1, 32(sp)                      # 8-byte Folded Reload
	.loc	0 717 17                        # source.c:717:17
	#APP
	vle32.v	v1, (a1)
	#NO_APP
.Lpcrel_hi16:
	auipc	a1, %pcrel_hi(.LCPI0_3)
	flw	fa5, %pcrel_lo(.Lpcrel_hi16)(a1)
	ld	t5, 24(sp)                      # 8-byte Folded Reload
	ld	a4, 432(sp)                     # 8-byte Folded Reload
	.loc	0 722 59                        # source.c:722:59
	add	a1, t5, a4
	.loc	0 720 59                        # source.c:720:59
	addi	t6, a0, %pcrel_lo(.Lpcrel_hi14)
	.loc	0 718 17                        # source.c:718:17
	#APP
	vle32.v	v2, (s3)
	#NO_APP
	.loc	0 720 59                        # source.c:720:59
	add	a0, t6, a4
	.loc	0 719 17                        # source.c:719:17
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 720 17                        # source.c:720:17
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a5, 424(sp)                     # 8-byte Folded Reload
	.loc	0 722 59                        # source.c:722:59
	add	a0, t5, a5
	.loc	0 721 17                        # source.c:721:17
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 722 17                        # source.c:722:17
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	ld	a2, 40(sp)                      # 8-byte Folded Reload
	.loc	0 717 17                        # source.c:717:17
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 739 59                        # source.c:739:59
	addi	a2, ra, 1536
	.loc	0 718 17                        # source.c:718:17
	#APP
	vle32.v	v2, (s2)
	#NO_APP
	.loc	0 720 59                        # source.c:720:59
	add	a3, t6, a5
	.loc	0 719 17                        # source.c:719:17
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 720 17                        # source.c:720:17
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 739 59                        # source.c:739:59
	add	a3, a2, a4
	.loc	0 721 17                        # source.c:721:17
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 722 17                        # source.c:722:17
	#APP
	vse32.v	v2, (a0)
	#NO_APP
	.loc	0 733 13                        # source.c:733:13
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 739 17                        # source.c:739:17
	#APP
	vle32.v	v1, (a3)
	#NO_APP
.Lpcrel_hi15:
	.loc	0 742 59                        # source.c:742:59
	auipc	a3, %pcrel_hi(.L_MergedGlobals.1)
	addi	t0, a3, %pcrel_lo(.Lpcrel_hi15)
	.loc	0 740 17                        # source.c:740:17
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	.loc	0 742 59                        # source.c:742:59
	add	a1, t0, a4
	.loc	0 741 17                        # source.c:741:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 742 17                        # source.c:742:17
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	t4, 416(sp)                     # 8-byte Folded Reload
	.loc	0 744 59                        # source.c:744:59
	add	a1, t4, a4
	.loc	0 743 17                        # source.c:743:17
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 744 17                        # source.c:744:17
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	.loc	0 744 59 is_stmt 0              # source.c:744:59
	add	a1, t4, a5
	.loc	0 739 59 is_stmt 1              # source.c:739:59
	add	a2, a2, a5
	.loc	0 739 17 is_stmt 0              # source.c:739:17
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 742 59 is_stmt 1              # source.c:742:59
	add	a2, t0, a5
	.loc	0 740 17                        # source.c:740:17
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	.loc	0 762 59                        # source.c:762:59
	addi	a0, t0, 256
	add	a3, a0, a4
	.loc	0 741 17                        # source.c:741:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 742 17                        # source.c:742:17
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 743 17                        # source.c:743:17
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 744 17                        # source.c:744:17
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	.loc	0 755 13                        # source.c:755:13
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 761 17                        # source.c:761:17
	#APP
	vfmv.v.f	v1, fs4
	#NO_APP
	.loc	0 762 17                        # source.c:762:17
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	.loc	0 763 17                        # source.c:763:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 764 17                        # source.c:764:17
	#APP
	vfmv.v.f	v1, fs3
	#NO_APP
	.loc	0 765 17                        # source.c:765:17
	#APP
	vle32.v	v2, (s5)
	#NO_APP
	.loc	0 766 17                        # source.c:766:17
	#APP
	vfmv.v.f	v4, fa5
	#NO_APP
	.loc	0 767 17                        # source.c:767:17
	#APP
	vfmul.vv	v5, v2, v4
	#NO_APP
	.loc	0 768 17                        # source.c:768:17
	#APP
	vfmul.vv	v2, v1, v5
	#NO_APP
	.loc	0 769 17                        # source.c:769:17
	#APP
	vfadd.vv	v1, v3, v2
	#NO_APP
	.loc	0 770 17                        # source.c:770:17
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	.loc	0 761 17                        # source.c:761:17
	#APP
	vfmv.v.f	v1, fs4
	#NO_APP
	.loc	0 762 59                        # source.c:762:59
	add	a0, a0, a5
	.loc	0 762 17 is_stmt 0              # source.c:762:17
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	.loc	0 763 17 is_stmt 1              # source.c:763:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 764 17                        # source.c:764:17
	#APP
	vfmv.v.f	v1, fs3
	#NO_APP
	.loc	0 765 17                        # source.c:765:17
	#APP
	vle32.v	v2, (s4)
	#NO_APP
	.loc	0 766 17                        # source.c:766:17
	#APP
	vfmv.v.f	v4, fa5
	#NO_APP
	.loc	0 767 17                        # source.c:767:17
	#APP
	vfmul.vv	v5, v2, v4
	#NO_APP
	.loc	0 768 17                        # source.c:768:17
	#APP
	vfmul.vv	v2, v1, v5
	#NO_APP
	.loc	0 769 17                        # source.c:769:17
	#APP
	vfadd.vv	v1, v3, v2
	#NO_APP
	.loc	0 770 17                        # source.c:770:17
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	li	a6, 15
	li	s2, 23
	ld	s3, 48(sp)                      # 8-byte Folded Reload
.LBB0_66:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_69 Depth 3
                                        #         Child Loop BB0_70 Depth 4
	.loc	0 0 17 is_stmt 0                # source.c:0:17
	slliw	a3, a6, 1
	li	a0, 31
	mv	a7, a3
	bltu	a0, a3, .LBB0_68
# %bb.67:                               #   in Loop: Header=BB0_66 Depth=2
	li	a7, 31
.LBB0_68:                               #   in Loop: Header=BB0_66 Depth=2
	addi	t2, a3, 1
	addi	t3, a3, 2
	mv	t1, s8
.LBB0_69:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_66 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_70 Depth 4
	slli	a2, t1, 2
	add	s1, ra, a2
	add	s0, t6, a2
	add	a4, t0, a2
	mv	a0, a7
.LBB0_70:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_66 Depth=2
                                        #       Parent Loop BB0_69 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 786 123 is_stmt 1             # source.c:786:123
	subw	a3, t3, a0
	.loc	0 788 75                        # source.c:788:75
	addi	a1, a0, -30
	.loc	0 788 64 is_stmt 0              # source.c:788:64
	add	a5, s3, a2
	.loc	0 786 15 is_stmt 1              # source.c:786:15
	#APP
	vsetvli	a3, a3, e32, m1, ta, ma
	#NO_APP
	.loc	0 788 64                        # source.c:788:64
	slli	a1, a1, 8
	add	a5, a5, a1
	.loc	0 788 17 is_stmt 0              # source.c:788:17
	#APP
	vlse32.v	v1, (a5), s9
	#NO_APP
	.loc	0 789 65 is_stmt 1              # source.c:789:65
	flw	fa5, 768(s1)
	.loc	0 789 17 is_stmt 0              # source.c:789:17
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 790 17 is_stmt 1              # source.c:790:17
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 791 65                        # source.c:791:65
	flw	fa5, 0(s0)
	.loc	0 793 64                        # source.c:793:64
	add	a5, t5, a2
	add	a5, a5, a1
	.loc	0 791 17                        # source.c:791:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 792 17                        # source.c:792:17
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 793 17                        # source.c:793:17
	#APP
	vsse32.v	v2, (a5), s9
	#NO_APP
	.loc	0 794 65                        # source.c:794:65
	flw	fa5, 1536(s1)
	.loc	0 794 17 is_stmt 0              # source.c:794:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 795 17 is_stmt 1              # source.c:795:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 796 65                        # source.c:796:65
	flw	fa5, 0(a4)
	.loc	0 798 64                        # source.c:798:64
	add	a5, t4, a2
	.loc	0 796 17                        # source.c:796:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 797 17                        # source.c:797:17
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 798 64                        # source.c:798:64
	add	a1, a1, a5
	.loc	0 798 17 is_stmt 0              # source.c:798:17
	#APP
	vsse32.v	v2, (a1), s9
	#NO_APP
	.loc	0 800 18 is_stmt 1              # source.c:800:18
	addw	a0, a0, a3
	.loc	0 783 13                        # source.c:783:13
	bge	t2, a0, .LBB0_70
# %bb.71:                               #   in Loop: Header=BB0_69 Depth=3
	.loc	0 779 54                        # source.c:779:54
	addi	t1, t1, 1
	ld	a0, 688(sp)                     # 8-byte Folded Reload
	.loc	0 779 9 is_stmt 0               # source.c:779:9
	bne	t1, a0, .LBB0_69
# %bb.72:                               #   in Loop: Header=BB0_66 Depth=2
	.loc	0 777 33 is_stmt 1              # source.c:777:33
	addiw	a6, a6, 1
	.loc	0 777 7 is_stmt 0               # source.c:777:7
	bne	a6, s2, .LBB0_66
# %bb.73:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 811 11 is_stmt 1              # source.c:811:11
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
	addi	t1, a0, -1
	slli	a0, a0, 12
	ld	t2, 480(sp)                     # 8-byte Folded Reload
	add	t2, t2, a0
	ld	t3, 472(sp)                     # 8-byte Folded Reload
	add	t3, t3, a0
	ld	t4, 464(sp)                     # 8-byte Folded Reload
	add	t4, t4, a0
	slli	a3, a6, 1
	mv	t5, s8
.LBB0_77:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_74 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_78 Depth 4
	slli	a0, t5, 2
	add	s1, ra, a0
	add	a2, t6, a0
	add	a0, a0, t0
	mv	a5, t4
	mv	a4, t3
	mv	a1, t2
	mv	s0, t1
.LBB0_78:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_74 Depth=2
                                        #       Parent Loop BB0_77 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 825 25 is_stmt 1              # source.c:825:25
	#APP
	vlse32.v	v1, (a1), s9
	#NO_APP
	.loc	0 826 73                        # source.c:826:73
	flw	fa5, 768(s1)
	.loc	0 826 25 is_stmt 0              # source.c:826:25
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 827 25 is_stmt 1              # source.c:827:25
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 828 73                        # source.c:828:73
	flw	fa5, 0(a2)
	.loc	0 828 25 is_stmt 0              # source.c:828:25
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 829 25 is_stmt 1              # source.c:829:25
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 830 25                        # source.c:830:25
	#APP
	vsse32.v	v2, (a4), s9
	#NO_APP
	.loc	0 831 73                        # source.c:831:73
	flw	fa5, 1536(s1)
	.loc	0 831 25 is_stmt 0              # source.c:831:25
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 832 25 is_stmt 1              # source.c:832:25
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 833 73                        # source.c:833:73
	flw	fa5, 0(a0)
	.loc	0 833 25 is_stmt 0              # source.c:833:25
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 834 25 is_stmt 1              # source.c:834:25
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 835 25                        # source.c:835:25
	#APP
	vsse32.v	v2, (a5), s9
	#NO_APP
	.loc	0 818 47                        # source.c:818:47
	addi	s0, s0, 1
	add	a1, a1, s10
	add	a4, a4, s10
	add	a5, a5, s10
	.loc	0 818 17 is_stmt 0              # source.c:818:17
	bgeu	a3, s0, .LBB0_78
# %bb.79:                               #   in Loop: Header=BB0_77 Depth=3
	.loc	0 815 58 is_stmt 1              # source.c:815:58
	addi	t5, t5, 1
	.loc	0 815 13 is_stmt 0              # source.c:815:13
	addi	t2, t2, 4
	addi	t3, t3, 4
	addi	t4, t4, 4
	ld	a0, 688(sp)                     # 8-byte Folded Reload
	bne	t5, a0, .LBB0_77
# %bb.80:                               #   in Loop: Header=BB0_74 Depth=2
	.loc	0 812 28 is_stmt 1              # source.c:812:28
	addi	a6, a6, 1
	.loc	0 812 9 is_stmt 0               # source.c:812:9
	addi	a7, a7, 2
	bne	a6, s2, .LBB0_74
# %bb.81:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 852 11 is_stmt 1              # source.c:852:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a7, 62
	li	a6, 31
.LBB0_82:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_85 Depth 3
                                        #         Child Loop BB0_86 Depth 4
                                        #           Child Loop BB0_87 Depth 5
	.loc	0 0 11 is_stmt 0                # source.c:0:11
	li	a0, 63
	mv	t1, a7
	bltu	a0, a7, .LBB0_84
# %bb.83:                               #   in Loop: Header=BB0_82 Depth=2
	li	t1, 63
.LBB0_84:                               #   in Loop: Header=BB0_82 Depth=2
	slli	t4, t1, 16
	ld	t2, 456(sp)                     # 8-byte Folded Reload
	add	t2, t2, t4
	ld	t3, 448(sp)                     # 8-byte Folded Reload
	add	t3, t3, t4
	ld	a0, 440(sp)                     # 8-byte Folded Reload
	add	t4, t4, a0
	slli	s2, a6, 1
	mv	t5, s8
.LBB0_85:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_82 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_86 Depth 4
                                        #           Child Loop BB0_87 Depth 5
	slli	s4, t5, 2
	add	s3, t6, s4
	add	a2, ra, s4
	add	a0, t0, s4
	mv	s6, t4
	mv	s7, t3
	mv	a3, t2
	mv	a1, t1
.LBB0_86:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_82 Depth=2
                                        #       Parent Loop BB0_85 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_87 Depth 5
	mv	s5, a1
	.loc	0 861 44 is_stmt 1              # source.c:861:44
	flw	fa5, 0(s3)
	.loc	0 861 32 is_stmt 0              # source.c:861:32
	addi	a1, a1, -62
	.loc	0 861 19                        # source.c:861:19
	add	a4, t6, s4
	slli	a1, a1, 8
	add	a4, a4, a1
	.loc	0 861 42                        # source.c:861:42
	fsw	fa5, 0(a4)
	li	a1, 16
	mv	s0, s6
	mv	s1, s7
	mv	a5, a3
.LBB0_87:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_82 Depth=2
                                        #       Parent Loop BB0_85 Depth=3
                                        #         Parent Loop BB0_86 Depth=4
                                        # =>        This Inner Loop Header: Depth=5
	.loc	0 870 29 is_stmt 1              # source.c:870:29
	#APP
	vlse32.v	v1, (a5), s9
	#NO_APP
	.loc	0 871 77                        # source.c:871:77
	flw	fa5, 768(a2)
	.loc	0 871 29 is_stmt 0              # source.c:871:29
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 872 29 is_stmt 1              # source.c:872:29
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 873 77                        # source.c:873:77
	flw	fa5, 0(a4)
	.loc	0 873 29 is_stmt 0              # source.c:873:29
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 874 29 is_stmt 1              # source.c:874:29
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 875 29                        # source.c:875:29
	#APP
	vsse32.v	v2, (s1), s9
	#NO_APP
	.loc	0 876 77                        # source.c:876:77
	flw	fa5, 1536(a2)
	.loc	0 876 29 is_stmt 0              # source.c:876:29
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 877 29 is_stmt 1              # source.c:877:29
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 878 77                        # source.c:878:77
	flw	fa5, 0(a0)
	.loc	0 878 29 is_stmt 0              # source.c:878:29
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 879 29 is_stmt 1              # source.c:879:29
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 880 29                        # source.c:880:29
	#APP
	vsse32.v	v2, (s0), s9
	#NO_APP
	.loc	0 863 38                        # source.c:863:38
	add	a5, a5, s10
	add	s1, s1, s10
	addi	a1, a1, -1
	add	s0, s0, s10
	.loc	0 863 21 is_stmt 0              # source.c:863:21
	bnez	a1, .LBB0_87
# %bb.88:                               #   in Loop: Header=BB0_86 Depth=4
	.loc	0 859 68 is_stmt 1              # source.c:859:68
	addi	a1, s5, 1
	lui	a4, 16
	.loc	0 859 17 is_stmt 0              # source.c:859:17
	add	a3, a3, a4
	add	s7, s7, a4
	add	s6, s6, a4
	bgeu	s2, s5, .LBB0_86
# %bb.89:                               #   in Loop: Header=BB0_85 Depth=3
	.loc	0 856 58 is_stmt 1              # source.c:856:58
	addi	t5, t5, 1
	.loc	0 856 13 is_stmt 0              # source.c:856:13
	addi	t2, t2, 4
	addi	t3, t3, 4
	addi	t4, t4, 4
	ld	a0, 688(sp)                     # 8-byte Folded Reload
	bne	t5, a0, .LBB0_85
# %bb.90:                               #   in Loop: Header=BB0_82 Depth=2
	.loc	0 853 28 is_stmt 1              # source.c:853:28
	addi	a6, a6, 1
	.loc	0 853 9 is_stmt 0               # source.c:853:9
	addi	a7, a7, 2
	li	a0, 47
	bne	a6, a0, .LBB0_82
# %bb.91:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 62 5 is_stmt 1                # source.c:62:5
	addi	s8, s8, 32
	ld	a0, 688(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 688(sp)                     # 8-byte Folded Spill
	ld	s1, 96(sp)                      # 8-byte Folded Reload
	addi	s1, s1, 128
	ld	t2, 88(sp)                      # 8-byte Folded Reload
	addi	t2, t2, 128
	ld	t5, 80(sp)                      # 8-byte Folded Reload
	addi	t5, t5, 128
	ld	a0, 408(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 408(sp)                     # 8-byte Folded Spill
	ld	s5, 512(sp)                     # 8-byte Folded Reload
	addi	s5, s5, 128
	ld	t4, 104(sp)                     # 8-byte Folded Reload
	addi	t4, t4, 128
	ld	a0, 400(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 400(sp)                     # 8-byte Folded Spill
	ld	a4, 72(sp)                      # 8-byte Folded Reload
	addi	a4, a4, 128
	ld	a0, 392(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 392(sp)                     # 8-byte Folded Spill
	ld	a0, 384(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 384(sp)                     # 8-byte Folded Spill
	ld	a0, 376(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 376(sp)                     # 8-byte Folded Spill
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
	ld	a6, 168(sp)                     # 8-byte Folded Reload
	addi	a6, a6, 128
	ld	t0, 160(sp)                     # 8-byte Folded Reload
	addi	t0, t0, 128
	ld	a0, 328(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 328(sp)                     # 8-byte Folded Spill
	ld	s2, 152(sp)                     # 8-byte Folded Reload
	addi	s2, s2, 128
	ld	a0, 320(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 320(sp)                     # 8-byte Folded Spill
	ld	a0, 312(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 312(sp)                     # 8-byte Folded Spill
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
	ld	a0, 272(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 272(sp)                     # 8-byte Folded Spill
	ld	a0, 264(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 264(sp)                     # 8-byte Folded Spill
	ld	a0, 256(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 256(sp)                     # 8-byte Folded Spill
	ld	a0, 248(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 248(sp)                     # 8-byte Folded Spill
	ld	a0, 240(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 240(sp)                     # 8-byte Folded Spill
	ld	a0, 232(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 232(sp)                     # 8-byte Folded Spill
	ld	a0, 224(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 224(sp)                     # 8-byte Folded Spill
	ld	a0, 216(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 216(sp)                     # 8-byte Folded Spill
	ld	a0, 208(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 208(sp)                     # 8-byte Folded Spill
	ld	a0, 200(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 200(sp)                     # 8-byte Folded Spill
	ld	a0, 192(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 192(sp)                     # 8-byte Folded Spill
	ld	a0, 528(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 528(sp)                     # 8-byte Folded Spill
	ld	a0, 488(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 488(sp)                     # 8-byte Folded Spill
	ld	a0, 176(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 176(sp)                     # 8-byte Folded Spill
	ld	a0, 184(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 184(sp)                     # 8-byte Folded Spill
	ld	a2, 112(sp)                     # 8-byte Folded Reload
	addi	a2, a2, 1
	ld	a0, 480(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 480(sp)                     # 8-byte Folded Spill
	ld	a0, 472(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 472(sp)                     # 8-byte Folded Spill
	ld	a0, 464(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 464(sp)                     # 8-byte Folded Spill
	ld	a0, 456(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 456(sp)                     # 8-byte Folded Spill
	ld	a0, 448(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 448(sp)                     # 8-byte Folded Spill
	ld	a0, 128(sp)                     # 8-byte Folded Reload
	andi	a0, a0, 1
	ld	a1, 440(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 128
	sd	a1, 440(sp)                     # 8-byte Folded Spill
	sd	zero, 128(sp)                   # 8-byte Folded Spill
	ld	t6, 416(sp)                     # 8-byte Folded Reload
	ld	t1, 880(sp)                     # 8-byte Folded Reload
	beqz	a0, .LBB0_92
	j	.LBB0_1
.LBB0_92:
	.loc	0 0 5 is_stmt 0                 # source.c:0:5
	lui	a1, 1
	.loc	0 928 9 is_stmt 1               # source.c:928:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
.Lpcrel_hi17:
	auipc	a5, %pcrel_hi(P)
.Lpcrel_hi18:
	auipc	s1, %pcrel_hi(PoolIdx)
	li	t1, 2
	li	a2, 1
	li	a3, 3
	li	a4, 48
	li	s7, 8
	lui	t3, 2
	li	t5, 4
	add	a6, t6, a1
	addi	a7, a5, %pcrel_lo(.Lpcrel_hi17)
	addi	t0, s1, %pcrel_lo(.Lpcrel_hi18)
	li	t4, 0
.LBB0_93:                               # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_94 Depth 2
                                        #       Child Loop BB0_95 Depth 3
                                        #         Child Loop BB0_96 Depth 4
	.loc	0 0 9 is_stmt 0                 # source.c:0:9
	li	s2, 0
	mv	s3, t0
	mv	s4, a7
	sd	a6, 1064(sp)                    # 8-byte Folded Spill
	sd	t6, 416(sp)                     # 8-byte Folded Spill
.LBB0_94:                               #   Parent Loop BB0_93 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_95 Depth 3
                                        #         Child Loop BB0_96 Depth 4
	li	s8, 0
	mv	s9, s3
	mv	s10, s4
	mv	s5, a6
	mv	s6, t6
.LBB0_95:                               #   Parent Loop BB0_93 Depth=1
                                        #     Parent Loop BB0_94 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_96 Depth 4
	li	a5, -16
	mv	s1, s9
	mv	s0, s10
	mv	s11, s5
	mv	ra, s6
.LBB0_96:                               #   Parent Loop BB0_93 Depth=1
                                        #     Parent Loop BB0_94 Depth=2
                                        #       Parent Loop BB0_95 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 948 31 is_stmt 1              # source.c:948:31
	#APP
	vle32.v	v1, (ra)
	#NO_APP
	.loc	0 952 31                        # source.c:952:31
	addi	t2, ra, 256
	.loc	0 949 31                        # source.c:949:31
	#APP
	vle32.v	v2, (s11)
	#NO_APP
	.loc	0 950 31                        # source.c:950:31
	#APP
	vmfle.vv	v31, v2, v1
	#NO_APP
	.loc	0 951 31                        # source.c:951:31
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v2, v1, v0
	#NO_APP
	.loc	0 952 31                        # source.c:952:31
	#APP
	vle32.v	v4, (t2)
	#NO_APP
	.loc	0 953 31                        # source.c:953:31
	addi	a1, s11, 256
	.loc	0 943 36                        # source.c:943:36
	addi	a5, a5, 16
	.loc	0 953 31                        # source.c:953:31
	#APP
	vle32.v	v5, (a1)
	#NO_APP
	.loc	0 954 31                        # source.c:954:31
	#APP
	vmfle.vv	v30, v5, v4
	#NO_APP
	.loc	0 955 31                        # source.c:955:31
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v6, v5, v4, v0
	#NO_APP
	.loc	0 956 31                        # source.c:956:31
	#APP
	vmfle.vv	v29, v6, v3
	#NO_APP
	.loc	0 957 31                        # source.c:957:31
	#APP
	vmmv.m	v0, v29
	vmerge.vvm	v7, v6, v3, v0
	#NO_APP
	.loc	0 958 31                        # source.c:958:31
	#APP
	vse32.v	v7, (s0)
	#NO_APP
	.loc	0 959 31                        # source.c:959:31
	#APP
	vmfle.vv	v29, v4, v1
	#NO_APP
	.loc	0 960 31                        # source.c:960:31
	#APP
	vmand.mm	v28, v31, v29
	#NO_APP
	.loc	0 961 31                        # source.c:961:31
	#APP
	vmfle.vv	v31, v5, v1
	#NO_APP
	.loc	0 962 31                        # source.c:962:31
	#APP
	vmand.mm	v29, v28, v31
	#NO_APP
	.loc	0 963 31                        # source.c:963:31
	#APP
	vmv.v.x	v1, a0
	#NO_APP
	.loc	0 964 31                        # source.c:964:31
	#APP
	vmfle.vv	v31, v4, v2
	#NO_APP
	.loc	0 965 31                        # source.c:965:31
	#APP
	vmfle.vv	v28, v5, v2
	#NO_APP
	.loc	0 966 31                        # source.c:966:31
	#APP
	vmand.mm	v27, v31, v28
	#NO_APP
	.loc	0 967 31                        # source.c:967:31
	#APP
	vmv.v.x	v2, t1
	#NO_APP
	.loc	0 968 31                        # source.c:968:31
	#APP
	vmv.v.x	v3, a2
	#NO_APP
	.loc	0 969 31                        # source.c:969:31
	#APP
	vmv.v.x	v4, a3
	#NO_APP
	.loc	0 970 31                        # source.c:970:31
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v5, v4, v3, v0
	#NO_APP
	.loc	0 971 31                        # source.c:971:31
	#APP
	vmmv.m	v0, v27
	vmerge.vvm	v3, v5, v2, v0
	#NO_APP
	.loc	0 972 31                        # source.c:972:31
	#APP
	vmmv.m	v0, v29
	vmerge.vvm	v2, v3, v1, v0
	#NO_APP
	.loc	0 973 31                        # source.c:973:31
	#APP
	vse32.v	v2, (s1)
	#NO_APP
	.loc	0 943 36                        # source.c:943:36
	addi	ra, ra, 64
	addi	s11, s11, 64
	addi	s0, s0, 64
	addi	s1, s1, 64
	.loc	0 943 25 is_stmt 0              # source.c:943:25
	bltu	a5, a4, .LBB0_96
# %bb.97:                               #   in Loop: Header=BB0_95 Depth=3
	.loc	0 938 46 is_stmt 1              # source.c:938:46
	addi	s8, s8, 1
	.loc	0 938 19 is_stmt 0              # source.c:938:19
	addi	s6, s6, 512
	addi	s5, s5, 512
	addi	s10, s10, 256
	addi	s9, s9, 256
	bne	s8, s7, .LBB0_95
# %bb.98:                               #   in Loop: Header=BB0_94 Depth=2
	.loc	0 935 60 is_stmt 1              # source.c:935:60
	addi	s2, s2, 1
	.loc	0 935 15 is_stmt 0              # source.c:935:15
	add	t6, t6, t3
	add	a6, a6, t3
	slli	a1, a2, 11
	add	s4, s4, a1
	add	s3, s3, a1
	bne	s2, t5, .LBB0_94
# %bb.99:                               #   in Loop: Header=BB0_93 Depth=1
	.loc	0 932 36 is_stmt 1              # source.c:932:36
	addi	t4, t4, 1
	ld	t6, 416(sp)                     # 8-byte Folded Reload
	lui	a1, 16
	.loc	0 932 11 is_stmt 0              # source.c:932:11
	add	t6, t6, a1
	ld	a6, 1064(sp)                    # 8-byte Folded Reload
	add	a6, a6, a1
	lui	a1, 4
	add	a7, a7, a1
	add	t0, t0, a1
	li	a1, 32
	bne	t4, a1, .LBB0_93
# %bb.100:
	.loc	0 0 11                          # source.c:0:11
	li	a0, 0
.Lpcrel_hi19:
	auipc	a1, %pcrel_hi(PoolIdx)
	lui	t6, 2
.Lpcrel_hi20:
	auipc	s1, %pcrel_hi(P)
.Lpcrel_hi21:
	auipc	s0, %pcrel_hi(Y)
	lui	t2, 8
	lui	a6, 9
	li	t3, 2
	li	a3, 1
	li	a4, 3
	li	a5, 48
	li	s7, 8
	addi	a2, a1, %pcrel_lo(.Lpcrel_hi19)
	addi	a1, s1, %pcrel_lo(.Lpcrel_hi20)
	addi	t4, s0, %pcrel_lo(.Lpcrel_hi21)
	addiw	s1, a6, 256
	add	t0, a2, t6
	add	a6, a1, t6
	add	t2, t2, t4
	add	t4, t4, s1
	li	t5, 0
.LBB0_101:                              # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_102 Depth 2
                                        #       Child Loop BB0_103 Depth 3
                                        #         Child Loop BB0_104 Depth 4
	li	s2, 4
	mv	s3, t2
	mv	s4, t4
	mv	t1, a6
	sd	t0, 1064(sp)                    # 8-byte Folded Spill
.LBB0_102:                              #   Parent Loop BB0_101 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_103 Depth 3
                                        #         Child Loop BB0_104 Depth 4
	li	s8, 0
	mv	s9, s3
	mv	s10, s4
	mv	s5, t1
	mv	s6, t0
.LBB0_103:                              #   Parent Loop BB0_101 Depth=1
                                        #     Parent Loop BB0_102 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_104 Depth 4
	li	s1, -16
	mv	a1, s9
	mv	s0, s10
	mv	s11, s5
	mv	ra, s6
.LBB0_104:                              #   Parent Loop BB0_101 Depth=1
                                        #     Parent Loop BB0_102 Depth=2
                                        #       Parent Loop BB0_103 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 948 31 is_stmt 1              # source.c:948:31
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 949 31                        # source.c:949:31
	addi	a7, s0, -256
	#APP
	vle32.v	v2, (a7)
	#NO_APP
	.loc	0 952 31                        # source.c:952:31
	addi	a2, a1, 256
	.loc	0 943 36                        # source.c:943:36
	addi	s1, s1, 16
	.loc	0 950 31                        # source.c:950:31
	#APP
	vmfle.vv	v31, v2, v1
	#NO_APP
	.loc	0 951 31                        # source.c:951:31
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v2, v1, v0
	#NO_APP
	.loc	0 952 31                        # source.c:952:31
	#APP
	vle32.v	v4, (a2)
	#NO_APP
	.loc	0 953 31                        # source.c:953:31
	#APP
	vle32.v	v5, (s0)
	#NO_APP
	.loc	0 954 31                        # source.c:954:31
	#APP
	vmfle.vv	v30, v5, v4
	#NO_APP
	.loc	0 955 31                        # source.c:955:31
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v6, v5, v4, v0
	#NO_APP
	.loc	0 956 31                        # source.c:956:31
	#APP
	vmfle.vv	v29, v6, v3
	#NO_APP
	.loc	0 957 31                        # source.c:957:31
	#APP
	vmmv.m	v0, v29
	vmerge.vvm	v7, v6, v3, v0
	#NO_APP
	.loc	0 958 31                        # source.c:958:31
	#APP
	vse32.v	v7, (s11)
	#NO_APP
	.loc	0 959 31                        # source.c:959:31
	#APP
	vmfle.vv	v29, v4, v1
	#NO_APP
	.loc	0 960 31                        # source.c:960:31
	#APP
	vmand.mm	v28, v31, v29
	#NO_APP
	.loc	0 961 31                        # source.c:961:31
	#APP
	vmfle.vv	v31, v5, v1
	#NO_APP
	.loc	0 962 31                        # source.c:962:31
	#APP
	vmand.mm	v29, v28, v31
	#NO_APP
	.loc	0 963 31                        # source.c:963:31
	#APP
	vmv.v.x	v1, a0
	#NO_APP
	.loc	0 964 31                        # source.c:964:31
	#APP
	vmfle.vv	v31, v4, v2
	#NO_APP
	.loc	0 965 31                        # source.c:965:31
	#APP
	vmfle.vv	v28, v5, v2
	#NO_APP
	.loc	0 966 31                        # source.c:966:31
	#APP
	vmand.mm	v27, v31, v28
	#NO_APP
	.loc	0 967 31                        # source.c:967:31
	#APP
	vmv.v.x	v2, t3
	#NO_APP
	.loc	0 968 31                        # source.c:968:31
	#APP
	vmv.v.x	v3, a3
	#NO_APP
	.loc	0 969 31                        # source.c:969:31
	#APP
	vmv.v.x	v4, a4
	#NO_APP
	.loc	0 970 31                        # source.c:970:31
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v5, v4, v3, v0
	#NO_APP
	.loc	0 971 31                        # source.c:971:31
	#APP
	vmmv.m	v0, v27
	vmerge.vvm	v3, v5, v2, v0
	#NO_APP
	.loc	0 972 31                        # source.c:972:31
	#APP
	vmmv.m	v0, v29
	vmerge.vvm	v2, v3, v1, v0
	#NO_APP
	.loc	0 973 31                        # source.c:973:31
	#APP
	vse32.v	v2, (ra)
	#NO_APP
	.loc	0 943 36                        # source.c:943:36
	addi	ra, ra, 64
	addi	s11, s11, 64
	addi	s0, s0, 64
	addi	a1, a1, 64
	.loc	0 943 25 is_stmt 0              # source.c:943:25
	bltu	s1, a5, .LBB0_104
# %bb.105:                              #   in Loop: Header=BB0_103 Depth=3
	.loc	0 938 46 is_stmt 1              # source.c:938:46
	addi	s8, s8, 1
	.loc	0 938 19 is_stmt 0              # source.c:938:19
	addi	s6, s6, 256
	addi	s5, s5, 256
	addi	s10, s10, 512
	addi	s9, s9, 512
	bne	s8, s7, .LBB0_103
# %bb.106:                              #   in Loop: Header=BB0_102 Depth=2
	.loc	0 935 60 is_stmt 1              # source.c:935:60
	addi	s2, s2, 1
	slli	a1, a3, 11
	.loc	0 935 15 is_stmt 0              # source.c:935:15
	add	s4, s4, t6
	add	t0, t0, a1
	add	t1, t1, a1
	add	s3, s3, t6
	bne	s2, s7, .LBB0_102
# %bb.107:                              #   in Loop: Header=BB0_101 Depth=1
	.loc	0 932 36 is_stmt 1              # source.c:932:36
	addi	t5, t5, 1
	lui	a1, 4
	ld	t0, 1064(sp)                    # 8-byte Folded Reload
	.loc	0 932 11 is_stmt 0              # source.c:932:11
	add	t0, t0, a1
	add	a6, a6, a1
	lui	a1, 16
	add	t4, t4, a1
	add	t2, t2, a1
	li	a1, 32
	bne	t5, a1, .LBB0_101
# %bb.108:
	.loc	0 993 1 epilogue_begin is_stmt 1 # source.c:993:1
	ld	ra, 1208(sp)                    # 8-byte Folded Reload
	ld	s0, 1200(sp)                    # 8-byte Folded Reload
	ld	s1, 1192(sp)                    # 8-byte Folded Reload
	ld	s2, 1184(sp)                    # 8-byte Folded Reload
	ld	s3, 1176(sp)                    # 8-byte Folded Reload
	ld	s4, 1168(sp)                    # 8-byte Folded Reload
	ld	s5, 1160(sp)                    # 8-byte Folded Reload
	ld	s6, 1152(sp)                    # 8-byte Folded Reload
	ld	s7, 1144(sp)                    # 8-byte Folded Reload
	ld	s8, 1136(sp)                    # 8-byte Folded Reload
	ld	s9, 1128(sp)                    # 8-byte Folded Reload
	ld	s10, 1120(sp)                   # 8-byte Folded Reload
	ld	s11, 1112(sp)                   # 8-byte Folded Reload
	fld	fs0, 1104(sp)                   # 8-byte Folded Reload
	fld	fs1, 1096(sp)                   # 8-byte Folded Reload
	fld	fs2, 1088(sp)                   # 8-byte Folded Reload
	fld	fs3, 1080(sp)                   # 8-byte Folded Reload
	fld	fs4, 1072(sp)                   # 8-byte Folded Reload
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
	addi	sp, sp, 1216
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

	.type	P,@object                       # @P
	.section	.bss.P,"aw",@nobits
	.globl	P
	.p2align	2, 0x0
P:
	.zero	524288
	.size	P, 524288

	.type	PoolIdx,@object                 # @PoolIdx
	.section	.bss.PoolIdx,"aw",@nobits
	.globl	PoolIdx
	.p2align	2, 0x0
PoolIdx:
	.zero	524288
	.size	PoolIdx, 524288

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
	.asciz	"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/fusion/four_variants_20261116/validation_simple_placement/NHWC_H4_simple" # string offset=114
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
	.addrsig_sym P
	.addrsig_sym PoolIdx
	.addrsig_sym .L_MergedGlobals
	.addrsig_sym .L_MergedGlobals.1
	.section	.debug_line,"",@progbits
.Lline_table_start0:
