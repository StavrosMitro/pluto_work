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
	.file	0 "/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/vggnet_20261116/validation_rvv/78de3a2ea368c857ad0690cad972aa8c4966e77e57ff990b487a4eba1ef31fac" "source.c" md5 0x4155c6f38d408fbbc7fb12a9d1db2e7e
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
	li	s6, 0
	li	s7, 0
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(DXnorm)
	lui	s3, 32
	lui	a6, 64
	lui	a7, 96
	lui	t0, 128
	lui	t1, 160
	lui	t2, 192
	lui	t3, 224
	li	s5, 8
.Lpcrel_hi1:
	auipc	t5, %pcrel_hi(DY)
.Lpcrel_hi2:
	auipc	t6, %pcrel_hi(Xnorm)
.Lpcrel_hi3:
	auipc	s8, %pcrel_hi(DX)
.Lpcrel_hi4:
	auipc	s9, %pcrel_hi(.L_MergedGlobals)
.Lpcrel_hi5:
	auipc	s11, %pcrel_hi(.LCPI0_0)
	lui	t4, 260096
	lui	s2, 1
	lui	s4, 256
	fmv.w.x	fa4, zero
	addi	a4, a0, %pcrel_lo(.Lpcrel_hi0)
	addiw	ra, s3, 64
	addiw	s1, a6, 64
	addiw	a5, a7, 64
	addiw	a6, t0, 64
	addiw	a1, t1, 64
	addiw	a2, t2, 64
	addiw	a3, t3, 64
	addi	s0, t5, %pcrel_lo(.Lpcrel_hi1)
	addi	a0, t6, %pcrel_lo(.Lpcrel_hi2)
	sd	a0, 112(sp)                     # 8-byte Folded Spill
	addi	s8, s8, %pcrel_lo(.Lpcrel_hi3)
	addi	s10, s9, %pcrel_lo(.Lpcrel_hi4)
	mv	s9, a4
	ld	a0, %pcrel_lo(.Lpcrel_hi5)(s11)
	sd	a0, 8(sp)                       # 8-byte Folded Spill
	fmv.w.x	fa3, t4
	add	ra, ra, a4
	sd	ra, 104(sp)                     # 8-byte Folded Spill
	add	s1, s1, a4
	sd	s1, 96(sp)                      # 8-byte Folded Spill
	add	a5, a5, a4
	sd	a5, 88(sp)                      # 8-byte Folded Spill
	add	a6, a6, a4
	sd	a6, 80(sp)                      # 8-byte Folded Spill
	add	a1, a1, a4
	sd	a1, 72(sp)                      # 8-byte Folded Spill
	add	a2, a2, a4
	sd	a2, 64(sp)                      # 8-byte Folded Spill
	add	a3, a3, a4
	sd	a3, 56(sp)                      # 8-byte Folded Spill
	lui	a0, 290816
	fmv.w.x	fa2, a0
	fsw	fa4, 20(sp)                     # 4-byte Folded Spill
	fsw	fa3, 124(sp)                    # 4-byte Folded Spill
	fsw	fa2, 4(sp)                      # 4-byte Folded Spill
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
	slli	s11, s7, 2
	add	s11, s11, s10
	lw	a0, 0(s11)
	call	__extendsfdf2
.Ltmp1:
	.loc	0 0 33 is_stmt 0                # source.c:0:33
	ld	s1, 8(sp)                       # 8-byte Folded Reload
	.loc	0 55 44                         # source.c:55:44
	mv	a1, s1
	call	__adddf3
.Ltmp2:
	.loc	0 55 33                         # source.c:55:33
	call	__truncdfsf2
.Ltmp3:
	fmv.w.x	fa4, a0
	.loc	0 55 27                         # source.c:55:27
	fsqrt.s	fa5, fa4
	.loc	0 55 25                         # source.c:55:25
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_54
.LBB0_2:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 55 33                         # source.c:55:33
	lw	a0, 4(s11)
	flw	fa4, 124(sp)                    # 4-byte Folded Reload
	.loc	0 55 25                         # source.c:55:25
	fdiv.s	fa5, fa4, fa5
	.loc	0 55 18                         # source.c:55:18
	fsw	fa5, 128(s11)
	.loc	0 55 33                         # source.c:55:33
	call	__extendsfdf2
.Ltmp4:
	.loc	0 55 44                         # source.c:55:44
	mv	a1, s1
	call	__adddf3
.Ltmp5:
	.loc	0 55 33                         # source.c:55:33
	call	__truncdfsf2
.Ltmp6:
	fmv.w.x	fa4, a0
	.loc	0 55 27                         # source.c:55:27
	fsqrt.s	fa5, fa4
	.loc	0 55 25                         # source.c:55:25
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_55
.LBB0_3:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a1, s7, 1
	flw	fa4, 124(sp)                    # 4-byte Folded Reload
	.loc	0 55 25                         # source.c:55:25
	fdiv.s	fa5, fa4, fa5
	.loc	0 55 33                         # source.c:55:33
	lw	a0, 8(s11)
	.loc	0 55 7                          # source.c:55:7
	slli	a1, a1, 2
	add	a1, a1, s10
	.loc	0 55 18                         # source.c:55:18
	fsw	fa5, 128(a1)
	.loc	0 55 33                         # source.c:55:33
	call	__extendsfdf2
.Ltmp7:
	.loc	0 55 44                         # source.c:55:44
	mv	a1, s1
	call	__adddf3
.Ltmp8:
	.loc	0 55 33                         # source.c:55:33
	call	__truncdfsf2
.Ltmp9:
	fmv.w.x	fa4, a0
	.loc	0 55 27                         # source.c:55:27
	fsqrt.s	fa5, fa4
	.loc	0 55 25                         # source.c:55:25
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_56
.LBB0_4:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a1, s7, 2
	flw	fa4, 124(sp)                    # 4-byte Folded Reload
	.loc	0 55 25                         # source.c:55:25
	fdiv.s	fa5, fa4, fa5
	.loc	0 55 33                         # source.c:55:33
	lw	a0, 12(s11)
	.loc	0 55 7                          # source.c:55:7
	slli	a1, a1, 2
	add	a1, a1, s10
	.loc	0 55 18                         # source.c:55:18
	fsw	fa5, 128(a1)
	.loc	0 55 33                         # source.c:55:33
	call	__extendsfdf2
.Ltmp10:
	.loc	0 55 44                         # source.c:55:44
	mv	a1, s1
	call	__adddf3
.Ltmp11:
	.loc	0 55 33                         # source.c:55:33
	call	__truncdfsf2
.Ltmp12:
	fmv.w.x	fa4, a0
	.loc	0 55 27                         # source.c:55:27
	fsqrt.s	fa5, fa4
	.loc	0 55 25                         # source.c:55:25
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_57
.LBB0_5:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a1, s7, 3
	flw	fa4, 124(sp)                    # 4-byte Folded Reload
	.loc	0 55 25                         # source.c:55:25
	fdiv.s	fa5, fa4, fa5
	.loc	0 55 33                         # source.c:55:33
	lw	a0, 16(s11)
	.loc	0 55 7                          # source.c:55:7
	slli	a1, a1, 2
	add	a1, a1, s10
	.loc	0 55 18                         # source.c:55:18
	fsw	fa5, 128(a1)
	.loc	0 55 33                         # source.c:55:33
	call	__extendsfdf2
.Ltmp13:
	.loc	0 55 44                         # source.c:55:44
	mv	a1, s1
	call	__adddf3
.Ltmp14:
	.loc	0 55 33                         # source.c:55:33
	call	__truncdfsf2
.Ltmp15:
	fmv.w.x	fa4, a0
	.loc	0 55 27                         # source.c:55:27
	fsqrt.s	fa5, fa4
	.loc	0 55 25                         # source.c:55:25
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_58
.LBB0_6:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a1, s7, 4
	flw	fa4, 124(sp)                    # 4-byte Folded Reload
	.loc	0 55 25                         # source.c:55:25
	fdiv.s	fa5, fa4, fa5
	.loc	0 55 33                         # source.c:55:33
	lw	a0, 20(s11)
	.loc	0 55 7                          # source.c:55:7
	slli	a1, a1, 2
	add	a1, a1, s10
	.loc	0 55 18                         # source.c:55:18
	fsw	fa5, 128(a1)
	.loc	0 55 33                         # source.c:55:33
	call	__extendsfdf2
.Ltmp16:
	.loc	0 55 44                         # source.c:55:44
	mv	a1, s1
	call	__adddf3
.Ltmp17:
	.loc	0 55 33                         # source.c:55:33
	call	__truncdfsf2
.Ltmp18:
	fmv.w.x	fa4, a0
	.loc	0 55 27                         # source.c:55:27
	fsqrt.s	fa5, fa4
	.loc	0 55 25                         # source.c:55:25
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_59
.LBB0_7:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a1, s7, 5
	flw	fa4, 124(sp)                    # 4-byte Folded Reload
	.loc	0 55 25                         # source.c:55:25
	fdiv.s	fa5, fa4, fa5
	.loc	0 55 33                         # source.c:55:33
	lw	a0, 24(s11)
	.loc	0 55 7                          # source.c:55:7
	slli	a1, a1, 2
	add	a1, a1, s10
	.loc	0 55 18                         # source.c:55:18
	fsw	fa5, 128(a1)
	.loc	0 55 33                         # source.c:55:33
	call	__extendsfdf2
.Ltmp19:
	.loc	0 55 44                         # source.c:55:44
	mv	a1, s1
	call	__adddf3
.Ltmp20:
	.loc	0 55 33                         # source.c:55:33
	call	__truncdfsf2
.Ltmp21:
	fmv.w.x	fa4, a0
	.loc	0 55 27                         # source.c:55:27
	fsqrt.s	fa5, fa4
	.loc	0 55 25                         # source.c:55:25
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_60
.LBB0_8:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 25                          # source.c:0:25
	sd	s8, 24(sp)                      # 8-byte Folded Spill
	addi	a1, s7, 6
	flw	fa4, 124(sp)                    # 4-byte Folded Reload
	.loc	0 55 25                         # source.c:55:25
	fdiv.s	fa5, fa4, fa5
	.loc	0 55 33                         # source.c:55:33
	lw	a0, 28(s11)
	.loc	0 55 7                          # source.c:55:7
	slli	a1, a1, 2
	add	a1, a1, s10
	.loc	0 55 18                         # source.c:55:18
	fsw	fa5, 128(a1)
	.loc	0 55 33                         # source.c:55:33
	call	__extendsfdf2
.Ltmp22:
	.loc	0 55 44                         # source.c:55:44
	mv	a1, s1
	call	__adddf3
.Ltmp23:
	.loc	0 55 33                         # source.c:55:33
	call	__truncdfsf2
.Ltmp24:
	fmv.w.x	fa4, a0
	.loc	0 55 27                         # source.c:55:27
	fsqrt.s	fa5, fa4
	.loc	0 55 25                         # source.c:55:25
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_61
.LBB0_9:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 25                          # source.c:0:25
	li	t2, 0
	li	a6, 0
	slli	a7, s6, 3
	addi	a0, s7, 7
	flw	fa3, 124(sp)                    # 4-byte Folded Reload
	.loc	0 55 25                         # source.c:55:25
	fdiv.s	fa5, fa3, fa5
	.loc	0 55 7                          # source.c:55:7
	slli	a0, a0, 2
	add	a0, a0, s10
	.loc	0 55 18                         # source.c:55:18
	fsw	fa5, 128(a0)
	li	t6, 8
	mv	t0, s9
	sd	s0, 32(sp)                      # 8-byte Folded Spill
	mv	t1, s0
	li	s8, 4
	flw	fa4, 20(sp)                     # 4-byte Folded Reload
	flw	fa2, 4(sp)                      # 4-byte Folded Reload
.LBB0_10:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_11 Depth 3
                                        #         Child Loop BB0_12 Depth 4
                                        #           Child Loop BB0_13 Depth 5
	.loc	0 0 18                          # source.c:0:18
	mv	t3, t0
	mv	t4, t1
	mv	t5, s7
.LBB0_11:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_12 Depth 4
                                        #           Child Loop BB0_13 Depth 5
	slli	s0, t5, 2
	add	s0, s0, s10
	mv	a2, t3
	mv	a1, t4
	mv	a0, t2
.LBB0_12:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_13 Depth 5
	li	s1, 32
	mv	a4, a2
	mv	a5, a1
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
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	.loc	0 76 69                         # source.c:76:69
	flw	fa5, 256(s0)
	.loc	0 75 21                         # source.c:75:21
	addi	a3, a5, 64
	.loc	0 76 21                         # source.c:76:21
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 77 21                         # source.c:77:21
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 78 21                         # source.c:78:21
	#APP
	vse32.v	v3, (a4)
	#NO_APP
	.loc	0 75 21                         # source.c:75:21
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 76 69                         # source.c:76:69
	flw	fa5, 256(s0)
	.loc	0 76 21 is_stmt 0               # source.c:76:21
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 77 21 is_stmt 1               # source.c:77:21
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 78 21                         # source.c:78:21
	addi	a3, a4, 64
	#APP
	vse32.v	v3, (a3)
	#NO_APP
	.loc	0 64 27                         # source.c:64:27
	addi	a5, a5, 128
	addi	s1, s1, -1
	addi	a4, a4, 128
	.loc	0 64 11 is_stmt 0               # source.c:64:11
	bnez	s1, .LBB0_13
# %bb.14:                               #   in Loop: Header=BB0_12 Depth=4
	.loc	0 62 51 is_stmt 1               # source.c:62:51
	addi	a0, a0, 1
	.loc	0 62 9 is_stmt 0                # source.c:62:9
	add	a1, a1, s3
	add	a2, a2, s3
	bne	a0, t6, .LBB0_12
# %bb.15:                               #   in Loop: Header=BB0_11 Depth=3
	.loc	0 60 49 is_stmt 1               # source.c:60:49
	addi	t5, t5, 1
	.loc	0 60 7 is_stmt 0                # source.c:60:7
	add	t4, t4, s2
	add	t3, t3, s2
	bne	t5, s5, .LBB0_11
# %bb.16:                               #   in Loop: Header=BB0_10 Depth=2
	.loc	0 58 29 is_stmt 1               # source.c:58:29
	addiw	a6, a6, 1
	.loc	0 58 5 is_stmt 0                # source.c:58:5
	addi	t2, t2, 8
	addi	t6, t6, 8
	add	t1, t1, s4
	add	t0, t0, s4
	bne	a6, s8, .LBB0_10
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
	vfmv.v.f	v1, fa4
	#NO_APP
	.loc	0 110 51                        # source.c:110:51
	add	a7, a7, s10
	addi	a0, a7, 384
	.loc	0 110 9 is_stmt 0               # source.c:110:9
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	li	a3, 8
	ld	t0, 112(sp)                     # 8-byte Folded Reload
	mv	t1, s9
.LBB0_18:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_19 Depth 3
                                        #         Child Loop BB0_20 Depth 4
                                        #           Child Loop BB0_21 Depth 5
	.loc	0 0 9                           # source.c:0:9
	mv	t4, t0
	mv	t5, t1
	mv	t6, s7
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
	add	t3, t3, s10
	flw	fa5, 384(t3)
	.loc	0 120 11 is_stmt 0              # source.c:120:11
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	mv	s1, t4
	mv	a2, t5
	mv	a0, t2
.LBB0_20:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_18 Depth=2
                                        #       Parent Loop BB0_19 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_21 Depth 5
	.loc	0 0 11                          # source.c:0:11
	li	s0, 32
	mv	a4, s1
	mv	a5, a2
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
	addi	a1, a5, 64
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	.loc	0 135 23                        # source.c:135:23
	#APP
	vle32.v	v2, (a4)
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
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 135 23                        # source.c:135:23
	addi	a1, a4, 64
	#APP
	vle32.v	v2, (a1)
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
	addi	a5, a5, 128
	addi	s0, s0, -1
	addi	a4, a4, 128
	.loc	0 123 13 is_stmt 0              # source.c:123:13
	bnez	s0, .LBB0_21
# %bb.22:                               #   in Loop: Header=BB0_20 Depth=4
	.loc	0 121 53 is_stmt 1              # source.c:121:53
	addi	a0, a0, 1
	.loc	0 121 11 is_stmt 0              # source.c:121:11
	add	a2, a2, s3
	add	s1, s1, s3
	bne	a0, a3, .LBB0_20
# %bb.23:                               #   in Loop: Header=BB0_19 Depth=3
	.loc	0 159 11 is_stmt 1              # source.c:159:11
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	.loc	0 116 49                        # source.c:116:49
	addi	t6, t6, 1
	.loc	0 116 7 is_stmt 0               # source.c:116:7
	add	t5, t5, s2
	.loc	0 159 11 is_stmt 1              # source.c:159:11
	fsw	fa5, 384(t3)
	.loc	0 116 7                         # source.c:116:7
	add	t4, t4, s2
	bne	t6, s5, .LBB0_19
# %bb.24:                               #   in Loop: Header=BB0_18 Depth=2
	.loc	0 114 29                        # source.c:114:29
	addiw	a6, a6, 1
	.loc	0 114 5 is_stmt 0               # source.c:114:5
	addi	t2, t2, 8
	addi	a3, a3, 8
	add	t1, t1, s4
	add	t0, t0, s4
	bne	a6, s8, .LBB0_18
# %bb.25:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 5                           # source.c:0:5
	sd	s7, 128(sp)                     # 8-byte Folded Spill
	sd	s6, 40(sp)                      # 8-byte Folded Spill
	li	a6, 0
	.loc	0 168 7 is_stmt 1               # source.c:168:7
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	.loc	0 170 9                         # source.c:170:9
	#APP
	vfmv.v.f	v1, fa4
	#NO_APP
	.loc	0 171 51                        # source.c:171:51
	addi	a0, a7, 512
	.loc	0 171 9 is_stmt 0               # source.c:171:9
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	ld	a7, 56(sp)                      # 8-byte Folded Reload
	ld	t0, 64(sp)                      # 8-byte Folded Reload
	ld	s6, 72(sp)                      # 8-byte Folded Reload
	ld	t2, 80(sp)                      # 8-byte Folded Reload
	ld	t3, 88(sp)                      # 8-byte Folded Reload
	ld	t4, 96(sp)                      # 8-byte Folded Reload
	ld	t5, 104(sp)                     # 8-byte Folded Reload
	sd	s9, 48(sp)                      # 8-byte Folded Spill
	mv	s8, s9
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
	mv	s11, a7
	mv	ra, t0
	mv	t1, s6
	mv	a5, t2
	mv	a0, t3
	mv	a1, t4
	mv	a2, t5
	mv	t6, s8
	ld	a3, 128(sp)                     # 8-byte Folded Reload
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
	slli	s9, a3, 2
	add	s9, s9, s10
	flw	fa5, 512(s9)
	.loc	0 181 11 is_stmt 0              # source.c:181:11
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	li	s0, 32
	mv	s1, t6
.LBB0_28:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_26 Depth=2
                                        #       Parent Loop BB0_27 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 190 21 is_stmt 1              # source.c:190:21
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 195 23                        # source.c:195:23
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	.loc	0 196 23                        # source.c:196:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 195 23                        # source.c:195:23
	addi	s7, s1, 64
	#APP
	vle32.v	v1, (s7)
	#NO_APP
	.loc	0 196 23                        # source.c:196:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 184 29                        # source.c:184:29
	addi	s0, s0, -1
	addi	s1, s1, 128
	.loc	0 184 13 is_stmt 0              # source.c:184:13
	bnez	s0, .LBB0_28
# %bb.29:                               #   in Loop: Header=BB0_27 Depth=3
	.loc	0 0 13                          # source.c:0:13
	li	s0, 32
	mv	s1, a2
.LBB0_30:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_26 Depth=2
                                        #       Parent Loop BB0_27 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 190 21 is_stmt 1              # source.c:190:21
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 195 23                        # source.c:195:23
	addi	a4, s1, -64
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 196 23                        # source.c:196:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 195 23                        # source.c:195:23
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	.loc	0 196 23                        # source.c:196:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 184 29                        # source.c:184:29
	addi	s0, s0, -1
	addi	s1, s1, 128
	.loc	0 184 13 is_stmt 0              # source.c:184:13
	bnez	s0, .LBB0_30
# %bb.31:                               #   in Loop: Header=BB0_27 Depth=3
	.loc	0 0 13                          # source.c:0:13
	li	s0, 32
	mv	s1, a1
.LBB0_32:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_26 Depth=2
                                        #       Parent Loop BB0_27 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 190 21 is_stmt 1              # source.c:190:21
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 195 23                        # source.c:195:23
	addi	a4, s1, -64
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 196 23                        # source.c:196:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 195 23                        # source.c:195:23
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	.loc	0 196 23                        # source.c:196:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 184 29                        # source.c:184:29
	addi	s0, s0, -1
	addi	s1, s1, 128
	.loc	0 184 13 is_stmt 0              # source.c:184:13
	bnez	s0, .LBB0_32
# %bb.33:                               #   in Loop: Header=BB0_27 Depth=3
	.loc	0 0 13                          # source.c:0:13
	li	s0, 32
	mv	s1, a0
.LBB0_34:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_26 Depth=2
                                        #       Parent Loop BB0_27 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 190 21 is_stmt 1              # source.c:190:21
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 195 23                        # source.c:195:23
	addi	a4, s1, -64
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 196 23                        # source.c:196:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 195 23                        # source.c:195:23
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	.loc	0 196 23                        # source.c:196:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 184 29                        # source.c:184:29
	addi	s0, s0, -1
	addi	s1, s1, 128
	.loc	0 184 13 is_stmt 0              # source.c:184:13
	bnez	s0, .LBB0_34
# %bb.35:                               #   in Loop: Header=BB0_27 Depth=3
	.loc	0 0 13                          # source.c:0:13
	li	s0, 32
	mv	s1, a5
.LBB0_36:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_26 Depth=2
                                        #       Parent Loop BB0_27 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 190 21 is_stmt 1              # source.c:190:21
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 195 23                        # source.c:195:23
	addi	a4, s1, -64
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 196 23                        # source.c:196:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 195 23                        # source.c:195:23
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	.loc	0 196 23                        # source.c:196:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 184 29                        # source.c:184:29
	addi	s0, s0, -1
	addi	s1, s1, 128
	.loc	0 184 13 is_stmt 0              # source.c:184:13
	bnez	s0, .LBB0_36
# %bb.37:                               #   in Loop: Header=BB0_27 Depth=3
	.loc	0 0 13                          # source.c:0:13
	li	s0, 32
	mv	s1, t1
.LBB0_38:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_26 Depth=2
                                        #       Parent Loop BB0_27 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 190 21 is_stmt 1              # source.c:190:21
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 195 23                        # source.c:195:23
	addi	a4, s1, -64
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 196 23                        # source.c:196:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 195 23                        # source.c:195:23
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	.loc	0 196 23                        # source.c:196:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 184 29                        # source.c:184:29
	addi	s0, s0, -1
	addi	s1, s1, 128
	.loc	0 184 13 is_stmt 0              # source.c:184:13
	bnez	s0, .LBB0_38
# %bb.39:                               #   in Loop: Header=BB0_27 Depth=3
	.loc	0 0 13                          # source.c:0:13
	li	s0, 32
	mv	s1, ra
.LBB0_40:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_26 Depth=2
                                        #       Parent Loop BB0_27 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 190 21 is_stmt 1              # source.c:190:21
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 195 23                        # source.c:195:23
	addi	a4, s1, -64
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 196 23                        # source.c:196:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 195 23                        # source.c:195:23
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	.loc	0 196 23                        # source.c:196:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 184 29                        # source.c:184:29
	addi	s0, s0, -1
	addi	s1, s1, 128
	.loc	0 184 13 is_stmt 0              # source.c:184:13
	bnez	s0, .LBB0_40
# %bb.41:                               #   in Loop: Header=BB0_27 Depth=3
	.loc	0 0 13                          # source.c:0:13
	li	s0, 32
	mv	s1, s11
.LBB0_42:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_26 Depth=2
                                        #       Parent Loop BB0_27 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 190 21 is_stmt 1              # source.c:190:21
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 195 23                        # source.c:195:23
	addi	a4, s1, -64
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 196 23                        # source.c:196:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 195 23                        # source.c:195:23
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	.loc	0 196 23                        # source.c:196:23
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 184 29                        # source.c:184:29
	addi	s0, s0, -1
	addi	s1, s1, 128
	.loc	0 184 13 is_stmt 0              # source.c:184:13
	bnez	s0, .LBB0_42
# %bb.43:                               #   in Loop: Header=BB0_27 Depth=3
	.loc	0 216 11 is_stmt 1              # source.c:216:11
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	.loc	0 177 49                        # source.c:177:49
	addi	a3, a3, 1
	.loc	0 177 7 is_stmt 0               # source.c:177:7
	add	t6, t6, s2
	add	a2, a2, s2
	add	a1, a1, s2
	add	a0, a0, s2
	add	a5, a5, s2
	add	t1, t1, s2
	add	ra, ra, s2
	.loc	0 216 11 is_stmt 1              # source.c:216:11
	fsw	fa5, 512(s9)
	.loc	0 177 7                         # source.c:177:7
	add	s11, s11, s2
	bne	a3, s5, .LBB0_27
# %bb.44:                               #   in Loop: Header=BB0_26 Depth=2
	.loc	0 175 29                        # source.c:175:29
	addiw	a6, a6, 1
	.loc	0 175 5 is_stmt 0               # source.c:175:5
	add	s8, s8, s4
	add	t5, t5, s4
	add	t4, t4, s4
	add	t3, t3, s4
	add	t2, t2, s4
	add	s6, s6, s4
	add	t0, t0, s4
	add	a7, a7, s4
	li	ra, 4
	bne	a6, ra, .LBB0_26
# %bb.45:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 5                           # source.c:0:5
	li	t2, 0
	li	a6, 0
	li	s9, 8
	ld	s8, 24(sp)                      # 8-byte Folded Reload
	mv	a7, s8
	ld	t0, 112(sp)                     # 8-byte Folded Reload
	ld	t1, 48(sp)                      # 8-byte Folded Reload
	ld	s7, 128(sp)                     # 8-byte Folded Reload
.LBB0_46:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_47 Depth 3
                                        #         Child Loop BB0_48 Depth 4
                                        #           Child Loop BB0_49 Depth 5
	mv	t3, a7
	mv	t4, t0
	mv	t5, t1
	mv	t6, s7
.LBB0_47:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_46 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_48 Depth 4
                                        #           Child Loop BB0_49 Depth 5
	slli	s1, t6, 2
	add	s1, s1, s10
	mv	s11, t3
	mv	s6, t4
	mv	s0, t5
	mv	a0, t2
.LBB0_48:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_46 Depth=2
                                        #       Parent Loop BB0_47 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_49 Depth 5
	li	a1, 32
	mv	a3, s11
	mv	a4, s6
	mv	a5, s0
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
	flw	fa5, 128(s1)
	.loc	0 239 21 is_stmt 0              # source.c:239:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 240 21 is_stmt 1              # source.c:240:21
	#APP
	vle32.v	v2, (a5)
	#NO_APP
	.loc	0 241 69                        # source.c:241:69
	flw	fa5, 512(s1)
	.loc	0 241 21 is_stmt 0              # source.c:241:21
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	.loc	0 242 21 is_stmt 1              # source.c:242:21
	#APP
	vle32.v	v4, (a4)
	#NO_APP
	.loc	0 243 69                        # source.c:243:69
	flw	fa5, 384(s1)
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
	vfmv.v.f	v3, fa2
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
	vse32.v	v2, (a3)
	#NO_APP
	.loc	0 239 69                        # source.c:239:69
	flw	fa5, 128(s1)
	.loc	0 240 21                        # source.c:240:21
	addi	a2, a5, 64
	.loc	0 239 21                        # source.c:239:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 240 21                        # source.c:240:21
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	.loc	0 241 69                        # source.c:241:69
	flw	fa5, 512(s1)
	.loc	0 242 21                        # source.c:242:21
	addi	a2, a4, 64
	.loc	0 241 21                        # source.c:241:21
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	.loc	0 242 21                        # source.c:242:21
	#APP
	vle32.v	v4, (a2)
	#NO_APP
	.loc	0 243 69                        # source.c:243:69
	flw	fa5, 384(s1)
	.loc	0 250 21                        # source.c:250:21
	addi	a2, a3, 64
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
	vfmv.v.f	v3, fa2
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
	vse32.v	v2, (a2)
	#NO_APP
	.loc	0 228 27                        # source.c:228:27
	addi	a5, a5, 128
	addi	a4, a4, 128
	addi	a1, a1, -1
	addi	a3, a3, 128
	.loc	0 228 11 is_stmt 0              # source.c:228:11
	bnez	a1, .LBB0_49
# %bb.50:                               #   in Loop: Header=BB0_48 Depth=4
	.loc	0 226 51 is_stmt 1              # source.c:226:51
	addi	a0, a0, 1
	.loc	0 226 9 is_stmt 0               # source.c:226:9
	add	s0, s0, s3
	add	s6, s6, s3
	add	s11, s11, s3
	bne	a0, s9, .LBB0_48
# %bb.51:                               #   in Loop: Header=BB0_47 Depth=3
	.loc	0 224 49 is_stmt 1              # source.c:224:49
	addi	t6, t6, 1
	.loc	0 224 7 is_stmt 0               # source.c:224:7
	add	t5, t5, s2
	add	t4, t4, s2
	add	t3, t3, s2
	bne	t6, s5, .LBB0_47
# %bb.52:                               #   in Loop: Header=BB0_46 Depth=2
	.loc	0 222 29 is_stmt 1              # source.c:222:29
	addiw	a6, a6, 1
	.loc	0 222 5 is_stmt 0               # source.c:222:5
	addi	t2, t2, 8
	addi	s9, s9, 8
	add	t1, t1, s4
	add	t0, t0, s4
	add	a7, a7, s4
	bne	a6, ra, .LBB0_46
# %bb.53:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 5                           # source.c:0:5
	ld	s6, 40(sp)                      # 8-byte Folded Reload
	.loc	0 51 27 is_stmt 1               # source.c:51:27
	addi	s6, s6, 1
	.loc	0 51 3 is_stmt 0                # source.c:51:3
	addi	s7, s7, 8
	addi	s5, s5, 8
	ld	s0, 32(sp)                      # 8-byte Folded Reload
	lui	a1, 8
	add	s0, s0, a1
	ld	s9, 48(sp)                      # 8-byte Folded Reload
	add	s9, s9, a1
	ld	a0, 112(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 112(sp)                     # 8-byte Folded Spill
	ld	a0, 104(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 104(sp)                     # 8-byte Folded Spill
	ld	a0, 96(sp)                      # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 96(sp)                      # 8-byte Folded Spill
	ld	a0, 88(sp)                      # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 88(sp)                      # 8-byte Folded Spill
	ld	a0, 80(sp)                      # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 80(sp)                      # 8-byte Folded Spill
	ld	a0, 72(sp)                      # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 72(sp)                      # 8-byte Folded Spill
	ld	a0, 64(sp)                      # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 64(sp)                      # 8-byte Folded Spill
	ld	a0, 56(sp)                      # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 56(sp)                      # 8-byte Folded Spill
	add	s8, s8, a1
	bne	s6, ra, .LBB0_1
	j	.LBB0_62
.LBB0_54:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 55 25 is_stmt 1               # source.c:55:25
	fmv.x.w	a0, fa4
	call	sqrtf
.Ltmp25:
	fmv.w.x	fa5, a0
	j	.LBB0_2
.LBB0_55:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
.Ltmp26:
	fmv.w.x	fa5, a0
	j	.LBB0_3
.LBB0_56:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
.Ltmp27:
	fmv.w.x	fa5, a0
	j	.LBB0_4
.LBB0_57:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
.Ltmp28:
	fmv.w.x	fa5, a0
	j	.LBB0_5
.LBB0_58:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
.Ltmp29:
	fmv.w.x	fa5, a0
	j	.LBB0_6
.LBB0_59:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
.Ltmp30:
	fmv.w.x	fa5, a0
	j	.LBB0_7
.LBB0_60:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
.Ltmp31:
	fmv.w.x	fa5, a0
	j	.LBB0_8
.LBB0_61:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
.Ltmp32:
	fmv.w.x	fa5, a0
	j	.LBB0_9
.LBB0_62:
	.loc	0 286 1 epilogue_begin          # source.c:286:1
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
	addi	sp, sp, 240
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
	.asciz	"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/vggnet_20261116/validation_rvv/78de3a2ea368c857ad0690cad972aa8c4966e77e57ff990b487a4eba1ef31fac" # string offset=114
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
