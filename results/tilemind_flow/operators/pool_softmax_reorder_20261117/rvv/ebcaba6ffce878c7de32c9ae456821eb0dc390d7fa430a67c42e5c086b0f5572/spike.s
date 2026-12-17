	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"source.c"
	.section	.text.kernel,"ax",@progbits
	.globl	kernel                          # -- Begin function kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
.Lfunc_begin0:
	.file	0 "/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/pool_softmax_reorder_20261117/validation_rvv/ebcaba6ffce878c7de32c9ae456821eb0dc390d7fa430a67c42e5c086b0f5572" "source.c" md5 0x58a619def0a905ea24a80d5c8a315187
	.loc	0 13 0                          # source.c:13:0
	.cfi_sections .debug_frame
	.cfi_startproc
# %bb.0:
	addi	sp, sp, -256
	.cfi_def_cfa_offset 256
	sd	ra, 248(sp)                     # 8-byte Folded Spill
	sd	s0, 240(sp)                     # 8-byte Folded Spill
	sd	s1, 232(sp)                     # 8-byte Folded Spill
	sd	s2, 224(sp)                     # 8-byte Folded Spill
	sd	s3, 216(sp)                     # 8-byte Folded Spill
	sd	s4, 208(sp)                     # 8-byte Folded Spill
	sd	s5, 200(sp)                     # 8-byte Folded Spill
	sd	s6, 192(sp)                     # 8-byte Folded Spill
	sd	s7, 184(sp)                     # 8-byte Folded Spill
	sd	s8, 176(sp)                     # 8-byte Folded Spill
	sd	s9, 168(sp)                     # 8-byte Folded Spill
	sd	s10, 160(sp)                    # 8-byte Folded Spill
	sd	s11, 152(sp)                    # 8-byte Folded Spill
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
	li	s2, 0
	.loc	0 13 0 prologue_end             # source.c:13:0
	sd	zero, 96(sp)                    # 8-byte Folded Spill
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(I)
	lui	a1, 1
	li	a4, 17
	li	a2, 1
	li	s4, 4
.Lpcrel_hi1:
	auipc	a6, %pcrel_hi(Y)
	lui	a3, 2
	addi	s5, a0, %pcrel_lo(.Lpcrel_hi0)
	slli	t1, a4, 8
	addiw	a0, a1, 320
	addiw	s1, a1, 384
	addiw	s0, a1, 448
	addiw	a5, a1, 64
	addiw	a7, a1, 128
	addiw	t0, a1, 192
	addi	a4, a6, %pcrel_lo(.Lpcrel_hi1)
	add	s9, s5, a1
	add	t1, t1, s5
	add	t2, s5, a0
	add	s3, s5, s1
	add	t6, s5, s0
	add	a5, a5, s5
	add	s0, s5, a7
	add	ra, s5, t0
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
	sd	a2, 72(sp)                      # 8-byte Folded Spill
	li	a2, 0
	sd	a4, 64(sp)                      # 8-byte Folded Spill
	sd	ra, 0(sp)                       # 8-byte Folded Spill
	sd	s0, 8(sp)                       # 8-byte Folded Spill
	sd	a5, 16(sp)                      # 8-byte Folded Spill
	sd	s9, 56(sp)                      # 8-byte Folded Spill
	sd	t6, 24(sp)                      # 8-byte Folded Spill
	sd	s3, 32(sp)                      # 8-byte Folded Spill
	sd	s5, 80(sp)                      # 8-byte Folded Spill
	sd	t2, 40(sp)                      # 8-byte Folded Spill
	sd	t1, 48(sp)                      # 8-byte Folded Spill
	mv	t0, t1
	sd	s2, 88(sp)                      # 8-byte Folded Spill
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
	sd	a2, 144(sp)                     # 8-byte Folded Spill
	sd	a4, 136(sp)                     # 8-byte Folded Spill
	mv	t1, a4
	sd	ra, 128(sp)                     # 8-byte Folded Spill
	sd	s0, 120(sp)                     # 8-byte Folded Spill
	sd	a5, 112(sp)                     # 8-byte Folded Spill
	mv	a0, a5
	sd	s9, 104(sp)                     # 8-byte Folded Spill
	mv	s1, t6
	mv	a5, s3
	mv	t5, s5
	mv	t4, t2
	mv	t3, t0
	mv	s6, s2
	ld	s8, 96(sp)                      # 8-byte Folded Reload
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_4 Depth 4
	li	s7, 0
.Lpcrel_hi2:
.Ltmp0:
	.loc	0 31 11                         # source.c:31:11
	auipc	a4, %pcrel_hi(I)
	addi	a6, a4, %pcrel_lo(.Lpcrel_hi2)
	add	a7, a6, s6
	li	s10, 8
	mv	s11, t1
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 39 19                         # source.c:39:19
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 44 21                         # source.c:44:21
	add	a4, t5, s7
	.loc	0 47 21                         # source.c:47:21
	add	a1, s9, s7
	.loc	0 50 21                         # source.c:50:21
	add	a6, a7, s7
	.loc	0 44 21                         # source.c:44:21
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 45 21                         # source.c:45:21
	#APP
	vmflt.vv	v31, v1, v1
	#NO_APP
	.loc	0 46 21                         # source.c:46:21
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v1, v0
	#NO_APP
	.loc	0 47 21                         # source.c:47:21
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 50 21                         # source.c:50:21
	addi	a1, a6, 256
	.loc	0 48 21                         # source.c:48:21
	#APP
	vmflt.vv	v31, v1, v2
	#NO_APP
	.loc	0 49 21                         # source.c:49:21
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v1, v2, v0
	#NO_APP
	.loc	0 50 21                         # source.c:50:21
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 53 21                         # source.c:53:21
	add	a1, t3, s7
	.loc	0 51 21                         # source.c:51:21
	#APP
	vmflt.vv	v31, v1, v3
	#NO_APP
	.loc	0 52 21                         # source.c:52:21
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v3, v0
	#NO_APP
	.loc	0 53 21                         # source.c:53:21
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 44 21                         # source.c:44:21
	addi	a1, a4, 64
	.loc	0 54 21                         # source.c:54:21
	#APP
	vmflt.vv	v31, v1, v2
	#NO_APP
	.loc	0 55 21                         # source.c:55:21
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v1, v2, v0
	#NO_APP
	.loc	0 56 21                         # source.c:56:21
	#APP
	vse32.v	v3, (s11)
	#NO_APP
	.loc	0 44 21                         # source.c:44:21
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 47 21                         # source.c:47:21
	add	a1, a0, s7
	.loc	0 45 21                         # source.c:45:21
	#APP
	vmflt.vv	v31, v1, v1
	#NO_APP
	.loc	0 46 21                         # source.c:46:21
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v1, v0
	#NO_APP
	.loc	0 47 21                         # source.c:47:21
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 53 21                         # source.c:53:21
	add	a1, t4, s7
	.loc	0 50 21                         # source.c:50:21
	addi	a2, a6, 320
	.loc	0 48 21                         # source.c:48:21
	#APP
	vmflt.vv	v31, v1, v2
	#NO_APP
	.loc	0 49 21                         # source.c:49:21
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v1, v2, v0
	#NO_APP
	.loc	0 50 21                         # source.c:50:21
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 56 21                         # source.c:56:21
	addi	a2, s11, 64
	.loc	0 51 21                         # source.c:51:21
	#APP
	vmflt.vv	v31, v1, v3
	#NO_APP
	.loc	0 52 21                         # source.c:52:21
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v3, v0
	#NO_APP
	.loc	0 53 21                         # source.c:53:21
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 47 21                         # source.c:47:21
	add	a1, s0, s7
	.loc	0 54 21                         # source.c:54:21
	#APP
	vmflt.vv	v31, v1, v2
	#NO_APP
	.loc	0 55 21                         # source.c:55:21
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v1, v2, v0
	#NO_APP
	.loc	0 56 21                         # source.c:56:21
	#APP
	vse32.v	v3, (a2)
	#NO_APP
	.loc	0 44 21                         # source.c:44:21
	addi	a2, a4, 128
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 53 21                         # source.c:53:21
	add	a2, a5, s7
	.loc	0 45 21                         # source.c:45:21
	#APP
	vmflt.vv	v31, v1, v1
	#NO_APP
	.loc	0 46 21                         # source.c:46:21
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v1, v0
	#NO_APP
	.loc	0 47 21                         # source.c:47:21
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 50 21                         # source.c:50:21
	addi	a1, a4, 384
	.loc	0 48 21                         # source.c:48:21
	#APP
	vmflt.vv	v31, v1, v2
	#NO_APP
	.loc	0 49 21                         # source.c:49:21
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v1, v2, v0
	#NO_APP
	.loc	0 50 21                         # source.c:50:21
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 56 21                         # source.c:56:21
	addi	a1, s11, 128
	.loc	0 51 21                         # source.c:51:21
	#APP
	vmflt.vv	v31, v1, v3
	#NO_APP
	.loc	0 52 21                         # source.c:52:21
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v3, v0
	#NO_APP
	.loc	0 53 21                         # source.c:53:21
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 47 21                         # source.c:47:21
	add	a2, ra, s7
	.loc	0 54 21                         # source.c:54:21
	#APP
	vmflt.vv	v31, v1, v2
	#NO_APP
	.loc	0 55 21                         # source.c:55:21
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v1, v2, v0
	#NO_APP
	.loc	0 56 21                         # source.c:56:21
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	.loc	0 44 21                         # source.c:44:21
	addi	a1, a4, 192
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 53 21                         # source.c:53:21
	add	a1, s1, s7
	.loc	0 50 21                         # source.c:50:21
	addi	a4, a4, 448
	.loc	0 45 21                         # source.c:45:21
	#APP
	vmflt.vv	v31, v1, v1
	#NO_APP
	.loc	0 46 21                         # source.c:46:21
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v1, v0
	#NO_APP
	.loc	0 47 21                         # source.c:47:21
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 48 21                         # source.c:48:21
	#APP
	vmflt.vv	v31, v1, v2
	#NO_APP
	.loc	0 49 21                         # source.c:49:21
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v1, v2, v0
	#NO_APP
	.loc	0 50 21                         # source.c:50:21
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 51 21                         # source.c:51:21
	#APP
	vmflt.vv	v31, v1, v3
	#NO_APP
	.loc	0 52 21                         # source.c:52:21
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v3, v0
	#NO_APP
	.loc	0 53 21                         # source.c:53:21
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 54 21                         # source.c:54:21
	#APP
	vmflt.vv	v31, v1, v2
	#NO_APP
	.loc	0 55 21                         # source.c:55:21
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v1, v2, v0
	#NO_APP
	.loc	0 56 21                         # source.c:56:21
	addi	a1, s11, 192
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	.loc	0 31 27                         # source.c:31:27
	addi	s7, s7, 512
	addi	s10, s10, -1
	addi	s11, s11, 256
	.loc	0 31 11 is_stmt 0               # source.c:31:11
	bnez	s10, .LBB0_4
# %bb.5:                                #   in Loop: Header=BB0_3 Depth=3
	.loc	0 29 51 is_stmt 1               # source.c:29:51
	addi	s8, s8, 1
	.loc	0 29 9 is_stmt 0                # source.c:29:9
	add	s6, s6, a3
	add	t3, t3, a3
	add	t4, t4, a3
	add	t5, t5, a3
	add	a5, a5, a3
	add	s1, s1, a3
	add	s9, s9, a3
	add	a0, a0, a3
	add	s0, s0, a3
	add	ra, ra, a3
	addi	t1, t1, 2047
	addi	t1, t1, 1
	bne	s8, s4, .LBB0_3
# %bb.6:                                #   in Loop: Header=BB0_2 Depth=2
	.loc	0 0 9                           # source.c:0:9
	ld	a2, 144(sp)                     # 8-byte Folded Reload
	.loc	0 27 32 is_stmt 1               # source.c:27:32
	addi	a2, a2, 1
	lui	a0, 16
	.loc	0 27 7 is_stmt 0                # source.c:27:7
	add	s2, s2, a0
	add	t0, t0, a0
	add	t2, t2, a0
	add	s5, s5, a0
	add	s3, s3, a0
	add	t6, t6, a0
	ld	s9, 104(sp)                     # 8-byte Folded Reload
	add	s9, s9, a0
	ld	a5, 112(sp)                     # 8-byte Folded Reload
	add	a5, a5, a0
	ld	s0, 120(sp)                     # 8-byte Folded Reload
	add	s0, s0, a0
	ld	ra, 128(sp)                     # 8-byte Folded Reload
	add	ra, ra, a0
	lui	a0, 4
	ld	a4, 136(sp)                     # 8-byte Folded Reload
	add	a4, a4, a0
	li	a0, 32
	bne	a2, a0, .LBB0_2
# %bb.7:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 7                           # source.c:0:7
	ld	a0, 96(sp)                      # 8-byte Folded Reload
	.loc	0 25 5 is_stmt 1                # source.c:25:5
	addi	a0, a0, 4
	sd	a0, 96(sp)                      # 8-byte Folded Spill
	addi	s4, s4, 4
	ld	s2, 88(sp)                      # 8-byte Folded Reload
	lui	a0, 8
	add	s2, s2, a0
	ld	t1, 48(sp)                      # 8-byte Folded Reload
	add	t1, t1, a0
	ld	t2, 40(sp)                      # 8-byte Folded Reload
	add	t2, t2, a0
	ld	s5, 80(sp)                      # 8-byte Folded Reload
	add	s5, s5, a0
	ld	s3, 32(sp)                      # 8-byte Folded Reload
	add	s3, s3, a0
	ld	t6, 24(sp)                      # 8-byte Folded Reload
	add	t6, t6, a0
	ld	s9, 56(sp)                      # 8-byte Folded Reload
	add	s9, s9, a0
	ld	a5, 16(sp)                      # 8-byte Folded Reload
	add	a5, a5, a0
	ld	s0, 8(sp)                       # 8-byte Folded Reload
	add	s0, s0, a0
	ld	ra, 0(sp)                       # 8-byte Folded Reload
	add	ra, ra, a0
	ld	a0, 72(sp)                      # 8-byte Folded Reload
	andi	a0, a0, 1
	ld	a4, 64(sp)                      # 8-byte Folded Reload
	add	a4, a4, a3
	li	a2, 0
	bnez	a0, .LBB0_1
# %bb.8:
	.loc	0 92 1 epilogue_begin           # source.c:92:1
	ld	ra, 248(sp)                     # 8-byte Folded Reload
	ld	s0, 240(sp)                     # 8-byte Folded Reload
	ld	s1, 232(sp)                     # 8-byte Folded Reload
	ld	s2, 224(sp)                     # 8-byte Folded Reload
	ld	s3, 216(sp)                     # 8-byte Folded Reload
	ld	s4, 208(sp)                     # 8-byte Folded Reload
	ld	s5, 200(sp)                     # 8-byte Folded Reload
	ld	s6, 192(sp)                     # 8-byte Folded Reload
	ld	s7, 184(sp)                     # 8-byte Folded Reload
	ld	s8, 176(sp)                     # 8-byte Folded Reload
	ld	s9, 168(sp)                     # 8-byte Folded Reload
	ld	s10, 160(sp)                    # 8-byte Folded Reload
	ld	s11, 152(sp)                    # 8-byte Folded Reload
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
	addi	sp, sp, 256
	.cfi_def_cfa_offset 0
	ret
.Ltmp1:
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
	.zero	524288
	.size	Y, 524288

	.type	DX,@object                      # @DX
	.section	.bss.DX,"aw",@nobits
	.globl	DX
	.p2align	2, 0x0
DX:
	.zero	2097152
	.size	DX, 2097152

	.type	DY,@object                      # @DY
	.section	.bss.DY,"aw",@nobits
	.globl	DY
	.p2align	2, 0x0
DY:
	.zero	524288
	.size	DY, 524288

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
	.asciz	"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/pool_softmax_reorder_20261117/validation_rvv/ebcaba6ffce878c7de32c9ae456821eb0dc390d7fa430a67c42e5c086b0f5572" # string offset=114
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
	.section	.debug_line,"",@progbits
.Lline_table_start0:
