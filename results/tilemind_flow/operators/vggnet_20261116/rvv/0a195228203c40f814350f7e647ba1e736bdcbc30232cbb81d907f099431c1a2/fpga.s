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
	.file	0 "/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/vggnet_20261116/validation_rvv/0a195228203c40f814350f7e647ba1e736bdcbc30232cbb81d907f099431c1a2" "source.c" md5 0xa6fbaa3cd6c894ae5b6d29b1f95aca36
	.loc	0 28 0                          # source.c:28:0
	.cfi_sections .debug_frame
	.cfi_startproc
# %bb.0:
	addi	sp, sp, -112
	.cfi_def_cfa_offset 112
	sd	ra, 104(sp)                     # 8-byte Folded Spill
	sd	s0, 96(sp)                      # 8-byte Folded Spill
	sd	s1, 88(sp)                      # 8-byte Folded Spill
	sd	s2, 80(sp)                      # 8-byte Folded Spill
	sd	s3, 72(sp)                      # 8-byte Folded Spill
	sd	s4, 64(sp)                      # 8-byte Folded Spill
	sd	s5, 56(sp)                      # 8-byte Folded Spill
	sd	s6, 48(sp)                      # 8-byte Folded Spill
	sd	s7, 40(sp)                      # 8-byte Folded Spill
	sd	s8, 32(sp)                      # 8-byte Folded Spill
	sd	s9, 24(sp)                      # 8-byte Folded Spill
	sd	s10, 16(sp)                     # 8-byte Folded Spill
	sd	s11, 8(sp)                      # 8-byte Folded Spill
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
.Ltmp0:
	.loc	0 49 9 prologue_end             # source.c:49:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a0, -16
.Lpcrel_hi0:
	auipc	a1, %pcrel_hi(DXnorm)
.Lpcrel_hi1:
	auipc	a2, %pcrel_hi(bn_gamma)
	addi	a1, a1, %pcrel_lo(.Lpcrel_hi0)
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi1)
.Lpcrel_hi2:
	auipc	a3, %pcrel_hi(DY)
	addi	a3, a3, %pcrel_lo(.Lpcrel_hi2)
	li	a4, 496
.LBB0_1:                                # =>This Inner Loop Header: Depth=1
	.loc	0 54 11                         # source.c:54:11
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 55 11                         # source.c:55:11
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	.loc	0 56 11                         # source.c:56:11
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 57 11                         # source.c:57:11
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	.loc	0 50 24                         # source.c:50:24
	addi	a0, a0, 16
	addi	a1, a1, 64
	addi	a2, a2, 64
	addi	a3, a3, 64
	.loc	0 50 7 is_stmt 0                # source.c:50:7
	bltu	a0, a4, .LBB0_1
# %bb.2:
	.loc	0 79 9 is_stmt 1                # source.c:79:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a0, -16
.Lpcrel_hi3:
	auipc	a1, %pcrel_hi(DB)
	addi	a1, a1, %pcrel_lo(.Lpcrel_hi3)
	fmv.w.x	fa5, zero
	li	a2, 496
.LBB0_3:                                # =>This Inner Loop Header: Depth=1
	.loc	0 84 11                         # source.c:84:11
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 85 11                         # source.c:85:11
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	.loc	0 80 24                         # source.c:80:24
	addi	a0, a0, 16
	addi	a1, a1, 64
	.loc	0 80 7 is_stmt 0                # source.c:80:7
	bltu	a0, a2, .LBB0_3
# %bb.4:
	.loc	0 105 9 is_stmt 1               # source.c:105:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a0, -16
.Lpcrel_hi4:
	auipc	a1, %pcrel_hi(DB)
	addi	a1, a1, %pcrel_lo(.Lpcrel_hi4)
.Lpcrel_hi5:
	auipc	a2, %pcrel_hi(DY)
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi5)
	li	a3, 496
.LBB0_5:                                # =>This Inner Loop Header: Depth=1
	.loc	0 110 11                        # source.c:110:11
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 111 11                        # source.c:111:11
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	.loc	0 112 11                        # source.c:112:11
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	.loc	0 113 11                        # source.c:113:11
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	.loc	0 106 24                        # source.c:106:24
	addi	a0, a0, 16
	addi	a1, a1, 64
	addi	a2, a2, 64
	.loc	0 106 7 is_stmt 0               # source.c:106:7
	bltu	a0, a3, .LBB0_5
# %bb.6:
	.loc	0 135 9 is_stmt 1               # source.c:135:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a0, -16
