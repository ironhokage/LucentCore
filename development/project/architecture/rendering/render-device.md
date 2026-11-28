# Render Device

## Responsibility

A render device represents the graphics backend and is responsible for creating GPU resources and graphics objects, such as buffers, textures, shaders, and pipeline states.

## LucentCore

`GraphicsDevice` owns the Diligent `IRenderDevice` and exposes it through `GetDevice()`. It initializes the backend and creates the device, immediate context, and swap chain as one graphics setup operation.

The application can request a backend through `--mode` / `-m`. Available choices depend on the platform and compile-time support.

## Device versus context

The render device creates resources and objects. The device context records or submits commands that use those resources. Keep this distinction clear when deciding which class should own an operation.

## Questions to revisit

- Should resource creation remain exposed through `GraphicsDevice`, or should a resource manager wrap it?
- How should device loss and resource recreation be represented?
- Which backend-specific capabilities should be exposed through a backend-neutral interface?
