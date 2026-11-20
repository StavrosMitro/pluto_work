#!/usr/bin/env python3
"""Render the current batch-only dInput/dW implementation status from evidence."""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'tools/conv'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import json
from pathlib import Path
ROOT=_ws.resource(_workspace_root / 'conv/minivggnet/_shared')
def read(name):
    p=_ws.resource(ROOT/name)
    return json.loads(p.read_text()) if p.exists() else {}
def main():
    di=read('dinput/catalogue/summary.json')
    dn=read('dinput/validation/summary.json')
    dw=read('dweights/rvv_batch_only/summary.json')
    gm=read('dweights/im2col_gemm/summary.json')
    direct_tests=read('backward_validation/direct_summary.json')
    unrolled=read('dweights/rvv_unrolled/FINAL_AUDIT.json')
    tests=read('backward_validation/FINAL_AUDIT.json')
    checks=tests.get('checks',{})
    lines=['# Batch-only dInput and dWeights implementations','',
      'Scope: conv1_2/conv2_2, batch16/32/64, NCHW/Flat/NHWC. Direct kernels are FP32; '
      'im2col/GEMM has FP32 and pure-FP16 packed/accumulation variants. '
      'No compiler rebuild, changes under ~/ara, FPGA programming, or board runs.','',
      '## Current status','',
      '| Component | Generated | Checks |','|---|---:|---|',
      '| Batch-only Pluto scalar bases | 36 | 8 sampled native PASS; all36 logical capacity bounds checked |',
      f"| dInput RVV | {di.get('sources_generated',0)}/{di.get('expected_parameters',5122)} | "
      f"{di.get('audit_pass',0)} available compiled audits; {dn.get('host_checks',0)} host / {dn.get('spike_checks',0)} Spike PASS |",
      f"| Direct dW RVV | {dw.get('sources',0)} | {dw.get('host_checks',0)} host / {direct_tests.get('spike_checks',0)} sampled Spike PASS |",
      f"| Output-unrolled direct dW RVV | {unrolled.get('sources',0)} | {unrolled.get('sampled_host_checks',0)} host / {unrolled.get('sampled_object_audits',0)} object / {unrolled.get('spike_checks',0)} sampled Spike PASS |",
      f"| im2col/GEMM wrappers | {gm.get('sources',0)} | 3 native model / 5 sampled Spike PASS |",'',
      'dInput source generation complete: **'+str(di.get('complete',False))+'**. '
      'All checks above are representative, not full-pool numerical or assembly certification. '
      'Spike CSR phases and instret are simulator indicators, not FPGA cycle measurements.','',
      '## Batch-only tile selection','',
      'The Python driver chooses the largest integer TN whose conservative referenced-element '
      'bound fits2,097,152 bytes, with full other dimensions. Pluto applies manual tile.sizes '
      'under identity scheduling; --determine-tile-size is disabled. This is constrained size '
      'selection by our wrapper, not native selective automatic sizing by Pluto. No new '
      'capacity patch is introduced. Larger nominal tiles on the other axes clip to their full extents.','',
      'Three scalar controls using the unchanged STOCK Pluto with the same manual sizes '
      'produce byte-identical sources. This code path does not invoke the private automatic '
      'size-selection helper: [stock proof](backward_validation/stock_manual_proof/summary.json).','',
      '| Direct operation/layout | conv1_2 TN | conv2_2 TN |','|---|---:|---:|',
      '| dInput NCHW/NHWC | 7 | 13 |',
      '| dInput Flat | 7 | 11 |',
      '| dW NCHW/NHWC | 7 | 13 |',
      '| dW Flat | 7 | 11 |','',
      'All listed batches16/32/64 exceed these tile sizes; final batch tails are generated. '
      'Full vector axes remain: NCHW width32/16, NHWC channels32/64, Flat spatial1088/288. '
      'Cache logical footprints do not guarantee cache-line residency or optimal cycle counts.','',
      '## dInput RVV','',
      'Existing unroll/lowering script and selected search rules are reused on the new schedules: '
      'full spatial3x3 exposure, joint output blocks and Uk1/2/3/4/8, useful LMULs1/2/4/8, '
      'main register occupancy28–32 and>=75% output main-body coverage. '
      'Old fixed-tile32 rebasing is disabled. Architecture eligibility is recomputed from full '
      'vector spans. Flat m8 at VLEN4096 can now reach VLMAX1024; the sampled full1088 case '
      'passed at VLEN256 and4096. NCHW/NHWC still have intrinsic width/channel limits.','',
      'Four dInput specimens were compared with forward: accumulator initialization '
      'before the complete reduction, stores after it, and the spatial four-buffer '
      'early-next-load schedule. Invariant NCHW/NHWC configuration is now hoisted once '
      'per function; Flat retains per-strip dynamic setup. Changed samples were '
      'rechecked: [review](dinput/validation/setup_review/README.md), '
      '[setup optimization](backward_setup_review/optimization/README.md).','',
      '- [Scalar table](dinput/tiled_scalar/README.md).',
      '- [RVV catalogue](dinput/catalogue/README.md); sources in `dinput/vectorized/` and `dinput/unrolled/`.',
      '- [Numeric specimens](dinput/validation/specimens.json).',
      '- `dinput/produce_batch_only.py`, `validate_batch_only.py`, `audit_batch_only.py`.','',
      '## Direct dWeights RVV','',
      'NCHW/Flat privatize lane partial sums across n and spatial iterations. A final '
      'horizontal reduction occurs once per output weight and batch tile, not once per chunk. '
      'NCHW configures its full power-of-two width once per function and uses the '
      'returned VL as its dynamic strip step, with no inner configuration or final restore. '
      'Flat initializes min(VLMAX, spatial span), uses tail-undisturbed dynamic chunks, '
      'and restores the initialized span before horizontal sums. The60-source baseline '
      'uses a persistent scalar zero seed; the output-unrolled pool reuses a dead operand. '
      'There is no duplicated full/tail body. Scalar output partials combine batch tiles. '
      'Flat uses zero dY guard columns; additional spatial work is6.25%/12.5%.','',
      'Spatial s3 variants compute all three adjacent filter columns together. They share each G '
      'vector and use one input vector load plus two scalar fills/slides. Competing spatial ld '
      'variants are removed wherever this fits. Flat m8 remains a current register-budget '
      'fallback; NHWC channel SIMD has no corresponding spatial-slide pattern. The r loop remains explicit. NHWC vectorizes c, retaining '
      'each channel accumulator across n,h,w. Its first batch tile initializes with vmv, '
      'later tiles load the prior partial once, and the end stores once. No horizontal sum '
      'or separate output-zero nest is needed in that NHWC lowering.','',
      f"The current {dw.get('sources',0)}-source set prefers spatial slide reuse "
      'with useful LMUL filtering. It is NOT the exhaustive dW output-block/unroll search. '
      'Its serial s3 reuse does not yet implement the forward early-next-stream-load pipeline. '
      'The mandatory prologue load is separate from that pipeline cadence; an instruction '
      'ratio alone does not prove it. [Unroll catalogue](dweights/unroll_options/README.md) '
      'separates serial reuse from proposed four-input-buffer allocations. '
      'The AST lowerer retains original Pluto outer tile/output loops and replaces the n '
      'reduction subtree with the relevant RVV structure. Each dW source is currently a '
      'standalone kernel with its own storage and dweight entry; a future multi-kernel FPGA '
      'harness must rename entries and provide shared storage once per layout/shape.','',
      '- [Catalogue/status](dweights/rvv_batch_only/README.md), [scalar table](dweights/batch_only/README.md).',
      '- [NCHW s3 slide example](dweights/rvv_batch_only/nchw_conv1_2_n16/m1_s3_sl/rvv.c).',
      '- [Flat s3 slide example](dweights/rvv_batch_only/flat_conv1_2_n64/m4_s3_sl/rvv.c).',
      '- [NHWC accumulator example](dweights/rvv_batch_only/nhwc_conv2_2_n64/m1_s1_ld/rvv.c).',
      '- [Lowerer](dweights/rvv_lower.py), `dweights/produce_direct.py`.','',
      '## Implemented dW output blocks','',
      'The current unroll collection is [rvv_unrolled](dweights/rvv_unrolled/README.md): '
      '2022 NHWC,582 NCHW and636 Flat sources,3240 total. The60-source set above remains '
      'a baseline. There are1080 layout/layer/LMUL/output-block/Un choices instantiated '
      'for batches16/32/64. NHWC blocks k/r/s with c SIMD; spatial reductions block k/c/r/s. '
      'Us3 exposes slides where feasible. Un1/2 is plain batch-reduction unrolling. '
      'The spatial register budget includes Uk cached G vectors, plus four input buffers '
      'for the early-load pipeline when feasible or one buffer for compact slides. '
      'A dead operand supplies the horizontal-reduction seed, reserving no extra group. '
      '576 sources meet28–32-register and75%-coverage labels; these are not measured winners.','',
      'Seven host/object samples and six actual Spike checks PASS. The six sampled linked '
      'main inner loops have no direct integer stack accesses; this is not whole-pool spill '
      'certification. No new FPGA runs, compiler changes, or im2col/GEMM changes were made. '
      'See the [active catalogue](dweights/unroll_options/README.md) and '
      '[unroll audit](dweights/rvv_unrolled/FINAL_AUDIT.json).','',
      'The direct RVV sources use the forward presentation style: compact inline asm, '
      'semantic iterator names, consolidated declarations and register-role comments. '
      'The earlier format-only migration of3300 direct kernels had expression/template '
      'equivalence checks and23 representative compiled-payload comparisons. That '
      'historical evidence predates setup hoisting; current changed-source validation '
      'is recorded separately in the setup optimization report: '
      '[formatting evidence](dweights/forward_format_review/README.md).','',
      '## im2col plus the existing FC GEMM','',
      'For each batch tile, L=TN*P*Q and D=C*9. Compute dW[K,D]=A[K,L]*B[L,D], '
      'where A packs dY and B is im2col(X). NCHW/Flat use CRS feature order; NHWC '
      'uses RSC order so channels are contiguous. Both map to the corresponding physical '
      'dW layout. No spatial weight rotation, bias, or gradient averaging is applied.','',
      'The16-row microkernels are extracted from ~/ara/apps/fc_layer32/kernel/fmatmul.c '
      'and ~/ara/apps/fc_layer16only/kernel/fmatmul.c. Original copyright/licence headers '
      'and source hashes are retained. Adaptations are function renaming and19 explicit '
      'compiler memory clobbers per copied kernel. Arithmetic, double buffering, LMUL1, '
      'row blocking and accumulation order of the copied functions are preserved. '
      'Current K32/64 satisfies the multiple-of16 row condition; L is positive/even.','',
      'Packing uses RVV unit/strided loads and stores, without a gather-offset buffer. '
      'The common source tensors and final dW are FP32. e16 converts during packing, '
      'uses FP16 operands AND FP16 accumulation, and combines tile outputs in FP32. '
      'It is not a widening/mixed-FP32 GEMM. Conversion is included in packing time. '
      'FRM is RNE in the validation runtime.','',
      'Workspace bounds include source slab, packed dY, im2col, partial and final output, '
      'and one allocated im2col guard row for legal final pointer advancement in copied '
      'microkernels. Only L real rows enter GEMM. Under the same2 MiB budget, TN is1/2 '
      'for FP32 conv1_2/conv2_2 and2/3 for FP16. This differs from direct convolution '
      'because im2col expands the input and requires additional buffers.','',
      'Per-phase counters expose packing, GEMM and combine costs. Report both compute '
      'and end-to-end costs when measuring; packing cannot be hidden in the comparison. '
      'The native GEMM model checks packing/combine but is not the measured kernel; '
      'actual copied RVV microkernels are separately checked on Spike.','',
      '- [FP32 wrapper](dweights/im2col_gemm/nchw_conv1_2_n16/e32/rvv.c).',
      '- [FP16 wrapper](dweights/im2col_gemm/nhwc_conv2_2_n16/e16/rvv.c).',
      '- [Copied FP32 GEMM](dweights/im2col_gemm/kernel/gemm32.c), [provenance](dweights/im2col_gemm/kernel/gemm32.json).',
      '- [Copied FP16 GEMM](dweights/im2col_gemm/kernel/gemm16.c), [provenance](dweights/im2col_gemm/kernel/gemm16.json).',
      '- [Generator](dweights/im2col_gemm.py), [all36 wrappers](dweights/im2col_gemm/summary.json).','',
      '## Channel-block versus batch-block tradeoff','',
      'This is a valid future experiment, not dismissed as pointless. For example, '
      'conv1_2 with full32 C/K allows TN7. A C16 block and full K32 allows TN9 '
      'in NCHW/Flat dInput; in dW it allows TN10 for NCHW or TN9 for Flat under '
      'the same box model. But additional channel tiles can reload shared inputs/gradients '
      'and change reuse/register blocking. In NHWC, cutting the SIMD channel axis can '
      'also reduce VL. Larger TN alone does not establish a benefit. These are theoretical '
      'capacity examples, not generated/measured channel-blocked candidates.','',
      '## Evidence and limitations','',
      'Access-policy cleanup: [2+1 selection/deletion record](slide_policy_changes/README.md). '
      'Current dInput3480 and dW60 sources supersede the initial5122/126 candidate counts. '
      'Unchanged numerical evidence is retained. Changed NCHW/NHWC samples were '
      'rechecked after invariant-configuration hoisting; unchanged Flat results were '
      'reused. The complete current evidence remains sampled.','',
      f"dW audit: {checks.get('scalar_sources',0)} scalar sources, "
      f"{checks.get('scalar_native_samples',0)} scalar numerical samples, "
      f"{checks.get('dw_direct_host_samples',0)} direct host samples, "
      f"{checks.get('dw_spike_checks',0)} direct/GEMM Spike checks, "
      f"{checks.get('distinct_sampled_object_audits',0)} distinct object audits. "
      'Sampled objects passed checks for double instructions, whole-vector spills, scalar FP '
      'stack spills and register budgets. Whole-pool assembly/spill/binary uniqueness is '
      'not certified. One bounded dataset per check; reduction reassociation and explicit '
      'FMA can change general-FP32 rounding. Small exact FP16 samples do not prove '
      'accuracy for arbitrary long training reductions.','',
      '- [dW final audit](backward_validation/FINAL_AUDIT.json).',
      '- [Direct Spike evidence](backward_validation/direct_summary.json).',
      '- [GEMM native/Spike evidence](backward_validation/gemm_summary.json).',
      '- [Simulator indicators CSV](backward_validation/measurements.csv).','',
      'Resolved validation setup issues: native Clang14 does not support _Float16 here, '
      'so the native GEMM model uses GCC13. Actual RVV uses the Ara Clang20 toolchain. '
      'The installed older Spike rejects the named Zvfh ISA option; its supported '
      'rv64imafcv_zfh option executes the tested half-vector operations successfully. '
      'Initial setup failures are archived separately; the linked final suites pass.','',
      '## Reproduction','', '```sh',
      'python3 batch_tiling.py',
      'python3 dinput/produce_batch_only.py',
      'python3 dinput/validate_batch_only.py',
      'python3 dweights/produce_direct.py',
      'python3 dweights/im2col_gemm.py',
      'python3 validate_backward.py --suite direct',
      'python3 validate_backward.py --suite gemm',
      '# Retained-artifact audits/report; no numerical kernel execution:',
      'python3 dinput/audit_batch_only.py',
      'python3 audit_backward.py',
      'python3 backward_report.py', '```','',
      'Completed sample runs should not be repeated without a source change or unresolved '
      'concern. Production source generation is resumable. Previous v2 collections are '
      'retained as comparisons; the batch-only collection is distinct.']
    (_ws.resource(_workspace_root / 'docs/conv/BATCH_ONLY_IMPLEMENTATIONS.md')).write_text('\n'.join(lines)+'\n')
    print('REPORT updated; dInput complete:',di.get('complete',False))
if __name__=='__main__':main()
