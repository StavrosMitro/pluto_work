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
	.file	0 "/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/vggnet_20261116/validation_rvv/9a183cf96aae1ad46b3ff7a75f7998f7e3d63238051666d1da3446ee2bed419a" "source.c" md5 0x5f53f800b8d4602dbdb2d043f38a0589
	.loc	0 13 0                          # source.c:13:0
	.cfi_sections .debug_frame
	.cfi_startproc
# %bb.0:
	addi	sp, sp, -160
	.cfi_def_cfa_offset 160
	sd	ra, 152(sp)                     # 8-byte Folded Spill
	sd	s0, 144(sp)                     # 8-byte Folded Spill
	sd	s1, 136(sp)                     # 8-byte Folded Spill
	sd	s2, 128(sp)                     # 8-byte Folded Spill
	sd	s3, 120(sp)                     # 8-byte Folded Spill
	sd	s4, 112(sp)                     # 8-byte Folded Spill
	sd	s5, 104(sp)                     # 8-byte Folded Spill
	sd	s6, 96(sp)                      # 8-byte Folded Spill
	sd	s7, 88(sp)                      # 8-byte Folded Spill
	sd	s8, 80(sp)                      # 8-byte Folded Spill
	sd	s9, 72(sp)                      # 8-byte Folded Spill
	sd	s10, 64(sp)                     # 8-byte Folded Spill
	sd	s11, 56(sp)                     # 8-byte Folded Spill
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
	li	s10, 0
	li	a4, 0
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(I)
	lui	a1, 1
.Lpcrel_hi1:
	auipc	a2, %pcrel_hi(DX)
.Ltmp0:
	.loc	0 28 7 prologue_end             # source.c:28:7
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	s3, 4
.Lpcrel_hi2:
	auipc	s1, %pcrel_hi(DY)
	li	a3, 256
	li	a7, 128
	lui	a5, 2
	li	s11, 32
	lui	s4, 32
	lui	t0, 8
	addi	t1, a0, %pcrel_lo(.Lpcrel_hi0)
	addiw	t6, a1, 128
	addi	t2, a2, %pcrel_lo(.Lpcrel_hi1)
	addi	t3, s1, %pcrel_lo(.Lpcrel_hi2)
	add	t4, t1, t6
	add	t6, t6, t2
.Lpcrel_hi3:
	auipc	a6, %pcrel_hi(.LCPI0_0)
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
	.loc	0 0 7 is_stmt 0                 # source.c:0:7
	sd	a4, 40(sp)                      # 8-byte Folded Spill
	sd	t3, 16(sp)                      # 8-byte Folded Spill
	sd	t2, 24(sp)                      # 8-byte Folded Spill
	sd	t1, 32(sp)                      # 8-byte Folded Spill
	mv	t5, t6
	sd	t4, 8(sp)                       # 8-byte Folded Spill
	sd	s10, 48(sp)                     # 8-byte Folded Spill
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
	li	ra, 0
	mv	s5, t3
	mv	s6, t2
	mv	s7, t1
	mv	s8, t5
	mv	s9, t4
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_4 Depth 4
	li	s2, 16
	mv	a2, s5
	mv	s1, s6
	mv	a0, s7
	mv	a1, s8
	mv	s0, s9
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, %pcrel_lo(.Lpcrel_hi3)(a6)
	.loc	0 44 23 is_stmt 1               # source.c:44:23
	#APP
	vlse32.v	v1, (a0), a3
	#NO_APP
	.loc	0 47 23                         # source.c:47:23
	addi	a4, s0, -128
	.loc	0 45 23                         # source.c:45:23
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 46 23                         # source.c:46:23
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	.loc	0 47 23                         # source.c:47:23
	#APP
	vlse32.v	v3, (a4), a3
	#NO_APP
	.loc	0 52 23                         # source.c:52:23
	addi	a4, a0, 128
	.loc	0 48 23                         # source.c:48:23
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v4, v2, v1, v0
	#NO_APP
	.loc	0 49 23                         # source.c:49:23
	#APP
	vmflt.vv	v30, v4, v3
	#NO_APP
	.loc	0 50 23                         # source.c:50:23
	#APP
	vmnot.m	v29, v30
	#NO_APP
	.loc	0 51 23                         # source.c:51:23
	#APP
	vmand.mm	v28, v31, v29
	#NO_APP
	.loc	0 52 23                         # source.c:52:23
	#APP
	vlse32.v	v1, (a4), a3
	#NO_APP
	.loc	0 75 23                         # source.c:75:23
	addi	a4, a1, -128
	.loc	0 53 23                         # source.c:53:23
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v2, v4, v3, v0
	#NO_APP
	.loc	0 54 23                         # source.c:54:23
	#APP
	vmflt.vv	v29, v2, v1
	#NO_APP
	.loc	0 55 23                         # source.c:55:23
	#APP
	vmnot.m	v27, v29
	#NO_APP
	.loc	0 56 23                         # source.c:56:23
	#APP
	vmand.mm	v26, v28, v27
	#NO_APP
	.loc	0 57 23                         # source.c:57:23
	#APP
	vlse32.v	v3, (s0), a3
	#NO_APP
	.loc	0 58 23                         # source.c:58:23
	#APP
	vmmv.m	v0, v29
	vmerge.vvm	v4, v2, v1, v0
	#NO_APP
	.loc	0 59 23                         # source.c:59:23
	#APP
	vmflt.vv	v28, v4, v3
	#NO_APP
	.loc	0 60 23                         # source.c:60:23
	#APP
	vmnot.m	v27, v28
	#NO_APP
	.loc	0 61 23                         # source.c:61:23
	#APP
	vmand.mm	v25, v26, v27
	#NO_APP
	.loc	0 62 23                         # source.c:62:23
	#APP
	vmor.mm	v27, v31, v30
	#NO_APP
	.loc	0 63 23                         # source.c:63:23
	#APP
	vmor.mm	v31, v27, v29
	#NO_APP
	.loc	0 64 23                         # source.c:64:23
	#APP
	vmor.mm	v27, v31, v28
	#NO_APP
	.loc	0 65 23                         # source.c:65:23
	#APP
	vmnot.m	v31, v27
	#NO_APP
	.loc	0 66 23                         # source.c:66:23
	#APP
	vmor.mm	v27, v25, v31
	#NO_APP
	.loc	0 67 23                         # source.c:67:23
	#APP
	vlse32.v	v1, (a2), a7
	#NO_APP
	.loc	0 68 23                         # source.c:68:23
	#APP
	vmmv.m	v0, v27
	vlse32.v	v2, (s1), a3, v0.t
	#NO_APP
	.loc	0 69 23                         # source.c:69:23
	#APP
	vmmv.m	v0, v27
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	.loc	0 70 23                         # source.c:70:23
	#APP
	vmmv.m	v0, v27
	vsse32.v	v3, (s1), a3, v0.t
	#NO_APP
	.loc	0 71 23                         # source.c:71:23
	#APP
	vmnot.m	v31, v29
	#NO_APP
	.loc	0 72 23                         # source.c:72:23
	#APP
	vmand.mm	v27, v30, v31
	#NO_APP
	.loc	0 73 23                         # source.c:73:23
	#APP
	vmnot.m	v31, v28
	#NO_APP
	.loc	0 74 23                         # source.c:74:23
	#APP
	vmand.mm	v30, v27, v31
	#NO_APP
	.loc	0 75 23                         # source.c:75:23
	#APP
	vmmv.m	v0, v30
	vlse32.v	v2, (a4), a3, v0.t
	#NO_APP
	.loc	0 76 23                         # source.c:76:23
	#APP
	vmmv.m	v0, v30
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	.loc	0 77 23                         # source.c:77:23
	#APP
	vmmv.m	v0, v30
	vsse32.v	v3, (a4), a3, v0.t
	#NO_APP
	.loc	0 80 23                         # source.c:80:23
	addi	a4, s1, 128
	.loc	0 38 33                         # source.c:38:33
	add	a0, a0, a5
	add	s0, s0, a5
	.loc	0 78 23                         # source.c:78:23
	#APP
	vmnot.m	v31, v28
	#NO_APP
	.loc	0 79 23                         # source.c:79:23
	#APP
	vmand.mm	v30, v29, v31
	#NO_APP
	.loc	0 80 23                         # source.c:80:23
	#APP
	vmmv.m	v0, v30
	vlse32.v	v2, (a4), a3, v0.t
	#NO_APP
	.loc	0 81 23                         # source.c:81:23
	#APP
	vmmv.m	v0, v30
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	.loc	0 82 23                         # source.c:82:23
	#APP
	vmmv.m	v0, v30
	vsse32.v	v3, (a4), a3, v0.t
	#NO_APP
	.loc	0 83 23                         # source.c:83:23
	#APP
	vmmv.m	v0, v28
	vlse32.v	v2, (a1), a3, v0.t
	#NO_APP
	.loc	0 84 23                         # source.c:84:23
	#APP
	vmmv.m	v0, v28
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	.loc	0 85 23                         # source.c:85:23
	#APP
	vmmv.m	v0, v28
	vsse32.v	v3, (a1), a3, v0.t
	#NO_APP
	.loc	0 38 33                         # source.c:38:33
	add	a1, a1, a5
	add	s1, s1, a5
	addi	a2, a2, 2047
	addi	s2, s2, -1
	addi	a2, a2, 1
	.loc	0 38 17 is_stmt 0               # source.c:38:17
	bnez	s2, .LBB0_4
# %bb.5:                                #   in Loop: Header=BB0_3 Depth=3
	.loc	0 35 38 is_stmt 1               # source.c:35:38
	addi	ra, ra, 1
	.loc	0 35 13 is_stmt 0               # source.c:35:13
	addi	s9, s9, 4
	addi	s8, s8, 4
	addi	s7, s7, 4
	addi	s6, s6, 4
	addi	s5, s5, 4
	bne	ra, s11, .LBB0_3
# %bb.6:                                #   in Loop: Header=BB0_2 Depth=2
	.loc	0 32 51 is_stmt 1               # source.c:32:51
	addi	s10, s10, 1
	.loc	0 32 9 is_stmt 0                # source.c:32:9
	add	t4, t4, s4
	add	t5, t5, s4
	add	t1, t1, s4
	add	t2, t2, s4
	add	t3, t3, t0
	bne	s10, s3, .LBB0_2
# %bb.7:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 9                           # source.c:0:9
	ld	a4, 40(sp)                      # 8-byte Folded Reload
	.loc	0 29 23 is_stmt 1               # source.c:29:23
	addiw	a4, a4, 1
	ld	s10, 48(sp)                     # 8-byte Folded Reload
	.loc	0 29 5 is_stmt 0                # source.c:29:5
	addi	s10, s10, 4
	addi	s3, s3, 4
	ld	t4, 8(sp)                       # 8-byte Folded Reload
	lui	a0, 128
	add	t4, t4, a0
	add	t6, t6, a0
	ld	t1, 32(sp)                      # 8-byte Folded Reload
	add	t1, t1, a0
	ld	t2, 24(sp)                      # 8-byte Folded Reload
	add	t2, t2, a0
	ld	t3, 16(sp)                      # 8-byte Folded Reload
	add	t3, t3, s4
	li	a0, 8
	bne	a4, a0, .LBB0_1
# %bb.8:
	.loc	0 101 1 epilogue_begin is_stmt 1 # source.c:101:1
	ld	ra, 152(sp)                     # 8-byte Folded Reload
	ld	s0, 144(sp)                     # 8-byte Folded Reload
	ld	s1, 136(sp)                     # 8-byte Folded Reload
	ld	s2, 128(sp)                     # 8-byte Folded Reload
	ld	s3, 120(sp)                     # 8-byte Folded Reload
	ld	s4, 112(sp)                     # 8-byte Folded Reload
	ld	s5, 104(sp)                     # 8-byte Folded Reload
	ld	s6, 96(sp)                      # 8-byte Folded Reload
	ld	s7, 88(sp)                      # 8-byte Folded Reload
	ld	s8, 80(sp)                      # 8-byte Folded Reload
	ld	s9, 72(sp)                      # 8-byte Folded Reload
	ld	s10, 64(sp)                     # 8-byte Folded Reload
	ld	s11, 56(sp)                     # 8-byte Folded Reload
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
	addi	sp, sp, 160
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

	.type	DY,@object                      # @DY
	.section	.bss.DY,"aw",@nobits
	.globl	DY
	.p2align	2, 0x0
DY:
	.zero	1048576
	.size	DY, 1048576

	.type	DX,@object                      # @DX
	.section	.bss.DX,"aw",@nobits
	.globl	DX
	.p2align	2, 0x0
DX:
	.zero	4194304
	.size	DX, 4194304

	.type	Y,@object                       # @Y
	.section	.bss.Y,"aw",@nobits
	.globl	Y
	.p2align	2, 0x0
Y:
	.zero	1048576
	.size	Y, 1048576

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
	.asciz	"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/vggnet_20261116/validation_rvv/9a183cf96aae1ad46b3ff7a75f7998f7e3d63238051666d1da3446ee2bed419a" # string offset=114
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
