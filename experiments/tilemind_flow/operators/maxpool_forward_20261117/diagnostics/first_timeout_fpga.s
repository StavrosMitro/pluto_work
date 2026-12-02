	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_c2p0_zicsr2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zve32f1p0_zve32x1p0_zve64f1p0_zve64x1p0_zvl32b1p0_zvl64b1p0"
	.file	"source.c"
	.section	.text.mp_pool1_nchw_batch32,"ax",@progbits
	.globl	mp_pool1_nchw_batch32           # -- Begin function mp_pool1_nchw_batch32
	.p2align	1
	.type	mp_pool1_nchw_batch32,@function
mp_pool1_nchw_batch32:                  # @mp_pool1_nchw_batch32
# %bb.0:
	addi	sp, sp, -176
	sd	ra, 168(sp)                     # 8-byte Folded Spill
	sd	s0, 160(sp)                     # 8-byte Folded Spill
	sd	s1, 152(sp)                     # 8-byte Folded Spill
	sd	s2, 144(sp)                     # 8-byte Folded Spill
	sd	s3, 136(sp)                     # 8-byte Folded Spill
	sd	s4, 128(sp)                     # 8-byte Folded Spill
	sd	s5, 120(sp)                     # 8-byte Folded Spill
	sd	s6, 112(sp)                     # 8-byte Folded Spill
	sd	s7, 104(sp)                     # 8-byte Folded Spill
	sd	s8, 96(sp)                      # 8-byte Folded Spill
	sd	s9, 88(sp)                      # 8-byte Folded Spill
	sd	s10, 80(sp)                     # 8-byte Folded Spill
	sd	s11, 72(sp)                     # 8-byte Folded Spill
	mv	s4, a2
	mv	t2, a1
	li	s1, 0
	li	a4, 16
	addi	a7, a1, 960
	addi	t0, a2, 960
	addi	t6, a0, 1920
	addi	a3, a0, 2047
	li	a0, 8
	lui	s11, 1
	li	t4, 32
	#APP
	vsetvli	s2, a4, e32, m1, ta, ma
	#NO_APP
	addi	t3, a3, 1925
	slli	s3, s2, 2
	slli	a5, s2, 3
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #         Child Loop BB0_6 Depth 4
	sd	s1, 40(sp)                      # 8-byte Folded Spill
	li	a3, 0
	sd	t3, 8(sp)                       # 8-byte Folded Spill
	sd	a7, 32(sp)                      # 8-byte Folded Spill
	sd	t0, 24(sp)                      # 8-byte Folded Spill
	sd	t6, 16(sp)                      # 8-byte Folded Spill
	sd	t2, 48(sp)                      # 8-byte Folded Spill
	sd	s4, 56(sp)                      # 8-byte Folded Spill
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #         Child Loop BB0_6 Depth 4
	sd	a3, 64(sp)                      # 8-byte Folded Spill
	li	ra, 0
	mv	s5, t3
	mv	s6, a7
	mv	s7, t0
	mv	t1, t6
	mv	s9, t2
	mv	s10, s4
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_4 Depth 4
                                        #         Child Loop BB0_6 Depth 4
	li	t5, 0
	li	a6, 0
	mv	s8, t1
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	a1, s8, -1920
	add	s0, s9, t5
	add	s1, s10, t5
	addi	a3, s8, -1664
	#APP
	vlse32.v	v1, (a1), a0
	vmv.v.i	v16, 0

	#NO_APP
	addi	a1, s8, -1408
	#APP
	vlse32.v	v2, (a3), a0
	vmv.v.i	v17, 0

	#NO_APP
	addi	a3, s8, -1152
	#APP
	vlse32.v	v3, (a1), a0
	vmv.v.i	v18, 0

	#NO_APP
	addi	a1, s8, -896
	#APP
	vlse32.v	v4, (a3), a0
	vmv.v.i	v19, 0

	#NO_APP
	addi	a3, s8, -640
	#APP
	vlse32.v	v5, (a1), a0
	vmv.v.i	v20, 0

	#NO_APP
	addi	a1, s8, -384
	#APP
	vlse32.v	v6, (a3), a0
	vmv.v.i	v21, 0

	#NO_APP
	addi	a3, s8, -128
	#APP
	vlse32.v	v7, (a1), a0
	vmv.v.i	v22, 0

	#NO_APP
	addi	a1, s8, 128
	#APP
	vlse32.v	v8, (a3), a0
	vmv.v.i	v23, 0

	#NO_APP
	addi	a3, s8, 384
	#APP
	vlse32.v	v9, (a1), a0
	vmv.v.i	v24, 0

	#NO_APP
	addi	a1, s8, 640
	#APP
	vlse32.v	v10, (a3), a0
	vmv.v.i	v25, 0

	#NO_APP
	addi	a3, s8, 896
	#APP
	vlse32.v	v11, (a1), a0
	vmv.v.i	v26, 0

	#NO_APP
	addi	a1, s8, 1152
	#APP
	vlse32.v	v12, (a3), a0
	vmv.v.i	v27, 0

	#NO_APP
	addi	a3, s8, 1408
	#APP
	vlse32.v	v13, (a1), a0
	vmv.v.i	v28, 0

	#NO_APP
	addi	a1, s8, 1664
	#APP
	vlse32.v	v14, (a3), a0
	vmv.v.i	v29, 0

	#NO_APP
	addi	a3, s8, -1916
	#APP
	vlse32.v	v15, (a1), a0
	vmv.v.i	v30, 0

	#NO_APP
	addi	a1, s8, -1660
	#APP
	vlse32.v	v31, (a3), a0
	vmflt.vv	v0, v1, v31
	vmerge.vim	v16, v16, 1, v0
	vmerge.vvm	v1, v1, v31, v0

	#NO_APP
	addi	a3, s8, -1404
	#APP
	vlse32.v	v31, (a1), a0
	vmflt.vv	v0, v2, v31
	vmerge.vim	v17, v17, 1, v0
	vmerge.vvm	v2, v2, v31, v0

	#NO_APP
	addi	a1, s8, -1148
	#APP
	vlse32.v	v31, (a3), a0
	vmflt.vv	v0, v3, v31
	vmerge.vim	v18, v18, 1, v0
	vmerge.vvm	v3, v3, v31, v0

	#NO_APP
	addi	a3, s8, -892
	#APP
	vlse32.v	v31, (a1), a0
	vmflt.vv	v0, v4, v31
	vmerge.vim	v19, v19, 1, v0
	vmerge.vvm	v4, v4, v31, v0

	#NO_APP
	addi	a1, s8, -636
	#APP
	vlse32.v	v31, (a3), a0
	vmflt.vv	v0, v5, v31
	vmerge.vim	v20, v20, 1, v0
	vmerge.vvm	v5, v5, v31, v0

	#NO_APP
	addi	a3, s8, -380
	#APP
	vlse32.v	v31, (a1), a0
	vmflt.vv	v0, v6, v31
	vmerge.vim	v21, v21, 1, v0
	vmerge.vvm	v6, v6, v31, v0

	#NO_APP
	addi	a1, s8, -124
	#APP
	vlse32.v	v31, (a3), a0
	vmflt.vv	v0, v7, v31
	vmerge.vim	v22, v22, 1, v0
	vmerge.vvm	v7, v7, v31, v0

	#NO_APP
	addi	a3, s8, 132
	#APP
	vlse32.v	v31, (a1), a0
	vmflt.vv	v0, v8, v31
	vmerge.vim	v23, v23, 1, v0
	vmerge.vvm	v8, v8, v31, v0

	#NO_APP
	addi	a1, s8, 388
	#APP
	vlse32.v	v31, (a3), a0
	vmflt.vv	v0, v9, v31
	vmerge.vim	v24, v24, 1, v0
	vmerge.vvm	v9, v9, v31, v0

	#NO_APP
	addi	a3, s8, 644
	#APP
	vlse32.v	v31, (a1), a0
	vmflt.vv	v0, v10, v31
	vmerge.vim	v25, v25, 1, v0
	vmerge.vvm	v10, v10, v31, v0

	#NO_APP
	addi	a1, s8, 900
	#APP
	vlse32.v	v31, (a3), a0
	vmflt.vv	v0, v11, v31
	vmerge.vim	v26, v26, 1, v0
	vmerge.vvm	v11, v11, v31, v0

	#NO_APP
	addi	a3, s8, 1156
	#APP
	vlse32.v	v31, (a1), a0
	vmflt.vv	v0, v12, v31
	vmerge.vim	v27, v27, 1, v0
	vmerge.vvm	v12, v12, v31, v0

	#NO_APP
	addi	a1, s8, 1412
	#APP
	vlse32.v	v31, (a3), a0
	vmflt.vv	v0, v13, v31
	vmerge.vim	v28, v28, 1, v0
	vmerge.vvm	v13, v13, v31, v0

	#NO_APP
	addi	a3, s8, 1668
	#APP
	vlse32.v	v31, (a1), a0
	vmflt.vv	v0, v14, v31
	vmerge.vim	v29, v29, 1, v0
	vmerge.vvm	v14, v14, v31, v0

	#NO_APP
	addi	a1, s8, -1792
	#APP
	vlse32.v	v31, (a3), a0
	vmflt.vv	v0, v15, v31
	vmerge.vim	v30, v30, 1, v0
	vmerge.vvm	v15, v15, v31, v0

	#NO_APP
	addi	a3, s8, -1536
	#APP
	vlse32.v	v31, (a1), a0
	vmflt.vv	v0, v1, v31
	vmerge.vim	v16, v16, 2, v0
	vmerge.vvm	v1, v1, v31, v0

	#NO_APP
	addi	a1, s8, -1280
	#APP
	vlse32.v	v31, (a3), a0
	vmflt.vv	v0, v2, v31
	vmerge.vim	v17, v17, 2, v0
	vmerge.vvm	v2, v2, v31, v0

	#NO_APP
	addi	a3, s8, -1024
	#APP
	vlse32.v	v31, (a1), a0
	vmflt.vv	v0, v3, v31
	vmerge.vim	v18, v18, 2, v0
	vmerge.vvm	v3, v3, v31, v0

	#NO_APP
	addi	a1, s8, -768
	#APP
	vlse32.v	v31, (a3), a0
	vmflt.vv	v0, v4, v31
	vmerge.vim	v19, v19, 2, v0
	vmerge.vvm	v4, v4, v31, v0

	#NO_APP
	addi	a3, s8, -512
	#APP
	vlse32.v	v31, (a1), a0
	vmflt.vv	v0, v5, v31
	vmerge.vim	v20, v20, 2, v0
	vmerge.vvm	v5, v5, v31, v0

	#NO_APP
	addi	a1, s8, -256
	#APP
	vlse32.v	v31, (a3), a0
	vmflt.vv	v0, v6, v31
	vmerge.vim	v21, v21, 2, v0
	vmerge.vvm	v6, v6, v31, v0

	#NO_APP
	addi	a3, s8, 256
	#APP
	vlse32.v	v31, (a1), a0
	vmflt.vv	v0, v7, v31
	vmerge.vim	v22, v22, 2, v0
	vmerge.vvm	v7, v7, v31, v0

	#NO_APP
	addi	a1, s8, 512
	#APP
	vlse32.v	v31, (s8), a0
	vmflt.vv	v0, v8, v31
	vmerge.vim	v23, v23, 2, v0
	vmerge.vvm	v8, v8, v31, v0

	#NO_APP
	#APP
	vlse32.v	v31, (a3), a0
	vmflt.vv	v0, v9, v31
	vmerge.vim	v24, v24, 2, v0
	vmerge.vvm	v9, v9, v31, v0

	#NO_APP
	addi	a3, s8, 768
	#APP
	vlse32.v	v31, (a1), a0
	vmflt.vv	v0, v10, v31
	vmerge.vim	v25, v25, 2, v0
	vmerge.vvm	v10, v10, v31, v0

	#NO_APP
	addi	a1, s8, 1024
	#APP
	vlse32.v	v31, (a3), a0
	vmflt.vv	v0, v11, v31
	vmerge.vim	v26, v26, 2, v0
	vmerge.vvm	v11, v11, v31, v0

	#NO_APP
	addi	a3, s8, 1280
	#APP
	vlse32.v	v31, (a1), a0
	vmflt.vv	v0, v12, v31
	vmerge.vim	v27, v27, 2, v0
	vmerge.vvm	v12, v12, v31, v0

	#NO_APP
	addi	a1, s8, 1536
	#APP
	vlse32.v	v31, (a3), a0
	vmflt.vv	v0, v13, v31
	vmerge.vim	v28, v28, 2, v0
	vmerge.vvm	v13, v13, v31, v0

	#NO_APP
	addi	a3, s8, 1792
	#APP
	vlse32.v	v31, (a1), a0
	vmflt.vv	v0, v14, v31
	vmerge.vim	v29, v29, 2, v0
	vmerge.vvm	v14, v14, v31, v0

	#NO_APP
	addi	a1, s8, -1788
	#APP
	vlse32.v	v31, (a3), a0
	vmflt.vv	v0, v15, v31
	vmerge.vim	v30, v30, 2, v0
	vmerge.vvm	v15, v15, v31, v0

	#NO_APP
	addi	a3, s8, -1532
	#APP
	vlse32.v	v31, (a1), a0
	vmflt.vv	v0, v1, v31
	vmerge.vim	v16, v16, 3, v0
	vmerge.vvm	v1, v1, v31, v0

	#NO_APP
	addi	a1, s8, -1276
	#APP
	vlse32.v	v31, (a3), a0
	vmflt.vv	v0, v2, v31
	vmerge.vim	v17, v17, 3, v0
	vmerge.vvm	v2, v2, v31, v0

	#NO_APP
	addi	a3, s8, -1020
	#APP
	vlse32.v	v31, (a1), a0
	vmflt.vv	v0, v3, v31
	vmerge.vim	v18, v18, 3, v0
	vmerge.vvm	v3, v3, v31, v0

	#NO_APP
	addi	a1, s8, -764
	#APP
	vlse32.v	v31, (a3), a0
	vmflt.vv	v0, v4, v31
	vmerge.vim	v19, v19, 3, v0
	vmerge.vvm	v4, v4, v31, v0

	#NO_APP
	addi	a3, s8, -508
	#APP
	vlse32.v	v31, (a1), a0
	vmflt.vv	v0, v5, v31
	vmerge.vim	v20, v20, 3, v0
	vmerge.vvm	v5, v5, v31, v0

	#NO_APP
	addi	a1, s8, -252
	#APP
	vlse32.v	v31, (a3), a0
	vmflt.vv	v0, v6, v31
	vmerge.vim	v21, v21, 3, v0
	vmerge.vvm	v6, v6, v31, v0

	#NO_APP
	addi	a3, s8, 4
	#APP
	vlse32.v	v31, (a1), a0
	vmflt.vv	v0, v7, v31
	vmerge.vim	v22, v22, 3, v0
	vmerge.vvm	v7, v7, v31, v0

	#NO_APP
	addi	a1, s8, 260
	#APP
	vlse32.v	v31, (a3), a0
	vmflt.vv	v0, v8, v31
	vmerge.vim	v23, v23, 3, v0
	vmerge.vvm	v8, v8, v31, v0

	#NO_APP
	addi	a3, s8, 516
	#APP
	vlse32.v	v31, (a1), a0
	vmflt.vv	v0, v9, v31
	vmerge.vim	v24, v24, 3, v0
	vmerge.vvm	v9, v9, v31, v0

	#NO_APP
	addi	a1, s8, 772
	#APP
	vlse32.v	v31, (a3), a0
	vmflt.vv	v0, v10, v31
	vmerge.vim	v25, v25, 3, v0
	vmerge.vvm	v10, v10, v31, v0

	#NO_APP
	addi	a3, s8, 1028
	#APP
	vlse32.v	v31, (a1), a0
	vmflt.vv	v0, v11, v31
	vmerge.vim	v26, v26, 3, v0
	vmerge.vvm	v11, v11, v31, v0

	#NO_APP
	addi	a1, s8, 1284
	#APP
	vlse32.v	v31, (a3), a0
	vmflt.vv	v0, v12, v31
	vmerge.vim	v27, v27, 3, v0
	vmerge.vvm	v12, v12, v31, v0

	#NO_APP
	addi	a3, s8, 1540
	#APP
	vlse32.v	v31, (a1), a0
	vmflt.vv	v0, v13, v31
	vmerge.vim	v28, v28, 3, v0
	vmerge.vvm	v13, v13, v31, v0

	#NO_APP
	addi	a1, s8, 1796
	#APP
	vlse32.v	v31, (a3), a0
	vmflt.vv	v0, v14, v31
	vmerge.vim	v29, v29, 3, v0
	vmerge.vvm	v14, v14, v31, v0

	#NO_APP
	addi	a3, s0, 64
	#APP
	vlse32.v	v31, (a1), a0
	vmflt.vv	v0, v15, v31
	vmerge.vim	v30, v30, 3, v0
	vmerge.vvm	v15, v15, v31, v0

	#NO_APP
	addi	a1, s1, 64
	#APP
	vse32.v	v1, (s0)
	vse32.v	v16, (s1)

	#NO_APP
	#APP
	vse32.v	v2, (a3)
	vse32.v	v17, (a1)

	#NO_APP
	addi	a1, s0, 128
	addi	a3, s1, 128
	#APP
	vse32.v	v3, (a1)
	vse32.v	v18, (a3)

	#NO_APP
	addi	a1, s0, 192
	addi	a3, s1, 192
	#APP
	vse32.v	v4, (a1)
	vse32.v	v19, (a3)

	#NO_APP
	addi	a1, s0, 256
	addi	a3, s1, 256
	#APP
	vse32.v	v5, (a1)
	vse32.v	v20, (a3)

	#NO_APP
	addi	a1, s0, 320
	addi	a3, s1, 320
	#APP
	vse32.v	v6, (a1)
	vse32.v	v21, (a3)

	#NO_APP
	addi	a1, s0, 384
	addi	a3, s1, 384
	#APP
	vse32.v	v7, (a1)
	vse32.v	v22, (a3)

	#NO_APP
	addi	a1, s0, 448
	addi	a3, s1, 448
	#APP
	vse32.v	v8, (a1)
	vse32.v	v23, (a3)

	#NO_APP
	addi	a1, s0, 512
	addi	a3, s1, 512
	#APP
	vse32.v	v9, (a1)
	vse32.v	v24, (a3)

	#NO_APP
	addi	a1, s0, 576
	addi	a3, s1, 576
	#APP
	vse32.v	v10, (a1)
	vse32.v	v25, (a3)

	#NO_APP
	addi	a1, s0, 640
	addi	a3, s1, 640
	#APP
	vse32.v	v11, (a1)
	vse32.v	v26, (a3)

	#NO_APP
	addi	a1, s0, 704
	addi	a3, s1, 704
	#APP
	vse32.v	v12, (a1)
	vse32.v	v27, (a3)

	#NO_APP
	addi	a1, s0, 768
	addi	a3, s1, 768
	#APP
	vse32.v	v13, (a1)
	vse32.v	v28, (a3)

	#NO_APP
	addi	a1, s0, 832
	addi	a3, s1, 832
	addi	s0, s0, 896
	#APP
	vse32.v	v14, (a1)
	vse32.v	v29, (a3)

	#NO_APP
	addi	a1, s1, 896
	#APP
	vse32.v	v15, (s0)
	vse32.v	v30, (a1)

	#NO_APP
	add	a6, a6, s2
	add	t5, t5, s3
	add	s8, s8, a5
	bltu	a6, a4, .LBB0_4
# %bb.5:                                #   in Loop: Header=BB0_3 Depth=3
	li	s1, 0
	mv	a3, s5
	mv	s0, s6
	mv	a1, s7
.LBB0_6:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	a2, a3, -132
	#APP
	vlse32.v	v1, (a2), a0
	vmv.v.i	v2, 0

	#NO_APP
	addi	a2, a3, -128
	#APP
	vlse32.v	v31, (a2), a0
	vmflt.vv	v0, v1, v31
	vmerge.vim	v2, v2, 1, v0
	vmerge.vvm	v1, v1, v31, v0

	#NO_APP
	addi	a2, a3, -4
	#APP
	vlse32.v	v31, (a2), a0
	vmflt.vv	v0, v1, v31
	vmerge.vim	v2, v2, 2, v0
	vmerge.vvm	v1, v1, v31, v0

	#NO_APP
	#APP
	vlse32.v	v31, (a3), a0
	vmflt.vv	v0, v1, v31
	vmerge.vim	v2, v2, 3, v0
	vmerge.vvm	v1, v1, v31, v0

	#NO_APP
	#APP
	vse32.v	v1, (s0)
	vse32.v	v2, (a1)

	#NO_APP
	add	s1, s1, s2
	add	a1, a1, s3
	add	s0, s0, s3
	add	a3, a3, a5
	bltu	s1, a4, .LBB0_6
# %bb.7:                                #   in Loop: Header=BB0_3 Depth=3
	addi	ra, ra, 1
	addi	s10, s10, 1024
	addi	s9, s9, 1024
	add	t1, t1, s11
	addi	s7, s7, 1024
	addi	s6, s6, 1024
	add	s5, s5, s11
	bne	ra, t4, .LBB0_3
# %bb.8:                                #   in Loop: Header=BB0_2 Depth=2
	ld	a3, 64(sp)                      # 8-byte Folded Reload
	addi	a3, a3, 1
	lui	a1, 8
	add	s4, s4, a1
	add	t2, t2, a1
	lui	a2, 32
	add	t6, t6, a2
	add	t0, t0, a1
	add	a7, a7, a1
	add	t3, t3, a2
	bne	a3, a0, .LBB0_2
# %bb.9:                                #   in Loop: Header=BB0_1 Depth=1
	ld	s1, 40(sp)                      # 8-byte Folded Reload
	addi	s1, s1, 1
	ld	s4, 56(sp)                      # 8-byte Folded Reload
	lui	a3, 64
	add	s4, s4, a3
	ld	t2, 48(sp)                      # 8-byte Folded Reload
	add	t2, t2, a3
	ld	t6, 16(sp)                      # 8-byte Folded Reload
	lui	s0, 256
	add	t6, t6, s0
	ld	t0, 24(sp)                      # 8-byte Folded Reload
	add	t0, t0, a3
	ld	a7, 32(sp)                      # 8-byte Folded Reload
	add	a7, a7, a3
	ld	t3, 8(sp)                       # 8-byte Folded Reload
	add	t3, t3, s0
	li	a3, 4
	bne	s1, a3, .LBB0_1
# %bb.10:
	ld	ra, 168(sp)                     # 8-byte Folded Reload
	ld	s0, 160(sp)                     # 8-byte Folded Reload
	ld	s1, 152(sp)                     # 8-byte Folded Reload
	ld	s2, 144(sp)                     # 8-byte Folded Reload
	ld	s3, 136(sp)                     # 8-byte Folded Reload
	ld	s4, 128(sp)                     # 8-byte Folded Reload
	ld	s5, 120(sp)                     # 8-byte Folded Reload
	ld	s6, 112(sp)                     # 8-byte Folded Reload
	ld	s7, 104(sp)                     # 8-byte Folded Reload
	ld	s8, 96(sp)                      # 8-byte Folded Reload
	ld	s9, 88(sp)                      # 8-byte Folded Reload
	ld	s10, 80(sp)                     # 8-byte Folded Reload
	ld	s11, 72(sp)                     # 8-byte Folded Reload
	addi	sp, sp, 176
	ret
.Lfunc_end0:
	.size	mp_pool1_nchw_batch32, .Lfunc_end0-mp_pool1_nchw_batch32
                                        # -- End function
	.section	.text.kernel,"ax",@progbits
	.globl	kernel                          # -- Begin function kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
# %bb.0:
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(input)
.Lpcrel_hi1:
	auipc	a1, %pcrel_hi(output)
.Lpcrel_hi2:
	auipc	a2, %pcrel_hi(indices)
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	a1, a1, %pcrel_lo(.Lpcrel_hi1)
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi2)
	tail	mp_pool1_nchw_batch32
.Lfunc_end1:
	.size	kernel, .Lfunc_end1-kernel
                                        # -- End function
	.type	input,@object                   # @input
	.section	.bss.input,"aw",@nobits
	.globl	input
	.p2align	2, 0x0
input:
	.zero	4194304
	.size	input, 4194304

	.type	output,@object                  # @output
	.section	.bss.output,"aw",@nobits
	.globl	output
	.p2align	2, 0x0
output:
	.zero	1048576
	.size	output, 1048576

	.type	indices,@object                 # @indices
	.section	.bss.indices,"aw",@nobits
	.globl	indices
	.p2align	2, 0x0
indices:
	.zero	1048576
	.size	indices, 1048576

	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
	.addrsig_sym input
	.addrsig_sym output
	.addrsig_sym indices
