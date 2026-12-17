# dInput presentation report — updated whole-layer measurements

[Updated PDF](DINPUT_PRESENTATION_PLOTS.pdf) · [Current figures and tables](../../dinput_n32_exhaustive/plots/README.md)

The combined PDF now uses the completed whole-layer sweep: 981 attempts, 698 PASS and 283 timeouts. Timing includes padding + kernel + Flat compaction. It replaces the older 355-PASS kernel-only report.

The other standalone figures, tables and ZIP previously stored in this historical folder remain kernel-only; use the current figures and tables linked above for the updated measurements.

Regenerate: `python3 fpga/plot_dinput_presentation.py` or `python3 fpga/plot_backward_presentation.py --suite dinput`.
