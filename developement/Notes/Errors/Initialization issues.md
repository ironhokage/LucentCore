Diligent Engine: ERROR in CreateSurface() (SwapChainVkImpl.cpp, 144): Failed to create OS-specific surface
VK Error Code: ERROR_INITIALIZATION_FAILED
Diligent Engine: ERROR in CreateSwapChainVk() (EngineFactoryVk.cpp, 1561): Failed to create the swap chain
fish: Job 1, '/home/ababeitudoralexandru/Luce…' terminated by signal SIGSEGV (Address boundary error)

Fix - adding winMain->SetWindowPlatformSpecificHints();