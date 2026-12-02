#!/usr/bin/env python3
"""Specialize the affine scalar mathematics for stock Pluto (no packing)."""
import hashlib
import json
from pathlib import Path

ROOT=Path(__file__).resolve().parents[5]/'patched_pluto_flow/minivggnet'
SHAPES={'conv1_1':(3,32,32),'conv1_2':(32,32,32),
        'conv2_1':(32,64,16),'conv2_2':(64,64,16)}

def main():
    for layer,(c,k,h) in SHAPES.items():
        implementations=ROOT/layer/'dWeights/NCHW/history'
        family='direct_gather'
        target=implementations/family/'n32_fp32/reference'
        target.mkdir(parents=True,exist_ok=True)
        code=f'''/* Shape-specialized affine form of the indexed dWeights GEMM.
 * Logical rows k, reduction (n,h,w), feature columns (c,r,s).
 * X is already padded; dY is dense; dW is KCRS.
 * Caller zeroes dW before this scalar accumulation reference.
 * RVV lowering will zero accumulators on the first reduction tile.
 * No LUT or packed im2col matrix is accessed in this affine SCoP.
 */
float X[32][{c}][{h+2}][{h+2}];
float dY[32][{k}][{h}][{h}];
float dW[{k}][{c}][3][3];
void dw_affine_kernel(void) {{
  int k,n,h,w,c,r,s;
#pragma scop
  for(k=0;k<{k};k++)
    for(n=0;n<32;n++)
      for(h=0;h<{h};h++)
        for(w=0;w<{h};w++)
          for(c=0;c<{c};c++)
            for(r=0;r<3;r++)
              for(s=0;s<3;s++)
                dW[k][c][r][s] += dY[n][k][h][w] * X[n][c][h+r][w+s];
#pragma endscop
}}
int printf(const char *, ...);
'''
        path=target/'input.c'
        if path.exists() and path.read_text()!=code:
            raise RuntimeError(f'Refusing to overwrite different scalar input: {path}')
        path.write_text(code)
        positions=h*h
        features=c*9
        image=c*(h+2)*(h+2)
        indexed=f'''/* Scalar logical GEMM with actual indirect X loads: no packed B.
 * NOT an affine Pluto input. Use input.c and the LUT-aware flow adapter.
 * X: padded image, dY: native dense NCHW, dW: flattened KCRS.
 * Call init_offsets once; zero dW before each accumulation reference call.
 */
#include "scalar.h"
float X[32][{image}];
float dY[32][{k}][{positions}];
float dW[{k}][{features}];
uint32_t offsets[{positions}][{features}];
int init_offsets(void) {{
  const dw_geometry geometry={{{c},{h+2},{h+2},{h},{h},3,3,1,1,1,1}};
  return dw_vector_offsets(&geometry, &offsets[0][0], {positions*features});
}}
void dw_indexed_kernel(void) {{
  for(int k=0;k<{k};k++)
    for(int n=0;n<32;n++)
      for(int q=0;q<{positions};q++)
        for(int d=0;d<{features};d++)
          dW[k][d] += dY[n][k][q] * X[n][offsets[q][d]/sizeof(float)];
}}
'''
        indexed_path=target/'indexed_input.c'
        if indexed_path.exists() and indexed_path.read_text()!=indexed:
            raise RuntimeError(f'Refusing to overwrite different indexed input: {indexed_path}')
        indexed_path.write_text(indexed)
        (target/'contract.json').write_text(json.dumps({
            'layer':layer,'N':32,'C':c,'K':k,'H':h,'W':h,
            'logical_gemm':{'M':k,'L':32*h*h,'D':c*9},
            'arrays':['X_padded_NCHW','dY_dense_NCHW','dW_KCRS','offsets_u32'],
            'indexed_source_sha256':hashlib.sha256(indexed.encode()).hexdigest(),
            'lut':{'shape':[h,h,c,3,3],'element_bytes':4,
                   'bytes':positions*features*4,'shared_across_batch':True,
                   'included_by':'lut_flow.py supplemental affine footprint'},
            'source_sha256':hashlib.sha256(code.encode()).hexdigest(),
            'pluto_run':False,'packing':False,'caller_zeroes_scalar_output':True},indent=2)+'\n')
        print(path)

if __name__=='__main__':main()
