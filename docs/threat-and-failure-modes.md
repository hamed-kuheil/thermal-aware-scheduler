# Threats and failure modes

This repository is a research and teaching simulator, not a kernel scheduler or a safety controller. It does not change CPU affinity, issue real pauses, or read live sensors during benchmark execution.

Inputs are local JSON traces. The small built-in parser accepts the documented flat object format and rejects missing files, zero cores, and empty tasks. It is not a general-purpose JSON parser; traces should be treated as trusted benchmark input. Invalid thermal configurations, non-finite/negative power and vector size mismatches raise errors.

The RC parameters are illustrative lumped values. Real silicon has spatial gradients, package and board dynamics, voltage/frequency states, fan control, sensor delay, and workload-dependent power. `energy_proxy_j` is the sum of assigned task power times the trace step and is not measured energy. Latency is a queue/work proxy; task execution is not concurrent wall-clock measurement. The throttle threshold count is based on simulated temperature samples and does not represent operating-system throttle events.

CSV rows append by design; the sweep removes its aggregate before starting. Each individual JSON file is replaced for repeatable paths. Build failures, malformed traces, and output permission failures return nonzero status. Sysfs files can be absent or use vendor-specific units; the guarded reader only parses numeric samples and heuristically converts millidegrees.
