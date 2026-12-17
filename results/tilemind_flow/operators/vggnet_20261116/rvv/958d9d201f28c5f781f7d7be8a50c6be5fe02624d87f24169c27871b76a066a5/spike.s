	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"source.c"
	.section	.rodata.cst4,"aM",@progbits,4
	.p2align	2, 0x0                          # -- Begin function kernel
.LCPI0_0:
	.word	0x3f666666                      # float 0.899999976
.LCPI0_1:
	.word	0x3dcccccd                      # float 0.100000001
.LCPI0_3:
	.word	0x3f800100                      # float 1.00003052
	.section	.rodata.cst8,"aM",@progbits,8
	.p2align	3, 0x0
.LCPI0_2:
	.quad	0x3ee4f8b588e368f1              # double 1.0000000000000001E-5
	.section	.text.kernel,"ax",@progbits
	.globl	kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
.Lfunc_begin0:
	.file	0 "/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/vggnet_20261116/validation_rvv/958d9d201f28c5f781f7d7be8a50c6be5fe02624d87f24169c27871b76a066a5" "source.c" md5 0xc929b7de5c4e43412cdf71adee533fcd
	.loc	0 28 0                          # source.c:28:0
	.cfi_sections .debug_frame
	.cfi_startproc
# %bb.0:
	addi	sp, sp, -224
	.cfi_def_cfa_offset 224
	sd	ra, 216(sp)                     # 8-byte Folded Spill
	sd	s0, 208(sp)                     # 8-byte Folded Spill
	sd	s1, 200(sp)                     # 8-byte Folded Spill
	sd	s2, 192(sp)                     # 8-byte Folded Spill
	sd	s3, 184(sp)                     # 8-byte Folded Spill
	sd	s4, 176(sp)                     # 8-byte Folded Spill
	sd	s5, 168(sp)                     # 8-byte Folded Spill
	sd	s6, 160(sp)                     # 8-byte Folded Spill
	sd	s7, 152(sp)                     # 8-byte Folded Spill
	sd	s8, 144(sp)                     # 8-byte Folded Spill
	sd	s9, 136(sp)                     # 8-byte Folded Spill
	sd	s10, 128(sp)                    # 8-byte Folded Spill
	sd	s11, 120(sp)                    # 8-byte Folded Spill
	fsd	fs0, 112(sp)                    # 8-byte Folded Spill
	fsd	fs1, 104(sp)                    # 8-byte Folded Spill
	fsd	fs2, 96(sp)                     # 8-byte Folded Spill
	fsd	fs3, 88(sp)                     # 8-byte Folded Spill
	fsd	fs4, 80(sp)                     # 8-byte Folded Spill
	fsd	fs5, 72(sp)                     # 8-byte Folded Spill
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
	li	s2, 0
	li	s3, 0
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(I)
	lui	s5, 1
	lui	a1, 2
	lui	a2, 3
	li	s4, 4
.Lpcrel_hi1:
	auipc	a3, %pcrel_hi(Xnorm)
.Lpcrel_hi2:
	auipc	a4, %pcrel_hi(Y)
	fmv.w.x	fs0, zero
.Lpcrel_hi3:
	auipc	a5, %pcrel_hi(.L_MergedGlobals)
	lui	s8, 32
	li	s6, 32
	lui	s1, 229376
	lui	s0, 260096
	lui	t4, 4
	addi	s7, a0, %pcrel_lo(.Lpcrel_hi0)
	addiw	a0, s5, 64
	addiw	a1, a1, 64
	addiw	a2, a2, 64
	addi	t5, a3, %pcrel_lo(.Lpcrel_hi1)
	addi	t6, a4, %pcrel_lo(.Lpcrel_hi2)
	addi	s9, a5, %pcrel_lo(.Lpcrel_hi3)
	fmv.w.x	fs1, s1
	fmv.w.x	fs2, s0
	add	ra, s7, a0
	add	t0, s7, a1
	add	a1, s7, a2
	addi	a0, s9, 128
	sd	a0, 40(sp)                      # 8-byte Folded Spill
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
                                        #     Child Loop BB0_6 Depth 2
                                        #       Child Loop BB0_7 Depth 3
                                        #     Child Loop BB0_10 Depth 2
                                        #       Child Loop BB0_11 Depth 3
                                        #     Child Loop BB0_14 Depth 2
                                        #       Child Loop BB0_15 Depth 3
                                        #     Child Loop BB0_18 Depth 2
                                        #       Child Loop BB0_19 Depth 3
                                        #     Child Loop BB0_22 Depth 2
                                        #       Child Loop BB0_23 Depth 3
                                        #     Child Loop BB0_26 Depth 2
                                        #       Child Loop BB0_27 Depth 3
                                        #     Child Loop BB0_30 Depth 2
                                        #       Child Loop BB0_31 Depth 3
                                        #     Child Loop BB0_38 Depth 2
                                        #       Child Loop BB0_39 Depth 3
                                        #         Child Loop BB0_40 Depth 4
	li	a3, 0
.Ltmp0:
	.loc	0 58 7 prologue_end             # source.c:58:7
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	.loc	0 61 51                         # source.c:61:51
	slli	a2, s2, 4
	.loc	0 78 50                         # source.c:78:50
	slli	a7, s3, 2
	.loc	0 60 9                          # source.c:60:9
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	.loc	0 61 51                         # source.c:61:51
	add	a6, s9, a2
	ld	a4, 40(sp)                      # 8-byte Folded Reload
	.loc	0 70 51                         # source.c:70:51
	add	a2, a2, a4
	.loc	0 61 9                          # source.c:61:9
	#APP
	vse32.v	v1, (a6)
	#NO_APP
	.loc	0 69 9                          # source.c:69:9
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	.loc	0 70 9                          # source.c:70:9
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	.loc	0 77 9                          # source.c:77:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 78 50                         # source.c:78:50
	add	a4, a4, a7
	flw	fa5, 0(a4)
	.loc	0 78 9 is_stmt 0                # source.c:78:9
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	.loc	0 56 14 is_stmt 1               # source.c:56:14
	slli	s11, s2, 2
	mv	s0, s7
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
	.loc	0 0 14 is_stmt 0                # source.c:0:14
	li	s1, 32
	mv	a5, s0
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 87 19 is_stmt 1               # source.c:87:19
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 92 21                         # source.c:92:21
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	.loc	0 93 21                         # source.c:93:21
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 92 21                         # source.c:92:21
	addi	a0, a5, 64
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 93 21                         # source.c:93:21
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 81 27                         # source.c:81:27
	addi	s1, s1, -1
	addi	a5, a5, 128
	.loc	0 81 11 is_stmt 0               # source.c:81:11
	bnez	s1, .LBB0_3
# %bb.4:                                #   in Loop: Header=BB0_2 Depth=2
	.loc	0 79 34 is_stmt 1               # source.c:79:34
	addi	a3, a3, 1
	.loc	0 79 9 is_stmt 0                # source.c:79:9
	add	s0, s0, s8
	bne	a3, s6, .LBB0_2
# %bb.5:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 9                           # source.c:0:9
	li	a3, 0
	.loc	0 113 9 is_stmt 1               # source.c:113:9
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 0(a4)
	.loc	0 77 9                          # source.c:77:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 78 50                         # source.c:78:50
	add	s10, s9, a7
	flw	fa5, 132(s10)
	.loc	0 78 9 is_stmt 0                # source.c:78:9
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	.loc	0 74 47 is_stmt 1               # source.c:74:47
	addi	s0, s3, 1
	mv	s1, ra
.LBB0_6:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_7 Depth 3
	.loc	0 0 47 is_stmt 0                # source.c:0:47
	li	a5, 32
	mv	a4, s1
.LBB0_7:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_6 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 87 19 is_stmt 1               # source.c:87:19
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 92 21                         # source.c:92:21
	addi	a0, a4, -64
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 93 21                         # source.c:93:21
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 92 21                         # source.c:92:21
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 93 21                         # source.c:93:21
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 81 27                         # source.c:81:27
	addi	a5, a5, -1
	addi	a4, a4, 128
	.loc	0 81 11 is_stmt 0               # source.c:81:11
	bnez	a5, .LBB0_7
# %bb.8:                                #   in Loop: Header=BB0_6 Depth=2
	.loc	0 79 34 is_stmt 1               # source.c:79:34
	addi	a3, a3, 1
	.loc	0 79 9 is_stmt 0                # source.c:79:9
	add	s1, s1, s8
	bne	a3, s6, .LBB0_6
# %bb.9:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 9                           # source.c:0:9
	li	a3, 0
	.loc	0 113 9 is_stmt 1               # source.c:113:9
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 132(s10)
	.loc	0 77 9                          # source.c:77:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 78 50                         # source.c:78:50
	flw	fa5, 136(s10)
	.loc	0 78 9 is_stmt 0                # source.c:78:9
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	.loc	0 74 47 is_stmt 1               # source.c:74:47
	addi	t1, s3, 2
	mv	s1, t0
.LBB0_10:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_11 Depth 3
	.loc	0 0 47 is_stmt 0                # source.c:0:47
	li	a5, 32
	mv	a4, s1
.LBB0_11:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 87 19 is_stmt 1               # source.c:87:19
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 92 21                         # source.c:92:21
	addi	a0, a4, -64
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 93 21                         # source.c:93:21
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 92 21                         # source.c:92:21
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 93 21                         # source.c:93:21
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 81 27                         # source.c:81:27
	addi	a5, a5, -1
	addi	a4, a4, 128
	.loc	0 81 11 is_stmt 0               # source.c:81:11
	bnez	a5, .LBB0_11
# %bb.12:                               #   in Loop: Header=BB0_10 Depth=2
	.loc	0 79 34 is_stmt 1               # source.c:79:34
	addi	a3, a3, 1
	.loc	0 79 9 is_stmt 0                # source.c:79:9
	add	s1, s1, s8
	bne	a3, s6, .LBB0_10
# %bb.13:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 9                           # source.c:0:9
	li	a3, 0
	.loc	0 113 9 is_stmt 1               # source.c:113:9
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 136(s10)
	.loc	0 77 9                          # source.c:77:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 78 50                         # source.c:78:50
	flw	fa5, 140(s10)
	.loc	0 78 9 is_stmt 0                # source.c:78:9
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	.loc	0 74 47 is_stmt 1               # source.c:74:47
	addi	t2, s3, 3
	mv	s1, a1
.LBB0_14:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_15 Depth 3
	.loc	0 0 47 is_stmt 0                # source.c:0:47
	li	a5, 32
	mv	a4, s1
.LBB0_15:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_14 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 87 19 is_stmt 1               # source.c:87:19
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 92 21                         # source.c:92:21
	addi	a0, a4, -64
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 93 21                         # source.c:93:21
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 92 21                         # source.c:92:21
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 93 21                         # source.c:93:21
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 81 27                         # source.c:81:27
	addi	a5, a5, -1
	addi	a4, a4, 128
	.loc	0 81 11 is_stmt 0               # source.c:81:11
	bnez	a5, .LBB0_15
# %bb.16:                               #   in Loop: Header=BB0_14 Depth=2
	.loc	0 79 34 is_stmt 1               # source.c:79:34
	addi	a3, a3, 1
	.loc	0 79 9 is_stmt 0                # source.c:79:9
	add	s1, s1, s8
	bne	a3, s6, .LBB0_14
# %bb.17:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 9                           # source.c:0:9
	li	a3, 0
	.loc	0 113 9 is_stmt 1               # source.c:113:9
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	.loc	0 125 51                        # source.c:125:51
	slli	s11, s11, 2
	addi	a0, s9, 256
.Lpcrel_hi4:
	auipc	a4, %pcrel_hi(.LCPI0_0)
.Lpcrel_hi5:
	auipc	a5, %pcrel_hi(.LCPI0_1)
	flw	fs4, %pcrel_lo(.Lpcrel_hi4)(a4)
	add	a4, a0, s11
	flw	fs3, %pcrel_lo(.Lpcrel_hi5)(a5)
	.loc	0 134 51                        # source.c:134:51
	add	a5, s9, s11
	.loc	0 113 9                         # source.c:113:9
	fsw	fa5, 140(s10)
	.loc	0 120 7                         # source.c:120:7
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	.loc	0 122 9                         # source.c:122:9
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 123 9                         # source.c:123:9
	#APP
	vfmv.v.f	v2, fs1
	#NO_APP
	.loc	0 124 9                         # source.c:124:9
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 125 9                         # source.c:125:9
	#APP
	vse32.v	v3, (a4)
	#NO_APP
	.loc	0 133 9                         # source.c:133:9
	#APP
	vfmv.v.f	v1, fs4
	#NO_APP
	sd	a5, 48(sp)                      # 8-byte Folded Spill
	.loc	0 134 51                        # source.c:134:51
	addi	a2, a5, 384
	.loc	0 134 9 is_stmt 0               # source.c:134:9
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	.loc	0 135 9 is_stmt 1               # source.c:135:9
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 136 9                         # source.c:136:9
	#APP
	vfmv.v.f	v1, fs3
	#NO_APP
	.loc	0 137 9                         # source.c:137:9
	#APP
	vle32.v	v2, (a4)
	#NO_APP
	.loc	0 138 9                         # source.c:138:9
	#APP
	vfmul.vv	v4, v1, v2
	#NO_APP
	.loc	0 139 9                         # source.c:139:9
	#APP
	vfadd.vv	v1, v3, v4
	#NO_APP
	.loc	0 140 9                         # source.c:140:9
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	.loc	0 147 9                         # source.c:147:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 148 50                        # source.c:148:50
	flw	fa5, 0(s10)
	.loc	0 148 9 is_stmt 0               # source.c:148:9
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	add	a2, a0, a7
	mv	s1, s7
.LBB0_18:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_19 Depth 3
	.loc	0 0 9                           # source.c:0:9
	li	a5, 32
	mv	a4, s1
.LBB0_19:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_18 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 157 19 is_stmt 1              # source.c:157:19
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 162 21                        # source.c:162:21
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 163 69                        # source.c:163:69
	flw	fa5, 0(a2)
	.loc	0 163 21 is_stmt 0              # source.c:163:21
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 164 21 is_stmt 1              # source.c:164:21
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 165 21                        # source.c:165:21
	#APP
	vfmul.vv	v1, v3, v3
	#NO_APP
	.loc	0 166 21                        # source.c:166:21
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 162 21                        # source.c:162:21
	addi	a0, a4, 64
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 163 69                        # source.c:163:69
	flw	fa5, 0(a2)
	.loc	0 163 21 is_stmt 0              # source.c:163:21
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 164 21 is_stmt 1              # source.c:164:21
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 165 21                        # source.c:165:21
	#APP
	vfmul.vv	v1, v3, v3
	#NO_APP
	.loc	0 166 21                        # source.c:166:21
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 151 27                        # source.c:151:27
	addi	a5, a5, -1
	addi	a4, a4, 128
	.loc	0 151 11 is_stmt 0              # source.c:151:11
	bnez	a5, .LBB0_19
# %bb.20:                               #   in Loop: Header=BB0_18 Depth=2
	.loc	0 149 34 is_stmt 1              # source.c:149:34
	addi	a3, a3, 1
	.loc	0 149 9 is_stmt 0               # source.c:149:9
	add	s1, s1, s8
	bne	a3, s6, .LBB0_18
# %bb.21:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 9                           # source.c:0:9
	li	a2, 0
	.loc	0 189 9 is_stmt 1               # source.c:189:9
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 0(s10)
	.loc	0 147 9                         # source.c:147:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 148 50                        # source.c:148:50
	flw	fa5, 4(s10)
	.loc	0 148 9 is_stmt 0               # source.c:148:9
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	mv	a3, ra
.LBB0_22:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_23 Depth 3
	.loc	0 0 9                           # source.c:0:9
	li	a4, 32
	mv	a5, a3
.LBB0_23:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_22 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 157 19 is_stmt 1              # source.c:157:19
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 162 21                        # source.c:162:21
	addi	a0, a5, -64
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 163 69                        # source.c:163:69
	flw	fa5, 260(s10)
	.loc	0 163 21 is_stmt 0              # source.c:163:21
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 164 21 is_stmt 1              # source.c:164:21
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 165 21                        # source.c:165:21
	#APP
	vfmul.vv	v1, v3, v3
	#NO_APP
	.loc	0 166 21                        # source.c:166:21
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 162 21                        # source.c:162:21
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	.loc	0 163 69                        # source.c:163:69
	flw	fa5, 260(s10)
	.loc	0 163 21 is_stmt 0              # source.c:163:21
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 164 21 is_stmt 1              # source.c:164:21
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 165 21                        # source.c:165:21
	#APP
	vfmul.vv	v1, v3, v3
	#NO_APP
	.loc	0 166 21                        # source.c:166:21
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 151 27                        # source.c:151:27
	addi	a4, a4, -1
	addi	a5, a5, 128
	.loc	0 151 11 is_stmt 0              # source.c:151:11
	bnez	a4, .LBB0_23
# %bb.24:                               #   in Loop: Header=BB0_22 Depth=2
	.loc	0 149 34 is_stmt 1              # source.c:149:34
	addi	a2, a2, 1
	.loc	0 149 9 is_stmt 0               # source.c:149:9
	add	a3, a3, s8
	bne	a2, s6, .LBB0_22
# %bb.25:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 9                           # source.c:0:9
	li	a2, 0
	.loc	0 189 9 is_stmt 1               # source.c:189:9
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 4(s10)
	.loc	0 147 9                         # source.c:147:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 148 50                        # source.c:148:50
	flw	fa5, 8(s10)
	.loc	0 148 9 is_stmt 0               # source.c:148:9
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	mv	a3, t0
.LBB0_26:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_27 Depth 3
	.loc	0 0 9                           # source.c:0:9
	li	a4, 32
	mv	a5, a3
.LBB0_27:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_26 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 157 19 is_stmt 1              # source.c:157:19
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 162 21                        # source.c:162:21
	addi	a0, a5, -64
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 163 69                        # source.c:163:69
	flw	fa5, 264(s10)
	.loc	0 163 21 is_stmt 0              # source.c:163:21
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 164 21 is_stmt 1              # source.c:164:21
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 165 21                        # source.c:165:21
	#APP
	vfmul.vv	v1, v3, v3
	#NO_APP
	.loc	0 166 21                        # source.c:166:21
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 162 21                        # source.c:162:21
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	.loc	0 163 69                        # source.c:163:69
	flw	fa5, 264(s10)
	.loc	0 163 21 is_stmt 0              # source.c:163:21
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 164 21 is_stmt 1              # source.c:164:21
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 165 21                        # source.c:165:21
	#APP
	vfmul.vv	v1, v3, v3
	#NO_APP
	.loc	0 166 21                        # source.c:166:21
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 151 27                        # source.c:151:27
	addi	a4, a4, -1
	addi	a5, a5, 128
	.loc	0 151 11 is_stmt 0              # source.c:151:11
	bnez	a4, .LBB0_27
# %bb.28:                               #   in Loop: Header=BB0_26 Depth=2
	.loc	0 149 34 is_stmt 1              # source.c:149:34
	addi	a2, a2, 1
	.loc	0 149 9 is_stmt 0               # source.c:149:9
	add	a3, a3, s8
	bne	a2, s6, .LBB0_26
# %bb.29:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 9                           # source.c:0:9
	li	a2, 0
	.loc	0 189 9 is_stmt 1               # source.c:189:9
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 8(s10)
	.loc	0 147 9                         # source.c:147:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 148 50                        # source.c:148:50
	flw	fa5, 12(s10)
	.loc	0 148 9 is_stmt 0               # source.c:148:9
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	mv	a3, a1
.LBB0_30:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_31 Depth 3
	.loc	0 0 9                           # source.c:0:9
	li	a4, 32
	mv	a5, a3
.LBB0_31:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_30 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 157 19 is_stmt 1              # source.c:157:19
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 162 21                        # source.c:162:21
	addi	a0, a5, -64
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 163 69                        # source.c:163:69
	flw	fa5, 268(s10)
	.loc	0 163 21 is_stmt 0              # source.c:163:21
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 164 21 is_stmt 1              # source.c:164:21
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 165 21                        # source.c:165:21
	#APP
	vfmul.vv	v1, v3, v3
	#NO_APP
	.loc	0 166 21                        # source.c:166:21
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 162 21                        # source.c:162:21
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	.loc	0 163 69                        # source.c:163:69
	flw	fa5, 268(s10)
	.loc	0 163 21 is_stmt 0              # source.c:163:21
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 164 21 is_stmt 1              # source.c:164:21
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 165 21                        # source.c:165:21
	#APP
	vfmul.vv	v1, v3, v3
	#NO_APP
	.loc	0 166 21                        # source.c:166:21
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 151 27                        # source.c:151:27
	addi	a4, a4, -1
	addi	a5, a5, 128
	.loc	0 151 11 is_stmt 0              # source.c:151:11
	bnez	a4, .LBB0_31
# %bb.32:                               #   in Loop: Header=BB0_30 Depth=2
	.loc	0 149 34 is_stmt 1              # source.c:149:34
	addi	a2, a2, 1
	.loc	0 149 9 is_stmt 0               # source.c:149:9
	add	a3, a3, s8
	bne	a2, s6, .LBB0_30
# %bb.33:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 189 9 is_stmt 1               # source.c:189:9
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	.loc	0 201 51                        # source.c:201:51
	addi	a0, s9, 512
	add	s11, s11, a0
	.loc	0 207 33                        # source.c:207:33
	add	a0, a0, a7
	.loc	0 189 9                         # source.c:189:9
	fsw	fa5, 12(s10)
	.loc	0 196 7                         # source.c:196:7
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	.loc	0 198 9                         # source.c:198:9
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	.loc	0 199 9                         # source.c:199:9
	#APP
	vfmv.v.f	v2, fs1
	#NO_APP
	.loc	0 200 9                         # source.c:200:9
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 201 9                         # source.c:201:9
	#APP
	vse32.v	v3, (s11)
	#NO_APP
	.loc	0 207 33                        # source.c:207:33
	flw	fa5, 0(a0)
.Lpcrel_hi6:
	auipc	a0, %pcrel_hi(.LCPI0_2)
	fld	fs5, %pcrel_lo(.Lpcrel_hi6)(a0)
	fcvt.d.s	fa5, fa5
	.loc	0 207 44 is_stmt 0              # source.c:207:44
	fadd.d	fa5, fa5, fs5
	.loc	0 207 33                        # source.c:207:33
	fcvt.s.d	fa5, fa5
	.loc	0 207 27                        # source.c:207:27
	fsqrt.s	fa0, fa5
	.loc	0 207 25                        # source.c:207:25
	feq.s	a0, fa0, fa0
	sd	t0, 64(sp)                      # 8-byte Folded Spill
	sd	a1, 56(sp)                      # 8-byte Folded Spill
	beqz	a0, .LBB0_44
.LBB0_34:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 207 33                        # source.c:207:33
	slli	s0, s0, 2
	add	s0, s0, s9
	flw	fa5, 512(s0)
	.loc	0 207 25                        # source.c:207:25
	fdiv.s	fa4, fs2, fa0
	.loc	0 207 33                        # source.c:207:33
	fcvt.d.s	fa5, fa5
	.loc	0 207 44                        # source.c:207:44
	fadd.d	fa5, fa5, fs5
	.loc	0 207 33                        # source.c:207:33
	fcvt.s.d	fa5, fa5
	.loc	0 207 27                        # source.c:207:27
	fsqrt.s	fa0, fa5
	.loc	0 207 25                        # source.c:207:25
	feq.s	a0, fa0, fa0
	.loc	0 207 18                        # source.c:207:18
	fsw	fa4, 640(s10)
	.loc	0 207 25                        # source.c:207:25
	beqz	a0, .LBB0_45
.LBB0_35:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 207 33                        # source.c:207:33
	slli	s1, t1, 2
	add	s1, s1, s9
	flw	fa5, 512(s1)
	.loc	0 207 25                        # source.c:207:25
	fdiv.s	fa4, fs2, fa0
	.loc	0 207 33                        # source.c:207:33
	fcvt.d.s	fa5, fa5
	.loc	0 207 44                        # source.c:207:44
	fadd.d	fa5, fa5, fs5
	.loc	0 207 33                        # source.c:207:33
	fcvt.s.d	fa5, fa5
	.loc	0 207 27                        # source.c:207:27
	fsqrt.s	fa0, fa5
	.loc	0 207 25                        # source.c:207:25
	feq.s	a0, fa0, fa0
	.loc	0 207 18                        # source.c:207:18
	fsw	fa4, 640(s0)
	.loc	0 207 25                        # source.c:207:25
	beqz	a0, .LBB0_46
.LBB0_36:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 207 33                        # source.c:207:33
	slli	s0, t2, 2
	add	s0, s0, s9
	flw	fa5, 512(s0)
	.loc	0 207 25                        # source.c:207:25
	fdiv.s	fa4, fs2, fa0
	.loc	0 207 33                        # source.c:207:33
	fcvt.d.s	fa5, fa5
	.loc	0 207 44                        # source.c:207:44
	fadd.d	fa5, fa5, fs5
	.loc	0 207 33                        # source.c:207:33
	fcvt.s.d	fa5, fa5
	.loc	0 207 27                        # source.c:207:27
	fsqrt.s	fa0, fa5
	.loc	0 207 25                        # source.c:207:25
	feq.s	a0, fa0, fa0
	.loc	0 207 18                        # source.c:207:18
	fsw	fa4, 640(s1)
	.loc	0 207 25                        # source.c:207:25
	beqz	a0, .LBB0_47
.LBB0_37:                               #   in Loop: Header=BB0_1 Depth=1
	fdiv.s	fa5, fs2, fa0
	.loc	0 207 18                        # source.c:207:18
	fsw	fa5, 640(s0)
	mv	a6, t6
	mv	a7, t5
	mv	t0, s7
	mv	t1, s3
.LBB0_38:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_39 Depth 3
                                        #         Child Loop BB0_40 Depth 4
	.loc	0 0 18                          # source.c:0:18
	li	t2, 0
	slli	a5, t1, 2
	add	a5, a5, s9
	mv	t3, a6
	mv	a3, a7
	mv	a4, t0
.LBB0_39:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_38 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_40 Depth 4
	li	s0, 32
	mv	a0, t3
	mv	a1, a3
	mv	a2, a4
.LBB0_40:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_38 Depth=2
                                        #       Parent Loop BB0_39 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 220 17 is_stmt 1              # source.c:220:17
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 225 19                        # source.c:225:19
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 226 67                        # source.c:226:67
	flw	fa5, 256(a5)
	.loc	0 226 19 is_stmt 0              # source.c:226:19
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 227 19 is_stmt 1              # source.c:227:19
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 228 67                        # source.c:228:67
	flw	fa5, 640(a5)
	.loc	0 228 19 is_stmt 0              # source.c:228:19
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 229 19 is_stmt 1              # source.c:229:19
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 230 19                        # source.c:230:19
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	.loc	0 231 67                        # source.c:231:67
	flw	fa5, 768(a5)
	.loc	0 231 19 is_stmt 0              # source.c:231:19
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 232 19 is_stmt 1              # source.c:232:19
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 233 67                        # source.c:233:67
	flw	fa5, 896(a5)
	.loc	0 225 19                        # source.c:225:19
	addi	s1, a2, 64
	.loc	0 233 19                        # source.c:233:19
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 234 19                        # source.c:234:19
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 235 19                        # source.c:235:19
	#APP
	vse32.v	v2, (a0)
	#NO_APP
	.loc	0 225 19                        # source.c:225:19
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	.loc	0 226 67                        # source.c:226:67
	flw	fa5, 256(a5)
	.loc	0 226 19 is_stmt 0              # source.c:226:19
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 227 19 is_stmt 1              # source.c:227:19
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 228 67                        # source.c:228:67
	flw	fa5, 640(a5)
	.loc	0 230 19                        # source.c:230:19
	addi	s1, a1, 64
	.loc	0 228 19                        # source.c:228:19
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 229 19                        # source.c:229:19
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 230 19                        # source.c:230:19
	#APP
	vse32.v	v2, (s1)
	#NO_APP
	.loc	0 231 67                        # source.c:231:67
	flw	fa5, 768(a5)
	.loc	0 231 19 is_stmt 0              # source.c:231:19
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 232 19 is_stmt 1              # source.c:232:19
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 233 67                        # source.c:233:67
	flw	fa5, 896(a5)
	.loc	0 235 19                        # source.c:235:19
	addi	s1, a0, 64
	.loc	0 233 19                        # source.c:233:19
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 234 19                        # source.c:234:19
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 235 19                        # source.c:235:19
	#APP
	vse32.v	v2, (s1)
	#NO_APP
	.loc	0 214 25                        # source.c:214:25
	addi	a2, a2, 128
	addi	a1, a1, 128
	addi	s0, s0, -1
	addi	a0, a0, 128
	.loc	0 214 9 is_stmt 0               # source.c:214:9
	bnez	s0, .LBB0_40
# %bb.41:                               #   in Loop: Header=BB0_39 Depth=3
	.loc	0 212 32 is_stmt 1              # source.c:212:32
	addi	t2, t2, 1
	.loc	0 212 7 is_stmt 0               # source.c:212:7
	add	a4, a4, s8
	add	a3, a3, s8
	add	t3, t3, s8
	bne	t2, s6, .LBB0_39
# %bb.42:                               #   in Loop: Header=BB0_38 Depth=2
	.loc	0 210 47 is_stmt 1              # source.c:210:47
	addi	t1, t1, 1
	.loc	0 210 5 is_stmt 0               # source.c:210:5
	add	t0, t0, s5
	add	a7, a7, s5
	add	a6, a6, s5
	bne	t1, s4, .LBB0_38
# %bb.43:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 269 7 is_stmt 1               # source.c:269:7
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
.Lpcrel_hi7:
	auipc	a0, %pcrel_hi(.LCPI0_3)
	.loc	0 271 9                         # source.c:271:9
	#APP
	vfmv.v.f	v1, fs4
	#NO_APP
	flw	fa5, %pcrel_lo(.Lpcrel_hi7)(a0)
	ld	a0, 48(sp)                      # 8-byte Folded Reload
	.loc	0 272 51                        # source.c:272:51
	addi	a0, a0, 1024
	.loc	0 53 27                         # source.c:53:27
	addi	s2, s2, 1
	.loc	0 53 3 is_stmt 0                # source.c:53:3
	addi	s3, s3, 4
	addi	s4, s4, 4
	add	s7, s7, t4
	add	ra, ra, t4
	.loc	0 272 9 is_stmt 1               # source.c:272:9
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	.loc	0 273 9                         # source.c:273:9
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 274 9                         # source.c:274:9
	#APP
	vfmv.v.f	v1, fs3
	#NO_APP
	.loc	0 275 9                         # source.c:275:9
	#APP
	vle32.v	v2, (s11)
	#NO_APP
	.loc	0 276 9                         # source.c:276:9
	#APP
	vfmv.v.f	v4, fa5
	#NO_APP
	.loc	0 277 9                         # source.c:277:9
	#APP
	vfmul.vv	v5, v2, v4
	#NO_APP
	.loc	0 278 9                         # source.c:278:9
	#APP
	vfmul.vv	v2, v1, v5
	#NO_APP
	.loc	0 279 9                         # source.c:279:9
	#APP
	vfadd.vv	v1, v3, v2
	#NO_APP
	.loc	0 280 9                         # source.c:280:9
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	ld	t0, 64(sp)                      # 8-byte Folded Reload
	.loc	0 53 3                          # source.c:53:3
	add	t0, t0, t4
	ld	a1, 56(sp)                      # 8-byte Folded Reload
	add	a1, a1, t4
	add	t5, t5, t4
	add	t6, t6, t4
	li	a0, 8
	bne	s2, a0, .LBB0_1
	j	.LBB0_48
.LBB0_44:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 207 25                        # source.c:207:25
	fmv.s	fa0, fa5
	sd	s0, 8(sp)                       # 8-byte Folded Spill
	mv	s0, t5
	sd	t6, 32(sp)                      # 8-byte Folded Spill
	mv	s1, ra
	sd	t1, 16(sp)                      # 8-byte Folded Spill
	sd	t2, 24(sp)                      # 8-byte Folded Spill
	call	sqrtf
.Ltmp1:
	.loc	0 0 25 is_stmt 0                # source.c:0:25
	ld	t2, 24(sp)                      # 8-byte Folded Reload
	ld	t1, 16(sp)                      # 8-byte Folded Reload
	mv	ra, s1
	ld	t6, 32(sp)                      # 8-byte Folded Reload
	mv	t5, s0
	ld	s0, 8(sp)                       # 8-byte Folded Reload
	lui	t4, 4
	j	.LBB0_34
.LBB0_45:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 207 25                        # source.c:207:25
	fmv.s	fa0, fa5
	mv	s1, t5
	sd	t6, 32(sp)                      # 8-byte Folded Spill
	mv	s10, ra
	sd	t1, 16(sp)                      # 8-byte Folded Spill
	sd	t2, 24(sp)                      # 8-byte Folded Spill
	call	sqrtf
.Ltmp2:
	.loc	0 0 25                          # source.c:0:25
	ld	t2, 24(sp)                      # 8-byte Folded Reload
	ld	t1, 16(sp)                      # 8-byte Folded Reload
	mv	ra, s10
	ld	t6, 32(sp)                      # 8-byte Folded Reload
	mv	t5, s1
	lui	t4, 4
	j	.LBB0_35
.LBB0_46:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 207 25                        # source.c:207:25
	fmv.s	fa0, fa5
	mv	s0, t5
	sd	t6, 32(sp)                      # 8-byte Folded Spill
	mv	s10, ra
	sd	t2, 24(sp)                      # 8-byte Folded Spill
	call	sqrtf
.Ltmp3:
	.loc	0 0 25                          # source.c:0:25
	ld	t2, 24(sp)                      # 8-byte Folded Reload
	mv	ra, s10
	ld	t6, 32(sp)                      # 8-byte Folded Reload
	mv	t5, s0
	lui	t4, 4
	j	.LBB0_36
.LBB0_47:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 207 25                        # source.c:207:25
	fmv.s	fa0, fa5
	mv	s1, t5
	sd	t6, 32(sp)                      # 8-byte Folded Spill
	mv	s10, ra
	call	sqrtf
.Ltmp4:
	.loc	0 0 25                          # source.c:0:25
	mv	ra, s10
	ld	t6, 32(sp)                      # 8-byte Folded Reload
	mv	t5, s1
	lui	t4, 4
	j	.LBB0_37
.LBB0_48:
	.loc	0 286 1 epilogue_begin is_stmt 1 # source.c:286:1
	ld	ra, 216(sp)                     # 8-byte Folded Reload
	ld	s0, 208(sp)                     # 8-byte Folded Reload
	ld	s1, 200(sp)                     # 8-byte Folded Reload
	ld	s2, 192(sp)                     # 8-byte Folded Reload
	ld	s3, 184(sp)                     # 8-byte Folded Reload
	ld	s4, 176(sp)                     # 8-byte Folded Reload
	ld	s5, 168(sp)                     # 8-byte Folded Reload
	ld	s6, 160(sp)                     # 8-byte Folded Reload
	ld	s7, 152(sp)                     # 8-byte Folded Reload
	ld	s8, 144(sp)                     # 8-byte Folded Reload
	ld	s9, 136(sp)                     # 8-byte Folded Reload
	ld	s10, 128(sp)                    # 8-byte Folded Reload
	ld	s11, 120(sp)                    # 8-byte Folded Reload
	fld	fs0, 112(sp)                    # 8-byte Folded Reload
	fld	fs1, 104(sp)                    # 8-byte Folded Reload
	fld	fs2, 96(sp)                     # 8-byte Folded Reload
	fld	fs3, 88(sp)                     # 8-byte Folded Reload
	fld	fs4, 80(sp)                     # 8-byte Folded Reload
	fld	fs5, 72(sp)                     # 8-byte Folded Reload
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
	addi	sp, sp, 224
	.cfi_def_cfa_offset 0
	ret
.Ltmp5:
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

	.type	Xnorm,@object                   # @Xnorm
	.section	.bss.Xnorm,"aw",@nobits
	.globl	Xnorm
	.p2align	2, 0x0
Xnorm:
	.zero	4194304
	.size	Xnorm, 4194304

	.type	Y,@object                       # @Y
	.section	.bss.Y,"aw",@nobits
	.globl	Y
	.p2align	2, 0x0
Y:
	.zero	4194304
	.size	Y, 4194304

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
	.zero	1152
	.size	.L_MergedGlobals, 1152

	.globl	bn_sqsum
.set bn_sqsum, .L_MergedGlobals
	.size	bn_sqsum, 128
	.globl	bn_sum
.set bn_sum, .L_MergedGlobals+128
	.size	bn_sum, 128
	.globl	bn_mean
.set bn_mean, .L_MergedGlobals+256
	.size	bn_mean, 128
	.globl	running_mean
.set running_mean, .L_MergedGlobals+384
	.size	running_mean, 128
	.globl	bn_var
.set bn_var, .L_MergedGlobals+512
	.size	bn_var, 128
	.globl	invstd
.set invstd, .L_MergedGlobals+640
	.size	invstd, 128
	.globl	bn_gamma
.set bn_gamma, .L_MergedGlobals+768
	.size	bn_gamma, 128
	.globl	bn_beta
.set bn_beta, .L_MergedGlobals+896
	.size	bn_beta, 128
	.globl	running_var
.set running_var, .L_MergedGlobals+1024
	.size	running_var, 128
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
	.asciz	"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/vggnet_20261116/validation_rvv/958d9d201f28c5f781f7d7be8a50c6be5fe02624d87f24169c27871b76a066a5" # string offset=114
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
	.addrsig_sym Xnorm
	.addrsig_sym Y
	.addrsig_sym .L_MergedGlobals
	.section	.debug_line,"",@progbits
.Lline_table_start0:
