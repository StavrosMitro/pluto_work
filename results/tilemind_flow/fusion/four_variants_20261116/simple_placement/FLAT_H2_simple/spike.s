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
	.file	0 "/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/fusion/four_variants_20261116/validation_simple_placement/FLAT_H2_simple" "source.c" md5 0xf2c39fb91e149e38b274ffad6e25692d
	.loc	0 27 0                          # source.c:27:0
	.cfi_sections .debug_frame
	.cfi_startproc
# %bb.0:
	addi	sp, sp, -480
	.cfi_def_cfa_offset 480
	sd	ra, 472(sp)                     # 8-byte Folded Spill
	sd	s0, 464(sp)                     # 8-byte Folded Spill
	sd	s1, 456(sp)                     # 8-byte Folded Spill
	sd	s2, 448(sp)                     # 8-byte Folded Spill
	sd	s3, 440(sp)                     # 8-byte Folded Spill
	sd	s4, 432(sp)                     # 8-byte Folded Spill
	sd	s5, 424(sp)                     # 8-byte Folded Spill
	sd	s6, 416(sp)                     # 8-byte Folded Spill
	sd	s7, 408(sp)                     # 8-byte Folded Spill
	sd	s8, 400(sp)                     # 8-byte Folded Spill
	sd	s9, 392(sp)                     # 8-byte Folded Spill
	sd	s10, 384(sp)                    # 8-byte Folded Spill
	sd	s11, 376(sp)                    # 8-byte Folded Spill
	fsd	fs0, 368(sp)                    # 8-byte Folded Spill
	fsd	fs1, 360(sp)                    # 8-byte Folded Spill
	fsd	fs2, 352(sp)                    # 8-byte Folded Spill
	fsd	fs3, 344(sp)                    # 8-byte Folded Spill
	fsd	fs4, 336(sp)                    # 8-byte Folded Spill
	fsd	fs5, 328(sp)                    # 8-byte Folded Spill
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
	li	a4, 0
	li	t1, 0
	li	a5, 0
	lui	a0, 20
.Ltmp0:
	.loc	0 63 9 prologue_end             # source.c:63:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	t6, 8
.Lpcrel_hi0:
	auipc	a1, %pcrel_hi(I)
	lui	s1, 163
.Lpcrel_hi1:
	auipc	a2, %pcrel_hi(W+16)
.Lpcrel_hi2:
	auipc	a3, %pcrel_hi(.L_MergedGlobals)
	li	s6, 1152
	lui	t2, 18
	fmv.w.x	fs0, zero
	addiw	s3, a0, 1536
	addi	ra, a1, %pcrel_lo(.Lpcrel_hi0)
	addi	a6, a2, %pcrel_lo(.Lpcrel_hi1)
	addi	a0, a3, %pcrel_lo(.Lpcrel_hi2)
	sd	a0, 312(sp)                     # 8-byte Folded Spill
	li	s10, 257
	li	s7, 64
	mv	a7, ra
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	.loc	0 0 9 is_stmt 0                 # source.c:0:9
	sd	a5, 304(sp)                     # 8-byte Folded Spill
	li	s4, 0
	sd	a4, 320(sp)                     # 8-byte Folded Spill
	.loc	0 67 11 is_stmt 1               # source.c:67:11
	mul	t3, a4, s1
	add	t3, t3, s3
	mv	t4, a7
	mv	s5, t1
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	.loc	0 0 11 is_stmt 0                # source.c:0:11
	li	s9, 0
	.loc	0 70 15 is_stmt 1               # source.c:70:15
	mul	s2, s4, s3
	add	s2, s2, t3
	mul	a5, s5, t2
	mv	t5, a6
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	.loc	0 0 15 is_stmt 0                # source.c:0:15
	li	a4, 0
	li	a3, 0
	slli	a2, s9, 2
	ld	t0, 312(sp)                     # 8-byte Folded Reload
	add	t0, t0, a2
	mul	a1, s9, s6
	mv	s11, t4
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_5 Depth 5
	.loc	0 79 59 is_stmt 1               # source.c:79:59
	flw	fa5, 0(t0)
	mv	a0, a3
	.loc	0 79 19 is_stmt 0               # source.c:79:19
	#APP
	vfmv.v.f	v0, fa5
	#NO_APP
	.loc	0 79 59                         # source.c:79:59
	slli	a3, a4, 6
	add	a3, a3, s2
	add	a3, a3, ra
	mv	s0, t5
	mv	s1, s11
.LBB0_5:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        #         Parent Loop BB0_4 Depth=4
                                        # =>        This Inner Loop Header: Depth=5
	.loc	0 82 21 is_stmt 1               # source.c:82:21
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	.loc	0 83 66                         # source.c:83:66
	flw	fa5, -16(s0)
	.loc	0 84 21                         # source.c:84:21
	addi	a2, s1, 72
	.loc	0 83 21                         # source.c:83:21
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	.loc	0 84 21                         # source.c:84:21
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	.loc	0 85 72                         # source.c:85:72
	flw	fa5, 64(s1)
	.loc	0 85 21 is_stmt 0               # source.c:85:21
	#APP
	vfslide1down.vf	v1, v1, fa5
	#NO_APP
	.loc	0 86 66 is_stmt 1               # source.c:86:66
	flw	fa5, -12(s0)
	.loc	0 86 21 is_stmt 0               # source.c:86:21
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	.loc	0 87 72 is_stmt 1               # source.c:87:72
	flw	fa5, 68(s1)
	.loc	0 87 21 is_stmt 0               # source.c:87:21
	#APP
	vfslide1down.vf	v1, v1, fa5
	#NO_APP
	.loc	0 88 66 is_stmt 1               # source.c:88:66
	flw	fa5, -8(s0)
	.loc	0 88 21 is_stmt 0               # source.c:88:21
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	.loc	0 89 66 is_stmt 1               # source.c:89:66
	flw	fa5, -4(s0)
	.loc	0 89 21 is_stmt 0               # source.c:89:21
	#APP
	vfmacc.vf	v0, fa5, v2
	#NO_APP
	.loc	0 90 21 is_stmt 1               # source.c:90:21
	addi	a2, s1, 144
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 91 72                         # source.c:91:72
	flw	fa5, 136(s1)
	.loc	0 91 21 is_stmt 0               # source.c:91:21
	#APP
	vfslide1down.vf	v2, v2, fa5
	#NO_APP
	.loc	0 92 66 is_stmt 1               # source.c:92:66
	flw	fa5, 0(s0)
	.loc	0 92 21 is_stmt 0               # source.c:92:21
	#APP
	vfmacc.vf	v0, fa5, v2
	#NO_APP
	.loc	0 93 72 is_stmt 1               # source.c:93:72
	flw	fa5, 140(s1)
	.loc	0 93 21 is_stmt 0               # source.c:93:21
	#APP
	vfslide1down.vf	v2, v2, fa5
	#NO_APP
	.loc	0 94 66 is_stmt 1               # source.c:94:66
	flw	fa5, 4(s0)
	.loc	0 94 21 is_stmt 0               # source.c:94:21
	#APP
	vfmacc.vf	v0, fa5, v2
	#NO_APP
	.loc	0 95 66 is_stmt 1               # source.c:95:66
	flw	fa5, 8(s0)
	.loc	0 95 21 is_stmt 0               # source.c:95:21
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	.loc	0 96 72 is_stmt 1               # source.c:96:72
	flw	fa5, 208(s1)
	.loc	0 96 21 is_stmt 0               # source.c:96:21
	#APP
	vfslide1down.vf	v1, v1, fa5
	#NO_APP
	.loc	0 97 66 is_stmt 1               # source.c:97:66
	flw	fa5, 12(s0)
	.loc	0 97 21 is_stmt 0               # source.c:97:21
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	.loc	0 98 72 is_stmt 1               # source.c:98:72
	flw	fa5, 212(s1)
	.loc	0 98 21 is_stmt 0               # source.c:98:21
	#APP
	vfslide1down.vf	v1, v1, fa5
	#NO_APP
	.loc	0 99 66 is_stmt 1               # source.c:99:66
	flw	fa5, 16(s0)
	.loc	0 99 21 is_stmt 0               # source.c:99:21
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	.loc	0 80 37 is_stmt 1               # source.c:80:37
	addi	s1, s1, 1304
	addi	s0, s0, 36
	.loc	0 80 19 is_stmt 0               # source.c:80:19
	bne	s1, a3, .LBB0_5
# %bb.6:                                #   in Loop: Header=BB0_4 Depth=4
.Lpcrel_hi3:
	.loc	0 102 61 is_stmt 1              # source.c:102:61
	auipc	a2, %pcrel_hi(O)
	slli	a3, a0, 2
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi3)
	add	s0, a1, a3
	add	a2, a2, a5
	add	a2, a2, s0
.Lpcrel_hi4:
	.loc	0 104 61                        # source.c:104:61
	auipc	s0, %pcrel_hi(R)
	addi	s8, s0, %pcrel_lo(.Lpcrel_hi4)
	add	a3, a3, a1
	.loc	0 102 19                        # source.c:102:19
	#APP
	vse32.v	v0, (a2)
	#NO_APP
	.loc	0 104 61                        # source.c:104:61
	add	a2, s8, a5
	.loc	0 103 19                        # source.c:103:19
	#APP
	vfmax.vf	v0, v0, fs0
	#NO_APP
	.loc	0 104 61                        # source.c:104:61
	add	a2, a2, a3
	.loc	0 104 19 is_stmt 0              # source.c:104:19
	#APP
	vse32.v	v0, (a2)
	#NO_APP
	.loc	0 77 68 is_stmt 1               # source.c:77:68
	addi	a3, a0, 16
	.loc	0 77 17 is_stmt 0               # source.c:77:17
	addi	s11, s11, 64
	addi	a4, a4, 1
	bltu	a0, s10, .LBB0_4
# %bb.7:                                #   in Loop: Header=BB0_3 Depth=3
	.loc	0 70 43 is_stmt 1               # source.c:70:43
	addi	s9, s9, 1
	.loc	0 70 15 is_stmt 0               # source.c:70:15
	addi	a0, t5, 2047
	addi	t5, a0, 257
	bne	s9, s7, .LBB0_3
# %bb.8:                                #   in Loop: Header=BB0_2 Depth=2
	.loc	0 67 53 is_stmt 1               # source.c:67:53
	addi	s5, s5, 1
	.loc	0 67 11 is_stmt 0               # source.c:67:11
	add	t4, t4, s3
	addi	s4, s4, 1
	bne	s5, t6, .LBB0_2
# %bb.9:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 11                          # source.c:0:11
	ld	a5, 304(sp)                     # 8-byte Folded Reload
	.loc	0 64 25 is_stmt 1               # source.c:64:25
	addiw	a5, a5, 1
	.loc	0 64 7 is_stmt 0                # source.c:64:7
	addi	t1, t1, 8
	addi	t6, t6, 8
	lui	s1, 163
	add	a7, a7, s1
	ld	a4, 320(sp)                     # 8-byte Folded Reload
	addi	a4, a4, 1
	li	a0, 4
	bne	a5, a0, .LBB0_1
# %bb.10:
	.loc	0 0 7                           # source.c:0:7
	li	s3, 0
	lui	s0, 18
.Lpcrel_hi5:
	auipc	a0, %pcrel_hi(Xnorm)
	lui	t3, 16
.Lpcrel_hi6:
	auipc	a1, %pcrel_hi(Y)
.Lpcrel_hi7:
	auipc	a2, %pcrel_hi(PoolIdx)
	lui	s2, 4
.Lpcrel_hi8:
	auipc	s1, %pcrel_hi(P)
	addi	s9, s8, 1152
	addi	t1, s8, 72
	addi	a4, s8, 2047
	li	ra, 4
	lui	a6, 233472
	li	t2, 63
	lui	a7, 260096
	li	s11, 8
	li	s10, 2
	li	s6, 1
	li	s7, 3
	li	t6, 9
	addi	a5, a0, %pcrel_lo(.Lpcrel_hi5)
	addi	a3, a1, %pcrel_lo(.Lpcrel_hi6)
	addi	t4, a2, %pcrel_lo(.Lpcrel_hi7)
	addi	t5, s1, %pcrel_lo(.Lpcrel_hi8)
	addiw	a0, s0, 608
	addiw	a1, t3, 544
	addiw	a2, t3, 512
	addi	t0, a4, 257
	addi	s1, a4, 1409
	fmv.w.x	fs1, a6
	fmv.w.x	fs2, a7
	mv	a6, s1
	slli	t6, t6, 9
	sd	t6, 0(sp)                       # 8-byte Folded Spill
	add	a0, a0, s8
	sd	a0, 168(sp)                     # 8-byte Folded Spill
	add	a0, a5, a1
	sd	a0, 160(sp)                     # 8-byte Folded Spill
	add	a0, a5, a2
	sd	a0, 152(sp)                     # 8-byte Folded Spill
	add	a1, a1, a3
	sd	a1, 144(sp)                     # 8-byte Folded Spill
	add	a2, a2, a3
	sd	a2, 136(sp)                     # 8-byte Folded Spill
	add	a0, s8, s0
	sd	a0, 128(sp)                     # 8-byte Folded Spill
	add	a0, a5, t3
	sd	a0, 120(sp)                     # 8-byte Folded Spill
	add	t3, t3, a3
	sd	t3, 112(sp)                     # 8-byte Folded Spill
	add	a0, t4, s2
	sd	a0, 104(sp)                     # 8-byte Folded Spill
	add	s2, s2, t5
	sd	s2, 96(sp)                      # 8-byte Folded Spill
	sd	a5, 8(sp)                       # 8-byte Folded Spill
	addi	a7, a5, 64
	sd	a3, 192(sp)                     # 8-byte Folded Spill
	addi	t3, a3, 64
	li	t6, 0
	li	a3, 0
	li	a4, 0
	ld	s4, 312(sp)                     # 8-byte Folded Reload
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
                                        #       Child Loop BB0_37 Depth 3
                                        #     Child Loop BB0_40 Depth 2
                                        #       Child Loop BB0_41 Depth 3
                                        #     Child Loop BB0_44 Depth 2
                                        #       Child Loop BB0_45 Depth 3
                                        #         Child Loop BB0_46 Depth 4
                                        #         Child Loop BB0_48 Depth 4
	.loc	0 149 11 is_stmt 1              # source.c:149:11
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	.loc	0 152 55                        # source.c:152:55
	slli	a0, a3, 4
	.loc	0 151 13                        # source.c:151:13
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	.loc	0 152 55                        # source.c:152:55
	add	a1, s4, a0
	addi	s1, a1, 256
	.loc	0 152 13 is_stmt 0              # source.c:152:13
	#APP
	vse32.v	v1, (s1)
	#NO_APP
	.loc	0 162 13 is_stmt 1              # source.c:162:13
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	.loc	0 163 55                        # source.c:163:55
	addi	s2, a1, 512
	.loc	0 163 13 is_stmt 0              # source.c:163:13
	#APP
	vse32.v	v1, (s2)
	#NO_APP
	.loc	0 171 11 is_stmt 1              # source.c:171:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	sd	a3, 16(sp)                      # 8-byte Folded Spill
	.loc	0 146 16                        # source.c:146:16
	slli	s5, a3, 2
	mv	a1, s8
	sd	a4, 176(sp)                     # 8-byte Folded Spill
	mv	a3, a4
.LBB0_12:                               #   Parent Loop BB0_11 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_13 Depth 3
	.loc	0 179 51                        # source.c:179:51
	slli	a4, a3, 2
	add	a4, a4, s4
	flw	fa5, 512(a4)
	.loc	0 179 11 is_stmt 0              # source.c:179:11
	#APP
	vfmv.s.f	v0, fa5
	#NO_APP
	li	a5, 32
	mv	a2, a1
.LBB0_13:                               #   Parent Loop BB0_11 Depth=1
                                        #     Parent Loop BB0_12 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 186 17 is_stmt 1              # source.c:186:17
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a0, a2, 72
	.loc	0 187 17                        # source.c:187:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 186 17                        # source.c:186:17
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 144
	.loc	0 187 17                        # source.c:187:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 186 17                        # source.c:186:17
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 216
	.loc	0 187 17                        # source.c:187:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 186 17                        # source.c:186:17
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 288
	.loc	0 187 17                        # source.c:187:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 186 17                        # source.c:186:17
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 360
	.loc	0 187 17                        # source.c:187:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 186 17                        # source.c:186:17
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 432
	.loc	0 187 17                        # source.c:187:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 186 17                        # source.c:186:17
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 504
	.loc	0 187 17                        # source.c:187:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 186 17                        # source.c:186:17
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 576
	.loc	0 187 17                        # source.c:187:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 186 17                        # source.c:186:17
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 648
	.loc	0 187 17                        # source.c:187:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 186 17                        # source.c:186:17
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 720
	.loc	0 187 17                        # source.c:187:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 186 17                        # source.c:186:17
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 792
	.loc	0 187 17                        # source.c:187:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 186 17                        # source.c:186:17
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 864
	.loc	0 187 17                        # source.c:187:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 186 17                        # source.c:186:17
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 936
	.loc	0 187 17                        # source.c:187:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 186 17                        # source.c:186:17
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 1008
	.loc	0 187 17                        # source.c:187:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 186 17                        # source.c:186:17
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 187 17                        # source.c:187:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 186 17                        # source.c:186:17
	addi	a0, a2, 1080
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 187 17                        # source.c:187:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 180 27                        # source.c:180:27
	addi	a5, a5, -1
	add	a2, a2, s0
	.loc	0 180 11 is_stmt 0              # source.c:180:11
	bnez	a5, .LBB0_13
# %bb.14:                               #   in Loop: Header=BB0_12 Depth=2
	.loc	0 194 11 is_stmt 1              # source.c:194:11
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	.loc	0 172 40                        # source.c:172:40
	addi	a3, a3, 1
	.loc	0 194 11                        # source.c:194:11
	fsw	fa5, 512(a4)
	.loc	0 172 9                         # source.c:172:9
	addi	a1, a1, 1152
	bne	a3, ra, .LBB0_12
# %bb.15:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 0 9 is_stmt 0                 # source.c:0:9
	lui	s0, 18
	.loc	0 202 11 is_stmt 1              # source.c:202:11
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	sd	s5, 256(sp)                     # 8-byte Folded Spill
	.loc	0 207 55                        # source.c:207:55
	slli	a3, s5, 2
	addi	s5, s4, 768
.Lpcrel_hi9:
	auipc	a0, %pcrel_hi(.LCPI0_0)
.Lpcrel_hi10:
	auipc	a2, %pcrel_hi(.LCPI0_1)
	ld	a5, 176(sp)                     # 8-byte Folded Reload
	.loc	0 240 51                        # source.c:240:51
	slli	a1, a5, 2
	.loc	0 204 13                        # source.c:204:13
	#APP
	vle32.v	v1, (s2)
	#NO_APP
	.loc	0 207 55                        # source.c:207:55
	add	a4, s5, a3
	flw	fs4, %pcrel_lo(.Lpcrel_hi9)(a0)
	sd	a3, 280(sp)                     # 8-byte Folded Spill
	.loc	0 218 55                        # source.c:218:55
	add	a0, s4, a3
	flw	fs3, %pcrel_lo(.Lpcrel_hi10)(a2)
	.loc	0 205 13                        # source.c:205:13
	#APP
	vfmv.v.f	v2, fs1
	#NO_APP
	.loc	0 218 55                        # source.c:218:55
	addi	a0, a0, 1024
	.loc	0 206 13                        # source.c:206:13
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 207 13                        # source.c:207:13
	#APP
	vse32.v	v3, (a4)
	#NO_APP
	.loc	0 217 13                        # source.c:217:13
	#APP
	vfmv.v.f	v1, fs4
	#NO_APP
	.loc	0 218 13                        # source.c:218:13
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	.loc	0 219 13                        # source.c:219:13
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 220 13                        # source.c:220:13
	#APP
	vfmv.v.f	v1, fs3
	#NO_APP
	sd	a4, 248(sp)                     # 8-byte Folded Spill
	.loc	0 221 13                        # source.c:221:13
	#APP
	vle32.v	v2, (a4)
	#NO_APP
	.loc	0 222 13                        # source.c:222:13
	#APP
	vfmul.vv	v4, v1, v2
	#NO_APP
	.loc	0 223 13                        # source.c:223:13
	#APP
	vfadd.vv	v1, v3, v4
	#NO_APP
	.loc	0 224 13                        # source.c:224:13
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	.loc	0 232 11                        # source.c:232:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 240 51                        # source.c:240:51
	add	s2, s4, a1
	flw	fa5, 256(s2)
	.loc	0 240 11 is_stmt 0              # source.c:240:11
	#APP
	vfmv.s.f	v0, fa5
	#NO_APP
	sd	a1, 288(sp)                     # 8-byte Folded Spill
	add	s5, s5, a1
	li	a1, 31
	mv	a2, s8
.LBB0_16:                               #   Parent Loop BB0_11 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_17 Depth 3
	.loc	0 0 11                          # source.c:0:11
	li	a3, 16
	mv	a4, a2
.LBB0_17:                               #   Parent Loop BB0_11 Depth=1
                                        #     Parent Loop BB0_16 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 247 17 is_stmt 1              # source.c:247:17
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 248 61                        # source.c:248:61
	flw	fa5, 0(s5)
	.loc	0 248 17 is_stmt 0              # source.c:248:17
	#APP
	vfsub.vf	v3, v1, fa5
	#NO_APP
	.loc	0 249 17 is_stmt 1              # source.c:249:17
	#APP
	vfmul.vv	v3, v3, v3
	#NO_APP
	.loc	0 250 17                        # source.c:250:17
	#APP
	vfredosum.vs	v0, v3, v0
	#NO_APP
	.loc	0 243 30                        # source.c:243:30
	addi	a3, a3, -1
	addi	a4, a4, 72
	.loc	0 243 13 is_stmt 0              # source.c:243:13
	bnez	a3, .LBB0_17
# %bb.18:                               #   in Loop: Header=BB0_16 Depth=2
	.loc	0 241 37 is_stmt 1              # source.c:241:37
	addi	a1, a1, 1
	.loc	0 241 11 is_stmt 0              # source.c:241:11
	add	a2, a2, s0
	bne	a1, t2, .LBB0_16
# %bb.19:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 257 11 is_stmt 1              # source.c:257:11
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	.loc	0 240 51                        # source.c:240:51
	flw	fa4, 260(s2)
	.loc	0 257 11                        # source.c:257:11
	fsw	fa5, 256(s2)
	.loc	0 240 11                        # source.c:240:11
	#APP
	vfmv.s.f	v0, fa4
	#NO_APP
	.loc	0 233 40                        # source.c:233:40
	addi	a0, a5, 1
	sd	a0, 304(sp)                     # 8-byte Folded Spill
	li	a1, 31
	mv	a2, s9
.LBB0_20:                               #   Parent Loop BB0_11 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_21 Depth 3
	.loc	0 0 40 is_stmt 0                # source.c:0:40
	li	a3, 16
	mv	a4, a2
.LBB0_21:                               #   Parent Loop BB0_11 Depth=1
                                        #     Parent Loop BB0_20 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 247 17 is_stmt 1              # source.c:247:17
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 248 61                        # source.c:248:61
	flw	fa5, 772(s2)
	.loc	0 248 17 is_stmt 0              # source.c:248:17
	#APP
	vfsub.vf	v3, v1, fa5
	#NO_APP
	.loc	0 249 17 is_stmt 1              # source.c:249:17
	#APP
	vfmul.vv	v3, v3, v3
	#NO_APP
	.loc	0 250 17                        # source.c:250:17
	#APP
	vfredosum.vs	v0, v3, v0
	#NO_APP
	.loc	0 243 30                        # source.c:243:30
	addi	a3, a3, -1
	addi	a4, a4, 72
	.loc	0 243 13 is_stmt 0              # source.c:243:13
	bnez	a3, .LBB0_21
# %bb.22:                               #   in Loop: Header=BB0_20 Depth=2
	.loc	0 241 37 is_stmt 1              # source.c:241:37
	addi	a1, a1, 1
	.loc	0 241 11 is_stmt 0              # source.c:241:11
	add	a2, a2, s0
	bne	a1, t2, .LBB0_20
# %bb.23:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 257 11 is_stmt 1              # source.c:257:11
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	.loc	0 240 51                        # source.c:240:51
	flw	fa4, 264(s2)
	.loc	0 257 11                        # source.c:257:11
	fsw	fa5, 260(s2)
	.loc	0 240 11                        # source.c:240:11
	#APP
	vfmv.s.f	v0, fa4
	#NO_APP
	.loc	0 233 40                        # source.c:233:40
	addi	a0, a5, 2
	sd	a0, 296(sp)                     # 8-byte Folded Spill
	li	a1, 31
	mv	a2, t0
.LBB0_24:                               #   Parent Loop BB0_11 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_25 Depth 3
	.loc	0 0 40 is_stmt 0                # source.c:0:40
	li	a3, 16
	mv	a4, a2
.LBB0_25:                               #   Parent Loop BB0_11 Depth=1
                                        #     Parent Loop BB0_24 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 247 17 is_stmt 1              # source.c:247:17
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 248 61                        # source.c:248:61
	flw	fa5, 776(s2)
	.loc	0 248 17 is_stmt 0              # source.c:248:17
	#APP
	vfsub.vf	v3, v1, fa5
	#NO_APP
	.loc	0 249 17 is_stmt 1              # source.c:249:17
	#APP
	vfmul.vv	v3, v3, v3
	#NO_APP
	.loc	0 250 17                        # source.c:250:17
	#APP
	vfredosum.vs	v0, v3, v0
	#NO_APP
	.loc	0 243 30                        # source.c:243:30
	addi	a3, a3, -1
	addi	a4, a4, 72
	.loc	0 243 13 is_stmt 0              # source.c:243:13
	bnez	a3, .LBB0_25
# %bb.26:                               #   in Loop: Header=BB0_24 Depth=2
	.loc	0 241 37 is_stmt 1              # source.c:241:37
	addi	a1, a1, 1
	.loc	0 241 11 is_stmt 0              # source.c:241:11
	add	a2, a2, s0
	bne	a1, t2, .LBB0_24
# %bb.27:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 257 11 is_stmt 1              # source.c:257:11
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	.loc	0 240 51                        # source.c:240:51
	flw	fa4, 268(s2)
	.loc	0 257 11                        # source.c:257:11
	fsw	fa5, 264(s2)
	.loc	0 240 11                        # source.c:240:11
	#APP
	vfmv.s.f	v0, fa4
	#NO_APP
	.loc	0 233 40                        # source.c:233:40
	addi	a5, a5, 3
	li	a1, 31
	mv	a2, a6
.LBB0_28:                               #   Parent Loop BB0_11 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_29 Depth 3
	.loc	0 0 40 is_stmt 0                # source.c:0:40
	li	a3, 16
	mv	a4, a2
.LBB0_29:                               #   Parent Loop BB0_11 Depth=1
                                        #     Parent Loop BB0_28 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 247 17 is_stmt 1              # source.c:247:17
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 248 61                        # source.c:248:61
	flw	fa5, 780(s2)
	.loc	0 248 17 is_stmt 0              # source.c:248:17
	#APP
	vfsub.vf	v3, v1, fa5
	#NO_APP
	.loc	0 249 17 is_stmt 1              # source.c:249:17
	#APP
	vfmul.vv	v3, v3, v3
	#NO_APP
	.loc	0 250 17                        # source.c:250:17
	#APP
	vfredosum.vs	v0, v3, v0
	#NO_APP
	.loc	0 243 30                        # source.c:243:30
	addi	a3, a3, -1
	addi	a4, a4, 72
	.loc	0 243 13 is_stmt 0              # source.c:243:13
	bnez	a3, .LBB0_29
# %bb.30:                               #   in Loop: Header=BB0_28 Depth=2
	.loc	0 241 37 is_stmt 1              # source.c:241:37
	addi	a1, a1, 1
	.loc	0 241 11 is_stmt 0              # source.c:241:11
	add	a2, a2, s0
	bne	a1, t2, .LBB0_28
# %bb.31:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 257 11 is_stmt 1              # source.c:257:11
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	.loc	0 270 55                        # source.c:270:55
	addi	a0, s4, 1280
	.loc	0 257 11                        # source.c:257:11
	fsw	fa5, 268(s2)
	.loc	0 265 11                        # source.c:265:11
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	.loc	0 267 13                        # source.c:267:13
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	ld	s1, 280(sp)                     # 8-byte Folded Reload
	.loc	0 270 55                        # source.c:270:55
	add	a1, a0, s1
	ld	t2, 288(sp)                     # 8-byte Folded Reload
	.loc	0 277 41                        # source.c:277:41
	add	a0, a0, t2
	.loc	0 268 13                        # source.c:268:13
	#APP
	vfmv.v.f	v2, fs1
	#NO_APP
	.loc	0 269 13                        # source.c:269:13
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	sd	a1, 232(sp)                     # 8-byte Folded Spill
	.loc	0 270 13                        # source.c:270:13
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	.loc	0 277 41                        # source.c:277:41
	flw	fa5, 0(a0)
.Lpcrel_hi11:
	auipc	a0, %pcrel_hi(.LCPI0_2)
	fld	fs5, %pcrel_lo(.Lpcrel_hi11)(a0)
	fcvt.d.s	fa5, fa5
	.loc	0 277 52 is_stmt 0              # source.c:277:52
	fadd.d	fa5, fa5, fs5
	.loc	0 277 41                        # source.c:277:41
	fcvt.s.d	fa5, fa5
	.loc	0 277 35                        # source.c:277:35
	fsqrt.s	fa0, fa5
	.loc	0 277 33                        # source.c:277:33
	feq.s	a0, fa0, fa0
	sd	t0, 32(sp)                      # 8-byte Folded Spill
	sd	a6, 24(sp)                      # 8-byte Folded Spill
	sd	t3, 56(sp)                      # 8-byte Folded Spill
	sd	t1, 80(sp)                      # 8-byte Folded Spill
	sd	t4, 88(sp)                      # 8-byte Folded Spill
	sd	t5, 72(sp)                      # 8-byte Folded Spill
	sd	a7, 64(sp)                      # 8-byte Folded Spill
	sd	t6, 48(sp)                      # 8-byte Folded Spill
	beqz	a0, .LBB0_52
.LBB0_32:                               #   in Loop: Header=BB0_11 Depth=1
	fdiv.s	fa4, fs2, fa0
	ld	a0, 304(sp)                     # 8-byte Folded Reload
	.loc	0 277 41                        # source.c:277:41
	slli	a3, a0, 2
	add	a0, s4, a3
	flw	fa5, 1280(a0)
.Lpcrel_hi12:
	.loc	0 277 9                         # source.c:277:9
	auipc	a0, %pcrel_hi(bn_invstd)
	addi	a1, a0, %pcrel_lo(.Lpcrel_hi12)
	add	a2, a1, t2
	.loc	0 277 41                        # source.c:277:41
	fcvt.d.s	fa5, fa5
	.loc	0 277 52                        # source.c:277:52
	fadd.d	fa5, fa5, fs5
	.loc	0 277 41                        # source.c:277:41
	fcvt.s.d	fa5, fa5
	.loc	0 277 35                        # source.c:277:35
	fsqrt.s	fa0, fa5
	.loc	0 277 33                        # source.c:277:33
	feq.s	a0, fa0, fa0
	sd	a2, 208(sp)                     # 8-byte Folded Spill
	.loc	0 277 26                        # source.c:277:26
	fsw	fa4, 0(a2)
	sd	a1, 320(sp)                     # 8-byte Folded Spill
	sd	a3, 264(sp)                     # 8-byte Folded Spill
	.loc	0 277 33                        # source.c:277:33
	beqz	a0, .LBB0_53
.LBB0_33:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 0 33                          # source.c:0:33
	ld	a0, 296(sp)                     # 8-byte Folded Reload
	.loc	0 277 41                        # source.c:277:41
	slli	a2, a0, 2
	add	a0, s4, a2
	flw	fa5, 1280(a0)
	.loc	0 277 33                        # source.c:277:33
	fdiv.s	fa4, fs2, fa0
	.loc	0 277 9                         # source.c:277:9
	add	a3, a3, a1
	.loc	0 277 41                        # source.c:277:41
	fcvt.d.s	fa5, fa5
	.loc	0 277 52                        # source.c:277:52
	fadd.d	fa5, fa5, fs5
	.loc	0 277 41                        # source.c:277:41
	fcvt.s.d	fa5, fa5
	.loc	0 277 35                        # source.c:277:35
	fsqrt.s	fa0, fa5
	.loc	0 277 33                        # source.c:277:33
	feq.s	a0, fa0, fa0
	sd	a3, 216(sp)                     # 8-byte Folded Spill
	.loc	0 277 26                        # source.c:277:26
	fsw	fa4, 0(a3)
	sd	a2, 272(sp)                     # 8-byte Folded Spill
	.loc	0 277 33                        # source.c:277:33
	beqz	a0, .LBB0_54
.LBB0_34:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 0 33                          # source.c:0:33
	sd	a5, 240(sp)                     # 8-byte Folded Spill
	.loc	0 277 41                        # source.c:277:41
	slli	t0, a5, 2
	add	a0, s4, t0
	flw	fa5, 1280(a0)
	.loc	0 277 33                        # source.c:277:33
	fdiv.s	fa4, fs2, fa0
	.loc	0 277 9                         # source.c:277:9
	add	a3, a1, a2
	.loc	0 277 41                        # source.c:277:41
	fcvt.d.s	fa5, fa5
	.loc	0 277 52                        # source.c:277:52
	fadd.d	fa5, fa5, fs5
	.loc	0 277 41                        # source.c:277:41
	fcvt.s.d	fa5, fa5
	.loc	0 277 35                        # source.c:277:35
	fsqrt.s	fa0, fa5
	.loc	0 277 33                        # source.c:277:33
	feq.s	a0, fa0, fa0
	sd	a3, 224(sp)                     # 8-byte Folded Spill
	.loc	0 277 26                        # source.c:277:26
	fsw	fa4, 0(a3)
	.loc	0 277 33                        # source.c:277:33
	beqz	a0, .LBB0_55
.LBB0_35:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 0 33                          # source.c:0:33
	sd	s9, 40(sp)                      # 8-byte Folded Spill
	.loc	0 277 33                        # source.c:277:33
	fdiv.s	fa5, fs2, fa0
	.loc	0 277 9                         # source.c:277:9
	add	t4, a1, t0
	li	a0, 1152
	ld	a4, 256(sp)                     # 8-byte Folded Reload
	.loc	0 286 60 is_stmt 1              # source.c:286:60
	mul	a1, a4, a0
.Lpcrel_hi13:
	auipc	a2, %pcrel_hi(R)
.Lpcrel_hi15:
	auipc	a3, %pcrel_hi(.LCPI0_3)
	.loc	0 277 26                        # source.c:277:26
	fsw	fa5, 0(t4)
	flw	fa5, %pcrel_lo(.Lpcrel_hi15)(a3)
	ld	a3, 320(sp)                     # 8-byte Folded Reload
	.loc	0 289 55                        # source.c:289:55
	add	a3, a3, s1
	.loc	0 291 60                        # source.c:291:60
	slli	a4, a4, 10
	.loc	0 286 60                        # source.c:286:60
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi13)
	.loc	0 284 11                        # source.c:284:11
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	.loc	0 286 60                        # source.c:286:60
	add	a1, a1, a2
	.loc	0 286 13 is_stmt 0              # source.c:286:13
	#APP
	vlse32.v	v1, (a1), a0
	#NO_APP
	.loc	0 301 55 is_stmt 1              # source.c:301:55
	addi	a1, s4, 1536
	ld	a5, 248(sp)                     # 8-byte Folded Reload
	.loc	0 287 13                        # source.c:287:13
	#APP
	vle32.v	v2, (a5)
	#NO_APP
	ld	s9, 8(sp)                       # 8-byte Folded Reload
	.loc	0 291 60                        # source.c:291:60
	add	a5, s9, a4
	.loc	0 288 13                        # source.c:288:13
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 289 13                        # source.c:289:13
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 301 55                        # source.c:301:55
	add	a3, a1, s1
	.loc	0 290 13                        # source.c:290:13
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	li	s0, 1024
	.loc	0 291 13                        # source.c:291:13
	#APP
	vsse32.v	v2, (a5), s0
	#NO_APP
	.loc	0 301 13                        # source.c:301:13
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 302 13                        # source.c:302:13
	#APP
	vlse32.v	v2, (a5), s0
	#NO_APP
.Lpcrel_hi14:
	.loc	0 304 55                        # source.c:304:55
	auipc	a3, %pcrel_hi(.L_MergedGlobals.1)
	addi	a5, a3, %pcrel_lo(.Lpcrel_hi14)
	ld	a6, 192(sp)                     # 8-byte Folded Reload
	.loc	0 306 60                        # source.c:306:60
	add	a4, a4, a6
	.loc	0 304 55                        # source.c:304:55
	add	a3, a5, s1
	.loc	0 303 13                        # source.c:303:13
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 304 13                        # source.c:304:13
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 305 13                        # source.c:305:13
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 306 13                        # source.c:306:13
	#APP
	vsse32.v	v2, (a4), s0
	#NO_APP
	.loc	0 317 55                        # source.c:317:55
	addi	a3, a3, 256
	.loc	0 316 13                        # source.c:316:13
	#APP
	vfmv.v.f	v1, fs4
	#NO_APP
	.loc	0 317 13                        # source.c:317:13
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	.loc	0 318 13                        # source.c:318:13
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 319 13                        # source.c:319:13
	#APP
	vfmv.v.f	v1, fs3
	#NO_APP
	ld	a4, 232(sp)                     # 8-byte Folded Reload
	.loc	0 320 13                        # source.c:320:13
	#APP
	vle32.v	v2, (a4)
	#NO_APP
	.loc	0 321 13                        # source.c:321:13
	#APP
	vfmv.v.f	v4, fa5
	#NO_APP
	.loc	0 322 13                        # source.c:322:13
	#APP
	vfmul.vv	v5, v2, v4
	#NO_APP
	.loc	0 323 13                        # source.c:323:13
	#APP
	vfmul.vv	v2, v1, v5
	#NO_APP
	.loc	0 324 13                        # source.c:324:13
	#APP
	vfadd.vv	v1, v3, v2
	#NO_APP
	.loc	0 325 13                        # source.c:325:13
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	ld	s0, 176(sp)                     # 8-byte Folded Reload
	.loc	0 341 59                        # source.c:341:59
	mul	a3, s0, a0
	add	a3, a3, a2
	addi	a3, a3, 4
	.loc	0 333 11                        # source.c:333:11
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	.loc	0 341 17                        # source.c:341:17
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 342 65                        # source.c:342:65
	flw	fa5, 0(s5)
	.loc	0 342 17 is_stmt 0              # source.c:342:17
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 343 17 is_stmt 1              # source.c:343:17
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	ld	a3, 208(sp)                     # 8-byte Folded Reload
	.loc	0 344 65                        # source.c:344:65
	flw	fa5, 0(a3)
	.loc	0 346 59                        # source.c:346:59
	slli	a3, s0, 10
	add	a4, s9, a3
	addi	a4, a4, 4
	.loc	0 344 17                        # source.c:344:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 345 17                        # source.c:345:17
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 346 17                        # source.c:346:17
	#APP
	vse32.v	v2, (a4)
	#NO_APP
	.loc	0 347 65                        # source.c:347:65
	add	a4, a1, t2
	flw	fa5, 0(a4)
	.loc	0 349 65                        # source.c:349:65
	add	a4, a5, t2
	.loc	0 347 17                        # source.c:347:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 348 17                        # source.c:348:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 349 65                        # source.c:349:65
	flw	fa5, 0(a4)
	.loc	0 351 59                        # source.c:351:59
	add	a3, a3, a6
	addi	a3, a3, 4
	.loc	0 349 17                        # source.c:349:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 350 17                        # source.c:350:17
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 351 17                        # source.c:351:17
	#APP
	vse32.v	v2, (a3)
	#NO_APP
	ld	a4, 304(sp)                     # 8-byte Folded Reload
	.loc	0 341 59                        # source.c:341:59
	mul	a3, a4, a0
	add	a3, a3, a2
	addi	a3, a3, 4
	.loc	0 341 17 is_stmt 0              # source.c:341:17
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 342 65 is_stmt 1              # source.c:342:65
	flw	fa5, 772(s2)
	.loc	0 342 17 is_stmt 0              # source.c:342:17
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 343 17 is_stmt 1              # source.c:343:17
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	ld	a3, 216(sp)                     # 8-byte Folded Reload
	.loc	0 344 65                        # source.c:344:65
	flw	fa5, 0(a3)
	.loc	0 346 59                        # source.c:346:59
	slli	a3, a4, 10
	add	a4, s9, a3
	addi	a4, a4, 4
	.loc	0 344 17                        # source.c:344:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 345 17                        # source.c:345:17
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 346 17                        # source.c:346:17
	#APP
	vse32.v	v2, (a4)
	#NO_APP
	ld	s1, 264(sp)                     # 8-byte Folded Reload
	.loc	0 347 65                        # source.c:347:65
	add	a4, a1, s1
	flw	fa5, 0(a4)
	.loc	0 349 65                        # source.c:349:65
	add	a4, a5, s1
	.loc	0 347 17                        # source.c:347:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 348 17                        # source.c:348:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 349 65                        # source.c:349:65
	flw	fa5, 0(a4)
	.loc	0 351 59                        # source.c:351:59
	add	a3, a3, a6
	addi	a3, a3, 4
	.loc	0 349 17                        # source.c:349:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 350 17                        # source.c:350:17
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 351 17                        # source.c:351:17
	#APP
	vse32.v	v2, (a3)
	#NO_APP
	ld	a4, 296(sp)                     # 8-byte Folded Reload
	.loc	0 341 59                        # source.c:341:59
	mul	a3, a4, a0
	add	a3, a3, a2
	addi	a3, a3, 4
	.loc	0 341 17 is_stmt 0              # source.c:341:17
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 342 65 is_stmt 1              # source.c:342:65
	flw	fa5, 776(s2)
	.loc	0 342 17 is_stmt 0              # source.c:342:17
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 343 17 is_stmt 1              # source.c:343:17
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	ld	a3, 224(sp)                     # 8-byte Folded Reload
	.loc	0 344 65                        # source.c:344:65
	flw	fa5, 0(a3)
	.loc	0 346 59                        # source.c:346:59
	slli	a3, a4, 10
	add	a4, s9, a3
	addi	a4, a4, 4
	.loc	0 344 17                        # source.c:344:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 345 17                        # source.c:345:17
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 346 17                        # source.c:346:17
	#APP
	vse32.v	v2, (a4)
	#NO_APP
	ld	s1, 272(sp)                     # 8-byte Folded Reload
	.loc	0 347 65                        # source.c:347:65
	add	a4, a1, s1
	flw	fa5, 0(a4)
	.loc	0 349 65                        # source.c:349:65
	add	a4, a5, s1
	.loc	0 347 17                        # source.c:347:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 348 17                        # source.c:348:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 349 65                        # source.c:349:65
	flw	fa5, 0(a4)
	ld	t2, 240(sp)                     # 8-byte Folded Reload
	.loc	0 341 59                        # source.c:341:59
	mul	a4, t2, a0
	ld	s1, 320(sp)                     # 8-byte Folded Reload
	add	a2, a2, a4
	.loc	0 351 59                        # source.c:351:59
	add	a3, a3, a6
	addi	a3, a3, 4
	.loc	0 349 17                        # source.c:349:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 350 17                        # source.c:350:17
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 351 17                        # source.c:351:17
	#APP
	vse32.v	v2, (a3)
	#NO_APP
	.loc	0 341 59                        # source.c:341:59
	addi	a2, a2, 4
	.loc	0 341 17 is_stmt 0              # source.c:341:17
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 342 65 is_stmt 1              # source.c:342:65
	flw	fa5, 780(s2)
	.loc	0 346 59                        # source.c:346:59
	slli	a2, t2, 10
	.loc	0 342 17                        # source.c:342:17
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 343 17                        # source.c:343:17
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 344 65                        # source.c:344:65
	flw	fa5, 0(t4)
	.loc	0 346 59                        # source.c:346:59
	add	a0, s9, a2
	.loc	0 347 65                        # source.c:347:65
	add	a1, a1, t0
	.loc	0 346 59                        # source.c:346:59
	addi	a0, a0, 4
	.loc	0 344 17                        # source.c:344:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 345 17                        # source.c:345:17
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 346 17                        # source.c:346:17
	#APP
	vse32.v	v2, (a0)
	#NO_APP
	.loc	0 347 65                        # source.c:347:65
	flw	fa5, 0(a1)
	sd	a5, 288(sp)                     # 8-byte Folded Spill
	.loc	0 349 65                        # source.c:349:65
	add	a0, a5, t0
	.loc	0 347 17                        # source.c:347:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 348 17                        # source.c:348:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 349 65                        # source.c:349:65
	flw	fa5, 0(a0)
	.loc	0 351 59                        # source.c:351:59
	add	a2, a2, a6
	.loc	0 349 17                        # source.c:349:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 350 17                        # source.c:350:17
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 351 59                        # source.c:351:59
	addi	a2, a2, 4
	.loc	0 351 17 is_stmt 0              # source.c:351:17
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	.loc	0 362 11 is_stmt 1              # source.c:362:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	mv	a6, t3
	mv	t0, t1
	mv	t1, s0
	li	s5, 576
	ld	t2, 88(sp)                      # 8-byte Folded Reload
.LBB0_36:                               #   Parent Loop BB0_11 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_37 Depth 3
	.loc	0 0 11 is_stmt 0                # source.c:0:11
	slli	s0, t1, 2
	add	a4, s4, s0
	add	a5, s1, s0
	ld	a0, 288(sp)                     # 8-byte Folded Reload
	add	s0, s0, a0
	li	a0, 7
	mv	a1, a6
	mv	a2, a7
	mv	a3, t0
.LBB0_37:                               #   Parent Loop BB0_11 Depth=1
                                        #     Parent Loop BB0_36 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 373 21 is_stmt 1              # source.c:373:21
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 374 69                        # source.c:374:69
	flw	fa5, 768(a4)
	.loc	0 374 21 is_stmt 0              # source.c:374:21
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 375 21 is_stmt 1              # source.c:375:21
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 376 69                        # source.c:376:69
	flw	fa5, 0(a5)
	.loc	0 376 21 is_stmt 0              # source.c:376:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 377 21 is_stmt 1              # source.c:377:21
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 378 21                        # source.c:378:21
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	.loc	0 379 69                        # source.c:379:69
	flw	fa5, 1536(a4)
	.loc	0 379 21 is_stmt 0              # source.c:379:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 380 21 is_stmt 1              # source.c:380:21
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 381 69                        # source.c:381:69
	flw	fa5, 0(s0)
	.loc	0 381 21 is_stmt 0              # source.c:381:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 382 21 is_stmt 1              # source.c:382:21
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 383 21                        # source.c:383:21
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	.loc	0 366 30                        # source.c:366:30
	addi	a3, a3, 72
	addi	a2, a2, 64
	addi	a0, a0, -1
	addi	a1, a1, 64
	.loc	0 366 13 is_stmt 0              # source.c:366:13
	bnez	a0, .LBB0_37
# %bb.38:                               #   in Loop: Header=BB0_36 Depth=2
	.loc	0 363 40 is_stmt 1              # source.c:363:40
	addi	t1, t1, 1
	.loc	0 363 9 is_stmt 0               # source.c:363:9
	addi	t0, t0, 1152
	addi	a7, a7, 1024
	addi	a6, a6, 1024
	bne	t1, ra, .LBB0_36
# %bb.39:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 397 11 is_stmt 1              # source.c:397:11
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	mv	a6, t5
	mv	a7, t2
	mv	t5, t6
	mv	t1, s8
	ld	t0, 176(sp)                     # 8-byte Folded Reload
.LBB0_40:                               #   Parent Loop BB0_11 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_41 Depth 3
	.loc	0 0 11 is_stmt 0                # source.c:0:11
	li	s1, 0
	slli	t3, t0, 2
	addi	t6, s9, 544
	addi	s2, s9, 512
	ld	a0, 192(sp)                     # 8-byte Folded Reload
	addi	a4, a0, 544
	add	t4, s4, t3
	ld	t2, 320(sp)                     # 8-byte Folded Reload
	add	t2, t2, t3
	ld	a1, 288(sp)                     # 8-byte Folded Reload
	add	t3, t3, a1
	addi	a3, a0, 512
	mv	s0, a6
	mv	a2, a7
.LBB0_41:                               #   Parent Loop BB0_11 Depth=1
                                        #     Parent Loop BB0_40 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 408 21 is_stmt 1              # source.c:408:21
	add	a5, t1, s1
	addi	a1, a5, 576
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 409 69                        # source.c:409:69
	flw	fa5, 768(t4)
	.loc	0 409 21 is_stmt 0              # source.c:409:21
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 410 21 is_stmt 1              # source.c:410:21
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 411 69                        # source.c:411:69
	flw	fa5, 0(t2)
	.loc	0 413 21                        # source.c:413:21
	add	a1, s2, t5
	.loc	0 411 21                        # source.c:411:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 412 21                        # source.c:412:21
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 413 21                        # source.c:413:21
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	.loc	0 414 69                        # source.c:414:69
	flw	fa5, 1536(t4)
	.loc	0 414 21 is_stmt 0              # source.c:414:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 415 21 is_stmt 1              # source.c:415:21
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 416 69                        # source.c:416:69
	flw	fa5, 0(t3)
	.loc	0 418 21                        # source.c:418:21
	add	a1, a3, t5
	.loc	0 428 21                        # source.c:428:21
	addi	a5, a5, 608
	.loc	0 416 21                        # source.c:416:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 417 21                        # source.c:417:21
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 418 21                        # source.c:418:21
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	.loc	0 428 21                        # source.c:428:21
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	.loc	0 429 69                        # source.c:429:69
	flw	fa5, 768(t4)
	.loc	0 429 21 is_stmt 0              # source.c:429:21
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 430 21 is_stmt 1              # source.c:430:21
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 431 69                        # source.c:431:69
	flw	fa5, 0(t2)
	.loc	0 433 21                        # source.c:433:21
	add	a1, t6, t5
	.loc	0 431 21                        # source.c:431:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 432 21                        # source.c:432:21
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 433 21                        # source.c:433:21
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	.loc	0 434 69                        # source.c:434:69
	flw	fa5, 1536(t4)
	.loc	0 438 21                        # source.c:438:21
	add	a1, a4, t5
	.loc	0 439 21                        # source.c:439:21
	add	a5, a0, t5
	.loc	0 401 30                        # source.c:401:30
	addi	s1, s1, 72
	.loc	0 434 21                        # source.c:434:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 435 21                        # source.c:435:21
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 436 69                        # source.c:436:69
	flw	fa5, 0(t3)
	.loc	0 401 30                        # source.c:401:30
	addi	t6, t6, 64
	addi	s2, s2, 64
	addi	a4, a4, 64
	.loc	0 436 21                        # source.c:436:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 437 21                        # source.c:437:21
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 438 21                        # source.c:438:21
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	.loc	0 440 21                        # source.c:440:21
	addi	a1, a5, 64
	.loc	0 439 21                        # source.c:439:21
	#APP
	vlse32.v	v1, (a5), s11
	#NO_APP
	.loc	0 440 21                        # source.c:440:21
	#APP
	vlse32.v	v2, (a1), s11
	#NO_APP
	.loc	0 442 21                        # source.c:442:21
	addi	a1, a5, 4
	.loc	0 445 21                        # source.c:445:21
	addi	a5, a5, 68
	.loc	0 441 21                        # source.c:441:21
	#APP
	vmfle.vv	v31, v2, v1
	#NO_APP
	.loc	0 442 21                        # source.c:442:21
	#APP
	vlse32.v	v3, (a1), s11
	#NO_APP
	.loc	0 443 21                        # source.c:443:21
	#APP
	vmfle.vv	v30, v3, v1
	#NO_APP
	.loc	0 444 21                        # source.c:444:21
	#APP
	vmand.mm	v29, v31, v30
	#NO_APP
	.loc	0 445 21                        # source.c:445:21
	#APP
	vlse32.v	v4, (a5), s11
	#NO_APP
	.loc	0 446 21                        # source.c:446:21
	#APP
	vmfle.vv	v30, v4, v1
	#NO_APP
	.loc	0 447 21                        # source.c:447:21
	#APP
	vmand.mm	v28, v29, v30
	#NO_APP
	.loc	0 448 21                        # source.c:448:21
	#APP
	vmv.v.x	v5, s3
	#NO_APP
	.loc	0 449 21                        # source.c:449:21
	#APP
	vmfle.vv	v30, v3, v2
	#NO_APP
	.loc	0 450 21                        # source.c:450:21
	#APP
	vmfle.vv	v29, v4, v2
	#NO_APP
	.loc	0 451 21                        # source.c:451:21
	#APP
	vmand.mm	v27, v30, v29
	#NO_APP
	.loc	0 452 21                        # source.c:452:21
	#APP
	vmv.v.x	v6, s10
	#NO_APP
	.loc	0 453 21                        # source.c:453:21
	#APP
	vmfle.vv	v30, v4, v3
	#NO_APP
	.loc	0 454 21                        # source.c:454:21
	#APP
	vmv.v.x	v7, s6
	#NO_APP
	.loc	0 455 21                        # source.c:455:21
	#APP
	vmv.v.x	v8, s7
	#NO_APP
	.loc	0 456 21                        # source.c:456:21
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v9, v8, v7, v0
	#NO_APP
	.loc	0 457 21                        # source.c:457:21
	#APP
	vmmv.m	v0, v27
	vmerge.vvm	v7, v9, v6, v0
	#NO_APP
	.loc	0 458 21                        # source.c:458:21
	#APP
	vmmv.m	v0, v28
	vmerge.vvm	v6, v7, v5, v0
	#NO_APP
	.loc	0 459 21                        # source.c:459:21
	#APP
	vse32.v	v6, (a2)
	#NO_APP
	.loc	0 460 21                        # source.c:460:21
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v5, v2, v1, v0
	#NO_APP
	.loc	0 461 21                        # source.c:461:21
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v1, v4, v3, v0
	#NO_APP
	.loc	0 462 21                        # source.c:462:21
	#APP
	vmfle.vv	v31, v1, v5
	#NO_APP
	.loc	0 463 21                        # source.c:463:21
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v5, v0
	#NO_APP
	.loc	0 464 21                        # source.c:464:21
	#APP
	vse32.v	v2, (s0)
	#NO_APP
	.loc	0 401 30                        # source.c:401:30
	addi	a3, a3, 64
	addi	a0, a0, 128
	addi	a2, a2, 32
	addi	s0, s0, 32
	.loc	0 401 13 is_stmt 0              # source.c:401:13
	bne	s1, s5, .LBB0_41
# %bb.42:                               #   in Loop: Header=BB0_40 Depth=2
	.loc	0 398 40 is_stmt 1              # source.c:398:40
	addi	t0, t0, 1
	.loc	0 398 9 is_stmt 0               # source.c:398:9
	addi	t1, t1, 1152
	addi	t5, t5, 1024
	addi	a7, a7, 256
	addi	a6, a6, 256
	bne	t0, ra, .LBB0_40
# %bb.43:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 0 9                           # source.c:0:9
	ld	a1, 96(sp)                      # 8-byte Folded Reload
	ld	s9, 104(sp)                     # 8-byte Folded Reload
	ld	t1, 136(sp)                     # 8-byte Folded Reload
	ld	t2, 144(sp)                     # 8-byte Folded Reload
	ld	t3, 152(sp)                     # 8-byte Folded Reload
	ld	t4, 160(sp)                     # 8-byte Folded Reload
	ld	a2, 168(sp)                     # 8-byte Folded Reload
	ld	t6, 112(sp)                     # 8-byte Folded Reload
	ld	s2, 120(sp)                     # 8-byte Folded Reload
	ld	s5, 128(sp)                     # 8-byte Folded Reload
	ld	a0, 176(sp)                     # 8-byte Folded Reload
	ld	a7, 320(sp)                     # 8-byte Folded Reload
	sd	ra, 184(sp)                     # 8-byte Folded Spill
.LBB0_44:                               #   Parent Loop BB0_11 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_45 Depth 3
                                        #         Child Loop BB0_46 Depth 4
                                        #         Child Loop BB0_48 Depth 4
	sd	a0, 200(sp)                     # 8-byte Folded Spill
	slli	a3, a0, 2
	add	a0, a7, a3
	sd	a0, 296(sp)                     # 8-byte Folded Spill
	add	a5, s4, a3
	ld	a0, 288(sp)                     # 8-byte Folded Reload
	sd	a3, 304(sp)                     # 8-byte Folded Spill
	add	a0, a0, a3
	li	a4, 63
	sd	a1, 280(sp)                     # 8-byte Folded Spill
	mv	ra, a1
	sd	s9, 272(sp)                     # 8-byte Folded Spill
	sd	t1, 264(sp)                     # 8-byte Folded Spill
	sd	t2, 256(sp)                     # 8-byte Folded Spill
	sd	t3, 248(sp)                     # 8-byte Folded Spill
	sd	t4, 240(sp)                     # 8-byte Folded Spill
	sd	a2, 232(sp)                     # 8-byte Folded Spill
	mv	s4, a2
	sd	t6, 224(sp)                     # 8-byte Folded Spill
	sd	s2, 216(sp)                     # 8-byte Folded Spill
	sd	s5, 208(sp)                     # 8-byte Folded Spill
.LBB0_45:                               #   Parent Loop BB0_11 Depth=1
                                        #     Parent Loop BB0_44 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_46 Depth 4
                                        #         Child Loop BB0_48 Depth 4
	ld	a1, 296(sp)                     # 8-byte Folded Reload
	.loc	0 479 36 is_stmt 1              # source.c:479:36
	flw	fa5, 0(a1)
	.loc	0 479 24 is_stmt 0              # source.c:479:24
	addi	a1, a4, -62
	.loc	0 479 11                        # source.c:479:11
	slli	a1, a1, 8
	ld	a2, 304(sp)                     # 8-byte Folded Reload
	add	a7, a7, a2
	add	a7, a7, a1
	.loc	0 479 34                        # source.c:479:34
	fsw	fa5, 0(a7)
	.loc	0 483 15 is_stmt 1              # source.c:483:15
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a2, 8
	mv	s0, t6
	mv	a3, s2
	mv	a1, s5
.LBB0_46:                               #   Parent Loop BB0_11 Depth=1
                                        #     Parent Loop BB0_44 Depth=2
                                        #       Parent Loop BB0_45 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 491 21                        # source.c:491:21
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 492 69                        # source.c:492:69
	flw	fa5, 768(a5)
	.loc	0 492 21 is_stmt 0              # source.c:492:21
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 493 21 is_stmt 1              # source.c:493:21
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 494 69                        # source.c:494:69
	flw	fa5, 0(a7)
	.loc	0 494 21 is_stmt 0              # source.c:494:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 495 21 is_stmt 1              # source.c:495:21
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 496 21                        # source.c:496:21
	#APP
	vse32.v	v2, (a3)
	#NO_APP
	.loc	0 497 69                        # source.c:497:69
	flw	fa5, 1536(a5)
	.loc	0 497 21 is_stmt 0              # source.c:497:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 498 21 is_stmt 1              # source.c:498:21
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 499 69                        # source.c:499:69
	flw	fa5, 0(a0)
	.loc	0 499 21 is_stmt 0              # source.c:499:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 500 21 is_stmt 1              # source.c:500:21
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 501 21                        # source.c:501:21
	#APP
	vse32.v	v2, (s0)
	#NO_APP
	.loc	0 484 23                        # source.c:484:23
	addi	a1, a1, 72
	addi	a3, a3, 64
	addi	a2, a2, -1
	addi	s0, s0, 64
	.loc	0 484 13 is_stmt 0              # source.c:484:13
	bnez	a2, .LBB0_46
# %bb.47:                               #   in Loop: Header=BB0_45 Depth=3
	.loc	0 0 13                          # source.c:0:13
	li	s0, 0
	.loc	0 512 15 is_stmt 1              # source.c:512:15
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	li	a6, -1024
	mv	a2, ra
	mv	t0, s9
	mv	t5, s4
	li	s1, 512
.LBB0_48:                               #   Parent Loop BB0_11 Depth=1
                                        #     Parent Loop BB0_44 Depth=2
                                        #       Parent Loop BB0_45 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 520 21                        # source.c:520:21
	addi	a1, t5, -32
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 521 69                        # source.c:521:69
	flw	fa5, 768(a5)
	.loc	0 521 21 is_stmt 0              # source.c:521:21
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 522 21 is_stmt 1              # source.c:522:21
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 523 69                        # source.c:523:69
	flw	fa5, 0(a7)
	.loc	0 525 21                        # source.c:525:21
	add	a1, t3, s0
	.loc	0 523 21                        # source.c:523:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 524 21                        # source.c:524:21
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 525 21                        # source.c:525:21
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	.loc	0 526 69                        # source.c:526:69
	flw	fa5, 1536(a5)
	.loc	0 526 21 is_stmt 0              # source.c:526:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 527 21 is_stmt 1              # source.c:527:21
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 528 69                        # source.c:528:69
	flw	fa5, 0(a0)
	.loc	0 530 21                        # source.c:530:21
	add	a1, t1, s0
	.loc	0 528 21                        # source.c:528:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 529 21                        # source.c:529:21
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 530 21                        # source.c:530:21
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	.loc	0 540 21                        # source.c:540:21
	#APP
	vle32.v	v1, (t5)
	#NO_APP
	.loc	0 541 69                        # source.c:541:69
	flw	fa5, 768(a5)
	.loc	0 541 21 is_stmt 0              # source.c:541:21
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 542 21 is_stmt 1              # source.c:542:21
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 543 69                        # source.c:543:69
	flw	fa5, 0(a7)
	.loc	0 545 21                        # source.c:545:21
	add	a1, t4, s0
	.loc	0 543 21                        # source.c:543:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 544 21                        # source.c:544:21
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 545 21                        # source.c:545:21
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	.loc	0 546 69                        # source.c:546:69
	flw	fa5, 1536(a5)
	.loc	0 546 21 is_stmt 0              # source.c:546:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 547 21 is_stmt 1              # source.c:547:21
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 548 69                        # source.c:548:69
	flw	fa5, 0(a0)
	.loc	0 550 21                        # source.c:550:21
	add	a1, t2, s0
	.loc	0 551 21                        # source.c:551:21
	add	a3, t1, a6
	.loc	0 548 21                        # source.c:548:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 549 21                        # source.c:549:21
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 550 21                        # source.c:550:21
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	.loc	0 551 21                        # source.c:551:21
	addi	a1, a3, 512
	#APP
	vlse32.v	v1, (a1), s11
	#NO_APP
	.loc	0 552 21                        # source.c:552:21
	addi	a1, a3, 576
	#APP
	vlse32.v	v2, (a1), s11
	#NO_APP
	.loc	0 554 21                        # source.c:554:21
	addi	a1, a3, 516
	.loc	0 557 21                        # source.c:557:21
	addi	a3, a3, 580
	.loc	0 513 23                        # source.c:513:23
	addi	t5, t5, 72
	.loc	0 553 21                        # source.c:553:21
	#APP
	vmfle.vv	v31, v2, v1
	#NO_APP
	.loc	0 554 21                        # source.c:554:21
	#APP
	vlse32.v	v3, (a1), s11
	#NO_APP
	.loc	0 555 21                        # source.c:555:21
	#APP
	vmfle.vv	v30, v3, v1
	#NO_APP
	.loc	0 556 21                        # source.c:556:21
	#APP
	vmand.mm	v29, v31, v30
	#NO_APP
	.loc	0 557 21                        # source.c:557:21
	#APP
	vlse32.v	v4, (a3), s11
	#NO_APP
	.loc	0 558 21                        # source.c:558:21
	#APP
	vmfle.vv	v30, v4, v1
	#NO_APP
	.loc	0 559 21                        # source.c:559:21
	#APP
	vmand.mm	v28, v29, v30
	#NO_APP
	.loc	0 560 21                        # source.c:560:21
	#APP
	vmv.v.x	v5, s3
	#NO_APP
	.loc	0 561 21                        # source.c:561:21
	#APP
	vmfle.vv	v30, v3, v2
	#NO_APP
	.loc	0 562 21                        # source.c:562:21
	#APP
	vmfle.vv	v29, v4, v2
	#NO_APP
	.loc	0 563 21                        # source.c:563:21
	#APP
	vmand.mm	v27, v30, v29
	#NO_APP
	.loc	0 564 21                        # source.c:564:21
	#APP
	vmv.v.x	v6, s10
	#NO_APP
	.loc	0 565 21                        # source.c:565:21
	#APP
	vmfle.vv	v30, v4, v3
	#NO_APP
	.loc	0 566 21                        # source.c:566:21
	#APP
	vmv.v.x	v7, s6
	#NO_APP
	.loc	0 567 21                        # source.c:567:21
	#APP
	vmv.v.x	v8, s7
	#NO_APP
	.loc	0 568 21                        # source.c:568:21
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v9, v8, v7, v0
	#NO_APP
	.loc	0 569 21                        # source.c:569:21
	#APP
	vmmv.m	v0, v27
	vmerge.vvm	v7, v9, v6, v0
	#NO_APP
	.loc	0 570 21                        # source.c:570:21
	#APP
	vmmv.m	v0, v28
	vmerge.vvm	v6, v7, v5, v0
	#NO_APP
	.loc	0 571 21                        # source.c:571:21
	#APP
	vse32.v	v6, (t0)
	#NO_APP
	.loc	0 572 21                        # source.c:572:21
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v5, v2, v1, v0
	#NO_APP
	.loc	0 573 21                        # source.c:573:21
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v1, v4, v3, v0
	#NO_APP
	.loc	0 574 21                        # source.c:574:21
	#APP
	vmfle.vv	v31, v1, v5
	#NO_APP
	.loc	0 575 21                        # source.c:575:21
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v5, v0
	#NO_APP
	.loc	0 576 21                        # source.c:576:21
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	.loc	0 513 23                        # source.c:513:23
	addi	s0, s0, 64
	addi	a6, a6, 128
	addi	t0, t0, 32
	addi	a2, a2, 32
	.loc	0 513 13 is_stmt 0              # source.c:513:13
	bne	s0, s1, .LBB0_48
# %bb.49:                               #   in Loop: Header=BB0_45 Depth=3
	.loc	0 477 35 is_stmt 1              # source.c:477:35
	addi	a4, a4, 1
	lui	a2, 18
	.loc	0 477 9 is_stmt 0               # source.c:477:9
	add	s5, s5, a2
	lui	a1, 16
	add	s2, s2, a1
	add	t6, t6, a1
	add	s4, s4, a2
	add	t4, t4, a1
	add	t3, t3, a1
	add	t2, t2, a1
	add	t1, t1, a1
	lui	a1, 4
	add	s9, s9, a1
	add	ra, ra, a1
	li	a1, 94
	ld	a7, 320(sp)                     # 8-byte Folded Reload
	bne	a4, a1, .LBB0_45
# %bb.50:                               #   in Loop: Header=BB0_44 Depth=2
	.loc	0 0 9                           # source.c:0:9
	ld	a0, 200(sp)                     # 8-byte Folded Reload
	.loc	0 475 49 is_stmt 1              # source.c:475:49
	addi	a0, a0, 1
	ld	s5, 208(sp)                     # 8-byte Folded Reload
	.loc	0 475 7 is_stmt 0               # source.c:475:7
	addi	s5, s5, 1152
	ld	s2, 216(sp)                     # 8-byte Folded Reload
	addi	s2, s2, 1024
	ld	t6, 224(sp)                     # 8-byte Folded Reload
	addi	t6, t6, 1024
	ld	a2, 232(sp)                     # 8-byte Folded Reload
	addi	a2, a2, 1152
	ld	t4, 240(sp)                     # 8-byte Folded Reload
	addi	t4, t4, 1024
	ld	t3, 248(sp)                     # 8-byte Folded Reload
	addi	t3, t3, 1024
	ld	t2, 256(sp)                     # 8-byte Folded Reload
	addi	t2, t2, 1024
	ld	t1, 264(sp)                     # 8-byte Folded Reload
	addi	t1, t1, 1024
	ld	s9, 272(sp)                     # 8-byte Folded Reload
	addi	s9, s9, 256
	ld	a1, 280(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 256
	ld	s4, 312(sp)                     # 8-byte Folded Reload
	ld	ra, 184(sp)                     # 8-byte Folded Reload
	bne	a0, ra, .LBB0_44
# %bb.51:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 0 7                           # source.c:0:7
	ld	a3, 16(sp)                      # 8-byte Folded Reload
	.loc	0 143 30 is_stmt 1              # source.c:143:30
	addi	a3, a3, 1
	ld	a4, 176(sp)                     # 8-byte Folded Reload
	.loc	0 143 5 is_stmt 0               # source.c:143:5
	addi	a4, a4, 4
	addi	ra, ra, 4
	ld	a0, 0(sp)                       # 8-byte Folded Reload
	add	s8, s8, a0
	ld	s9, 40(sp)                      # 8-byte Folded Reload
	add	s9, s9, a0
	ld	t0, 32(sp)                      # 8-byte Folded Reload
	add	t0, t0, a0
	ld	a6, 24(sp)                      # 8-byte Folded Reload
	add	a6, a6, a0
	ld	t1, 80(sp)                      # 8-byte Folded Reload
	add	t1, t1, a0
	lui	a2, 1
	ld	a7, 64(sp)                      # 8-byte Folded Reload
	add	a7, a7, a2
	ld	t3, 56(sp)                      # 8-byte Folded Reload
	add	t3, t3, a2
	ld	t6, 48(sp)                      # 8-byte Folded Reload
	add	t6, t6, a2
	ld	t4, 88(sp)                      # 8-byte Folded Reload
	addi	t4, t4, 1024
	ld	t5, 72(sp)                      # 8-byte Folded Reload
	addi	t5, t5, 1024
	ld	a1, 128(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 128(sp)                     # 8-byte Folded Spill
	ld	a1, 120(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	sd	a1, 120(sp)                     # 8-byte Folded Spill
	ld	a1, 112(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	sd	a1, 112(sp)                     # 8-byte Folded Spill
	ld	a1, 168(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 168(sp)                     # 8-byte Folded Spill
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	sd	a0, 160(sp)                     # 8-byte Folded Spill
	ld	a0, 152(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	sd	a0, 152(sp)                     # 8-byte Folded Spill
	ld	a0, 144(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	sd	a0, 144(sp)                     # 8-byte Folded Spill
	ld	a0, 136(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	sd	a0, 136(sp)                     # 8-byte Folded Spill
	ld	a0, 104(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 1024
	sd	a0, 104(sp)                     # 8-byte Folded Spill
	ld	a0, 96(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 1024
	sd	a0, 96(sp)                      # 8-byte Folded Spill
	li	t2, 63
	li	a0, 16
	lui	s0, 18
	bne	a3, a0, .LBB0_11
	j	.LBB0_56
.LBB0_52:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 277 33 is_stmt 1              # source.c:277:33
	fmv.s	fa0, fa5
	mv	s0, ra
	mv	s1, a5
	call	sqrtf
.Ltmp1:
	.loc	0 0 33 is_stmt 0                # source.c:0:33
	mv	a5, s1
	ld	s1, 280(sp)                     # 8-byte Folded Reload
	ld	t2, 288(sp)                     # 8-byte Folded Reload
	ld	t6, 48(sp)                      # 8-byte Folded Reload
	ld	t3, 56(sp)                      # 8-byte Folded Reload
	ld	a7, 64(sp)                      # 8-byte Folded Reload
	ld	t5, 72(sp)                      # 8-byte Folded Reload
	mv	ra, s0
	ld	t1, 80(sp)                      # 8-byte Folded Reload
	j	.LBB0_32
.LBB0_53:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 277 33                        # source.c:277:33
	fmv.s	fa0, fa5
	mv	s0, ra
	mv	s1, a5
	call	sqrtf
.Ltmp2:
	.loc	0 0 33                          # source.c:0:33
	ld	a3, 264(sp)                     # 8-byte Folded Reload
	mv	a5, s1
	ld	s1, 280(sp)                     # 8-byte Folded Reload
	ld	t2, 288(sp)                     # 8-byte Folded Reload
	ld	t6, 48(sp)                      # 8-byte Folded Reload
	ld	t3, 56(sp)                      # 8-byte Folded Reload
	ld	a7, 64(sp)                      # 8-byte Folded Reload
	ld	t5, 72(sp)                      # 8-byte Folded Reload
	mv	ra, s0
	ld	a1, 320(sp)                     # 8-byte Folded Reload
	ld	t1, 80(sp)                      # 8-byte Folded Reload
	j	.LBB0_33
.LBB0_54:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 277 33                        # source.c:277:33
	fmv.s	fa0, fa5
	mv	s0, ra
	mv	s1, a5
	call	sqrtf
.Ltmp3:
	.loc	0 0 33                          # source.c:0:33
	ld	a2, 272(sp)                     # 8-byte Folded Reload
	mv	a5, s1
	ld	s1, 280(sp)                     # 8-byte Folded Reload
	ld	t2, 288(sp)                     # 8-byte Folded Reload
	ld	t6, 48(sp)                      # 8-byte Folded Reload
	ld	t3, 56(sp)                      # 8-byte Folded Reload
	ld	a7, 64(sp)                      # 8-byte Folded Reload
	ld	t5, 72(sp)                      # 8-byte Folded Reload
	mv	ra, s0
	ld	a1, 320(sp)                     # 8-byte Folded Reload
	ld	t1, 80(sp)                      # 8-byte Folded Reload
	j	.LBB0_34
.LBB0_55:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 277 33                        # source.c:277:33
	fmv.s	fa0, fa5
	mv	s0, ra
	mv	s1, t0
	call	sqrtf
.Ltmp4:
	.loc	0 0 33                          # source.c:0:33
	mv	t0, s1
	ld	s1, 280(sp)                     # 8-byte Folded Reload
	ld	t2, 288(sp)                     # 8-byte Folded Reload
	ld	t6, 48(sp)                      # 8-byte Folded Reload
	ld	t3, 56(sp)                      # 8-byte Folded Reload
	ld	a7, 64(sp)                      # 8-byte Folded Reload
	ld	t5, 72(sp)                      # 8-byte Folded Reload
	mv	ra, s0
	ld	a1, 320(sp)                     # 8-byte Folded Reload
	ld	t1, 80(sp)                      # 8-byte Folded Reload
	j	.LBB0_35
.LBB0_56:
	.loc	0 591 1 epilogue_begin is_stmt 1 # source.c:591:1
	ld	ra, 472(sp)                     # 8-byte Folded Reload
	ld	s0, 464(sp)                     # 8-byte Folded Reload
	ld	s1, 456(sp)                     # 8-byte Folded Reload
	ld	s2, 448(sp)                     # 8-byte Folded Reload
	ld	s3, 440(sp)                     # 8-byte Folded Reload
	ld	s4, 432(sp)                     # 8-byte Folded Reload
	ld	s5, 424(sp)                     # 8-byte Folded Reload
	ld	s6, 416(sp)                     # 8-byte Folded Reload
	ld	s7, 408(sp)                     # 8-byte Folded Reload
	ld	s8, 400(sp)                     # 8-byte Folded Reload
	ld	s9, 392(sp)                     # 8-byte Folded Reload
	ld	s10, 384(sp)                    # 8-byte Folded Reload
	ld	s11, 376(sp)                    # 8-byte Folded Reload
	fld	fs0, 368(sp)                    # 8-byte Folded Reload
	fld	fs1, 360(sp)                    # 8-byte Folded Reload
	fld	fs2, 352(sp)                    # 8-byte Folded Reload
	fld	fs3, 344(sp)                    # 8-byte Folded Reload
	fld	fs4, 336(sp)                    # 8-byte Folded Reload
	fld	fs5, 328(sp)                    # 8-byte Folded Reload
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
	addi	sp, sp, 480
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
	.zero	2670592
	.size	I, 2670592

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
	.zero	2359296
	.size	O, 2359296

	.type	R,@object                       # @R
	.section	.bss.R,"aw",@nobits
	.globl	R
	.p2align	2, 0x0
R:
	.zero	2359296
	.size	R, 2359296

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
	.asciz	"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/fusion/four_variants_20261116/validation_simple_placement/FLAT_H2_simple" # string offset=114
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
