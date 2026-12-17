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
	.file	0 "/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/vggnet_20261116/validation_rvv/b6630ae17a8e6f59bd80bd0f89c1ca6cfd1143cbab33e95066301b2ca2c88c73" "source.c" md5 0x77eab100cd0e4ad8c65ad2ba6879f15e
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
	sd	s4, 32(sp)                      # 8-byte Folded Spill
	sd	s5, 24(sp)                      # 8-byte Folded Spill
	sd	s6, 16(sp)                      # 8-byte Folded Spill
	.cfi_offset ra, -8
	.cfi_offset s0, -16
	.cfi_offset s1, -24
	.cfi_offset s2, -32
	.cfi_offset s3, -40
	.cfi_offset s4, -48
	.cfi_offset s5, -56
	.cfi_offset s6, -64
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
	auipc	a1, %pcrel_hi(S2)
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
	auipc	a1, %pcrel_hi(S2)
.Lpcrel_hi5:
	auipc	a2, %pcrel_hi(Xnorm)
	addi	a1, a1, %pcrel_lo(.Lpcrel_hi4)
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi5)
.Lpcrel_hi6:
	auipc	a3, %pcrel_hi(DXnorm)
	addi	a3, a3, %pcrel_lo(.Lpcrel_hi6)
	li	a4, 496
.LBB0_5:                                # =>This Inner Loop Header: Depth=1
	.loc	0 110 11                        # source.c:110:11
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 111 11                        # source.c:111:11
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	.loc	0 112 11                        # source.c:112:11
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 113 11                        # source.c:113:11
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 114 11                        # source.c:114:11
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	.loc	0 115 11                        # source.c:115:11
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	.loc	0 106 24                        # source.c:106:24
	addi	a0, a0, 16
	addi	a1, a1, 64
	addi	a2, a2, 64
	addi	a3, a3, 64
	.loc	0 106 7 is_stmt 0               # source.c:106:7
	bltu	a0, a4, .LBB0_5
# %bb.6:
	.loc	0 139 9 is_stmt 1               # source.c:139:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a0, -16
.Lpcrel_hi7:
	auipc	a1, %pcrel_hi(S1)
	addi	a1, a1, %pcrel_lo(.Lpcrel_hi7)
	li	a2, 496
.LBB0_7:                                # =>This Inner Loop Header: Depth=1
	.loc	0 144 11                        # source.c:144:11
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 145 11                        # source.c:145:11
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	.loc	0 140 24                        # source.c:140:24
	addi	a0, a0, 16
	addi	a1, a1, 64
	.loc	0 140 7 is_stmt 0               # source.c:140:7
	bltu	a0, a2, .LBB0_7
# %bb.8:
	.loc	0 165 9 is_stmt 1               # source.c:165:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a0, -16
.Lpcrel_hi8:
	auipc	a1, %pcrel_hi(S1)
	addi	a1, a1, %pcrel_lo(.Lpcrel_hi8)
.Lpcrel_hi9:
	auipc	a2, %pcrel_hi(DXnorm)
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi9)
	li	a3, 496
.LBB0_9:                                # =>This Inner Loop Header: Depth=1
	.loc	0 170 11                        # source.c:170:11
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 171 11                        # source.c:171:11
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	.loc	0 172 11                        # source.c:172:11
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	.loc	0 173 11                        # source.c:173:11
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	.loc	0 166 24                        # source.c:166:24
	addi	a0, a0, 16
	addi	a1, a1, 64
	addi	a2, a2, 64
	.loc	0 166 7 is_stmt 0               # source.c:166:7
	bltu	a0, a3, .LBB0_9
# %bb.10:
.Lpcrel_hi10:
	.loc	0 0 7                           # source.c:0:7
	auipc	a0, %pcrel_hi(Xnorm)
	li	a7, 1
.Lpcrel_hi11:
	auipc	a1, %pcrel_hi(DXnorm)
.Lpcrel_hi12:
	auipc	a2, %pcrel_hi(DY)
	li	a3, 17
.Lpcrel_hi13:
	auipc	a4, %pcrel_hi(bn_gamma)
.Lpcrel_hi14:
	auipc	s0, %pcrel_hi(S1)
.Lpcrel_hi15:
	auipc	s1, %pcrel_hi(S2)
	li	a6, 14
	addi	s4, a0, %pcrel_lo(.Lpcrel_hi10)
	slli	a7, a7, 11
	addi	s5, a1, %pcrel_lo(.Lpcrel_hi11)
	addi	s3, a2, %pcrel_lo(.Lpcrel_hi12)
	slli	a5, a3, 11
	addi	a2, a4, %pcrel_lo(.Lpcrel_hi13)
	addi	a3, s0, %pcrel_lo(.Lpcrel_hi14)
	addi	a4, s1, %pcrel_lo(.Lpcrel_hi15)
	add	t0, s4, a7
	add	t2, s5, a7
	add	a0, s3, a7
	add	s0, s4, a5
	add	s1, s5, a5
	add	a5, a5, s3
	add	t1, a2, a7
.LBB0_11:                               # =>This Inner Loop Header: Depth=1
	.loc	0 194 7 is_stmt 1               # source.c:194:7
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 195 48                        # source.c:195:48
	flw	fa5, 0(a4)
	.loc	0 195 7 is_stmt 0               # source.c:195:7
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	.loc	0 196 48 is_stmt 1              # source.c:196:48
	flw	fa5, 0(a3)
	.loc	0 196 7 is_stmt 0               # source.c:196:7
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	.loc	0 204 15 is_stmt 1              # source.c:204:15
	#APP
	vlse32.v	v1, (a0), a7
	#NO_APP
	.loc	0 205 63                        # source.c:205:63
	flw	fa5, 0(a2)
	.loc	0 205 15 is_stmt 0              # source.c:205:15
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 206 15 is_stmt 1              # source.c:206:15
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 207 15                        # source.c:207:15
	#APP
	vsse32.v	v3, (t2), a7
	#NO_APP
	.loc	0 208 15                        # source.c:208:15
	#APP
	vlse32.v	v1, (t0), a7
	#NO_APP
	.loc	0 209 15                        # source.c:209:15
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 210 15                        # source.c:210:15
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	.loc	0 211 15                        # source.c:211:15
	#APP
	vfredosum.vs	v30, v3, v30
	#NO_APP
	.loc	0 219 11                        # source.c:219:11
	#APP
	vsetvli	a1, a6, e32, m1, ta, ma
	#NO_APP
	.loc	0 221 13                        # source.c:221:13
	#APP
	vlse32.v	v1, (a5), a7
	#NO_APP
	.loc	0 222 61                        # source.c:222:61
	flw	fa5, 0(a2)
	.loc	0 191 19                        # source.c:191:19
	addi	a0, a0, 4
	.loc	0 222 13                        # source.c:222:13
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 223 13                        # source.c:223:13
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 224 13                        # source.c:224:13
	#APP
	vsse32.v	v3, (s1), a7
	#NO_APP
	.loc	0 225 13                        # source.c:225:13
	#APP
	vlse32.v	v1, (s0), a7
	#NO_APP
	.loc	0 226 13                        # source.c:226:13
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 227 13                        # source.c:227:13
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	.loc	0 228 13                        # source.c:228:13
	#APP
	vfredosum.vs	v30, v3, v30
	#NO_APP
	.loc	0 233 7                         # source.c:233:7
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	.loc	0 191 19                        # source.c:191:19
	addi	t2, t2, 4
	addi	t0, t0, 4
	addi	a5, a5, 4
	.loc	0 233 7                         # source.c:233:7
	fsw	fa5, 0(a4)
	.loc	0 234 7                         # source.c:234:7
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	.loc	0 191 19                        # source.c:191:19
	addi	a2, a2, 4
	addi	s1, s1, 4
	addi	s0, s0, 4
	.loc	0 234 7                         # source.c:234:7
	fsw	fa5, 0(a3)
	.loc	0 191 19                        # source.c:191:19
	addi	a3, a3, 4
	addi	a4, a4, 4
	.loc	0 191 3 is_stmt 0               # source.c:191:3
	bne	a2, t1, .LBB0_11
# %bb.12:
.Lpcrel_hi16:
	.loc	0 0 3                           # source.c:0:3
	auipc	a0, %pcrel_hi(invstd)
.Lpcrel_hi17:
	auipc	a1, %pcrel_hi(bn_var)
.Lpcrel_hi18:
	auipc	a2, %pcrel_hi(.LCPI0_0)
	addi	s0, a0, %pcrel_lo(.Lpcrel_hi16)
	addi	s1, a1, %pcrel_lo(.Lpcrel_hi17)
	ld	s2, %pcrel_lo(.Lpcrel_hi18)(a2)
	lui	a0, 260096
	fmv.w.x	fa5, a0
	fsw	fa5, 12(sp)                     # 4-byte Folded Spill
	addi	s6, s0, 2047
	addi	s6, s6, 1
.LBB0_13:                               # =>This Inner Loop Header: Depth=1
	.loc	0 240 31 is_stmt 1              # source.c:240:31
	lw	a0, 0(s1)
	call	__extendsfdf2
.Ltmp1:
	.loc	0 240 42 is_stmt 0              # source.c:240:42
	mv	a1, s2
	call	__adddf3
.Ltmp2:
	.loc	0 240 31                        # source.c:240:31
	call	__truncdfsf2
.Ltmp3:
	fmv.w.x	fa4, a0
	.loc	0 240 25                        # source.c:240:25
	fsqrt.s	fa5, fa4
	.loc	0 240 23                        # source.c:240:23
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_15
.LBB0_14:                               #   in Loop: Header=BB0_13 Depth=1
	.loc	0 0 23                          # source.c:0:23
	flw	fa4, 12(sp)                     # 4-byte Folded Reload
	.loc	0 240 23                        # source.c:240:23
	fdiv.s	fa5, fa4, fa5
	.loc	0 240 16                        # source.c:240:16
	fsw	fa5, 0(s0)
	.loc	0 238 19 is_stmt 1              # source.c:238:19
	addi	s0, s0, 4
	addi	s1, s1, 4
	.loc	0 238 3 is_stmt 0               # source.c:238:3
	bne	s0, s6, .LBB0_13
	j	.LBB0_16
.LBB0_15:                               #   in Loop: Header=BB0_13 Depth=1
	.loc	0 240 23 is_stmt 1              # source.c:240:23
	fmv.x.w	a0, fa4
	call	sqrtf
.Ltmp4:
	fmv.w.x	fa5, a0
	j	.LBB0_14
.LBB0_16:
	.loc	0 0 23 is_stmt 0                # source.c:0:23
	li	a1, 31
	.loc	0 247 9 is_stmt 1               # source.c:247:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a0, -16
.Lpcrel_hi19:
	auipc	a2, %pcrel_hi(bn_gamma)
	slli	a3, a1, 11
	add	a1, s5, a3
	add	s3, s3, a3
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi19)
	li	a3, 496
.LBB0_17:                               # =>This Inner Loop Header: Depth=1
	.loc	0 252 11                        # source.c:252:11
	#APP
	vle32.v	v1, (s3)
	#NO_APP
	.loc	0 253 11                        # source.c:253:11
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	.loc	0 254 11                        # source.c:254:11
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 255 11                        # source.c:255:11
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	.loc	0 248 24                        # source.c:248:24
	addi	a0, a0, 16
	addi	a1, a1, 64
	addi	a2, a2, 64
	addi	s3, s3, 64
	.loc	0 248 7 is_stmt 0               # source.c:248:7
	bltu	a0, a3, .LBB0_17
# %bb.18:
	.loc	0 0 7                           # source.c:0:7
	li	a1, 31
	.loc	0 277 9 is_stmt 1               # source.c:277:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a0, -16
.Lpcrel_hi20:
	auipc	a3, %pcrel_hi(S2)
	slli	a2, a1, 11
	add	a1, s4, a2
	add	a2, a2, s5
	addi	a3, a3, %pcrel_lo(.Lpcrel_hi20)
	li	a4, 496
.LBB0_19:                               # =>This Inner Loop Header: Depth=1
	.loc	0 282 11                        # source.c:282:11
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 283 11                        # source.c:283:11
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	.loc	0 284 11                        # source.c:284:11
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 285 11                        # source.c:285:11
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 286 11                        # source.c:286:11
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	.loc	0 287 11                        # source.c:287:11
	#APP
	vse32.v	v2, (a3)
	#NO_APP
	.loc	0 278 24                        # source.c:278:24
	addi	a0, a0, 16
	addi	a3, a3, 64
	addi	a1, a1, 64
	addi	a2, a2, 64
	.loc	0 278 7 is_stmt 0               # source.c:278:7
	bltu	a0, a4, .LBB0_19
# %bb.20:
	.loc	0 0 7                           # source.c:0:7
	li	a1, 31
	.loc	0 311 9 is_stmt 1               # source.c:311:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a0, -16
.Lpcrel_hi21:
	auipc	a2, %pcrel_hi(S1)
	slli	a1, a1, 11
	add	a1, a1, s5
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi21)
	li	a3, 496
.LBB0_21:                               # =>This Inner Loop Header: Depth=1
	.loc	0 316 11                        # source.c:316:11
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 317 11                        # source.c:317:11
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	.loc	0 318 11                        # source.c:318:11
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	.loc	0 319 11                        # source.c:319:11
	#APP
	vse32.v	v3, (a2)
	#NO_APP
	.loc	0 312 24                        # source.c:312:24
	addi	a0, a0, 16
	addi	a2, a2, 64
	addi	a1, a1, 64
	.loc	0 312 7 is_stmt 0               # source.c:312:7
	bltu	a0, a3, .LBB0_21
# %bb.22:
.Lpcrel_hi22:
	.loc	0 0 7                           # source.c:0:7
	auipc	a0, %pcrel_hi(S2)
.Lpcrel_hi23:
	auipc	a1, %pcrel_hi(S1)
.Lpcrel_hi24:
	auipc	a2, %pcrel_hi(invstd)
.Lpcrel_hi25:
	auipc	a3, %pcrel_hi(DX)
	li	a4, 1
	lui	a5, 270336
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi22)
	addi	a1, a1, %pcrel_lo(.Lpcrel_hi23)
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi24)
	addi	a3, a3, %pcrel_lo(.Lpcrel_hi25)
	slli	a4, a4, 11
	fmv.w.x	fa5, a5
	lui	s0, 8
	add	s1, a0, a4
.LBB0_23:                               # =>This Inner Loop Header: Depth=1
	.loc	0 343 11 is_stmt 1              # source.c:343:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 348 61                        # source.c:348:61
	flw	fa4, 0(a2)
	.loc	0 348 13 is_stmt 0              # source.c:348:13
	#APP
	vfmv.v.f	v1, fa4
	#NO_APP
	.loc	0 349 13 is_stmt 1              # source.c:349:13
	#APP
	vlse32.v	v2, (s5), a4
	#NO_APP
	.loc	0 350 61                        # source.c:350:61
	flw	fa4, 0(a1)
	.loc	0 350 13 is_stmt 0              # source.c:350:13
	#APP
	vfmv.v.f	v3, fa4
	#NO_APP
	.loc	0 351 13 is_stmt 1              # source.c:351:13
	#APP
	vlse32.v	v4, (s4), a4
	#NO_APP
	.loc	0 352 61                        # source.c:352:61
	flw	fa4, 0(a0)
	.loc	0 352 13 is_stmt 0              # source.c:352:13
	#APP
	vfmv.v.f	v5, fa4
	#NO_APP
	.loc	0 353 13 is_stmt 1              # source.c:353:13
	#APP
	vfmul.vv	v6, v4, v5
	#NO_APP
	.loc	0 354 13                        # source.c:354:13
	#APP
	vfadd.vv	v4, v3, v6
	#NO_APP
	.loc	0 355 13                        # source.c:355:13
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	.loc	0 356 13                        # source.c:356:13
	#APP
	vfdiv.vv	v5, v4, v3
	#NO_APP
	.loc	0 357 13                        # source.c:357:13
	#APP
	vfsub.vv	v3, v2, v5
	#NO_APP
	.loc	0 358 13                        # source.c:358:13
	#APP
	vfmul.vv	v2, v1, v3
	#NO_APP
	.loc	0 359 13                        # source.c:359:13
	#APP
	vsse32.v	v2, (a3), a4
	#NO_APP
	.loc	0 348 61                        # source.c:348:61
	flw	fa4, 0(a2)
	.loc	0 349 13                        # source.c:349:13
	add	a5, s5, s0
	.loc	0 348 13                        # source.c:348:13
	#APP
	vfmv.v.f	v1, fa4
	#NO_APP
	.loc	0 349 13                        # source.c:349:13
	#APP
	vlse32.v	v2, (a5), a4
	#NO_APP
	.loc	0 350 61                        # source.c:350:61
	flw	fa4, 0(a1)
	.loc	0 351 13                        # source.c:351:13
	add	a5, s4, s0
	.loc	0 350 13                        # source.c:350:13
	#APP
	vfmv.v.f	v3, fa4
	#NO_APP
	.loc	0 351 13                        # source.c:351:13
	#APP
	vlse32.v	v4, (a5), a4
	#NO_APP
	.loc	0 352 61                        # source.c:352:61
	flw	fa4, 0(a0)
	.loc	0 359 13                        # source.c:359:13
	add	a5, a3, s0
	.loc	0 337 19                        # source.c:337:19
	addi	a1, a1, 4
	addi	a0, a0, 4
	.loc	0 352 13                        # source.c:352:13
	#APP
	vfmv.v.f	v5, fa4
	#NO_APP
	.loc	0 353 13                        # source.c:353:13
	#APP
	vfmul.vv	v6, v4, v5
	#NO_APP
	.loc	0 354 13                        # source.c:354:13
	#APP
	vfadd.vv	v4, v3, v6
	#NO_APP
	.loc	0 355 13                        # source.c:355:13
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	.loc	0 356 13                        # source.c:356:13
	#APP
	vfdiv.vv	v5, v4, v3
	#NO_APP
	.loc	0 357 13                        # source.c:357:13
	#APP
	vfsub.vv	v3, v2, v5
	#NO_APP
	.loc	0 358 13                        # source.c:358:13
	#APP
	vfmul.vv	v2, v1, v3
	#NO_APP
	.loc	0 359 13                        # source.c:359:13
	#APP
	vsse32.v	v2, (a5), a4
	#NO_APP
	.loc	0 337 19                        # source.c:337:19
	addi	a2, a2, 4
	addi	s5, s5, 4
	addi	s4, s4, 4
	addi	a3, a3, 4
	.loc	0 337 3 is_stmt 0               # source.c:337:3
	bne	a0, s1, .LBB0_23
# %bb.24:
	.loc	0 387 1 epilogue_begin is_stmt 1 # source.c:387:1
	ld	ra, 72(sp)                      # 8-byte Folded Reload
	ld	s0, 64(sp)                      # 8-byte Folded Reload
	ld	s1, 56(sp)                      # 8-byte Folded Reload
	ld	s2, 48(sp)                      # 8-byte Folded Reload
	ld	s3, 40(sp)                      # 8-byte Folded Reload
	ld	s4, 32(sp)                      # 8-byte Folded Reload
	ld	s5, 24(sp)                      # 8-byte Folded Reload
	ld	s6, 16(sp)                      # 8-byte Folded Reload
	.cfi_restore ra
	.cfi_restore s0
	.cfi_restore s1
	.cfi_restore s2
	.cfi_restore s3
	.cfi_restore s4
	.cfi_restore s5
	.cfi_restore s6
	addi	sp, sp, 80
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

	.type	S2,@object                      # @S2
	.section	.bss.S2,"aw",@nobits
	.globl	S2
	.p2align	2, 0x0
S2:
	.zero	2048
	.size	S2, 2048

	.type	Xnorm,@object                   # @Xnorm
	.section	.bss.Xnorm,"aw",@nobits
	.globl	Xnorm
	.p2align	2, 0x0
Xnorm:
	.zero	65536
	.size	Xnorm, 65536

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
	.asciz	"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/vggnet_20261116/validation_rvv/b6630ae17a8e6f59bd80bd0f89c1ca6cfd1143cbab33e95066301b2ca2c88c73" # string offset=114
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
	.addrsig_sym S2
	.addrsig_sym Xnorm
	.addrsig_sym S1
	.addrsig_sym DX
	.section	.debug_line,"",@progbits
.Lline_table_start0:
