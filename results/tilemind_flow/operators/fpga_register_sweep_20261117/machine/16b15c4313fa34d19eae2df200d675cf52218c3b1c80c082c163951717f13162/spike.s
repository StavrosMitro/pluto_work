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
# %bb.0:
	addi	sp, sp, -352
	sd	ra, 344(sp)                     # 8-byte Folded Spill
	sd	s0, 336(sp)                     # 8-byte Folded Spill
	sd	s1, 328(sp)                     # 8-byte Folded Spill
	sd	s2, 320(sp)                     # 8-byte Folded Spill
	sd	s3, 312(sp)                     # 8-byte Folded Spill
	sd	s4, 304(sp)                     # 8-byte Folded Spill
	sd	s5, 296(sp)                     # 8-byte Folded Spill
	sd	s6, 288(sp)                     # 8-byte Folded Spill
	sd	s7, 280(sp)                     # 8-byte Folded Spill
	sd	s8, 272(sp)                     # 8-byte Folded Spill
	sd	s9, 264(sp)                     # 8-byte Folded Spill
	sd	s10, 256(sp)                    # 8-byte Folded Spill
	sd	s11, 248(sp)                    # 8-byte Folded Spill
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(I)
	lui	t0, 1
.Lpcrel_hi1:
	auipc	a2, %pcrel_hi(DX)
	li	a3, 17
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
.Lpcrel_hi2:
	auipc	a6, %pcrel_hi(DY)
	li	t4, 1
	lui	a7, 16
	lui	t6, 4
	addi	t1, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	s5, a2, %pcrel_lo(.Lpcrel_hi1)
	slli	a3, a3, 8
	addiw	a0, t0, 320
	addiw	a2, t0, 64
	addiw	a5, t0, 192
	addiw	s1, t0, 128
	addiw	a1, t0, 448
	addiw	t2, t0, 384
	addi	s6, a6, %pcrel_lo(.Lpcrel_hi2)
	add	s0, t1, t0
	add	s4, s5, t0
	add	s8, t1, a3
	add	a6, s5, a3
	add	ra, t1, a0
	add	s3, s5, a0
	add	a3, t1, a2
	add	a2, a2, s5
	add	a0, s5, a5
	sd	a0, 168(sp)                     # 8-byte Folded Spill
	add	a5, a5, t1
	sd	a5, 160(sp)                     # 8-byte Folded Spill
	add	a0, s5, s1
	sd	a0, 152(sp)                     # 8-byte Folded Spill
	add	s1, s1, t1
	sd	s1, 144(sp)                     # 8-byte Folded Spill
	add	a0, s5, a1
	sd	a0, 136(sp)                     # 8-byte Folded Spill
	add	a1, a1, t1
	sd	a1, 128(sp)                     # 8-byte Folded Spill
	add	a0, s5, t2
	sd	a0, 120(sp)                     # 8-byte Folded Spill
	add	t2, t2, t1
	sd	t2, 112(sp)                     # 8-byte Folded Spill
	addi	a0, s6, 192
	sd	a0, 104(sp)                     # 8-byte Folded Spill
	li	a0, 1
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #     Child Loop BB0_8 Depth 2
                                        #       Child Loop BB0_9 Depth 3
                                        #         Child Loop BB0_10 Depth 4
	sd	a0, 8(sp)                       # 8-byte Folded Spill
	li	a5, 0
	sd	s6, 80(sp)                      # 8-byte Folded Spill
	sd	a2, 16(sp)                      # 8-byte Folded Spill
	mv	t5, a2
	sd	a3, 24(sp)                      # 8-byte Folded Spill
	mv	t2, a3
	sd	s4, 64(sp)                      # 8-byte Folded Spill
	sd	s0, 72(sp)                      # 8-byte Folded Spill
	mv	a2, s0
	sd	s3, 32(sp)                      # 8-byte Folded Spill
	sd	ra, 40(sp)                      # 8-byte Folded Spill
	sd	a6, 48(sp)                      # 8-byte Folded Spill
	sd	s5, 88(sp)                      # 8-byte Folded Spill
	sd	s8, 56(sp)                      # 8-byte Folded Spill
	sd	t1, 96(sp)                      # 8-byte Folded Spill
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
	sd	a5, 240(sp)                     # 8-byte Folded Spill
	li	t3, 0
	sd	s6, 232(sp)                     # 8-byte Folded Spill
	sd	t5, 224(sp)                     # 8-byte Folded Spill
	sd	t2, 216(sp)                     # 8-byte Folded Spill
	sd	s4, 208(sp)                     # 8-byte Folded Spill
	sd	a2, 200(sp)                     # 8-byte Folded Spill
	mv	a3, s3
	mv	s1, ra
	mv	s2, a6
	mv	s9, s5
	mv	s10, s8
	mv	t0, t1
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_4 Depth 4
	li	s11, 0
	mv	s7, s6
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	add	a0, t0, s11
.Lpcrel_hi3:
	auipc	a1, %pcrel_hi(.LCPI0_0)
	add	s0, a2, s11
	add	a4, s10, s11
	flw	fa5, %pcrel_lo(.Lpcrel_hi3)(a1)
	add	a1, s9, s11
	add	a5, s4, s11
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vle32.v	v3, (s0)
	#NO_APP
	addi	s0, a0, 256
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v4, v2, v1, v0
	#NO_APP
	#APP
	vmflt.vv	v30, v4, v3
	#NO_APP
	#APP
	vmnot.m	v29, v30
	#NO_APP
	#APP
	vmand.mm	v28, v31, v29
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	add	s0, s2, s11
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v2, v4, v3, v0
	#NO_APP
	#APP
	vmflt.vv	v29, v2, v1
	#NO_APP
	#APP
	vmnot.m	v27, v29
	#NO_APP
	#APP
	vmand.mm	v26, v28, v27
	#NO_APP
	#APP
	vle32.v	v3, (a4)
	#NO_APP
	addi	a4, a1, 256
	#APP
	vmmv.m	v0, v29
	vmerge.vvm	v4, v2, v1, v0
	#NO_APP
	#APP
	vmflt.vv	v28, v4, v3
	#NO_APP
	#APP
	vmnot.m	v27, v28
	#NO_APP
	#APP
	vmand.mm	v25, v26, v27
	#NO_APP
	#APP
	vmor.mm	v27, v31, v30
	#NO_APP
	#APP
	vmor.mm	v31, v27, v29
	#NO_APP
	#APP
	vmor.mm	v27, v31, v28
	#NO_APP
	#APP
	vmnot.m	v31, v27
	#NO_APP
	#APP
	vmor.mm	v27, v25, v31
	#NO_APP
	#APP
	vle32.v	v1, (s7)
	#NO_APP
	#APP
	vmmv.m	v0, v27
	vle32.v	v2, (a1), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v27
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	#APP
	vmnot.m	v31, v29
	#NO_APP
	#APP
	vmand.mm	v26, v30, v31
	#NO_APP
	#APP
	vmnot.m	v31, v28
	#NO_APP
	#APP
	vmand.mm	v30, v26, v31
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vle32.v	v2, (a5), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfadd.vv	v4, v2, v1, v0.t
	#NO_APP
	#APP
	vmnot.m	v31, v28
	#NO_APP
	#APP
	vmand.mm	v26, v29, v31
	#NO_APP
	#APP
	vmmv.m	v0, v26
	vle32.v	v2, (a4), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v26
	vfadd.vv	v5, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v28
	vle32.v	v2, (s0), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v28
	vfadd.vv	v6, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v27
	vse32.v	v3, (a1), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vse32.v	v4, (a5), v0.t
	#NO_APP
	add	a5, t2, s11
	#APP
	vmmv.m	v0, v26
	vse32.v	v5, (a4), v0.t
	#NO_APP
	add	a4, s1, s11
	#APP
	vmmv.m	v0, v28
	vse32.v	v6, (s0), v0.t
	#NO_APP
	addi	s0, a0, 64
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, s7, 64
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vle32.v	v3, (a5)
	#NO_APP
	add	a5, t5, s11
	addi	a0, a0, 320
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v4, v2, v1, v0
	#NO_APP
	#APP
	vmflt.vv	v30, v4, v3
	#NO_APP
	#APP
	vmnot.m	v29, v30
	#NO_APP
	#APP
	vmand.mm	v28, v31, v29
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a1, 64
	addi	a1, a1, 320
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v2, v4, v3, v0
	#NO_APP
	#APP
	vmflt.vv	v29, v2, v1
	#NO_APP
	#APP
	vmnot.m	v27, v29
	#NO_APP
	#APP
	vmand.mm	v26, v28, v27
	#NO_APP
	#APP
	vle32.v	v3, (a4)
	#NO_APP
	#APP
	vmmv.m	v0, v29
	vmerge.vvm	v4, v2, v1, v0
	#NO_APP
	#APP
	vmflt.vv	v28, v4, v3
	#NO_APP
	#APP
	vmnot.m	v27, v28
	#NO_APP
	#APP
	vmand.mm	v25, v26, v27
	#NO_APP
	#APP
	vmor.mm	v27, v31, v30
	#NO_APP
	#APP
	vmor.mm	v31, v27, v29
	#NO_APP
	#APP
	vmor.mm	v27, v31, v28
	#NO_APP
	#APP
	vmnot.m	v31, v27
	#NO_APP
	#APP
	vmor.mm	v27, v25, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	#APP
	vmmv.m	v0, v27
	vle32.v	v2, (a0), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v27
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	#APP
	vmnot.m	v31, v29
	#NO_APP
	#APP
	vmand.mm	v26, v30, v31
	#NO_APP
	#APP
	vmnot.m	v31, v28
	#NO_APP
	#APP
	vmand.mm	v30, v26, v31
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vle32.v	v2, (a5), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfadd.vv	v4, v2, v1, v0.t
	#NO_APP
	#APP
	vmnot.m	v31, v28
	#NO_APP
	#APP
	vmand.mm	v26, v29, v31
	#NO_APP
	#APP
	vmmv.m	v0, v26
	vle32.v	v2, (a1), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v26
	vfadd.vv	v5, v2, v1, v0.t
	#NO_APP
	add	a4, a3, s11
	#APP
	vmmv.m	v0, v28
	vle32.v	v2, (a4), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v28
	vfadd.vv	v6, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v27
	vse32.v	v3, (a0), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vse32.v	v4, (a5), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v26
	vse32.v	v5, (a1), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v28
	vse32.v	v6, (a4), v0.t
	#NO_APP
	addi	s11, s11, 512
	slli	a0, t4, 11
	addi	s7, s7, 256
	bne	s11, a0, .LBB0_4
# %bb.5:                                #   in Loop: Header=BB0_3 Depth=3
	addi	t3, t3, 1
	lui	a1, 2
	add	t0, t0, a1
	add	s10, s10, a1
	add	s9, s9, a1
	add	s2, s2, a1
	add	s1, s1, a1
	add	a3, a3, a1
	add	a2, a2, a1
	add	s4, s4, a1
	add	t2, t2, a1
	add	t5, t5, a1
	addi	s6, s6, 2047
	addi	s6, s6, 1
	li	a1, 8
	bne	t3, a1, .LBB0_3
# %bb.6:                                #   in Loop: Header=BB0_2 Depth=2
	ld	a5, 240(sp)                     # 8-byte Folded Reload
	addi	a5, a5, 1
	add	t1, t1, a7
	add	s8, s8, a7
	add	s5, s5, a7
	add	a6, a6, a7
	add	ra, ra, a7
	add	s3, s3, a7
	ld	a2, 200(sp)                     # 8-byte Folded Reload
	add	a2, a2, a7
	ld	s4, 208(sp)                     # 8-byte Folded Reload
	add	s4, s4, a7
	ld	t2, 216(sp)                     # 8-byte Folded Reload
	add	t2, t2, a7
	ld	t5, 224(sp)                     # 8-byte Folded Reload
	add	t5, t5, a7
	ld	s6, 232(sp)                     # 8-byte Folded Reload
	add	s6, s6, t6
	li	a1, 32
	bne	a5, a1, .LBB0_2
# %bb.7:                                #   in Loop: Header=BB0_1 Depth=1
	li	a2, 0
	ld	a3, 112(sp)                     # 8-byte Folded Reload
	ld	s8, 120(sp)                     # 8-byte Folded Reload
	ld	a4, 128(sp)                     # 8-byte Folded Reload
	ld	s9, 136(sp)                     # 8-byte Folded Reload
	ld	s6, 144(sp)                     # 8-byte Folded Reload
	ld	s5, 152(sp)                     # 8-byte Folded Reload
	ld	t3, 96(sp)                      # 8-byte Folded Reload
	ld	t0, 160(sp)                     # 8-byte Folded Reload
	ld	s4, 88(sp)                      # 8-byte Folded Reload
	ld	t2, 168(sp)                     # 8-byte Folded Reload
	ld	s10, 104(sp)                    # 8-byte Folded Reload
.LBB0_8:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_9 Depth 3
                                        #         Child Loop BB0_10 Depth 4
	sd	a2, 240(sp)                     # 8-byte Folded Spill
	li	s2, 0
	sd	a3, 232(sp)                     # 8-byte Folded Spill
	mv	a7, a3
	sd	s8, 224(sp)                     # 8-byte Folded Spill
	sd	a4, 216(sp)                     # 8-byte Folded Spill
	mv	t6, a4
	sd	s9, 208(sp)                     # 8-byte Folded Spill
	sd	s6, 200(sp)                     # 8-byte Folded Spill
	sd	s5, 192(sp)                     # 8-byte Folded Spill
	sd	t3, 184(sp)                     # 8-byte Folded Spill
	sd	t0, 176(sp)                     # 8-byte Folded Spill
	mv	t5, s4
	mv	s3, t2
	mv	ra, s10
.LBB0_9:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_8 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_10 Depth 4
	li	s11, 0
	mv	s0, ra
.LBB0_10:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_8 Depth=2
                                        #       Parent Loop BB0_9 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	add	a6, t3, s11
	add	a4, s6, s11
	add	a3, a7, s11
	addi	s7, s0, -64
	add	t1, t5, s11
	addi	a2, a6, 128
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	add	a2, s5, s11
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vle32.v	v3, (a4)
	#NO_APP
	addi	a4, a6, 384
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v4, v2, v1, v0
	#NO_APP
	#APP
	vmflt.vv	v30, v4, v3
	#NO_APP
	#APP
	vmnot.m	v29, v30
	#NO_APP
	#APP
	vmand.mm	v28, v31, v29
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	add	a4, s8, s11
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v2, v4, v3, v0
	#NO_APP
	#APP
	vmflt.vv	v29, v2, v1
	#NO_APP
	#APP
	vmnot.m	v27, v29
	#NO_APP
	#APP
	vmand.mm	v26, v28, v27
	#NO_APP
	#APP
	vle32.v	v3, (a3)
	#NO_APP
	addi	a3, t1, 128
	#APP
	vmmv.m	v0, v29
	vmerge.vvm	v4, v2, v1, v0
	#NO_APP
	#APP
	vmflt.vv	v28, v4, v3
	#NO_APP
	#APP
	vmnot.m	v27, v28
	#NO_APP
	#APP
	vmand.mm	v25, v26, v27
	#NO_APP
	#APP
	vmor.mm	v27, v31, v30
	#NO_APP
	#APP
	vmor.mm	v31, v27, v29
	#NO_APP
	#APP
	vmor.mm	v27, v31, v28
	#NO_APP
	#APP
	vmnot.m	v31, v27
	#NO_APP
	#APP
	vmor.mm	v27, v25, v31
	#NO_APP
	#APP
	vle32.v	v1, (s7)
	#NO_APP
	addi	a1, t1, 384
	#APP
	vmmv.m	v0, v27
	vle32.v	v2, (a3), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v27
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	#APP
	vmnot.m	v31, v29
	#NO_APP
	#APP
	vmand.mm	v26, v30, v31
	#NO_APP
	#APP
	vmnot.m	v31, v28
	#NO_APP
	#APP
	vmand.mm	v30, v26, v31
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vle32.v	v2, (a2), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfadd.vv	v4, v2, v1, v0.t
	#NO_APP
	#APP
	vmnot.m	v31, v28
	#NO_APP
	#APP
	vmand.mm	v26, v29, v31
	#NO_APP
	#APP
	vmmv.m	v0, v26
	vle32.v	v2, (a1), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v26
	vfadd.vv	v5, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v28
	vle32.v	v2, (a4), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v28
	vfadd.vv	v6, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v27
	vse32.v	v3, (a3), v0.t
	#NO_APP
	add	a3, t0, s11
	#APP
	vmmv.m	v0, v30
	vse32.v	v4, (a2), v0.t
	#NO_APP
	add	a2, t6, s11
	#APP
	vmmv.m	v0, v26
	vse32.v	v5, (a1), v0.t
	#NO_APP
	add	a1, s3, s11
	#APP
	vmmv.m	v0, v28
	vse32.v	v6, (a4), v0.t
	#NO_APP
	addi	a4, a6, 192
	addi	a5, a6, 448
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addi	a4, t1, 192
	addi	s1, t1, 448
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vle32.v	v3, (a3)
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v4, v2, v1, v0
	#NO_APP
	#APP
	vmflt.vv	v30, v4, v3
	#NO_APP
	#APP
	vmnot.m	v29, v30
	#NO_APP
	#APP
	vmand.mm	v28, v31, v29
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v2, v4, v3, v0
	#NO_APP
	#APP
	vmflt.vv	v29, v2, v1
	#NO_APP
	#APP
	vmnot.m	v27, v29
	#NO_APP
	#APP
	vmand.mm	v26, v28, v27
	#NO_APP
	#APP
	vle32.v	v3, (a2)
	#NO_APP
	#APP
	vmmv.m	v0, v29
	vmerge.vvm	v4, v2, v1, v0
	#NO_APP
	#APP
	vmflt.vv	v28, v4, v3
	#NO_APP
	#APP
	vmnot.m	v27, v28
	#NO_APP
	#APP
	vmand.mm	v25, v26, v27
	#NO_APP
	#APP
	vmor.mm	v27, v31, v30
	#NO_APP
	#APP
	vmor.mm	v31, v27, v29
	#NO_APP
	#APP
	vmor.mm	v27, v31, v28
	#NO_APP
	#APP
	vmnot.m	v31, v27
	#NO_APP
	#APP
	vmor.mm	v27, v25, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	#APP
	vmmv.m	v0, v27
	vle32.v	v2, (a4), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v27
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	#APP
	vmnot.m	v31, v29
	#NO_APP
	#APP
	vmand.mm	v26, v30, v31
	#NO_APP
	#APP
	vmnot.m	v31, v28
	#NO_APP
	#APP
	vmand.mm	v30, v26, v31
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vle32.v	v2, (a1), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfadd.vv	v4, v2, v1, v0.t
	#NO_APP
	#APP
	vmnot.m	v31, v28
	#NO_APP
	#APP
	vmand.mm	v26, v29, v31
	#NO_APP
	#APP
	vmmv.m	v0, v26
	vle32.v	v2, (s1), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v26
	vfadd.vv	v5, v2, v1, v0.t
	#NO_APP
	add	a2, s9, s11
	#APP
	vmmv.m	v0, v28
	vle32.v	v2, (a2), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v28
	vfadd.vv	v6, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v27
	vse32.v	v3, (a4), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vse32.v	v4, (a1), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v26
	vse32.v	v5, (s1), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v28
	vse32.v	v6, (a2), v0.t
	#NO_APP
	addi	s11, s11, 512
	addi	s0, s0, 256
	bne	s11, a0, .LBB0_10
# %bb.11:                               #   in Loop: Header=BB0_9 Depth=3
	addi	s2, s2, 1
	addi	ra, ra, 2047
	lui	a1, 2
	add	s3, s3, a1
	add	t5, t5, a1
	add	t0, t0, a1
	add	t3, t3, a1
	add	s5, s5, a1
	add	s6, s6, a1
	add	s9, s9, a1
	add	t6, t6, a1
	add	s8, s8, a1
	addi	ra, ra, 1
	add	a7, a7, a1
	li	a1, 8
	bne	s2, a1, .LBB0_9
# %bb.12:                               #   in Loop: Header=BB0_8 Depth=2
	ld	a2, 240(sp)                     # 8-byte Folded Reload
	addi	a2, a2, 1
	lui	t6, 4
	add	s10, s10, t6
	lui	a7, 16
	add	t2, t2, a7
	add	s4, s4, a7
	ld	t0, 176(sp)                     # 8-byte Folded Reload
	add	t0, t0, a7
	ld	t3, 184(sp)                     # 8-byte Folded Reload
	add	t3, t3, a7
	ld	s5, 192(sp)                     # 8-byte Folded Reload
	add	s5, s5, a7
	ld	s6, 200(sp)                     # 8-byte Folded Reload
	add	s6, s6, a7
	ld	s9, 208(sp)                     # 8-byte Folded Reload
	add	s9, s9, a7
	ld	a4, 216(sp)                     # 8-byte Folded Reload
	add	a4, a4, a7
	ld	s8, 224(sp)                     # 8-byte Folded Reload
	add	s8, s8, a7
	ld	a3, 232(sp)                     # 8-byte Folded Reload
	add	a3, a3, a7
	li	a1, 32
	bne	a2, a1, .LBB0_8
# %bb.13:                               #   in Loop: Header=BB0_1 Depth=1
	ld	t1, 96(sp)                      # 8-byte Folded Reload
	add	t1, t1, a0
	ld	s8, 56(sp)                      # 8-byte Folded Reload
	add	s8, s8, a0
	ld	s5, 88(sp)                      # 8-byte Folded Reload
	add	s5, s5, a0
	ld	a6, 48(sp)                      # 8-byte Folded Reload
	add	a6, a6, a0
	ld	ra, 40(sp)                      # 8-byte Folded Reload
	add	ra, ra, a0
	ld	s3, 32(sp)                      # 8-byte Folded Reload
	add	s3, s3, a0
	ld	s0, 72(sp)                      # 8-byte Folded Reload
	add	s0, s0, a0
	ld	s4, 64(sp)                      # 8-byte Folded Reload
	add	s4, s4, a0
	ld	a3, 24(sp)                      # 8-byte Folded Reload
	add	a3, a3, a0
	ld	a2, 16(sp)                      # 8-byte Folded Reload
	add	a2, a2, a0
	ld	s6, 80(sp)                      # 8-byte Folded Reload
	addi	s6, s6, 1024
	ld	a1, 104(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 1024
	sd	a1, 104(sp)                     # 8-byte Folded Spill
	ld	a1, 168(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 168(sp)                     # 8-byte Folded Spill
	ld	a1, 160(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 160(sp)                     # 8-byte Folded Spill
	ld	a1, 152(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 152(sp)                     # 8-byte Folded Spill
	ld	a1, 144(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 144(sp)                     # 8-byte Folded Spill
	ld	a1, 136(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 136(sp)                     # 8-byte Folded Spill
	ld	a1, 128(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 128(sp)                     # 8-byte Folded Spill
	ld	a1, 120(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 120(sp)                     # 8-byte Folded Spill
	ld	a1, 8(sp)                       # 8-byte Folded Reload
	andi	a1, a1, 1
	ld	a5, 112(sp)                     # 8-byte Folded Reload
	add	a5, a5, a0
	sd	a5, 112(sp)                     # 8-byte Folded Spill
	li	a0, 0
	bnez	a1, .LBB0_1
# %bb.14:
	ld	ra, 344(sp)                     # 8-byte Folded Reload
	ld	s0, 336(sp)                     # 8-byte Folded Reload
	ld	s1, 328(sp)                     # 8-byte Folded Reload
	ld	s2, 320(sp)                     # 8-byte Folded Reload
	ld	s3, 312(sp)                     # 8-byte Folded Reload
	ld	s4, 304(sp)                     # 8-byte Folded Reload
	ld	s5, 296(sp)                     # 8-byte Folded Reload
	ld	s6, 288(sp)                     # 8-byte Folded Reload
	ld	s7, 280(sp)                     # 8-byte Folded Reload
	ld	s8, 272(sp)                     # 8-byte Folded Reload
	ld	s9, 264(sp)                     # 8-byte Folded Reload
	ld	s10, 256(sp)                    # 8-byte Folded Reload
	ld	s11, 248(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 352
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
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

	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
	.addrsig_sym I
	.addrsig_sym DY
	.addrsig_sym DX
