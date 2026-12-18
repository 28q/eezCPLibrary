#!/bin/bash
set -euo pipefail
binary=$1
cpu=${2:-}
for workload in \
    "16 400000 50 short" \
    "4093 400000 0 wide" \
    "200000 400000 10 wide" \
    "200000 400000 50 wide" \
    "200000 400000 95 wide" \
    "200000 400000 10 short" \
    "200000 400000 10 prefix" \
    "200000 400000 10 dyadic" \
    "200000 400000 10 search" \
    "200000 400000 10 hit" \
    "200000 400000 95 minimum" \
    "2000000 400000 50 wide"; do
  read -r -a args <<< "$workload"
  for seed in 1 2 3 4 5; do
    if [[ -n $cpu ]]; then taskset -c "$cpu" "$binary" "${args[@]}" "$seed"
    else "$binary" "${args[@]}" "$seed"; fi
  done
done
