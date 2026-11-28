# Diligent Core

[Diligent Engine](https://github.com/DiligentGraphics/DiligentEngine) is the graphics abstraction used by LucentCore.

## Role in LucentCore

The current `GraphicsDevice` wrapper owns the Diligent render device, immediate context, and swap chain. Other systems use those objects to create resources and issue rendering commands.

## What to study

- Render-device and device-context responsibilities.
- Resource creation and reference-counted object ownership.
- Pipeline-state creation and shader-resource binding.
- Buffer and texture descriptors.
- Resource-state transitions.
- Swap-chain and surface initialization across backends.

## Study notes

When reading Diligent examples, record the feature demonstrated, the API objects involved, and which parts are relevant to LucentCore. Avoid copying an example wholesale without understanding its assumptions and lifecycle.
