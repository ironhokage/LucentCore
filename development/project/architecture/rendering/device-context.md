# Device Context

## Responsibility

A device context is the interface used to issue rendering and resource-update commands. Depending on the graphics API and context type, commands may be recorded, submitted, or executed through the context.

## LucentCore

`GraphicsDevice` owns the Diligent immediate context and exposes it through `GetContext()`.

The current `SceneRenderer` uses that context to set the current render target and depth-stencil target, clear buffers, update shader constants, bind vertex and index buffers, bind the pipeline and shader resources, and issue an indexed draw.

## Design distinction

The context is not the render device. The device creates resources; the context uses them. Higher-level systems should express rendering work without unnecessarily duplicating backend initialization or swap-chain ownership.

## Questions to revisit

- When should LucentCore introduce deferred contexts or command recording?
- Which system owns frame-level command submission?
- How should resource-state transitions be organized as rendering becomes more complex?
