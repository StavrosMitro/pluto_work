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
	.file	0 "/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/vggnet_20261116/validation_rvv/33c1aa7d1fe6d7e904590406e74b256c14b7a3e19deb147037a471373d41b508" "source.c" md5 0xa5e5a46e24bec6080716c01c9d8d38e1
	.loc	0 28 0                          # source.c:28:0
	.cfi_sections .debug_frame
	.cfi_startproc
# %bb.0:
	addi	sp, sp, -240
	.cfi_def_cfa_offset 240
	sd	ra, 232(sp)                     # 8-byte Folded Spill
	sd	s0, 224(sp)                     # 8-byte Folded Spill
	sd	s1, 216(sp)                     # 8-byte Folded Spill
	sd	s2, 208(sp)                     # 8-byte Folded Spill
	sd	s3, 200(sp)                     # 8-byte Folded Spill
	sd	s4, 192(sp)                     # 8-byte Folded Spill
	sd	s5, 184(sp)                     # 8-byte Folded Spill
	sd	s6, 176(sp)                     # 8-byte Folded Spill
	sd	s7, 168(sp)                     # 8-byte Folded Spill
	sd	s8, 160(sp)                     # 8-byte Folded Spill
	sd	s9, 152(sp)                     # 8-byte Folded Spill
	sd	s10, 144(sp)                    # 8-byte Folded Spill
	sd	s11, 136(sp)                    # 8-byte Folded Spill
	fsd	fs0, 128(sp)                    # 8-byte Folded Spill
	fsd	fs1, 120(sp)                    # 8-byte Folded Spill
	fsd	fs2, 112(sp)                    # 8-byte Folded Spill
	fsd	fs3, 104(sp)                    # 8-byte Folded Spill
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
	li	s2, 0
	li	s9, 0
.Lpcrel_hi0:
	auipc	t6, %pcrel_hi(DY)
	li	a6, 1
.Lpcrel_hi1:
	auipc	a2, %pcrel_hi(DXnorm)
.Lpcrel_hi2:
	auipc	a3, %pcrel_hi(Xnorm)
	lui	a7, 33
	lui	t0, 65
	lui	t1, 97
	lui	t2, 129
	lui	t3, 161
	lui	t4, 193
	lui	t5, 225
.Lpcrel_hi3:
	auipc	s6, %pcrel_hi(DX)
	li	s4, 8
.Lpcrel_hi4:
	auipc	s3, %pcrel_hi(.L_MergedGlobals)
.Lpcrel_hi5:
	auipc	a4, %pcrel_hi(.LCPI0_0)
	lui	a0, 260096
	li	s1, 128
	lui	s0, 1
	fld	fs0, %pcrel_lo(.Lpcrel_hi5)(a4)
	lui	s5, 32
	fmv.w.x	fs1, a0
	lui	s8, 256
	addi	s7, t6, %pcrel_lo(.Lpcrel_hi0)
	slli	a6, a6, 11
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi1)
	addi	t6, a3, %pcrel_lo(.Lpcrel_hi2)
	addiw	a4, a7, -2048
	addiw	a1, t0, -2048
	addiw	a5, t1, -2048
	addiw	a3, t2, -2048
	addiw	a0, t3, -2048
	addiw	a7, t4, -2048
	addiw	t0, t5, -2048
	addi	t1, s6, %pcrel_lo(.Lpcrel_hi3)
	add	s7, s7, a6
	add	s10, a2, a4
	add	ra, a2, a1
	add	a5, a5, a2
	sd	a5, 72(sp)                      # 8-byte Folded Spill
	add	a3, a3, a2
	sd	a3, 64(sp)                      # 8-byte Folded Spill
	add	a0, a0, a2
	sd	a0, 56(sp)                      # 8-byte Folded Spill
	add	a7, a7, a2
	sd	a7, 48(sp)                      # 8-byte Folded Spill
	add	t0, t0, a2
	sd	t0, 40(sp)                      # 8-byte Folded Spill
	add	s6, a2, a6
	add	t6, t6, a6
	sd	t6, 88(sp)                      # 8-byte Folded Spill
	add	a6, a6, t1
	sd	a6, 32(sp)                      # 8-byte Folded Spill
	lui	a0, 290816
	addi	s11, s3, %pcrel_lo(.Lpcrel_hi4)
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
                                        #           Child Loop BB0_21 Depth 5
                                        #     Child Loop BB0_26 Depth 2
                                        #       Child Loop BB0_27 Depth 3
                                        #         Child Loop BB0_28 Depth 4
                                        #         Child Loop BB0_30 Depth 4
                                        #         Child Loop BB0_32 Depth 4
                                        #         Child Loop BB0_34 Depth 4
                                        #         Child Loop BB0_36 Depth 4
                                        #         Child Loop BB0_38 Depth 4
                                        #         Child Loop BB0_40 Depth 4
                                        #         Child Loop BB0_42 Depth 4
                                        #     Child Loop BB0_46 Depth 2
                                        #       Child Loop BB0_47 Depth 3
                                        #         Child Loop BB0_48 Depth 4
                                        #           Child Loop BB0_49 Depth 5
.Ltmp0:
	.loc	0 55 33 prologue_end            # source.c:55:33
	slli	s3, s9, 2
	add	s3, s3, s11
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
	sd	s6, 80(sp)                      # 8-byte Folded Spill
	beqz	a0, .LBB0_54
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
	beqz	a0, .LBB0_55
.LBB0_3:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a0, s9, 1
	.loc	0 55 33                         # source.c:55:33
	flw	fa5, 8(s3)
	.loc	0 55 25                         # source.c:55:25
	fdiv.s	fa4, fs1, fa0
	.loc	0 55 7                          # source.c:55:7
	slli	a0, a0, 2
	add	a0, a0, s11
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
	beqz	a1, .LBB0_56
.LBB0_4:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a0, s9, 2
	.loc	0 55 33                         # source.c:55:33
	flw	fa5, 12(s3)
	.loc	0 55 25                         # source.c:55:25
	fdiv.s	fa4, fs1, fa0
	.loc	0 55 7                          # source.c:55:7
	slli	a0, a0, 2
	add	a0, a0, s11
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
	beqz	a1, .LBB0_57
.LBB0_5:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a0, s9, 3
	.loc	0 55 33                         # source.c:55:33
	flw	fa5, 16(s3)
	.loc	0 55 25                         # source.c:55:25
	fdiv.s	fa4, fs1, fa0
	.loc	0 55 7                          # source.c:55:7
	slli	a0, a0, 2
	add	a0, a0, s11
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
	beqz	a1, .LBB0_58
.LBB0_6:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a0, s9, 4
	.loc	0 55 33                         # source.c:55:33
	flw	fa5, 20(s3)
	.loc	0 55 25                         # source.c:55:25
	fdiv.s	fa4, fs1, fa0
	.loc	0 55 7                          # source.c:55:7
	slli	a0, a0, 2
	add	a0, a0, s11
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
	beqz	a1, .LBB0_59
.LBB0_7:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a0, s9, 5
	.loc	0 55 33                         # source.c:55:33
	flw	fa5, 24(s3)
	.loc	0 55 25                         # source.c:55:25
	fdiv.s	fa4, fs1, fa0
	.loc	0 55 7                          # source.c:55:7
	slli	a0, a0, 2
	add	a0, a0, s11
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
	beqz	a1, .LBB0_60
.LBB0_8:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a0, s9, 6
	.loc	0 55 33                         # source.c:55:33
	flw	fa5, 28(s3)
	.loc	0 55 25                         # source.c:55:25
	fdiv.s	fa4, fs1, fa0
	.loc	0 55 7                          # source.c:55:7
	slli	a0, a0, 2
	add	a0, a0, s11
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
	beqz	a1, .LBB0_61
.LBB0_9:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 25                          # source.c:0:25
	li	t2, 0
	li	a6, 0
	slli	a7, s2, 3
	addi	a0, s9, 7
	.loc	0 55 25                         # source.c:55:25
	fdiv.s	fa5, fs1, fa0
	.loc	0 55 7                          # source.c:55:7
	slli	a0, a0, 2
	add	a0, a0, s11
	.loc	0 55 18                         # source.c:55:18
	fsw	fa5, 128(a0)
	li	t6, 8
	mv	t0, s6
	sd	s7, 16(sp)                      # 8-byte Folded Spill
	mv	t1, s7
.LBB0_10:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_11 Depth 3
                                        #         Child Loop BB0_12 Depth 4
                                        #           Child Loop BB0_13 Depth 5
	.loc	0 0 18                          # source.c:0:18
	mv	t3, t0
	mv	t4, t1
	mv	t5, s9
.LBB0_11:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_12 Depth 4
                                        #           Child Loop BB0_13 Depth 5
	slli	a1, t5, 2
	add	a1, a1, s11
	mv	s3, t3
	mv	s6, t4
	mv	a0, t2
.LBB0_12:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_13 Depth 5
	li	a2, 32
	mv	a4, s3
	mv	a5, s6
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
	addi	a3, a5, -2048
	#APP
	vlse32.v	v1, (a3), s1
	#NO_APP
	.loc	0 76 69                         # source.c:76:69
	flw	fa5, 256(a1)
	.loc	0 76 21 is_stmt 0               # source.c:76:21
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 77 21 is_stmt 1               # source.c:77:21
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 78 21                         # source.c:78:21
	addi	a3, a4, -2048
	#APP
	vsse32.v	v3, (a3), s1
	#NO_APP
	.loc	0 75 21                         # source.c:75:21
	#APP
	vlse32.v	v1, (a5), s1
	#NO_APP
	.loc	0 76 69                         # source.c:76:69
	flw	fa5, 256(a1)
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
	add	a5, a5, s0
	addi	a2, a2, -1
	add	a4, a4, s0
	.loc	0 64 11 is_stmt 0               # source.c:64:11
	bnez	a2, .LBB0_13
# %bb.14:                               #   in Loop: Header=BB0_12 Depth=4
	.loc	0 62 51 is_stmt 1               # source.c:62:51
	addi	a0, a0, 1
	.loc	0 62 9 is_stmt 0                # source.c:62:9
	add	s6, s6, s5
	add	s3, s3, s5
	bne	a0, t6, .LBB0_12
# %bb.15:                               #   in Loop: Header=BB0_11 Depth=3
	.loc	0 60 49 is_stmt 1               # source.c:60:49
	addi	t5, t5, 1
	.loc	0 60 7 is_stmt 0                # source.c:60:7
	addi	t4, t4, 4
	addi	t3, t3, 4
	bne	t5, s4, .LBB0_11
# %bb.16:                               #   in Loop: Header=BB0_10 Depth=2
	.loc	0 58 29 is_stmt 1               # source.c:58:29
	addiw	a6, a6, 1
	.loc	0 58 5 is_stmt 0                # source.c:58:5
	addi	t2, t2, 8
	addi	t6, t6, 8
	add	t1, t1, s8
	add	t0, t0, s8
	li	a0, 4
	bne	a6, a0, .LBB0_10
# %bb.17:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 5                           # source.c:0:5
	li	t2, 0
	li	a6, 0
	.loc	0 107 7 is_stmt 1               # source.c:107:7
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	.loc	0 110 51                        # source.c:110:51
	slli	a7, a7, 2
	.loc	0 109 9                         # source.c:109:9
	#APP
	vfmv.v.f	v1, fs3
	#NO_APP
	.loc	0 110 51                        # source.c:110:51
	add	a7, a7, s11
	addi	a0, a7, 384
	.loc	0 110 9 is_stmt 0               # source.c:110:9
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	li	s3, 8
	ld	t0, 88(sp)                      # 8-byte Folded Reload
	ld	t1, 80(sp)                      # 8-byte Folded Reload
.LBB0_18:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_19 Depth 3
                                        #         Child Loop BB0_20 Depth 4
                                        #           Child Loop BB0_21 Depth 5
	.loc	0 0 9                           # source.c:0:9
	mv	t4, t0
	mv	t5, t1
	mv	t6, s9
.LBB0_19:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_18 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_20 Depth 4
                                        #           Child Loop BB0_21 Depth 5
	.loc	0 119 11 is_stmt 1              # source.c:119:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 120 52                        # source.c:120:52
	slli	t3, t6, 2
	add	t3, t3, s11
	flw	fa5, 384(t3)
	.loc	0 120 11 is_stmt 0              # source.c:120:11
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	mv	s6, t4
	mv	a3, t5
	mv	a0, t2
.LBB0_20:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_18 Depth=2
                                        #       Parent Loop BB0_19 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_21 Depth 5
	.loc	0 0 11                          # source.c:0:11
	li	a1, 32
	mv	a4, s6
	mv	a5, a3
.LBB0_21:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_18 Depth=2
                                        #       Parent Loop BB0_19 Depth=3
                                        #         Parent Loop BB0_20 Depth=4
                                        # =>        This Inner Loop Header: Depth=5
	.loc	0 129 21 is_stmt 1              # source.c:129:21
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 134 23                        # source.c:134:23
	addi	a2, a5, -2048
	#APP
	vlse32.v	v1, (a2), s1
	#NO_APP
	.loc	0 135 23                        # source.c:135:23
	addi	a2, a4, -2048
	#APP
	vlse32.v	v2, (a2), s1
	#NO_APP
	.loc	0 136 23                        # source.c:136:23
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 137 23                        # source.c:137:23
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	.loc	0 134 23                        # source.c:134:23
	#APP
	vlse32.v	v1, (a5), s1
	#NO_APP
	.loc	0 135 23                        # source.c:135:23
	#APP
	vlse32.v	v2, (a4), s1
	#NO_APP
	.loc	0 136 23                        # source.c:136:23
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 137 23                        # source.c:137:23
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	.loc	0 123 29                        # source.c:123:29
	add	a5, a5, s0
	addi	a1, a1, -1
	add	a4, a4, s0
	.loc	0 123 13 is_stmt 0              # source.c:123:13
	bnez	a1, .LBB0_21
# %bb.22:                               #   in Loop: Header=BB0_20 Depth=4
	.loc	0 121 53 is_stmt 1              # source.c:121:53
	addi	a0, a0, 1
	.loc	0 121 11 is_stmt 0              # source.c:121:11
	add	a3, a3, s5
	add	s6, s6, s5
	bne	a0, s3, .LBB0_20
# %bb.23:                               #   in Loop: Header=BB0_19 Depth=3
	.loc	0 159 11 is_stmt 1              # source.c:159:11
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	.loc	0 116 49                        # source.c:116:49
	addi	t6, t6, 1
	.loc	0 116 7 is_stmt 0               # source.c:116:7
	addi	t5, t5, 4
	.loc	0 159 11 is_stmt 1              # source.c:159:11
	fsw	fa5, 384(t3)
	.loc	0 116 7                         # source.c:116:7
	addi	t4, t4, 4
	bne	t6, s4, .LBB0_19
# %bb.24:                               #   in Loop: Header=BB0_18 Depth=2
	.loc	0 114 29                        # source.c:114:29
	addiw	a6, a6, 1
	.loc	0 114 5 is_stmt 0               # source.c:114:5
	addi	t2, t2, 8
	addi	s3, s3, 8
	add	t1, t1, s8
	add	t0, t0, s8
	li	a0, 4
	bne	a6, a0, .LBB0_18
# %bb.25:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 5                           # source.c:0:5
	sd	s9, 96(sp)                      # 8-byte Folded Spill
	sd	s2, 24(sp)                      # 8-byte Folded Spill
	li	a6, 0
	.loc	0 168 7 is_stmt 1               # source.c:168:7
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	.loc	0 170 9                         # source.c:170:9
	#APP
	vfmv.v.f	v1, fs3
	#NO_APP
	.loc	0 171 51                        # source.c:171:51
	addi	a0, a7, 512
	.loc	0 171 9 is_stmt 0               # source.c:171:9
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	ld	a7, 40(sp)                      # 8-byte Folded Reload
	ld	s6, 48(sp)                      # 8-byte Folded Reload
	ld	s2, 56(sp)                      # 8-byte Folded Reload
	ld	t2, 64(sp)                      # 8-byte Folded Reload
	ld	t3, 72(sp)                      # 8-byte Folded Reload
	sd	ra, 0(sp)                       # 8-byte Folded Spill
	mv	t4, ra
	sd	s10, 8(sp)                      # 8-byte Folded Spill
	mv	s9, s10
	ld	s10, 80(sp)                     # 8-byte Folded Reload
.LBB0_26:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_27 Depth 3
                                        #         Child Loop BB0_28 Depth 4
                                        #         Child Loop BB0_30 Depth 4
                                        #         Child Loop BB0_32 Depth 4
                                        #         Child Loop BB0_34 Depth 4
                                        #         Child Loop BB0_36 Depth 4
                                        #         Child Loop BB0_38 Depth 4
                                        #         Child Loop BB0_40 Depth 4
                                        #         Child Loop BB0_42 Depth 4
	.loc	0 0 9                           # source.c:0:9
	mv	ra, a7
	mv	t0, s6
	mv	t1, s2
	mv	a0, t2
	mv	a1, t3
	mv	a2, t4
	mv	t5, s9
	mv	t6, s10
	ld	s3, 96(sp)                      # 8-byte Folded Reload
.LBB0_27:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_26 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_28 Depth 4
                                        #         Child Loop BB0_30 Depth 4
                                        #         Child Loop BB0_32 Depth 4
                                        #         Child Loop BB0_34 Depth 4
                                        #         Child Loop BB0_36 Depth 4
                                        #         Child Loop BB0_38 Depth 4
                                        #         Child Loop BB0_40 Depth 4
                                        #         Child Loop BB0_42 Depth 4
	.loc	0 180 11 is_stmt 1              # source.c:180:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 181 52                        # source.c:181:52
	slli	s8, s3, 2
	add	s8, s8, s11
	flw	fa5, 512(s8)
	.loc	0 181 11 is_stmt 0              # source.c:181:11
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	li	s7, 32
	mv	a4, t6
.LBB0_28:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_26 Depth=2
                                        #       Parent Loop BB0_27 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 190 21 is_stmt 1              # source.c:190:21
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 195 23                        # source.c:195:23
	addi	a3, a4, -2048
	#APP
	vlse32.v	v1, (a3), s1
	#NO_APP
	.loc	0 196 23                        # source.c:196:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 195 23                        # source.c:195:23
	#APP
	vlse32.v	v1, (a4), s1
	#NO_APP
	.loc	0 196 23                        # source.c:196:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 184 29                        # source.c:184:29
	addi	s7, s7, -1
	add	a4, a4, s0
	.loc	0 184 13 is_stmt 0              # source.c:184:13
	bnez	s7, .LBB0_28
# %bb.29:                               #   in Loop: Header=BB0_27 Depth=3
	.loc	0 0 13                          # source.c:0:13
	li	a4, 32
	mv	a3, t5
.LBB0_30:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_26 Depth=2
                                        #       Parent Loop BB0_27 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 190 21 is_stmt 1              # source.c:190:21
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 195 23                        # source.c:195:23
	addi	a5, a3, -2048
	#APP
	vlse32.v	v1, (a5), s1
	#NO_APP
	.loc	0 196 23                        # source.c:196:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 195 23                        # source.c:195:23
	#APP
	vlse32.v	v1, (a3), s1
	#NO_APP
	.loc	0 196 23                        # source.c:196:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 184 29                        # source.c:184:29
	addi	a4, a4, -1
	add	a3, a3, s0
	.loc	0 184 13 is_stmt 0              # source.c:184:13
	bnez	a4, .LBB0_30
# %bb.31:                               #   in Loop: Header=BB0_27 Depth=3
	.loc	0 0 13                          # source.c:0:13
	li	a4, 32
	mv	a3, a2
.LBB0_32:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_26 Depth=2
                                        #       Parent Loop BB0_27 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 190 21 is_stmt 1              # source.c:190:21
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 195 23                        # source.c:195:23
	addi	a5, a3, -2048
	#APP
	vlse32.v	v1, (a5), s1
	#NO_APP
	.loc	0 196 23                        # source.c:196:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 195 23                        # source.c:195:23
	#APP
	vlse32.v	v1, (a3), s1
	#NO_APP
	.loc	0 196 23                        # source.c:196:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 184 29                        # source.c:184:29
	addi	a4, a4, -1
	add	a3, a3, s0
	.loc	0 184 13 is_stmt 0              # source.c:184:13
	bnez	a4, .LBB0_32
# %bb.33:                               #   in Loop: Header=BB0_27 Depth=3
	.loc	0 0 13                          # source.c:0:13
	li	a4, 32
	mv	a3, a1
.LBB0_34:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_26 Depth=2
                                        #       Parent Loop BB0_27 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 190 21 is_stmt 1              # source.c:190:21
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 195 23                        # source.c:195:23
	addi	a5, a3, -2048
	#APP
	vlse32.v	v1, (a5), s1
	#NO_APP
	.loc	0 196 23                        # source.c:196:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 195 23                        # source.c:195:23
	#APP
	vlse32.v	v1, (a3), s1
	#NO_APP
	.loc	0 196 23                        # source.c:196:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 184 29                        # source.c:184:29
	addi	a4, a4, -1
	add	a3, a3, s0
	.loc	0 184 13 is_stmt 0              # source.c:184:13
	bnez	a4, .LBB0_34
# %bb.35:                               #   in Loop: Header=BB0_27 Depth=3
	.loc	0 0 13                          # source.c:0:13
	li	a4, 32
	mv	a3, a0
.LBB0_36:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_26 Depth=2
                                        #       Parent Loop BB0_27 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 190 21 is_stmt 1              # source.c:190:21
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 195 23                        # source.c:195:23
	addi	a5, a3, -2048
	#APP
	vlse32.v	v1, (a5), s1
	#NO_APP
	.loc	0 196 23                        # source.c:196:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 195 23                        # source.c:195:23
	#APP
	vlse32.v	v1, (a3), s1
	#NO_APP
	.loc	0 196 23                        # source.c:196:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 184 29                        # source.c:184:29
	addi	a4, a4, -1
	add	a3, a3, s0
	.loc	0 184 13 is_stmt 0              # source.c:184:13
	bnez	a4, .LBB0_36
# %bb.37:                               #   in Loop: Header=BB0_27 Depth=3
	.loc	0 0 13                          # source.c:0:13
	li	a4, 32
	mv	a3, t1
.LBB0_38:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_26 Depth=2
                                        #       Parent Loop BB0_27 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 190 21 is_stmt 1              # source.c:190:21
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 195 23                        # source.c:195:23
	addi	a5, a3, -2048
	#APP
	vlse32.v	v1, (a5), s1
	#NO_APP
	.loc	0 196 23                        # source.c:196:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 195 23                        # source.c:195:23
	#APP
	vlse32.v	v1, (a3), s1
	#NO_APP
	.loc	0 196 23                        # source.c:196:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 184 29                        # source.c:184:29
	addi	a4, a4, -1
	add	a3, a3, s0
	.loc	0 184 13 is_stmt 0              # source.c:184:13
	bnez	a4, .LBB0_38
# %bb.39:                               #   in Loop: Header=BB0_27 Depth=3
	.loc	0 0 13                          # source.c:0:13
	li	a4, 32
	mv	a3, t0
.LBB0_40:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_26 Depth=2
                                        #       Parent Loop BB0_27 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 190 21 is_stmt 1              # source.c:190:21
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 195 23                        # source.c:195:23
	addi	a5, a3, -2048
	#APP
	vlse32.v	v1, (a5), s1
	#NO_APP
	.loc	0 196 23                        # source.c:196:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 195 23                        # source.c:195:23
	#APP
	vlse32.v	v1, (a3), s1
	#NO_APP
	.loc	0 196 23                        # source.c:196:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 184 29                        # source.c:184:29
	addi	a4, a4, -1
	add	a3, a3, s0
	.loc	0 184 13 is_stmt 0              # source.c:184:13
	bnez	a4, .LBB0_40
# %bb.41:                               #   in Loop: Header=BB0_27 Depth=3
	.loc	0 0 13                          # source.c:0:13
	li	a4, 32
	mv	a3, ra
.LBB0_42:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_26 Depth=2
                                        #       Parent Loop BB0_27 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 190 21 is_stmt 1              # source.c:190:21
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 195 23                        # source.c:195:23
	addi	a5, a3, -2048
	#APP
	vlse32.v	v1, (a5), s1
	#NO_APP
	.loc	0 196 23                        # source.c:196:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 195 23                        # source.c:195:23
	#APP
	vlse32.v	v1, (a3), s1
	#NO_APP
	.loc	0 196 23                        # source.c:196:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 184 29                        # source.c:184:29
	addi	a4, a4, -1
	add	a3, a3, s0
	.loc	0 184 13 is_stmt 0              # source.c:184:13
	bnez	a4, .LBB0_42
# %bb.43:                               #   in Loop: Header=BB0_27 Depth=3
	.loc	0 216 11 is_stmt 1              # source.c:216:11
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	.loc	0 177 49                        # source.c:177:49
	addi	s3, s3, 1
	.loc	0 177 7 is_stmt 0               # source.c:177:7
	addi	t6, t6, 4
	addi	t5, t5, 4
	addi	a2, a2, 4
	addi	a1, a1, 4
	addi	a0, a0, 4
	addi	t1, t1, 4
	addi	t0, t0, 4
	.loc	0 216 11 is_stmt 1              # source.c:216:11
	fsw	fa5, 512(s8)
	.loc	0 177 7                         # source.c:177:7
	addi	ra, ra, 4
	bne	s3, s4, .LBB0_27
# %bb.44:                               #   in Loop: Header=BB0_26 Depth=2
	.loc	0 175 29                        # source.c:175:29
	addiw	a6, a6, 1
	lui	a0, 256
	.loc	0 175 5 is_stmt 0               # source.c:175:5
	add	s10, s10, a0
	add	s9, s9, a0
	add	t4, t4, a0
	add	t3, t3, a0
	add	t2, t2, a0
	add	s2, s2, a0
	add	s6, s6, a0
	add	a7, a7, a0
	li	a0, 4
	bne	a6, a0, .LBB0_26
# %bb.45:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 5                           # source.c:0:5
	li	t2, 0
	li	a6, 0
	li	s3, 8
	ld	a7, 32(sp)                      # 8-byte Folded Reload
	ld	t0, 88(sp)                      # 8-byte Folded Reload
	ld	s6, 80(sp)                      # 8-byte Folded Reload
	mv	t1, s6
	ld	s9, 96(sp)                      # 8-byte Folded Reload
	ld	s7, 16(sp)                      # 8-byte Folded Reload
.LBB0_46:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_47 Depth 3
                                        #         Child Loop BB0_48 Depth 4
                                        #           Child Loop BB0_49 Depth 5
	mv	t3, a7
	mv	t4, t0
	mv	t5, t1
	mv	t6, s9
.LBB0_47:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_46 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_48 Depth 4
                                        #           Child Loop BB0_49 Depth 5
	slli	a0, t6, 2
	add	a0, a0, s11
	mv	s8, t3
	mv	s10, t4
	mv	ra, t5
	mv	s2, t2
.LBB0_48:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_46 Depth=2
                                        #       Parent Loop BB0_47 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_49 Depth 5
	li	a2, 32
	mv	a3, s8
	mv	a4, s10
	mv	a5, ra
.LBB0_49:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_46 Depth=2
                                        #       Parent Loop BB0_47 Depth=3
                                        #         Parent Loop BB0_48 Depth=4
                                        # =>        This Inner Loop Header: Depth=5
	.loc	0 234 19 is_stmt 1              # source.c:234:19
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 239 69                        # source.c:239:69
	flw	fa5, 128(a0)
	.loc	0 240 21                        # source.c:240:21
	addi	a1, a5, -2048
	.loc	0 239 21                        # source.c:239:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 240 21                        # source.c:240:21
	#APP
	vlse32.v	v2, (a1), s1
	#NO_APP
	.loc	0 241 69                        # source.c:241:69
	flw	fa5, 512(a0)
	.loc	0 242 21                        # source.c:242:21
	addi	a1, a4, -2048
	.loc	0 241 21                        # source.c:241:21
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	.loc	0 242 21                        # source.c:242:21
	#APP
	vlse32.v	v4, (a1), s1
	#NO_APP
	.loc	0 243 69                        # source.c:243:69
	flw	fa5, 384(a0)
	.loc	0 250 21                        # source.c:250:21
	addi	a1, a3, -2048
	.loc	0 243 21                        # source.c:243:21
	#APP
	vfmv.v.f	v5, fa5
	#NO_APP
	.loc	0 244 21                        # source.c:244:21
	#APP
	vfmul.vv	v6, v4, v5
	#NO_APP
	.loc	0 245 21                        # source.c:245:21
	#APP
	vfadd.vv	v4, v3, v6
	#NO_APP
	.loc	0 246 21                        # source.c:246:21
	#APP
	vfmv.v.f	v3, fs2
	#NO_APP
	.loc	0 247 21                        # source.c:247:21
	#APP
	vfdiv.vv	v5, v4, v3
	#NO_APP
	.loc	0 248 21                        # source.c:248:21
	#APP
	vfsub.vv	v3, v2, v5
	#NO_APP
	.loc	0 249 21                        # source.c:249:21
	#APP
	vfmul.vv	v2, v1, v3
	#NO_APP
	.loc	0 250 21                        # source.c:250:21
	#APP
	vsse32.v	v2, (a1), s1
	#NO_APP
	.loc	0 239 69                        # source.c:239:69
	flw	fa5, 128(a0)
	.loc	0 239 21 is_stmt 0              # source.c:239:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 240 21 is_stmt 1              # source.c:240:21
	#APP
	vlse32.v	v2, (a5), s1
	#NO_APP
	.loc	0 241 69                        # source.c:241:69
	flw	fa5, 512(a0)
	.loc	0 241 21 is_stmt 0              # source.c:241:21
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	.loc	0 242 21 is_stmt 1              # source.c:242:21
	#APP
	vlse32.v	v4, (a4), s1
	#NO_APP
	.loc	0 243 69                        # source.c:243:69
	flw	fa5, 384(a0)
	.loc	0 243 21 is_stmt 0              # source.c:243:21
	#APP
	vfmv.v.f	v5, fa5
	#NO_APP
	.loc	0 244 21 is_stmt 1              # source.c:244:21
	#APP
	vfmul.vv	v6, v4, v5
	#NO_APP
	.loc	0 245 21                        # source.c:245:21
	#APP
	vfadd.vv	v4, v3, v6
	#NO_APP
	.loc	0 246 21                        # source.c:246:21
	#APP
	vfmv.v.f	v3, fs2
	#NO_APP
	.loc	0 247 21                        # source.c:247:21
	#APP
	vfdiv.vv	v5, v4, v3
	#NO_APP
	.loc	0 248 21                        # source.c:248:21
	#APP
	vfsub.vv	v3, v2, v5
	#NO_APP
	.loc	0 249 21                        # source.c:249:21
	#APP
	vfmul.vv	v2, v1, v3
	#NO_APP
	.loc	0 250 21                        # source.c:250:21
	#APP
	vsse32.v	v2, (a3), s1
	#NO_APP
	.loc	0 228 27                        # source.c:228:27
	add	a5, a5, s0
	add	a4, a4, s0
	addi	a2, a2, -1
	add	a3, a3, s0
	.loc	0 228 11 is_stmt 0              # source.c:228:11
	bnez	a2, .LBB0_49
# %bb.50:                               #   in Loop: Header=BB0_48 Depth=4
	.loc	0 226 51 is_stmt 1              # source.c:226:51
	addi	s2, s2, 1
	.loc	0 226 9 is_stmt 0               # source.c:226:9
	add	ra, ra, s5
	add	s10, s10, s5
	add	s8, s8, s5
	bne	s2, s3, .LBB0_48
# %bb.51:                               #   in Loop: Header=BB0_47 Depth=3
	.loc	0 224 49 is_stmt 1              # source.c:224:49
	addi	t6, t6, 1
	.loc	0 224 7 is_stmt 0               # source.c:224:7
	addi	t5, t5, 4
	addi	t4, t4, 4
	addi	t3, t3, 4
	bne	t6, s4, .LBB0_47
# %bb.52:                               #   in Loop: Header=BB0_46 Depth=2
	.loc	0 222 29 is_stmt 1              # source.c:222:29
	addiw	a6, a6, 1
	.loc	0 222 5 is_stmt 0               # source.c:222:5
	addi	t2, t2, 8
	addi	s3, s3, 8
	lui	s8, 256
	add	t1, t1, s8
	add	t0, t0, s8
	add	a7, a7, s8
	li	a0, 4
	bne	a6, a0, .LBB0_46
# %bb.53:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 5                           # source.c:0:5
	ld	s2, 24(sp)                      # 8-byte Folded Reload
	.loc	0 51 27 is_stmt 1               # source.c:51:27
	addi	s2, s2, 1
	.loc	0 51 3 is_stmt 0                # source.c:51:3
	addi	s9, s9, 8
	addi	s4, s4, 8
	addi	s7, s7, 32
	addi	s6, s6, 32
	ld	a0, 88(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 88(sp)                      # 8-byte Folded Spill
	ld	s10, 8(sp)                      # 8-byte Folded Reload
	addi	s10, s10, 32
	ld	ra, 0(sp)                       # 8-byte Folded Reload
	addi	ra, ra, 32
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
	bne	s2, a0, .LBB0_1
	j	.LBB0_62
.LBB0_54:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 55 25 is_stmt 1               # source.c:55:25
	fmv.s	fa0, fa5
	mv	s6, ra
	call	sqrtf
.Ltmp1:
	.loc	0 0 25 is_stmt 0                # source.c:0:25
	mv	ra, s6
	ld	s6, 80(sp)                      # 8-byte Folded Reload
	j	.LBB0_2
.LBB0_55:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 55 25                         # source.c:55:25
	fmv.s	fa0, fa5
	mv	s6, ra
	call	sqrtf
.Ltmp2:
	.loc	0 0 25                          # source.c:0:25
	mv	ra, s6
	ld	s6, 80(sp)                      # 8-byte Folded Reload
	j	.LBB0_3
.LBB0_56:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 55 25                         # source.c:55:25
	fmv.s	fa0, fa5
	mv	s6, ra
	call	sqrtf
.Ltmp3:
	.loc	0 0 25                          # source.c:0:25
	mv	ra, s6
	ld	s6, 80(sp)                      # 8-byte Folded Reload
	j	.LBB0_4
.LBB0_57:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 55 25                         # source.c:55:25
	fmv.s	fa0, fa5
	mv	s6, ra
	call	sqrtf
.Ltmp4:
	.loc	0 0 25                          # source.c:0:25
	mv	ra, s6
	ld	s6, 80(sp)                      # 8-byte Folded Reload
	j	.LBB0_5
.LBB0_58:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 55 25                         # source.c:55:25
	fmv.s	fa0, fa5
	mv	s6, ra
	call	sqrtf
.Ltmp5:
	.loc	0 0 25                          # source.c:0:25
	mv	ra, s6
	ld	s6, 80(sp)                      # 8-byte Folded Reload
	j	.LBB0_6
.LBB0_59:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 55 25                         # source.c:55:25
	fmv.s	fa0, fa5
	mv	s6, ra
	call	sqrtf
.Ltmp6:
	.loc	0 0 25                          # source.c:0:25
	mv	ra, s6
	ld	s6, 80(sp)                      # 8-byte Folded Reload
	j	.LBB0_7
.LBB0_60:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 55 25                         # source.c:55:25
	fmv.s	fa0, fa5
	mv	s6, ra
	call	sqrtf
.Ltmp7:
	.loc	0 0 25                          # source.c:0:25
	mv	ra, s6
	ld	s6, 80(sp)                      # 8-byte Folded Reload
	j	.LBB0_8
.LBB0_61:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 55 25                         # source.c:55:25
	fmv.s	fa0, fa5
	mv	s3, ra
	call	sqrtf
.Ltmp8:
	.loc	0 0 25                          # source.c:0:25
	mv	ra, s3
	j	.LBB0_9
.LBB0_62:
	.loc	0 286 1 epilogue_begin is_stmt 1 # source.c:286:1
	ld	ra, 232(sp)                     # 8-byte Folded Reload
	ld	s0, 224(sp)                     # 8-byte Folded Reload
	ld	s1, 216(sp)                     # 8-byte Folded Reload
	ld	s2, 208(sp)                     # 8-byte Folded Reload
	ld	s3, 200(sp)                     # 8-byte Folded Reload
	ld	s4, 192(sp)                     # 8-byte Folded Reload
	ld	s5, 184(sp)                     # 8-byte Folded Reload
	ld	s6, 176(sp)                     # 8-byte Folded Reload
	ld	s7, 168(sp)                     # 8-byte Folded Reload
	ld	s8, 160(sp)                     # 8-byte Folded Reload
	ld	s9, 152(sp)                     # 8-byte Folded Reload
	ld	s10, 144(sp)                    # 8-byte Folded Reload
	ld	s11, 136(sp)                    # 8-byte Folded Reload
	fld	fs0, 128(sp)                    # 8-byte Folded Reload
	fld	fs1, 120(sp)                    # 8-byte Folded Reload
	fld	fs2, 112(sp)                    # 8-byte Folded Reload
	fld	fs3, 104(sp)                    # 8-byte Folded Reload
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
	addi	sp, sp, 240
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

	.type	DG,@object                      # @DG
	.section	.bss.DG,"aw",@nobits
	.globl	DG
	.p2align	2, 0x0
DG:
	.zero	128
	.size	DG, 128

	.type	DB,@object                      # @DB
	.section	.bss.DB,"aw",@nobits
	.globl	DB
	.p2align	2, 0x0
DB:
	.zero	128
	.size	DB, 128

	.type	.L_MergedGlobals,@object        # @_MergedGlobals
	.section	.bss..L_MergedGlobals,"aw",@nobits
	.p2align	2, 0x0
.L_MergedGlobals:
	.zero	640
	.size	.L_MergedGlobals, 640

	.globl	bn_var
.set bn_var, .L_MergedGlobals
	.size	bn_var, 128
	.globl	invstd
.set invstd, .L_MergedGlobals+128
	.size	invstd, 128
	.globl	bn_gamma
.set bn_gamma, .L_MergedGlobals+256
	.size	bn_gamma, 128
	.globl	S2
.set S2, .L_MergedGlobals+384
	.size	S2, 128
	.globl	S1
.set S1, .L_MergedGlobals+512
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
	.asciz	"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/vggnet_20261116/validation_rvv/33c1aa7d1fe6d7e904590406e74b256c14b7a3e19deb147037a471373d41b508" # string offset=114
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
