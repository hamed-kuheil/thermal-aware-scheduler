#!/usr/bin/env bash
set -euo pipefail
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
build_dir="${BUILD_DIR:-$root/build}"
out_dir="${OUT_DIR:-$root/results}"
cmake -S "$root" -B "$build_dir" -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build "$build_dir" --parallel
mkdir -p "$out_dir"
printf '%s\n' 'trace,mode,policy,seed,cores,tasks,peak_temp_c,throttle_events,energy_proxy_j,migrations,p50_latency_ms,p95_latency_ms,p99_latency_ms,deadline_misses' > "$out_dir/results.csv"
for trace in burst_mixed sustained_compile realtime_mixed; do
  for mode_policy in "baseline round-robin" "baseline load-balanced" "thermal thermal"; do
    read -r mode policy <<< "$mode_policy"
    rm -f "$out_dir/$trace/$policy/results.csv"
    "$build_dir/thermal-scheduler" --mode "$mode" --policy "$policy" --trace "$root/traces/$trace.json" --out-dir "$out_dir/$trace/$policy" --seed 17
    tail -n +2 "$out_dir/$trace/$policy/results.csv" >> "$out_dir/results.csv"
  done
done
python3 "$root/scripts/plot_results.py" --input "$out_dir" --assets "$root/assets"
