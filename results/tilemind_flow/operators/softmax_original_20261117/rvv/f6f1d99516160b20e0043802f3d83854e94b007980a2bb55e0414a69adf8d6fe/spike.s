	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"source.c"
	.section	.rodata.cst4,"aM",@progbits,4
	.p2align	2, 0x0                          # -- Begin function kernel
.LCPI0_0:
	.word	0x42b0c0a5                      # float 88.3762589
.LCPI0_1:
	.word	0xc2b0c0a5                      # float -88.3762589
.LCPI0_2:
	.word	0x3fb8aa3b                      # float 1.44269502
.LCPI0_3:
	.word	0xb95e8083                      # float -2.12194442E-4
.LCPI0_4:
	.word	0x39506967                      # float 1.98756912E-4
.LCPI0_5:
	.word	0x3ab743ce                      # float 0.00139819994
.LCPI0_6:
	.word	0x3c088908                      # float 0.00833345205
.LCPI0_7:
	.word	0x3d2aa9c1                      # float 0.0416657962
.LCPI0_8:
	.word	0x3e2aaaaa                      # float 0.166666657
	.section	.text.kernel,"ax",@progbits
	.globl	kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
.Lfunc_begin0:
	.file	0 "/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/softmax_original_20261117/validation_rvv/f6f1d99516160b20e0043802f3d83854e94b007980a2bb55e0414a69adf8d6fe" "source.c" md5 0x620c00d99453473bd9a82b5ad97c1663
	.loc	0 12 0                          # source.c:12:0
	.cfi_sections .debug_frame
	.cfi_startproc
# %bb.0:
	addi	sp, sp, -16
	.cfi_def_cfa_offset 16
	sd	s0, 8(sp)                       # 8-byte Folded Spill
	sd	s1, 0(sp)                       # 8-byte Folded Spill
	.cfi_offset s0, -8
	.cfi_offset s1, -16
	li	t5, 0
.Lpcrel_hi0:
	auipc	t0, %pcrel_hi(I)
.Lpcrel_hi1:
	auipc	a1, %pcrel_hi(Y)
.Lpcrel_hi2:
	auipc	a2, %pcrel_hi(total)
	li	a6, 400
.Lpcrel_hi3:
	auipc	a3, %pcrel_hi(.LCPI0_0)
.Lpcrel_hi4:
	auipc	a4, %pcrel_hi(.LCPI0_1)
.Lpcrel_hi5:
	auipc	a5, %pcrel_hi(.LCPI0_2)
	lui	s1, 260096
	lui	a7, 258840
.Lpcrel_hi6:
	auipc	s0, %pcrel_hi(.LCPI0_3)
	flw	fa5, %pcrel_lo(.Lpcrel_hi3)(a3)
.Lpcrel_hi7:
	auipc	a3, %pcrel_hi(.LCPI0_4)
	flw	fa4, %pcrel_lo(.Lpcrel_hi4)(a4)
.Lpcrel_hi8:
	auipc	a4, %pcrel_hi(.LCPI0_5)
	flw	fa3, %pcrel_lo(.Lpcrel_hi5)(a5)
.Lpcrel_hi9:
	auipc	a5, %pcrel_hi(.LCPI0_6)
	fmv.w.x	fa2, s1
.Lpcrel_hi10:
	auipc	s1, %pcrel_hi(.LCPI0_7)
	fmv.w.x	fa1, a7
.Lpcrel_hi11:
	auipc	a0, %pcrel_hi(.LCPI0_8)
	flw	fa0, %pcrel_lo(.Lpcrel_hi6)(s0)
	lui	s0, 258048
	addi	t2, t0, %pcrel_lo(.Lpcrel_hi0)
	addi	t3, a1, %pcrel_lo(.Lpcrel_hi1)
	addi	t1, a2, %pcrel_lo(.Lpcrel_hi2)
	flw	ft0, %pcrel_lo(.Lpcrel_hi7)(a3)
	flw	ft1, %pcrel_lo(.Lpcrel_hi8)(a4)
	flw	ft2, %pcrel_lo(.Lpcrel_hi9)(a5)
	flw	ft3, %pcrel_lo(.Lpcrel_hi10)(s1)
	flw	ft4, %pcrel_lo(.Lpcrel_hi11)(a0)
	fmv.w.x	ft5, s0
	li	a5, 127
	li	a1, 100
	li	a7, 4
	li	t0, 32
	mv	t6, t3
	mv	a2, t2
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
.Ltmp0:
	.loc	0 16 7 prologue_end             # source.c:16:7
	slli	a4, t5, 2
	.loc	0 35 63                         # source.c:35:63
	mul	t4, t5, a6
	.loc	0 16 7                          # source.c:16:7
	add	a4, a4, t1
	.loc	0 35 63                         # source.c:35:63
	add	a0, t2, t4
	.loc	0 16 29                         # source.c:16:29
	sw	zero, 0(a4)
	.loc	0 26 13                         # source.c:26:13
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 27 54                         # source.c:27:54
	flw	ft6, 0(a4)
	.loc	0 35 63                         # source.c:35:63
	addi	a3, a0, 64
	addi	s0, a0, 128
	addi	s1, a0, 192
	.loc	0 27 13                         # source.c:27:13
	#APP
	vfmv.s.f	v31, ft6
	#NO_APP
	.loc	0 35 21                         # source.c:35:21
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 36 21                         # source.c:36:21
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, fa2
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, fa1
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa0
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft4
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa2
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a5
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	.loc	0 37 21                         # source.c:37:21
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	.loc	0 35 21                         # source.c:35:21
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 35 63 is_stmt 0               # source.c:35:63
	addi	a3, a0, 256
	.loc	0 36 21 is_stmt 1               # source.c:36:21
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, fa2
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, fa1
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa0
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft4
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa2
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a5
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	.loc	0 37 21                         # source.c:37:21
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	.loc	0 35 21                         # source.c:35:21
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	.loc	0 35 63 is_stmt 0               # source.c:35:63
	addi	s0, a0, 320
	.loc	0 36 21 is_stmt 1               # source.c:36:21
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, fa2
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, fa1
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa0
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft4
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa2
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a5
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	.loc	0 37 21                         # source.c:37:21
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	.loc	0 35 21                         # source.c:35:21
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	.loc	0 36 21                         # source.c:36:21
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, fa2
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, fa1
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa0
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft4
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa2
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a5
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	.loc	0 37 21                         # source.c:37:21
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	.loc	0 35 21                         # source.c:35:21
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 36 21                         # source.c:36:21
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, fa2
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, fa1
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa0
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft4
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa2
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a5
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	.loc	0 37 21                         # source.c:37:21
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	.loc	0 35 21                         # source.c:35:21
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	.loc	0 36 21                         # source.c:36:21
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, fa2
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, fa1
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa0
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft4
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa2
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a5
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	.loc	0 37 21                         # source.c:37:21
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	.loc	0 44 17                         # source.c:44:17
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	.loc	0 46 61                         # source.c:46:61
	addi	a0, a0, 384
	.loc	0 46 19 is_stmt 0               # source.c:46:19
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 47 19 is_stmt 1               # source.c:47:19
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, fa2
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, fa1
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa0
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft4
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa2
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a5
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	.loc	0 48 19                         # source.c:48:19
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	.loc	0 53 13                         # source.c:53:13
	#APP
	vfmv.f.s	ft6, v31
	#NO_APP
	fsw	ft6, 0(a4)
	.loc	0 72 15                         # source.c:72:15
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a3, 12
	mv	s0, t6
	mv	s1, a2
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	.loc	0 77 17                         # source.c:77:17
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	.loc	0 78 17                         # source.c:78:17
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, fa2
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, fa1
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa0
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft4
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa2
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a5
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	.loc	0 79 65                         # source.c:79:65
	flw	ft6, 0(a4)
	.loc	0 79 17 is_stmt 0               # source.c:79:17
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	.loc	0 80 17 is_stmt 1               # source.c:80:17
	#APP
	vfdiv.vv	v3, v2, v1
	#NO_APP
	.loc	0 81 17                         # source.c:81:17
	#APP
	vse32.v	v3, (s0)
	#NO_APP
	.loc	0 73 30                         # source.c:73:30
	addi	s1, s1, 64
	addi	a3, a3, 16
	addi	s0, s0, 64
	.loc	0 73 13 is_stmt 0               # source.c:73:13
	bltu	a3, a1, .LBB0_2
# %bb.3:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 89 13 is_stmt 1               # source.c:89:13
	#APP
	vsetvli	a3, a7, e32, m1, ta, ma
	#NO_APP
	.loc	0 91 15                         # source.c:91:15
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 92 15                         # source.c:92:15
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, fa2
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, fa1
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa0
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft4
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa2
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a5
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	.loc	0 93 63                         # source.c:93:63
	flw	ft6, 0(a4)
	.loc	0 95 57                         # source.c:95:57
	add	t4, t4, t3
	.loc	0 93 15                         # source.c:93:15
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	.loc	0 94 15                         # source.c:94:15
	#APP
	vfdiv.vv	v3, v2, v1
	#NO_APP
	.loc	0 95 57                         # source.c:95:57
	addi	a0, t4, 384
	.loc	0 95 15 is_stmt 0               # source.c:95:15
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	.loc	0 13 67 is_stmt 1               # source.c:13:67
	addi	t5, t5, 1
	.loc	0 13 3 is_stmt 0                # source.c:13:3
	addi	a2, a2, 400
	addi	t6, t6, 400
	bne	t5, t0, .LBB0_1
# %bb.4:
	.loc	0 104 1 epilogue_begin is_stmt 1 # source.c:104:1
	ld	s0, 8(sp)                       # 8-byte Folded Reload
	ld	s1, 0(sp)                       # 8-byte Folded Reload
	.cfi_restore s0
	.cfi_restore s1
	addi	sp, sp, 16
	.cfi_def_cfa_offset 0
	ret
.Ltmp1:
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
	.cfi_endproc
                                        # -- End function
	.type	total,@object                   # @total
	.section	.bss.total,"aw",@nobits
	.globl	total
	.p2align	2, 0x0
total:
	.zero	128
	.size	total, 128

	.type	I,@object                       # @I
	.section	.bss.I,"aw",@nobits
	.globl	I
	.p2align	2, 0x0
I:
	.zero	12800
	.size	I, 12800

	.type	Y,@object                       # @Y
	.section	.bss.Y,"aw",@nobits
	.globl	Y
	.p2align	2, 0x0
Y:
	.zero	12800
	.size	Y, 12800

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
	.asciz	"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/softmax_original_20261117/validation_rvv/f6f1d99516160b20e0043802f3d83854e94b007980a2bb55e0414a69adf8d6fe" # string offset=114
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
	.addrsig_sym Y
	.section	.debug_line,"",@progbits
.Lline_table_start0:
