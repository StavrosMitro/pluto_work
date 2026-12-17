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
	addi	sp, sp, -368
	sd	ra, 360(sp)                     # 8-byte Folded Spill
	sd	s0, 352(sp)                     # 8-byte Folded Spill
	sd	s1, 344(sp)                     # 8-byte Folded Spill
	sd	s2, 336(sp)                     # 8-byte Folded Spill
	sd	s3, 328(sp)                     # 8-byte Folded Spill
	sd	s4, 320(sp)                     # 8-byte Folded Spill
	sd	s5, 312(sp)                     # 8-byte Folded Spill
	sd	s6, 304(sp)                     # 8-byte Folded Spill
	sd	s7, 296(sp)                     # 8-byte Folded Spill
	sd	s8, 288(sp)                     # 8-byte Folded Spill
	sd	s9, 280(sp)                     # 8-byte Folded Spill
	sd	s10, 272(sp)                    # 8-byte Folded Spill
	sd	s11, 264(sp)                    # 8-byte Folded Spill
	sd	zero, 96(sp)                    # 8-byte Folded Spill
	li	a3, 32
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(DX)
.Lpcrel_hi1:
	auipc	s0, %pcrel_hi(I)
.Lpcrel_hi2:
	auipc	a2, %pcrel_hi(DY)
	li	a6, 5
	lui	t6, 1
	li	a7, 17
	li	t0, 9
	li	t2, 19
	li	s4, 21
	li	s1, 11
	li	a4, 23
	#APP
	vsetvli	zero, a3, e32, m1, ta, ma
	#NO_APP
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	a5, s0, %pcrel_lo(.Lpcrel_hi1)
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi2)
	sd	a2, 88(sp)                      # 8-byte Folded Spill
	slli	a3, a6, 10
	slli	a1, a7, 8
	slli	s3, t0, 9
	slli	t1, t2, 8
	slli	s4, s4, 8
	slli	s1, s1, 9
	slli	s0, a4, 8
	addi	a2, a0, 256
	sd	a2, 80(sp)                      # 8-byte Folded Spill
	addi	a2, a0, 512
	sd	a2, 72(sp)                      # 8-byte Folded Spill
	addi	a2, a0, 768
	sd	a2, 64(sp)                      # 8-byte Folded Spill
	addi	a2, a0, 1024
	sd	a2, 56(sp)                      # 8-byte Folded Spill
	addi	a2, a0, 1280
	sd	a2, 48(sp)                      # 8-byte Folded Spill
	addi	a2, a0, 1536
	sd	a2, 40(sp)                      # 8-byte Folded Spill
	addi	a2, a0, 1792
	sd	a2, 32(sp)                      # 8-byte Folded Spill
	sd	a0, 120(sp)                     # 8-byte Folded Spill
	sd	a0, 24(sp)                      # 8-byte Folded Spill
	sd	a5, 112(sp)                     # 8-byte Folded Spill
	sd	a5, 16(sp)                      # 8-byte Folded Spill
	li	a0, 1
	sd	s4, 224(sp)                     # 8-byte Folded Spill
	sd	s1, 256(sp)                     # 8-byte Folded Spill
	sd	s0, 216(sp)                     # 8-byte Folded Spill
	ld	s0, 216(sp)                     # 8-byte Folded Reload
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
	sd	a0, 8(sp)                       # 8-byte Folded Spill
	li	s11, 0
	li	a2, 1
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
	sd	a2, 104(sp)                     # 8-byte Folded Spill
	li	a2, 0
	slli	s11, s11, 2
	ld	a4, 88(sp)                      # 8-byte Folded Reload
	ld	s8, 32(sp)                      # 8-byte Folded Reload
	ld	s7, 40(sp)                      # 8-byte Folded Reload
	ld	s6, 48(sp)                      # 8-byte Folded Reload
	ld	s5, 56(sp)                      # 8-byte Folded Reload
	ld	t4, 64(sp)                      # 8-byte Folded Reload
	ld	t5, 72(sp)                      # 8-byte Folded Reload
	ld	a6, 80(sp)                      # 8-byte Folded Reload
	ld	s9, 24(sp)                      # 8-byte Folded Reload
	ld	ra, 16(sp)                      # 8-byte Folded Reload
	ld	a5, 96(sp)                      # 8-byte Folded Reload
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_4 Depth 4
	sd	a2, 208(sp)                     # 8-byte Folded Spill
	li	a0, 8
	sd	a4, 200(sp)                     # 8-byte Folded Spill
	sd	s8, 192(sp)                     # 8-byte Folded Spill
	sd	s7, 184(sp)                     # 8-byte Folded Spill
	sd	s6, 176(sp)                     # 8-byte Folded Spill
	sd	s5, 168(sp)                     # 8-byte Folded Spill
	sd	t4, 160(sp)                     # 8-byte Folded Spill
	sd	t5, 152(sp)                     # 8-byte Folded Spill
	sd	a6, 144(sp)                     # 8-byte Folded Spill
	sd	s9, 136(sp)                     # 8-byte Folded Spill
	sd	ra, 128(sp)                     # 8-byte Folded Spill
	ld	t0, 120(sp)                     # 8-byte Folded Reload
	ld	t3, 112(sp)                     # 8-byte Folded Reload
	sd	a5, 232(sp)                     # 8-byte Folded Spill
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	sd	a0, 248(sp)                     # 8-byte Folded Spill
	add	s10, ra, s11
.Lpcrel_hi3:
	auipc	a0, %pcrel_hi(.LCPI0_0)
	add	a7, t3, s11
	sd	a4, 240(sp)                     # 8-byte Folded Spill
	add	t2, a4, s11
	add	a2, s9, s11
	add	s2, t0, s11
	mv	a4, t1
	mv	t1, s3
	add	s3, a6, s11
	#APP
	vle32.v	v1, (s10)
	#NO_APP
	flw	fa5, %pcrel_lo(.Lpcrel_hi3)(a0)
	add	a7, a7, a5
	addi	a0, s10, 256
	add	s2, s2, a5
	add	a5, a7, t6
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vle32.v	v3, (a5)
	#NO_APP
	add	a5, a7, a1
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
	add	s1, s2, t6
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
	vle32.v	v3, (a5)
	#NO_APP
	add	t6, s2, a1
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
	vle32.v	v1, (t2)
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
	vle32.v	v2, (s1), v0.t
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
	vle32.v	v2, (s3), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v26
	vfadd.vv	v5, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v28
	vle32.v	v2, (t6), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v28
	vfadd.vv	v6, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v27
	vse32.v	v3, (a2), v0.t
	#NO_APP
	add	s4, t5, s11
	#APP
	vmmv.m	v0, v30
	vse32.v	v4, (s1), v0.t
	#NO_APP
	add	s1, t4, s11
	#APP
	vmmv.m	v0, v26
	vse32.v	v5, (s3), v0.t
	#NO_APP
	mv	s3, t1
	mv	t1, a4
	lui	a4, 2
	addi	a0, s10, 512
	#APP
	vmmv.m	v0, v28
	vse32.v	v6, (t6), v0.t
	#NO_APP
	lui	t6, 1
	addi	a2, s10, 768
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a7, s3
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vle32.v	v3, (a0)
	#NO_APP
	addi	a0, t2, 256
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
	vle32.v	v1, (a2)
	#NO_APP
	add	a2, a7, t1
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
	add	a5, s2, s3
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
	vle32.v	v1, (a0)
	#NO_APP
	add	a2, s2, t1
	#APP
	vmmv.m	v0, v27
	vle32.v	v2, (s4), v0.t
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
	vle32.v	v2, (s1), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v26
	vfadd.vv	v5, v2, v1, v0.t
	#NO_APP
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
	vse32.v	v3, (s4), v0.t
	#NO_APP
	ld	s4, 224(sp)                     # 8-byte Folded Reload
	add	a0, s5, s11
	#APP
	vmmv.m	v0, v30
	vse32.v	v4, (a5), v0.t
	#NO_APP
	add	a5, s6, s11
	#APP
	vmmv.m	v0, v26
	vse32.v	v5, (s1), v0.t
	#NO_APP
	addi	s1, s10, 1024
	#APP
	vmmv.m	v0, v28
	vse32.v	v6, (a2), v0.t
	#NO_APP
	addi	a2, s10, 1280
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	add	s1, a7, a3
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vle32.v	v3, (s1)
	#NO_APP
	addi	s1, t2, 512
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
	vle32.v	v1, (a2)
	#NO_APP
	add	a2, a7, s4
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
	add	a2, s2, a3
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
	vle32.v	v1, (s1)
	#NO_APP
	add	s1, s2, s4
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
	vle32.v	v2, (a5), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v26
	vfadd.vv	v5, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v28
	vle32.v	v2, (s1), v0.t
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
	vse32.v	v4, (a2), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v26
	vse32.v	v5, (a5), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v28
	vse32.v	v6, (s1), v0.t
	#NO_APP
	addi	a0, s10, 1536
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 256(sp)                     # 8-byte Folded Reload
	add	a0, a0, a7
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vle32.v	v3, (a0)
	#NO_APP
	addi	a0, s10, 1792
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
	add	a0, s7, s11
	add	a7, a7, s0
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
	vle32.v	v3, (a7)
	#NO_APP
	ld	s1, 256(sp)                     # 8-byte Folded Reload
	add	a2, s8, s11
	addi	a5, t2, 768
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
	add	a5, s2, s1
	add	s2, s2, s0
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
	vle32.v	v2, (a2), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v26
	vfadd.vv	v5, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v28
	vle32.v	v2, (s2), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v28
	vfadd.vv	v6, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v27
	vse32.v	v3, (a0), v0.t
	#NO_APP
	ld	a0, 248(sp)                     # 8-byte Folded Reload
	#APP
	vmmv.m	v0, v30
	vse32.v	v4, (a5), v0.t
	#NO_APP
	ld	a5, 232(sp)                     # 8-byte Folded Reload
	#APP
	vmmv.m	v0, v26
	vse32.v	v5, (a2), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v28
	vse32.v	v6, (s2), v0.t
	#NO_APP
	add	t3, t3, a4
	add	t0, t0, a4
	add	ra, ra, a4
	add	s9, s9, a4
	add	a6, a6, a4
	add	t5, t5, a4
	add	t4, t4, a4
	add	s5, s5, a4
	add	s6, s6, a4
	add	s7, s7, a4
	add	s8, s8, a4
	ld	a2, 240(sp)                     # 8-byte Folded Reload
	addi	t2, a2, 2047
	addi	a0, a0, -1
	addi	a4, t2, 1
	bnez	a0, .LBB0_4
# %bb.5:                                #   in Loop: Header=BB0_3 Depth=3
	ld	a2, 208(sp)                     # 8-byte Folded Reload
	addi	a2, a2, 1
	lui	a0, 16
	add	a5, a5, a0
	ld	ra, 128(sp)                     # 8-byte Folded Reload
	add	ra, ra, a0
	ld	s9, 136(sp)                     # 8-byte Folded Reload
	add	s9, s9, a0
	ld	a6, 144(sp)                     # 8-byte Folded Reload
	add	a6, a6, a0
	ld	t5, 152(sp)                     # 8-byte Folded Reload
	add	t5, t5, a0
	ld	t4, 160(sp)                     # 8-byte Folded Reload
	add	t4, t4, a0
	ld	s5, 168(sp)                     # 8-byte Folded Reload
	add	s5, s5, a0
	ld	s6, 176(sp)                     # 8-byte Folded Reload
	add	s6, s6, a0
	ld	s7, 184(sp)                     # 8-byte Folded Reload
	add	s7, s7, a0
	ld	s8, 192(sp)                     # 8-byte Folded Reload
	add	s8, s8, a0
	lui	a0, 4
	ld	a4, 200(sp)                     # 8-byte Folded Reload
	add	a4, a4, a0
	li	a0, 32
	bne	a2, a0, .LBB0_3
# %bb.6:                                #   in Loop: Header=BB0_2 Depth=2
	ld	a0, 104(sp)                     # 8-byte Folded Reload
	andi	a0, a0, 1
	li	s11, 32
	li	a2, 0
	bnez	a0, .LBB0_2
# %bb.7:                                #   in Loop: Header=BB0_1 Depth=1
	li	a0, 1
	slli	a0, a0, 11
	ld	a2, 8(sp)                       # 8-byte Folded Reload
	andi	a2, a2, 1
	ld	a4, 96(sp)                      # 8-byte Folded Reload
	add	a4, a4, a0
	sd	a4, 96(sp)                      # 8-byte Folded Spill
	ld	a4, 16(sp)                      # 8-byte Folded Reload
	add	a4, a4, a0
	sd	a4, 16(sp)                      # 8-byte Folded Spill
	ld	a4, 24(sp)                      # 8-byte Folded Reload
	add	a4, a4, a0
	sd	a4, 24(sp)                      # 8-byte Folded Spill
	ld	a4, 80(sp)                      # 8-byte Folded Reload
	add	a4, a4, a0
	sd	a4, 80(sp)                      # 8-byte Folded Spill
	ld	a4, 72(sp)                      # 8-byte Folded Reload
	add	a4, a4, a0
	sd	a4, 72(sp)                      # 8-byte Folded Spill
	ld	a4, 64(sp)                      # 8-byte Folded Reload
	add	a4, a4, a0
	sd	a4, 64(sp)                      # 8-byte Folded Spill
	ld	a4, 56(sp)                      # 8-byte Folded Reload
	add	a4, a4, a0
	sd	a4, 56(sp)                      # 8-byte Folded Spill
	ld	a4, 48(sp)                      # 8-byte Folded Reload
	add	a4, a4, a0
	sd	a4, 48(sp)                      # 8-byte Folded Spill
	ld	a4, 40(sp)                      # 8-byte Folded Reload
	add	a4, a4, a0
	sd	a4, 40(sp)                      # 8-byte Folded Spill
	ld	a4, 32(sp)                      # 8-byte Folded Reload
	add	a4, a4, a0
	sd	a4, 32(sp)                      # 8-byte Folded Spill
	ld	a0, 88(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 1024
	sd	a0, 88(sp)                      # 8-byte Folded Spill
	li	a0, 0
	bnez	a2, .LBB0_1
# %bb.8:
	ld	ra, 360(sp)                     # 8-byte Folded Reload
	ld	s0, 352(sp)                     # 8-byte Folded Reload
	ld	s1, 344(sp)                     # 8-byte Folded Reload
	ld	s2, 336(sp)                     # 8-byte Folded Reload
	ld	s3, 328(sp)                     # 8-byte Folded Reload
	ld	s4, 320(sp)                     # 8-byte Folded Reload
	ld	s5, 312(sp)                     # 8-byte Folded Reload
	ld	s6, 304(sp)                     # 8-byte Folded Reload
	ld	s7, 296(sp)                     # 8-byte Folded Reload
	ld	s8, 288(sp)                     # 8-byte Folded Reload
	ld	s9, 280(sp)                     # 8-byte Folded Reload
	ld	s10, 272(sp)                    # 8-byte Folded Reload
	ld	s11, 264(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 368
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
