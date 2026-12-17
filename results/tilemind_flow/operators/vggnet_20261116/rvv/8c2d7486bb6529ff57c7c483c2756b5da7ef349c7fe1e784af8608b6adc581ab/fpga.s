	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_c2p0_zicsr2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zve32f1p0_zve32x1p0_zve64f1p0_zve64x1p0_zvl32b1p0_zvl64b1p0"
	.file	"source.c"
	.section	.rodata.cst4,"aM",@progbits,4
	.p2align	2, 0x0                          # -- Begin function kernel
.LCPI0_0:
	.word	0x3f666666                      # float 0.899999976
.LCPI0_1:
	.word	0x3dcccccd                      # float 0.100000001
.LCPI0_3:
	.word	0x3f800400                      # float 1.00012207
	.section	.rodata.cst8,"aM",@progbits,8
	.p2align	3, 0x0
.LCPI0_2:
	.quad	4532020583610935537             # 0x3ee4f8b588e368f1
	.section	.text.kernel,"ax",@progbits
	.globl	kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
.Lfunc_begin0:
	.file	0 "/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/vggnet_20261116/validation_rvv/8c2d7486bb6529ff57c7c483c2756b5da7ef349c7fe1e784af8608b6adc581ab" "source.c" md5 0x68bb2de6170baa16cdf9baf1382746ea
	.loc	0 28 0                          # source.c:28:0
	.cfi_sections .debug_frame
	.cfi_startproc
# %bb.0:
	addi	sp, sp, -448
	.cfi_def_cfa_offset 448
	sd	ra, 440(sp)                     # 8-byte Folded Spill
	sd	s0, 432(sp)                     # 8-byte Folded Spill
	sd	s1, 424(sp)                     # 8-byte Folded Spill
	sd	s2, 416(sp)                     # 8-byte Folded Spill
	sd	s3, 408(sp)                     # 8-byte Folded Spill
	sd	s4, 400(sp)                     # 8-byte Folded Spill
	sd	s5, 392(sp)                     # 8-byte Folded Spill
	sd	s6, 384(sp)                     # 8-byte Folded Spill
	sd	s7, 376(sp)                     # 8-byte Folded Spill
	sd	s8, 368(sp)                     # 8-byte Folded Spill
	sd	s9, 360(sp)                     # 8-byte Folded Spill
	sd	s10, 352(sp)                    # 8-byte Folded Spill
	sd	s11, 344(sp)                    # 8-byte Folded Spill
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
	sd	zero, 104(sp)                   # 8-byte Folded Spill
	li	s8, 0
.Lpcrel_hi0:
	auipc	t0, %pcrel_hi(Y)
	lui	s1, 16
.Lpcrel_hi1:
	auipc	t5, %pcrel_hi(Xnorm)
.Lpcrel_hi2:
	auipc	a0, %pcrel_hi(I)
	lui	a7, 272
	lui	s7, 1
	lui	t4, 257
	lui	a6, 256
.Lpcrel_hi3:
	auipc	s4, %pcrel_hi(.L_MergedGlobals)
	li	t3, 4
.Lpcrel_hi4:
	auipc	a5, %pcrel_hi(.L_MergedGlobals.1)
	fmv.w.x	fa5, zero
	fsw	fa5, 36(sp)                     # 4-byte Folded Spill
	li	s5, 256
	lui	t6, 2
	lui	s6, 3
	lui	s9, 4
	lui	s10, 5
	lui	s11, 6
	lui	a4, 7
	lui	a1, 8
	lui	s2, 233472
	lui	a2, 260096
	addi	t0, t0, %pcrel_lo(.Lpcrel_hi0)
	addi	t5, t5, %pcrel_lo(.Lpcrel_hi1)
	addi	s3, a0, %pcrel_lo(.Lpcrel_hi2)
	addiw	a6, a6, 256
	addi	ra, s4, %pcrel_lo(.Lpcrel_hi3)
	addi	t2, a5, %pcrel_lo(.Lpcrel_hi4)
	fmv.w.x	fa3, s2
	fmv.w.x	fa4, a2
	add	t1, t0, a7
	add	s4, t5, a7
	add	a7, a7, s3
	add	s0, s3, t4
	sd	s0, 288(sp)                     # 8-byte Folded Spill
	add	s0, t5, t4
	sd	s0, 280(sp)                     # 8-byte Folded Spill
	add	t4, t4, t0
	sd	t4, 272(sp)                     # 8-byte Folded Spill
	li	t4, 0
	add	a2, s3, a6
	sd	a2, 264(sp)                     # 8-byte Folded Spill
	add	a2, t5, a6
	sd	a2, 256(sp)                     # 8-byte Folded Spill
	add	a6, a6, t0
	sd	a6, 248(sp)                     # 8-byte Folded Spill
	lui	s2, 15
	add	s0, t0, s1
	add	a0, t5, s1
	add	a5, s3, s1
	add	a2, s3, s7
	sd	a2, 240(sp)                     # 8-byte Folded Spill
	add	a2, t5, s7
	sd	a2, 232(sp)                     # 8-byte Folded Spill
	add	a2, t0, s7
	sd	a2, 224(sp)                     # 8-byte Folded Spill
	addi	a2, s3, 4
	sd	a2, 216(sp)                     # 8-byte Folded Spill
	addi	a2, s3, 8
	sd	a2, 208(sp)                     # 8-byte Folded Spill
	addi	a2, s3, 12
	sd	a2, 200(sp)                     # 8-byte Folded Spill
	addi	a3, ra, 1280
	sd	s3, 296(sp)                     # 8-byte Folded Spill
	addi	a2, s3, 256
	sd	a2, 192(sp)                     # 8-byte Folded Spill
	sd	t5, 16(sp)                      # 8-byte Folded Spill
	addi	a2, t5, 256
	sd	a2, 184(sp)                     # 8-byte Folded Spill
	sd	t0, 24(sp)                      # 8-byte Folded Spill
	addi	a2, t0, 256
	ld	t0, 104(sp)                     # 8-byte Folded Reload
	sd	a2, 176(sp)                     # 8-byte Folded Spill
	li	s3, 78
	sd	ra, 320(sp)                     # 8-byte Folded Spill
	fsw	fa3, 12(sp)                     # 4-byte Folded Spill
	fsw	fa4, 308(sp)                    # 4-byte Folded Spill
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
                                        #     Child Loop BB0_26 Depth 2
                                        #     Child Loop BB0_28 Depth 2
                                        #       Child Loop BB0_29 Depth 3
                                        #     Child Loop BB0_32 Depth 2
                                        #       Child Loop BB0_33 Depth 3
                                        #         Child Loop BB0_34 Depth 4
	sd	a3, 112(sp)                     # 8-byte Folded Spill
	sd	a5, 120(sp)                     # 8-byte Folded Spill
	sd	a0, 128(sp)                     # 8-byte Folded Spill
	sd	s0, 136(sp)                     # 8-byte Folded Spill
	sd	a7, 144(sp)                     # 8-byte Folded Spill
	sd	s4, 152(sp)                     # 8-byte Folded Spill
	sd	t1, 160(sp)                     # 8-byte Folded Spill
	sd	t2, 168(sp)                     # 8-byte Folded Spill
.Ltmp0:
	.loc	0 58 7 prologue_end             # source.c:58:7
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	.loc	0 61 51                         # source.c:61:51
	slli	a6, t0, 4
	flw	fa5, 36(sp)                     # 4-byte Folded Reload
	.loc	0 60 9                          # source.c:60:9
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 61 51                         # source.c:61:51
	add	a6, a6, ra
	.loc	0 61 9 is_stmt 0                # source.c:61:9
	#APP
	vse32.v	v1, (a6)
	#NO_APP
	.loc	0 69 9 is_stmt 1                # source.c:69:9
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	sd	a6, 64(sp)                      # 8-byte Folded Spill
	.loc	0 70 51                         # source.c:70:51
	addi	a0, a6, 256
	sd	a0, 328(sp)                     # 8-byte Folded Spill
	.loc	0 70 9 is_stmt 0                # source.c:70:9
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	.loc	0 77 9 is_stmt 1                # source.c:77:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	sd	t0, 104(sp)                     # 8-byte Folded Spill
	.loc	0 56 14                         # source.c:56:14
	slli	t0, t0, 2
	sd	t0, 88(sp)                      # 8-byte Folded Spill
	sd	t4, 96(sp)                      # 8-byte Folded Spill
	sd	s8, 312(sp)                     # 8-byte Folded Spill
	mv	t5, s8
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
	.loc	0 81 52                         # source.c:81:52
	slli	a5, t5, 2
	add	a5, a5, ra
	flw	fa5, 256(a5)
	.loc	0 81 11 is_stmt 0               # source.c:81:11
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	li	s0, 32
	mv	a0, t4
	lui	a6, 9
	lui	a7, 10
	lui	t0, 11
	lui	s8, 12
	lui	t1, 13
	lui	t2, 14
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
.Lpcrel_hi5:
	.loc	0 92 23 is_stmt 1               # source.c:92:23
	auipc	a3, %pcrel_hi(I)
	addi	s4, a3, %pcrel_lo(.Lpcrel_hi5)
	add	a3, s4, a0
	#APP
	vlse32.v	v1, (a3), s5
	#NO_APP
	add	a2, a3, s7
	.loc	0 93 23                         # source.c:93:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 92 23                         # source.c:92:23
	#APP
	vlse32.v	v1, (a2), s5
	#NO_APP
	add	a2, a3, t6
	.loc	0 93 23                         # source.c:93:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 92 23                         # source.c:92:23
	#APP
	vlse32.v	v1, (a2), s5
	#NO_APP
	add	a2, a3, s6
	.loc	0 93 23                         # source.c:93:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 92 23                         # source.c:92:23
	#APP
	vlse32.v	v1, (a2), s5
	#NO_APP
	add	a2, a3, s9
	.loc	0 93 23                         # source.c:93:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 92 23                         # source.c:92:23
	#APP
	vlse32.v	v1, (a2), s5
	#NO_APP
	add	a2, a3, s10
	.loc	0 93 23                         # source.c:93:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 92 23                         # source.c:92:23
	#APP
	vlse32.v	v1, (a2), s5
	#NO_APP
	add	a2, a3, s11
	.loc	0 93 23                         # source.c:93:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 92 23                         # source.c:92:23
	#APP
	vlse32.v	v1, (a2), s5
	#NO_APP
	add	a2, a3, a4
	.loc	0 93 23                         # source.c:93:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 92 23                         # source.c:92:23
	#APP
	vlse32.v	v1, (a2), s5
	#NO_APP
	add	a2, a3, a1
	.loc	0 93 23                         # source.c:93:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 92 23                         # source.c:92:23
	#APP
	vlse32.v	v1, (a2), s5
	#NO_APP
	add	a2, a3, a6
	.loc	0 93 23                         # source.c:93:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 92 23                         # source.c:92:23
	#APP
	vlse32.v	v1, (a2), s5
	#NO_APP
	add	a2, a3, a7
	.loc	0 93 23                         # source.c:93:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 92 23                         # source.c:92:23
	#APP
	vlse32.v	v1, (a2), s5
	#NO_APP
	add	a2, a3, t0
	.loc	0 93 23                         # source.c:93:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 92 23                         # source.c:92:23
	#APP
	vlse32.v	v1, (a2), s5
	#NO_APP
	add	a2, a3, s8
	.loc	0 93 23                         # source.c:93:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 92 23                         # source.c:92:23
	#APP
	vlse32.v	v1, (a2), s5
	#NO_APP
	add	a2, a3, t1
	.loc	0 93 23                         # source.c:93:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 92 23                         # source.c:92:23
	#APP
	vlse32.v	v1, (a2), s5
	#NO_APP
	add	a2, a3, t2
	.loc	0 93 23                         # source.c:93:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 92 23                         # source.c:92:23
	#APP
	vlse32.v	v1, (a2), s5
	#NO_APP
	.loc	0 93 23                         # source.c:93:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 92 23                         # source.c:92:23
	add	a3, a3, s2
	#APP
	vlse32.v	v1, (a3), s5
	#NO_APP
	.loc	0 93 23                         # source.c:93:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 83 29                         # source.c:83:29
	addi	s0, s0, -1
	add	a0, a0, s1
	.loc	0 83 13 is_stmt 0               # source.c:83:13
	bnez	s0, .LBB0_3
# %bb.4:                                #   in Loop: Header=BB0_2 Depth=2
	.loc	0 103 11 is_stmt 1              # source.c:103:11
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	.loc	0 78 38                         # source.c:78:38
	addi	t5, t5, 1
	.loc	0 103 11                        # source.c:103:11
	fsw	fa5, 256(a5)
	.loc	0 78 7                          # source.c:78:7
	addi	t4, t4, 4
	bne	t5, t3, .LBB0_2
# %bb.5:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 7 is_stmt 0                 # source.c:0:7
	sd	t3, 336(sp)                     # 8-byte Folded Spill
	.loc	0 111 7 is_stmt 1               # source.c:111:7
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	ld	s11, 88(sp)                     # 8-byte Folded Reload
	.loc	0 116 51                        # source.c:116:51
	slli	s11, s11, 2
	addi	a0, ra, 512
.Lpcrel_hi6:
	auipc	a2, %pcrel_hi(.LCPI0_0)
.Lpcrel_hi7:
	auipc	a3, %pcrel_hi(.LCPI0_1)
	ld	a1, 312(sp)                     # 8-byte Folded Reload
	.loc	0 142 52                        # source.c:142:52
	slli	a6, a1, 2
	ld	a4, 328(sp)                     # 8-byte Folded Reload
	.loc	0 113 9                         # source.c:113:9
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 116 51                        # source.c:116:51
	add	a4, a0, s11
	flw	fa2, %pcrel_lo(.Lpcrel_hi6)(a2)
	.loc	0 125 51                        # source.c:125:51
	add	a2, ra, s11
	flw	fa5, %pcrel_lo(.Lpcrel_hi7)(a3)
	.loc	0 114 9                         # source.c:114:9
	#APP
	vfmv.v.f	v2, fa3
	#NO_APP
	sd	a2, 72(sp)                      # 8-byte Folded Spill
	.loc	0 125 51                        # source.c:125:51
	addi	a2, a2, 768
	.loc	0 115 9                         # source.c:115:9
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 116 9                         # source.c:116:9
	#APP
	vse32.v	v3, (a4)
	#NO_APP
	fsw	fa2, 84(sp)                     # 4-byte Folded Spill
	.loc	0 124 9                         # source.c:124:9
	#APP
	vfmv.v.f	v1, fa2
	#NO_APP
	.loc	0 125 9                         # source.c:125:9
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	.loc	0 126 9                         # source.c:126:9
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	fsw	fa5, 88(sp)                     # 4-byte Folded Spill
	.loc	0 127 9                         # source.c:127:9
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	sd	a4, 328(sp)                     # 8-byte Folded Spill
	.loc	0 128 9                         # source.c:128:9
	#APP
	vle32.v	v2, (a4)
	#NO_APP
	.loc	0 129 9                         # source.c:129:9
	#APP
	vfmul.vv	v4, v1, v2
	#NO_APP
	.loc	0 130 9                         # source.c:130:9
	#APP
	vfadd.vv	v1, v3, v4
	#NO_APP
	.loc	0 131 9                         # source.c:131:9
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	.loc	0 138 9                         # source.c:138:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 142 52                        # source.c:142:52
	add	s6, ra, a6
	flw	fa5, 0(s6)
	.loc	0 142 11 is_stmt 0              # source.c:142:11
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	add	a0, a0, a6
	li	a2, 31
	ld	a3, 296(sp)                     # 8-byte Folded Reload
	li	s0, 63
.LBB0_6:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_7 Depth 3
	.loc	0 0 11                          # source.c:0:11
	li	a4, 16
	mv	a5, a3
.LBB0_7:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_6 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 153 23 is_stmt 1              # source.c:153:23
	#APP
	vlse32.v	v1, (a5), s5
	#NO_APP
	.loc	0 154 71                        # source.c:154:71
	flw	fa5, 0(a0)
	.loc	0 154 23 is_stmt 0              # source.c:154:23
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 155 23 is_stmt 1              # source.c:155:23
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 156 23                        # source.c:156:23
	#APP
	vfmul.vv	v1, v3, v3
	#NO_APP
	.loc	0 157 23                        # source.c:157:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 147 34                        # source.c:147:34
	addi	a4, a4, -1
	add	a5, a5, s7
	.loc	0 147 17 is_stmt 0              # source.c:147:17
	bnez	a4, .LBB0_7
# %bb.8:                                #   in Loop: Header=BB0_6 Depth=2
	.loc	0 144 39 is_stmt 1              # source.c:144:39
	addi	a2, a2, 1
	.loc	0 144 13 is_stmt 0              # source.c:144:13
	add	a3, a3, s1
	bne	a2, s0, .LBB0_6
# %bb.9:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 167 11 is_stmt 1              # source.c:167:11
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	.loc	0 142 52                        # source.c:142:52
	flw	fa4, 4(s6)
	.loc	0 167 11                        # source.c:167:11
	fsw	fa5, 0(s6)
	.loc	0 142 11                        # source.c:142:11
	#APP
	vfmv.s.f	v31, fa4
	#NO_APP
	.loc	0 139 38                        # source.c:139:38
	addi	a0, a1, 1
	sd	a0, 56(sp)                      # 8-byte Folded Spill
	li	a0, 31
	ld	a2, 216(sp)                     # 8-byte Folded Reload
.LBB0_10:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_11 Depth 3
	.loc	0 0 38 is_stmt 0                # source.c:0:38
	li	a3, 16
	mv	a4, a2
.LBB0_11:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 153 23 is_stmt 1              # source.c:153:23
	#APP
	vlse32.v	v1, (a4), s5
	#NO_APP
	.loc	0 154 71                        # source.c:154:71
	flw	fa5, 516(s6)
	.loc	0 154 23 is_stmt 0              # source.c:154:23
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 155 23 is_stmt 1              # source.c:155:23
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 156 23                        # source.c:156:23
	#APP
	vfmul.vv	v1, v3, v3
	#NO_APP
	.loc	0 157 23                        # source.c:157:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 147 34                        # source.c:147:34
	addi	a3, a3, -1
	add	a4, a4, s7
	.loc	0 147 17 is_stmt 0              # source.c:147:17
	bnez	a3, .LBB0_11
# %bb.12:                               #   in Loop: Header=BB0_10 Depth=2
	.loc	0 144 39 is_stmt 1              # source.c:144:39
	addi	a0, a0, 1
	.loc	0 144 13 is_stmt 0              # source.c:144:13
	add	a2, a2, s1
	bne	a0, s0, .LBB0_10
# %bb.13:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 167 11 is_stmt 1              # source.c:167:11
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	.loc	0 142 52                        # source.c:142:52
	flw	fa4, 8(s6)
	.loc	0 167 11                        # source.c:167:11
	fsw	fa5, 4(s6)
	.loc	0 142 11                        # source.c:142:11
	#APP
	vfmv.s.f	v31, fa4
	#NO_APP
	.loc	0 139 38                        # source.c:139:38
	addi	a0, a1, 2
	sd	a0, 48(sp)                      # 8-byte Folded Spill
	li	a0, 31
	ld	a2, 208(sp)                     # 8-byte Folded Reload
	ld	s8, 112(sp)                     # 8-byte Folded Reload
.LBB0_14:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_15 Depth 3
	.loc	0 0 38 is_stmt 0                # source.c:0:38
	li	a3, 16
	mv	a4, a2
.LBB0_15:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_14 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 153 23 is_stmt 1              # source.c:153:23
	#APP
	vlse32.v	v1, (a4), s5
	#NO_APP
	.loc	0 154 71                        # source.c:154:71
	flw	fa5, 520(s6)
	.loc	0 154 23 is_stmt 0              # source.c:154:23
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 155 23 is_stmt 1              # source.c:155:23
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 156 23                        # source.c:156:23
	#APP
	vfmul.vv	v1, v3, v3
	#NO_APP
	.loc	0 157 23                        # source.c:157:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 147 34                        # source.c:147:34
	addi	a3, a3, -1
	add	a4, a4, s7
	.loc	0 147 17 is_stmt 0              # source.c:147:17
	bnez	a3, .LBB0_15
# %bb.16:                               #   in Loop: Header=BB0_14 Depth=2
	.loc	0 144 39 is_stmt 1              # source.c:144:39
	addi	a0, a0, 1
	.loc	0 144 13 is_stmt 0              # source.c:144:13
	add	a2, a2, s1
	bne	a0, s0, .LBB0_14
# %bb.17:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 167 11 is_stmt 1              # source.c:167:11
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	.loc	0 142 52                        # source.c:142:52
	flw	fa4, 12(s6)
	.loc	0 167 11                        # source.c:167:11
	fsw	fa5, 8(s6)
	.loc	0 142 11                        # source.c:142:11
	#APP
	vfmv.s.f	v31, fa4
	#NO_APP
	.loc	0 139 38                        # source.c:139:38
	addi	a0, a1, 3
	sd	a0, 40(sp)                      # 8-byte Folded Spill
	li	a0, 31
	ld	a2, 200(sp)                     # 8-byte Folded Reload
.LBB0_18:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_19 Depth 3
	.loc	0 0 38 is_stmt 0                # source.c:0:38
	li	a3, 16
	mv	a4, a2
.LBB0_19:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_18 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 153 23 is_stmt 1              # source.c:153:23
	#APP
	vlse32.v	v1, (a4), s5
	#NO_APP
	.loc	0 154 71                        # source.c:154:71
	flw	fa5, 524(s6)
	.loc	0 154 23 is_stmt 0              # source.c:154:23
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 155 23 is_stmt 1              # source.c:155:23
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 156 23                        # source.c:156:23
	#APP
	vfmul.vv	v1, v3, v3
	#NO_APP
	.loc	0 157 23                        # source.c:157:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 147 34                        # source.c:147:34
	addi	a3, a3, -1
	add	a4, a4, s7
	.loc	0 147 17 is_stmt 0              # source.c:147:17
	bnez	a3, .LBB0_19
# %bb.20:                               #   in Loop: Header=BB0_18 Depth=2
	.loc	0 144 39 is_stmt 1              # source.c:144:39
	addi	a0, a0, 1
	.loc	0 144 13 is_stmt 0              # source.c:144:13
	add	a2, a2, s1
	bne	a0, s0, .LBB0_18
# %bb.21:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 167 11 is_stmt 1              # source.c:167:11
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	.loc	0 180 51                        # source.c:180:51
	addi	a0, ra, 1024
	.loc	0 167 11                        # source.c:167:11
	fsw	fa5, 12(s6)
	.loc	0 175 7                         # source.c:175:7
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	ld	a2, 64(sp)                      # 8-byte Folded Reload
	.loc	0 177 9                         # source.c:177:9
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 180 51                        # source.c:180:51
	add	a2, a0, s11
	.loc	0 178 9                         # source.c:178:9
	#APP
	vfmv.v.f	v2, fa3
	#NO_APP
	.loc	0 179 9                         # source.c:179:9
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	sd	a2, 64(sp)                      # 8-byte Folded Spill
	.loc	0 180 9                         # source.c:180:9
	#APP
	vse32.v	v3, (a2)
	#NO_APP
	.loc	0 186 33                        # source.c:186:33
	add	a0, a0, a6
	lw	a0, 0(a0)
	mv	s9, ra
	call	__extendsfdf2
.Ltmp1:
.Lpcrel_hi8:
	.loc	0 0 33 is_stmt 0                # source.c:0:33
	auipc	a1, %pcrel_hi(.LCPI0_2)
	ld	s10, %pcrel_lo(.Lpcrel_hi8)(a1)
	.loc	0 186 44                        # source.c:186:44
	mv	a1, s10
	call	__adddf3
.Ltmp2:
	.loc	0 186 33                        # source.c:186:33
	call	__truncdfsf2
.Ltmp3:
	fmv.w.x	fa4, a0
	.loc	0 186 27                        # source.c:186:27
	fsqrt.s	fa5, fa4
	.loc	0 186 25                        # source.c:186:25
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_38
.LBB0_22:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 25                          # source.c:0:25
	ld	s0, 56(sp)                      # 8-byte Folded Reload
	.loc	0 186 33                        # source.c:186:33
	slli	s0, s0, 2
	add	s0, s0, s9
	lw	a0, 1024(s0)
	flw	fa4, 308(sp)                    # 4-byte Folded Reload
	.loc	0 186 25                        # source.c:186:25
	fdiv.s	fa5, fa4, fa5
	.loc	0 186 18                        # source.c:186:18
	fsw	fa5, 1280(s6)
	.loc	0 186 33                        # source.c:186:33
	call	__extendsfdf2
.Ltmp4:
	.loc	0 186 44                        # source.c:186:44
	mv	a1, s10
	call	__adddf3
.Ltmp5:
	.loc	0 186 33                        # source.c:186:33
	call	__truncdfsf2
.Ltmp6:
	fmv.w.x	fa4, a0
	.loc	0 186 27                        # source.c:186:27
	fsqrt.s	fa5, fa4
	.loc	0 186 25                        # source.c:186:25
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_39
.LBB0_23:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 25                          # source.c:0:25
	ld	s6, 48(sp)                      # 8-byte Folded Reload
	.loc	0 186 33                        # source.c:186:33
	slli	s6, s6, 2
	add	s6, s6, s9
	lw	a0, 1024(s6)
	flw	fa4, 308(sp)                    # 4-byte Folded Reload
	.loc	0 186 25                        # source.c:186:25
	fdiv.s	fa5, fa4, fa5
	.loc	0 186 18                        # source.c:186:18
	fsw	fa5, 1280(s0)
	.loc	0 186 33                        # source.c:186:33
	call	__extendsfdf2
.Ltmp7:
	.loc	0 186 44                        # source.c:186:44
	mv	a1, s10
	call	__adddf3
.Ltmp8:
	.loc	0 186 33                        # source.c:186:33
	call	__truncdfsf2
.Ltmp9:
	fmv.w.x	fa4, a0
	.loc	0 186 27                        # source.c:186:27
	fsqrt.s	fa5, fa4
	.loc	0 186 25                        # source.c:186:25
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_40
.LBB0_24:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 25                          # source.c:0:25
	ld	s0, 40(sp)                      # 8-byte Folded Reload
	.loc	0 186 33                        # source.c:186:33
	slli	s0, s0, 2
	add	a0, s9, s0
	lw	a0, 1024(a0)
	flw	fa4, 308(sp)                    # 4-byte Folded Reload
	.loc	0 186 25                        # source.c:186:25
	fdiv.s	fa5, fa4, fa5
	.loc	0 186 18                        # source.c:186:18
	fsw	fa5, 1280(s6)
	.loc	0 186 33                        # source.c:186:33
	call	__extendsfdf2
.Ltmp10:
	.loc	0 186 44                        # source.c:186:44
	mv	a1, s10
	call	__adddf3
.Ltmp11:
	.loc	0 186 33                        # source.c:186:33
	call	__truncdfsf2
.Ltmp12:
	fmv.w.x	fa4, a0
	.loc	0 186 27                        # source.c:186:27
	fsqrt.s	fa5, fa4
	.loc	0 186 25                        # source.c:186:25
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_41
.LBB0_25:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 25                          # source.c:0:25
	flw	fa2, 308(sp)                    # 4-byte Folded Reload
	.loc	0 186 25                        # source.c:186:25
	fdiv.s	fa5, fa2, fa5
	.loc	0 186 7                         # source.c:186:7
	addi	a0, s9, 1280
	.loc	0 194 51 is_stmt 1              # source.c:194:51
	add	s4, s4, s11
	.loc	0 186 7                         # source.c:186:7
	add	s0, s0, a0
	.loc	0 186 18 is_stmt 0              # source.c:186:18
	fsw	fa5, 0(s0)
	ld	a1, 16(sp)                      # 8-byte Folded Reload
	.loc	0 199 51 is_stmt 1              # source.c:199:51
	add	a1, a1, s11
	ld	a2, 72(sp)                      # 8-byte Folded Reload
	.loc	0 207 51                        # source.c:207:51
	addi	a2, a2, 1536
	.loc	0 192 7                         # source.c:192:7
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	.loc	0 194 9                         # source.c:194:9
	#APP
	vle32.v	v1, (s4)
	#NO_APP
.Lpcrel_hi9:
	.loc	0 210 51                        # source.c:210:51
	auipc	a3, %pcrel_hi(.L_MergedGlobals.1)
	ld	a4, 328(sp)                     # 8-byte Folded Reload
	.loc	0 195 9                         # source.c:195:9
	#APP
	vle32.v	v2, (a4)
	#NO_APP
	ld	a4, 24(sp)                      # 8-byte Folded Reload
	.loc	0 212 51                        # source.c:212:51
	add	a4, a4, s11
	.loc	0 197 51                        # source.c:197:51
	add	a0, a0, s11
	.loc	0 196 9                         # source.c:196:9
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 197 9                         # source.c:197:9
	#APP
	vle32.v	v1, (a0)
	#NO_APP
.Lpcrel_hi10:
	auipc	a0, %pcrel_hi(.LCPI0_3)
	.loc	0 210 51                        # source.c:210:51
	addi	s6, a3, %pcrel_lo(.Lpcrel_hi9)
	add	a3, s6, s11
	.loc	0 198 9                         # source.c:198:9
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 199 9                         # source.c:199:9
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	.loc	0 207 9                         # source.c:207:9
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 221 51                        # source.c:221:51
	addi	a2, a3, 256
	.loc	0 208 9                         # source.c:208:9
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	.loc	0 209 9                         # source.c:209:9
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 210 9                         # source.c:210:9
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 211 9                         # source.c:211:9
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 212 9                         # source.c:212:9
	#APP
	vse32.v	v2, (a4)
	#NO_APP
	flw	fa5, 84(sp)                     # 4-byte Folded Reload
	.loc	0 220 9                         # source.c:220:9
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 221 9                         # source.c:221:9
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	flw	fa5, %pcrel_lo(.Lpcrel_hi10)(a0)
	.loc	0 222 9                         # source.c:222:9
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa4, 88(sp)                     # 4-byte Folded Reload
	.loc	0 223 9                         # source.c:223:9
	#APP
	vfmv.v.f	v1, fa4
	#NO_APP
	ld	a0, 64(sp)                      # 8-byte Folded Reload
	.loc	0 224 9                         # source.c:224:9
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	.loc	0 225 9                         # source.c:225:9
	#APP
	vfmv.v.f	v4, fa5
	#NO_APP
	.loc	0 226 9                         # source.c:226:9
	#APP
	vfmul.vv	v5, v2, v4
	#NO_APP
	.loc	0 227 9                         # source.c:227:9
	#APP
	vfmul.vv	v2, v1, v5
	#NO_APP
	.loc	0 228 9                         # source.c:228:9
	#APP
	vfadd.vv	v1, v3, v2
	#NO_APP
	.loc	0 229 9                         # source.c:229:9
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	li	a0, 0
	ld	s4, 336(sp)                     # 8-byte Folded Reload
	mv	ra, s9
	ld	a6, 168(sp)                     # 8-byte Folded Reload
	flw	fa3, 12(sp)                     # 4-byte Folded Reload
	ld	a7, 160(sp)                     # 8-byte Folded Reload
	ld	t2, 152(sp)                     # 8-byte Folded Reload
	ld	t3, 144(sp)                     # 8-byte Folded Reload
	li	t0, 15
	li	t1, 16
	ld	t4, 136(sp)                     # 8-byte Folded Reload
	ld	s0, 128(sp)                     # 8-byte Folded Reload
	ld	a5, 120(sp)                     # 8-byte Folded Reload
.LBB0_26:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	.loc	0 239 13                        # source.c:239:13
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	add	a1, s8, a0
	.loc	0 244 15                        # source.c:244:15
	add	a2, a5, a0
	#APP
	vlse32.v	v1, (a2), s1
	#NO_APP
	.loc	0 245 63                        # source.c:245:63
	flw	fa5, -768(a1)
	.loc	0 245 15 is_stmt 0              # source.c:245:15
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 246 15 is_stmt 1              # source.c:246:15
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 247 63                        # source.c:247:63
	flw	fa5, 0(a1)
	.loc	0 249 15                        # source.c:249:15
	add	a2, s0, a0
	.loc	0 247 15                        # source.c:247:15
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 248 15                        # source.c:248:15
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 249 15                        # source.c:249:15
	#APP
	vsse32.v	v2, (a2), s1
	#NO_APP
	.loc	0 250 63                        # source.c:250:63
	flw	fa5, 256(a1)
	.loc	0 244 62                        # source.c:244:62
	add	a2, a6, a0
	.loc	0 250 15                        # source.c:250:15
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 251 15                        # source.c:251:15
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 252 63                        # source.c:252:63
	flw	fa5, 0(a2)
	.loc	0 254 15                        # source.c:254:15
	add	a3, t4, a0
	.loc	0 264 13                        # source.c:264:13
	add	a4, t3, a0
	.loc	0 252 15                        # source.c:252:15
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 253 15                        # source.c:253:15
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 254 15                        # source.c:254:15
	#APP
	vsse32.v	v2, (a3), s1
	#NO_APP
	.loc	0 262 11                        # source.c:262:11
	#APP
	vsetvli	a3, t0, e32, m1, ta, ma
	#NO_APP
	.loc	0 264 13                        # source.c:264:13
	#APP
	vlse32.v	v1, (a4), s1
	#NO_APP
	.loc	0 265 61                        # source.c:265:61
	flw	fa5, -768(a1)
	.loc	0 265 13 is_stmt 0              # source.c:265:13
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 266 13 is_stmt 1              # source.c:266:13
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 267 61                        # source.c:267:61
	flw	fa5, 0(a1)
	.loc	0 269 13                        # source.c:269:13
	add	a3, t2, a0
	.loc	0 267 13                        # source.c:267:13
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 268 13                        # source.c:268:13
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 269 13                        # source.c:269:13
	#APP
	vsse32.v	v2, (a3), s1
	#NO_APP
	.loc	0 270 61                        # source.c:270:61
	flw	fa5, 256(a1)
	.loc	0 270 13 is_stmt 0              # source.c:270:13
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 271 13 is_stmt 1              # source.c:271:13
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 272 61                        # source.c:272:61
	flw	fa5, 0(a2)
	.loc	0 272 13 is_stmt 0              # source.c:272:13
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 273 13 is_stmt 1              # source.c:273:13
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 274 13                        # source.c:274:13
	add	a1, a7, a0
	#APP
	vsse32.v	v2, (a1), s1
	#NO_APP
	.loc	0 233 26                        # source.c:233:26
	addi	a0, a0, 4
	.loc	0 233 5 is_stmt 0               # source.c:233:5
	bne	a0, t1, .LBB0_26
# %bb.27:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 5                           # source.c:0:5
	ld	a7, 176(sp)                     # 8-byte Folded Reload
	ld	t0, 248(sp)                     # 8-byte Folded Reload
	ld	t1, 184(sp)                     # 8-byte Folded Reload
	ld	t2, 256(sp)                     # 8-byte Folded Reload
	ld	t3, 192(sp)                     # 8-byte Folded Reload
	ld	t4, 264(sp)                     # 8-byte Folded Reload
	ld	a6, 312(sp)                     # 8-byte Folded Reload
.LBB0_28:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_29 Depth 3
	slli	t5, a6, 2
	add	t6, ra, t5
	add	t5, t5, s6
	li	a2, 15
	mv	a3, a7
	mv	a4, t0
	mv	a5, t1
	mv	a0, t2
	mv	a1, t3
	mv	s0, t4
.LBB0_29:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_28 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 289 15 is_stmt 1              # source.c:289:15
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 294 17                        # source.c:294:17
	#APP
	vlse32.v	v1, (a1), s1
	#NO_APP
	.loc	0 295 65                        # source.c:295:65
	flw	fa5, 512(t6)
	.loc	0 295 17 is_stmt 0              # source.c:295:17
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 296 17 is_stmt 1              # source.c:296:17
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 297 65                        # source.c:297:65
	flw	fa5, 1280(t6)
	.loc	0 297 17 is_stmt 0              # source.c:297:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 298 17 is_stmt 1              # source.c:298:17
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 299 17                        # source.c:299:17
	#APP
	vsse32.v	v2, (a5), s1
	#NO_APP
	.loc	0 300 65                        # source.c:300:65
	flw	fa5, 1536(t6)
	.loc	0 300 17 is_stmt 0              # source.c:300:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 301 17 is_stmt 1              # source.c:301:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 302 65                        # source.c:302:65
	flw	fa5, 0(t5)
	.loc	0 302 17 is_stmt 0              # source.c:302:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 303 17 is_stmt 1              # source.c:303:17
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 304 17                        # source.c:304:17
	#APP
	vsse32.v	v2, (a3), s1
	#NO_APP
	.loc	0 294 17                        # source.c:294:17
	#APP
	vlse32.v	v1, (s0), s1
	#NO_APP
	.loc	0 295 65                        # source.c:295:65
	flw	fa5, 512(t6)
	.loc	0 295 17 is_stmt 0              # source.c:295:17
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 296 17 is_stmt 1              # source.c:296:17
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 297 65                        # source.c:297:65
	flw	fa5, 1280(t6)
	.loc	0 297 17 is_stmt 0              # source.c:297:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 298 17 is_stmt 1              # source.c:298:17
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 299 17                        # source.c:299:17
	#APP
	vsse32.v	v2, (a0), s1
	#NO_APP
	.loc	0 300 65                        # source.c:300:65
	flw	fa5, 1536(t6)
	.loc	0 300 17 is_stmt 0              # source.c:300:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 301 17 is_stmt 1              # source.c:301:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 302 65                        # source.c:302:65
	flw	fa5, 0(t5)
	.loc	0 283 24                        # source.c:283:24
	addi	a1, a1, 256
	addi	s0, s0, 256
	addi	a0, a0, 256
	.loc	0 302 17                        # source.c:302:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 303 17                        # source.c:303:17
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 304 17                        # source.c:304:17
	#APP
	vsse32.v	v2, (a4), s1
	#NO_APP
	.loc	0 283 24                        # source.c:283:24
	addi	a5, a5, 256
	addi	a4, a4, 256
	addi	a2, a2, -1
	addi	a3, a3, 256
	.loc	0 283 7 is_stmt 0               # source.c:283:7
	bnez	a2, .LBB0_29
# %bb.30:                               #   in Loop: Header=BB0_28 Depth=2
	.loc	0 281 47 is_stmt 1              # source.c:281:47
	addi	a6, a6, 1
	.loc	0 281 5 is_stmt 0               # source.c:281:5
	addi	t4, t4, 4
	addi	t3, t3, 4
	addi	t2, t2, 4
	addi	t1, t1, 4
	addi	t0, t0, 4
	addi	a7, a7, 4
	bne	a6, s4, .LBB0_28
# %bb.31:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 5                           # source.c:0:5
	ld	a7, 272(sp)                     # 8-byte Folded Reload
	ld	a6, 280(sp)                     # 8-byte Folded Reload
	ld	s8, 288(sp)                     # 8-byte Folded Reload
	ld	s9, 224(sp)                     # 8-byte Folded Reload
	ld	s10, 232(sp)                    # 8-byte Folded Reload
	ld	s11, 240(sp)                    # 8-byte Folded Reload
	ld	t5, 312(sp)                     # 8-byte Folded Reload
	sd	s6, 328(sp)                     # 8-byte Folded Spill
.LBB0_32:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_33 Depth 3
                                        #         Child Loop BB0_34 Depth 4
	slli	a3, t5, 2
	add	a2, ra, a3
	add	a3, a3, s6
	li	t6, 63
	mv	s4, a7
	mv	t0, a6
	mv	t1, s8
	mv	t2, s9
	mv	t3, s10
	mv	t4, s11
.LBB0_33:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_32 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_34 Depth 4
	li	a0, 16
	mv	a1, s4
	mv	s6, t0
	mv	ra, t1
	mv	s0, t2
	mv	a4, t3
	mv	a5, t4
.LBB0_34:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_32 Depth=2
                                        #       Parent Loop BB0_33 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 343 17 is_stmt 1              # source.c:343:17
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 348 19                        # source.c:348:19
	#APP
	vlse32.v	v1, (a5), s1
	#NO_APP
	.loc	0 349 67                        # source.c:349:67
	flw	fa5, 512(a2)
	.loc	0 349 19 is_stmt 0              # source.c:349:19
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 350 19 is_stmt 1              # source.c:350:19
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 351 67                        # source.c:351:67
	flw	fa5, 1280(a2)
	.loc	0 351 19 is_stmt 0              # source.c:351:19
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 352 19 is_stmt 1              # source.c:352:19
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 353 19                        # source.c:353:19
	#APP
	vsse32.v	v2, (a4), s1
	#NO_APP
	.loc	0 354 67                        # source.c:354:67
	flw	fa5, 1536(a2)
	.loc	0 354 19 is_stmt 0              # source.c:354:19
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 355 19 is_stmt 1              # source.c:355:19
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 356 67                        # source.c:356:67
	flw	fa5, 0(a3)
	.loc	0 356 19 is_stmt 0              # source.c:356:19
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 357 19 is_stmt 1              # source.c:357:19
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 358 19                        # source.c:358:19
	#APP
	vsse32.v	v2, (s0), s1
	#NO_APP
	.loc	0 348 19                        # source.c:348:19
	#APP
	vlse32.v	v1, (ra), s1
	#NO_APP
	.loc	0 349 67                        # source.c:349:67
	flw	fa5, 512(a2)
	.loc	0 349 19 is_stmt 0              # source.c:349:19
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 350 19 is_stmt 1              # source.c:350:19
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 351 67                        # source.c:351:67
	flw	fa5, 1280(a2)
	.loc	0 351 19 is_stmt 0              # source.c:351:19
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 352 19 is_stmt 1              # source.c:352:19
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 353 19                        # source.c:353:19
	#APP
	vsse32.v	v2, (s6), s1
	#NO_APP
	.loc	0 354 67                        # source.c:354:67
	flw	fa5, 1536(a2)
	.loc	0 354 19 is_stmt 0              # source.c:354:19
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 355 19 is_stmt 1              # source.c:355:19
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 356 67                        # source.c:356:67
	flw	fa5, 0(a3)
	.loc	0 337 26                        # source.c:337:26
	addi	a5, a5, 256
	addi	a4, a4, 256
	addi	s0, s0, 256
	.loc	0 356 19                        # source.c:356:19
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 357 19                        # source.c:357:19
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 358 19                        # source.c:358:19
	#APP
	vsse32.v	v2, (a1), s1
	#NO_APP
	.loc	0 337 26                        # source.c:337:26
	addi	ra, ra, 256
	addi	s6, s6, 256
	addi	a0, a0, -1
	addi	a1, a1, 256
	.loc	0 337 9 is_stmt 0               # source.c:337:9
	bnez	a0, .LBB0_34
# %bb.35:                               #   in Loop: Header=BB0_33 Depth=3
	.loc	0 335 33 is_stmt 1              # source.c:335:33
	addi	t6, t6, 1
	.loc	0 335 7 is_stmt 0               # source.c:335:7
	add	t4, t4, s7
	add	t3, t3, s7
	add	t2, t2, s7
	add	t1, t1, s7
	add	t0, t0, s7
	add	s4, s4, s7
	bne	t6, s3, .LBB0_33
# %bb.36:                               #   in Loop: Header=BB0_32 Depth=2
	.loc	0 333 47 is_stmt 1              # source.c:333:47
	addi	t5, t5, 1
	.loc	0 333 5 is_stmt 0               # source.c:333:5
	addi	s11, s11, 4
	addi	s10, s10, 4
	addi	s9, s9, 4
	addi	s8, s8, 4
	addi	a6, a6, 4
	addi	a7, a7, 4
	ld	t3, 336(sp)                     # 8-byte Folded Reload
	ld	ra, 320(sp)                     # 8-byte Folded Reload
	ld	s6, 328(sp)                     # 8-byte Folded Reload
	bne	t5, t3, .LBB0_32
# %bb.37:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 5                           # source.c:0:5
	ld	t0, 104(sp)                     # 8-byte Folded Reload
	.loc	0 53 28 is_stmt 1               # source.c:53:28
	addi	t0, t0, 1
	ld	s8, 312(sp)                     # 8-byte Folded Reload
	.loc	0 53 3 is_stmt 0                # source.c:53:3
	addi	s8, s8, 4
	addi	t3, t3, 4
	ld	t4, 96(sp)                      # 8-byte Folded Reload
	addi	t4, t4, 16
	ld	a0, 296(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 296(sp)                     # 8-byte Folded Spill
	ld	a0, 216(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 216(sp)                     # 8-byte Folded Spill
	ld	a0, 208(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 208(sp)                     # 8-byte Folded Spill
	ld	a0, 200(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 200(sp)                     # 8-byte Folded Spill
	ld	s0, 136(sp)                     # 8-byte Folded Reload
	addi	s0, s0, 16
	ld	a0, 128(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 16
	ld	a5, 120(sp)                     # 8-byte Folded Reload
	addi	a5, a5, 16
	ld	t1, 160(sp)                     # 8-byte Folded Reload
	addi	t1, t1, 16
	ld	s4, 152(sp)                     # 8-byte Folded Reload
	addi	s4, s4, 16
	ld	a7, 144(sp)                     # 8-byte Folded Reload
	addi	a7, a7, 16
	ld	t2, 168(sp)                     # 8-byte Folded Reload
	addi	t2, t2, 16
	ld	a3, 112(sp)                     # 8-byte Folded Reload
	addi	a3, a3, 16
	ld	a1, 264(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 16
	sd	a1, 264(sp)                     # 8-byte Folded Spill
	ld	a1, 192(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 16
	sd	a1, 192(sp)                     # 8-byte Folded Spill
	ld	a1, 256(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 16
	sd	a1, 256(sp)                     # 8-byte Folded Spill
	ld	a1, 184(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 16
	sd	a1, 184(sp)                     # 8-byte Folded Spill
	ld	a1, 248(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 16
	sd	a1, 248(sp)                     # 8-byte Folded Spill
	ld	a1, 176(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 16
	sd	a1, 176(sp)                     # 8-byte Folded Spill
	ld	a1, 240(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 16
	sd	a1, 240(sp)                     # 8-byte Folded Spill
	ld	a1, 232(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 16
	sd	a1, 232(sp)                     # 8-byte Folded Spill
	ld	a1, 224(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 16
	sd	a1, 224(sp)                     # 8-byte Folded Spill
	ld	a1, 288(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 16
	sd	a1, 288(sp)                     # 8-byte Folded Spill
	ld	a1, 280(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 16
	sd	a1, 280(sp)                     # 8-byte Folded Spill
	ld	a1, 272(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 16
	sd	a1, 272(sp)                     # 8-byte Folded Spill
	lui	t6, 2
	lui	s6, 3
	lui	s9, 4
	lui	s10, 5
	lui	s11, 6
	lui	a4, 7
	lui	a1, 8
	li	a2, 16
	bne	t0, a2, .LBB0_1
	j	.LBB0_42
.LBB0_38:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 186 25 is_stmt 1              # source.c:186:25
	fmv.x.w	a0, fa4
	call	sqrtf
.Ltmp13:
	fmv.w.x	fa5, a0
	j	.LBB0_22
.LBB0_39:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
.Ltmp14:
	fmv.w.x	fa5, a0
	j	.LBB0_23
.LBB0_40:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
.Ltmp15:
	fmv.w.x	fa5, a0
	j	.LBB0_24
.LBB0_41:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
.Ltmp16:
	fmv.w.x	fa5, a0
	j	.LBB0_25
.LBB0_42:
	.loc	0 391 1 epilogue_begin          # source.c:391:1
	ld	ra, 440(sp)                     # 8-byte Folded Reload
	ld	s0, 432(sp)                     # 8-byte Folded Reload
	ld	s1, 424(sp)                     # 8-byte Folded Reload
	ld	s2, 416(sp)                     # 8-byte Folded Reload
	ld	s3, 408(sp)                     # 8-byte Folded Reload
	ld	s4, 400(sp)                     # 8-byte Folded Reload
	ld	s5, 392(sp)                     # 8-byte Folded Reload
	ld	s6, 384(sp)                     # 8-byte Folded Reload
	ld	s7, 376(sp)                     # 8-byte Folded Reload
	ld	s8, 368(sp)                     # 8-byte Folded Reload
	ld	s9, 360(sp)                     # 8-byte Folded Reload
	ld	s10, 352(sp)                    # 8-byte Folded Reload
	ld	s11, 344(sp)                    # 8-byte Folded Reload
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
	addi	sp, sp, 448
	.cfi_def_cfa_offset 0
	ret
.Ltmp17:
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
	.cfi_endproc
                                        # -- End function
	.type	I,@object                       # @I
	.section	.bss.I,"aw",@nobits
	.globl	I
	.p2align	2, 0x0
I:
	.zero	2097152
	.size	I, 2097152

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

	.type	DY,@object                      # @DY
	.section	.bss.DY,"aw",@nobits
	.globl	DY
	.p2align	2, 0x0
DY:
	.zero	2097152
	.size	DY, 2097152

	.type	DX,@object                      # @DX
	.section	.bss.DX,"aw",@nobits
	.globl	DX
	.p2align	2, 0x0
DX:
	.zero	2097152
	.size	DX, 2097152

	.type	DXnorm,@object                  # @DXnorm
	.section	.bss.DXnorm,"aw",@nobits
	.globl	DXnorm
	.p2align	2, 0x0
DXnorm:
	.zero	2097152
	.size	DXnorm, 2097152

	.type	DG,@object                      # @DG
	.section	.bss.DG,"aw",@nobits
	.globl	DG
	.p2align	2, 0x0
DG:
	.zero	256
	.size	DG, 256

	.type	DB,@object                      # @DB
	.section	.bss.DB,"aw",@nobits
	.globl	DB
	.p2align	2, 0x0
DB:
	.zero	256
	.size	DB, 256

	.type	S1,@object                      # @S1
	.section	.bss.S1,"aw",@nobits
	.globl	S1
	.p2align	2, 0x0
S1:
	.zero	256
	.size	S1, 256

	.type	S2,@object                      # @S2
	.section	.bss.S2,"aw",@nobits
	.globl	S2
	.p2align	2, 0x0
S2:
	.zero	256
	.size	S2, 256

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
	.globl	bn_mean
.set bn_mean, .L_MergedGlobals+512
	.size	bn_mean, 256
	.globl	running_mean
.set running_mean, .L_MergedGlobals+768
	.size	running_mean, 256
	.globl	bn_var
.set bn_var, .L_MergedGlobals+1024
	.size	bn_var, 256
	.globl	invstd
.set invstd, .L_MergedGlobals+1280
	.size	invstd, 256
	.globl	bn_gamma
.set bn_gamma, .L_MergedGlobals+1536
	.size	bn_gamma, 256
	.globl	bn_beta
.set bn_beta, .L_MergedGlobals.1
	.size	bn_beta, 256
	.globl	running_var
.set running_var, .L_MergedGlobals.1+256
	.size	running_var, 256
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
	.asciz	"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/vggnet_20261116/validation_rvv/8c2d7486bb6529ff57c7c483c2756b5da7ef349c7fe1e784af8608b6adc581ab" # string offset=114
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
	.addrsig_sym .L_MergedGlobals.1
	.section	.debug_line,"",@progbits
.Lline_table_start0:
