# Swap Chain

## Responsibility

A swap chain manages the images used to present rendered frames to a window. It also exposes the current back buffer and associated presentation information.

## LucentCore

`GraphicsDevice::InitRenderDevice` creates the swap chain using the native window and a `SwapChainDesc`. The application obtains its dimensions from the swap-chain description and forwards framebuffer resize events to `GraphicsDevice::OnResize()`.

The current `SceneRenderer::Render()` obtains the current back-buffer render-target view and depth-buffer view, renders to them, and calls `Present()` after drawing.

## Important details

- Swap-chain dimensions should follow framebuffer dimensions, not an assumed fixed window size.
- A minimized window can report zero width or height; avoid rebuilding projection data from a zero-sized viewport.
- The back buffer is acquired for the current frame and should not be treated as a permanent texture.
- Presentation is the handoff that makes the completed frame visible.

## Questions to revisit

- How should surface transforms and high-DPI framebuffer sizes be handled?
- Where should resize-dependent render targets be recreated?
- How will multiple windows or off-screen rendering affect swap-chain ownership?
