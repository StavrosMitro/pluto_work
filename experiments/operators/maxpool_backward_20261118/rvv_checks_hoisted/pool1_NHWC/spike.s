	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"simple.c"
	.section	.text.mp_pool1_nhwc_backward_batch32,"ax",@progbits
	.globl	mp_pool1_nhwc_backward_batch32  # -- Begin function mp_pool1_nhwc_backward_batch32
	.p2align	1
	.type	mp_pool1_nhwc_backward_batch32,@function
mp_pool1_nhwc_backward_batch32:         # @mp_pool1_nhwc_backward_batch32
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
	mv	a6, a1
	mv	t2, a0
	li	s8, 0
	li	s0, 0
	li	a5, 32
	lui	a4, 1
	li	a3, 8
	sd	a3, 48(sp)                      # 8-byte Folded Spill
	li	a3, 16
	lui	t5, 2
	li	t6, 1
	#APP
	vsetvli	t4, a5, e32, m1, ta, ma
	#NO_APP
	addiw	a4, a4, 128
	slli	t6, t6, 11
	add	t3, a2, a4
	slli	s1, t4, 2
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	sd	s0, 8(sp)                       # 8-byte Folded Spill
	sd	t2, 24(sp)                      # 8-byte Folded Spill
	sd	a6, 32(sp)                      # 8-byte Folded Spill
	sd	t1, 40(sp)                      # 8-byte Folded Spill
	sd	t3, 0(sp)                       # 8-byte Folded Spill
	sd	s8, 16(sp)                      # 8-byte Folded Spill
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	li	s9, 0
	mv	a0, t2
	mv	a1, a6
	mv	a2, t1
	mv	s3, t3
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	li	s2, 0
	mv	s4, a0
	mv	s5, a1
	mv	s6, a2
	mv	s7, s3
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_5 Depth 5
	li	a4, 0
	mv	s10, s4
	mv	s11, s5
	mv	ra, s6
	mv	s0, s7
.LBB0_5:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        #         Parent Loop BB0_4 Depth=4
                                        # =>        This Inner Loop Header: Depth=5
	addi	a7, ra, 128
	addi	t0, s0, -128
	add	a4, a4, t4
	#APP
	vle32.v	v1, (s10)
	vle32.v	v2, (s11)
	vmseq.vi	v0, v2, 0
	vmv.v.i	v3, 0
	vmerge.vvm	v3, v3, v1, v0
	vse32.v	v3, (ra)
	vmseq.vi	v0, v2, 1
	vmv.v.i	v3, 0
	vmerge.vvm	v3, v3, v1, v0
	vse32.v	v3, (a7)
	vmseq.vi	v0, v2, 2
	vmv.v.i	v3, 0
	vmerge.vvm	v3, v3, v1, v0
	vse32.v	v3, (t0)
	vmseq.vi	v0, v2, 3
	vmv.v.i	v3, 0
	vmerge.vvm	v3, v3, v1, v0
	vse32.v	v3, (s0)

	#NO_APP
	add	s0, s0, s1
	add	ra, ra, s1
	add	s11, s11, s1
	add	s10, s10, s1
	bltu	a4, a5, .LBB0_5
# %bb.6:                                #   in Loop: Header=BB0_4 Depth=4
	addi	s2, s2, 1
	addi	s7, s7, 256
	addi	s6, s6, 256
	addi	s5, s5, 128
	addi	s4, s4, 128
	bne	s2, a3, .LBB0_4
# %bb.7:                                #   in Loop: Header=BB0_3 Depth=3
	addi	s9, s9, 1
	add	s3, s3, t5
	add	a2, a2, t5
	add	a1, a1, t6
	add	a0, a0, t6
	bne	s9, a3, .LBB0_3
# %bb.8:                                #   in Loop: Header=BB0_2 Depth=2
	addi	s8, s8, 1
	lui	a0, 32
	add	t3, t3, a0
	add	t1, t1, a0
	lui	a0, 8
	add	a6, a6, a0
	add	t2, t2, a0
	ld	a0, 48(sp)                      # 8-byte Folded Reload
	bne	s8, a0, .LBB0_2
# %bb.9:                                #   in Loop: Header=BB0_1 Depth=1
	ld	s0, 8(sp)                       # 8-byte Folded Reload
	addiw	s0, s0, 1
	ld	s8, 16(sp)                      # 8-byte Folded Reload
	addi	s8, s8, 8
	ld	a0, 48(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 48(sp)                      # 8-byte Folded Spill
	lui	a0, 256
	ld	t3, 0(sp)                       # 8-byte Folded Reload
	add	t3, t3, a0
	ld	t1, 40(sp)                      # 8-byte Folded Reload
	add	t1, t1, a0
	ld	a6, 32(sp)                      # 8-byte Folded Reload
	lui	a4, 64
	add	a6, a6, a4
	ld	t2, 24(sp)                      # 8-byte Folded Reload
	add	t2, t2, a4
	li	a4, 4
	bne	s0, a4, .LBB0_1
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
	.size	mp_pool1_nhwc_backward_batch32, .Lfunc_end0-mp_pool1_nhwc_backward_batch32
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
