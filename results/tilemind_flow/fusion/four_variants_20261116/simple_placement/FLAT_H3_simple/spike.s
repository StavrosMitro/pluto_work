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
	.file	0 "/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/fusion/four_variants_20261116/validation_simple_placement/FLAT_H3_simple" "source.c" md5 0x11ea88d0e9d59cf12b87226e6a800027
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
	li	a4, 0
	li	s6, 0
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
	li	s7, 1152
	lui	t2, 18
	fmv.w.x	fs0, zero
	addiw	s3, a0, 1536
	addi	t4, a1, %pcrel_lo(.Lpcrel_hi0)
	addi	a7, a2, %pcrel_lo(.Lpcrel_hi1)
	addi	s5, a3, %pcrel_lo(.Lpcrel_hi2)
	li	s11, 257
	li	s8, 64
	mv	t0, t4
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	.loc	0 0 9 is_stmt 0                 # source.c:0:9
	sd	a5, 128(sp)                     # 8-byte Folded Spill
	li	s4, 0
	sd	a4, 144(sp)                     # 8-byte Folded Spill
	.loc	0 67 11 is_stmt 1               # source.c:67:11
	mul	ra, a4, s1
	add	t1, ra, s3
	mv	a6, t0
	sd	s6, 136(sp)                     # 8-byte Folded Spill
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	.loc	0 0 11 is_stmt 0                # source.c:0:11
	li	s10, 0
	.loc	0 70 15 is_stmt 1               # source.c:70:15
	mul	a3, s4, s3
	add	ra, t1, a3
	mul	a5, s6, t2
	mv	t5, a7
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	.loc	0 0 15 is_stmt 0                # source.c:0:15
	li	a4, 0
	li	a0, 0
	slli	a2, s10, 2
	add	a2, a2, s5
	mul	a1, s10, s7
	mv	s9, a6
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_5 Depth 5
	.loc	0 79 59 is_stmt 1               # source.c:79:59
	flw	fa5, 0(a2)
	mv	t3, a0
	.loc	0 79 19 is_stmt 0               # source.c:79:19
	#APP
	vfmv.v.f	v0, fa5
	#NO_APP
	.loc	0 79 59                         # source.c:79:59
	slli	a0, a4, 6
	add	a0, a0, ra
	add	a0, a0, t4
	mv	s0, t5
	mv	s1, s9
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
	addi	a3, s1, 72
	.loc	0 83 21                         # source.c:83:21
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	.loc	0 84 21                         # source.c:84:21
	#APP
	vle32.v	v2, (a3)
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
	addi	a3, s1, 144
	#APP
	vle32.v	v1, (a3)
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
	bne	s1, a0, .LBB0_5
# %bb.6:                                #   in Loop: Header=BB0_4 Depth=4
.Lpcrel_hi3:
	.loc	0 102 61 is_stmt 1              # source.c:102:61
	auipc	a0, %pcrel_hi(O)
	slli	a3, t3, 2
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi3)
	add	s0, a1, a3
	add	a0, a0, a5
	add	a0, a0, s0
.Lpcrel_hi4:
	.loc	0 104 61                        # source.c:104:61
	auipc	s0, %pcrel_hi(R)
	addi	s2, s0, %pcrel_lo(.Lpcrel_hi4)
	add	a3, a3, a1
	.loc	0 102 19                        # source.c:102:19
	#APP
	vse32.v	v0, (a0)
	#NO_APP
	.loc	0 104 61                        # source.c:104:61
	add	a0, s2, a5
	.loc	0 103 19                        # source.c:103:19
	#APP
	vfmax.vf	v0, v0, fs0
	#NO_APP
	.loc	0 104 61                        # source.c:104:61
	add	a0, a0, a3
	.loc	0 104 19 is_stmt 0              # source.c:104:19
	#APP
	vse32.v	v0, (a0)
	#NO_APP
	.loc	0 77 68 is_stmt 1               # source.c:77:68
	addi	a0, t3, 16
	.loc	0 77 17 is_stmt 0               # source.c:77:17
	addi	s9, s9, 64
	addi	a4, a4, 1
	bltu	t3, s11, .LBB0_4
# %bb.7:                                #   in Loop: Header=BB0_3 Depth=3
	.loc	0 70 43 is_stmt 1               # source.c:70:43
	addi	s10, s10, 1
	.loc	0 70 15 is_stmt 0               # source.c:70:15
	addi	a0, t5, 2047
	addi	t5, a0, 257
	bne	s10, s8, .LBB0_3
# %bb.8:                                #   in Loop: Header=BB0_2 Depth=2
	.loc	0 67 53 is_stmt 1               # source.c:67:53
	addi	s6, s6, 1
	.loc	0 67 11 is_stmt 0               # source.c:67:11
	add	a6, a6, s3
	addi	s4, s4, 1
	bne	s6, t6, .LBB0_2
# %bb.9:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 11                          # source.c:0:11
	ld	a5, 128(sp)                     # 8-byte Folded Reload
	.loc	0 64 25 is_stmt 1               # source.c:64:25
	addiw	a5, a5, 1
	ld	s6, 136(sp)                     # 8-byte Folded Reload
	.loc	0 64 7 is_stmt 0                # source.c:64:7
	addi	s6, s6, 8
	addi	t6, t6, 8
	lui	s1, 163
	add	t0, t0, s1
	ld	a4, 144(sp)                     # 8-byte Folded Reload
	addi	a4, a4, 1
	li	a0, 4
	bne	a5, a0, .LBB0_1
# %bb.10:
	.loc	0 0 7                           # source.c:0:7
	li	s0, 0
	li	t2, 0
	lui	s7, 18
.Lpcrel_hi5:
	auipc	a0, %pcrel_hi(Xnorm)
	lui	s6, 16
.Lpcrel_hi6:
	auipc	a1, %pcrel_hi(Y)
	addi	a7, s5, 768
	addi	t0, s2, 4
	addi	t1, s2, 72
.Lpcrel_hi7:
	auipc	a2, %pcrel_hi(.L_MergedGlobals.1)
.Lpcrel_hi8:
	auipc	a3, %pcrel_hi(bn_invstd)
	lui	a4, 233472
	li	s11, 63
	lui	a5, 260096
	li	t3, 32
	li	s8, 94
	li	s1, 9
	add	t4, s2, s7
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi5)
	addi	ra, a1, %pcrel_lo(.Lpcrel_hi6)
	addi	s9, a2, %pcrel_lo(.Lpcrel_hi7)
	addi	s4, a3, %pcrel_lo(.Lpcrel_hi8)
	fmv.w.x	fs1, a4
	fmv.w.x	fs2, a5
	slli	s1, s1, 10
	sd	s1, 0(sp)                       # 8-byte Folded Spill
	add	t5, a0, s6
	add	t6, ra, s6
	addi	a1, a0, 4
	sd	a1, 144(sp)                     # 8-byte Folded Spill
	addi	a1, ra, 4
	sd	a1, 136(sp)                     # 8-byte Folded Spill
	sd	a0, 8(sp)                       # 8-byte Folded Spill
	addi	a0, a0, 64
	sd	a0, 128(sp)                     # 8-byte Folded Spill
	addi	a0, ra, 64
	sd	a0, 120(sp)                     # 8-byte Folded Spill
	li	s3, 8
	sd	ra, 16(sp)                      # 8-byte Folded Spill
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
	.loc	0 147 11 is_stmt 1              # source.c:147:11
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	.loc	0 150 55                        # source.c:150:55
	slli	a0, s0, 5
	.loc	0 149 13                        # source.c:149:13
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	.loc	0 150 55                        # source.c:150:55
	add	a0, a0, s5
	addi	a6, a0, 256
	.loc	0 150 13 is_stmt 0              # source.c:150:13
	#APP
	vse32.v	v1, (a6)
	#NO_APP
	.loc	0 160 13 is_stmt 1              # source.c:160:13
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	.loc	0 161 55                        # source.c:161:55
	addi	a1, a0, 512
	.loc	0 161 13 is_stmt 0              # source.c:161:13
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	.loc	0 169 11 is_stmt 1              # source.c:169:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 144 16                        # source.c:144:16
	slli	s10, s0, 3
	mv	a0, s2
	mv	a3, t2
.LBB0_12:                               #   Parent Loop BB0_11 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_13 Depth 3
	.loc	0 177 51                        # source.c:177:51
	slli	a4, a3, 2
	add	a4, a4, s5
	flw	fa5, 512(a4)
	.loc	0 177 11 is_stmt 0              # source.c:177:11
	#APP
	vfmv.s.f	v0, fa5
	#NO_APP
	li	a5, 32
	mv	a2, a0
.LBB0_13:                               #   Parent Loop BB0_11 Depth=1
                                        #     Parent Loop BB0_12 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 184 17 is_stmt 1              # source.c:184:17
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	s1, a2, 72
	.loc	0 185 17                        # source.c:185:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 184 17                        # source.c:184:17
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a2, 144
	.loc	0 185 17                        # source.c:185:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 184 17                        # source.c:184:17
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a2, 216
	.loc	0 185 17                        # source.c:185:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 184 17                        # source.c:184:17
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a2, 288
	.loc	0 185 17                        # source.c:185:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 184 17                        # source.c:184:17
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a2, 360
	.loc	0 185 17                        # source.c:185:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 184 17                        # source.c:184:17
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a2, 432
	.loc	0 185 17                        # source.c:185:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 184 17                        # source.c:184:17
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a2, 504
	.loc	0 185 17                        # source.c:185:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 184 17                        # source.c:184:17
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a2, 576
	.loc	0 185 17                        # source.c:185:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 184 17                        # source.c:184:17
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a2, 648
	.loc	0 185 17                        # source.c:185:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 184 17                        # source.c:184:17
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a2, 720
	.loc	0 185 17                        # source.c:185:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 184 17                        # source.c:184:17
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a2, 792
	.loc	0 185 17                        # source.c:185:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 184 17                        # source.c:184:17
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a2, 864
	.loc	0 185 17                        # source.c:185:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 184 17                        # source.c:184:17
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a2, 936
	.loc	0 185 17                        # source.c:185:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 184 17                        # source.c:184:17
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a2, 1008
	.loc	0 185 17                        # source.c:185:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 184 17                        # source.c:184:17
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	.loc	0 185 17                        # source.c:185:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 184 17                        # source.c:184:17
	addi	s1, a2, 1080
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	.loc	0 185 17                        # source.c:185:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 178 27                        # source.c:178:27
	addi	a5, a5, -1
	add	a2, a2, s7
	.loc	0 178 11 is_stmt 0              # source.c:178:11
	bnez	a5, .LBB0_13
# %bb.14:                               #   in Loop: Header=BB0_12 Depth=2
	.loc	0 192 11 is_stmt 1              # source.c:192:11
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	.loc	0 170 40                        # source.c:170:40
	addi	a3, a3, 1
	.loc	0 192 11                        # source.c:192:11
	fsw	fa5, 512(a4)
	.loc	0 170 9                         # source.c:170:9
	addi	a0, a0, 1152
	bne	a3, s3, .LBB0_12
# %bb.15:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 200 11                        # source.c:200:11
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	.loc	0 205 55                        # source.c:205:55
	slli	a3, s10, 2
.Lpcrel_hi9:
	auipc	a0, %pcrel_hi(.LCPI0_0)
.Lpcrel_hi10:
	auipc	a2, %pcrel_hi(.LCPI0_1)
	.loc	0 202 13                        # source.c:202:13
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	sd	a3, 112(sp)                     # 8-byte Folded Spill
	.loc	0 205 55                        # source.c:205:55
	add	a3, a3, s5
	flw	fs4, %pcrel_lo(.Lpcrel_hi9)(a0)
	flw	fs3, %pcrel_lo(.Lpcrel_hi10)(a2)
	.loc	0 203 13                        # source.c:203:13
	#APP
	vfmv.v.f	v2, fs1
	#NO_APP
	.loc	0 205 55                        # source.c:205:55
	addi	a1, a3, 768
	.loc	0 204 13                        # source.c:204:13
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 205 13                        # source.c:205:13
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	.loc	0 215 13                        # source.c:215:13
	#APP
	vfmv.v.f	v1, fs4
	#NO_APP
	sd	a3, 40(sp)                      # 8-byte Folded Spill
	.loc	0 216 55                        # source.c:216:55
	addi	a0, a3, 1024
	.loc	0 216 13 is_stmt 0              # source.c:216:13
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	.loc	0 217 13 is_stmt 1              # source.c:217:13
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 218 13                        # source.c:218:13
	#APP
	vfmv.v.f	v1, fs3
	#NO_APP
	sd	a1, 32(sp)                      # 8-byte Folded Spill
	.loc	0 219 13                        # source.c:219:13
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	.loc	0 220 13                        # source.c:220:13
	#APP
	vfmul.vv	v4, v1, v2
	#NO_APP
	.loc	0 221 13                        # source.c:221:13
	#APP
	vfadd.vv	v1, v3, v4
	#NO_APP
	.loc	0 222 13                        # source.c:222:13
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	.loc	0 230 11                        # source.c:230:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	mv	s1, s2
	mv	a1, t2
.LBB0_16:                               #   Parent Loop BB0_11 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_17 Depth 3
                                        #         Child Loop BB0_18 Depth 4
	.loc	0 238 51                        # source.c:238:51
	slli	a2, a1, 2
	add	a2, a2, s5
	flw	fa5, 256(a2)
	.loc	0 238 11 is_stmt 0              # source.c:238:11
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
	.loc	0 245 17 is_stmt 1              # source.c:245:17
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 246 61                        # source.c:246:61
	flw	fa5, 768(a2)
	.loc	0 246 17 is_stmt 0              # source.c:246:17
	#APP
	vfsub.vf	v3, v1, fa5
	#NO_APP
	.loc	0 247 17 is_stmt 1              # source.c:247:17
	#APP
	vfmul.vv	v3, v3, v3
	#NO_APP
	.loc	0 248 17                        # source.c:248:17
	#APP
	vfredosum.vs	v0, v3, v0
	#NO_APP
	.loc	0 241 30                        # source.c:241:30
	addi	a5, a5, -1
	addi	a4, a4, 72
	.loc	0 241 13 is_stmt 0              # source.c:241:13
	bnez	a5, .LBB0_18
# %bb.19:                               #   in Loop: Header=BB0_17 Depth=3
	.loc	0 239 37 is_stmt 1              # source.c:239:37
	addi	a3, a3, 1
	.loc	0 239 11 is_stmt 0              # source.c:239:11
	add	a0, a0, s7
	bne	a3, s11, .LBB0_17
# %bb.20:                               #   in Loop: Header=BB0_16 Depth=2
	.loc	0 255 11 is_stmt 1              # source.c:255:11
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	.loc	0 231 40                        # source.c:231:40
	addi	a1, a1, 1
	.loc	0 255 11                        # source.c:255:11
	fsw	fa5, 256(a2)
	.loc	0 231 9                         # source.c:231:9
	addi	s1, s1, 1152
	bne	a1, s3, .LBB0_16
# %bb.21:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 0 9 is_stmt 0                 # source.c:0:9
	sd	s10, 48(sp)                     # 8-byte Folded Spill
	sd	s0, 56(sp)                      # 8-byte Folded Spill
	.loc	0 263 11 is_stmt 1              # source.c:263:11
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	.loc	0 268 55                        # source.c:268:55
	addi	a0, s5, 1280
	.loc	0 275 41                        # source.c:275:41
	slli	s0, t2, 2
	.loc	0 265 13                        # source.c:265:13
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	a1, 112(sp)                     # 8-byte Folded Reload
	.loc	0 268 55                        # source.c:268:55
	add	a1, a1, a0
	.loc	0 275 41                        # source.c:275:41
	add	a0, a0, s0
	.loc	0 266 13                        # source.c:266:13
	#APP
	vfmv.v.f	v2, fs1
	#NO_APP
	.loc	0 267 13                        # source.c:267:13
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	sd	a1, 24(sp)                      # 8-byte Folded Spill
	.loc	0 268 13                        # source.c:268:13
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	.loc	0 275 41                        # source.c:275:41
	flw	fa5, 0(a0)
.Lpcrel_hi11:
	auipc	a0, %pcrel_hi(.LCPI0_2)
	fld	fs5, %pcrel_lo(.Lpcrel_hi11)(a0)
	fcvt.d.s	fa5, fa5
	.loc	0 275 52 is_stmt 0              # source.c:275:52
	fadd.d	fa5, fa5, fs5
	.loc	0 275 41                        # source.c:275:41
	fcvt.s.d	fa5, fa5
	.loc	0 275 35                        # source.c:275:35
	fsqrt.s	fa0, fa5
	.loc	0 275 33                        # source.c:275:33
	feq.s	a0, fa0, fa0
	sd	a7, 104(sp)                     # 8-byte Folded Spill
	sd	t1, 96(sp)                      # 8-byte Folded Spill
	sd	t4, 88(sp)                      # 8-byte Folded Spill
	sd	t5, 80(sp)                      # 8-byte Folded Spill
	sd	t6, 72(sp)                      # 8-byte Folded Spill
	beqz	a0, .LBB0_42
.LBB0_22:                               #   in Loop: Header=BB0_11 Depth=1
	fdiv.s	fa4, fs2, fa0
	.loc	0 275 41                        # source.c:275:41
	add	s1, s5, s0
	flw	fa5, 1284(s1)
.Lpcrel_hi12:
	.loc	0 275 9                         # source.c:275:9
	auipc	a0, %pcrel_hi(bn_invstd)
	addi	s10, a0, %pcrel_lo(.Lpcrel_hi12)
	add	s0, s0, s10
	.loc	0 275 41                        # source.c:275:41
	fcvt.d.s	fa5, fa5
	.loc	0 275 52                        # source.c:275:52
	fadd.d	fa5, fa5, fs5
	.loc	0 275 41                        # source.c:275:41
	fcvt.s.d	fa5, fa5
	.loc	0 275 35                        # source.c:275:35
	fsqrt.s	fa0, fa5
	.loc	0 275 33                        # source.c:275:33
	feq.s	a0, fa0, fa0
	.loc	0 275 26                        # source.c:275:26
	fsw	fa4, 0(s0)
	sd	t0, 64(sp)                      # 8-byte Folded Spill
	.loc	0 275 33                        # source.c:275:33
	beqz	a0, .LBB0_43
.LBB0_23:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a0, t2, 1
	.loc	0 275 41                        # source.c:275:41
	flw	fa5, 1288(s1)
	.loc	0 275 33                        # source.c:275:33
	fdiv.s	fa4, fs2, fa0
	.loc	0 275 9                         # source.c:275:9
	slli	a0, a0, 2
	add	a0, a0, s10
	.loc	0 275 41                        # source.c:275:41
	fcvt.d.s	fa5, fa5
	.loc	0 275 52                        # source.c:275:52
	fadd.d	fa5, fa5, fs5
	.loc	0 275 41                        # source.c:275:41
	fcvt.s.d	fa5, fa5
	.loc	0 275 35                        # source.c:275:35
	fsqrt.s	fa0, fa5
	.loc	0 275 33                        # source.c:275:33
	feq.s	a1, fa0, fa0
	.loc	0 275 26                        # source.c:275:26
	fsw	fa4, 0(a0)
	.loc	0 275 33                        # source.c:275:33
	beqz	a1, .LBB0_44
.LBB0_24:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a0, t2, 2
	.loc	0 275 41                        # source.c:275:41
	flw	fa5, 1292(s1)
	.loc	0 275 33                        # source.c:275:33
	fdiv.s	fa4, fs2, fa0
	.loc	0 275 9                         # source.c:275:9
	slli	a0, a0, 2
	add	a0, a0, s10
	.loc	0 275 41                        # source.c:275:41
	fcvt.d.s	fa5, fa5
	.loc	0 275 52                        # source.c:275:52
	fadd.d	fa5, fa5, fs5
	.loc	0 275 41                        # source.c:275:41
	fcvt.s.d	fa5, fa5
	.loc	0 275 35                        # source.c:275:35
	fsqrt.s	fa0, fa5
	.loc	0 275 33                        # source.c:275:33
	feq.s	a1, fa0, fa0
	.loc	0 275 26                        # source.c:275:26
	fsw	fa4, 0(a0)
	.loc	0 275 33                        # source.c:275:33
	beqz	a1, .LBB0_45
.LBB0_25:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a0, t2, 3
	.loc	0 275 41                        # source.c:275:41
	flw	fa5, 1296(s1)
	.loc	0 275 33                        # source.c:275:33
	fdiv.s	fa4, fs2, fa0
	.loc	0 275 9                         # source.c:275:9
	slli	a0, a0, 2
	add	a0, a0, s10
	.loc	0 275 41                        # source.c:275:41
	fcvt.d.s	fa5, fa5
	.loc	0 275 52                        # source.c:275:52
	fadd.d	fa5, fa5, fs5
	.loc	0 275 41                        # source.c:275:41
	fcvt.s.d	fa5, fa5
	.loc	0 275 35                        # source.c:275:35
	fsqrt.s	fa0, fa5
	.loc	0 275 33                        # source.c:275:33
	feq.s	a1, fa0, fa0
	.loc	0 275 26                        # source.c:275:26
	fsw	fa4, 0(a0)
	.loc	0 275 33                        # source.c:275:33
	beqz	a1, .LBB0_46
.LBB0_26:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a0, t2, 4
	.loc	0 275 41                        # source.c:275:41
	flw	fa5, 1300(s1)
	.loc	0 275 33                        # source.c:275:33
	fdiv.s	fa4, fs2, fa0
	.loc	0 275 9                         # source.c:275:9
	slli	a0, a0, 2
	add	a0, a0, s10
	.loc	0 275 41                        # source.c:275:41
	fcvt.d.s	fa5, fa5
	.loc	0 275 52                        # source.c:275:52
	fadd.d	fa5, fa5, fs5
	.loc	0 275 41                        # source.c:275:41
	fcvt.s.d	fa5, fa5
	.loc	0 275 35                        # source.c:275:35
	fsqrt.s	fa0, fa5
	.loc	0 275 33                        # source.c:275:33
	feq.s	a1, fa0, fa0
	.loc	0 275 26                        # source.c:275:26
	fsw	fa4, 0(a0)
	.loc	0 275 33                        # source.c:275:33
	beqz	a1, .LBB0_47
.LBB0_27:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a0, t2, 5
	.loc	0 275 41                        # source.c:275:41
	flw	fa5, 1304(s1)
	.loc	0 275 33                        # source.c:275:33
	fdiv.s	fa4, fs2, fa0
	.loc	0 275 9                         # source.c:275:9
	slli	a0, a0, 2
	add	a0, a0, s10
	.loc	0 275 41                        # source.c:275:41
	fcvt.d.s	fa5, fa5
	.loc	0 275 52                        # source.c:275:52
	fadd.d	fa5, fa5, fs5
	.loc	0 275 41                        # source.c:275:41
	fcvt.s.d	fa5, fa5
	.loc	0 275 35                        # source.c:275:35
	fsqrt.s	fa0, fa5
	.loc	0 275 33                        # source.c:275:33
	feq.s	a1, fa0, fa0
	.loc	0 275 26                        # source.c:275:26
	fsw	fa4, 0(a0)
	.loc	0 275 33                        # source.c:275:33
	beqz	a1, .LBB0_48
.LBB0_28:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a0, t2, 6
	.loc	0 275 41                        # source.c:275:41
	flw	fa5, 1308(s1)
	.loc	0 275 33                        # source.c:275:33
	fdiv.s	fa4, fs2, fa0
	.loc	0 275 9                         # source.c:275:9
	slli	a0, a0, 2
	add	a0, a0, s10
	.loc	0 275 41                        # source.c:275:41
	fcvt.d.s	fa5, fa5
	.loc	0 275 52                        # source.c:275:52
	fadd.d	fa5, fa5, fs5
	.loc	0 275 41                        # source.c:275:41
	fcvt.s.d	fa5, fa5
	.loc	0 275 35                        # source.c:275:35
	fsqrt.s	fa0, fa5
	.loc	0 275 33                        # source.c:275:33
	feq.s	a1, fa0, fa0
	.loc	0 275 26                        # source.c:275:26
	fsw	fa4, 0(a0)
	.loc	0 275 33                        # source.c:275:33
	beqz	a1, .LBB0_49
.LBB0_29:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 0 33                          # source.c:0:33
	li	a1, 0
	li	a3, 1152
	ld	a4, 48(sp)                      # 8-byte Folded Reload
	.loc	0 284 60 is_stmt 1              # source.c:284:60
	mul	a0, a4, a3
.Lpcrel_hi13:
	auipc	a2, %pcrel_hi(R)
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi13)
	add	a0, a0, a2
	.loc	0 0 0 is_stmt 0                 # source.c:0:0
	addi	a2, t2, 7
	.loc	0 275 33 is_stmt 1              # source.c:275:33
	fdiv.s	fa5, fs2, fa0
	.loc	0 275 9 is_stmt 0               # source.c:275:9
	slli	a2, a2, 2
	add	a2, a2, s10
	.loc	0 275 26                        # source.c:275:26
	fsw	fa5, 0(a2)
	.loc	0 282 11 is_stmt 1              # source.c:282:11
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	.loc	0 284 13                        # source.c:284:13
	#APP
	vlse32.v	v1, (a0), a3
	#NO_APP
	ld	s0, 112(sp)                     # 8-byte Folded Reload
	.loc	0 287 55                        # source.c:287:55
	add	a0, s10, s0
	.loc	0 289 60                        # source.c:289:60
	slli	a2, a4, 10
	ld	a3, 40(sp)                      # 8-byte Folded Reload
	.loc	0 299 55                        # source.c:299:55
	addi	a3, a3, 1536
	ld	a4, 32(sp)                      # 8-byte Folded Reload
	.loc	0 285 13                        # source.c:285:13
	#APP
	vle32.v	v2, (a4)
	#NO_APP
.Lpcrel_hi14:
	.loc	0 302 55                        # source.c:302:55
	auipc	a4, %pcrel_hi(.L_MergedGlobals.1)
	.loc	0 286 13                        # source.c:286:13
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 287 13                        # source.c:287:13
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 8(sp)                       # 8-byte Folded Reload
	.loc	0 289 60                        # source.c:289:60
	add	a0, a0, a2
	.loc	0 288 13                        # source.c:288:13
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	li	a5, 1024
	.loc	0 289 13                        # source.c:289:13
	#APP
	vsse32.v	v2, (a0), a5
	#NO_APP
	.loc	0 299 13                        # source.c:299:13
	#APP
	vle32.v	v1, (a3)
	#NO_APP
.Lpcrel_hi15:
	auipc	a3, %pcrel_hi(.LCPI0_3)
	.loc	0 302 55                        # source.c:302:55
	addi	a6, a4, %pcrel_lo(.Lpcrel_hi14)
	.loc	0 304 60                        # source.c:304:60
	add	a2, a2, ra
	.loc	0 302 55                        # source.c:302:55
	add	a4, a6, s0
	.loc	0 300 13                        # source.c:300:13
	#APP
	vlse32.v	v2, (a0), a5
	#NO_APP
	.loc	0 315 55                        # source.c:315:55
	addi	a0, a4, 256
	.loc	0 301 13                        # source.c:301:13
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 302 13                        # source.c:302:13
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 303 13                        # source.c:303:13
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 304 13                        # source.c:304:13
	#APP
	vsse32.v	v2, (a2), a5
	#NO_APP
	.loc	0 314 13                        # source.c:314:13
	#APP
	vfmv.v.f	v1, fs4
	#NO_APP
	.loc	0 315 13                        # source.c:315:13
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	flw	fa5, %pcrel_lo(.Lpcrel_hi15)(a3)
	.loc	0 316 13                        # source.c:316:13
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 317 13                        # source.c:317:13
	#APP
	vfmv.v.f	v1, fs3
	#NO_APP
	ld	a2, 24(sp)                      # 8-byte Folded Reload
	.loc	0 318 13                        # source.c:318:13
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	.loc	0 319 13                        # source.c:319:13
	#APP
	vfmv.v.f	v4, fa5
	#NO_APP
	.loc	0 320 13                        # source.c:320:13
	#APP
	vfmul.vv	v5, v2, v4
	#NO_APP
	.loc	0 321 13                        # source.c:321:13
	#APP
	vfmul.vv	v2, v1, v5
	#NO_APP
	.loc	0 322 13                        # source.c:322:13
	#APP
	vfadd.vv	v1, v3, v2
	#NO_APP
	.loc	0 323 13                        # source.c:323:13
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	.loc	0 331 11                        # source.c:331:11
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	ld	a0, 136(sp)                     # 8-byte Folded Reload
	ld	a2, 144(sp)                     # 8-byte Folded Reload
	mv	a3, t0
.LBB0_30:                               #   Parent Loop BB0_11 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	.loc	0 339 17                        # source.c:339:17
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 340 65                        # source.c:340:65
	add	a4, a7, a1
	flw	fa5, 0(a4)
	.loc	0 342 65                        # source.c:342:65
	add	a5, s4, a1
	.loc	0 340 17                        # source.c:340:17
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 341 17                        # source.c:341:17
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 342 65                        # source.c:342:65
	flw	fa5, 0(a5)
	.loc	0 342 17 is_stmt 0              # source.c:342:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 343 17 is_stmt 1              # source.c:343:17
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 344 17                        # source.c:344:17
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	.loc	0 345 65                        # source.c:345:65
	flw	fa5, 768(a4)
	.loc	0 347 65                        # source.c:347:65
	add	a4, s9, a1
	.loc	0 345 17                        # source.c:345:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 346 17                        # source.c:346:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 347 65                        # source.c:347:65
	flw	fa5, 0(a4)
	.loc	0 347 17 is_stmt 0              # source.c:347:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 348 17 is_stmt 1              # source.c:348:17
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 349 17                        # source.c:349:17
	#APP
	vse32.v	v2, (a0)
	#NO_APP
	.loc	0 332 19                        # source.c:332:19
	addi	a1, a1, 4
	addi	a3, a3, 1152
	addi	a2, a2, 1024
	addi	a0, a0, 1024
	.loc	0 332 9 is_stmt 0               # source.c:332:9
	bne	a1, t3, .LBB0_30
# %bb.31:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 360 11 is_stmt 1              # source.c:360:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	ld	a7, 120(sp)                     # 8-byte Folded Reload
	ld	t0, 128(sp)                     # 8-byte Folded Reload
	mv	a3, t2
.LBB0_32:                               #   Parent Loop BB0_11 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_33 Depth 3
	.loc	0 0 11 is_stmt 0                # source.c:0:11
	slli	s1, a3, 2
	add	a4, s5, s1
	add	a5, s10, s1
	add	s1, s1, a6
	li	s0, 15
	mv	a0, a7
	mv	a1, t0
	mv	a2, t1
.LBB0_33:                               #   Parent Loop BB0_11 Depth=1
                                        #     Parent Loop BB0_32 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 371 21 is_stmt 1              # source.c:371:21
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 372 69                        # source.c:372:69
	flw	fa5, 768(a4)
	.loc	0 372 21 is_stmt 0              # source.c:372:21
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 373 21 is_stmt 1              # source.c:373:21
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 374 69                        # source.c:374:69
	flw	fa5, 0(a5)
	.loc	0 374 21 is_stmt 0              # source.c:374:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 375 21 is_stmt 1              # source.c:375:21
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 376 21                        # source.c:376:21
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	.loc	0 377 69                        # source.c:377:69
	flw	fa5, 1536(a4)
	.loc	0 377 21 is_stmt 0              # source.c:377:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 378 21 is_stmt 1              # source.c:378:21
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 379 69                        # source.c:379:69
	flw	fa5, 0(s1)
	.loc	0 379 21 is_stmt 0              # source.c:379:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 380 21 is_stmt 1              # source.c:380:21
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 381 21                        # source.c:381:21
	#APP
	vse32.v	v2, (a0)
	#NO_APP
	.loc	0 364 30                        # source.c:364:30
	addi	a2, a2, 72
	addi	a1, a1, 64
	addi	s0, s0, -1
	addi	a0, a0, 64
	.loc	0 364 13 is_stmt 0              # source.c:364:13
	bnez	s0, .LBB0_33
# %bb.34:                               #   in Loop: Header=BB0_32 Depth=2
	.loc	0 361 40 is_stmt 1              # source.c:361:40
	addi	a3, a3, 1
	.loc	0 361 9 is_stmt 0               # source.c:361:9
	addi	t1, t1, 1152
	addi	t0, t0, 1024
	addi	a7, a7, 1024
	bne	a3, s3, .LBB0_32
# %bb.35:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 395 11 is_stmt 1              # source.c:395:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	mv	a7, t6
	mv	t0, t5
	mv	t1, t4
	sd	t2, 112(sp)                     # 8-byte Folded Spill
.LBB0_36:                               #   Parent Loop BB0_11 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_37 Depth 3
                                        #         Child Loop BB0_38 Depth 4
	.loc	0 0 11 is_stmt 0                # source.c:0:11
	slli	t4, t2, 2
	add	t3, s10, t4
	add	a5, s5, t4
	add	a4, a6, t4
	li	a1, 63
	mv	t5, a7
	mv	t6, t0
	mv	ra, t1
.LBB0_37:                               #   Parent Loop BB0_11 Depth=1
                                        #     Parent Loop BB0_36 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_38 Depth 4
	.loc	0 401 40 is_stmt 1              # source.c:401:40
	flw	fa5, 0(t3)
	.loc	0 401 28 is_stmt 0              # source.c:401:28
	addi	a0, a1, -62
	.loc	0 401 15                        # source.c:401:15
	add	s1, s10, t4
	slli	a0, a0, 8
	add	s1, s1, a0
	.loc	0 401 38                        # source.c:401:38
	fsw	fa5, 0(s1)
	li	a0, 16
	mv	a2, t5
	mv	a3, t6
	mv	s0, ra
.LBB0_38:                               #   Parent Loop BB0_11 Depth=1
                                        #     Parent Loop BB0_36 Depth=2
                                        #       Parent Loop BB0_37 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 410 25 is_stmt 1              # source.c:410:25
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	.loc	0 411 73                        # source.c:411:73
	flw	fa5, 768(a5)
	.loc	0 411 25 is_stmt 0              # source.c:411:25
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 412 25 is_stmt 1              # source.c:412:25
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 413 73                        # source.c:413:73
	flw	fa5, 0(s1)
	.loc	0 413 25 is_stmt 0              # source.c:413:25
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 414 25 is_stmt 1              # source.c:414:25
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 415 25                        # source.c:415:25
	#APP
	vse32.v	v2, (a3)
	#NO_APP
	.loc	0 416 73                        # source.c:416:73
	flw	fa5, 1536(a5)
	.loc	0 416 25 is_stmt 0              # source.c:416:25
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 417 25 is_stmt 1              # source.c:417:25
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 418 73                        # source.c:418:73
	flw	fa5, 0(a4)
	.loc	0 418 25 is_stmt 0              # source.c:418:25
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 419 25 is_stmt 1              # source.c:419:25
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 420 25                        # source.c:420:25
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	.loc	0 403 34                        # source.c:403:34
	addi	s0, s0, 72
	addi	a3, a3, 64
	addi	a0, a0, -1
	addi	a2, a2, 64
	.loc	0 403 17 is_stmt 0              # source.c:403:17
	bnez	a0, .LBB0_38
# %bb.39:                               #   in Loop: Header=BB0_37 Depth=3
	.loc	0 399 39 is_stmt 1              # source.c:399:39
	addi	a1, a1, 1
	.loc	0 399 13 is_stmt 0              # source.c:399:13
	add	ra, ra, s7
	add	t6, t6, s6
	add	t5, t5, s6
	bne	a1, s8, .LBB0_37
# %bb.40:                               #   in Loop: Header=BB0_36 Depth=2
	.loc	0 396 40 is_stmt 1              # source.c:396:40
	addi	t2, t2, 1
	.loc	0 396 9 is_stmt 0               # source.c:396:9
	addi	t1, t1, 1152
	addi	t0, t0, 1024
	addi	a7, a7, 1024
	bne	t2, s3, .LBB0_36
# %bb.41:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 0 9                           # source.c:0:9
	ld	s0, 56(sp)                      # 8-byte Folded Reload
	.loc	0 141 29 is_stmt 1              # source.c:141:29
	addi	s0, s0, 1
	ld	t2, 112(sp)                     # 8-byte Folded Reload
	.loc	0 141 5 is_stmt 0               # source.c:141:5
	addi	t2, t2, 8
	addi	s3, s3, 8
	ld	a1, 0(sp)                       # 8-byte Folded Reload
	add	s2, s2, a1
	addi	s9, s9, 32
	addi	s4, s4, 32
	ld	a7, 104(sp)                     # 8-byte Folded Reload
	addi	a7, a7, 32
	ld	t0, 64(sp)                      # 8-byte Folded Reload
	add	t0, t0, a1
	lui	a0, 2
	ld	a2, 144(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	sd	a2, 144(sp)                     # 8-byte Folded Spill
	ld	a2, 136(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	sd	a2, 136(sp)                     # 8-byte Folded Spill
	ld	t1, 96(sp)                      # 8-byte Folded Reload
	add	t1, t1, a1
	ld	a2, 128(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	sd	a2, 128(sp)                     # 8-byte Folded Spill
	ld	a2, 120(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	sd	a2, 120(sp)                     # 8-byte Folded Spill
	ld	t4, 88(sp)                      # 8-byte Folded Reload
	add	t4, t4, a1
	ld	t5, 80(sp)                      # 8-byte Folded Reload
	add	t5, t5, a0
	ld	t6, 72(sp)                      # 8-byte Folded Reload
	add	t6, t6, a0
	ld	ra, 16(sp)                      # 8-byte Folded Reload
	li	a0, 8
	li	t3, 32
	bne	s0, a0, .LBB0_11
	j	.LBB0_50
.LBB0_42:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 275 33 is_stmt 1              # source.c:275:33
	fmv.s	fa0, fa5
	mv	s1, t2
	mv	s10, t0
	call	sqrtf
.Ltmp1:
	.loc	0 0 33 is_stmt 0                # source.c:0:33
	ld	t6, 72(sp)                      # 8-byte Folded Reload
	ld	t5, 80(sp)                      # 8-byte Folded Reload
	ld	t4, 88(sp)                      # 8-byte Folded Reload
	li	t3, 32
	ld	t1, 96(sp)                      # 8-byte Folded Reload
	mv	t0, s10
	ld	a7, 104(sp)                     # 8-byte Folded Reload
	mv	t2, s1
	ld	ra, 16(sp)                      # 8-byte Folded Reload
	j	.LBB0_22
.LBB0_43:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 275 33                        # source.c:275:33
	fmv.s	fa0, fa5
	mv	s0, t2
	call	sqrtf
.Ltmp2:
	.loc	0 0 33                          # source.c:0:33
	ld	t6, 72(sp)                      # 8-byte Folded Reload
	ld	t5, 80(sp)                      # 8-byte Folded Reload
	ld	t4, 88(sp)                      # 8-byte Folded Reload
	li	t3, 32
	ld	t1, 96(sp)                      # 8-byte Folded Reload
	ld	t0, 64(sp)                      # 8-byte Folded Reload
	ld	a7, 104(sp)                     # 8-byte Folded Reload
	mv	t2, s0
	ld	ra, 16(sp)                      # 8-byte Folded Reload
	j	.LBB0_23
.LBB0_44:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 275 33                        # source.c:275:33
	fmv.s	fa0, fa5
	mv	s0, t2
	call	sqrtf
.Ltmp3:
	.loc	0 0 33                          # source.c:0:33
	ld	t6, 72(sp)                      # 8-byte Folded Reload
	ld	t5, 80(sp)                      # 8-byte Folded Reload
	ld	t4, 88(sp)                      # 8-byte Folded Reload
	li	t3, 32
	ld	t1, 96(sp)                      # 8-byte Folded Reload
	ld	t0, 64(sp)                      # 8-byte Folded Reload
	ld	a7, 104(sp)                     # 8-byte Folded Reload
	mv	t2, s0
	ld	ra, 16(sp)                      # 8-byte Folded Reload
	j	.LBB0_24
.LBB0_45:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 275 33                        # source.c:275:33
	fmv.s	fa0, fa5
	mv	s0, t2
	call	sqrtf
.Ltmp4:
	.loc	0 0 33                          # source.c:0:33
	ld	t6, 72(sp)                      # 8-byte Folded Reload
	ld	t5, 80(sp)                      # 8-byte Folded Reload
	ld	t4, 88(sp)                      # 8-byte Folded Reload
	li	t3, 32
	ld	t1, 96(sp)                      # 8-byte Folded Reload
	ld	t0, 64(sp)                      # 8-byte Folded Reload
	ld	a7, 104(sp)                     # 8-byte Folded Reload
	mv	t2, s0
	ld	ra, 16(sp)                      # 8-byte Folded Reload
	j	.LBB0_25
.LBB0_46:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 275 33                        # source.c:275:33
	fmv.s	fa0, fa5
	mv	s0, t2
	call	sqrtf
.Ltmp5:
	.loc	0 0 33                          # source.c:0:33
	ld	t6, 72(sp)                      # 8-byte Folded Reload
	ld	t5, 80(sp)                      # 8-byte Folded Reload
	ld	t4, 88(sp)                      # 8-byte Folded Reload
	li	t3, 32
	ld	t1, 96(sp)                      # 8-byte Folded Reload
	ld	t0, 64(sp)                      # 8-byte Folded Reload
	ld	a7, 104(sp)                     # 8-byte Folded Reload
	mv	t2, s0
	ld	ra, 16(sp)                      # 8-byte Folded Reload
	j	.LBB0_26
.LBB0_47:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 275 33                        # source.c:275:33
	fmv.s	fa0, fa5
	mv	s0, t2
	call	sqrtf
.Ltmp6:
	.loc	0 0 33                          # source.c:0:33
	ld	t6, 72(sp)                      # 8-byte Folded Reload
	ld	t5, 80(sp)                      # 8-byte Folded Reload
	ld	t4, 88(sp)                      # 8-byte Folded Reload
	li	t3, 32
	ld	t1, 96(sp)                      # 8-byte Folded Reload
	ld	t0, 64(sp)                      # 8-byte Folded Reload
	ld	a7, 104(sp)                     # 8-byte Folded Reload
	mv	t2, s0
	ld	ra, 16(sp)                      # 8-byte Folded Reload
	j	.LBB0_27
.LBB0_48:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 275 33                        # source.c:275:33
	fmv.s	fa0, fa5
	mv	s0, t2
	call	sqrtf
.Ltmp7:
	.loc	0 0 33                          # source.c:0:33
	ld	t6, 72(sp)                      # 8-byte Folded Reload
	ld	t5, 80(sp)                      # 8-byte Folded Reload
	ld	t4, 88(sp)                      # 8-byte Folded Reload
	li	t3, 32
	ld	t1, 96(sp)                      # 8-byte Folded Reload
	ld	t0, 64(sp)                      # 8-byte Folded Reload
	ld	a7, 104(sp)                     # 8-byte Folded Reload
	mv	t2, s0
	ld	ra, 16(sp)                      # 8-byte Folded Reload
	j	.LBB0_28
.LBB0_49:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 275 33                        # source.c:275:33
	fmv.s	fa0, fa5
	mv	s0, t2
	mv	s1, t0
	call	sqrtf
.Ltmp8:
	.loc	0 0 33                          # source.c:0:33
	ld	t6, 72(sp)                      # 8-byte Folded Reload
	ld	t5, 80(sp)                      # 8-byte Folded Reload
	ld	t4, 88(sp)                      # 8-byte Folded Reload
	li	t3, 32
	ld	t1, 96(sp)                      # 8-byte Folded Reload
	mv	t0, s1
	ld	a7, 104(sp)                     # 8-byte Folded Reload
	mv	t2, s0
	ld	ra, 16(sp)                      # 8-byte Folded Reload
	j	.LBB0_29
.LBB0_50:
	li	a0, 0
	.loc	0 465 9 is_stmt 1               # source.c:465:9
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
	.loc	0 482 27 is_stmt 1              # source.c:482:27
	add	s0, s1, a4
	#APP
	vlse32.v	v1, (s0), a1
	#NO_APP
	.loc	0 483 27                        # source.c:483:27
	addi	a5, s0, 64
	#APP
	vlse32.v	v2, (a5), a1
	#NO_APP
	.loc	0 486 27                        # source.c:486:27
	addi	a5, s0, 4
	.loc	0 484 27                        # source.c:484:27
	#APP
	vmfle.vv	v31, v2, v1
	#NO_APP
	.loc	0 485 27                        # source.c:485:27
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v2, v1, v0
	#NO_APP
	.loc	0 486 27                        # source.c:486:27
	#APP
	vlse32.v	v4, (a5), a1
	#NO_APP
	.loc	0 487 27                        # source.c:487:27
	addi	a5, s0, 68
	#APP
	vlse32.v	v5, (a5), a1
	#NO_APP
	.loc	0 488 27                        # source.c:488:27
	#APP
	vmfle.vv	v30, v5, v4
	#NO_APP
	.loc	0 489 27                        # source.c:489:27
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v6, v5, v4, v0
	#NO_APP
	.loc	0 490 27                        # source.c:490:27
	#APP
	vmfle.vv	v29, v6, v3
	#NO_APP
	.loc	0 491 27                        # source.c:491:27
	#APP
	vmmv.m	v0, v29
	vmerge.vvm	v7, v6, v3, v0
	#NO_APP
	.loc	0 492 27                        # source.c:492:27
	#APP
	vse32.v	v7, (a3)
	#NO_APP
	.loc	0 493 27                        # source.c:493:27
	#APP
	vmfle.vv	v29, v4, v1
	#NO_APP
	.loc	0 494 27                        # source.c:494:27
	#APP
	vmand.mm	v28, v31, v29
	#NO_APP
	.loc	0 495 27                        # source.c:495:27
	#APP
	vmfle.vv	v31, v5, v1
	#NO_APP
	.loc	0 496 27                        # source.c:496:27
	#APP
	vmand.mm	v29, v28, v31
	#NO_APP
	.loc	0 497 27                        # source.c:497:27
	#APP
	vmv.v.x	v1, a0
	#NO_APP
	.loc	0 498 27                        # source.c:498:27
	#APP
	vmfle.vv	v31, v4, v2
	#NO_APP
	.loc	0 499 27                        # source.c:499:27
	#APP
	vmfle.vv	v28, v5, v2
	#NO_APP
	.loc	0 500 27                        # source.c:500:27
	#APP
	vmand.mm	v27, v31, v28
	#NO_APP
	.loc	0 501 27                        # source.c:501:27
	#APP
	vmv.v.x	v2, s3
	#NO_APP
	.loc	0 502 27                        # source.c:502:27
	#APP
	vmv.v.x	v3, s4
	#NO_APP
	.loc	0 503 27                        # source.c:503:27
	#APP
	vmv.v.x	v4, s5
	#NO_APP
	.loc	0 504 27                        # source.c:504:27
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v5, v4, v3, v0
	#NO_APP
	.loc	0 505 27                        # source.c:505:27
	#APP
	vmmv.m	v0, v27
	vmerge.vvm	v3, v5, v2, v0
	#NO_APP
	.loc	0 506 27                        # source.c:506:27
	#APP
	vmmv.m	v0, v29
	vmerge.vvm	v2, v3, v1, v0
	#NO_APP
	.loc	0 507 27                        # source.c:507:27
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	.loc	0 475 37                        # source.c:475:37
	addi	a4, a4, 128
	addi	a3, a3, 32
	addi	a2, a2, 32
	.loc	0 475 19 is_stmt 0              # source.c:475:19
	bne	a4, s6, .LBB0_53
# %bb.54:                               #   in Loop: Header=BB0_52 Depth=2
	.loc	0 472 43 is_stmt 1              # source.c:472:43
	addi	t5, t5, 1
	.loc	0 472 15 is_stmt 0              # source.c:472:15
	addi	s1, s1, 1024
	addi	s2, s2, 256
	addi	t6, t6, 256
	bne	t5, t4, .LBB0_52
# %bb.55:                               #   in Loop: Header=BB0_51 Depth=1
	.loc	0 469 36 is_stmt 1              # source.c:469:36
	addi	t3, t3, 1
	.loc	0 469 11 is_stmt 0              # source.c:469:11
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
	.loc	0 482 27 is_stmt 1              # source.c:482:27
	add	s0, s1, a4
	addi	a5, s0, 32
	#APP
	vlse32.v	v1, (a5), a1
	#NO_APP
	.loc	0 483 27                        # source.c:483:27
	addi	a5, s0, 96
	#APP
	vlse32.v	v2, (a5), a1
	#NO_APP
	.loc	0 486 27                        # source.c:486:27
	addi	a5, s0, 36
	.loc	0 484 27                        # source.c:484:27
	#APP
	vmfle.vv	v31, v2, v1
	#NO_APP
	.loc	0 485 27                        # source.c:485:27
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v2, v1, v0
	#NO_APP
	.loc	0 486 27                        # source.c:486:27
	#APP
	vlse32.v	v4, (a5), a1
	#NO_APP
	.loc	0 487 27                        # source.c:487:27
	addi	a5, s0, 100
	#APP
	vlse32.v	v5, (a5), a1
	#NO_APP
	.loc	0 488 27                        # source.c:488:27
	#APP
	vmfle.vv	v30, v5, v4
	#NO_APP
	.loc	0 489 27                        # source.c:489:27
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v6, v5, v4, v0
	#NO_APP
	.loc	0 490 27                        # source.c:490:27
	#APP
	vmfle.vv	v29, v6, v3
	#NO_APP
	.loc	0 491 27                        # source.c:491:27
	#APP
	vmmv.m	v0, v29
	vmerge.vvm	v7, v6, v3, v0
	#NO_APP
	.loc	0 492 27                        # source.c:492:27
	#APP
	vse32.v	v7, (a2)
	#NO_APP
	.loc	0 493 27                        # source.c:493:27
	#APP
	vmfle.vv	v29, v4, v1
	#NO_APP
	.loc	0 494 27                        # source.c:494:27
	#APP
	vmand.mm	v28, v31, v29
	#NO_APP
	.loc	0 495 27                        # source.c:495:27
	#APP
	vmfle.vv	v31, v5, v1
	#NO_APP
	.loc	0 496 27                        # source.c:496:27
	#APP
	vmand.mm	v29, v28, v31
	#NO_APP
	.loc	0 497 27                        # source.c:497:27
	#APP
	vmv.v.x	v1, a0
	#NO_APP
	.loc	0 498 27                        # source.c:498:27
	#APP
	vmfle.vv	v31, v4, v2
	#NO_APP
	.loc	0 499 27                        # source.c:499:27
	#APP
	vmfle.vv	v28, v5, v2
	#NO_APP
	.loc	0 500 27                        # source.c:500:27
	#APP
	vmand.mm	v27, v31, v28
	#NO_APP
	.loc	0 501 27                        # source.c:501:27
	#APP
	vmv.v.x	v2, s4
	#NO_APP
	.loc	0 502 27                        # source.c:502:27
	#APP
	vmv.v.x	v3, s5
	#NO_APP
	.loc	0 503 27                        # source.c:503:27
	#APP
	vmv.v.x	v4, s6
	#NO_APP
	.loc	0 504 27                        # source.c:504:27
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v5, v4, v3, v0
	#NO_APP
	.loc	0 505 27                        # source.c:505:27
	#APP
	vmmv.m	v0, v27
	vmerge.vvm	v3, v5, v2, v0
	#NO_APP
	.loc	0 506 27                        # source.c:506:27
	#APP
	vmmv.m	v0, v29
	vmerge.vvm	v2, v3, v1, v0
	#NO_APP
	.loc	0 507 27                        # source.c:507:27
	#APP
	vse32.v	v2, (a3)
	#NO_APP
	.loc	0 475 37                        # source.c:475:37
	addi	a4, a4, 128
	addi	a3, a3, 32
	addi	a2, a2, 32
	.loc	0 475 19 is_stmt 0              # source.c:475:19
	bne	a4, s7, .LBB0_59
# %bb.60:                               #   in Loop: Header=BB0_58 Depth=2
	.loc	0 472 43 is_stmt 1              # source.c:472:43
	addi	t6, t6, 1
	.loc	0 472 15 is_stmt 0              # source.c:472:15
	addi	s3, s3, 256
	addi	s2, s2, 256
	addi	s1, s1, 1024
	bne	t6, t5, .LBB0_58
# %bb.61:                               #   in Loop: Header=BB0_57 Depth=1
	.loc	0 469 36 is_stmt 1              # source.c:469:36
	addi	t4, t4, 1
	.loc	0 469 11 is_stmt 0              # source.c:469:11
	add	t0, t0, a7
	add	t1, t1, a7
	add	t3, t3, a6
	bne	t4, t2, .LBB0_57
# %bb.62:
	.loc	0 525 1 epilogue_begin is_stmt 1 # source.c:525:1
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
	.asciz	"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/fusion/four_variants_20261116/validation_simple_placement/FLAT_H3_simple" # string offset=114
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
