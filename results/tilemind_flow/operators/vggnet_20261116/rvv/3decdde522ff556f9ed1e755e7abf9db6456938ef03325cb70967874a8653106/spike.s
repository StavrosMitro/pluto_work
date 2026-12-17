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
	.file	0 "/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/vggnet_20261116/validation_rvv/3decdde522ff556f9ed1e755e7abf9db6456938ef03325cb70967874a8653106" "source.c" md5 0x536f405167bc192935a64ce372485813
	.loc	0 28 0                          # source.c:28:0
	.cfi_sections .debug_frame
	.cfi_startproc
# %bb.0:
	addi	sp, sp, -176
	.cfi_def_cfa_offset 176
	sd	ra, 168(sp)                     # 8-byte Folded Spill
	sd	s0, 160(sp)                     # 8-byte Folded Spill
	sd	s1, 152(sp)                     # 8-byte Folded Spill
	sd	s2, 144(sp)                     # 8-byte Folded Spill
	sd	s3, 136(sp)                     # 8-byte Folded Spill
	sd	s4, 128(sp)                     # 8-byte Folded Spill
	sd	s5, 120(sp)                     # 8-byte Folded Spill
	sd	s6, 112(sp)                     # 8-byte Folded Spill
	sd	s7, 104(sp)                     # 8-byte Folded Spill
	sd	s8, 96(sp)                      # 8-byte Folded Spill
	sd	s9, 88(sp)                      # 8-byte Folded Spill
	sd	s10, 80(sp)                     # 8-byte Folded Spill
	sd	s11, 72(sp)                     # 8-byte Folded Spill
	fsd	fs0, 64(sp)                     # 8-byte Folded Spill
	fsd	fs1, 56(sp)                     # 8-byte Folded Spill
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
	li	t6, 0
	li	s6, 0
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(I)
	lui	a1, 256
.Lpcrel_hi1:
	auipc	a2, %pcrel_hi(Y)
	lui	a3, 257
	li	s0, 1
.Lpcrel_hi2:
	auipc	a4, %pcrel_hi(.L_MergedGlobals)
	li	s9, 32
.Lpcrel_hi3:
	auipc	a5, %pcrel_hi(.LCPI0_0)
	lui	s1, 260096
	addi	ra, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	t0, a2, %pcrel_lo(.Lpcrel_hi1)
	addiw	s10, a3, -2048
	slli	s3, s0, 11
	addi	s8, a4, %pcrel_lo(.Lpcrel_hi2)
	fld	fs0, %pcrel_lo(.Lpcrel_hi3)(a5)
	fmv.w.x	fs1, s1
	add	a7, ra, a1
	add	a6, t0, a1
	add	a0, t0, s10
	sd	a0, 48(sp)                      # 8-byte Folded Spill
	add	s10, s10, ra
	add	s11, t0, s3
	add	s3, s3, ra
	addi	s2, s8, 256
	lui	s5, 16
	lui	s4, 1
	li	s7, 16
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #     Child Loop BB0_6 Depth 2
                                        #       Child Loop BB0_7 Depth 3
                                        #         Child Loop BB0_8 Depth 4
                                        #     Child Loop BB0_12 Depth 2
                                        #       Child Loop BB0_13 Depth 3
                                        #         Child Loop BB0_14 Depth 4
	sd	s0, 16(sp)                      # 8-byte Folded Spill
.Ltmp0:
	.loc	0 56 5 prologue_end             # source.c:56:5
	slli	a0, t6, 7
	add	a0, a0, s8
	addi	s0, a0, 384
	mv	s1, s2
	sd	t0, 40(sp)                      # 8-byte Folded Spill
	sd	a7, 32(sp)                      # 8-byte Folded Spill
	sd	a6, 24(sp)                      # 8-byte Folded Spill
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	.loc	0 58 33                         # source.c:58:33
	flw	fa5, -256(s1)
	fcvt.d.s	fa5, fa5
	.loc	0 58 49 is_stmt 0               # source.c:58:49
	fadd.d	fa5, fa5, fs0
	.loc	0 58 33                         # source.c:58:33
	fcvt.s.d	fa5, fa5
	.loc	0 58 27                         # source.c:58:27
	fsqrt.s	fa0, fa5
	.loc	0 58 25                         # source.c:58:25
	feq.s	a0, fa0, fa0
	beqz	a0, .LBB0_4
.LBB0_3:                                #   in Loop: Header=BB0_2 Depth=2
	fdiv.s	fa5, fs1, fa0
	.loc	0 58 18                         # source.c:58:18
	fsw	fa5, 0(s1)
	.loc	0 56 27 is_stmt 1               # source.c:56:27
	addi	s1, s1, 4
	.loc	0 56 5 is_stmt 0                # source.c:56:5
	bne	s1, s0, .LBB0_2
	j	.LBB0_5
.LBB0_4:                                #   in Loop: Header=BB0_2 Depth=2
	.loc	0 58 25 is_stmt 1               # source.c:58:25
	fmv.s	fa0, fa5
	sd	t6, 8(sp)                       # 8-byte Folded Spill
	sd	ra, 0(sp)                       # 8-byte Folded Spill
	call	sqrtf
.Ltmp1:
	.loc	0 0 25 is_stmt 0                # source.c:0:25
	ld	a6, 24(sp)                      # 8-byte Folded Reload
	ld	a7, 32(sp)                      # 8-byte Folded Reload
	ld	t0, 40(sp)                      # 8-byte Folded Reload
	ld	ra, 0(sp)                       # 8-byte Folded Reload
	ld	t6, 8(sp)                       # 8-byte Folded Reload
	j	.LBB0_3
.LBB0_5:                                #   in Loop: Header=BB0_1 Depth=1
	mv	t1, ra
	mv	t2, s6
.LBB0_6:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_7 Depth 3
                                        #         Child Loop BB0_8 Depth 4
	li	t3, 0
	slli	s1, t2, 2
	add	s1, s1, s8
	mv	t4, a6
	mv	t5, a7
	mv	a4, t0
	mv	a5, t1
.LBB0_7:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_6 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_8 Depth 4
	li	s0, 8
	mv	a0, t4
	mv	a1, t5
	mv	a2, a4
	mv	a3, a5
.LBB0_8:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_6 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 73 19 is_stmt 1               # source.c:73:19
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 78 69                         # source.c:78:69
	flw	fa5, 512(s1)
	.loc	0 78 21 is_stmt 0               # source.c:78:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 79 21 is_stmt 1               # source.c:79:21
	#APP
	vlse32.v	v2, (a3), s5
	#NO_APP
	.loc	0 80 69                         # source.c:80:69
	flw	fa5, 768(s1)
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
	flw	fa5, 256(s1)
	.loc	0 83 21 is_stmt 0               # source.c:83:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 84 21 is_stmt 1               # source.c:84:21
	#APP
	vfmul.vv	v3, v2, v1
	#NO_APP
	.loc	0 85 69                         # source.c:85:69
	flw	fa5, 1024(s1)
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
	vsse32.v	v2, (a2), s5
	#NO_APP
	.loc	0 78 69                         # source.c:78:69
	flw	fa5, 512(s1)
	.loc	0 78 21 is_stmt 0               # source.c:78:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 79 21 is_stmt 1               # source.c:79:21
	#APP
	vlse32.v	v2, (a1), s5
	#NO_APP
	.loc	0 80 69                         # source.c:80:69
	flw	fa5, 768(s1)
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
	flw	fa5, 256(s1)
	.loc	0 83 21 is_stmt 0               # source.c:83:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 84 21 is_stmt 1               # source.c:84:21
	#APP
	vfmul.vv	v3, v2, v1
	#NO_APP
	.loc	0 85 69                         # source.c:85:69
	flw	fa5, 1024(s1)
	.loc	0 67 34                         # source.c:67:34
	addi	a3, a3, 256
	.loc	0 85 21                         # source.c:85:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 86 21                         # source.c:86:21
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 87 21                         # source.c:87:21
	#APP
	vsse32.v	v2, (a0), s5
	#NO_APP
	.loc	0 67 34                         # source.c:67:34
	addi	a2, a2, 256
	addi	a1, a1, 256
	addi	s0, s0, -1
	addi	a0, a0, 256
	.loc	0 67 11 is_stmt 0               # source.c:67:11
	bnez	s0, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_7 Depth=3
	.loc	0 65 37 is_stmt 1               # source.c:65:37
	addi	t3, t3, 1
	.loc	0 65 9 is_stmt 0                # source.c:65:9
	add	a5, a5, s4
	add	a4, a4, s4
	add	t5, t5, s4
	add	t4, t4, s4
	bne	t3, s7, .LBB0_7
# %bb.10:                               #   in Loop: Header=BB0_6 Depth=2
	.loc	0 63 52 is_stmt 1               # source.c:63:52
	addi	t2, t2, 1
	.loc	0 63 7 is_stmt 0                # source.c:63:7
	addi	t1, t1, 4
	addi	t0, t0, 4
	addi	a7, a7, 4
	addi	a6, a6, 4
	bne	t2, s9, .LBB0_6
# %bb.11:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 7                           # source.c:0:7
	mv	a6, s3
	mv	a7, s11
	mv	t0, s10
	ld	t1, 48(sp)                      # 8-byte Folded Reload
	mv	t2, s6
.LBB0_12:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_13 Depth 3
                                        #         Child Loop BB0_14 Depth 4
	li	t3, 0
	slli	s1, t2, 2
	add	s1, s1, s8
	mv	t4, a6
	mv	t5, a7
	mv	a4, t0
	mv	a5, t1
.LBB0_13:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_12 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_14 Depth 4
	li	s0, 8
	mv	a0, t4
	mv	a1, t5
	mv	a2, a4
	mv	a3, a5
.LBB0_14:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_12 Depth=2
                                        #       Parent Loop BB0_13 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 73 19 is_stmt 1               # source.c:73:19
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 78 69                         # source.c:78:69
	flw	fa5, 512(s1)
	.loc	0 78 21 is_stmt 0               # source.c:78:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 79 21 is_stmt 1               # source.c:79:21
	#APP
	vlse32.v	v2, (a0), s5
	#NO_APP
	.loc	0 80 69                         # source.c:80:69
	flw	fa5, 768(s1)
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
	flw	fa5, 256(s1)
	.loc	0 83 21 is_stmt 0               # source.c:83:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 84 21 is_stmt 1               # source.c:84:21
	#APP
	vfmul.vv	v3, v2, v1
	#NO_APP
	.loc	0 85 69                         # source.c:85:69
	flw	fa5, 1024(s1)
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
	vsse32.v	v2, (a1), s5
	#NO_APP
	.loc	0 78 69                         # source.c:78:69
	flw	fa5, 512(s1)
	.loc	0 78 21 is_stmt 0               # source.c:78:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 79 21 is_stmt 1               # source.c:79:21
	#APP
	vlse32.v	v2, (a2), s5
	#NO_APP
	.loc	0 80 69                         # source.c:80:69
	flw	fa5, 768(s1)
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
	flw	fa5, 256(s1)
	.loc	0 83 21 is_stmt 0               # source.c:83:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 84 21 is_stmt 1               # source.c:84:21
	#APP
	vfmul.vv	v3, v2, v1
	#NO_APP
	.loc	0 85 69                         # source.c:85:69
	flw	fa5, 1024(s1)
	.loc	0 67 34                         # source.c:67:34
	addi	s0, s0, -1
	.loc	0 85 21                         # source.c:85:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 86 21                         # source.c:86:21
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 87 21                         # source.c:87:21
	#APP
	vsse32.v	v2, (a3), s5
	#NO_APP
	.loc	0 67 34                         # source.c:67:34
	addi	a3, a3, 256
	addi	a2, a2, 256
	addi	a1, a1, 256
	addi	a0, a0, 256
	.loc	0 67 11 is_stmt 0               # source.c:67:11
	bnez	s0, .LBB0_14
# %bb.15:                               #   in Loop: Header=BB0_13 Depth=3
	.loc	0 65 37 is_stmt 1               # source.c:65:37
	addi	t3, t3, 1
	.loc	0 65 9 is_stmt 0                # source.c:65:9
	add	a5, a5, s4
	add	a4, a4, s4
	add	t5, t5, s4
	add	t4, t4, s4
	bne	t3, s7, .LBB0_13
# %bb.16:                               #   in Loop: Header=BB0_12 Depth=2
	.loc	0 63 52 is_stmt 1               # source.c:63:52
	addi	t2, t2, 1
	.loc	0 63 7 is_stmt 0                # source.c:63:7
	addi	t1, t1, 4
	addi	t0, t0, 4
	addi	a7, a7, 4
	addi	a6, a6, 4
	bne	t2, s9, .LBB0_12
# %bb.17:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 54 3 is_stmt 1                # source.c:54:3
	addi	s6, s6, 32
	addi	s9, s9, 32
	addi	s2, s2, 128
	addi	t6, t6, 1
	addi	ra, ra, 128
	ld	t0, 40(sp)                      # 8-byte Folded Reload
	addi	t0, t0, 128
	ld	a7, 32(sp)                      # 8-byte Folded Reload
	addi	a7, a7, 128
	ld	a6, 24(sp)                      # 8-byte Folded Reload
	addi	a6, a6, 128
	ld	a0, 48(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 128
	sd	a0, 48(sp)                      # 8-byte Folded Spill
	addi	s10, s10, 128
	addi	s11, s11, 128
	ld	a0, 16(sp)                      # 8-byte Folded Reload
	andi	a0, a0, 1
	addi	s3, s3, 128
	li	s0, 0
	bnez	a0, .LBB0_1
# %bb.18:
	.loc	0 121 1 epilogue_begin          # source.c:121:1
	ld	ra, 168(sp)                     # 8-byte Folded Reload
	ld	s0, 160(sp)                     # 8-byte Folded Reload
	ld	s1, 152(sp)                     # 8-byte Folded Reload
	ld	s2, 144(sp)                     # 8-byte Folded Reload
	ld	s3, 136(sp)                     # 8-byte Folded Reload
	ld	s4, 128(sp)                     # 8-byte Folded Reload
	ld	s5, 120(sp)                     # 8-byte Folded Reload
	ld	s6, 112(sp)                     # 8-byte Folded Reload
	ld	s7, 104(sp)                     # 8-byte Folded Reload
	ld	s8, 96(sp)                      # 8-byte Folded Reload
	ld	s9, 88(sp)                      # 8-byte Folded Reload
	ld	s10, 80(sp)                     # 8-byte Folded Reload
	ld	s11, 72(sp)                     # 8-byte Folded Reload
	fld	fs0, 64(sp)                     # 8-byte Folded Reload
	fld	fs1, 56(sp)                     # 8-byte Folded Reload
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
	addi	sp, sp, 176
	.cfi_def_cfa_offset 0
	ret
.Ltmp2:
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

	.type	Y,@object                       # @Y
	.section	.bss.Y,"aw",@nobits
	.globl	Y
	.p2align	2, 0x0
Y:
	.zero	2097152
	.size	Y, 2097152

	.type	Xnorm,@object                   # @Xnorm
	.section	.bss.Xnorm,"aw",@nobits
	.globl	Xnorm
	.p2align	2, 0x0
Xnorm:
	.zero	2097152
	.size	Xnorm, 2097152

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

	.type	bn_mean,@object                 # @bn_mean
	.section	.bss.bn_mean,"aw",@nobits
	.globl	bn_mean
	.p2align	2, 0x0
bn_mean:
	.zero	256
	.size	bn_mean, 256

	.type	bn_var,@object                  # @bn_var
	.section	.bss.bn_var,"aw",@nobits
	.globl	bn_var
	.p2align	2, 0x0
bn_var:
	.zero	256
	.size	bn_var, 256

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
	.zero	1280
	.size	.L_MergedGlobals, 1280

	.globl	running_var
.set running_var, .L_MergedGlobals
	.size	running_var, 256
	.globl	invstd
.set invstd, .L_MergedGlobals+256
	.size	invstd, 256
	.globl	bn_gamma
.set bn_gamma, .L_MergedGlobals+512
	.size	bn_gamma, 256
	.globl	running_mean
.set running_mean, .L_MergedGlobals+768
	.size	running_mean, 256
	.globl	bn_beta
.set bn_beta, .L_MergedGlobals+1024
	.size	bn_beta, 256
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
	.asciz	"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/vggnet_20261116/validation_rvv/3decdde522ff556f9ed1e755e7abf9db6456938ef03325cb70967874a8653106" # string offset=114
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
