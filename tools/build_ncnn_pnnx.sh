#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
NCNN_DIR="${ROOT_DIR}/third_party/ncnn"
INSTALL_DIR="${ROOT_DIR}/third_party/install"

mkdir -p "${ROOT_DIR}/third_party"

if [[ ! -d "${NCNN_DIR}" ]]; then
  git clone --depth 1 https://github.com/Tencent/ncnn.git "${NCNN_DIR}"
fi

cmake -S "${NCNN_DIR}" -B "${NCNN_DIR}/build" -G Ninja \
  -DCMAKE_BUILD_TYPE=Release \
  -DNCNN_VULKAN=ON \
  -DNCNN_BUILD_TOOLS=ON \
  -DNCNN_BUILD_EXAMPLES=OFF \
  -DNCNN_PYTHON=OFF \
  -DCMAKE_INSTALL_PREFIX="${INSTALL_DIR}"

cmake --build "${NCNN_DIR}/build" --parallel
cmake --install "${NCNN_DIR}/build"

echo "ncnn + pnnx installed to ${INSTALL_DIR}"
echo "Use: cmake --preset dev"
