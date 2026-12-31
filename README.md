<div align="center">

  <img src="assets/banner.png" alt="Thermal-Aware Task Scheduler Banner" width="100%" />

# 🔥 Thermal-Aware Task Scheduler

### C++17 OS Scheduling Simulator · RC Thermal Dynamics · Reproducible Benchmarks

[![CI Build](https://github.com/hamed-kuheil/thermal-aware-scheduler/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/hamed-kuheil/thermal-aware-scheduler/actions/workflows/ci.yml)
[![C++17](https://img.shields.io/badge/C%2B%2B-17-blue.svg)](https://isocpp.org/)
[![License: MIT](https://img.shields.io/badge/License-MIT-green.svg)](LICENSE)
[![CTest](https://img.shields.io/badge/tests-CTest-informational.svg)](https://cmake.org/cmake/help/latest/manual/ctest.1.html)

</div>

## ⚡ Why Thermal-Aware?

Balancing CPU load alone can keep utilization even while concentrating heat on a core. This deterministic simulator compares round-robin and load-balanced baselines with a thermal-cost policy that considers per-core temperature, migration cost, hysteresis, and optional micro-pauses. It exports temperature and latency trade-offs together so the comparison stays measurable.

## 📊 Benchmark Snapshot (KPI Table)

The sweep produces measurements for every trace and scheduler in `results/results.csv`, with per-run details and temperature histories in JSON. No measured values are embedded here: run the reproducible sweep below to generate results for the current source and toolchain. All metrics are simulator outputs, not physical hardware measurements.

| KPI | Definition | Output interpretation |
|---|---|---|
| `peak_temp_c` | Highest modeled core temperature | Thermal response under the configured lumped RC model |
| `throttle_events` | Samples at or above the modeled throttle threshold | Simulated threshold events, not OS or hardware throttling |
| `energy_proxy_j` | Assigned task power multiplied by the trace step | Comparative energy proxy, not measured joules |
| `migrations` | Core changes between successive task assignments | Scheduler movement trade-off |
| `p50_latency_ms` | Median modeled queue plus task and pause latency | Typical modeled latency |
| `p95_latency_ms` | 95th percentile modeled latency | Upper-tail modeled latency |
| `p99_latency_ms` | 99th percentile modeled latency | High-tail modeled latency |
| `deadline_misses` | Tasks whose modeled total latency exceeds `deadline_ms` | Timeliness cost from queueing and thermal pauses |

## 🏗️ Architecture & Thermal RC Model

```mermaid
flowchart LR
  Trace[JSON workload trace] --> CLI[C++17 simulation loop]
  CLI --> Policy[Round-robin / load-balanced / thermal policy]
  Policy --> RC[Coupled per-core RC model]
  RC --> Metrics[Temperature, latency, energy proxy, deadlines]
  Metrics --> Data[Deterministic CSV and JSON]
  Data --> Charts[Python plots]
```

Each core is represented as a lumped thermal node. The model integrates

`Cᵢ · dTᵢ/dt = Pᵢ − (Tᵢ − Tₐ)/Rᵢ + Σⱼ kᵢⱼ(Tⱼ − Tᵢ)`

where `Cᵢ` is thermal capacitance, `Rᵢ` is ambient thermal resistance, `Pᵢ` is assigned task power, and `kᵢⱼ` models inter-core heat coupling. RK4 is the default integrator; Euler is available through `ThermalConfig`. Thermal scheduling adds temperature cost and migration hysteresis, with optional short simulated pauses above a soft temperature point.

## 🚀 Quick Start (1-Command Reproducibility)

Requires CMake 3.16+, a C++17 compiler, Python 3.10+, and pip. From the repository root on Linux, macOS, or WSL2:

```sh
python3 -m pip install -r requirements.txt && \
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON && \
cmake --build build --parallel && \
ctest --test-dir build --output-on-failure && \
bash scripts/run_sweep.sh
```

The sweep configures/builds Release, runs CTest, evaluates all three traces with round-robin, load-balanced, and thermal policies, writes CSV/JSON under `results/`, and creates the plots below. For one run, use `build/thermal-scheduler --help` to see the CLI options. On Windows, the executable is `build/thermal-scheduler.exe`; run the sweep from WSL2 or a Bash environment.

## 📈 Visual Results

The sweep generates these charts. Run `bash scripts/run_sweep.sh` before opening them locally.

![Simulated peak temperature curve](assets/temp_curve.png)

![Modeled latency percentiles](assets/latency_percentiles.png)

![Final modeled core temperatures](assets/core_heatmap.png)

## ⚖️ Trade-offs & Failure Modes

Thermal avoidance can increase queue latency or migrations. Compare the full metric set rather than optimizing only peak temperature.

| Metric | Possible benefit | Possible cost / caveat |
|---|---|---|
| Peak temperature | Lower modeled thermal stress | Depends on illustrative RC parameters and estimated power |
| Throttle events | Fewer modeled threshold crossings | Not actual hardware or OS throttle events |
| Energy proxy | Makes policy power-time totals comparable | Not a physical energy measurement |
| Migrations | Can expose placement stability | A thermal policy may move work to cooler cores |
| Latency percentiles | Shows typical and tail queue impact | Simplified queue plus work and pause model, not wall-clock execution |
| Deadline misses | Shows modeled timeliness impact | Not a real-time guarantee |

The model does not capture silicon floorplan gradients, DVFS, fan curves, sensor lag, or platform-specific power behavior. The guarded Linux sysfs reader is not used by replay benchmarks. Trace inputs are local and should be treated as trusted; the built-in parser supports the repository’s flat trace format rather than arbitrary JSON. See [architecture](docs/architecture.md) and [threat and failure modes](docs/threat-and-failure-modes.md).

## 📁 Repository Layout

| Path | Contents |
|---|---|
| `include/` | Public thermal, scheduler, workload, sysfs, and metrics headers |
| `src/` | C++17 simulation, policies, metrics, and CLI |
| `tests/` | CTest coverage for thermal dynamics, scheduler choices, and percentiles |
| `traces/` | Reproducible burst, sustained, and real-time mixed workloads |
| `scripts/` | Benchmark sweep and Python visualization |
| `docs/` | Architecture and failure-mode notes |
| `.github/workflows/ci.yml` | Debug/Release build, test, sweep, and artifact checks |

## License

MIT. See [LICENSE](LICENSE).
