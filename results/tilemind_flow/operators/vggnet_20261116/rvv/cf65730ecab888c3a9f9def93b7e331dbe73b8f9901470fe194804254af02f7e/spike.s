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
	.word	0x3f842108                      # float 1.03225803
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
	.file	0 "/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/vggnet_20261116/validation_rvv/cf65730ecab888c3a9f9def93b7e331dbe73b8f9901470fe194804254af02f7e" "source.c" md5 0x99dd99502257332656aef81f3ec0a93e
	.loc	0 28 0                          # source.c:28:0
	.cfi_sections .debug_frame
	.cfi_startproc
# %bb.0:
	addi	sp, sp, -80
	.cfi_def_cfa_offset 80
	sd	ra, 72(sp)                      # 8-byte Folded Spill
	sd	s0, 64(sp)                      # 8-byte Folded Spill
	sd	s1, 56(sp)                      # 8-byte Folded Spill
	sd	s2, 48(sp)                      # 8-byte Folded Spill
	sd	s3, 40(sp)                      # 8-byte Folded Spill
	fsd	fs0, 32(sp)                     # 8-byte Folded Spill
	fsd	fs1, 24(sp)                     # 8-byte Folded Spill
	fsd	fs2, 16(sp)                     # 8-byte Folded Spill
	fsd	fs3, 8(sp)                      # 8-byte Folded Spill
	.cfi_offset ra, -8
	.cfi_offset s0, -16
	.cfi_offset s1, -24
	.cfi_offset s2, -32
	.cfi_offset s3, -40
	.cfi_offset fs0, -48
	.cfi_offset fs1, -56
	.cfi_offset fs2, -64
	.cfi_offset fs3, -72
.Ltmp0:
	.loc	0 51 9 prologue_end             # source.c:51:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a0, -16
.Lpcrel_hi0:
	auipc	a1, %pcrel_hi(bn_sqsum)
	addi	a1, a1, %pcrel_lo(.Lpcrel_hi0)
	fmv.w.x	fa5, zero
	li	a2, 496
.LBB0_1:                                # =>This Inner Loop Header: Depth=1
	.loc	0 56 11                         # source.c:56:11
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 57 11                         # source.c:57:11
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	.loc	0 52 24                         # source.c:52:24
	addi	a0, a0, 16
	addi	a1, a1, 64
	.loc	0 52 7 is_stmt 0                # source.c:52:7
	bltu	a0, a2, .LBB0_1
# %bb.2:
	.loc	0 77 9 is_stmt 1                # source.c:77:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a0, -16
.Lpcrel_hi1:
	auipc	a1, %pcrel_hi(bn_sum)
	addi	a1, a1, %pcrel_lo(.Lpcrel_hi1)
	li	a2, 496
.LBB0_3:                                # =>This Inner Loop Header: Depth=1
	.loc	0 82 11                         # source.c:82:11
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 83 11                         # source.c:83:11
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	.loc	0 78 24                         # source.c:78:24
	addi	a0, a0, 16
	addi	a1, a1, 64
	.loc	0 78 7 is_stmt 0                # source.c:78:7
	bltu	a0, a2, .LBB0_3
# %bb.4:
.Lpcrel_hi2:
	.loc	0 0 7                           # source.c:0:7
	auipc	a0, %pcrel_hi(I)
	lui	a3, 8
.Lpcrel_hi3:
	auipc	a1, %pcrel_hi(bn_sum)
	li	a2, 1
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi2)
	addi	a1, a1, %pcrel_lo(.Lpcrel_hi3)
	slli	a2, a2, 11
	add	a3, a3, a0
	add	a4, a1, a2
.LBB0_5:                                # =>This Inner Loop Header: Depth=1
	.loc	0 102 7 is_stmt 1               # source.c:102:7
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 103 48                        # source.c:103:48
	flw	fa5, 0(a1)
	.loc	0 103 7 is_stmt 0               # source.c:103:7
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	.loc	0 111 15 is_stmt 1              # source.c:111:15
	#APP
	vlse32.v	v1, (a0), a2
	#NO_APP
	.loc	0 112 15                        # source.c:112:15
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 111 15                        # source.c:111:15
	#APP
	vlse32.v	v1, (a3), a2
	#NO_APP
	.loc	0 112 15                        # source.c:112:15
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 128 7                         # source.c:128:7
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 0(a1)
	.loc	0 99 19                         # source.c:99:19
	addi	a1, a1, 4
	addi	a3, a3, 4
	addi	a0, a0, 4
	.loc	0 99 3 is_stmt 0                # source.c:99:3
	bne	a1, a4, .LBB0_5
# %bb.6:
	.loc	0 136 9 is_stmt 1               # source.c:136:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a0, -16
.Lpcrel_hi4:
	auipc	a1, %pcrel_hi(bn_mean)
.Lpcrel_hi5:
	auipc	a2, %pcrel_hi(bn_sum)
	addi	a1, a1, %pcrel_lo(.Lpcrel_hi4)
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi5)
	lui	a3, 249856
	fmv.w.x	fa5, a3
	li	a3, 496
.LBB0_7:                                # =>This Inner Loop Header: Depth=1
	.loc	0 141 11                        # source.c:141:11
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 142 11                        # source.c:142:11
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 143 11                        # source.c:143:11
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 144 11                        # source.c:144:11
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	.loc	0 137 24                        # source.c:137:24
	addi	a0, a0, 16
	addi	a1, a1, 64
	addi	a2, a2, 64
	.loc	0 137 7 is_stmt 0               # source.c:137:7
	bltu	a0, a3, .LBB0_7
# %bb.8:
	.loc	0 166 9 is_stmt 1               # source.c:166:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a0, -16
.Lpcrel_hi6:
	auipc	a1, %pcrel_hi(bn_mean)
.Lpcrel_hi8:
	auipc	a2, %pcrel_hi(.LCPI0_0)
.Lpcrel_hi9:
	auipc	a3, %pcrel_hi(.LCPI0_1)
	addi	a1, a1, %pcrel_lo(.Lpcrel_hi6)
	flw	fs0, %pcrel_lo(.Lpcrel_hi8)(a2)
	flw	fs1, %pcrel_lo(.Lpcrel_hi9)(a3)
.Lpcrel_hi7:
	auipc	a2, %pcrel_hi(running_mean)
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi7)
	li	a3, 496
.LBB0_9:                                # =>This Inner Loop Header: Depth=1
	.loc	0 171 11                        # source.c:171:11
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	.loc	0 172 11                        # source.c:172:11
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	.loc	0 173 11                        # source.c:173:11
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 174 11                        # source.c:174:11
	#APP
	vfmv.v.f	v1, fs1
	#NO_APP
	.loc	0 175 11                        # source.c:175:11
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	.loc	0 176 11                        # source.c:176:11
	#APP
	vfmul.vv	v4, v1, v2
	#NO_APP
	.loc	0 177 11                        # source.c:177:11
	#APP
	vfadd.vv	v1, v3, v4
	#NO_APP
	.loc	0 178 11                        # source.c:178:11
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	.loc	0 167 24                        # source.c:167:24
	addi	a0, a0, 16
	addi	a1, a1, 64
	addi	a2, a2, 64
	.loc	0 167 7 is_stmt 0               # source.c:167:7
	bltu	a0, a3, .LBB0_9
# %bb.10:
.Lpcrel_hi10:
	.loc	0 0 7                           # source.c:0:7
	auipc	a0, %pcrel_hi(I)
	lui	a4, 8
.Lpcrel_hi11:
	auipc	a1, %pcrel_hi(bn_mean)
.Lpcrel_hi12:
	auipc	a2, %pcrel_hi(bn_sqsum)
	li	a3, 1
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi10)
	addi	a1, a1, %pcrel_lo(.Lpcrel_hi11)
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi12)
	slli	a3, a3, 11
	add	a4, a4, a0
	add	a5, a1, a3
.LBB0_11:                               # =>This Inner Loop Header: Depth=1
	.loc	0 203 7 is_stmt 1               # source.c:203:7
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 204 48                        # source.c:204:48
	flw	fa5, 0(a2)
	.loc	0 204 7 is_stmt 0               # source.c:204:7
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	.loc	0 212 15 is_stmt 1              # source.c:212:15
	#APP
	vlse32.v	v1, (a0), a3
	#NO_APP
	.loc	0 213 63                        # source.c:213:63
	flw	fa5, 0(a1)
	.loc	0 213 15 is_stmt 0              # source.c:213:15
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 214 15 is_stmt 1              # source.c:214:15
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 215 15                        # source.c:215:15
	#APP
	vfmul.vv	v1, v3, v3
	#NO_APP
	.loc	0 216 15                        # source.c:216:15
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 212 15                        # source.c:212:15
	#APP
	vlse32.v	v1, (a4), a3
	#NO_APP
	.loc	0 213 63                        # source.c:213:63
	flw	fa5, 0(a1)
	.loc	0 213 15 is_stmt 0              # source.c:213:15
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 214 15 is_stmt 1              # source.c:214:15
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 215 15                        # source.c:215:15
	#APP
	vfmul.vv	v1, v3, v3
	#NO_APP
	.loc	0 216 15                        # source.c:216:15
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 235 7                         # source.c:235:7
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	.loc	0 200 19                        # source.c:200:19
	addi	a4, a4, 4
	addi	a1, a1, 4
	.loc	0 235 7                         # source.c:235:7
	fsw	fa5, 0(a2)
	.loc	0 200 19                        # source.c:200:19
	addi	a2, a2, 4
	addi	a0, a0, 4
	.loc	0 200 3 is_stmt 0               # source.c:200:3
	bne	a1, a5, .LBB0_11
# %bb.12:
	.loc	0 243 9 is_stmt 1               # source.c:243:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a0, -16
.Lpcrel_hi13:
	auipc	a1, %pcrel_hi(bn_var)
.Lpcrel_hi14:
	auipc	a2, %pcrel_hi(bn_sqsum)
	addi	a1, a1, %pcrel_lo(.Lpcrel_hi13)
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi14)
	lui	a3, 249856
	fmv.w.x	fa5, a3
	li	a3, 496
.LBB0_13:                               # =>This Inner Loop Header: Depth=1
	.loc	0 248 11                        # source.c:248:11
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 249 11                        # source.c:249:11
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 250 11                        # source.c:250:11
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 251 11                        # source.c:251:11
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	.loc	0 244 24                        # source.c:244:24
	addi	a0, a0, 16
	addi	a1, a1, 64
	addi	a2, a2, 64
	.loc	0 244 7 is_stmt 0               # source.c:244:7
	bltu	a0, a3, .LBB0_13
# %bb.14:
.Lpcrel_hi15:
	.loc	0 0 7                           # source.c:0:7
	auipc	a0, %pcrel_hi(invstd)
.Lpcrel_hi16:
	auipc	a1, %pcrel_hi(bn_var)
.Lpcrel_hi17:
	auipc	a2, %pcrel_hi(.LCPI0_2)
	addi	s0, a0, %pcrel_lo(.Lpcrel_hi15)
	addi	s1, a1, %pcrel_lo(.Lpcrel_hi16)
	fld	fs2, %pcrel_lo(.Lpcrel_hi17)(a2)
	lui	a0, 260096
	fmv.w.x	fs3, a0
	addi	s2, s0, 2047
	addi	s2, s2, 1
.LBB0_15:                               # =>This Inner Loop Header: Depth=1
	.loc	0 271 31 is_stmt 1              # source.c:271:31
	flw	fa5, 0(s1)
	fcvt.d.s	fa5, fa5
	.loc	0 271 42 is_stmt 0              # source.c:271:42
	fadd.d	fa5, fa5, fs2
	.loc	0 271 31                        # source.c:271:31
	fcvt.s.d	fa5, fa5
	.loc	0 271 25                        # source.c:271:25
	fsqrt.s	fa0, fa5
	.loc	0 271 23                        # source.c:271:23
	feq.s	a0, fa0, fa0
	beqz	a0, .LBB0_17
.LBB0_16:                               #   in Loop: Header=BB0_15 Depth=1
	fdiv.s	fa5, fs3, fa0
	.loc	0 271 16                        # source.c:271:16
	fsw	fa5, 0(s0)
	.loc	0 269 19 is_stmt 1              # source.c:269:19
	addi	s0, s0, 4
	addi	s1, s1, 4
	.loc	0 269 3 is_stmt 0               # source.c:269:3
	bne	s0, s2, .LBB0_15
	j	.LBB0_18
.LBB0_17:                               #   in Loop: Header=BB0_15 Depth=1
	.loc	0 271 23 is_stmt 1              # source.c:271:23
	fmv.s	fa0, fa5
	call	sqrtf
.Ltmp1:
	.loc	0 0 23 is_stmt 0                # source.c:0:23
	j	.LBB0_16
.LBB0_18:
	.loc	0 278 9 is_stmt 1               # source.c:278:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a0, -16
.Lpcrel_hi18:
	auipc	a1, %pcrel_hi(Xnorm)
.Lpcrel_hi19:
	auipc	a2, %pcrel_hi(invstd)
.Lpcrel_hi20:
	auipc	a3, %pcrel_hi(bn_mean)
	addi	a1, a1, %pcrel_lo(.Lpcrel_hi18)
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi19)
	addi	a3, a3, %pcrel_lo(.Lpcrel_hi20)
.Lpcrel_hi21:
	auipc	a4, %pcrel_hi(I)
	addi	a4, a4, %pcrel_lo(.Lpcrel_hi21)
	li	a5, 496
.LBB0_19:                               # =>This Inner Loop Header: Depth=1
	.loc	0 283 11                        # source.c:283:11
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 279 24                        # source.c:279:24
	addi	a0, a0, 16
	.loc	0 284 11                        # source.c:284:11
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	.loc	0 285 11                        # source.c:285:11
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 286 11                        # source.c:286:11
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 287 11                        # source.c:287:11
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 288 11                        # source.c:288:11
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	.loc	0 279 24                        # source.c:279:24
	addi	a1, a1, 64
	addi	a2, a2, 64
	addi	a3, a3, 64
	addi	a4, a4, 64
	.loc	0 279 7 is_stmt 0               # source.c:279:7
	bltu	a0, a5, .LBB0_19
# %bb.20:
	.loc	0 312 9 is_stmt 1               # source.c:312:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a0, -16
.Lpcrel_hi22:
	auipc	a1, %pcrel_hi(Y)
.Lpcrel_hi23:
	auipc	a2, %pcrel_hi(bn_beta)
.Lpcrel_hi24:
	auipc	a3, %pcrel_hi(Xnorm)
	addi	a1, a1, %pcrel_lo(.Lpcrel_hi22)
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi23)
	addi	a3, a3, %pcrel_lo(.Lpcrel_hi24)
.Lpcrel_hi25:
	auipc	a4, %pcrel_hi(bn_gamma)
	addi	a4, a4, %pcrel_lo(.Lpcrel_hi25)
	li	a5, 496
.LBB0_21:                               # =>This Inner Loop Header: Depth=1
	.loc	0 317 11                        # source.c:317:11
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 313 24                        # source.c:313:24
	addi	a0, a0, 16
	.loc	0 318 11                        # source.c:318:11
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	.loc	0 319 11                        # source.c:319:11
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 320 11                        # source.c:320:11
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 321 11                        # source.c:321:11
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 322 11                        # source.c:322:11
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	.loc	0 313 24                        # source.c:313:24
	addi	a1, a1, 64
	addi	a2, a2, 64
	addi	a3, a3, 64
	addi	a4, a4, 64
	.loc	0 313 7 is_stmt 0               # source.c:313:7
	bltu	a0, a5, .LBB0_21
# %bb.22:
	.loc	0 346 9 is_stmt 1               # source.c:346:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a0, -16
.Lpcrel_hi26:
	auipc	a1, %pcrel_hi(bn_var)
.Lpcrel_hi28:
	auipc	a2, %pcrel_hi(.LCPI0_3)
	addi	a1, a1, %pcrel_lo(.Lpcrel_hi26)
	flw	fa5, %pcrel_lo(.Lpcrel_hi28)(a2)
.Lpcrel_hi27:
	auipc	a2, %pcrel_hi(running_var)
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi27)
	li	a3, 496
.LBB0_23:                               # =>This Inner Loop Header: Depth=1
	.loc	0 351 11                        # source.c:351:11
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	.loc	0 352 11                        # source.c:352:11
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	.loc	0 353 11                        # source.c:353:11
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 354 11                        # source.c:354:11
	#APP
	vfmv.v.f	v1, fs1
	#NO_APP
	.loc	0 355 11                        # source.c:355:11
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	.loc	0 356 11                        # source.c:356:11
	#APP
	vfmv.v.f	v4, fa5
	#NO_APP
	.loc	0 357 11                        # source.c:357:11
	#APP
	vfmul.vv	v5, v2, v4
	#NO_APP
	.loc	0 358 11                        # source.c:358:11
	#APP
	vfmul.vv	v2, v1, v5
	#NO_APP
	.loc	0 359 11                        # source.c:359:11
	#APP
	vfadd.vv	v1, v3, v2
	#NO_APP
	.loc	0 360 11                        # source.c:360:11
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	.loc	0 347 24                        # source.c:347:24
	addi	a0, a0, 16
	addi	a1, a1, 64
	addi	a2, a2, 64
	.loc	0 347 7 is_stmt 0               # source.c:347:7
	bltu	a0, a3, .LBB0_23
# %bb.24:
	.loc	0 0 7                           # source.c:0:7
	li	a0, 0
.Lpcrel_hi29:
	auipc	s0, %pcrel_hi(bn_mean)
.Lpcrel_hi30:
	auipc	a2, %pcrel_hi(invstd)
.Lpcrel_hi31:
	auipc	a3, %pcrel_hi(bn_gamma)
.Lpcrel_hi32:
	auipc	a4, %pcrel_hi(bn_beta)
.Lpcrel_hi33:
	auipc	a5, %pcrel_hi(I)
	li	t3, 1
.Lpcrel_hi34:
	auipc	a1, %pcrel_hi(Xnorm)
.Lpcrel_hi35:
	auipc	s1, %pcrel_hi(Y)
	li	a6, 15
	li	t4, 17
	addi	a7, s0, %pcrel_lo(.Lpcrel_hi29)
	addi	t0, a2, %pcrel_lo(.Lpcrel_hi30)
	addi	t1, a3, %pcrel_lo(.Lpcrel_hi31)
	addi	t2, a4, %pcrel_lo(.Lpcrel_hi32)
	addi	t5, a5, %pcrel_lo(.Lpcrel_hi33)
	slli	a2, t3, 11
	addi	t3, a1, %pcrel_lo(.Lpcrel_hi34)
	addi	t6, s1, %pcrel_lo(.Lpcrel_hi35)
	slli	t4, t4, 11
.LBB0_25:                               # =>This Inner Loop Header: Depth=1
	.loc	0 390 11 is_stmt 1              # source.c:390:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	add	s2, a7, a0
	.loc	0 395 13                        # source.c:395:13
	add	s0, t5, a0
	add	a1, s0, a2
	#APP
	vlse32.v	v1, (a1), a2
	#NO_APP
	.loc	0 396 61                        # source.c:396:61
	flw	fa5, 0(s2)
	add	a1, t0, a0
	.loc	0 396 13 is_stmt 0              # source.c:396:13
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 397 13 is_stmt 1              # source.c:397:13
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 398 61                        # source.c:398:61
	flw	fa5, 0(a1)
	add	s3, t1, a0
	.loc	0 400 13                        # source.c:400:13
	add	a5, t3, a0
	add	a4, a5, a2
	.loc	0 398 13                        # source.c:398:13
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 399 13                        # source.c:399:13
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 400 13                        # source.c:400:13
	#APP
	vsse32.v	v2, (a4), a2
	#NO_APP
	.loc	0 401 61                        # source.c:401:61
	flw	fa5, 0(s3)
	.loc	0 395 60                        # source.c:395:60
	add	a4, t2, a0
	.loc	0 401 13                        # source.c:401:13
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 402 13                        # source.c:402:13
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 403 61                        # source.c:403:61
	flw	fa5, 0(a4)
	.loc	0 405 13                        # source.c:405:13
	add	a3, t6, a0
	add	s1, a3, a2
	.loc	0 415 11                        # source.c:415:11
	add	s0, s0, t4
	.loc	0 403 13                        # source.c:403:13
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 404 13                        # source.c:404:13
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 405 13                        # source.c:405:13
	#APP
	vsse32.v	v2, (s1), a2
	#NO_APP
	.loc	0 413 9                         # source.c:413:9
	#APP
	vsetvli	s1, a6, e32, m1, ta, ma
	#NO_APP
	.loc	0 415 11                        # source.c:415:11
	#APP
	vlse32.v	v1, (s0), a2
	#NO_APP
	.loc	0 416 59                        # source.c:416:59
	flw	fa5, 0(s2)
	.loc	0 416 11 is_stmt 0              # source.c:416:11
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 417 11 is_stmt 1              # source.c:417:11
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 418 59                        # source.c:418:59
	flw	fa5, 0(a1)
	.loc	0 420 11                        # source.c:420:11
	add	a5, a5, t4
	.loc	0 418 11                        # source.c:418:11
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 419 11                        # source.c:419:11
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 420 11                        # source.c:420:11
	#APP
	vsse32.v	v2, (a5), a2
	#NO_APP
	.loc	0 421 59                        # source.c:421:59
	flw	fa5, 0(s3)
	.loc	0 421 11 is_stmt 0              # source.c:421:11
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 422 11 is_stmt 1              # source.c:422:11
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 423 59                        # source.c:423:59
	flw	fa5, 0(a4)
	.loc	0 423 11 is_stmt 0              # source.c:423:11
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 424 11 is_stmt 1              # source.c:424:11
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 425 11                        # source.c:425:11
	add	a3, a3, t4
	#APP
	vsse32.v	v2, (a3), a2
	#NO_APP
	.loc	0 384 19                        # source.c:384:19
	addi	a0, a0, 4
	.loc	0 384 3 is_stmt 0               # source.c:384:3
	bne	a0, a2, .LBB0_25
# %bb.26:
	.loc	0 432 1 epilogue_begin is_stmt 1 # source.c:432:1
	ld	ra, 72(sp)                      # 8-byte Folded Reload
	ld	s0, 64(sp)                      # 8-byte Folded Reload
	ld	s1, 56(sp)                      # 8-byte Folded Reload
	ld	s2, 48(sp)                      # 8-byte Folded Reload
	ld	s3, 40(sp)                      # 8-byte Folded Reload
	fld	fs0, 32(sp)                     # 8-byte Folded Reload
	fld	fs1, 24(sp)                     # 8-byte Folded Reload
	fld	fs2, 16(sp)                     # 8-byte Folded Reload
	fld	fs3, 8(sp)                      # 8-byte Folded Reload
	.cfi_restore ra
	.cfi_restore s0
	.cfi_restore s1
	.cfi_restore s2
	.cfi_restore s3
	.cfi_restore fs0
	.cfi_restore fs1
	.cfi_restore fs2
	.cfi_restore fs3
	addi	sp, sp, 80
	.cfi_def_cfa_offset 0
	ret
