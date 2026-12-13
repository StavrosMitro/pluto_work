import io
import numpy as np
import pandas as pd
import matplotlib.pyplot as plt

csv_data = """arch,case,with_slides_cycles,no_slides_cycles,speedup,old_20261118_cycles,speedup_vs_old,control_vs_old_pct
L2_V1024,dweights_flat,244315958,188464295,1.2964,,,
L2_V1024,fwd_flat,117088916,110452835,1.0601,,,
L2_V1024,dinput_nchw,95777376,88690466,1.0799,,,
L2_V1024,dinput_flat,124554406,118844397,1.048,,,
L4_V2048,dweights_flat,129899493,99460902,1.306,,,
L4_V2048,fwd_flat,60093019,57214775,1.0503,,,
L4_V2048,dinput_nchw,62575223,55979415,1.1178,,,
L4_V2048,dinput_flat,64492318,62230708,1.0363,,,
L2_V4096,dweights_flat,203784034,178417049,1.1422,,,
L2_V4096,fwd_flat,93434207,91808816,1.0177,,,
L2_V4096,dinput_nchw,95599991,88514236,1.0801,,,
L2_V4096,dinput_flat,99649903,98194578,1.0148,,,
L4_V4096,dweights_flat,116420470,96259633,1.2094,116419218,1.2094,0.001
L4_V4096,fwd_flat,51720508,49794818,1.0387,51813090,1.0405,-0.179
L4_V4096,dinput_nchw,62521322,55930994,1.1178,62540409,1.1182,-0.031
L4_V4096,dinput_flat,55912887,54175285,1.0321,,,
"""

# Αν έχεις τα δεδομένα σε αρχείο, αντικατάστησε με: df = pd.read_csv("results.csv")
df = pd.read_csv(io.StringIO(csv_data))

archs = df["arch"].unique()
cases = df["case"].unique()

# ---------------------------------------------------------
# Plot 1: Speedup (No Slides vs With Slides) ανά Case & Arch
# ---------------------------------------------------------
fig, ax = plt.subplots(figsize=(10, 5.5))
x = np.arange(len(cases))
width = 0.2

for i, arch in enumerate(archs):
    sub = df[df["arch"] == arch].set_index("case").loc[cases]
    bars = ax.bar(x + (i - 1.5) * width, sub["speedup"], width, label=arch)
    for bar in bars:
        h = bar.get_height()
        ax.text(
            bar.get_x() + bar.get_width() / 2,
            h + 0.008,
            f"{h:.2f}x",
            ha="center",
            va="bottom",
            fontsize=8,
        )

ax.axhline(1.0, color="gray", linestyle="--", linewidth=1)
ax.set_xticks(x)
ax.set_xticklabels(cases)
ax.set_ylabel("Speedup (with_slides / no_slides)")
ax.set_title("Speedup ανά Case και Architecture")
ax.set_ylim(0.95, df["speedup"].max() + 0.08)
ax.legend(title="Architecture")
ax.grid(axis="y", linestyle=":", alpha=0.6)

plt.tight_layout()
plt.savefig("speedup_plot.png", dpi=150)
plt.show()

# ---------------------------------------------------------
# Plot 2: Σύγκριση Κύκλων (σε Εκατομμύρια) ανά Architecture
# ---------------------------------------------------------
fig, axes = plt.subplots(2, 2, figsize=(12, 8), sharey=False)
axes = axes.flatten()
width = 0.35

for ax, arch in zip(axes, archs):
    sub = df[df["arch"] == arch].set_index("case").loc[cases]
    x = np.arange(len(cases))

    with_m = sub["with_slides_cycles"] / 1e6
    no_m = sub["no_slides_cycles"] / 1e6

    ax.bar(x - width / 2, with_m, width, label="With Slides")
    ax.bar(x + width / 2, no_m, width, label="No Slides")

    ax.set_title(arch)
    ax.set_xticks(x)
    ax.set_xticklabels(cases, rotation=15, ha="right")
    ax.set_ylabel("Cycles (Millions)")
    ax.grid(axis="y", linestyle=":", alpha=0.6)
    ax.legend()

fig.suptitle("With Slides vs No Slides Cycles ανά Architecture", fontsize=13)
plt.tight_layout()
plt.savefig("cycles_comparison.png", dpi=150)
plt.show()