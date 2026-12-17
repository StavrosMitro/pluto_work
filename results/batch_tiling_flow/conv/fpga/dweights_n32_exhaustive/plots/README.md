# dWeights whole-layer presentation plots

[PDF report](DWEIGHTS_PRESENTATION_PLOTS.pdf)

English labels. Coverage, best layout/dataflow per architecture, retuned and fixed-kernel scaling at constant vector bytes per lane, and best unroll block per LMUL. dWeights additionally compares reduction schedules. All six bitstreams and both layers are included.

Only PASS results enter performance plots. N/A never means zero cycles. Numerical FAIL and timeout counts are shown separately. The dWeights reduction numerical failures remain unresolved; the valid subset does not establish full implementation correctness.

Current whole-layer measurements replace earlier kernel-only figures. Single executions; no statistical error bars.

[Winners](winners.csv) · [Best per LMUL](best_per_lmul.csv) · [Scaling](scaling.csv) · [Evidence and hashes](manifest.json)

Regenerate: `python3 fpga/plot_backward_presentation.py --suite dweights`
