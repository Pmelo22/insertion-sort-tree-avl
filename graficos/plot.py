# reads resultados.txt and plots time x n (pip install matplotlib)
import math
import sys
from pathlib import Path

import matplotlib

if "--no-show" in sys.argv:
    matplotlib.use("Agg")
import matplotlib.pyplot as plt

HERE = Path(__file__).resolve().parent
args = [a for a in sys.argv[1:] if not a.startswith("--")]
results_path = Path(args[0]) if args else HERE.parent / "InsertionTreeAVL" / "resultados.txt"

INSERTION_COLOR = "#2a78d6"
TREE_COLOR = "#eb6834"
INK = "#0b0b0b"
INK_SECONDARY = "#52514e"
GRID = "#e4e3df"

plt.rcParams.update({
    "font.size": 12,
    "axes.edgecolor": INK_SECONDARY,
    "axes.labelcolor": INK,
    "xtick.color": INK_SECONDARY,
    "ytick.color": INK_SECONDARY,
    "axes.spines.top": False,
    "axes.spines.right": False,
    "axes.grid": True,
    "grid.color": GRID,
    "grid.linewidth": 0.8,
    "figure.facecolor": "#fcfcfb",
    "axes.facecolor": "#fcfcfb",
})

# read results
sizes, insertion, tree = [], [], []
for line in results_path.read_text().splitlines():
    parts = line.split()
    if len(parts) != 3 or not parts[0].isdigit():
        continue
    sizes.append(int(parts[0]))
    insertion.append(float(parts[1]))
    tree.append(float(parts[2]))


def least_squares(times, model):
    # fits time = c * model(n), returns c and R^2
    xs = [model(n) for n in sizes]
    c = sum(x * t for x, t in zip(xs, times)) / sum(x * x for x in xs)
    mean = sum(times) / len(times)
    ss_res = sum((t - c * x) ** 2 for x, t in zip(xs, times))
    ss_tot = sum((t - mean) ** 2 for t in times) or 1e-12
    return c, 1 - ss_res / ss_tot


def n_squared(n):
    return n * n


def n_log_n(n):
    return n * math.log2(n)


c_ins, r2_ins = least_squares(insertion, n_squared)
c_tree, r2_tree = least_squares(tree, n_log_n)

# table
print(f"Arquivo: {results_path}\n")
print(f"{'n':>8} | {'Insertion (s)':>13} | {'Tree AVL (s)':>12} | {'Insertion/Tree':>14} | "
      f"{'t_ins/n^2 (x1e-10)':>18} | {'t_tree/(n log n) (x1e-9)':>24}")
print("-" * 106)
for n, ti, tt in zip(sizes, insertion, tree):
    ratio = ti / tt if tt > 0 else float("inf")
    print(f"{n:>8} | {ti:>13.4f} | {tt:>12.4f} | {ratio:>13.0f}x | "
          f"{ti / n_squared(n) * 1e10:>18.3f} | {tt / n_log_n(n) * 1e9:>24.3f}")
print(f"\nAjuste Insertion: t = {c_ins:.3e} * n^2          (R^2 = {r2_ins:.4f})")
print(f"Ajuste Tree AVL : t = {c_tree:.3e} * n*log2(n)  (R^2 = {r2_tree:.4f})")

# charts
dense = [sizes[-1] * k / 200 for k in range(1, 201)]
thousands = [n / 1000 for n in sizes]
dense_k = [n / 1000 for n in dense]


def style_axes(ax, title):
    ax.set_title(title, loc="left", fontsize=14, color=INK, fontweight="bold", pad=12)
    ax.set_xlabel("n (mil elementos)")
    ax.set_ylabel("tempo (s)")
    ax.set_xticks(thousands)
    ax.set_xlim(0, thousands[-1] * 1.04)
    ax.set_ylim(bottom=0)


def plot_single(times, color, label, c, model, model_label, r2, filename):
    fig, ax = plt.subplots(figsize=(9, 5.2))
    ax.plot(dense_k, [c * model(n) for n in dense], color=INK_SECONDARY, linewidth=1.2,
            linestyle="--", label=f"ajuste {model_label}  (R² = {r2:.4f})")
    ax.plot(thousands, times, color=color, linewidth=2, marker="o", markersize=7,
            markeredgecolor="#fcfcfb", markeredgewidth=2, label=f"{label} (medido)")
    style_axes(ax, f"{label}: tempo × n")
    ax.annotate(f"{times[-1]:.3f} s", (thousands[-1], times[-1]), textcoords="offset points",
                xytext=(-10, 10), ha="right", color=INK, fontsize=11)
    ax.legend(frameon=False, loc="upper left")
    fig.tight_layout()
    fig.savefig(HERE / filename, dpi=160)
    return fig


figs = [
    plot_single(insertion, INSERTION_COLOR, "Insertion Sort", c_ins, n_squared, "c·n²", r2_ins,
                "grafico_insertion.png"),
    plot_single(tree, TREE_COLOR, "Tree Sort (AVL)", c_tree, n_log_n, "c·n·log₂n", r2_tree,
                "grafico_tree_avl.png"),
]

fig, ax = plt.subplots(figsize=(9, 5.2))
ax.plot(thousands, insertion, color=INSERTION_COLOR, linewidth=2, marker="o", markersize=7,
        markeredgecolor="#fcfcfb", markeredgewidth=2, label="Insertion Sort  O(n²)")
ax.plot(thousands, tree, color=TREE_COLOR, linewidth=2, marker="o", markersize=7,
        markeredgecolor="#fcfcfb", markeredgewidth=2, label="Tree Sort (AVL)  O(n log n)")
style_axes(ax, "Insertion Sort × Tree Sort (AVL)")
ax.annotate(f"Insertion: {insertion[-1]:.2f} s", (thousands[-1], insertion[-1]),
            textcoords="offset points", xytext=(-10, 4), ha="right", color=INK, fontsize=11)
ax.annotate(f"Tree AVL: {tree[-1]:.3f} s", (thousands[-1], tree[-1]),
            textcoords="offset points", xytext=(-10, 10), ha="right", color=INK, fontsize=11)
ax.legend(frameon=False, loc="upper left")
fig.tight_layout()
fig.savefig(HERE / "grafico_comparacao.png", dpi=160)
figs.append(fig)

print(f"\nGraficos salvos em {HERE}")
if "--no-show" not in sys.argv:
    plt.show()
