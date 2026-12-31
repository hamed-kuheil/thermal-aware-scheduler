# Architecture

The program is a deterministic discrete workload simulator. `workload.hpp` describes trace tasks; `Scheduler` selects a core; `ThermalModel` integrates per-core temperatures; `metrics.cpp` writes one JSON record and appends one CSV row per invocation. The CLI keeps orchestration separate from policy and physical-model code.

```mermaid
flowchart LR
  Trace[JSON workload trace] --> CLI[CLI simulation loop]
  CLI --> Policy[Round-robin / load-balanced / thermal]
  Policy --> Thermal[Coupled RC thermal model]
  Thermal --> Metrics[Latency, temperature, energy proxy]
  Metrics --> Files[JSON and CSV]
  Files --> Plots[Python visualization]
```

Each core is a lumped thermal node. Its temperature follows `C dT/dt = P - (T-Ta)/R + coupling`; the coupling term exchanges heat with other nodes. The integrator uses RK4 by default, with Euler available through `ThermalConfig`. A trace may set `repeat` to repeat its task pattern deterministically. Scheduling minimizes estimated queue delay plus a temperature cost and migration penalty. A configurable temperature gap supplies hysteresis; the thermal policy can also add a small simulated pause above its soft temperature point.

The optional Linux sysfs reader is isolated behind a compile-time guard and returns failure on unsupported platforms or unreadable inputs. The benchmark CLI uses replayed synthetic traces and does not require privileged access or live sensor hardware.
