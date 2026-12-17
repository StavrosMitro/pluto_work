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
	addi	sp, sp, -320
	sd	ra, 312(sp)                     # 8-byte Folded Spill
	sd	s0, 304(sp)                     # 8-byte Folded Spill
	sd	s1, 296(sp)                     # 8-byte Folded Spill
	sd	s2, 288(sp)                     # 8-byte Folded Spill
	sd	s3, 280(sp)                     # 8-byte Folded Spill
	sd	s4, 272(sp)                     # 8-byte Folded Spill
	sd	s5, 264(sp)                     # 8-byte Folded Spill
	sd	s6, 256(sp)                     # 8-byte Folded Spill
	sd	s7, 248(sp)                     # 8-byte Folded Spill
	sd	s8, 240(sp)                     # 8-byte Folded Spill
	sd	s9, 232(sp)                     # 8-byte Folded Spill
	sd	s10, 224(sp)                    # 8-byte Folded Spill
	sd	s11, 216(sp)                    # 8-byte Folded Spill
	sd	zero, 88(sp)                    # 8-byte Folded Spill
	li	a7, 32
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(DX)
.Lpcrel_hi1:
	auipc	a2, %pcrel_hi(I)
.Lpcrel_hi2:
	auipc	a5, %pcrel_hi(DY)
	li	a6, 5
	lui	s2, 1
	li	t6, 17
	li	t4, 9
	li	t0, 19
	li	t2, 21
	li	t1, 11
	li	s0, 23
	#APP
	vsetvli	zero, a7, e32, m1, ta, ma
	#NO_APP
	addi	a4, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	s1, a2, %pcrel_lo(.Lpcrel_hi1)
	addi	a0, a5, %pcrel_lo(.Lpcrel_hi2)
	sd	a0, 80(sp)                      # 8-byte Folded Spill
	slli	a3, a6, 10
	slli	a2, t6, 8
	slli	a0, t4, 9
	slli	s9, t0, 8
	slli	t4, t2, 8
	slli	t6, t1, 9
	slli	t5, s0, 8
	addi	a1, a4, 256
	sd	a1, 72(sp)                      # 8-byte Folded Spill
	addi	a1, a4, 512
	sd	a1, 64(sp)                      # 8-byte Folded Spill
	addi	a1, a4, 768
	sd	a1, 56(sp)                      # 8-byte Folded Spill
	addi	a1, a4, 1024
	sd	a1, 48(sp)                      # 8-byte Folded Spill
	addi	a1, a4, 1280
	sd	a1, 40(sp)                      # 8-byte Folded Spill
	addi	a1, a4, 1536
	sd	a1, 32(sp)                      # 8-byte Folded Spill
	addi	a1, a4, 1792
	sd	a1, 24(sp)                      # 8-byte Folded Spill
	sd	a4, 112(sp)                     # 8-byte Folded Spill
	sd	a4, 16(sp)                      # 8-byte Folded Spill
	sd	s1, 104(sp)                     # 8-byte Folded Spill
	sd	s1, 8(sp)                       # 8-byte Folded Spill
	li	a1, 1
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
	sd	a1, 0(sp)                       # 8-byte Folded Spill
	li	s11, 0
	li	a1, 1
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
	sd	a1, 96(sp)                      # 8-byte Folded Spill
	li	a5, 0
	slli	s11, s11, 2
	ld	t1, 80(sp)                      # 8-byte Folded Reload
	ld	s8, 24(sp)                      # 8-byte Folded Reload
	ld	s7, 32(sp)                      # 8-byte Folded Reload
	ld	s6, 40(sp)                      # 8-byte Folded Reload
	ld	s5, 48(sp)                      # 8-byte Folded Reload
	ld	s1, 56(sp)                      # 8-byte Folded Reload
	ld	s4, 64(sp)                      # 8-byte Folded Reload
	ld	s3, 72(sp)                      # 8-byte Folded Reload
	ld	a6, 16(sp)                      # 8-byte Folded Reload
	ld	s0, 8(sp)                       # 8-byte Folded Reload
	ld	a1, 88(sp)                      # 8-byte Folded Reload
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_4 Depth 4
	sd	a1, 208(sp)                     # 8-byte Folded Spill
	sd	a5, 200(sp)                     # 8-byte Folded Spill
	li	ra, 8
	sd	t1, 192(sp)                     # 8-byte Folded Spill
	sd	s8, 184(sp)                     # 8-byte Folded Spill
	sd	s7, 176(sp)                     # 8-byte Folded Spill
	sd	s6, 168(sp)                     # 8-byte Folded Spill
	sd	s5, 160(sp)                     # 8-byte Folded Spill
	sd	s1, 152(sp)                     # 8-byte Folded Spill
	sd	s4, 144(sp)                     # 8-byte Folded Spill
	sd	s3, 136(sp)                     # 8-byte Folded Spill
	sd	a6, 128(sp)                     # 8-byte Folded Spill
	sd	s0, 120(sp)                     # 8-byte Folded Spill
	ld	a1, 112(sp)                     # 8-byte Folded Reload
	ld	t3, 104(sp)                     # 8-byte Folded Reload
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	add	s10, s0, s11
.Lpcrel_hi3:
	auipc	a5, %pcrel_hi(.LCPI0_0)
	add	a7, t3, s11
	add	t0, t1, s11
	mv	t2, t6
	mv	t6, t4
	mv	t4, s9
	add	s9, a6, s11
	flw	fa5, %pcrel_lo(.Lpcrel_hi3)(a5)
	#APP
	vle32.v	v1, (s10)
	#NO_APP
	ld	a4, 208(sp)                     # 8-byte Folded Reload
	add	a7, a7, a4
	add	a5, a7, s2
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vle32.v	v3, (a5)
	#NO_APP
	addi	a5, s10, 256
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
	add	a5, a7, a2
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
	lui	a5, 1
	add	s2, a1, s11
	add	s2, s2, a4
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
	vle32.v	v1, (t0)
	#NO_APP
	#APP
	vmmv.m	v0, v27
	vle32.v	v2, (s9), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v27
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v27
	vse32.v	v3, (s9), v0.t
	#NO_APP
	mv	s9, t4
	mv	t4, t6
	mv	t6, t2
	lui	a4, 2
	add	a5, a5, s2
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
	add	a5, s3, s11
	#APP
	vmnot.m	v31, v28
	#NO_APP
	#APP
	vmand.mm	v30, v29, v31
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
	add	a5, s2, a2
	#APP
	vmmv.m	v0, v28
	vle32.v	v2, (a5), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v28
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v28
	vse32.v	v3, (a5), v0.t
	#NO_APP
	addi	a5, s10, 512
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	add	a5, a7, a0
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vle32.v	v3, (a5)
	#NO_APP
	addi	a5, s10, 768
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
	add	a5, a7, s9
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
	addi	a5, t0, 256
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
	add	a5, s4, s11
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
	add	a5, s2, a0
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
	add	a5, s1, s11
	#APP
	vmnot.m	v31, v28
	#NO_APP
	#APP
	vmand.mm	v30, v29, v31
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
	add	a5, s2, s9
	#APP
	vmmv.m	v0, v28
	vle32.v	v2, (a5), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v28
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v28
	vse32.v	v3, (a5), v0.t
	#NO_APP
	addi	a5, s10, 1024
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	add	a5, a7, a3
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vle32.v	v3, (a5)
	#NO_APP
	addi	a5, s10, 1280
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
	add	a5, a7, t4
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
	addi	a5, t0, 512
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
	add	a5, s5, s11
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
	add	a5, s2, a3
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
	add	a5, s6, s11
	#APP
	vmnot.m	v31, v28
	#NO_APP
	#APP
	vmand.mm	v30, v29, v31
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
	add	a5, s2, t4
	#APP
	vmmv.m	v0, v28
	vle32.v	v2, (a5), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v28
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v28
	vse32.v	v3, (a5), v0.t
	#NO_APP
	addi	a5, s10, 1536
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	add	a5, a7, t2
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vle32.v	v3, (a5)
	#NO_APP
	addi	a5, s10, 1792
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
	add	a7, a7, t5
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
	addi	a5, t0, 768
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
	add	a5, s7, s11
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
	add	a5, s2, t2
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
	add	a5, s8, s11
	#APP
	vmnot.m	v31, v28
	#NO_APP
	#APP
	vmand.mm	v30, v29, v31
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
	add	s2, s2, t5
	#APP
	vmmv.m	v0, v28
	vle32.v	v2, (s2), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v28
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v28
	vse32.v	v3, (s2), v0.t
	#NO_APP
	lui	s2, 1
	add	t3, t3, a4
	add	a1, a1, a4
	add	s0, s0, a4
	add	a6, a6, a4
	add	s3, s3, a4
	add	s4, s4, a4
	add	s1, s1, a4
	add	s5, s5, a4
	add	s6, s6, a4
	add	s7, s7, a4
	add	s8, s8, a4
	addi	t1, t1, 2047
	addi	ra, ra, -1
	addi	t1, t1, 1
	bnez	ra, .LBB0_4
# %bb.5:                                #   in Loop: Header=BB0_3 Depth=3
	ld	a5, 200(sp)                     # 8-byte Folded Reload
	addi	a5, a5, 1
	lui	a1, 16
	ld	a7, 208(sp)                     # 8-byte Folded Reload
	add	a7, a7, a1
	ld	s0, 120(sp)                     # 8-byte Folded Reload
	add	s0, s0, a1
	ld	a6, 128(sp)                     # 8-byte Folded Reload
	add	a6, a6, a1
	ld	s3, 136(sp)                     # 8-byte Folded Reload
	add	s3, s3, a1
	ld	s4, 144(sp)                     # 8-byte Folded Reload
	add	s4, s4, a1
	ld	s1, 152(sp)                     # 8-byte Folded Reload
	add	s1, s1, a1
	ld	s5, 160(sp)                     # 8-byte Folded Reload
	add	s5, s5, a1
	ld	s6, 168(sp)                     # 8-byte Folded Reload
	add	s6, s6, a1
	ld	s7, 176(sp)                     # 8-byte Folded Reload
	add	s7, s7, a1
	ld	s8, 184(sp)                     # 8-byte Folded Reload
	add	s8, s8, a1
	lui	a1, 4
	ld	t1, 192(sp)                     # 8-byte Folded Reload
	add	t1, t1, a1
	li	a4, 32
	mv	a1, a7
	bne	a5, a4, .LBB0_3
# %bb.6:                                #   in Loop: Header=BB0_2 Depth=2
	ld	a4, 96(sp)                      # 8-byte Folded Reload
	andi	a4, a4, 1
	li	s11, 32
	li	a1, 0
	bnez	a4, .LBB0_2
# %bb.7:                                #   in Loop: Header=BB0_1 Depth=1
	li	s1, 1
	slli	s1, s1, 11
	ld	a5, 0(sp)                       # 8-byte Folded Reload
	andi	a5, a5, 1
	ld	a4, 88(sp)                      # 8-byte Folded Reload
	add	a4, a4, s1
	sd	a4, 88(sp)                      # 8-byte Folded Spill
	ld	a1, 8(sp)                       # 8-byte Folded Reload
	add	a1, a1, s1
	sd	a1, 8(sp)                       # 8-byte Folded Spill
	ld	a1, 16(sp)                      # 8-byte Folded Reload
	add	a1, a1, s1
	sd	a1, 16(sp)                      # 8-byte Folded Spill
	ld	a1, 72(sp)                      # 8-byte Folded Reload
	add	a1, a1, s1
	sd	a1, 72(sp)                      # 8-byte Folded Spill
	ld	a1, 64(sp)                      # 8-byte Folded Reload
	add	a1, a1, s1
	sd	a1, 64(sp)                      # 8-byte Folded Spill
	ld	a1, 56(sp)                      # 8-byte Folded Reload
	add	a1, a1, s1
	sd	a1, 56(sp)                      # 8-byte Folded Spill
	ld	a1, 48(sp)                      # 8-byte Folded Reload
	add	a1, a1, s1
	sd	a1, 48(sp)                      # 8-byte Folded Spill
	ld	a1, 40(sp)                      # 8-byte Folded Reload
	add	a1, a1, s1
	sd	a1, 40(sp)                      # 8-byte Folded Spill
	ld	a1, 32(sp)                      # 8-byte Folded Reload
	add	a1, a1, s1
	sd	a1, 32(sp)                      # 8-byte Folded Spill
	ld	a1, 24(sp)                      # 8-byte Folded Reload
	add	a1, a1, s1
	sd	a1, 24(sp)                      # 8-byte Folded Spill
	ld	a4, 80(sp)                      # 8-byte Folded Reload
	addi	a4, a4, 1024
	sd	a4, 80(sp)                      # 8-byte Folded Spill
	li	a1, 0
	bnez	a5, .LBB0_1
# %bb.8:
	ld	ra, 312(sp)                     # 8-byte Folded Reload
	ld	s0, 304(sp)                     # 8-byte Folded Reload
	ld	s1, 296(sp)                     # 8-byte Folded Reload
	ld	s2, 288(sp)                     # 8-byte Folded Reload
	ld	s3, 280(sp)                     # 8-byte Folded Reload
	ld	s4, 272(sp)                     # 8-byte Folded Reload
	ld	s5, 264(sp)                     # 8-byte Folded Reload
	ld	s6, 256(sp)                     # 8-byte Folded Reload
	ld	s7, 248(sp)                     # 8-byte Folded Reload
	ld	s8, 240(sp)                     # 8-byte Folded Reload
	ld	s9, 232(sp)                     # 8-byte Folded Reload
	ld	s10, 224(sp)                    # 8-byte Folded Reload
	ld	s11, 216(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 320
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
