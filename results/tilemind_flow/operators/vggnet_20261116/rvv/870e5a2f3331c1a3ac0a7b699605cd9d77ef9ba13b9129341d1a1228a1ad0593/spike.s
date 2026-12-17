	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"source.c"
	.section	.text.kernel,"ax",@progbits
	.globl	kernel                          # -- Begin function kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
.Lfunc_begin0:
	.file	0 "/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/vggnet_20261116/validation_rvv/870e5a2f3331c1a3ac0a7b699605cd9d77ef9ba13b9129341d1a1228a1ad0593" "source.c" md5 0x7cee264e5d4bae4cdcce09471b82227b
	.loc	0 20 0                          # source.c:20:0
	.cfi_sections .debug_frame
	.cfi_startproc
# %bb.0:
	li	a5, 0
	li	a1, 32
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(Y)
.Lpcrel_hi1:
	auipc	a2, %pcrel_hi(onehot)
	lui	a3, 249856
.Lpcrel_hi2:
	auipc	a4, %pcrel_hi(DX)
	addi	a7, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	t0, a2, %pcrel_lo(.Lpcrel_hi1)
	fmv.w.x	fa5, a3
	addi	t1, a4, %pcrel_lo(.Lpcrel_hi2)
	li	a6, 4
.LBB0_1:                                # =>This Inner Loop Header: Depth=1
.Ltmp0:
	.loc	0 33 11 prologue_end            # source.c:33:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 38 13                         # source.c:38:13
	add	a2, a7, a5
	.loc	0 39 13                         # source.c:39:13
	add	a3, t0, a5
	.loc	0 43 13                         # source.c:43:13
	add	a0, t1, a5
	.loc	0 38 13                         # source.c:38:13
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a4, a2, 64
	.loc	0 39 13                         # source.c:39:13
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	.loc	0 40 13                         # source.c:40:13
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 41 13                         # source.c:41:13
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 42 13                         # source.c:42:13
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 43 13                         # source.c:43:13
	#APP
	vse32.v	v2, (a0)
	#NO_APP
	.loc	0 38 13                         # source.c:38:13
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 39 13                         # source.c:39:13
	addi	a4, a3, 64
	#APP
	vle32.v	v2, (a4)
	#NO_APP
	.loc	0 43 13                         # source.c:43:13
	addi	a4, a0, 64
	.loc	0 40 13                         # source.c:40:13
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 41 13                         # source.c:41:13
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 42 13                         # source.c:42:13
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 43 13                         # source.c:43:13
	#APP
	vse32.v	v2, (a4)
	#NO_APP
	.loc	0 38 13                         # source.c:38:13
	addi	a4, a2, 128
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 39 13                         # source.c:39:13
	addi	a4, a3, 128
	#APP
	vle32.v	v2, (a4)
	#NO_APP
	.loc	0 43 13                         # source.c:43:13
	addi	a4, a0, 128
	.loc	0 40 13                         # source.c:40:13
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 41 13                         # source.c:41:13
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 42 13                         # source.c:42:13
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 43 13                         # source.c:43:13
	#APP
	vse32.v	v2, (a4)
	#NO_APP
	.loc	0 38 13                         # source.c:38:13
	addi	a4, a2, 192
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 39 13                         # source.c:39:13
	addi	a4, a3, 192
	#APP
	vle32.v	v2, (a4)
	#NO_APP
	.loc	0 43 13                         # source.c:43:13
	addi	a4, a0, 192
	.loc	0 40 13                         # source.c:40:13
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 41 13                         # source.c:41:13
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 42 13                         # source.c:42:13
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 43 13                         # source.c:43:13
	#APP
	vse32.v	v2, (a4)
	#NO_APP
	.loc	0 38 13                         # source.c:38:13
	addi	a4, a2, 256
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 39 13                         # source.c:39:13
	addi	a4, a3, 256
	#APP
	vle32.v	v2, (a4)
	#NO_APP
	.loc	0 43 13                         # source.c:43:13
	addi	a4, a0, 256
	.loc	0 40 13                         # source.c:40:13
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 41 13                         # source.c:41:13
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 42 13                         # source.c:42:13
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 43 13                         # source.c:43:13
	#APP
	vse32.v	v2, (a4)
	#NO_APP
	.loc	0 38 13                         # source.c:38:13
	addi	a4, a2, 320
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 39 13                         # source.c:39:13
	addi	a4, a3, 320
	#APP
	vle32.v	v2, (a4)
	#NO_APP
	.loc	0 43 13                         # source.c:43:13
	addi	a4, a0, 320
	.loc	0 53 11                         # source.c:53:11
	addi	a2, a2, 384
	.loc	0 54 11                         # source.c:54:11
	addi	a3, a3, 384
	.loc	0 40 13                         # source.c:40:13
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 41 13                         # source.c:41:13
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 42 13                         # source.c:42:13
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 43 13                         # source.c:43:13
	#APP
	vse32.v	v2, (a4)
	#NO_APP
	.loc	0 51 9                          # source.c:51:9
	#APP
	vsetvli	a4, a6, e32, m1, ta, ma
	#NO_APP
	.loc	0 53 11                         # source.c:53:11
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 54 11                         # source.c:54:11
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	.loc	0 55 11                         # source.c:55:11
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 56 11                         # source.c:56:11
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 57 11                         # source.c:57:11
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 58 11                         # source.c:58:11
	addi	a0, a0, 384
	#APP
	vse32.v	v2, (a0)
	#NO_APP
	.loc	0 27 19                         # source.c:27:19
	addi	a1, a1, -1
	addi	a5, a5, 400
	.loc	0 27 3 is_stmt 0                # source.c:27:3
	bnez	a1, .LBB0_1
# %bb.2:
	.loc	0 65 1 is_stmt 1                # source.c:65:1
	ret
.Ltmp1:
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
	.cfi_endproc
                                        # -- End function
	.type	Y,@object                       # @Y
	.section	.bss.Y,"aw",@nobits
	.globl	Y
	.p2align	2, 0x0
Y:
	.zero	12800
	.size	Y, 12800

	.type	onehot,@object                  # @onehot
	.section	.bss.onehot,"aw",@nobits
	.globl	onehot
	.p2align	2, 0x0
onehot:
	.zero	12800
	.size	onehot, 12800

	.type	DX,@object                      # @DX
	.section	.bss.DX,"aw",@nobits
	.globl	DX
	.p2align	2, 0x0
DX:
	.zero	12800
	.size	DX, 12800

	.type	I,@object                       # @I
	.section	.bss.I,"aw",@nobits
	.globl	I
	.p2align	2, 0x0
I:
	.zero	12800
	.size	I, 12800

	.type	E,@object                       # @E
	.section	.bss.E,"aw",@nobits
	.globl	E
	.p2align	2, 0x0
E:
	.zero	12800
	.size	E, 12800

	.type	DY,@object                      # @DY
	.section	.bss.DY,"aw",@nobits
	.globl	DY
	.p2align	2, 0x0
DY:
	.zero	12800
	.size	DY, 12800

	.type	maximum,@object                 # @maximum
	.section	.bss.maximum,"aw",@nobits
	.globl	maximum
	.p2align	2, 0x0
maximum:
	.zero	128
	.size	maximum, 128

	.type	total,@object                   # @total
	.section	.bss.total,"aw",@nobits
	.globl	total
	.p2align	2, 0x0
total:
	.zero	128
	.size	total, 128

	.type	dot,@object                     # @dot
	.section	.bss.dot,"aw",@nobits
	.globl	dot
	.p2align	2, 0x0
dot:
	.zero	128
	.size	dot, 128

	.type	loss,@object                    # @loss
	.section	.bss.loss,"aw",@nobits
	.globl	loss
	.p2align	2, 0x0
loss:
	.zero	128
	.size	loss, 128

	.type	labels,@object                  # @labels
	.section	.bss.labels,"aw",@nobits
	.globl	labels
	.p2align	2, 0x0
labels:
	.zero	128
	.size	labels, 128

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
	.asciz	"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/vggnet_20261116/validation_rvv/870e5a2f3331c1a3ac0a7b699605cd9d77ef9ba13b9129341d1a1228a1ad0593" # string offset=114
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
	.addrsig_sym Y
	.addrsig_sym onehot
	.addrsig_sym DX
	.section	.debug_line,"",@progbits
.Lline_table_start0:
