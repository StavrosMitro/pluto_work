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
	.file	0 "/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/fusion/four_variants_20261116/validation_simple_placement/FLAT_H1_simple" "source.c" md5 0xc059b942309427b29d0ba2f7cd65e8b1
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
	li	s6, 0
.Lpcrel_hi0:
	.loc	0 27 0 prologue_end             # source.c:27:0
	auipc	t0, %pcrel_hi(R)
	lui	s1, 1048018
.Lpcrel_hi1:
	auipc	t1, %pcrel_hi(Y)
	lui	t3, 1047584
	lui	a7, 1047460
.Lpcrel_hi2:
	auipc	s2, %pcrel_hi(Xnorm)
.Lpcrel_hi3:
	auipc	s3, %pcrel_hi(W+16)
.Lpcrel_hi4:
	auipc	s4, %pcrel_hi(.L_MergedGlobals)
	li	s10, 1
.Lpcrel_hi5:
	auipc	s5, %pcrel_hi(bn_invstd)
.Lpcrel_hi6:
	auipc	s7, %pcrel_hi(.L_MergedGlobals.1)
.Lpcrel_hi7:
	auipc	s8, %pcrel_hi(P)
.Lpcrel_hi8:
	auipc	s9, %pcrel_hi(PoolIdx)
	lui	a3, 20
	fmv.w.x	fs0, zero
.Lpcrel_hi9:
	auipc	s11, %pcrel_hi(I)
	lui	a2, 41
	lui	a4, 18
	lui	t5, 233472
	lui	t6, 260096
	addi	a6, t0, %pcrel_lo(.Lpcrel_hi0)
	addi	a1, t1, %pcrel_lo(.Lpcrel_hi1)
	addiw	t0, a7, 76
	addiw	ra, a7, 72
	addi	t4, s2, %pcrel_lo(.Lpcrel_hi2)
	addiw	t2, t3, 68
	addiw	a0, t3, 64
	addiw	a7, t3, 4
	addi	a5, s3, %pcrel_lo(.Lpcrel_hi3)
	sd	a5, 192(sp)                     # 8-byte Folded Spill
	addi	s3, s4, %pcrel_lo(.Lpcrel_hi4)
	addi	t1, s5, %pcrel_lo(.Lpcrel_hi5)
	addi	s2, s7, %pcrel_lo(.Lpcrel_hi6)
	addi	s5, s8, %pcrel_lo(.Lpcrel_hi7)
	addi	a5, s9, %pcrel_lo(.Lpcrel_hi8)
	addiw	a3, a3, 1536
	sd	a3, 344(sp)                     # 8-byte Folded Spill
	addi	a3, s11, %pcrel_lo(.Lpcrel_hi9)
	sd	a3, 8(sp)                       # 8-byte Folded Spill
	addiw	s0, a2, -1024
	fmv.w.x	fs1, t5
	fmv.w.x	fs2, t6
	add	t5, a6, s1
	add	t3, t3, a1
	sd	t3, 184(sp)                     # 8-byte Folded Spill
	add	t0, t0, a6
	sd	t0, 176(sp)                     # 8-byte Folded Spill
	add	ra, ra, a6
	sd	ra, 168(sp)                     # 8-byte Folded Spill
	add	a2, t4, t2
	sd	a2, 160(sp)                     # 8-byte Folded Spill
	sd	t4, 64(sp)                      # 8-byte Folded Spill
	add	t4, t4, a0
	sd	t4, 152(sp)                     # 8-byte Folded Spill
	add	t2, t2, a1
	sd	t2, 144(sp)                     # 8-byte Folded Spill
	add	a0, a0, a1
	sd	a0, 136(sp)                     # 8-byte Folded Spill
	sd	a1, 72(sp)                      # 8-byte Folded Spill
	add	a1, a1, a7
	sd	a1, 128(sp)                     # 8-byte Folded Spill
	li	s7, 8
	li	a2, 0
	li	a3, 0
	li	a0, 32
	sd	a0, 336(sp)                     # 8-byte Folded Spill
	li	s4, 0
	addi	a0, s3, 1280
	sd	a0, 56(sp)                      # 8-byte Folded Spill
	addi	s1, s3, 768
	sd	a6, 80(sp)                      # 8-byte Folded Spill
	addi	a0, a6, 76
	sd	a0, 112(sp)                     # 8-byte Folded Spill
	sd	s3, 328(sp)                     # 8-byte Folded Spill
	addi	a0, s3, 256
	sd	a0, 0(sp)                       # 8-byte Folded Spill
	sd	s2, 16(sp)                      # 8-byte Folded Spill
	sd	t1, 24(sp)                      # 8-byte Folded Spill
	li	a1, 1
	sd	zero, 408(sp)                   # 8-byte Folded Spill
	sd	s0, 120(sp)                     # 8-byte Folded Spill
	j	.LBB0_2
.LBB0_1:                                #   in Loop: Header=BB0_2 Depth=1
	ld	s4, 240(sp)                     # 8-byte Folded Reload
.Ltmp0:
	.loc	0 62 5                          # source.c:62:5
	addi	s4, s4, 32
	ld	a0, 336(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 336(sp)                     # 8-byte Folded Spill
	ld	a0, 192(sp)                     # 8-byte Folded Reload
	add	a0, a0, a4
	sd	a0, 192(sp)                     # 8-byte Folded Spill
	ld	t5, 48(sp)                      # 8-byte Folded Reload
	lui	a1, 9
	add	t5, t5, a1
	ld	t1, 200(sp)                     # 8-byte Folded Reload
	addi	t1, t1, 128
	ld	a0, 56(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 56(sp)                      # 8-byte Folded Spill
	ld	a3, 40(sp)                      # 8-byte Folded Reload
	addi	a3, a3, 1
	ld	s2, 208(sp)                     # 8-byte Folded Reload
	addi	s2, s2, 128
	ld	s1, 216(sp)                     # 8-byte Folded Reload
	addi	s1, s1, 128
	ld	a0, 80(sp)                      # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 80(sp)                      # 8-byte Folded Spill
	ld	a0, 64(sp)                      # 8-byte Folded Reload
	lui	s0, 8
	add	a0, a0, s0
	sd	a0, 64(sp)                      # 8-byte Folded Spill
	ld	a0, 72(sp)                      # 8-byte Folded Reload
	add	a0, a0, s0
	sd	a0, 72(sp)                      # 8-byte Folded Spill
	ld	s5, 104(sp)                     # 8-byte Folded Reload
	lui	a0, 2
	add	s5, s5, a0
	ld	a2, 88(sp)                      # 8-byte Folded Reload
	add	a2, a2, s0
	ld	a5, 96(sp)                      # 8-byte Folded Reload
	add	a5, a5, a0
	ld	a0, 112(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 112(sp)                     # 8-byte Folded Spill
	ld	a0, 176(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 176(sp)                     # 8-byte Folded Spill
	ld	a0, 168(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 168(sp)                     # 8-byte Folded Spill
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	add	a0, a0, s0
	sd	a0, 160(sp)                     # 8-byte Folded Spill
	ld	a0, 152(sp)                     # 8-byte Folded Reload
	add	a0, a0, s0
	sd	a0, 152(sp)                     # 8-byte Folded Spill
	ld	a0, 144(sp)                     # 8-byte Folded Reload
	add	a0, a0, s0
	sd	a0, 144(sp)                     # 8-byte Folded Spill
	ld	a0, 136(sp)                     # 8-byte Folded Reload
	add	a0, a0, s0
	sd	a0, 136(sp)                     # 8-byte Folded Spill
	ld	a0, 184(sp)                     # 8-byte Folded Reload
	add	a0, a0, s0
	sd	a0, 184(sp)                     # 8-byte Folded Spill
	ld	a0, 32(sp)                      # 8-byte Folded Reload
	andi	a0, a0, 1
	ld	a1, 128(sp)                     # 8-byte Folded Reload
	add	a1, a1, s0
	sd	a1, 128(sp)                     # 8-byte Folded Spill
	li	a1, 0
	ld	s6, 408(sp)                     # 8-byte Folded Reload
	li	s10, 1
	ld	s0, 120(sp)                     # 8-byte Folded Reload
	beqz	a0, .LBB0_54
.LBB0_2:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_3 Depth 2
                                        #       Child Loop BB0_4 Depth 3
                                        #         Child Loop BB0_5 Depth 4
                                        #           Child Loop BB0_6 Depth 5
                                        #             Child Loop BB0_7 Depth 6
                                        #     Child Loop BB0_14 Depth 2
                                        #       Child Loop BB0_22 Depth 3
                                        #         Child Loop BB0_24 Depth 4
                                        #           Child Loop BB0_25 Depth 5
                                        #     Child Loop BB0_28 Depth 2
                                        #     Child Loop BB0_32 Depth 2
                                        #       Child Loop BB0_33 Depth 3
                                        #     Child Loop BB0_37 Depth 2
                                        #       Child Loop BB0_39 Depth 3
                                        #       Child Loop BB0_41 Depth 3
                                        #     Child Loop BB0_44 Depth 2
                                        #       Child Loop BB0_48 Depth 3
                                        #         Child Loop BB0_50 Depth 4
                                        #           Child Loop BB0_52 Depth 5
	.loc	0 0 5 is_stmt 0                 # source.c:0:5
	sd	a1, 32(sp)                      # 8-byte Folded Spill
	sd	t1, 200(sp)                     # 8-byte Folded Spill
	sd	s2, 208(sp)                     # 8-byte Folded Spill
	sd	s1, 216(sp)                     # 8-byte Folded Spill
	sd	a2, 88(sp)                      # 8-byte Folded Spill
	sd	t5, 48(sp)                      # 8-byte Folded Spill
	sd	a5, 96(sp)                      # 8-byte Folded Spill
	sd	s5, 104(sp)                     # 8-byte Folded Spill
	li	t3, 0
	li	t5, 0
	li	t4, 0
	sd	a3, 40(sp)                      # 8-byte Folded Spill
	.loc	0 68 13 is_stmt 1               # source.c:68:13
	slli	a0, a3, 7
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 75 59                         # source.c:75:59
	slli	t2, s4, 2
	.loc	0 68 13                         # source.c:68:13
	addi	a0, a0, 128
	.loc	0 74 17                         # source.c:74:17
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	ld	a1, 328(sp)                     # 8-byte Folded Reload
	.loc	0 75 59                         # source.c:75:59
	add	a5, a1, t2
	addi	t1, t2, 64
	ld	a3, 0(sp)                       # 8-byte Folded Reload
	sd	t2, 400(sp)                     # 8-byte Folded Spill
	.loc	0 93 59                         # source.c:93:59
	add	t2, t2, a3
	ld	a2, 16(sp)                      # 8-byte Folded Reload
	.loc	0 68 13                         # source.c:68:13
	add	a2, a2, a0
	sd	a2, 384(sp)                     # 8-byte Folded Spill
	sd	a5, 376(sp)                     # 8-byte Folded Spill
	.loc	0 75 17                         # source.c:75:17
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	.loc	0 75 59 is_stmt 0               # source.c:75:59
	add	a1, a1, t1
	.loc	0 74 17 is_stmt 1               # source.c:74:17
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	sd	a1, 360(sp)                     # 8-byte Folded Spill
	.loc	0 75 17                         # source.c:75:17
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	.loc	0 86 13                         # source.c:86:13
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 92 17                         # source.c:92:17
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	.loc	0 93 17                         # source.c:93:17
	#APP
	vse32.v	v1, (t2)
	#NO_APP
	.loc	0 92 17                         # source.c:92:17
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	.loc	0 93 59                         # source.c:93:59
	add	a3, a3, t1
	sd	a3, 368(sp)                     # 8-byte Folded Spill
	.loc	0 93 17 is_stmt 0               # source.c:93:17
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	.loc	0 103 11 is_stmt 1              # source.c:103:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	ld	a1, 24(sp)                      # 8-byte Folded Reload
	.loc	0 68 13                         # source.c:68:13
	add	a0, a0, a1
	sd	a0, 392(sp)                     # 8-byte Folded Spill
	.loc	0 69 44                         # source.c:69:44
	addi	a0, s4, 16
	sd	a0, 352(sp)                     # 8-byte Folded Spill
	ld	t0, 8(sp)                       # 8-byte Folded Reload
	li	s8, 2
	li	s2, 32
	ld	a3, 344(sp)                     # 8-byte Folded Reload
	sd	s4, 240(sp)                     # 8-byte Folded Spill
.LBB0_3:                                #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_4 Depth 3
                                        #         Child Loop BB0_5 Depth 4
                                        #           Child Loop BB0_6 Depth 5
                                        #             Child Loop BB0_7 Depth 6
	.loc	0 107 13                        # source.c:107:13
	mul	s9, t3, s0
	add	s9, s9, a3
	ld	t1, 192(sp)                     # 8-byte Folded Reload
.LBB0_4:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_3 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_5 Depth 4
                                        #           Child Loop BB0_6 Depth 5
                                        #             Child Loop BB0_7 Depth 6
	.loc	0 0 13 is_stmt 0                # source.c:0:13
	li	s3, 0
	slli	a1, s4, 2
	ld	a0, 328(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	li	a0, 1152
	mul	a6, s4, a0
	mv	t6, t0
	mv	s5, t5
.LBB0_5:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_3 Depth=2
                                        #       Parent Loop BB0_4 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_6 Depth 5
                                        #             Child Loop BB0_7 Depth 6
	li	s1, 0
	li	a2, 0
	.loc	0 118 21 is_stmt 1              # source.c:118:21
	mul	s0, s3, a3
	add	s0, s0, s9
	mul	a3, s5, a4
	mv	ra, t6
.LBB0_6:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_3 Depth=2
                                        #       Parent Loop BB0_4 Depth=3
                                        #         Parent Loop BB0_5 Depth=4
                                        # =>        This Loop Header: Depth=5
                                        #             Child Loop BB0_7 Depth 6
	.loc	0 120 63                        # source.c:120:63
	flw	fa5, 512(a1)
	mv	a7, a2
	slli	a2, s1, 6
	add	a2, a2, s0
	.loc	0 120 23 is_stmt 0              # source.c:120:23
	#APP
	vfmv.v.f	v0, fa5
	#NO_APP
.Lpcrel_hi10:
	.loc	0 120 63                        # source.c:120:63
	auipc	a4, %pcrel_hi(I)
	addi	a4, a4, %pcrel_lo(.Lpcrel_hi10)
	add	a4, a4, a2
	mv	a2, t1
	mv	a5, ra
.LBB0_7:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_3 Depth=2
                                        #       Parent Loop BB0_4 Depth=3
                                        #         Parent Loop BB0_5 Depth=4
                                        #           Parent Loop BB0_6 Depth=5
                                        # =>          This Inner Loop Header: Depth=6
	.loc	0 123 25 is_stmt 1              # source.c:123:25
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	.loc	0 124 70                        # source.c:124:70
	flw	fa5, -16(a2)
	.loc	0 125 25                        # source.c:125:25
	addi	a0, a5, 72
	.loc	0 124 25                        # source.c:124:25
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	.loc	0 125 25                        # source.c:125:25
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	.loc	0 126 76                        # source.c:126:76
	flw	fa5, 64(a5)
	.loc	0 126 25 is_stmt 0              # source.c:126:25
	#APP
	vfslide1down.vf	v1, v1, fa5
	#NO_APP
	.loc	0 127 70 is_stmt 1              # source.c:127:70
	flw	fa5, -12(a2)
	.loc	0 127 25 is_stmt 0              # source.c:127:25
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	.loc	0 128 76 is_stmt 1              # source.c:128:76
	flw	fa5, 68(a5)
	.loc	0 128 25 is_stmt 0              # source.c:128:25
	#APP
	vfslide1down.vf	v1, v1, fa5
	#NO_APP
	.loc	0 129 70 is_stmt 1              # source.c:129:70
	flw	fa5, -8(a2)
	.loc	0 129 25 is_stmt 0              # source.c:129:25
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	.loc	0 130 70 is_stmt 1              # source.c:130:70
	flw	fa5, -4(a2)
	.loc	0 130 25 is_stmt 0              # source.c:130:25
	#APP
	vfmacc.vf	v0, fa5, v2
	#NO_APP
	.loc	0 131 25 is_stmt 1              # source.c:131:25
	addi	a0, a5, 144
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 132 76                        # source.c:132:76
	flw	fa5, 136(a5)
	.loc	0 132 25 is_stmt 0              # source.c:132:25
	#APP
	vfslide1down.vf	v2, v2, fa5
	#NO_APP
	.loc	0 133 70 is_stmt 1              # source.c:133:70
	flw	fa5, 0(a2)
	.loc	0 133 25 is_stmt 0              # source.c:133:25
	#APP
	vfmacc.vf	v0, fa5, v2
	#NO_APP
	.loc	0 134 76 is_stmt 1              # source.c:134:76
	flw	fa5, 140(a5)
	.loc	0 134 25 is_stmt 0              # source.c:134:25
	#APP
	vfslide1down.vf	v2, v2, fa5
	#NO_APP
	.loc	0 135 70 is_stmt 1              # source.c:135:70
	flw	fa5, 4(a2)
	.loc	0 135 25 is_stmt 0              # source.c:135:25
	#APP
	vfmacc.vf	v0, fa5, v2
	#NO_APP
	.loc	0 136 70 is_stmt 1              # source.c:136:70
	flw	fa5, 8(a2)
	.loc	0 136 25 is_stmt 0              # source.c:136:25
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	.loc	0 137 76 is_stmt 1              # source.c:137:76
	flw	fa5, 208(a5)
	.loc	0 137 25 is_stmt 0              # source.c:137:25
	#APP
	vfslide1down.vf	v1, v1, fa5
	#NO_APP
	.loc	0 138 70 is_stmt 1              # source.c:138:70
	flw	fa5, 12(a2)
	.loc	0 138 25 is_stmt 0              # source.c:138:25
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	.loc	0 139 76 is_stmt 1              # source.c:139:76
	flw	fa5, 212(a5)
	.loc	0 139 25 is_stmt 0              # source.c:139:25
	#APP
	vfslide1down.vf	v1, v1, fa5
	#NO_APP
	.loc	0 140 70 is_stmt 1              # source.c:140:70
	flw	fa5, 16(a2)
	.loc	0 140 25 is_stmt 0              # source.c:140:25
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	.loc	0 121 39 is_stmt 1              # source.c:121:39
	addi	a5, a5, 1304
	addi	a2, a2, 36
	.loc	0 121 23 is_stmt 0              # source.c:121:23
	bne	a5, a4, .LBB0_7
# %bb.8:                                #   in Loop: Header=BB0_6 Depth=5
.Lpcrel_hi11:
	.loc	0 143 65 is_stmt 1              # source.c:143:65
	auipc	a0, %pcrel_hi(O)
	slli	a2, a7, 2
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi11)
	add	a4, a6, a2
	add	a0, a0, a3
	add	a0, a0, a4
.Lpcrel_hi12:
	.loc	0 145 65                        # source.c:145:65
	auipc	a4, %pcrel_hi(R)
	addi	s11, a4, %pcrel_lo(.Lpcrel_hi12)
	.loc	0 143 23                        # source.c:143:23
	#APP
	vse32.v	v0, (a0)
	#NO_APP
	.loc	0 145 65                        # source.c:145:65
	add	a4, s11, a3
	add	a4, a4, a6
	.loc	0 144 23                        # source.c:144:23
	#APP
	vfmax.vf	v0, v0, fs0
	#NO_APP
	.loc	0 145 65                        # source.c:145:65
	add	a2, a2, a4
	.loc	0 145 23 is_stmt 0              # source.c:145:23
	#APP
	vse32.v	v0, (a2)
	#NO_APP
	.loc	0 118 72 is_stmt 1              # source.c:118:72
	addi	a2, a7, 16
	.loc	0 118 21 is_stmt 0              # source.c:118:21
	addi	ra, ra, 64
	addi	s1, s1, 1
	li	a0, 257
	bltu	a7, a0, .LBB0_6
# %bb.9:                                #   in Loop: Header=BB0_5 Depth=4
	.loc	0 155 61 is_stmt 1              # source.c:155:61
	flw	fa5, 256(a1)
	.loc	0 160 67                        # source.c:160:67
	addi	a0, a4, 72
	.loc	0 155 21                        # source.c:155:21
	#APP
	vfmv.s.f	v0, fa5
	#NO_APP
	.loc	0 160 25                        # source.c:160:25
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 161 25                        # source.c:161:25
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 160 25                        # source.c:160:25
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 160 67 is_stmt 0              # source.c:160:67
	addi	a0, a4, 144
	.loc	0 161 25 is_stmt 1              # source.c:161:25
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 160 25                        # source.c:160:25
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 160 67 is_stmt 0              # source.c:160:67
	addi	a0, a4, 216
	.loc	0 161 25 is_stmt 1              # source.c:161:25
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 160 25                        # source.c:160:25
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 160 67 is_stmt 0              # source.c:160:67
	addi	a0, a4, 288
	.loc	0 161 25 is_stmt 1              # source.c:161:25
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 160 25                        # source.c:160:25
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 160 67 is_stmt 0              # source.c:160:67
	addi	a0, a4, 360
	.loc	0 161 25 is_stmt 1              # source.c:161:25
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 160 25                        # source.c:160:25
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 160 67 is_stmt 0              # source.c:160:67
	addi	a0, a4, 432
	.loc	0 161 25 is_stmt 1              # source.c:161:25
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 160 25                        # source.c:160:25
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 160 67 is_stmt 0              # source.c:160:67
	addi	a0, a4, 504
	.loc	0 161 25 is_stmt 1              # source.c:161:25
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 160 25                        # source.c:160:25
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 160 67 is_stmt 0              # source.c:160:67
	addi	a0, a4, 576
	.loc	0 161 25 is_stmt 1              # source.c:161:25
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 160 25                        # source.c:160:25
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 160 67 is_stmt 0              # source.c:160:67
	addi	a0, a4, 648
	.loc	0 161 25 is_stmt 1              # source.c:161:25
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 160 25                        # source.c:160:25
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 160 67 is_stmt 0              # source.c:160:67
	addi	a0, a4, 720
	.loc	0 161 25 is_stmt 1              # source.c:161:25
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 160 25                        # source.c:160:25
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 160 67 is_stmt 0              # source.c:160:67
	addi	a0, a4, 792
	.loc	0 161 25 is_stmt 1              # source.c:161:25
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 160 25                        # source.c:160:25
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 160 67 is_stmt 0              # source.c:160:67
	addi	a0, a4, 864
	.loc	0 161 25 is_stmt 1              # source.c:161:25
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 160 25                        # source.c:160:25
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 160 67 is_stmt 0              # source.c:160:67
	addi	a0, a4, 936
	.loc	0 161 25 is_stmt 1              # source.c:161:25
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 160 25                        # source.c:160:25
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 160 67 is_stmt 0              # source.c:160:67
	addi	a0, a4, 1008
	addi	a2, a4, 1080
	.loc	0 161 25 is_stmt 1              # source.c:161:25
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 160 25                        # source.c:160:25
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 161 25                        # source.c:161:25
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 160 25                        # source.c:160:25
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 161 25                        # source.c:161:25
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 166 21                        # source.c:166:21
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	.loc	0 110 59                        # source.c:110:59
	addi	s5, s5, 1
	ld	a3, 344(sp)                     # 8-byte Folded Reload
	.loc	0 110 17 is_stmt 0              # source.c:110:17
	add	t6, t6, a3
	.loc	0 166 21 is_stmt 1              # source.c:166:21
	fsw	fa5, 256(a1)
	.loc	0 110 17                        # source.c:110:17
	addi	s3, s3, 1
	lui	a4, 18
	bne	s5, s8, .LBB0_5
# %bb.10:                               #   in Loop: Header=BB0_4 Depth=3
	.loc	0 107 58                        # source.c:107:58
	addi	s4, s4, 1
	.loc	0 107 13 is_stmt 0              # source.c:107:13
	addi	a0, t1, 2047
	addi	t1, a0, 257
	ld	a0, 336(sp)                     # 8-byte Folded Reload
	bne	s4, a0, .LBB0_4
# %bb.11:                               #   in Loop: Header=BB0_3 Depth=2
	.loc	0 104 28 is_stmt 1              # source.c:104:28
	addiw	t4, t4, 1
	.loc	0 104 9 is_stmt 0               # source.c:104:9
	addi	t5, t5, 2
	addi	s8, s8, 2
	ld	s0, 120(sp)                     # 8-byte Folded Reload
	add	t0, t0, s0
	addi	t3, t3, 1
	li	a0, 16
	ld	s4, 240(sp)                     # 8-byte Folded Reload
	bne	t4, a0, .LBB0_3
# %bb.12:                               #   in Loop: Header=BB0_2 Depth=1
	.loc	0 181 13 is_stmt 1              # source.c:181:13
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	ld	a2, 328(sp)                     # 8-byte Folded Reload
	.loc	0 190 59                        # source.c:190:59
	addi	a0, a2, 768
	ld	s9, 352(sp)                     # 8-byte Folded Reload
	slli	s9, s9, 2
.Lpcrel_hi13:
	auipc	a1, %pcrel_hi(.LCPI0_0)
	.loc	0 208 59                        # source.c:208:59
	addi	a2, a2, 1024
	.loc	0 187 17                        # source.c:187:17
	#APP
	vle32.v	v1, (t2)
	#NO_APP
.Lpcrel_hi14:
	auipc	a3, %pcrel_hi(.LCPI0_1)
	flw	fs4, %pcrel_lo(.Lpcrel_hi13)(a1)
	ld	a5, 400(sp)                     # 8-byte Folded Reload
	.loc	0 190 59                        # source.c:190:59
	add	a1, a0, a5
	add	a0, a0, s9
	flw	fs3, %pcrel_lo(.Lpcrel_hi14)(a3)
	.loc	0 208 59                        # source.c:208:59
	add	a3, a2, a5
	.loc	0 188 17                        # source.c:188:17
	#APP
	vfmv.v.f	v2, fs1
	#NO_APP
	.loc	0 189 17                        # source.c:189:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 190 17                        # source.c:190:17
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	ld	a5, 368(sp)                     # 8-byte Folded Reload
	.loc	0 187 17                        # source.c:187:17
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	.loc	0 188 17                        # source.c:188:17
	#APP
	vfmv.v.f	v2, fs1
	#NO_APP
	.loc	0 189 17                        # source.c:189:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 190 17                        # source.c:190:17
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	.loc	0 201 13                        # source.c:201:13
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 207 17                        # source.c:207:17
	#APP
	vfmv.v.f	v1, fs4
	#NO_APP
	.loc	0 208 17                        # source.c:208:17
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	.loc	0 209 17                        # source.c:209:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 210 17                        # source.c:210:17
	#APP
	vfmv.v.f	v1, fs3
	#NO_APP
	.loc	0 211 17                        # source.c:211:17
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	.loc	0 212 17                        # source.c:212:17
	#APP
	vfmul.vv	v4, v1, v2
	#NO_APP
	.loc	0 213 17                        # source.c:213:17
	#APP
	vfadd.vv	v1, v3, v4
	#NO_APP
	.loc	0 214 17                        # source.c:214:17
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	.loc	0 207 17                        # source.c:207:17
	#APP
	vfmv.v.f	v1, fs4
	#NO_APP
	.loc	0 208 59                        # source.c:208:59
	add	a2, a2, s9
	.loc	0 208 17 is_stmt 0              # source.c:208:17
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	.loc	0 209 17 is_stmt 1              # source.c:209:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 210 17                        # source.c:210:17
	#APP
	vfmv.v.f	v1, fs3
	#NO_APP
	.loc	0 211 17                        # source.c:211:17
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	.loc	0 212 17                        # source.c:212:17
	#APP
	vfmul.vv	v4, v1, v2
	#NO_APP
	.loc	0 213 17                        # source.c:213:17
	#APP
	vfadd.vv	v1, v3, v4
	#NO_APP
	.loc	0 214 17                        # source.c:214:17
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	.loc	0 224 11                        # source.c:224:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a6, 15
	li	a7, 30
	ld	t3, 48(sp)                      # 8-byte Folded Reload
	li	s5, 2
	li	s8, 3
	ld	t4, 216(sp)                     # 8-byte Folded Reload
	ld	s3, 200(sp)                     # 8-byte Folded Reload
	j	.LBB0_14
.LBB0_13:                               #   in Loop: Header=BB0_14 Depth=2
	.loc	0 225 28                        # source.c:225:28
	addiw	a6, a6, 1
	.loc	0 225 9 is_stmt 0               # source.c:225:9
	addi	a7, a7, 2
	beq	a6, s2, .LBB0_27
.LBB0_14:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_22 Depth 3
                                        #         Child Loop BB0_24 Depth 4
                                        #           Child Loop BB0_25 Depth 5
	.loc	0 0 9                           # source.c:0:9
	li	a0, 31
	mv	t0, a7
	bltu	a0, a7, .LBB0_16
# %bb.15:                               #   in Loop: Header=BB0_14 Depth=2
	li	t0, 31
.LBB0_16:                               #   in Loop: Header=BB0_14 Depth=2
	slliw	a1, a6, 1
	mv	t1, a1
	bltu	a0, a1, .LBB0_18
# %bb.17:                               #   in Loop: Header=BB0_14 Depth=2
	li	t1, 31
.LBB0_18:                               #   in Loop: Header=BB0_14 Depth=2
	addi	s1, a1, 1
	li	a0, 62
	bltu	s1, a0, .LBB0_20
# %bb.19:                               #   in Loop: Header=BB0_14 Depth=2
	li	s1, 62
.LBB0_20:                               #   in Loop: Header=BB0_14 Depth=2
	mul	a3, t0, a4
	add	t2, t3, a3
	mv	a3, s4
	j	.LBB0_22
.LBB0_21:                               #   in Loop: Header=BB0_22 Depth=3
	.loc	0 228 58 is_stmt 1              # source.c:228:58
	addi	a3, a3, 1
	.loc	0 228 13 is_stmt 0              # source.c:228:13
	addi	t2, t2, 1152
	ld	a0, 336(sp)                     # 8-byte Folded Reload
	beq	a3, a0, .LBB0_13
.LBB0_22:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_14 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_24 Depth 4
                                        #           Child Loop BB0_25 Depth 5
	.loc	0 231 17 is_stmt 1              # source.c:231:17
	bltu	s1, t1, .LBB0_21
# %bb.23:                               #   in Loop: Header=BB0_22 Depth=3
	.loc	0 0 17 is_stmt 0                # source.c:0:17
	slli	s0, a3, 2
	ld	a0, 328(sp)                     # 8-byte Folded Reload
	add	s0, s0, a0
	.loc	0 238 59 is_stmt 1              # source.c:238:59
	flw	fa5, 0(s0)
	mv	a0, t2
	mv	a2, t0
.LBB0_24:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_14 Depth=2
                                        #       Parent Loop BB0_22 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_25 Depth 5
	.loc	0 238 19                        # source.c:238:19
	#APP
	vfmv.s.f	v0, fa5
	#NO_APP
	mv	a1, a2
	li	a2, 16
	mv	a5, a0
.LBB0_25:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_14 Depth=2
                                        #       Parent Loop BB0_22 Depth=3
                                        #         Parent Loop BB0_24 Depth=4
                                        # =>        This Inner Loop Header: Depth=5
	.loc	0 243 23                        # source.c:243:23
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	.loc	0 244 67                        # source.c:244:67
	flw	fa5, 768(s0)
	.loc	0 244 23 is_stmt 0              # source.c:244:23
	#APP
	vfsub.vf	v3, v1, fa5
	#NO_APP
	.loc	0 245 23 is_stmt 1              # source.c:245:23
	#APP
	vfmul.vv	v3, v3, v3
	#NO_APP
	.loc	0 246 23                        # source.c:246:23
	#APP
	vfredosum.vs	v0, v3, v0
	#NO_APP
	.loc	0 239 35                        # source.c:239:35
	addi	a2, a2, -1
	addi	a5, a5, 72
	.loc	0 239 19 is_stmt 0              # source.c:239:19
	bnez	a2, .LBB0_25
# %bb.26:                               #   in Loop: Header=BB0_24 Depth=4
	.loc	0 251 19 is_stmt 1              # source.c:251:19
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	.loc	0 231 75                        # source.c:231:75
	addi	a2, a1, 1
	.loc	0 251 19                        # source.c:251:19
	fsw	fa5, 0(s0)
	.loc	0 231 17                        # source.c:231:17
	add	a0, a0, a4
	bltu	a1, s1, .LBB0_24
	j	.LBB0_21
.LBB0_27:                               #   in Loop: Header=BB0_2 Depth=1
	.loc	0 265 13                        # source.c:265:13
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	ld	a0, 328(sp)                     # 8-byte Folded Reload
	.loc	0 274 59                        # source.c:274:59
	addi	a0, a0, 1280
	ld	a1, 376(sp)                     # 8-byte Folded Reload
	.loc	0 271 17                        # source.c:271:17
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 400(sp)                     # 8-byte Folded Reload
	.loc	0 274 59                        # source.c:274:59
	add	a1, a1, a0
	.loc	0 272 17                        # source.c:272:17
	#APP
	vfmv.v.f	v2, fs1
	#NO_APP
	.loc	0 273 17                        # source.c:273:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	sd	a1, 368(sp)                     # 8-byte Folded Spill
	.loc	0 274 17                        # source.c:274:17
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	ld	a1, 360(sp)                     # 8-byte Folded Reload
	.loc	0 271 17                        # source.c:271:17
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 272 17                        # source.c:272:17
	#APP
	vfmv.v.f	v2, fs1
	#NO_APP
	.loc	0 273 17                        # source.c:273:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 274 59                        # source.c:274:59
	add	a0, a0, s9
	sd	a0, 376(sp)                     # 8-byte Folded Spill
	.loc	0 274 17 is_stmt 0              # source.c:274:17
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	ld	s4, 56(sp)                      # 8-byte Folded Reload
	mv	s0, s3
	ld	s2, 208(sp)                     # 8-byte Folded Reload
	ld	s1, 384(sp)                     # 8-byte Folded Reload
	ld	a1, 392(sp)                     # 8-byte Folded Reload
.LBB0_28:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	.loc	0 283 41 is_stmt 1              # source.c:283:41
	flw	fa5, 0(s4)
.Lpcrel_hi15:
	auipc	a0, %pcrel_hi(.LCPI0_2)
	fld	fa4, %pcrel_lo(.Lpcrel_hi15)(a0)
	fcvt.d.s	fa5, fa5
	.loc	0 283 52 is_stmt 0              # source.c:283:52
	fadd.d	fa5, fa5, fa4
	.loc	0 283 41                        # source.c:283:41
	fcvt.s.d	fa5, fa5
	.loc	0 283 35                        # source.c:283:35
	fsqrt.s	fa0, fa5
	.loc	0 283 33                        # source.c:283:33
	feq.s	a0, fa0, fa0
	beqz	a0, .LBB0_30
.LBB0_29:                               #   in Loop: Header=BB0_28 Depth=2
	fdiv.s	fa5, fs2, fa0
	.loc	0 283 26                        # source.c:283:26
	fsw	fa5, 0(s0)
	.loc	0 281 29 is_stmt 1              # source.c:281:29
	addi	s0, s0, 4
	addi	s4, s4, 4
	.loc	0 281 7 is_stmt 0               # source.c:281:7
	bne	s0, a1, .LBB0_28
	j	.LBB0_31
.LBB0_30:                               #   in Loop: Header=BB0_28 Depth=2
	.loc	0 283 33 is_stmt 1              # source.c:283:33
	fmv.s	fa0, fa5
	call	sqrtf
.Ltmp1:
	.loc	0 0 33 is_stmt 0                # source.c:0:33
	ld	a1, 392(sp)                     # 8-byte Folded Reload
	ld	t4, 216(sp)                     # 8-byte Folded Reload
	lui	a4, 18
	j	.LBB0_29
.LBB0_31:                               #   in Loop: Header=BB0_2 Depth=1
	sd	s9, 392(sp)                     # 8-byte Folded Spill
	li	a6, 0
	.loc	0 289 11 is_stmt 1              # source.c:289:11
	#APP
	vsetivli	zero, 2, e32, m1, ta, ma
	#NO_APP
	ld	a7, 72(sp)                      # 8-byte Folded Reload
	ld	t0, 64(sp)                      # 8-byte Folded Reload
	ld	t1, 80(sp)                      # 8-byte Folded Reload
	li	s9, 128
.LBB0_32:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_33 Depth 3
	.loc	0 0 11 is_stmt 0                # source.c:0:11
	mv	a2, a7
	mv	a5, t0
	mv	a3, t1
	mv	s0, t4
	mv	a0, s3
	mv	a1, s2
.LBB0_33:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_32 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 300 21 is_stmt 1              # source.c:300:21
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 301 69                        # source.c:301:69
	flw	fa5, 0(s0)
	.loc	0 301 21 is_stmt 0              # source.c:301:21
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 302 21 is_stmt 1              # source.c:302:21
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 303 69                        # source.c:303:69
	flw	fa5, 0(a0)
	.loc	0 293 35                        # source.c:293:35
	addi	a0, a0, 4
	.loc	0 303 21                        # source.c:303:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 304 21                        # source.c:304:21
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 305 21                        # source.c:305:21
	#APP
	vse32.v	v2, (a5)
	#NO_APP
	.loc	0 306 69                        # source.c:306:69
	flw	fa5, 768(s0)
	.loc	0 293 35                        # source.c:293:35
	addi	s0, s0, 4
	.loc	0 306 21                        # source.c:306:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 307 21                        # source.c:307:21
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 308 69                        # source.c:308:69
	flw	fa5, 0(a1)
	.loc	0 293 35                        # source.c:293:35
	addi	a1, a1, 4
	.loc	0 308 21                        # source.c:308:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 309 21                        # source.c:309:21
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 310 21                        # source.c:310:21
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	.loc	0 293 35                        # source.c:293:35
	addi	a3, a3, 1152
	addi	a5, a5, 1024
	addi	a2, a2, 1024
	.loc	0 293 13 is_stmt 0              # source.c:293:13
	bne	a1, s1, .LBB0_33
# %bb.34:                               #   in Loop: Header=BB0_32 Depth=2
	.loc	0 290 27 is_stmt 1              # source.c:290:27
	addi	a6, a6, 1
	.loc	0 290 9 is_stmt 0               # source.c:290:9
	addi	t1, t1, 8
	addi	t0, t0, 8
	addi	a7, a7, 8
	bne	a6, s7, .LBB0_32
# %bb.35:                               #   in Loop: Header=BB0_2 Depth=1
	.loc	0 0 9                           # source.c:0:9
	li	t2, 0
	ld	a6, 112(sp)                     # 8-byte Folded Reload
	ld	a7, 96(sp)                      # 8-byte Folded Reload
	ld	t0, 88(sp)                      # 8-byte Folded Reload
	ld	t1, 104(sp)                     # 8-byte Folded Reload
	j	.LBB0_37
.LBB0_36:                               #   in Loop: Header=BB0_37 Depth=2
	.loc	0 321 31 is_stmt 1              # source.c:321:31
	addi	t2, t2, 1
	.loc	0 321 7 is_stmt 0               # source.c:321:7
	addi	t1, t1, 32
	addi	t0, t0, 128
	addi	a7, a7, 32
	addi	a6, a6, 144
	beq	t2, s7, .LBB0_42
.LBB0_37:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_39 Depth 3
                                        #       Child Loop BB0_41 Depth 3
	.loc	0 323 16 is_stmt 1              # source.c:323:16
	beqz	t2, .LBB0_40
# %bb.38:                               #   in Loop: Header=BB0_37 Depth=2
	.loc	0 0 16 is_stmt 0                # source.c:0:16
	li	s2, 0
	mv	a1, a6
	mv	t4, a7
	mv	t6, t0
	mv	t5, t1
	ld	s3, 216(sp)                     # 8-byte Folded Reload
	ld	ra, 208(sp)                     # 8-byte Folded Reload
	ld	s4, 200(sp)                     # 8-byte Folded Reload
.LBB0_39:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_37 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 327 40 is_stmt 1              # source.c:327:40
	flw	fa5, -76(a1)
	.loc	0 327 66 is_stmt 0              # source.c:327:66
	add	a5, s3, s2
	.loc	0 327 81                        # source.c:327:81
	add	s0, s4, s2
.Lpcrel_hi16:
	.loc	0 327 37                        # source.c:327:37
	auipc	a3, %pcrel_hi(Xnorm)
	.loc	0 328 78 is_stmt 1              # source.c:328:78
	add	s1, ra, s2
.Lpcrel_hi17:
	.loc	0 328 33 is_stmt 0              # source.c:328:33
	auipc	a2, %pcrel_hi(Y)
	.loc	0 335 19 is_stmt 1              # source.c:335:19
	addi	a0, a1, -72
	.loc	0 327 66                        # source.c:327:66
	flw	fa4, 0(a5)
	.loc	0 327 81 is_stmt 0              # source.c:327:81
	flw	fa3, 0(s0)
	.loc	0 327 37                        # source.c:327:37
	addi	a3, a3, %pcrel_lo(.Lpcrel_hi16)
	.loc	0 328 36 is_stmt 1              # source.c:328:36
	flw	fa2, 768(a5)
	.loc	0 327 64                        # source.c:327:64
	fsub.s	fa5, fa5, fa4
	.loc	0 328 78                        # source.c:328:78
	flw	fa4, 0(s1)
	.loc	0 328 33 is_stmt 0              # source.c:328:33
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi17)
	.loc	0 327 37 is_stmt 1              # source.c:327:37
	add	a3, a3, t6
	.loc	0 328 33                        # source.c:328:33
	add	a2, a2, t6
	.loc	0 327 79                        # source.c:327:79
	fmul.s	fa5, fa5, fa3
	.loc	0 327 37 is_stmt 0              # source.c:327:37
	fsw	fa5, 0(a3)
	.loc	0 328 49 is_stmt 1              # source.c:328:49
	fmul.s	fa5, fa5, fa2
	.loc	0 328 76 is_stmt 0              # source.c:328:76
	fadd.s	fa5, fa5, fa4
	.loc	0 328 33                        # source.c:328:33
	fsw	fa5, 0(a2)
	.loc	0 333 17 is_stmt 1              # source.c:333:17
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	.loc	0 335 19                        # source.c:335:19
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 336 67                        # source.c:336:67
	flw	fa5, 0(a5)
	.loc	0 336 19 is_stmt 0              # source.c:336:19
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 337 19 is_stmt 1              # source.c:337:19
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 338 67                        # source.c:338:67
	flw	fa5, 0(s0)
	.loc	0 340 19                        # source.c:340:19
	addi	a0, a3, 4
	.loc	0 338 19                        # source.c:338:19
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 339 19                        # source.c:339:19
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 340 19                        # source.c:340:19
	#APP
	vse32.v	v2, (a0)
	#NO_APP
	.loc	0 341 67                        # source.c:341:67
	flw	fa5, 768(a5)
	.loc	0 341 19 is_stmt 0              # source.c:341:19
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 342 19 is_stmt 1              # source.c:342:19
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 343 67                        # source.c:343:67
	flw	fa5, 0(s1)
	.loc	0 345 19                        # source.c:345:19
	addi	t3, a2, 4
	.loc	0 343 19                        # source.c:343:19
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 344 19                        # source.c:344:19
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 345 19                        # source.c:345:19
	#APP
	vse32.v	v2, (t3)
	#NO_APP
	.loc	0 350 46                        # source.c:350:46
	flw	fa5, -4(a1)
	.loc	0 350 78 is_stmt 0              # source.c:350:78
	flw	fa4, 0(a5)
	.loc	0 350 93                        # source.c:350:93
	flw	fa3, 0(s0)
	.loc	0 351 42 is_stmt 1              # source.c:351:42
	flw	fa2, 768(a5)
	.loc	0 350 76                        # source.c:350:76
	fsub.s	fa5, fa5, fa4
	.loc	0 351 90                        # source.c:351:90
	flw	fa4, 0(s1)
	.loc	0 350 91                        # source.c:350:91
	fmul.s	fa5, fa5, fa3
	.loc	0 350 43 is_stmt 0              # source.c:350:43
	fsw	fa5, 64(a3)
	.loc	0 351 55 is_stmt 1              # source.c:351:55
	fmul.s	fa5, fa5, fa2
	.loc	0 351 88 is_stmt 0              # source.c:351:88
	fadd.s	fa5, fa5, fa4
	.loc	0 351 39                        # source.c:351:39
	fsw	fa5, 64(a2)
	.loc	0 357 19 is_stmt 1              # source.c:357:19
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 358 67                        # source.c:358:67
	flw	fa5, 0(a5)
	.loc	0 358 19 is_stmt 0              # source.c:358:19
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 359 19 is_stmt 1              # source.c:359:19
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 360 67                        # source.c:360:67
	flw	fa5, 0(s0)
	.loc	0 362 19                        # source.c:362:19
	addi	a0, a3, 68
	.loc	0 360 19                        # source.c:360:19
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 361 19                        # source.c:361:19
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 362 19                        # source.c:362:19
	#APP
	vse32.v	v2, (a0)
	#NO_APP
	.loc	0 363 67                        # source.c:363:67
	flw	fa5, 768(a5)
	.loc	0 363 19 is_stmt 0              # source.c:363:19
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 364 19 is_stmt 1              # source.c:364:19
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 365 67                        # source.c:365:67
	flw	fa5, 0(s1)
	.loc	0 325 33                        # source.c:325:33
	addi	s2, s2, 4
	.loc	0 351 39                        # source.c:351:39
	addi	a0, a2, 64
	.loc	0 367 19                        # source.c:367:19
	addi	a3, a2, 68
	.loc	0 365 19                        # source.c:365:19
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 366 19                        # source.c:366:19
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 367 19                        # source.c:367:19
	#APP
	vse32.v	v2, (a3)
	#NO_APP
	.loc	0 373 19                        # source.c:373:19
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	.loc	0 375 21                        # source.c:375:21
	#APP
	vlse32.v	v1, (a2), s7
	#NO_APP
	.loc	0 376 21                        # source.c:376:21
	#APP
	vlse32.v	v2, (a0), s7
	#NO_APP
	.loc	0 377 21                        # source.c:377:21
	#APP
	vmfle.vv	v31, v2, v1
	#NO_APP
	.loc	0 378 21                        # source.c:378:21
	#APP
	vlse32.v	v3, (t3), s7
	#NO_APP
	.loc	0 379 21                        # source.c:379:21
	#APP
	vmfle.vv	v30, v3, v1
	#NO_APP
	.loc	0 380 21                        # source.c:380:21
	#APP
	vmand.mm	v29, v31, v30
	#NO_APP
	.loc	0 381 21                        # source.c:381:21
	#APP
	vlse32.v	v4, (a3), s7
	#NO_APP
	.loc	0 382 21                        # source.c:382:21
	#APP
	vmfle.vv	v31, v4, v1
	#NO_APP
	.loc	0 383 21                        # source.c:383:21
	#APP
	vmand.mm	v30, v29, v31
	#NO_APP
	.loc	0 384 21                        # source.c:384:21
	#APP
	vmv.v.x	v1, s6
	#NO_APP
	.loc	0 385 21                        # source.c:385:21
	#APP
	vmfle.vv	v31, v3, v2
	#NO_APP
	.loc	0 386 21                        # source.c:386:21
	#APP
	vmfle.vv	v29, v4, v2
	#NO_APP
	.loc	0 387 21                        # source.c:387:21
	#APP
	vmand.mm	v28, v31, v29
	#NO_APP
	.loc	0 388 21                        # source.c:388:21
	#APP
	vmv.v.x	v2, s5
	#NO_APP
	.loc	0 389 21                        # source.c:389:21
	#APP
	vmfle.vv	v31, v4, v3
	#NO_APP
	.loc	0 390 21                        # source.c:390:21
	#APP
	vmv.v.x	v3, s10
	#NO_APP
	.loc	0 391 21                        # source.c:391:21
	#APP
	vmv.v.x	v4, s8
	#NO_APP
	.loc	0 392 21                        # source.c:392:21
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v5, v4, v3, v0
	#NO_APP
	.loc	0 393 21                        # source.c:393:21
	#APP
	vmmv.m	v0, v28
	vmerge.vvm	v3, v5, v2, v0
	#NO_APP
	.loc	0 394 21                        # source.c:394:21
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v2, v3, v1, v0
	#NO_APP
	.loc	0 395 21                        # source.c:395:21
	#APP
	vse32.v	v2, (t4)
	#NO_APP
	.loc	0 404 21                        # source.c:404:21
	#APP
	vlse32.v	v1, (a2), s7
	#NO_APP
	.loc	0 405 21                        # source.c:405:21
	#APP
	vlse32.v	v2, (a0), s7
	#NO_APP
	.loc	0 406 21                        # source.c:406:21
	#APP
	vmfle.vv	v31, v2, v1
	#NO_APP
	.loc	0 407 21                        # source.c:407:21
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v2, v1, v0
	#NO_APP
	.loc	0 408 21                        # source.c:408:21
	#APP
	vlse32.v	v1, (t3), s7
	#NO_APP
	.loc	0 409 21                        # source.c:409:21
	#APP
	vlse32.v	v2, (a3), s7
	#NO_APP
	.loc	0 410 21                        # source.c:410:21
	#APP
	vmfle.vv	v31, v2, v1
	#NO_APP
	.loc	0 411 21                        # source.c:411:21
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v4, v2, v1, v0
	#NO_APP
	.loc	0 412 21                        # source.c:412:21
	#APP
	vmfle.vv	v31, v4, v3
	#NO_APP
	.loc	0 413 21                        # source.c:413:21
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v1, v4, v3, v0
	#NO_APP
	.loc	0 414 21                        # source.c:414:21
	#APP
	vse32.v	v1, (t5)
	#NO_APP
	.loc	0 325 33                        # source.c:325:33
	addi	t5, t5, 256
	addi	t6, t6, 1024
	addi	t4, t4, 256
	addi	a1, a1, 1152
	.loc	0 325 11 is_stmt 0              # source.c:325:11
	bne	s2, s9, .LBB0_39
	j	.LBB0_36
.LBB0_40:                               #   in Loop: Header=BB0_37 Depth=2
	.loc	0 0 11                          # source.c:0:11
	li	s1, 0
	ld	a1, 112(sp)                     # 8-byte Folded Reload
	ld	a3, 88(sp)                      # 8-byte Folded Reload
	ld	t3, 96(sp)                      # 8-byte Folded Reload
	ld	t4, 104(sp)                     # 8-byte Folded Reload
	ld	t6, 216(sp)                     # 8-byte Folded Reload
	ld	s2, 208(sp)                     # 8-byte Folded Reload
	ld	s3, 200(sp)                     # 8-byte Folded Reload
.LBB0_41:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_37 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 428 35 is_stmt 1              # source.c:428:35
	flw	fa5, -4(a1)
	.loc	0 428 54 is_stmt 0              # source.c:428:54
	add	a0, t6, s1
	flw	fa4, 0(a0)
	.loc	0 428 69                        # source.c:428:69
	add	s0, s3, s1
	flw	fa3, 0(s0)
	.loc	0 428 52                        # source.c:428:52
	fsub.s	fa5, fa5, fa4
.Lpcrel_hi18:
	.loc	0 428 32                        # source.c:428:32
	auipc	a5, %pcrel_hi(Xnorm)
	.loc	0 429 68 is_stmt 1              # source.c:429:68
	add	t5, s2, s1
	.loc	0 428 67                        # source.c:428:67
	fmul.s	fa5, fa5, fa3
	.loc	0 429 31                        # source.c:429:31
	flw	fa4, 768(a0)
	.loc	0 428 32                        # source.c:428:32
	addi	a5, a5, %pcrel_lo(.Lpcrel_hi18)
	add	a2, a5, a3
	fsw	fa5, 64(a2)
	.loc	0 429 44                        # source.c:429:44
	fmul.s	fa5, fa5, fa4
	.loc	0 429 68 is_stmt 0              # source.c:429:68
	flw	fa4, 0(t5)
.Lpcrel_hi19:
	.loc	0 429 13                        # source.c:429:13
	auipc	a5, %pcrel_hi(Y)
	addi	a5, a5, %pcrel_lo(.Lpcrel_hi19)
	add	a5, a5, a3
	.loc	0 429 66                        # source.c:429:66
	fadd.s	fa5, fa5, fa4
	.loc	0 429 28                        # source.c:429:28
	fsw	fa5, 64(a5)
	.loc	0 434 17 is_stmt 1              # source.c:434:17
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	.loc	0 436 19                        # source.c:436:19
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 437 67                        # source.c:437:67
	flw	fa5, 0(a0)
	.loc	0 437 19 is_stmt 0              # source.c:437:19
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 438 19 is_stmt 1              # source.c:438:19
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 439 67                        # source.c:439:67
	flw	fa5, 0(s0)
	.loc	0 441 19                        # source.c:441:19
	addi	a2, a2, 68
	.loc	0 439 19                        # source.c:439:19
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 440 19                        # source.c:440:19
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 441 19                        # source.c:441:19
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	.loc	0 442 67                        # source.c:442:67
	flw	fa5, 768(a0)
	.loc	0 442 19 is_stmt 0              # source.c:442:19
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 443 19 is_stmt 1              # source.c:443:19
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 444 67                        # source.c:444:67
	flw	fa5, 0(t5)
	.loc	0 429 28                        # source.c:429:28
	addi	a0, a5, 64
	.loc	0 446 19                        # source.c:446:19
	addi	a2, a5, 68
	.loc	0 457 21                        # source.c:457:21
	addi	s0, a5, 4
	.loc	0 444 19                        # source.c:444:19
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 445 19                        # source.c:445:19
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 446 19                        # source.c:446:19
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	.loc	0 452 19                        # source.c:452:19
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	.loc	0 454 21                        # source.c:454:21
	#APP
	vlse32.v	v1, (a5), s7
	#NO_APP
	.loc	0 455 21                        # source.c:455:21
	#APP
	vlse32.v	v2, (a0), s7
	#NO_APP
	.loc	0 456 21                        # source.c:456:21
	#APP
	vmfle.vv	v31, v2, v1
	#NO_APP
	.loc	0 457 21                        # source.c:457:21
	#APP
	vlse32.v	v3, (s0), s7
	#NO_APP
	.loc	0 458 21                        # source.c:458:21
	#APP
	vmfle.vv	v30, v3, v1
	#NO_APP
	.loc	0 459 21                        # source.c:459:21
	#APP
	vmand.mm	v29, v31, v30
	#NO_APP
	.loc	0 460 21                        # source.c:460:21
	#APP
	vlse32.v	v4, (a2), s7
	#NO_APP
	.loc	0 461 21                        # source.c:461:21
	#APP
	vmfle.vv	v31, v4, v1
	#NO_APP
	.loc	0 462 21                        # source.c:462:21
	#APP
	vmand.mm	v30, v29, v31
	#NO_APP
	.loc	0 463 21                        # source.c:463:21
	#APP
	vmv.v.x	v1, s6
	#NO_APP
	.loc	0 464 21                        # source.c:464:21
	#APP
	vmfle.vv	v31, v3, v2
	#NO_APP
	.loc	0 465 21                        # source.c:465:21
	#APP
	vmfle.vv	v29, v4, v2
	#NO_APP
	.loc	0 466 21                        # source.c:466:21
	#APP
	vmand.mm	v28, v31, v29
	#NO_APP
	.loc	0 467 21                        # source.c:467:21
	#APP
	vmv.v.x	v2, s5
	#NO_APP
	.loc	0 468 21                        # source.c:468:21
	#APP
	vmfle.vv	v31, v4, v3
	#NO_APP
	.loc	0 469 21                        # source.c:469:21
	#APP
	vmv.v.x	v3, s10
	#NO_APP
	.loc	0 470 21                        # source.c:470:21
	#APP
	vmv.v.x	v4, s8
	#NO_APP
	.loc	0 471 21                        # source.c:471:21
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v5, v4, v3, v0
	#NO_APP
	.loc	0 472 21                        # source.c:472:21
	#APP
	vmmv.m	v0, v28
	vmerge.vvm	v3, v5, v2, v0
	#NO_APP
	.loc	0 473 21                        # source.c:473:21
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v2, v3, v1, v0
	#NO_APP
	.loc	0 474 21                        # source.c:474:21
	#APP
	vse32.v	v2, (t3)
	#NO_APP
	.loc	0 483 21                        # source.c:483:21
	#APP
	vlse32.v	v1, (a5), s7
	#NO_APP
	.loc	0 484 21                        # source.c:484:21
	#APP
	vlse32.v	v2, (a0), s7
	#NO_APP
	.loc	0 485 21                        # source.c:485:21
	#APP
	vmfle.vv	v31, v2, v1
	#NO_APP
	.loc	0 486 21                        # source.c:486:21
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v2, v1, v0
	#NO_APP
	.loc	0 487 21                        # source.c:487:21
	#APP
	vlse32.v	v1, (s0), s7
	#NO_APP
	.loc	0 488 21                        # source.c:488:21
	#APP
	vlse32.v	v2, (a2), s7
	#NO_APP
	.loc	0 489 21                        # source.c:489:21
	#APP
	vmfle.vv	v31, v2, v1
	#NO_APP
	.loc	0 490 21                        # source.c:490:21
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v4, v2, v1, v0
	#NO_APP
	.loc	0 491 21                        # source.c:491:21
	#APP
	vmfle.vv	v31, v4, v3
	#NO_APP
	.loc	0 492 21                        # source.c:492:21
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v1, v4, v3, v0
	#NO_APP
	.loc	0 493 21                        # source.c:493:21
	#APP
	vse32.v	v1, (t4)
	#NO_APP
	.loc	0 426 33                        # source.c:426:33
	addi	t4, t4, 256
	addi	t3, t3, 256
	addi	a3, a3, 1024
	addi	s1, s1, 4
	addi	a1, a1, 1152
	bne	s1, s9, .LBB0_41
	j	.LBB0_36
.LBB0_42:                               #   in Loop: Header=BB0_2 Depth=1
	.loc	0 509 13                        # source.c:509:13
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
.Lpcrel_hi20:
	.loc	0 516 59                        # source.c:516:59
	auipc	a0, %pcrel_hi(.L_MergedGlobals.1)
.Lpcrel_hi21:
	auipc	a1, %pcrel_hi(.LCPI0_3)
	.loc	0 515 17                        # source.c:515:17
	#APP
	vfmv.v.f	v1, fs4
	#NO_APP
	.loc	0 516 59                        # source.c:516:59
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi20)
	flw	fa5, %pcrel_lo(.Lpcrel_hi21)(a1)
	sd	a0, 248(sp)                     # 8-byte Folded Spill
	addi	a0, a0, 256
	ld	a1, 400(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	.loc	0 516 17 is_stmt 0              # source.c:516:17
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	.loc	0 517 17 is_stmt 1              # source.c:517:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 518 17                        # source.c:518:17
	#APP
	vfmv.v.f	v1, fs3
	#NO_APP
	ld	a2, 368(sp)                     # 8-byte Folded Reload
	.loc	0 519 17                        # source.c:519:17
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	.loc	0 520 17                        # source.c:520:17
	#APP
	vfmv.v.f	v4, fa5
	#NO_APP
	.loc	0 521 17                        # source.c:521:17
	#APP
	vfmul.vv	v5, v2, v4
	#NO_APP
	.loc	0 522 17                        # source.c:522:17
	#APP
	vfmul.vv	v2, v1, v5
	#NO_APP
	.loc	0 523 17                        # source.c:523:17
	#APP
	vfadd.vv	v1, v3, v2
	#NO_APP
	.loc	0 524 17                        # source.c:524:17
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	.loc	0 515 17                        # source.c:515:17
	#APP
	vfmv.v.f	v1, fs4
	#NO_APP
	ld	a1, 392(sp)                     # 8-byte Folded Reload
	.loc	0 516 59                        # source.c:516:59
	add	a0, a0, a1
	.loc	0 516 17 is_stmt 0              # source.c:516:17
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	.loc	0 517 17 is_stmt 1              # source.c:517:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 518 17                        # source.c:518:17
	#APP
	vfmv.v.f	v1, fs3
	#NO_APP
	ld	a1, 376(sp)                     # 8-byte Folded Reload
	.loc	0 519 17                        # source.c:519:17
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	.loc	0 520 17                        # source.c:520:17
	#APP
	vfmv.v.f	v4, fa5
	#NO_APP
	.loc	0 521 17                        # source.c:521:17
	#APP
	vfmul.vv	v5, v2, v4
	#NO_APP
	.loc	0 522 17                        # source.c:522:17
	#APP
	vfmul.vv	v2, v1, v5
	#NO_APP
	.loc	0 523 17                        # source.c:523:17
	#APP
	vfadd.vv	v1, v3, v2
	#NO_APP
	.loc	0 524 17                        # source.c:524:17
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	li	a1, 62
	li	s0, 31
	j	.LBB0_44
.LBB0_43:                               #   in Loop: Header=BB0_44 Depth=2
	.loc	0 0 17 is_stmt 0                # source.c:0:17
	ld	s0, 224(sp)                     # 8-byte Folded Reload
	.loc	0 531 33 is_stmt 1              # source.c:531:33
	addi	s0, s0, 1
	ld	a1, 232(sp)                     # 8-byte Folded Reload
	.loc	0 531 7 is_stmt 0               # source.c:531:7
	addi	a1, a1, 2
	li	a0, 47
	beq	s0, a0, .LBB0_1
.LBB0_44:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_48 Depth 3
                                        #         Child Loop BB0_50 Depth 4
                                        #           Child Loop BB0_52 Depth 5
	.loc	0 0 7                           # source.c:0:7
	li	a0, 63
	mv	a5, a1
	ld	s10, 240(sp)                    # 8-byte Folded Reload
	sd	a1, 232(sp)                     # 8-byte Folded Spill
	bltu	a0, a1, .LBB0_46
# %bb.45:                               #   in Loop: Header=BB0_44 Depth=2
	li	a5, 63
.LBB0_46:                               #   in Loop: Header=BB0_44 Depth=2
	mul	a0, a5, a4
	slli	a1, a5, 16
	ld	a2, 176(sp)                     # 8-byte Folded Reload
	add	s8, a2, a0
	ld	a2, 168(sp)                     # 8-byte Folded Reload
	add	s4, a2, a0
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	add	s9, a0, a1
	ld	a0, 152(sp)                     # 8-byte Folded Reload
	add	t5, a0, a1
	ld	a0, 144(sp)                     # 8-byte Folded Reload
	add	t6, a0, a1
	ld	a0, 136(sp)                     # 8-byte Folded Reload
	add	a3, a0, a1
	ld	a0, 184(sp)                     # 8-byte Folded Reload
	add	s6, a0, a1
	ld	a0, 128(sp)                     # 8-byte Folded Reload
	add	a7, a0, a1
	sd	s0, 224(sp)                     # 8-byte Folded Spill
	slli	s0, s0, 1
	sd	s0, 352(sp)                     # 8-byte Folded Spill
	sd	a5, 256(sp)                     # 8-byte Folded Spill
	j	.LBB0_48
.LBB0_47:                               #   in Loop: Header=BB0_48 Depth=3
	.loc	0 533 54 is_stmt 1              # source.c:533:54
	addi	s10, s10, 1
	ld	s8, 320(sp)                     # 8-byte Folded Reload
	.loc	0 533 9 is_stmt 0               # source.c:533:9
	addi	s8, s8, 1152
	ld	s4, 312(sp)                     # 8-byte Folded Reload
	addi	s4, s4, 1152
	ld	s9, 304(sp)                     # 8-byte Folded Reload
	addi	s9, s9, 1024
	ld	t5, 296(sp)                     # 8-byte Folded Reload
	addi	t5, t5, 1024
	ld	t6, 288(sp)                     # 8-byte Folded Reload
	addi	t6, t6, 1024
	ld	a3, 280(sp)                     # 8-byte Folded Reload
	addi	a3, a3, 1024
	ld	s6, 272(sp)                     # 8-byte Folded Reload
	addi	s6, s6, 1024
	ld	a7, 264(sp)                     # 8-byte Folded Reload
	addi	a7, a7, 1024
	ld	a0, 336(sp)                     # 8-byte Folded Reload
	ld	a5, 256(sp)                     # 8-byte Folded Reload
	beq	s10, a0, .LBB0_43
.LBB0_48:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_44 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_50 Depth 4
                                        #           Child Loop BB0_52 Depth 5
	.loc	0 0 9                           # source.c:0:9
	slli	a1, s10, 2
.Lpcrel_hi22:
	auipc	a0, %pcrel_hi(bn_invstd)
	addi	s0, a0, %pcrel_lo(.Lpcrel_hi22)
	ld	a0, 328(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	s0, 368(sp)                     # 8-byte Folded Spill
	add	s0, s0, a1
	sd	s0, 360(sp)                     # 8-byte Folded Spill
	ld	a6, 248(sp)                     # 8-byte Folded Reload
	sd	a1, 376(sp)                     # 8-byte Folded Spill
	add	a6, a6, a1
	sd	a7, 264(sp)                     # 8-byte Folded Spill
	sd	s6, 272(sp)                     # 8-byte Folded Spill
	sd	a3, 280(sp)                     # 8-byte Folded Spill
	sd	t6, 288(sp)                     # 8-byte Folded Spill
	sd	t5, 296(sp)                     # 8-byte Folded Spill
	sd	s9, 304(sp)                     # 8-byte Folded Spill
	sd	s4, 312(sp)                     # 8-byte Folded Spill
	sd	s8, 320(sp)                     # 8-byte Folded Spill
	j	.LBB0_50
.LBB0_49:                               #   in Loop: Header=BB0_50 Depth=4
	ld	a2, 384(sp)                     # 8-byte Folded Reload
	.loc	0 535 62 is_stmt 1              # source.c:535:62
	addi	a5, a2, 1
	lui	a4, 18
	ld	s8, 392(sp)                     # 8-byte Folded Reload
	.loc	0 535 11 is_stmt 0              # source.c:535:11
	add	s8, s8, a4
	ld	s4, 400(sp)                     # 8-byte Folded Reload
	add	s4, s4, a4
	lui	a1, 16
	add	s9, s9, a1
	add	t5, t5, a1
	add	t6, t6, a1
	add	a3, a3, a1
	add	s6, s6, a1
	add	a7, a7, a1
	ld	a1, 352(sp)                     # 8-byte Folded Reload
	bltu	a1, a2, .LBB0_47
.LBB0_50:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_44 Depth=2
                                        #       Parent Loop BB0_48 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_52 Depth 5
	.loc	0 0 11                          # source.c:0:11
	li	t2, 0
	ld	a1, 360(sp)                     # 8-byte Folded Reload
	.loc	0 537 38 is_stmt 1              # source.c:537:38
	flw	fa5, 0(a1)
	sd	a5, 384(sp)                     # 8-byte Folded Spill
	.loc	0 537 26 is_stmt 0              # source.c:537:26
	addi	s2, a5, -62
	ld	t1, 376(sp)                     # 8-byte Folded Reload
	ld	a1, 368(sp)                     # 8-byte Folded Reload
	.loc	0 537 13                        # source.c:537:13
	add	t1, t1, a1
	.loc	0 544 61 is_stmt 1              # source.c:544:61
	li	a1, 1152
	mul	a5, s10, a1
	.loc	0 537 13                        # source.c:537:13
	slli	s0, s2, 8
	.loc	0 544 61                        # source.c:544:61
	mul	s1, s2, a4
	add	a5, a5, s11
	.loc	0 537 13                        # source.c:537:13
	add	t1, t1, s0
	.loc	0 544 61                        # source.c:544:61
	add	a5, a5, s1
	.loc	0 537 36                        # source.c:537:36
	fsw	fa5, 0(t1)
	.loc	0 542 17                        # source.c:542:17
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 544 19                        # source.c:544:19
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	.loc	0 545 67                        # source.c:545:67
	flw	fa5, 768(a0)
.Lpcrel_hi23:
	.loc	0 549 61                        # source.c:549:61
	auipc	a5, %pcrel_hi(Xnorm)
	slli	s0, s10, 10
	slli	s1, s2, 16
	.loc	0 545 19                        # source.c:545:19
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 546 19                        # source.c:546:19
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 547 67                        # source.c:547:67
	flw	fa5, 0(t1)
	.loc	0 549 61                        # source.c:549:61
	addi	a5, a5, %pcrel_lo(.Lpcrel_hi23)
	add	a5, a5, s0
	add	a5, a5, s1
	.loc	0 547 19                        # source.c:547:19
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 548 19                        # source.c:548:19
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 549 19                        # source.c:549:19
	#APP
	vse32.v	v2, (a5)
	#NO_APP
	.loc	0 550 67                        # source.c:550:67
	flw	fa5, 1536(a0)
	.loc	0 550 19 is_stmt 0              # source.c:550:19
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 551 19 is_stmt 1              # source.c:551:19
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 552 67                        # source.c:552:67
	flw	fa5, 0(a6)
.Lpcrel_hi24:
	.loc	0 554 61                        # source.c:554:61
	auipc	a5, %pcrel_hi(Y)
	addi	a5, a5, %pcrel_lo(.Lpcrel_hi24)
	add	a5, a5, s0
	.loc	0 552 19                        # source.c:552:19
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 553 19                        # source.c:553:19
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 554 61                        # source.c:554:61
	add	a5, a5, s1
	.loc	0 554 19 is_stmt 0              # source.c:554:19
	#APP
	vse32.v	v2, (a5)
	#NO_APP
	li	s3, 1
	sd	s4, 400(sp)                     # 8-byte Folded Spill
	sd	s8, 392(sp)                     # 8-byte Folded Spill
	j	.LBB0_52
.LBB0_51:                               #   in Loop: Header=BB0_52 Depth=5
	.loc	0 559 29 is_stmt 1              # source.c:559:29
	addi	s8, s8, 72
	addi	s4, s4, 72
	addi	t2, t2, 64
	.loc	0 581 28                        # source.c:581:28
	addi	s3, s3, 1
	.loc	0 559 13                        # source.c:559:13
	li	a1, 960
	beq	t2, a1, .LBB0_49
.LBB0_52:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_44 Depth=2
                                        #       Parent Loop BB0_48 Depth=3
                                        #         Parent Loop BB0_50 Depth=4
                                        # =>        This Inner Loop Header: Depth=5
	.loc	0 561 44                        # source.c:561:44
	flw	fa5, 0(s4)
	.loc	0 561 70 is_stmt 0              # source.c:561:70
	flw	fa4, 768(a0)
	.loc	0 561 85                        # source.c:561:85
	flw	fa3, 0(t1)
	.loc	0 561 41                        # source.c:561:41
	add	a5, t5, t2
	.loc	0 561 68                        # source.c:561:68
	fsub.s	fa5, fa5, fa4
	.loc	0 562 40 is_stmt 1              # source.c:562:40
	flw	fa4, 1536(a0)
	.loc	0 561 83                        # source.c:561:83
	fmul.s	fa5, fa5, fa3
	.loc	0 562 84                        # source.c:562:84
	flw	fa3, 0(a6)
	.loc	0 561 41                        # source.c:561:41
	fsw	fa5, 0(a5)
	.loc	0 562 53                        # source.c:562:53
	fmul.s	fa5, fa5, fa4
	.loc	0 562 37 is_stmt 0              # source.c:562:37
	add	ra, a3, t2
	.loc	0 562 82                        # source.c:562:82
	fadd.s	fa5, fa5, fa3
	.loc	0 562 37                        # source.c:562:37
	fsw	fa5, 0(ra)
	.loc	0 567 19 is_stmt 1              # source.c:567:19
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	.loc	0 569 21                        # source.c:569:21
	#APP
	vle32.v	v1, (s8)
	#NO_APP
	.loc	0 570 69                        # source.c:570:69
	flw	fa5, 768(a0)
	.loc	0 570 21 is_stmt 0              # source.c:570:21
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 571 21 is_stmt 1              # source.c:571:21
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 572 69                        # source.c:572:69
	flw	fa5, 0(t1)
	.loc	0 574 21                        # source.c:574:21
	add	a5, s9, t2
	.loc	0 572 21                        # source.c:572:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 573 21                        # source.c:573:21
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 574 21                        # source.c:574:21
	#APP
	vse32.v	v2, (a5)
	#NO_APP
	.loc	0 575 69                        # source.c:575:69
	flw	fa5, 1536(a0)
	.loc	0 575 21 is_stmt 0              # source.c:575:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 576 21 is_stmt 1              # source.c:576:21
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 577 69                        # source.c:577:69
	flw	fa5, 0(a6)
	.loc	0 577 21 is_stmt 0              # source.c:577:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 578 21 is_stmt 1              # source.c:578:21
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 579 21                        # source.c:579:21
	add	s1, t6, t2
	#APP
	vse32.v	v2, (s1)
	#NO_APP
	.loc	0 581 38                        # source.c:581:38
	andi	a5, s3, 1
	beqz	a5, .LBB0_51
# %bb.53:                               #   in Loop: Header=BB0_52 Depth=5
	.loc	0 587 23                        # source.c:587:23
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	.loc	0 589 72                        # source.c:589:72
	slli	a2, s3, 4
	.loc	0 589 25 is_stmt 0              # source.c:589:25
	add	s0, s6, t2
	.loc	0 592 25 is_stmt 1              # source.c:592:25
	add	a5, a7, t2
	li	t0, 1
	slli	a1, t0, 36
	.loc	0 609 67                        # source.c:609:67
	slli	t4, s2, 14
.Lpcrel_hi25:
	auipc	t3, %pcrel_hi(PoolIdx)
	addi	a2, a2, -16
	addi	a1, a1, -32
	and	s5, a2, a1
.Lpcrel_hi26:
	.loc	0 632 67                        # source.c:632:67
	auipc	a1, %pcrel_hi(P)
	.loc	0 609 67                        # source.c:609:67
	addi	a2, t3, %pcrel_lo(.Lpcrel_hi25)
	.loc	0 632 67                        # source.c:632:67
	addi	a1, a1, %pcrel_lo(.Lpcrel_hi26)
	.loc	0 609 67                        # source.c:609:67
	add	a2, a2, t4
	.loc	0 632 67                        # source.c:632:67
	add	a1, a1, t4
	.loc	0 609 67                        # source.c:609:67
	slli	a4, s10, 8
	.loc	0 589 25                        # source.c:589:25
	#APP
	vlse32.v	v1, (s0), s7
	#NO_APP
	.loc	0 590 25                        # source.c:590:25
	#APP
	vlse32.v	v2, (ra), s7
	#NO_APP
	.loc	0 591 25                        # source.c:591:25
	#APP
	vmfle.vv	v31, v2, v1
	#NO_APP
	.loc	0 609 67                        # source.c:609:67
	add	a2, a2, a4
	.loc	0 632 67                        # source.c:632:67
	add	a1, a1, a4
	.loc	0 592 25                        # source.c:592:25
	#APP
	vlse32.v	v3, (a5), s7
	#NO_APP
	.loc	0 609 67                        # source.c:609:67
	add	a2, a2, s5
	.loc	0 593 25                        # source.c:593:25
	#APP
	vmfle.vv	v30, v3, v1
	#NO_APP
	.loc	0 594 25                        # source.c:594:25
	#APP
	vmand.mm	v29, v31, v30
	#NO_APP
	.loc	0 595 25                        # source.c:595:25
	#APP
	vlse32.v	v4, (s1), s7
	#NO_APP
	.loc	0 596 25                        # source.c:596:25
	#APP
	vmfle.vv	v31, v4, v1
	#NO_APP
	.loc	0 597 25                        # source.c:597:25
	#APP
	vmand.mm	v30, v29, v31
	#NO_APP
	ld	a4, 408(sp)                     # 8-byte Folded Reload
	.loc	0 598 25                        # source.c:598:25
	#APP
	vmv.v.x	v1, a4
	#NO_APP
	.loc	0 599 25                        # source.c:599:25
	#APP
	vmfle.vv	v31, v3, v2
	#NO_APP
	.loc	0 600 25                        # source.c:600:25
	#APP
	vmfle.vv	v29, v4, v2
	#NO_APP
	.loc	0 601 25                        # source.c:601:25
	#APP
	vmand.mm	v28, v31, v29
	#NO_APP
	.loc	0 602 25                        # source.c:602:25
	li	a4, 2
	#APP
	vmv.v.x	v2, a4
	#NO_APP
	.loc	0 603 25                        # source.c:603:25
	#APP
	vmfle.vv	v31, v4, v3
	#NO_APP
	.loc	0 604 25                        # source.c:604:25
	#APP
	vmv.v.x	v3, t0
	#NO_APP
	.loc	0 605 25                        # source.c:605:25
	li	a4, 3
	#APP
	vmv.v.x	v4, a4
	#NO_APP
	.loc	0 606 25                        # source.c:606:25
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v5, v4, v3, v0
	#NO_APP
	.loc	0 607 25                        # source.c:607:25
	#APP
	vmmv.m	v0, v28
	vmerge.vvm	v3, v5, v2, v0
	#NO_APP
	.loc	0 608 25                        # source.c:608:25
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v2, v3, v1, v0
	#NO_APP
	.loc	0 609 25                        # source.c:609:25
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	.loc	0 620 23                        # source.c:620:23
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	.loc	0 622 25                        # source.c:622:25
	#APP
	vlse32.v	v1, (s0), s7
	#NO_APP
	.loc	0 623 25                        # source.c:623:25
	#APP
	vlse32.v	v2, (ra), s7
	#NO_APP
	.loc	0 624 25                        # source.c:624:25
	#APP
	vmfle.vv	v31, v2, v1
	#NO_APP
	.loc	0 625 25                        # source.c:625:25
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v2, v1, v0
	#NO_APP
	.loc	0 626 25                        # source.c:626:25
	#APP
	vlse32.v	v1, (a5), s7
	#NO_APP
	.loc	0 627 25                        # source.c:627:25
	#APP
	vlse32.v	v2, (s1), s7
	#NO_APP
	.loc	0 628 25                        # source.c:628:25
	#APP
	vmfle.vv	v31, v2, v1
	#NO_APP
	.loc	0 629 25                        # source.c:629:25
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v4, v2, v1, v0
	#NO_APP
	.loc	0 630 25                        # source.c:630:25
	#APP
	vmfle.vv	v31, v4, v3
	#NO_APP
	.loc	0 631 25                        # source.c:631:25
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v1, v4, v3, v0
	#NO_APP
	.loc	0 632 67                        # source.c:632:67
	add	a1, a1, s5
	.loc	0 632 25 is_stmt 0              # source.c:632:25
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	j	.LBB0_51
.LBB0_54:
	.loc	0 651 1 epilogue_begin is_stmt 1 # source.c:651:1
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
	addi	sp, sp, 560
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
	.asciz	"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/fusion/four_variants_20261116/validation_simple_placement/FLAT_H1_simple" # string offset=114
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
	.addrsig_sym PoolIdx
	.addrsig_sym P
	.addrsig_sym .L_MergedGlobals
	.addrsig_sym .L_MergedGlobals.1
	.section	.debug_line,"",@progbits
.Lline_table_start0:
