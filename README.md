# LucentCore

**The engine foundation for Lucent Engine and the Wolframe suite.**

[![Linux Build](https://github.com/ironhokage/LucentCore/actions/workflows/linux.yml/badge.svg?branch=main)](https://github.com/ironhokage/LucentCore/actions/workflows/linux.yml)\n[![Windows Build](https://github.com/ironhokage/LucentCore/actions/workflows/windows.yml/badge.svg?branch=main)](https://github.com/ironhokage/LucentCore/actions/workflows/windows.yml)

LucentCore is an early-stage C++ engine project focused on building a reusable foundation for real-time rendering and simulation-oriented applications. The goal is to understand and develop the systems underneath an engine: platform and input handling, graphics, resources, scene representation, and eventually higher-level tools.

The project is actively evolving. Interfaces, architecture, and feature coverage are not yet stable; treat this repository as a work in progress rather than a production-ready engine.

## Current foundations

The codebase currently contains:

- A window and application loop with keyboard and mouse input.
- A Diligent Engine graphics-device, immediate-context, and swap-chain wrapper.
- A first-person camera and a basic scene-rendering path.
- Shader source loading and a texture-loading wrapper.
- An initial mesh abstraction for uploading vertex and index data to GPU buffers.

Mesh primitive generation and integration of the reusable mesh path into scene rendering are still being developed. The presence of a class or interface in the source does not necessarily mean the feature is complete.

## Technology

The project uses **C++23**, **CMake**, **Diligent Engine**, **GLFW 3**, **GLM**, and **Jolt Physics**. DiligentTools and DiligentFX are also built from the vendored dependency tree; EnTT headers are present in the dependency tree.

The graphics backend is selected at build time for the target platform. The command-line selector accepts the backend compiled into that build:

| Option | Backend |
| --- | --- |
| `--mode VK` or `-m VK` | Vulkan |
| `--mode D3D12` or `-m D3D12` | Direct3D 12 |
| `--mode MTL` or `-m MTL` | Metal |

The current CMake configuration links Vulkan on Linux, Direct3D 12 on Windows, and Metal on macOS. A command-line option cannot enable a backend that was not built into the executable.

## Build

### Requirements

- CMake 4.2 or newer.
- A C++ compiler with C++23 support.
- GLFW 3 development files with a CMake package configuration.
- The platform SDKs and graphics-driver development dependencies required by the selected Diligent Engine backend. Linux Vulkan builds require the Vulkan development environment.

The core dependencies other than GLFW are kept under `thirdparty/`. GLFW is found as a system package using CMake's `glfw3` config package.

### Configure and compile

From the repository root:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```

Run the executable with the backend supported by your build. For a single-configuration Linux build, for example:

```sh
./build/LucentCore --mode VK
```

The executable location can differ for multi-configuration generators and platform-specific builds. Consult the CMake output if it is not at the example path.

If CMake cannot locate GLFW, install the GLFW 3 development package for your operating system or provide its CMake package directory through `CMAKE_PREFIX_PATH`.

## Repository layout

| Path | Purpose |
| --- | --- |
| `engine/` | Engine systems and rendering implementation |
| `main/` | Application entry point and main-loop orchestration |
| `thirdparty/` | Vendored third-party dependencies and their license files |
| `development/` | Learning notes, research, experiments, architecture, decisions, and system documentation |

The `development/` directory is both a record of the project's learning process and a resource for people who want to understand the concepts behind the engine. Start at the [Development documentation](development/README.md).

## API documentation

The public engine and application interfaces use Doxygen comments.

Install Doxygen and Graphviz. On Arch Linux:

```sh
sudo pacman -S doxygen graphviz
```

Generate the HTML reference from the repository root:

```sh
doxygen Doxyfile
```

Doxygen writes the HTML output to `docs/api/html/`. Open `docs/api/html/index.html` in a browser. Re-run `doxygen Doxyfile` after changing documented code. Graphviz enables generated class diagrams.

To inspect or customize the configuration, edit `Doxyfile`. The [Doxygen manual](https://www.doxygen.nl/manual/) documents its configuration and markup.

## Contributing and learning

LucentCore is being developed as a learning project as well as an engine. The development notes aim to explain the underlying ideas in plain language, connect them to the implementation, record experiments and mistakes, and leave useful paths for future readers.

See [CONTRIBUTING.md](CONTRIBUTING.md) for contribution guidelines, and the [development guide](development/README.md) for the documentation structure and suggested learning workflow.

## Licensing

LucentCore is distributed under the MIT License; see [LICENSE](LICENSE). Third-party dependencies retain their own licenses. See [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) and the license files preserved in each dependency directory.
