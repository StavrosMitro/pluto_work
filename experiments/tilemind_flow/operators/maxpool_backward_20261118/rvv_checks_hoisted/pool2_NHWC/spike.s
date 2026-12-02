	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"simple.c"
	.section	.text.mp_pool2_nhwc_backward_batch32,"ax",@progbits
	.globl	mp_pool2_nhwc_backward_batch32  # -- Begin function mp_pool2_nhwc_backward_batch32
	.p2align	1
	.type	mp_pool2_nhwc_backward_batch32,@function
mp_pool2_nhwc_backward_batch32:         # @mp_pool2_nhwc_backward_batch32
# %bb.0:
	addi	sp, sp, -160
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
	mv	t1, a2
	mv	t2, a1
	mv	t4, a0
	li	s7, 0
	li	a4, 64
	li	a5, 17
	li	t0, 1
	li	a3, 16
	sd	a3, 48(sp)                      # 8-byte Folded Spill
	li	a3, 8
	lui	t5, 2
	#APP
	vsetvli	t3, a4, e32, m1, ta, ma
	#NO_APP
	slli	a5, a5, 8
	add	s2, a2, a5
	slli	s0, t3, 2
	li	s1, 1
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	sd	s1, 0(sp)                       # 8-byte Folded Spill
	sd	t4, 24(sp)                      # 8-byte Folded Spill
	sd	t2, 32(sp)                      # 8-byte Folded Spill
	sd	t1, 40(sp)                      # 8-byte Folded Spill
	sd	s2, 8(sp)                       # 8-byte Folded Spill
	sd	s7, 16(sp)                      # 8-byte Folded Spill
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	li	s8, 0
	mv	a0, t4
	mv	a1, t2
	mv	a2, t1
	mv	t6, s2
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	li	s1, 0
	mv	s3, a0
	mv	s4, a1
	mv	s5, a2
	mv	s6, t6
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_5 Depth 5
	li	a5, 0
	mv	s9, s3
	mv	s10, s4
	mv	s11, s5
	mv	ra, s6
.LBB0_5:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        #         Parent Loop BB0_4 Depth=4
                                        # =>        This Inner Loop Header: Depth=5
	addi	a6, s11, 256
	addi	a7, ra, -256
	add	a5, a5, t3
	#APP
	vle32.v	v1, (s9)
	vle32.v	v2, (s10)
	vmseq.vi	v0, v2, 0
	vmv.v.i	v3, 0
	vmerge.vvm	v3, v3, v1, v0
	vse32.v	v3, (s11)
	vmseq.vi	v0, v2, 1
	vmv.v.i	v3, 0
	vmerge.vvm	v3, v3, v1, v0
	vse32.v	v3, (a6)
	vmseq.vi	v0, v2, 2
	vmv.v.i	v3, 0
	vmerge.vvm	v3, v3, v1, v0
	vse32.v	v3, (a7)
	vmseq.vi	v0, v2, 3
	vmv.v.i	v3, 0
	vmerge.vvm	v3, v3, v1, v0
	vse32.v	v3, (ra)

	#NO_APP
	add	ra, ra, s0
	add	s11, s11, s0
	add	s10, s10, s0
	add	s9, s9, s0
	bltu	a5, a4, .LBB0_5
# %bb.6:                                #   in Loop: Header=BB0_4 Depth=4
	addi	s1, s1, 1
	addi	s6, s6, 512
	addi	s5, s5, 512
	addi	s4, s4, 256
	addi	s3, s3, 256
	bne	s1, a3, .LBB0_4
# %bb.7:                                #   in Loop: Header=BB0_3 Depth=3
	addi	s8, s8, 1
	add	t6, t6, t5
	add	a2, a2, t5
	slli	a5, t0, 11
	add	a1, a1, a5
	add	a0, a0, a5
	bne	s8, a3, .LBB0_3
# %bb.8:                                #   in Loop: Header=BB0_2 Depth=2
	addi	s7, s7, 1
	lui	a0, 16
	add	s2, s2, a0
	add	t1, t1, a0
	lui	a0, 4
	add	t2, t2, a0
	add	t4, t4, a0
	ld	a0, 48(sp)                      # 8-byte Folded Reload
	bne	s7, a0, .LBB0_2
# %bb.9:                                #   in Loop: Header=BB0_1 Depth=1
	ld	s7, 16(sp)                      # 8-byte Folded Reload
	addi	s7, s7, 16
	ld	a0, 48(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 48(sp)                      # 8-byte Folded Spill
	lui	a0, 256
	ld	s2, 8(sp)                       # 8-byte Folded Reload
	add	s2, s2, a0
	ld	t1, 40(sp)                      # 8-byte Folded Reload
	add	t1, t1, a0
	ld	t2, 32(sp)                      # 8-byte Folded Reload
	lui	s1, 64
	add	t2, t2, s1
	ld	a5, 0(sp)                       # 8-byte Folded Reload
	andi	a5, a5, 1
	ld	t4, 24(sp)                      # 8-byte Folded Reload
	add	t4, t4, s1
	li	s1, 0
	bnez	a5, .LBB0_1
# %bb.10:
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
	addi	sp, sp, 160
	ret
.Lfunc_end0:
	.size	mp_pool2_nhwc_backward_batch32, .Lfunc_end0-mp_pool2_nhwc_backward_batch32
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
