	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"source.c"
	.section	.text.kernel,"ax",@progbits
	.globl	kernel                          # -- Begin function kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
.Lfunc_begin0:
	.file	0 "/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/softmax_original_20261117/validation_rvv/0a4e302164f9d29ca8adfd5cdf898581db65473b35c9ae3567c8bfaaeb2cbdd0" "source.c" md5 0x4956e7550288f27d7124da30595516bc
	.loc	0 11 0                          # source.c:11:0
	.cfi_sections .debug_frame
	.cfi_startproc
# %bb.0:
	li	t4, 0
.Lpcrel_hi0:
	auipc	a2, %pcrel_hi(DY)
.Lpcrel_hi1:
	auipc	a3, %pcrel_hi(DX)
	lui	a4, 260096
	li	a1, 100
	li	a6, 4
	li	a7, 96
	addi	t2, a2, %pcrel_lo(.Lpcrel_hi0)
	addi	t0, a3, %pcrel_lo(.Lpcrel_hi1)
	fmv.w.x	fa5, a4
	addi	t3, t0, 384
	addi	t1, t2, 384
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
	li	a3, 0
.Ltmp0:
	.loc	0 27 13 prologue_end            # source.c:27:13
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	fcvt.s.wu	fa4, t4
	slli	a4, t4, 2
	add	a4, a4, t2
	mv	a5, t0
	mv	a2, t2
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	.loc	0 32 15                         # source.c:32:15
	#APP
	vid.v	v1
	vadd.vx	v1, v1, a3
	vfcvt.f.x.v	v1, v1
	#NO_APP
	.loc	0 33 15                         # source.c:33:15
	#APP
	vfmv.v.f	v2, fa4
	#NO_APP
	.loc	0 34 15                         # source.c:34:15
	#APP
	vmfeq.vv	v31, v1, v2
	#NO_APP
	.loc	0 35 15                         # source.c:35:15
	#APP
	vmnot.m	v30, v31
	#NO_APP
	.loc	0 36 15                         # source.c:36:15
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	.loc	0 37 15                         # source.c:37:15
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	.loc	0 38 15                         # source.c:38:15
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	.loc	0 39 63                         # source.c:39:63
	flw	fa3, 0(a4)
	.loc	0 39 15 is_stmt 0               # source.c:39:15
	#APP
	vfmv.v.f	v4, fa3
	#NO_APP
	.loc	0 40 15 is_stmt 1               # source.c:40:15
	#APP
	vmmv.m	v0, v31
	vfsub.vv	v5, v3, v4, v0.t
	#NO_APP
	.loc	0 41 15                         # source.c:41:15
	#APP
	vmmv.m	v0, v31
	vfmul.vv	v3, v2, v5, v0.t
	#NO_APP
	.loc	0 42 15                         # source.c:42:15
	#APP
	vmmv.m	v0, v31
	vfadd.vv	v5, v1, v3, v0.t
	#NO_APP
	.loc	0 43 15                         # source.c:43:15
	#APP
	vmmv.m	v0, v30
	vfmul.vv	v3, v2, v4, v0.t
	#NO_APP
	.loc	0 44 15                         # source.c:44:15
	#APP
	vmmv.m	v0, v30
	vfsub.vv	v2, v1, v3, v0.t
	#NO_APP
	.loc	0 45 15                         # source.c:45:15
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v1, v2, v5, v0
	#NO_APP
	.loc	0 46 15                         # source.c:46:15
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	.loc	0 28 28                         # source.c:28:28
	addi	a2, a2, 64
	addi	a5, a5, 64
	addi	a0, a3, 28
	.loc	0 28 11 is_stmt 0               # source.c:28:11
	addi	a3, a3, 16
	bltu	a0, a1, .LBB0_2
# %bb.3:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 54 11 is_stmt 1               # source.c:54:11
	#APP
	vsetvli	a0, a6, e32, m1, ta, ma
	#NO_APP
	.loc	0 56 13                         # source.c:56:13
	#APP
	vid.v	v1
	vadd.vx	v1, v1, a7
	vfcvt.f.x.v	v1, v1
	#NO_APP
	.loc	0 57 13                         # source.c:57:13
	#APP
	vfmv.v.f	v2, fa4
	#NO_APP
	.loc	0 58 13                         # source.c:58:13
	#APP
	vmfeq.vv	v31, v1, v2
	#NO_APP
	.loc	0 59 13                         # source.c:59:13
	#APP
	vmnot.m	v30, v31
	#NO_APP
	.loc	0 60 13                         # source.c:60:13
	#APP
	vle32.v	v1, (t3)
	#NO_APP
	.loc	0 61 13                         # source.c:61:13
	#APP
	vle32.v	v2, (t1)
	#NO_APP
	.loc	0 62 13                         # source.c:62:13
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	.loc	0 63 61                         # source.c:63:61
	flw	fa4, 0(a4)
	.loc	0 63 13 is_stmt 0               # source.c:63:13
	#APP
	vfmv.v.f	v4, fa4
	#NO_APP
	.loc	0 64 13 is_stmt 1               # source.c:64:13
	#APP
	vmmv.m	v0, v31
	vfsub.vv	v5, v3, v4, v0.t
	#NO_APP
	.loc	0 65 13                         # source.c:65:13
	#APP
	vmmv.m	v0, v31
	vfmul.vv	v3, v2, v5, v0.t
	#NO_APP
	.loc	0 66 13                         # source.c:66:13
	#APP
	vmmv.m	v0, v31
	vfadd.vv	v5, v1, v3, v0.t
	#NO_APP
	.loc	0 67 13                         # source.c:67:13
	#APP
	vmmv.m	v0, v30
	vfmul.vv	v3, v2, v4, v0.t
	#NO_APP
	.loc	0 68 13                         # source.c:68:13
	#APP
	vmmv.m	v0, v30
	vfsub.vv	v2, v1, v3, v0.t
	#NO_APP
	.loc	0 69 13                         # source.c:69:13
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v1, v2, v5, v0
	#NO_APP
	.loc	0 70 13                         # source.c:70:13
	#APP
	vse32.v	v1, (t3)
	#NO_APP
	.loc	0 19 30                         # source.c:19:30
	addi	t4, t4, 1
	.loc	0 19 5 is_stmt 0                # source.c:19:5
	bne	t4, a1, .LBB0_1
# %bb.4:
	.loc	0 89 11 is_stmt 1               # source.c:89:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
.Lpcrel_hi2:
	.loc	0 94 13                         # source.c:94:13
	auipc	a0, %pcrel_hi(DX)
	lui	a1, 273536
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi2)
	fmv.w.x	fa5, a1
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a1, a0, 64
	.loc	0 95 13                         # source.c:95:13
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 96 13                         # source.c:96:13
	#APP
	vfdiv.vv	v3, v1, v2
	#NO_APP
	.loc	0 97 13                         # source.c:97:13
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	.loc	0 94 13                         # source.c:94:13
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 95 13                         # source.c:95:13
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 96 13                         # source.c:96:13
	#APP
	vfdiv.vv	v3, v1, v2
	#NO_APP
	.loc	0 97 13                         # source.c:97:13
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	.loc	0 94 13                         # source.c:94:13
	addi	a1, a0, 128
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 95 13                         # source.c:95:13
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 96 13                         # source.c:96:13
	#APP
	vfdiv.vv	v3, v1, v2
	#NO_APP
	.loc	0 97 13                         # source.c:97:13
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	.loc	0 94 13                         # source.c:94:13
	addi	a1, a0, 192
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 95 13                         # source.c:95:13
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 96 13                         # source.c:96:13
	#APP
	vfdiv.vv	v3, v1, v2
	#NO_APP
	.loc	0 97 13                         # source.c:97:13
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	.loc	0 94 13                         # source.c:94:13
	addi	a1, a0, 256
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 95 13                         # source.c:95:13
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 96 13                         # source.c:96:13
	#APP
	vfdiv.vv	v3, v1, v2
	#NO_APP
	.loc	0 97 13                         # source.c:97:13
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	.loc	0 94 13                         # source.c:94:13
	addi	a1, a0, 320
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 95 13                         # source.c:95:13
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 96 13                         # source.c:96:13
	#APP
	vfdiv.vv	v3, v1, v2
	#NO_APP
	.loc	0 97 13                         # source.c:97:13
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	li	a1, 4
	.loc	0 105 9                         # source.c:105:9
	#APP
	vsetvli	a1, a1, e32, m1, ta, ma
	#NO_APP
	.loc	0 107 11                        # source.c:107:11
	addi	a0, a0, 384
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 108 11                        # source.c:108:11
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 109 11                        # source.c:109:11
	#APP
	vfdiv.vv	v3, v1, v2
	#NO_APP
	.loc	0 110 11                        # source.c:110:11
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	.loc	0 116 1                         # source.c:116:1
	ret
.Ltmp1:
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
	.cfi_endproc
                                        # -- End function
	.type	DX,@object                      # @DX
	.section	.bss.DX,"aw",@nobits
	.globl	DX
	.p2align	2, 0x0
DX:
	.zero	12800
	.size	DX, 12800

	.type	DY,@object                      # @DY
	.section	.bss.DY,"aw",@nobits
	.globl	DY
	.p2align	2, 0x0
DY:
	.zero	12800
	.size	DY, 12800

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
	.asciz	"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/softmax_original_20261117/validation_rvv/0a4e302164f9d29ca8adfd5cdf898581db65473b35c9ae3567c8bfaaeb2cbdd0" # string offset=114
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
	.addrsig_sym DX
	.addrsig_sym DY
	.section	.debug_line,"",@progbits
.Lline_table_start0:
