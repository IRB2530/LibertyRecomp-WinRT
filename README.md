# LibertyRecomp-WinRT

> *Una noche más en Liberty City, pero desde otro siglo.*

**An unofficial static-recompilation port of Grand Theft Auto IV (Xbox 360), adapted to run natively on Windows 8.1 RT (ARM32, Surface RT / NVIDIA Tegra 3) through Direct3D 11 Feature Level 9_1.**

![Status](https://img.shields.io/badge/status-experimental%20prototype-orange)
![Platform](https://img.shields.io/badge/platform-Windows%208.1%20RT%20ARM32-blue)
![Graphics](https://img.shields.io/badge/graphics-D3D11%20FL%209__1%20%2F%209__3-purple)
![Build](https://img.shields.io/badge/build-MSVC%20ARM32-lightgrey)

---

## Prologue

There is a kind of bridge that engineers are not supposed to build: one that joins two eras that never met.

On one bank, a 2008 console game, a whole city rendered for hardware that burned bright and loud. On the other, a 2012 tablet with a Tegra 3, a 32-bit ARM core, and barely 2 GB of memory shared between everything that wants to breathe. Between them, a river of PowerPoint-era assumptions, missing APIs, and a graphics runtime that was never meant to carry this much weight.

This project crosses it anyway.

Liberty City at night, the rain on the asphalt, the radio drifting in and out of the tunnel, all of it on a device the industry left behind a long time ago. It is not about speed. It is about the quiet stubbornness of making something work where it shouldn't, and finding beauty in the chaos while doing it. *Sacar belleza del caos*: that is the whole engineering philosophy, written in a single line.

If it runs at all, it runs like a slow dream. That is already more than enough.

---

## Table of Contents

1. [Project Status](#project-status)
2. [Technical Architecture](#technical-architecture)
   - [CPU: PowerPC → C++ → ARM NEON](#cpu-powerpc--c--arm-neon)
   - [Graphics: `plume_d3d11`](#graphics-plume_d3d11)
   - [Zero External Dependencies](#zero-external-dependencies)
   - [Memory Management](#memory-management)
3. [Building](#building)
4. [Game Data](#game-data)
5. [Known Limitations](#known-limitations)
6. [Credits & Acknowledgements](#credits--acknowledgements)
7. [Epilogue](#epilogue)

---

## Project Status

> ⚠️ **Experimental. Prototype under active development.**
>
> Expect crashes, missing rendering features, graphical corruption, and long load times. Nothing here is stable, optimized, or guaranteed to boot on your device. Interfaces, build flags, and file layout may change without notice.

This is a proof of concept. Treat it as one.

---

## Technical Architecture

### CPU: PowerPC → C++ → ARM NEON

The original game's PowerPC code is **statically recompiled to C++**. The generated sources are then built for ARM32, with vector operations translated to **ARM NEON** through [SIMDe](https://github.com/simd-everywhere/simde) (SIMD Everywhere).

| Component | Detail |
|---|---|
| Recompiled code | PowerPC (Xenon) → C++ via static recompilation |
| Vector translation | SSE/AVX-style intrinsics → NEON via SIMDe, selected under `_M_ARM` |
| Toolchain | MSVC, ARM32 target |
| SDK | Windows 8.1 SDK |
| Required define | `_ARM_WINAPI_PARTITION_DESKTOP_SDK_AVAILABLE=1` |

The define above is what lets the desktop-partition Win32 APIs show through on the ARM SDK. Without it, the bridge has no planks.

Generated sources are loaded from the recompiler output list (`sources.cmake`), with a fallback to the plain `ppc/*.cpp` set.

### Graphics: `plume_d3d11`

The original rendering layer is replaced by **`plume_d3d11`**, a custom backend written from scratch on top of **Direct3D 11 at Feature Level 9_1 / 9_3**, the only door Tegra 3-class hardware leaves open.

- **Single backend, single API.** No Direct3D 12. No Vulkan.
- **Emulated bindless descriptors.** Feature Level 9_x has no bindless resources, so descriptor access is emulated on the CPU: large CPU-side arrays of shader resource views and samplers, indexed through a constant buffer.
- **Shaders compiled with `fxc.exe`**, targeting Shader Model 4.0 level 9_1.
- **Format fallbacks.** Where a render-target format (for example, 16-bit float) is not supported by the hardware, the backend falls back to a compatible 8-bit format.
- **Heavy post-processing removed entirely.** To keep the device alive, the following are cut, not merely disabled:
  - HDR
  - MSAA
  - SSAO
  - Temporal / spatial upscalers
  - Any D3D12- or Vulkan-only feature path

What remains is the essential image: geometry, textures, light. Less than the original, but still unmistakably the city.

### Zero External Dependencies

The build is pure **Win32 + XInput**. Everything that required a package manager or a runtime that Windows RT cannot host has been removed:

| Removed | Replaced by |
|---|---|
| SDL3 | Native Win32 windowing and message loop |
| vcpkg | Nothing. No package manager required |
| CURL | Removed (no online features) |
| FFmpeg | Removed |
| GameNetworkingSockets | Removed |
| discord-rpc | Removed |
| SDL gamepad layer | **XInput**, with a keyboard fallback |

Windowing is a plain full-screen Win32 window. Input goes through XInput for controllers, with a keyboard fallback so you can still walk the streets without a pad.

### Memory Management

Two gigabytes of RAM, shared between the CPU, the GPU, the OS, and everything else, is not a budget. It is a negotiation.

- **Upload pages reduced to 4 MiB**, so staging buffers stay small enough not to starve the rest of the system.
- **Single-threaded pipeline compilation**, trading startup time for a memory footprint that doesn't spike past what the device can afford.

---

## Building

### Requirements

- Visual Studio with the **MSVC ARM32** toolset
- **Windows 8.1 SDK** (for `fxc.exe` and the ARM32 headers/libs)
- **CMake**
- The recompiled PowerPC sources and their `sources.cmake` (see the upstream project)

### CMake (local)

```bash
cmake -S . -B build -A ARM -DLIBERTY_RECOMP_WINRT=ON
cmake --build build --config Release
```

> `-A ARM` selects the 32-bit ARM architecture. The define `_ARM_WINAPI_PARTITION_DESKTOP_SDK_AVAILABLE=1` is applied by the project's CMake configuration; if you build by hand, make sure it reaches every translation unit.

### GitHub Actions

Pre-built artifacts are produced by the repository's GitHub Actions workflow, which runs the same CMake ARM configuration on a Windows runner. Check the **Actions** tab for the latest run and download the artifact from there.

### Running on the device

1. Copy the build output to your Surface RT (or another Windows 8.1 RT device).
2. Place your own game data alongside the executable (see below).
3. Launch from the desktop. Windows RT's code-integrity policy applies; running unsigned desktop binaries requires the device-specific setup the RT community has documented for years.

---

## Game Data

**This repository contains no game assets, no game code, and no copyrighted material from Rockstar Games or Take-Two Interactive.**

You must provide your own legally obtained copy of *Grand Theft Auto IV* for Xbox 360. Piracy is not supported, discussed, or tolerated here.

---

## Known Limitations

- It is a **prototype**: expect instability, crashes, and visual artifacts.
- Performance on Tegra 3-class hardware will be far below playable on many scenes.
- No online features, no streaming media, no Discord integration.
- No HDR, MSAA, SSAO, or upscaling. Not now, probably not ever.
- Long startup due to single-threaded pipeline compilation.
- Only tested (when it is tested at all) on Windows 8.1 RT ARM32.

---

## Credits & Acknowledgements

- **[LibertyRecomp](https://github.com/)**, the original static recompilation project this port is built upon. None of this exists without that work. *(Replace the link with the upstream repository URL.)*
- **[SIMDe](https://github.com/simd-everywhere/simde)** for making vector code portable across architectures.
- The **Windows RT / ARM32 community**, the ones who kept jailbreaks, toolchains, forums, wikis, and old tablets alive long after the marketing stopped. You are the reason there is still a street to drive on.
- Everyone who has ever recompiled, reverse-engineered, or preserved a piece of software simply because it deserved to keep existing.

*This is an unofficial, fan-made, non-commercial project. It is not affiliated with, endorsed by, or sponsored by Rockstar Games, Take-Two Interactive, or Microsoft. All trademarks belong to their respective owners.*

---

## Epilogue

Some people make music because it makes sense. Others make it because the silence is unbearable.

Code is no different. We compile for machines that were declared obsolete, we ask a tablet to dream a city it was never built to hold, and we do it without a reason that would survive a spreadsheet. That is the point. Against all logic, something small, warm, and electric turns on in the dark.

*Gracias por todo. Que la noche siga encendida.* 🌃

---

## License

See [`LICENSE`](./LICENSE) for the terms that apply to the code in this repository. Upstream components retain their original licenses.
