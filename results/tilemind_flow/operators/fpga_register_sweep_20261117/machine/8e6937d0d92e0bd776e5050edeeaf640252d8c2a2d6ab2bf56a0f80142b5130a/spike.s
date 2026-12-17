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
	addi	sp, sp, -336
	sd	ra, 328(sp)                     # 8-byte Folded Spill
	sd	s0, 320(sp)                     # 8-byte Folded Spill
	sd	s1, 312(sp)                     # 8-byte Folded Spill
	sd	s2, 304(sp)                     # 8-byte Folded Spill
	sd	s3, 296(sp)                     # 8-byte Folded Spill
	sd	s4, 288(sp)                     # 8-byte Folded Spill
	sd	s5, 280(sp)                     # 8-byte Folded Spill
	sd	s6, 272(sp)                     # 8-byte Folded Spill
	sd	s7, 264(sp)                     # 8-byte Folded Spill
	sd	s8, 256(sp)                     # 8-byte Folded Spill
	sd	s9, 248(sp)                     # 8-byte Folded Spill
	sd	s10, 240(sp)                    # 8-byte Folded Spill
	sd	s11, 232(sp)                    # 8-byte Folded Spill
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(I)
	lui	a7, 1
.Lpcrel_hi1:
	auipc	a2, %pcrel_hi(DX)
	li	a3, 17
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
.Lpcrel_hi2:
	auipc	a6, %pcrel_hi(DY)
	li	t5, 1
	lui	t0, 2
	li	s6, 8
	addi	t1, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	s8, a2, %pcrel_lo(.Lpcrel_hi1)
	slli	a3, a3, 8
	addiw	a0, a7, 320
	addiw	a2, a7, 64
	addiw	a5, a7, 192
	addiw	s1, a7, 128
	addiw	s0, a7, 448
	addiw	a1, a7, 384
	addi	t4, a6, %pcrel_lo(.Lpcrel_hi2)
	add	s3, t1, a7
	add	a7, a7, s8
	add	s7, t1, a3
	add	s4, s8, a3
	add	ra, t1, a0
	add	s9, s8, a0
	add	t6, t1, a2
	add	s10, s8, a2
	add	a0, s8, a5
	sd	a0, 168(sp)                     # 8-byte Folded Spill
	add	a5, a5, t1
	sd	a5, 160(sp)                     # 8-byte Folded Spill
	add	a0, s8, s1
	sd	a0, 152(sp)                     # 8-byte Folded Spill
	add	s1, s1, t1
	sd	s1, 144(sp)                     # 8-byte Folded Spill
	add	a0, s8, s0
	sd	a0, 136(sp)                     # 8-byte Folded Spill
	add	s0, s0, t1
	sd	s0, 128(sp)                     # 8-byte Folded Spill
	add	a0, s8, a1
	sd	a0, 120(sp)                     # 8-byte Folded Spill
	add	a1, a1, t1
	sd	a1, 112(sp)                     # 8-byte Folded Spill
	addi	a0, t4, 192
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
	sd	t4, 80(sp)                      # 8-byte Folded Spill
	sd	s10, 16(sp)                     # 8-byte Folded Spill
	sd	t6, 24(sp)                      # 8-byte Folded Spill
	sd	a7, 64(sp)                      # 8-byte Folded Spill
	mv	a3, a7
	sd	s3, 72(sp)                      # 8-byte Folded Spill
	sd	s9, 32(sp)                      # 8-byte Folded Spill
	sd	ra, 40(sp)                      # 8-byte Folded Spill
	sd	s4, 48(sp)                      # 8-byte Folded Spill
	sd	s8, 88(sp)                      # 8-byte Folded Spill
	sd	s7, 56(sp)                      # 8-byte Folded Spill
	sd	t1, 96(sp)                      # 8-byte Folded Spill
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
	sd	a5, 224(sp)                     # 8-byte Folded Spill
	li	s5, 0
	sd	t4, 216(sp)                     # 8-byte Folded Spill
	sd	s10, 208(sp)                    # 8-byte Folded Spill
	sd	t6, 200(sp)                     # 8-byte Folded Spill
	sd	a3, 192(sp)                     # 8-byte Folded Spill
	mv	a1, s3
	mv	a4, s9
	mv	s0, ra
	mv	t3, s4
	mv	a2, s8
	mv	t2, s7
	mv	s2, t1
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_4 Depth 4
	li	s11, 0
	mv	a7, t4
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	add	a6, s2, s11
.Lpcrel_hi3:
	auipc	a0, %pcrel_hi(.LCPI0_0)
	flw	fa5, %pcrel_lo(.Lpcrel_hi3)(a0)
	add	a0, a1, s11
	add	s1, t2, s11
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vle32.v	v3, (a0)
	#NO_APP
	addi	a0, a6, 256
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
	add	a0, a2, s11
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
	vle32.v	v3, (s1)
	#NO_APP
	add	s1, a3, s11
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
	vle32.v	v1, (a7)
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
	vmmv.m	v0, v27
	vse32.v	v3, (a0), v0.t
	#NO_APP
	#APP
	vmnot.m	v31, v29
	#NO_APP
	#APP
	vmand.mm	v27, v30, v31
	#NO_APP
	#APP
	vmnot.m	v31, v28
	#NO_APP
	#APP
	vmand.mm	v30, v27, v31
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vle32.v	v2, (s1), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vse32.v	v3, (s1), v0.t
	#NO_APP
	addi	s1, a0, 256
	#APP
	vmnot.m	v31, v28
	#NO_APP
	#APP
	vmand.mm	v30, v29, v31
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vle32.v	v2, (s1), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vse32.v	v3, (s1), v0.t
	#NO_APP
	add	s1, t3, s11
	#APP
	vmmv.m	v0, v28
	vle32.v	v2, (s1), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v28
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v28
	vse32.v	v3, (s1), v0.t
	#NO_APP
	addi	s1, a6, 64
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	add	s1, t6, s11
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vle32.v	v3, (s1)
	#NO_APP
	add	s1, s0, s11
	addi	a5, a6, 320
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
	addi	a5, a7, 64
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
	vle32.v	v3, (s1)
	#NO_APP
	add	s1, s10, s11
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
	vle32.v	v1, (a5)
	#NO_APP
	addi	a5, a0, 64
	addi	a0, a0, 320
	#APP
	vmmv.m	v0, v27
	vle32.v	v2, (a5), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v27
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v27
	vse32.v	v3, (a5), v0.t
	#NO_APP
	#APP
	vmnot.m	v31, v29
	#NO_APP
	#APP
	vmand.mm	v27, v30, v31
	#NO_APP
	#APP
	vmnot.m	v31, v28
	#NO_APP
	#APP
	vmand.mm	v30, v27, v31
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vle32.v	v2, (s1), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vse32.v	v3, (s1), v0.t
	#NO_APP
	#APP
	vmnot.m	v31, v28
	#NO_APP
	#APP
	vmand.mm	v30, v29, v31
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vle32.v	v2, (a0), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vse32.v	v3, (a0), v0.t
	#NO_APP
	add	a0, a4, s11
	#APP
	vmmv.m	v0, v28
	vle32.v	v2, (a0), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v28
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v28
	vse32.v	v3, (a0), v0.t
	#NO_APP
	addi	s11, s11, 512
	slli	a0, t5, 11
	addi	a7, a7, 256
	bne	s11, a0, .LBB0_4
# %bb.5:                                #   in Loop: Header=BB0_3 Depth=3
	addi	s5, s5, 1
	add	s2, s2, t0
	add	t2, t2, t0
	add	a2, a2, t0
	add	t3, t3, t0
	add	s0, s0, t0
	add	a4, a4, t0
	add	a1, a1, t0
	add	a3, a3, t0
	add	t6, t6, t0
	add	s10, s10, t0
	addi	t4, t4, 2047
	addi	t4, t4, 1
	bne	s5, s6, .LBB0_3
# %bb.6:                                #   in Loop: Header=BB0_2 Depth=2
	ld	a5, 224(sp)                     # 8-byte Folded Reload
	addi	a5, a5, 1
	lui	a1, 16
	add	t1, t1, a1
	add	s7, s7, a1
	add	s8, s8, a1
	add	s4, s4, a1
	add	ra, ra, a1
	add	s9, s9, a1
	add	s3, s3, a1
	ld	a3, 192(sp)                     # 8-byte Folded Reload
	add	a3, a3, a1
	ld	t6, 200(sp)                     # 8-byte Folded Reload
	add	t6, t6, a1
	ld	s10, 208(sp)                    # 8-byte Folded Reload
	add	s10, s10, a1
	lui	a1, 4
	ld	t4, 216(sp)                     # 8-byte Folded Reload
	add	t4, t4, a1
	li	a1, 32
	bne	a5, a1, .LBB0_2
# %bb.7:                                #   in Loop: Header=BB0_1 Depth=1
	li	a2, 0
	ld	s2, 112(sp)                     # 8-byte Folded Reload
	ld	s8, 120(sp)                     # 8-byte Folded Reload
	ld	s9, 128(sp)                     # 8-byte Folded Reload
	ld	t1, 136(sp)                     # 8-byte Folded Reload
	ld	s3, 144(sp)                     # 8-byte Folded Reload
	ld	s1, 152(sp)                     # 8-byte Folded Reload
	ld	s10, 96(sp)                     # 8-byte Folded Reload
	ld	s5, 160(sp)                     # 8-byte Folded Reload
	ld	t2, 88(sp)                      # 8-byte Folded Reload
	ld	t3, 168(sp)                     # 8-byte Folded Reload
	ld	t6, 104(sp)                     # 8-byte Folded Reload
.LBB0_8:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_9 Depth 3
                                        #         Child Loop BB0_10 Depth 4
	sd	a2, 224(sp)                     # 8-byte Folded Spill
	li	s4, 0
	sd	s2, 216(sp)                     # 8-byte Folded Spill
	sd	s8, 208(sp)                     # 8-byte Folded Spill
	sd	s9, 200(sp)                     # 8-byte Folded Spill
	sd	t1, 192(sp)                     # 8-byte Folded Spill
	sd	s3, 184(sp)                     # 8-byte Folded Spill
	sd	s1, 176(sp)                     # 8-byte Folded Spill
	mv	s11, s10
	mv	a1, s5
	mv	t4, t2
	mv	a4, t3
	mv	s7, t6
.LBB0_9:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_8 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_10 Depth 4
	li	a7, 0
	mv	ra, s7
.LBB0_10:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_8 Depth=2
                                        #       Parent Loop BB0_9 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	add	a5, s11, a7
	add	a3, s3, a7
	addi	a6, a5, 128
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	add	s0, s2, a7
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vle32.v	v3, (a3)
	#NO_APP
	addi	a3, a5, 384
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
	vle32.v	v1, (a3)
	#NO_APP
	addi	a2, ra, -64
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
	vle32.v	v3, (s0)
	#NO_APP
	add	a3, t4, a7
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
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a3, 128
	#APP
	vmmv.m	v0, v27
	vle32.v	v2, (a2), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v27
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v27
	vse32.v	v3, (a2), v0.t
	#NO_APP
	add	a2, s1, a7
	#APP
	vmnot.m	v31, v29
	#NO_APP
	#APP
	vmand.mm	v27, v30, v31
	#NO_APP
	#APP
	vmnot.m	v31, v28
	#NO_APP
	#APP
	vmand.mm	v30, v27, v31
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vle32.v	v2, (a2), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vse32.v	v3, (a2), v0.t
	#NO_APP
	addi	a2, a3, 384
	#APP
	vmnot.m	v31, v28
	#NO_APP
	#APP
	vmand.mm	v30, v29, v31
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vle32.v	v2, (a2), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vse32.v	v3, (a2), v0.t
	#NO_APP
	add	a2, s8, a7
	#APP
	vmmv.m	v0, v28
	vle32.v	v2, (a2), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v28
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v28
	vse32.v	v3, (a2), v0.t
	#NO_APP
	addi	a2, a5, 192
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	add	a2, a1, a7
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vle32.v	v3, (a2)
	#NO_APP
	add	a2, s9, a7
	addi	a5, a5, 448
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
	add	a5, a4, a7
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
	addi	a2, a3, 192
	addi	a3, a3, 448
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
	vle32.v	v1, (ra)
	#NO_APP
	#APP
	vmmv.m	v0, v27
	vle32.v	v2, (a2), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v27
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v27
	vse32.v	v3, (a2), v0.t
	#NO_APP
	#APP
	vmnot.m	v31, v29
	#NO_APP
	#APP
	vmand.mm	v27, v30, v31
	#NO_APP
	#APP
	vmnot.m	v31, v28
	#NO_APP
	#APP
	vmand.mm	v30, v27, v31
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vle32.v	v2, (a5), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vse32.v	v3, (a5), v0.t
	#NO_APP
	#APP
	vmnot.m	v31, v28
	#NO_APP
	#APP
	vmand.mm	v30, v29, v31
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vle32.v	v2, (a3), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vse32.v	v3, (a3), v0.t
	#NO_APP
	add	a2, t1, a7
	#APP
	vmmv.m	v0, v28
	vle32.v	v2, (a2), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v28
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v28
	vse32.v	v3, (a2), v0.t
	#NO_APP
	addi	a7, a7, 512
	addi	ra, ra, 256
	bne	a7, a0, .LBB0_10
# %bb.11:                               #   in Loop: Header=BB0_9 Depth=3
	addi	s4, s4, 1
	addi	s7, s7, 2047
	add	a4, a4, t0
	add	t4, t4, t0
	add	a1, a1, t0
	add	s11, s11, t0
	add	s1, s1, t0
	add	s3, s3, t0
	add	t1, t1, t0
	add	s9, s9, t0
	add	s8, s8, t0
	addi	s7, s7, 1
	add	s2, s2, t0
	bne	s4, s6, .LBB0_9
# %bb.12:                               #   in Loop: Header=BB0_8 Depth=2
	ld	a2, 224(sp)                     # 8-byte Folded Reload
	addi	a2, a2, 1
	lui	a1, 4
	add	t6, t6, a1
	lui	a1, 16
	add	t3, t3, a1
	add	t2, t2, a1
	add	s5, s5, a1
	add	s10, s10, a1
	ld	s1, 176(sp)                     # 8-byte Folded Reload
	add	s1, s1, a1
	ld	s3, 184(sp)                     # 8-byte Folded Reload
	add	s3, s3, a1
	ld	t1, 192(sp)                     # 8-byte Folded Reload
	add	t1, t1, a1
	ld	s9, 200(sp)                     # 8-byte Folded Reload
	add	s9, s9, a1
	ld	s8, 208(sp)                     # 8-byte Folded Reload
	add	s8, s8, a1
	ld	s2, 216(sp)                     # 8-byte Folded Reload
	add	s2, s2, a1
	li	a1, 32
	bne	a2, a1, .LBB0_8
# %bb.13:                               #   in Loop: Header=BB0_1 Depth=1
	ld	t1, 96(sp)                      # 8-byte Folded Reload
	add	t1, t1, a0
	ld	s7, 56(sp)                      # 8-byte Folded Reload
	add	s7, s7, a0
	ld	s8, 88(sp)                      # 8-byte Folded Reload
	add	s8, s8, a0
	ld	s4, 48(sp)                      # 8-byte Folded Reload
	add	s4, s4, a0
	ld	ra, 40(sp)                      # 8-byte Folded Reload
	add	ra, ra, a0
	ld	s9, 32(sp)                      # 8-byte Folded Reload
	add	s9, s9, a0
	ld	s3, 72(sp)                      # 8-byte Folded Reload
	add	s3, s3, a0
	ld	a7, 64(sp)                      # 8-byte Folded Reload
	add	a7, a7, a0
	ld	t6, 24(sp)                      # 8-byte Folded Reload
	add	t6, t6, a0
	ld	s10, 16(sp)                     # 8-byte Folded Reload
	add	s10, s10, a0
	ld	t4, 80(sp)                      # 8-byte Folded Reload
	addi	t4, t4, 1024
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
	ld	ra, 328(sp)                     # 8-byte Folded Reload
	ld	s0, 320(sp)                     # 8-byte Folded Reload
	ld	s1, 312(sp)                     # 8-byte Folded Reload
	ld	s2, 304(sp)                     # 8-byte Folded Reload
	ld	s3, 296(sp)                     # 8-byte Folded Reload
	ld	s4, 288(sp)                     # 8-byte Folded Reload
	ld	s5, 280(sp)                     # 8-byte Folded Reload
	ld	s6, 272(sp)                     # 8-byte Folded Reload
	ld	s7, 264(sp)                     # 8-byte Folded Reload
	ld	s8, 256(sp)                     # 8-byte Folded Reload
	ld	s9, 248(sp)                     # 8-byte Folded Reload
	ld	s10, 240(sp)                    # 8-byte Folded Reload
	ld	s11, 232(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 336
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
