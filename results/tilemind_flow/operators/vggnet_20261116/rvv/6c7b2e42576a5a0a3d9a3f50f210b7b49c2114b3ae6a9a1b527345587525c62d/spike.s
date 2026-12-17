	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"source.c"
	.section	.text.kernel,"ax",@progbits
	.globl	kernel                          # -- Begin function kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
.Lfunc_begin0:
	.file	0 "/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/vggnet_20261116/validation_rvv/6c7b2e42576a5a0a3d9a3f50f210b7b49c2114b3ae6a9a1b527345587525c62d" "source.c" md5 0x94f1ad4ad1cdb431e33b92bd20ccb5da
	.loc	0 13 0                          # source.c:13:0
	.cfi_sections .debug_frame
	.cfi_startproc
# %bb.0:
	addi	sp, sp, -80
	.cfi_def_cfa_offset 80
	sd	s0, 72(sp)                      # 8-byte Folded Spill
	sd	s1, 64(sp)                      # 8-byte Folded Spill
	sd	s2, 56(sp)                      # 8-byte Folded Spill
	sd	s3, 48(sp)                      # 8-byte Folded Spill
	sd	s4, 40(sp)                      # 8-byte Folded Spill
	sd	s5, 32(sp)                      # 8-byte Folded Spill
	sd	s6, 24(sp)                      # 8-byte Folded Spill
	sd	s7, 16(sp)                      # 8-byte Folded Spill
	sd	s8, 8(sp)                       # 8-byte Folded Spill
	.cfi_offset s0, -8
	.cfi_offset s1, -16
	.cfi_offset s2, -24
	.cfi_offset s3, -32
	.cfi_offset s4, -40
	.cfi_offset s5, -48
	.cfi_offset s6, -56
	.cfi_offset s7, -64
	.cfi_offset s8, -72
	li	s3, 0
.Ltmp0:
	.loc	0 27 7 prologue_end             # source.c:27:7
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(Y)
.Lpcrel_hi1:
	auipc	a3, %pcrel_hi(I)
	li	a6, 1
	li	s8, 16
	li	a2, 8
	lui	s7, 1
	lui	a7, 32
	lui	t6, 8
	li	s2, 32
	lui	t0, 16
	addi	t1, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	t2, a3, %pcrel_lo(.Lpcrel_hi1)
	addi	t3, t1, 512
	addi	a0, t2, 2047
	addi	t4, a0, 133
	lui	t5, 4
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #     Child Loop BB0_8 Depth 2
                                        #       Child Loop BB0_9 Depth 3
                                        #         Child Loop BB0_10 Depth 4
	.loc	0 0 7 is_stmt 0                 # source.c:0:7
	li	s4, 0
	mv	s5, t1
	mv	s6, t2
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
	mv	a0, s5
	mv	a3, s6
	mv	a5, s3
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_4 Depth 4
	li	a4, 8
	mv	s0, a0
	mv	s1, a3
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 46 27 is_stmt 1               # source.c:46:27
	#APP
	vlse32.v	v1, (s1), a2
	#NO_APP
	.loc	0 49 27                         # source.c:49:27
	addi	a1, s1, 128
	.loc	0 47 27                         # source.c:47:27
	#APP
	vmflt.vv	v31, v1, v1
	#NO_APP
	.loc	0 48 27                         # source.c:48:27
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v1, v0
	#NO_APP
	.loc	0 49 27                         # source.c:49:27
	#APP
	vlse32.v	v1, (a1), a2
	#NO_APP
	.loc	0 52 27                         # source.c:52:27
	addi	a1, s1, 4
	.loc	0 50 27                         # source.c:50:27
	#APP
	vmflt.vv	v31, v1, v2
	#NO_APP
	.loc	0 51 27                         # source.c:51:27
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v1, v2, v0
	#NO_APP
	.loc	0 52 27                         # source.c:52:27
	#APP
	vlse32.v	v1, (a1), a2
	#NO_APP
	.loc	0 53 27                         # source.c:53:27
	#APP
	vmflt.vv	v31, v1, v3
	#NO_APP
	.loc	0 54 27                         # source.c:54:27
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v3, v0
	#NO_APP
	.loc	0 55 27                         # source.c:55:27
	addi	a1, s1, 132
	#APP
	vlse32.v	v1, (a1), a2
	#NO_APP
	.loc	0 56 27                         # source.c:56:27
	#APP
	vmflt.vv	v31, v1, v2
	#NO_APP
	.loc	0 57 27                         # source.c:57:27
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v1, v2, v0
	#NO_APP
	.loc	0 58 27                         # source.c:58:27
	#APP
	vse32.v	v3, (s0)
	#NO_APP
	.loc	0 40 42                         # source.c:40:42
	addi	s1, s1, 256
	addi	a4, a4, -1
	addi	s0, s0, 64
	.loc	0 40 21 is_stmt 0               # source.c:40:21
	bnez	a4, .LBB0_4
# %bb.5:                                #   in Loop: Header=BB0_3 Depth=3
	.loc	0 37 62 is_stmt 1               # source.c:37:62
	addi	a5, a5, 1
	.loc	0 37 17 is_stmt 0               # source.c:37:17
	add	a3, a3, s7
	addi	a0, a0, 1024
	bne	a5, s8, .LBB0_3
# %bb.6:                                #   in Loop: Header=BB0_2 Depth=2
	.loc	0 34 38 is_stmt 1               # source.c:34:38
	addi	s4, s4, 1
	.loc	0 34 13 is_stmt 0               # source.c:34:13
	add	s6, s6, a7
	add	s5, s5, t6
	bne	s4, s2, .LBB0_2
# %bb.7:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 13                          # source.c:0:13
	li	s4, 0
	mv	s5, t4
	mv	s6, t3
.LBB0_8:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_9 Depth 3
                                        #         Child Loop BB0_10 Depth 4
	mv	a0, s5
	mv	s1, s6
	mv	a5, s3
.LBB0_9:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_8 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_10 Depth 4
	li	s0, 8
	mv	a3, a0
	mv	a4, s1
.LBB0_10:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_8 Depth=2
                                        #       Parent Loop BB0_9 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 46 27 is_stmt 1               # source.c:46:27
	addi	a1, a3, -132
	#APP
	vlse32.v	v1, (a1), a2
	#NO_APP
	.loc	0 49 27                         # source.c:49:27
	addi	a1, a3, -4
	.loc	0 47 27                         # source.c:47:27
	#APP
	vmflt.vv	v31, v1, v1
	#NO_APP
	.loc	0 48 27                         # source.c:48:27
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v1, v0
	#NO_APP
	.loc	0 49 27                         # source.c:49:27
	#APP
	vlse32.v	v1, (a1), a2
	#NO_APP
	.loc	0 50 27                         # source.c:50:27
	#APP
	vmflt.vv	v31, v1, v2
	#NO_APP
	.loc	0 51 27                         # source.c:51:27
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v1, v2, v0
	#NO_APP
	.loc	0 52 27                         # source.c:52:27
	addi	a1, a3, -128
	#APP
	vlse32.v	v1, (a1), a2
	#NO_APP
	.loc	0 53 27                         # source.c:53:27
	#APP
	vmflt.vv	v31, v1, v3
	#NO_APP
	.loc	0 54 27                         # source.c:54:27
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v3, v0
	#NO_APP
	.loc	0 55 27                         # source.c:55:27
	#APP
	vlse32.v	v1, (a3), a2
	#NO_APP
	.loc	0 56 27                         # source.c:56:27
	#APP
	vmflt.vv	v31, v1, v2
	#NO_APP
	.loc	0 57 27                         # source.c:57:27
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v1, v2, v0
	#NO_APP
	.loc	0 58 27                         # source.c:58:27
	#APP
	vse32.v	v3, (a4)
	#NO_APP
	.loc	0 40 42                         # source.c:40:42
	addi	s0, s0, -1
	addi	a4, a4, 64
	addi	a3, a3, 256
	.loc	0 40 21 is_stmt 0               # source.c:40:21
	bnez	s0, .LBB0_10
# %bb.11:                               #   in Loop: Header=BB0_9 Depth=3
	.loc	0 37 62 is_stmt 1               # source.c:37:62
	addi	a5, a5, 1
	.loc	0 37 17 is_stmt 0               # source.c:37:17
	addi	s1, s1, 1024
	add	a0, a0, s7
	bne	a5, s8, .LBB0_9
# %bb.12:                               #   in Loop: Header=BB0_8 Depth=2
	.loc	0 34 38 is_stmt 1               # source.c:34:38
	addi	s4, s4, 1
	.loc	0 34 13 is_stmt 0               # source.c:34:13
	add	s6, s6, t6
	add	s5, s5, a7
	bne	s4, s2, .LBB0_8
# %bb.13:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 28 5 is_stmt 1                # source.c:28:5
	addi	s3, s3, 16
	addi	s8, s8, 16
	add	t2, t2, t0
	add	t1, t1, t5
	add	t3, t3, t5
	andi	a0, a6, 1
	add	t4, t4, t0
	li	a6, 0
	bnez	a0, .LBB0_1
# %bb.14:
	.loc	0 77 1 epilogue_begin           # source.c:77:1
	ld	s0, 72(sp)                      # 8-byte Folded Reload
	ld	s1, 64(sp)                      # 8-byte Folded Reload
	ld	s2, 56(sp)                      # 8-byte Folded Reload
	ld	s3, 48(sp)                      # 8-byte Folded Reload
	ld	s4, 40(sp)                      # 8-byte Folded Reload
	ld	s5, 32(sp)                      # 8-byte Folded Reload
	ld	s6, 24(sp)                      # 8-byte Folded Reload
	ld	s7, 16(sp)                      # 8-byte Folded Reload
	ld	s8, 8(sp)                       # 8-byte Folded Reload
	.cfi_restore s0
	.cfi_restore s1
	.cfi_restore s2
	.cfi_restore s3
	.cfi_restore s4
	.cfi_restore s5
	.cfi_restore s6
	.cfi_restore s7
	.cfi_restore s8
	addi	sp, sp, 80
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
	.asciz	"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/vggnet_20261116/validation_rvv/6c7b2e42576a5a0a3d9a3f50f210b7b49c2114b3ae6a9a1b527345587525c62d" # string offset=114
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
