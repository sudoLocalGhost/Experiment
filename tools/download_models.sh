#!/usr/bin/env bash
# Download model artifacts into the repository `models/` directory.
# Supports downloading TorchScript models (for conversion) or pre-converted ncnn (.param/.bin).
# Usage examples:
#  - Provide direct URLs:
#      ./tools/download_models.sh --model swinir --type ts --url https://example.com/swinir_default.ts
#  - Use env vars or defaults and convert after download:
#      SWINIR_URL="<url>" CODEFORMER_URL="<url>" ./tools/download_models.sh --all --type ts --convert
#  - Download pre-converted ncnn files:
#      ./tools/download_models.sh --model codeformer --type ncnn --url https://example.com/codeformer.param --url2 https://example.com/codeformer.bin

set -euo pipefail
ROOT_DIR=$(cd "$(dirname "$0")/.." && pwd)
MODEL_DIR="$ROOT_DIR/models"
CURL="$(command -v curl || true)"
WGET="$(command -v wget || true)"

help() {
  cat <<EOF
Usage: $(basename "$0") [--model <codeformer|swinir|all>] [--type <ts|ncnn>] [--url <primary-url>] [--url2 <secondary-url>] [--convert]

Options:
  --model    Which model to act on (default: all)
  --type     'ts' to download TorchScript (.ts) model, 'ncnn' to download .param/.bin (default: ts)
  --url      Primary download URL (for ts -> single file, for ncnn -> .param)
  --url2     Secondary URL (for ncnn mode: the .bin file)
  --convert  After downloading a TorchScript model, run the conversion script in tools/
  --yes      Skip confirmation prompts
  -h, --help Show this help

Notes:
  - If you don't provide --url, the script will attempt to read environment variables:
      SWINIR_URL and CODEFORMER_URL (for TorchScript) or SWINIR_NCNN_PARAM / SWINIR_NCNN_BIN etc.
  - This script does NOT hardcode copyrighted model URLs; pass explicit URLs or set the env vars above.

EOF
}

MODEL="all"
TYPE="ts"
URL=""
URL2=""
CONVERT="false"
ASSUME_YES="false"

while [[ $# -gt 0 ]]; do
  case "$1" in
    --model)
      MODEL="$2"; shift 2;;
    --type)
      TYPE="$2"; shift 2;;
    --url)
      URL="$2"; shift 2;;
    --url2)
      URL2="$2"; shift 2;;
    --convert)
      CONVERT="true"; shift;;
    --yes)
      ASSUME_YES="true"; shift;;
    -h|--help)
      help; exit 0;;
    *)
      echo "Unknown arg: $1"; help; exit 2;;
  esac
done

download() {
  local src="$1"
  local dst="$2"
  mkdir -p "$(dirname "$dst")"
  if [[ -f "$dst" ]]; then
    echo "Skipping existing file: $dst"
    return 0
  fi
  echo "Downloading $src -> $dst"
  if [[ -n "$CURL" ]]; then
    curl -L --fail --retry 3 -o "$dst" "$src"
  elif [[ -n "$WGET" ]]; then
    wget -O "$dst" "$src"
  else
    echo "Error: neither curl nor wget available" >&2
    return 1
  fi
}

confirm() {
  if [[ "$ASSUME_YES" == "true" ]]; then
    return 0
  fi
  read -r -p "$1 [y/N]: " resp
  case "$resp" in
    [yY][eE][sS]|[yY]) return 0 ;;
    *) return 1 ;;
  esac
}

# Model target definitions (local paths)
CODEFORMER_TS="$MODEL_DIR/codeformer/codeformer_default.ts"
CODEFORMER_PARAM="$MODEL_DIR/codeformer/codeformer.param"
CODEFORMER_BIN="$MODEL_DIR/codeformer/codeformer.bin"
SWINIR_TS="$MODEL_DIR/swinir/swinir_default.ts"
SWINIR_PARAM="$MODEL_DIR/swinir/swinir_x4.param"
SWINIR_BIN="$MODEL_DIR/swinir/swinir_x4.bin"

# Resolve URLs from env if not provided
if [[ -z "$URL" ]]; then
  if [[ "$MODEL" == "swinir" || "$MODEL" == "all" ]]; then
    URL="${SWINIR_URL:-}" || true
  fi
  if [[ "$MODEL" == "codeformer" ]]; then
    URL="${CODEFORMER_URL:-}" || true
  fi
fi

if [[ "$TYPE" == "ncnn" && -z "$URL2" ]]; then
  if [[ "$MODEL" == "swinir" || "$MODEL" == "all" ]]; then
    URL2="${SWINIR_NCNN_BIN:-}" || true
  fi
  if [[ "$MODEL" == "codeformer" ]]; then
    URL2="${CODEFORMER_NCNN_BIN:-}" || true
  fi
fi

# Action helpers
fetch_ts() {
  local model="$1"
  local url="$2"
  local outpath="$3"
  if [[ -z "$url" ]]; then
    echo "No URL provided for $model TorchScript. Set ${model^^}_URL env var or pass --url." >&2
    return 2
  fi
  download "$url" "$outpath"
}

fetch_ncnn() {
  local model="$1"
  local url_param="$2"
  local url_bin="$3"
  local out_param="$4"
  local out_bin="$5"
  if [[ -z "$url_param" || -z "$url_bin" ]]; then
    echo "Both param and bin URLs are required for ncnn files for $model." >&2
    return 2
  fi
  download "$url_param" "$out_param"
  download "$url_bin" "$out_bin"
}

# Perform actions
if [[ "$MODEL" == "swinir" || "$MODEL" == "all" ]]; then
  if [[ "$TYPE" == "ts" ]]; then
    echo "Preparing to download SwinIR TorchScript model to $SWINIR_TS"
    fetch_ts "swinir" "$URL" "$SWINIR_TS"
    if [[ "$CONVERT" == "true" ]]; then
      echo "Converting SwinIR TorchScript -> ncnn param/bin"
      bash "$ROOT_DIR/tools/convert_swinir.sh" "$SWINIR_TS"
    fi
  else
    echo "Preparing to download SwinIR ncnn files to $SWINIR_PARAM and $SWINIR_BIN"
    fetch_ncnn "swinir" "$URL" "$URL2" "$SWINIR_PARAM" "$SWINIR_BIN"
  fi
fi

if [[ "$MODEL" == "codeformer" || "$MODEL" == "all" ]]; then
  if [[ "$TYPE" == "ts" ]]; then
    echo "Preparing to download CodeFormer TorchScript model to $CODEFORMER_TS"
    fetch_ts "codeformer" "$URL" "$CODEFORMER_TS"
    if [[ "$CONVERT" == "true" ]]; then
      echo "Converting CodeFormer TorchScript -> ncnn param/bin"
      bash "$ROOT_DIR/tools/convert_codeformer.sh" "$CODEFORMER_TS"
    fi
  else
    echo "Preparing to download CodeFormer ncnn files to $CODEFORMER_PARAM and $CODEFORMER_BIN"
    fetch_ncnn "codeformer" "$URL" "$URL2" "$CODEFORMER_PARAM" "$CODEFORMER_BIN"
  fi
fi

echo "Done."
