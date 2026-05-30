#!/usr/bin/env bash
#
# Build helper for the run-length-encoded erosion / dilation demo.
#
# It mirrors the steps of notebooks/erosion_dilation_rle_colab.ipynb so the
# project can also be built from a plain shell (Google Colab, CI, a fresh
# Ubuntu/Debian box, ...).
#
# Usage:
#   scripts/build_colab.sh [--deps] [--run]
#
#   --deps   install the build dependencies with apt-get first (needs sudo)
#   --run    run ./build/bin/colab_demo after a successful build
#
set -euo pipefail

# Resolve repository root (this script lives in <root>/scripts).
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT"

INSTALL_DEPS=0
RUN_DEMO=0
for arg in "$@"; do
  case "$arg" in
    --deps) INSTALL_DEPS=1 ;;
    --run)  RUN_DEMO=1 ;;
    -h|--help)
      grep '^#' "$0" | sed 's/^# \{0,1\}//'
      exit 0
      ;;
    *) echo "unknown option: $arg" >&2; exit 2 ;;
  esac
done

if [ "$INSTALL_DEPS" -eq 1 ]; then
  echo "==> installing build dependencies"
  sudo apt-get -qq update
  sudo apt-get -qq install -y \
    cmake g++ make \
    libboost-all-dev \
    libopencv-dev \
    cimg-dev \
    libpng-dev libjpeg-dev libtiff-dev \
    libx11-dev zlib1g-dev
fi

echo "==> configuring (CMake)"
cmake -S iplplus -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF

echo "==> building colab_demo"
cmake --build build -j"$(nproc)" --target colab_demo

echo "==> built binaries:"
ls -la build/bin

if [ "$RUN_DEMO" -eq 1 ]; then
  echo "==> running demo"
  mkdir -p out
  ./build/bin/colab_demo out imgprc3.tif 12 square
  echo "==> result images written to: $ROOT/out"
fi
