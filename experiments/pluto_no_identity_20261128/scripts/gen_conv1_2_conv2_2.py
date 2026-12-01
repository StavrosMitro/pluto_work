# Emit fwd/dInput inputs in the exact form of the conv1_1/conv2_1 TileMind probe inputs.
import sys, pathlib
out = pathlib.Path(sys.argv[1])
LAYERS = {'conv1_2': dict(C=32, K=32, P=32), 'conv2_2': dict(C=64, K=64, P=16)}
def body(lay, KO, CI, P, bias, N=32):
    Q = P + 2; T = P * Q; FL = Q * Q + 2
    decl = {'NCHW': f"float I[{N}][{CI}][{Q}][{Q}];\nfloat W[{KO}][{CI}][3][3];\nfloat O[{N}][{KO}][{P}][{P}];\n",
            'FLAT': f"float I[{N}][{CI}][{FL}];\nfloat W[{KO}][{CI}][3][3];\nfloat O[{N}][{KO}][{T}];\n",
            'NHWC': f"float I[{N}][{Q}][{Q}][{CI}];\nfloat W[3][3][{CI}][{KO}];\nfloat O[{N}][{P}][{P}][{KO}];\n"}[lay]
    if bias: decl += f"float bias[{KO}];\n"
    loops = {'NCHW': [('n',N),('k',KO),('h',P),('w',P),('c',CI),('r',3),('s',3)],
             'FLAT': [('n',N),('k',KO),('t',T),('c',CI),('r',3),('s',3)],
             'NHWC': [('n',N),('k',KO),('h',P),('w',P),('r',3),('s',3),('c',CI)]}[lay]
    stmt = {'NCHW': "O[n][k][h][w] += I[n][c][h + r][w + s] * W[k][c][r][s];",
            'FLAT': f"O[n][k][t] += I[n][c][(t + (r * {Q})) + s] * W[k][c][r][s];",
            'NHWC': "O[n][h][w][k] += I[n][h + r][w + s][c] * W[r][s][c][k];"}[lay]
    s = decl + "void kernel(void)\n{\n" + "".join(f"  int {v};\n" for v,_ in loops) + "  #pragma scop\n"
    s += "".join(("  for" if i == 0 else "    for") + f" ({v} = 0; {v} < {e}; {v}++)\n" for i,(v,e) in enumerate(loops))
    return s + "    " + stmt + "\n  #pragma endscop\n}\n"
for L, d in LAYERS.items():
    for op in ('fwd', 'dInput'):
        KO, CI = (d['K'], d['C']) if op == 'fwd' else (d['C'], d['K'])
        for lay in ('NCHW', 'FLAT', 'NHWC'):
            (out / f"{L}_{op}_{lay}.c").write_text(body(lay, KO, CI, d['P'], op == 'fwd'))
