# vkrestor

Vulkan-first image restoration app scaffold for **CodeFormer** and **SwinIR** with:
- C++20 inference core (ncnn backend)
- Qt 6 / QML desktop GUI
- CLI for batch/headless usage
- pnnx conversion scripts for ncnn model export

## Current status

This repository contains a working project skeleton with:
- model registry for `codeformer` and `swinir`
- shared inference path using ncnn tensors
- GUI/CLI wiring
- Arch Linux bootstrap/build scripts

You still need valid converted ncnn model files (`.param` + `.bin`) for both models.

## Arch Linux setup

```bash
./tools/bootstrap_arch.sh
./tools/build_ncnn_pnnx.sh
```

`onnxsim` is optional in this scaffold; if it fails to build, the bootstrap script now continues.

## Download / Convert models

You can either provide TorchScript models yourself or use the included downloader helper `tools/download_models.sh` to fetch artifacts and optionally run the conversion scripts.

Place TorchScript models (if you already have them):
- `models/swinir/swinir_default.ts`
- `models/codeformer/codeformer_default.ts`

Convert local TorchScript -> ncnn:

```bash
./tools/convert_swinir.sh models/swinir/swinir_default.ts
./tools/convert_codeformer.sh models/codeformer/codeformer_default.ts
```

Download models (examples):

- Download by providing direct URLs:

```bash
./tools/download_models.sh --model swinir --type ts --url "<SwinIR_TORCHSCRIPT_URL>" --convert
```

- Download both TorchScript models (using env vars), then convert:

```bash
SWINIR_URL="<url>" CODEFORMER_URL="<url>" ./tools/download_models.sh --all --type ts --convert
```

- Download already-converted ncnn artifacts (.param + .bin):

```bash
./tools/download_models.sh --model codeformer --type ncnn \
  --url "https://example.com/codeformer.param" --url2 "https://example.com/codeformer.bin"
```

Notes:
- The script does not hardcode copyrighted model URLs — pass explicit URLs or set env vars.
- After downloading and converting, the files expected by the app are:
  - `models/swinir/swinir_x4.param` + `models/swinir/swinir_x4.bin`
  - `models/codeformer/codeformer.param` + `models/codeformer/codeformer.bin`

## Build

```bash
cmake --preset dev
cmake --build --preset dev
ctest --preset dev
```

## Run

CLI:

```bash
./build/dev/vkrestor_cli --model swinir --input in.png --output out.png
./build/dev/vkrestor_cli --model codeformer --input face.png --output face_out.png --fidelity 0.7
# list Vulkan-capable GPUs and runtime availability
./build/dev/vkrestor_cli --list-gpus
```

GUI:

```bash
./build/dev/vkrestor_gui
```

## Intel Arc A770 notes

- Confirm Vulkan path: `vulkaninfo | grep -i "deviceName"`.
- Install Intel Vulkan driver package (`vulkan-intel` on Arch).
- Keep Mesa/driver stack updated for best stability and FP16 performance.
