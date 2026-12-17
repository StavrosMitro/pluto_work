	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"source.c"
	.section	.text.kernel,"ax",@progbits
	.globl	kernel                          # -- Begin function kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
.Lfunc_begin0:
	.file	0 "/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/pool_softmax_reorder_20261117/validation_rvv/0c4b139b52517625264d45b17498472682bf80896157a5092dbd7357d5fb8511" "source.c" md5 0x8af5659c0636efd128f7c67c4227c758
	.loc	0 19 0                          # source.c:19:0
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
	li	a5, 0
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(dot)
.Lpcrel_hi1:
	auipc	a2, %pcrel_hi(DY)
.Lpcrel_hi2:
	auipc	a3, %pcrel_hi(Y)
.Lpcrel_hi3:
	auipc	a4, %pcrel_hi(DX)
	addi	a1, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	a7, a2, %pcrel_lo(.Lpcrel_hi1)
	addi	t0, a3, %pcrel_lo(.Lpcrel_hi2)
	addi	t1, a4, %pcrel_lo(.Lpcrel_hi3)
	li	a6, 4
	addi	t2, a1, 128
.LBB0_1:                                # =>This Inner Loop Header: Depth=1
.Ltmp0:
	.loc	0 23 27 prologue_end            # source.c:23:27
	sw	zero, 0(a1)
	.loc	0 42 21                         # source.c:42:21
	add	a0, a7, a5
	.loc	0 43 21                         # source.c:43:21
	add	a3, t0, a5
	.loc	0 33 13                         # source.c:33:13
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 42 21                         # source.c:42:21
	addi	s1, a0, 64
	.loc	0 43 21                         # source.c:43:21
	addi	a4, a3, 64
	.loc	0 42 21                         # source.c:42:21
	addi	s5, a0, 128
	.loc	0 43 21                         # source.c:43:21
	addi	a2, a3, 128
	.loc	0 42 21                         # source.c:42:21
	addi	s3, a0, 192
	.loc	0 43 21                         # source.c:43:21
	addi	s0, a3, 192
	.loc	0 42 21                         # source.c:42:21
	addi	t6, a0, 256
	.loc	0 43 21                         # source.c:43:21
	addi	s4, a3, 256
	.loc	0 42 21                         # source.c:42:21
	addi	t4, a0, 320
	.loc	0 34 54                         # source.c:34:54
	flw	fa5, 0(a1)
	.loc	0 43 21                         # source.c:43:21
	addi	s2, a3, 320
	.loc	0 54 19                         # source.c:54:19
	addi	t3, a0, 384
	.loc	0 55 19                         # source.c:55:19
	addi	t5, a3, 384
	.loc	0 34 13                         # source.c:34:13
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	.loc	0 42 21                         # source.c:42:21
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 43 21                         # source.c:43:21
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	.loc	0 44 21                         # source.c:44:21
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 45 21                         # source.c:45:21
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	.loc	0 42 21                         # source.c:42:21
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	.loc	0 43 21                         # source.c:43:21
	#APP
	vle32.v	v2, (a4)
	#NO_APP
	.loc	0 44 21                         # source.c:44:21
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 45 21                         # source.c:45:21
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	.loc	0 42 21                         # source.c:42:21
	#APP
	vle32.v	v1, (s5)
	#NO_APP
	.loc	0 43 21                         # source.c:43:21
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	.loc	0 44 21                         # source.c:44:21
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 45 21                         # source.c:45:21
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	.loc	0 42 21                         # source.c:42:21
	#APP
	vle32.v	v1, (s3)
	#NO_APP
	.loc	0 43 21                         # source.c:43:21
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	.loc	0 44 21                         # source.c:44:21
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 45 21                         # source.c:45:21
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	.loc	0 42 21                         # source.c:42:21
	#APP
	vle32.v	v1, (t6)
	#NO_APP
	.loc	0 43 21                         # source.c:43:21
	#APP
	vle32.v	v2, (s4)
	#NO_APP
	.loc	0 44 21                         # source.c:44:21
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 45 21                         # source.c:45:21
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	.loc	0 42 21                         # source.c:42:21
	#APP
	vle32.v	v1, (t4)
	#NO_APP
	.loc	0 43 21                         # source.c:43:21
	#APP
	vle32.v	v2, (s2)
	#NO_APP
	.loc	0 44 21                         # source.c:44:21
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 45 21                         # source.c:45:21
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	.loc	0 52 17                         # source.c:52:17
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	.loc	0 54 19                         # source.c:54:19
	#APP
	vle32.v	v1, (t3)
	#NO_APP
	.loc	0 55 19                         # source.c:55:19
	#APP
	vle32.v	v2, (t5)
	#NO_APP
	.loc	0 56 19                         # source.c:56:19
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 57 19                         # source.c:57:19
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	.loc	0 62 13                         # source.c:62:13
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 0(a1)
	.loc	0 81 15                         # source.c:81:15
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 86 17                         # source.c:86:17
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 87 17                         # source.c:87:17
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	.loc	0 88 65                         # source.c:88:65
	flw	fa5, 0(a1)
	.loc	0 91 17                         # source.c:91:17
	add	a0, t1, a5
	.loc	0 88 17                         # source.c:88:17
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	.loc	0 89 17                         # source.c:89:17
	#APP
	vfsub.vv	v4, v2, v3
	#NO_APP
	.loc	0 90 17                         # source.c:90:17
	#APP
	vfmul.vv	v2, v1, v4
	#NO_APP
	.loc	0 91 17                         # source.c:91:17
	#APP
	vse32.v	v2, (a0)
	#NO_APP
	.loc	0 86 17                         # source.c:86:17
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 87 17                         # source.c:87:17
	#APP
	vle32.v	v2, (s1)
	#NO_APP
	.loc	0 88 65                         # source.c:88:65
	flw	fa5, 0(a1)
	.loc	0 91 17                         # source.c:91:17
	addi	a3, a0, 64
	.loc	0 88 17                         # source.c:88:17
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	.loc	0 89 17                         # source.c:89:17
	#APP
	vfsub.vv	v4, v2, v3
	#NO_APP
	.loc	0 90 17                         # source.c:90:17
	#APP
	vfmul.vv	v2, v1, v4
	#NO_APP
	.loc	0 91 17                         # source.c:91:17
	#APP
	vse32.v	v2, (a3)
	#NO_APP
	.loc	0 86 17                         # source.c:86:17
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 87 17                         # source.c:87:17
	#APP
	vle32.v	v2, (s5)
	#NO_APP
	.loc	0 88 65                         # source.c:88:65
	flw	fa5, 0(a1)
	.loc	0 91 17                         # source.c:91:17
	addi	a2, a0, 128
	.loc	0 88 17                         # source.c:88:17
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	.loc	0 89 17                         # source.c:89:17
	#APP
	vfsub.vv	v4, v2, v3
	#NO_APP
	.loc	0 90 17                         # source.c:90:17
	#APP
	vfmul.vv	v2, v1, v4
	#NO_APP
	.loc	0 91 17                         # source.c:91:17
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	.loc	0 86 17                         # source.c:86:17
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	.loc	0 87 17                         # source.c:87:17
	#APP
	vle32.v	v2, (s3)
	#NO_APP
	.loc	0 88 65                         # source.c:88:65
	flw	fa5, 0(a1)
	.loc	0 91 17                         # source.c:91:17
	addi	a2, a0, 192
	.loc	0 88 17                         # source.c:88:17
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	.loc	0 89 17                         # source.c:89:17
	#APP
	vfsub.vv	v4, v2, v3
	#NO_APP
	.loc	0 90 17                         # source.c:90:17
	#APP
	vfmul.vv	v2, v1, v4
	#NO_APP
	.loc	0 91 17                         # source.c:91:17
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	.loc	0 86 17                         # source.c:86:17
	#APP
	vle32.v	v1, (s4)
	#NO_APP
	.loc	0 87 17                         # source.c:87:17
	#APP
	vle32.v	v2, (t6)
	#NO_APP
	.loc	0 88 65                         # source.c:88:65
	flw	fa5, 0(a1)
	.loc	0 91 17                         # source.c:91:17
	addi	a2, a0, 256
	.loc	0 88 17                         # source.c:88:17
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	.loc	0 89 17                         # source.c:89:17
	#APP
	vfsub.vv	v4, v2, v3
	#NO_APP
	.loc	0 90 17                         # source.c:90:17
	#APP
	vfmul.vv	v2, v1, v4
	#NO_APP
	.loc	0 91 17                         # source.c:91:17
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	.loc	0 86 17                         # source.c:86:17
	#APP
	vle32.v	v1, (s2)
	#NO_APP
	.loc	0 87 17                         # source.c:87:17
	#APP
	vle32.v	v2, (t4)
	#NO_APP
	.loc	0 88 65                         # source.c:88:65
	flw	fa5, 0(a1)
	.loc	0 91 17                         # source.c:91:17
	addi	a2, a0, 320
	.loc	0 88 17                         # source.c:88:17
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	.loc	0 89 17                         # source.c:89:17
	#APP
	vfsub.vv	v4, v2, v3
	#NO_APP
	.loc	0 90 17                         # source.c:90:17
	#APP
	vfmul.vv	v2, v1, v4
	#NO_APP
	.loc	0 91 17                         # source.c:91:17
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	.loc	0 99 13                         # source.c:99:13
	#APP
	vsetvli	a2, a6, e32, m1, ta, ma
	#NO_APP
	.loc	0 101 15                        # source.c:101:15
	#APP
	vle32.v	v1, (t5)
	#NO_APP
	.loc	0 102 15                        # source.c:102:15
	#APP
	vle32.v	v2, (t3)
	#NO_APP
	.loc	0 103 63                        # source.c:103:63
	flw	fa5, 0(a1)
	.loc	0 103 15 is_stmt 0              # source.c:103:15
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	.loc	0 104 15 is_stmt 1              # source.c:104:15
	#APP
	vfsub.vv	v4, v2, v3
	#NO_APP
	.loc	0 105 15                        # source.c:105:15
	#APP
	vfmul.vv	v2, v1, v4
	#NO_APP
	.loc	0 106 15                        # source.c:106:15
	addi	a0, a0, 384
	#APP
	vse32.v	v2, (a0)
	#NO_APP
	.loc	0 20 47                         # source.c:20:47
	addi	a1, a1, 4
	addi	a5, a5, 400
	.loc	0 20 3 is_stmt 0                # source.c:20:3
	bne	a1, t2, .LBB0_1
# %bb.2:
	.loc	0 115 1 epilogue_begin is_stmt 1 # source.c:115:1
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
	.type	dot,@object                     # @dot
	.section	.bss.dot,"aw",@nobits
	.globl	dot
	.p2align	2, 0x0
dot:
	.zero	128
	.size	dot, 128

	.type	DY,@object                      # @DY
	.section	.bss.DY,"aw",@nobits
	.globl	DY
	.p2align	2, 0x0
DY:
	.zero	12800
	.size	DY, 12800

	.type	Y,@object                       # @Y
	.section	.bss.Y,"aw",@nobits
	.globl	Y
	.p2align	2, 0x0
Y:
	.zero	12800
	.size	Y, 12800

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
	.asciz	"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/pool_softmax_reorder_20261117/validation_rvv/0c4b139b52517625264d45b17498472682bf80896157a5092dbd7357d5fb8511" # string offset=114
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
	.addrsig_sym DY
	.addrsig_sym Y
	.addrsig_sym DX
	.section	.debug_line,"",@progbits
.Lline_table_start0:
