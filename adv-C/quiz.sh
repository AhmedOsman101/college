#!/usr/bin/env bash

set -eo pipefail
trap 'exit 1' SIGUSR1

# ---  Main script logic --- #
n="$1"
for ((i = 1, j = i; i <= n; ++i, j += 2)); do
  printf '\n\e[34m%s\e[0m\n' "=== TEST ${i} ==="
  clang quiz.c -o quiz.out && ./quiz.out < <(sed -n "$((j)),$((j + 1))p" quiz.txt)
done
