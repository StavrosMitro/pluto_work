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
	.file	0 "/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/pool_softmax_reorder_20261117/validation_rvv/8735ff7046d41a4a0060bcebe68a728231e81bfc4e2d91be5c5492599ecb699b" "source.c" md5 0x4cf42256efe0b2672609865115918e92
	.loc	0 13 0                          # source.c:13:0
	.cfi_sections .debug_frame
	.cfi_startproc
# %bb.0:
	addi	sp, sp, -512
	.cfi_def_cfa_offset 512
	sd	ra, 504(sp)                     # 8-byte Folded Spill
	sd	s0, 496(sp)                     # 8-byte Folded Spill
	sd	s1, 488(sp)                     # 8-byte Folded Spill
	sd	s2, 480(sp)                     # 8-byte Folded Spill
	sd	s3, 472(sp)                     # 8-byte Folded Spill
	sd	s4, 464(sp)                     # 8-byte Folded Spill
	sd	s5, 456(sp)                     # 8-byte Folded Spill
	sd	s6, 448(sp)                     # 8-byte Folded Spill
	sd	s7, 440(sp)                     # 8-byte Folded Spill
	sd	s8, 432(sp)                     # 8-byte Folded Spill
	sd	s9, 424(sp)                     # 8-byte Folded Spill
	sd	s10, 416(sp)                    # 8-byte Folded Spill
	sd	s11, 408(sp)                    # 8-byte Folded Spill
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
.Lpcrel_hi0:
	.loc	0 13 0 prologue_end             # source.c:13:0
	auipc	a0, %pcrel_hi(I)
	lui	a6, 1
.Lpcrel_hi1:
	auipc	a4, %pcrel_hi(DX)
	li	a3, 17
	li	a5, 1
.Lpcrel_hi2:
	auipc	a7, %pcrel_hi(DY)
	lui	a1, 2
	li	t5, 8
	addi	t3, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	s2, a4, %pcrel_lo(.Lpcrel_hi1)
	slli	a0, a3, 8
	addiw	t1, a6, 320
	addiw	t0, a6, 64
	addi	s10, a7, %pcrel_lo(.Lpcrel_hi2)
	add	s3, t3, a6
	add	a6, a6, s2
	add	a7, t3, a0
	add	t2, s2, a0
	add	t4, t3, t1
	add	t1, t1, s2
	add	s1, t3, t0
	add	ra, s2, t0
	addi	a2, t3, 256
	addi	t6, s2, 256
	addi	s4, t3, 320
	addi	s5, s2, 320
	addi	s0, t3, 64
	addi	a3, s2, 64
	li	a0, 1
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	sd	a0, 8(sp)                       # 8-byte Folded Spill
	sd	s10, 128(sp)                    # 8-byte Folded Spill
	sd	ra, 64(sp)                      # 8-byte Folded Spill
	sd	a3, 16(sp)                      # 8-byte Folded Spill
	sd	s1, 72(sp)                      # 8-byte Folded Spill
	mv	s9, s1
	sd	s0, 24(sp)                      # 8-byte Folded Spill
	mv	s8, s0
	sd	a6, 112(sp)                     # 8-byte Folded Spill
	mv	s6, a6
	sd	s2, 136(sp)                     # 8-byte Folded Spill
	sd	s3, 120(sp)                     # 8-byte Folded Spill
	sd	t3, 144(sp)                     # 8-byte Folded Spill
	sd	t1, 80(sp)                      # 8-byte Folded Spill
	sd	s5, 32(sp)                      # 8-byte Folded Spill
	sd	t4, 88(sp)                      # 8-byte Folded Spill
	sd	s4, 40(sp)                      # 8-byte Folded Spill
	sd	t2, 96(sp)                      # 8-byte Folded Spill
	sd	t6, 48(sp)                      # 8-byte Folded Spill
	sd	a7, 104(sp)                     # 8-byte Folded Spill
	sd	a2, 56(sp)                      # 8-byte Folded Spill
	mv	s7, a2
	li	s0, 1
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	sd	s0, 152(sp)                     # 8-byte Folded Spill
	li	s1, 0
	sd	s10, 288(sp)                    # 8-byte Folded Spill
	sd	ra, 280(sp)                     # 8-byte Folded Spill
	sd	a3, 272(sp)                     # 8-byte Folded Spill
	mv	s0, a3
	sd	s9, 264(sp)                     # 8-byte Folded Spill
	sd	s8, 256(sp)                     # 8-byte Folded Spill
	mv	a4, s8
	sd	s6, 248(sp)                     # 8-byte Folded Spill
	sd	s2, 240(sp)                     # 8-byte Folded Spill
	sd	s3, 232(sp)                     # 8-byte Folded Spill
	sd	t3, 224(sp)                     # 8-byte Folded Spill
	mv	a6, t3
	sd	t1, 216(sp)                     # 8-byte Folded Spill
	mv	a2, t1
	sd	s5, 208(sp)                     # 8-byte Folded Spill
	sd	t4, 200(sp)                     # 8-byte Folded Spill
	sd	s4, 192(sp)                     # 8-byte Folded Spill
	sd	t2, 184(sp)                     # 8-byte Folded Spill
	mv	t0, t2
	sd	t6, 176(sp)                     # 8-byte Folded Spill
	mv	s11, t6
	sd	a7, 168(sp)                     # 8-byte Folded Spill
	sd	s7, 160(sp)                     # 8-byte Folded Spill
	mv	t3, s7
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	mv	a3, s1
	li	s8, 0
	sd	s10, 400(sp)                    # 8-byte Folded Spill
	sd	ra, 392(sp)                     # 8-byte Folded Spill
	sd	s0, 384(sp)                     # 8-byte Folded Spill
	sd	s9, 376(sp)                     # 8-byte Folded Spill
	mv	s1, s9
	sd	a4, 368(sp)                     # 8-byte Folded Spill
	mv	s9, a4
	sd	s6, 360(sp)                     # 8-byte Folded Spill
	mv	t2, s6
	sd	s2, 352(sp)                     # 8-byte Folded Spill
	mv	a0, a7
	mv	a7, s2
	sd	s3, 344(sp)                     # 8-byte Folded Spill
	mv	t1, s3
	sd	a6, 336(sp)                     # 8-byte Folded Spill
	sd	a2, 328(sp)                     # 8-byte Folded Spill
	mv	t6, a2
	sd	s5, 320(sp)                     # 8-byte Folded Spill
	mv	s7, s5
	sd	t4, 312(sp)                     # 8-byte Folded Spill
	sd	s4, 304(sp)                     # 8-byte Folded Spill
	mv	s6, s4
	sd	t0, 296(sp)                     # 8-byte Folded Spill
	mv	s3, t0
	mv	a2, s11
	mv	s5, s11
	mv	a4, a0
	mv	s4, a0
	mv	s2, t3
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_5 Depth 5
	li	t0, 0
	mv	s11, s10
.LBB0_5:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        #         Parent Loop BB0_4 Depth=4
                                        # =>        This Inner Loop Header: Depth=5
.Ltmp0:
	.loc	0 42 21                         # source.c:42:21
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
.Lpcrel_hi3:
	auipc	a0, %pcrel_hi(.LCPI0_0)
	flw	fa5, %pcrel_lo(.Lpcrel_hi3)(a0)
	.loc	0 47 23                         # source.c:47:23
	add	a0, a6, t0
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 50 23                         # source.c:50:23
	add	a0, t1, t0
	.loc	0 48 23                         # source.c:48:23
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 49 23                         # source.c:49:23
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	.loc	0 50 23                         # source.c:50:23
	#APP
	vle32.v	v3, (a0)
	#NO_APP
	.loc	0 55 23                         # source.c:55:23
	add	a0, s2, t0
	.loc	0 51 23                         # source.c:51:23
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v4, v2, v1, v0
	#NO_APP
	.loc	0 52 23                         # source.c:52:23
	#APP
	vmflt.vv	v30, v4, v3
	#NO_APP
	.loc	0 53 23                         # source.c:53:23
	#APP
	vmnot.m	v29, v30
	#NO_APP
	.loc	0 54 23                         # source.c:54:23
	#APP
	vmand.mm	v28, v31, v29
	#NO_APP
	.loc	0 55 23                         # source.c:55:23
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 60 23                         # source.c:60:23
	add	a0, s4, t0
	.loc	0 56 23                         # source.c:56:23
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v2, v4, v3, v0
	#NO_APP
	.loc	0 57 23                         # source.c:57:23
	#APP
	vmflt.vv	v29, v2, v1
	#NO_APP
	.loc	0 58 23                         # source.c:58:23
	#APP
	vmnot.m	v27, v29
	#NO_APP
	.loc	0 59 23                         # source.c:59:23
	#APP
	vmand.mm	v26, v28, v27
	#NO_APP
	.loc	0 60 23                         # source.c:60:23
	#APP
	vle32.v	v3, (a0)
	#NO_APP
	.loc	0 71 23                         # source.c:71:23
	add	a0, a7, t0
	.loc	0 61 23                         # source.c:61:23
	#APP
	vmmv.m	v0, v29
	vmerge.vvm	v4, v2, v1, v0
	#NO_APP
	.loc	0 62 23                         # source.c:62:23
	#APP
	vmflt.vv	v28, v4, v3
	#NO_APP
	.loc	0 63 23                         # source.c:63:23
	#APP
	vmnot.m	v27, v28
	#NO_APP
	.loc	0 64 23                         # source.c:64:23
	#APP
	vmand.mm	v25, v26, v27
	#NO_APP
	.loc	0 65 23                         # source.c:65:23
	#APP
	vmor.mm	v27, v31, v30
	#NO_APP
	.loc	0 66 23                         # source.c:66:23
	#APP
	vmor.mm	v31, v27, v29
	#NO_APP
	.loc	0 67 23                         # source.c:67:23
	#APP
	vmor.mm	v27, v31, v28
	#NO_APP
	.loc	0 68 23                         # source.c:68:23
	#APP
	vmnot.m	v31, v27
	#NO_APP
	.loc	0 69 23                         # source.c:69:23
	#APP
	vmor.mm	v27, v25, v31
	#NO_APP
	.loc	0 70 23                         # source.c:70:23
	#APP
	vle32.v	v1, (s11)
	#NO_APP
	.loc	0 71 23                         # source.c:71:23
	#APP
	vmmv.m	v0, v27
	vle32.v	v2, (a0), v0.t
	#NO_APP
	.loc	0 72 23                         # source.c:72:23
	#APP
	vmmv.m	v0, v27
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	.loc	0 73 23                         # source.c:73:23
	#APP
	vmmv.m	v0, v27
	vse32.v	v3, (a0), v0.t
	#NO_APP
	.loc	0 78 23                         # source.c:78:23
	add	a0, t2, t0
	.loc	0 74 23                         # source.c:74:23
	#APP
	vmnot.m	v31, v29
	#NO_APP
	.loc	0 75 23                         # source.c:75:23
	#APP
	vmand.mm	v27, v30, v31
	#NO_APP
	.loc	0 76 23                         # source.c:76:23
	#APP
	vmnot.m	v31, v28
	#NO_APP
	.loc	0 77 23                         # source.c:77:23
	#APP
	vmand.mm	v30, v27, v31
	#NO_APP
	.loc	0 78 23                         # source.c:78:23
	#APP
	vmmv.m	v0, v30
	vle32.v	v2, (a0), v0.t
	#NO_APP
	.loc	0 79 23                         # source.c:79:23
	#APP
	vmmv.m	v0, v30
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	.loc	0 80 23                         # source.c:80:23
	#APP
	vmmv.m	v0, v30
	vse32.v	v3, (a0), v0.t
	#NO_APP
	.loc	0 83 23                         # source.c:83:23
	add	a0, s5, t0
	.loc	0 81 23                         # source.c:81:23
	#APP
	vmnot.m	v31, v28
	#NO_APP
	.loc	0 82 23                         # source.c:82:23
	#APP
	vmand.mm	v30, v29, v31
	#NO_APP
	.loc	0 83 23                         # source.c:83:23
	#APP
	vmmv.m	v0, v30
	vle32.v	v2, (a0), v0.t
	#NO_APP
	.loc	0 84 23                         # source.c:84:23
	#APP
	vmmv.m	v0, v30
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	.loc	0 85 23                         # source.c:85:23
	#APP
	vmmv.m	v0, v30
	vse32.v	v3, (a0), v0.t
	#NO_APP
	.loc	0 86 23                         # source.c:86:23
	add	a0, s3, t0
	#APP
	vmmv.m	v0, v28
	vle32.v	v2, (a0), v0.t
	#NO_APP
	.loc	0 87 23                         # source.c:87:23
	#APP
	vmmv.m	v0, v28
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	.loc	0 88 23                         # source.c:88:23
	#APP
	vmmv.m	v0, v28
	vse32.v	v3, (a0), v0.t
	#NO_APP
	.loc	0 47 23                         # source.c:47:23
	add	a0, s9, t0
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 50 23                         # source.c:50:23
	add	a0, s1, t0
	.loc	0 48 23                         # source.c:48:23
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 49 23                         # source.c:49:23
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	.loc	0 50 23                         # source.c:50:23
	#APP
	vle32.v	v3, (a0)
	#NO_APP
	.loc	0 55 23                         # source.c:55:23
	add	a0, s6, t0
	.loc	0 51 23                         # source.c:51:23
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v4, v2, v1, v0
	#NO_APP
	.loc	0 52 23                         # source.c:52:23
	#APP
	vmflt.vv	v30, v4, v3
	#NO_APP
	.loc	0 53 23                         # source.c:53:23
	#APP
	vmnot.m	v29, v30
	#NO_APP
	.loc	0 54 23                         # source.c:54:23
	#APP
	vmand.mm	v28, v31, v29
	#NO_APP
	.loc	0 55 23                         # source.c:55:23
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 60 23                         # source.c:60:23
	add	a0, t4, t0
	.loc	0 56 23                         # source.c:56:23
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v2, v4, v3, v0
	#NO_APP
	.loc	0 57 23                         # source.c:57:23
	#APP
	vmflt.vv	v29, v2, v1
	#NO_APP
	.loc	0 58 23                         # source.c:58:23
	#APP
	vmnot.m	v27, v29
	#NO_APP
	.loc	0 59 23                         # source.c:59:23
	#APP
	vmand.mm	v26, v28, v27
	#NO_APP
	.loc	0 60 23                         # source.c:60:23
	#APP
	vle32.v	v3, (a0)
	#NO_APP
	.loc	0 70 23                         # source.c:70:23
	addi	a0, s11, 64
	.loc	0 61 23                         # source.c:61:23
	#APP
	vmmv.m	v0, v29
	vmerge.vvm	v4, v2, v1, v0
	#NO_APP
	.loc	0 62 23                         # source.c:62:23
	#APP
	vmflt.vv	v28, v4, v3
	#NO_APP
	.loc	0 63 23                         # source.c:63:23
	#APP
	vmnot.m	v27, v28
	#NO_APP
	.loc	0 64 23                         # source.c:64:23
	#APP
	vmand.mm	v25, v26, v27
	#NO_APP
	.loc	0 65 23                         # source.c:65:23
	#APP
	vmor.mm	v27, v31, v30
	#NO_APP
	.loc	0 66 23                         # source.c:66:23
	#APP
	vmor.mm	v31, v27, v29
	#NO_APP
	.loc	0 67 23                         # source.c:67:23
	#APP
	vmor.mm	v27, v31, v28
	#NO_APP
	.loc	0 68 23                         # source.c:68:23
	#APP
	vmnot.m	v31, v27
	#NO_APP
	.loc	0 69 23                         # source.c:69:23
	#APP
	vmor.mm	v27, v25, v31
	#NO_APP
	.loc	0 70 23                         # source.c:70:23
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 71 23                         # source.c:71:23
	add	a0, s0, t0
	#APP
	vmmv.m	v0, v27
	vle32.v	v2, (a0), v0.t
	#NO_APP
	.loc	0 72 23                         # source.c:72:23
	#APP
	vmmv.m	v0, v27
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	.loc	0 73 23                         # source.c:73:23
	#APP
	vmmv.m	v0, v27
	vse32.v	v3, (a0), v0.t
	#NO_APP
	.loc	0 78 23                         # source.c:78:23
	add	a0, ra, t0
	.loc	0 74 23                         # source.c:74:23
	#APP
	vmnot.m	v31, v29
	#NO_APP
	.loc	0 75 23                         # source.c:75:23
	#APP
	vmand.mm	v27, v30, v31
	#NO_APP
	.loc	0 76 23                         # source.c:76:23
	#APP
	vmnot.m	v31, v28
	#NO_APP
	.loc	0 77 23                         # source.c:77:23
	#APP
	vmand.mm	v30, v27, v31
	#NO_APP
	.loc	0 78 23                         # source.c:78:23
	#APP
	vmmv.m	v0, v30
	vle32.v	v2, (a0), v0.t
	#NO_APP
	.loc	0 79 23                         # source.c:79:23
	#APP
	vmmv.m	v0, v30
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	.loc	0 80 23                         # source.c:80:23
	#APP
	vmmv.m	v0, v30
	vse32.v	v3, (a0), v0.t
	#NO_APP
	.loc	0 83 23                         # source.c:83:23
	add	a0, s7, t0
	.loc	0 81 23                         # source.c:81:23
	#APP
	vmnot.m	v31, v28
	#NO_APP
	.loc	0 82 23                         # source.c:82:23
	#APP
	vmand.mm	v30, v29, v31
	#NO_APP
	.loc	0 83 23                         # source.c:83:23
	#APP
	vmmv.m	v0, v30
	vle32.v	v2, (a0), v0.t
	#NO_APP
	.loc	0 84 23                         # source.c:84:23
	#APP
	vmmv.m	v0, v30
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	.loc	0 85 23                         # source.c:85:23
	#APP
	vmmv.m	v0, v30
	vse32.v	v3, (a0), v0.t
	#NO_APP
	.loc	0 86 23                         # source.c:86:23
	add	a0, t6, t0
	#APP
	vmmv.m	v0, v28
	vle32.v	v2, (a0), v0.t
	#NO_APP
	.loc	0 87 23                         # source.c:87:23
	#APP
	vmmv.m	v0, v28
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	.loc	0 88 23                         # source.c:88:23
	#APP
	vmmv.m	v0, v28
	vse32.v	v3, (a0), v0.t
	#NO_APP
	.loc	0 34 34                         # source.c:34:34
	addi	t0, t0, 512
	slli	a0, a5, 11
	addi	s11, s11, 256
	.loc	0 34 13 is_stmt 0               # source.c:34:13
	bne	t0, a0, .LBB0_5
# %bb.6:                                #   in Loop: Header=BB0_4 Depth=4
	.loc	0 32 35 is_stmt 1               # source.c:32:35
	addi	s8, s8, 1
	.loc	0 32 11 is_stmt 0               # source.c:32:11
	add	s2, s2, a1
	add	s4, s4, a1
	add	s5, s5, a1
	add	s3, s3, a1
	add	s6, s6, a1
	add	t4, t4, a1
	add	s7, s7, a1
	add	t6, t6, a1
	add	a6, a6, a1
	add	t1, t1, a1
	add	a7, a7, a1
	add	t2, t2, a1
	add	s9, s9, a1
	add	s1, s1, a1
	add	s0, s0, a1
	add	ra, ra, a1
	addi	s10, s10, 2047
	addi	s10, s10, 1
	bne	s8, t5, .LBB0_4
# %bb.7:                                #   in Loop: Header=BB0_3 Depth=3
	.loc	0 30 34 is_stmt 1               # source.c:30:34
	addi	s1, a3, 1
	lui	a3, 16
	.loc	0 30 9 is_stmt 0                # source.c:30:9
	add	t3, t3, a3
	add	a7, a4, a3
	add	s11, a2, a3
	ld	t0, 296(sp)                     # 8-byte Folded Reload
	add	t0, t0, a3
	ld	s4, 304(sp)                     # 8-byte Folded Reload
	add	s4, s4, a3
	ld	t4, 312(sp)                     # 8-byte Folded Reload
	add	t4, t4, a3
	ld	s5, 320(sp)                     # 8-byte Folded Reload
	add	s5, s5, a3
	ld	a2, 328(sp)                     # 8-byte Folded Reload
	add	a2, a2, a3
	ld	a6, 336(sp)                     # 8-byte Folded Reload
	add	a6, a6, a3
	ld	s3, 344(sp)                     # 8-byte Folded Reload
	add	s3, s3, a3
	ld	s2, 352(sp)                     # 8-byte Folded Reload
	add	s2, s2, a3
	ld	s6, 360(sp)                     # 8-byte Folded Reload
	add	s6, s6, a3
	ld	a4, 368(sp)                     # 8-byte Folded Reload
	add	a4, a4, a3
	ld	s9, 376(sp)                     # 8-byte Folded Reload
	add	s9, s9, a3
	ld	s0, 384(sp)                     # 8-byte Folded Reload
	add	s0, s0, a3
	ld	ra, 392(sp)                     # 8-byte Folded Reload
	add	ra, ra, a3
	lui	a3, 4
	ld	s10, 400(sp)                    # 8-byte Folded Reload
	add	s10, s10, a3
	li	a3, 32
	bne	s1, a3, .LBB0_3
# %bb.8:                                #   in Loop: Header=BB0_2 Depth=2
	.loc	0 0 9                           # source.c:0:9
	ld	s7, 160(sp)                     # 8-byte Folded Reload
	.loc	0 28 7 is_stmt 1                # source.c:28:7
	addi	s7, s7, 128
	ld	a7, 168(sp)                     # 8-byte Folded Reload
	addi	a7, a7, 128
	ld	t6, 176(sp)                     # 8-byte Folded Reload
	addi	t6, t6, 128
	ld	t2, 184(sp)                     # 8-byte Folded Reload
	addi	t2, t2, 128
	ld	s4, 192(sp)                     # 8-byte Folded Reload
	addi	s4, s4, 128
	ld	t4, 200(sp)                     # 8-byte Folded Reload
	addi	t4, t4, 128
	ld	s5, 208(sp)                     # 8-byte Folded Reload
	addi	s5, s5, 128
	ld	t1, 216(sp)                     # 8-byte Folded Reload
	addi	t1, t1, 128
	ld	t3, 224(sp)                     # 8-byte Folded Reload
	addi	t3, t3, 128
	ld	s3, 232(sp)                     # 8-byte Folded Reload
	addi	s3, s3, 128
	ld	s2, 240(sp)                     # 8-byte Folded Reload
	addi	s2, s2, 128
	ld	s6, 248(sp)                     # 8-byte Folded Reload
	addi	s6, s6, 128
	ld	s8, 256(sp)                     # 8-byte Folded Reload
	addi	s8, s8, 128
	ld	s9, 264(sp)                     # 8-byte Folded Reload
	addi	s9, s9, 128
	ld	a3, 272(sp)                     # 8-byte Folded Reload
	addi	a3, a3, 128
	ld	ra, 280(sp)                     # 8-byte Folded Reload
	addi	ra, ra, 128
	ld	a4, 152(sp)                     # 8-byte Folded Reload
	andi	a6, a4, 1
	ld	s10, 288(sp)                    # 8-byte Folded Reload
	addi	s10, s10, 128
	li	s0, 0
	bnez	a6, .LBB0_2
# %bb.9:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 7 is_stmt 0                 # source.c:0:7
	ld	a2, 56(sp)                      # 8-byte Folded Reload
	.loc	0 26 5 is_stmt 1                # source.c:26:5
	add	a2, a2, a0
	ld	a7, 104(sp)                     # 8-byte Folded Reload
	add	a7, a7, a0
	ld	t6, 48(sp)                      # 8-byte Folded Reload
	add	t6, t6, a0
	ld	t2, 96(sp)                      # 8-byte Folded Reload
	add	t2, t2, a0
	ld	s4, 40(sp)                      # 8-byte Folded Reload
	add	s4, s4, a0
	ld	t4, 88(sp)                      # 8-byte Folded Reload
	add	t4, t4, a0
	ld	s5, 32(sp)                      # 8-byte Folded Reload
	add	s5, s5, a0
	ld	t1, 80(sp)                      # 8-byte Folded Reload
	add	t1, t1, a0
	ld	t3, 144(sp)                     # 8-byte Folded Reload
	add	t3, t3, a0
	ld	s3, 120(sp)                     # 8-byte Folded Reload
	add	s3, s3, a0
	ld	s2, 136(sp)                     # 8-byte Folded Reload
	add	s2, s2, a0
	ld	a6, 112(sp)                     # 8-byte Folded Reload
	add	a6, a6, a0
	ld	s0, 24(sp)                      # 8-byte Folded Reload
	add	s0, s0, a0
	ld	s1, 72(sp)                      # 8-byte Folded Reload
	add	s1, s1, a0
	ld	a3, 16(sp)                      # 8-byte Folded Reload
	add	a3, a3, a0
	ld	ra, 64(sp)                      # 8-byte Folded Reload
	add	ra, ra, a0
	ld	a0, 8(sp)                       # 8-byte Folded Reload
	andi	s6, a0, 1
	ld	s10, 128(sp)                    # 8-byte Folded Reload
	addi	s10, s10, 1024
	li	a0, 0
	bnez	s6, .LBB0_1
# %bb.10:
	.loc	0 155 1 epilogue_begin          # source.c:155:1
	ld	ra, 504(sp)                     # 8-byte Folded Reload
	ld	s0, 496(sp)                     # 8-byte Folded Reload
	ld	s1, 488(sp)                     # 8-byte Folded Reload
	ld	s2, 480(sp)                     # 8-byte Folded Reload
	ld	s3, 472(sp)                     # 8-byte Folded Reload
	ld	s4, 464(sp)                     # 8-byte Folded Reload
	ld	s5, 456(sp)                     # 8-byte Folded Reload
	ld	s6, 448(sp)                     # 8-byte Folded Reload
	ld	s7, 440(sp)                     # 8-byte Folded Reload
	ld	s8, 432(sp)                     # 8-byte Folded Reload
	ld	s9, 424(sp)                     # 8-byte Folded Reload
	ld	s10, 416(sp)                    # 8-byte Folded Reload
	ld	s11, 408(sp)                    # 8-byte Folded Reload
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
	addi	sp, sp, 512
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
	.asciz	"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/pool_softmax_reorder_20261117/validation_rvv/8735ff7046d41a4a0060bcebe68a728231e81bfc4e2d91be5c5492599ecb699b" # string offset=114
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
