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
	.file	0 "/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/pool_softmax_reorder_20261117/validation_rvv/62867a145f5b7de371a1eea63af6b40808cae783fb0f34dd5a71386699575538" "source.c" md5 0x1e1e69037b54413e842f2281f61f7c44
	.loc	0 19 0                          # source.c:19:0
	.cfi_sections .debug_frame
	.cfi_startproc
# %bb.0:
	addi	sp, sp, -48
	.cfi_def_cfa_offset 48
	sd	s0, 40(sp)                      # 8-byte Folded Spill
	sd	s1, 32(sp)                      # 8-byte Folded Spill
	sd	s2, 24(sp)                      # 8-byte Folded Spill
	sd	s3, 16(sp)                      # 8-byte Folded Spill
	sd	s4, 8(sp)                       # 8-byte Folded Spill
	sd	s5, 0(sp)                       # 8-byte Folded Spill
	.cfi_offset s0, -8
	.cfi_offset s1, -16
	.cfi_offset s2, -24
	.cfi_offset s3, -32
	.cfi_offset s4, -40
	.cfi_offset s5, -48
	li	s3, 0
.Lpcrel_hi0:
	auipc	t1, %pcrel_hi(I)
.Lpcrel_hi1:
	auipc	t3, %pcrel_hi(E)
	li	a6, 400
.Lpcrel_hi2:
	auipc	t5, %pcrel_hi(.L_MergedGlobals)
.Lpcrel_hi3:
	auipc	a2, %pcrel_hi(.LCPI0_0)
.Lpcrel_hi4:
	auipc	a3, %pcrel_hi(.LCPI0_1)
.Lpcrel_hi5:
	auipc	a5, %pcrel_hi(.LCPI0_2)
	lui	t0, 260096
	lui	a7, 258840
.Lpcrel_hi6:
	auipc	s0, %pcrel_hi(.LCPI0_3)
.Lpcrel_hi7:
	auipc	s1, %pcrel_hi(.LCPI0_4)
	flw	fa5, %pcrel_lo(.Lpcrel_hi3)(a2)
.Lpcrel_hi8:
	auipc	a0, %pcrel_hi(.LCPI0_5)
	flw	fa4, %pcrel_lo(.Lpcrel_hi4)(a3)
.Lpcrel_hi9:
	auipc	a1, %pcrel_hi(.LCPI0_6)
	flw	fa3, %pcrel_lo(.Lpcrel_hi5)(a5)
.Lpcrel_hi10:
	auipc	a5, %pcrel_hi(.LCPI0_7)
	fmv.w.x	fa2, t0
.Lpcrel_hi11:
	auipc	a4, %pcrel_hi(.LCPI0_8)
	fmv.w.x	fa1, a7
	lui	t0, 258048
	flw	fa0, %pcrel_lo(.Lpcrel_hi6)(s0)
	li	a2, 127
	flw	ft0, %pcrel_lo(.Lpcrel_hi7)(s1)
	li	a3, 100
	addi	t2, t1, %pcrel_lo(.Lpcrel_hi0)
	addi	t4, t3, %pcrel_lo(.Lpcrel_hi1)
	addi	a7, t5, %pcrel_lo(.Lpcrel_hi2)
	flw	ft1, %pcrel_lo(.Lpcrel_hi8)(a0)
	flw	ft2, %pcrel_lo(.Lpcrel_hi9)(a1)
	flw	ft3, %pcrel_lo(.Lpcrel_hi10)(a5)
	flw	ft4, %pcrel_lo(.Lpcrel_hi11)(a4)
	fmv.w.x	ft5, t0
	li	t0, 4
.Lpcrel_hi12:
	auipc	a0, %pcrel_hi(Y)
	addi	t3, a0, %pcrel_lo(.Lpcrel_hi12)
	li	t1, 32
	mv	t6, t4
	mv	s2, t2
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
.Ltmp0:
	.loc	0 23 33 prologue_end            # source.c:23:33
	mul	t5, s3, a6
	add	a5, t2, t5
	flw	ft6, 0(a5)
	.loc	0 23 7 is_stmt 0                # source.c:23:7
	slli	a4, s3, 2
	add	a4, a4, a7
	.loc	0 23 31                         # source.c:23:31
	fsw	ft6, 0(a4)
	.loc	0 33 13 is_stmt 1               # source.c:33:13
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 34 54                         # source.c:34:54
	flw	ft6, 0(a4)
	.loc	0 42 63                         # source.c:42:63
	addi	a0, a5, 4
	addi	a1, a5, 68
	addi	s0, a5, 132
	.loc	0 34 13                         # source.c:34:13
	#APP
	vfmv.s.f	v31, ft6
	#NO_APP
	.loc	0 42 21                         # source.c:42:21
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 42 63 is_stmt 0               # source.c:42:63
	addi	a0, a5, 196
	.loc	0 43 21 is_stmt 1               # source.c:43:21
	#APP
	vfredmax.vs	v31, v1, v31
	#NO_APP
	.loc	0 42 21                         # source.c:42:21
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 42 63 is_stmt 0               # source.c:42:63
	addi	a1, a5, 260
	.loc	0 43 21 is_stmt 1               # source.c:43:21
	#APP
	vfredmax.vs	v31, v1, v31
	#NO_APP
	.loc	0 42 21                         # source.c:42:21
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	.loc	0 42 63 is_stmt 0               # source.c:42:63
	addi	s0, a5, 324
	.loc	0 43 21 is_stmt 1               # source.c:43:21
	#APP
	vfredmax.vs	v31, v1, v31
	#NO_APP
	.loc	0 42 21                         # source.c:42:21
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 43 21                         # source.c:43:21
	#APP
	vfredmax.vs	v31, v1, v31
	#NO_APP
	.loc	0 42 21                         # source.c:42:21
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 43 21                         # source.c:43:21
	#APP
	vfredmax.vs	v31, v1, v31
	#NO_APP
	.loc	0 42 21                         # source.c:42:21
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	.loc	0 43 21                         # source.c:43:21
	#APP
	vfredmax.vs	v31, v1, v31
	#NO_APP
	.loc	0 50 17                         # source.c:50:17
	#APP
	vsetivli	zero, 3, e32, m1, ta, ma
	#NO_APP
	.loc	0 52 61                         # source.c:52:61
	addi	a0, a5, 388
	.loc	0 52 19 is_stmt 0               # source.c:52:19
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 53 19 is_stmt 1               # source.c:53:19
	#APP
	vfredmax.vs	v31, v1, v31
	#NO_APP
	.loc	0 58 13                         # source.c:58:13
	#APP
	vfmv.f.s	ft6, v31
	#NO_APP
	fsw	ft6, 0(a4)
	.loc	0 77 15                         # source.c:77:15
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a0, 12
	mv	a1, t6
	mv	s0, s2
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	.loc	0 82 17                         # source.c:82:17
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	.loc	0 83 65                         # source.c:83:65
	flw	ft6, 0(a4)
	.loc	0 83 17 is_stmt 0               # source.c:83:17
	#APP
	vfmv.v.f	v2, ft6
	#NO_APP
	.loc	0 84 17 is_stmt 1               # source.c:84:17
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 85 17                         # source.c:85:17
	#APP
	vfmin.vf	v2, v3, fa5
	vfmax.vf	v2, v2, fa4
	vfmul.vf	v4, v2, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, fa2
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, fa1
	vfsub.vv	v2, v2, v5
	vfmul.vf	v5, v4, fa0
	vfsub.vv	v2, v2, v5
	vfmul.vv	v6, v2, v2
	vfmv.v.f	v7, ft0
	vfmul.vv	v7, v7, v2
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v2
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v2
	vfadd.vf	v7, v7, ft3
	vfmul.vv	v7, v7, v2
	vfadd.vf	v7, v7, ft4
	vfmul.vv	v7, v7, v2
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v2
	vfadd.vf	v7, v7, fa2
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v1, v7, v8
	#NO_APP
	.loc	0 86 17                         # source.c:86:17
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	.loc	0 78 30                         # source.c:78:30
	addi	s0, s0, 64
	addi	a0, a0, 16
	addi	a1, a1, 64
	.loc	0 78 13 is_stmt 0               # source.c:78:13
	bltu	a0, a3, .LBB0_2
# %bb.3:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 94 13 is_stmt 1               # source.c:94:13
	#APP
	vsetvli	a0, t0, e32, m1, ta, ma
	#NO_APP
	.loc	0 96 57                         # source.c:96:57
	addi	a1, a5, 384
	.loc	0 100 57                        # source.c:100:57
	add	a0, t4, t5
	.loc	0 96 15                         # source.c:96:15
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 97 63                         # source.c:97:63
	flw	ft6, 0(a4)
	.loc	0 100 57                        # source.c:100:57
	addi	s4, a0, 384
	.loc	0 127 63                        # source.c:127:63
	addi	a5, a0, 64
	addi	a1, a0, 128
	.loc	0 97 15                         # source.c:97:15
	#APP
	vfmv.v.f	v2, ft6
	#NO_APP
	.loc	0 98 15                         # source.c:98:15
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 99 15                         # source.c:99:15
	#APP
	vfmin.vf	v2, v3, fa5
	vfmax.vf	v2, v2, fa4
	vfmul.vf	v4, v2, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, fa2
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, fa1
	vfsub.vv	v2, v2, v5
	vfmul.vf	v5, v4, fa0
	vfsub.vv	v2, v2, v5
	vfmul.vv	v6, v2, v2
	vfmv.v.f	v7, ft0
	vfmul.vv	v7, v7, v2
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v2
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v2
	vfadd.vf	v7, v7, ft3
	vfmul.vv	v7, v7, v2
	vfadd.vf	v7, v7, ft4
	vfmul.vv	v7, v7, v2
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v2
	vfadd.vf	v7, v7, fa2
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v1, v7, v8
	#NO_APP
	.loc	0 100 15                        # source.c:100:15
	#APP
	vse32.v	v1, (s4)
	#NO_APP
	.loc	0 108 29                        # source.c:108:29
	sw	zero, 128(a4)
	.loc	0 118 13                        # source.c:118:13
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 119 54                        # source.c:119:54
	flw	ft6, 128(a4)
	.loc	0 127 63                        # source.c:127:63
	addi	s0, a0, 192
	addi	s1, a0, 256
	addi	s5, a0, 320
	.loc	0 119 13                        # source.c:119:13
	#APP
	vfmv.s.f	v31, ft6
	#NO_APP
	.loc	0 127 21                        # source.c:127:21
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 128 21                        # source.c:128:21
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 127 21                        # source.c:127:21
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	.loc	0 128 21                        # source.c:128:21
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 127 21                        # source.c:127:21
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 128 21                        # source.c:128:21
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 127 21                        # source.c:127:21
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	.loc	0 128 21                        # source.c:128:21
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 127 21                        # source.c:127:21
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	.loc	0 128 21                        # source.c:128:21
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 127 21                        # source.c:127:21
	#APP
	vle32.v	v1, (s5)
	#NO_APP
	.loc	0 128 21                        # source.c:128:21
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 135 17                        # source.c:135:17
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	.loc	0 137 19                        # source.c:137:19
	#APP
	vle32.v	v1, (s4)
	#NO_APP
	.loc	0 138 19                        # source.c:138:19
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 143 13                        # source.c:143:13
	#APP
	vfmv.f.s	ft6, v31
	#NO_APP
	fsw	ft6, 128(a4)
	.loc	0 162 15                        # source.c:162:15
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 167 17                        # source.c:167:17
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 168 65                        # source.c:168:65
	flw	ft6, 128(a4)
	.loc	0 170 59                        # source.c:170:59
	add	t5, t5, t3
	.loc	0 168 17                        # source.c:168:17
	#APP
	vfmv.v.f	v2, ft6
	#NO_APP
	.loc	0 169 17                        # source.c:169:17
	#APP
	vfdiv.vv	v3, v1, v2
	#NO_APP
	.loc	0 170 17                        # source.c:170:17
	#APP
	vse32.v	v3, (t5)
	#NO_APP
	.loc	0 167 17                        # source.c:167:17
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	.loc	0 168 65                        # source.c:168:65
	flw	ft6, 128(a4)
	.loc	0 170 59                        # source.c:170:59
	addi	a0, t5, 64
	.loc	0 168 17                        # source.c:168:17
	#APP
	vfmv.v.f	v2, ft6
	#NO_APP
	.loc	0 169 17                        # source.c:169:17
	#APP
	vfdiv.vv	v3, v1, v2
	#NO_APP
	.loc	0 170 17                        # source.c:170:17
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	.loc	0 167 17                        # source.c:167:17
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 168 65                        # source.c:168:65
	flw	ft6, 128(a4)
	.loc	0 170 59                        # source.c:170:59
	addi	a0, t5, 128
	.loc	0 168 17                        # source.c:168:17
	#APP
	vfmv.v.f	v2, ft6
	#NO_APP
	.loc	0 169 17                        # source.c:169:17
	#APP
	vfdiv.vv	v3, v1, v2
	#NO_APP
	.loc	0 170 17                        # source.c:170:17
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	.loc	0 167 17                        # source.c:167:17
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	.loc	0 168 65                        # source.c:168:65
	flw	ft6, 128(a4)
	.loc	0 170 59                        # source.c:170:59
	addi	a0, t5, 192
	.loc	0 168 17                        # source.c:168:17
	#APP
	vfmv.v.f	v2, ft6
	#NO_APP
	.loc	0 169 17                        # source.c:169:17
	#APP
	vfdiv.vv	v3, v1, v2
	#NO_APP
	.loc	0 170 17                        # source.c:170:17
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	.loc	0 167 17                        # source.c:167:17
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	.loc	0 168 65                        # source.c:168:65
	flw	ft6, 128(a4)
	.loc	0 170 59                        # source.c:170:59
	addi	a0, t5, 256
	.loc	0 168 17                        # source.c:168:17
	#APP
	vfmv.v.f	v2, ft6
	#NO_APP
	.loc	0 169 17                        # source.c:169:17
	#APP
	vfdiv.vv	v3, v1, v2
	#NO_APP
	.loc	0 170 17                        # source.c:170:17
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	.loc	0 167 17                        # source.c:167:17
	#APP
	vle32.v	v1, (s5)
	#NO_APP
	.loc	0 168 65                        # source.c:168:65
	flw	ft6, 128(a4)
	.loc	0 170 59                        # source.c:170:59
	addi	a0, t5, 320
	.loc	0 168 17                        # source.c:168:17
	#APP
	vfmv.v.f	v2, ft6
	#NO_APP
	.loc	0 169 17                        # source.c:169:17
	#APP
	vfdiv.vv	v3, v1, v2
	#NO_APP
	.loc	0 170 17                        # source.c:170:17
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	.loc	0 178 13                        # source.c:178:13
	#APP
	vsetvli	a0, t0, e32, m1, ta, ma
	#NO_APP
	.loc	0 180 15                        # source.c:180:15
	#APP
	vle32.v	v1, (s4)
	#NO_APP
	.loc	0 181 63                        # source.c:181:63
	flw	ft6, 128(a4)
	.loc	0 181 15 is_stmt 0              # source.c:181:15
	#APP
	vfmv.v.f	v2, ft6
	#NO_APP
	.loc	0 182 15 is_stmt 1              # source.c:182:15
	#APP
	vfdiv.vv	v3, v1, v2
	#NO_APP
	.loc	0 183 57                        # source.c:183:57
	addi	a0, t5, 384
	.loc	0 183 15 is_stmt 0              # source.c:183:15
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	.loc	0 20 67 is_stmt 1               # source.c:20:67
	addi	s3, s3, 1
	.loc	0 20 3 is_stmt 0                # source.c:20:3
	addi	s2, s2, 400
	addi	t6, t6, 400
	bne	s3, t1, .LBB0_1
# %bb.4:
	.loc	0 192 1 epilogue_begin is_stmt 1 # source.c:192:1
	ld	s0, 40(sp)                      # 8-byte Folded Reload
	ld	s1, 32(sp)                      # 8-byte Folded Reload
	ld	s2, 24(sp)                      # 8-byte Folded Reload
	ld	s3, 16(sp)                      # 8-byte Folded Reload
	ld	s4, 8(sp)                       # 8-byte Folded Reload
	ld	s5, 0(sp)                       # 8-byte Folded Reload
	.cfi_restore s0
	.cfi_restore s1
	.cfi_restore s2
	.cfi_restore s3
	.cfi_restore s4
	.cfi_restore s5
	addi	sp, sp, 48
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
	.zero	12800
	.size	I, 12800

	.type	E,@object                       # @E
	.section	.bss.E,"aw",@nobits
	.globl	E
	.p2align	2, 0x0
E:
	.zero	12800
	.size	E, 12800

	.type	Y,@object                       # @Y
	.section	.bss.Y,"aw",@nobits
	.globl	Y
	.p2align	2, 0x0
Y:
	.zero	12800
	.size	Y, 12800

	.type	DY,@object                      # @DY
	.section	.bss.DY,"aw",@nobits
	.globl	DY
	.p2align	2, 0x0
DY:
	.zero	12800
	.size	DY, 12800

	.type	DX,@object                      # @DX
	.section	.bss.DX,"aw",@nobits
	.globl	DX
	.p2align	2, 0x0
DX:
	.zero	12800
	.size	DX, 12800

	.type	dot,@object                     # @dot
	.section	.bss.dot,"aw",@nobits
	.globl	dot
	.p2align	2, 0x0
dot:
	.zero	128
	.size	dot, 128

	.type	loss,@object                    # @loss
	.section	.bss.loss,"aw",@nobits
	.globl	loss
	.p2align	2, 0x0
loss:
	.zero	128
	.size	loss, 128

	.type	labels,@object                  # @labels
	.section	.bss.labels,"aw",@nobits
	.globl	labels
	.p2align	2, 0x0
labels:
	.zero	128
	.size	labels, 128

	.type	.L_MergedGlobals,@object        # @_MergedGlobals
	.section	.bss..L_MergedGlobals,"aw",@nobits
	.p2align	2, 0x0
.L_MergedGlobals:
	.zero	256
	.size	.L_MergedGlobals, 256

	.globl	maximum
.set maximum, .L_MergedGlobals
	.size	maximum, 128
	.globl	total
.set total, .L_MergedGlobals+128
	.size	total, 128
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
	.asciz	"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/pool_softmax_reorder_20261117/validation_rvv/62867a145f5b7de371a1eea63af6b40808cae783fb0f34dd5a71386699575538" # string offset=114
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
	.addrsig_sym E
	.addrsig_sym Y
	.addrsig_sym .L_MergedGlobals
	.section	.debug_line,"",@progbits
.Lline_table_start0:
