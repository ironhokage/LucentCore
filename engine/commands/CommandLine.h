#pragma once

#include <RenderDevice.h>

namespace LucentCore
{
    class CommandLine
    {
    public:
        static bool ProcessCommandLine(int argc, const char** argv, Diligent::RENDER_DEVICE_TYPE& DevType);
    };
}