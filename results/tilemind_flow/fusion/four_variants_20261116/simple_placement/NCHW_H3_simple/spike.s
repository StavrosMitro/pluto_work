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
	.file	0 "/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/fusion/four_variants_20261116/validation_simple_placement/NCHW_H3_simple" "source.c" md5 0x5446b732719e2bf8d51498b0b3e21021
	.loc	0 27 0                          # source.c:27:0
	.cfi_sections .debug_frame
	.cfi_startproc
# %bb.0:
	addi	sp, sp, -304
	.cfi_def_cfa_offset 304
	sd	ra, 296(sp)                     # 8-byte Folded Spill
	sd	s0, 288(sp)                     # 8-byte Folded Spill
	sd	s1, 280(sp)                     # 8-byte Folded Spill
	sd	s2, 272(sp)                     # 8-byte Folded Spill
	sd	s3, 264(sp)                     # 8-byte Folded Spill
	sd	s4, 256(sp)                     # 8-byte Folded Spill
	sd	s5, 248(sp)                     # 8-byte Folded Spill
	sd	s6, 240(sp)                     # 8-byte Folded Spill
	sd	s7, 232(sp)                     # 8-byte Folded Spill
	sd	s8, 224(sp)                     # 8-byte Folded Spill
	sd	s9, 216(sp)                     # 8-byte Folded Spill
	sd	s10, 208(sp)                    # 8-byte Folded Spill
	sd	s11, 200(sp)                    # 8-byte Folded Spill
	fsd	fs0, 192(sp)                    # 8-byte Folded Spill
	fsd	fs1, 184(sp)                    # 8-byte Folded Spill
	fsd	fs2, 176(sp)                    # 8-byte Folded Spill
	fsd	fs3, 168(sp)                    # 8-byte Folded Spill
	fsd	fs4, 160(sp)                    # 8-byte Folded Spill
	fsd	fs5, 152(sp)                    # 8-byte Folded Spill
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
	li	s9, 72
.Lpcrel_hi3:
	auipc	a4, %pcrel_hi(O)
	fmv.w.x	fs0, zero
	addiw	s3, a0, 1024
	addi	ra, a1, %pcrel_lo(.Lpcrel_hi0)
	addi	a7, a2, %pcrel_lo(.Lpcrel_hi1)
	addi	s5, a3, %pcrel_lo(.Lpcrel_hi2)
	addi	t5, a4, %pcrel_lo(.Lpcrel_hi3)
	li	s10, 16
	li	s7, 64
	mv	t0, ra
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	.loc	0 0 9 is_stmt 0                 # source.c:0:9
	sd	s1, 128(sp)                     # 8-byte Folded Spill
	li	s4, 0
	sd	a5, 144(sp)                     # 8-byte Folded Spill
	.loc	0 76 11 is_stmt 1               # source.c:76:11
	mul	s11, a5, s0
	add	a6, s11, s3
	mv	t4, t0
	sd	t1, 136(sp)                     # 8-byte Folded Spill
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	.loc	0 0 11 is_stmt 0                # source.c:0:11
	li	a2, 0
	.loc	0 79 15 is_stmt 1               # source.c:79:15
	mul	a0, s4, s3
	slli	s6, t1, 16
	add	s11, a6, a0
	add	a3, t5, s6
	mv	t2, a7
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	.loc	0 0 15 is_stmt 0                # source.c:0:15
	li	a4, 0
	slli	a1, a2, 2
	add	a1, a1, s5
	mv	s8, t4
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_5 Depth 5
	.loc	0 90 61 is_stmt 1               # source.c:90:61
	flw	fa5, 0(a1)
	mul	a5, a4, s9
	.loc	0 90 21 is_stmt 0               # source.c:90:21
	#APP
	vfmv.v.f	v0, fa5
	#NO_APP
	.loc	0 90 61                         # source.c:90:61
	add	a5, a5, s11
	add	s0, ra, a5
	.loc	0 82 47 is_stmt 1               # source.c:82:47
	addi	t3, a4, 1
	mv	a5, t2
	mv	s1, s8
.LBB0_5:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        #         Parent Loop BB0_4 Depth=4
                                        # =>        This Inner Loop Header: Depth=5
	.loc	0 93 23                         # source.c:93:23
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	.loc	0 94 68                         # source.c:94:68
	flw	fa5, -16(a5)
	.loc	0 95 23                         # source.c:95:23
	addi	a0, s1, 72
	.loc	0 94 23                         # source.c:94:23
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	.loc	0 95 23                         # source.c:95:23
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	.loc	0 96 74                         # source.c:96:74
	flw	fa5, 64(s1)
	.loc	0 96 23 is_stmt 0               # source.c:96:23
	#APP
	vfslide1down.vf	v1, v1, fa5
	#NO_APP
	.loc	0 97 68 is_stmt 1               # source.c:97:68
	flw	fa5, -12(a5)
	.loc	0 97 23 is_stmt 0               # source.c:97:23
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	.loc	0 98 74 is_stmt 1               # source.c:98:74
	flw	fa5, 68(s1)
	.loc	0 98 23 is_stmt 0               # source.c:98:23
	#APP
	vfslide1down.vf	v1, v1, fa5
	#NO_APP
	.loc	0 99 68 is_stmt 1               # source.c:99:68
	flw	fa5, -8(a5)
	.loc	0 99 23 is_stmt 0               # source.c:99:23
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	.loc	0 100 68 is_stmt 1              # source.c:100:68
	flw	fa5, -4(a5)
	.loc	0 100 23 is_stmt 0              # source.c:100:23
	#APP
	vfmacc.vf	v0, fa5, v2
	#NO_APP
	.loc	0 101 23 is_stmt 1              # source.c:101:23
	addi	a0, s1, 144
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 102 74                        # source.c:102:74
	flw	fa5, 136(s1)
	.loc	0 102 23 is_stmt 0              # source.c:102:23
	#APP
	vfslide1down.vf	v2, v2, fa5
	#NO_APP
	.loc	0 103 68 is_stmt 1              # source.c:103:68
	flw	fa5, 0(a5)
	.loc	0 103 23 is_stmt 0              # source.c:103:23
	#APP
	vfmacc.vf	v0, fa5, v2
	#NO_APP
	.loc	0 104 74 is_stmt 1              # source.c:104:74
	flw	fa5, 140(s1)
	.loc	0 104 23 is_stmt 0              # source.c:104:23
	#APP
	vfslide1down.vf	v2, v2, fa5
	#NO_APP
	.loc	0 105 68 is_stmt 1              # source.c:105:68
	flw	fa5, 4(a5)
	.loc	0 105 23 is_stmt 0              # source.c:105:23
	#APP
	vfmacc.vf	v0, fa5, v2
	#NO_APP
	.loc	0 106 68 is_stmt 1              # source.c:106:68
	flw	fa5, 8(a5)
	.loc	0 106 23 is_stmt 0              # source.c:106:23
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	.loc	0 107 74 is_stmt 1              # source.c:107:74
	flw	fa5, 208(s1)
	.loc	0 107 23 is_stmt 0              # source.c:107:23
	#APP
	vfslide1down.vf	v1, v1, fa5
	#NO_APP
	.loc	0 108 68 is_stmt 1              # source.c:108:68
	flw	fa5, 12(a5)
	.loc	0 108 23 is_stmt 0              # source.c:108:23
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	.loc	0 109 74 is_stmt 1              # source.c:109:74
	flw	fa5, 212(s1)
	.loc	0 109 23 is_stmt 0              # source.c:109:23
	#APP
	vfslide1down.vf	v1, v1, fa5
	#NO_APP
	.loc	0 110 68 is_stmt 1              # source.c:110:68
	flw	fa5, 16(a5)
	.loc	0 110 23 is_stmt 0              # source.c:110:23
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	.loc	0 91 39 is_stmt 1               # source.c:91:39
	addi	s1, s1, 1296
	addi	a5, a5, 36
	.loc	0 91 21 is_stmt 0               # source.c:91:21
	bne	s1, s0, .LBB0_5
# %bb.6:                                #   in Loop: Header=BB0_4 Depth=4
	.loc	0 113 63 is_stmt 1              # source.c:113:63
	slli	a0, a2, 10
	slli	a4, a4, 6
.Lpcrel_hi4:
	.loc	0 115 63                        # source.c:115:63
	auipc	a5, %pcrel_hi(R)
	.loc	0 113 63                        # source.c:113:63
	add	s0, a3, a0
	.loc	0 115 63                        # source.c:115:63
	addi	s2, a5, %pcrel_lo(.Lpcrel_hi4)
	add	a0, a0, a4
	.loc	0 113 63                        # source.c:113:63
	add	a4, a4, s0
	.loc	0 115 63                        # source.c:115:63
	add	a5, s2, s6
	.loc	0 113 21                        # source.c:113:21
	#APP
	vse32.v	v0, (a4)
	#NO_APP
	.loc	0 114 21                        # source.c:114:21
	#APP
	vfmax.vf	v0, v0, fs0
	#NO_APP
	.loc	0 115 63                        # source.c:115:63
	add	a0, a0, a5
	.loc	0 115 21 is_stmt 0              # source.c:115:21
	#APP
	vse32.v	v0, (a0)
	#NO_APP
	.loc	0 82 19 is_stmt 1               # source.c:82:19
	addi	s8, s8, 72
	mv	a4, t3
	bne	t3, s10, .LBB0_4
# %bb.7:                                #   in Loop: Header=BB0_3 Depth=3
	.loc	0 79 43                         # source.c:79:43
	addi	a2, a2, 1
	.loc	0 79 15 is_stmt 0               # source.c:79:15
	addi	a0, t2, 2047
	addi	t2, a0, 257
	bne	a2, s7, .LBB0_3
# %bb.8:                                #   in Loop: Header=BB0_2 Depth=2
	.loc	0 76 56 is_stmt 1               # source.c:76:56
	addi	t1, t1, 1
	.loc	0 76 11 is_stmt 0               # source.c:76:11
	add	t4, t4, s3
	addi	s4, s4, 1
	bne	t1, t6, .LBB0_2
# %bb.9:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 11                          # source.c:0:11
	ld	s1, 128(sp)                     # 8-byte Folded Reload
	.loc	0 73 25 is_stmt 1               # source.c:73:25
	addiw	s1, s1, 1
	ld	t1, 136(sp)                     # 8-byte Folded Reload
	.loc	0 73 7 is_stmt 0                # source.c:73:7
	addi	t1, t1, 8
	addi	t6, t6, 8
	lui	s0, 162
	add	t0, t0, s0
	ld	a5, 144(sp)                     # 8-byte Folded Reload
	addi	a5, a5, 1
	li	a0, 4
	bne	s1, a0, .LBB0_1
# %bb.10:
	.loc	0 0 7                           # source.c:0:7
	li	t0, 0
	li	t2, 0
	lui	s9, 16
.Lpcrel_hi5:
	auipc	a0, %pcrel_hi(Xnorm)
.Lpcrel_hi6:
	auipc	a1, %pcrel_hi(Y)
	addi	s6, s5, 768
	addi	a7, s2, 4
	addi	t1, s2, 64
.Lpcrel_hi7:
	auipc	a2, %pcrel_hi(.L_MergedGlobals.1)
.Lpcrel_hi8:
	auipc	a3, %pcrel_hi(bn_invstd)
	lui	a4, 233472
	li	s10, 63
	lui	a5, 260096
	li	s0, 32
	li	s11, 94
	add	t3, s2, s9
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi5)
	addi	ra, a1, %pcrel_lo(.Lpcrel_hi6)
	addi	s8, a2, %pcrel_lo(.Lpcrel_hi7)
	addi	s7, a3, %pcrel_lo(.Lpcrel_hi8)
	fmv.w.x	fs1, a4
	fmv.w.x	fs2, a5
	add	t4, a0, s9
	add	t5, ra, s9
	addi	t6, a0, 4
	addi	a1, ra, 4
	sd	a1, 144(sp)                     # 8-byte Folded Spill
	sd	a0, 24(sp)                      # 8-byte Folded Spill
	addi	a0, a0, 64
	sd	a0, 136(sp)                     # 8-byte Folded Spill
	addi	a0, ra, 64
	sd	a0, 128(sp)                     # 8-byte Folded Spill
	li	s4, 8
	sd	ra, 32(sp)                      # 8-byte Folded Spill
.LBB0_11:                               # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_12 Depth 2
                                        #       Child Loop BB0_13 Depth 3
                                        #     Child Loop BB0_16 Depth 2
                                        #       Child Loop BB0_17 Depth 3
                                        #         Child Loop BB0_18 Depth 4
                                        #     Child Loop BB0_30 Depth 2
                                        #     Child Loop BB0_32 Depth 2
                                        #       Child Loop BB0_33 Depth 3
                                        #     Child Loop BB0_36 Depth 2
                                        #       Child Loop BB0_37 Depth 3
                                        #         Child Loop BB0_38 Depth 4
	.loc	0 159 11 is_stmt 1              # source.c:159:11
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	.loc	0 162 55                        # source.c:162:55
	slli	a0, t0, 5
	.loc	0 161 13                        # source.c:161:13
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	.loc	0 162 55                        # source.c:162:55
	add	a0, a0, s5
	addi	a6, a0, 256
	.loc	0 162 13 is_stmt 0              # source.c:162:13
	#APP
	vse32.v	v1, (a6)
	#NO_APP
	.loc	0 172 13 is_stmt 1              # source.c:172:13
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	.loc	0 173 55                        # source.c:173:55
	addi	a1, a0, 512
	.loc	0 173 13 is_stmt 0              # source.c:173:13
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	.loc	0 181 11 is_stmt 1              # source.c:181:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 156 16                        # source.c:156:16
	slli	s3, t0, 3
	mv	a0, s2
	mv	a3, t2
.LBB0_12:                               #   Parent Loop BB0_11 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_13 Depth 3
	.loc	0 189 51                        # source.c:189:51
	slli	a4, a3, 2
	add	a4, a4, s5
	flw	fa5, 512(a4)
	.loc	0 189 11 is_stmt 0              # source.c:189:11
	#APP
	vfmv.s.f	v0, fa5
	#NO_APP
	li	a5, 32
	mv	a2, a0
.LBB0_13:                               #   Parent Loop BB0_11 Depth=1
                                        #     Parent Loop BB0_12 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 196 17 is_stmt 1              # source.c:196:17
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	s1, a2, 64
	.loc	0 197 17                        # source.c:197:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 196 17                        # source.c:196:17
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a2, 128
	.loc	0 197 17                        # source.c:197:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 196 17                        # source.c:196:17
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a2, 192
	.loc	0 197 17                        # source.c:197:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 196 17                        # source.c:196:17
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a2, 256
	.loc	0 197 17                        # source.c:197:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 196 17                        # source.c:196:17
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a2, 320
	.loc	0 197 17                        # source.c:197:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 196 17                        # source.c:196:17
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a2, 384
	.loc	0 197 17                        # source.c:197:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 196 17                        # source.c:196:17
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a2, 448
	.loc	0 197 17                        # source.c:197:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 196 17                        # source.c:196:17
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a2, 512
	.loc	0 197 17                        # source.c:197:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 196 17                        # source.c:196:17
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a2, 576
	.loc	0 197 17                        # source.c:197:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 196 17                        # source.c:196:17
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a2, 640
	.loc	0 197 17                        # source.c:197:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 196 17                        # source.c:196:17
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a2, 704
	.loc	0 197 17                        # source.c:197:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 196 17                        # source.c:196:17
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a2, 768
	.loc	0 197 17                        # source.c:197:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 196 17                        # source.c:196:17
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a2, 832
	.loc	0 197 17                        # source.c:197:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 196 17                        # source.c:196:17
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a2, 896
	.loc	0 197 17                        # source.c:197:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 196 17                        # source.c:196:17
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	.loc	0 197 17                        # source.c:197:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 196 17                        # source.c:196:17
	addi	s1, a2, 960
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	.loc	0 197 17                        # source.c:197:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 190 27                        # source.c:190:27
	addi	a5, a5, -1
	add	a2, a2, s9
	.loc	0 190 11 is_stmt 0              # source.c:190:11
	bnez	a5, .LBB0_13
# %bb.14:                               #   in Loop: Header=BB0_12 Depth=2
	.loc	0 204 11 is_stmt 1              # source.c:204:11
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	.loc	0 182 40                        # source.c:182:40
	addi	a3, a3, 1
	.loc	0 204 11                        # source.c:204:11
	fsw	fa5, 512(a4)
	.loc	0 182 9                         # source.c:182:9
	addi	a0, a0, 1024
	bne	a3, s4, .LBB0_12
# %bb.15:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 212 11                        # source.c:212:11
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	.loc	0 217 55                        # source.c:217:55
	slli	a3, s3, 2
.Lpcrel_hi9:
	auipc	a0, %pcrel_hi(.LCPI0_0)
.Lpcrel_hi10:
	auipc	a2, %pcrel_hi(.LCPI0_1)
	.loc	0 214 13                        # source.c:214:13
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	sd	a3, 88(sp)                      # 8-byte Folded Spill
	.loc	0 217 55                        # source.c:217:55
	add	a3, a3, s5
	flw	fs4, %pcrel_lo(.Lpcrel_hi9)(a0)
	flw	fs3, %pcrel_lo(.Lpcrel_hi10)(a2)
	.loc	0 215 13                        # source.c:215:13
	#APP
	vfmv.v.f	v2, fs1
	#NO_APP
	.loc	0 217 55                        # source.c:217:55
	addi	a1, a3, 768
	.loc	0 216 13                        # source.c:216:13
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 217 13                        # source.c:217:13
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	.loc	0 227 13                        # source.c:227:13
	#APP
	vfmv.v.f	v1, fs4
	#NO_APP
	sd	a3, 48(sp)                      # 8-byte Folded Spill
	.loc	0 228 55                        # source.c:228:55
	addi	a0, a3, 1024
	.loc	0 228 13 is_stmt 0              # source.c:228:13
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	.loc	0 229 13 is_stmt 1              # source.c:229:13
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 230 13                        # source.c:230:13
	#APP
	vfmv.v.f	v1, fs3
	#NO_APP
	sd	a1, 40(sp)                      # 8-byte Folded Spill
	.loc	0 231 13                        # source.c:231:13
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	.loc	0 232 13                        # source.c:232:13
	#APP
	vfmul.vv	v4, v1, v2
	#NO_APP
	.loc	0 233 13                        # source.c:233:13
	#APP
	vfadd.vv	v1, v3, v4
	#NO_APP
	.loc	0 234 13                        # source.c:234:13
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	.loc	0 242 11                        # source.c:242:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	mv	s1, s2
	mv	a1, t2
.LBB0_16:                               #   Parent Loop BB0_11 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_17 Depth 3
                                        #         Child Loop BB0_18 Depth 4
	.loc	0 250 51                        # source.c:250:51
	slli	a2, a1, 2
	add	a2, a2, s5
	flw	fa5, 256(a2)
	.loc	0 250 11 is_stmt 0              # source.c:250:11
	#APP
	vfmv.s.f	v0, fa5
	#NO_APP
	li	a3, 31
	mv	a0, s1
.LBB0_17:                               #   Parent Loop BB0_11 Depth=1
                                        #     Parent Loop BB0_16 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_18 Depth 4
	.loc	0 0 11                          # source.c:0:11
	li	a5, 16
	mv	a4, a0
.LBB0_18:                               #   Parent Loop BB0_11 Depth=1
                                        #     Parent Loop BB0_16 Depth=2
                                        #       Parent Loop BB0_17 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 257 17 is_stmt 1              # source.c:257:17
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 258 61                        # source.c:258:61
	flw	fa5, 768(a2)
	.loc	0 258 17 is_stmt 0              # source.c:258:17
	#APP
	vfsub.vf	v3, v1, fa5
	#NO_APP
	.loc	0 259 17 is_stmt 1              # source.c:259:17
	#APP
	vfmul.vv	v3, v3, v3
	#NO_APP
	.loc	0 260 17                        # source.c:260:17
	#APP
	vfredosum.vs	v0, v3, v0
	#NO_APP
	.loc	0 253 30                        # source.c:253:30
	addi	a5, a5, -1
	addi	a4, a4, 64
	.loc	0 253 13 is_stmt 0              # source.c:253:13
	bnez	a5, .LBB0_18
# %bb.19:                               #   in Loop: Header=BB0_17 Depth=3
	.loc	0 251 37 is_stmt 1              # source.c:251:37
	addi	a3, a3, 1
	.loc	0 251 11 is_stmt 0              # source.c:251:11
	add	a0, a0, s9
	bne	a3, s10, .LBB0_17
# %bb.20:                               #   in Loop: Header=BB0_16 Depth=2
	.loc	0 267 11 is_stmt 1              # source.c:267:11
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	.loc	0 243 40                        # source.c:243:40
	addi	a1, a1, 1
	.loc	0 267 11                        # source.c:267:11
	fsw	fa5, 256(a2)
	.loc	0 243 9                         # source.c:243:9
	addi	s1, s1, 1024
	bne	a1, s4, .LBB0_16
# %bb.21:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 0 9 is_stmt 0                 # source.c:0:9
	sd	s3, 56(sp)                      # 8-byte Folded Spill
	sd	t0, 64(sp)                      # 8-byte Folded Spill
	.loc	0 275 11 is_stmt 1              # source.c:275:11
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	.loc	0 280 55                        # source.c:280:55
	addi	a0, s5, 1280
	.loc	0 287 41                        # source.c:287:41
	slli	s1, t2, 2
	.loc	0 277 13                        # source.c:277:13
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	a5, 88(sp)                      # 8-byte Folded Reload
	.loc	0 280 55                        # source.c:280:55
	add	t0, a0, a5
	.loc	0 287 41                        # source.c:287:41
	add	a0, a0, s1
	.loc	0 278 13                        # source.c:278:13
	#APP
	vfmv.v.f	v2, fs1
	#NO_APP
	.loc	0 279 13                        # source.c:279:13
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 280 13                        # source.c:280:13
	#APP
	vse32.v	v3, (t0)
	#NO_APP
	.loc	0 287 41                        # source.c:287:41
	flw	fa5, 0(a0)
.Lpcrel_hi11:
	auipc	a0, %pcrel_hi(.LCPI0_2)
	fld	fs5, %pcrel_lo(.Lpcrel_hi11)(a0)
	fcvt.d.s	fa5, fa5
	.loc	0 287 52 is_stmt 0              # source.c:287:52
	fadd.d	fa5, fa5, fs5
	.loc	0 287 41                        # source.c:287:41
	fcvt.s.d	fa5, fa5
	.loc	0 287 35                        # source.c:287:35
	fsqrt.s	fa0, fa5
	.loc	0 287 33                        # source.c:287:33
	feq.s	a0, fa0, fa0
	sd	t6, 96(sp)                      # 8-byte Folded Spill
	sd	t2, 72(sp)                      # 8-byte Folded Spill
	sd	a7, 120(sp)                     # 8-byte Folded Spill
	sd	t4, 112(sp)                     # 8-byte Folded Spill
	sd	t5, 104(sp)                     # 8-byte Folded Spill
	beqz	a0, .LBB0_42
.LBB0_22:                               #   in Loop: Header=BB0_11 Depth=1
	fdiv.s	fa4, fs2, fa0
	.loc	0 287 41                        # source.c:287:41
	add	a2, s5, s1
	flw	fa5, 1284(a2)
.Lpcrel_hi12:
	.loc	0 287 9                         # source.c:287:9
	auipc	a0, %pcrel_hi(bn_invstd)
	addi	s3, a0, %pcrel_lo(.Lpcrel_hi12)
	add	s1, s1, s3
	.loc	0 287 41                        # source.c:287:41
	fcvt.d.s	fa5, fa5
	.loc	0 287 52                        # source.c:287:52
	fadd.d	fa5, fa5, fs5
	.loc	0 287 41                        # source.c:287:41
	fcvt.s.d	fa5, fa5
	.loc	0 287 35                        # source.c:287:35
	fsqrt.s	fa0, fa5
	.loc	0 287 33                        # source.c:287:33
	feq.s	a0, fa0, fa0
	.loc	0 287 26                        # source.c:287:26
	fsw	fa4, 0(s1)
	sd	t1, 80(sp)                      # 8-byte Folded Spill
	.loc	0 287 33                        # source.c:287:33
	beqz	a0, .LBB0_43
.LBB0_23:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a0, t2, 1
	.loc	0 287 41                        # source.c:287:41
	flw	fa5, 1288(a2)
	.loc	0 287 33                        # source.c:287:33
	fdiv.s	fa4, fs2, fa0
	.loc	0 287 9                         # source.c:287:9
	slli	a0, a0, 2
	add	a0, a0, s3
	.loc	0 287 41                        # source.c:287:41
	fcvt.d.s	fa5, fa5
	.loc	0 287 52                        # source.c:287:52
	fadd.d	fa5, fa5, fs5
	.loc	0 287 41                        # source.c:287:41
	fcvt.s.d	fa5, fa5
	.loc	0 287 35                        # source.c:287:35
	fsqrt.s	fa0, fa5
	.loc	0 287 33                        # source.c:287:33
	feq.s	a1, fa0, fa0
	.loc	0 287 26                        # source.c:287:26
	fsw	fa4, 0(a0)
	.loc	0 287 33                        # source.c:287:33
	beqz	a1, .LBB0_44
.LBB0_24:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a0, t2, 2
	.loc	0 287 41                        # source.c:287:41
	flw	fa5, 1292(a2)
	.loc	0 287 33                        # source.c:287:33
	fdiv.s	fa4, fs2, fa0
	.loc	0 287 9                         # source.c:287:9
	slli	a0, a0, 2
	add	a0, a0, s3
	.loc	0 287 41                        # source.c:287:41
	fcvt.d.s	fa5, fa5
	.loc	0 287 52                        # source.c:287:52
	fadd.d	fa5, fa5, fs5
	.loc	0 287 41                        # source.c:287:41
	fcvt.s.d	fa5, fa5
	.loc	0 287 35                        # source.c:287:35
	fsqrt.s	fa0, fa5
	.loc	0 287 33                        # source.c:287:33
	feq.s	a1, fa0, fa0
	.loc	0 287 26                        # source.c:287:26
	fsw	fa4, 0(a0)
	.loc	0 287 33                        # source.c:287:33
	beqz	a1, .LBB0_45
.LBB0_25:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a0, t2, 3
	.loc	0 287 41                        # source.c:287:41
	flw	fa5, 1296(a2)
	.loc	0 287 33                        # source.c:287:33
	fdiv.s	fa4, fs2, fa0
	.loc	0 287 9                         # source.c:287:9
	slli	a0, a0, 2
	add	a0, a0, s3
	.loc	0 287 41                        # source.c:287:41
	fcvt.d.s	fa5, fa5
	.loc	0 287 52                        # source.c:287:52
	fadd.d	fa5, fa5, fs5
	.loc	0 287 41                        # source.c:287:41
	fcvt.s.d	fa5, fa5
	.loc	0 287 35                        # source.c:287:35
	fsqrt.s	fa0, fa5
	.loc	0 287 33                        # source.c:287:33
	feq.s	a1, fa0, fa0
	.loc	0 287 26                        # source.c:287:26
	fsw	fa4, 0(a0)
	.loc	0 287 33                        # source.c:287:33
	beqz	a1, .LBB0_46
.LBB0_26:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a0, t2, 4
	.loc	0 287 41                        # source.c:287:41
	flw	fa5, 1300(a2)
	.loc	0 287 33                        # source.c:287:33
	fdiv.s	fa4, fs2, fa0
	.loc	0 287 9                         # source.c:287:9
	slli	a0, a0, 2
	add	a0, a0, s3
	.loc	0 287 41                        # source.c:287:41
	fcvt.d.s	fa5, fa5
	.loc	0 287 52                        # source.c:287:52
	fadd.d	fa5, fa5, fs5
	.loc	0 287 41                        # source.c:287:41
	fcvt.s.d	fa5, fa5
	.loc	0 287 35                        # source.c:287:35
	fsqrt.s	fa0, fa5
	.loc	0 287 33                        # source.c:287:33
	feq.s	a1, fa0, fa0
	.loc	0 287 26                        # source.c:287:26
	fsw	fa4, 0(a0)
	.loc	0 287 33                        # source.c:287:33
	beqz	a1, .LBB0_47
.LBB0_27:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a0, t2, 5
	.loc	0 287 41                        # source.c:287:41
	flw	fa5, 1304(a2)
	.loc	0 287 33                        # source.c:287:33
	fdiv.s	fa4, fs2, fa0
	.loc	0 287 9                         # source.c:287:9
	slli	a0, a0, 2
	add	a0, a0, s3
	.loc	0 287 41                        # source.c:287:41
	fcvt.d.s	fa5, fa5
	.loc	0 287 52                        # source.c:287:52
	fadd.d	fa5, fa5, fs5
	.loc	0 287 41                        # source.c:287:41
	fcvt.s.d	fa5, fa5
	.loc	0 287 35                        # source.c:287:35
	fsqrt.s	fa0, fa5
	.loc	0 287 33                        # source.c:287:33
	feq.s	a1, fa0, fa0
	.loc	0 287 26                        # source.c:287:26
	fsw	fa4, 0(a0)
	.loc	0 287 33                        # source.c:287:33
	beqz	a1, .LBB0_48
.LBB0_28:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a0, t2, 6
	.loc	0 287 41                        # source.c:287:41
	flw	fa5, 1308(a2)
	.loc	0 287 33                        # source.c:287:33
	fdiv.s	fa4, fs2, fa0
	.loc	0 287 9                         # source.c:287:9
	slli	a0, a0, 2
	add	a0, a0, s3
	.loc	0 287 41                        # source.c:287:41
	fcvt.d.s	fa5, fa5
	.loc	0 287 52                        # source.c:287:52
	fadd.d	fa5, fa5, fs5
	.loc	0 287 41                        # source.c:287:41
	fcvt.s.d	fa5, fa5
	.loc	0 287 35                        # source.c:287:35
	fsqrt.s	fa0, fa5
	.loc	0 287 33                        # source.c:287:33
	feq.s	a1, fa0, fa0
	.loc	0 287 26                        # source.c:287:26
	fsw	fa4, 0(a0)
	.loc	0 287 33                        # source.c:287:33
	beqz	a1, .LBB0_49
.LBB0_29:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 0 33                          # source.c:0:33
	li	a1, 0
	addi	a0, t2, 7
	.loc	0 287 33                        # source.c:287:33
	fdiv.s	fa5, fs2, fa0
	ld	a2, 56(sp)                      # 8-byte Folded Reload
	.loc	0 296 60 is_stmt 1              # source.c:296:60
	slli	a2, a2, 10
	.loc	0 287 9                         # source.c:287:9
	slli	a0, a0, 2
	add	a0, a0, s3
	.loc	0 287 26 is_stmt 0              # source.c:287:26
	fsw	fa5, 0(a0)
.Lpcrel_hi13:
	.loc	0 296 60 is_stmt 1              # source.c:296:60
	auipc	a0, %pcrel_hi(R)
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi13)
	add	a0, a0, a2
	.loc	0 294 11                        # source.c:294:11
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	li	a4, 1024
	.loc	0 296 13                        # source.c:296:13
	#APP
	vlse32.v	v1, (a0), a4
	#NO_APP
	ld	a0, 40(sp)                      # 8-byte Folded Reload
	.loc	0 297 13                        # source.c:297:13
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	.loc	0 299 55                        # source.c:299:55
	add	a0, s3, a5
	ld	a3, 48(sp)                      # 8-byte Folded Reload
	.loc	0 311 55                        # source.c:311:55
	addi	a3, a3, 1536
	.loc	0 298 13                        # source.c:298:13
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 299 13                        # source.c:299:13
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 24(sp)                      # 8-byte Folded Reload
	.loc	0 301 60                        # source.c:301:60
	add	a0, a0, a2
	.loc	0 300 13                        # source.c:300:13
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 301 13                        # source.c:301:13
	#APP
	vsse32.v	v2, (a0), a4
	#NO_APP
	.loc	0 311 13                        # source.c:311:13
	#APP
	vle32.v	v1, (a3)
	#NO_APP
.Lpcrel_hi14:
	.loc	0 314 55                        # source.c:314:55
	auipc	a3, %pcrel_hi(.L_MergedGlobals.1)
	.loc	0 312 13                        # source.c:312:13
	#APP
	vlse32.v	v2, (a0), a4
	#NO_APP
.Lpcrel_hi15:
	auipc	a0, %pcrel_hi(.LCPI0_3)
	.loc	0 314 55                        # source.c:314:55
	addi	a6, a3, %pcrel_lo(.Lpcrel_hi14)
	.loc	0 316 60                        # source.c:316:60
	add	a2, a2, ra
	.loc	0 314 55                        # source.c:314:55
	add	a3, a6, a5
	.loc	0 313 13                        # source.c:313:13
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 314 13                        # source.c:314:13
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 327 55                        # source.c:327:55
	addi	a3, a3, 256
	.loc	0 315 13                        # source.c:315:13
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 316 13                        # source.c:316:13
	#APP
	vsse32.v	v2, (a2), a4
	#NO_APP
	.loc	0 326 13                        # source.c:326:13
	#APP
	vfmv.v.f	v1, fs4
	#NO_APP
	.loc	0 327 13                        # source.c:327:13
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	flw	fa5, %pcrel_lo(.Lpcrel_hi15)(a0)
	.loc	0 328 13                        # source.c:328:13
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 329 13                        # source.c:329:13
	#APP
	vfmv.v.f	v1, fs3
	#NO_APP
	.loc	0 330 13                        # source.c:330:13
	#APP
	vle32.v	v2, (t0)
	#NO_APP
	.loc	0 331 13                        # source.c:331:13
	#APP
	vfmv.v.f	v4, fa5
	#NO_APP
	.loc	0 332 13                        # source.c:332:13
	#APP
	vfmul.vv	v5, v2, v4
	#NO_APP
	.loc	0 333 13                        # source.c:333:13
	#APP
	vfmul.vv	v2, v1, v5
	#NO_APP
	.loc	0 334 13                        # source.c:334:13
	#APP
	vfadd.vv	v1, v3, v2
	#NO_APP
	.loc	0 335 13                        # source.c:335:13
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	.loc	0 343 11                        # source.c:343:11
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	ld	a0, 144(sp)                     # 8-byte Folded Reload
	mv	a2, t6
	mv	a3, a7
.LBB0_30:                               #   Parent Loop BB0_11 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	.loc	0 351 17                        # source.c:351:17
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 352 65                        # source.c:352:65
	add	a4, s6, a1
	flw	fa5, 0(a4)
	.loc	0 354 65                        # source.c:354:65
	add	a5, s7, a1
	.loc	0 352 17                        # source.c:352:17
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 353 17                        # source.c:353:17
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 354 65                        # source.c:354:65
	flw	fa5, 0(a5)
	.loc	0 354 17 is_stmt 0              # source.c:354:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 355 17 is_stmt 1              # source.c:355:17
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 356 17                        # source.c:356:17
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	.loc	0 357 65                        # source.c:357:65
	flw	fa5, 768(a4)
	.loc	0 359 65                        # source.c:359:65
	add	a4, s8, a1
	.loc	0 357 17                        # source.c:357:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 358 17                        # source.c:358:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 359 65                        # source.c:359:65
	flw	fa5, 0(a4)
	.loc	0 359 17 is_stmt 0              # source.c:359:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 360 17 is_stmt 1              # source.c:360:17
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 361 17                        # source.c:361:17
	#APP
	vse32.v	v2, (a0)
	#NO_APP
	.loc	0 344 19                        # source.c:344:19
	addi	a1, a1, 4
	addi	a3, a3, 1024
	addi	a2, a2, 1024
	addi	a0, a0, 1024
	.loc	0 344 9 is_stmt 0               # source.c:344:9
	bne	a1, s0, .LBB0_30
# %bb.31:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 372 11 is_stmt 1              # source.c:372:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	ld	a7, 128(sp)                     # 8-byte Folded Reload
	ld	t0, 136(sp)                     # 8-byte Folded Reload
	mv	a3, t2
.LBB0_32:                               #   Parent Loop BB0_11 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_33 Depth 3
	.loc	0 0 11 is_stmt 0                # source.c:0:11
	slli	s1, a3, 2
	add	a4, s5, s1
	add	a5, s3, s1
	add	s1, s1, a6
	li	s0, 15
	mv	a0, a7
	mv	a1, t0
	mv	a2, t1
.LBB0_33:                               #   Parent Loop BB0_11 Depth=1
                                        #     Parent Loop BB0_32 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 383 21 is_stmt 1              # source.c:383:21
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 384 69                        # source.c:384:69
	flw	fa5, 768(a4)
	.loc	0 384 21 is_stmt 0              # source.c:384:21
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 385 21 is_stmt 1              # source.c:385:21
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 386 69                        # source.c:386:69
	flw	fa5, 0(a5)
	.loc	0 386 21 is_stmt 0              # source.c:386:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 387 21 is_stmt 1              # source.c:387:21
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 388 21                        # source.c:388:21
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	.loc	0 389 69                        # source.c:389:69
	flw	fa5, 1536(a4)
	.loc	0 389 21 is_stmt 0              # source.c:389:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 390 21 is_stmt 1              # source.c:390:21
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 391 69                        # source.c:391:69
	flw	fa5, 0(s1)
	.loc	0 391 21 is_stmt 0              # source.c:391:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 392 21 is_stmt 1              # source.c:392:21
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 393 21                        # source.c:393:21
	#APP
	vse32.v	v2, (a0)
	#NO_APP
	.loc	0 376 30                        # source.c:376:30
	addi	a2, a2, 64
	addi	a1, a1, 64
	addi	s0, s0, -1
	addi	a0, a0, 64
	.loc	0 376 13 is_stmt 0              # source.c:376:13
	bnez	s0, .LBB0_33
# %bb.34:                               #   in Loop: Header=BB0_32 Depth=2
	.loc	0 373 40 is_stmt 1              # source.c:373:40
	addi	a3, a3, 1
	.loc	0 373 9 is_stmt 0               # source.c:373:9
	addi	t1, t1, 1024
	addi	t0, t0, 1024
	addi	a7, a7, 1024
	bne	a3, s4, .LBB0_32
# %bb.35:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 407 11 is_stmt 1              # source.c:407:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	mv	a7, t5
	mv	t0, t4
	sd	t3, 88(sp)                      # 8-byte Folded Spill
	mv	t1, t3
.LBB0_36:                               #   Parent Loop BB0_11 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_37 Depth 3
                                        #         Child Loop BB0_38 Depth 4
	.loc	0 0 11 is_stmt 0                # source.c:0:11
	slli	t4, t2, 2
	add	t3, s3, t4
	add	a5, s5, t4
	add	a4, a6, t4
	li	a2, 63
	mv	t5, a7
	mv	t6, t0
	mv	ra, t1
.LBB0_37:                               #   Parent Loop BB0_11 Depth=1
                                        #     Parent Loop BB0_36 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_38 Depth 4
	.loc	0 413 40 is_stmt 1              # source.c:413:40
	flw	fa5, 0(t3)
	.loc	0 413 28 is_stmt 0              # source.c:413:28
	addi	a0, a2, -62
	.loc	0 413 15                        # source.c:413:15
	add	s1, s3, t4
	slli	a0, a0, 8
	add	s1, s1, a0
	.loc	0 413 38                        # source.c:413:38
	fsw	fa5, 0(s1)
	li	a0, 16
	mv	s0, t5
	mv	a3, t6
	mv	a1, ra
.LBB0_38:                               #   Parent Loop BB0_11 Depth=1
                                        #     Parent Loop BB0_36 Depth=2
                                        #       Parent Loop BB0_37 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 422 25 is_stmt 1              # source.c:422:25
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 423 73                        # source.c:423:73
	flw	fa5, 768(a5)
	.loc	0 423 25 is_stmt 0              # source.c:423:25
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 424 25 is_stmt 1              # source.c:424:25
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 425 73                        # source.c:425:73
	flw	fa5, 0(s1)
	.loc	0 425 25 is_stmt 0              # source.c:425:25
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 426 25 is_stmt 1              # source.c:426:25
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 427 25                        # source.c:427:25
	#APP
	vse32.v	v2, (a3)
	#NO_APP
	.loc	0 428 73                        # source.c:428:73
	flw	fa5, 1536(a5)
	.loc	0 428 25 is_stmt 0              # source.c:428:25
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 429 25 is_stmt 1              # source.c:429:25
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 430 73                        # source.c:430:73
	flw	fa5, 0(a4)
	.loc	0 430 25 is_stmt 0              # source.c:430:25
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 431 25 is_stmt 1              # source.c:431:25
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 432 25                        # source.c:432:25
	#APP
	vse32.v	v2, (s0)
	#NO_APP
	.loc	0 415 34                        # source.c:415:34
	addi	a1, a1, 64
	addi	a3, a3, 64
	addi	a0, a0, -1
	addi	s0, s0, 64
	.loc	0 415 17 is_stmt 0              # source.c:415:17
	bnez	a0, .LBB0_38
# %bb.39:                               #   in Loop: Header=BB0_37 Depth=3
	.loc	0 411 39 is_stmt 1              # source.c:411:39
	addi	a2, a2, 1
	.loc	0 411 13 is_stmt 0              # source.c:411:13
	add	ra, ra, s9
	add	t6, t6, s9
	add	t5, t5, s9
	bne	a2, s11, .LBB0_37
# %bb.40:                               #   in Loop: Header=BB0_36 Depth=2
	.loc	0 408 40 is_stmt 1              # source.c:408:40
	addi	t2, t2, 1
	.loc	0 408 9 is_stmt 0               # source.c:408:9
	addi	t1, t1, 1024
	addi	t0, t0, 1024
	addi	a7, a7, 1024
	bne	t2, s4, .LBB0_36
# %bb.41:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 0 9                           # source.c:0:9
	ld	t0, 64(sp)                      # 8-byte Folded Reload
	.loc	0 153 29 is_stmt 1              # source.c:153:29
	addi	t0, t0, 1
	ld	t2, 72(sp)                      # 8-byte Folded Reload
	.loc	0 153 5 is_stmt 0               # source.c:153:5
	addi	t2, t2, 8
	addi	s4, s4, 8
	lui	a0, 2
	add	s2, s2, a0
	addi	s8, s8, 32
	addi	s7, s7, 32
	addi	s6, s6, 32
	ld	a7, 120(sp)                     # 8-byte Folded Reload
	add	a7, a7, a0
	ld	t6, 96(sp)                      # 8-byte Folded Reload
	add	t6, t6, a0
	ld	a1, 144(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 144(sp)                     # 8-byte Folded Spill
	ld	t1, 80(sp)                      # 8-byte Folded Reload
	add	t1, t1, a0
	ld	a1, 136(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 136(sp)                     # 8-byte Folded Spill
	ld	a1, 128(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 128(sp)                     # 8-byte Folded Spill
	ld	t3, 88(sp)                      # 8-byte Folded Reload
	add	t3, t3, a0
	ld	t4, 112(sp)                     # 8-byte Folded Reload
	add	t4, t4, a0
	ld	t5, 104(sp)                     # 8-byte Folded Reload
	add	t5, t5, a0
	ld	ra, 32(sp)                      # 8-byte Folded Reload
	li	a0, 8
	li	s0, 32
	bne	t0, a0, .LBB0_11
	j	.LBB0_50
.LBB0_42:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 287 33 is_stmt 1              # source.c:287:33
	fmv.s	fa0, fa5
	mv	s3, t1
	mv	s0, t3
	sd	t0, 16(sp)                      # 8-byte Folded Spill
	call	sqrtf
.Ltmp1:
	.loc	0 0 33 is_stmt 0                # source.c:0:33
	ld	t0, 16(sp)                      # 8-byte Folded Reload
	ld	a5, 88(sp)                      # 8-byte Folded Reload
	ld	t6, 96(sp)                      # 8-byte Folded Reload
	ld	t5, 104(sp)                     # 8-byte Folded Reload
	ld	t4, 112(sp)                     # 8-byte Folded Reload
	mv	t3, s0
	li	s0, 32
	mv	t1, s3
	ld	a7, 120(sp)                     # 8-byte Folded Reload
	ld	t2, 72(sp)                      # 8-byte Folded Reload
	ld	ra, 32(sp)                      # 8-byte Folded Reload
	j	.LBB0_22
.LBB0_43:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 287 33                        # source.c:287:33
	fmv.s	fa0, fa5
	mv	s1, t2
	mv	s0, t3
	sd	t0, 16(sp)                      # 8-byte Folded Spill
	sd	a2, 8(sp)                       # 8-byte Folded Spill
	call	sqrtf
.Ltmp2:
	.loc	0 0 33                          # source.c:0:33
	ld	a2, 8(sp)                       # 8-byte Folded Reload
	ld	t0, 16(sp)                      # 8-byte Folded Reload
	ld	a5, 88(sp)                      # 8-byte Folded Reload
	ld	t6, 96(sp)                      # 8-byte Folded Reload
	ld	t5, 104(sp)                     # 8-byte Folded Reload
	ld	t4, 112(sp)                     # 8-byte Folded Reload
	mv	t3, s0
	li	s0, 32
	ld	t1, 80(sp)                      # 8-byte Folded Reload
	ld	a7, 120(sp)                     # 8-byte Folded Reload
	mv	t2, s1
	ld	ra, 32(sp)                      # 8-byte Folded Reload
	j	.LBB0_23
.LBB0_44:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 287 33                        # source.c:287:33
	fmv.s	fa0, fa5
	mv	s1, t2
	mv	s0, t3
	sd	t0, 16(sp)                      # 8-byte Folded Spill
	sd	a2, 8(sp)                       # 8-byte Folded Spill
	call	sqrtf
.Ltmp3:
	.loc	0 0 33                          # source.c:0:33
	ld	a2, 8(sp)                       # 8-byte Folded Reload
	ld	t0, 16(sp)                      # 8-byte Folded Reload
	ld	a5, 88(sp)                      # 8-byte Folded Reload
	ld	t6, 96(sp)                      # 8-byte Folded Reload
	ld	t5, 104(sp)                     # 8-byte Folded Reload
	ld	t4, 112(sp)                     # 8-byte Folded Reload
	mv	t3, s0
	li	s0, 32
	ld	t1, 80(sp)                      # 8-byte Folded Reload
	ld	a7, 120(sp)                     # 8-byte Folded Reload
	mv	t2, s1
	ld	ra, 32(sp)                      # 8-byte Folded Reload
	j	.LBB0_24
.LBB0_45:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 287 33                        # source.c:287:33
	fmv.s	fa0, fa5
	mv	s1, t2
	mv	s0, t3
	sd	t0, 16(sp)                      # 8-byte Folded Spill
	sd	a2, 8(sp)                       # 8-byte Folded Spill
	call	sqrtf
.Ltmp4:
	.loc	0 0 33                          # source.c:0:33
	ld	a2, 8(sp)                       # 8-byte Folded Reload
	ld	t0, 16(sp)                      # 8-byte Folded Reload
	ld	a5, 88(sp)                      # 8-byte Folded Reload
	ld	t6, 96(sp)                      # 8-byte Folded Reload
	ld	t5, 104(sp)                     # 8-byte Folded Reload
	ld	t4, 112(sp)                     # 8-byte Folded Reload
	mv	t3, s0
	li	s0, 32
	ld	t1, 80(sp)                      # 8-byte Folded Reload
	ld	a7, 120(sp)                     # 8-byte Folded Reload
	mv	t2, s1
	ld	ra, 32(sp)                      # 8-byte Folded Reload
	j	.LBB0_25
.LBB0_46:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 287 33                        # source.c:287:33
	fmv.s	fa0, fa5
	mv	s1, t2
	mv	s0, t3
	sd	t0, 16(sp)                      # 8-byte Folded Spill
	sd	a2, 8(sp)                       # 8-byte Folded Spill
	call	sqrtf
.Ltmp5:
	.loc	0 0 33                          # source.c:0:33
	ld	a2, 8(sp)                       # 8-byte Folded Reload
	ld	t0, 16(sp)                      # 8-byte Folded Reload
	ld	a5, 88(sp)                      # 8-byte Folded Reload
	ld	t6, 96(sp)                      # 8-byte Folded Reload
	ld	t5, 104(sp)                     # 8-byte Folded Reload
	ld	t4, 112(sp)                     # 8-byte Folded Reload
	mv	t3, s0
	li	s0, 32
	ld	t1, 80(sp)                      # 8-byte Folded Reload
	ld	a7, 120(sp)                     # 8-byte Folded Reload
	mv	t2, s1
	ld	ra, 32(sp)                      # 8-byte Folded Reload
	j	.LBB0_26
.LBB0_47:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 287 33                        # source.c:287:33
	fmv.s	fa0, fa5
	mv	s1, t2
	mv	s0, t3
	sd	t0, 16(sp)                      # 8-byte Folded Spill
	sd	a2, 8(sp)                       # 8-byte Folded Spill
	call	sqrtf
.Ltmp6:
	.loc	0 0 33                          # source.c:0:33
	ld	a2, 8(sp)                       # 8-byte Folded Reload
	ld	t0, 16(sp)                      # 8-byte Folded Reload
	ld	a5, 88(sp)                      # 8-byte Folded Reload
	ld	t6, 96(sp)                      # 8-byte Folded Reload
	ld	t5, 104(sp)                     # 8-byte Folded Reload
	ld	t4, 112(sp)                     # 8-byte Folded Reload
	mv	t3, s0
	li	s0, 32
	ld	t1, 80(sp)                      # 8-byte Folded Reload
	ld	a7, 120(sp)                     # 8-byte Folded Reload
	mv	t2, s1
	ld	ra, 32(sp)                      # 8-byte Folded Reload
	j	.LBB0_27
.LBB0_48:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 287 33                        # source.c:287:33
	fmv.s	fa0, fa5
	mv	s1, t2
	mv	s0, t3
	sd	t0, 16(sp)                      # 8-byte Folded Spill
	sd	a2, 8(sp)                       # 8-byte Folded Spill
	call	sqrtf
.Ltmp7:
	.loc	0 0 33                          # source.c:0:33
	ld	a2, 8(sp)                       # 8-byte Folded Reload
	ld	t0, 16(sp)                      # 8-byte Folded Reload
	ld	a5, 88(sp)                      # 8-byte Folded Reload
	ld	t6, 96(sp)                      # 8-byte Folded Reload
	ld	t5, 104(sp)                     # 8-byte Folded Reload
	ld	t4, 112(sp)                     # 8-byte Folded Reload
	mv	t3, s0
	li	s0, 32
	ld	t1, 80(sp)                      # 8-byte Folded Reload
	ld	a7, 120(sp)                     # 8-byte Folded Reload
	mv	t2, s1
	ld	ra, 32(sp)                      # 8-byte Folded Reload
	j	.LBB0_28
.LBB0_49:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 287 33                        # source.c:287:33
	fmv.s	fa0, fa5
	mv	s1, t1
	mv	s0, t3
	sd	t0, 16(sp)                      # 8-byte Folded Spill
	call	sqrtf
.Ltmp8:
	.loc	0 0 33                          # source.c:0:33
	ld	t0, 16(sp)                      # 8-byte Folded Reload
	ld	a5, 88(sp)                      # 8-byte Folded Reload
	ld	t6, 96(sp)                      # 8-byte Folded Reload
	ld	t5, 104(sp)                     # 8-byte Folded Reload
	ld	t4, 112(sp)                     # 8-byte Folded Reload
	mv	t3, s0
	li	s0, 32
	mv	t1, s1
	ld	a7, 120(sp)                     # 8-byte Folded Reload
	ld	t2, 72(sp)                      # 8-byte Folded Reload
	ld	ra, 32(sp)                      # 8-byte Folded Reload
	j	.LBB0_29
.LBB0_50:
	li	a0, 0
	.loc	0 477 9 is_stmt 1               # source.c:477:9
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
.Lpcrel_hi16:
	auipc	a2, %pcrel_hi(P)
.Lpcrel_hi17:
	auipc	a3, %pcrel_hi(PoolIdx)
	li	a1, 8
	li	s3, 2
	li	s4, 1
	li	s5, 3
	li	s6, 1024
	li	t4, 64
	addi	a6, a2, %pcrel_lo(.Lpcrel_hi16)
	addi	t2, a3, %pcrel_lo(.Lpcrel_hi17)
	lui	a7, 16
	lui	t0, 4
	li	t1, 32
	li	t3, 0
.LBB0_51:                               # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_52 Depth 2
                                        #       Child Loop BB0_53 Depth 3
	.loc	0 0 9 is_stmt 0                 # source.c:0:9
	li	t5, 0
	mv	t6, t2
	mv	s2, a6
	mv	s1, ra
.LBB0_52:                               #   Parent Loop BB0_51 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_53 Depth 3
	li	a4, 0
	mv	a2, t6
	mv	a3, s2
.LBB0_53:                               #   Parent Loop BB0_51 Depth=1
                                        #     Parent Loop BB0_52 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 494 27 is_stmt 1              # source.c:494:27
	add	s0, s1, a4
	#APP
	vlse32.v	v1, (s0), a1
	#NO_APP
	.loc	0 495 27                        # source.c:495:27
	addi	a5, s0, 64
	#APP
	vlse32.v	v2, (a5), a1
	#NO_APP
	.loc	0 498 27                        # source.c:498:27
	addi	a5, s0, 4
	.loc	0 496 27                        # source.c:496:27
	#APP
	vmfle.vv	v31, v2, v1
	#NO_APP
	.loc	0 497 27                        # source.c:497:27
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v2, v1, v0
	#NO_APP
	.loc	0 498 27                        # source.c:498:27
	#APP
	vlse32.v	v4, (a5), a1
	#NO_APP
	.loc	0 499 27                        # source.c:499:27
	addi	a5, s0, 68
	#APP
	vlse32.v	v5, (a5), a1
	#NO_APP
	.loc	0 500 27                        # source.c:500:27
	#APP
	vmfle.vv	v30, v5, v4
	#NO_APP
	.loc	0 501 27                        # source.c:501:27
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v6, v5, v4, v0
	#NO_APP
	.loc	0 502 27                        # source.c:502:27
	#APP
	vmfle.vv	v29, v6, v3
	#NO_APP
	.loc	0 503 27                        # source.c:503:27
	#APP
	vmmv.m	v0, v29
	vmerge.vvm	v7, v6, v3, v0
	#NO_APP
	.loc	0 504 27                        # source.c:504:27
	#APP
	vse32.v	v7, (a3)
	#NO_APP
	.loc	0 505 27                        # source.c:505:27
	#APP
	vmfle.vv	v29, v4, v1
	#NO_APP
	.loc	0 506 27                        # source.c:506:27
	#APP
	vmand.mm	v28, v31, v29
	#NO_APP
	.loc	0 507 27                        # source.c:507:27
	#APP
	vmfle.vv	v31, v5, v1
	#NO_APP
	.loc	0 508 27                        # source.c:508:27
	#APP
	vmand.mm	v29, v28, v31
	#NO_APP
	.loc	0 509 27                        # source.c:509:27
	#APP
	vmv.v.x	v1, a0
	#NO_APP
	.loc	0 510 27                        # source.c:510:27
	#APP
	vmfle.vv	v31, v4, v2
	#NO_APP
	.loc	0 511 27                        # source.c:511:27
	#APP
	vmfle.vv	v28, v5, v2
	#NO_APP
	.loc	0 512 27                        # source.c:512:27
	#APP
	vmand.mm	v27, v31, v28
	#NO_APP
	.loc	0 513 27                        # source.c:513:27
	#APP
	vmv.v.x	v2, s3
	#NO_APP
	.loc	0 514 27                        # source.c:514:27
	#APP
	vmv.v.x	v3, s4
	#NO_APP
	.loc	0 515 27                        # source.c:515:27
	#APP
	vmv.v.x	v4, s5
	#NO_APP
	.loc	0 516 27                        # source.c:516:27
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v5, v4, v3, v0
	#NO_APP
	.loc	0 517 27                        # source.c:517:27
	#APP
	vmmv.m	v0, v27
	vmerge.vvm	v3, v5, v2, v0
	#NO_APP
	.loc	0 518 27                        # source.c:518:27
	#APP
	vmmv.m	v0, v29
	vmerge.vvm	v2, v3, v1, v0
	#NO_APP
	.loc	0 519 27                        # source.c:519:27
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	.loc	0 487 37                        # source.c:487:37
	addi	a4, a4, 128
	addi	a3, a3, 32
	addi	a2, a2, 32
	.loc	0 487 19 is_stmt 0              # source.c:487:19
	bne	a4, s6, .LBB0_53
# %bb.54:                               #   in Loop: Header=BB0_52 Depth=2
	.loc	0 484 43 is_stmt 1              # source.c:484:43
	addi	t5, t5, 1
	.loc	0 484 15 is_stmt 0              # source.c:484:15
	addi	s1, s1, 1024
	addi	s2, s2, 256
	addi	t6, t6, 256
	bne	t5, t4, .LBB0_52
# %bb.55:                               #   in Loop: Header=BB0_51 Depth=1
	.loc	0 481 36 is_stmt 1              # source.c:481:36
	addi	t3, t3, 1
	.loc	0 481 11 is_stmt 0              # source.c:481:11
	add	ra, ra, a7
	add	a6, a6, t0
	add	t2, t2, t0
	bne	t3, t1, .LBB0_51
# %bb.56:
	.loc	0 0 11                          # source.c:0:11
	li	a0, 0
.Lpcrel_hi18:
	auipc	a2, %pcrel_hi(PoolIdx+16)
.Lpcrel_hi19:
	auipc	a3, %pcrel_hi(P+16)
.Lpcrel_hi20:
	auipc	s1, %pcrel_hi(Y)
	li	a1, 8
	li	s4, 2
	li	s5, 1
	li	s6, 3
	li	s7, 1024
	li	t5, 64
	lui	a7, 4
	lui	a6, 16
	addi	t0, a2, %pcrel_lo(.Lpcrel_hi18)
	addi	t1, a3, %pcrel_lo(.Lpcrel_hi19)
	addi	t3, s1, %pcrel_lo(.Lpcrel_hi20)
	li	t2, 32
	li	t4, 0
.LBB0_57:                               # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_58 Depth 2
                                        #       Child Loop BB0_59 Depth 3
	li	t6, 0
	mv	s1, t3
	mv	s2, t1
	mv	s3, t0
.LBB0_58:                               #   Parent Loop BB0_57 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_59 Depth 3
	li	a4, 0
	mv	a2, s2
	mv	a3, s3
.LBB0_59:                               #   Parent Loop BB0_57 Depth=1
                                        #     Parent Loop BB0_58 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 494 27 is_stmt 1              # source.c:494:27
	add	s0, s1, a4
	addi	a5, s0, 32
	#APP
	vlse32.v	v1, (a5), a1
	#NO_APP
	.loc	0 495 27                        # source.c:495:27
	addi	a5, s0, 96
	#APP
	vlse32.v	v2, (a5), a1
	#NO_APP
	.loc	0 498 27                        # source.c:498:27
	addi	a5, s0, 36
	.loc	0 496 27                        # source.c:496:27
	#APP
	vmfle.vv	v31, v2, v1
	#NO_APP
	.loc	0 497 27                        # source.c:497:27
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v2, v1, v0
	#NO_APP
	.loc	0 498 27                        # source.c:498:27
	#APP
	vlse32.v	v4, (a5), a1
	#NO_APP
	.loc	0 499 27                        # source.c:499:27
	addi	a5, s0, 100
	#APP
	vlse32.v	v5, (a5), a1
	#NO_APP
	.loc	0 500 27                        # source.c:500:27
	#APP
	vmfle.vv	v30, v5, v4
	#NO_APP
	.loc	0 501 27                        # source.c:501:27
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v6, v5, v4, v0
	#NO_APP
	.loc	0 502 27                        # source.c:502:27
	#APP
	vmfle.vv	v29, v6, v3
	#NO_APP
	.loc	0 503 27                        # source.c:503:27
	#APP
	vmmv.m	v0, v29
	vmerge.vvm	v7, v6, v3, v0
	#NO_APP
	.loc	0 504 27                        # source.c:504:27
	#APP
	vse32.v	v7, (a2)
	#NO_APP
	.loc	0 505 27                        # source.c:505:27
	#APP
	vmfle.vv	v29, v4, v1
	#NO_APP
	.loc	0 506 27                        # source.c:506:27
	#APP
	vmand.mm	v28, v31, v29
	#NO_APP
	.loc	0 507 27                        # source.c:507:27
	#APP
	vmfle.vv	v31, v5, v1
	#NO_APP
	.loc	0 508 27                        # source.c:508:27
	#APP
	vmand.mm	v29, v28, v31
	#NO_APP
	.loc	0 509 27                        # source.c:509:27
	#APP
	vmv.v.x	v1, a0
	#NO_APP
	.loc	0 510 27                        # source.c:510:27
	#APP
	vmfle.vv	v31, v4, v2
	#NO_APP
	.loc	0 511 27                        # source.c:511:27
	#APP
	vmfle.vv	v28, v5, v2
	#NO_APP
	.loc	0 512 27                        # source.c:512:27
	#APP
	vmand.mm	v27, v31, v28
	#NO_APP
	.loc	0 513 27                        # source.c:513:27
	#APP
	vmv.v.x	v2, s4
	#NO_APP
	.loc	0 514 27                        # source.c:514:27
	#APP
	vmv.v.x	v3, s5
	#NO_APP
	.loc	0 515 27                        # source.c:515:27
	#APP
	vmv.v.x	v4, s6
	#NO_APP
	.loc	0 516 27                        # source.c:516:27
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v5, v4, v3, v0
	#NO_APP
	.loc	0 517 27                        # source.c:517:27
	#APP
	vmmv.m	v0, v27
	vmerge.vvm	v3, v5, v2, v0
	#NO_APP
	.loc	0 518 27                        # source.c:518:27
	#APP
	vmmv.m	v0, v29
	vmerge.vvm	v2, v3, v1, v0
	#NO_APP
	.loc	0 519 27                        # source.c:519:27
	#APP
	vse32.v	v2, (a3)
	#NO_APP
	.loc	0 487 37                        # source.c:487:37
	addi	a4, a4, 128
	addi	a3, a3, 32
	addi	a2, a2, 32
	.loc	0 487 19 is_stmt 0              # source.c:487:19
	bne	a4, s7, .LBB0_59
# %bb.60:                               #   in Loop: Header=BB0_58 Depth=2
	.loc	0 484 43 is_stmt 1              # source.c:484:43
	addi	t6, t6, 1
	.loc	0 484 15 is_stmt 0              # source.c:484:15
	addi	s3, s3, 256
	addi	s2, s2, 256
	addi	s1, s1, 1024
	bne	t6, t5, .LBB0_58
# %bb.61:                               #   in Loop: Header=BB0_57 Depth=1
	.loc	0 481 36 is_stmt 1              # source.c:481:36
	addi	t4, t4, 1
	.loc	0 481 11 is_stmt 0              # source.c:481:11
	add	t0, t0, a7
	add	t1, t1, a7
	add	t3, t3, a6
	bne	t4, t2, .LBB0_57
# %bb.62:
	.loc	0 537 1 epilogue_begin is_stmt 1 # source.c:537:1
	ld	ra, 296(sp)                     # 8-byte Folded Reload
	ld	s0, 288(sp)                     # 8-byte Folded Reload
	ld	s1, 280(sp)                     # 8-byte Folded Reload
	ld	s2, 272(sp)                     # 8-byte Folded Reload
	ld	s3, 264(sp)                     # 8-byte Folded Reload
	ld	s4, 256(sp)                     # 8-byte Folded Reload
	ld	s5, 248(sp)                     # 8-byte Folded Reload
	ld	s6, 240(sp)                     # 8-byte Folded Reload
	ld	s7, 232(sp)                     # 8-byte Folded Reload
	ld	s8, 224(sp)                     # 8-byte Folded Reload
	ld	s9, 216(sp)                     # 8-byte Folded Reload
	ld	s10, 208(sp)                    # 8-byte Folded Reload
	ld	s11, 200(sp)                    # 8-byte Folded Reload
	fld	fs0, 192(sp)                    # 8-byte Folded Reload
	fld	fs1, 184(sp)                    # 8-byte Folded Reload
	fld	fs2, 176(sp)                    # 8-byte Folded Reload
	fld	fs3, 168(sp)                    # 8-byte Folded Reload
	fld	fs4, 160(sp)                    # 8-byte Folded Reload
	fld	fs5, 152(sp)                    # 8-byte Folded Reload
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
	addi	sp, sp, 304
	.cfi_def_cfa_offset 0
	ret
.Ltmp9:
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
	.asciz	"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/fusion/four_variants_20261116/validation_simple_placement/NCHW_H3_simple" # string offset=114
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
	.addrsig_sym P
	.addrsig_sym PoolIdx
	.addrsig_sym .L_MergedGlobals
	.addrsig_sym .L_MergedGlobals.1
	.section	.debug_line,"",@progbits
.Lline_table_start0:
