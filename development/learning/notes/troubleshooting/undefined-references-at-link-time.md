# Undefined references to GraphicsDevice symbols

> Historical build error. The original note does not record a confirmed resolution.

## Symptom

The linker reported undefined references to:

- `LucentCore::GraphicsDevice::GraphicsDevice()`
- `LucentCore::GraphicsDevice::~GraphicsDevice()`
- `LucentCore::GraphicsDevice::OnResize(GLFWwindow*, int, int)`

The errors originated from object code built from `engine/window/Window.cpp`.

## Investigation checklist

1. Is the corresponding `GraphicsDevice.cpp` included in the executable or library target?
2. Do declarations and definitions have exactly matching namespaces, signatures, and parameter types?
3. Is the implementation compiled for the active build configuration?
4. Is the symbol excluded by a platform or preprocessor condition?
5. Is the linker using the expected object file or library?

## Resolution

- **Confirmed fix:** not recorded in the original troubleshooting note.
- **Follow-up:** add the actual cause and the change that fixed it after reproducing or verifying the issue.
