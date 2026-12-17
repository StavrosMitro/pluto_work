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
	.file	0 "/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/pool_softmax_reorder_20261117/validation_rvv/68eebe1bff8463d67c1a9b0588549387368d502c0f0f9bd0055f08ce3636f43e" "source.c" md5 0xf92b3a28d15092c11f7916e737b5277d
	.loc	0 13 0                          # source.c:13:0
	.cfi_sections .debug_frame
	.cfi_startproc
# %bb.0:
	addi	sp, sp, -256
	.cfi_def_cfa_offset 256
	sd	ra, 248(sp)                     # 8-byte Folded Spill
	sd	s0, 240(sp)                     # 8-byte Folded Spill
	sd	s1, 232(sp)                     # 8-byte Folded Spill
	sd	s2, 224(sp)                     # 8-byte Folded Spill
	sd	s3, 216(sp)                     # 8-byte Folded Spill
	sd	s4, 208(sp)                     # 8-byte Folded Spill
	sd	s5, 200(sp)                     # 8-byte Folded Spill
	sd	s6, 192(sp)                     # 8-byte Folded Spill
	sd	s7, 184(sp)                     # 8-byte Folded Spill
	sd	s8, 176(sp)                     # 8-byte Folded Spill
	sd	s9, 168(sp)                     # 8-byte Folded Spill
	sd	s10, 160(sp)                    # 8-byte Folded Spill
	sd	s11, 152(sp)                    # 8-byte Folded Spill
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
	li	a1, 0
.Lpcrel_hi0:
	.loc	0 13 0 prologue_end             # source.c:13:0
	auipc	a0, %pcrel_hi(I)
	lui	a4, 1
.Lpcrel_hi1:
	auipc	a5, %pcrel_hi(DX)
.Lpcrel_hi2:
	auipc	s1, %pcrel_hi(DY)
	li	s2, 512
	lui	a6, 2
	li	s4, 16
	addi	s5, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	s9, a5, %pcrel_lo(.Lpcrel_hi1)
	addiw	a0, a4, 128
	addiw	a5, a4, 192
	addiw	s0, a4, 64
	addi	s6, s1, %pcrel_lo(.Lpcrel_hi2)
	add	a3, s5, a4
	add	a4, a4, s9
	add	s8, s5, a0
	add	t6, s9, a0
	add	t5, s5, a5
	add	a5, a5, s9
	add	ra, s5, s0
	add	s11, s9, s0
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
	sd	a1, 88(sp)                      # 8-byte Folded Spill
	li	a1, 0
	sd	s6, 64(sp)                      # 8-byte Folded Spill
	sd	s11, 0(sp)                      # 8-byte Folded Spill
	sd	ra, 8(sp)                       # 8-byte Folded Spill
	sd	a4, 48(sp)                      # 8-byte Folded Spill
	sd	a3, 56(sp)                      # 8-byte Folded Spill
	mv	s1, a3
	sd	a5, 16(sp)                      # 8-byte Folded Spill
	sd	t5, 24(sp)                      # 8-byte Folded Spill
	sd	t6, 32(sp)                      # 8-byte Folded Spill
	sd	s9, 72(sp)                      # 8-byte Folded Spill
	sd	s8, 40(sp)                      # 8-byte Folded Spill
	sd	s5, 80(sp)                      # 8-byte Folded Spill
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
	sd	a1, 144(sp)                     # 8-byte Folded Spill
	li	t1, 0
	sd	s6, 136(sp)                     # 8-byte Folded Spill
	sd	s11, 128(sp)                    # 8-byte Folded Spill
	sd	ra, 120(sp)                     # 8-byte Folded Spill
	sd	a4, 112(sp)                     # 8-byte Folded Spill
	mv	a0, a4
	sd	s1, 104(sp)                     # 8-byte Folded Spill
	sd	a5, 96(sp)                      # 8-byte Folded Spill
	mv	a4, t5
	mv	s0, t6
	mv	a7, s9
	mv	t3, s8
	mv	s3, s5
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_4 Depth 4
	li	s7, 0
	mv	s10, s6
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
.Ltmp0:
	.loc	0 40 19                         # source.c:40:19
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 45 21                         # source.c:45:21
	add	t2, s3, s7
.Lpcrel_hi3:
	auipc	a3, %pcrel_hi(.LCPI0_0)
	flw	fa5, %pcrel_lo(.Lpcrel_hi3)(a3)
	.loc	0 48 21                         # source.c:48:21
	add	a3, s1, s7
	.loc	0 58 21                         # source.c:58:21
	add	t4, t3, s7
	.loc	0 45 21                         # source.c:45:21
	#APP
	vle32.v	v1, (t2)
	#NO_APP
	.loc	0 46 21                         # source.c:46:21
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 47 21                         # source.c:47:21
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	.loc	0 48 21                         # source.c:48:21
	#APP
	vle32.v	v3, (a3)
	#NO_APP
	.loc	0 53 21                         # source.c:53:21
	addi	a3, t2, 128
	.loc	0 49 21                         # source.c:49:21
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v4, v2, v1, v0
	#NO_APP
	.loc	0 50 21                         # source.c:50:21
	#APP
	vmflt.vv	v30, v4, v3
	#NO_APP
	.loc	0 51 21                         # source.c:51:21
	#APP
	vmnot.m	v29, v30
	#NO_APP
	.loc	0 52 21                         # source.c:52:21
	#APP
	vmand.mm	v28, v31, v29
	#NO_APP
	.loc	0 53 21                         # source.c:53:21
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 69 21                         # source.c:69:21
	add	t0, a7, s7
	.loc	0 54 21                         # source.c:54:21
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v2, v4, v3, v0
	#NO_APP
	.loc	0 55 21                         # source.c:55:21
	#APP
	vmflt.vv	v29, v2, v1
	#NO_APP
	.loc	0 56 21                         # source.c:56:21
	#APP
	vmnot.m	v27, v29
	#NO_APP
	.loc	0 57 21                         # source.c:57:21
	#APP
	vmand.mm	v26, v28, v27
	#NO_APP
	.loc	0 58 21                         # source.c:58:21
	#APP
	vle32.v	v3, (t4)
	#NO_APP
	.loc	0 76 21                         # source.c:76:21
	add	a3, a0, s7
	.loc	0 59 21                         # source.c:59:21
	#APP
	vmmv.m	v0, v29
	vmerge.vvm	v4, v2, v1, v0
	#NO_APP
	.loc	0 60 21                         # source.c:60:21
	#APP
	vmflt.vv	v28, v4, v3
	#NO_APP
	.loc	0 61 21                         # source.c:61:21
	#APP
	vmnot.m	v27, v28
	#NO_APP
	.loc	0 62 21                         # source.c:62:21
	#APP
	vmand.mm	v25, v26, v27
	#NO_APP
	.loc	0 63 21                         # source.c:63:21
	#APP
	vmor.mm	v27, v31, v30
	#NO_APP
	.loc	0 64 21                         # source.c:64:21
	#APP
	vmor.mm	v31, v27, v29
	#NO_APP
	.loc	0 65 21                         # source.c:65:21
	#APP
	vmor.mm	v27, v31, v28
	#NO_APP
	.loc	0 66 21                         # source.c:66:21
	#APP
	vmnot.m	v31, v27
	#NO_APP
	.loc	0 67 21                         # source.c:67:21
	#APP
	vmor.mm	v27, v25, v31
	#NO_APP
	.loc	0 68 21                         # source.c:68:21
	#APP
	vle32.v	v1, (s10)
	#NO_APP
	.loc	0 69 21                         # source.c:69:21
	#APP
	vmmv.m	v0, v27
	vle32.v	v2, (t0), v0.t
	#NO_APP
	.loc	0 70 21                         # source.c:70:21
	#APP
	vmmv.m	v0, v27
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	.loc	0 71 21                         # source.c:71:21
	#APP
	vmmv.m	v0, v27
	vse32.v	v3, (t0), v0.t
	#NO_APP
	.loc	0 72 21                         # source.c:72:21
	#APP
	vmnot.m	v31, v29
	#NO_APP
	.loc	0 73 21                         # source.c:73:21
	#APP
	vmand.mm	v27, v30, v31
	#NO_APP
	.loc	0 74 21                         # source.c:74:21
	#APP
	vmnot.m	v31, v28
	#NO_APP
	.loc	0 75 21                         # source.c:75:21
	#APP
	vmand.mm	v30, v27, v31
	#NO_APP
	.loc	0 76 21                         # source.c:76:21
	#APP
	vmmv.m	v0, v30
	vle32.v	v2, (a3), v0.t
	#NO_APP
	.loc	0 77 21                         # source.c:77:21
	#APP
	vmmv.m	v0, v30
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	.loc	0 78 21                         # source.c:78:21
	#APP
	vmmv.m	v0, v30
	vse32.v	v3, (a3), v0.t
	#NO_APP
	.loc	0 81 21                         # source.c:81:21
	addi	a3, t0, 128
	.loc	0 79 21                         # source.c:79:21
	#APP
	vmnot.m	v31, v28
	#NO_APP
	.loc	0 80 21                         # source.c:80:21
	#APP
	vmand.mm	v30, v29, v31
	#NO_APP
	.loc	0 81 21                         # source.c:81:21
	#APP
	vmmv.m	v0, v30
	vle32.v	v2, (a3), v0.t
	#NO_APP
	.loc	0 82 21                         # source.c:82:21
	#APP
	vmmv.m	v0, v30
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	.loc	0 83 21                         # source.c:83:21
	#APP
	vmmv.m	v0, v30
	vse32.v	v3, (a3), v0.t
	#NO_APP
	.loc	0 84 21                         # source.c:84:21
	add	a3, s0, s7
	#APP
	vmmv.m	v0, v28
	vle32.v	v2, (a3), v0.t
	#NO_APP
	.loc	0 85 21                         # source.c:85:21
	#APP
	vmmv.m	v0, v28
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	.loc	0 86 21                         # source.c:86:21
	#APP
	vmmv.m	v0, v28
	vse32.v	v3, (a3), v0.t
	#NO_APP
	.loc	0 45 21                         # source.c:45:21
	addi	a3, t2, 64
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 48 21                         # source.c:48:21
	add	a3, ra, s7
	.loc	0 46 21                         # source.c:46:21
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 47 21                         # source.c:47:21
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	.loc	0 48 21                         # source.c:48:21
	#APP
	vle32.v	v3, (a3)
	#NO_APP
	.loc	0 58 21                         # source.c:58:21
	add	a3, a4, s7
	.loc	0 53 21                         # source.c:53:21
	addi	a2, t2, 192
	.loc	0 49 21                         # source.c:49:21
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v4, v2, v1, v0
	#NO_APP
	.loc	0 50 21                         # source.c:50:21
	#APP
	vmflt.vv	v30, v4, v3
	#NO_APP
	.loc	0 51 21                         # source.c:51:21
	#APP
	vmnot.m	v29, v30
	#NO_APP
	.loc	0 52 21                         # source.c:52:21
	#APP
	vmand.mm	v28, v31, v29
	#NO_APP
	.loc	0 53 21                         # source.c:53:21
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 68 21                         # source.c:68:21
	addi	a2, s10, 64
	.loc	0 54 21                         # source.c:54:21
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v2, v4, v3, v0
	#NO_APP
	.loc	0 55 21                         # source.c:55:21
	#APP
	vmflt.vv	v29, v2, v1
	#NO_APP
	.loc	0 56 21                         # source.c:56:21
	#APP
	vmnot.m	v27, v29
	#NO_APP
	.loc	0 57 21                         # source.c:57:21
	#APP
	vmand.mm	v26, v28, v27
	#NO_APP
	.loc	0 58 21                         # source.c:58:21
	#APP
	vle32.v	v3, (a3)
	#NO_APP
	.loc	0 76 21                         # source.c:76:21
	add	a3, s11, s7
	.loc	0 59 21                         # source.c:59:21
	#APP
	vmmv.m	v0, v29
	vmerge.vvm	v4, v2, v1, v0
	#NO_APP
	.loc	0 60 21                         # source.c:60:21
	#APP
	vmflt.vv	v28, v4, v3
	#NO_APP
	.loc	0 61 21                         # source.c:61:21
	#APP
	vmnot.m	v27, v28
	#NO_APP
	.loc	0 62 21                         # source.c:62:21
	#APP
	vmand.mm	v25, v26, v27
	#NO_APP
	.loc	0 63 21                         # source.c:63:21
	#APP
	vmor.mm	v27, v31, v30
	#NO_APP
	.loc	0 64 21                         # source.c:64:21
	#APP
	vmor.mm	v31, v27, v29
	#NO_APP
	.loc	0 65 21                         # source.c:65:21
	#APP
	vmor.mm	v27, v31, v28
	#NO_APP
	.loc	0 66 21                         # source.c:66:21
	#APP
	vmnot.m	v31, v27
	#NO_APP
	.loc	0 67 21                         # source.c:67:21
	#APP
	vmor.mm	v27, v25, v31
	#NO_APP
	.loc	0 68 21                         # source.c:68:21
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 69 21                         # source.c:69:21
	addi	a2, t0, 64
	.loc	0 81 21                         # source.c:81:21
	addi	a1, t0, 192
	.loc	0 69 21                         # source.c:69:21
	#APP
	vmmv.m	v0, v27
	vle32.v	v2, (a2), v0.t
	#NO_APP
	.loc	0 70 21                         # source.c:70:21
	#APP
	vmmv.m	v0, v27
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	.loc	0 71 21                         # source.c:71:21
	#APP
	vmmv.m	v0, v27
	vse32.v	v3, (a2), v0.t
	#NO_APP
	.loc	0 72 21                         # source.c:72:21
	#APP
	vmnot.m	v31, v29
	#NO_APP
	.loc	0 73 21                         # source.c:73:21
	#APP
	vmand.mm	v27, v30, v31
	#NO_APP
	.loc	0 74 21                         # source.c:74:21
	#APP
	vmnot.m	v31, v28
	#NO_APP
	.loc	0 75 21                         # source.c:75:21
	#APP
	vmand.mm	v30, v27, v31
	#NO_APP
	.loc	0 76 21                         # source.c:76:21
	#APP
	vmmv.m	v0, v30
	vle32.v	v2, (a3), v0.t
	#NO_APP
	.loc	0 77 21                         # source.c:77:21
	#APP
	vmmv.m	v0, v30
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	.loc	0 78 21                         # source.c:78:21
	#APP
	vmmv.m	v0, v30
	vse32.v	v3, (a3), v0.t
	#NO_APP
	.loc	0 79 21                         # source.c:79:21
	#APP
	vmnot.m	v31, v28
	#NO_APP
	.loc	0 80 21                         # source.c:80:21
	#APP
	vmand.mm	v30, v29, v31
	#NO_APP
	.loc	0 81 21                         # source.c:81:21
	#APP
	vmmv.m	v0, v30
	vle32.v	v2, (a1), v0.t
	#NO_APP
	.loc	0 82 21                         # source.c:82:21
	#APP
	vmmv.m	v0, v30
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	.loc	0 83 21                         # source.c:83:21
	#APP
	vmmv.m	v0, v30
	vse32.v	v3, (a1), v0.t
	#NO_APP
	.loc	0 84 21                         # source.c:84:21
	add	a1, a5, s7
	#APP
	vmmv.m	v0, v28
	vle32.v	v2, (a1), v0.t
	#NO_APP
	.loc	0 85 21                         # source.c:85:21
	#APP
	vmmv.m	v0, v28
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	.loc	0 86 21                         # source.c:86:21
	#APP
	vmmv.m	v0, v28
	vse32.v	v3, (a1), v0.t
	#NO_APP
	.loc	0 32 32                         # source.c:32:32
	addi	s7, s7, 256
	addi	s10, s10, 128
	.loc	0 32 11 is_stmt 0               # source.c:32:11
	bne	s7, s2, .LBB0_4
# %bb.5:                                #   in Loop: Header=BB0_3 Depth=3
	.loc	0 30 34 is_stmt 1               # source.c:30:34
	addi	t1, t1, 1
	.loc	0 30 9 is_stmt 0                # source.c:30:9
	add	s3, s3, a6
	add	t3, t3, a6
	add	a7, a7, a6
	add	s0, s0, a6
	add	a4, a4, a6
	add	a5, a5, a6
	add	s1, s1, a6
	add	a0, a0, a6
	add	ra, ra, a6
	add	s11, s11, a6
	addi	s6, s6, 2047
	addi	s6, s6, 1
	bne	t1, s4, .LBB0_3
# %bb.6:                                #   in Loop: Header=BB0_2 Depth=2
	.loc	0 0 9                           # source.c:0:9
	ld	a1, 144(sp)                     # 8-byte Folded Reload
	.loc	0 28 32 is_stmt 1               # source.c:28:32
	addi	a1, a1, 1
	lui	a0, 32
	.loc	0 28 7 is_stmt 0                # source.c:28:7
	add	s5, s5, a0
	add	s8, s8, a0
	add	s9, s9, a0
	add	t6, t6, a0
	add	t5, t5, a0
	ld	a5, 96(sp)                      # 8-byte Folded Reload
	add	a5, a5, a0
	ld	s1, 104(sp)                     # 8-byte Folded Reload
	add	s1, s1, a0
	ld	a4, 112(sp)                     # 8-byte Folded Reload
	add	a4, a4, a0
	ld	ra, 120(sp)                     # 8-byte Folded Reload
	add	ra, ra, a0
	ld	s11, 128(sp)                    # 8-byte Folded Reload
	add	s11, s11, a0
	lui	a0, 8
	ld	s6, 136(sp)                     # 8-byte Folded Reload
	add	s6, s6, a0
	li	a0, 32
	bne	a1, a0, .LBB0_2
# %bb.7:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 7                           # source.c:0:7
	ld	a1, 88(sp)                      # 8-byte Folded Reload
	.loc	0 26 29 is_stmt 1               # source.c:26:29
	addiw	a1, a1, 1
	ld	s5, 80(sp)                      # 8-byte Folded Reload
	.loc	0 26 5 is_stmt 0                # source.c:26:5
	addi	s5, s5, 512
	ld	s8, 40(sp)                      # 8-byte Folded Reload
	addi	s8, s8, 512
	ld	s9, 72(sp)                      # 8-byte Folded Reload
	addi	s9, s9, 512
	ld	t6, 32(sp)                      # 8-byte Folded Reload
	addi	t6, t6, 512
	ld	t5, 24(sp)                      # 8-byte Folded Reload
	addi	t5, t5, 512
	ld	a5, 16(sp)                      # 8-byte Folded Reload
	addi	a5, a5, 512
	ld	a3, 56(sp)                      # 8-byte Folded Reload
	addi	a3, a3, 512
	ld	a4, 48(sp)                      # 8-byte Folded Reload
	addi	a4, a4, 512
	ld	ra, 8(sp)                       # 8-byte Folded Reload
	addi	ra, ra, 512
	ld	s11, 0(sp)                      # 8-byte Folded Reload
	addi	s11, s11, 512
	ld	s6, 64(sp)                      # 8-byte Folded Reload
	addi	s6, s6, 256
	li	s1, 8
	bne	a1, s1, .LBB0_1
# %bb.8:
	.loc	0 151 1 epilogue_begin is_stmt 1 # source.c:151:1
	ld	ra, 248(sp)                     # 8-byte Folded Reload
	ld	s0, 240(sp)                     # 8-byte Folded Reload
	ld	s1, 232(sp)                     # 8-byte Folded Reload
	ld	s2, 224(sp)                     # 8-byte Folded Reload
	ld	s3, 216(sp)                     # 8-byte Folded Reload
	ld	s4, 208(sp)                     # 8-byte Folded Reload
	ld	s5, 200(sp)                     # 8-byte Folded Reload
	ld	s6, 192(sp)                     # 8-byte Folded Reload
	ld	s7, 184(sp)                     # 8-byte Folded Reload
	ld	s8, 176(sp)                     # 8-byte Folded Reload
	ld	s9, 168(sp)                     # 8-byte Folded Reload
	ld	s10, 160(sp)                    # 8-byte Folded Reload
	ld	s11, 152(sp)                    # 8-byte Folded Reload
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
	addi	sp, sp, 256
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
	.asciz	"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/pool_softmax_reorder_20261117/validation_rvv/68eebe1bff8463d67c1a9b0588549387368d502c0f0f9bd0055f08ce3636f43e" # string offset=114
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
