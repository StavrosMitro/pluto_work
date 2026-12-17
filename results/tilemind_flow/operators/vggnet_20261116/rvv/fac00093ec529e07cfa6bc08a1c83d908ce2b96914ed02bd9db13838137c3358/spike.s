	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"source.c"
	.section	.text.kernel,"ax",@progbits
	.globl	kernel                          # -- Begin function kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
.Lfunc_begin0:
	.file	0 "/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/vggnet_20261116/validation_rvv/fac00093ec529e07cfa6bc08a1c83d908ce2b96914ed02bd9db13838137c3358" "source.c" md5 0x94a085e2be70d2b81af84041b66082e3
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
	li	s3, 0
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(Y)
	lui	t1, 4
.Lpcrel_hi1:
	auipc	a1, %pcrel_hi(I)
	lui	t2, 16
	lui	a5, 1
	lui	s1, 17
.Ltmp0:
	.loc	0 27 7 prologue_end             # source.c:27:7
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a7, 1
	li	s8, 16
	li	a2, 256
	li	a3, 128
	lui	a4, 2
	lui	s2, 32
	addi	a6, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	t0, a1, %pcrel_lo(.Lpcrel_hi1)
	addiw	t3, a5, 128
	addiw	t4, s1, 128
	add	t1, t1, a6
	add	t2, t2, t0
	add	t3, t3, t0
	add	t4, t4, t0
	lui	t5, 8
	li	t6, 32
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #     Child Loop BB0_8 Depth 2
                                        #       Child Loop BB0_9 Depth 3
                                        #         Child Loop BB0_10 Depth 4
	.loc	0 0 7 is_stmt 0                 # source.c:0:7
	li	s4, 0
	mv	s5, a6
	mv	s6, t0
	mv	s7, t3
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
	mv	s9, s5
	mv	s10, s6
	mv	s11, s7
	mv	ra, s3
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_4 Depth 4
	li	a1, 8
	mv	a0, s9
	mv	a5, s10
	mv	s1, s11
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 46 27 is_stmt 1               # source.c:46:27
	#APP
	vlse32.v	v1, (a5), a2
	#NO_APP
	.loc	0 49 27                         # source.c:49:27
	addi	s0, s1, -128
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
	vlse32.v	v1, (s0), a2
	#NO_APP
	.loc	0 52 27                         # source.c:52:27
	addi	s0, a5, 128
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
	vlse32.v	v1, (s0), a2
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
	vlse32.v	v1, (s1), a2
	#NO_APP
	.loc	0 40 42                         # source.c:40:42
	add	s1, s1, a4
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
	vsse32.v	v3, (a0), a3
	#NO_APP
	.loc	0 40 42                         # source.c:40:42
	add	a5, a5, a4
	addi	a0, a0, 2047
	addi	a1, a1, -1
	addi	a0, a0, 1
	.loc	0 40 21 is_stmt 0               # source.c:40:21
	bnez	a1, .LBB0_4
# %bb.5:                                #   in Loop: Header=BB0_3 Depth=3
	.loc	0 37 62 is_stmt 1               # source.c:37:62
	addi	ra, ra, 1
	.loc	0 37 17 is_stmt 0               # source.c:37:17
	addi	s11, s11, 4
	addi	s10, s10, 4
	addi	s9, s9, 4
	bne	ra, s8, .LBB0_3
# %bb.6:                                #   in Loop: Header=BB0_2 Depth=2
	.loc	0 34 38 is_stmt 1               # source.c:34:38
	addi	s4, s4, 1
	.loc	0 34 13 is_stmt 0               # source.c:34:13
	add	s7, s7, s2
	add	s6, s6, s2
	add	s5, s5, t5
	bne	s4, t6, .LBB0_2
# %bb.7:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 13                          # source.c:0:13
	li	s4, 0
	mv	s5, t2
	mv	s6, t4
	mv	s7, t1
.LBB0_8:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_9 Depth 3
                                        #         Child Loop BB0_10 Depth 4
	mv	s9, s5
	mv	s10, s6
	mv	s11, s7
	mv	ra, s3
.LBB0_9:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_8 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_10 Depth 4
	li	a1, 8
	mv	s1, s9
	mv	a5, s10
	mv	a0, s11
.LBB0_10:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_8 Depth=2
                                        #       Parent Loop BB0_9 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 46 27 is_stmt 1               # source.c:46:27
	#APP
	vlse32.v	v1, (s1), a2
	#NO_APP
	.loc	0 49 27                         # source.c:49:27
	addi	s0, a5, -128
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
	vlse32.v	v1, (s0), a2
	#NO_APP
	.loc	0 52 27                         # source.c:52:27
	addi	s0, s1, 128
	.loc	0 40 42                         # source.c:40:42
	addi	a1, a1, -1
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
	vlse32.v	v1, (s0), a2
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
	vlse32.v	v1, (a5), a2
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
	vsse32.v	v3, (a0), a3
	#NO_APP
	.loc	0 40 42                         # source.c:40:42
	addi	a0, a0, 2047
	addi	a0, a0, 1
	add	a5, a5, a4
	add	s1, s1, a4
	.loc	0 40 21 is_stmt 0               # source.c:40:21
	bnez	a1, .LBB0_10
# %bb.11:                               #   in Loop: Header=BB0_9 Depth=3
	.loc	0 37 62 is_stmt 1               # source.c:37:62
	addi	ra, ra, 1
	.loc	0 37 17 is_stmt 0               # source.c:37:17
	addi	s11, s11, 4
	addi	s10, s10, 4
	addi	s9, s9, 4
	bne	ra, s8, .LBB0_9
# %bb.12:                               #   in Loop: Header=BB0_8 Depth=2
	.loc	0 34 38 is_stmt 1               # source.c:34:38
	addi	s4, s4, 1
	.loc	0 34 13 is_stmt 0               # source.c:34:13
	add	s7, s7, t5
	add	s6, s6, s2
	add	s5, s5, s2
	bne	s4, t6, .LBB0_8
# %bb.13:                               #   in Loop: Header=BB0_1 Depth=1
	.loc	0 28 5 is_stmt 1                # source.c:28:5
	addi	s3, s3, 16
	addi	s8, s8, 16
	addi	t3, t3, 64
	addi	t0, t0, 64
	addi	a6, a6, 64
	addi	t1, t1, 64
	addi	t4, t4, 64
	andi	a0, a7, 1
	addi	t2, t2, 64
	li	a7, 0
	bnez	a0, .LBB0_1
# %bb.14:
	.loc	0 77 1 epilogue_begin           # source.c:77:1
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
	.asciz	"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/vggnet_20261116/validation_rvv/fac00093ec529e07cfa6bc08a1c83d908ce2b96914ed02bd9db13838137c3358" # string offset=114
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
