#!/usr/bin/env bash
# run_all.sh <net...>: make_nets (unless NO_MAKE=1) + build + Spike run + summary per net. Binaries are kept (build/bin).
set -u
HERE="$(dirname "$(readlink -f "$0")")"; cd "$HERE"
[ "${NO_MAKE:-0}" = 1 ] || python3 make_nets.py "$@" >/dev/null
for n in "$@"; do
  df -h . | tail -1 | awk '{print "df free:", $4}'
  EXTRA_DEFS="${EXTRA_DEFS:--DE2E_CHECK_ALL}" ./build.sh "$n" 2>&1 | grep -E "error|failed|undefined" | head -10
  ./run_spike.sh "$n"
  echo "$n CMP: $(grep -E '^CMP' build/logs/$n.log | awk '{print $4}' | sort | uniq -c | tr '\n' ' ') STAT_BAD: $(grep -E '^STAT' build/logs/$n.log | grep -c BAD)"
done
