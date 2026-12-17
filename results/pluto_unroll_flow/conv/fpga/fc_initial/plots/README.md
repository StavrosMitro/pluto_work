# FC1 FPGA plots

[PDF report: 10 pages](FC_FPGA_results.pdf)

English labels. Separate forward and dWeights sections: winning kernels, unroll sweeps, best unroll per LMUL, dW PET/RAR comparison, and matched-kernel architecture scaling.

Coverage: 238 PASS measurements. The figure script verifies CSV coverage and matches every cycle value against the saved board logs.

Scaling: L2/VLEN1024 to L4/VLEN2048, fixed 64 vector bytes per lane. Both lane count and VLEN double. One execution per point; no error bars.

Forward RAR is an excluded duplicate. dW RAR has measurements only on L2/VLEN1024 because its 32-element tile fails the full-VL rule at VLEN2048.

[Winner table](winners.csv) · [Best per LMUL](best_per_lmul.csv) · [Matched scaling](matched_scaling.csv) · [Source hashes](manifest.json)

Regenerate: `python3 fpga/fc_initial/plot_results.py` from the conv workspace. Individual figures are also exported as PNG and SVG.
