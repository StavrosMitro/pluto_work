	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"source.c"
	.section	.text.kernel,"ax",@progbits
	.globl	kernel                          # -- Begin function kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
.Lfunc_begin0:
	.file	0 "/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/vggnet_20261116/validation_rvv/130fa0c9a19e5ef3d4ca9d669da2e7dd6a42038658a4ff69becaf6de609e6802" "source.c" md5 0x0b101a85195ca5e06bf50887afc73c34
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
	.cfi_offset s0, -8
	.cfi_offset s1, -16
	.cfi_offset s2, -24
	.cfi_offset s3, -32
	.cfi_offset s4, -40
	li	a7, 0
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(I)
	lui	t4, 1
.Ltmp0:
	.loc	0 27 7 prologue_end             # source.c:27:7
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
.Lpcrel_hi1:
	auipc	a4, %pcrel_hi(Y)
	li	a1, 512
	li	a2, 256
	lui	a3, 2
	li	t5, 64
	lui	a6, 16
	addi	t0, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	t3, a4, %pcrel_lo(.Lpcrel_hi1)
	add	t4, t4, t0
	lui	t1, 4
	li	t2, 32
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
	.loc	0 0 7 is_stmt 0                 # source.c:0:7
	li	t6, 0
	mv	s2, t3
	mv	s3, t0
	mv	s4, t4
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
	li	s0, 8
	mv	a4, s2
	mv	s1, s3
	mv	a0, s4
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 43 23 is_stmt 1               # source.c:43:23
	#APP
	vlse32.v	v1, (s1), a1
	#NO_APP
	.loc	0 49 23                         # source.c:49:23
	addi	a5, s1, 256
	.loc	0 44 23                         # source.c:44:23
	#APP
	vmflt.vv	v31, v1, v1
	#NO_APP
	.loc	0 45 23                         # source.c:45:23
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v1, v0
	#NO_APP
	.loc	0 46 23                         # source.c:46:23
	#APP
	vlse32.v	v1, (a0), a1
	#NO_APP
	.loc	0 47 23                         # source.c:47:23
	#APP
	vmflt.vv	v31, v1, v2
	#NO_APP
	.loc	0 48 23                         # source.c:48:23
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v1, v2, v0
	#NO_APP
	.loc	0 49 23                         # source.c:49:23
	#APP
	vlse32.v	v1, (a5), a1
	#NO_APP
	.loc	0 52 23                         # source.c:52:23
	addi	a5, a0, 256
	.loc	0 37 33                         # source.c:37:33
	add	a0, a0, a3
	.loc	0 50 23                         # source.c:50:23
	#APP
	vmflt.vv	v31, v1, v3
	#NO_APP
	.loc	0 51 23                         # source.c:51:23
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v3, v0
	#NO_APP
	.loc	0 52 23                         # source.c:52:23
	#APP
	vlse32.v	v1, (a5), a1
	#NO_APP
	.loc	0 53 23                         # source.c:53:23
	#APP
	vmflt.vv	v31, v1, v2
	#NO_APP
	.loc	0 54 23                         # source.c:54:23
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v1, v2, v0
	#NO_APP
	.loc	0 55 23                         # source.c:55:23
	#APP
	vsse32.v	v3, (a4), a2
	#NO_APP
	.loc	0 37 33                         # source.c:37:33
	add	s1, s1, a3
	addi	a4, a4, 2047
	addi	s0, s0, -1
	addi	a4, a4, 1
	.loc	0 37 17 is_stmt 0               # source.c:37:17
	bnez	s0, .LBB0_3
# %bb.4:                                #   in Loop: Header=BB0_2 Depth=2
	.loc	0 34 38 is_stmt 1               # source.c:34:38
	addi	t6, t6, 1
	.loc	0 34 13 is_stmt 0               # source.c:34:13
	addi	s4, s4, 4
	addi	s3, s3, 4
	addi	s2, s2, 4
	bne	t6, t5, .LBB0_2
# %bb.5:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 31 34 is_stmt 1               # source.c:31:34
	addi	a7, a7, 1
	.loc	0 31 9 is_stmt 0                # source.c:31:9
	add	t4, t4, a6
	add	t0, t0, a6
	add	t3, t3, t1
	bne	a7, t2, .LBB0_1
# %bb.6:
	.loc	0 0 9                           # source.c:0:9
	li	t0, 0
.Lpcrel_hi2:
	auipc	a0, %pcrel_hi(I)
	li	a4, 25
.Lpcrel_hi3:
	auipc	a5, %pcrel_hi(Y+1024)
	li	a1, 512
	li	a2, 256
	lui	a3, 2
	li	t5, 64
	lui	a6, 4
	lui	a7, 16
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi2)
	slli	a4, a4, 8
	addi	t1, a5, %pcrel_lo(.Lpcrel_hi3)
	add	t3, a0, a4
	addi	t4, a0, 2047
	addi	t4, t4, 1
	li	t2, 32
.LBB0_7:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_8 Depth 2
                                        #       Child Loop BB0_9 Depth 3
	li	t6, 0
	mv	s2, t3
	mv	s3, t4
	mv	s4, t1
.LBB0_8:                                #   Parent Loop BB0_7 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_9 Depth 3
	li	s0, 8
	mv	s1, s2
	mv	a4, s3
	mv	a0, s4
.LBB0_9:                                #   Parent Loop BB0_7 Depth=1
                                        #     Parent Loop BB0_8 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 43 23 is_stmt 1               # source.c:43:23
	#APP
	vlse32.v	v1, (a4), a1
	#NO_APP
	.loc	0 46 23                         # source.c:46:23
	addi	a5, s1, -256
	.loc	0 44 23                         # source.c:44:23
	#APP
	vmflt.vv	v31, v1, v1
	#NO_APP
	.loc	0 45 23                         # source.c:45:23
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v1, v0
	#NO_APP
	.loc	0 46 23                         # source.c:46:23
	#APP
	vlse32.v	v1, (a5), a1
	#NO_APP
	.loc	0 49 23                         # source.c:49:23
	addi	a5, a4, 256
	.loc	0 37 33                         # source.c:37:33
	addi	s0, s0, -1
	.loc	0 47 23                         # source.c:47:23
	#APP
	vmflt.vv	v31, v1, v2
	#NO_APP
	.loc	0 48 23                         # source.c:48:23
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v1, v2, v0
	#NO_APP
	.loc	0 49 23                         # source.c:49:23
	#APP
	vlse32.v	v1, (a5), a1
	#NO_APP
	.loc	0 50 23                         # source.c:50:23
	#APP
	vmflt.vv	v31, v1, v3
	#NO_APP
	.loc	0 51 23                         # source.c:51:23
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v3, v0
	#NO_APP
	.loc	0 52 23                         # source.c:52:23
	#APP
	vlse32.v	v1, (s1), a1
	#NO_APP
	.loc	0 53 23                         # source.c:53:23
	#APP
	vmflt.vv	v31, v1, v2
	#NO_APP
	.loc	0 54 23                         # source.c:54:23
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v1, v2, v0
	#NO_APP
	.loc	0 55 23                         # source.c:55:23
	#APP
	vsse32.v	v3, (a0), a2
	#NO_APP
	.loc	0 37 33                         # source.c:37:33
	addi	a0, a0, 2047
	addi	a0, a0, 1
	add	a4, a4, a3
	add	s1, s1, a3
	.loc	0 37 17 is_stmt 0               # source.c:37:17
	bnez	s0, .LBB0_9
# %bb.10:                               #   in Loop: Header=BB0_8 Depth=2
	.loc	0 34 38 is_stmt 1               # source.c:34:38
	addi	t6, t6, 1
	.loc	0 34 13 is_stmt 0               # source.c:34:13
	addi	s4, s4, 4
	addi	s3, s3, 4
	addi	s2, s2, 4
	bne	t6, t5, .LBB0_8
# %bb.11:                               #   in Loop: Header=BB0_7 Depth=1
	.loc	0 31 34 is_stmt 1               # source.c:31:34
	addi	t0, t0, 1
	.loc	0 31 9 is_stmt 0                # source.c:31:9
	add	t1, t1, a6
	add	t4, t4, a7
	add	t3, t3, a7
	bne	t0, t2, .LBB0_7
# %bb.12:
	.loc	0 71 1 epilogue_begin is_stmt 1 # source.c:71:1
	ld	s0, 40(sp)                      # 8-byte Folded Reload
	ld	s1, 32(sp)                      # 8-byte Folded Reload
	ld	s2, 24(sp)                      # 8-byte Folded Reload
	ld	s3, 16(sp)                      # 8-byte Folded Reload
	ld	s4, 8(sp)                       # 8-byte Folded Reload
	.cfi_restore s0
	.cfi_restore s1
	.cfi_restore s2
	.cfi_restore s3
	.cfi_restore s4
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
	.asciz	"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/vggnet_20261116/validation_rvv/130fa0c9a19e5ef3d4ca9d669da2e7dd6a42038658a4ff69becaf6de609e6802" # string offset=114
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
