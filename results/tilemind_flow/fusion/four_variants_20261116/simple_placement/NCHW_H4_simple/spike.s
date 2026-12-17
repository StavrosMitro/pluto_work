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
	.file	0 "/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/fusion/four_variants_20261116/validation_simple_placement/NCHW_H4_simple" "source.c" md5 0x848761f1bb569f7673e5f80ab55a43f5
	.loc	0 27 0                          # source.c:27:0
	.cfi_sections .debug_frame
	.cfi_startproc
# %bb.0:
	addi	sp, sp, -368
	.cfi_def_cfa_offset 368
	sd	ra, 360(sp)                     # 8-byte Folded Spill
	sd	s0, 352(sp)                     # 8-byte Folded Spill
	sd	s1, 344(sp)                     # 8-byte Folded Spill
	sd	s2, 336(sp)                     # 8-byte Folded Spill
	sd	s3, 328(sp)                     # 8-byte Folded Spill
	sd	s4, 320(sp)                     # 8-byte Folded Spill
	sd	s5, 312(sp)                     # 8-byte Folded Spill
	sd	s6, 304(sp)                     # 8-byte Folded Spill
	sd	s7, 296(sp)                     # 8-byte Folded Spill
	sd	s8, 288(sp)                     # 8-byte Folded Spill
	sd	s9, 280(sp)                     # 8-byte Folded Spill
	sd	s10, 272(sp)                    # 8-byte Folded Spill
	sd	s11, 264(sp)                    # 8-byte Folded Spill
	fsd	fs0, 256(sp)                    # 8-byte Folded Spill
	fsd	fs1, 248(sp)                    # 8-byte Folded Spill
	fsd	fs2, 240(sp)                    # 8-byte Folded Spill
	fsd	fs3, 232(sp)                    # 8-byte Folded Spill
	fsd	fs4, 224(sp)                    # 8-byte Folded Spill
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
	li	a0, 0
	li	ra, 0
.Lpcrel_hi0:
	auipc	t4, %pcrel_hi(R)
	lui	a6, 1048080
	lui	t3, 1047584
.Lpcrel_hi1:
	auipc	a4, %pcrel_hi(Xnorm)
.Lpcrel_hi2:
	auipc	s0, %pcrel_hi(Y)
.Lpcrel_hi3:
	auipc	a5, %pcrel_hi(W+16)
.Lpcrel_hi4:
	auipc	s1, %pcrel_hi(.L_MergedGlobals)
	li	a3, 1
.Lpcrel_hi5:
	auipc	a2, %pcrel_hi(bn_invstd)
	lui	a7, 20
	fmv.w.x	fs0, zero
.Lpcrel_hi6:
	auipc	a1, %pcrel_hi(I)
	lui	t0, 41
	li	s6, 72
	li	s5, 16
	lui	t1, 233472
	lui	t2, 260096
	lui	s9, 16
	addi	s11, t4, %pcrel_lo(.Lpcrel_hi0)
	addi	a4, a4, %pcrel_lo(.Lpcrel_hi1)
	addi	s0, s0, %pcrel_lo(.Lpcrel_hi2)
	addi	a5, a5, %pcrel_lo(.Lpcrel_hi3)
	sd	a5, 192(sp)                     # 8-byte Folded Spill
	addi	s2, s1, %pcrel_lo(.Lpcrel_hi4)
	addi	a5, a2, %pcrel_lo(.Lpcrel_hi5)
	addiw	s10, a7, 1024
	addi	a1, a1, %pcrel_lo(.Lpcrel_hi6)
	sd	a1, 16(sp)                      # 8-byte Folded Spill
	addiw	s1, t0, -2048
	fmv.w.x	fs1, t1
	fmv.w.x	fs2, t2
	add	a6, a6, s11
	add	a1, s11, t3
	sd	a1, 184(sp)                     # 8-byte Folded Spill
	add	a1, a4, t3
	sd	a1, 176(sp)                     # 8-byte Folded Spill
	add	t3, t3, s0
	sd	t3, 168(sp)                     # 8-byte Folded Spill
	addi	a1, s2, 1280
	sd	a1, 144(sp)                     # 8-byte Folded Spill
	addi	a2, s11, -1920
	sd	a4, 32(sp)                      # 8-byte Folded Spill
	addi	a4, a4, -1920
	sd	s0, 40(sp)                      # 8-byte Folded Spill
	addi	a1, s0, -1920
	sd	a1, 160(sp)                     # 8-byte Folded Spill
	addi	a1, s2, 256
	sd	a1, 8(sp)                       # 8-byte Folded Spill
	sd	a5, 24(sp)                      # 8-byte Folded Spill
	sd	a5, 136(sp)                     # 8-byte Folded Spill
	li	s7, 32
	sd	s1, 152(sp)                     # 8-byte Folded Spill
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
                                        #             Child Loop BB0_6 Depth 6
                                        #     Child Loop BB0_13 Depth 2
                                        #       Child Loop BB0_21 Depth 3
                                        #         Child Loop BB0_23 Depth 4
                                        #           Child Loop BB0_24 Depth 5
                                        #     Child Loop BB0_27 Depth 2
                                        #     Child Loop BB0_31 Depth 2
                                        #       Child Loop BB0_34 Depth 3
                                        #         Child Loop BB0_35 Depth 4
                                        #     Child Loop BB0_39 Depth 2
                                        #       Child Loop BB0_42 Depth 3
                                        #         Child Loop BB0_43 Depth 4
                                        #     Child Loop BB0_47 Depth 2
                                        #       Child Loop BB0_50 Depth 3
                                        #         Child Loop BB0_51 Depth 4
                                        #           Child Loop BB0_52 Depth 5
	sd	a4, 112(sp)                     # 8-byte Folded Spill
	sd	a2, 120(sp)                     # 8-byte Folded Spill
	sd	a6, 128(sp)                     # 8-byte Folded Spill
	sd	a3, 80(sp)                      # 8-byte Folded Spill
	li	a5, 0
	li	t4, 0
	li	t3, 0
	sd	a0, 88(sp)                      # 8-byte Folded Spill
.Ltmp0:
	.loc	0 68 13 prologue_end            # source.c:68:13
	slli	a0, a0, 7
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 75 59                         # source.c:75:59
	slli	a3, ra, 2
	ld	a1, 24(sp)                      # 8-byte Folded Reload
	.loc	0 68 13                         # source.c:68:13
	add	a0, a0, a1
	.loc	0 74 17                         # source.c:74:17
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	.loc	0 75 59                         # source.c:75:59
	add	a4, s2, a3
	addi	s0, a3, 64
	ld	a1, 8(sp)                       # 8-byte Folded Reload
	sd	a3, 200(sp)                     # 8-byte Folded Spill
	.loc	0 93 59                         # source.c:93:59
	add	a2, a1, a3
	sd	a4, 72(sp)                      # 8-byte Folded Spill
	.loc	0 75 17                         # source.c:75:17
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	.loc	0 75 59 is_stmt 0               # source.c:75:59
	add	a3, s2, s0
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
	vfmv.v.f	v1, fs0
	#NO_APP
	sd	a2, 48(sp)                      # 8-byte Folded Spill
	.loc	0 93 17                         # source.c:93:17
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	.loc	0 92 17                         # source.c:92:17
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	.loc	0 93 59                         # source.c:93:59
	add	a1, a1, s0
	sd	a1, 56(sp)                      # 8-byte Folded Spill
	.loc	0 93 17 is_stmt 0               # source.c:93:17
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	.loc	0 103 11 is_stmt 1              # source.c:103:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 68 13                         # source.c:68:13
	addi	a0, a0, 128
	sd	a0, 96(sp)                      # 8-byte Folded Spill
	.loc	0 69 44                         # source.c:69:44
	addi	a0, ra, 16
	sd	a0, 104(sp)                     # 8-byte Folded Spill
	li	t6, 2
	ld	s4, 16(sp)                      # 8-byte Folded Reload
	sd	ra, 216(sp)                     # 8-byte Folded Spill
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
                                        #             Child Loop BB0_6 Depth 6
	.loc	0 0 44 is_stmt 0                # source.c:0:44
	sd	a5, 208(sp)                     # 8-byte Folded Spill
	.loc	0 107 13 is_stmt 1              # source.c:107:13
	mul	s3, a5, s1
	add	s3, s3, s10
	ld	s8, 192(sp)                     # 8-byte Folded Reload
	mv	s1, ra
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
                                        #             Child Loop BB0_6 Depth 6
	.loc	0 0 13 is_stmt 0                # source.c:0:13
	li	t2, 0
	slli	a5, s1, 2
	add	a5, a5, s2
	mv	a6, s4
	mv	a0, t4
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_5 Depth 5
                                        #             Child Loop BB0_6 Depth 6
	li	a7, 0
	.loc	0 113 21 is_stmt 1              # source.c:113:21
	mul	ra, t2, s10
	add	ra, ra, s3
	mv	t5, a6
.LBB0_5:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        #         Parent Loop BB0_4 Depth=4
                                        # =>        This Loop Header: Depth=5
                                        #             Child Loop BB0_6 Depth 6
	.loc	0 121 63                        # source.c:121:63
	flw	fa5, 512(a5)
	mul	a1, a7, s6
	add	a1, a1, ra
.Lpcrel_hi7:
	auipc	a2, %pcrel_hi(I)
	.loc	0 121 23 is_stmt 0              # source.c:121:23
	#APP
	vfmv.v.f	v0, fa5
	#NO_APP
	.loc	0 121 63                        # source.c:121:63
	addi	t1, a2, %pcrel_lo(.Lpcrel_hi7)
	add	t1, t1, a1
	.loc	0 113 46 is_stmt 1              # source.c:113:46
	addi	t0, a7, 1
	mv	a2, s8
	mv	a1, t5
.LBB0_6:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        #         Parent Loop BB0_4 Depth=4
                                        #           Parent Loop BB0_5 Depth=5
                                        # =>          This Inner Loop Header: Depth=6
	.loc	0 124 25                        # source.c:124:25
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 125 70                        # source.c:125:70
	flw	fa5, -16(a2)
	.loc	0 126 25                        # source.c:126:25
	addi	s0, a1, 72
	.loc	0 125 25                        # source.c:125:25
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	.loc	0 126 25                        # source.c:126:25
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	.loc	0 127 76                        # source.c:127:76
	flw	fa5, 64(a1)
	.loc	0 127 25 is_stmt 0              # source.c:127:25
	#APP
	vfslide1down.vf	v1, v1, fa5
	#NO_APP
	.loc	0 128 70 is_stmt 1              # source.c:128:70
	flw	fa5, -12(a2)
	.loc	0 128 25 is_stmt 0              # source.c:128:25
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	.loc	0 129 76 is_stmt 1              # source.c:129:76
	flw	fa5, 68(a1)
	.loc	0 129 25 is_stmt 0              # source.c:129:25
	#APP
	vfslide1down.vf	v1, v1, fa5
	#NO_APP
	.loc	0 130 70 is_stmt 1              # source.c:130:70
	flw	fa5, -8(a2)
	.loc	0 130 25 is_stmt 0              # source.c:130:25
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	.loc	0 131 70 is_stmt 1              # source.c:131:70
	flw	fa5, -4(a2)
	.loc	0 131 25 is_stmt 0              # source.c:131:25
	#APP
	vfmacc.vf	v0, fa5, v2
	#NO_APP
	.loc	0 132 25 is_stmt 1              # source.c:132:25
	addi	s0, a1, 144
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	.loc	0 133 76                        # source.c:133:76
	flw	fa5, 136(a1)
	.loc	0 133 25 is_stmt 0              # source.c:133:25
	#APP
	vfslide1down.vf	v2, v2, fa5
	#NO_APP
	.loc	0 134 70 is_stmt 1              # source.c:134:70
	flw	fa5, 0(a2)
	.loc	0 134 25 is_stmt 0              # source.c:134:25
	#APP
	vfmacc.vf	v0, fa5, v2
	#NO_APP
	.loc	0 135 76 is_stmt 1              # source.c:135:76
	flw	fa5, 140(a1)
	.loc	0 135 25 is_stmt 0              # source.c:135:25
	#APP
	vfslide1down.vf	v2, v2, fa5
	#NO_APP
	.loc	0 136 70 is_stmt 1              # source.c:136:70
	flw	fa5, 4(a2)
	.loc	0 136 25 is_stmt 0              # source.c:136:25
	#APP
	vfmacc.vf	v0, fa5, v2
	#NO_APP
	.loc	0 137 70 is_stmt 1              # source.c:137:70
	flw	fa5, 8(a2)
	.loc	0 137 25 is_stmt 0              # source.c:137:25
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	.loc	0 138 76 is_stmt 1              # source.c:138:76
	flw	fa5, 208(a1)
	.loc	0 138 25 is_stmt 0              # source.c:138:25
	#APP
	vfslide1down.vf	v1, v1, fa5
	#NO_APP
	.loc	0 139 70 is_stmt 1              # source.c:139:70
	flw	fa5, 12(a2)
	.loc	0 139 25 is_stmt 0              # source.c:139:25
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	.loc	0 140 76 is_stmt 1              # source.c:140:76
	flw	fa5, 212(a1)
	.loc	0 140 25 is_stmt 0              # source.c:140:25
	#APP
	vfslide1down.vf	v1, v1, fa5
	#NO_APP
	.loc	0 141 70 is_stmt 1              # source.c:141:70
	flw	fa5, 16(a2)
	.loc	0 141 25 is_stmt 0              # source.c:141:25
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	.loc	0 122 41 is_stmt 1              # source.c:122:41
	addi	a1, a1, 1296
	addi	a2, a2, 36
	.loc	0 122 23 is_stmt 0              # source.c:122:23
	bne	a1, t1, .LBB0_6
# %bb.7:                                #   in Loop: Header=BB0_5 Depth=5
	.loc	0 144 65 is_stmt 1              # source.c:144:65
	slli	a1, a0, 16
.Lpcrel_hi8:
	auipc	a2, %pcrel_hi(O)
	slli	a4, s1, 10
	slli	a7, a7, 6
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi8)
	add	s0, a4, a7
	.loc	0 146 65                        # source.c:146:65
	add	a4, a4, a7
	add	a3, s11, a1
	.loc	0 144 65                        # source.c:144:65
	add	a1, a1, a2
	.loc	0 146 65                        # source.c:146:65
	add	a3, a3, a4
	.loc	0 144 65                        # source.c:144:65
	add	a1, a1, s0
	.loc	0 144 23 is_stmt 0              # source.c:144:23
	#APP
	vse32.v	v0, (a1)
	#NO_APP
	.loc	0 145 23 is_stmt 1              # source.c:145:23
	#APP
	vfmax.vf	v0, v0, fs0
	#NO_APP
	.loc	0 146 23                        # source.c:146:23
	#APP
	vse32.v	v0, (a3)
	#NO_APP
	.loc	0 147 63                        # source.c:147:63
	flw	fa5, 256(a5)
	.loc	0 147 23 is_stmt 0              # source.c:147:23
	#APP
	vfmv.s.f	v1, fa5
	#NO_APP
	.loc	0 148 23 is_stmt 1              # source.c:148:23
	#APP
	vfredosum.vs	v1, v0, v1
	#NO_APP
	.loc	0 149 23                        # source.c:149:23
	#APP
	vfmv.f.s	fa5, v1
	#NO_APP
	fsw	fa5, 256(a5)
	.loc	0 113 21                        # source.c:113:21
	addi	t5, t5, 72
	mv	a7, t0
	bne	t0, s5, .LBB0_5
# %bb.8:                                #   in Loop: Header=BB0_4 Depth=4
	.loc	0 110 59                        # source.c:110:59
	addi	a0, a0, 1
	.loc	0 110 17 is_stmt 0              # source.c:110:17
	add	a6, a6, s10
	addi	t2, t2, 1
	bne	a0, t6, .LBB0_4
# %bb.9:                                #   in Loop: Header=BB0_3 Depth=3
	.loc	0 107 58 is_stmt 1              # source.c:107:58
	addi	s1, s1, 1
	.loc	0 107 13 is_stmt 0              # source.c:107:13
	addi	a0, s8, 2047
	addi	s8, a0, 257
	bne	s1, s7, .LBB0_3
# %bb.10:                               #   in Loop: Header=BB0_2 Depth=2
	.loc	0 104 28 is_stmt 1              # source.c:104:28
	addiw	t3, t3, 1
	.loc	0 104 9 is_stmt 0               # source.c:104:9
	addi	t4, t4, 2
	addi	t6, t6, 2
	ld	s1, 152(sp)                     # 8-byte Folded Reload
	add	s4, s4, s1
	ld	a5, 208(sp)                     # 8-byte Folded Reload
	addi	a5, a5, 1
	ld	ra, 216(sp)                     # 8-byte Folded Reload
	bne	t3, s5, .LBB0_2
# %bb.11:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 166 13 is_stmt 1              # source.c:166:13
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 175 59                        # source.c:175:59
	addi	a0, s2, 768
	ld	t5, 104(sp)                     # 8-byte Folded Reload
	slli	t6, t5, 2
.Lpcrel_hi9:
	auipc	a1, %pcrel_hi(.LCPI0_0)
	.loc	0 193 59                        # source.c:193:59
	addi	a2, s2, 1024
	ld	a3, 48(sp)                      # 8-byte Folded Reload
	.loc	0 172 17                        # source.c:172:17
	#APP
	vle32.v	v1, (a3)
	#NO_APP
.Lpcrel_hi10:
	auipc	a3, %pcrel_hi(.LCPI0_1)
	flw	fs4, %pcrel_lo(.Lpcrel_hi9)(a1)
	ld	t4, 200(sp)                     # 8-byte Folded Reload
	.loc	0 175 59                        # source.c:175:59
	add	a4, a0, t4
	add	a1, a0, t6
	flw	fs3, %pcrel_lo(.Lpcrel_hi10)(a3)
	.loc	0 193 59                        # source.c:193:59
	add	a0, a2, t4
	.loc	0 173 17                        # source.c:173:17
	#APP
	vfmv.v.f	v2, fs1
	#NO_APP
	.loc	0 174 17                        # source.c:174:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 175 17                        # source.c:175:17
	#APP
	vse32.v	v3, (a4)
	#NO_APP
	ld	a3, 56(sp)                      # 8-byte Folded Reload
	.loc	0 172 17                        # source.c:172:17
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 173 17                        # source.c:173:17
	#APP
	vfmv.v.f	v2, fs1
	#NO_APP
	.loc	0 174 17                        # source.c:174:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 175 17                        # source.c:175:17
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	.loc	0 186 13                        # source.c:186:13
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 192 17                        # source.c:192:17
	#APP
	vfmv.v.f	v1, fs4
	#NO_APP
	.loc	0 193 17                        # source.c:193:17
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	.loc	0 194 17                        # source.c:194:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 195 17                        # source.c:195:17
	#APP
	vfmv.v.f	v1, fs3
	#NO_APP
	sd	a4, 48(sp)                      # 8-byte Folded Spill
	.loc	0 196 17                        # source.c:196:17
	#APP
	vle32.v	v2, (a4)
	#NO_APP
	.loc	0 197 17                        # source.c:197:17
	#APP
	vfmul.vv	v4, v1, v2
	#NO_APP
	.loc	0 198 17                        # source.c:198:17
	#APP
	vfadd.vv	v1, v3, v4
	#NO_APP
	.loc	0 199 17                        # source.c:199:17
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	.loc	0 192 17                        # source.c:192:17
	#APP
	vfmv.v.f	v1, fs4
	#NO_APP
	.loc	0 193 59                        # source.c:193:59
	add	a2, a2, t6
	.loc	0 193 17 is_stmt 0              # source.c:193:17
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	.loc	0 194 17 is_stmt 1              # source.c:194:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 195 17                        # source.c:195:17
	#APP
	vfmv.v.f	v1, fs3
	#NO_APP
	sd	a1, 56(sp)                      # 8-byte Folded Spill
	.loc	0 196 17                        # source.c:196:17
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	.loc	0 197 17                        # source.c:197:17
	#APP
	vfmul.vv	v4, v1, v2
	#NO_APP
	.loc	0 198 17                        # source.c:198:17
	#APP
	vfadd.vv	v1, v3, v4
	#NO_APP
	.loc	0 199 17                        # source.c:199:17
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	.loc	0 209 11                        # source.c:209:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a6, 15
	li	a7, 30
	ld	s3, 40(sp)                      # 8-byte Folded Reload
	li	t2, 32
	li	s4, 23
	ld	s8, 32(sp)                      # 8-byte Folded Reload
	ld	t3, 128(sp)                     # 8-byte Folded Reload
	j	.LBB0_13
.LBB0_12:                               #   in Loop: Header=BB0_13 Depth=2
	.loc	0 210 28                        # source.c:210:28
	addiw	a6, a6, 1
	.loc	0 210 9 is_stmt 0               # source.c:210:9
	addi	a7, a7, 2
	beq	a6, t2, .LBB0_26
.LBB0_13:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_21 Depth 3
                                        #         Child Loop BB0_23 Depth 4
                                        #           Child Loop BB0_24 Depth 5
	.loc	0 0 9                           # source.c:0:9
	li	a0, 31
	mv	t0, a7
	bltu	a0, a7, .LBB0_15
# %bb.14:                               #   in Loop: Header=BB0_13 Depth=2
	li	t0, 31
.LBB0_15:                               #   in Loop: Header=BB0_13 Depth=2
	slliw	a4, a6, 1
	mv	t1, a4
	bltu	a0, a4, .LBB0_17
# %bb.16:                               #   in Loop: Header=BB0_13 Depth=2
	li	t1, 31
.LBB0_17:                               #   in Loop: Header=BB0_13 Depth=2
	addi	a4, a4, 1
	li	a0, 62
	bltu	a4, a0, .LBB0_19
# %bb.18:                               #   in Loop: Header=BB0_13 Depth=2
	li	a4, 62
.LBB0_19:                               #   in Loop: Header=BB0_13 Depth=2
	slli	a3, t0, 16
	add	a3, a3, t3
	mv	a0, ra
	j	.LBB0_21
.LBB0_20:                               #   in Loop: Header=BB0_21 Depth=3
	.loc	0 213 58 is_stmt 1              # source.c:213:58
	addi	a0, a0, 1
	.loc	0 213 13 is_stmt 0              # source.c:213:13
	addi	a3, a3, 1024
	beq	a0, s7, .LBB0_12
.LBB0_21:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_13 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_23 Depth 4
                                        #           Child Loop BB0_24 Depth 5
	.loc	0 216 17 is_stmt 1              # source.c:216:17
	bltu	a4, t1, .LBB0_20
# %bb.22:                               #   in Loop: Header=BB0_21 Depth=3
	.loc	0 0 17 is_stmt 0                # source.c:0:17
	slli	a1, a0, 2
	add	a1, a1, s2
	.loc	0 223 59 is_stmt 1              # source.c:223:59
	flw	fa5, 0(a1)
	mv	s1, a3
	mv	a2, t0
.LBB0_23:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_13 Depth=2
                                        #       Parent Loop BB0_21 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_24 Depth 5
	.loc	0 223 19                        # source.c:223:19
	#APP
	vfmv.s.f	v0, fa5
	#NO_APP
	mv	s0, a2
	li	a2, 16
	mv	a5, s1
.LBB0_24:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_13 Depth=2
                                        #       Parent Loop BB0_21 Depth=3
                                        #         Parent Loop BB0_23 Depth=4
                                        # =>        This Inner Loop Header: Depth=5
	.loc	0 228 23                        # source.c:228:23
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	.loc	0 229 67                        # source.c:229:67
	flw	fa5, 768(a1)
	.loc	0 229 23 is_stmt 0              # source.c:229:23
	#APP
	vfsub.vf	v3, v1, fa5
	#NO_APP
	.loc	0 230 23 is_stmt 1              # source.c:230:23
	#APP
	vfmul.vv	v3, v3, v3
	#NO_APP
	.loc	0 231 23                        # source.c:231:23
	#APP
	vfredosum.vs	v0, v3, v0
	#NO_APP
	.loc	0 224 36                        # source.c:224:36
	addi	a2, a2, -1
	addi	a5, a5, 64
	.loc	0 224 19 is_stmt 0              # source.c:224:19
	bnez	a2, .LBB0_24
# %bb.25:                               #   in Loop: Header=BB0_23 Depth=4
	.loc	0 236 19 is_stmt 1              # source.c:236:19
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	.loc	0 216 75                        # source.c:216:75
	addi	a2, s0, 1
	.loc	0 236 19                        # source.c:236:19
	fsw	fa5, 0(a1)
	.loc	0 216 17                        # source.c:216:17
	add	s1, s1, s9
	bltu	s0, a4, .LBB0_23
	j	.LBB0_20
.LBB0_26:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 250 13                        # source.c:250:13
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 259 59                        # source.c:259:59
	addi	a0, s2, 1280
	ld	a1, 72(sp)                      # 8-byte Folded Reload
	.loc	0 256 17                        # source.c:256:17
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 259 59                        # source.c:259:59
	add	a7, a0, t4
	.loc	0 257 17                        # source.c:257:17
	#APP
	vfmv.v.f	v2, fs1
	#NO_APP
	.loc	0 258 17                        # source.c:258:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 259 17                        # source.c:259:17
	#APP
	vse32.v	v3, (a7)
	#NO_APP
	ld	a1, 64(sp)                      # 8-byte Folded Reload
	.loc	0 256 17                        # source.c:256:17
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 257 17                        # source.c:257:17
	#APP
	vfmv.v.f	v2, fs1
	#NO_APP
	.loc	0 258 17                        # source.c:258:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	sd	t6, 208(sp)                     # 8-byte Folded Spill
	.loc	0 259 59                        # source.c:259:59
	add	a6, a0, t6
	.loc	0 259 17 is_stmt 0              # source.c:259:17
	#APP
	vse32.v	v3, (a6)
	#NO_APP
	ld	s0, 144(sp)                     # 8-byte Folded Reload
	ld	s1, 136(sp)                     # 8-byte Folded Reload
	ld	a1, 96(sp)                      # 8-byte Folded Reload
.LBB0_27:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	.loc	0 268 41 is_stmt 1              # source.c:268:41
	flw	fa5, 0(s0)
.Lpcrel_hi11:
	auipc	a0, %pcrel_hi(.LCPI0_2)
	fld	fa4, %pcrel_lo(.Lpcrel_hi11)(a0)
	fcvt.d.s	fa5, fa5
	.loc	0 268 52 is_stmt 0              # source.c:268:52
	fadd.d	fa5, fa5, fa4
	.loc	0 268 41                        # source.c:268:41
	fcvt.s.d	fa5, fa5
	.loc	0 268 35                        # source.c:268:35
	fsqrt.s	fa0, fa5
	.loc	0 268 33                        # source.c:268:33
	feq.s	a0, fa0, fa0
	beqz	a0, .LBB0_29
.LBB0_28:                               #   in Loop: Header=BB0_27 Depth=2
	fdiv.s	fa5, fs2, fa0
	.loc	0 268 26                        # source.c:268:26
	fsw	fa5, 0(s1)
	.loc	0 266 29 is_stmt 1              # source.c:266:29
	addi	s1, s1, 4
	addi	s0, s0, 4
	.loc	0 266 7 is_stmt 0               # source.c:266:7
	bne	s1, a1, .LBB0_27
	j	.LBB0_30
.LBB0_29:                               #   in Loop: Header=BB0_27 Depth=2
	.loc	0 268 33 is_stmt 1              # source.c:268:33
	fmv.s	fa0, fa5
	sd	a6, 72(sp)                      # 8-byte Folded Spill
	sd	a7, 64(sp)                      # 8-byte Folded Spill
	call	sqrtf
.Ltmp1:
	.loc	0 0 33 is_stmt 0                # source.c:0:33
	ld	a7, 64(sp)                      # 8-byte Folded Reload
	ld	a6, 72(sp)                      # 8-byte Folded Reload
	ld	a1, 96(sp)                      # 8-byte Folded Reload
	ld	t5, 104(sp)                     # 8-byte Folded Reload
	ld	t4, 200(sp)                     # 8-byte Folded Reload
	ld	ra, 216(sp)                     # 8-byte Folded Reload
	j	.LBB0_28
.LBB0_30:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 275 13 is_stmt 1              # source.c:275:13
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 281 64                        # source.c:281:64
	slli	s0, ra, 10
.Lpcrel_hi12:
	.loc	0 284 59                        # source.c:284:59
	auipc	a3, %pcrel_hi(bn_invstd)
	.loc	0 281 64                        # source.c:281:64
	slli	a1, t5, 10
	.loc	0 303 59                        # source.c:303:59
	addi	a2, s2, 1536
.Lpcrel_hi14:
	auipc	a4, %pcrel_hi(.LCPI0_3)
	flw	fa5, %pcrel_lo(.Lpcrel_hi14)(a4)
	.loc	0 281 64                        # source.c:281:64
	add	a4, s11, s0
	.loc	0 284 59                        # source.c:284:59
	addi	t6, a3, %pcrel_lo(.Lpcrel_hi12)
	li	s1, 1024
	.loc	0 281 17                        # source.c:281:17
	#APP
	vlse32.v	v1, (a4), s1
	#NO_APP
	.loc	0 286 64                        # source.c:286:64
	add	a3, s8, s0
	ld	a0, 48(sp)                      # 8-byte Folded Reload
	.loc	0 282 17                        # source.c:282:17
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	.loc	0 284 59                        # source.c:284:59
	add	a4, t6, t4
	.loc	0 283 17                        # source.c:283:17
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 284 17                        # source.c:284:17
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 281 64                        # source.c:281:64
	add	a4, s11, a1
	.loc	0 285 17                        # source.c:285:17
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 286 17                        # source.c:286:17
	#APP
	vsse32.v	v2, (a3), s1
	#NO_APP
	.loc	0 281 17                        # source.c:281:17
	#APP
	vlse32.v	v1, (a4), s1
	#NO_APP
	.loc	0 286 64                        # source.c:286:64
	add	a4, s8, a1
	ld	a0, 56(sp)                      # 8-byte Folded Reload
	.loc	0 282 17                        # source.c:282:17
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	ld	a0, 208(sp)                     # 8-byte Folded Reload
	.loc	0 284 59                        # source.c:284:59
	add	a5, t6, a0
	.loc	0 283 17                        # source.c:283:17
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 284 17                        # source.c:284:17
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	.loc	0 303 59                        # source.c:303:59
	add	a5, a2, t4
	.loc	0 285 17                        # source.c:285:17
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 286 17                        # source.c:286:17
	#APP
	vsse32.v	v2, (a4), s1
	#NO_APP
	.loc	0 297 13                        # source.c:297:13
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 303 17                        # source.c:303:17
	#APP
	vle32.v	v1, (a5)
	#NO_APP
.Lpcrel_hi13:
	.loc	0 306 59                        # source.c:306:59
	auipc	a5, %pcrel_hi(.L_MergedGlobals.1)
	addi	t0, a5, %pcrel_lo(.Lpcrel_hi13)
	.loc	0 308 64                        # source.c:308:64
	add	s0, s0, s3
	.loc	0 303 59                        # source.c:303:59
	add	a2, a2, a0
	.loc	0 308 64                        # source.c:308:64
	add	a1, a1, s3
	.loc	0 304 17                        # source.c:304:17
	#APP
	vlse32.v	v2, (a3), s1
	#NO_APP
	.loc	0 306 59                        # source.c:306:59
	add	a3, t0, t4
	.loc	0 305 17                        # source.c:305:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 306 17                        # source.c:306:17
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 306 59 is_stmt 0              # source.c:306:59
	add	a3, t0, a0
	.loc	0 307 17 is_stmt 1              # source.c:307:17
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 308 17                        # source.c:308:17
	#APP
	vsse32.v	v2, (s0), s1
	#NO_APP
	.loc	0 326 59                        # source.c:326:59
	addi	s0, t0, 256
	add	a5, s0, t4
	.loc	0 303 17                        # source.c:303:17
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 304 17                        # source.c:304:17
	#APP
	vlse32.v	v2, (a4), s1
	#NO_APP
	.loc	0 305 17                        # source.c:305:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 306 17                        # source.c:306:17
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 307 17                        # source.c:307:17
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 308 17                        # source.c:308:17
	#APP
	vsse32.v	v2, (a1), s1
	#NO_APP
	.loc	0 319 13                        # source.c:319:13
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 325 17                        # source.c:325:17
	#APP
	vfmv.v.f	v1, fs4
	#NO_APP
	.loc	0 326 17                        # source.c:326:17
	#APP
	vle32.v	v2, (a5)
	#NO_APP
	.loc	0 327 17                        # source.c:327:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 328 17                        # source.c:328:17
	#APP
	vfmv.v.f	v1, fs3
	#NO_APP
	.loc	0 329 17                        # source.c:329:17
	#APP
	vle32.v	v2, (a7)
	#NO_APP
	.loc	0 330 17                        # source.c:330:17
	#APP
	vfmv.v.f	v4, fa5
	#NO_APP
	.loc	0 331 17                        # source.c:331:17
	#APP
	vfmul.vv	v5, v2, v4
	#NO_APP
	.loc	0 332 17                        # source.c:332:17
	#APP
	vfmul.vv	v2, v1, v5
	#NO_APP
	.loc	0 333 17                        # source.c:333:17
	#APP
	vfadd.vv	v1, v3, v2
	#NO_APP
	.loc	0 334 17                        # source.c:334:17
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	.loc	0 325 17                        # source.c:325:17
	#APP
	vfmv.v.f	v1, fs4
	#NO_APP
	.loc	0 326 59                        # source.c:326:59
	add	a0, a0, s0
	.loc	0 326 17 is_stmt 0              # source.c:326:17
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	.loc	0 327 17 is_stmt 1              # source.c:327:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 328 17                        # source.c:328:17
	#APP
	vfmv.v.f	v1, fs3
	#NO_APP
	.loc	0 329 17                        # source.c:329:17
	#APP
	vle32.v	v2, (a6)
	#NO_APP
	.loc	0 330 17                        # source.c:330:17
	#APP
	vfmv.v.f	v4, fa5
	#NO_APP
	.loc	0 331 17                        # source.c:331:17
	#APP
	vfmul.vv	v5, v2, v4
	#NO_APP
	.loc	0 332 17                        # source.c:332:17
	#APP
	vfmul.vv	v2, v1, v5
	#NO_APP
	.loc	0 333 17                        # source.c:333:17
	#APP
	vfadd.vv	v1, v3, v2
	#NO_APP
	.loc	0 334 17                        # source.c:334:17
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	li	a6, 15
.LBB0_31:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_34 Depth 3
                                        #         Child Loop BB0_35 Depth 4
	.loc	0 0 17 is_stmt 0                # source.c:0:17
	slliw	a3, a6, 1
	li	a0, 31
	mv	a7, a3
	bltu	a0, a3, .LBB0_33
# %bb.32:                               #   in Loop: Header=BB0_31 Depth=2
	li	a7, 31
.LBB0_33:                               #   in Loop: Header=BB0_31 Depth=2
	addi	t2, a3, 1
	addi	t3, a3, 2
	mv	t1, ra
.LBB0_34:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_31 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_35 Depth 4
	slli	a4, t1, 10
	slli	s0, t1, 2
	add	t4, s11, a4
	add	s1, s2, s0
	add	t5, t6, s0
	add	a0, s8, a4
	add	s0, s0, t0
	add	a4, a4, s3
	mv	a2, a7
.LBB0_35:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_31 Depth=2
                                        #       Parent Loop BB0_34 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 350 123 is_stmt 1             # source.c:350:123
	subw	a3, t3, a2
	.loc	0 352 74                        # source.c:352:74
	slli	a5, a2, 2
	.loc	0 350 15                        # source.c:350:15
	#APP
	vsetvli	a3, a3, e32, m1, ta, ma
	#NO_APP
	.loc	0 352 59                        # source.c:352:59
	addi	a1, a5, -120
	add	a5, t4, a1
	.loc	0 352 17 is_stmt 0              # source.c:352:17
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	.loc	0 353 65 is_stmt 1              # source.c:353:65
	flw	fa5, 768(s1)
	.loc	0 353 17 is_stmt 0              # source.c:353:17
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 354 17 is_stmt 1              # source.c:354:17
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 355 65                        # source.c:355:65
	flw	fa5, 0(t5)
	.loc	0 357 59                        # source.c:357:59
	add	a5, a0, a1
	.loc	0 355 17                        # source.c:355:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 356 17                        # source.c:356:17
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 357 17                        # source.c:357:17
	#APP
	vse32.v	v2, (a5)
	#NO_APP
	.loc	0 358 65                        # source.c:358:65
	flw	fa5, 1536(s1)
	.loc	0 358 17 is_stmt 0              # source.c:358:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 359 17 is_stmt 1              # source.c:359:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 360 65                        # source.c:360:65
	flw	fa5, 0(s0)
	.loc	0 360 17 is_stmt 0              # source.c:360:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 361 17 is_stmt 1              # source.c:361:17
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 362 59                        # source.c:362:59
	add	a1, a1, a4
	.loc	0 362 17 is_stmt 0              # source.c:362:17
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	.loc	0 364 18 is_stmt 1              # source.c:364:18
	addw	a2, a2, a3
	.loc	0 347 13                        # source.c:347:13
	bge	t2, a2, .LBB0_35
# %bb.36:                               #   in Loop: Header=BB0_34 Depth=3
	.loc	0 343 54                        # source.c:343:54
	addi	t1, t1, 1
	.loc	0 343 9 is_stmt 0               # source.c:343:9
	bne	t1, s7, .LBB0_34
# %bb.37:                               #   in Loop: Header=BB0_31 Depth=2
	.loc	0 341 33 is_stmt 1              # source.c:341:33
	addiw	a6, a6, 1
	.loc	0 341 7 is_stmt 0               # source.c:341:7
	bne	a6, s4, .LBB0_31
# %bb.38:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 375 11 is_stmt 1              # source.c:375:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a7, 30
	li	a6, 15
	ld	s3, 120(sp)                     # 8-byte Folded Reload
	ld	s8, 112(sp)                     # 8-byte Folded Reload
.LBB0_39:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_42 Depth 3
                                        #         Child Loop BB0_43 Depth 4
	.loc	0 0 11 is_stmt 0                # source.c:0:11
	li	a1, 31
	mv	a0, a7
	bltu	a1, a7, .LBB0_41
# %bb.40:                               #   in Loop: Header=BB0_39 Depth=2
	li	a0, 31
.LBB0_41:                               #   in Loop: Header=BB0_39 Depth=2
	addi	t1, a0, -1
	slli	a0, a0, 6
	add	t2, s3, a0
	add	t3, s8, a0
	ld	t4, 160(sp)                     # 8-byte Folded Reload
	add	t4, t4, a0
	slli	a0, a6, 1
	mv	t5, ra
.LBB0_42:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_39 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_43 Depth 4
	slli	s0, t5, 2
	add	s1, s2, s0
	add	a3, t6, s0
	add	s0, s0, t0
	mv	a5, t4
	mv	a4, t3
	mv	a2, t2
	mv	a1, t1
.LBB0_43:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_39 Depth=2
                                        #       Parent Loop BB0_42 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 389 25 is_stmt 1              # source.c:389:25
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 390 73                        # source.c:390:73
	flw	fa5, 768(s1)
	.loc	0 390 25 is_stmt 0              # source.c:390:25
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 391 25 is_stmt 1              # source.c:391:25
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 392 73                        # source.c:392:73
	flw	fa5, 0(a3)
	.loc	0 392 25 is_stmt 0              # source.c:392:25
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 393 25 is_stmt 1              # source.c:393:25
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 394 25                        # source.c:394:25
	#APP
	vse32.v	v2, (a4)
	#NO_APP
	.loc	0 395 73                        # source.c:395:73
	flw	fa5, 1536(s1)
	.loc	0 395 25 is_stmt 0              # source.c:395:25
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 396 25 is_stmt 1              # source.c:396:25
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 397 73                        # source.c:397:73
	flw	fa5, 0(s0)
	.loc	0 397 25 is_stmt 0              # source.c:397:25
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 398 25 is_stmt 1              # source.c:398:25
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 399 25                        # source.c:399:25
	#APP
	vse32.v	v2, (a5)
	#NO_APP
	.loc	0 382 47                        # source.c:382:47
	addi	a1, a1, 1
	addi	a2, a2, 64
	addi	a4, a4, 64
	addi	a5, a5, 64
	.loc	0 382 17 is_stmt 0              # source.c:382:17
	bgeu	a0, a1, .LBB0_43
# %bb.44:                               #   in Loop: Header=BB0_42 Depth=3
	.loc	0 379 58 is_stmt 1              # source.c:379:58
	addi	t5, t5, 1
	.loc	0 379 13 is_stmt 0              # source.c:379:13
	addi	t2, t2, 1024
	addi	t3, t3, 1024
	addi	t4, t4, 1024
	bne	t5, s7, .LBB0_42
# %bb.45:                               #   in Loop: Header=BB0_39 Depth=2
	.loc	0 376 28 is_stmt 1              # source.c:376:28
	addi	a6, a6, 1
	.loc	0 376 9 is_stmt 0               # source.c:376:9
	addi	a7, a7, 2
	bne	a6, s4, .LBB0_39
# %bb.46:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 416 11 is_stmt 1              # source.c:416:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a1, 62
	li	a2, 31
.LBB0_47:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_50 Depth 3
                                        #         Child Loop BB0_51 Depth 4
                                        #           Child Loop BB0_52 Depth 5
	.loc	0 0 11 is_stmt 0                # source.c:0:11
	li	a0, 63
	mv	t1, a1
	sd	a1, 208(sp)                     # 8-byte Folded Spill
	bltu	a0, a1, .LBB0_49
# %bb.48:                               #   in Loop: Header=BB0_47 Depth=2
	li	t1, 63
.LBB0_49:                               #   in Loop: Header=BB0_47 Depth=2
	slli	t4, t1, 16
	ld	a7, 184(sp)                     # 8-byte Folded Reload
	add	a7, a7, t4
	ld	a6, 176(sp)                     # 8-byte Folded Reload
	add	a6, a6, t4
	ld	a0, 168(sp)                     # 8-byte Folded Reload
	add	t4, t4, a0
	sd	a2, 200(sp)                     # 8-byte Folded Spill
	slli	s3, a2, 1
	mv	t5, ra
.LBB0_50:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_47 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_51 Depth 4
                                        #           Child Loop BB0_52 Depth 5
	slli	ra, t5, 2
	add	s8, t6, ra
	add	a4, s2, ra
	add	a0, t0, ra
	mv	a3, t4
	mv	t3, a6
	mv	t2, a7
	mv	a1, t1
.LBB0_51:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_47 Depth=2
                                        #       Parent Loop BB0_50 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_52 Depth 5
	mv	s4, a1
	.loc	0 425 44 is_stmt 1              # source.c:425:44
	flw	fa5, 0(s8)
	.loc	0 425 32 is_stmt 0              # source.c:425:32
	addi	a1, a1, -62
	.loc	0 425 19                        # source.c:425:19
	add	s1, t6, ra
	slli	a1, a1, 8
	add	s1, s1, a1
	.loc	0 425 42                        # source.c:425:42
	fsw	fa5, 0(s1)
	li	s0, 16
	mv	a5, a3
	mv	a1, t3
	mv	a2, t2
.LBB0_52:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_47 Depth=2
                                        #       Parent Loop BB0_50 Depth=3
                                        #         Parent Loop BB0_51 Depth=4
                                        # =>        This Inner Loop Header: Depth=5
	.loc	0 434 29 is_stmt 1              # source.c:434:29
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 435 77                        # source.c:435:77
	flw	fa5, 768(a4)
	.loc	0 435 29 is_stmt 0              # source.c:435:29
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 436 29 is_stmt 1              # source.c:436:29
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 437 77                        # source.c:437:77
	flw	fa5, 0(s1)
	.loc	0 437 29 is_stmt 0              # source.c:437:29
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 438 29 is_stmt 1              # source.c:438:29
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 439 29                        # source.c:439:29
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	.loc	0 440 77                        # source.c:440:77
	flw	fa5, 1536(a4)
	.loc	0 440 29 is_stmt 0              # source.c:440:29
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 441 29 is_stmt 1              # source.c:441:29
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 442 77                        # source.c:442:77
	flw	fa5, 0(a0)
	.loc	0 442 29 is_stmt 0              # source.c:442:29
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 443 29 is_stmt 1              # source.c:443:29
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 444 29                        # source.c:444:29
	#APP
	vse32.v	v2, (a5)
	#NO_APP
	.loc	0 427 38                        # source.c:427:38
	addi	a2, a2, 64
	addi	a1, a1, 64
	addi	s0, s0, -1
	addi	a5, a5, 64
	.loc	0 427 21 is_stmt 0              # source.c:427:21
	bnez	s0, .LBB0_52
# %bb.53:                               #   in Loop: Header=BB0_51 Depth=4
	.loc	0 423 68 is_stmt 1              # source.c:423:68
	addi	a1, s4, 1
	.loc	0 423 17 is_stmt 0              # source.c:423:17
	add	t2, t2, s9
	add	t3, t3, s9
	add	a3, a3, s9
	bgeu	s3, s4, .LBB0_51
# %bb.54:                               #   in Loop: Header=BB0_50 Depth=3
	.loc	0 420 58 is_stmt 1              # source.c:420:58
	addi	t5, t5, 1
	.loc	0 420 13 is_stmt 0              # source.c:420:13
	addi	a7, a7, 1024
	addi	a6, a6, 1024
	addi	t4, t4, 1024
	bne	t5, s7, .LBB0_50
# %bb.55:                               #   in Loop: Header=BB0_47 Depth=2
	.loc	0 0 13                          # source.c:0:13
	ld	a2, 200(sp)                     # 8-byte Folded Reload
	.loc	0 417 28 is_stmt 1              # source.c:417:28
	addi	a2, a2, 1
	ld	a1, 208(sp)                     # 8-byte Folded Reload
	.loc	0 417 9 is_stmt 0               # source.c:417:9
	addi	a1, a1, 2
	ld	ra, 216(sp)                     # 8-byte Folded Reload
	li	a0, 47
	bne	a2, a0, .LBB0_47
# %bb.56:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 62 5 is_stmt 1                # source.c:62:5
	addi	ra, ra, 32
	addi	s7, s7, 32
	lui	a0, 18
	ld	a1, 192(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 192(sp)                     # 8-byte Folded Spill
	lui	a5, 8
	ld	a6, 128(sp)                     # 8-byte Folded Reload
	add	a6, a6, a5
	ld	a0, 136(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 136(sp)                     # 8-byte Folded Spill
	ld	a0, 144(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 144(sp)                     # 8-byte Folded Spill
	ld	a0, 88(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 1
	ld	a2, 120(sp)                     # 8-byte Folded Reload
	add	a2, a2, a5
	ld	a4, 112(sp)                     # 8-byte Folded Reload
	add	a4, a4, a5
	ld	a1, 160(sp)                     # 8-byte Folded Reload
	add	a1, a1, a5
	sd	a1, 160(sp)                     # 8-byte Folded Spill
	ld	a1, 184(sp)                     # 8-byte Folded Reload
	add	a1, a1, a5
	sd	a1, 184(sp)                     # 8-byte Folded Spill
	ld	a1, 176(sp)                     # 8-byte Folded Reload
	add	a1, a1, a5
	sd	a1, 176(sp)                     # 8-byte Folded Spill
	ld	a1, 80(sp)                      # 8-byte Folded Reload
	andi	a1, a1, 1
	ld	a3, 168(sp)                     # 8-byte Folded Reload
	add	a3, a3, a5
	sd	a3, 168(sp)                     # 8-byte Folded Spill
	li	a3, 0
	ld	s1, 152(sp)                     # 8-byte Folded Reload
	bnez	a1, .LBB0_1
# %bb.57:
	.loc	0 0 5 is_stmt 0                 # source.c:0:5
	li	a0, 0
	.loc	0 492 9 is_stmt 1               # source.c:492:9
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
.Lpcrel_hi15:
	auipc	a2, %pcrel_hi(P)
.Lpcrel_hi16:
	auipc	a3, %pcrel_hi(PoolIdx)
	li	a1, 8
	li	s3, 2
	li	s4, 1
	li	s5, 3
	li	s6, 1024
	li	t4, 64
	addi	a6, a2, %pcrel_lo(.Lpcrel_hi15)
	addi	t2, a3, %pcrel_lo(.Lpcrel_hi16)
	lui	a7, 16
	lui	t0, 4
	li	t1, 32
	li	t3, 0
	ld	s7, 40(sp)                      # 8-byte Folded Reload
.LBB0_58:                               # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_59 Depth 2
                                        #       Child Loop BB0_60 Depth 3
	.loc	0 0 9 is_stmt 0                 # source.c:0:9
	li	t5, 0
	mv	t6, t2
	mv	s2, a6
	mv	s1, s7
.LBB0_59:                               #   Parent Loop BB0_58 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_60 Depth 3
	li	a4, 0
	mv	a2, t6
	mv	a3, s2
.LBB0_60:                               #   Parent Loop BB0_58 Depth=1
                                        #     Parent Loop BB0_59 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 509 27 is_stmt 1              # source.c:509:27
	add	s0, s1, a4
	#APP
	vlse32.v	v1, (s0), a1
	#NO_APP
	.loc	0 510 27                        # source.c:510:27
	addi	a5, s0, 64
	#APP
	vlse32.v	v2, (a5), a1
	#NO_APP
	.loc	0 513 27                        # source.c:513:27
	addi	a5, s0, 4
	.loc	0 511 27                        # source.c:511:27
	#APP
	vmfle.vv	v31, v2, v1
	#NO_APP
	.loc	0 512 27                        # source.c:512:27
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v2, v1, v0
	#NO_APP
	.loc	0 513 27                        # source.c:513:27
	#APP
	vlse32.v	v4, (a5), a1
	#NO_APP
	.loc	0 514 27                        # source.c:514:27
	addi	a5, s0, 68
	#APP
	vlse32.v	v5, (a5), a1
	#NO_APP
	.loc	0 515 27                        # source.c:515:27
	#APP
	vmfle.vv	v30, v5, v4
	#NO_APP
	.loc	0 516 27                        # source.c:516:27
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v6, v5, v4, v0
	#NO_APP
	.loc	0 517 27                        # source.c:517:27
	#APP
	vmfle.vv	v29, v6, v3
	#NO_APP
	.loc	0 518 27                        # source.c:518:27
	#APP
	vmmv.m	v0, v29
	vmerge.vvm	v7, v6, v3, v0
	#NO_APP
	.loc	0 519 27                        # source.c:519:27
	#APP
	vse32.v	v7, (a3)
	#NO_APP
	.loc	0 520 27                        # source.c:520:27
	#APP
	vmfle.vv	v29, v4, v1
	#NO_APP
	.loc	0 521 27                        # source.c:521:27
	#APP
	vmand.mm	v28, v31, v29
	#NO_APP
	.loc	0 522 27                        # source.c:522:27
	#APP
	vmfle.vv	v31, v5, v1
	#NO_APP
	.loc	0 523 27                        # source.c:523:27
	#APP
	vmand.mm	v29, v28, v31
	#NO_APP
	.loc	0 524 27                        # source.c:524:27
	#APP
	vmv.v.x	v1, a0
	#NO_APP
	.loc	0 525 27                        # source.c:525:27
	#APP
	vmfle.vv	v31, v4, v2
	#NO_APP
	.loc	0 526 27                        # source.c:526:27
	#APP
	vmfle.vv	v28, v5, v2
	#NO_APP
	.loc	0 527 27                        # source.c:527:27
	#APP
	vmand.mm	v27, v31, v28
	#NO_APP
	.loc	0 528 27                        # source.c:528:27
	#APP
	vmv.v.x	v2, s3
	#NO_APP
	.loc	0 529 27                        # source.c:529:27
	#APP
	vmv.v.x	v3, s4
	#NO_APP
	.loc	0 530 27                        # source.c:530:27
	#APP
	vmv.v.x	v4, s5
	#NO_APP
	.loc	0 531 27                        # source.c:531:27
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v5, v4, v3, v0
	#NO_APP
	.loc	0 532 27                        # source.c:532:27
	#APP
	vmmv.m	v0, v27
	vmerge.vvm	v3, v5, v2, v0
	#NO_APP
	.loc	0 533 27                        # source.c:533:27
	#APP
	vmmv.m	v0, v29
	vmerge.vvm	v2, v3, v1, v0
	#NO_APP
	.loc	0 534 27                        # source.c:534:27
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	.loc	0 502 37                        # source.c:502:37
	addi	a4, a4, 128
	addi	a3, a3, 32
	addi	a2, a2, 32
	.loc	0 502 19 is_stmt 0              # source.c:502:19
	bne	a4, s6, .LBB0_60
# %bb.61:                               #   in Loop: Header=BB0_59 Depth=2
	.loc	0 499 43 is_stmt 1              # source.c:499:43
	addi	t5, t5, 1
	.loc	0 499 15 is_stmt 0              # source.c:499:15
	addi	s1, s1, 1024
	addi	s2, s2, 256
	addi	t6, t6, 256
	bne	t5, t4, .LBB0_59
# %bb.62:                               #   in Loop: Header=BB0_58 Depth=1
	.loc	0 496 36 is_stmt 1              # source.c:496:36
	addi	t3, t3, 1
	.loc	0 496 11 is_stmt 0              # source.c:496:11
	add	s7, s7, a7
	add	a6, a6, t0
	add	t2, t2, t0
	bne	t3, t1, .LBB0_58
# %bb.63:
	.loc	0 0 11                          # source.c:0:11
	li	a0, 0
.Lpcrel_hi17:
	auipc	a2, %pcrel_hi(PoolIdx+16)
.Lpcrel_hi18:
	auipc	a3, %pcrel_hi(P+16)
.Lpcrel_hi19:
	auipc	s1, %pcrel_hi(Y)
	li	a1, 8
	li	s4, 2
	li	s5, 1
	li	s6, 3
	li	s7, 1024
	li	t5, 64
	lui	a7, 4
	lui	a6, 16
	addi	t0, a2, %pcrel_lo(.Lpcrel_hi17)
	addi	t1, a3, %pcrel_lo(.Lpcrel_hi18)
	addi	t3, s1, %pcrel_lo(.Lpcrel_hi19)
	li	t2, 32
	li	t4, 0
.LBB0_64:                               # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_65 Depth 2
                                        #       Child Loop BB0_66 Depth 3
	li	t6, 0
	mv	s1, t3
	mv	s2, t1
	mv	s3, t0
.LBB0_65:                               #   Parent Loop BB0_64 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_66 Depth 3
	li	a4, 0
	mv	a2, s2
	mv	a3, s3
.LBB0_66:                               #   Parent Loop BB0_64 Depth=1
                                        #     Parent Loop BB0_65 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 509 27 is_stmt 1              # source.c:509:27
	add	s0, s1, a4
	addi	a5, s0, 32
	#APP
	vlse32.v	v1, (a5), a1
	#NO_APP
	.loc	0 510 27                        # source.c:510:27
	addi	a5, s0, 96
	#APP
	vlse32.v	v2, (a5), a1
	#NO_APP
	.loc	0 513 27                        # source.c:513:27
	addi	a5, s0, 36
	.loc	0 511 27                        # source.c:511:27
	#APP
	vmfle.vv	v31, v2, v1
	#NO_APP
	.loc	0 512 27                        # source.c:512:27
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v2, v1, v0
	#NO_APP
	.loc	0 513 27                        # source.c:513:27
	#APP
	vlse32.v	v4, (a5), a1
	#NO_APP
	.loc	0 514 27                        # source.c:514:27
	addi	a5, s0, 100
	#APP
	vlse32.v	v5, (a5), a1
	#NO_APP
	.loc	0 515 27                        # source.c:515:27
	#APP
	vmfle.vv	v30, v5, v4
	#NO_APP
	.loc	0 516 27                        # source.c:516:27
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v6, v5, v4, v0
	#NO_APP
	.loc	0 517 27                        # source.c:517:27
	#APP
	vmfle.vv	v29, v6, v3
	#NO_APP
	.loc	0 518 27                        # source.c:518:27
	#APP
	vmmv.m	v0, v29
	vmerge.vvm	v7, v6, v3, v0
	#NO_APP
	.loc	0 519 27                        # source.c:519:27
	#APP
	vse32.v	v7, (a2)
	#NO_APP
	.loc	0 520 27                        # source.c:520:27
	#APP
	vmfle.vv	v29, v4, v1
	#NO_APP
	.loc	0 521 27                        # source.c:521:27
	#APP
	vmand.mm	v28, v31, v29
	#NO_APP
	.loc	0 522 27                        # source.c:522:27
	#APP
	vmfle.vv	v31, v5, v1
	#NO_APP
	.loc	0 523 27                        # source.c:523:27
	#APP
	vmand.mm	v29, v28, v31
	#NO_APP
	.loc	0 524 27                        # source.c:524:27
	#APP
	vmv.v.x	v1, a0
	#NO_APP
	.loc	0 525 27                        # source.c:525:27
	#APP
	vmfle.vv	v31, v4, v2
	#NO_APP
	.loc	0 526 27                        # source.c:526:27
	#APP
	vmfle.vv	v28, v5, v2
	#NO_APP
	.loc	0 527 27                        # source.c:527:27
	#APP
	vmand.mm	v27, v31, v28
	#NO_APP
	.loc	0 528 27                        # source.c:528:27
	#APP
	vmv.v.x	v2, s4
	#NO_APP
	.loc	0 529 27                        # source.c:529:27
	#APP
	vmv.v.x	v3, s5
	#NO_APP
	.loc	0 530 27                        # source.c:530:27
	#APP
	vmv.v.x	v4, s6
	#NO_APP
	.loc	0 531 27                        # source.c:531:27
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v5, v4, v3, v0
	#NO_APP
	.loc	0 532 27                        # source.c:532:27
	#APP
	vmmv.m	v0, v27
	vmerge.vvm	v3, v5, v2, v0
	#NO_APP
	.loc	0 533 27                        # source.c:533:27
	#APP
	vmmv.m	v0, v29
	vmerge.vvm	v2, v3, v1, v0
	#NO_APP
	.loc	0 534 27                        # source.c:534:27
	#APP
	vse32.v	v2, (a3)
	#NO_APP
	.loc	0 502 37                        # source.c:502:37
	addi	a4, a4, 128
	addi	a3, a3, 32
	addi	a2, a2, 32
	.loc	0 502 19 is_stmt 0              # source.c:502:19
	bne	a4, s7, .LBB0_66
# %bb.67:                               #   in Loop: Header=BB0_65 Depth=2
	.loc	0 499 43 is_stmt 1              # source.c:499:43
	addi	t6, t6, 1
	.loc	0 499 15 is_stmt 0              # source.c:499:15
	addi	s3, s3, 256
	addi	s2, s2, 256
	addi	s1, s1, 1024
	bne	t6, t5, .LBB0_65
# %bb.68:                               #   in Loop: Header=BB0_64 Depth=1
	.loc	0 496 36 is_stmt 1              # source.c:496:36
	addi	t4, t4, 1
	.loc	0 496 11 is_stmt 0              # source.c:496:11
	add	t0, t0, a7
	add	t1, t1, a7
	add	t3, t3, a6
	bne	t4, t2, .LBB0_64
# %bb.69:
	.loc	0 552 1 epilogue_begin is_stmt 1 # source.c:552:1
	ld	ra, 360(sp)                     # 8-byte Folded Reload
	ld	s0, 352(sp)                     # 8-byte Folded Reload
	ld	s1, 344(sp)                     # 8-byte Folded Reload
	ld	s2, 336(sp)                     # 8-byte Folded Reload
	ld	s3, 328(sp)                     # 8-byte Folded Reload
	ld	s4, 320(sp)                     # 8-byte Folded Reload
	ld	s5, 312(sp)                     # 8-byte Folded Reload
	ld	s6, 304(sp)                     # 8-byte Folded Reload
	ld	s7, 296(sp)                     # 8-byte Folded Reload
	ld	s8, 288(sp)                     # 8-byte Folded Reload
	ld	s9, 280(sp)                     # 8-byte Folded Reload
	ld	s10, 272(sp)                    # 8-byte Folded Reload
	ld	s11, 264(sp)                    # 8-byte Folded Reload
	fld	fs0, 256(sp)                    # 8-byte Folded Reload
	fld	fs1, 248(sp)                    # 8-byte Folded Reload
	fld	fs2, 240(sp)                    # 8-byte Folded Reload
	fld	fs3, 232(sp)                    # 8-byte Folded Reload
	fld	fs4, 224(sp)                    # 8-byte Folded Reload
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
	addi	sp, sp, 368
	.cfi_def_cfa_offset 0
	ret
.Ltmp2:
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

	.globl	bn_sqsum
.set bn_sqsum, .L_MergedGlobals
	.size	bn_sqsum, 256
	.globl	bn_sum
.set bn_sum, .L_MergedGlobals+256
	.size	bn_sum, 256
	.globl	bias
.set bias, .L_MergedGlobals+512
	.size	bias, 256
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
	.asciz	"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/fusion/four_variants_20261116/validation_simple_placement/NCHW_H4_simple" # string offset=114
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