.Lpcrel_hi6:
	auipc	a1, %pcrel_hi(DG)
	addi	a1, a1, %pcrel_lo(.Lpcrel_hi6)
	li	a2, 496
.LBB0_7:                                # =>This Inner Loop Header: Depth=1
	.loc	0 140 11                        # source.c:140:11
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 141 11                        # source.c:141:11
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	.loc	0 136 24                        # source.c:136:24
	addi	a0, a0, 16
	addi	a1, a1, 64
	.loc	0 136 7 is_stmt 0               # source.c:136:7
	bltu	a0, a2, .LBB0_7
# %bb.8:
	.loc	0 161 9 is_stmt 1               # source.c:161:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a0, -16
.Lpcrel_hi7:
	auipc	a1, %pcrel_hi(DG)
.Lpcrel_hi8:
	auipc	a2, %pcrel_hi(DY)
	addi	a1, a1, %pcrel_lo(.Lpcrel_hi7)
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi8)
.Lpcrel_hi9:
	auipc	a3, %pcrel_hi(Xnorm)
	addi	a3, a3, %pcrel_lo(.Lpcrel_hi9)
	li	a4, 496
.LBB0_9:                                # =>This Inner Loop Header: Depth=1
	.loc	0 166 11                        # source.c:166:11
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 167 11                        # source.c:167:11
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	.loc	0 168 11                        # source.c:168:11
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 169 11                        # source.c:169:11
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 170 11                        # source.c:170:11
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	.loc	0 171 11                        # source.c:171:11
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	.loc	0 162 24                        # source.c:162:24
	addi	a0, a0, 16
	addi	a1, a1, 64
	addi	a2, a2, 64
	addi	a3, a3, 64
	.loc	0 162 7 is_stmt 0               # source.c:162:7
	bltu	a0, a4, .LBB0_9
# %bb.10:
	.loc	0 195 9 is_stmt 1               # source.c:195:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a0, -16
.Lpcrel_hi10:
	auipc	a1, %pcrel_hi(S2)
	addi	a1, a1, %pcrel_lo(.Lpcrel_hi10)
	li	a2, 496
.LBB0_11:                               # =>This Inner Loop Header: Depth=1
	.loc	0 200 11                        # source.c:200:11
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 201 11                        # source.c:201:11
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	.loc	0 196 24                        # source.c:196:24
	addi	a0, a0, 16
	addi	a1, a1, 64
	.loc	0 196 7 is_stmt 0               # source.c:196:7
	bltu	a0, a2, .LBB0_11
# %bb.12:
	.loc	0 221 9 is_stmt 1               # source.c:221:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a0, -16
.Lpcrel_hi11:
	auipc	a1, %pcrel_hi(S2)
.Lpcrel_hi12:
	auipc	a2, %pcrel_hi(Xnorm)
	addi	a1, a1, %pcrel_lo(.Lpcrel_hi11)
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi12)
.Lpcrel_hi13:
	auipc	a3, %pcrel_hi(DXnorm)
	addi	a3, a3, %pcrel_lo(.Lpcrel_hi13)
	li	a4, 496
.LBB0_13:                               # =>This Inner Loop Header: Depth=1
	.loc	0 226 11                        # source.c:226:11
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 227 11                        # source.c:227:11
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	.loc	0 228 11                        # source.c:228:11
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 229 11                        # source.c:229:11
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 230 11                        # source.c:230:11
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	.loc	0 231 11                        # source.c:231:11
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	.loc	0 222 24                        # source.c:222:24
	addi	a0, a0, 16
	addi	a1, a1, 64
	addi	a2, a2, 64
	addi	a3, a3, 64
	.loc	0 222 7 is_stmt 0               # source.c:222:7
	bltu	a0, a4, .LBB0_13
# %bb.14:
	.loc	0 255 9 is_stmt 1               # source.c:255:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a0, -16
.Lpcrel_hi14:
	auipc	a1, %pcrel_hi(S1)
	addi	a1, a1, %pcrel_lo(.Lpcrel_hi14)
	li	a2, 496
.LBB0_15:                               # =>This Inner Loop Header: Depth=1
	.loc	0 260 11                        # source.c:260:11
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 261 11                        # source.c:261:11
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	.loc	0 256 24                        # source.c:256:24
	addi	a0, a0, 16
	addi	a1, a1, 64
	.loc	0 256 7 is_stmt 0               # source.c:256:7
	bltu	a0, a2, .LBB0_15
# %bb.16:
	.loc	0 281 9 is_stmt 1               # source.c:281:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a0, -16
.Lpcrel_hi15:
	auipc	a1, %pcrel_hi(S1)
	addi	a1, a1, %pcrel_lo(.Lpcrel_hi15)
.Lpcrel_hi16:
	auipc	a2, %pcrel_hi(DXnorm)
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi16)
	li	a3, 496
.LBB0_17:                               # =>This Inner Loop Header: Depth=1
	.loc	0 286 11                        # source.c:286:11
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 287 11                        # source.c:287:11
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	.loc	0 288 11                        # source.c:288:11
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	.loc	0 289 11                        # source.c:289:11
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	.loc	0 282 24                        # source.c:282:24
	addi	a0, a0, 16
	addi	a1, a1, 64
	addi	a2, a2, 64
	.loc	0 282 7 is_stmt 0               # source.c:282:7
	bltu	a0, a3, .LBB0_17
# %bb.18:
	.loc	0 0 7                           # source.c:0:7
	li	a0, 0
.Lpcrel_hi17:
	auipc	t0, %pcrel_hi(DB)
.Lpcrel_hi18:
	auipc	a2, %pcrel_hi(DG)
.Lpcrel_hi19:
	auipc	a3, %pcrel_hi(S2)
.Lpcrel_hi20:
	auipc	a4, %pcrel_hi(S1)
.Lpcrel_hi21:
	auipc	a5, %pcrel_hi(bn_gamma)
.Lpcrel_hi22:
	auipc	s1, %pcrel_hi(DY)
	li	a7, 1
.Lpcrel_hi23:
	auipc	s0, %pcrel_hi(DXnorm)
.Lpcrel_hi24:
	auipc	a1, %pcrel_hi(Xnorm)
	li	a6, 14
	li	t1, 17
	addi	s9, t0, %pcrel_lo(.Lpcrel_hi17)
	addi	s8, a2, %pcrel_lo(.Lpcrel_hi18)
	addi	s7, a3, %pcrel_lo(.Lpcrel_hi19)
	addi	s5, a4, %pcrel_lo(.Lpcrel_hi20)
	addi	s10, a5, %pcrel_lo(.Lpcrel_hi21)
	addi	s6, s1, %pcrel_lo(.Lpcrel_hi22)
	slli	a2, a7, 11
	addi	s4, s0, %pcrel_lo(.Lpcrel_hi23)
	addi	s3, a1, %pcrel_lo(.Lpcrel_hi24)
	slli	a7, t1, 11
.LBB0_19:                               # =>This Inner Loop Header: Depth=1
	.loc	0 310 7 is_stmt 1               # source.c:310:7
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 311 48                        # source.c:311:48
	add	t0, s9, a0
	flw	fa5, 0(t0)
	.loc	0 312 48                        # source.c:312:48
	add	t1, s8, a0
	.loc	0 311 7                         # source.c:311:7
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	.loc	0 312 48                        # source.c:312:48
	flw	fa5, 0(t1)
	.loc	0 313 48                        # source.c:313:48
	add	t2, s7, a0
	.loc	0 312 7                         # source.c:312:7
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	.loc	0 313 48                        # source.c:313:48
	flw	fa5, 0(t2)
	.loc	0 314 48                        # source.c:314:48
	add	t3, s5, a0
	.loc	0 313 7                         # source.c:313:7
	#APP
	vfmv.s.f	v29, fa5
	#NO_APP
	.loc	0 314 48                        # source.c:314:48
	flw	fa5, 0(t3)
	.loc	0 322 62                        # source.c:322:62
	add	s1, s10, a0
	.loc	0 322 15 is_stmt 0              # source.c:322:15
	add	a4, s6, a0
	add	s0, a4, a2
	.loc	0 314 7 is_stmt 1               # source.c:314:7
	#APP
	vfmv.s.f	v28, fa5
	#NO_APP
	.loc	0 322 15                        # source.c:322:15
	#APP
	vlse32.v	v1, (s0), a2
	#NO_APP
	.loc	0 323 63                        # source.c:323:63
	flw	fa5, 0(s1)
	.loc	0 325 15                        # source.c:325:15
	add	a1, s4, a0
	.loc	0 327 15                        # source.c:327:15
	add	a3, s3, a0
	.loc	0 325 15                        # source.c:325:15
	add	s0, a1, a2
	.loc	0 323 15                        # source.c:323:15
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 324 15                        # source.c:324:15
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 325 15                        # source.c:325:15
	#APP
	vsse32.v	v3, (s0), a2
	#NO_APP
	.loc	0 327 15                        # source.c:327:15
	add	a5, a3, a2
	.loc	0 342 13                        # source.c:342:13
	add	a4, a4, a7
	.loc	0 326 15                        # source.c:326:15
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 327 15                        # source.c:327:15
	#APP
	vlse32.v	v2, (a5), a2
	#NO_APP
	.loc	0 328 15                        # source.c:328:15
	#APP
	vfmul.vv	v4, v2, v1
	#NO_APP
	.loc	0 329 15                        # source.c:329:15
	#APP
	vfredosum.vs	v30, v4, v30
	#NO_APP
	.loc	0 330 15                        # source.c:330:15
	#APP
	vfmul.vv	v1, v3, v2
	#NO_APP
	.loc	0 331 15                        # source.c:331:15
	#APP
	vfredosum.vs	v29, v1, v29
	#NO_APP
	.loc	0 332 15                        # source.c:332:15
	#APP
	vfredosum.vs	v28, v3, v28
	#NO_APP
	.loc	0 340 11                        # source.c:340:11
	#APP
	vsetvli	a5, a6, e32, m1, ta, ma
	#NO_APP
	.loc	0 342 13                        # source.c:342:13
	#APP
	vlse32.v	v1, (a4), a2
	#NO_APP
	.loc	0 343 61                        # source.c:343:61
	flw	fa5, 0(s1)
	.loc	0 345 13                        # source.c:345:13
	add	a1, a1, a7
	.loc	0 343 13                        # source.c:343:13
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 344 13                        # source.c:344:13
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 345 13                        # source.c:345:13
	#APP
	vsse32.v	v3, (a1), a2
	#NO_APP
	.loc	0 346 13                        # source.c:346:13
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 347 13                        # source.c:347:13
	add	a3, a3, a7
	#APP
	vlse32.v	v2, (a3), a2
	#NO_APP
	.loc	0 348 13                        # source.c:348:13
	#APP
	vfmul.vv	v4, v2, v1
	#NO_APP
	.loc	0 349 13                        # source.c:349:13
	#APP
	vfredosum.vs	v30, v4, v30
	#NO_APP
	.loc	0 350 13                        # source.c:350:13
	#APP
	vfmul.vv	v1, v3, v2
	#NO_APP
	.loc	0 351 13                        # source.c:351:13
	#APP
	vfredosum.vs	v29, v1, v29
	#NO_APP
	.loc	0 352 13                        # source.c:352:13
	#APP
	vfredosum.vs	v28, v3, v28
	#NO_APP
	.loc	0 357 7                         # source.c:357:7
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 0(t0)
	.loc	0 358 7                         # source.c:358:7
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	fsw	fa5, 0(t1)
	.loc	0 359 7                         # source.c:359:7
	#APP
	vfmv.f.s	fa5, v29
	#NO_APP
	fsw	fa5, 0(t2)
	.loc	0 360 7                         # source.c:360:7
	#APP
	vfmv.f.s	fa5, v28
	#NO_APP
	.loc	0 307 19                        # source.c:307:19
	addi	a0, a0, 4
	.loc	0 360 7                         # source.c:360:7
	fsw	fa5, 0(t3)
	.loc	0 307 3                         # source.c:307:3
	bne	a0, a2, .LBB0_19
# %bb.20:
.Lpcrel_hi25:
	.loc	0 0 3 is_stmt 0                 # source.c:0:3
	auipc	a0, %pcrel_hi(invstd)
.Lpcrel_hi26:
	auipc	a1, %pcrel_hi(bn_var)
.Lpcrel_hi27:
	auipc	a2, %pcrel_hi(.LCPI0_0)
	addi	s1, a0, %pcrel_lo(.Lpcrel_hi25)
	addi	s0, a1, %pcrel_lo(.Lpcrel_hi26)
	ld	s2, %pcrel_lo(.Lpcrel_hi27)(a2)
	lui	a0, 260096
	fmv.w.x	fa5, a0
	fsw	fa5, 4(sp)                      # 4-byte Folded Spill
	addi	s11, s1, 2047
	addi	s11, s11, 1
.LBB0_21:                               # =>This Inner Loop Header: Depth=1
	.loc	0 366 31 is_stmt 1              # source.c:366:31
	lw	a0, 0(s0)
	call	__extendsfdf2
.Ltmp1:
	.loc	0 366 42 is_stmt 0              # source.c:366:42
	mv	a1, s2
	call	__adddf3
.Ltmp2:
	.loc	0 366 31                        # source.c:366:31
	call	__truncdfsf2
.Ltmp3:
	fmv.w.x	fa4, a0
	.loc	0 366 25                        # source.c:366:25
	fsqrt.s	fa5, fa4
	.loc	0 366 23                        # source.c:366:23
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_23
.LBB0_22:                               #   in Loop: Header=BB0_21 Depth=1
	.loc	0 0 23                          # source.c:0:23
	flw	fa4, 4(sp)                      # 4-byte Folded Reload
	.loc	0 366 23                        # source.c:366:23
	fdiv.s	fa5, fa4, fa5
	.loc	0 366 16                        # source.c:366:16
	fsw	fa5, 0(s1)
	.loc	0 364 19 is_stmt 1              # source.c:364:19
	addi	s1, s1, 4
	addi	s0, s0, 4
	.loc	0 364 3 is_stmt 0               # source.c:364:3
	bne	s1, s11, .LBB0_21
	j	.LBB0_24
.LBB0_23:                               #   in Loop: Header=BB0_21 Depth=1
	.loc	0 366 23 is_stmt 1              # source.c:366:23
	fmv.x.w	a0, fa4
	call	sqrtf
.Ltmp4:
	fmv.w.x	fa5, a0
	j	.LBB0_22
.LBB0_24:
	.loc	0 0 23 is_stmt 0                # source.c:0:23
	li	a0, 31
	.loc	0 373 9 is_stmt 1               # source.c:373:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	slli	a1, a0, 11
	add	a0, s4, a1
	add	a1, a1, s6
	li	a2, -16
	li	a3, 496
.LBB0_25:                               # =>This Inner Loop Header: Depth=1
	.loc	0 378 11                        # source.c:378:11
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 379 11                        # source.c:379:11
	#APP
	vle32.v	v2, (s10)
	#NO_APP
	.loc	0 380 11                        # source.c:380:11
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 381 11                        # source.c:381:11
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	.loc	0 374 24                        # source.c:374:24
	addi	a2, a2, 16
	addi	a0, a0, 64
	addi	s10, s10, 64
	addi	a1, a1, 64
	.loc	0 374 7 is_stmt 0               # source.c:374:7
	bltu	a2, a3, .LBB0_25
# %bb.26:
	.loc	0 0 7                           # source.c:0:7
	li	a0, 31
	.loc	0 403 9 is_stmt 1               # source.c:403:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	slli	a0, a0, 11
	add	a0, a0, s6
	li	a1, -16
	li	a2, 496
.LBB0_27:                               # =>This Inner Loop Header: Depth=1
	.loc	0 408 11                        # source.c:408:11
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 409 11                        # source.c:409:11
	#APP
	vle32.v	v2, (s9)
	#NO_APP
	.loc	0 410 11                        # source.c:410:11
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	.loc	0 411 11                        # source.c:411:11
	#APP
	vse32.v	v3, (s9)
	#NO_APP
	.loc	0 404 24                        # source.c:404:24
	addi	a1, a1, 16
	addi	s9, s9, 64
	addi	a0, a0, 64
	.loc	0 404 7 is_stmt 0               # source.c:404:7
	bltu	a1, a2, .LBB0_27
# %bb.28:
	.loc	0 0 7                           # source.c:0:7
	li	a0, 31
	.loc	0 433 9 is_stmt 1               # source.c:433:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	slli	a0, a0, 11
	add	s6, s6, a0
	add	a0, a0, s3
	li	a1, -16
	li	a2, 496
.LBB0_29:                               # =>This Inner Loop Header: Depth=1
	.loc	0 438 11                        # source.c:438:11
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 439 11                        # source.c:439:11
	#APP
	vle32.v	v2, (s6)
	#NO_APP
	.loc	0 440 11                        # source.c:440:11
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 441 11                        # source.c:441:11
	#APP
	vle32.v	v1, (s8)
	#NO_APP
	.loc	0 442 11                        # source.c:442:11
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	.loc	0 443 11                        # source.c:443:11
	#APP
	vse32.v	v2, (s8)
	#NO_APP
	.loc	0 434 24                        # source.c:434:24
	addi	a1, a1, 16
	addi	s8, s8, 64
	addi	s6, s6, 64
	addi	a0, a0, 64
	.loc	0 434 7 is_stmt 0               # source.c:434:7
	bltu	a1, a2, .LBB0_29
# %bb.30:
	.loc	0 0 7                           # source.c:0:7
	li	a0, 31
	.loc	0 467 9 is_stmt 1               # source.c:467:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	slli	a1, a0, 11
	add	a0, s3, a1
	add	a1, a1, s4
	li	a2, -16
	li	a3, 496
.LBB0_31:                               # =>This Inner Loop Header: Depth=1
	.loc	0 472 11                        # source.c:472:11
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 473 11                        # source.c:473:11
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	.loc	0 474 11                        # source.c:474:11
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 475 11                        # source.c:475:11
	#APP
	vle32.v	v1, (s7)
	#NO_APP
	.loc	0 476 11                        # source.c:476:11
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	.loc	0 477 11                        # source.c:477:11
	#APP
	vse32.v	v2, (s7)
	#NO_APP
	.loc	0 468 24                        # source.c:468:24
	addi	a2, a2, 16
	addi	s7, s7, 64
	addi	a0, a0, 64
	addi	a1, a1, 64
	.loc	0 468 7 is_stmt 0               # source.c:468:7
	bltu	a2, a3, .LBB0_31
# %bb.32:
	.loc	0 0 7                           # source.c:0:7
	li	a0, 31
	.loc	0 501 9 is_stmt 1               # source.c:501:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	slli	a0, a0, 11
	add	a0, a0, s4
	li	a1, -16
	li	a2, 496
.LBB0_33:                               # =>This Inner Loop Header: Depth=1
	.loc	0 506 11                        # source.c:506:11
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 507 11                        # source.c:507:11
	#APP
	vle32.v	v2, (s5)
	#NO_APP
	.loc	0 508 11                        # source.c:508:11
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	.loc	0 509 11                        # source.c:509:11
	#APP
	vse32.v	v3, (s5)
	#NO_APP
	.loc	0 502 24                        # source.c:502:24
	addi	a1, a1, 16
	addi	s5, s5, 64
	addi	a0, a0, 64
	.loc	0 502 7 is_stmt 0               # source.c:502:7
	bltu	a1, a2, .LBB0_33
# %bb.34:
.Lpcrel_hi28:
	.loc	0 0 7                           # source.c:0:7
	auipc	a0, %pcrel_hi(S2)
.Lpcrel_hi29:
	auipc	a1, %pcrel_hi(S1)
.Lpcrel_hi30:
	auipc	a2, %pcrel_hi(invstd)
.Lpcrel_hi31:
	auipc	a3, %pcrel_hi(DX)
	li	a4, 1
	lui	a5, 270336
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi28)
	addi	a1, a1, %pcrel_lo(.Lpcrel_hi29)
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi30)
	addi	a3, a3, %pcrel_lo(.Lpcrel_hi31)
	slli	a4, a4, 11
	fmv.w.x	fa5, a5
	lui	s0, 8
	add	s1, a0, a4
.LBB0_35:                               # =>This Inner Loop Header: Depth=1
	.loc	0 533 11 is_stmt 1              # source.c:533:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 538 61                        # source.c:538:61
	flw	fa4, 0(a2)
	.loc	0 538 13 is_stmt 0              # source.c:538:13
	#APP
	vfmv.v.f	v1, fa4
	#NO_APP
	.loc	0 539 13 is_stmt 1              # source.c:539:13
	#APP
	vlse32.v	v2, (s4), a4
	#NO_APP
	.loc	0 540 61                        # source.c:540:61
	flw	fa4, 0(a1)
	.loc	0 540 13 is_stmt 0              # source.c:540:13
	#APP
	vfmv.v.f	v3, fa4
	#NO_APP
	.loc	0 541 13 is_stmt 1              # source.c:541:13
	#APP
	vlse32.v	v4, (s3), a4
	#NO_APP
	.loc	0 542 61                        # source.c:542:61
	flw	fa4, 0(a0)
	.loc	0 542 13 is_stmt 0              # source.c:542:13
	#APP
	vfmv.v.f	v5, fa4
	#NO_APP
	.loc	0 543 13 is_stmt 1              # source.c:543:13
	#APP
	vfmul.vv	v6, v4, v5
	#NO_APP
	.loc	0 544 13                        # source.c:544:13
	#APP
	vfadd.vv	v4, v3, v6
	#NO_APP
	.loc	0 545 13                        # source.c:545:13
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	.loc	0 546 13                        # source.c:546:13
	#APP
	vfdiv.vv	v5, v4, v3
	#NO_APP
	.loc	0 547 13                        # source.c:547:13
	#APP
	vfsub.vv	v3, v2, v5
	#NO_APP
	.loc	0 548 13                        # source.c:548:13
	#APP
	vfmul.vv	v2, v1, v3
	#NO_APP
	.loc	0 549 13                        # source.c:549:13
	#APP
	vsse32.v	v2, (a3), a4
	#NO_APP
	.loc	0 538 61                        # source.c:538:61
	flw	fa4, 0(a2)
	.loc	0 539 13                        # source.c:539:13
	add	a5, s4, s0
	.loc	0 538 13                        # source.c:538:13
	#APP
	vfmv.v.f	v1, fa4
	#NO_APP
	.loc	0 539 13                        # source.c:539:13
	#APP
	vlse32.v	v2, (a5), a4
	#NO_APP
	.loc	0 540 61                        # source.c:540:61
	flw	fa4, 0(a1)
	.loc	0 541 13                        # source.c:541:13
	add	a5, s3, s0
	.loc	0 540 13                        # source.c:540:13
	#APP
	vfmv.v.f	v3, fa4
	#NO_APP
	.loc	0 541 13                        # source.c:541:13
	#APP
	vlse32.v	v4, (a5), a4
	#NO_APP
	.loc	0 542 61                        # source.c:542:61
	flw	fa4, 0(a0)
	.loc	0 549 13                        # source.c:549:13
	add	a5, a3, s0
	.loc	0 527 19                        # source.c:527:19
	addi	a1, a1, 4
	addi	a0, a0, 4
	.loc	0 542 13                        # source.c:542:13
	#APP
	vfmv.v.f	v5, fa4
	#NO_APP
	.loc	0 543 13                        # source.c:543:13
	#APP
	vfmul.vv	v6, v4, v5
	#NO_APP
	.loc	0 544 13                        # source.c:544:13
	#APP
	vfadd.vv	v4, v3, v6
	#NO_APP
	.loc	0 545 13                        # source.c:545:13
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	.loc	0 546 13                        # source.c:546:13
	#APP
	vfdiv.vv	v5, v4, v3
	#NO_APP
	.loc	0 547 13                        # source.c:547:13
	#APP
	vfsub.vv	v3, v2, v5
	#NO_APP
	.loc	0 548 13                        # source.c:548:13
	#APP
	vfmul.vv	v2, v1, v3
	#NO_APP
	.loc	0 549 13                        # source.c:549:13
	#APP
	vsse32.v	v2, (a5), a4
	#NO_APP
	.loc	0 527 19                        # source.c:527:19
	addi	a2, a2, 4
	addi	s4, s4, 4
	addi	s3, s3, 4
	addi	a3, a3, 4
	.loc	0 527 3 is_stmt 0               # source.c:527:3
	bne	a0, s1, .LBB0_35
# %bb.36:
	.loc	0 577 1 epilogue_begin is_stmt 1 # source.c:577:1
	ld	ra, 104(sp)                     # 8-byte Folded Reload
	ld	s0, 96(sp)                      # 8-byte Folded Reload
	ld	s1, 88(sp)                      # 8-byte Folded Reload
	ld	s2, 80(sp)                      # 8-byte Folded Reload
	ld	s3, 72(sp)                      # 8-byte Folded Reload
	ld	s4, 64(sp)                      # 8-byte Folded Reload
	ld	s5, 56(sp)                      # 8-byte Folded Reload
	ld	s6, 48(sp)                      # 8-byte Folded Reload
	ld	s7, 40(sp)                      # 8-byte Folded Reload
	ld	s8, 32(sp)                      # 8-byte Folded Reload
	ld	s9, 24(sp)                      # 8-byte Folded Reload
	ld	s10, 16(sp)                     # 8-byte Folded Reload
	ld	s11, 8(sp)                      # 8-byte Folded Reload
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
	addi	sp, sp, 112
	.cfi_def_cfa_offset 0
	ret
.Ltmp5:
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
	.cfi_endproc
                                        # -- End function
	.type	DY,@object                      # @DY
	.section	.bss.DY,"aw",@nobits
	.globl	DY
	.p2align	2, 0x0
DY:
	.zero	65536
	.size	DY, 65536

	.type	bn_gamma,@object                # @bn_gamma
	.section	.bss.bn_gamma,"aw",@nobits
	.globl	bn_gamma
	.p2align	2, 0x0
bn_gamma:
	.zero	2048
	.size	bn_gamma, 2048

	.type	DXnorm,@object                  # @DXnorm
	.section	.bss.DXnorm,"aw",@nobits
	.globl	DXnorm
	.p2align	2, 0x0
DXnorm:
	.zero	65536
	.size	DXnorm, 65536

	.type	DB,@object                      # @DB
	.section	.bss.DB,"aw",@nobits
	.globl	DB
	.p2align	2, 0x0
DB:
	.zero	2048
	.size	DB, 2048

	.type	DG,@object                      # @DG
	.section	.bss.DG,"aw",@nobits
	.globl	DG
	.p2align	2, 0x0
DG:
	.zero	2048
	.size	DG, 2048

	.type	Xnorm,@object                   # @Xnorm
	.section	.bss.Xnorm,"aw",@nobits
	.globl	Xnorm
	.p2align	2, 0x0
Xnorm:
	.zero	65536
	.size	Xnorm, 65536

	.type	S2,@object                      # @S2
	.section	.bss.S2,"aw",@nobits
	.globl	S2
	.p2align	2, 0x0
S2:
	.zero	2048
	.size	S2, 2048

	.type	S1,@object                      # @S1
	.section	.bss.S1,"aw",@nobits
	.globl	S1
	.p2align	2, 0x0
S1:
	.zero	2048
	.size	S1, 2048

	.type	bn_var,@object                  # @bn_var
	.section	.bss.bn_var,"aw",@nobits
	.globl	bn_var
	.p2align	2, 0x0
bn_var:
	.zero	2048
	.size	bn_var, 2048

	.type	invstd,@object                  # @invstd
	.section	.bss.invstd,"aw",@nobits
	.globl	invstd
	.p2align	2, 0x0
invstd:
	.zero	2048
	.size	invstd, 2048

	.type	DX,@object                      # @DX
	.section	.bss.DX,"aw",@nobits
	.globl	DX
	.p2align	2, 0x0
DX:
	.zero	65536
	.size	DX, 65536

	.type	I,@object                       # @I
	.section	.bss.I,"aw",@nobits
	.globl	I
	.p2align	2, 0x0
I:
	.zero	65536
	.size	I, 65536

	.type	Y,@object                       # @Y
	.section	.bss.Y,"aw",@nobits
	.globl	Y
	.p2align	2, 0x0
Y:
	.zero	65536
	.size	Y, 65536

	.type	bn_beta,@object                 # @bn_beta
	.section	.bss.bn_beta,"aw",@nobits
	.globl	bn_beta
	.p2align	2, 0x0
bn_beta:
	.zero	2048
	.size	bn_beta, 2048

	.type	bn_mean,@object                 # @bn_mean
	.section	.bss.bn_mean,"aw",@nobits
	.globl	bn_mean
	.p2align	2, 0x0
bn_mean:
	.zero	2048
	.size	bn_mean, 2048

	.type	running_mean,@object            # @running_mean
	.section	.bss.running_mean,"aw",@nobits
	.globl	running_mean
	.p2align	2, 0x0
running_mean:
	.zero	2048
	.size	running_mean, 2048

	.type	running_var,@object             # @running_var
	.section	.bss.running_var,"aw",@nobits
	.globl	running_var
	.p2align	2, 0x0
running_var:
	.zero	2048
	.size	running_var, 2048

	.type	bn_sum,@object                  # @bn_sum
	.section	.bss.bn_sum,"aw",@nobits
	.globl	bn_sum
	.p2align	2, 0x0
bn_sum:
	.zero	2048
	.size	bn_sum, 2048

	.type	bn_sqsum,@object                # @bn_sqsum
	.section	.bss.bn_sqsum,"aw",@nobits
	.globl	bn_sqsum
	.p2align	2, 0x0
bn_sqsum:
	.zero	2048
	.size	bn_sqsum, 2048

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
	.asciz	"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/vggnet_20261116/validation_rvv/0a195228203c40f814350f7e647ba1e736bdcbc30232cbb81d907f099431c1a2" # string offset=114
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
	.addrsig_sym bn_gamma
	.addrsig_sym DXnorm
	.addrsig_sym DB
	.addrsig_sym DG
	.addrsig_sym Xnorm
	.addrsig_sym S2
	.addrsig_sym S1
	.addrsig_sym DX
	.section	.debug_line,"",@progbits
.Lline_table_start0:
