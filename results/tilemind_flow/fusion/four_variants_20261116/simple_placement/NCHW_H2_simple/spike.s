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
	.file	0 "/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/fusion/four_variants_20261116/validation_simple_placement/NCHW_H2_simple" "source.c" md5 0x86c6aded5f7074159d5746366667e209
	.loc	0 27 0                          # source.c:27:0
	.cfi_sections .debug_frame
	.cfi_startproc
# %bb.0:
	addi	sp, sp, -560
	.cfi_def_cfa_offset 560
	sd	ra, 552(sp)                     # 8-byte Folded Spill
	sd	s0, 544(sp)                     # 8-byte Folded Spill
	sd	s1, 536(sp)                     # 8-byte Folded Spill
	sd	s2, 528(sp)                     # 8-byte Folded Spill
	sd	s3, 520(sp)                     # 8-byte Folded Spill
	sd	s4, 512(sp)                     # 8-byte Folded Spill
	sd	s5, 504(sp)                     # 8-byte Folded Spill
	sd	s6, 496(sp)                     # 8-byte Folded Spill
	sd	s7, 488(sp)                     # 8-byte Folded Spill
	sd	s8, 480(sp)                     # 8-byte Folded Spill
	sd	s9, 472(sp)                     # 8-byte Folded Spill
	sd	s10, 464(sp)                    # 8-byte Folded Spill
	sd	s11, 456(sp)                    # 8-byte Folded Spill
	fsd	fs0, 448(sp)                    # 8-byte Folded Spill
	fsd	fs1, 440(sp)                    # 8-byte Folded Spill
	fsd	fs2, 432(sp)                    # 8-byte Folded Spill
	fsd	fs3, 424(sp)                    # 8-byte Folded Spill
	fsd	fs4, 416(sp)                    # 8-byte Folded Spill
	fsd	fs5, 408(sp)                    # 8-byte Folded Spill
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
	.cfi_offset fs5, -152
	li	a5, 0
	li	t1, 0
	li	s1, 0
	lui	a0, 20
.Ltmp0:
	.loc	0 72 9 prologue_end             # source.c:72:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	t6, 8
.Lpcrel_hi0:
	auipc	a1, %pcrel_hi(I)
	lui	s0, 162
.Lpcrel_hi1:
	auipc	a2, %pcrel_hi(W+16)
.Lpcrel_hi2:
	auipc	a3, %pcrel_hi(.L_MergedGlobals)
	li	s8, 72
.Lpcrel_hi3:
	auipc	a4, %pcrel_hi(O)
	fmv.w.x	fs0, zero
	addiw	s3, a0, 1024
	addi	s10, a1, %pcrel_lo(.Lpcrel_hi0)
	addi	a6, a2, %pcrel_lo(.Lpcrel_hi1)
	addi	a0, a3, %pcrel_lo(.Lpcrel_hi2)
	sd	a0, 392(sp)                     # 8-byte Folded Spill
	addi	t0, a4, %pcrel_lo(.Lpcrel_hi3)
	li	s9, 16
	li	s6, 64
	mv	a7, s10
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	.loc	0 0 9 is_stmt 0                 # source.c:0:9
	sd	s1, 384(sp)                     # 8-byte Folded Spill
	li	s4, 0
	sd	a5, 400(sp)                     # 8-byte Folded Spill
	.loc	0 76 11 is_stmt 1               # source.c:76:11
	mul	t3, a5, s0
	add	t3, t3, s3
	mv	t4, a7
	mv	s5, t1
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	.loc	0 0 11 is_stmt 0                # source.c:0:11
	li	a2, 0
	.loc	0 79 15 is_stmt 1               # source.c:79:15
	mul	s2, s4, s3
	slli	ra, s5, 16
	add	s2, s2, t3
	add	t5, t0, ra
	mv	t2, a6
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	.loc	0 0 15 is_stmt 0                # source.c:0:15
	li	a4, 0
	slli	a5, a2, 2
	ld	a0, 392(sp)                     # 8-byte Folded Reload
	add	a5, a5, a0
	mv	s7, t4
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_5 Depth 5
	.loc	0 90 61 is_stmt 1               # source.c:90:61
	flw	fa5, 0(a5)
	mul	a0, a4, s8
	.loc	0 90 21 is_stmt 0               # source.c:90:21
	#APP
	vfmv.v.f	v0, fa5
	#NO_APP
	.loc	0 90 61                         # source.c:90:61
	add	a0, a0, s2
	add	a0, a0, s10
	.loc	0 82 47 is_stmt 1               # source.c:82:47
	addi	s0, a4, 1
	mv	s1, t2
	mv	a1, s7
.LBB0_5:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        #         Parent Loop BB0_4 Depth=4
                                        # =>        This Inner Loop Header: Depth=5
	.loc	0 93 23                         # source.c:93:23
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 94 68                         # source.c:94:68
	flw	fa5, -16(s1)
	.loc	0 95 23                         # source.c:95:23
	addi	a3, a1, 72
	.loc	0 94 23                         # source.c:94:23
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	.loc	0 95 23                         # source.c:95:23
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	.loc	0 96 74                         # source.c:96:74
	flw	fa5, 64(a1)
	.loc	0 96 23 is_stmt 0               # source.c:96:23
	#APP
	vfslide1down.vf	v1, v1, fa5
	#NO_APP
	.loc	0 97 68 is_stmt 1               # source.c:97:68
	flw	fa5, -12(s1)
	.loc	0 97 23 is_stmt 0               # source.c:97:23
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	.loc	0 98 74 is_stmt 1               # source.c:98:74
	flw	fa5, 68(a1)
	.loc	0 98 23 is_stmt 0               # source.c:98:23
	#APP
	vfslide1down.vf	v1, v1, fa5
	#NO_APP
	.loc	0 99 68 is_stmt 1               # source.c:99:68
	flw	fa5, -8(s1)
	.loc	0 99 23 is_stmt 0               # source.c:99:23
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	.loc	0 100 68 is_stmt 1              # source.c:100:68
	flw	fa5, -4(s1)
	.loc	0 100 23 is_stmt 0              # source.c:100:23
	#APP
	vfmacc.vf	v0, fa5, v2
	#NO_APP
	.loc	0 101 23 is_stmt 1              # source.c:101:23
	addi	a3, a1, 144
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 102 74                        # source.c:102:74
	flw	fa5, 136(a1)
	.loc	0 102 23 is_stmt 0              # source.c:102:23
	#APP
	vfslide1down.vf	v2, v2, fa5
	#NO_APP
	.loc	0 103 68 is_stmt 1              # source.c:103:68
	flw	fa5, 0(s1)
	.loc	0 103 23 is_stmt 0              # source.c:103:23
	#APP
	vfmacc.vf	v0, fa5, v2
	#NO_APP
	.loc	0 104 74 is_stmt 1              # source.c:104:74
	flw	fa5, 140(a1)
	.loc	0 104 23 is_stmt 0              # source.c:104:23
	#APP
	vfslide1down.vf	v2, v2, fa5
	#NO_APP
	.loc	0 105 68 is_stmt 1              # source.c:105:68
	flw	fa5, 4(s1)
	.loc	0 105 23 is_stmt 0              # source.c:105:23
	#APP
	vfmacc.vf	v0, fa5, v2
	#NO_APP
	.loc	0 106 68 is_stmt 1              # source.c:106:68
	flw	fa5, 8(s1)
	.loc	0 106 23 is_stmt 0              # source.c:106:23
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	.loc	0 107 74 is_stmt 1              # source.c:107:74
	flw	fa5, 208(a1)
	.loc	0 107 23 is_stmt 0              # source.c:107:23
	#APP
	vfslide1down.vf	v1, v1, fa5
	#NO_APP
	.loc	0 108 68 is_stmt 1              # source.c:108:68
	flw	fa5, 12(s1)
	.loc	0 108 23 is_stmt 0              # source.c:108:23
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	.loc	0 109 74 is_stmt 1              # source.c:109:74
	flw	fa5, 212(a1)
	.loc	0 109 23 is_stmt 0              # source.c:109:23
	#APP
	vfslide1down.vf	v1, v1, fa5
	#NO_APP
	.loc	0 110 68 is_stmt 1              # source.c:110:68
	flw	fa5, 16(s1)
	.loc	0 110 23 is_stmt 0              # source.c:110:23
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	.loc	0 91 39 is_stmt 1               # source.c:91:39
	addi	a1, a1, 1296
	addi	s1, s1, 36
	.loc	0 91 21 is_stmt 0               # source.c:91:21
	bne	a1, a0, .LBB0_5
# %bb.6:                                #   in Loop: Header=BB0_4 Depth=4
	.loc	0 113 63 is_stmt 1              # source.c:113:63
	slli	a0, a2, 10
	slli	a4, a4, 6
.Lpcrel_hi4:
	.loc	0 115 63                        # source.c:115:63
	auipc	a1, %pcrel_hi(R)
	.loc	0 113 63                        # source.c:113:63
	add	a3, t5, a0
	.loc	0 115 63                        # source.c:115:63
	addi	s11, a1, %pcrel_lo(.Lpcrel_hi4)
	add	a0, a0, a4
	.loc	0 113 63                        # source.c:113:63
	add	a3, a3, a4
	.loc	0 115 63                        # source.c:115:63
	add	a1, s11, ra
	.loc	0 113 21                        # source.c:113:21
	#APP
	vse32.v	v0, (a3)
	#NO_APP
	.loc	0 114 21                        # source.c:114:21
	#APP
	vfmax.vf	v0, v0, fs0
	#NO_APP
	.loc	0 115 63                        # source.c:115:63
	add	a0, a0, a1
	.loc	0 115 21 is_stmt 0              # source.c:115:21
	#APP
	vse32.v	v0, (a0)
	#NO_APP
	.loc	0 82 19 is_stmt 1               # source.c:82:19
	addi	s7, s7, 72
	mv	a4, s0
	bne	s0, s9, .LBB0_4
# %bb.7:                                #   in Loop: Header=BB0_3 Depth=3
	.loc	0 79 43                         # source.c:79:43
	addi	a2, a2, 1
	.loc	0 79 15 is_stmt 0               # source.c:79:15
	addi	a0, t2, 2047
	addi	t2, a0, 257
	bne	a2, s6, .LBB0_3
# %bb.8:                                #   in Loop: Header=BB0_2 Depth=2
	.loc	0 76 56 is_stmt 1               # source.c:76:56
	addi	s5, s5, 1
	.loc	0 76 11 is_stmt 0               # source.c:76:11
	add	t4, t4, s3
	addi	s4, s4, 1
	bne	s5, t6, .LBB0_2
# %bb.9:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 11                          # source.c:0:11
	ld	s1, 384(sp)                     # 8-byte Folded Reload
	.loc	0 73 25 is_stmt 1               # source.c:73:25
	addiw	s1, s1, 1
	.loc	0 73 7 is_stmt 0                # source.c:73:7
	addi	t1, t1, 8
	addi	t6, t6, 8
	lui	s0, 162
	add	a7, a7, s0
	ld	a5, 400(sp)                     # 8-byte Folded Reload
	addi	a5, a5, 1
	li	a0, 4
	bne	s1, a0, .LBB0_1
# %bb.10:
	.loc	0 0 7                           # source.c:0:7
	li	s4, 0
	lui	a0, 16
.Lpcrel_hi5:
	auipc	s0, %pcrel_hi(Xnorm)
.Lpcrel_hi6:
	auipc	a1, %pcrel_hi(Y)
.Lpcrel_hi7:
	auipc	a2, %pcrel_hi(PoolIdx)
	lui	a6, 4
.Lpcrel_hi8:
	auipc	a3, %pcrel_hi(P)
	lui	a7, 1
	addi	s2, s11, 1024
	addi	t5, s11, 64
	addi	t6, s11, 1088
	addi	a4, s11, 2047
	li	ra, 4
	lui	t1, 233472
	li	t0, 63
	lui	t2, 260096
	addi	a5, s0, %pcrel_lo(.Lpcrel_hi5)
	addi	s1, a1, %pcrel_lo(.Lpcrel_hi6)
	addi	t3, a2, %pcrel_lo(.Lpcrel_hi7)
	addi	t4, a3, %pcrel_lo(.Lpcrel_hi8)
	addiw	s0, a7, -1984
	addiw	a1, a7, -960
	addiw	a2, a0, 544
	addiw	a3, a0, 512
	addi	s3, a4, 1
	addi	a7, a4, 1025
	fmv.w.x	fs1, t1
	fmv.w.x	fs2, t2
	mv	t2, s2
	add	a4, s1, s0
	sd	a4, 216(sp)                     # 8-byte Folded Spill
	add	a4, a5, s0
	sd	a4, 208(sp)                     # 8-byte Folded Spill
	add	s0, s0, s11
	sd	s0, 200(sp)                     # 8-byte Folded Spill
	add	a4, s1, a1
	sd	a4, 192(sp)                     # 8-byte Folded Spill
	add	a4, a5, a1
	sd	a4, 184(sp)                     # 8-byte Folded Spill
	add	a1, a1, s11
	sd	a1, 176(sp)                     # 8-byte Folded Spill
	add	a1, s11, a2
	sd	a1, 168(sp)                     # 8-byte Folded Spill
	add	a1, s11, a3
	sd	a1, 160(sp)                     # 8-byte Folded Spill
	add	a1, a5, a2
	sd	a1, 152(sp)                     # 8-byte Folded Spill
	add	a1, a5, a3
	sd	a1, 144(sp)                     # 8-byte Folded Spill
	add	a2, a2, s1
	sd	a2, 136(sp)                     # 8-byte Folded Spill
	add	a3, a3, s1
	sd	a3, 128(sp)                     # 8-byte Folded Spill
	li	s7, 8
	li	s8, 2
	li	s5, 1
	li	s10, 3
	add	a1, s11, a0
	sd	a1, 120(sp)                     # 8-byte Folded Spill
	add	a1, a5, a0
	sd	a1, 112(sp)                     # 8-byte Folded Spill
	add	a1, s1, a0
	sd	a1, 104(sp)                     # 8-byte Folded Spill
	sd	t3, 232(sp)                     # 8-byte Folded Spill
	add	t3, t3, a6
	sd	t3, 96(sp)                      # 8-byte Folded Spill
	sd	t4, 224(sp)                     # 8-byte Folded Spill
	add	a6, a6, t4
	sd	a6, 88(sp)                      # 8-byte Folded Spill
	addi	a1, a5, 64
	sd	a1, 80(sp)                      # 8-byte Folded Spill
	addi	a1, s1, 64
	sd	a1, 72(sp)                      # 8-byte Folded Spill
	sd	s1, 256(sp)                     # 8-byte Folded Spill
	addi	a1, s1, 1088
	sd	a1, 64(sp)                      # 8-byte Folded Spill
	sd	a5, 264(sp)                     # 8-byte Folded Spill
	addi	a1, a5, 1088
	sd	a1, 56(sp)                      # 8-byte Folded Spill
	sd	zero, 48(sp)                    # 8-byte Folded Spill
	li	a2, 0
	li	t1, 0
	ld	s6, 392(sp)                     # 8-byte Folded Reload
.LBB0_11:                               # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_12 Depth 2
                                        #       Child Loop BB0_13 Depth 3
                                        #     Child Loop BB0_16 Depth 2
                                        #       Child Loop BB0_17 Depth 3
                                        #     Child Loop BB0_20 Depth 2
                                        #       Child Loop BB0_21 Depth 3
                                        #     Child Loop BB0_24 Depth 2
                                        #       Child Loop BB0_25 Depth 3
                                        #     Child Loop BB0_28 Depth 2
                                        #       Child Loop BB0_29 Depth 3
                                        #     Child Loop BB0_36 Depth 2
                                        #     Child Loop BB0_38 Depth 2
                                        #     Child Loop BB0_40 Depth 2
                                        #     Child Loop BB0_42 Depth 2
                                        #     Child Loop BB0_44 Depth 2
                                        #       Child Loop BB0_45 Depth 3
                                        #     Child Loop BB0_48 Depth 2
                                        #       Child Loop BB0_49 Depth 3
                                        #         Child Loop BB0_50 Depth 4
                                        #         Child Loop BB0_52 Depth 4
	.loc	0 161 11 is_stmt 1              # source.c:161:11
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	.loc	0 164 55                        # source.c:164:55
	slli	a1, a2, 4
	.loc	0 163 13                        # source.c:163:13
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	.loc	0 164 55                        # source.c:164:55
	add	a1, a1, s6
	addi	a6, a1, 256
	.loc	0 164 13 is_stmt 0              # source.c:164:13
	#APP
	vse32.v	v1, (a6)
	#NO_APP
	.loc	0 174 13 is_stmt 1              # source.c:174:13
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	.loc	0 175 55                        # source.c:175:55
	addi	a1, a1, 512
	.loc	0 175 13 is_stmt 0              # source.c:175:13
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	.loc	0 183 11 is_stmt 1              # source.c:183:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	sd	a2, 0(sp)                       # 8-byte Folded Spill
	.loc	0 158 16                        # source.c:158:16
	slli	a2, a2, 2
	sd	a2, 384(sp)                     # 8-byte Folded Spill
	mv	s0, s11
	mv	a3, t1
.LBB0_12:                               #   Parent Loop BB0_11 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_13 Depth 3
	.loc	0 191 51                        # source.c:191:51
	slli	a4, a3, 2
	add	a4, a4, s6
	flw	fa5, 512(a4)
	.loc	0 191 11 is_stmt 0              # source.c:191:11
	#APP
	vfmv.s.f	v0, fa5
	#NO_APP
	li	a5, 32
	mv	a2, s0
.LBB0_13:                               #   Parent Loop BB0_11 Depth=1
                                        #     Parent Loop BB0_12 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 198 17 is_stmt 1              # source.c:198:17
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	s1, a2, 64
	.loc	0 199 17                        # source.c:199:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 198 17                        # source.c:198:17
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a2, 128
	.loc	0 199 17                        # source.c:199:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 198 17                        # source.c:198:17
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a2, 192
	.loc	0 199 17                        # source.c:199:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 198 17                        # source.c:198:17
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a2, 256
	.loc	0 199 17                        # source.c:199:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 198 17                        # source.c:198:17
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a2, 320
	.loc	0 199 17                        # source.c:199:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 198 17                        # source.c:198:17
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a2, 384
	.loc	0 199 17                        # source.c:199:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 198 17                        # source.c:198:17
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a2, 448
	.loc	0 199 17                        # source.c:199:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 198 17                        # source.c:198:17
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a2, 512
	.loc	0 199 17                        # source.c:199:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 198 17                        # source.c:198:17
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a2, 576
	.loc	0 199 17                        # source.c:199:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 198 17                        # source.c:198:17
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a2, 640
	.loc	0 199 17                        # source.c:199:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 198 17                        # source.c:198:17
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a2, 704
	.loc	0 199 17                        # source.c:199:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 198 17                        # source.c:198:17
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a2, 768
	.loc	0 199 17                        # source.c:199:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 198 17                        # source.c:198:17
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a2, 832
	.loc	0 199 17                        # source.c:199:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 198 17                        # source.c:198:17
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a2, 896
	.loc	0 199 17                        # source.c:199:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 198 17                        # source.c:198:17
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	.loc	0 199 17                        # source.c:199:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 198 17                        # source.c:198:17
	addi	s1, a2, 960
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	.loc	0 199 17                        # source.c:199:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 192 27                        # source.c:192:27
	addi	a5, a5, -1
	add	a2, a2, a0
	.loc	0 192 11 is_stmt 0              # source.c:192:11
	bnez	a5, .LBB0_13
# %bb.14:                               #   in Loop: Header=BB0_12 Depth=2
	.loc	0 206 11 is_stmt 1              # source.c:206:11
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	.loc	0 184 40                        # source.c:184:40
	addi	a3, a3, 1
	.loc	0 206 11                        # source.c:206:11
	fsw	fa5, 512(a4)
	.loc	0 184 9                         # source.c:184:9
	addi	s0, s0, 1024
	bne	a3, ra, .LBB0_12
# %bb.15:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 0 9 is_stmt 0                 # source.c:0:9
	sd	t6, 32(sp)                      # 8-byte Folded Spill
	.loc	0 214 11 is_stmt 1              # source.c:214:11
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	ld	s0, 384(sp)                     # 8-byte Folded Reload
	.loc	0 219 55                        # source.c:219:55
	slli	s0, s0, 2
	addi	s9, s6, 768
.Lpcrel_hi9:
	auipc	a2, %pcrel_hi(.LCPI0_0)
.Lpcrel_hi10:
	auipc	a3, %pcrel_hi(.LCPI0_1)
	.loc	0 252 51                        # source.c:252:51
	slli	a5, t1, 2
	.loc	0 216 13                        # source.c:216:13
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 219 55                        # source.c:219:55
	add	t4, s9, s0
	flw	fs4, %pcrel_lo(.Lpcrel_hi9)(a2)
	.loc	0 230 55                        # source.c:230:55
	add	a1, s6, s0
	flw	fs3, %pcrel_lo(.Lpcrel_hi10)(a3)
	.loc	0 217 13                        # source.c:217:13
	#APP
	vfmv.v.f	v2, fs1
	#NO_APP
	.loc	0 230 55                        # source.c:230:55
	addi	a1, a1, 1024
	.loc	0 218 13                        # source.c:218:13
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 219 13                        # source.c:219:13
	#APP
	vse32.v	v3, (t4)
	#NO_APP
	.loc	0 229 13                        # source.c:229:13
	#APP
	vfmv.v.f	v1, fs4
	#NO_APP
	.loc	0 230 13                        # source.c:230:13
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	.loc	0 231 13                        # source.c:231:13
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 232 13                        # source.c:232:13
	#APP
	vfmv.v.f	v1, fs3
	#NO_APP
	.loc	0 233 13                        # source.c:233:13
	#APP
	vle32.v	v2, (t4)
	#NO_APP
	.loc	0 234 13                        # source.c:234:13
	#APP
	vfmul.vv	v4, v1, v2
	#NO_APP
	.loc	0 235 13                        # source.c:235:13
	#APP
	vfadd.vv	v1, v3, v4
	#NO_APP
	.loc	0 236 13                        # source.c:236:13
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	.loc	0 244 11                        # source.c:244:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 252 51                        # source.c:252:51
	add	s2, s6, a5
	flw	fa5, 256(s2)
	.loc	0 252 11 is_stmt 0              # source.c:252:11
	#APP
	vfmv.s.f	v0, fa5
	#NO_APP
	add	s9, s9, a5
	li	a1, 31
	mv	a2, s11
.LBB0_16:                               #   Parent Loop BB0_11 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_17 Depth 3
	.loc	0 0 11                          # source.c:0:11
	li	a3, 16
	mv	a4, a2
.LBB0_17:                               #   Parent Loop BB0_11 Depth=1
                                        #     Parent Loop BB0_16 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 259 17 is_stmt 1              # source.c:259:17
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 260 61                        # source.c:260:61
	flw	fa5, 0(s9)
	.loc	0 260 17 is_stmt 0              # source.c:260:17
	#APP
	vfsub.vf	v3, v1, fa5
	#NO_APP
	.loc	0 261 17 is_stmt 1              # source.c:261:17
	#APP
	vfmul.vv	v3, v3, v3
	#NO_APP
	.loc	0 262 17                        # source.c:262:17
	#APP
	vfredosum.vs	v0, v3, v0
	#NO_APP
	.loc	0 255 30                        # source.c:255:30
	addi	a3, a3, -1
	addi	a4, a4, 64
	.loc	0 255 13 is_stmt 0              # source.c:255:13
	bnez	a3, .LBB0_17
# %bb.18:                               #   in Loop: Header=BB0_16 Depth=2
	.loc	0 253 37 is_stmt 1              # source.c:253:37
	addi	a1, a1, 1
	.loc	0 253 11 is_stmt 0              # source.c:253:11
	add	a2, a2, a0
	bne	a1, t0, .LBB0_16
# %bb.19:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 269 11 is_stmt 1              # source.c:269:11
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	.loc	0 252 51                        # source.c:252:51
	flw	fa4, 260(s2)
	.loc	0 269 11                        # source.c:269:11
	fsw	fa5, 256(s2)
	.loc	0 252 11                        # source.c:252:11
	#APP
	vfmv.s.f	v0, fa4
	#NO_APP
	.loc	0 245 40                        # source.c:245:40
	addi	a1, t1, 1
	sd	a1, 368(sp)                     # 8-byte Folded Spill
	li	a1, 31
	mv	a2, t2
.LBB0_20:                               #   Parent Loop BB0_11 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_21 Depth 3
	.loc	0 0 40 is_stmt 0                # source.c:0:40
	li	a3, 16
	mv	a4, a2
.LBB0_21:                               #   Parent Loop BB0_11 Depth=1
                                        #     Parent Loop BB0_20 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 259 17 is_stmt 1              # source.c:259:17
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 260 61                        # source.c:260:61
	flw	fa5, 772(s2)
	.loc	0 260 17 is_stmt 0              # source.c:260:17
	#APP
	vfsub.vf	v3, v1, fa5
	#NO_APP
	.loc	0 261 17 is_stmt 1              # source.c:261:17
	#APP
	vfmul.vv	v3, v3, v3
	#NO_APP
	.loc	0 262 17                        # source.c:262:17
	#APP
	vfredosum.vs	v0, v3, v0
	#NO_APP
	.loc	0 255 30                        # source.c:255:30
	addi	a3, a3, -1
	addi	a4, a4, 64
	.loc	0 255 13 is_stmt 0              # source.c:255:13
	bnez	a3, .LBB0_21
# %bb.22:                               #   in Loop: Header=BB0_20 Depth=2
	.loc	0 253 37 is_stmt 1              # source.c:253:37
	addi	a1, a1, 1
	.loc	0 253 11 is_stmt 0              # source.c:253:11
	add	a2, a2, a0
	bne	a1, t0, .LBB0_20
# %bb.23:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 269 11 is_stmt 1              # source.c:269:11
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	.loc	0 252 51                        # source.c:252:51
	flw	fa4, 264(s2)
	.loc	0 269 11                        # source.c:269:11
	fsw	fa5, 260(s2)
	.loc	0 252 11                        # source.c:252:11
	#APP
	vfmv.s.f	v0, fa4
	#NO_APP
	.loc	0 245 40                        # source.c:245:40
	addi	t3, t1, 2
	li	a1, 31
	mv	a2, s3
.LBB0_24:                               #   Parent Loop BB0_11 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_25 Depth 3
	.loc	0 0 40 is_stmt 0                # source.c:0:40
	li	a3, 16
	mv	a4, a2
.LBB0_25:                               #   Parent Loop BB0_11 Depth=1
                                        #     Parent Loop BB0_24 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 259 17 is_stmt 1              # source.c:259:17
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 260 61                        # source.c:260:61
	flw	fa5, 776(s2)
	.loc	0 260 17 is_stmt 0              # source.c:260:17
	#APP
	vfsub.vf	v3, v1, fa5
	#NO_APP
	.loc	0 261 17 is_stmt 1              # source.c:261:17
	#APP
	vfmul.vv	v3, v3, v3
	#NO_APP
	.loc	0 262 17                        # source.c:262:17
	#APP
	vfredosum.vs	v0, v3, v0
	#NO_APP
	.loc	0 255 30                        # source.c:255:30
	addi	a3, a3, -1
	addi	a4, a4, 64
	.loc	0 255 13 is_stmt 0              # source.c:255:13
	bnez	a3, .LBB0_25
# %bb.26:                               #   in Loop: Header=BB0_24 Depth=2
	.loc	0 253 37 is_stmt 1              # source.c:253:37
	addi	a1, a1, 1
	.loc	0 253 11 is_stmt 0              # source.c:253:11
	add	a2, a2, a0
	bne	a1, t0, .LBB0_24
# %bb.27:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 269 11 is_stmt 1              # source.c:269:11
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	.loc	0 252 51                        # source.c:252:51
	flw	fa4, 268(s2)
	.loc	0 269 11                        # source.c:269:11
	fsw	fa5, 264(s2)
	.loc	0 252 11                        # source.c:252:11
	#APP
	vfmv.s.f	v0, fa4
	#NO_APP
	.loc	0 245 40                        # source.c:245:40
	addi	s1, t1, 3
	li	a1, 31
	mv	a2, a7
.LBB0_28:                               #   Parent Loop BB0_11 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_29 Depth 3
	.loc	0 0 40 is_stmt 0                # source.c:0:40
	li	a3, 16
	mv	a4, a2
.LBB0_29:                               #   Parent Loop BB0_11 Depth=1
                                        #     Parent Loop BB0_28 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 259 17 is_stmt 1              # source.c:259:17
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 260 61                        # source.c:260:61
	flw	fa5, 780(s2)
	.loc	0 260 17 is_stmt 0              # source.c:260:17
	#APP
	vfsub.vf	v3, v1, fa5
	#NO_APP
	.loc	0 261 17 is_stmt 1              # source.c:261:17
	#APP
	vfmul.vv	v3, v3, v3
	#NO_APP
	.loc	0 262 17                        # source.c:262:17
	#APP
	vfredosum.vs	v0, v3, v0
	#NO_APP
	.loc	0 255 30                        # source.c:255:30
	addi	a3, a3, -1
	addi	a4, a4, 64
	.loc	0 255 13 is_stmt 0              # source.c:255:13
	bnez	a3, .LBB0_29
# %bb.30:                               #   in Loop: Header=BB0_28 Depth=2
	.loc	0 253 37 is_stmt 1              # source.c:253:37
	addi	a1, a1, 1
	.loc	0 253 11 is_stmt 0              # source.c:253:11
	add	a2, a2, a0
	bne	a1, t0, .LBB0_28
# %bb.31:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 269 11 is_stmt 1              # source.c:269:11
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	.loc	0 282 55                        # source.c:282:55
	addi	a1, s6, 1280
	.loc	0 269 11                        # source.c:269:11
	fsw	fa5, 268(s2)
	.loc	0 277 11                        # source.c:277:11
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	.loc	0 279 13                        # source.c:279:13
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	.loc	0 282 55                        # source.c:282:55
	add	t0, a1, s0
	.loc	0 289 41                        # source.c:289:41
	add	a1, a1, a5
	.loc	0 280 13                        # source.c:280:13
	#APP
	vfmv.v.f	v2, fs1
	#NO_APP
	.loc	0 281 13                        # source.c:281:13
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 282 13                        # source.c:282:13
	#APP
	vse32.v	v3, (t0)
	#NO_APP
	.loc	0 289 41                        # source.c:289:41
	flw	fa5, 0(a1)
.Lpcrel_hi11:
	auipc	a0, %pcrel_hi(.LCPI0_2)
	fld	fs5, %pcrel_lo(.Lpcrel_hi11)(a0)
	fcvt.d.s	fa5, fa5
	.loc	0 289 52 is_stmt 0              # source.c:289:52
	fadd.d	fa5, fa5, fs5
	.loc	0 289 41                        # source.c:289:41
	fcvt.s.d	fa5, fa5
	.loc	0 289 35                        # source.c:289:35
	fsqrt.s	fa0, fa5
	.loc	0 289 33                        # source.c:289:33
	feq.s	a0, fa0, fa0
	sd	t5, 40(sp)                      # 8-byte Folded Spill
	sd	a7, 8(sp)                       # 8-byte Folded Spill
	sd	t1, 240(sp)                     # 8-byte Folded Spill
	sd	t2, 24(sp)                      # 8-byte Folded Spill
	sd	a5, 352(sp)                     # 8-byte Folded Spill
	sd	ra, 248(sp)                     # 8-byte Folded Spill
	beqz	a0, .LBB0_56
.LBB0_32:                               #   in Loop: Header=BB0_11 Depth=1
	fdiv.s	fa4, fs2, fa0
	ld	t2, 368(sp)                     # 8-byte Folded Reload
	.loc	0 289 41                        # source.c:289:41
	slli	a1, t2, 2
	add	a0, s6, a1
	flw	fa5, 1280(a0)
.Lpcrel_hi12:
	.loc	0 289 9                         # source.c:289:9
	auipc	a0, %pcrel_hi(bn_invstd)
	addi	a2, a0, %pcrel_lo(.Lpcrel_hi12)
	add	a5, a5, a2
	.loc	0 289 41                        # source.c:289:41
	fcvt.d.s	fa5, fa5
	.loc	0 289 52                        # source.c:289:52
	fadd.d	fa5, fa5, fs5
	.loc	0 289 41                        # source.c:289:41
	fcvt.s.d	fa5, fa5
	.loc	0 289 35                        # source.c:289:35
	fsqrt.s	fa0, fa5
	.loc	0 289 33                        # source.c:289:33
	feq.s	a0, fa0, fa0
	sd	a5, 336(sp)                     # 8-byte Folded Spill
	.loc	0 289 26                        # source.c:289:26
	fsw	fa4, 0(a5)
	sd	a2, 400(sp)                     # 8-byte Folded Spill
	sd	a1, 344(sp)                     # 8-byte Folded Spill
	.loc	0 289 33                        # source.c:289:33
	beqz	a0, .LBB0_57
.LBB0_33:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 289 41                        # source.c:289:41
	slli	a4, t3, 2
	add	a0, s6, a4
	flw	fa5, 1280(a0)
	.loc	0 289 33                        # source.c:289:33
	fdiv.s	fa4, fs2, fa0
	.loc	0 289 9                         # source.c:289:9
	add	a1, a1, a2
	.loc	0 289 41                        # source.c:289:41
	fcvt.d.s	fa5, fa5
	.loc	0 289 52                        # source.c:289:52
	fadd.d	fa5, fa5, fs5
	.loc	0 289 41                        # source.c:289:41
	fcvt.s.d	fa5, fa5
	.loc	0 289 35                        # source.c:289:35
	fsqrt.s	fa0, fa5
	.loc	0 289 33                        # source.c:289:33
	feq.s	a0, fa0, fa0
	sd	a1, 376(sp)                     # 8-byte Folded Spill
	.loc	0 289 26                        # source.c:289:26
	fsw	fa4, 0(a1)
	.loc	0 289 33                        # source.c:289:33
	beqz	a0, .LBB0_58
.LBB0_34:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 0 33                          # source.c:0:33
	sd	s3, 16(sp)                      # 8-byte Folded Spill
	.loc	0 289 41                        # source.c:289:41
	slli	t6, s1, 2
	add	a0, s6, t6
	flw	fa5, 1280(a0)
	.loc	0 289 33                        # source.c:289:33
	fdiv.s	fa4, fs2, fa0
	.loc	0 289 9                         # source.c:289:9
	add	a1, a2, a4
	.loc	0 289 41                        # source.c:289:41
	fcvt.d.s	fa5, fa5
	.loc	0 289 52                        # source.c:289:52
	fadd.d	fa5, fa5, fs5
	.loc	0 289 41                        # source.c:289:41
	fcvt.s.d	fa5, fa5
	.loc	0 289 35                        # source.c:289:35
	fsqrt.s	fa0, fa5
	.loc	0 289 33                        # source.c:289:33
	feq.s	a0, fa0, fa0
	sd	a1, 360(sp)                     # 8-byte Folded Spill
	.loc	0 289 26                        # source.c:289:26
	fsw	fa4, 0(a1)
	sd	s1, 328(sp)                     # 8-byte Folded Spill
	.loc	0 289 33                        # source.c:289:33
	beqz	a0, .LBB0_59
.LBB0_35:                               #   in Loop: Header=BB0_11 Depth=1
	fdiv.s	fa5, fs2, fa0
	.loc	0 289 9                         # source.c:289:9
	add	a7, a2, t6
	ld	a0, 384(sp)                     # 8-byte Folded Reload
	.loc	0 298 60 is_stmt 1              # source.c:298:60
	slli	a0, a0, 10
.Lpcrel_hi13:
	auipc	a1, %pcrel_hi(R)
	.loc	0 301 55                        # source.c:301:55
	add	a2, a2, s0
.Lpcrel_hi15:
	auipc	a3, %pcrel_hi(.LCPI0_3)
	.loc	0 289 26                        # source.c:289:26
	fsw	fa5, 0(a7)
	.loc	0 298 60                        # source.c:298:60
	addi	a6, a1, %pcrel_lo(.Lpcrel_hi13)
	flw	fa5, %pcrel_lo(.Lpcrel_hi15)(a3)
	.loc	0 296 11                        # source.c:296:11
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	.loc	0 298 60                        # source.c:298:60
	add	a1, a6, a0
	li	a3, 1024
	.loc	0 298 13 is_stmt 0              # source.c:298:13
	#APP
	vlse32.v	v1, (a1), a3
	#NO_APP
	.loc	0 313 55 is_stmt 1              # source.c:313:55
	addi	a5, s6, 1536
	.loc	0 299 13                        # source.c:299:13
	#APP
	vle32.v	v2, (t4)
	#NO_APP
	ld	s1, 264(sp)                     # 8-byte Folded Reload
	.loc	0 303 60                        # source.c:303:60
	add	a1, s1, a0
	.loc	0 300 13                        # source.c:300:13
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 301 13                        # source.c:301:13
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 313 55                        # source.c:313:55
	add	a2, a5, s0
	.loc	0 302 13                        # source.c:302:13
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 303 13                        # source.c:303:13
	#APP
	vsse32.v	v2, (a1), a3
	#NO_APP
	.loc	0 313 13                        # source.c:313:13
	#APP
	vle32.v	v1, (a2)
	#NO_APP
.Lpcrel_hi14:
	.loc	0 316 55                        # source.c:316:55
	auipc	a2, %pcrel_hi(.L_MergedGlobals.1)
	.loc	0 314 13                        # source.c:314:13
	#APP
	vlse32.v	v2, (a1), a3
	#NO_APP
	.loc	0 353 59                        # source.c:353:59
	slli	a1, t1, 10
	.loc	0 316 55                        # source.c:316:55
	addi	t4, a2, %pcrel_lo(.Lpcrel_hi14)
	ld	s3, 256(sp)                     # 8-byte Folded Reload
	.loc	0 318 60                        # source.c:318:60
	add	a0, a0, s3
	.loc	0 316 55                        # source.c:316:55
	add	a2, t4, s0
	.loc	0 315 13                        # source.c:315:13
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 316 13                        # source.c:316:13
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 317 13                        # source.c:317:13
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 318 13                        # source.c:318:13
	#APP
	vsse32.v	v2, (a0), a3
	#NO_APP
	.loc	0 353 59                        # source.c:353:59
	add	a0, a6, a1
	.loc	0 329 55                        # source.c:329:55
	addi	a2, a2, 256
	.loc	0 353 59                        # source.c:353:59
	addi	a0, a0, 4
	.loc	0 328 13                        # source.c:328:13
	#APP
	vfmv.v.f	v1, fs4
	#NO_APP
	.loc	0 329 13                        # source.c:329:13
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	.loc	0 330 13                        # source.c:330:13
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 331 13                        # source.c:331:13
	#APP
	vfmv.v.f	v1, fs3
	#NO_APP
	.loc	0 332 13                        # source.c:332:13
	#APP
	vle32.v	v2, (t0)
	#NO_APP
	.loc	0 333 13                        # source.c:333:13
	#APP
	vfmv.v.f	v4, fa5
	#NO_APP
	.loc	0 334 13                        # source.c:334:13
	#APP
	vfmul.vv	v5, v2, v4
	#NO_APP
	.loc	0 335 13                        # source.c:335:13
	#APP
	vfmul.vv	v2, v1, v5
	#NO_APP
	.loc	0 336 13                        # source.c:336:13
	#APP
	vfadd.vv	v1, v3, v2
	#NO_APP
	.loc	0 337 13                        # source.c:337:13
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	.loc	0 345 11                        # source.c:345:11
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	.loc	0 353 17                        # source.c:353:17
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 354 65                        # source.c:354:65
	flw	fa5, 0(s9)
	.loc	0 354 17 is_stmt 0              # source.c:354:17
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 355 17 is_stmt 1              # source.c:355:17
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	ld	t5, 336(sp)                     # 8-byte Folded Reload
	.loc	0 356 65                        # source.c:356:65
	flw	fa5, 0(t5)
	.loc	0 358 59                        # source.c:358:59
	add	a0, s1, a1
	ld	s0, 352(sp)                     # 8-byte Folded Reload
	.loc	0 359 65                        # source.c:359:65
	add	t0, a5, s0
	.loc	0 358 59                        # source.c:358:59
	addi	a0, a0, 4
	.loc	0 356 17                        # source.c:356:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 357 17                        # source.c:357:17
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 358 17                        # source.c:358:17
	#APP
	vse32.v	v2, (a0)
	#NO_APP
	.loc	0 359 65                        # source.c:359:65
	flw	fa5, 0(t0)
	.loc	0 353 59                        # source.c:353:59
	slli	a0, t2, 10
	.loc	0 363 59                        # source.c:363:59
	add	a1, a1, s3
	.loc	0 361 65                        # source.c:361:65
	add	s0, s0, t4
	.loc	0 359 17                        # source.c:359:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 360 17                        # source.c:360:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 361 65                        # source.c:361:65
	flw	fa5, 0(s0)
	.loc	0 363 59                        # source.c:363:59
	addi	a1, a1, 4
	.loc	0 353 59                        # source.c:353:59
	add	a2, a6, a0
	addi	a2, a2, 4
	.loc	0 361 17                        # source.c:361:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 362 17                        # source.c:362:17
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 363 17                        # source.c:363:17
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	.loc	0 353 17                        # source.c:353:17
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 354 65                        # source.c:354:65
	flw	fa5, 772(s2)
	.loc	0 354 17 is_stmt 0              # source.c:354:17
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 355 17 is_stmt 1              # source.c:355:17
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	ld	a1, 376(sp)                     # 8-byte Folded Reload
	.loc	0 356 65                        # source.c:356:65
	flw	fa5, 0(a1)
	.loc	0 358 59                        # source.c:358:59
	add	a1, s1, a0
	ld	a2, 344(sp)                     # 8-byte Folded Reload
	.loc	0 359 65                        # source.c:359:65
	add	t1, a5, a2
	.loc	0 358 59                        # source.c:358:59
	addi	a1, a1, 4
	.loc	0 356 17                        # source.c:356:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 357 17                        # source.c:357:17
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 358 17                        # source.c:358:17
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	.loc	0 359 65                        # source.c:359:65
	flw	fa5, 0(t1)
	.loc	0 353 59                        # source.c:353:59
	slli	a1, t3, 10
	.loc	0 363 59                        # source.c:363:59
	add	a0, a0, s3
	.loc	0 361 65                        # source.c:361:65
	add	a2, a2, t4
	.loc	0 359 17                        # source.c:359:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 360 17                        # source.c:360:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 361 65                        # source.c:361:65
	flw	fa5, 0(a2)
	.loc	0 363 59                        # source.c:363:59
	addi	a0, a0, 4
	.loc	0 353 59                        # source.c:353:59
	add	a3, a6, a1
	addi	a3, a3, 4
	.loc	0 361 17                        # source.c:361:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 362 17                        # source.c:362:17
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 363 17                        # source.c:363:17
	#APP
	vse32.v	v2, (a0)
	#NO_APP
	.loc	0 353 17                        # source.c:353:17
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 354 65                        # source.c:354:65
	flw	fa5, 776(s2)
	.loc	0 354 17 is_stmt 0              # source.c:354:17
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 355 17 is_stmt 1              # source.c:355:17
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	ld	a0, 360(sp)                     # 8-byte Folded Reload
	.loc	0 356 65                        # source.c:356:65
	flw	fa5, 0(a0)
	.loc	0 358 59                        # source.c:358:59
	add	a0, s1, a1
	.loc	0 359 65                        # source.c:359:65
	add	t2, a5, a4
	.loc	0 358 59                        # source.c:358:59
	addi	a0, a0, 4
	.loc	0 356 17                        # source.c:356:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 357 17                        # source.c:357:17
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 358 17                        # source.c:358:17
	#APP
	vse32.v	v2, (a0)
	#NO_APP
	.loc	0 359 65                        # source.c:359:65
	flw	fa5, 0(t2)
	ld	a3, 328(sp)                     # 8-byte Folded Reload
	.loc	0 353 59                        # source.c:353:59
	slli	a3, a3, 10
	.loc	0 363 59                        # source.c:363:59
	add	a1, a1, s3
	.loc	0 361 65                        # source.c:361:65
	add	a0, t4, a4
	.loc	0 359 17                        # source.c:359:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 360 17                        # source.c:360:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 361 65                        # source.c:361:65
	flw	fa5, 0(a0)
	.loc	0 363 59                        # source.c:363:59
	addi	a1, a1, 4
	.loc	0 353 59                        # source.c:353:59
	add	a4, a6, a3
	addi	a4, a4, 4
	.loc	0 361 17                        # source.c:361:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 362 17                        # source.c:362:17
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 363 17                        # source.c:363:17
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	.loc	0 353 17                        # source.c:353:17
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 354 65                        # source.c:354:65
	flw	fa5, 780(s2)
	.loc	0 354 17 is_stmt 0              # source.c:354:17
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 355 17 is_stmt 1              # source.c:355:17
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 356 65                        # source.c:356:65
	flw	fa5, 0(a7)
	.loc	0 358 59                        # source.c:358:59
	add	a1, s1, a3
	.loc	0 359 65                        # source.c:359:65
	add	t3, a5, t6
	.loc	0 358 59                        # source.c:358:59
	addi	a1, a1, 4
	.loc	0 356 17                        # source.c:356:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 357 17                        # source.c:357:17
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 358 17                        # source.c:358:17
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	.loc	0 359 65                        # source.c:359:65
	flw	fa5, 0(t3)
	sd	t4, 368(sp)                     # 8-byte Folded Spill
	.loc	0 361 65                        # source.c:361:65
	add	t4, t4, t6
	.loc	0 359 17                        # source.c:359:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 360 17                        # source.c:360:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 361 65                        # source.c:361:65
	flw	fa5, 0(t4)
	.loc	0 363 59                        # source.c:363:59
	add	a3, a3, s3
	.loc	0 361 17                        # source.c:361:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 362 17                        # source.c:362:17
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 363 59                        # source.c:363:59
	addi	a3, a3, 4
	.loc	0 363 17 is_stmt 0              # source.c:363:17
	#APP
	vse32.v	v2, (a3)
	#NO_APP
	.loc	0 374 11 is_stmt 1              # source.c:374:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a3, 7
	ld	a4, 72(sp)                      # 8-byte Folded Reload
	ld	a5, 80(sp)                      # 8-byte Folded Reload
	ld	a1, 40(sp)                      # 8-byte Folded Reload
.LBB0_36:                               #   Parent Loop BB0_11 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	.loc	0 385 21                        # source.c:385:21
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 386 69                        # source.c:386:69
	flw	fa5, 0(s9)
	.loc	0 386 21 is_stmt 0              # source.c:386:21
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 387 21 is_stmt 1              # source.c:387:21
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 388 69                        # source.c:388:69
	flw	fa5, 0(t5)
	.loc	0 388 21 is_stmt 0              # source.c:388:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 389 21 is_stmt 1              # source.c:389:21
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 390 21                        # source.c:390:21
	#APP
	vse32.v	v2, (a5)
	#NO_APP
	.loc	0 391 69                        # source.c:391:69
	flw	fa5, 0(t0)
	.loc	0 391 21 is_stmt 0              # source.c:391:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 392 21 is_stmt 1              # source.c:392:21
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 393 69                        # source.c:393:69
	flw	fa5, 0(s0)
	.loc	0 393 21 is_stmt 0              # source.c:393:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 394 21 is_stmt 1              # source.c:394:21
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 395 21                        # source.c:395:21
	#APP
	vse32.v	v2, (a4)
	#NO_APP
	.loc	0 378 30                        # source.c:378:30
	addi	a1, a1, 64
	addi	a5, a5, 64
	addi	a3, a3, -1
	addi	a4, a4, 64
	.loc	0 378 13 is_stmt 0              # source.c:378:13
	bnez	a3, .LBB0_36
# %bb.37:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 0 13                          # source.c:0:13
	li	a3, 7
	ld	a4, 32(sp)                      # 8-byte Folded Reload
	ld	a5, 56(sp)                      # 8-byte Folded Reload
	ld	a1, 64(sp)                      # 8-byte Folded Reload
	ld	s1, 376(sp)                     # 8-byte Folded Reload
.LBB0_38:                               #   Parent Loop BB0_11 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	.loc	0 385 21 is_stmt 1              # source.c:385:21
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 386 69                        # source.c:386:69
	flw	fa5, 772(s2)
	.loc	0 386 21 is_stmt 0              # source.c:386:21
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 387 21 is_stmt 1              # source.c:387:21
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 388 69                        # source.c:388:69
	flw	fa5, 0(s1)
	.loc	0 388 21 is_stmt 0              # source.c:388:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 389 21 is_stmt 1              # source.c:389:21
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 390 21                        # source.c:390:21
	#APP
	vse32.v	v2, (a5)
	#NO_APP
	.loc	0 391 69                        # source.c:391:69
	flw	fa5, 0(t1)
	.loc	0 391 21 is_stmt 0              # source.c:391:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 392 21 is_stmt 1              # source.c:392:21
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 393 69                        # source.c:393:69
	flw	fa5, 0(a2)
	.loc	0 393 21 is_stmt 0              # source.c:393:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 394 21 is_stmt 1              # source.c:394:21
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 395 21                        # source.c:395:21
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	.loc	0 378 30                        # source.c:378:30
	addi	a3, a3, -1
	addi	a1, a1, 64
	addi	a5, a5, 64
	addi	a4, a4, 64
	.loc	0 378 13 is_stmt 0              # source.c:378:13
	bnez	a3, .LBB0_38
# %bb.39:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 0 13                          # source.c:0:13
	li	a2, 7
	ld	a3, 200(sp)                     # 8-byte Folded Reload
	ld	a4, 208(sp)                     # 8-byte Folded Reload
	ld	a1, 216(sp)                     # 8-byte Folded Reload
	ld	t6, 360(sp)                     # 8-byte Folded Reload
.LBB0_40:                               #   Parent Loop BB0_11 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	.loc	0 385 21 is_stmt 1              # source.c:385:21
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 386 69                        # source.c:386:69
	flw	fa5, 776(s2)
	.loc	0 386 21 is_stmt 0              # source.c:386:21
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 387 21 is_stmt 1              # source.c:387:21
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 388 69                        # source.c:388:69
	flw	fa5, 0(t6)
	.loc	0 388 21 is_stmt 0              # source.c:388:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 389 21 is_stmt 1              # source.c:389:21
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 390 21                        # source.c:390:21
	#APP
	vse32.v	v2, (a4)
	#NO_APP
	.loc	0 391 69                        # source.c:391:69
	flw	fa5, 0(t2)
	.loc	0 391 21 is_stmt 0              # source.c:391:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 392 21 is_stmt 1              # source.c:392:21
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 393 69                        # source.c:393:69
	flw	fa5, 0(a0)
	.loc	0 393 21 is_stmt 0              # source.c:393:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 394 21 is_stmt 1              # source.c:394:21
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 395 21                        # source.c:395:21
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	.loc	0 378 30                        # source.c:378:30
	addi	a2, a2, -1
	addi	a1, a1, 64
	addi	a4, a4, 64
	addi	a3, a3, 64
	.loc	0 378 13 is_stmt 0              # source.c:378:13
	bnez	a2, .LBB0_40
# %bb.41:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 0 13                          # source.c:0:13
	li	a0, 7
	ld	a2, 176(sp)                     # 8-byte Folded Reload
	ld	a3, 184(sp)                     # 8-byte Folded Reload
	ld	a1, 192(sp)                     # 8-byte Folded Reload
	ld	t1, 240(sp)                     # 8-byte Folded Reload
.LBB0_42:                               #   Parent Loop BB0_11 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	.loc	0 385 21 is_stmt 1              # source.c:385:21
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 386 69                        # source.c:386:69
	flw	fa5, 780(s2)
	.loc	0 386 21 is_stmt 0              # source.c:386:21
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 387 21 is_stmt 1              # source.c:387:21
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 388 69                        # source.c:388:69
	flw	fa5, 0(a7)
	.loc	0 388 21 is_stmt 0              # source.c:388:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 389 21 is_stmt 1              # source.c:389:21
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 390 21                        # source.c:390:21
	#APP
	vse32.v	v2, (a3)
	#NO_APP
	.loc	0 391 69                        # source.c:391:69
	flw	fa5, 0(t3)
	.loc	0 391 21 is_stmt 0              # source.c:391:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 392 21 is_stmt 1              # source.c:392:21
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 393 69                        # source.c:393:69
	flw	fa5, 0(t4)
	.loc	0 393 21 is_stmt 0              # source.c:393:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 394 21 is_stmt 1              # source.c:394:21
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 395 21                        # source.c:395:21
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	.loc	0 378 30                        # source.c:378:30
	addi	a0, a0, -1
	addi	a1, a1, 64
	addi	a3, a3, 64
	addi	a2, a2, 64
	.loc	0 378 13 is_stmt 0              # source.c:378:13
	bnez	a0, .LBB0_42
# %bb.43:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 409 11 is_stmt 1              # source.c:409:11
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	ld	a7, 224(sp)                     # 8-byte Folded Reload
	ld	t0, 232(sp)                     # 8-byte Folded Reload
	ld	t5, 48(sp)                      # 8-byte Folded Reload
.LBB0_44:                               #   Parent Loop BB0_11 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_45 Depth 3
	.loc	0 0 11 is_stmt 0                # source.c:0:11
	slli	t4, t1, 2
	addi	t6, a6, 544
	addi	s2, a6, 512
	ld	a0, 264(sp)                     # 8-byte Folded Reload
	addi	s9, a0, 544
	addi	s3, a0, 512
	ld	a0, 256(sp)                     # 8-byte Folded Reload
	addi	a4, a0, 544
	addi	s0, a0, 512
	add	t2, s6, t4
	ld	t3, 400(sp)                     # 8-byte Folded Reload
	add	t3, t3, t4
	ld	a1, 368(sp)                     # 8-byte Folded Reload
	add	t4, t4, a1
	li	a3, 8
	mv	a5, a7
	mv	a1, t0
.LBB0_45:                               #   Parent Loop BB0_11 Depth=1
                                        #     Parent Loop BB0_44 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 420 21 is_stmt 1              # source.c:420:21
	add	s1, s2, t5
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	.loc	0 421 69                        # source.c:421:69
	flw	fa5, 768(t2)
	.loc	0 421 21 is_stmt 0              # source.c:421:21
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 422 21 is_stmt 1              # source.c:422:21
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 423 69                        # source.c:423:69
	flw	fa5, 0(t3)
	.loc	0 425 21                        # source.c:425:21
	add	s1, s3, t5
	.loc	0 423 21                        # source.c:423:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 424 21                        # source.c:424:21
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 425 21                        # source.c:425:21
	#APP
	vse32.v	v2, (s1)
	#NO_APP
	.loc	0 426 69                        # source.c:426:69
	flw	fa5, 1536(t2)
	.loc	0 426 21 is_stmt 0              # source.c:426:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 427 21 is_stmt 1              # source.c:427:21
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 428 69                        # source.c:428:69
	flw	fa5, 0(t4)
	.loc	0 430 21                        # source.c:430:21
	add	s1, s0, t5
	.loc	0 440 21                        # source.c:440:21
	add	a2, t6, t5
	.loc	0 428 21                        # source.c:428:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 429 21                        # source.c:429:21
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 430 21                        # source.c:430:21
	#APP
	vse32.v	v2, (s1)
	#NO_APP
	.loc	0 440 21                        # source.c:440:21
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 441 69                        # source.c:441:69
	flw	fa5, 768(t2)
	.loc	0 441 21 is_stmt 0              # source.c:441:21
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 442 21 is_stmt 1              # source.c:442:21
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 443 69                        # source.c:443:69
	flw	fa5, 0(t3)
	.loc	0 445 21                        # source.c:445:21
	add	a2, s9, t5
	.loc	0 450 21                        # source.c:450:21
	add	s1, a4, t5
	.loc	0 443 21                        # source.c:443:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 444 21                        # source.c:444:21
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 445 21                        # source.c:445:21
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	.loc	0 451 21                        # source.c:451:21
	add	a2, a0, t5
	.loc	0 446 69                        # source.c:446:69
	flw	fa5, 1536(t2)
	.loc	0 413 30                        # source.c:413:30
	addi	t6, t6, 64
	addi	s2, s2, 64
	addi	s9, s9, 64
	.loc	0 446 21                        # source.c:446:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 447 21                        # source.c:447:21
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 448 69                        # source.c:448:69
	flw	fa5, 0(t4)
	.loc	0 413 30                        # source.c:413:30
	addi	s3, s3, 64
	addi	a4, a4, 64
	addi	s0, s0, 64
	.loc	0 448 21                        # source.c:448:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 449 21                        # source.c:449:21
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 450 21                        # source.c:450:21
	#APP
	vse32.v	v2, (s1)
	#NO_APP
	.loc	0 452 21                        # source.c:452:21
	addi	s1, a2, 64
	.loc	0 451 21                        # source.c:451:21
	#APP
	vlse32.v	v1, (a2), s7
	#NO_APP
	.loc	0 452 21                        # source.c:452:21
	#APP
	vlse32.v	v2, (s1), s7
	#NO_APP
	.loc	0 454 21                        # source.c:454:21
	addi	s1, a2, 4
	.loc	0 457 21                        # source.c:457:21
	addi	a2, a2, 68
	.loc	0 453 21                        # source.c:453:21
	#APP
	vmfle.vv	v31, v2, v1
	#NO_APP
	.loc	0 454 21                        # source.c:454:21
	#APP
	vlse32.v	v3, (s1), s7
	#NO_APP
	.loc	0 455 21                        # source.c:455:21
	#APP
	vmfle.vv	v30, v3, v1
	#NO_APP
	.loc	0 456 21                        # source.c:456:21
	#APP
	vmand.mm	v29, v31, v30
	#NO_APP
	.loc	0 457 21                        # source.c:457:21
	#APP
	vlse32.v	v4, (a2), s7
	#NO_APP
	.loc	0 458 21                        # source.c:458:21
	#APP
	vmfle.vv	v30, v4, v1
	#NO_APP
	.loc	0 459 21                        # source.c:459:21
	#APP
	vmand.mm	v28, v29, v30
	#NO_APP
	.loc	0 460 21                        # source.c:460:21
	#APP
	vmv.v.x	v5, s4
	#NO_APP
	.loc	0 461 21                        # source.c:461:21
	#APP
	vmfle.vv	v30, v3, v2
	#NO_APP
	.loc	0 462 21                        # source.c:462:21
	#APP
	vmfle.vv	v29, v4, v2
	#NO_APP
	.loc	0 463 21                        # source.c:463:21
	#APP
	vmand.mm	v27, v30, v29
	#NO_APP
	.loc	0 464 21                        # source.c:464:21
	#APP
	vmv.v.x	v6, s8
	#NO_APP
	.loc	0 465 21                        # source.c:465:21
	#APP
	vmfle.vv	v30, v4, v3
	#NO_APP
	.loc	0 466 21                        # source.c:466:21
	#APP
	vmv.v.x	v7, s5
	#NO_APP
	.loc	0 467 21                        # source.c:467:21
	#APP
	vmv.v.x	v8, s10
	#NO_APP
	.loc	0 468 21                        # source.c:468:21
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v9, v8, v7, v0
	#NO_APP
	.loc	0 469 21                        # source.c:469:21
	#APP
	vmmv.m	v0, v27
	vmerge.vvm	v7, v9, v6, v0
	#NO_APP
	.loc	0 470 21                        # source.c:470:21
	#APP
	vmmv.m	v0, v28
	vmerge.vvm	v6, v7, v5, v0
	#NO_APP
	.loc	0 471 21                        # source.c:471:21
	#APP
	vse32.v	v6, (a1)
	#NO_APP
	.loc	0 472 21                        # source.c:472:21
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v5, v2, v1, v0
	#NO_APP
	.loc	0 473 21                        # source.c:473:21
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v1, v4, v3, v0
	#NO_APP
	.loc	0 474 21                        # source.c:474:21
	#APP
	vmfle.vv	v31, v1, v5
	#NO_APP
	.loc	0 475 21                        # source.c:475:21
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v5, v0
	#NO_APP
	.loc	0 476 21                        # source.c:476:21
	#APP
	vse32.v	v2, (a5)
	#NO_APP
	.loc	0 413 30                        # source.c:413:30
	addi	a0, a0, 128
	addi	a1, a1, 32
	addi	a3, a3, -1
	addi	a5, a5, 32
	.loc	0 413 13 is_stmt 0              # source.c:413:13
	bnez	a3, .LBB0_45
# %bb.46:                               #   in Loop: Header=BB0_44 Depth=2
	.loc	0 410 40 is_stmt 1              # source.c:410:40
	addi	t1, t1, 1
	.loc	0 410 9 is_stmt 0               # source.c:410:9
	addi	t5, t5, 1024
	addi	t0, t0, 256
	addi	a7, a7, 256
	bne	t1, ra, .LBB0_44
# %bb.47:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 0 9                           # source.c:0:9
	ld	a2, 88(sp)                      # 8-byte Folded Reload
	ld	s3, 96(sp)                      # 8-byte Folded Reload
	ld	t1, 128(sp)                     # 8-byte Folded Reload
	ld	t2, 136(sp)                     # 8-byte Folded Reload
	ld	t3, 144(sp)                     # 8-byte Folded Reload
	ld	t4, 152(sp)                     # 8-byte Folded Reload
	ld	t5, 160(sp)                     # 8-byte Folded Reload
	ld	t6, 168(sp)                     # 8-byte Folded Reload
	ld	s2, 104(sp)                     # 8-byte Folded Reload
	ld	s9, 112(sp)                     # 8-byte Folded Reload
	ld	a3, 120(sp)                     # 8-byte Folded Reload
	ld	a0, 240(sp)                     # 8-byte Folded Reload
	ld	s0, 400(sp)                     # 8-byte Folded Reload
.LBB0_48:                               #   Parent Loop BB0_11 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_49 Depth 3
                                        #         Child Loop BB0_50 Depth 4
                                        #         Child Loop BB0_52 Depth 4
	sd	a0, 272(sp)                     # 8-byte Folded Spill
	slli	a4, a0, 2
	add	a0, s0, a4
	sd	a0, 376(sp)                     # 8-byte Folded Spill
	add	a0, s6, a4
	ld	a1, 368(sp)                     # 8-byte Folded Reload
	sd	a4, 384(sp)                     # 8-byte Folded Spill
	add	a1, a1, a4
	li	a5, 63
	sd	a2, 360(sp)                     # 8-byte Folded Spill
	mv	s6, a2
	sd	s3, 352(sp)                     # 8-byte Folded Spill
	sd	t1, 344(sp)                     # 8-byte Folded Spill
	sd	t2, 336(sp)                     # 8-byte Folded Spill
	sd	t3, 328(sp)                     # 8-byte Folded Spill
	sd	t4, 320(sp)                     # 8-byte Folded Spill
	sd	t5, 312(sp)                     # 8-byte Folded Spill
	sd	t6, 304(sp)                     # 8-byte Folded Spill
	sd	s2, 296(sp)                     # 8-byte Folded Spill
	sd	s9, 288(sp)                     # 8-byte Folded Spill
	sd	a3, 280(sp)                     # 8-byte Folded Spill
	mv	ra, a3
.LBB0_49:                               #   Parent Loop BB0_11 Depth=1
                                        #     Parent Loop BB0_48 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_50 Depth 4
                                        #         Child Loop BB0_52 Depth 4
	ld	a2, 376(sp)                     # 8-byte Folded Reload
	.loc	0 491 36 is_stmt 1              # source.c:491:36
	flw	fa5, 0(a2)
	.loc	0 491 24 is_stmt 0              # source.c:491:24
	addi	a2, a5, -62
	.loc	0 491 11                        # source.c:491:11
	slli	a2, a2, 8
	ld	a3, 384(sp)                     # 8-byte Folded Reload
	add	s0, s0, a3
	add	s0, s0, a2
	.loc	0 491 34                        # source.c:491:34
	fsw	fa5, 0(s0)
	.loc	0 495 15 is_stmt 1              # source.c:495:15
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a3, 8
	mv	a4, s2
	mv	a2, s9
	mv	s1, ra
.LBB0_50:                               #   Parent Loop BB0_11 Depth=1
                                        #     Parent Loop BB0_48 Depth=2
                                        #       Parent Loop BB0_49 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 503 21                        # source.c:503:21
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	.loc	0 504 69                        # source.c:504:69
	flw	fa5, 768(a0)
	.loc	0 504 21 is_stmt 0              # source.c:504:21
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 505 21 is_stmt 1              # source.c:505:21
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 506 69                        # source.c:506:69
	flw	fa5, 0(s0)
	.loc	0 506 21 is_stmt 0              # source.c:506:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 507 21 is_stmt 1              # source.c:507:21
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 508 21                        # source.c:508:21
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	.loc	0 509 69                        # source.c:509:69
	flw	fa5, 1536(a0)
	.loc	0 509 21 is_stmt 0              # source.c:509:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 510 21 is_stmt 1              # source.c:510:21
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 511 69                        # source.c:511:69
	flw	fa5, 0(a1)
	.loc	0 511 21 is_stmt 0              # source.c:511:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 512 21 is_stmt 1              # source.c:512:21
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 513 21                        # source.c:513:21
	#APP
	vse32.v	v2, (a4)
	#NO_APP
	.loc	0 496 23                        # source.c:496:23
	addi	s1, s1, 64
	addi	a2, a2, 64
	addi	a3, a3, -1
	addi	a4, a4, 64
	.loc	0 496 13 is_stmt 0              # source.c:496:13
	bnez	a3, .LBB0_50
# %bb.51:                               #   in Loop: Header=BB0_49 Depth=3
	.loc	0 0 13                          # source.c:0:13
	li	a6, 0
	.loc	0 524 15 is_stmt 1              # source.c:524:15
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	mv	a7, s6
	mv	t0, s3
	li	s1, 512
.LBB0_52:                               #   Parent Loop BB0_11 Depth=1
                                        #     Parent Loop BB0_48 Depth=2
                                        #       Parent Loop BB0_49 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 532 21                        # source.c:532:21
	add	a2, t5, a3
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 533 69                        # source.c:533:69
	flw	fa5, 768(a0)
	.loc	0 533 21 is_stmt 0              # source.c:533:21
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 534 21 is_stmt 1              # source.c:534:21
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 535 69                        # source.c:535:69
	flw	fa5, 0(s0)
	.loc	0 537 21                        # source.c:537:21
	add	a2, t3, a3
	.loc	0 535 21                        # source.c:535:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 536 21                        # source.c:536:21
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 537 21                        # source.c:537:21
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	.loc	0 538 69                        # source.c:538:69
	flw	fa5, 1536(a0)
	.loc	0 538 21 is_stmt 0              # source.c:538:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 539 21 is_stmt 1              # source.c:539:21
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 540 69                        # source.c:540:69
	flw	fa5, 0(a1)
	.loc	0 542 21                        # source.c:542:21
	add	a2, t1, a3
	.loc	0 552 21                        # source.c:552:21
	add	a4, t6, a3
	.loc	0 540 21                        # source.c:540:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 541 21                        # source.c:541:21
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 542 21                        # source.c:542:21
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	.loc	0 552 21                        # source.c:552:21
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 553 69                        # source.c:553:69
	flw	fa5, 768(a0)
	.loc	0 553 21 is_stmt 0              # source.c:553:21
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 554 21 is_stmt 1              # source.c:554:21
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 555 69                        # source.c:555:69
	flw	fa5, 0(s0)
	.loc	0 557 21                        # source.c:557:21
	add	a2, t4, a3
	.loc	0 555 21                        # source.c:555:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 556 21                        # source.c:556:21
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 557 21                        # source.c:557:21
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	.loc	0 558 69                        # source.c:558:69
	flw	fa5, 1536(a0)
	.loc	0 558 21 is_stmt 0              # source.c:558:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 559 21 is_stmt 1              # source.c:559:21
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 560 69                        # source.c:560:69
	flw	fa5, 0(a1)
	.loc	0 562 21                        # source.c:562:21
	add	a2, t2, a3
	.loc	0 563 21                        # source.c:563:21
	add	a4, t1, a6
	.loc	0 560 21                        # source.c:560:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 561 21                        # source.c:561:21
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 562 21                        # source.c:562:21
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	.loc	0 563 21                        # source.c:563:21
	addi	a2, a4, -512
	#APP
	vlse32.v	v1, (a2), s7
	#NO_APP
	.loc	0 564 21                        # source.c:564:21
	addi	a2, a4, -448
	#APP
	vlse32.v	v2, (a2), s7
	#NO_APP
	.loc	0 566 21                        # source.c:566:21
	addi	a2, a4, -508
	.loc	0 569 21                        # source.c:569:21
	addi	a4, a4, -444
	.loc	0 565 21                        # source.c:565:21
	#APP
	vmfle.vv	v31, v2, v1
	#NO_APP
	.loc	0 566 21                        # source.c:566:21
	#APP
	vlse32.v	v3, (a2), s7
	#NO_APP
	.loc	0 567 21                        # source.c:567:21
	#APP
	vmfle.vv	v30, v3, v1
	#NO_APP
	.loc	0 568 21                        # source.c:568:21
	#APP
	vmand.mm	v29, v31, v30
	#NO_APP
	.loc	0 569 21                        # source.c:569:21
	#APP
	vlse32.v	v4, (a4), s7
	#NO_APP
	.loc	0 570 21                        # source.c:570:21
	#APP
	vmfle.vv	v30, v4, v1
	#NO_APP
	.loc	0 571 21                        # source.c:571:21
	#APP
	vmand.mm	v28, v29, v30
	#NO_APP
	.loc	0 572 21                        # source.c:572:21
	#APP
	vmv.v.x	v5, s4
	#NO_APP
	.loc	0 573 21                        # source.c:573:21
	#APP
	vmfle.vv	v30, v3, v2
	#NO_APP
	.loc	0 574 21                        # source.c:574:21
	#APP
	vmfle.vv	v29, v4, v2
	#NO_APP
	.loc	0 575 21                        # source.c:575:21
	#APP
	vmand.mm	v27, v30, v29
	#NO_APP
	.loc	0 576 21                        # source.c:576:21
	#APP
	vmv.v.x	v6, s8
	#NO_APP
	.loc	0 577 21                        # source.c:577:21
	#APP
	vmfle.vv	v30, v4, v3
	#NO_APP
	.loc	0 578 21                        # source.c:578:21
	#APP
	vmv.v.x	v7, s5
	#NO_APP
	.loc	0 579 21                        # source.c:579:21
	#APP
	vmv.v.x	v8, s10
	#NO_APP
	.loc	0 580 21                        # source.c:580:21
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v9, v8, v7, v0
	#NO_APP
	.loc	0 581 21                        # source.c:581:21
	#APP
	vmmv.m	v0, v27
	vmerge.vvm	v7, v9, v6, v0
	#NO_APP
	.loc	0 582 21                        # source.c:582:21
	#APP
	vmmv.m	v0, v28
	vmerge.vvm	v6, v7, v5, v0
	#NO_APP
	.loc	0 583 21                        # source.c:583:21
	#APP
	vse32.v	v6, (t0)
	#NO_APP
	.loc	0 584 21                        # source.c:584:21
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v5, v2, v1, v0
	#NO_APP
	.loc	0 585 21                        # source.c:585:21
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v1, v4, v3, v0
	#NO_APP
	.loc	0 586 21                        # source.c:586:21
	#APP
	vmfle.vv	v31, v1, v5
	#NO_APP
	.loc	0 587 21                        # source.c:587:21
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v5, v0
	#NO_APP
	.loc	0 588 21                        # source.c:588:21
	#APP
	vse32.v	v2, (a7)
	#NO_APP
	.loc	0 525 23                        # source.c:525:23
	addi	a3, a3, 64
	addi	a6, a6, 128
	addi	t0, t0, 32
	addi	a7, a7, 32
	.loc	0 525 13 is_stmt 0              # source.c:525:13
	bne	a3, s1, .LBB0_52
# %bb.53:                               #   in Loop: Header=BB0_49 Depth=3
	.loc	0 489 35 is_stmt 1              # source.c:489:35
	addi	a5, a5, 1
	lui	a2, 16
	.loc	0 489 9 is_stmt 0               # source.c:489:9
	add	ra, ra, a2
	add	s9, s9, a2
	add	s2, s2, a2
	add	t6, t6, a2
	add	t5, t5, a2
	add	t4, t4, a2
	add	t3, t3, a2
	add	t2, t2, a2
	add	t1, t1, a2
	lui	a2, 4
	add	s3, s3, a2
	add	s6, s6, a2
	li	a2, 94
	ld	s0, 400(sp)                     # 8-byte Folded Reload
	bne	a5, a2, .LBB0_49
# %bb.54:                               #   in Loop: Header=BB0_48 Depth=2
	.loc	0 0 9                           # source.c:0:9
	ld	a0, 272(sp)                     # 8-byte Folded Reload
	.loc	0 487 49 is_stmt 1              # source.c:487:49
	addi	a0, a0, 1
	ld	a3, 280(sp)                     # 8-byte Folded Reload
	.loc	0 487 7 is_stmt 0               # source.c:487:7
	addi	a3, a3, 1024
	ld	s9, 288(sp)                     # 8-byte Folded Reload
	addi	s9, s9, 1024
	ld	s2, 296(sp)                     # 8-byte Folded Reload
	addi	s2, s2, 1024
	ld	t6, 304(sp)                     # 8-byte Folded Reload
	addi	t6, t6, 1024
	ld	t5, 312(sp)                     # 8-byte Folded Reload
	addi	t5, t5, 1024
	ld	t4, 320(sp)                     # 8-byte Folded Reload
	addi	t4, t4, 1024
	ld	t3, 328(sp)                     # 8-byte Folded Reload
	addi	t3, t3, 1024
	ld	t2, 336(sp)                     # 8-byte Folded Reload
	addi	t2, t2, 1024
	ld	t1, 344(sp)                     # 8-byte Folded Reload
	addi	t1, t1, 1024
	ld	s3, 352(sp)                     # 8-byte Folded Reload
	addi	s3, s3, 256
	ld	a2, 360(sp)                     # 8-byte Folded Reload
	addi	a2, a2, 256
	ld	s6, 392(sp)                     # 8-byte Folded Reload
	ld	ra, 248(sp)                     # 8-byte Folded Reload
	bne	a0, ra, .LBB0_48
# %bb.55:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 0 7                           # source.c:0:7
	ld	a2, 0(sp)                       # 8-byte Folded Reload
	.loc	0 155 30 is_stmt 1              # source.c:155:30
	addi	a2, a2, 1
	ld	t1, 240(sp)                     # 8-byte Folded Reload
	.loc	0 155 5 is_stmt 0               # source.c:155:5
	addi	t1, t1, 4
	addi	ra, ra, 4
	lui	a0, 1
	add	s11, s11, a0
	ld	t2, 24(sp)                      # 8-byte Folded Reload
	add	t2, t2, a0
	ld	s3, 16(sp)                      # 8-byte Folded Reload
	add	s3, s3, a0
	ld	a7, 8(sp)                       # 8-byte Folded Reload
	add	a7, a7, a0
	ld	t5, 40(sp)                      # 8-byte Folded Reload
	add	t5, t5, a0
	ld	a1, 80(sp)                      # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 80(sp)                      # 8-byte Folded Spill
	ld	a1, 72(sp)                      # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 72(sp)                      # 8-byte Folded Spill
	ld	a1, 64(sp)                      # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 64(sp)                      # 8-byte Folded Spill
	ld	a1, 56(sp)                      # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 56(sp)                      # 8-byte Folded Spill
	ld	t6, 32(sp)                      # 8-byte Folded Reload
	add	t6, t6, a0
	ld	a1, 216(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 216(sp)                     # 8-byte Folded Spill
	ld	a1, 208(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 208(sp)                     # 8-byte Folded Spill
	ld	a1, 200(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 200(sp)                     # 8-byte Folded Spill
	ld	a1, 192(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 192(sp)                     # 8-byte Folded Spill
	ld	a1, 184(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 184(sp)                     # 8-byte Folded Spill
	ld	a1, 176(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 176(sp)                     # 8-byte Folded Spill
	ld	a1, 48(sp)                      # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 48(sp)                      # 8-byte Folded Spill
	ld	a1, 232(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 1024
	sd	a1, 232(sp)                     # 8-byte Folded Spill
	ld	a1, 224(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 1024
	sd	a1, 224(sp)                     # 8-byte Folded Spill
	ld	a1, 120(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 120(sp)                     # 8-byte Folded Spill
	ld	a1, 112(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 112(sp)                     # 8-byte Folded Spill
	ld	a1, 104(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 104(sp)                     # 8-byte Folded Spill
	ld	a1, 168(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 168(sp)                     # 8-byte Folded Spill
	ld	a1, 160(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 160(sp)                     # 8-byte Folded Spill
	ld	a1, 152(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 152(sp)                     # 8-byte Folded Spill
	ld	a1, 144(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 144(sp)                     # 8-byte Folded Spill
	ld	a1, 136(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 136(sp)                     # 8-byte Folded Spill
	ld	a1, 128(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 128(sp)                     # 8-byte Folded Spill
	ld	a0, 96(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 1024
	sd	a0, 96(sp)                      # 8-byte Folded Spill
	ld	a0, 88(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 1024
	sd	a0, 88(sp)                      # 8-byte Folded Spill
	lui	a0, 16
	li	t0, 63
	li	a1, 16
	bne	a2, a1, .LBB0_11
	j	.LBB0_60
.LBB0_56:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 289 33 is_stmt 1              # source.c:289:33
	fmv.s	fa0, fa5
	sd	t3, 400(sp)                     # 8-byte Folded Spill
	sd	t4, 320(sp)                     # 8-byte Folded Spill
	sd	t0, 312(sp)                     # 8-byte Folded Spill
	call	sqrtf
.Ltmp1:
	.loc	0 0 33 is_stmt 0                # source.c:0:33
	ld	t0, 312(sp)                     # 8-byte Folded Reload
	ld	t4, 320(sp)                     # 8-byte Folded Reload
	ld	t3, 400(sp)                     # 8-byte Folded Reload
	ld	a5, 352(sp)                     # 8-byte Folded Reload
	ld	t1, 240(sp)                     # 8-byte Folded Reload
	ld	ra, 248(sp)                     # 8-byte Folded Reload
	j	.LBB0_32
.LBB0_57:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 289 33                        # source.c:289:33
	fmv.s	fa0, fa5
	sd	s0, 360(sp)                     # 8-byte Folded Spill
	mv	s0, t3
	sd	t4, 320(sp)                     # 8-byte Folded Spill
	sd	t0, 312(sp)                     # 8-byte Folded Spill
	call	sqrtf
.Ltmp2:
	.loc	0 0 33                          # source.c:0:33
	ld	t0, 312(sp)                     # 8-byte Folded Reload
	ld	a1, 344(sp)                     # 8-byte Folded Reload
	ld	t4, 320(sp)                     # 8-byte Folded Reload
	ld	t2, 368(sp)                     # 8-byte Folded Reload
	mv	t3, s0
	ld	s0, 360(sp)                     # 8-byte Folded Reload
	ld	a2, 400(sp)                     # 8-byte Folded Reload
	ld	t1, 240(sp)                     # 8-byte Folded Reload
	ld	ra, 248(sp)                     # 8-byte Folded Reload
	j	.LBB0_33
.LBB0_58:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 289 33                        # source.c:289:33
	fmv.s	fa0, fa5
	sd	s0, 360(sp)                     # 8-byte Folded Spill
	mv	s0, t3
	sd	t4, 320(sp)                     # 8-byte Folded Spill
	sd	a4, 304(sp)                     # 8-byte Folded Spill
	sd	t0, 312(sp)                     # 8-byte Folded Spill
	call	sqrtf
.Ltmp3:
	.loc	0 0 33                          # source.c:0:33
	ld	t0, 312(sp)                     # 8-byte Folded Reload
	ld	a4, 304(sp)                     # 8-byte Folded Reload
	ld	t4, 320(sp)                     # 8-byte Folded Reload
	ld	t2, 368(sp)                     # 8-byte Folded Reload
	mv	t3, s0
	ld	s0, 360(sp)                     # 8-byte Folded Reload
	ld	a2, 400(sp)                     # 8-byte Folded Reload
	ld	t1, 240(sp)                     # 8-byte Folded Reload
	ld	ra, 248(sp)                     # 8-byte Folded Reload
	j	.LBB0_34
.LBB0_59:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 289 33                        # source.c:289:33
	fmv.s	fa0, fa5
	mv	s1, t3
	sd	t4, 320(sp)                     # 8-byte Folded Spill
	mv	s3, t6
	sd	a4, 304(sp)                     # 8-byte Folded Spill
	sd	t0, 312(sp)                     # 8-byte Folded Spill
	call	sqrtf
.Ltmp4:
	.loc	0 0 33                          # source.c:0:33
	ld	t0, 312(sp)                     # 8-byte Folded Reload
	ld	a4, 304(sp)                     # 8-byte Folded Reload
	mv	t6, s3
	ld	t4, 320(sp)                     # 8-byte Folded Reload
	ld	t2, 368(sp)                     # 8-byte Folded Reload
	mv	t3, s1
	ld	a2, 400(sp)                     # 8-byte Folded Reload
	ld	t1, 240(sp)                     # 8-byte Folded Reload
	ld	ra, 248(sp)                     # 8-byte Folded Reload
	j	.LBB0_35
.LBB0_60:
	.loc	0 603 1 epilogue_begin is_stmt 1 # source.c:603:1
	ld	ra, 552(sp)                     # 8-byte Folded Reload
	ld	s0, 544(sp)                     # 8-byte Folded Reload
	ld	s1, 536(sp)                     # 8-byte Folded Reload
	ld	s2, 528(sp)                     # 8-byte Folded Reload
	ld	s3, 520(sp)                     # 8-byte Folded Reload
	ld	s4, 512(sp)                     # 8-byte Folded Reload
	ld	s5, 504(sp)                     # 8-byte Folded Reload
	ld	s6, 496(sp)                     # 8-byte Folded Reload
	ld	s7, 488(sp)                     # 8-byte Folded Reload
	ld	s8, 480(sp)                     # 8-byte Folded Reload
	ld	s9, 472(sp)                     # 8-byte Folded Reload
	ld	s10, 464(sp)                    # 8-byte Folded Reload
	ld	s11, 456(sp)                    # 8-byte Folded Reload
	fld	fs0, 448(sp)                    # 8-byte Folded Reload
	fld	fs1, 440(sp)                    # 8-byte Folded Reload
	fld	fs2, 432(sp)                    # 8-byte Folded Reload
	fld	fs3, 424(sp)                    # 8-byte Folded Reload
	fld	fs4, 416(sp)                    # 8-byte Folded Reload
	fld	fs5, 408(sp)                    # 8-byte Folded Reload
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
	.cfi_restore fs5
	addi	sp, sp, 560
	.cfi_def_cfa_offset 0
	ret
.Ltmp5:
.Lfunc_end0:
	.size	forward_relu_bn_pool, .Lfunc_end0-forward_relu_bn_pool
	.cfi_endproc
                                        # -- End function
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

	.type	O,@object                       # @O
	.section	.bss.O,"aw",@nobits
	.globl	O
	.p2align	2, 0x0
O:
	.zero	2097152
	.size	O, 2097152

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

	.globl	bias
.set bias, .L_MergedGlobals
	.size	bias, 256
	.globl	bn_sqsum
.set bn_sqsum, .L_MergedGlobals+256
	.size	bn_sqsum, 256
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
	.asciz	"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/fusion/four_variants_20261116/validation_simple_placement/NCHW_H2_simple" # string offset=114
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
	.addrsig_sym I
	.addrsig_sym O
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
