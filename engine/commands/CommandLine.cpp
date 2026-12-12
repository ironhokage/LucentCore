//
// Created by ababeitudoralexandru on 10/8/26.
//

#include "../commands/CommandLine.h"
#include <iostream>

bool LucentCore::CommandLine::ProcessCommandLine(const int argc, const char** argv, Diligent::RENDER_DEVICE_TYPE& DevType)
{
#if PLATFORM_LINUX || PLATFORM_MACOS
#    define _stricmp strcasecmp
#endif

    int arg = 0;
    while (arg < argc && strcmp(argv[arg], "--mode") != 0 && strcmp(argv[arg], "-m") != 0)
        ++arg;
    if (arg + 1 < argc)
    {
        const char* mode = argv[arg + 1];
        if (_stricmp(mode, "VK") == 0)
        {
#if VULKAN_SUPPORTED && PLATFORM_LINUX
            DevType = Diligent::RENDER_DEVICE_TYPE_VULKAN;
#else
            std::cerr << "Vulkan is not supported. Please select another device type";
            return false;
#endif
        }
        else if (_stricmp(mode, "D3D12") == 0)
        {
#if D3D12_SUPPORTED && _WIN32
            DevType = Diligent::RENDER_DEVICE_TYPE_D3D12;
#else
            std::cerr << "Direct3D12 is not supported. Please select another device type";
            return false;
#endif
        }
        else if (_stricmp(mode, "MTL") == 0)
        {
#if METAL_SUPPORTED && PLATFORM_MACOS
            DevType = Diligent::RENDER_DEVICE_TYPE_METAL;
#else
            std::cerr << "Metal is not supported. Please select another device type";
            return false;
#endif
        }
        else
        {
            std::cerr << "Unknown device type. Only the following types are supported: MTL, D3D12, VK";
            return false;
        }
    }
    else
    {
#if METAL_SUPPORTED && PLATFORM_MACOS
        DevType = Diligent::RENDER_DEVICE_TYPE_METAL;
#elif VULKAN_SUPPORTED && PLATFORM_LINUX
        DevType = Diligent::RENDER_DEVICE_TYPE_VULKAN;
#elif D3D12_SUPPORTED && _WIN32
        DevType = Diligent::RENDER_DEVICE_TYPE_D3D12;
#endif
    }
    return true;
}
