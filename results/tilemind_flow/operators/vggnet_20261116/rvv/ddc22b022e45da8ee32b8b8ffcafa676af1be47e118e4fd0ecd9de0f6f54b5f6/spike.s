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
	.file	0 "/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/vggnet_20261116/validation_rvv/ddc22b022e45da8ee32b8b8ffcafa676af1be47e118e4fd0ecd9de0f6f54b5f6" "source.c" md5 0x8aaf70d9893fb81065af924e37ff5cc3
	.loc	0 28 0                          # source.c:28:0
	.cfi_sections .debug_frame
	.cfi_startproc
# %bb.0:
	addi	sp, sp, -128
	.cfi_def_cfa_offset 128
	sd	ra, 120(sp)                     # 8-byte Folded Spill
	sd	s0, 112(sp)                     # 8-byte Folded Spill
	sd	s1, 104(sp)                     # 8-byte Folded Spill
	sd	s2, 96(sp)                      # 8-byte Folded Spill
	sd	s3, 88(sp)                      # 8-byte Folded Spill
	sd	s4, 80(sp)                      # 8-byte Folded Spill
	sd	s5, 72(sp)                      # 8-byte Folded Spill
	sd	s6, 64(sp)                      # 8-byte Folded Spill
	sd	s7, 56(sp)                      # 8-byte Folded Spill
	sd	s8, 48(sp)                      # 8-byte Folded Spill
	sd	s9, 40(sp)                      # 8-byte Folded Spill
	sd	s10, 32(sp)                     # 8-byte Folded Spill
	sd	s11, 24(sp)                     # 8-byte Folded Spill
	fsd	fs0, 16(sp)                     # 8-byte Folded Spill
	fsd	fs1, 8(sp)                      # 8-byte Folded Spill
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
	li	s3, 0
	li	t3, 0
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(I)
	li	a6, 1
.Lpcrel_hi1:
	auipc	a2, %pcrel_hi(Y)
	lui	a3, 17
	li	s4, 8
.Lpcrel_hi2:
	auipc	a4, %pcrel_hi(.L_MergedGlobals)
.Lpcrel_hi3:
	auipc	a5, %pcrel_hi(.LCPI0_0)
	lui	a1, 260096
	li	s0, 128
	lui	s1, 1
	addi	s9, a0, %pcrel_lo(.Lpcrel_hi0)
	slli	a6, a6, 11
	addi	s8, a2, %pcrel_lo(.Lpcrel_hi1)
	addiw	a0, a3, -2048
	addi	s5, a4, %pcrel_lo(.Lpcrel_hi2)
	fld	fs0, %pcrel_lo(.Lpcrel_hi3)(a5)
	fmv.w.x	fs1, a1
	add	s6, s9, a6
	add	s7, s8, a6
	add	s8, s8, a0
	add	s9, s9, a0
	lui	s10, 32
	li	s11, 32
	li	t4, 4
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_10 Depth 2
                                        #       Child Loop BB0_11 Depth 3
                                        #         Child Loop BB0_12 Depth 4
                                        #     Child Loop BB0_16 Depth 2
                                        #       Child Loop BB0_17 Depth 3
                                        #         Child Loop BB0_18 Depth 4
.Ltmp0:
	.loc	0 58 33 prologue_end            # source.c:58:33
	slli	s2, s3, 2
	add	s2, s2, s5
	flw	fa5, 0(s2)
	fcvt.d.s	fa5, fa5
	.loc	0 58 49 is_stmt 0               # source.c:58:49
	fadd.d	fa5, fa5, fs0
	.loc	0 58 33                         # source.c:58:33
	fcvt.s.d	fa5, fa5
	.loc	0 58 27                         # source.c:58:27
	fsqrt.s	fa0, fa5
	.loc	0 58 25                         # source.c:58:25
	feq.s	a0, fa0, fa0
	beqz	a0, .LBB0_22
.LBB0_2:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 58 33                         # source.c:58:33
	flw	fa5, 4(s2)
	.loc	0 58 25                         # source.c:58:25
	fdiv.s	fa4, fs1, fa0
	.loc	0 58 33                         # source.c:58:33
	fcvt.d.s	fa5, fa5
	.loc	0 58 49                         # source.c:58:49
	fadd.d	fa5, fa5, fs0
	.loc	0 58 33                         # source.c:58:33
	fcvt.s.d	fa5, fa5
	.loc	0 58 27                         # source.c:58:27
	fsqrt.s	fa0, fa5
	.loc	0 58 25                         # source.c:58:25
	feq.s	a0, fa0, fa0
	.loc	0 58 18                         # source.c:58:18
	fsw	fa4, 128(s2)
	.loc	0 58 25                         # source.c:58:25
	beqz	a0, .LBB0_23
.LBB0_3:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a0, s3, 1
	.loc	0 58 33                         # source.c:58:33
	flw	fa5, 8(s2)
	.loc	0 58 25                         # source.c:58:25
	fdiv.s	fa4, fs1, fa0
	.loc	0 58 7                          # source.c:58:7
	slli	a0, a0, 2
	add	a0, a0, s5
	.loc	0 58 33                         # source.c:58:33
	fcvt.d.s	fa5, fa5
	.loc	0 58 49                         # source.c:58:49
	fadd.d	fa5, fa5, fs0
	.loc	0 58 33                         # source.c:58:33
	fcvt.s.d	fa5, fa5
	.loc	0 58 27                         # source.c:58:27
	fsqrt.s	fa0, fa5
	.loc	0 58 25                         # source.c:58:25
	feq.s	a1, fa0, fa0
	.loc	0 58 18                         # source.c:58:18
	fsw	fa4, 128(a0)
	.loc	0 58 25                         # source.c:58:25
	beqz	a1, .LBB0_24
.LBB0_4:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a0, s3, 2
	.loc	0 58 33                         # source.c:58:33
	flw	fa5, 12(s2)
	.loc	0 58 25                         # source.c:58:25
	fdiv.s	fa4, fs1, fa0
	.loc	0 58 7                          # source.c:58:7
	slli	a0, a0, 2
	add	a0, a0, s5
	.loc	0 58 33                         # source.c:58:33
	fcvt.d.s	fa5, fa5
	.loc	0 58 49                         # source.c:58:49
	fadd.d	fa5, fa5, fs0
	.loc	0 58 33                         # source.c:58:33
	fcvt.s.d	fa5, fa5
	.loc	0 58 27                         # source.c:58:27
	fsqrt.s	fa0, fa5
	.loc	0 58 25                         # source.c:58:25
	feq.s	a1, fa0, fa0
	.loc	0 58 18                         # source.c:58:18
	fsw	fa4, 128(a0)
	.loc	0 58 25                         # source.c:58:25
	beqz	a1, .LBB0_25
.LBB0_5:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a0, s3, 3
	.loc	0 58 33                         # source.c:58:33
	flw	fa5, 16(s2)
	.loc	0 58 25                         # source.c:58:25
	fdiv.s	fa4, fs1, fa0
	.loc	0 58 7                          # source.c:58:7
	slli	a0, a0, 2
	add	a0, a0, s5
	.loc	0 58 33                         # source.c:58:33
	fcvt.d.s	fa5, fa5
	.loc	0 58 49                         # source.c:58:49
	fadd.d	fa5, fa5, fs0
	.loc	0 58 33                         # source.c:58:33
	fcvt.s.d	fa5, fa5
	.loc	0 58 27                         # source.c:58:27
	fsqrt.s	fa0, fa5
	.loc	0 58 25                         # source.c:58:25
	feq.s	a1, fa0, fa0
	.loc	0 58 18                         # source.c:58:18
	fsw	fa4, 128(a0)
	.loc	0 58 25                         # source.c:58:25
	beqz	a1, .LBB0_26
.LBB0_6:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a0, s3, 4
	.loc	0 58 33                         # source.c:58:33
	flw	fa5, 20(s2)
	.loc	0 58 25                         # source.c:58:25
	fdiv.s	fa4, fs1, fa0
	.loc	0 58 7                          # source.c:58:7
	slli	a0, a0, 2
	add	a0, a0, s5
	.loc	0 58 33                         # source.c:58:33
	fcvt.d.s	fa5, fa5
	.loc	0 58 49                         # source.c:58:49
	fadd.d	fa5, fa5, fs0
	.loc	0 58 33                         # source.c:58:33
	fcvt.s.d	fa5, fa5
	.loc	0 58 27                         # source.c:58:27
	fsqrt.s	fa0, fa5
	.loc	0 58 25                         # source.c:58:25
	feq.s	a1, fa0, fa0
	.loc	0 58 18                         # source.c:58:18
	fsw	fa4, 128(a0)
	.loc	0 58 25                         # source.c:58:25
	beqz	a1, .LBB0_27
.LBB0_7:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a0, s3, 5
	.loc	0 58 33                         # source.c:58:33
	flw	fa5, 24(s2)
	.loc	0 58 25                         # source.c:58:25
	fdiv.s	fa4, fs1, fa0
	.loc	0 58 7                          # source.c:58:7
	slli	a0, a0, 2
	add	a0, a0, s5
	.loc	0 58 33                         # source.c:58:33
	fcvt.d.s	fa5, fa5
	.loc	0 58 49                         # source.c:58:49
	fadd.d	fa5, fa5, fs0
	.loc	0 58 33                         # source.c:58:33
	fcvt.s.d	fa5, fa5
	.loc	0 58 27                         # source.c:58:27
	fsqrt.s	fa0, fa5
	.loc	0 58 25                         # source.c:58:25
	feq.s	a1, fa0, fa0
	.loc	0 58 18                         # source.c:58:18
	fsw	fa4, 128(a0)
	.loc	0 58 25                         # source.c:58:25
	beqz	a1, .LBB0_28
.LBB0_8:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a0, s3, 6
	.loc	0 58 33                         # source.c:58:33
	flw	fa5, 28(s2)
	.loc	0 58 25                         # source.c:58:25
	fdiv.s	fa4, fs1, fa0
	.loc	0 58 7                          # source.c:58:7
	slli	a0, a0, 2
	add	a0, a0, s5
	.loc	0 58 33                         # source.c:58:33
	fcvt.d.s	fa5, fa5
	.loc	0 58 49                         # source.c:58:49
	fadd.d	fa5, fa5, fs0
	.loc	0 58 33                         # source.c:58:33
	fcvt.s.d	fa5, fa5
	.loc	0 58 27                         # source.c:58:27
	fsqrt.s	fa0, fa5
	.loc	0 58 25                         # source.c:58:25
	feq.s	a1, fa0, fa0
	.loc	0 58 18                         # source.c:58:18
	fsw	fa4, 128(a0)
	.loc	0 58 25                         # source.c:58:25
	beqz	a1, .LBB0_29
.LBB0_9:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a0, s3, 7
	.loc	0 58 25                         # source.c:58:25
	fdiv.s	fa5, fs1, fa0
	.loc	0 58 7                          # source.c:58:7
	slli	a0, a0, 2
	add	a0, a0, s5
	.loc	0 58 18                         # source.c:58:18
	fsw	fa5, 128(a0)
	mv	a6, s7
	mv	a7, s6
	mv	t0, s3
.LBB0_10:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_11 Depth 3
                                        #         Child Loop BB0_12 Depth 4
	.loc	0 0 18                          # source.c:0:18
	li	t1, 0
	slli	a4, t0, 2
	add	a4, a4, s5
	mv	t2, a6
	mv	a3, a7
.LBB0_11:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_12 Depth 4
	li	a0, 16
	mv	a5, t2
	mv	a1, a3
.LBB0_12:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 73 19 is_stmt 1               # source.c:73:19
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 78 69                         # source.c:78:69
	flw	fa5, 256(a4)
	.loc	0 79 21                         # source.c:79:21
	addi	a2, a1, -2048
	.loc	0 78 21                         # source.c:78:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 79 21                         # source.c:79:21
	#APP
	vlse32.v	v2, (a2), s0
	#NO_APP
	.loc	0 80 69                         # source.c:80:69
	flw	fa5, 384(a4)
	.loc	0 80 21 is_stmt 0               # source.c:80:21
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	.loc	0 81 21 is_stmt 1               # source.c:81:21
	#APP
	vfsub.vv	v4, v2, v3
	#NO_APP
	.loc	0 82 21                         # source.c:82:21
	#APP
	vfmul.vv	v2, v1, v4
	#NO_APP
	.loc	0 83 69                         # source.c:83:69
	flw	fa5, 128(a4)
	.loc	0 83 21 is_stmt 0               # source.c:83:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 84 21 is_stmt 1               # source.c:84:21
	#APP
	vfmul.vv	v3, v2, v1
	#NO_APP
	.loc	0 85 69                         # source.c:85:69
	flw	fa5, 512(a4)
	.loc	0 85 21 is_stmt 0               # source.c:85:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 86 21 is_stmt 1               # source.c:86:21
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 87 21                         # source.c:87:21
	addi	a2, a5, -2048
	#APP
	vsse32.v	v2, (a2), s0
	#NO_APP
	.loc	0 78 69                         # source.c:78:69
	flw	fa5, 256(a4)
	.loc	0 78 21 is_stmt 0               # source.c:78:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 79 21 is_stmt 1               # source.c:79:21
	#APP
	vlse32.v	v2, (a1), s0
	#NO_APP
	.loc	0 80 69                         # source.c:80:69
	flw	fa5, 384(a4)
	.loc	0 80 21 is_stmt 0               # source.c:80:21
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	.loc	0 81 21 is_stmt 1               # source.c:81:21
	#APP
	vfsub.vv	v4, v2, v3
	#NO_APP
	.loc	0 82 21                         # source.c:82:21
	#APP
	vfmul.vv	v2, v1, v4
	#NO_APP
	.loc	0 83 69                         # source.c:83:69
	flw	fa5, 128(a4)
	.loc	0 83 21 is_stmt 0               # source.c:83:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 84 21 is_stmt 1               # source.c:84:21
	#APP
	vfmul.vv	v3, v2, v1
	#NO_APP
	.loc	0 85 69                         # source.c:85:69
	flw	fa5, 512(a4)
	.loc	0 85 21 is_stmt 0               # source.c:85:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 86 21 is_stmt 1               # source.c:86:21
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 87 21                         # source.c:87:21
	#APP
	vsse32.v	v2, (a5), s0
	#NO_APP
	.loc	0 67 35                         # source.c:67:35
	add	a1, a1, s1
	addi	a0, a0, -1
	add	a5, a5, s1
	.loc	0 67 11 is_stmt 0               # source.c:67:11
	bnez	a0, .LBB0_12
# %bb.13:                               #   in Loop: Header=BB0_11 Depth=3
	.loc	0 65 37 is_stmt 1               # source.c:65:37
	addi	t1, t1, 1
	.loc	0 65 9 is_stmt 0                # source.c:65:9
	add	a3, a3, s10
	add	t2, t2, s10
	bne	t1, s11, .LBB0_11
# %bb.14:                               #   in Loop: Header=BB0_10 Depth=2
	.loc	0 63 49 is_stmt 1               # source.c:63:49
	addi	t0, t0, 1
	.loc	0 63 7 is_stmt 0                # source.c:63:7
	addi	a7, a7, 4
	addi	a6, a6, 4
	bne	t0, s4, .LBB0_10
# %bb.15:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 7                           # source.c:0:7
	mv	a6, s9
	mv	a7, s8
	mv	t0, s3
.LBB0_16:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_17 Depth 3
                                        #         Child Loop BB0_18 Depth 4
	li	t1, 0
	slli	a4, t0, 2
	add	a4, a4, s5
	mv	t2, a6
	mv	a3, a7
.LBB0_17:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_16 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_18 Depth 4
	li	a0, 16
	mv	a5, t2
	mv	a1, a3
.LBB0_18:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_16 Depth=2
                                        #       Parent Loop BB0_17 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 73 19 is_stmt 1               # source.c:73:19
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 78 69                         # source.c:78:69
	flw	fa5, 256(a4)
	.loc	0 79 21                         # source.c:79:21
	addi	a2, a5, -2048
	.loc	0 78 21                         # source.c:78:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 79 21                         # source.c:79:21
	#APP
	vlse32.v	v2, (a2), s0
	#NO_APP
	.loc	0 80 69                         # source.c:80:69
	flw	fa5, 384(a4)
	.loc	0 80 21 is_stmt 0               # source.c:80:21
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	.loc	0 81 21 is_stmt 1               # source.c:81:21
	#APP
	vfsub.vv	v4, v2, v3
	#NO_APP
	.loc	0 82 21                         # source.c:82:21
	#APP
	vfmul.vv	v2, v1, v4
	#NO_APP
	.loc	0 83 69                         # source.c:83:69
	flw	fa5, 128(a4)
	.loc	0 83 21 is_stmt 0               # source.c:83:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 84 21 is_stmt 1               # source.c:84:21
	#APP
	vfmul.vv	v3, v2, v1
	#NO_APP
	.loc	0 85 69                         # source.c:85:69
	flw	fa5, 512(a4)
	.loc	0 85 21 is_stmt 0               # source.c:85:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 86 21 is_stmt 1               # source.c:86:21
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 87 21                         # source.c:87:21
	addi	a2, a1, -2048
	#APP
	vsse32.v	v2, (a2), s0
	#NO_APP
	.loc	0 78 69                         # source.c:78:69
	flw	fa5, 256(a4)
	.loc	0 78 21 is_stmt 0               # source.c:78:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 79 21 is_stmt 1               # source.c:79:21
	#APP
	vlse32.v	v2, (a5), s0
	#NO_APP
	.loc	0 80 69                         # source.c:80:69
	flw	fa5, 384(a4)
	.loc	0 80 21 is_stmt 0               # source.c:80:21
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	.loc	0 81 21 is_stmt 1               # source.c:81:21
	#APP
	vfsub.vv	v4, v2, v3
	#NO_APP
	.loc	0 82 21                         # source.c:82:21
	#APP
	vfmul.vv	v2, v1, v4
	#NO_APP
	.loc	0 83 69                         # source.c:83:69
	flw	fa5, 128(a4)
	.loc	0 83 21 is_stmt 0               # source.c:83:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 84 21 is_stmt 1               # source.c:84:21
	#APP
	vfmul.vv	v3, v2, v1
	#NO_APP
	.loc	0 85 69                         # source.c:85:69
	flw	fa5, 512(a4)
	.loc	0 85 21 is_stmt 0               # source.c:85:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 86 21 is_stmt 1               # source.c:86:21
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 87 21                         # source.c:87:21
	#APP
	vsse32.v	v2, (a1), s0
	#NO_APP
	.loc	0 67 35                         # source.c:67:35
	addi	a0, a0, -1
	add	a1, a1, s1
	add	a5, a5, s1
	.loc	0 67 11 is_stmt 0               # source.c:67:11
	bnez	a0, .LBB0_18
# %bb.19:                               #   in Loop: Header=BB0_17 Depth=3
	.loc	0 65 37 is_stmt 1               # source.c:65:37
	addi	t1, t1, 1
	.loc	0 65 9 is_stmt 0                # source.c:65:9
	add	a3, a3, s10
	add	t2, t2, s10
	bne	t1, s11, .LBB0_17
# %bb.20:                               #   in Loop: Header=BB0_16 Depth=2
	.loc	0 63 49 is_stmt 1               # source.c:63:49
	addi	t0, t0, 1
	.loc	0 63 7 is_stmt 0                # source.c:63:7
	addi	a7, a7, 4
	addi	a6, a6, 4
	bne	t0, s4, .LBB0_16
# %bb.21:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 54 27 is_stmt 1               # source.c:54:27
	addiw	t3, t3, 1
	.loc	0 54 3 is_stmt 0                # source.c:54:3
	addi	s3, s3, 8
	addi	s4, s4, 8
	addi	s6, s6, 32
	addi	s7, s7, 32
	addi	s8, s8, 32
	addi	s9, s9, 32
	bne	t3, t4, .LBB0_1
	j	.LBB0_30
.LBB0_22:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 58 25 is_stmt 1               # source.c:58:25
	fmv.s	fa0, fa5
	sd	t3, 0(sp)                       # 8-byte Folded Spill
	call	sqrtf
.Ltmp1:
	.loc	0 0 25 is_stmt 0                # source.c:0:25
	li	t4, 4
	ld	t3, 0(sp)                       # 8-byte Folded Reload
	j	.LBB0_2
.LBB0_23:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 58 25                         # source.c:58:25
	fmv.s	fa0, fa5
	sd	t3, 0(sp)                       # 8-byte Folded Spill
	call	sqrtf
.Ltmp2:
	.loc	0 0 25                          # source.c:0:25
	li	t4, 4
	ld	t3, 0(sp)                       # 8-byte Folded Reload
	j	.LBB0_3
.LBB0_24:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 58 25                         # source.c:58:25
	fmv.s	fa0, fa5
	sd	t3, 0(sp)                       # 8-byte Folded Spill
	call	sqrtf
.Ltmp3:
	.loc	0 0 25                          # source.c:0:25
	li	t4, 4
	ld	t3, 0(sp)                       # 8-byte Folded Reload
	j	.LBB0_4
.LBB0_25:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 58 25                         # source.c:58:25
	fmv.s	fa0, fa5
	sd	t3, 0(sp)                       # 8-byte Folded Spill
	call	sqrtf
.Ltmp4:
	.loc	0 0 25                          # source.c:0:25
	li	t4, 4
	ld	t3, 0(sp)                       # 8-byte Folded Reload
	j	.LBB0_5
.LBB0_26:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 58 25                         # source.c:58:25
	fmv.s	fa0, fa5
	sd	t3, 0(sp)                       # 8-byte Folded Spill
	call	sqrtf
.Ltmp5:
	.loc	0 0 25                          # source.c:0:25
	li	t4, 4
	ld	t3, 0(sp)                       # 8-byte Folded Reload
	j	.LBB0_6
.LBB0_27:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 58 25                         # source.c:58:25
	fmv.s	fa0, fa5
	sd	t3, 0(sp)                       # 8-byte Folded Spill
	call	sqrtf
.Ltmp6:
	.loc	0 0 25                          # source.c:0:25
	li	t4, 4
	ld	t3, 0(sp)                       # 8-byte Folded Reload
	j	.LBB0_7
.LBB0_28:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 58 25                         # source.c:58:25
	fmv.s	fa0, fa5
	sd	t3, 0(sp)                       # 8-byte Folded Spill
	call	sqrtf
.Ltmp7:
	.loc	0 0 25                          # source.c:0:25
	li	t4, 4
	ld	t3, 0(sp)                       # 8-byte Folded Reload
	j	.LBB0_8
.LBB0_29:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 58 25                         # source.c:58:25
	fmv.s	fa0, fa5
	mv	s2, t3
	call	sqrtf
.Ltmp8:
	.loc	0 0 25                          # source.c:0:25
	li	t4, 4
	mv	t3, s2
	j	.LBB0_9
.LBB0_30:
	.loc	0 121 1 epilogue_begin is_stmt 1 # source.c:121:1
	ld	ra, 120(sp)                     # 8-byte Folded Reload
	ld	s0, 112(sp)                     # 8-byte Folded Reload
	ld	s1, 104(sp)                     # 8-byte Folded Reload
	ld	s2, 96(sp)                      # 8-byte Folded Reload
	ld	s3, 88(sp)                      # 8-byte Folded Reload
	ld	s4, 80(sp)                      # 8-byte Folded Reload
	ld	s5, 72(sp)                      # 8-byte Folded Reload
	ld	s6, 64(sp)                      # 8-byte Folded Reload
	ld	s7, 56(sp)                      # 8-byte Folded Reload
	ld	s8, 48(sp)                      # 8-byte Folded Reload
	ld	s9, 40(sp)                      # 8-byte Folded Reload
	ld	s10, 32(sp)                     # 8-byte Folded Reload
	ld	s11, 24(sp)                     # 8-byte Folded Reload
	fld	fs0, 16(sp)                     # 8-byte Folded Reload
	fld	fs1, 8(sp)                      # 8-byte Folded Reload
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
	addi	sp, sp, 128
	.cfi_def_cfa_offset 0
	ret
.Ltmp9:
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
	.cfi_endproc
                                        # -- End function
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

	.type	Xnorm,@object                   # @Xnorm
	.section	.bss.Xnorm,"aw",@nobits
	.globl	Xnorm
	.p2align	2, 0x0
Xnorm:
	.zero	4194304
	.size	Xnorm, 4194304

	.type	DY,@object                      # @DY
	.section	.bss.DY,"aw",@nobits
	.globl	DY
	.p2align	2, 0x0
DY:
	.zero	4194304
	.size	DY, 4194304

	.type	DX,@object                      # @DX
	.section	.bss.DX,"aw",@nobits
	.globl	DX
	.p2align	2, 0x0
DX:
	.zero	4194304
	.size	DX, 4194304

	.type	DXnorm,@object                  # @DXnorm
	.section	.bss.DXnorm,"aw",@nobits
	.globl	DXnorm
	.p2align	2, 0x0
DXnorm:
	.zero	4194304
	.size	DXnorm, 4194304

	.type	bn_mean,@object                 # @bn_mean
	.section	.bss.bn_mean,"aw",@nobits
	.globl	bn_mean
	.p2align	2, 0x0
bn_mean:
	.zero	128
	.size	bn_mean, 128

	.type	bn_var,@object                  # @bn_var
	.section	.bss.bn_var,"aw",@nobits
	.globl	bn_var
	.p2align	2, 0x0
bn_var:
	.zero	128
	.size	bn_var, 128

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

	.type	S1,@object                      # @S1
	.section	.bss.S1,"aw",@nobits
	.globl	S1
	.p2align	2, 0x0
S1:
	.zero	128
	.size	S1, 128

	.type	S2,@object                      # @S2
	.section	.bss.S2,"aw",@nobits
	.globl	S2
	.p2align	2, 0x0
S2:
	.zero	128
	.size	S2, 128

	.type	.L_MergedGlobals,@object        # @_MergedGlobals
	.section	.bss..L_MergedGlobals,"aw",@nobits
	.p2align	2, 0x0
.L_MergedGlobals:
	.zero	640
	.size	.L_MergedGlobals, 640

	.globl	running_var
.set running_var, .L_MergedGlobals
	.size	running_var, 128
	.globl	invstd
.set invstd, .L_MergedGlobals+128
	.size	invstd, 128
	.globl	bn_gamma
.set bn_gamma, .L_MergedGlobals+256
	.size	bn_gamma, 128
	.globl	running_mean
.set running_mean, .L_MergedGlobals+384
	.size	running_mean, 128
	.globl	bn_beta
.set bn_beta, .L_MergedGlobals+512
	.size	bn_beta, 128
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
	.asciz	"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/vggnet_20261116/validation_rvv/ddc22b022e45da8ee32b8b8ffcafa676af1be47e118e4fd0ecd9de0f6f54b5f6" # string offset=114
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
	.addrsig_sym Y
	.addrsig_sym .L_MergedGlobals
	.section	.debug_line,"",@progbits
.Lline_table_start0:
