# Static review: supplied gather im2col

2026-10-27. No benchmark, compilation or execution was performed. The supplied
routine is FP16 with e16,m8, a uint16 index load into v8 and an indexed data
load into v16. Main dW experiments are FP32, requiring a matching typed path.

## Correctness and compiler contract

1. RVV indexed-load offsets are unsigned BYTE offsets relative to the base,
   not element indices. `vluxei16` selects 16-bit indices; data width is SEW.
   With fixed `src_img`, uint16 offsets cannot address beyond 65535 bytes.
   FP16's largest aligned addressable element starts at byte 65534.
2. For our padded inputs, conv1_2 FP16 occupies `32*34*34*2=73984` bytes,
   already outside that range. conv2_2 FP16 occupies `64*18*18*2=41472` and
   fits per image. Both FP32 inputs exceed the range (147968 and 82944 bytes).
   These figures assume the recorded padded layout; calculate offsets from
   the actual layout in every implementation, including batch displacement.
3. Use tile/channel base rebasing with relative uint16 offsets, or uint32
   offsets with a legal RVV configuration. A changed pointer base needs a
   matching table; changing only the C type is insufficient.
4. Index EMUL = data LMUL * index EEW / data SEW, and cannot exceed 8.
   Original e16,m8 + u16 indices uses v8-v15 for indices and v16-v23 for data:
   aligned, disjoint, legal. Changing just the indices to u32 at e16,m8 gives
   EMUL=16 and is illegal. e16,m4/u32 and e32,m8/u32 use index EMUL=8 and
   are legal with suitable register groups. m8 itself is not the bug.
5. The separate volatile asm statements do not declare memory accesses or
   vector-register modifications to the compiler. Use RVV intrinsics, or a
   coherent asm block with correct memory operands / memory clobber and the
   complete vector clobber list. Volatile alone is insufficient. If vsetvli
   and pointer-consuming instructions are combined in one block, its VL
   output needs early-clobber (`=&r`) because it is written before all other
   inputs have been consumed. Model vector configuration dependencies too;
   do not mix unmodelled assembly with compiler-generated vector operations.
6. The snippet has no padding/bounds logic. Either provide a padded source
   and a valid complete table, or implement boundary masks/zero handling.
   It also assumes `total_gather_elements` fits int; use size_t for a general
   implementation. Current per-image MiniVGG sizes fit int.

These are static requirements, not claims that a particular compiled binary
has already failed. No untested replacement snippet is designated production.

## Cost and alternatives

The loop performs an index load, indexed source load and output store per strip.
Logical bytes per output value are 6 for FP16/u16 (2+2+2), versus 4 without
the LUT. FP32/u32 is 12 versus 8. These are logical traffic counts, not measured
DDR bytes. Gather throughput is hardware-dependent and need not equal unit
stride throughput. Larger LMUL alone does not establish better performance.

Compare these packing paths while keeping patch order and GEMM fixed:

- Generic gather, with correct range and compiler contract, as a baseline.
- Shape-aware packing: NCHW stride1 has contiguous q segments for each tap;
  arrange a compatible panel/matrix orientation and use unit-stride copies.
  NHWC has contiguous C segments for a patch. Avoid asserting that both
  achieve contiguous loads AND stores in every chosen matrix order: layout
  determines which side needs striding, transposition or a packing tile.
- Panel im2col, preferably without a full per-image LUT, to reduce workspace.
  Compute affine offsets per panel or rebase a compact reusable pattern.

Generate indices once per geometry and report setup separately. Repack changed
activations on each call. Try legal LMUL values and buffering only after this
baseline is correct; there are no measured gains yet. For stride2 revisit the
phase-aware slides described in `../dinput/STRIDE2_SLIDING_NOTES.md` rather than
assuming all spatial overlap vanishes. 1x1 often needs no patch expansion,
although matrix orientation/layout may still require packing.

## Related local files inspected read-only

`/home/stavros/ara/apps/vggnet16/kernel/convolution_layer.c`:

- Supplied routine is at approximately line 173.
- Offset builder around lines 231-255 uses uint16 patterns and uint16 base
  offsets. Full-image overflow is a concrete risk; vector additions also
  wrap at 16 bits. With the padded conv1_2 shape above it cannot represent
  all required addresses. A different actual layout must be checked separately.

`/home/stavros/ara/apps/conv_layer/kernel/convolution_layer.c`:

- Already contains FP32/u32 and FP16/u32 gather variants. They are useful
  references, not validated drop-in replacements.
- Its FP32 pattern builder requests nine elements with e32,m1, loads and
  stores only returned VL, then advances output by nine. At VLEN=256,
  VLMAX=8, so at most eight entries are written and the ninth pattern entry
  is not generated/stored by that code.
  Strip mining or a correct scalar fallback is needed for narrow VLEN.
- The GEMM relative in the same directory accepts FP16 input matrices and
  FP32 output; it does not replace an all-FP32 dW GEMM baseline unchanged.

## Primary references

- [RVV vector memory addressing and effective register groups](https://docs.riscv.org/reference/isa/unpriv/v-st-ext).
- [GCC extended asm: volatile, memory and register clobbers, early-clobber](https://gcc.gnu.org/onlinedocs/gcc/Extended-Asm.html).
