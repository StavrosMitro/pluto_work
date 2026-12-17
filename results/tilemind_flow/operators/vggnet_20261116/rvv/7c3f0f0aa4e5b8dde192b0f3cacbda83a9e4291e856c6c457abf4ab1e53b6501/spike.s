	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"source.c"
	.section	.rodata.cst8,"aM",@progbits,8
	.p2align	3, 0x0                          # -- Begin function kernel
.LCPI0_0:
	.quad	0x3ee4f8b588e368f1              # double 1.0000000000000001E-5
	.section	.text.kernel,"ax",@progbits
	.globl	kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
.Lfunc_begin0:
	.file	0 "/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/vggnet_20261116/validation_rvv/7c3f0f0aa4e5b8dde192b0f3cacbda83a9e4291e856c6c457abf4ab1e53b6501" "source.c" md5 0xdc03abd55bc4c3975d325ce5e7734c8a
	.loc	0 28 0                          # source.c:28:0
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
	li	s8, 0
	li	ra, 0
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(DY)
	li	a6, 1
.Lpcrel_hi1:
	auipc	a2, %pcrel_hi(DXnorm)
	lui	a7, 33
	lui	t0, 65
	lui	t1, 97
	lui	t2, 129
	lui	t3, 161
	lui	t4, 193
	lui	t5, 225
.Lpcrel_hi2:
	auipc	s3, %pcrel_hi(Xnorm)
.Lpcrel_hi3:
	auipc	s6, %pcrel_hi(DX)
	li	s4, 8
.Lpcrel_hi4:
	auipc	s2, %pcrel_hi(.L_MergedGlobals)
.Lpcrel_hi5:
	auipc	s7, %pcrel_hi(.LCPI0_0)
	lui	t6, 260096
	li	s1, 128
	lui	s11, 1
	lui	s5, 32
	addi	a1, a0, %pcrel_lo(.Lpcrel_hi0)
	slli	a6, a6, 11
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi1)
	addiw	a4, a7, -2048
	addiw	s9, t0, -2048
	addiw	a5, t1, -2048
	addiw	s0, t2, -2048
	addiw	a3, t3, -2048
	addiw	a7, t4, -2048
	addiw	t0, t5, -2048
	addi	t1, s3, %pcrel_lo(.Lpcrel_hi2)
	addi	t2, s6, %pcrel_lo(.Lpcrel_hi3)
	fld	fs0, %pcrel_lo(.Lpcrel_hi5)(s7)
	fmv.w.x	fs1, t6
	add	s7, a1, a6
	add	s6, a1, a4
	add	a0, a1, s9
	sd	a0, 136(sp)                     # 8-byte Folded Spill
	add	a0, a1, a5
	sd	a0, 128(sp)                     # 8-byte Folded Spill
	add	a0, a1, s0
	sd	a0, 120(sp)                     # 8-byte Folded Spill
	add	a0, a1, a3
	sd	a0, 112(sp)                     # 8-byte Folded Spill
	add	a0, a1, a7
	sd	a0, 104(sp)                     # 8-byte Folded Spill
	add	a1, a1, t0
	sd	a1, 96(sp)                      # 8-byte Folded Spill
	add	a4, a4, a2
	sd	a4, 88(sp)                      # 8-byte Folded Spill
	add	s9, s9, a2
	sd	s9, 80(sp)                      # 8-byte Folded Spill
	add	a5, a5, a2
	sd	a5, 72(sp)                      # 8-byte Folded Spill
	add	s0, s0, a2
	sd	s0, 64(sp)                      # 8-byte Folded Spill
	add	a3, a3, a2
	sd	a3, 56(sp)                      # 8-byte Folded Spill
	add	a7, a7, a2
	sd	a7, 48(sp)                      # 8-byte Folded Spill
	add	t0, t0, a2
	sd	t0, 40(sp)                      # 8-byte Folded Spill
	add	s9, a2, a6
	add	t1, t1, a6
	sd	t1, 152(sp)                     # 8-byte Folded Spill
	add	a6, a6, t2
	sd	a6, 32(sp)                      # 8-byte Folded Spill
	lui	a0, 290816
	addi	s10, s2, %pcrel_lo(.Lpcrel_hi4)
	lui	s2, 256
	fmv.w.x	fs2, a0
	fmv.w.x	fs3, zero
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_10 Depth 2
                                        #       Child Loop BB0_11 Depth 3
                                        #         Child Loop BB0_12 Depth 4
                                        #           Child Loop BB0_13 Depth 5
                                        #     Child Loop BB0_18 Depth 2
                                        #       Child Loop BB0_19 Depth 3
                                        #         Child Loop BB0_20 Depth 4
                                        #         Child Loop BB0_22 Depth 4
                                        #         Child Loop BB0_24 Depth 4
                                        #         Child Loop BB0_26 Depth 4
                                        #         Child Loop BB0_28 Depth 4
                                        #         Child Loop BB0_30 Depth 4
                                        #         Child Loop BB0_32 Depth 4
                                        #         Child Loop BB0_34 Depth 4
                                        #     Child Loop BB0_38 Depth 2
                                        #       Child Loop BB0_39 Depth 3
                                        #         Child Loop BB0_40 Depth 4
                                        #           Child Loop BB0_41 Depth 5
                                        #     Child Loop BB0_46 Depth 2
                                        #       Child Loop BB0_47 Depth 3
                                        #         Child Loop BB0_48 Depth 4
                                        #           Child Loop BB0_49 Depth 5
                                        #     Child Loop BB0_54 Depth 2
                                        #       Child Loop BB0_55 Depth 3
                                        #         Child Loop BB0_56 Depth 4
                                        #         Child Loop BB0_58 Depth 4
                                        #         Child Loop BB0_60 Depth 4
                                        #         Child Loop BB0_62 Depth 4
                                        #         Child Loop BB0_64 Depth 4
                                        #         Child Loop BB0_66 Depth 4
                                        #         Child Loop BB0_68 Depth 4
                                        #         Child Loop BB0_70 Depth 4
                                        #     Child Loop BB0_74 Depth 2
                                        #       Child Loop BB0_75 Depth 3
                                        #         Child Loop BB0_76 Depth 4
                                        #           Child Loop BB0_77 Depth 5
.Ltmp0:
	.loc	0 55 33 prologue_end            # source.c:55:33
	slli	s3, ra, 2
	add	s3, s3, s10
	flw	fa5, 0(s3)
	fcvt.d.s	fa5, fa5
	.loc	0 55 44 is_stmt 0               # source.c:55:44
	fadd.d	fa5, fa5, fs0
	.loc	0 55 33                         # source.c:55:33
	fcvt.s.d	fa5, fa5
	.loc	0 55 27                         # source.c:55:27
	fsqrt.s	fa0, fa5
	.loc	0 55 25                         # source.c:55:25
	feq.s	a0, fa0, fa0
	sd	ra, 160(sp)                     # 8-byte Folded Spill
	beqz	a0, .LBB0_82
.LBB0_2:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 55 33                         # source.c:55:33
	flw	fa5, 4(s3)
	.loc	0 55 25                         # source.c:55:25
	fdiv.s	fa4, fs1, fa0
	.loc	0 55 33                         # source.c:55:33
	fcvt.d.s	fa5, fa5
	.loc	0 55 44                         # source.c:55:44
	fadd.d	fa5, fa5, fs0
	.loc	0 55 33                         # source.c:55:33
	fcvt.s.d	fa5, fa5
	.loc	0 55 27                         # source.c:55:27
	fsqrt.s	fa0, fa5
	.loc	0 55 25                         # source.c:55:25
	feq.s	a0, fa0, fa0
	.loc	0 55 18                         # source.c:55:18
	fsw	fa4, 128(s3)
	.loc	0 55 25                         # source.c:55:25
	beqz	a0, .LBB0_83
.LBB0_3:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a0, ra, 1
	.loc	0 55 33                         # source.c:55:33
	flw	fa5, 8(s3)
	.loc	0 55 25                         # source.c:55:25
	fdiv.s	fa4, fs1, fa0
	.loc	0 55 7                          # source.c:55:7
	slli	a0, a0, 2
	add	a0, a0, s10
	.loc	0 55 33                         # source.c:55:33
	fcvt.d.s	fa5, fa5
	.loc	0 55 44                         # source.c:55:44
	fadd.d	fa5, fa5, fs0
	.loc	0 55 33                         # source.c:55:33
	fcvt.s.d	fa5, fa5
	.loc	0 55 27                         # source.c:55:27
	fsqrt.s	fa0, fa5
	.loc	0 55 25                         # source.c:55:25
	feq.s	a1, fa0, fa0
	.loc	0 55 18                         # source.c:55:18
	fsw	fa4, 128(a0)
	.loc	0 55 25                         # source.c:55:25
	beqz	a1, .LBB0_84
.LBB0_4:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a0, ra, 2
	.loc	0 55 33                         # source.c:55:33
	flw	fa5, 12(s3)
	.loc	0 55 25                         # source.c:55:25
	fdiv.s	fa4, fs1, fa0
	.loc	0 55 7                          # source.c:55:7
	slli	a0, a0, 2
	add	a0, a0, s10
	.loc	0 55 33                         # source.c:55:33
	fcvt.d.s	fa5, fa5
	.loc	0 55 44                         # source.c:55:44
	fadd.d	fa5, fa5, fs0
	.loc	0 55 33                         # source.c:55:33
	fcvt.s.d	fa5, fa5
	.loc	0 55 27                         # source.c:55:27
	fsqrt.s	fa0, fa5
	.loc	0 55 25                         # source.c:55:25
	feq.s	a1, fa0, fa0
	.loc	0 55 18                         # source.c:55:18
	fsw	fa4, 128(a0)
	.loc	0 55 25                         # source.c:55:25
	beqz	a1, .LBB0_85
.LBB0_5:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a0, ra, 3
	.loc	0 55 33                         # source.c:55:33
	flw	fa5, 16(s3)
	.loc	0 55 25                         # source.c:55:25
	fdiv.s	fa4, fs1, fa0
	.loc	0 55 7                          # source.c:55:7
	slli	a0, a0, 2
	add	a0, a0, s10
	.loc	0 55 33                         # source.c:55:33
	fcvt.d.s	fa5, fa5
	.loc	0 55 44                         # source.c:55:44
	fadd.d	fa5, fa5, fs0
	.loc	0 55 33                         # source.c:55:33
	fcvt.s.d	fa5, fa5
	.loc	0 55 27                         # source.c:55:27
	fsqrt.s	fa0, fa5
	.loc	0 55 25                         # source.c:55:25
	feq.s	a1, fa0, fa0
	.loc	0 55 18                         # source.c:55:18
	fsw	fa4, 128(a0)
	.loc	0 55 25                         # source.c:55:25
	beqz	a1, .LBB0_86
.LBB0_6:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a0, ra, 4
	.loc	0 55 33                         # source.c:55:33
	flw	fa5, 20(s3)
	.loc	0 55 25                         # source.c:55:25
	fdiv.s	fa4, fs1, fa0
	.loc	0 55 7                          # source.c:55:7
	slli	a0, a0, 2
	add	a0, a0, s10
	.loc	0 55 33                         # source.c:55:33
	fcvt.d.s	fa5, fa5
	.loc	0 55 44                         # source.c:55:44
	fadd.d	fa5, fa5, fs0
	.loc	0 55 33                         # source.c:55:33
	fcvt.s.d	fa5, fa5
	.loc	0 55 27                         # source.c:55:27
	fsqrt.s	fa0, fa5
	.loc	0 55 25                         # source.c:55:25
	feq.s	a1, fa0, fa0
	.loc	0 55 18                         # source.c:55:18
	fsw	fa4, 128(a0)
	.loc	0 55 25                         # source.c:55:25
	beqz	a1, .LBB0_87
.LBB0_7:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a0, ra, 5
	.loc	0 55 33                         # source.c:55:33
	flw	fa5, 24(s3)
	.loc	0 55 25                         # source.c:55:25
	fdiv.s	fa4, fs1, fa0
	.loc	0 55 7                          # source.c:55:7
	slli	a0, a0, 2
	add	a0, a0, s10
	.loc	0 55 33                         # source.c:55:33
	fcvt.d.s	fa5, fa5
	.loc	0 55 44                         # source.c:55:44
	fadd.d	fa5, fa5, fs0
	.loc	0 55 33                         # source.c:55:33
	fcvt.s.d	fa5, fa5
	.loc	0 55 27                         # source.c:55:27
	fsqrt.s	fa0, fa5
	.loc	0 55 25                         # source.c:55:25
	feq.s	a1, fa0, fa0
	.loc	0 55 18                         # source.c:55:18
	fsw	fa4, 128(a0)
	.loc	0 55 25                         # source.c:55:25
	beqz	a1, .LBB0_88
.LBB0_8:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a0, ra, 6
	.loc	0 55 33                         # source.c:55:33
	flw	fa5, 28(s3)
	.loc	0 55 25                         # source.c:55:25
	fdiv.s	fa4, fs1, fa0
	.loc	0 55 7                          # source.c:55:7
	slli	a0, a0, 2
	add	a0, a0, s10
	.loc	0 55 33                         # source.c:55:33
	fcvt.d.s	fa5, fa5
	.loc	0 55 44                         # source.c:55:44
	fadd.d	fa5, fa5, fs0
	.loc	0 55 33                         # source.c:55:33
	fcvt.s.d	fa5, fa5
	.loc	0 55 27                         # source.c:55:27
	fsqrt.s	fa0, fa5
	.loc	0 55 25                         # source.c:55:25
	feq.s	a1, fa0, fa0
	.loc	0 55 18                         # source.c:55:18
	fsw	fa4, 128(a0)
	.loc	0 55 25                         # source.c:55:25
	beqz	a1, .LBB0_89
.LBB0_9:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 25                          # source.c:0:25
	li	t2, 0
	li	a7, 0
	slli	a6, s8, 3
	addi	a0, ra, 7
	.loc	0 55 25                         # source.c:55:25
	fdiv.s	fa5, fs1, fa0
	.loc	0 55 7                          # source.c:55:7
	slli	a0, a0, 2
	add	a0, a0, s10
	.loc	0 55 18                         # source.c:55:18
	fsw	fa5, 128(a0)
	li	t6, 8
	mv	t0, s9
	mv	t1, s7
.LBB0_10:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_11 Depth 3
                                        #         Child Loop BB0_12 Depth 4
                                        #           Child Loop BB0_13 Depth 5
	.loc	0 0 18                          # source.c:0:18
	mv	t3, t0
	mv	t4, t1
	mv	t5, ra
.LBB0_11:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_12 Depth 4
                                        #           Child Loop BB0_13 Depth 5
	slli	a2, t5, 2
	add	a2, a2, s10
	mv	s3, t3
	mv	a3, t4
	mv	a1, t2
.LBB0_12:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_13 Depth 5
	li	a0, 32
	mv	a4, s3
	mv	a5, a3
.LBB0_13:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        #         Parent Loop BB0_12 Depth=4
                                        # =>        This Inner Loop Header: Depth=5
	.loc	0 70 19 is_stmt 1               # source.c:70:19
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 75 21                         # source.c:75:21
	addi	s0, a5, -2048
	#APP
	vlse32.v	v1, (s0), s1
	#NO_APP
	.loc	0 76 69                         # source.c:76:69
	flw	fa5, 256(a2)
	.loc	0 76 21 is_stmt 0               # source.c:76:21
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 77 21 is_stmt 1               # source.c:77:21
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 78 21                         # source.c:78:21
	addi	s0, a4, -2048
	#APP
	vsse32.v	v3, (s0), s1
	#NO_APP
	.loc	0 75 21                         # source.c:75:21
	#APP
	vlse32.v	v1, (a5), s1
	#NO_APP
	.loc	0 76 69                         # source.c:76:69
	flw	fa5, 256(a2)
	.loc	0 76 21 is_stmt 0               # source.c:76:21
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 77 21 is_stmt 1               # source.c:77:21
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 78 21                         # source.c:78:21
	#APP
	vsse32.v	v3, (a4), s1
	#NO_APP
	.loc	0 64 27                         # source.c:64:27
	add	a5, a5, s11
	addi	a0, a0, -1
	add	a4, a4, s11
	.loc	0 64 11 is_stmt 0               # source.c:64:11
	bnez	a0, .LBB0_13
# %bb.14:                               #   in Loop: Header=BB0_12 Depth=4
	.loc	0 62 51 is_stmt 1               # source.c:62:51
	addi	a1, a1, 1
	.loc	0 62 9 is_stmt 0                # source.c:62:9
	add	a3, a3, s5
	add	s3, s3, s5
	bne	a1, t6, .LBB0_12
# %bb.15:                               #   in Loop: Header=BB0_11 Depth=3
	.loc	0 60 49 is_stmt 1               # source.c:60:49
	addi	t5, t5, 1
	.loc	0 60 7 is_stmt 0                # source.c:60:7
	addi	t4, t4, 4
	addi	t3, t3, 4
	bne	t5, s4, .LBB0_11
# %bb.16:                               #   in Loop: Header=BB0_10 Depth=2
	.loc	0 58 29 is_stmt 1               # source.c:58:29
	addiw	a7, a7, 1
	.loc	0 58 5 is_stmt 0                # source.c:58:5
	addi	t2, t2, 8
	addi	t6, t6, 8
	add	t1, t1, s2
	add	t0, t0, s2
	li	a0, 4
	bne	a7, a0, .LBB0_10
# %bb.17:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 5                           # source.c:0:5
	sd	s9, 144(sp)                     # 8-byte Folded Spill
	sd	s8, 16(sp)                      # 8-byte Folded Spill
	li	a7, 0
	.loc	0 107 7 is_stmt 1               # source.c:107:7
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	.loc	0 110 51                        # source.c:110:51
	slli	a6, a6, 2
	.loc	0 109 9                         # source.c:109:9
	#APP
	vfmv.v.f	v1, fs3
	#NO_APP
	.loc	0 110 51                        # source.c:110:51
	add	a6, a6, s10
	sd	a6, 0(sp)                       # 8-byte Folded Spill
	addi	a0, a6, 384
	.loc	0 110 9 is_stmt 0               # source.c:110:9
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	ld	s2, 96(sp)                      # 8-byte Folded Reload
	ld	t1, 104(sp)                     # 8-byte Folded Reload
	ld	t2, 112(sp)                     # 8-byte Folded Reload
	ld	t3, 120(sp)                     # 8-byte Folded Reload
	ld	t4, 128(sp)                     # 8-byte Folded Reload
	ld	s8, 136(sp)                     # 8-byte Folded Reload
	sd	s6, 8(sp)                       # 8-byte Folded Spill
	sd	s7, 24(sp)                      # 8-byte Folded Spill
.LBB0_18:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_19 Depth 3
                                        #         Child Loop BB0_20 Depth 4
                                        #         Child Loop BB0_22 Depth 4
                                        #         Child Loop BB0_24 Depth 4
                                        #         Child Loop BB0_26 Depth 4
                                        #         Child Loop BB0_28 Depth 4
                                        #         Child Loop BB0_30 Depth 4
                                        #         Child Loop BB0_32 Depth 4
                                        #         Child Loop BB0_34 Depth 4
	.loc	0 0 9                           # source.c:0:9
	mv	t0, s2
	mv	a5, t1
	mv	a0, t2
	mv	a1, t3
	mv	a2, t4
	mv	t5, s8
	mv	t6, s6
	mv	ra, s7
	ld	s3, 160(sp)                     # 8-byte Folded Reload
.LBB0_19:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_18 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_20 Depth 4
                                        #         Child Loop BB0_22 Depth 4
                                        #         Child Loop BB0_24 Depth 4
                                        #         Child Loop BB0_26 Depth 4
                                        #         Child Loop BB0_28 Depth 4
                                        #         Child Loop BB0_30 Depth 4
                                        #         Child Loop BB0_32 Depth 4
                                        #         Child Loop BB0_34 Depth 4
	.loc	0 119 11 is_stmt 1              # source.c:119:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 120 52                        # source.c:120:52
	slli	s9, s3, 2
	add	s9, s9, s10
	flw	fa5, 384(s9)
	.loc	0 120 11 is_stmt 0              # source.c:120:11
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	li	a6, 32
	mv	a4, ra
.LBB0_20:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_18 Depth=2
                                        #       Parent Loop BB0_19 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 129 21 is_stmt 1              # source.c:129:21
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 134 23                        # source.c:134:23
	addi	a3, a4, -2048
	#APP
	vlse32.v	v1, (a3), s1
	#NO_APP
	.loc	0 135 23                        # source.c:135:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 134 23                        # source.c:134:23
	#APP
	vlse32.v	v1, (a4), s1
	#NO_APP
	.loc	0 135 23                        # source.c:135:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 123 29                        # source.c:123:29
	addi	a6, a6, -1
	add	a4, a4, s11
	.loc	0 123 13 is_stmt 0              # source.c:123:13
	bnez	a6, .LBB0_20
# %bb.21:                               #   in Loop: Header=BB0_19 Depth=3
	.loc	0 0 13                          # source.c:0:13
	li	a4, 32
	mv	s0, t6
.LBB0_22:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_18 Depth=2
                                        #       Parent Loop BB0_19 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 129 21 is_stmt 1              # source.c:129:21
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 134 23                        # source.c:134:23
	addi	a3, s0, -2048
	#APP
	vlse32.v	v1, (a3), s1
	#NO_APP
	.loc	0 135 23                        # source.c:135:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 134 23                        # source.c:134:23
	#APP
	vlse32.v	v1, (s0), s1
	#NO_APP
	.loc	0 135 23                        # source.c:135:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 123 29                        # source.c:123:29
	addi	a4, a4, -1
	add	s0, s0, s11
	.loc	0 123 13 is_stmt 0              # source.c:123:13
	bnez	a4, .LBB0_22
# %bb.23:                               #   in Loop: Header=BB0_19 Depth=3
	.loc	0 0 13                          # source.c:0:13
	li	a4, 32
	mv	a3, t5
.LBB0_24:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_18 Depth=2
                                        #       Parent Loop BB0_19 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 129 21 is_stmt 1              # source.c:129:21
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 134 23                        # source.c:134:23
	addi	s0, a3, -2048
	#APP
	vlse32.v	v1, (s0), s1
	#NO_APP
	.loc	0 135 23                        # source.c:135:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 134 23                        # source.c:134:23
	#APP
	vlse32.v	v1, (a3), s1
	#NO_APP
	.loc	0 135 23                        # source.c:135:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 123 29                        # source.c:123:29
	addi	a4, a4, -1
	add	a3, a3, s11
	.loc	0 123 13 is_stmt 0              # source.c:123:13
	bnez	a4, .LBB0_24
# %bb.25:                               #   in Loop: Header=BB0_19 Depth=3
	.loc	0 0 13                          # source.c:0:13
	li	a4, 32
	mv	a3, a2
.LBB0_26:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_18 Depth=2
                                        #       Parent Loop BB0_19 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 129 21 is_stmt 1              # source.c:129:21
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 134 23                        # source.c:134:23
	addi	s0, a3, -2048
	#APP
	vlse32.v	v1, (s0), s1
	#NO_APP
	.loc	0 135 23                        # source.c:135:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 134 23                        # source.c:134:23
	#APP
	vlse32.v	v1, (a3), s1
	#NO_APP
	.loc	0 135 23                        # source.c:135:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 123 29                        # source.c:123:29
	addi	a4, a4, -1
	add	a3, a3, s11
	.loc	0 123 13 is_stmt 0              # source.c:123:13
	bnez	a4, .LBB0_26
# %bb.27:                               #   in Loop: Header=BB0_19 Depth=3
	.loc	0 0 13                          # source.c:0:13
	li	a4, 32
	mv	a3, a1
.LBB0_28:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_18 Depth=2
                                        #       Parent Loop BB0_19 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 129 21 is_stmt 1              # source.c:129:21
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 134 23                        # source.c:134:23
	addi	s0, a3, -2048
	#APP
	vlse32.v	v1, (s0), s1
	#NO_APP
	.loc	0 135 23                        # source.c:135:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 134 23                        # source.c:134:23
	#APP
	vlse32.v	v1, (a3), s1
	#NO_APP
	.loc	0 135 23                        # source.c:135:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 123 29                        # source.c:123:29
	addi	a4, a4, -1
	add	a3, a3, s11
	.loc	0 123 13 is_stmt 0              # source.c:123:13
	bnez	a4, .LBB0_28
# %bb.29:                               #   in Loop: Header=BB0_19 Depth=3
	.loc	0 0 13                          # source.c:0:13
	li	a4, 32
	mv	a3, a0
.LBB0_30:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_18 Depth=2
                                        #       Parent Loop BB0_19 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 129 21 is_stmt 1              # source.c:129:21
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 134 23                        # source.c:134:23
	addi	s0, a3, -2048
	#APP
	vlse32.v	v1, (s0), s1
	#NO_APP
	.loc	0 135 23                        # source.c:135:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 134 23                        # source.c:134:23
	#APP
	vlse32.v	v1, (a3), s1
	#NO_APP
	.loc	0 135 23                        # source.c:135:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 123 29                        # source.c:123:29
	addi	a4, a4, -1
	add	a3, a3, s11
	.loc	0 123 13 is_stmt 0              # source.c:123:13
	bnez	a4, .LBB0_30
# %bb.31:                               #   in Loop: Header=BB0_19 Depth=3
	.loc	0 0 13                          # source.c:0:13
	li	a4, 32
	mv	a3, a5
.LBB0_32:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_18 Depth=2
                                        #       Parent Loop BB0_19 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 129 21 is_stmt 1              # source.c:129:21
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 134 23                        # source.c:134:23
	addi	s0, a3, -2048
	#APP
	vlse32.v	v1, (s0), s1
	#NO_APP
	.loc	0 135 23                        # source.c:135:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 134 23                        # source.c:134:23
	#APP
	vlse32.v	v1, (a3), s1
	#NO_APP
	.loc	0 135 23                        # source.c:135:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 123 29                        # source.c:123:29
	addi	a4, a4, -1
	add	a3, a3, s11
	.loc	0 123 13 is_stmt 0              # source.c:123:13
	bnez	a4, .LBB0_32
# %bb.33:                               #   in Loop: Header=BB0_19 Depth=3
	.loc	0 0 13                          # source.c:0:13
	li	a4, 32
	mv	a3, t0
.LBB0_34:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_18 Depth=2
                                        #       Parent Loop BB0_19 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 129 21 is_stmt 1              # source.c:129:21
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 134 23                        # source.c:134:23
	addi	s0, a3, -2048
	#APP
	vlse32.v	v1, (s0), s1
	#NO_APP
	.loc	0 135 23                        # source.c:135:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 134 23                        # source.c:134:23
	#APP
	vlse32.v	v1, (a3), s1
	#NO_APP
	.loc	0 135 23                        # source.c:135:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 123 29                        # source.c:123:29
	addi	a4, a4, -1
	add	a3, a3, s11
	.loc	0 123 13 is_stmt 0              # source.c:123:13
	bnez	a4, .LBB0_34
# %bb.35:                               #   in Loop: Header=BB0_19 Depth=3
	.loc	0 155 11 is_stmt 1              # source.c:155:11
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	.loc	0 116 49                        # source.c:116:49
	addi	s3, s3, 1
	.loc	0 116 7 is_stmt 0               # source.c:116:7
	addi	ra, ra, 4
	addi	t6, t6, 4
	addi	t5, t5, 4
	addi	a2, a2, 4
	addi	a1, a1, 4
	addi	a0, a0, 4
	addi	a5, a5, 4
	.loc	0 155 11 is_stmt 1              # source.c:155:11
	fsw	fa5, 384(s9)
	.loc	0 116 7                         # source.c:116:7
	addi	t0, t0, 4
	bne	s3, s4, .LBB0_19
# %bb.36:                               #   in Loop: Header=BB0_18 Depth=2
	.loc	0 114 29                        # source.c:114:29
	addiw	a7, a7, 1
	lui	a0, 256
	.loc	0 114 5 is_stmt 0               # source.c:114:5
	add	s7, s7, a0
	add	s6, s6, a0
	add	s8, s8, a0
	add	t4, t4, a0
	add	t3, t3, a0
	add	t2, t2, a0
	add	t1, t1, a0
	add	s2, s2, a0
	li	a0, 4
	bne	a7, a0, .LBB0_18
# %bb.37:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 5                           # source.c:0:5
	li	t2, 0
	li	a7, 0
	.loc	0 164 7 is_stmt 1               # source.c:164:7
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	.loc	0 166 9                         # source.c:166:9
	#APP
	vfmv.v.f	v1, fs3
	#NO_APP
	ld	s7, 0(sp)                       # 8-byte Folded Reload
	.loc	0 167 51                        # source.c:167:51
	addi	a0, s7, 512
	.loc	0 167 9 is_stmt 0               # source.c:167:9
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	li	s3, 8
	ld	t0, 24(sp)                      # 8-byte Folded Reload
	ld	t1, 152(sp)                     # 8-byte Folded Reload
	ld	s8, 16(sp)                      # 8-byte Folded Reload
	ld	a6, 160(sp)                     # 8-byte Folded Reload
	lui	s2, 256
	ld	s6, 144(sp)                     # 8-byte Folded Reload
.LBB0_38:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_39 Depth 3
                                        #         Child Loop BB0_40 Depth 4
                                        #           Child Loop BB0_41 Depth 5
	.loc	0 0 9                           # source.c:0:9
	mv	t4, t0
	mv	t5, t1
	mv	t6, a6
.LBB0_39:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_38 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_40 Depth 4
                                        #           Child Loop BB0_41 Depth 5
	.loc	0 176 11 is_stmt 1              # source.c:176:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 177 52                        # source.c:177:52
	slli	t3, t6, 2
	add	t3, t3, s10
	flw	fa5, 512(t3)
	.loc	0 177 11 is_stmt 0              # source.c:177:11
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	mv	a3, t4
	mv	a2, t5
	mv	a0, t2
.LBB0_40:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_38 Depth=2
                                        #       Parent Loop BB0_39 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_41 Depth 5
	.loc	0 0 11                          # source.c:0:11
	li	a1, 32
	mv	a5, a3
	mv	a4, a2
.LBB0_41:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_38 Depth=2
                                        #       Parent Loop BB0_39 Depth=3
                                        #         Parent Loop BB0_40 Depth=4
                                        # =>        This Inner Loop Header: Depth=5
	.loc	0 186 21 is_stmt 1              # source.c:186:21
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 191 23                        # source.c:191:23
	addi	s0, a4, -2048
	#APP
	vlse32.v	v1, (s0), s1
	#NO_APP
	.loc	0 192 23                        # source.c:192:23
	addi	s0, a5, -2048
	#APP
	vlse32.v	v2, (s0), s1
	#NO_APP
	.loc	0 193 23                        # source.c:193:23
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 194 23                        # source.c:194:23
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	.loc	0 191 23                        # source.c:191:23
	#APP
	vlse32.v	v1, (a4), s1
	#NO_APP
	.loc	0 192 23                        # source.c:192:23
	#APP
	vlse32.v	v2, (a5), s1
	#NO_APP
	.loc	0 193 23                        # source.c:193:23
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 194 23                        # source.c:194:23
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	.loc	0 180 29                        # source.c:180:29
	add	a4, a4, s11
	addi	a1, a1, -1
	add	a5, a5, s11
	.loc	0 180 13 is_stmt 0              # source.c:180:13
	bnez	a1, .LBB0_41
# %bb.42:                               #   in Loop: Header=BB0_40 Depth=4
	.loc	0 178 53 is_stmt 1              # source.c:178:53
	addi	a0, a0, 1
	.loc	0 178 11 is_stmt 0              # source.c:178:11
	add	a2, a2, s5
	add	a3, a3, s5
	bne	a0, s3, .LBB0_40
# %bb.43:                               #   in Loop: Header=BB0_39 Depth=3
	.loc	0 216 11 is_stmt 1              # source.c:216:11
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	.loc	0 173 49                        # source.c:173:49
	addi	t6, t6, 1
	.loc	0 173 7 is_stmt 0               # source.c:173:7
	addi	t5, t5, 4
	.loc	0 216 11 is_stmt 1              # source.c:216:11
	fsw	fa5, 512(t3)
	.loc	0 173 7                         # source.c:173:7
	addi	t4, t4, 4
	bne	t6, s4, .LBB0_39
# %bb.44:                               #   in Loop: Header=BB0_38 Depth=2
	.loc	0 171 29                        # source.c:171:29
	addiw	a7, a7, 1
	.loc	0 171 5 is_stmt 0               # source.c:171:5
	addi	t2, t2, 8
	addi	s3, s3, 8
	add	t1, t1, s2
	add	t0, t0, s2
	li	a0, 4
	bne	a7, a0, .LBB0_38
# %bb.45:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 5                           # source.c:0:5
	li	t2, 0
	li	a7, 0
	.loc	0 225 7 is_stmt 1               # source.c:225:7
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	.loc	0 227 9                         # source.c:227:9
	#APP
	vfmv.v.f	v1, fs3
	#NO_APP
	.loc	0 228 51                        # source.c:228:51
	addi	a0, s7, 640
	.loc	0 228 9 is_stmt 0               # source.c:228:9
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	li	s3, 8
	ld	t0, 152(sp)                     # 8-byte Folded Reload
	mv	t1, s6
.LBB0_46:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_47 Depth 3
                                        #         Child Loop BB0_48 Depth 4
                                        #           Child Loop BB0_49 Depth 5
	.loc	0 0 9                           # source.c:0:9
	mv	t4, t0
	mv	t5, t1
	mv	t6, a6
.LBB0_47:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_46 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_48 Depth 4
                                        #           Child Loop BB0_49 Depth 5
	.loc	0 237 11 is_stmt 1              # source.c:237:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 238 52                        # source.c:238:52
	slli	t3, t6, 2
	add	t3, t3, s10
	flw	fa5, 640(t3)
	.loc	0 238 11 is_stmt 0              # source.c:238:11
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	mv	a3, t4
	mv	a2, t5
	mv	a0, t2
.LBB0_48:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_46 Depth=2
                                        #       Parent Loop BB0_47 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_49 Depth 5
	.loc	0 0 11                          # source.c:0:11
	li	a1, 32
	mv	a5, a3
	mv	a4, a2
.LBB0_49:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_46 Depth=2
                                        #       Parent Loop BB0_47 Depth=3
                                        #         Parent Loop BB0_48 Depth=4
                                        # =>        This Inner Loop Header: Depth=5
	.loc	0 247 21 is_stmt 1              # source.c:247:21
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 252 23                        # source.c:252:23
	addi	s0, a4, -2048
	#APP
	vlse32.v	v1, (s0), s1
	#NO_APP
	.loc	0 253 23                        # source.c:253:23
	addi	s0, a5, -2048
	#APP
	vlse32.v	v2, (s0), s1
	#NO_APP
	.loc	0 254 23                        # source.c:254:23
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 255 23                        # source.c:255:23
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	.loc	0 252 23                        # source.c:252:23
	#APP
	vlse32.v	v1, (a4), s1
	#NO_APP
	.loc	0 253 23                        # source.c:253:23
	#APP
	vlse32.v	v2, (a5), s1
	#NO_APP
	.loc	0 254 23                        # source.c:254:23
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 255 23                        # source.c:255:23
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	.loc	0 241 29                        # source.c:241:29
	add	a4, a4, s11
	addi	a1, a1, -1
	add	a5, a5, s11
	.loc	0 241 13 is_stmt 0              # source.c:241:13
	bnez	a1, .LBB0_49
# %bb.50:                               #   in Loop: Header=BB0_48 Depth=4
	.loc	0 239 53 is_stmt 1              # source.c:239:53
	addi	a0, a0, 1
	.loc	0 239 11 is_stmt 0              # source.c:239:11
	add	a2, a2, s5
	add	a3, a3, s5
	bne	a0, s3, .LBB0_48
# %bb.51:                               #   in Loop: Header=BB0_47 Depth=3
	.loc	0 277 11 is_stmt 1              # source.c:277:11
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	.loc	0 234 49                        # source.c:234:49
	addi	t6, t6, 1
	.loc	0 234 7 is_stmt 0               # source.c:234:7
	addi	t5, t5, 4
	.loc	0 277 11 is_stmt 1              # source.c:277:11
	fsw	fa5, 640(t3)
	.loc	0 234 7                         # source.c:234:7
	addi	t4, t4, 4
	bne	t6, s4, .LBB0_47
# %bb.52:                               #   in Loop: Header=BB0_46 Depth=2
	.loc	0 232 29                        # source.c:232:29
	addiw	a7, a7, 1
	.loc	0 232 5 is_stmt 0               # source.c:232:5
	addi	t2, t2, 8
	addi	s3, s3, 8
	add	t1, t1, s2
	add	t0, t0, s2
	li	a0, 4
	bne	a7, a0, .LBB0_46
# %bb.53:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 5                           # source.c:0:5
	li	a7, 0
	.loc	0 286 7 is_stmt 1               # source.c:286:7
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	.loc	0 288 9                         # source.c:288:9
	#APP
	vfmv.v.f	v1, fs3
	#NO_APP
	.loc	0 289 51                        # source.c:289:51
	addi	a0, s7, 768
	.loc	0 289 9 is_stmt 0               # source.c:289:9
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	ld	a6, 40(sp)                      # 8-byte Folded Reload
	ld	t0, 48(sp)                      # 8-byte Folded Reload
	ld	t1, 56(sp)                      # 8-byte Folded Reload
	ld	t2, 64(sp)                      # 8-byte Folded Reload
	ld	t3, 72(sp)                      # 8-byte Folded Reload
	ld	t4, 80(sp)                      # 8-byte Folded Reload
	ld	t5, 88(sp)                      # 8-byte Folded Reload
	mv	t6, s6
.LBB0_54:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_55 Depth 3
                                        #         Child Loop BB0_56 Depth 4
                                        #         Child Loop BB0_58 Depth 4
                                        #         Child Loop BB0_60 Depth 4
                                        #         Child Loop BB0_62 Depth 4
                                        #         Child Loop BB0_64 Depth 4
                                        #         Child Loop BB0_66 Depth 4
                                        #         Child Loop BB0_68 Depth 4
                                        #         Child Loop BB0_70 Depth 4
	.loc	0 0 9                           # source.c:0:9
	mv	s6, a6
	mv	s7, t0
	mv	s3, t1
	mv	ra, t2
	mv	s2, t3
	mv	a2, t4
	mv	a3, t5
	mv	a4, t6
	ld	a5, 160(sp)                     # 8-byte Folded Reload
.LBB0_55:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_54 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_56 Depth 4
                                        #         Child Loop BB0_58 Depth 4
                                        #         Child Loop BB0_60 Depth 4
                                        #         Child Loop BB0_62 Depth 4
                                        #         Child Loop BB0_64 Depth 4
                                        #         Child Loop BB0_66 Depth 4
                                        #         Child Loop BB0_68 Depth 4
                                        #         Child Loop BB0_70 Depth 4
	.loc	0 298 11 is_stmt 1              # source.c:298:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 299 52                        # source.c:299:52
	slli	s9, a5, 2
	add	s9, s9, s10
	flw	fa5, 768(s9)
	.loc	0 299 11 is_stmt 0              # source.c:299:11
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	li	a1, 32
	mv	s0, a4
.LBB0_56:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_54 Depth=2
                                        #       Parent Loop BB0_55 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 308 21 is_stmt 1              # source.c:308:21
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 313 23                        # source.c:313:23
	addi	a0, s0, -2048
	#APP
	vlse32.v	v1, (a0), s1
	#NO_APP
	.loc	0 314 23                        # source.c:314:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 313 23                        # source.c:313:23
	#APP
	vlse32.v	v1, (s0), s1
	#NO_APP
	.loc	0 314 23                        # source.c:314:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 302 29                        # source.c:302:29
	addi	a1, a1, -1
	add	s0, s0, s11
	.loc	0 302 13 is_stmt 0              # source.c:302:13
	bnez	a1, .LBB0_56
# %bb.57:                               #   in Loop: Header=BB0_55 Depth=3
	.loc	0 0 13                          # source.c:0:13
	li	a1, 32
	mv	s0, a3
.LBB0_58:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_54 Depth=2
                                        #       Parent Loop BB0_55 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 308 21 is_stmt 1              # source.c:308:21
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 313 23                        # source.c:313:23
	addi	a0, s0, -2048
	#APP
	vlse32.v	v1, (a0), s1
	#NO_APP
	.loc	0 314 23                        # source.c:314:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 313 23                        # source.c:313:23
	#APP
	vlse32.v	v1, (s0), s1
	#NO_APP
	.loc	0 314 23                        # source.c:314:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 302 29                        # source.c:302:29
	addi	a1, a1, -1
	add	s0, s0, s11
	.loc	0 302 13 is_stmt 0              # source.c:302:13
	bnez	a1, .LBB0_58
# %bb.59:                               #   in Loop: Header=BB0_55 Depth=3
	.loc	0 0 13                          # source.c:0:13
	li	a1, 32
	mv	s0, a2
.LBB0_60:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_54 Depth=2
                                        #       Parent Loop BB0_55 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 308 21 is_stmt 1              # source.c:308:21
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 313 23                        # source.c:313:23
	addi	a0, s0, -2048
	#APP
	vlse32.v	v1, (a0), s1
	#NO_APP
	.loc	0 314 23                        # source.c:314:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 313 23                        # source.c:313:23
	#APP
	vlse32.v	v1, (s0), s1
	#NO_APP
	.loc	0 314 23                        # source.c:314:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 302 29                        # source.c:302:29
	addi	a1, a1, -1
	add	s0, s0, s11
	.loc	0 302 13 is_stmt 0              # source.c:302:13
	bnez	a1, .LBB0_60
# %bb.61:                               #   in Loop: Header=BB0_55 Depth=3
	.loc	0 0 13                          # source.c:0:13
	li	a1, 32
	mv	s0, s2
.LBB0_62:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_54 Depth=2
                                        #       Parent Loop BB0_55 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 308 21 is_stmt 1              # source.c:308:21
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 313 23                        # source.c:313:23
	addi	a0, s0, -2048
	#APP
	vlse32.v	v1, (a0), s1
	#NO_APP
	.loc	0 314 23                        # source.c:314:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 313 23                        # source.c:313:23
	#APP
	vlse32.v	v1, (s0), s1
	#NO_APP
	.loc	0 314 23                        # source.c:314:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 302 29                        # source.c:302:29
	addi	a1, a1, -1
	add	s0, s0, s11
	.loc	0 302 13 is_stmt 0              # source.c:302:13
	bnez	a1, .LBB0_62
# %bb.63:                               #   in Loop: Header=BB0_55 Depth=3
	.loc	0 0 13                          # source.c:0:13
	li	a1, 32
	mv	s0, ra
.LBB0_64:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_54 Depth=2
                                        #       Parent Loop BB0_55 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 308 21 is_stmt 1              # source.c:308:21
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 313 23                        # source.c:313:23
	addi	a0, s0, -2048
	#APP
	vlse32.v	v1, (a0), s1
	#NO_APP
	.loc	0 314 23                        # source.c:314:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 313 23                        # source.c:313:23
	#APP
	vlse32.v	v1, (s0), s1
	#NO_APP
	.loc	0 314 23                        # source.c:314:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 302 29                        # source.c:302:29
	addi	a1, a1, -1
	add	s0, s0, s11
	.loc	0 302 13 is_stmt 0              # source.c:302:13
	bnez	a1, .LBB0_64
# %bb.65:                               #   in Loop: Header=BB0_55 Depth=3
	.loc	0 0 13                          # source.c:0:13
	li	a1, 32
	mv	s0, s3
.LBB0_66:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_54 Depth=2
                                        #       Parent Loop BB0_55 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 308 21 is_stmt 1              # source.c:308:21
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 313 23                        # source.c:313:23
	addi	a0, s0, -2048
	#APP
	vlse32.v	v1, (a0), s1
	#NO_APP
	.loc	0 314 23                        # source.c:314:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 313 23                        # source.c:313:23
	#APP
	vlse32.v	v1, (s0), s1
	#NO_APP
	.loc	0 314 23                        # source.c:314:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 302 29                        # source.c:302:29
	addi	a1, a1, -1
	add	s0, s0, s11
	.loc	0 302 13 is_stmt 0              # source.c:302:13
	bnez	a1, .LBB0_66
# %bb.67:                               #   in Loop: Header=BB0_55 Depth=3
	.loc	0 0 13                          # source.c:0:13
	li	a1, 32
	mv	s0, s7
.LBB0_68:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_54 Depth=2
                                        #       Parent Loop BB0_55 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 308 21 is_stmt 1              # source.c:308:21
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 313 23                        # source.c:313:23
	addi	a0, s0, -2048
	#APP
	vlse32.v	v1, (a0), s1
	#NO_APP
	.loc	0 314 23                        # source.c:314:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 313 23                        # source.c:313:23
	#APP
	vlse32.v	v1, (s0), s1
	#NO_APP
	.loc	0 314 23                        # source.c:314:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 302 29                        # source.c:302:29
	addi	a1, a1, -1
	add	s0, s0, s11
	.loc	0 302 13 is_stmt 0              # source.c:302:13
	bnez	a1, .LBB0_68
# %bb.69:                               #   in Loop: Header=BB0_55 Depth=3
	.loc	0 0 13                          # source.c:0:13
	li	a1, 32
	mv	s0, s6
.LBB0_70:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_54 Depth=2
                                        #       Parent Loop BB0_55 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 308 21 is_stmt 1              # source.c:308:21
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 313 23                        # source.c:313:23
	addi	a0, s0, -2048
	#APP
	vlse32.v	v1, (a0), s1
	#NO_APP
	.loc	0 314 23                        # source.c:314:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 313 23                        # source.c:313:23
	#APP
	vlse32.v	v1, (s0), s1
	#NO_APP
	.loc	0 314 23                        # source.c:314:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 302 29                        # source.c:302:29
	addi	a1, a1, -1
	add	s0, s0, s11
	.loc	0 302 13 is_stmt 0              # source.c:302:13
	bnez	a1, .LBB0_70
# %bb.71:                               #   in Loop: Header=BB0_55 Depth=3
	.loc	0 334 11 is_stmt 1              # source.c:334:11
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	.loc	0 295 49                        # source.c:295:49
	addi	a5, a5, 1
	.loc	0 295 7 is_stmt 0               # source.c:295:7
	addi	a4, a4, 4
	addi	a3, a3, 4
	addi	a2, a2, 4
	addi	s2, s2, 4
	addi	ra, ra, 4
	addi	s3, s3, 4
	addi	s7, s7, 4
	.loc	0 334 11 is_stmt 1              # source.c:334:11
	fsw	fa5, 768(s9)
	.loc	0 295 7                         # source.c:295:7
	addi	s6, s6, 4
	bne	a5, s4, .LBB0_55
# %bb.72:                               #   in Loop: Header=BB0_54 Depth=2
	.loc	0 293 29                        # source.c:293:29
	addiw	a7, a7, 1
	lui	s2, 256
	.loc	0 293 5 is_stmt 0               # source.c:293:5
	add	t6, t6, s2
	add	t5, t5, s2
	add	t4, t4, s2
	add	t3, t3, s2
	add	t2, t2, s2
	add	t1, t1, s2
	add	t0, t0, s2
	add	a6, a6, s2
	li	a0, 4
	bne	a7, a0, .LBB0_54
# %bb.73:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 5                           # source.c:0:5
	li	t2, 0
	li	a6, 0
	li	s3, 8
	ld	a7, 32(sp)                      # 8-byte Folded Reload
	ld	t0, 152(sp)                     # 8-byte Folded Reload
	ld	t1, 144(sp)                     # 8-byte Folded Reload
	ld	ra, 160(sp)                     # 8-byte Folded Reload
.LBB0_74:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_75 Depth 3
                                        #         Child Loop BB0_76 Depth 4
                                        #           Child Loop BB0_77 Depth 5
	mv	t3, a7
	mv	t4, t0
	mv	t5, t1
	mv	t6, ra
.LBB0_75:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_74 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_76 Depth 4
                                        #           Child Loop BB0_77 Depth 5
	slli	a0, t6, 2
	add	a0, a0, s10
	mv	s6, t3
	mv	s7, t4
	mv	s9, t5
	mv	a1, t2
.LBB0_76:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_74 Depth=2
                                        #       Parent Loop BB0_75 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_77 Depth 5
	li	a2, 32
	mv	a3, s6
	mv	a4, s7
	mv	a5, s9
.LBB0_77:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_74 Depth=2
                                        #       Parent Loop BB0_75 Depth=3
                                        #         Parent Loop BB0_76 Depth=4
                                        # =>        This Inner Loop Header: Depth=5
	.loc	0 352 19 is_stmt 1              # source.c:352:19
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 357 69                        # source.c:357:69
	flw	fa5, 128(a0)
	.loc	0 358 21                        # source.c:358:21
	addi	s0, a5, -2048
	.loc	0 357 21                        # source.c:357:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 358 21                        # source.c:358:21
	#APP
	vlse32.v	v2, (s0), s1
	#NO_APP
	.loc	0 359 69                        # source.c:359:69
	flw	fa5, 768(a0)
	.loc	0 360 21                        # source.c:360:21
	addi	s0, a4, -2048
	.loc	0 359 21                        # source.c:359:21
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	.loc	0 360 21                        # source.c:360:21
	#APP
	vlse32.v	v4, (s0), s1
	#NO_APP
	.loc	0 361 69                        # source.c:361:69
	flw	fa5, 640(a0)
	.loc	0 368 21                        # source.c:368:21
	addi	s0, a3, -2048
	.loc	0 361 21                        # source.c:361:21
	#APP
	vfmv.v.f	v5, fa5
	#NO_APP
	.loc	0 362 21                        # source.c:362:21
	#APP
	vfmul.vv	v6, v4, v5
	#NO_APP
	.loc	0 363 21                        # source.c:363:21
	#APP
	vfadd.vv	v4, v3, v6
	#NO_APP
	.loc	0 364 21                        # source.c:364:21
	#APP
	vfmv.v.f	v3, fs2
	#NO_APP
	.loc	0 365 21                        # source.c:365:21
	#APP
	vfdiv.vv	v5, v4, v3
	#NO_APP
	.loc	0 366 21                        # source.c:366:21
	#APP
	vfsub.vv	v3, v2, v5
	#NO_APP
	.loc	0 367 21                        # source.c:367:21
	#APP
	vfmul.vv	v2, v1, v3
	#NO_APP
	.loc	0 368 21                        # source.c:368:21
	#APP
	vsse32.v	v2, (s0), s1
	#NO_APP
	.loc	0 357 69                        # source.c:357:69
	flw	fa5, 128(a0)
	.loc	0 357 21 is_stmt 0              # source.c:357:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 358 21 is_stmt 1              # source.c:358:21
	#APP
	vlse32.v	v2, (a5), s1
	#NO_APP
	.loc	0 359 69                        # source.c:359:69
	flw	fa5, 768(a0)
	.loc	0 359 21 is_stmt 0              # source.c:359:21
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	.loc	0 360 21 is_stmt 1              # source.c:360:21
	#APP
	vlse32.v	v4, (a4), s1
	#NO_APP
	.loc	0 361 69                        # source.c:361:69
	flw	fa5, 640(a0)
	.loc	0 361 21 is_stmt 0              # source.c:361:21
	#APP
	vfmv.v.f	v5, fa5
	#NO_APP
	.loc	0 362 21 is_stmt 1              # source.c:362:21
	#APP
	vfmul.vv	v6, v4, v5
	#NO_APP
	.loc	0 363 21                        # source.c:363:21
	#APP
	vfadd.vv	v4, v3, v6
	#NO_APP
	.loc	0 364 21                        # source.c:364:21
	#APP
	vfmv.v.f	v3, fs2
	#NO_APP
	.loc	0 365 21                        # source.c:365:21
	#APP
	vfdiv.vv	v5, v4, v3
	#NO_APP
	.loc	0 366 21                        # source.c:366:21
	#APP
	vfsub.vv	v3, v2, v5
	#NO_APP
	.loc	0 367 21                        # source.c:367:21
	#APP
	vfmul.vv	v2, v1, v3
	#NO_APP
	.loc	0 368 21                        # source.c:368:21
	#APP
	vsse32.v	v2, (a3), s1
	#NO_APP
	.loc	0 346 27                        # source.c:346:27
	add	a5, a5, s11
	add	a4, a4, s11
	addi	a2, a2, -1
	add	a3, a3, s11
	.loc	0 346 11 is_stmt 0              # source.c:346:11
	bnez	a2, .LBB0_77
# %bb.78:                               #   in Loop: Header=BB0_76 Depth=4
	.loc	0 344 51 is_stmt 1              # source.c:344:51
	addi	a1, a1, 1
	.loc	0 344 9 is_stmt 0               # source.c:344:9
	add	s9, s9, s5
	add	s7, s7, s5
	add	s6, s6, s5
	bne	a1, s3, .LBB0_76
# %bb.79:                               #   in Loop: Header=BB0_75 Depth=3
	.loc	0 342 49 is_stmt 1              # source.c:342:49
	addi	t6, t6, 1
	.loc	0 342 7 is_stmt 0               # source.c:342:7
	addi	t5, t5, 4
	addi	t4, t4, 4
	addi	t3, t3, 4
	bne	t6, s4, .LBB0_75
# %bb.80:                               #   in Loop: Header=BB0_74 Depth=2
	.loc	0 340 29 is_stmt 1              # source.c:340:29
	addiw	a6, a6, 1
	.loc	0 340 5 is_stmt 0               # source.c:340:5
	addi	t2, t2, 8
	addi	s3, s3, 8
	add	t1, t1, s2
	add	t0, t0, s2
	add	a7, a7, s2
	li	a0, 4
	bne	a6, a0, .LBB0_74
# %bb.81:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 51 27 is_stmt 1               # source.c:51:27
	addi	s8, s8, 1
	.loc	0 51 3 is_stmt 0                # source.c:51:3
	addi	ra, ra, 8
	addi	s4, s4, 8
	ld	s7, 24(sp)                      # 8-byte Folded Reload
	addi	s7, s7, 32
	ld	s9, 144(sp)                     # 8-byte Folded Reload
	addi	s9, s9, 32
	ld	s6, 8(sp)                       # 8-byte Folded Reload
	addi	s6, s6, 32
	ld	a0, 136(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 136(sp)                     # 8-byte Folded Spill
	ld	a0, 128(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 128(sp)                     # 8-byte Folded Spill
	ld	a0, 120(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 120(sp)                     # 8-byte Folded Spill
	ld	a0, 112(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 112(sp)                     # 8-byte Folded Spill
	ld	a0, 104(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 104(sp)                     # 8-byte Folded Spill
	ld	a0, 96(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 96(sp)                      # 8-byte Folded Spill
	ld	a0, 152(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 152(sp)                     # 8-byte Folded Spill
	ld	a0, 88(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 88(sp)                      # 8-byte Folded Spill
	ld	a0, 80(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 80(sp)                      # 8-byte Folded Spill
	ld	a0, 72(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 72(sp)                      # 8-byte Folded Spill
	ld	a0, 64(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 64(sp)                      # 8-byte Folded Spill
	ld	a0, 56(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 56(sp)                      # 8-byte Folded Spill
	ld	a0, 48(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 48(sp)                      # 8-byte Folded Spill
	ld	a0, 40(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 40(sp)                      # 8-byte Folded Spill
	ld	a0, 32(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 32(sp)                      # 8-byte Folded Spill
	li	a0, 4
	bne	s8, a0, .LBB0_1
	j	.LBB0_90
.LBB0_82:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 55 25 is_stmt 1               # source.c:55:25
	fmv.s	fa0, fa5
	call	sqrtf
.Ltmp1:
	.loc	0 0 25 is_stmt 0                # source.c:0:25
	ld	ra, 160(sp)                     # 8-byte Folded Reload
	j	.LBB0_2
.LBB0_83:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 55 25                         # source.c:55:25
	fmv.s	fa0, fa5
	call	sqrtf
.Ltmp2:
	.loc	0 0 25                          # source.c:0:25
	ld	ra, 160(sp)                     # 8-byte Folded Reload
	j	.LBB0_3
.LBB0_84:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 55 25                         # source.c:55:25
	fmv.s	fa0, fa5
	call	sqrtf
.Ltmp3:
	.loc	0 0 25                          # source.c:0:25
	ld	ra, 160(sp)                     # 8-byte Folded Reload
	j	.LBB0_4
.LBB0_85:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 55 25                         # source.c:55:25
	fmv.s	fa0, fa5
	call	sqrtf
.Ltmp4:
	.loc	0 0 25                          # source.c:0:25
	ld	ra, 160(sp)                     # 8-byte Folded Reload
	j	.LBB0_5
.LBB0_86:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 55 25                         # source.c:55:25
	fmv.s	fa0, fa5
	call	sqrtf
.Ltmp5:
	.loc	0 0 25                          # source.c:0:25
	ld	ra, 160(sp)                     # 8-byte Folded Reload
	j	.LBB0_6
.LBB0_87:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 55 25                         # source.c:55:25
	fmv.s	fa0, fa5
	call	sqrtf
.Ltmp6:
	.loc	0 0 25                          # source.c:0:25
	ld	ra, 160(sp)                     # 8-byte Folded Reload
	j	.LBB0_7
.LBB0_88:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 55 25                         # source.c:55:25
	fmv.s	fa0, fa5
	call	sqrtf
.Ltmp7:
	.loc	0 0 25                          # source.c:0:25
	ld	ra, 160(sp)                     # 8-byte Folded Reload
	j	.LBB0_8
.LBB0_89:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 55 25                         # source.c:55:25
	fmv.s	fa0, fa5
	call	sqrtf
.Ltmp8:
	.loc	0 0 25                          # source.c:0:25
	ld	ra, 160(sp)                     # 8-byte Folded Reload
	j	.LBB0_9
.LBB0_90:
	.loc	0 404 1 epilogue_begin is_stmt 1 # source.c:404:1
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
	addi	sp, sp, 304
	.cfi_def_cfa_offset 0
	ret
.Ltmp9:
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
	.cfi_endproc
                                        # -- End function
	.type	DY,@object                      # @DY
	.section	.bss.DY,"aw",@nobits
	.globl	DY
	.p2align	2, 0x0
DY:
	.zero	4194304
	.size	DY, 4194304

	.type	DXnorm,@object                  # @DXnorm
	.section	.bss.DXnorm,"aw",@nobits
	.globl	DXnorm
	.p2align	2, 0x0
DXnorm:
	.zero	4194304
	.size	DXnorm, 4194304

	.type	Xnorm,@object                   # @Xnorm
	.section	.bss.Xnorm,"aw",@nobits
	.globl	Xnorm
	.p2align	2, 0x0
Xnorm:
	.zero	4194304
	.size	Xnorm, 4194304

	.type	DX,@object                      # @DX
	.section	.bss.DX,"aw",@nobits
	.globl	DX
	.p2align	2, 0x0
DX:
	.zero	4194304
	.size	DX, 4194304

	.type	I,@object                       # @I
	.section	.bss.I,"aw",@nobits
	.globl	I
	.p2align	2, 0x0
I:
	.zero	4194304
	.size	I, 4194304

	.type	Y,@object                       # @Y
	.section	.bss.Y,"aw",@nobits
	.globl	Y
	.p2align	2, 0x0
Y:
	.zero	4194304
	.size	Y, 4194304

	.type	bn_beta,@object                 # @bn_beta
	.section	.bss.bn_beta,"aw",@nobits
	.globl	bn_beta
	.p2align	2, 0x0
bn_beta:
	.zero	128
	.size	bn_beta, 128

	.type	bn_mean,@object                 # @bn_mean
	.section	.bss.bn_mean,"aw",@nobits
	.globl	bn_mean
	.p2align	2, 0x0
bn_mean:
	.zero	128
	.size	bn_mean, 128

	.type	running_mean,@object            # @running_mean
	.section	.bss.running_mean,"aw",@nobits
	.globl	running_mean
	.p2align	2, 0x0
running_mean:
	.zero	128
	.size	running_mean, 128

	.type	running_var,@object             # @running_var
	.section	.bss.running_var,"aw",@nobits
	.globl	running_var
	.p2align	2, 0x0
running_var:
	.zero	128
	.size	running_var, 128

	.type	bn_sum,@object                  # @bn_sum
	.section	.bss.bn_sum,"aw",@nobits
	.globl	bn_sum
	.p2align	2, 0x0
bn_sum:
	.zero	128
	.size	bn_sum, 128

	.type	bn_sqsum,@object                # @bn_sqsum
	.section	.bss.bn_sqsum,"aw",@nobits
	.globl	bn_sqsum
	.p2align	2, 0x0
bn_sqsum:
	.zero	128
	.size	bn_sqsum, 128

	.type	.L_MergedGlobals,@object        # @_MergedGlobals
	.section	.bss..L_MergedGlobals,"aw",@nobits
	.p2align	2, 0x0
.L_MergedGlobals:
	.zero	896
	.size	.L_MergedGlobals, 896

	.globl	bn_var
.set bn_var, .L_MergedGlobals
	.size	bn_var, 128
	.globl	invstd
.set invstd, .L_MergedGlobals+128
	.size	invstd, 128
	.globl	bn_gamma
.set bn_gamma, .L_MergedGlobals+256
	.size	bn_gamma, 128
	.globl	DB
.set DB, .L_MergedGlobals+384
	.size	DB, 128
	.globl	DG
.set DG, .L_MergedGlobals+512
	.size	DG, 128
	.globl	S2
.set S2, .L_MergedGlobals+640
	.size	S2, 128
	.globl	S1
.set S1, .L_MergedGlobals+768
	.size	S1, 128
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
	.asciz	"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/vggnet_20261116/validation_rvv/7c3f0f0aa4e5b8dde192b0f3cacbda83a9e4291e856c6c457abf4ab1e53b6501" # string offset=114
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
	.addrsig_sym DY
	.addrsig_sym DXnorm
	.addrsig_sym Xnorm
	.addrsig_sym DX
	.addrsig_sym .L_MergedGlobals
	.section	.debug_line,"",@progbits
.Lline_table_start0:
