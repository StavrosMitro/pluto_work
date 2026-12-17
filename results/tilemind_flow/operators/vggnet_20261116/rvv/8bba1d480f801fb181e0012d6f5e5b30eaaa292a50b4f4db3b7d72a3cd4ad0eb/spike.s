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
	.file	0 "/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/vggnet_20261116/validation_rvv/8bba1d480f801fb181e0012d6f5e5b30eaaa292a50b4f4db3b7d72a3cd4ad0eb" "source.c" md5 0xb043b7cf7da77eadad375fec528997c3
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
	li	a2, 0
	li	s3, 0
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(I)
	li	a6, 1
.Lpcrel_hi1:
	auipc	a5, %pcrel_hi(Xnorm)
.Lpcrel_hi2:
	auipc	a3, %pcrel_hi(Y)
	li	s4, 4
	fmv.w.x	fs0, zero
.Lpcrel_hi3:
	auipc	a4, %pcrel_hi(.L_MergedGlobals)
	li	s1, 128
	lui	s0, 1
	lui	s5, 32
	li	s6, 32
	lui	a7, 229376
	lui	a1, 260096
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi0)
	slli	a6, a6, 11
	addi	t6, a5, %pcrel_lo(.Lpcrel_hi1)
	addi	a3, a3, %pcrel_lo(.Lpcrel_hi2)
	addi	s7, a4, %pcrel_lo(.Lpcrel_hi3)
	fmv.w.x	fs1, a7
	fmv.w.x	fs2, a1
	add	s8, a0, a6
	add	t6, t6, a6
	add	ra, a3, a6
	addi	a0, a0, 2047
	addi	a1, s7, 128
	sd	a1, 32(sp)                      # 8-byte Folded Spill
	addi	t2, a0, 5
	addi	s10, a0, 9
	addi	s2, a0, 13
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
                                        #         Child Loop BB0_20 Depth 4
                                        #     Child Loop BB0_28 Depth 2
                                        #       Child Loop BB0_29 Depth 3
                                        #         Child Loop BB0_30 Depth 4
	li	a4, 0
.Ltmp0:
	.loc	0 58 7 prologue_end             # source.c:58:7
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	.loc	0 61 51                         # source.c:61:51
	slli	t1, a2, 4
	.loc	0 78 50                         # source.c:78:50
	slli	a7, s3, 2
	.loc	0 60 9                          # source.c:60:9
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	.loc	0 61 51                         # source.c:61:51
	add	a6, s7, t1
	ld	a5, 32(sp)                      # 8-byte Folded Reload
	.loc	0 70 51                         # source.c:70:51
	add	t1, t1, a5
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
	vse32.v	v1, (t1)
	#NO_APP
	.loc	0 77 9                          # source.c:77:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 78 50                         # source.c:78:50
	add	a5, a5, a7
	flw	fa5, 0(a5)
	.loc	0 78 9 is_stmt 0                # source.c:78:9
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	sd	a2, 56(sp)                      # 8-byte Folded Spill
	.loc	0 56 14 is_stmt 1               # source.c:56:14
	slli	t0, a2, 2
	mv	a3, s8
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
	.loc	0 0 14 is_stmt 0                # source.c:0:14
	li	a1, 32
	mv	a0, a3
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 87 19 is_stmt 1               # source.c:87:19
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 92 21                         # source.c:92:21
	addi	a2, a0, -2048
	#APP
	vlse32.v	v1, (a2), s1
	#NO_APP
	.loc	0 93 21                         # source.c:93:21
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 92 21                         # source.c:92:21
	#APP
	vlse32.v	v1, (a0), s1
	#NO_APP
	.loc	0 93 21                         # source.c:93:21
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 81 27                         # source.c:81:27
	addi	a1, a1, -1
	add	a0, a0, s0
	.loc	0 81 11 is_stmt 0               # source.c:81:11
	bnez	a1, .LBB0_3
# %bb.4:                                #   in Loop: Header=BB0_2 Depth=2
	.loc	0 79 34 is_stmt 1               # source.c:79:34
	addi	a4, a4, 1
	.loc	0 79 9 is_stmt 0                # source.c:79:9
	add	a3, a3, s5
	bne	a4, s6, .LBB0_2
# %bb.5:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 9                           # source.c:0:9
	li	a1, 0
	.loc	0 113 9 is_stmt 1               # source.c:113:9
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 0(a5)
	.loc	0 77 9                          # source.c:77:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 78 50                         # source.c:78:50
	add	s9, s7, a7
	flw	fa5, 132(s9)
	.loc	0 78 9 is_stmt 0                # source.c:78:9
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	.loc	0 74 47 is_stmt 1               # source.c:74:47
	addi	t3, s3, 1
	mv	a0, t2
.LBB0_6:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_7 Depth 3
	.loc	0 0 47 is_stmt 0                # source.c:0:47
	li	a4, 32
	mv	a3, a0
.LBB0_7:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_6 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 87 19 is_stmt 1               # source.c:87:19
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 92 21                         # source.c:92:21
	addi	a2, a3, -2048
	#APP
	vlse32.v	v1, (a2), s1
	#NO_APP
	.loc	0 93 21                         # source.c:93:21
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 92 21                         # source.c:92:21
	#APP
	vlse32.v	v1, (a3), s1
	#NO_APP
	.loc	0 93 21                         # source.c:93:21
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 81 27                         # source.c:81:27
	addi	a4, a4, -1
	add	a3, a3, s0
	.loc	0 81 11 is_stmt 0               # source.c:81:11
	bnez	a4, .LBB0_7
# %bb.8:                                #   in Loop: Header=BB0_6 Depth=2
	.loc	0 79 34 is_stmt 1               # source.c:79:34
	addi	a1, a1, 1
	.loc	0 79 9 is_stmt 0                # source.c:79:9
	add	a0, a0, s5
	bne	a1, s6, .LBB0_6
# %bb.9:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 9                           # source.c:0:9
	li	a1, 0
	.loc	0 113 9 is_stmt 1               # source.c:113:9
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 132(s9)
	.loc	0 77 9                          # source.c:77:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 78 50                         # source.c:78:50
	flw	fa5, 136(s9)
	.loc	0 78 9 is_stmt 0                # source.c:78:9
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	.loc	0 74 47 is_stmt 1               # source.c:74:47
	addi	t4, s3, 2
	mv	a0, s10
.LBB0_10:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_11 Depth 3
	.loc	0 0 47 is_stmt 0                # source.c:0:47
	li	a4, 32
	mv	a3, a0
.LBB0_11:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 87 19 is_stmt 1               # source.c:87:19
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 92 21                         # source.c:92:21
	addi	a2, a3, -2048
	#APP
	vlse32.v	v1, (a2), s1
	#NO_APP
	.loc	0 93 21                         # source.c:93:21
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 92 21                         # source.c:92:21
	#APP
	vlse32.v	v1, (a3), s1
	#NO_APP
	.loc	0 93 21                         # source.c:93:21
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 81 27                         # source.c:81:27
	addi	a4, a4, -1
	add	a3, a3, s0
	.loc	0 81 11 is_stmt 0               # source.c:81:11
	bnez	a4, .LBB0_11
# %bb.12:                               #   in Loop: Header=BB0_10 Depth=2
	.loc	0 79 34 is_stmt 1               # source.c:79:34
	addi	a1, a1, 1
	.loc	0 79 9 is_stmt 0                # source.c:79:9
	add	a0, a0, s5
	bne	a1, s6, .LBB0_10
# %bb.13:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 9                           # source.c:0:9
	li	a1, 0
	.loc	0 113 9 is_stmt 1               # source.c:113:9
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 136(s9)
	.loc	0 77 9                          # source.c:77:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 78 50                         # source.c:78:50
	flw	fa5, 140(s9)
	.loc	0 78 9 is_stmt 0                # source.c:78:9
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	.loc	0 74 47 is_stmt 1               # source.c:74:47
	addi	t5, s3, 3
	mv	a0, s2
.LBB0_14:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_15 Depth 3
	.loc	0 0 47 is_stmt 0                # source.c:0:47
	li	a4, 32
	mv	a3, a0
.LBB0_15:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_14 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 87 19 is_stmt 1               # source.c:87:19
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 92 21                         # source.c:92:21
	addi	a2, a3, -2048
	#APP
	vlse32.v	v1, (a2), s1
	#NO_APP
	.loc	0 93 21                         # source.c:93:21
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 92 21                         # source.c:92:21
	#APP
	vlse32.v	v1, (a3), s1
	#NO_APP
	.loc	0 93 21                         # source.c:93:21
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 81 27                         # source.c:81:27
	addi	a4, a4, -1
	add	a3, a3, s0
	.loc	0 81 11 is_stmt 0               # source.c:81:11
	bnez	a4, .LBB0_15
# %bb.16:                               #   in Loop: Header=BB0_14 Depth=2
	.loc	0 79 34 is_stmt 1               # source.c:79:34
	addi	a1, a1, 1
	.loc	0 79 9 is_stmt 0                # source.c:79:9
	add	a0, a0, s5
	bne	a1, s6, .LBB0_14
# %bb.17:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 9                           # source.c:0:9
	sd	t2, 64(sp)                      # 8-byte Folded Spill
	.loc	0 113 9 is_stmt 1               # source.c:113:9
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	.loc	0 125 51                        # source.c:125:51
	slli	t0, t0, 2
.Lpcrel_hi4:
	auipc	a0, %pcrel_hi(.LCPI0_0)
.Lpcrel_hi5:
	auipc	a1, %pcrel_hi(.LCPI0_1)
	add	a2, s7, t0
	flw	fs4, %pcrel_lo(.Lpcrel_hi4)(a0)
	.loc	0 113 9                         # source.c:113:9
	fsw	fa5, 140(s9)
	flw	fs3, %pcrel_lo(.Lpcrel_hi5)(a1)
	.loc	0 125 51                        # source.c:125:51
	addi	a0, a2, 256
	.loc	0 120 7                         # source.c:120:7
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	.loc	0 122 9                         # source.c:122:9
	#APP
	vle32.v	v1, (t1)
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
	vse32.v	v3, (a0)
	#NO_APP
	.loc	0 133 9                         # source.c:133:9
	#APP
	vfmv.v.f	v1, fs4
	#NO_APP
	sd	a2, 48(sp)                      # 8-byte Folded Spill
	.loc	0 134 51                        # source.c:134:51
	addi	a1, a2, 384
	.loc	0 134 9 is_stmt 0               # source.c:134:9
	#APP
	vle32.v	v2, (a1)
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
	vle32.v	v2, (a0)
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
	vse32.v	v1, (a1)
	#NO_APP
	mv	t1, s8
	mv	t2, s3
.LBB0_18:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_19 Depth 3
                                        #         Child Loop BB0_20 Depth 4
	.loc	0 0 9 is_stmt 0                 # source.c:0:9
	li	a5, 0
	.loc	0 147 9 is_stmt 1               # source.c:147:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 148 50                        # source.c:148:50
	slli	a1, t2, 2
	add	a1, a1, s7
	flw	fa5, 0(a1)
	.loc	0 148 9 is_stmt 0               # source.c:148:9
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	mv	a0, t1
.LBB0_19:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_18 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_20 Depth 4
	.loc	0 0 9                           # source.c:0:9
	li	a3, 32
	mv	a2, a0
.LBB0_20:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_18 Depth=2
                                        #       Parent Loop BB0_19 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 157 19 is_stmt 1              # source.c:157:19
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 162 21                        # source.c:162:21
	addi	a4, a2, -2048
	#APP
	vlse32.v	v1, (a4), s1
	#NO_APP
	.loc	0 163 69                        # source.c:163:69
	flw	fa5, 256(a1)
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
	vlse32.v	v1, (a2), s1
	#NO_APP
	.loc	0 163 69                        # source.c:163:69
	flw	fa5, 256(a1)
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
	addi	a3, a3, -1
	add	a2, a2, s0
	.loc	0 151 11 is_stmt 0              # source.c:151:11
	bnez	a3, .LBB0_20
# %bb.21:                               #   in Loop: Header=BB0_19 Depth=3
	.loc	0 149 34 is_stmt 1              # source.c:149:34
	addi	a5, a5, 1
	.loc	0 149 9 is_stmt 0               # source.c:149:9
	add	a0, a0, s5
	bne	a5, s6, .LBB0_19
# %bb.22:                               #   in Loop: Header=BB0_18 Depth=2
	.loc	0 189 9 is_stmt 1               # source.c:189:9
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	.loc	0 144 47                        # source.c:144:47
	addi	t2, t2, 1
	.loc	0 189 9                         # source.c:189:9
	fsw	fa5, 0(a1)
	.loc	0 144 5                         # source.c:144:5
	addi	t1, t1, 4
	bne	t2, s4, .LBB0_18
# %bb.23:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 5 is_stmt 0                 # source.c:0:5
	mv	s11, s10
	.loc	0 196 7 is_stmt 1               # source.c:196:7
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	.loc	0 198 9                         # source.c:198:9
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	.loc	0 201 51                        # source.c:201:51
	addi	a0, s7, 512
	add	t0, t0, a0
	.loc	0 207 33                        # source.c:207:33
	add	a0, a0, a7
	.loc	0 199 9                         # source.c:199:9
	#APP
	vfmv.v.f	v2, fs1
	#NO_APP
	.loc	0 200 9                         # source.c:200:9
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	sd	t0, 40(sp)                      # 8-byte Folded Spill
	.loc	0 201 9                         # source.c:201:9
	#APP
	vse32.v	v3, (t0)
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
	beqz	a0, .LBB0_34
.LBB0_24:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 207 33                        # source.c:207:33
	slli	s10, t3, 2
	add	s10, s10, s7
	flw	fa5, 512(s10)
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
	fsw	fa4, 640(s9)
	.loc	0 207 25                        # source.c:207:25
	beqz	a0, .LBB0_35
.LBB0_25:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 207 33                        # source.c:207:33
	slli	s9, t4, 2
	add	s9, s9, s7
	flw	fa5, 512(s9)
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
	beqz	a0, .LBB0_36
.LBB0_26:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 207 33                        # source.c:207:33
	slli	s10, t5, 2
	add	s10, s10, s7
	flw	fa5, 512(s10)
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
	fsw	fa4, 640(s9)
	.loc	0 207 25                        # source.c:207:25
	beqz	a0, .LBB0_37
.LBB0_27:                               #   in Loop: Header=BB0_1 Depth=1
	fdiv.s	fa5, fs2, fa0
	.loc	0 207 18                        # source.c:207:18
	fsw	fa5, 640(s10)
	mv	a6, ra
	mv	a7, t6
	mv	t0, s8
	mv	t1, s3
	mv	s10, s11
.LBB0_28:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_29 Depth 3
                                        #         Child Loop BB0_30 Depth 4
	.loc	0 0 18                          # source.c:0:18
	li	t2, 0
	slli	a5, t1, 2
	add	a5, a5, s7
	mv	t3, a6
	mv	t4, a7
	mv	t5, t0
.LBB0_29:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_28 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_30 Depth 4
	li	a3, 32
	mv	a0, t3
	mv	a1, t4
	mv	a2, t5
.LBB0_30:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_28 Depth=2
                                        #       Parent Loop BB0_29 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 220 17 is_stmt 1              # source.c:220:17
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 225 19                        # source.c:225:19
	addi	a4, a2, -2048
	#APP
	vlse32.v	v1, (a4), s1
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
	addi	a4, a1, -2048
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
	vsse32.v	v2, (a4), s1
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
	addi	a4, a0, -2048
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
	vsse32.v	v2, (a4), s1
	#NO_APP
	.loc	0 225 19                        # source.c:225:19
	#APP
	vlse32.v	v1, (a2), s1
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
	vsse32.v	v2, (a1), s1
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
	.loc	0 233 19 is_stmt 0              # source.c:233:19
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 234 19 is_stmt 1              # source.c:234:19
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 235 19                        # source.c:235:19
	#APP
	vsse32.v	v2, (a0), s1
	#NO_APP
	.loc	0 214 25                        # source.c:214:25
	add	a2, a2, s0
	add	a1, a1, s0
	addi	a3, a3, -1
	add	a0, a0, s0
	.loc	0 214 9 is_stmt 0               # source.c:214:9
	bnez	a3, .LBB0_30
# %bb.31:                               #   in Loop: Header=BB0_29 Depth=3
	.loc	0 212 32 is_stmt 1              # source.c:212:32
	addi	t2, t2, 1
	.loc	0 212 7 is_stmt 0               # source.c:212:7
	add	t5, t5, s5
	add	t4, t4, s5
	add	t3, t3, s5
	bne	t2, s6, .LBB0_29
# %bb.32:                               #   in Loop: Header=BB0_28 Depth=2
	.loc	0 210 47 is_stmt 1              # source.c:210:47
	addi	t1, t1, 1
	.loc	0 210 5 is_stmt 0               # source.c:210:5
	addi	t0, t0, 4
	addi	a7, a7, 4
	addi	a6, a6, 4
	bne	t1, s4, .LBB0_28
# %bb.33:                               #   in Loop: Header=BB0_1 Depth=1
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
	ld	a2, 56(sp)                      # 8-byte Folded Reload
	.loc	0 53 27                         # source.c:53:27
	addi	a2, a2, 1
	.loc	0 53 3 is_stmt 0                # source.c:53:3
	addi	s3, s3, 4
	addi	s4, s4, 4
	addi	s8, s8, 16
	ld	t2, 64(sp)                      # 8-byte Folded Reload
	addi	t2, t2, 16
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
	ld	a1, 40(sp)                      # 8-byte Folded Reload
	.loc	0 275 9                         # source.c:275:9
	#APP
	vle32.v	v2, (a1)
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
	.loc	0 53 3                          # source.c:53:3
	addi	s10, s10, 16
	addi	s2, s2, 16
	addi	t6, t6, 16
	addi	ra, ra, 16
	li	a0, 8
	bne	a2, a0, .LBB0_1
	j	.LBB0_38
.LBB0_34:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 207 25                        # source.c:207:25
	fmv.s	fa0, fa5
	sd	t6, 24(sp)                      # 8-byte Folded Spill
	mv	s10, ra
	sd	t3, 0(sp)                       # 8-byte Folded Spill
	sd	t4, 8(sp)                       # 8-byte Folded Spill
	sd	t5, 16(sp)                      # 8-byte Folded Spill
	call	sqrtf
.Ltmp1:
	.loc	0 0 25 is_stmt 0                # source.c:0:25
	ld	t5, 16(sp)                      # 8-byte Folded Reload
	ld	t4, 8(sp)                       # 8-byte Folded Reload
	ld	t3, 0(sp)                       # 8-byte Folded Reload
	mv	ra, s10
	ld	t6, 24(sp)                      # 8-byte Folded Reload
	j	.LBB0_24
.LBB0_35:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 207 25                        # source.c:207:25
	fmv.s	fa0, fa5
	sd	t6, 24(sp)                      # 8-byte Folded Spill
	mv	s9, ra
	sd	t4, 8(sp)                       # 8-byte Folded Spill
	sd	t5, 16(sp)                      # 8-byte Folded Spill
	call	sqrtf
.Ltmp2:
	.loc	0 0 25                          # source.c:0:25
	ld	t5, 16(sp)                      # 8-byte Folded Reload
	ld	t4, 8(sp)                       # 8-byte Folded Reload
	mv	ra, s9
	ld	t6, 24(sp)                      # 8-byte Folded Reload
	j	.LBB0_25
.LBB0_36:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 207 25                        # source.c:207:25
	fmv.s	fa0, fa5
	sd	t6, 24(sp)                      # 8-byte Folded Spill
	mv	s10, ra
	sd	t5, 16(sp)                      # 8-byte Folded Spill
	call	sqrtf
.Ltmp3:
	.loc	0 0 25                          # source.c:0:25
	ld	t5, 16(sp)                      # 8-byte Folded Reload
	mv	ra, s10
	ld	t6, 24(sp)                      # 8-byte Folded Reload
	j	.LBB0_26
.LBB0_37:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 207 25                        # source.c:207:25
	fmv.s	fa0, fa5
	sd	t6, 24(sp)                      # 8-byte Folded Spill
	mv	s9, ra
	call	sqrtf
.Ltmp4:
	.loc	0 0 25                          # source.c:0:25
	mv	ra, s9
	ld	t6, 24(sp)                      # 8-byte Folded Reload
	j	.LBB0_27
.LBB0_38:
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
	.asciz	"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/vggnet_20261116/validation_rvv/8bba1d480f801fb181e0012d6f5e5b30eaaa292a50b4f4db3b7d72a3cd4ad0eb" # string offset=114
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
