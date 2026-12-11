#!/usr/bin/env bash
set -euo pipefail

cd "$(dirname "${BASH_SOURCE[0]}")"

autoreconf -fi
./configure
make

if [[ "$(uname -m)" == "aarch64" || "$(uname -m)" == "arm64" ]]; then
  ./hello
elif command -v qemu-aarch64 >/dev/null 2>&1; then
  qemu-aarch64 ./hello
else
  echo "Built ./hello (AArch64 binary; run on ARM64 or install qemu-aarch64 to execute)."
fi
