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
	.file	0 "/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/vggnet_20261116/validation_rvv/0da9c3656b710cfbe381a6d87db567592883ff85c85b66e389d97d6f00b8c4a7" "source.c" md5 0x62d80cdec85d9498c4b5571370016d5a
	.loc	0 28 0                          # source.c:28:0
	.cfi_sections .debug_frame
	.cfi_startproc
# %bb.0:
	addi	sp, sp, -48
	.cfi_def_cfa_offset 48
	sd	ra, 40(sp)                      # 8-byte Folded Spill
	sd	s0, 32(sp)                      # 8-byte Folded Spill
	sd	s1, 24(sp)                      # 8-byte Folded Spill
	sd	s2, 16(sp)                      # 8-byte Folded Spill
	sd	s3, 8(sp)                       # 8-byte Folded Spill
	.cfi_offset ra, -8
	.cfi_offset s0, -16
	.cfi_offset s1, -24
	.cfi_offset s2, -32
	.cfi_offset s3, -40
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(invstd)
.Lpcrel_hi1:
	auipc	a1, %pcrel_hi(running_var)
.Lpcrel_hi2:
	auipc	a2, %pcrel_hi(.LCPI0_0)
	addi	s1, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	s0, a1, %pcrel_lo(.Lpcrel_hi1)
	ld	s2, %pcrel_lo(.Lpcrel_hi2)(a2)
	lui	a0, 260096
	fmv.w.x	fa5, a0
	fsw	fa5, 4(sp)                      # 4-byte Folded Spill
	addi	s3, s1, 2047
	addi	s3, s3, 1
.LBB0_1:                                # =>This Inner Loop Header: Depth=1
.Ltmp0:
	.loc	0 46 31 prologue_end            # source.c:46:31
	lw	a0, 0(s0)
	call	__extendsfdf2
.Ltmp1:
	.loc	0 46 47 is_stmt 0               # source.c:46:47
	mv	a1, s2
	call	__adddf3
.Ltmp2:
	.loc	0 46 31                         # source.c:46:31
	call	__truncdfsf2
.Ltmp3:
	fmv.w.x	fa4, a0
	.loc	0 46 25                         # source.c:46:25
	fsqrt.s	fa5, fa4
	.loc	0 46 23                         # source.c:46:23
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_3
.LBB0_2:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 23                          # source.c:0:23
	flw	fa4, 4(sp)                      # 4-byte Folded Reload
	.loc	0 46 23                         # source.c:46:23
	fdiv.s	fa5, fa4, fa5
	.loc	0 46 16                         # source.c:46:16
	fsw	fa5, 0(s1)
	.loc	0 44 19 is_stmt 1               # source.c:44:19
	addi	s1, s1, 4
	addi	s0, s0, 4
	.loc	0 44 3 is_stmt 0                # source.c:44:3
	bne	s1, s3, .LBB0_1
	j	.LBB0_4
.LBB0_3:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 46 23 is_stmt 1               # source.c:46:23
	fmv.x.w	a0, fa4
	call	sqrtf
.Ltmp4:
	fmv.w.x	fa5, a0
	j	.LBB0_2
.LBB0_4:
.Lpcrel_hi3:
	.loc	0 0 23 is_stmt 0                # source.c:0:23
	auipc	a0, %pcrel_hi(bn_beta)
.Lpcrel_hi4:
	auipc	a1, %pcrel_hi(invstd)
.Lpcrel_hi5:
	auipc	a2, %pcrel_hi(running_mean)
.Lpcrel_hi6:
	auipc	a3, %pcrel_hi(bn_gamma)
.Lpcrel_hi7:
	auipc	a4, %pcrel_hi(I)
.Lpcrel_hi8:
	auipc	a5, %pcrel_hi(Y)
	li	s0, 1
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi3)
	addi	a1, a1, %pcrel_lo(.Lpcrel_hi4)
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi5)
	addi	a3, a3, %pcrel_lo(.Lpcrel_hi6)
	addi	a4, a4, %pcrel_lo(.Lpcrel_hi7)
	addi	a5, a5, %pcrel_lo(.Lpcrel_hi8)
	slli	s0, s0, 11
	lui	a6, 8
	add	a7, a0, s0
.LBB0_5:                                # =>This Inner Loop Header: Depth=1
	.loc	0 55 11 is_stmt 1               # source.c:55:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 60 61                         # source.c:60:61
	flw	fa5, 0(a3)
	.loc	0 60 13 is_stmt 0               # source.c:60:13
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 61 13 is_stmt 1               # source.c:61:13
	#APP
	vlse32.v	v2, (a4), s0
	#NO_APP
	.loc	0 62 61                         # source.c:62:61
	flw	fa5, 0(a2)
	.loc	0 62 13 is_stmt 0               # source.c:62:13
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	.loc	0 63 13 is_stmt 1               # source.c:63:13
	#APP
	vfsub.vv	v4, v2, v3
	#NO_APP
	.loc	0 64 13                         # source.c:64:13
	#APP
	vfmul.vv	v2, v1, v4
	#NO_APP
	.loc	0 65 61                         # source.c:65:61
	flw	fa5, 0(a1)
	.loc	0 65 13 is_stmt 0               # source.c:65:13
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 66 13 is_stmt 1               # source.c:66:13
	#APP
	vfmul.vv	v3, v2, v1
	#NO_APP
	.loc	0 67 61                         # source.c:67:61
	flw	fa5, 0(a0)
	.loc	0 67 13 is_stmt 0               # source.c:67:13
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 68 13 is_stmt 1               # source.c:68:13
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 69 13                         # source.c:69:13
	#APP
	vsse32.v	v2, (a5), s0
	#NO_APP
	.loc	0 60 61                         # source.c:60:61
	flw	fa5, 0(a3)
	.loc	0 61 13                         # source.c:61:13
	add	s1, a4, a6
	.loc	0 60 13                         # source.c:60:13
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 61 13                         # source.c:61:13
	#APP
	vlse32.v	v2, (s1), s0
	#NO_APP
	.loc	0 62 61                         # source.c:62:61
	flw	fa5, 0(a2)
	.loc	0 62 13 is_stmt 0               # source.c:62:13
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	.loc	0 63 13 is_stmt 1               # source.c:63:13
	#APP
	vfsub.vv	v4, v2, v3
	#NO_APP
	.loc	0 64 13                         # source.c:64:13
	#APP
	vfmul.vv	v2, v1, v4
	#NO_APP
	.loc	0 65 61                         # source.c:65:61
	flw	fa5, 0(a1)
	.loc	0 65 13 is_stmt 0               # source.c:65:13
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 66 13 is_stmt 1               # source.c:66:13
	#APP
	vfmul.vv	v3, v2, v1
	#NO_APP
	.loc	0 67 61                         # source.c:67:61
	flw	fa5, 0(a0)
	.loc	0 69 13                         # source.c:69:13
	add	s1, a5, a6
	.loc	0 49 19                         # source.c:49:19
	addi	a1, a1, 4
	addi	a0, a0, 4
	.loc	0 67 13                         # source.c:67:13
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 68 13                         # source.c:68:13
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 69 13                         # source.c:69:13
	#APP
	vsse32.v	v2, (s1), s0
	#NO_APP
	.loc	0 49 19                         # source.c:49:19
	addi	a2, a2, 4
	addi	a3, a3, 4
	addi	a4, a4, 4
	addi	a5, a5, 4
	.loc	0 49 3 is_stmt 0                # source.c:49:3
	bne	a0, a7, .LBB0_5
# %bb.6:
	.loc	0 95 1 epilogue_begin is_stmt 1 # source.c:95:1
	ld	ra, 40(sp)                      # 8-byte Folded Reload
	ld	s0, 32(sp)                      # 8-byte Folded Reload
	ld	s1, 24(sp)                      # 8-byte Folded Reload
	ld	s2, 16(sp)                      # 8-byte Folded Reload
	ld	s3, 8(sp)                       # 8-byte Folded Reload
	.cfi_restore ra
	.cfi_restore s0
	.cfi_restore s1
	.cfi_restore s2
	.cfi_restore s3
	addi	sp, sp, 48
	.cfi_def_cfa_offset 0
	ret
.Ltmp5:
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
	.cfi_endproc
                                        # -- End function
	.type	running_var,@object             # @running_var
	.section	.bss.running_var,"aw",@nobits
	.globl	running_var
	.p2align	2, 0x0
running_var:
	.zero	2048
	.size	running_var, 2048

	.type	invstd,@object                  # @invstd
	.section	.bss.invstd,"aw",@nobits
	.globl	invstd
	.p2align	2, 0x0
invstd:
	.zero	2048
	.size	invstd, 2048

	.type	bn_gamma,@object                # @bn_gamma
	.section	.bss.bn_gamma,"aw",@nobits
	.globl	bn_gamma
	.p2align	2, 0x0
bn_gamma:
	.zero	2048
	.size	bn_gamma, 2048

	.type	I,@object                       # @I
	.section	.bss.I,"aw",@nobits
	.globl	I
	.p2align	2, 0x0
I:
	.zero	65536
	.size	I, 65536

	.type	running_mean,@object            # @running_mean
	.section	.bss.running_mean,"aw",@nobits
	.globl	running_mean
	.p2align	2, 0x0
running_mean:
	.zero	2048
	.size	running_mean, 2048

	.type	bn_beta,@object                 # @bn_beta
	.section	.bss.bn_beta,"aw",@nobits
	.globl	bn_beta
	.p2align	2, 0x0
bn_beta:
	.zero	2048
	.size	bn_beta, 2048

	.type	Y,@object                       # @Y
	.section	.bss.Y,"aw",@nobits
	.globl	Y
	.p2align	2, 0x0
Y:
	.zero	65536
	.size	Y, 65536

	.type	Xnorm,@object                   # @Xnorm
	.section	.bss.Xnorm,"aw",@nobits
	.globl	Xnorm
	.p2align	2, 0x0
Xnorm:
	.zero	65536
	.size	Xnorm, 65536

	.type	DY,@object                      # @DY
	.section	.bss.DY,"aw",@nobits
	.globl	DY
	.p2align	2, 0x0
DY:
	.zero	65536
	.size	DY, 65536

	.type	DX,@object                      # @DX
	.section	.bss.DX,"aw",@nobits
	.globl	DX
	.p2align	2, 0x0
DX:
	.zero	65536
	.size	DX, 65536

	.type	DXnorm,@object                  # @DXnorm
	.section	.bss.DXnorm,"aw",@nobits
	.globl	DXnorm
	.p2align	2, 0x0
DXnorm:
	.zero	65536
	.size	DXnorm, 65536

	.type	bn_mean,@object                 # @bn_mean
	.section	.bss.bn_mean,"aw",@nobits
	.globl	bn_mean
	.p2align	2, 0x0
bn_mean:
	.zero	2048
	.size	bn_mean, 2048

	.type	bn_var,@object                  # @bn_var
	.section	.bss.bn_var,"aw",@nobits
	.globl	bn_var
	.p2align	2, 0x0
bn_var:
	.zero	2048
	.size	bn_var, 2048

	.type	bn_sum,@object                  # @bn_sum
	.section	.bss.bn_sum,"aw",@nobits
	.globl	bn_sum
	.p2align	2, 0x0
bn_sum:
	.zero	2048
	.size	bn_sum, 2048

	.type	bn_sqsum,@object                # @bn_sqsum
	.section	.bss.bn_sqsum,"aw",@nobits
	.globl	bn_sqsum
	.p2align	2, 0x0
bn_sqsum:
	.zero	2048
	.size	bn_sqsum, 2048

	.type	DG,@object                      # @DG
	.section	.bss.DG,"aw",@nobits
	.globl	DG
	.p2align	2, 0x0
DG:
	.zero	2048
	.size	DG, 2048

	.type	DB,@object                      # @DB
	.section	.bss.DB,"aw",@nobits
	.globl	DB
	.p2align	2, 0x0
DB:
	.zero	2048
	.size	DB, 2048

	.type	S1,@object                      # @S1
	.section	.bss.S1,"aw",@nobits
	.globl	S1
	.p2align	2, 0x0
S1:
	.zero	2048
	.size	S1, 2048

	.type	S2,@object                      # @S2
	.section	.bss.S2,"aw",@nobits
	.globl	S2
	.p2align	2, 0x0
S2:
	.zero	2048
	.size	S2, 2048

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
	.asciz	"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/vggnet_20261116/validation_rvv/0da9c3656b710cfbe381a6d87db567592883ff85c85b66e389d97d6f00b8c4a7" # string offset=114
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
