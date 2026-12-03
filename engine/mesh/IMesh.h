#pragma once

#include "BasicTypes.h"

namespace Diligent
{
    class IBuffer;
}

namespace LucentCore
{
    class IMesh
    {
    public:
        virtual ~IMesh() = default;

        virtual Diligent::IBuffer* GetVertexBuffer() const = 0;
        virtual Diligent::IBuffer* GetIndexBuffer() const = 0;
        virtual Diligent::Uint32 GetIndexCount() const = 0;
    };
}