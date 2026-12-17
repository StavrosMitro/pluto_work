	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"source.c"
	.section	.text.kernel,"ax",@progbits
	.globl	kernel                          # -- Begin function kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
.Lfunc_begin0:
	.file	0 "/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/pool_softmax_reorder_20261117/validation_rvv/1534af2484e43f2337b292b5bae9f3e0e52bc4057fce07422e161426fbb5be79" "source.c" md5 0x2196bdd8dadbb0813a1c32607021680d
	.loc	0 13 0                          # source.c:13:0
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
	li	s2, 0
.Lpcrel_hi0:
	.loc	0 13 0 prologue_end             # source.c:13:0
	auipc	a0, %pcrel_hi(I)
	lui	a1, 1
.Lpcrel_hi1:
	auipc	a2, %pcrel_hi(Y)
	li	t0, 1
	li	s9, 16
	lui	s10, 2
	lui	s4, 32
	lui	s3, 8
	lui	a7, 512
	lui	a6, 128
	addi	t1, a0, %pcrel_lo(.Lpcrel_hi0)
	addiw	t2, a1, 128
	addiw	t4, a1, 64
	addi	t3, a2, %pcrel_lo(.Lpcrel_hi1)
	add	t2, t2, t1
	add	t4, t4, t1
	addi	t5, t3, 64
	addi	t6, t1, 64
	li	s5, 16
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #     Child Loop BB0_8 Depth 2
                                        #       Child Loop BB0_9 Depth 3
                                        #         Child Loop BB0_10 Depth 4
	mv	s6, t3
	mv	s7, t2
	mv	s8, t1
	mv	s11, s2
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
	li	a3, 0
	mv	ra, s6
	mv	a4, s7
	mv	s1, s8
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_4 Depth 4
	li	a2, 16
	mv	a1, ra
	mv	a0, a4
	mv	s0, s1
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
.Ltmp0:
	.loc	0 41 21                         # source.c:41:21
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 49 23                         # source.c:49:23
	addi	a5, a0, -128
	.loc	0 46 23                         # source.c:46:23
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	.loc	0 47 23                         # source.c:47:23
	#APP
	vmflt.vv	v31, v1, v1
	#NO_APP
	.loc	0 48 23                         # source.c:48:23
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v1, v0
	#NO_APP
	.loc	0 49 23                         # source.c:49:23
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	.loc	0 52 23                         # source.c:52:23
	addi	a5, s0, 128
	.loc	0 50 23                         # source.c:50:23
	#APP
	vmflt.vv	v31, v1, v2
	#NO_APP
	.loc	0 51 23                         # source.c:51:23
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v1, v2, v0
	#NO_APP
	.loc	0 52 23                         # source.c:52:23
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	.loc	0 53 23                         # source.c:53:23
	#APP
	vmflt.vv	v31, v1, v3
	#NO_APP
	.loc	0 54 23                         # source.c:54:23
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v3, v0
	#NO_APP
	.loc	0 55 23                         # source.c:55:23
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 56 23                         # source.c:56:23
	#APP
	vmflt.vv	v31, v1, v2
	#NO_APP
	.loc	0 57 23                         # source.c:57:23
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v1, v2, v0
	#NO_APP
	.loc	0 58 23                         # source.c:58:23
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	.loc	0 33 29                         # source.c:33:29
	addi	s0, s0, 256
	addi	a0, a0, 256
	addi	a2, a2, -1
	addi	a1, a1, 128
	.loc	0 33 13 is_stmt 0               # source.c:33:13
	bnez	a2, .LBB0_4
# %bb.5:                                #   in Loop: Header=BB0_3 Depth=3
	.loc	0 31 36 is_stmt 1               # source.c:31:36
	addi	a3, a3, 1
	.loc	0 31 11 is_stmt 0               # source.c:31:11
	add	s1, s1, s10
	add	a4, a4, s10
	addi	ra, ra, 2047
	addi	ra, ra, 1
	bne	a3, s9, .LBB0_3
# %bb.6:                                #   in Loop: Header=BB0_2 Depth=2
	.loc	0 29 54 is_stmt 1               # source.c:29:54
	addi	s11, s11, 1
	.loc	0 29 9 is_stmt 0                # source.c:29:9
	add	s8, s8, s4
	add	s7, s7, s4
	add	s6, s6, s3
	bne	s11, s5, .LBB0_2
# %bb.7:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 9                           # source.c:0:9
	mv	s6, t6
	mv	s7, t4
	mv	s8, t5
	mv	s11, s2
.LBB0_8:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_9 Depth 3
                                        #         Child Loop BB0_10 Depth 4
	li	a3, 0
	mv	a2, s6
	mv	a1, s7
	mv	ra, s8
.LBB0_9:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_8 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_10 Depth 4
	li	a5, 16
	mv	s0, a2
	mv	s1, a1
	mv	a4, ra
.LBB0_10:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_8 Depth=2
                                        #       Parent Loop BB0_9 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 41 21 is_stmt 1               # source.c:41:21
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 52 23                         # source.c:52:23
	addi	a0, s0, 128
	.loc	0 46 23                         # source.c:46:23
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	.loc	0 47 23                         # source.c:47:23
	#APP
	vmflt.vv	v31, v1, v1
	#NO_APP
	.loc	0 48 23                         # source.c:48:23
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v1, v0
	#NO_APP
	.loc	0 49 23                         # source.c:49:23
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	.loc	0 50 23                         # source.c:50:23
	#APP
	vmflt.vv	v31, v1, v2
	#NO_APP
	.loc	0 51 23                         # source.c:51:23
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v1, v2, v0
	#NO_APP
	.loc	0 52 23                         # source.c:52:23
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 55 23                         # source.c:55:23
	addi	a0, s1, 128
	.loc	0 53 23                         # source.c:53:23
	#APP
	vmflt.vv	v31, v1, v3
	#NO_APP
	.loc	0 54 23                         # source.c:54:23
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v3, v0
	#NO_APP
	.loc	0 55 23                         # source.c:55:23
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 56 23                         # source.c:56:23
	#APP
	vmflt.vv	v31, v1, v2
	#NO_APP
	.loc	0 57 23                         # source.c:57:23
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v1, v2, v0
	#NO_APP
	.loc	0 58 23                         # source.c:58:23
	#APP
	vse32.v	v3, (a4)
	#NO_APP
	.loc	0 33 29                         # source.c:33:29
	addi	a5, a5, -1
	addi	a4, a4, 128
	addi	s1, s1, 256
	addi	s0, s0, 256
	.loc	0 33 13 is_stmt 0               # source.c:33:13
	bnez	a5, .LBB0_10
# %bb.11:                               #   in Loop: Header=BB0_9 Depth=3
	.loc	0 31 36 is_stmt 1               # source.c:31:36
	addi	a3, a3, 1
	.loc	0 31 11 is_stmt 0               # source.c:31:11
	addi	ra, ra, 2047
	add	a1, a1, s10
	addi	ra, ra, 1
	add	a2, a2, s10
	bne	a3, s9, .LBB0_9
# %bb.12:                               #   in Loop: Header=BB0_8 Depth=2
	.loc	0 29 54 is_stmt 1               # source.c:29:54
	addi	s11, s11, 1
	.loc	0 29 9 is_stmt 0                # source.c:29:9
	add	s8, s8, s3
	add	s7, s7, s4
	add	s6, s6, s4
	bne	s11, s5, .LBB0_8
# %bb.13:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 25 5 is_stmt 1                # source.c:25:5
	addi	s2, s2, 16
	addi	s5, s5, 16
	add	t1, t1, a7
	add	t2, t2, a7
	add	t3, t3, a6
	add	t5, t5, a6
	add	t4, t4, a7
	andi	a0, t0, 1
	add	t6, t6, a7
	li	t0, 0
	bnez	a0, .LBB0_1
# %bb.14:
	.loc	0 96 1 epilogue_begin           # source.c:96:1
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
	.zero	4194304
	.size	I, 4194304

	.type	Y,@object                       # @Y
	.section	.bss.Y,"aw",@nobits
	.globl	Y
	.p2align	2, 0x0
Y:
	.zero	1048576
	.size	Y, 1048576

	.type	DX,@object                      # @DX
	.section	.bss.DX,"aw",@nobits
	.globl	DX
	.p2align	2, 0x0
DX:
	.zero	4194304
	.size	DX, 4194304

	.type	DY,@object                      # @DY
	.section	.bss.DY,"aw",@nobits
	.globl	DY
	.p2align	2, 0x0
DY:
	.zero	1048576
	.size	DY, 1048576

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
	.asciz	"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/pool_softmax_reorder_20261117/validation_rvv/1534af2484e43f2337b292b5bae9f3e0e52bc4057fce07422e161426fbb5be79" # string offset=114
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
