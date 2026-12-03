#!/usr/bin/env bash
# Randomized stress-testing harness: compares fast solution against brute-force checker
set -euo pipefail

if [ "$#" -lt 3 ]; then
  echo "Usage: $0 <gen_bin> <fast_bin> <brute_bin> [iterations]"
  exit 1
fi

GEN="$1"; FAST="$2"; BRUTE="$3"; ITERS="${4:-500}"
for ((i=1; i<=ITERS; i++)); do
  "$GEN" "$i" > /tmp/cp_in.txt
  "$FAST" < /tmp/cp_in.txt > /tmp/cp_fast.txt
  "$BRUTE" < /tmp/cp_in.txt > /tmp/cp_brute.txt
  if ! diff -u /tmp/cp_brute.txt /tmp/cp_fast.txt; then
    echo "Counterexample found on iteration $i (see /tmp/cp_in.txt)"
    exit 1
  fi
done
echo "Passed all $ITERS randomized stress tests!"
