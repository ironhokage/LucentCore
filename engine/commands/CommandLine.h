#pragma once

#include <RenderDevice.h>

namespace LucentCore
{
    /** Parses command-line options that select the rendering backend. */
    class CommandLine
    {
    public:
        /** Selects a backend from --mode/-m, or chooses the first compiled backend.
         * Supported values are VK, D3D12, and MTL, subject to platform support.
         * @param argc Argument count from main.
         * @param argv Argument values from main.
         * @param DevType Receives the selected backend.
         * @return True when parsing and backend selection succeed.
         */
        static bool ProcessCommandLine(int argc, const char** argv, Diligent::RENDER_DEVICE_TYPE& DevType);
    };
}