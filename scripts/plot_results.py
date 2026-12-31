#!/usr/bin/env python3
"""Render deterministic plots from thermal-scheduler JSON run records."""
import argparse
import json
from pathlib import Path

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import numpy as np


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--input", type=Path, default=Path("results"))
    parser.add_argument("--assets", type=Path, default=Path("assets"))
    args = parser.parse_args()
    runs = [json.loads(path.read_text(encoding="utf-8")) for path in sorted(args.input.rglob("results.json"))]
    if not runs:
        raise SystemExit("no results.json files found under input directory")
    args.assets.mkdir(parents=True, exist_ok=True)
    colors = {"thermal": "#dc5a39", "round-robin": "#3976b7", "load-balanced": "#4d9461"}
    fig, ax = plt.subplots(figsize=(9, 4.8))
    for run in runs:
        history = run["temperature_history"]
        peak = [max(row) for row in history]
        label = f"{Path(run['trace']).stem} / {run['policy']}"
        ax.plot(np.arange(len(peak)), peak, label=label, color=colors.get(run["policy"], None), linewidth=1.5)
    ax.axhline(82, color="#333333", linestyle="--", linewidth=1, label="simulated throttle threshold")
    ax.set(xlabel="Task index", ylabel="Peak core temperature (°C)", title="Simulated peak temperature by workload")
    ax.grid(alpha=0.25); ax.legend(fontsize=7, ncol=2); fig.tight_layout()
    fig.savefig(args.assets / "temp_curve.png", dpi=150); plt.close(fig)
    fig, ax = plt.subplots(figsize=(9, 4.8))
    labels = [f"{Path(r['trace']).stem}\n{r['policy']}" for r in runs]
    x = np.arange(len(runs)); width = 0.24
    for offset, key, name in [(-1, "p50_latency_ms", "p50"), (0, "p95_latency_ms", "p95"), (1, "p99_latency_ms", "p99")]:
        ax.bar(x + offset * width, [r[key] for r in runs], width, label=name)
    ax.set_xticks(x, labels, rotation=35, ha="right", fontsize=7); ax.set_ylabel("Latency (ms)"); ax.set_title("Latency percentiles by workload and scheduler"); ax.grid(axis="y", alpha=0.25); ax.legend(); fig.tight_layout()
    fig.savefig(args.assets / "latency_percentiles.png", dpi=150); plt.close(fig)
    matrix = np.array([r["temperature_history"][-1] for r in runs])
    fig, ax = plt.subplots(figsize=(8, max(3.5, 0.42 * len(runs))))
    im = ax.imshow(matrix, aspect="auto", cmap="inferno", vmin=25, vmax=max(82, float(matrix.max())))
    ax.set_yticks(np.arange(len(runs)), labels, fontsize=7); ax.set_xticks(np.arange(matrix.shape[1]), [f"Core {i}" for i in range(matrix.shape[1])]); ax.set_title("Final core temperatures (°C)"); fig.colorbar(im, ax=ax, label="°C"); fig.tight_layout()
    fig.savefig(args.assets / "core_heatmap.png", dpi=150); plt.close(fig)


if __name__ == "__main__":
    main()
