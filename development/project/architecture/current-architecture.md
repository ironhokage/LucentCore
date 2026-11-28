# Current Architecture

> Snapshot of the current source tree. Update this page when module responsibilities change.

## Main flow

The application entry point creates the window, configures the selected graphics backend, initializes the graphics device and renderer, then runs the event/update/render loop.

```text
LucentMainApplication
  ├─ Window
  ├─ Input
  ├─ Camera
  ├─ GraphicsDevice
  └─ SceneRenderer
       ├─ Shader
       ├─ Texture
       └─ Diligent pipeline and GPU resources
```

## Main modules

| Module | Current responsibility |
| --- | --- |
| `main/LucentMainApplication` | Application initialization, frame loop, input forwarding, camera update, and scene update |
| `engine/window` | Window creation, event polling, and framebuffer resize notifications |
| `engine/input` | Keyboard and mouse state |
| `engine/commands` | Selects a graphics backend from command-line arguments |
| `engine/graphics` | Owns the Diligent render device, immediate context, and swap chain |
| `engine/scene/Camera` | Camera position, orientation, movement, and projection/view matrices |
| `engine/scene/SceneRenderer` | Creates the graphics pipeline and currently renders the basic scene |
| `engine/shaders` | Reads shader source files |
| `engine/texture` | Loads a texture and exposes its shader-resource view |
| `engine/mesh` | Holds CPU-side primitive data definitions and uploads mesh vertex/index buffers |

## Third-party foundations

The CMake configuration includes DiligentCore, DiligentTools, DiligentFX, GLFW, GLM, and Jolt Physics. The repository also contains an EnTT include path. Inclusion in the dependency configuration does not necessarily mean a library is already used by an active engine subsystem.

## Current integration gaps

- `BasicMeshPrimitives` declares generators for several shapes, but the current generator definitions are placeholders.
- `Mesh` can create GPU vertex and index buffers, but `SceneRenderer` still uses its own hardcoded cube buffers and draw count.
- The architecture is still small and direct; resource management, scene representation, asset loading, and broader renderer responsibilities will need clearer boundaries as the engine grows.

Use the [systems inventory](../../systems/README.md) to track subsystem maturity and the [roadmap](../../roadmap/README.md) for planned work.
