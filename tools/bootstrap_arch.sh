#!/usr/bin/env bash
set -euo pipefail

if ! command -v pacman >/dev/null 2>&1; then
  echo "This script targets Arch Linux (pacman not found)." >&2
  exit 1
fi

sudo pacman -Syu --needed \
  base-devel \
  git \
  cmake \
  ninja \
  pkgconf \
  qt6-base \
  qt6-declarative \
  opencv \
  vulkan-icd-loader \
  vulkan-tools \
  vulkan-intel \
  python \
  python-pip \
  protobuf \
  clang \
  glslang \
  shaderc

python -m pip install --upgrade pip
python -m pip install --upgrade --index-url https://download.pytorch.org/whl/xpu \
  torch \
  torchvision

python -m pip install --upgrade onnx

if ! python -m pip install --upgrade onnxsim; then
  echo "Warning: onnxsim installation failed; continuing without it."
fi

echo "Arch dependencies installed."
