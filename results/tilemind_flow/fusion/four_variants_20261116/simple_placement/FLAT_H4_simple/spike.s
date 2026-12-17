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
	.file	0 "/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/fusion/four_variants_20261116/validation_simple_placement/FLAT_H4_simple" "source.c" md5 0x2d904554894a2b132609e493a68e90db
	.loc	0 27 0                          # source.c:27:0
	.cfi_sections .debug_frame
	.cfi_startproc
# %bb.0:
	addi	sp, sp, -352
	.cfi_def_cfa_offset 352
	sd	ra, 344(sp)                     # 8-byte Folded Spill
	sd	s0, 336(sp)                     # 8-byte Folded Spill
	sd	s1, 328(sp)                     # 8-byte Folded Spill
	sd	s2, 320(sp)                     # 8-byte Folded Spill
	sd	s3, 312(sp)                     # 8-byte Folded Spill
	sd	s4, 304(sp)                     # 8-byte Folded Spill
	sd	s5, 296(sp)                     # 8-byte Folded Spill
	sd	s6, 288(sp)                     # 8-byte Folded Spill
	sd	s7, 280(sp)                     # 8-byte Folded Spill
	sd	s8, 272(sp)                     # 8-byte Folded Spill
	sd	s9, 264(sp)                     # 8-byte Folded Spill
	sd	s10, 256(sp)                    # 8-byte Folded Spill
	sd	s11, 248(sp)                    # 8-byte Folded Spill
	fsd	fs0, 240(sp)                    # 8-byte Folded Spill
	fsd	fs1, 232(sp)                    # 8-byte Folded Spill
	fsd	fs2, 224(sp)                    # 8-byte Folded Spill
	fsd	fs3, 216(sp)                    # 8-byte Folded Spill
	fsd	fs4, 208(sp)                    # 8-byte Folded Spill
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
	li	s0, 0
	li	s6, 0
.Lpcrel_hi0:
	auipc	t3, %pcrel_hi(R)
	lui	a6, 1048018
	lui	a7, 1047460
.Lpcrel_hi1:
	auipc	a4, %pcrel_hi(Xnorm)
	lui	t1, 1047584
.Lpcrel_hi2:
	auipc	a5, %pcrel_hi(Y)
.Lpcrel_hi3:
	auipc	s1, %pcrel_hi(W+16)
.Lpcrel_hi4:
	auipc	t5, %pcrel_hi(.L_MergedGlobals)
	li	a0, 1
	sd	a0, 80(sp)                      # 8-byte Folded Spill
.Lpcrel_hi5:
	auipc	a0, %pcrel_hi(bn_invstd)
.Lpcrel_hi6:
	auipc	a1, %pcrel_hi(.L_MergedGlobals.1)
	lui	t0, 20
	fmv.w.x	fs0, zero
.Lpcrel_hi7:
	auipc	a2, %pcrel_hi(I)
	lui	t2, 41
	lui	s3, 18
	li	s2, 257
	lui	a3, 233472
	lui	t4, 260096
	lui	s10, 16
	fmv.w.x	fs1, a3
	addi	a3, t3, %pcrel_lo(.Lpcrel_hi0)
	addi	a4, a4, %pcrel_lo(.Lpcrel_hi1)
	addi	a5, a5, %pcrel_lo(.Lpcrel_hi2)
	addi	s1, s1, %pcrel_lo(.Lpcrel_hi3)
	sd	s1, 184(sp)                     # 8-byte Folded Spill
	addi	s4, t5, %pcrel_lo(.Lpcrel_hi4)
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi5)
	addi	s1, a1, %pcrel_lo(.Lpcrel_hi6)
	addiw	s5, t0, 1536
	addi	a1, a2, %pcrel_lo(.Lpcrel_hi7)
	sd	a1, 8(sp)                       # 8-byte Folded Spill
	addiw	a2, t2, -1024
	fmv.w.x	fs2, t4
	add	a6, a6, a3
	sd	a3, 144(sp)                     # 8-byte Folded Spill
	add	a3, a3, a7
	sd	a3, 176(sp)                     # 8-byte Folded Spill
	sd	a4, 136(sp)                     # 8-byte Folded Spill
	add	a4, a4, t1
	sd	a4, 168(sp)                     # 8-byte Folded Spill
	sd	a5, 128(sp)                     # 8-byte Folded Spill
	add	a5, a5, t1
	sd	a5, 160(sp)                     # 8-byte Folded Spill
	addi	a1, s4, 1280
	sd	a1, 120(sp)                     # 8-byte Folded Spill
	addi	a3, s4, 768
	addi	a1, s4, 256
	sd	a1, 0(sp)                       # 8-byte Folded Spill
	sd	a0, 16(sp)                      # 8-byte Folded Spill
	mv	a4, a0
	li	s9, 32
	sd	a2, 152(sp)                     # 8-byte Folded Spill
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
                                        #       Child Loop BB0_32 Depth 3
                                        #     Child Loop BB0_35 Depth 2
                                        #       Child Loop BB0_38 Depth 3
                                        #         Child Loop BB0_39 Depth 4
                                        #           Child Loop BB0_40 Depth 5
	sd	a4, 96(sp)                      # 8-byte Folded Spill
	sd	a3, 104(sp)                     # 8-byte Folded Spill
	sd	a6, 88(sp)                      # 8-byte Folded Spill
	sd	s1, 112(sp)                     # 8-byte Folded Spill
	li	s1, 0
	li	a7, 0
	li	t4, 0
	sd	s0, 64(sp)                      # 8-byte Folded Spill
.Ltmp0:
	.loc	0 64 13 prologue_end            # source.c:64:13
	slli	a0, s0, 7
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 71 59                         # source.c:71:59
	slli	a4, s6, 2
	ld	a1, 16(sp)                      # 8-byte Folded Reload
	.loc	0 64 13                         # source.c:64:13
	add	a0, a0, a1
	.loc	0 70 17                         # source.c:70:17
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	.loc	0 71 59                         # source.c:71:59
	add	a5, s4, a4
	addi	s0, a4, 64
	ld	a1, 0(sp)                       # 8-byte Folded Reload
	sd	a4, 192(sp)                     # 8-byte Folded Spill
	.loc	0 89 59                         # source.c:89:59
	add	a3, a1, a4
	sd	a5, 56(sp)                      # 8-byte Folded Spill
	.loc	0 71 17                         # source.c:71:17
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	.loc	0 71 59 is_stmt 0               # source.c:71:59
	add	a4, s4, s0
	.loc	0 70 17 is_stmt 1               # source.c:70:17
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	sd	a4, 48(sp)                      # 8-byte Folded Spill
	.loc	0 71 17                         # source.c:71:17
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	.loc	0 82 13                         # source.c:82:13
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 88 17                         # source.c:88:17
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	sd	a3, 32(sp)                      # 8-byte Folded Spill
	.loc	0 89 17                         # source.c:89:17
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	.loc	0 88 17                         # source.c:88:17
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	.loc	0 89 59                         # source.c:89:59
	add	a1, a1, s0
	sd	a1, 40(sp)                      # 8-byte Folded Spill
	.loc	0 89 17 is_stmt 0               # source.c:89:17
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	.loc	0 99 11 is_stmt 1               # source.c:99:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 64 13                         # source.c:64:13
	addi	a0, a0, 128
	sd	a0, 72(sp)                      # 8-byte Folded Spill
	.loc	0 65 44                         # source.c:65:44
	addi	a0, s6, 16
	sd	a0, 24(sp)                      # 8-byte Folded Spill
	li	a1, 2
	ld	t3, 8(sp)                       # 8-byte Folded Reload
	sd	s6, 200(sp)                     # 8-byte Folded Spill
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
                                        #             Child Loop BB0_6 Depth 6
	.loc	0 0 44 is_stmt 0                # source.c:0:44
	mv	s11, s1
	.loc	0 103 13 is_stmt 1              # source.c:103:13
	mul	s7, s1, a2
	add	s7, s7, s5
	ld	a2, 184(sp)                     # 8-byte Folded Reload
	mv	ra, s6
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
                                        #             Child Loop BB0_6 Depth 6
	.loc	0 0 13 is_stmt 0                # source.c:0:13
	li	a3, 0
	slli	a5, ra, 2
	add	a5, a5, s4
	li	a0, 1152
	mul	s6, ra, a0
	mv	t2, t3
	mv	t5, a7
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_5 Depth 5
                                        #             Child Loop BB0_6 Depth 6
	li	t0, 0
	li	s1, 0
	.loc	0 114 21 is_stmt 1              # source.c:114:21
	mul	a0, a3, s5
	add	s0, s7, a0
	mul	t1, t5, s3
	mv	a6, t2
.LBB0_5:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        #         Parent Loop BB0_4 Depth=4
                                        # =>        This Loop Header: Depth=5
                                        #             Child Loop BB0_6 Depth 6
	.loc	0 116 63                        # source.c:116:63
	flw	fa5, 512(a5)
	mv	s8, s1
	slli	a4, t0, 6
	add	a0, s0, a4
	.loc	0 116 23 is_stmt 0              # source.c:116:23
	#APP
	vfmv.v.f	v0, fa5
	#NO_APP
.Lpcrel_hi8:
	.loc	0 116 63                        # source.c:116:63
	auipc	s1, %pcrel_hi(I)
	addi	a4, s1, %pcrel_lo(.Lpcrel_hi8)
	add	a4, a4, a0
	mv	s1, a2
	mv	t6, a6
.LBB0_6:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        #         Parent Loop BB0_4 Depth=4
                                        #           Parent Loop BB0_5 Depth=5
                                        # =>          This Inner Loop Header: Depth=6
	.loc	0 119 25 is_stmt 1              # source.c:119:25
	#APP
	vle32.v	v1, (t6)
	#NO_APP
	.loc	0 120 70                        # source.c:120:70
	flw	fa5, -16(s1)
	.loc	0 121 25                        # source.c:121:25
	addi	a0, t6, 72
	.loc	0 120 25                        # source.c:120:25
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	.loc	0 121 25                        # source.c:121:25
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	.loc	0 122 76                        # source.c:122:76
	flw	fa5, 64(t6)
	.loc	0 122 25 is_stmt 0              # source.c:122:25
	#APP
	vfslide1down.vf	v1, v1, fa5
	#NO_APP
	.loc	0 123 70 is_stmt 1              # source.c:123:70
	flw	fa5, -12(s1)
	.loc	0 123 25 is_stmt 0              # source.c:123:25
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	.loc	0 124 76 is_stmt 1              # source.c:124:76
	flw	fa5, 68(t6)
	.loc	0 124 25 is_stmt 0              # source.c:124:25
	#APP
	vfslide1down.vf	v1, v1, fa5
	#NO_APP
	.loc	0 125 70 is_stmt 1              # source.c:125:70
	flw	fa5, -8(s1)
	.loc	0 125 25 is_stmt 0              # source.c:125:25
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	.loc	0 126 70 is_stmt 1              # source.c:126:70
	flw	fa5, -4(s1)
	.loc	0 126 25 is_stmt 0              # source.c:126:25
	#APP
	vfmacc.vf	v0, fa5, v2
	#NO_APP
	.loc	0 127 25 is_stmt 1              # source.c:127:25
	addi	a0, t6, 144
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 128 76                        # source.c:128:76
	flw	fa5, 136(t6)
	.loc	0 128 25 is_stmt 0              # source.c:128:25
	#APP
	vfslide1down.vf	v2, v2, fa5
	#NO_APP
	.loc	0 129 70 is_stmt 1              # source.c:129:70
	flw	fa5, 0(s1)
	.loc	0 129 25 is_stmt 0              # source.c:129:25
	#APP
	vfmacc.vf	v0, fa5, v2
	#NO_APP
	.loc	0 130 76 is_stmt 1              # source.c:130:76
	flw	fa5, 140(t6)
	.loc	0 130 25 is_stmt 0              # source.c:130:25
	#APP
	vfslide1down.vf	v2, v2, fa5
	#NO_APP
	.loc	0 131 70 is_stmt 1              # source.c:131:70
	flw	fa5, 4(s1)
	.loc	0 131 25 is_stmt 0              # source.c:131:25
	#APP
	vfmacc.vf	v0, fa5, v2
	#NO_APP
	.loc	0 132 70 is_stmt 1              # source.c:132:70
	flw	fa5, 8(s1)
	.loc	0 132 25 is_stmt 0              # source.c:132:25
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	.loc	0 133 76 is_stmt 1              # source.c:133:76
	flw	fa5, 208(t6)
	.loc	0 133 25 is_stmt 0              # source.c:133:25
	#APP
	vfslide1down.vf	v1, v1, fa5
	#NO_APP
	.loc	0 134 70 is_stmt 1              # source.c:134:70
	flw	fa5, 12(s1)
	.loc	0 134 25 is_stmt 0              # source.c:134:25
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	.loc	0 135 76 is_stmt 1              # source.c:135:76
	flw	fa5, 212(t6)
	.loc	0 135 25 is_stmt 0              # source.c:135:25
	#APP
	vfslide1down.vf	v1, v1, fa5
	#NO_APP
	.loc	0 136 70 is_stmt 1              # source.c:136:70
	flw	fa5, 16(s1)
	.loc	0 136 25 is_stmt 0              # source.c:136:25
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	.loc	0 117 39 is_stmt 1              # source.c:117:39
	addi	t6, t6, 1304
	addi	s1, s1, 36
	.loc	0 117 23 is_stmt 0              # source.c:117:23
	bne	t6, a4, .LBB0_6
# %bb.7:                                #   in Loop: Header=BB0_5 Depth=5
.Lpcrel_hi9:
	.loc	0 139 65 is_stmt 1              # source.c:139:65
	auipc	a0, %pcrel_hi(O)
	slli	s1, s8, 2
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi9)
	add	a4, s6, s1
	add	a0, a0, t1
	add	a0, a0, a4
.Lpcrel_hi10:
	.loc	0 141 65                        # source.c:141:65
	auipc	a4, %pcrel_hi(R)
	addi	a4, a4, %pcrel_lo(.Lpcrel_hi10)
	add	a4, a4, t1
	add	a4, a4, s6
	.loc	0 139 23                        # source.c:139:23
	#APP
	vse32.v	v0, (a0)
	#NO_APP
	.loc	0 140 23                        # source.c:140:23
	#APP
	vfmax.vf	v0, v0, fs0
	#NO_APP
	.loc	0 141 65                        # source.c:141:65
	add	s1, s1, a4
	.loc	0 141 23 is_stmt 0              # source.c:141:23
	#APP
	vse32.v	v0, (s1)
	#NO_APP
	.loc	0 114 72 is_stmt 1              # source.c:114:72
	addi	s1, s8, 16
	.loc	0 114 21 is_stmt 0              # source.c:114:21
	addi	a6, a6, 64
	addi	t0, t0, 1
	bltu	s8, s2, .LBB0_5
# %bb.8:                                #   in Loop: Header=BB0_4 Depth=4
	.loc	0 151 61 is_stmt 1              # source.c:151:61
	flw	fa5, 256(a5)
	.loc	0 156 67                        # source.c:156:67
	addi	a0, a4, 72
	.loc	0 151 21                        # source.c:151:21
	#APP
	vfmv.s.f	v0, fa5
	#NO_APP
	.loc	0 156 25                        # source.c:156:25
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 157 25                        # source.c:157:25
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 156 25                        # source.c:156:25
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 156 67 is_stmt 0              # source.c:156:67
	addi	a0, a4, 144
	.loc	0 157 25 is_stmt 1              # source.c:157:25
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 156 25                        # source.c:156:25
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 156 67 is_stmt 0              # source.c:156:67
	addi	a0, a4, 216
	.loc	0 157 25 is_stmt 1              # source.c:157:25
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 156 25                        # source.c:156:25
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 156 67 is_stmt 0              # source.c:156:67
	addi	a0, a4, 288
	.loc	0 157 25 is_stmt 1              # source.c:157:25
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 156 25                        # source.c:156:25
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 156 67 is_stmt 0              # source.c:156:67
	addi	a0, a4, 360
	.loc	0 157 25 is_stmt 1              # source.c:157:25
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 156 25                        # source.c:156:25
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 156 67 is_stmt 0              # source.c:156:67
	addi	a0, a4, 432
	.loc	0 157 25 is_stmt 1              # source.c:157:25
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 156 25                        # source.c:156:25
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 156 67 is_stmt 0              # source.c:156:67
	addi	a0, a4, 504
	.loc	0 157 25 is_stmt 1              # source.c:157:25
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 156 25                        # source.c:156:25
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 156 67 is_stmt 0              # source.c:156:67
	addi	a0, a4, 576
	.loc	0 157 25 is_stmt 1              # source.c:157:25
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 156 25                        # source.c:156:25
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 156 67 is_stmt 0              # source.c:156:67
	addi	a0, a4, 648
	.loc	0 157 25 is_stmt 1              # source.c:157:25
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 156 25                        # source.c:156:25
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 156 67 is_stmt 0              # source.c:156:67
	addi	a0, a4, 720
	.loc	0 157 25 is_stmt 1              # source.c:157:25
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 156 25                        # source.c:156:25
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 156 67 is_stmt 0              # source.c:156:67
	addi	a0, a4, 792
	.loc	0 157 25 is_stmt 1              # source.c:157:25
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 156 25                        # source.c:156:25
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 156 67 is_stmt 0              # source.c:156:67
	addi	a0, a4, 864
	.loc	0 157 25 is_stmt 1              # source.c:157:25
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 156 25                        # source.c:156:25
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 156 67 is_stmt 0              # source.c:156:67
	addi	a0, a4, 936
	.loc	0 157 25 is_stmt 1              # source.c:157:25
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 156 25                        # source.c:156:25
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 156 67 is_stmt 0              # source.c:156:67
	addi	a0, a4, 1008
	addi	a4, a4, 1080
	.loc	0 157 25 is_stmt 1              # source.c:157:25
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 156 25                        # source.c:156:25
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 157 25                        # source.c:157:25
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 156 25                        # source.c:156:25
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 157 25                        # source.c:157:25
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 162 21                        # source.c:162:21
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	.loc	0 106 59                        # source.c:106:59
	addi	t5, t5, 1
	.loc	0 106 17 is_stmt 0              # source.c:106:17
	add	t2, t2, s5
	.loc	0 162 21 is_stmt 1              # source.c:162:21
	fsw	fa5, 256(a5)
	.loc	0 106 17                        # source.c:106:17
	addi	a3, a3, 1
	bne	t5, a1, .LBB0_4
# %bb.9:                                #   in Loop: Header=BB0_3 Depth=3
	.loc	0 103 58                        # source.c:103:58
	addi	ra, ra, 1
	.loc	0 103 13 is_stmt 0              # source.c:103:13
	addi	a0, a2, 2047
	addi	a2, a0, 257
	bne	ra, s9, .LBB0_3
# %bb.10:                               #   in Loop: Header=BB0_2 Depth=2
	.loc	0 100 28 is_stmt 1              # source.c:100:28
	addiw	t4, t4, 1
	.loc	0 100 9 is_stmt 0               # source.c:100:9
	addi	a7, a7, 2
	addi	a1, a1, 2
	ld	a2, 152(sp)                     # 8-byte Folded Reload
	add	t3, t3, a2
	addi	s1, s11, 1
	ld	s6, 200(sp)                     # 8-byte Folded Reload
	li	a0, 16
	bne	t4, a0, .LBB0_2
# %bb.11:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 177 13 is_stmt 1              # source.c:177:13
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 186 59                        # source.c:186:59
	addi	a0, s4, 768
	ld	t6, 24(sp)                      # 8-byte Folded Reload
	slli	t6, t6, 2
.Lpcrel_hi11:
	auipc	a1, %pcrel_hi(.LCPI0_0)
	.loc	0 204 59                        # source.c:204:59
	addi	a2, s4, 1024
	ld	a3, 32(sp)                      # 8-byte Folded Reload
	.loc	0 183 17                        # source.c:183:17
	#APP
	vle32.v	v1, (a3)
	#NO_APP
.Lpcrel_hi12:
	auipc	a3, %pcrel_hi(.LCPI0_1)
	flw	fs4, %pcrel_lo(.Lpcrel_hi11)(a1)
	ld	t5, 192(sp)                     # 8-byte Folded Reload
	.loc	0 186 59                        # source.c:186:59
	add	a1, a0, t5
	add	a0, a0, t6
	flw	fs3, %pcrel_lo(.Lpcrel_hi12)(a3)
	.loc	0 204 59                        # source.c:204:59
	add	a3, a2, t5
	.loc	0 184 17                        # source.c:184:17
	#APP
	vfmv.v.f	v2, fs1
	#NO_APP
	.loc	0 185 17                        # source.c:185:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 186 17                        # source.c:186:17
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	ld	a4, 40(sp)                      # 8-byte Folded Reload
	.loc	0 183 17                        # source.c:183:17
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 184 17                        # source.c:184:17
	#APP
	vfmv.v.f	v2, fs1
	#NO_APP
	.loc	0 185 17                        # source.c:185:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 186 17                        # source.c:186:17
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	.loc	0 197 13                        # source.c:197:13
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 203 17                        # source.c:203:17
	#APP
	vfmv.v.f	v1, fs4
	#NO_APP
	.loc	0 204 17                        # source.c:204:17
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	.loc	0 205 17                        # source.c:205:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 206 17                        # source.c:206:17
	#APP
	vfmv.v.f	v1, fs3
	#NO_APP
	.loc	0 207 17                        # source.c:207:17
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	.loc	0 208 17                        # source.c:208:17
	#APP
	vfmul.vv	v4, v1, v2
	#NO_APP
	.loc	0 209 17                        # source.c:209:17
	#APP
	vfadd.vv	v1, v3, v4
	#NO_APP
	.loc	0 210 17                        # source.c:210:17
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	.loc	0 203 17                        # source.c:203:17
	#APP
	vfmv.v.f	v1, fs4
	#NO_APP
	.loc	0 204 59                        # source.c:204:59
	add	a2, a2, t6
	.loc	0 204 17 is_stmt 0              # source.c:204:17
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	.loc	0 205 17 is_stmt 1              # source.c:205:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 206 17                        # source.c:206:17
	#APP
	vfmv.v.f	v1, fs3
	#NO_APP
	.loc	0 207 17                        # source.c:207:17
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	.loc	0 208 17                        # source.c:208:17
	#APP
	vfmul.vv	v4, v1, v2
	#NO_APP
	.loc	0 209 17                        # source.c:209:17
	#APP
	vfadd.vv	v1, v3, v4
	#NO_APP
	.loc	0 210 17                        # source.c:210:17
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	.loc	0 220 11                        # source.c:220:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a6, 15
	li	a7, 30
	li	t2, 32
	li	s8, 8
	ld	t3, 112(sp)                     # 8-byte Folded Reload
	ld	t4, 88(sp)                      # 8-byte Folded Reload
	j	.LBB0_13
.LBB0_12:                               #   in Loop: Header=BB0_13 Depth=2
	.loc	0 221 28                        # source.c:221:28
	addiw	a6, a6, 1
	.loc	0 221 9 is_stmt 0               # source.c:221:9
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
	mul	a3, t0, s3
	add	a3, a3, t4
	mv	s1, s6
	j	.LBB0_21
.LBB0_20:                               #   in Loop: Header=BB0_21 Depth=3
	.loc	0 224 58 is_stmt 1              # source.c:224:58
	addi	s1, s1, 1
	.loc	0 224 13 is_stmt 0              # source.c:224:13
	addi	a3, a3, 1152
	beq	s1, s9, .LBB0_12
.LBB0_21:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_13 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_23 Depth 4
                                        #           Child Loop BB0_24 Depth 5
	.loc	0 227 17 is_stmt 1              # source.c:227:17
	bltu	a4, t1, .LBB0_20
# %bb.22:                               #   in Loop: Header=BB0_21 Depth=3
	.loc	0 0 17 is_stmt 0                # source.c:0:17
	slli	a0, s1, 2
	add	a0, a0, s4
	.loc	0 234 59 is_stmt 1              # source.c:234:59
	flw	fa5, 0(a0)
	mv	a1, a3
	mv	a2, t0
.LBB0_23:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_13 Depth=2
                                        #       Parent Loop BB0_21 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_24 Depth 5
	.loc	0 234 19                        # source.c:234:19
	#APP
	vfmv.s.f	v0, fa5
	#NO_APP
	mv	s0, a2
	li	a2, 16
	mv	a5, a1
.LBB0_24:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_13 Depth=2
                                        #       Parent Loop BB0_21 Depth=3
                                        #         Parent Loop BB0_23 Depth=4
                                        # =>        This Inner Loop Header: Depth=5
	.loc	0 239 23                        # source.c:239:23
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	.loc	0 240 67                        # source.c:240:67
	flw	fa5, 768(a0)
	.loc	0 240 23 is_stmt 0              # source.c:240:23
	#APP
	vfsub.vf	v3, v1, fa5
	#NO_APP
	.loc	0 241 23 is_stmt 1              # source.c:241:23
	#APP
	vfmul.vv	v3, v3, v3
	#NO_APP
	.loc	0 242 23                        # source.c:242:23
	#APP
	vfredosum.vs	v0, v3, v0
	#NO_APP
	.loc	0 235 35                        # source.c:235:35
	addi	a2, a2, -1
	addi	a5, a5, 72
	.loc	0 235 19 is_stmt 0              # source.c:235:19
	bnez	a2, .LBB0_24
# %bb.25:                               #   in Loop: Header=BB0_23 Depth=4
	.loc	0 247 19 is_stmt 1              # source.c:247:19
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	.loc	0 227 75                        # source.c:227:75
	addi	a2, s0, 1
	.loc	0 247 19                        # source.c:247:19
	fsw	fa5, 0(a0)
	.loc	0 227 17                        # source.c:227:17
	add	a1, a1, s3
	bltu	s0, a4, .LBB0_23
	j	.LBB0_20
.LBB0_26:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 261 13                        # source.c:261:13
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 270 59                        # source.c:270:59
	addi	a0, s4, 1280
	ld	a1, 56(sp)                      # 8-byte Folded Reload
	.loc	0 267 17                        # source.c:267:17
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 270 59                        # source.c:270:59
	add	ra, a0, t5
	.loc	0 268 17                        # source.c:268:17
	#APP
	vfmv.v.f	v2, fs1
	#NO_APP
	.loc	0 269 17                        # source.c:269:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 270 17                        # source.c:270:17
	#APP
	vse32.v	v3, (ra)
	#NO_APP
	ld	a1, 48(sp)                      # 8-byte Folded Reload
	.loc	0 267 17                        # source.c:267:17
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 268 17                        # source.c:268:17
	#APP
	vfmv.v.f	v2, fs1
	#NO_APP
	.loc	0 269 17                        # source.c:269:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 270 59                        # source.c:270:59
	add	s11, a0, t6
	.loc	0 270 17 is_stmt 0              # source.c:270:17
	#APP
	vse32.v	v3, (s11)
	#NO_APP
	ld	s0, 120(sp)                     # 8-byte Folded Reload
	ld	t4, 96(sp)                      # 8-byte Folded Reload
	mv	s1, t4
	li	s7, 128
	ld	t2, 104(sp)                     # 8-byte Folded Reload
	ld	a1, 72(sp)                      # 8-byte Folded Reload
.LBB0_27:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	.loc	0 279 41 is_stmt 1              # source.c:279:41
	flw	fa5, 0(s0)
.Lpcrel_hi13:
	auipc	a0, %pcrel_hi(.LCPI0_2)
	fld	fa4, %pcrel_lo(.Lpcrel_hi13)(a0)
	fcvt.d.s	fa5, fa5
	.loc	0 279 52 is_stmt 0              # source.c:279:52
	fadd.d	fa5, fa5, fa4
	.loc	0 279 41                        # source.c:279:41
	fcvt.s.d	fa5, fa5
	.loc	0 279 35                        # source.c:279:35
	fsqrt.s	fa0, fa5
	.loc	0 279 33                        # source.c:279:33
	feq.s	a0, fa0, fa0
	beqz	a0, .LBB0_29
.LBB0_28:                               #   in Loop: Header=BB0_27 Depth=2
	fdiv.s	fa5, fs2, fa0
	.loc	0 279 26                        # source.c:279:26
	fsw	fa5, 0(s1)
	.loc	0 277 29 is_stmt 1              # source.c:277:29
	addi	s1, s1, 4
	addi	s0, s0, 4
	.loc	0 277 7 is_stmt 0               # source.c:277:7
	bne	s1, a1, .LBB0_27
	j	.LBB0_30
.LBB0_29:                               #   in Loop: Header=BB0_27 Depth=2
	.loc	0 279 33 is_stmt 1              # source.c:279:33
	fmv.s	fa0, fa5
	sd	t6, 56(sp)                      # 8-byte Folded Spill
	sd	ra, 48(sp)                      # 8-byte Folded Spill
	call	sqrtf
.Ltmp1:
	.loc	0 0 33 is_stmt 0                # source.c:0:33
	ld	ra, 48(sp)                      # 8-byte Folded Reload
	ld	t6, 56(sp)                      # 8-byte Folded Reload
	ld	a1, 72(sp)                      # 8-byte Folded Reload
	ld	t5, 192(sp)                     # 8-byte Folded Reload
	ld	t4, 96(sp)                      # 8-byte Folded Reload
	ld	t2, 104(sp)                     # 8-byte Folded Reload
	ld	t3, 112(sp)                     # 8-byte Folded Reload
	j	.LBB0_28
.LBB0_30:                               #   in Loop: Header=BB0_1 Depth=1
	li	a6, 0
	.loc	0 285 11 is_stmt 1              # source.c:285:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	ld	a7, 128(sp)                     # 8-byte Folded Reload
	ld	t0, 136(sp)                     # 8-byte Folded Reload
	ld	t1, 144(sp)                     # 8-byte Folded Reload
.LBB0_31:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_32 Depth 3
	.loc	0 0 11 is_stmt 0                # source.c:0:11
	li	a4, 0
	mv	a5, a7
	mv	a2, t0
	mv	a3, t1
.LBB0_32:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_31 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	s0, t2, a4
	.loc	0 299 25 is_stmt 1              # source.c:299:25
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 300 73                        # source.c:300:73
	flw	fa5, 0(s0)
	add	a1, t4, a4
	.loc	0 300 25 is_stmt 0              # source.c:300:25
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 301 25 is_stmt 1              # source.c:301:25
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 302 73                        # source.c:302:73
	flw	fa5, 0(a1)
	.loc	0 302 25 is_stmt 0              # source.c:302:25
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 303 25 is_stmt 1              # source.c:303:25
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 304 25                        # source.c:304:25
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	.loc	0 305 73                        # source.c:305:73
	flw	fa5, 768(s0)
	.loc	0 299 67                        # source.c:299:67
	add	s1, t3, a4
	.loc	0 305 25                        # source.c:305:25
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 306 25                        # source.c:306:25
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 307 73                        # source.c:307:73
	flw	fa5, 0(s1)
	.loc	0 299 25                        # source.c:299:25
	addi	a0, a3, 72
	.loc	0 307 25                        # source.c:307:25
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 308 25                        # source.c:308:25
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 309 25                        # source.c:309:25
	#APP
	vse32.v	v2, (a5)
	#NO_APP
	.loc	0 299 25                        # source.c:299:25
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 300 73                        # source.c:300:73
	flw	fa5, 0(s0)
	.loc	0 300 25 is_stmt 0              # source.c:300:25
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 301 25 is_stmt 1              # source.c:301:25
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 302 73                        # source.c:302:73
	flw	fa5, 0(a1)
	.loc	0 304 25                        # source.c:304:25
	addi	a0, a2, 64
	.loc	0 302 25                        # source.c:302:25
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 303 25                        # source.c:303:25
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 304 25                        # source.c:304:25
	#APP
	vse32.v	v2, (a0)
	#NO_APP
	.loc	0 305 73                        # source.c:305:73
	flw	fa5, 768(s0)
	.loc	0 305 25 is_stmt 0              # source.c:305:25
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 306 25 is_stmt 1              # source.c:306:25
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 307 73                        # source.c:307:73
	flw	fa5, 0(s1)
	.loc	0 309 25                        # source.c:309:25
	addi	a0, a5, 64
	.loc	0 307 25                        # source.c:307:25
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 308 25                        # source.c:308:25
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 309 25                        # source.c:309:25
	#APP
	vse32.v	v2, (a0)
	#NO_APP
	.loc	0 289 35                        # source.c:289:35
	addi	a4, a4, 4
	addi	a3, a3, 1152
	addi	a2, a2, 1024
	addi	a5, a5, 1024
	.loc	0 289 13 is_stmt 0              # source.c:289:13
	bne	a4, s7, .LBB0_32
# %bb.33:                               #   in Loop: Header=BB0_31 Depth=2
	.loc	0 286 27 is_stmt 1              # source.c:286:27
	addiw	a6, a6, 1
	.loc	0 286 9 is_stmt 0               # source.c:286:9
	addi	t1, t1, 144
	addi	t0, t0, 128
	addi	a7, a7, 128
	bne	a6, s8, .LBB0_31
# %bb.34:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 327 13 is_stmt 1              # source.c:327:13
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
.Lpcrel_hi14:
	.loc	0 334 59                        # source.c:334:59
	auipc	a0, %pcrel_hi(.L_MergedGlobals.1)
.Lpcrel_hi15:
	auipc	a1, %pcrel_hi(.LCPI0_3)
	.loc	0 333 17                        # source.c:333:17
	#APP
	vfmv.v.f	v1, fs4
	#NO_APP
	.loc	0 334 59                        # source.c:334:59
	addi	t0, a0, %pcrel_lo(.Lpcrel_hi14)
	flw	fa5, %pcrel_lo(.Lpcrel_hi15)(a1)
	addi	a0, t0, 256
	add	a1, a0, t5
	.loc	0 334 17 is_stmt 0              # source.c:334:17
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	.loc	0 335 17 is_stmt 1              # source.c:335:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 336 17                        # source.c:336:17
	#APP
	vfmv.v.f	v1, fs3
	#NO_APP
	.loc	0 337 17                        # source.c:337:17
	#APP
	vle32.v	v2, (ra)
	#NO_APP
	.loc	0 338 17                        # source.c:338:17
	#APP
	vfmv.v.f	v4, fa5
	#NO_APP
	.loc	0 339 17                        # source.c:339:17
	#APP
	vfmul.vv	v5, v2, v4
	#NO_APP
	.loc	0 340 17                        # source.c:340:17
	#APP
	vfmul.vv	v2, v1, v5
	#NO_APP
	.loc	0 341 17                        # source.c:341:17
	#APP
	vfadd.vv	v1, v3, v2
	#NO_APP
	.loc	0 342 17                        # source.c:342:17
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	.loc	0 333 17                        # source.c:333:17
	#APP
	vfmv.v.f	v1, fs4
	#NO_APP
	.loc	0 334 59                        # source.c:334:59
	add	a0, a0, t6
	.loc	0 334 17 is_stmt 0              # source.c:334:17
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	.loc	0 335 17 is_stmt 1              # source.c:335:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 336 17                        # source.c:336:17
	#APP
	vfmv.v.f	v1, fs3
	#NO_APP
	.loc	0 337 17                        # source.c:337:17
	#APP
	vle32.v	v2, (s11)
	#NO_APP
	.loc	0 338 17                        # source.c:338:17
	#APP
	vfmv.v.f	v4, fa5
	#NO_APP
	.loc	0 339 17                        # source.c:339:17
	#APP
	vfmul.vv	v5, v2, v4
	#NO_APP
	.loc	0 340 17                        # source.c:340:17
	#APP
	vfmul.vv	v2, v1, v5
	#NO_APP
	.loc	0 341 17                        # source.c:341:17
	#APP
	vfadd.vv	v1, v3, v2
	#NO_APP
	.loc	0 342 17                        # source.c:342:17
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	.loc	0 352 11                        # source.c:352:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a7, 62
	li	a1, 31
.LBB0_35:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_38 Depth 3
                                        #         Child Loop BB0_39 Depth 4
                                        #           Child Loop BB0_40 Depth 5
	.loc	0 0 11 is_stmt 0                # source.c:0:11
	li	a0, 63
	mv	t1, a7
	bltu	a0, a7, .LBB0_37
# %bb.36:                               #   in Loop: Header=BB0_35 Depth=2
	li	t1, 63
.LBB0_37:                               #   in Loop: Header=BB0_35 Depth=2
	mul	a6, t1, s3
	slli	t4, t1, 16
	ld	a0, 176(sp)                     # 8-byte Folded Reload
	add	a6, a6, a0
	ld	s11, 168(sp)                    # 8-byte Folded Reload
	add	s11, s11, t4
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	add	t4, t4, a0
	sd	a1, 192(sp)                     # 8-byte Folded Spill
	slli	t6, a1, 1
	mv	t5, s6
.LBB0_38:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_35 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_39 Depth 4
                                        #           Child Loop BB0_40 Depth 5
	slli	s8, t5, 2
.Lpcrel_hi16:
	auipc	a0, %pcrel_hi(bn_invstd)
	addi	s6, a0, %pcrel_lo(.Lpcrel_hi16)
	add	a0, s4, s8
	add	s7, s6, s8
	add	a3, t0, s8
	mv	s1, t4
	mv	t3, s11
	mv	t2, a6
	mv	a1, t1
.LBB0_39:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_35 Depth=2
                                        #       Parent Loop BB0_38 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_40 Depth 5
	mv	ra, a1
	.loc	0 361 44 is_stmt 1              # source.c:361:44
	flw	fa5, 0(s7)
	.loc	0 361 32 is_stmt 0              # source.c:361:32
	addi	a1, a1, -62
	.loc	0 361 19                        # source.c:361:19
	add	a4, s6, s8
	slli	a1, a1, 8
	add	a4, a4, a1
	.loc	0 361 42                        # source.c:361:42
	fsw	fa5, 0(a4)
	li	s0, 16
	mv	a2, s1
	mv	a1, t3
	mv	a5, t2
.LBB0_40:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_35 Depth=2
                                        #       Parent Loop BB0_38 Depth=3
                                        #         Parent Loop BB0_39 Depth=4
                                        # =>        This Inner Loop Header: Depth=5
	.loc	0 370 29 is_stmt 1              # source.c:370:29
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	.loc	0 371 77                        # source.c:371:77
	flw	fa5, 768(a0)
	.loc	0 371 29 is_stmt 0              # source.c:371:29
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 372 29 is_stmt 1              # source.c:372:29
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 373 77                        # source.c:373:77
	flw	fa5, 0(a4)
	.loc	0 373 29 is_stmt 0              # source.c:373:29
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 374 29 is_stmt 1              # source.c:374:29
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 375 29                        # source.c:375:29
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	.loc	0 376 77                        # source.c:376:77
	flw	fa5, 1536(a0)
	.loc	0 376 29 is_stmt 0              # source.c:376:29
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 377 29 is_stmt 1              # source.c:377:29
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 378 77                        # source.c:378:77
	flw	fa5, 0(a3)
	.loc	0 378 29 is_stmt 0              # source.c:378:29
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 379 29 is_stmt 1              # source.c:379:29
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 380 29                        # source.c:380:29
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	.loc	0 363 37                        # source.c:363:37
	addi	a5, a5, 72
	addi	a1, a1, 64
	addi	s0, s0, -1
	addi	a2, a2, 64
	.loc	0 363 21 is_stmt 0              # source.c:363:21
	bnez	s0, .LBB0_40
# %bb.41:                               #   in Loop: Header=BB0_39 Depth=4
	.loc	0 359 68 is_stmt 1              # source.c:359:68
	addi	a1, ra, 1
	.loc	0 359 17 is_stmt 0              # source.c:359:17
	add	t2, t2, s3
	add	t3, t3, s10
	add	s1, s1, s10
	bgeu	t6, ra, .LBB0_39
# %bb.42:                               #   in Loop: Header=BB0_38 Depth=3
	.loc	0 356 58 is_stmt 1              # source.c:356:58
	addi	t5, t5, 1
	.loc	0 356 13 is_stmt 0              # source.c:356:13
	addi	a6, a6, 1152
	addi	s11, s11, 1024
	addi	t4, t4, 1024
	bne	t5, s9, .LBB0_38
# %bb.43:                               #   in Loop: Header=BB0_35 Depth=2
	.loc	0 0 13                          # source.c:0:13
	ld	a1, 192(sp)                     # 8-byte Folded Reload
	.loc	0 353 28 is_stmt 1              # source.c:353:28
	addi	a1, a1, 1
	.loc	0 353 9 is_stmt 0               # source.c:353:9
	addi	a7, a7, 2
	ld	s6, 200(sp)                     # 8-byte Folded Reload
	li	a0, 47
	bne	a1, a0, .LBB0_35
# %bb.44:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 58 5 is_stmt 1                # source.c:58:5
	addi	s6, s6, 32
	addi	s9, s9, 32
	ld	a0, 184(sp)                     # 8-byte Folded Reload
	add	a0, a0, s3
	sd	a0, 184(sp)                     # 8-byte Folded Spill
	lui	a0, 9
	ld	a6, 88(sp)                      # 8-byte Folded Reload
	add	a6, a6, a0
	ld	a4, 96(sp)                      # 8-byte Folded Reload
	addi	a4, a4, 128
	ld	a1, 120(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 128
	sd	a1, 120(sp)                     # 8-byte Folded Spill
	ld	s0, 64(sp)                      # 8-byte Folded Reload
	addi	s0, s0, 1
	ld	s1, 112(sp)                     # 8-byte Folded Reload
	addi	s1, s1, 128
	ld	a3, 104(sp)                     # 8-byte Folded Reload
	addi	a3, a3, 128
	ld	a1, 144(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 144(sp)                     # 8-byte Folded Spill
	lui	a1, 8
	ld	a2, 136(sp)                     # 8-byte Folded Reload
	add	a2, a2, a1
	sd	a2, 136(sp)                     # 8-byte Folded Spill
	ld	a2, 128(sp)                     # 8-byte Folded Reload
	add	a2, a2, a1
	sd	a2, 128(sp)                     # 8-byte Folded Spill
	ld	a2, 176(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	sd	a2, 176(sp)                     # 8-byte Folded Spill
	ld	a0, 168(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 168(sp)                     # 8-byte Folded Spill
	ld	a0, 80(sp)                      # 8-byte Folded Reload
	andi	a0, a0, 1
	ld	a2, 160(sp)                     # 8-byte Folded Reload
	add	a2, a2, a1
	sd	a2, 160(sp)                     # 8-byte Folded Spill
	sd	zero, 80(sp)                    # 8-byte Folded Spill
	ld	a2, 152(sp)                     # 8-byte Folded Reload
	bnez	a0, .LBB0_1
# %bb.45:
	.loc	0 428 9                         # source.c:428:9
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
.Lpcrel_hi17:
	auipc	a2, %pcrel_hi(Y)
.Lpcrel_hi18:
	auipc	a3, %pcrel_hi(P)
.Lpcrel_hi19:
	auipc	s1, %pcrel_hi(PoolIdx)
	li	a1, 8
	li	s4, 2
	li	s5, 1
	li	s6, 3
	li	s7, 1024
	li	t5, 64
	addi	a6, a2, %pcrel_lo(.Lpcrel_hi17)
	addi	a7, a3, %pcrel_lo(.Lpcrel_hi18)
	addi	t3, s1, %pcrel_lo(.Lpcrel_hi19)
	lui	t0, 16
	lui	t1, 4
	li	t2, 32
	li	t4, 0
.LBB0_46:                               # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_47 Depth 2
                                        #       Child Loop BB0_48 Depth 3
	.loc	0 0 9 is_stmt 0                 # source.c:0:9
	li	t6, 0
	mv	s2, t3
	mv	s3, a7
	mv	s1, a6
.LBB0_47:                               #   Parent Loop BB0_46 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_48 Depth 3
	li	a4, 0
	mv	a2, s2
	mv	a3, s3
.LBB0_48:                               #   Parent Loop BB0_46 Depth=1
                                        #     Parent Loop BB0_47 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 445 27 is_stmt 1              # source.c:445:27
	add	s0, s1, a4
	#APP
	vlse32.v	v1, (s0), a1
	#NO_APP
	.loc	0 446 27                        # source.c:446:27
	addi	a5, s0, 64
	#APP
	vlse32.v	v2, (a5), a1
	#NO_APP
	.loc	0 449 27                        # source.c:449:27
	addi	a5, s0, 4
	.loc	0 447 27                        # source.c:447:27
	#APP
	vmfle.vv	v31, v2, v1
	#NO_APP
	.loc	0 448 27                        # source.c:448:27
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v2, v1, v0
	#NO_APP
	.loc	0 449 27                        # source.c:449:27
	#APP
	vlse32.v	v4, (a5), a1
	#NO_APP
	.loc	0 450 27                        # source.c:450:27
	addi	a5, s0, 68
	#APP
	vlse32.v	v5, (a5), a1
	#NO_APP
	.loc	0 451 27                        # source.c:451:27
	#APP
	vmfle.vv	v30, v5, v4
	#NO_APP
	.loc	0 452 27                        # source.c:452:27
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v6, v5, v4, v0
	#NO_APP
	.loc	0 453 27                        # source.c:453:27
	#APP
	vmfle.vv	v29, v6, v3
	#NO_APP
	.loc	0 454 27                        # source.c:454:27
	#APP
	vmmv.m	v0, v29
	vmerge.vvm	v7, v6, v3, v0
	#NO_APP
	.loc	0 455 27                        # source.c:455:27
	#APP
	vse32.v	v7, (a3)
	#NO_APP
	.loc	0 456 27                        # source.c:456:27
	#APP
	vmfle.vv	v29, v4, v1
	#NO_APP
	.loc	0 457 27                        # source.c:457:27
	#APP
	vmand.mm	v28, v31, v29
	#NO_APP
	.loc	0 458 27                        # source.c:458:27
	#APP
	vmfle.vv	v31, v5, v1
	#NO_APP
	.loc	0 459 27                        # source.c:459:27
	#APP
	vmand.mm	v29, v28, v31
	#NO_APP
	.loc	0 460 27                        # source.c:460:27
	#APP
	vmv.v.x	v1, a0
	#NO_APP
	.loc	0 461 27                        # source.c:461:27
	#APP
	vmfle.vv	v31, v4, v2
	#NO_APP
	.loc	0 462 27                        # source.c:462:27
	#APP
	vmfle.vv	v28, v5, v2
	#NO_APP
	.loc	0 463 27                        # source.c:463:27
	#APP
	vmand.mm	v27, v31, v28
	#NO_APP
	.loc	0 464 27                        # source.c:464:27
	#APP
	vmv.v.x	v2, s4
	#NO_APP
	.loc	0 465 27                        # source.c:465:27
	#APP
	vmv.v.x	v3, s5
	#NO_APP
	.loc	0 466 27                        # source.c:466:27
	#APP
	vmv.v.x	v4, s6
	#NO_APP
	.loc	0 467 27                        # source.c:467:27
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v5, v4, v3, v0
	#NO_APP
	.loc	0 468 27                        # source.c:468:27
	#APP
	vmmv.m	v0, v27
	vmerge.vvm	v3, v5, v2, v0
	#NO_APP
	.loc	0 469 27                        # source.c:469:27
	#APP
	vmmv.m	v0, v29
	vmerge.vvm	v2, v3, v1, v0
	#NO_APP
	.loc	0 470 27                        # source.c:470:27
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	.loc	0 438 37                        # source.c:438:37
	addi	a4, a4, 128
	addi	a3, a3, 32
	addi	a2, a2, 32
	.loc	0 438 19 is_stmt 0              # source.c:438:19
	bne	a4, s7, .LBB0_48
# %bb.49:                               #   in Loop: Header=BB0_47 Depth=2
	.loc	0 435 43 is_stmt 1              # source.c:435:43
	addi	t6, t6, 1
	.loc	0 435 15 is_stmt 0              # source.c:435:15
	addi	s1, s1, 1024
	addi	s3, s3, 256
	addi	s2, s2, 256
	bne	t6, t5, .LBB0_47
# %bb.50:                               #   in Loop: Header=BB0_46 Depth=1
	.loc	0 432 36 is_stmt 1              # source.c:432:36
	addi	t4, t4, 1
	.loc	0 432 11 is_stmt 0              # source.c:432:11
	add	a6, a6, t0
	add	a7, a7, t1
	add	t3, t3, t1
	bne	t4, t2, .LBB0_46
# %bb.51:
	.loc	0 0 11                          # source.c:0:11
	li	a0, 0
.Lpcrel_hi20:
	auipc	a2, %pcrel_hi(PoolIdx+16)
.Lpcrel_hi21:
	auipc	a3, %pcrel_hi(P+16)
.Lpcrel_hi22:
	auipc	s1, %pcrel_hi(Y)
	li	a1, 8
	li	s4, 2
	li	s5, 1
	li	s6, 3
	li	s7, 1024
	li	t5, 64
	lui	a7, 4
	lui	a6, 16
	addi	t0, a2, %pcrel_lo(.Lpcrel_hi20)
	addi	t1, a3, %pcrel_lo(.Lpcrel_hi21)
	addi	t3, s1, %pcrel_lo(.Lpcrel_hi22)
	li	t2, 32
	li	t4, 0
.LBB0_52:                               # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_53 Depth 2
                                        #       Child Loop BB0_54 Depth 3
	li	t6, 0
	mv	s1, t3
	mv	s2, t1
	mv	s3, t0
.LBB0_53:                               #   Parent Loop BB0_52 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_54 Depth 3
	li	a4, 0
	mv	a2, s2
	mv	a3, s3
.LBB0_54:                               #   Parent Loop BB0_52 Depth=1
                                        #     Parent Loop BB0_53 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 445 27 is_stmt 1              # source.c:445:27
	add	s0, s1, a4
	addi	a5, s0, 32
	#APP
	vlse32.v	v1, (a5), a1
	#NO_APP
	.loc	0 446 27                        # source.c:446:27
	addi	a5, s0, 96
	#APP
	vlse32.v	v2, (a5), a1
	#NO_APP
	.loc	0 449 27                        # source.c:449:27
	addi	a5, s0, 36
	.loc	0 447 27                        # source.c:447:27
	#APP
	vmfle.vv	v31, v2, v1
	#NO_APP
	.loc	0 448 27                        # source.c:448:27
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v2, v1, v0
	#NO_APP
	.loc	0 449 27                        # source.c:449:27
	#APP
	vlse32.v	v4, (a5), a1
	#NO_APP
	.loc	0 450 27                        # source.c:450:27
	addi	a5, s0, 100
	#APP
	vlse32.v	v5, (a5), a1
	#NO_APP
	.loc	0 451 27                        # source.c:451:27
	#APP
	vmfle.vv	v30, v5, v4
	#NO_APP
	.loc	0 452 27                        # source.c:452:27
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v6, v5, v4, v0
	#NO_APP
	.loc	0 453 27                        # source.c:453:27
	#APP
	vmfle.vv	v29, v6, v3
	#NO_APP
	.loc	0 454 27                        # source.c:454:27
	#APP
	vmmv.m	v0, v29
	vmerge.vvm	v7, v6, v3, v0
	#NO_APP
	.loc	0 455 27                        # source.c:455:27
	#APP
	vse32.v	v7, (a2)
	#NO_APP
	.loc	0 456 27                        # source.c:456:27
	#APP
	vmfle.vv	v29, v4, v1
	#NO_APP
	.loc	0 457 27                        # source.c:457:27
	#APP
	vmand.mm	v28, v31, v29
	#NO_APP
	.loc	0 458 27                        # source.c:458:27
	#APP
	vmfle.vv	v31, v5, v1
	#NO_APP
	.loc	0 459 27                        # source.c:459:27
	#APP
	vmand.mm	v29, v28, v31
	#NO_APP
	.loc	0 460 27                        # source.c:460:27
	#APP
	vmv.v.x	v1, a0
	#NO_APP
	.loc	0 461 27                        # source.c:461:27
	#APP
	vmfle.vv	v31, v4, v2
	#NO_APP
	.loc	0 462 27                        # source.c:462:27
	#APP
	vmfle.vv	v28, v5, v2
	#NO_APP
	.loc	0 463 27                        # source.c:463:27
	#APP
	vmand.mm	v27, v31, v28
	#NO_APP
	.loc	0 464 27                        # source.c:464:27
	#APP
	vmv.v.x	v2, s4
	#NO_APP
	.loc	0 465 27                        # source.c:465:27
	#APP
	vmv.v.x	v3, s5
	#NO_APP
	.loc	0 466 27                        # source.c:466:27
	#APP
	vmv.v.x	v4, s6
	#NO_APP
	.loc	0 467 27                        # source.c:467:27
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v5, v4, v3, v0
	#NO_APP
	.loc	0 468 27                        # source.c:468:27
	#APP
	vmmv.m	v0, v27
	vmerge.vvm	v3, v5, v2, v0
	#NO_APP
	.loc	0 469 27                        # source.c:469:27
	#APP
	vmmv.m	v0, v29
	vmerge.vvm	v2, v3, v1, v0
	#NO_APP
	.loc	0 470 27                        # source.c:470:27
	#APP
	vse32.v	v2, (a3)
	#NO_APP
	.loc	0 438 37                        # source.c:438:37
	addi	a4, a4, 128
	addi	a3, a3, 32
	addi	a2, a2, 32
	.loc	0 438 19 is_stmt 0              # source.c:438:19
	bne	a4, s7, .LBB0_54
# %bb.55:                               #   in Loop: Header=BB0_53 Depth=2
	.loc	0 435 43 is_stmt 1              # source.c:435:43
	addi	t6, t6, 1
	.loc	0 435 15 is_stmt 0              # source.c:435:15
	addi	s3, s3, 256
	addi	s2, s2, 256
	addi	s1, s1, 1024
	bne	t6, t5, .LBB0_53
# %bb.56:                               #   in Loop: Header=BB0_52 Depth=1
	.loc	0 432 36 is_stmt 1              # source.c:432:36
	addi	t4, t4, 1
	.loc	0 432 11 is_stmt 0              # source.c:432:11
	add	t0, t0, a7
	add	t1, t1, a7
	add	t3, t3, a6
	bne	t4, t2, .LBB0_52
# %bb.57:
	.loc	0 488 1 epilogue_begin is_stmt 1 # source.c:488:1
	ld	ra, 344(sp)                     # 8-byte Folded Reload
	ld	s0, 336(sp)                     # 8-byte Folded Reload
	ld	s1, 328(sp)                     # 8-byte Folded Reload
	ld	s2, 320(sp)                     # 8-byte Folded Reload
	ld	s3, 312(sp)                     # 8-byte Folded Reload
	ld	s4, 304(sp)                     # 8-byte Folded Reload
	ld	s5, 296(sp)                     # 8-byte Folded Reload
	ld	s6, 288(sp)                     # 8-byte Folded Reload
	ld	s7, 280(sp)                     # 8-byte Folded Reload
	ld	s8, 272(sp)                     # 8-byte Folded Reload
	ld	s9, 264(sp)                     # 8-byte Folded Reload
	ld	s10, 256(sp)                    # 8-byte Folded Reload
	ld	s11, 248(sp)                    # 8-byte Folded Reload
	fld	fs0, 240(sp)                    # 8-byte Folded Reload
	fld	fs1, 232(sp)                    # 8-byte Folded Reload
	fld	fs2, 224(sp)                    # 8-byte Folded Reload
	fld	fs3, 216(sp)                    # 8-byte Folded Reload
	fld	fs4, 208(sp)                    # 8-byte Folded Reload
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
	addi	sp, sp, 352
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
	.asciz	"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/fusion/four_variants_20261116/validation_simple_placement/FLAT_H4_simple" # string offset=114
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
	.addrsig_sym Xnorm
	.addrsig_sym Y
	.addrsig_sym P
	.addrsig_sym PoolIdx
	.addrsig_sym .L_MergedGlobals
	.addrsig_sym .L_MergedGlobals.1
	.section	.debug_line,"",@progbits
.Lline_table_start0:
