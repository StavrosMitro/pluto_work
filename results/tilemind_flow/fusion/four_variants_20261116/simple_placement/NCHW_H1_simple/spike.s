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
	.file	0 "/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/fusion/four_variants_20261116/validation_simple_placement/NCHW_H1_simple" "source.c" md5 0xd44346bffb4a26f1b7e7dfbcf4c8e249
	.loc	0 27 0                          # source.c:27:0
	.cfi_sections .debug_frame
	.cfi_startproc
# %bb.0:
	addi	sp, sp, -688
	.cfi_def_cfa_offset 688
	sd	ra, 680(sp)                     # 8-byte Folded Spill
	sd	s0, 672(sp)                     # 8-byte Folded Spill
	sd	s1, 664(sp)                     # 8-byte Folded Spill
	sd	s2, 656(sp)                     # 8-byte Folded Spill
	sd	s3, 648(sp)                     # 8-byte Folded Spill
	sd	s4, 640(sp)                     # 8-byte Folded Spill
	sd	s5, 632(sp)                     # 8-byte Folded Spill
	sd	s6, 624(sp)                     # 8-byte Folded Spill
	sd	s7, 616(sp)                     # 8-byte Folded Spill
	sd	s8, 608(sp)                     # 8-byte Folded Spill
	sd	s9, 600(sp)                     # 8-byte Folded Spill
	sd	s10, 592(sp)                    # 8-byte Folded Spill
	sd	s11, 584(sp)                    # 8-byte Folded Spill
	fsd	fs0, 576(sp)                    # 8-byte Folded Spill
	fsd	fs1, 568(sp)                    # 8-byte Folded Spill
	fsd	fs2, 560(sp)                    # 8-byte Folded Spill
	fsd	fs3, 552(sp)                    # 8-byte Folded Spill
	fsd	fs4, 544(sp)                    # 8-byte Folded Spill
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
	auipc	t0, %pcrel_hi(R)
	lui	a6, 1048080
	lui	s4, 1047584
.Lpcrel_hi1:
	auipc	t4, %pcrel_hi(Xnorm)
.Lpcrel_hi2:
	auipc	a5, %pcrel_hi(Y)
.Lpcrel_hi3:
	auipc	s1, %pcrel_hi(PoolIdx)
	lui	a7, 1048328
.Lpcrel_hi4:
	auipc	s0, %pcrel_hi(P)
.Lpcrel_hi5:
	auipc	t6, %pcrel_hi(W+16)
.Lpcrel_hi6:
	auipc	s2, %pcrel_hi(.L_MergedGlobals)
	li	ra, 32
.Lpcrel_hi7:
	auipc	s3, %pcrel_hi(bn_invstd)
	lui	t1, 20
	fmv.w.x	fs0, zero
	lui	t2, 41
	lui	t3, 233472
	lui	t5, 260096
	addi	s7, t0, %pcrel_lo(.Lpcrel_hi0)
	addi	s9, t4, %pcrel_lo(.Lpcrel_hi1)
	addi	s10, a5, %pcrel_lo(.Lpcrel_hi2)
	addi	a1, s1, %pcrel_lo(.Lpcrel_hi3)
	addi	s8, s0, %pcrel_lo(.Lpcrel_hi4)
	addiw	a5, s4, 544
	addiw	s1, s4, 512
	addiw	s5, s4, 68
	addiw	t4, s4, 64
	addiw	t0, s4, 4
	addi	a4, t6, %pcrel_lo(.Lpcrel_hi5)
	sd	a4, 288(sp)                     # 8-byte Folded Spill
	addi	s2, s2, %pcrel_lo(.Lpcrel_hi6)
	addi	t6, s3, %pcrel_lo(.Lpcrel_hi7)
	addiw	a4, t1, 1024
	addiw	s0, t2, -2048
	fmv.w.x	fs1, t3
	fmv.w.x	fs2, t5
	add	a6, a6, s7
	add	a0, s7, s4
	sd	a0, 280(sp)                     # 8-byte Folded Spill
	add	a0, s9, s4
	sd	a0, 272(sp)                     # 8-byte Folded Spill
	add	s4, s4, s10
	sd	s4, 264(sp)                     # 8-byte Folded Spill
	sd	a1, 152(sp)                     # 8-byte Folded Spill
	add	a1, a1, a7
	sd	a1, 256(sp)                     # 8-byte Folded Spill
	sd	s8, 144(sp)                     # 8-byte Folded Spill
	add	a7, a7, s8
	sd	a7, 248(sp)                     # 8-byte Folded Spill
	add	a0, s7, a5
	sd	a0, 240(sp)                     # 8-byte Folded Spill
	add	a0, s7, s1
	sd	a0, 232(sp)                     # 8-byte Folded Spill
	add	a0, s9, a5
	sd	a0, 224(sp)                     # 8-byte Folded Spill
	add	a0, s9, s1
	sd	a0, 216(sp)                     # 8-byte Folded Spill
	add	a5, a5, s10
	sd	a5, 208(sp)                     # 8-byte Folded Spill
	add	s1, s1, s10
	sd	s1, 200(sp)                     # 8-byte Folded Spill
	add	s5, s5, s10
	sd	s5, 192(sp)                     # 8-byte Folded Spill
	add	t4, t4, s10
	sd	t4, 184(sp)                     # 8-byte Folded Spill
	add	t0, t0, s10
	sd	t0, 176(sp)                     # 8-byte Folded Spill
	li	s8, 8
	lui	s6, 16
	li	a5, 0
	li	s3, 32
	sd	zero, 520(sp)                   # 8-byte Folded Spill
	li	s5, 0
	sd	s2, 400(sp)                     # 8-byte Folded Spill
	addi	a0, s2, 1280
	sd	a0, 136(sp)                     # 8-byte Folded Spill
	addi	s1, s7, -1920
	addi	a3, s9, -1920
	addi	a2, s10, -1920
	addi	a0, s7, 544
	sd	a0, 128(sp)                     # 8-byte Folded Spill
	addi	a0, s7, 512
	sd	a0, 120(sp)                     # 8-byte Folded Spill
	addi	a0, s9, 544
	sd	a0, 112(sp)                     # 8-byte Folded Spill
	sd	s9, 24(sp)                      # 8-byte Folded Spill
	addi	a0, s9, 512
	sd	a0, 104(sp)                     # 8-byte Folded Spill
	addi	a0, s10, 544
	sd	a0, 96(sp)                      # 8-byte Folded Spill
	sd	s10, 160(sp)                    # 8-byte Folded Spill
	addi	a0, s10, 512
	sd	a0, 88(sp)                      # 8-byte Folded Spill
	sd	t6, 16(sp)                      # 8-byte Folded Spill
	sd	t6, 80(sp)                      # 8-byte Folded Spill
	li	a1, 1
	sd	a4, 408(sp)                     # 8-byte Folded Spill
	sd	s0, 168(sp)                     # 8-byte Folded Spill
	sd	s7, 8(sp)                       # 8-byte Folded Spill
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
                                        #       Child Loop BB0_48 Depth 3
                                        #         Child Loop BB0_49 Depth 4
                                        #     Child Loop BB0_53 Depth 2
                                        #       Child Loop BB0_56 Depth 3
                                        #         Child Loop BB0_57 Depth 4
                                        #           Child Loop BB0_58 Depth 5
                                        #           Child Loop BB0_60 Depth 5
	sd	a1, 32(sp)                      # 8-byte Folded Spill
	sd	a2, 48(sp)                      # 8-byte Folded Spill
	sd	a3, 56(sp)                      # 8-byte Folded Spill
	sd	s1, 64(sp)                      # 8-byte Folded Spill
	sd	a6, 72(sp)                      # 8-byte Folded Spill
	li	t2, 0
	li	t4, 0
	li	t3, 0
	sd	a5, 40(sp)                      # 8-byte Folded Spill
.Ltmp0:
	.loc	0 70 13 prologue_end            # source.c:70:13
	slli	a0, a5, 7
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 77 59                         # source.c:77:59
	slli	t1, s5, 2
	sd	s5, 312(sp)                     # 8-byte Folded Spill
	.loc	0 71 44                         # source.c:71:44
	addi	s5, s5, 16
	sd	s5, 528(sp)                     # 8-byte Folded Spill
	ld	a6, 400(sp)                     # 8-byte Folded Reload
	.loc	0 95 59                         # source.c:95:59
	addi	t0, a6, 256
	ld	a1, 16(sp)                      # 8-byte Folded Reload
	.loc	0 70 13                         # source.c:70:13
	add	a0, a0, a1
	.loc	0 76 17                         # source.c:76:17
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	.loc	0 77 59                         # source.c:77:59
	add	a7, a6, t1
	addi	a1, t1, 64
	sd	t1, 536(sp)                     # 8-byte Folded Spill
	.loc	0 95 59                         # source.c:95:59
	add	t1, t1, t0
	.loc	0 70 13                         # source.c:70:13
	addi	a0, a0, 128
	sd	a0, 504(sp)                     # 8-byte Folded Spill
	.loc	0 77 17                         # source.c:77:17
	#APP
	vse32.v	v1, (a7)
	#NO_APP
	.loc	0 77 59 is_stmt 0               # source.c:77:59
	add	a6, a6, a1
	.loc	0 76 17 is_stmt 1               # source.c:76:17
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	.loc	0 77 17                         # source.c:77:17
	#APP
	vse32.v	v1, (a6)
	#NO_APP
	.loc	0 88 13                         # source.c:88:13
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 94 17                         # source.c:94:17
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	.loc	0 95 17                         # source.c:95:17
	#APP
	vse32.v	v1, (t1)
	#NO_APP
	.loc	0 94 17                         # source.c:94:17
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	.loc	0 95 59                         # source.c:95:59
	add	t0, t0, a1
	.loc	0 95 17 is_stmt 0               # source.c:95:17
	#APP
	vse32.v	v1, (t0)
	#NO_APP
	.loc	0 105 11 is_stmt 1              # source.c:105:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
.Lpcrel_hi8:
	auipc	a0, %pcrel_hi(I)
	addi	t5, a0, %pcrel_lo(.Lpcrel_hi8)
	li	t6, 2
	sd	s3, 384(sp)                     # 8-byte Folded Spill
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
                                        #             Child Loop BB0_6 Depth 6
	.loc	0 109 13                        # source.c:109:13
	mul	s2, t2, s0
	add	s2, s2, a4
	ld	s5, 288(sp)                     # 8-byte Folded Reload
	ld	s9, 312(sp)                     # 8-byte Folded Reload
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
                                        #             Child Loop BB0_6 Depth 6
	.loc	0 0 13 is_stmt 0                # source.c:0:13
	li	s3, 0
	slli	a1, s9, 2
	ld	a0, 400(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	mv	s4, t5
	mv	s11, t4
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_5 Depth 5
                                        #             Child Loop BB0_6 Depth 6
	li	a3, 0
	.loc	0 115 21 is_stmt 1              # source.c:115:21
	mul	s10, s3, a4
	add	s10, s10, s2
	mv	s0, s4
.LBB0_5:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        #         Parent Loop BB0_4 Depth=4
                                        # =>        This Loop Header: Depth=5
                                        #             Child Loop BB0_6 Depth 6
	.loc	0 123 63                        # source.c:123:63
	flw	fa5, 512(a1)
	li	a0, 72
	mul	a2, a3, a0
	add	a2, a2, s10
.Lpcrel_hi9:
	auipc	a4, %pcrel_hi(I)
	.loc	0 123 23 is_stmt 0              # source.c:123:23
	#APP
	vfmv.v.f	v0, fa5
	#NO_APP
	.loc	0 123 63                        # source.c:123:63
	addi	a4, a4, %pcrel_lo(.Lpcrel_hi9)
	add	a2, a2, a4
	.loc	0 115 46 is_stmt 1              # source.c:115:46
	addi	s1, a3, 1
	mv	a4, s5
	mv	a5, s0
.LBB0_6:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        #         Parent Loop BB0_4 Depth=4
                                        #           Parent Loop BB0_5 Depth=5
                                        # =>          This Inner Loop Header: Depth=6
	.loc	0 126 25                        # source.c:126:25
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	.loc	0 127 70                        # source.c:127:70
	flw	fa5, -16(a4)
	.loc	0 128 25                        # source.c:128:25
	addi	a0, a5, 72
	.loc	0 127 25                        # source.c:127:25
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	.loc	0 128 25                        # source.c:128:25
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	.loc	0 129 76                        # source.c:129:76
	flw	fa5, 64(a5)
	.loc	0 129 25 is_stmt 0              # source.c:129:25
	#APP
	vfslide1down.vf	v1, v1, fa5
	#NO_APP
	.loc	0 130 70 is_stmt 1              # source.c:130:70
	flw	fa5, -12(a4)
	.loc	0 130 25 is_stmt 0              # source.c:130:25
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	.loc	0 131 76 is_stmt 1              # source.c:131:76
	flw	fa5, 68(a5)
	.loc	0 131 25 is_stmt 0              # source.c:131:25
	#APP
	vfslide1down.vf	v1, v1, fa5
	#NO_APP
	.loc	0 132 70 is_stmt 1              # source.c:132:70
	flw	fa5, -8(a4)
	.loc	0 132 25 is_stmt 0              # source.c:132:25
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	.loc	0 133 70 is_stmt 1              # source.c:133:70
	flw	fa5, -4(a4)
	.loc	0 133 25 is_stmt 0              # source.c:133:25
	#APP
	vfmacc.vf	v0, fa5, v2
	#NO_APP
	.loc	0 134 25 is_stmt 1              # source.c:134:25
	addi	a0, a5, 144
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 135 76                        # source.c:135:76
	flw	fa5, 136(a5)
	.loc	0 135 25 is_stmt 0              # source.c:135:25
	#APP
	vfslide1down.vf	v2, v2, fa5
	#NO_APP
	.loc	0 136 70 is_stmt 1              # source.c:136:70
	flw	fa5, 0(a4)
	.loc	0 136 25 is_stmt 0              # source.c:136:25
	#APP
	vfmacc.vf	v0, fa5, v2
	#NO_APP
	.loc	0 137 76 is_stmt 1              # source.c:137:76
	flw	fa5, 140(a5)
	.loc	0 137 25 is_stmt 0              # source.c:137:25
	#APP
	vfslide1down.vf	v2, v2, fa5
	#NO_APP
	.loc	0 138 70 is_stmt 1              # source.c:138:70
	flw	fa5, 4(a4)
	.loc	0 138 25 is_stmt 0              # source.c:138:25
	#APP
	vfmacc.vf	v0, fa5, v2
	#NO_APP
	.loc	0 139 70 is_stmt 1              # source.c:139:70
	flw	fa5, 8(a4)
	.loc	0 139 25 is_stmt 0              # source.c:139:25
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	.loc	0 140 76 is_stmt 1              # source.c:140:76
	flw	fa5, 208(a5)
	.loc	0 140 25 is_stmt 0              # source.c:140:25
	#APP
	vfslide1down.vf	v1, v1, fa5
	#NO_APP
	.loc	0 141 70 is_stmt 1              # source.c:141:70
	flw	fa5, 12(a4)
	.loc	0 141 25 is_stmt 0              # source.c:141:25
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	.loc	0 142 76 is_stmt 1              # source.c:142:76
	flw	fa5, 212(a5)
	.loc	0 142 25 is_stmt 0              # source.c:142:25
	#APP
	vfslide1down.vf	v1, v1, fa5
	#NO_APP
	.loc	0 143 70 is_stmt 1              # source.c:143:70
	flw	fa5, 16(a4)
	.loc	0 143 25 is_stmt 0              # source.c:143:25
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	.loc	0 124 41 is_stmt 1              # source.c:124:41
	addi	a5, a5, 1296
	addi	a4, a4, 36
	.loc	0 124 23 is_stmt 0              # source.c:124:23
	bne	a5, a2, .LBB0_6
# %bb.7:                                #   in Loop: Header=BB0_5 Depth=5
	.loc	0 146 65 is_stmt 1              # source.c:146:65
	slli	a0, s11, 16
.Lpcrel_hi10:
	auipc	a2, %pcrel_hi(O)
	slli	a4, s9, 10
	slli	a3, a3, 6
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi10)
	add	a5, a4, a3
	.loc	0 148 65                        # source.c:148:65
	add	a3, a3, a4
	add	a4, s7, a0
	.loc	0 146 65                        # source.c:146:65
	add	a0, a0, a2
	.loc	0 148 65                        # source.c:148:65
	add	a3, a3, a4
	.loc	0 146 65                        # source.c:146:65
	add	a0, a0, a5
	.loc	0 146 23 is_stmt 0              # source.c:146:23
	#APP
	vse32.v	v0, (a0)
	#NO_APP
	.loc	0 147 23 is_stmt 1              # source.c:147:23
	#APP
	vfmax.vf	v0, v0, fs0
	#NO_APP
	.loc	0 148 23                        # source.c:148:23
	#APP
	vse32.v	v0, (a3)
	#NO_APP
	.loc	0 149 63                        # source.c:149:63
	flw	fa5, 256(a1)
	.loc	0 149 23 is_stmt 0              # source.c:149:23
	#APP
	vfmv.s.f	v1, fa5
	#NO_APP
	.loc	0 150 23 is_stmt 1              # source.c:150:23
	#APP
	vfredosum.vs	v1, v0, v1
	#NO_APP
	.loc	0 151 23                        # source.c:151:23
	#APP
	vfmv.f.s	fa5, v1
	#NO_APP
	fsw	fa5, 256(a1)
	.loc	0 115 21                        # source.c:115:21
	addi	s0, s0, 72
	mv	a3, s1
	li	a0, 16
	bne	s1, a0, .LBB0_5
# %bb.8:                                #   in Loop: Header=BB0_4 Depth=4
	.loc	0 112 59                        # source.c:112:59
	addi	s11, s11, 1
	ld	a4, 408(sp)                     # 8-byte Folded Reload
	.loc	0 112 17 is_stmt 0              # source.c:112:17
	add	s4, s4, a4
	addi	s3, s3, 1
	bne	s11, t6, .LBB0_4
# %bb.9:                                #   in Loop: Header=BB0_3 Depth=3
	.loc	0 109 58 is_stmt 1              # source.c:109:58
	addi	s9, s9, 1
	.loc	0 109 13 is_stmt 0              # source.c:109:13
	addi	a0, s5, 2047
	addi	s5, a0, 257
	ld	s3, 384(sp)                     # 8-byte Folded Reload
	bne	s9, s3, .LBB0_3
# %bb.10:                               #   in Loop: Header=BB0_2 Depth=2
	.loc	0 106 28 is_stmt 1              # source.c:106:28
	addiw	t3, t3, 1
	.loc	0 106 9 is_stmt 0               # source.c:106:9
	addi	t4, t4, 2
	addi	t6, t6, 2
	ld	s0, 168(sp)                     # 8-byte Folded Reload
	add	t5, t5, s0
	addi	t2, t2, 1
	li	a0, 16
	bne	t3, a0, .LBB0_2
# %bb.11:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 168 13 is_stmt 1              # source.c:168:13
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	ld	a1, 400(sp)                     # 8-byte Folded Reload
	.loc	0 177 59                        # source.c:177:59
	addi	s9, a1, 768
	ld	t6, 528(sp)                     # 8-byte Folded Reload
	slli	a3, t6, 2
.Lpcrel_hi11:
	auipc	a0, %pcrel_hi(.LCPI0_0)
	.loc	0 195 59                        # source.c:195:59
	addi	a1, a1, 1024
	.loc	0 174 17                        # source.c:174:17
	#APP
	vle32.v	v1, (t1)
	#NO_APP
.Lpcrel_hi12:
	auipc	a2, %pcrel_hi(.LCPI0_1)
	flw	fs4, %pcrel_lo(.Lpcrel_hi11)(a0)
	ld	t5, 536(sp)                     # 8-byte Folded Reload
	.loc	0 177 59                        # source.c:177:59
	add	s10, s9, t5
	add	s9, s9, a3
	flw	fs3, %pcrel_lo(.Lpcrel_hi12)(a2)
	.loc	0 195 59                        # source.c:195:59
	add	a0, a1, t5
	.loc	0 175 17                        # source.c:175:17
	#APP
	vfmv.v.f	v2, fs1
	#NO_APP
	.loc	0 176 17                        # source.c:176:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 177 17                        # source.c:177:17
	#APP
	vse32.v	v3, (s10)
	#NO_APP
	.loc	0 174 17                        # source.c:174:17
	#APP
	vle32.v	v1, (t0)
	#NO_APP
	.loc	0 175 17                        # source.c:175:17
	#APP
	vfmv.v.f	v2, fs1
	#NO_APP
	.loc	0 176 17                        # source.c:176:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 177 17                        # source.c:177:17
	#APP
	vse32.v	v3, (s9)
	#NO_APP
	.loc	0 188 13                        # source.c:188:13
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 194 17                        # source.c:194:17
	#APP
	vfmv.v.f	v1, fs4
	#NO_APP
	.loc	0 195 17                        # source.c:195:17
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	.loc	0 196 17                        # source.c:196:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 197 17                        # source.c:197:17
	#APP
	vfmv.v.f	v1, fs3
	#NO_APP
	.loc	0 198 17                        # source.c:198:17
	#APP
	vle32.v	v2, (s10)
	#NO_APP
	.loc	0 199 17                        # source.c:199:17
	#APP
	vfmul.vv	v4, v1, v2
	#NO_APP
	.loc	0 200 17                        # source.c:200:17
	#APP
	vfadd.vv	v1, v3, v4
	#NO_APP
	.loc	0 201 17                        # source.c:201:17
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	.loc	0 194 17                        # source.c:194:17
	#APP
	vfmv.v.f	v1, fs4
	#NO_APP
	sd	a3, 512(sp)                     # 8-byte Folded Spill
	.loc	0 195 59                        # source.c:195:59
	add	a1, a1, a3
	.loc	0 195 17 is_stmt 0              # source.c:195:17
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	.loc	0 196 17 is_stmt 1              # source.c:196:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 197 17                        # source.c:197:17
	#APP
	vfmv.v.f	v1, fs3
	#NO_APP
	.loc	0 198 17                        # source.c:198:17
	#APP
	vle32.v	v2, (s9)
	#NO_APP
	.loc	0 199 17                        # source.c:199:17
	#APP
	vfmul.vv	v4, v1, v2
	#NO_APP
	.loc	0 200 17                        # source.c:200:17
	#APP
	vfadd.vv	v1, v3, v4
	#NO_APP
	.loc	0 201 17                        # source.c:201:17
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	.loc	0 211 11                        # source.c:211:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	t0, 15
	li	t1, 30
	ld	s2, 24(sp)                      # 8-byte Folded Reload
	ld	t4, 72(sp)                      # 8-byte Folded Reload
	ld	s5, 312(sp)                     # 8-byte Folded Reload
	j	.LBB0_13
.LBB0_12:                               #   in Loop: Header=BB0_13 Depth=2
	.loc	0 212 28                        # source.c:212:28
	addiw	t0, t0, 1
	.loc	0 212 9 is_stmt 0               # source.c:212:9
	addi	t1, t1, 2
	beq	t0, ra, .LBB0_26
.LBB0_13:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_21 Depth 3
                                        #         Child Loop BB0_23 Depth 4
                                        #           Child Loop BB0_24 Depth 5
	.loc	0 0 9                           # source.c:0:9
	li	a0, 31
	mv	t2, t1
	bltu	a0, t1, .LBB0_15
# %bb.14:                               #   in Loop: Header=BB0_13 Depth=2
	li	t2, 31
.LBB0_15:                               #   in Loop: Header=BB0_13 Depth=2
	slliw	a4, t0, 1
	mv	t3, a4
	bltu	a0, a4, .LBB0_17
# %bb.16:                               #   in Loop: Header=BB0_13 Depth=2
	li	t3, 31
.LBB0_17:                               #   in Loop: Header=BB0_13 Depth=2
	addi	a4, a4, 1
	li	a0, 62
	bltu	a4, a0, .LBB0_19
# %bb.18:                               #   in Loop: Header=BB0_13 Depth=2
	li	a4, 62
.LBB0_19:                               #   in Loop: Header=BB0_13 Depth=2
	slli	a3, t2, 16
	add	a3, a3, t4
	mv	s1, s5
	j	.LBB0_21
.LBB0_20:                               #   in Loop: Header=BB0_21 Depth=3
	.loc	0 215 58 is_stmt 1              # source.c:215:58
	addi	s1, s1, 1
	.loc	0 215 13 is_stmt 0              # source.c:215:13
	addi	a3, a3, 1024
	beq	s1, s3, .LBB0_12
.LBB0_21:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_13 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_23 Depth 4
                                        #           Child Loop BB0_24 Depth 5
	.loc	0 218 17 is_stmt 1              # source.c:218:17
	bltu	a4, t3, .LBB0_20
# %bb.22:                               #   in Loop: Header=BB0_21 Depth=3
	.loc	0 0 17 is_stmt 0                # source.c:0:17
	slli	s0, s1, 2
	ld	a0, 400(sp)                     # 8-byte Folded Reload
	add	s0, s0, a0
	.loc	0 225 59 is_stmt 1              # source.c:225:59
	flw	fa5, 0(s0)
	mv	a0, a3
	mv	a2, t2
.LBB0_23:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_13 Depth=2
                                        #       Parent Loop BB0_21 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_24 Depth 5
	.loc	0 225 19                        # source.c:225:19
	#APP
	vfmv.s.f	v0, fa5
	#NO_APP
	mv	a1, a2
	li	a2, 16
	mv	a5, a0
.LBB0_24:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_13 Depth=2
                                        #       Parent Loop BB0_21 Depth=3
                                        #         Parent Loop BB0_23 Depth=4
                                        # =>        This Inner Loop Header: Depth=5
	.loc	0 230 23                        # source.c:230:23
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	.loc	0 231 67                        # source.c:231:67
	flw	fa5, 768(s0)
	.loc	0 231 23 is_stmt 0              # source.c:231:23
	#APP
	vfsub.vf	v3, v1, fa5
	#NO_APP
	.loc	0 232 23 is_stmt 1              # source.c:232:23
	#APP
	vfmul.vv	v3, v3, v3
	#NO_APP
	.loc	0 233 23                        # source.c:233:23
	#APP
	vfredosum.vs	v0, v3, v0
	#NO_APP
	.loc	0 226 36                        # source.c:226:36
	addi	a2, a2, -1
	addi	a5, a5, 64
	.loc	0 226 19 is_stmt 0              # source.c:226:19
	bnez	a2, .LBB0_24
# %bb.25:                               #   in Loop: Header=BB0_23 Depth=4
	.loc	0 238 19 is_stmt 1              # source.c:238:19
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	.loc	0 218 75                        # source.c:218:75
	addi	a2, a1, 1
	.loc	0 238 19                        # source.c:238:19
	fsw	fa5, 0(s0)
	.loc	0 218 17                        # source.c:218:17
	add	a0, a0, s6
	bltu	a1, a4, .LBB0_23
	j	.LBB0_20
.LBB0_26:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 252 13                        # source.c:252:13
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	ld	a0, 400(sp)                     # 8-byte Folded Reload
	.loc	0 261 59                        # source.c:261:59
	addi	s4, a0, 1280
	.loc	0 258 17                        # source.c:258:17
	#APP
	vle32.v	v1, (a7)
	#NO_APP
	.loc	0 261 59                        # source.c:261:59
	add	s11, s4, t5
	.loc	0 259 17                        # source.c:259:17
	#APP
	vfmv.v.f	v2, fs1
	#NO_APP
	.loc	0 260 17                        # source.c:260:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 261 17                        # source.c:261:17
	#APP
	vse32.v	v3, (s11)
	#NO_APP
	.loc	0 258 17                        # source.c:258:17
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	.loc	0 259 17                        # source.c:259:17
	#APP
	vfmv.v.f	v2, fs1
	#NO_APP
	.loc	0 260 17                        # source.c:260:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	ld	a6, 512(sp)                     # 8-byte Folded Reload
	.loc	0 261 59                        # source.c:261:59
	add	s4, s4, a6
	.loc	0 261 17 is_stmt 0              # source.c:261:17
	#APP
	vse32.v	v3, (s4)
	#NO_APP
	ld	s0, 136(sp)                     # 8-byte Folded Reload
	ld	s1, 80(sp)                      # 8-byte Folded Reload
	ld	s6, 504(sp)                     # 8-byte Folded Reload
