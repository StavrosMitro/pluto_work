	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_c2p0_zicsr2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zve32f1p0_zve32x1p0_zve64f1p0_zve64x1p0_zvl32b1p0_zvl64b1p0"
	.file	"source.c"
	.section	.rodata.cst8,"aM",@progbits,8
	.p2align	3, 0x0                          # -- Begin function kernel
.LCPI0_0:
	.quad	4532020583610935537             # 0x3ee4f8b588e368f1
	.section	.text.kernel,"ax",@progbits
	.globl	kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
.Lfunc_begin0:
	.file	0 "/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/vggnet_20261116/validation_rvv/9f2e521a2a1dce782df412d50fb20f9123aaaa02f16809115179b7b4d18dfd1e" "source.c" md5 0x9c6bcfa73d289a2a367d5cc00b742d3b
	.loc	0 28 0                          # source.c:28:0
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
	li	s3, 0
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(DY)
	lui	s1, 1
.Lpcrel_hi1:
	auipc	a1, %pcrel_hi(DXnorm)
.Lpcrel_hi2:
	auipc	a2, %pcrel_hi(Xnorm)
	lui	s6, 16
	lui	a6, 496
	lui	a4, 511
.Lpcrel_hi3:
	auipc	a5, %pcrel_hi(.L_MergedGlobals)
.Lpcrel_hi4:
	auipc	a3, %pcrel_hi(DX)
	fmv.w.x	fa5, zero
	fsw	fa5, 36(sp)                     # 4-byte Folded Spill
	li	s0, 256
	li	s7, 31
	lui	a7, 260096
	lui	t0, 512
	lui	s8, 286720
	li	s9, 63
	addi	t5, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	a0, a1, %pcrel_lo(.Lpcrel_hi1)
	addi	a1, a2, %pcrel_lo(.Lpcrel_hi2)
	addi	s11, a5, %pcrel_lo(.Lpcrel_hi3)
	addi	a3, a3, %pcrel_lo(.Lpcrel_hi4)
	fmv.w.x	fa4, a7
	addiw	a2, t0, -256
	sd	a2, 8(sp)                       # 8-byte Folded Spill
	add	t1, t5, s1
	add	t0, a0, s1
	add	a7, a1, s1
	add	t2, t5, s6
	add	t3, a0, s6
	add	t4, a1, s6
	add	a2, t5, a6
	sd	a2, 232(sp)                     # 8-byte Folded Spill
	add	ra, a0, a6
	add	s5, a1, a6
	add	a2, a1, a4
	sd	a2, 224(sp)                     # 8-byte Folded Spill
	add	a2, a0, a4
	sd	a2, 216(sp)                     # 8-byte Folded Spill
	add	a4, a4, t5
	sd	a4, 208(sp)                     # 8-byte Folded Spill
	addi	s4, a1, 256
	addi	a5, a0, 256
	sd	t5, 176(sp)                     # 8-byte Folded Spill
	addi	s2, t5, 256
	addi	t6, s11, 512
	sd	a1, 16(sp)                      # 8-byte Folded Spill
	mv	t5, a1
	li	a1, 0
	sd	a0, 24(sp)                      # 8-byte Folded Spill
	sd	a0, 200(sp)                     # 8-byte Folded Spill
	li	s10, 8
	fsw	fa4, 244(sp)                    # 4-byte Folded Spill
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #     Child Loop BB0_4 Depth 2
                                        #       Child Loop BB0_5 Depth 3
                                        #     Child Loop BB0_8 Depth 2
                                        #       Child Loop BB0_9 Depth 3
                                        #         Child Loop BB0_10 Depth 4
                                        #     Child Loop BB0_14 Depth 2
                                        #       Child Loop BB0_15 Depth 3
                                        #     Child Loop BB0_18 Depth 2
                                        #     Child Loop BB0_28 Depth 2
                                        #       Child Loop BB0_29 Depth 3
                                        #         Child Loop BB0_30 Depth 4
	sd	a3, 192(sp)                     # 8-byte Folded Spill
	sd	t5, 72(sp)                      # 8-byte Folded Spill
.Ltmp0:
	.loc	0 54 14 prologue_end            # source.c:54:14
	slli	a0, a1, 5
	.loc	0 56 7                          # source.c:56:7
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	.loc	0 59 51                         # source.c:59:51
	add	a4, s11, a0
	mv	t5, a1
	ld	a1, 176(sp)                     # 8-byte Folded Reload
	.loc	0 58 51                         # source.c:58:51
	add	a1, a1, a0
	ld	a2, 24(sp)                      # 8-byte Folded Reload
	.loc	0 61 51                         # source.c:61:51
	add	a2, a2, a0
	ld	a3, 16(sp)                      # 8-byte Folded Reload
	.loc	0 79 51                         # source.c:79:51
	add	a0, a0, a3
	.loc	0 58 9                          # source.c:58:9
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 70 51                         # source.c:70:51
	addi	a1, a4, 256
	.loc	0 59 9                          # source.c:59:9
	#APP
	vle32.v	v2, (a4)
	#NO_APP
	.loc	0 60 9                          # source.c:60:9
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 61 9                          # source.c:61:9
	#APP
	vse32.v	v3, (a2)
	#NO_APP
	flw	fa5, 36(sp)                     # 4-byte Folded Reload
	.loc	0 69 9                          # source.c:69:9
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 70 9                          # source.c:70:9
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	.loc	0 78 9                          # source.c:78:9
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 79 9                          # source.c:79:9
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	.loc	0 80 9                          # source.c:80:9
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 81 9                          # source.c:81:9
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 82 9                          # source.c:82:9
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	sd	a1, 56(sp)                      # 8-byte Folded Spill
	.loc	0 83 9                          # source.c:83:9
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	.loc	0 91 9                          # source.c:91:9
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 92 51                         # source.c:92:51
	addi	a0, a4, 512
	.loc	0 92 9 is_stmt 0                # source.c:92:9
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	.loc	0 100 9 is_stmt 1               # source.c:100:9
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 101 9                         # source.c:101:9
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	.loc	0 102 9                         # source.c:102:9
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	sd	a0, 48(sp)                      # 8-byte Folded Spill
	.loc	0 103 9                         # source.c:103:9
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	sd	a4, 64(sp)                      # 8-byte Folded Spill
	.loc	0 54 14                         # source.c:54:14
	addi	a6, a4, 544
	sd	t5, 80(sp)                      # 8-byte Folded Spill
	slli	t5, t5, 3
	sd	t5, 40(sp)                      # 8-byte Folded Spill
	sd	t6, 184(sp)                     # 8-byte Folded Spill
	sd	s2, 88(sp)                      # 8-byte Folded Spill
	sd	a5, 96(sp)                      # 8-byte Folded Spill
	mv	a2, a5
	sd	s4, 104(sp)                     # 8-byte Folded Spill
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	.loc	0 110 9                         # source.c:110:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 111 50                        # source.c:111:50
	flw	fa5, -256(t6)
	.loc	0 111 9 is_stmt 0               # source.c:111:9
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	.loc	0 112 50 is_stmt 1              # source.c:112:50
	flw	fa5, 0(t6)
	.loc	0 112 9 is_stmt 0               # source.c:112:9
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	.loc	0 116 11 is_stmt 1              # source.c:116:11
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	.loc	0 118 13                        # source.c:118:13
	#APP
	vlse32.v	v1, (s2), s0
	#NO_APP
	.loc	0 119 61                        # source.c:119:61
	flw	fa5, -512(t6)
	.loc	0 119 13 is_stmt 0              # source.c:119:13
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 120 13 is_stmt 1              # source.c:120:13
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 121 13                        # source.c:121:13
	#APP
	vsse32.v	v3, (a2), s0
	#NO_APP
	.loc	0 122 13                        # source.c:122:13
	#APP
	vlse32.v	v1, (s4), s0
	#NO_APP
	.loc	0 123 13                        # source.c:123:13
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 124 13                        # source.c:124:13
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	.loc	0 125 13                        # source.c:125:13
	#APP
	vfredosum.vs	v30, v3, v30
	#NO_APP
	.loc	0 129 9                         # source.c:129:9
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, -256(t6)
	.loc	0 130 9                         # source.c:130:9
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	.loc	0 107 26                        # source.c:107:26
	addi	a2, a2, 4
	addi	s4, s4, 4
	.loc	0 130 9                         # source.c:130:9
	fsw	fa5, 0(t6)
	.loc	0 107 26                        # source.c:107:26
	addi	t6, t6, 4
	addi	s2, s2, 4
	.loc	0 107 5 is_stmt 0               # source.c:107:5
	bne	t6, a6, .LBB0_2
# %bb.3:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 137 9 is_stmt 1               # source.c:137:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	sd	a7, 152(sp)                     # 8-byte Folded Spill
	sd	t0, 160(sp)                     # 8-byte Folded Spill
	sd	t1, 168(sp)                     # 8-byte Folded Spill
	mv	a4, s3
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_5 Depth 3
	.loc	0 141 52                        # source.c:141:52
	slli	a0, a4, 2
	add	a0, a0, s11
	flw	fa5, 256(a0)
	.loc	0 141 11 is_stmt 0              # source.c:141:11
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	.loc	0 142 52 is_stmt 1              # source.c:142:52
	flw	fa5, 512(a0)
	.loc	0 142 11 is_stmt 0              # source.c:142:11
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	li	a5, 15
	mv	a1, a7
	mv	a2, t0
	mv	a3, t1
.LBB0_5:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 150 19 is_stmt 1              # source.c:150:19
	#APP
	vlse32.v	v1, (a3), s0
	#NO_APP
	.loc	0 151 67                        # source.c:151:67
	flw	fa5, 0(a0)
	.loc	0 151 19 is_stmt 0              # source.c:151:19
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 152 19 is_stmt 1              # source.c:152:19
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 153 19                        # source.c:153:19
	#APP
	vsse32.v	v3, (a2), s0
	#NO_APP
	.loc	0 154 19                        # source.c:154:19
	#APP
	vlse32.v	v1, (a1), s0
	#NO_APP
	.loc	0 155 19                        # source.c:155:19
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 156 19                        # source.c:156:19
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	.loc	0 157 19                        # source.c:157:19
	#APP
	vfredosum.vs	v30, v3, v30
	#NO_APP
	.loc	0 144 29                        # source.c:144:29
	add	a3, a3, s1
	add	a2, a2, s1
	addi	a5, a5, -1
	add	a1, a1, s1
	.loc	0 144 13 is_stmt 0              # source.c:144:13
	bnez	a5, .LBB0_5
# %bb.6:                                #   in Loop: Header=BB0_4 Depth=2
	.loc	0 164 11 is_stmt 1              # source.c:164:11
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 256(a0)
	.loc	0 165 11                        # source.c:165:11
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	.loc	0 138 38                        # source.c:138:38
	addi	a4, a4, 1
	.loc	0 138 7 is_stmt 0               # source.c:138:7
	addi	t1, t1, 4
	addi	t0, t0, 4
	.loc	0 165 11 is_stmt 1              # source.c:165:11
	fsw	fa5, 512(a0)
	.loc	0 138 7                         # source.c:138:7
	addi	a7, a7, 4
	bne	a4, s10, .LBB0_4
# %bb.7:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 173 9                         # source.c:173:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	sd	t4, 128(sp)                     # 8-byte Folded Spill
	mv	a7, t4
	sd	t3, 136(sp)                     # 8-byte Folded Spill
	mv	t0, t3
	sd	t2, 144(sp)                     # 8-byte Folded Spill
	mv	t1, t2
	mv	t2, s3
.LBB0_8:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_9 Depth 3
                                        #         Child Loop BB0_10 Depth 4
	.loc	0 177 52                        # source.c:177:52
	slli	a5, t2, 2
	add	a5, a5, s11
	flw	fa5, 256(a5)
	.loc	0 177 11 is_stmt 0              # source.c:177:11
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	.loc	0 178 52 is_stmt 1              # source.c:178:52
	flw	fa5, 512(a5)
	.loc	0 178 11 is_stmt 0              # source.c:178:11
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	li	t3, 1
	mv	t4, a7
	mv	t5, t0
	mv	a0, t1
.LBB0_9:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_8 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_10 Depth 4
	.loc	0 0 11                          # source.c:0:11
	li	a4, 16
	mv	a1, t4
	mv	a2, t5
	mv	a3, a0
.LBB0_10:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_8 Depth=2
                                        #       Parent Loop BB0_9 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 189 23 is_stmt 1              # source.c:189:23
	#APP
	vlse32.v	v1, (a3), s0
	#NO_APP
	.loc	0 190 71                        # source.c:190:71
	flw	fa5, 0(a5)
	.loc	0 190 23 is_stmt 0              # source.c:190:23
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 191 23 is_stmt 1              # source.c:191:23
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 192 23                        # source.c:192:23
	#APP
	vsse32.v	v3, (a2), s0
	#NO_APP
	.loc	0 193 23                        # source.c:193:23
	#APP
	vlse32.v	v1, (a1), s0
	#NO_APP
	.loc	0 194 23                        # source.c:194:23
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 195 23                        # source.c:195:23
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	.loc	0 196 23                        # source.c:196:23
	#APP
	vfredosum.vs	v30, v3, v30
	#NO_APP
	.loc	0 183 33                        # source.c:183:33
	add	a3, a3, s1
	add	a2, a2, s1
	addi	a4, a4, -1
	add	a1, a1, s1
	.loc	0 183 17 is_stmt 0              # source.c:183:17
	bnez	a4, .LBB0_10
# %bb.11:                               #   in Loop: Header=BB0_9 Depth=3
	.loc	0 180 38 is_stmt 1              # source.c:180:38
	addi	t3, t3, 1
	.loc	0 180 13 is_stmt 0              # source.c:180:13
	add	a0, a0, s6
	add	t5, t5, s6
	add	t4, t4, s6
	bne	t3, s7, .LBB0_9
# %bb.12:                               #   in Loop: Header=BB0_8 Depth=2
	.loc	0 206 11 is_stmt 1              # source.c:206:11
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 256(a5)
	.loc	0 207 11                        # source.c:207:11
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	.loc	0 174 38                        # source.c:174:38
	addi	t2, t2, 1
	.loc	0 174 7 is_stmt 0               # source.c:174:7
	addi	t1, t1, 4
	addi	t0, t0, 4
	.loc	0 207 11 is_stmt 1              # source.c:207:11
	fsw	fa5, 512(a5)
	.loc	0 174 7                         # source.c:174:7
	addi	a7, a7, 4
	bne	t2, s10, .LBB0_8
# %bb.13:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 215 9                         # source.c:215:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	mv	a7, s5
	mv	t0, ra
	ld	t1, 232(sp)                     # 8-byte Folded Reload
	mv	a4, s3
.LBB0_14:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_15 Depth 3
	.loc	0 219 52                        # source.c:219:52
	slli	a0, a4, 2
	add	a0, a0, s11
	flw	fa5, 256(a0)
	.loc	0 219 11 is_stmt 0              # source.c:219:11
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	.loc	0 220 52 is_stmt 1              # source.c:220:52
	flw	fa5, 512(a0)
	.loc	0 220 11 is_stmt 0              # source.c:220:11
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	li	a5, 15
	mv	a1, a7
	mv	a2, t0
	mv	a3, t1
.LBB0_15:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_14 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 228 19 is_stmt 1              # source.c:228:19
	#APP
	vlse32.v	v1, (a3), s0
	#NO_APP
	.loc	0 229 67                        # source.c:229:67
	flw	fa5, 0(a0)
	.loc	0 229 19 is_stmt 0              # source.c:229:19
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 230 19 is_stmt 1              # source.c:230:19
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 231 19                        # source.c:231:19
	#APP
	vsse32.v	v3, (a2), s0
	#NO_APP
	.loc	0 232 19                        # source.c:232:19
	#APP
	vlse32.v	v1, (a1), s0
	#NO_APP
	.loc	0 233 19                        # source.c:233:19
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 234 19                        # source.c:234:19
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	.loc	0 235 19                        # source.c:235:19
	#APP
	vfredosum.vs	v30, v3, v30
	#NO_APP
	.loc	0 222 29                        # source.c:222:29
	add	a3, a3, s1
	add	a2, a2, s1
	addi	a5, a5, -1
	add	a1, a1, s1
	.loc	0 222 13 is_stmt 0              # source.c:222:13
	bnez	a5, .LBB0_15
# %bb.16:                               #   in Loop: Header=BB0_14 Depth=2
	.loc	0 242 11 is_stmt 1              # source.c:242:11
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 256(a0)
	.loc	0 243 11                        # source.c:243:11
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	.loc	0 216 38                        # source.c:216:38
	addi	a4, a4, 1
	.loc	0 216 7 is_stmt 0               # source.c:216:7
	addi	t1, t1, 4
	addi	t0, t0, 4
	.loc	0 243 11 is_stmt 1              # source.c:243:11
	fsw	fa5, 512(a0)
	.loc	0 216 7                         # source.c:216:7
	addi	a7, a7, 4
	bne	a4, s10, .LBB0_14
# %bb.17:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 7 is_stmt 0                 # source.c:0:7
	sd	s5, 112(sp)                     # 8-byte Folded Spill
	sd	ra, 120(sp)                     # 8-byte Folded Spill
	ld	a0, 184(sp)                     # 8-byte Folded Reload
	ld	a1, 208(sp)                     # 8-byte Folded Reload
	ld	a2, 216(sp)                     # 8-byte Folded Reload
	ld	a3, 224(sp)                     # 8-byte Folded Reload
.LBB0_18:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	.loc	0 251 9 is_stmt 1               # source.c:251:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 252 50                        # source.c:252:50
	flw	fa5, -256(a0)
	.loc	0 252 9 is_stmt 0               # source.c:252:9
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	.loc	0 253 50 is_stmt 1              # source.c:253:50
	flw	fa5, 0(a0)
	.loc	0 253 9 is_stmt 0               # source.c:253:9
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	.loc	0 257 11 is_stmt 1              # source.c:257:11
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	.loc	0 259 13                        # source.c:259:13
	#APP
	vlse32.v	v1, (a1), s0
	#NO_APP
	.loc	0 260 61                        # source.c:260:61
	flw	fa5, -512(a0)
	.loc	0 260 13 is_stmt 0              # source.c:260:13
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 261 13 is_stmt 1              # source.c:261:13
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 262 13                        # source.c:262:13
	#APP
	vsse32.v	v3, (a2), s0
	#NO_APP
	.loc	0 263 13                        # source.c:263:13
	#APP
	vlse32.v	v1, (a3), s0
	#NO_APP
	.loc	0 264 13                        # source.c:264:13
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 265 13                        # source.c:265:13
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	.loc	0 266 13                        # source.c:266:13
	#APP
	vfredosum.vs	v30, v3, v30
	#NO_APP
	.loc	0 270 9                         # source.c:270:9
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, -256(a0)
	.loc	0 271 9                         # source.c:271:9
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	.loc	0 248 26                        # source.c:248:26
	addi	a2, a2, 4
	addi	a3, a3, 4
	.loc	0 271 9                         # source.c:271:9
	fsw	fa5, 0(a0)
	.loc	0 248 26                        # source.c:248:26
	addi	a0, a0, 4
	addi	a1, a1, 4
	.loc	0 248 5 is_stmt 0               # source.c:248:5
	bne	a0, a6, .LBB0_18
# %bb.19:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 277 33 is_stmt 1              # source.c:277:33
	slli	s5, s3, 2
	add	s5, s5, s11
	lw	a0, 768(s5)
	call	__extendsfdf2
.Ltmp1:
.Lpcrel_hi5:
	.loc	0 0 33 is_stmt 0                # source.c:0:33
	auipc	a1, %pcrel_hi(.LCPI0_0)
	ld	s4, %pcrel_lo(.Lpcrel_hi5)(a1)
	.loc	0 277 44                        # source.c:277:44
	mv	a1, s4
	call	__adddf3
.Ltmp2:
	.loc	0 277 33                        # source.c:277:33
	call	__truncdfsf2
.Ltmp3:
	fmv.w.x	fa4, a0
	.loc	0 277 27                        # source.c:277:27
	fsqrt.s	fa5, fa4
	.loc	0 277 25                        # source.c:277:25
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_34
.LBB0_20:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 277 33                        # source.c:277:33
	lw	a0, 772(s5)
	flw	fa4, 244(sp)                    # 4-byte Folded Reload
	.loc	0 277 25                        # source.c:277:25
	fdiv.s	fa5, fa4, fa5
	.loc	0 277 18                        # source.c:277:18
	fsw	fa5, 1024(s5)
	.loc	0 277 33                        # source.c:277:33
	call	__extendsfdf2
.Ltmp4:
	.loc	0 277 44                        # source.c:277:44
	mv	a1, s4
	call	__adddf3
.Ltmp5:
	.loc	0 277 33                        # source.c:277:33
	call	__truncdfsf2
.Ltmp6:
	fmv.w.x	fa4, a0
	.loc	0 277 27                        # source.c:277:27
	fsqrt.s	fa5, fa4
	.loc	0 277 25                        # source.c:277:25
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_35
.LBB0_21:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a1, s3, 1
	flw	fa4, 244(sp)                    # 4-byte Folded Reload
	.loc	0 277 25                        # source.c:277:25
	fdiv.s	fa5, fa4, fa5
	.loc	0 277 33                        # source.c:277:33
	lw	a0, 776(s5)
	.loc	0 277 7                         # source.c:277:7
	slli	a1, a1, 2
	add	a1, a1, s11
	.loc	0 277 18                        # source.c:277:18
	fsw	fa5, 1024(a1)
	.loc	0 277 33                        # source.c:277:33
	call	__extendsfdf2
.Ltmp7:
	.loc	0 277 44                        # source.c:277:44
	mv	a1, s4
	call	__adddf3
.Ltmp8:
	.loc	0 277 33                        # source.c:277:33
	call	__truncdfsf2
.Ltmp9:
	fmv.w.x	fa4, a0
	.loc	0 277 27                        # source.c:277:27
	fsqrt.s	fa5, fa4
	.loc	0 277 25                        # source.c:277:25
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_36
.LBB0_22:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a1, s3, 2
	flw	fa4, 244(sp)                    # 4-byte Folded Reload
	.loc	0 277 25                        # source.c:277:25
	fdiv.s	fa5, fa4, fa5
	.loc	0 277 33                        # source.c:277:33
	lw	a0, 780(s5)
	.loc	0 277 7                         # source.c:277:7
	slli	a1, a1, 2
	add	a1, a1, s11
	.loc	0 277 18                        # source.c:277:18
	fsw	fa5, 1024(a1)
	.loc	0 277 33                        # source.c:277:33
	call	__extendsfdf2
.Ltmp10:
	.loc	0 277 44                        # source.c:277:44
	mv	a1, s4
	call	__adddf3
.Ltmp11:
	.loc	0 277 33                        # source.c:277:33
	call	__truncdfsf2
.Ltmp12:
	fmv.w.x	fa4, a0
	.loc	0 277 27                        # source.c:277:27
	fsqrt.s	fa5, fa4
	.loc	0 277 25                        # source.c:277:25
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_37
.LBB0_23:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a1, s3, 3
	flw	fa4, 244(sp)                    # 4-byte Folded Reload
	.loc	0 277 25                        # source.c:277:25
	fdiv.s	fa5, fa4, fa5
	.loc	0 277 33                        # source.c:277:33
	lw	a0, 784(s5)
	.loc	0 277 7                         # source.c:277:7
	slli	a1, a1, 2
	add	a1, a1, s11
	.loc	0 277 18                        # source.c:277:18
	fsw	fa5, 1024(a1)
	.loc	0 277 33                        # source.c:277:33
	call	__extendsfdf2
.Ltmp13:
	.loc	0 277 44                        # source.c:277:44
	mv	a1, s4
	call	__adddf3
.Ltmp14:
	.loc	0 277 33                        # source.c:277:33
	call	__truncdfsf2
.Ltmp15:
	fmv.w.x	fa4, a0
	.loc	0 277 27                        # source.c:277:27
	fsqrt.s	fa5, fa4
	.loc	0 277 25                        # source.c:277:25
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_38
.LBB0_24:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a1, s3, 4
	flw	fa4, 244(sp)                    # 4-byte Folded Reload
	.loc	0 277 25                        # source.c:277:25
	fdiv.s	fa5, fa4, fa5
	.loc	0 277 33                        # source.c:277:33
	lw	a0, 788(s5)
	.loc	0 277 7                         # source.c:277:7
	slli	a1, a1, 2
	add	a1, a1, s11
	.loc	0 277 18                        # source.c:277:18
	fsw	fa5, 1024(a1)
	.loc	0 277 33                        # source.c:277:33
	call	__extendsfdf2
.Ltmp16:
	.loc	0 277 44                        # source.c:277:44
	mv	a1, s4
	call	__adddf3
.Ltmp17:
	.loc	0 277 33                        # source.c:277:33
	call	__truncdfsf2
.Ltmp18:
	fmv.w.x	fa4, a0
	.loc	0 277 27                        # source.c:277:27
	fsqrt.s	fa5, fa4
	.loc	0 277 25                        # source.c:277:25
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_39
.LBB0_25:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a1, s3, 5
	flw	fa4, 244(sp)                    # 4-byte Folded Reload
	.loc	0 277 25                        # source.c:277:25
	fdiv.s	fa5, fa4, fa5
	.loc	0 277 33                        # source.c:277:33
	lw	a0, 792(s5)
	.loc	0 277 7                         # source.c:277:7
	slli	a1, a1, 2
	add	a1, a1, s11
	.loc	0 277 18                        # source.c:277:18
	fsw	fa5, 1024(a1)
	.loc	0 277 33                        # source.c:277:33
	call	__extendsfdf2
.Ltmp19:
	.loc	0 277 44                        # source.c:277:44
	mv	a1, s4
	call	__adddf3
.Ltmp20:
	.loc	0 277 33                        # source.c:277:33
	call	__truncdfsf2
.Ltmp21:
	fmv.w.x	fa4, a0
	.loc	0 277 27                        # source.c:277:27
	fsqrt.s	fa5, fa4
	.loc	0 277 25                        # source.c:277:25
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_40
.LBB0_26:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a1, s3, 6
	flw	fa4, 244(sp)                    # 4-byte Folded Reload
	.loc	0 277 25                        # source.c:277:25
	fdiv.s	fa5, fa4, fa5
	.loc	0 277 33                        # source.c:277:33
	lw	a0, 796(s5)
	.loc	0 277 7                         # source.c:277:7
	slli	a1, a1, 2
	add	a1, a1, s11
	.loc	0 277 18                        # source.c:277:18
	fsw	fa5, 1024(a1)
	.loc	0 277 33                        # source.c:277:33
	call	__extendsfdf2
.Ltmp22:
	.loc	0 277 44                        # source.c:277:44
	mv	a1, s4
	call	__adddf3
.Ltmp23:
	.loc	0 277 33                        # source.c:277:33
	call	__truncdfsf2
.Ltmp24:
	fmv.w.x	fa4, a0
	.loc	0 277 27                        # source.c:277:27
	fsqrt.s	fa5, fa4
	.loc	0 277 25                        # source.c:277:25
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_41
.LBB0_27:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a0, s3, 7
	flw	fa4, 244(sp)                    # 4-byte Folded Reload
	.loc	0 277 25                        # source.c:277:25
	fdiv.s	fa5, fa4, fa5
	ld	a1, 40(sp)                      # 8-byte Folded Reload
	.loc	0 285 51 is_stmt 1              # source.c:285:51
	slli	a1, a1, 2
.Lpcrel_hi6:
	.loc	0 288 51                        # source.c:288:51
	auipc	a2, %pcrel_hi(DXnorm)
	.loc	0 277 7                         # source.c:277:7
	slli	a0, a0, 2
	add	a0, a0, s11
	.loc	0 277 18 is_stmt 0              # source.c:277:18
	fsw	fa5, 1024(a0)
.Lpcrel_hi7:
	.loc	0 297 51 is_stmt 1              # source.c:297:51
	auipc	a0, %pcrel_hi(Xnorm)
	.loc	0 288 51                        # source.c:288:51
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi6)
	.loc	0 297 51                        # source.c:297:51
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi7)
	.loc	0 288 51                        # source.c:288:51
	add	a2, a2, a1
	.loc	0 297 51                        # source.c:297:51
	add	a0, a0, a1
	ld	a3, 176(sp)                     # 8-byte Folded Reload
	.loc	0 285 51                        # source.c:285:51
	add	a1, a1, a3
	ld	a3, 8(sp)                       # 8-byte Folded Reload
	add	a1, a1, a3
	.loc	0 283 7                         # source.c:283:7
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	.loc	0 285 9                         # source.c:285:9
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 288 51                        # source.c:288:51
	add	a2, a2, a3
	ld	a1, 64(sp)                      # 8-byte Folded Reload
	.loc	0 286 9                         # source.c:286:9
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	.loc	0 287 9                         # source.c:287:9
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 288 9                         # source.c:288:9
	#APP
	vse32.v	v3, (a2)
	#NO_APP
	.loc	0 296 9                         # source.c:296:9
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 297 51                        # source.c:297:51
	add	a0, a0, a3
	.loc	0 297 9 is_stmt 0               # source.c:297:9
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	.loc	0 298 9 is_stmt 1               # source.c:298:9
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	ld	a0, 56(sp)                      # 8-byte Folded Reload
	.loc	0 299 9                         # source.c:299:9
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 300 9                         # source.c:300:9
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	.loc	0 301 9                         # source.c:301:9
	#APP
	vse32.v	v2, (a0)
	#NO_APP
	.loc	0 309 9                         # source.c:309:9
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	ld	a0, 48(sp)                      # 8-byte Folded Reload
	.loc	0 310 9                         # source.c:310:9
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	.loc	0 311 9                         # source.c:311:9
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	.loc	0 312 9                         # source.c:312:9
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	.loc	0 319 9                         # source.c:319:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	ld	a6, 192(sp)                     # 8-byte Folded Reload
	ld	t5, 72(sp)                      # 8-byte Folded Reload
	mv	a7, t5
	ld	t0, 200(sp)                     # 8-byte Folded Reload
	mv	t1, s3
	ld	ra, 120(sp)                     # 8-byte Folded Reload
	ld	s5, 112(sp)                     # 8-byte Folded Reload
.LBB0_28:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_29 Depth 3
                                        #         Child Loop BB0_30 Depth 4
	.loc	0 0 9 is_stmt 0                 # source.c:0:9
	slli	a4, t1, 2
	add	a4, a4, s11
	li	t2, 31
	mv	t3, a6
	mv	t4, a7
	mv	a5, t0
.LBB0_29:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_28 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_30 Depth 4
	li	a3, 16
	mv	a0, t3
	mv	a1, t4
	mv	a2, a5
.LBB0_30:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_28 Depth=2
                                        #       Parent Loop BB0_29 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 332 69 is_stmt 1              # source.c:332:69
	flw	fa5, 1024(a4)
	.loc	0 332 21 is_stmt 0              # source.c:332:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 333 21 is_stmt 1              # source.c:333:21
	#APP
	vlse32.v	v2, (a2), s0
	#NO_APP
	.loc	0 334 69                        # source.c:334:69
	flw	fa5, 512(a4)
	.loc	0 334 21 is_stmt 0              # source.c:334:21
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	.loc	0 335 21 is_stmt 1              # source.c:335:21
	#APP
	vlse32.v	v4, (a1), s0
	#NO_APP
	.loc	0 336 69                        # source.c:336:69
	flw	fa5, 256(a4)
	.loc	0 336 21 is_stmt 0              # source.c:336:21
	#APP
	vfmv.v.f	v5, fa5
	#NO_APP
	fmv.w.x	fa5, s8
	.loc	0 337 21 is_stmt 1              # source.c:337:21
	#APP
	vfmul.vv	v6, v4, v5
	#NO_APP
	.loc	0 338 21                        # source.c:338:21
	#APP
	vfadd.vv	v4, v3, v6
	#NO_APP
	.loc	0 339 21                        # source.c:339:21
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	.loc	0 340 21                        # source.c:340:21
	#APP
	vfdiv.vv	v5, v4, v3
	#NO_APP
	.loc	0 341 21                        # source.c:341:21
	#APP
	vfsub.vv	v3, v2, v5
	#NO_APP
	.loc	0 342 21                        # source.c:342:21
	#APP
	vfmul.vv	v2, v1, v3
	#NO_APP
	.loc	0 343 21                        # source.c:343:21
	#APP
	vsse32.v	v2, (a0), s0
	#NO_APP
	.loc	0 326 32                        # source.c:326:32
	add	a2, a2, s1
	add	a1, a1, s1
	addi	a3, a3, -1
	add	a0, a0, s1
	.loc	0 326 15 is_stmt 0              # source.c:326:15
	bnez	a3, .LBB0_30
# %bb.31:                               #   in Loop: Header=BB0_29 Depth=3
	.loc	0 323 37 is_stmt 1              # source.c:323:37
	addi	t2, t2, 1
	.loc	0 323 11 is_stmt 0              # source.c:323:11
	add	a5, a5, s6
	add	t4, t4, s6
	add	t3, t3, s6
	bne	t2, s9, .LBB0_29
# %bb.32:                               #   in Loop: Header=BB0_28 Depth=2
	.loc	0 320 38 is_stmt 1              # source.c:320:38
	addi	t1, t1, 1
	.loc	0 320 7 is_stmt 0               # source.c:320:7
	addi	t0, t0, 4
	addi	a7, a7, 4
	addi	a6, a6, 4
	bne	t1, s10, .LBB0_28
# %bb.33:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 7                           # source.c:0:7
	ld	a1, 80(sp)                      # 8-byte Folded Reload
	.loc	0 51 27 is_stmt 1               # source.c:51:27
	addi	a1, a1, 1
	.loc	0 51 3 is_stmt 0                # source.c:51:3
	addi	s3, s3, 8
	addi	s10, s10, 8
	ld	s4, 104(sp)                     # 8-byte Folded Reload
	addi	s4, s4, 32
	ld	a5, 96(sp)                      # 8-byte Folded Reload
	addi	a5, a5, 32
	ld	s2, 88(sp)                      # 8-byte Folded Reload
	addi	s2, s2, 32
	ld	t6, 184(sp)                     # 8-byte Folded Reload
	addi	t6, t6, 32
	ld	t1, 168(sp)                     # 8-byte Folded Reload
	addi	t1, t1, 32
	ld	t0, 160(sp)                     # 8-byte Folded Reload
	addi	t0, t0, 32
	ld	a7, 152(sp)                     # 8-byte Folded Reload
	addi	a7, a7, 32
	ld	t2, 144(sp)                     # 8-byte Folded Reload
	addi	t2, t2, 32
	ld	t3, 136(sp)                     # 8-byte Folded Reload
	addi	t3, t3, 32
	ld	t4, 128(sp)                     # 8-byte Folded Reload
	addi	t4, t4, 32
	ld	a0, 232(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 232(sp)                     # 8-byte Folded Spill
	addi	ra, ra, 32
	addi	s5, s5, 32
	ld	a0, 224(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 224(sp)                     # 8-byte Folded Spill
	ld	a0, 216(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 216(sp)                     # 8-byte Folded Spill
	ld	a0, 208(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 208(sp)                     # 8-byte Folded Spill
	ld	a0, 200(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 200(sp)                     # 8-byte Folded Spill
	addi	t5, t5, 32
	ld	a3, 192(sp)                     # 8-byte Folded Reload
	addi	a3, a3, 32
	li	a0, 8
	bne	a1, a0, .LBB0_1
	j	.LBB0_42
.LBB0_34:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 277 25 is_stmt 1              # source.c:277:25
	fmv.x.w	a0, fa4
	call	sqrtf
.Ltmp25:
	fmv.w.x	fa5, a0
	j	.LBB0_20
.LBB0_35:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
.Ltmp26:
	fmv.w.x	fa5, a0
	j	.LBB0_21
.LBB0_36:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
.Ltmp27:
	fmv.w.x	fa5, a0
	j	.LBB0_22
.LBB0_37:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
.Ltmp28:
	fmv.w.x	fa5, a0
	j	.LBB0_23
.LBB0_38:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
.Ltmp29:
	fmv.w.x	fa5, a0
	j	.LBB0_24
.LBB0_39:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
.Ltmp30:
	fmv.w.x	fa5, a0
	j	.LBB0_25
.LBB0_40:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
.Ltmp31:
	fmv.w.x	fa5, a0
	j	.LBB0_26
.LBB0_41:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
.Ltmp32:
	fmv.w.x	fa5, a0
	j	.LBB0_27
.LBB0_42:
	.loc	0 358 1 epilogue_begin          # source.c:358:1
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
	addi	sp, sp, 352
	.cfi_def_cfa_offset 0
	ret
.Ltmp33:
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
	.cfi_endproc
                                        # -- End function
	.type	DY,@object                      # @DY
	.section	.bss.DY,"aw",@nobits
	.globl	DY
	.p2align	2, 0x0
DY:
	.zero	2097152
	.size	DY, 2097152

	.type	DXnorm,@object                  # @DXnorm
	.section	.bss.DXnorm,"aw",@nobits
	.globl	DXnorm
	.p2align	2, 0x0
DXnorm:
	.zero	2097152
	.size	DXnorm, 2097152

	.type	Xnorm,@object                   # @Xnorm
	.section	.bss.Xnorm,"aw",@nobits
	.globl	Xnorm
	.p2align	2, 0x0
Xnorm:
	.zero	2097152
	.size	Xnorm, 2097152

	.type	DX,@object                      # @DX
	.section	.bss.DX,"aw",@nobits
	.globl	DX
	.p2align	2, 0x0
DX:
	.zero	2097152
	.size	DX, 2097152

	.type	I,@object                       # @I
	.section	.bss.I,"aw",@nobits
	.globl	I
	.p2align	2, 0x0
I:
	.zero	2097152
	.size	I, 2097152

	.type	Y,@object                       # @Y
	.section	.bss.Y,"aw",@nobits
	.globl	Y
	.p2align	2, 0x0
Y:
	.zero	2097152
	.size	Y, 2097152

	.type	bn_beta,@object                 # @bn_beta
	.section	.bss.bn_beta,"aw",@nobits
	.globl	bn_beta
	.p2align	2, 0x0
bn_beta:
	.zero	256
	.size	bn_beta, 256

	.type	bn_mean,@object                 # @bn_mean
	.section	.bss.bn_mean,"aw",@nobits
	.globl	bn_mean
	.p2align	2, 0x0
bn_mean:
	.zero	256
	.size	bn_mean, 256

	.type	running_mean,@object            # @running_mean
	.section	.bss.running_mean,"aw",@nobits
	.globl	running_mean
	.p2align	2, 0x0
running_mean:
	.zero	256
	.size	running_mean, 256

	.type	running_var,@object             # @running_var
	.section	.bss.running_var,"aw",@nobits
	.globl	running_var
	.p2align	2, 0x0
running_var:
	.zero	256
	.size	running_var, 256

	.type	bn_sum,@object                  # @bn_sum
	.section	.bss.bn_sum,"aw",@nobits
	.globl	bn_sum
	.p2align	2, 0x0
bn_sum:
	.zero	256
	.size	bn_sum, 256

	.type	bn_sqsum,@object                # @bn_sqsum
	.section	.bss.bn_sqsum,"aw",@nobits
	.globl	bn_sqsum
	.p2align	2, 0x0
bn_sqsum:
	.zero	256
	.size	bn_sqsum, 256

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

	.type	.L_MergedGlobals,@object        # @_MergedGlobals
	.section	.bss..L_MergedGlobals,"aw",@nobits
	.p2align	2, 0x0
.L_MergedGlobals:
	.zero	1280
	.size	.L_MergedGlobals, 1280

	.globl	bn_gamma
.set bn_gamma, .L_MergedGlobals
	.size	bn_gamma, 256
	.globl	S2
.set S2, .L_MergedGlobals+256
	.size	S2, 256
	.globl	S1
.set S1, .L_MergedGlobals+512
	.size	S1, 256
	.globl	bn_var
.set bn_var, .L_MergedGlobals+768
	.size	bn_var, 256
	.globl	invstd
.set invstd, .L_MergedGlobals+1024
	.size	invstd, 256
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
	.asciz	"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/vggnet_20261116/validation_rvv/9f2e521a2a1dce782df412d50fb20f9123aaaa02f16809115179b7b4d18dfd1e" # string offset=114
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
