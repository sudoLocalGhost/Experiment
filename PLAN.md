# Vulkan CodeFormer + SwinIR App Plan

## Problem and approach
Build a new desktop application (from scratch in this repo) that runs **CodeFormer** and **SwinIR** with **Vulkan acceleration** on Vulkan-capable GPUs, with an easy GUI and a build flow that works first on **Arch Linux (Intel Arc A770 target)**.  
Proposed stack: **C++20 + Qt 6/QML GUI + ncnn (Vulkan) + pnnx conversion pipeline + CMake**.

## Confirmed assumptions
- New project scaffold in current directory.
- GUI stack: Qt 6 + QML.
- v1 scope: one default variant each for CodeFormer and SwinIR.
- Platform priority: Arch Linux first, then broader support later.

## Workplan
- [x] Initialize repository scaffold (CMake superbuild layout, src/, third_party/, models/, tools/, tests/).
- [x] Add dependency bootstrap scripts for Arch Linux (Qt6, Vulkan SDK/runtime tools, OpenCV, protobuf, python, onnx/torch conversion deps, ncnn build deps).
- [x] Add CMake presets and toolchain options for Release/Debug and Vulkan enable/disable toggles.
- [ ] Integrate and build ncnn with Vulkan enabled; verify runtime device enumeration and fallback to CPU when Vulkan unavailable.
- [x] Integrate pnnx conversion pipeline scripts for model conversion reproducibility.
- [ ] Implement model conversion/export flow for SwinIR default model to ncnn param/bin and validate parity on sample images.
- [ ] Implement model conversion/export flow for CodeFormer default model to ncnn param/bin; identify unsupported ops and add custom ncnn layers if required.
- [x] Implement shared inference core (image IO/preprocess/postprocess, tiling, VRAM-aware execution, progress callbacks, deterministic settings).
- [x] Implement Qt/QML GUI (drag-drop image input, model/task selection, quality sliders, output path controls, side-by-side preview, batch queue, logs/errors).
- [ ] Add robust config + model management (first-run checks, missing-model diagnostics, downloadable model registry hooks for future packs).
- [x] Add CLI entrypoint for headless/batch usage using the same inference core.
- [ ] Add validation suite (golden-image regression checks, performance smoke tests, Vulkan capability checks) and run on Intel Arc A770.
- [ ] Add packaging/build docs and scripts for Arch Linux (local build, install, run, troubleshooting, optional PKGBUILD/AppImage path).

## Progress update
- Headless configure/build/test now passes locally (`cmake --preset headless`, `cmake --build --preset headless`, `ctest --preset headless`).
- GUI build also passes (`cmake --preset dev`, `cmake --build --preset dev`).
- Bootstrap script was updated so `onnxsim` install failure is non-blocking.

## Notes and considerations
- CodeFormer conversion to ncnn may require custom operator support; include an early feasibility checkpoint before deep GUI work.
- Keep architecture modular: `core` (inference), `ui` (Qt/QML), `tools` (conversion), `cli` (automation) to support future model packs.
- Use explicit, user-visible error reporting in GUI and CLI (no silent fallback behavior).
- Ensure Vulkan path is default when available, with explicit indicator of active backend and selected GPU.
