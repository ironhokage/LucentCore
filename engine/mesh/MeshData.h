#pragma once

#include <vector>
#include <glm/glm.hpp>
#include "BasicTypes.h"

namespace LucentCore
{
    struct Vertex
    {
        glm::vec3 Position;
        glm::vec3 Normal;
        glm::vec2 TexCoord;
    };

    struct MeshData
    {
        std::vector<Vertex> Vertices;
        std::vector<Diligent::Uint32> Indices;

        Diligent::Uint32 GetIndexCount() const { return static_cast<Diligent::Uint32>(Indices.size()); }
        Diligent::Uint32 GetVertexCount() const { return static_cast<Diligent::Uint32>(Vertices.size()); }
    };
}