.LBB0_27:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	.loc	0 270 41 is_stmt 1              # source.c:270:41
	flw	fa5, 0(s0)
.Lpcrel_hi13:
	auipc	a0, %pcrel_hi(.LCPI0_2)
	fld	fa4, %pcrel_lo(.Lpcrel_hi13)(a0)
	fcvt.d.s	fa5, fa5
	.loc	0 270 52 is_stmt 0              # source.c:270:52
	fadd.d	fa5, fa5, fa4
	.loc	0 270 41                        # source.c:270:41
	fcvt.s.d	fa5, fa5
	.loc	0 270 35                        # source.c:270:35
	fsqrt.s	fa0, fa5
	.loc	0 270 33                        # source.c:270:33
	feq.s	a0, fa0, fa0
	beqz	a0, .LBB0_29
.LBB0_28:                               #   in Loop: Header=BB0_27 Depth=2
	fdiv.s	fa5, fs2, fa0
	.loc	0 270 26                        # source.c:270:26
	fsw	fa5, 0(s1)
	.loc	0 268 29 is_stmt 1              # source.c:268:29
	addi	s1, s1, 4
	addi	s0, s0, 4
	.loc	0 268 7 is_stmt 0               # source.c:268:7
	bne	s1, s6, .LBB0_27
	j	.LBB0_30
.LBB0_29:                               #   in Loop: Header=BB0_27 Depth=2
	.loc	0 270 33 is_stmt 1              # source.c:270:33
	fmv.s	fa0, fa5
	call	sqrtf
.Ltmp1:
	.loc	0 0 33 is_stmt 0                # source.c:0:33
	ld	a6, 512(sp)                     # 8-byte Folded Reload
	ld	t6, 528(sp)                     # 8-byte Folded Reload
	ld	t5, 536(sp)                     # 8-byte Folded Reload
	j	.LBB0_28
.LBB0_30:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 277 13 is_stmt 1              # source.c:277:13
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 283 64                        # source.c:283:64
	slli	a1, s5, 10
.Lpcrel_hi14:
	.loc	0 286 59                        # source.c:286:59
	auipc	a0, %pcrel_hi(bn_invstd)
	.loc	0 283 64                        # source.c:283:64
	slli	a2, t6, 10
	ld	a3, 400(sp)                     # 8-byte Folded Reload
	.loc	0 305 59                        # source.c:305:59
	addi	a3, a3, 1536
.Lpcrel_hi17:
	auipc	a4, %pcrel_hi(.LCPI0_3)
	flw	fa5, %pcrel_lo(.Lpcrel_hi17)(a4)
	.loc	0 283 64                        # source.c:283:64
	add	a4, s7, a1
	.loc	0 286 59                        # source.c:286:59
	addi	a5, a0, %pcrel_lo(.Lpcrel_hi14)
	li	s1, 1024
	.loc	0 283 17                        # source.c:283:17
	#APP
	vlse32.v	v1, (a4), s1
	#NO_APP
	.loc	0 288 64                        # source.c:288:64
	add	a0, s2, a1
	.loc	0 284 17                        # source.c:284:17
	#APP
	vle32.v	v2, (s10)
	#NO_APP
	.loc	0 286 59                        # source.c:286:59
	add	a4, a5, t5
	.loc	0 285 17                        # source.c:285:17
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 286 17                        # source.c:286:17
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 283 64                        # source.c:283:64
	add	a4, s7, a2
	.loc	0 287 17                        # source.c:287:17
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 288 17                        # source.c:288:17
	#APP
	vsse32.v	v2, (a0), s1
	#NO_APP
	.loc	0 283 17                        # source.c:283:17
	#APP
	vlse32.v	v1, (a4), s1
	#NO_APP
	.loc	0 288 64                        # source.c:288:64
	add	a4, s2, a2
	.loc	0 284 17                        # source.c:284:17
	#APP
	vle32.v	v2, (s9)
	#NO_APP
	sd	a5, 528(sp)                     # 8-byte Folded Spill
	.loc	0 286 59                        # source.c:286:59
	add	a5, a5, a6
	.loc	0 285 17                        # source.c:285:17
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 286 17                        # source.c:286:17
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	.loc	0 305 59                        # source.c:305:59
	add	a5, a3, t5
	.loc	0 287 17                        # source.c:287:17
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 288 17                        # source.c:288:17
	#APP
	vsse32.v	v2, (a4), s1
	#NO_APP
	.loc	0 299 13                        # source.c:299:13
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 305 17                        # source.c:305:17
	#APP
	vle32.v	v1, (a5)
	#NO_APP
.Lpcrel_hi15:
	.loc	0 308 59                        # source.c:308:59
	auipc	a5, %pcrel_hi(.L_MergedGlobals.1)
	addi	a5, a5, %pcrel_lo(.Lpcrel_hi15)
	.loc	0 306 17                        # source.c:306:17
	#APP
	vlse32.v	v2, (a0), s1
	#NO_APP
	.loc	0 308 59                        # source.c:308:59
	add	a0, a5, t5
	.loc	0 307 17                        # source.c:307:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 308 17                        # source.c:308:17
	#APP
	vle32.v	v1, (a0)
	#NO_APP
.Lpcrel_hi16:
	.loc	0 310 64                        # source.c:310:64
	auipc	a0, %pcrel_hi(Y)
	addi	a7, a0, %pcrel_lo(.Lpcrel_hi16)
	.loc	0 305 59                        # source.c:305:59
	add	a3, a3, a6
	.loc	0 310 64                        # source.c:310:64
	add	a1, a1, a7
	.loc	0 309 17                        # source.c:309:17
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 310 17                        # source.c:310:17
	#APP
	vsse32.v	v2, (a1), s1
	#NO_APP
	.loc	0 308 59                        # source.c:308:59
	add	a0, a5, a6
	.loc	0 310 64                        # source.c:310:64
	add	a2, a2, a7
	.loc	0 305 17                        # source.c:305:17
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	sd	a5, 392(sp)                     # 8-byte Folded Spill
	.loc	0 328 59                        # source.c:328:59
	addi	a1, a5, 256
	add	a3, a1, t5
	.loc	0 306 17                        # source.c:306:17
	#APP
	vlse32.v	v2, (a4), s1
	#NO_APP
	.loc	0 307 17                        # source.c:307:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 308 17                        # source.c:308:17
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 309 17                        # source.c:309:17
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 310 17                        # source.c:310:17
	#APP
	vsse32.v	v2, (a2), s1
	#NO_APP
	.loc	0 321 13                        # source.c:321:13
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 327 17                        # source.c:327:17
	#APP
	vfmv.v.f	v1, fs4
	#NO_APP
	.loc	0 328 17                        # source.c:328:17
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	.loc	0 329 17                        # source.c:329:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 330 17                        # source.c:330:17
	#APP
	vfmv.v.f	v1, fs3
	#NO_APP
	.loc	0 331 17                        # source.c:331:17
	#APP
	vle32.v	v2, (s11)
	#NO_APP
	.loc	0 332 17                        # source.c:332:17
	#APP
	vfmv.v.f	v4, fa5
	#NO_APP
	.loc	0 333 17                        # source.c:333:17
	#APP
	vfmul.vv	v5, v2, v4
	#NO_APP
	.loc	0 334 17                        # source.c:334:17
	#APP
	vfmul.vv	v2, v1, v5
	#NO_APP
	.loc	0 335 17                        # source.c:335:17
	#APP
	vfadd.vv	v1, v3, v2
	#NO_APP
	.loc	0 336 17                        # source.c:336:17
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	.loc	0 327 17                        # source.c:327:17
	#APP
	vfmv.v.f	v1, fs4
	#NO_APP
	.loc	0 328 59                        # source.c:328:59
	add	a1, a1, a6
	.loc	0 328 17 is_stmt 0              # source.c:328:17
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	.loc	0 329 17 is_stmt 1              # source.c:329:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 330 17                        # source.c:330:17
	#APP
	vfmv.v.f	v1, fs3
	#NO_APP
	.loc	0 331 17                        # source.c:331:17
	#APP
	vle32.v	v2, (s4)
	#NO_APP
	.loc	0 332 17                        # source.c:332:17
	#APP
	vfmv.v.f	v4, fa5
	#NO_APP
	.loc	0 333 17                        # source.c:333:17
	#APP
	vfmul.vv	v5, v2, v4
	#NO_APP
	.loc	0 334 17                        # source.c:334:17
	#APP
	vfmul.vv	v2, v1, v5
	#NO_APP
	.loc	0 335 17                        # source.c:335:17
	#APP
	vfadd.vv	v1, v3, v2
	#NO_APP
	.loc	0 336 17                        # source.c:336:17
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	li	a6, 15
	ld	s4, 48(sp)                      # 8-byte Folded Reload
.LBB0_31:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_34 Depth 3
                                        #         Child Loop BB0_35 Depth 4
	.loc	0 0 17 is_stmt 0                # source.c:0:17
	slliw	a4, a6, 1
	li	a0, 31
	mv	t0, a4
	bltu	a0, a4, .LBB0_33
# %bb.32:                               #   in Loop: Header=BB0_31 Depth=2
	li	t0, 31
.LBB0_33:                               #   in Loop: Header=BB0_31 Depth=2
	addi	t2, a4, 1
	addi	t3, a4, 2
	mv	t1, s5
.LBB0_34:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_31 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_35 Depth 4
	slli	a5, t1, 10
	slli	a2, t1, 2
	add	t4, s7, a5
	ld	s0, 400(sp)                     # 8-byte Folded Reload
	add	s0, s0, a2
	ld	t5, 528(sp)                     # 8-byte Folded Reload
	add	t5, t5, a2
	add	t6, s2, a5
	ld	a0, 392(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	add	a5, a5, a7
	mv	a3, t0
.LBB0_35:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_31 Depth=2
                                        #       Parent Loop BB0_34 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 352 123 is_stmt 1             # source.c:352:123
	subw	a4, t3, a3
	.loc	0 354 74                        # source.c:354:74
	slli	s1, a3, 2
	.loc	0 352 15                        # source.c:352:15
	#APP
	vsetvli	a4, a4, e32, m1, ta, ma
	#NO_APP
	.loc	0 354 59                        # source.c:354:59
	addi	a1, s1, -120
	add	s1, t4, a1
	.loc	0 354 17 is_stmt 0              # source.c:354:17
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	.loc	0 355 65 is_stmt 1              # source.c:355:65
	flw	fa5, 768(s0)
	.loc	0 355 17 is_stmt 0              # source.c:355:17
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 356 17 is_stmt 1              # source.c:356:17
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 357 65                        # source.c:357:65
	flw	fa5, 0(t5)
	.loc	0 359 59                        # source.c:359:59
	add	a0, t6, a1
	.loc	0 357 17                        # source.c:357:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 358 17                        # source.c:358:17
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 359 17                        # source.c:359:17
	#APP
	vse32.v	v2, (a0)
	#NO_APP
	.loc	0 360 65                        # source.c:360:65
	flw	fa5, 1536(s0)
	.loc	0 360 17 is_stmt 0              # source.c:360:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 361 17 is_stmt 1              # source.c:361:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 362 65                        # source.c:362:65
	flw	fa5, 0(a2)
	.loc	0 362 17 is_stmt 0              # source.c:362:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 363 17 is_stmt 1              # source.c:363:17
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 364 59                        # source.c:364:59
	add	a1, a1, a5
	.loc	0 364 17 is_stmt 0              # source.c:364:17
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	.loc	0 366 18 is_stmt 1              # source.c:366:18
	addw	a3, a3, a4
	.loc	0 349 13                        # source.c:349:13
	bge	t2, a3, .LBB0_35
# %bb.36:                               #   in Loop: Header=BB0_34 Depth=3
	.loc	0 345 54                        # source.c:345:54
	addi	t1, t1, 1
	.loc	0 345 9 is_stmt 0               # source.c:345:9
	bne	t1, s3, .LBB0_34
# %bb.37:                               #   in Loop: Header=BB0_31 Depth=2
	.loc	0 343 33 is_stmt 1              # source.c:343:33
	addiw	a6, a6, 1
	.loc	0 343 7 is_stmt 0               # source.c:343:7
	li	a0, 23
	bne	a6, a0, .LBB0_31
# %bb.38:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 377 11 is_stmt 1              # source.c:377:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a7, 30
	li	a6, 15
	li	t5, 19
	ld	t6, 64(sp)                      # 8-byte Folded Reload
	ld	s2, 56(sp)                      # 8-byte Folded Reload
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
	addi	t0, a0, -1
	slli	a0, a0, 6
	add	t1, t6, a0
	add	t2, s2, a0
	add	t3, s4, a0
	slli	a1, a6, 1
	mv	t4, s5
.LBB0_42:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_39 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_43 Depth 4
	slli	a2, t4, 2
	ld	s1, 400(sp)                     # 8-byte Folded Reload
	add	s1, s1, a2
	ld	a0, 528(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	ld	a3, 392(sp)                     # 8-byte Folded Reload
	add	a2, a2, a3
	mv	a5, t3
	mv	a4, t2
	mv	a3, t1
	mv	s0, t0
.LBB0_43:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_39 Depth=2
                                        #       Parent Loop BB0_42 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 391 25 is_stmt 1              # source.c:391:25
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 392 73                        # source.c:392:73
	flw	fa5, 768(s1)
	.loc	0 392 25 is_stmt 0              # source.c:392:25
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 393 25 is_stmt 1              # source.c:393:25
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 394 73                        # source.c:394:73
	flw	fa5, 0(a0)
	.loc	0 394 25 is_stmt 0              # source.c:394:25
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 395 25 is_stmt 1              # source.c:395:25
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 396 25                        # source.c:396:25
	#APP
	vse32.v	v2, (a4)
	#NO_APP
	.loc	0 397 73                        # source.c:397:73
	flw	fa5, 1536(s1)
	.loc	0 397 25 is_stmt 0              # source.c:397:25
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 398 25 is_stmt 1              # source.c:398:25
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 399 73                        # source.c:399:73
	flw	fa5, 0(a2)
	.loc	0 399 25 is_stmt 0              # source.c:399:25
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 400 25 is_stmt 1              # source.c:400:25
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 401 25                        # source.c:401:25
	#APP
	vse32.v	v2, (a5)
	#NO_APP
	.loc	0 384 47                        # source.c:384:47
	addi	s0, s0, 1
	addi	a3, a3, 64
	addi	a4, a4, 64
	addi	a5, a5, 64
	.loc	0 384 17 is_stmt 0              # source.c:384:17
	bgeu	a1, s0, .LBB0_43
# %bb.44:                               #   in Loop: Header=BB0_42 Depth=3
	.loc	0 381 58 is_stmt 1              # source.c:381:58
	addi	t4, t4, 1
	.loc	0 381 13 is_stmt 0              # source.c:381:13
	addi	t1, t1, 1024
	addi	t2, t2, 1024
	addi	t3, t3, 1024
	bne	t4, s3, .LBB0_42
# %bb.45:                               #   in Loop: Header=BB0_39 Depth=2
	.loc	0 378 28 is_stmt 1              # source.c:378:28
	addi	a6, a6, 1
	.loc	0 378 9 is_stmt 0               # source.c:378:9
	addi	a7, a7, 2
	bne	a6, t5, .LBB0_39
# %bb.46:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 418 11 is_stmt 1              # source.c:418:11
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	li	a1, 19
	ld	a7, 144(sp)                     # 8-byte Folded Reload
	ld	t0, 152(sp)                     # 8-byte Folded Reload
	ld	t1, 160(sp)                     # 8-byte Folded Reload
	ld	s10, 88(sp)                     # 8-byte Folded Reload
	ld	s11, 96(sp)                     # 8-byte Folded Reload
	ld	t4, 104(sp)                     # 8-byte Folded Reload
	ld	t5, 112(sp)                     # 8-byte Folded Reload
	ld	t6, 120(sp)                     # 8-byte Folded Reload
	ld	s2, 128(sp)                     # 8-byte Folded Reload
	li	s1, 1
.LBB0_47:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_48 Depth 3
                                        #         Child Loop BB0_49 Depth 4
	.loc	0 0 11 is_stmt 0                # source.c:0:11
	sd	a1, 536(sp)                     # 8-byte Folded Spill
	sd	a7, 512(sp)                     # 8-byte Folded Spill
	sd	t0, 504(sp)                     # 8-byte Folded Spill
	sd	t1, 496(sp)                     # 8-byte Folded Spill
	sd	s10, 488(sp)                    # 8-byte Folded Spill
	sd	s11, 480(sp)                    # 8-byte Folded Spill
	mv	ra, t4
	mv	s7, t5
	mv	a5, t6
	mv	a0, s2
	mv	s9, s5
.LBB0_48:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_47 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_49 Depth 4
	li	a1, 0
	slli	a6, s9, 2
	ld	a2, 400(sp)                     # 8-byte Folded Reload
	add	a2, a2, a6
	ld	a3, 528(sp)                     # 8-byte Folded Reload
	add	a3, a3, a6
	ld	a4, 392(sp)                     # 8-byte Folded Reload
	add	a6, a6, a4
	mv	s3, a7
	mv	s4, t0
	mv	s5, t1
	li	t2, 2
	li	s6, 3
	ld	a4, 520(sp)                     # 8-byte Folded Reload
	li	t3, 128
.LBB0_49:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_47 Depth=2
                                        #       Parent Loop BB0_48 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 432 25 is_stmt 1              # source.c:432:25
	add	s0, a5, a1
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	.loc	0 433 73                        # source.c:433:73
	flw	fa5, 768(a2)
	.loc	0 433 25 is_stmt 0              # source.c:433:25
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 434 25 is_stmt 1              # source.c:434:25
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 435 73                        # source.c:435:73
	flw	fa5, 0(a3)
	.loc	0 437 25                        # source.c:437:25
	add	s0, ra, a1
	.loc	0 435 25                        # source.c:435:25
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 436 25                        # source.c:436:25
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 437 25                        # source.c:437:25
	#APP
	vse32.v	v2, (s0)
	#NO_APP
	.loc	0 438 73                        # source.c:438:73
	flw	fa5, 1536(a2)
	.loc	0 438 25 is_stmt 0              # source.c:438:25
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 439 25 is_stmt 1              # source.c:439:25
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 440 73                        # source.c:440:73
	flw	fa5, 0(a6)
	.loc	0 442 25                        # source.c:442:25
	add	s0, s10, a1
	.loc	0 440 25                        # source.c:440:25
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 441 25                        # source.c:441:25
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 442 25                        # source.c:442:25
	#APP
	vse32.v	v2, (s0)
	#NO_APP
	.loc	0 452 25                        # source.c:452:25
	add	s0, a0, a1
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	.loc	0 453 73                        # source.c:453:73
	flw	fa5, 768(a2)
	.loc	0 453 25 is_stmt 0              # source.c:453:25
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 454 25 is_stmt 1              # source.c:454:25
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 455 73                        # source.c:455:73
	flw	fa5, 0(a3)
	.loc	0 457 25                        # source.c:457:25
	add	s0, s7, a1
	.loc	0 455 25                        # source.c:455:25
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 456 25                        # source.c:456:25
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 457 25                        # source.c:457:25
	#APP
	vse32.v	v2, (s0)
	#NO_APP
	.loc	0 458 73                        # source.c:458:73
	flw	fa5, 1536(a2)
	.loc	0 458 25 is_stmt 0              # source.c:458:25
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 459 25 is_stmt 1              # source.c:459:25
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 460 73                        # source.c:460:73
	flw	fa5, 0(a6)
	.loc	0 462 25                        # source.c:462:25
	add	s0, s11, a1
	.loc	0 460 25                        # source.c:460:25
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 461 25                        # source.c:461:25
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 462 25                        # source.c:462:25
	#APP
	vse32.v	v2, (s0)
	#NO_APP
	.loc	0 464 25                        # source.c:464:25
	addi	s0, s5, 64
	.loc	0 463 25                        # source.c:463:25
	#APP
	vlse32.v	v1, (s5), s8
	#NO_APP
	.loc	0 464 25                        # source.c:464:25
	#APP
	vlse32.v	v2, (s0), s8
	#NO_APP
	.loc	0 466 25                        # source.c:466:25
	addi	s0, s5, 4
	.loc	0 465 25                        # source.c:465:25
	#APP
	vmfle.vv	v31, v2, v1
	#NO_APP
	.loc	0 466 25                        # source.c:466:25
	#APP
	vlse32.v	v3, (s0), s8
	#NO_APP
	.loc	0 469 25                        # source.c:469:25
	addi	s0, s5, 68
	.loc	0 467 25                        # source.c:467:25
	#APP
	vmfle.vv	v30, v3, v1
	#NO_APP
	.loc	0 468 25                        # source.c:468:25
	#APP
	vmand.mm	v29, v31, v30
	#NO_APP
	.loc	0 469 25                        # source.c:469:25
	#APP
	vlse32.v	v4, (s0), s8
	#NO_APP
	.loc	0 470 25                        # source.c:470:25
	#APP
	vmfle.vv	v30, v4, v1
	#NO_APP
	.loc	0 471 25                        # source.c:471:25
	#APP
	vmand.mm	v28, v29, v30
	#NO_APP
	.loc	0 472 25                        # source.c:472:25
	#APP
	vmv.v.x	v5, a4
	#NO_APP
	.loc	0 473 25                        # source.c:473:25
	#APP
	vmfle.vv	v30, v3, v2
	#NO_APP
	.loc	0 474 25                        # source.c:474:25
	#APP
	vmfle.vv	v29, v4, v2
	#NO_APP
	.loc	0 475 25                        # source.c:475:25
	#APP
	vmand.mm	v27, v30, v29
	#NO_APP
	.loc	0 476 25                        # source.c:476:25
	#APP
	vmv.v.x	v6, t2
	#NO_APP
	.loc	0 477 25                        # source.c:477:25
	#APP
	vmfle.vv	v30, v4, v3
	#NO_APP
	.loc	0 478 25                        # source.c:478:25
	#APP
	vmv.v.x	v7, s1
	#NO_APP
	.loc	0 479 25                        # source.c:479:25
	#APP
	vmv.v.x	v8, s6
	#NO_APP
	.loc	0 480 25                        # source.c:480:25
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v9, v8, v7, v0
	#NO_APP
	.loc	0 481 25                        # source.c:481:25
	#APP
	vmmv.m	v0, v27
	vmerge.vvm	v7, v9, v6, v0
	#NO_APP
	.loc	0 482 25                        # source.c:482:25
	#APP
	vmmv.m	v0, v28
	vmerge.vvm	v6, v7, v5, v0
	#NO_APP
	.loc	0 483 25                        # source.c:483:25
	#APP
	vse32.v	v6, (s4)
	#NO_APP
	.loc	0 484 25                        # source.c:484:25
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v5, v2, v1, v0
	#NO_APP
	.loc	0 485 25                        # source.c:485:25
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v1, v4, v3, v0
	#NO_APP
	.loc	0 486 25                        # source.c:486:25
	#APP
	vmfle.vv	v31, v1, v5
	#NO_APP
	.loc	0 487 25                        # source.c:487:25
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v5, v0
	#NO_APP
	.loc	0 488 25                        # source.c:488:25
	#APP
	vse32.v	v2, (s3)
	#NO_APP
	.loc	0 425 38                        # source.c:425:38
	addi	a1, a1, 64
	addi	s5, s5, 128
	addi	s4, s4, 32
	addi	s3, s3, 32
	.loc	0 425 17 is_stmt 0              # source.c:425:17
	bne	a1, t3, .LBB0_49
# %bb.50:                               #   in Loop: Header=BB0_48 Depth=3
	.loc	0 422 58 is_stmt 1              # source.c:422:58
	addi	s9, s9, 1
	.loc	0 422 13 is_stmt 0              # source.c:422:13
	addi	a0, a0, 1024
	addi	a5, a5, 1024
	addi	s7, s7, 1024
	addi	ra, ra, 1024
	addi	s11, s11, 1024
	addi	s10, s10, 1024
	addi	t1, t1, 1024
	addi	t0, t0, 256
	addi	a7, a7, 256
	ld	a1, 384(sp)                     # 8-byte Folded Reload
	bne	s9, a1, .LBB0_48
# %bb.51:                               #   in Loop: Header=BB0_47 Depth=2
	.loc	0 0 13                          # source.c:0:13
	ld	a1, 536(sp)                     # 8-byte Folded Reload
	.loc	0 419 28 is_stmt 1              # source.c:419:28
	addiw	a1, a1, 1
	.loc	0 419 9 is_stmt 0               # source.c:419:9
	addi	s2, s2, 128
	addi	t6, t6, 128
	addi	t5, t5, 128
	addi	t4, t4, 128
	ld	s11, 480(sp)                    # 8-byte Folded Reload
	addi	s11, s11, 128
	ld	s10, 488(sp)                    # 8-byte Folded Reload
	addi	s10, s10, 128
	ld	t1, 496(sp)                     # 8-byte Folded Reload
	addi	t1, t1, 256
	ld	t0, 504(sp)                     # 8-byte Folded Reload
	addi	t0, t0, 64
	ld	a7, 512(sp)                     # 8-byte Folded Reload
	addi	a7, a7, 64
	li	a0, 23
	ld	s5, 312(sp)                     # 8-byte Folded Reload
	bne	a1, a0, .LBB0_47
# %bb.52:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 9                           # source.c:0:9
	li	a1, 62
	li	a3, 31
.LBB0_53:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_56 Depth 3
                                        #         Child Loop BB0_57 Depth 4
                                        #           Child Loop BB0_58 Depth 5
                                        #           Child Loop BB0_60 Depth 5
	li	a0, 63
	mv	a4, a1
	sd	a1, 304(sp)                     # 8-byte Folded Spill
	bltu	a0, a1, .LBB0_55
# %bb.54:                               #   in Loop: Header=BB0_53 Depth=2
	li	a4, 63
.LBB0_55:                               #   in Loop: Header=BB0_53 Depth=2
	li	s4, 0
	slli	a0, a4, 16
	slli	a1, a4, 14
	ld	a2, 240(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	sd	a2, 496(sp)                     # 8-byte Folded Spill
	ld	a2, 232(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	sd	a2, 488(sp)                     # 8-byte Folded Spill
	ld	a2, 224(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	sd	a2, 480(sp)                     # 8-byte Folded Spill
	ld	a2, 216(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	sd	a2, 472(sp)                     # 8-byte Folded Spill
	ld	a2, 208(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	sd	a2, 464(sp)                     # 8-byte Folded Spill
	ld	a2, 200(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	sd	a2, 456(sp)                     # 8-byte Folded Spill
	ld	a2, 192(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	sd	a2, 448(sp)                     # 8-byte Folded Spill
	ld	a2, 184(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	sd	a2, 440(sp)                     # 8-byte Folded Spill
	ld	a2, 176(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	sd	a2, 432(sp)                     # 8-byte Folded Spill
	ld	a2, 264(sp)                     # 8-byte Folded Reload
	add	s11, a2, a0
	ld	a2, 256(sp)                     # 8-byte Folded Reload
	add	s0, a2, a1
	ld	a2, 248(sp)                     # 8-byte Folded Reload
	add	a2, a2, a1
	ld	a1, 280(sp)                     # 8-byte Folded Reload
	add	t4, a1, a0
	ld	a1, 272(sp)                     # 8-byte Folded Reload
	add	a7, a1, a0
	sd	a3, 296(sp)                     # 8-byte Folded Spill
	slli	a3, a3, 1
	sd	a3, 416(sp)                     # 8-byte Folded Spill
	sd	s11, 424(sp)                    # 8-byte Folded Spill
	sd	a4, 320(sp)                     # 8-byte Folded Spill
.LBB0_56:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_53 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_57 Depth 4
                                        #           Child Loop BB0_58 Depth 5
                                        #           Child Loop BB0_60 Depth 5
	sd	s5, 328(sp)                     # 8-byte Folded Spill
	slli	s5, s5, 2
	ld	a0, 528(sp)                     # 8-byte Folded Reload
	add	a0, a0, s5
	sd	a0, 504(sp)                     # 8-byte Folded Spill
	ld	s9, 400(sp)                     # 8-byte Folded Reload
	add	s9, s9, s5
	ld	a6, 392(sp)                     # 8-byte Folded Reload
	sd	s5, 512(sp)                     # 8-byte Folded Spill
	add	a6, a6, s5
	sd	a2, 360(sp)                     # 8-byte Folded Spill
	mv	a5, a2
	sd	s0, 368(sp)                     # 8-byte Folded Spill
	mv	a0, s0
	sd	s4, 376(sp)                     # 8-byte Folded Spill
	sd	s11, 336(sp)                    # 8-byte Folded Spill
	sd	a7, 344(sp)                     # 8-byte Folded Spill
	sd	t4, 352(sp)                     # 8-byte Folded Spill
	mv	a1, a4
.LBB0_57:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_53 Depth=2
                                        #       Parent Loop BB0_56 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_58 Depth 5
                                        #           Child Loop BB0_60 Depth 5
	mv	a2, a1
	ld	a1, 504(sp)                     # 8-byte Folded Reload
	.loc	0 508 38 is_stmt 1              # source.c:508:38
	flw	fa5, 0(a1)
	sd	a2, 536(sp)                     # 8-byte Folded Spill
	.loc	0 508 26 is_stmt 0              # source.c:508:26
	addi	a1, a2, -62
	.loc	0 508 13                        # source.c:508:13
	slli	a1, a1, 8
	ld	t6, 528(sp)                     # 8-byte Folded Reload
	ld	a2, 512(sp)                     # 8-byte Folded Reload
	add	t6, t6, a2
	add	t6, t6, a1
	.loc	0 508 36                        # source.c:508:36
	fsw	fa5, 0(t6)
	.loc	0 512 17 is_stmt 1              # source.c:512:17
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a1, 8
	mv	a2, s11
	mv	a3, a7
	mv	a4, t4
.LBB0_58:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_53 Depth=2
                                        #       Parent Loop BB0_56 Depth=3
                                        #         Parent Loop BB0_57 Depth=4
                                        # =>        This Inner Loop Header: Depth=5
	.loc	0 520 23                        # source.c:520:23
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 521 71                        # source.c:521:71
	flw	fa5, 768(s9)
	.loc	0 521 23 is_stmt 0              # source.c:521:23
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 522 23 is_stmt 1              # source.c:522:23
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 523 71                        # source.c:523:71
	flw	fa5, 0(t6)
	.loc	0 523 23 is_stmt 0              # source.c:523:23
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 524 23 is_stmt 1              # source.c:524:23
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 525 23                        # source.c:525:23
	#APP
	vse32.v	v2, (a3)
	#NO_APP
	.loc	0 526 71                        # source.c:526:71
	flw	fa5, 1536(s9)
	.loc	0 526 23 is_stmt 0              # source.c:526:23
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 527 23 is_stmt 1              # source.c:527:23
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 528 71                        # source.c:528:71
	flw	fa5, 0(a6)
	.loc	0 528 23 is_stmt 0              # source.c:528:23
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 529 23 is_stmt 1              # source.c:529:23
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 530 23                        # source.c:530:23
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	.loc	0 513 25                        # source.c:513:25
	addi	a4, a4, 64
	addi	a3, a3, 64
	addi	a1, a1, -1
	addi	a2, a2, 64
	.loc	0 513 15 is_stmt 0              # source.c:513:15
	bnez	a1, .LBB0_58
# %bb.59:                               #   in Loop: Header=BB0_57 Depth=4
	.loc	0 541 17 is_stmt 1              # source.c:541:17
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	li	ra, 8
	mv	t2, a5
	mv	t1, a0
	ld	a1, 424(sp)                     # 8-byte Folded Reload
	ld	a4, 432(sp)                     # 8-byte Folded Reload
	ld	a2, 440(sp)                     # 8-byte Folded Reload
	ld	a3, 448(sp)                     # 8-byte Folded Reload
	ld	s10, 456(sp)                    # 8-byte Folded Reload
	ld	t3, 464(sp)                     # 8-byte Folded Reload
	ld	t0, 472(sp)                     # 8-byte Folded Reload
	ld	s3, 480(sp)                     # 8-byte Folded Reload
	ld	s5, 488(sp)                     # 8-byte Folded Reload
	ld	s2, 496(sp)                     # 8-byte Folded Reload
	li	t5, 2
	li	s6, 3
	ld	s7, 520(sp)                     # 8-byte Folded Reload
.LBB0_60:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_53 Depth=2
                                        #       Parent Loop BB0_56 Depth=3
                                        #         Parent Loop BB0_57 Depth=4
                                        # =>        This Inner Loop Header: Depth=5
	.loc	0 549 23                        # source.c:549:23
	add	s0, s5, s4
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	.loc	0 550 71                        # source.c:550:71
	flw	fa5, 768(s9)
	.loc	0 550 23 is_stmt 0              # source.c:550:23
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 551 23 is_stmt 1              # source.c:551:23
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 552 71                        # source.c:552:71
	flw	fa5, 0(t6)
	.loc	0 554 23                        # source.c:554:23
	add	s0, t0, s4
	.loc	0 552 23                        # source.c:552:23
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 553 23                        # source.c:553:23
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 554 23                        # source.c:554:23
	#APP
	vse32.v	v2, (s0)
	#NO_APP
	.loc	0 555 71                        # source.c:555:71
	flw	fa5, 1536(s9)
	.loc	0 555 23 is_stmt 0              # source.c:555:23
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 556 23 is_stmt 1              # source.c:556:23
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 557 71                        # source.c:557:71
	flw	fa5, 0(a6)
	.loc	0 559 23                        # source.c:559:23
	add	s0, s10, s4
	.loc	0 557 23                        # source.c:557:23
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 558 23                        # source.c:558:23
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 559 23                        # source.c:559:23
	#APP
	vse32.v	v2, (s0)
	#NO_APP
	.loc	0 569 23                        # source.c:569:23
	add	s0, s2, s4
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	.loc	0 570 71                        # source.c:570:71
	flw	fa5, 768(s9)
	.loc	0 570 23 is_stmt 0              # source.c:570:23
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 571 23 is_stmt 1              # source.c:571:23
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 572 71                        # source.c:572:71
	flw	fa5, 0(t6)
	.loc	0 574 23                        # source.c:574:23
	add	s0, s3, s4
	.loc	0 572 23                        # source.c:572:23
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 573 23                        # source.c:573:23
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 574 23                        # source.c:574:23
	#APP
	vse32.v	v2, (s0)
	#NO_APP
	.loc	0 575 71                        # source.c:575:71
	flw	fa5, 1536(s9)
	.loc	0 575 23 is_stmt 0              # source.c:575:23
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 576 23 is_stmt 1              # source.c:576:23
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 577 71                        # source.c:577:71
	flw	fa5, 0(a6)
	.loc	0 579 23                        # source.c:579:23
	add	s0, t3, s4
	.loc	0 577 23                        # source.c:577:23
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 578 23                        # source.c:578:23
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 579 23                        # source.c:579:23
	#APP
	vse32.v	v2, (s0)
	#NO_APP
	.loc	0 580 23                        # source.c:580:23
	add	s0, a1, s4
	#APP
	vlse32.v	v1, (s0), s8
	#NO_APP
	.loc	0 581 23                        # source.c:581:23
	add	s0, a2, s4
	#APP
	vlse32.v	v2, (s0), s8
	#NO_APP
	.loc	0 583 23                        # source.c:583:23
	add	s0, a4, s4
	.loc	0 582 23                        # source.c:582:23
	#APP
	vmfle.vv	v31, v2, v1
	#NO_APP
	.loc	0 583 23                        # source.c:583:23
	#APP
	vlse32.v	v3, (s0), s8
	#NO_APP
	.loc	0 586 23                        # source.c:586:23
	add	s0, a3, s4
	.loc	0 542 25                        # source.c:542:25
	addi	s2, s2, 64
	addi	s5, s5, 64
	addi	s3, s3, 64
	addi	t0, t0, 64
	addi	t3, t3, 64
	addi	s10, s10, 64
	addi	a3, a3, 128
	addi	a2, a2, 128
	addi	a4, a4, 128
	.loc	0 584 23                        # source.c:584:23
	#APP
	vmfle.vv	v30, v3, v1
	#NO_APP
	.loc	0 585 23                        # source.c:585:23
	#APP
	vmand.mm	v29, v31, v30
	#NO_APP
	.loc	0 586 23                        # source.c:586:23
	#APP
	vlse32.v	v4, (s0), s8
	#NO_APP
	.loc	0 587 23                        # source.c:587:23
	#APP
	vmfle.vv	v30, v4, v1
	#NO_APP
	.loc	0 588 23                        # source.c:588:23
	#APP
	vmand.mm	v28, v29, v30
	#NO_APP
	.loc	0 589 23                        # source.c:589:23
	#APP
	vmv.v.x	v5, s7
	#NO_APP
	.loc	0 590 23                        # source.c:590:23
	#APP
	vmfle.vv	v30, v3, v2
	#NO_APP
	.loc	0 591 23                        # source.c:591:23
	#APP
	vmfle.vv	v29, v4, v2
	#NO_APP
	.loc	0 592 23                        # source.c:592:23
	#APP
	vmand.mm	v27, v30, v29
	#NO_APP
	.loc	0 593 23                        # source.c:593:23
	#APP
	vmv.v.x	v6, t5
	#NO_APP
	.loc	0 594 23                        # source.c:594:23
	#APP
	vmfle.vv	v30, v4, v3
	#NO_APP
	.loc	0 595 23                        # source.c:595:23
	#APP
	vmv.v.x	v7, s1
	#NO_APP
	.loc	0 596 23                        # source.c:596:23
	#APP
	vmv.v.x	v8, s6
	#NO_APP
	.loc	0 597 23                        # source.c:597:23
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v9, v8, v7, v0
	#NO_APP
	.loc	0 598 23                        # source.c:598:23
	#APP
	vmmv.m	v0, v27
	vmerge.vvm	v7, v9, v6, v0
	#NO_APP
	.loc	0 599 23                        # source.c:599:23
	#APP
	vmmv.m	v0, v28
	vmerge.vvm	v6, v7, v5, v0
	#NO_APP
	.loc	0 600 23                        # source.c:600:23
	#APP
	vse32.v	v6, (t1)
	#NO_APP
	.loc	0 601 23                        # source.c:601:23
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v5, v2, v1, v0
	#NO_APP
	.loc	0 602 23                        # source.c:602:23
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v1, v4, v3, v0
	#NO_APP
	.loc	0 603 23                        # source.c:603:23
	#APP
	vmfle.vv	v31, v1, v5
	#NO_APP
	.loc	0 604 23                        # source.c:604:23
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v5, v0
	#NO_APP
	.loc	0 605 23                        # source.c:605:23
	#APP
	vse32.v	v2, (t2)
	#NO_APP
	.loc	0 542 25                        # source.c:542:25
	addi	a1, a1, 128
	addi	t1, t1, 32
	addi	ra, ra, -1
	addi	t2, t2, 32
	.loc	0 542 15 is_stmt 0              # source.c:542:15
	bnez	ra, .LBB0_60
# %bb.61:                               #   in Loop: Header=BB0_57 Depth=4
	.loc	0 0 15                          # source.c:0:15
	ld	a3, 536(sp)                     # 8-byte Folded Reload
	.loc	0 506 62 is_stmt 1              # source.c:506:62
	addi	a1, a3, 1
	lui	a2, 16
	.loc	0 506 11 is_stmt 0              # source.c:506:11
	add	t4, t4, a2
	add	a7, a7, a2
	add	s11, s11, a2
	lui	s6, 16
	add	s4, s4, a2
	lui	a2, 4
	add	a0, a0, a2
	add	a5, a5, a2
	ld	a2, 416(sp)                     # 8-byte Folded Reload
	bgeu	a2, a3, .LBB0_57
# %bb.62:                               #   in Loop: Header=BB0_56 Depth=3
	.loc	0 0 11                          # source.c:0:11
	ld	s5, 328(sp)                     # 8-byte Folded Reload
	.loc	0 504 54 is_stmt 1              # source.c:504:54
	addi	s5, s5, 1
	ld	t4, 352(sp)                     # 8-byte Folded Reload
	.loc	0 504 9 is_stmt 0               # source.c:504:9
	addi	t4, t4, 1024
	ld	a7, 344(sp)                     # 8-byte Folded Reload
	addi	a7, a7, 1024
	ld	s11, 336(sp)                    # 8-byte Folded Reload
	addi	s11, s11, 1024
	ld	s4, 376(sp)                     # 8-byte Folded Reload
	addi	s4, s4, 1024
	ld	s0, 368(sp)                     # 8-byte Folded Reload
	addi	s0, s0, 256
	ld	a2, 360(sp)                     # 8-byte Folded Reload
	addi	a2, a2, 256
	ld	s3, 384(sp)                     # 8-byte Folded Reload
	ld	a4, 320(sp)                     # 8-byte Folded Reload
	bne	s5, s3, .LBB0_56
# %bb.63:                               #   in Loop: Header=BB0_53 Depth=2
	.loc	0 0 9                           # source.c:0:9
	ld	a3, 296(sp)                     # 8-byte Folded Reload
	.loc	0 502 33 is_stmt 1              # source.c:502:33
	addi	a3, a3, 1
	ld	a1, 304(sp)                     # 8-byte Folded Reload
	.loc	0 502 7 is_stmt 0               # source.c:502:7
	addi	a1, a1, 2
	li	a0, 47
	ld	s5, 312(sp)                     # 8-byte Folded Reload
	bne	a3, a0, .LBB0_53
# %bb.64:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 64 5 is_stmt 1                # source.c:64:5
	addi	s5, s5, 32
	addi	s3, s3, 32
	ld	a0, 288(sp)                     # 8-byte Folded Reload
	lui	a1, 18
	add	a0, a0, a1
	sd	a0, 288(sp)                     # 8-byte Folded Spill
	ld	a6, 72(sp)                      # 8-byte Folded Reload
	lui	a1, 8
	add	a6, a6, a1
	ld	a0, 80(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 80(sp)                      # 8-byte Folded Spill
	ld	a0, 136(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 136(sp)                     # 8-byte Folded Spill
	ld	a5, 40(sp)                      # 8-byte Folded Reload
	addi	a5, a5, 1
	ld	s1, 64(sp)                      # 8-byte Folded Reload
	add	s1, s1, a1
	ld	a3, 56(sp)                      # 8-byte Folded Reload
	add	a3, a3, a1
	ld	a2, 48(sp)                      # 8-byte Folded Reload
	add	a2, a2, a1
	ld	a0, 128(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 128(sp)                     # 8-byte Folded Spill
	ld	a0, 120(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 120(sp)                     # 8-byte Folded Spill
	ld	a0, 112(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 112(sp)                     # 8-byte Folded Spill
	ld	a0, 104(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 104(sp)                     # 8-byte Folded Spill
	ld	a0, 96(sp)                      # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 96(sp)                      # 8-byte Folded Spill
	ld	a0, 88(sp)                      # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 88(sp)                      # 8-byte Folded Spill
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 160(sp)                     # 8-byte Folded Spill
	ld	a0, 152(sp)                     # 8-byte Folded Reload
	lui	a4, 2
	add	a0, a0, a4
	sd	a0, 152(sp)                     # 8-byte Folded Spill
	ld	a0, 144(sp)                     # 8-byte Folded Reload
	add	a0, a0, a4
	sd	a0, 144(sp)                     # 8-byte Folded Spill
	ld	a0, 280(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 280(sp)                     # 8-byte Folded Spill
	ld	a0, 272(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 272(sp)                     # 8-byte Folded Spill
	ld	a0, 264(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 264(sp)                     # 8-byte Folded Spill
	ld	a0, 240(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 240(sp)                     # 8-byte Folded Spill
	ld	a0, 232(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 232(sp)                     # 8-byte Folded Spill
	ld	a0, 224(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 224(sp)                     # 8-byte Folded Spill
	ld	a0, 216(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 216(sp)                     # 8-byte Folded Spill
	ld	a0, 208(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 208(sp)                     # 8-byte Folded Spill
	ld	a0, 200(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 200(sp)                     # 8-byte Folded Spill
	ld	a0, 192(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 192(sp)                     # 8-byte Folded Spill
	ld	a0, 184(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 184(sp)                     # 8-byte Folded Spill
	ld	a0, 176(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 176(sp)                     # 8-byte Folded Spill
	ld	a0, 256(sp)                     # 8-byte Folded Reload
	add	a0, a0, a4
	sd	a0, 256(sp)                     # 8-byte Folded Spill
	ld	a0, 32(sp)                      # 8-byte Folded Reload
	andi	a0, a0, 1
	ld	a1, 248(sp)                     # 8-byte Folded Reload
	add	a1, a1, a4
	sd	a1, 248(sp)                     # 8-byte Folded Spill
	li	a1, 0
	li	ra, 32
	ld	a4, 408(sp)                     # 8-byte Folded Reload
	ld	s0, 168(sp)                     # 8-byte Folded Reload
	ld	s7, 8(sp)                       # 8-byte Folded Reload
	bnez	a0, .LBB0_1
# %bb.65:
	.loc	0 622 1 epilogue_begin          # source.c:622:1
	ld	ra, 680(sp)                     # 8-byte Folded Reload
	ld	s0, 672(sp)                     # 8-byte Folded Reload
	ld	s1, 664(sp)                     # 8-byte Folded Reload
	ld	s2, 656(sp)                     # 8-byte Folded Reload
	ld	s3, 648(sp)                     # 8-byte Folded Reload
	ld	s4, 640(sp)                     # 8-byte Folded Reload
	ld	s5, 632(sp)                     # 8-byte Folded Reload
	ld	s6, 624(sp)                     # 8-byte Folded Reload
	ld	s7, 616(sp)                     # 8-byte Folded Reload
	ld	s8, 608(sp)                     # 8-byte Folded Reload
	ld	s9, 600(sp)                     # 8-byte Folded Reload
	ld	s10, 592(sp)                    # 8-byte Folded Reload
	ld	s11, 584(sp)                    # 8-byte Folded Reload
	fld	fs0, 576(sp)                    # 8-byte Folded Reload
	fld	fs1, 568(sp)                    # 8-byte Folded Reload
	fld	fs2, 560(sp)                    # 8-byte Folded Reload
	fld	fs3, 552(sp)                    # 8-byte Folded Reload
	fld	fs4, 544(sp)                    # 8-byte Folded Reload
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
	addi	sp, sp, 688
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
	.asciz	"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/fusion/four_variants_20261116/validation_simple_placement/NCHW_H1_simple" # string offset=114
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
