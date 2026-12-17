	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"source.c"
	.section	.text.kernel,"ax",@progbits
	.globl	kernel                          # -- Begin function kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
.Lfunc_begin0:
	.file	0 "/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/pool_softmax_reorder_20261117/validation_rvv/c8e5884e53459eaf163cd25027078a6c433d63879cf3b11e7d72f4d5838d0cbd" "source.c" md5 0xe67156dfb326ed0e49d387ea05c25695
	.loc	0 13 0                          # source.c:13:0
	.cfi_sections .debug_frame
	.cfi_startproc
# %bb.0:
	addi	sp, sp, -48
	.cfi_def_cfa_offset 48
	sd	s0, 40(sp)                      # 8-byte Folded Spill
	sd	s1, 32(sp)                      # 8-byte Folded Spill
	sd	s2, 24(sp)                      # 8-byte Folded Spill
	sd	s3, 16(sp)                      # 8-byte Folded Spill
	sd	s4, 8(sp)                       # 8-byte Folded Spill
	sd	s5, 0(sp)                       # 8-byte Folded Spill
	.cfi_offset s0, -8
	.cfi_offset s1, -16
	.cfi_offset s2, -24
	.cfi_offset s3, -32
	.cfi_offset s4, -40
	.cfi_offset s5, -48
	li	t1, 0
.Lpcrel_hi0:
	.loc	0 13 0 prologue_end             # source.c:13:0
	auipc	a0, %pcrel_hi(I)
.Lpcrel_hi1:
	auipc	a4, %pcrel_hi(Y)
	li	a1, 8
	li	a2, 1024
	li	t4, 64
	lui	a6, 16
	lui	a7, 4
	addi	t2, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	t3, a4, %pcrel_lo(.Lpcrel_hi1)
	li	t0, 16
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
	li	t5, 0
	mv	s0, t3
	mv	a4, t2
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
	li	a0, 0
	mv	a5, s0
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
.Ltmp0:
	.loc	0 64 17                         # source.c:64:17
	#APP
	vsetvli	a3, a1, e32, m1, ta, ma
	#NO_APP
	.loc	0 66 19                         # source.c:66:19
	add	a3, a4, a0
	#APP
	vlse32.v	v1, (a3), a1
	#NO_APP
	.loc	0 69 19                         # source.c:69:19
	addi	s1, a3, 64
	.loc	0 67 19                         # source.c:67:19
	#APP
	vmflt.vv	v31, v1, v1
	#NO_APP
	.loc	0 68 19                         # source.c:68:19
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v1, v0
	#NO_APP
	.loc	0 69 19                         # source.c:69:19
	#APP
	vlse32.v	v1, (s1), a1
	#NO_APP
	.loc	0 72 19                         # source.c:72:19
	addi	s1, a3, 4
	.loc	0 70 19                         # source.c:70:19
	#APP
	vmflt.vv	v31, v1, v2
	#NO_APP
	.loc	0 71 19                         # source.c:71:19
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v1, v2, v0
	#NO_APP
	.loc	0 72 19                         # source.c:72:19
	#APP
	vlse32.v	v1, (s1), a1
	#NO_APP
	.loc	0 73 19                         # source.c:73:19
	#APP
	vmflt.vv	v31, v1, v3
	#NO_APP
	.loc	0 74 19                         # source.c:74:19
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v3, v0
	#NO_APP
	.loc	0 75 19                         # source.c:75:19
	addi	a3, a3, 68
	#APP
	vlse32.v	v1, (a3), a1
	#NO_APP
	.loc	0 76 19                         # source.c:76:19
	#APP
	vmflt.vv	v31, v1, v2
	#NO_APP
	.loc	0 77 19                         # source.c:77:19
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v1, v2, v0
	#NO_APP
	.loc	0 78 19                         # source.c:78:19
	#APP
	vse32.v	v3, (a5)
	#NO_APP
	.loc	0 31 27                         # source.c:31:27
	addi	a0, a0, 128
	addi	a5, a5, 32
	.loc	0 31 11 is_stmt 0               # source.c:31:11
	bne	a0, a2, .LBB0_3
# %bb.4:                                #   in Loop: Header=BB0_2 Depth=2
	.loc	0 29 34 is_stmt 1               # source.c:29:34
	addi	t5, t5, 1
	.loc	0 29 9 is_stmt 0                # source.c:29:9
	addi	a4, a4, 1024
	addi	s0, s0, 256
	bne	t5, t4, .LBB0_2
# %bb.5:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 27 52 is_stmt 1               # source.c:27:52
	addi	t1, t1, 1
	.loc	0 27 7 is_stmt 0                # source.c:27:7
	add	t2, t2, a6
	add	t3, t3, a7
	bne	t1, t0, .LBB0_1
# %bb.6:
.Lpcrel_hi2:
	.loc	0 0 7                           # source.c:0:7
	auipc	a0, %pcrel_hi(Y+262144)
.Lpcrel_hi3:
	auipc	a3, %pcrel_hi(I)
	lui	t2, 256
	li	t0, 16
	li	a1, 8
	li	s5, 1024
	li	s2, 64
	lui	a6, 4
	lui	a7, 16
	addi	t1, a0, %pcrel_lo(.Lpcrel_hi2)
	addi	t6, a3, %pcrel_lo(.Lpcrel_hi3)
	addiw	t4, t2, 68
	addiw	t5, t2, 64
	addiw	a0, t2, 4
	add	t2, t2, t6
	add	t4, t4, t6
	add	t5, t5, t6
	add	t6, t6, a0
	li	t3, 32
.LBB0_7:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_8 Depth 2
                                        #       Child Loop BB0_9 Depth 3
	li	s3, 0
	mv	a4, t2
	mv	a5, t6
	mv	s0, t5
	mv	s1, t4
	mv	s4, t1
.LBB0_8:                                #   Parent Loop BB0_7 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_9 Depth 3
	li	a0, 0
	mv	a3, s4
.LBB0_9:                                #   Parent Loop BB0_7 Depth=1
                                        #     Parent Loop BB0_8 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 64 17 is_stmt 1               # source.c:64:17
	#APP
	vsetvli	a2, a1, e32, m1, ta, ma
	#NO_APP
	.loc	0 66 19                         # source.c:66:19
	add	a2, a4, a0
	#APP
	vlse32.v	v1, (a2), a1
	#NO_APP
	.loc	0 69 19                         # source.c:69:19
	add	a2, s0, a0
	.loc	0 67 19                         # source.c:67:19
	#APP
	vmflt.vv	v31, v1, v1
	#NO_APP
	.loc	0 68 19                         # source.c:68:19
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v1, v0
	#NO_APP
	.loc	0 69 19                         # source.c:69:19
	#APP
	vlse32.v	v1, (a2), a1
	#NO_APP
	.loc	0 72 19                         # source.c:72:19
	add	a2, a5, a0
	.loc	0 70 19                         # source.c:70:19
	#APP
	vmflt.vv	v31, v1, v2
	#NO_APP
	.loc	0 71 19                         # source.c:71:19
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v1, v2, v0
	#NO_APP
	.loc	0 72 19                         # source.c:72:19
	#APP
	vlse32.v	v1, (a2), a1
	#NO_APP
	.loc	0 73 19                         # source.c:73:19
	#APP
	vmflt.vv	v31, v1, v3
	#NO_APP
	.loc	0 74 19                         # source.c:74:19
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v3, v0
	#NO_APP
	.loc	0 75 19                         # source.c:75:19
	add	a2, s1, a0
	#APP
	vlse32.v	v1, (a2), a1
	#NO_APP
	.loc	0 76 19                         # source.c:76:19
	#APP
	vmflt.vv	v31, v1, v2
	#NO_APP
	.loc	0 77 19                         # source.c:77:19
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v1, v2, v0
	#NO_APP
	.loc	0 78 19                         # source.c:78:19
	#APP
	vse32.v	v3, (a3)
	#NO_APP
	.loc	0 31 27                         # source.c:31:27
	addi	a0, a0, 128
	addi	a3, a3, 32
	.loc	0 31 11 is_stmt 0               # source.c:31:11
	bne	a0, s5, .LBB0_9
# %bb.10:                               #   in Loop: Header=BB0_8 Depth=2
	.loc	0 29 34 is_stmt 1               # source.c:29:34
	addi	s3, s3, 1
	.loc	0 29 9 is_stmt 0                # source.c:29:9
	addi	s4, s4, 256
	addi	s1, s1, 1024
	addi	s0, s0, 1024
	addi	a5, a5, 1024
	addi	a4, a4, 1024
	bne	s3, s2, .LBB0_8
# %bb.11:                               #   in Loop: Header=BB0_7 Depth=1
	.loc	0 27 52 is_stmt 1               # source.c:27:52
	addi	t0, t0, 1
	.loc	0 27 7 is_stmt 0                # source.c:27:7
	add	t1, t1, a6
	add	t4, t4, a7
	add	t5, t5, a7
	add	t6, t6, a7
	add	t2, t2, a7
	bne	t0, t3, .LBB0_7
# %bb.12:
	.loc	0 92 1 epilogue_begin is_stmt 1 # source.c:92:1
	ld	s0, 40(sp)                      # 8-byte Folded Reload
	ld	s1, 32(sp)                      # 8-byte Folded Reload
	ld	s2, 24(sp)                      # 8-byte Folded Reload
	ld	s3, 16(sp)                      # 8-byte Folded Reload
	ld	s4, 8(sp)                       # 8-byte Folded Reload
	ld	s5, 0(sp)                       # 8-byte Folded Reload
	.cfi_restore s0
	.cfi_restore s1
	.cfi_restore s2
	.cfi_restore s3
	.cfi_restore s4
	.cfi_restore s5
	addi	sp, sp, 48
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
	.asciz	"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/pool_softmax_reorder_20261117/validation_rvv/c8e5884e53459eaf163cd25027078a6c433d63879cf3b11e7d72f4d5838d0cbd" # string offset=114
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