.Ltmp2:
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
	.cfi_endproc
                                        # -- End function
	.type	bn_sqsum,@object                # @bn_sqsum
	.section	.bss.bn_sqsum,"aw",@nobits
	.globl	bn_sqsum
	.p2align	2, 0x0
bn_sqsum:
	.zero	2048
	.size	bn_sqsum, 2048

	.type	bn_sum,@object                  # @bn_sum
	.section	.bss.bn_sum,"aw",@nobits
	.globl	bn_sum
	.p2align	2, 0x0
bn_sum:
	.zero	2048
	.size	bn_sum, 2048

	.type	I,@object                       # @I
	.section	.bss.I,"aw",@nobits
	.globl	I
	.p2align	2, 0x0
I:
	.zero	65536
	.size	I, 65536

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

	.type	Xnorm,@object                   # @Xnorm
	.section	.bss.Xnorm,"aw",@nobits
	.globl	Xnorm
	.p2align	2, 0x0
Xnorm:
	.zero	65536
	.size	Xnorm, 65536

	.type	bn_gamma,@object                # @bn_gamma
	.section	.bss.bn_gamma,"aw",@nobits
	.globl	bn_gamma
	.p2align	2, 0x0
bn_gamma:
	.zero	2048
	.size	bn_gamma, 2048

	.type	bn_beta,@object                 # @bn_beta
	.section	.bss.bn_beta,"aw",@nobits
	.globl	bn_beta
	.p2align	2, 0x0
bn_beta:
	.zero	2048
	.size	bn_beta, 2048

	.type	Y,@object                       # @Y
	.section	.bss.Y,"aw",@nobits
	.globl	Y
	.p2align	2, 0x0
Y:
	.zero	65536
	.size	Y, 65536

	.type	running_var,@object             # @running_var
	.section	.bss.running_var,"aw",@nobits
	.globl	running_var
	.p2align	2, 0x0
running_var:
	.zero	2048
	.size	running_var, 2048

	.type	DY,@object                      # @DY
	.section	.bss.DY,"aw",@nobits
	.globl	DY
	.p2align	2, 0x0
DY:
	.zero	65536
	.size	DY, 65536

	.type	DX,@object                      # @DX
	.section	.bss.DX,"aw",@nobits
	.globl	DX
	.p2align	2, 0x0
DX:
	.zero	65536
	.size	DX, 65536

	.type	DXnorm,@object                  # @DXnorm
	.section	.bss.DXnorm,"aw",@nobits
	.globl	DXnorm
	.p2align	2, 0x0
DXnorm:
	.zero	65536
	.size	DXnorm, 65536

	.type	DG,@object                      # @DG
	.section	.bss.DG,"aw",@nobits
	.globl	DG
	.p2align	2, 0x0
DG:
	.zero	2048
	.size	DG, 2048

	.type	DB,@object                      # @DB
	.section	.bss.DB,"aw",@nobits
	.globl	DB
	.p2align	2, 0x0
DB:
	.zero	2048
	.size	DB, 2048

	.type	S1,@object                      # @S1
	.section	.bss.S1,"aw",@nobits
	.globl	S1
	.p2align	2, 0x0
S1:
	.zero	2048
	.size	S1, 2048

	.type	S2,@object                      # @S2
	.section	.bss.S2,"aw",@nobits
	.globl	S2
	.p2align	2, 0x0
S2:
	.zero	2048
	.size	S2, 2048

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
	.asciz	"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/vggnet_20261116/validation_rvv/cf65730ecab888c3a9f9def93b7e331dbe73b8f9901470fe194804254af02f7e" # string offset=114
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
	.addrsig_sym bn_sqsum
	.addrsig_sym bn_sum
	.addrsig_sym I
	.addrsig_sym bn_mean
	.addrsig_sym running_mean
	.addrsig_sym bn_var
	.addrsig_sym invstd
	.addrsig_sym Xnorm
	.addrsig_sym bn_gamma
	.addrsig_sym bn_beta
	.addrsig_sym Y
	.addrsig_sym running_var
	.section	.debug_line,"",@progbits
.Lline_table_start0:
