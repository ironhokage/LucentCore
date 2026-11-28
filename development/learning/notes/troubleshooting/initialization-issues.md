# Vulkan surface and swap-chain initialization failure

## Symptom

A Linux run reported a Diligent Engine error while creating the Vulkan surface and swap chain:

```text
Failed to create OS-specific surface
VK Error Code: ERROR_INITIALIZATION_FAILED
Failed to create the swap chain
```

The application then terminated with a segmentation fault.

## Recorded resolution

The original issue was resolved by calling the window's platform-specific hint setup before initializing the graphics device and swap chain:

```cpp
SetWindowPlatformSpecificHints(DevType);
```

## Why this matters

A graphics backend may require the window to be created with platform-specific properties before a native rendering surface can be created from it. Window configuration therefore needs to be established before graphics-device and swap-chain initialization.

## Verification

The original troubleshooting record says this fixed the issue. If the windowing or graphics initialization sequence changes, verify the requirement again against the current GLFW and Diligent Engine versions.
