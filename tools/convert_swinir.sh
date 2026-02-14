#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
PNNX_BIN="${PNNX_BIN:-${ROOT_DIR}/third_party/install/bin/pnnx}"
MODEL_TS="${1:-${ROOT_DIR}/models/swinir/swinir_default.ts}"
OUT_DIR="${2:-${ROOT_DIR}/models/swinir}"

if [[ ! -x "${PNNX_BIN}" ]]; then
  echo "pnnx not found: ${PNNX_BIN}" >&2
  exit 1
fi
if [[ ! -f "${MODEL_TS}" ]]; then
  echo "TorchScript model not found: ${MODEL_TS}" >&2
  exit 1
fi

mkdir -p "${OUT_DIR}"
WORK_DIR="$(mktemp -d)"
trap 'rm -rf "${WORK_DIR}"' EXIT

cp "${MODEL_TS}" "${WORK_DIR}/model.ts"
pushd "${WORK_DIR}" >/dev/null
"${PNNX_BIN}" model.ts inputshape=[1,3,256,256] fp16=1

mv model.ncnn.param "${OUT_DIR}/swinir_x4.param"
mv model.ncnn.bin "${OUT_DIR}/swinir_x4.bin"
popd >/dev/null

echo "Generated:"
echo "  ${OUT_DIR}/swinir_x4.param"
echo "  ${OUT_DIR}/swinir_x4.bin"
