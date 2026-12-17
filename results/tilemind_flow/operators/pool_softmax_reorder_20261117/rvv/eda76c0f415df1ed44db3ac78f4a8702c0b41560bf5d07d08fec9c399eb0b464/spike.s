	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"source.c"
	.section	.rodata.cst4,"aM",@progbits,4
	.p2align	2, 0x0                          # -- Begin function kernel
.LCPI0_0:
	.word	0xc987a238                      # float -1111111
	.section	.text.kernel,"ax",@progbits
	.globl	kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
.Lfunc_begin0:
	.file	0 "/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/pool_softmax_reorder_20261117/validation_rvv/eda76c0f415df1ed44db3ac78f4a8702c0b41560bf5d07d08fec9c399eb0b464" "source.c" md5 0x88527f151fd192a1aca2eee71a3f4bb1
	.loc	0 13 0                          # source.c:13:0
	.cfi_sections .debug_frame
	.cfi_startproc
# %bb.0:
	addi	sp, sp, -64
	.cfi_def_cfa_offset 64
	sd	s0, 56(sp)                      # 8-byte Folded Spill
	sd	s1, 48(sp)                      # 8-byte Folded Spill
	sd	s2, 40(sp)                      # 8-byte Folded Spill
	sd	s3, 32(sp)                      # 8-byte Folded Spill
	sd	s4, 24(sp)                      # 8-byte Folded Spill
	sd	s5, 16(sp)                      # 8-byte Folded Spill
	sd	s6, 8(sp)                       # 8-byte Folded Spill
	sd	s7, 0(sp)                       # 8-byte Folded Spill
	.cfi_offset s0, -8
	.cfi_offset s1, -16
	.cfi_offset s2, -24
	.cfi_offset s3, -32
	.cfi_offset s4, -40
	.cfi_offset s5, -48
	.cfi_offset s6, -56
	.cfi_offset s7, -64
	li	a6, 0
.Lpcrel_hi0:
	.loc	0 13 0 prologue_end             # source.c:13:0
	auipc	a0, %pcrel_hi(I)
.Lpcrel_hi1:
	auipc	a3, %pcrel_hi(DX)
.Lpcrel_hi2:
	auipc	a4, %pcrel_hi(DY)
	li	a1, 8
.Lpcrel_hi3:
	auipc	a5, %pcrel_hi(.LCPI0_0)
	li	a2, 256
	li	s5, 64
	addi	a7, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	t0, a3, %pcrel_lo(.Lpcrel_hi1)
	addi	t1, a4, %pcrel_lo(.Lpcrel_hi2)
	flw	fa5, %pcrel_lo(.Lpcrel_hi3)(a5)
	lui	t5, 16
	lui	t3, 4
	li	t4, 32
	li	t2, 4
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
	li	t6, 0
	mv	s2, t1
	mv	s3, t0
	mv	s4, a7
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
	li	s6, 0
	mv	s7, s2
	mv	a4, s3
	mv	a5, s4
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_4 Depth 4
	li	a0, 0
	mv	s1, s7
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
.Ltmp0:
	.loc	0 94 17                         # source.c:94:17
	#APP
	vsetvli	s0, a1, e32, m1, ta, ma
	#NO_APP
	.loc	0 96 19                         # source.c:96:19
	add	s0, a5, a0
	#APP
	vlse32.v	v1, (s0), a1
	#NO_APP
	.loc	0 99 19                         # source.c:99:19
	addi	a3, s0, 64
	.loc	0 97 19                         # source.c:97:19
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 98 19                         # source.c:98:19
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	.loc	0 99 19                         # source.c:99:19
	#APP
	vlse32.v	v3, (a3), a1
	#NO_APP
	.loc	0 104 19                        # source.c:104:19
	addi	a3, s0, 4
	.loc	0 100 19                        # source.c:100:19
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v4, v2, v1, v0
	#NO_APP
	.loc	0 101 19                        # source.c:101:19
	#APP
	vmflt.vv	v30, v4, v3
	#NO_APP
	.loc	0 102 19                        # source.c:102:19
	#APP
	vmnot.m	v29, v30
	#NO_APP
	.loc	0 103 19                        # source.c:103:19
	#APP
	vmand.mm	v28, v31, v29
	#NO_APP
	.loc	0 104 19                        # source.c:104:19
	#APP
	vlse32.v	v1, (a3), a1
	#NO_APP
	.loc	0 120 19                        # source.c:120:19
	add	a3, a4, a0
	.loc	0 109 19                        # source.c:109:19
	addi	s0, s0, 68
	.loc	0 105 19                        # source.c:105:19
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v2, v4, v3, v0
	#NO_APP
	.loc	0 106 19                        # source.c:106:19
	#APP
	vmflt.vv	v29, v2, v1
	#NO_APP
	.loc	0 107 19                        # source.c:107:19
	#APP
	vmnot.m	v27, v29
	#NO_APP
	.loc	0 108 19                        # source.c:108:19
	#APP
	vmand.mm	v26, v28, v27
	#NO_APP
	.loc	0 109 19                        # source.c:109:19
	#APP
	vlse32.v	v3, (s0), a1
	#NO_APP
	.loc	0 127 19                        # source.c:127:19
	addi	s0, a3, 64
	.loc	0 110 19                        # source.c:110:19
	#APP
	vmmv.m	v0, v29
	vmerge.vvm	v4, v2, v1, v0
	#NO_APP
	.loc	0 111 19                        # source.c:111:19
	#APP
	vmflt.vv	v28, v4, v3
	#NO_APP
	.loc	0 112 19                        # source.c:112:19
	#APP
	vmnot.m	v27, v28
	#NO_APP
	.loc	0 113 19                        # source.c:113:19
	#APP
	vmand.mm	v25, v26, v27
	#NO_APP
	.loc	0 114 19                        # source.c:114:19
	#APP
	vmor.mm	v27, v31, v30
	#NO_APP
	.loc	0 115 19                        # source.c:115:19
	#APP
	vmor.mm	v31, v27, v29
	#NO_APP
	.loc	0 116 19                        # source.c:116:19
	#APP
	vmor.mm	v27, v31, v28
	#NO_APP
	.loc	0 117 19                        # source.c:117:19
	#APP
	vmnot.m	v31, v27
	#NO_APP
	.loc	0 118 19                        # source.c:118:19
	#APP
	vmor.mm	v27, v25, v31
	#NO_APP
	.loc	0 119 19                        # source.c:119:19
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	.loc	0 120 19                        # source.c:120:19
	#APP
	vmmv.m	v0, v27
	vlse32.v	v2, (a3), a1, v0.t
	#NO_APP
	.loc	0 121 19                        # source.c:121:19
	#APP
	vmmv.m	v0, v27
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	.loc	0 122 19                        # source.c:122:19
	#APP
	vmmv.m	v0, v27
	vsse32.v	v3, (a3), a1, v0.t
	#NO_APP
	.loc	0 123 19                        # source.c:123:19
	#APP
	vmnot.m	v31, v29
	#NO_APP
	.loc	0 124 19                        # source.c:124:19
	#APP
	vmand.mm	v27, v30, v31
	#NO_APP
	.loc	0 125 19                        # source.c:125:19
	#APP
	vmnot.m	v31, v28
	#NO_APP
	.loc	0 126 19                        # source.c:126:19
	#APP
	vmand.mm	v30, v27, v31
	#NO_APP
	.loc	0 127 19                        # source.c:127:19
	#APP
	vmmv.m	v0, v30
	vlse32.v	v2, (s0), a1, v0.t
	#NO_APP
	.loc	0 128 19                        # source.c:128:19
	#APP
	vmmv.m	v0, v30
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	.loc	0 129 19                        # source.c:129:19
	#APP
	vmmv.m	v0, v30
	vsse32.v	v3, (s0), a1, v0.t
	#NO_APP
	.loc	0 132 19                        # source.c:132:19
	addi	s0, a3, 4
	.loc	0 130 19                        # source.c:130:19
	#APP
	vmnot.m	v31, v28
	#NO_APP
	.loc	0 131 19                        # source.c:131:19
	#APP
	vmand.mm	v30, v29, v31
	#NO_APP
	.loc	0 132 19                        # source.c:132:19
	#APP
	vmmv.m	v0, v30
	vlse32.v	v2, (s0), a1, v0.t
	#NO_APP
	.loc	0 133 19                        # source.c:133:19
	#APP
	vmmv.m	v0, v30
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	.loc	0 134 19                        # source.c:134:19
	#APP
	vmmv.m	v0, v30
	vsse32.v	v3, (s0), a1, v0.t
	#NO_APP
	.loc	0 135 19                        # source.c:135:19
	addi	a3, a3, 68
	#APP
	vmmv.m	v0, v28
	vlse32.v	v2, (a3), a1, v0.t
	#NO_APP
	.loc	0 136 19                        # source.c:136:19
	#APP
	vmmv.m	v0, v28
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	.loc	0 137 19                        # source.c:137:19
	#APP
	vmmv.m	v0, v28
	vsse32.v	v3, (a3), a1, v0.t
	#NO_APP
	.loc	0 32 32                         # source.c:32:32
	addi	a0, a0, 128
	addi	s1, s1, 32
	.loc	0 32 11 is_stmt 0               # source.c:32:11
	bne	a0, a2, .LBB0_4
# %bb.5:                                #   in Loop: Header=BB0_3 Depth=3
	.loc	0 30 34 is_stmt 1               # source.c:30:34
	addi	s6, s6, 1
	.loc	0 30 9 is_stmt 0                # source.c:30:9
	addi	a5, a5, 1024
	addi	a4, a4, 1024
	addi	s7, s7, 256
	bne	s6, s5, .LBB0_3
# %bb.6:                                #   in Loop: Header=BB0_2 Depth=2
	.loc	0 28 32 is_stmt 1               # source.c:28:32
	addi	t6, t6, 1
	.loc	0 28 7 is_stmt 0                # source.c:28:7
	add	s4, s4, t5
	add	s3, s3, t5
	add	s2, s2, t3
	bne	t6, t4, .LBB0_2
# %bb.7:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 26 29 is_stmt 1               # source.c:26:29
	addiw	a6, a6, 1
	.loc	0 26 5 is_stmt 0                # source.c:26:5
	addi	a7, a7, 256
	addi	t0, t0, 256
	addi	t1, t1, 64
	bne	a6, t2, .LBB0_1
# %bb.8:
	.loc	0 151 1 epilogue_begin is_stmt 1 # source.c:151:1
	ld	s0, 56(sp)                      # 8-byte Folded Reload
	ld	s1, 48(sp)                      # 8-byte Folded Reload
	ld	s2, 40(sp)                      # 8-byte Folded Reload
	ld	s3, 32(sp)                      # 8-byte Folded Reload
	ld	s4, 24(sp)                      # 8-byte Folded Reload
	ld	s5, 16(sp)                      # 8-byte Folded Reload
	ld	s6, 8(sp)                       # 8-byte Folded Reload
	ld	s7, 0(sp)                       # 8-byte Folded Reload
	.cfi_restore s0
	.cfi_restore s1
	.cfi_restore s2
	.cfi_restore s3
	.cfi_restore s4
	.cfi_restore s5
	.cfi_restore s6
	.cfi_restore s7
	addi	sp, sp, 64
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

	.type	DY,@object                      # @DY
	.section	.bss.DY,"aw",@nobits
	.globl	DY
	.p2align	2, 0x0
DY:
	.zero	524288
	.size	DY, 524288

	.type	DX,@object                      # @DX
	.section	.bss.DX,"aw",@nobits
	.globl	DX
	.p2align	2, 0x0
DX:
	.zero	2097152
	.size	DX, 2097152

	.type	Y,@object                       # @Y
	.section	.bss.Y,"aw",@nobits
	.globl	Y
	.p2align	2, 0x0
Y:
	.zero	524288
	.size	Y, 524288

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
	.asciz	"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/pool_softmax_reorder_20261117/validation_rvv/eda76c0f415df1ed44db3ac78f4a8702c0b41560bf5d07d08fec9c399eb0b464" # string offset=114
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
	.addrsig_sym DY
	.addrsig_sym DX
	.section	.debug_line,"",@progbits
.Lline_table_start0:
