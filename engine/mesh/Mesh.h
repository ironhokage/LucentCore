#pragma once

#include <glm/glm.hpp>
#include "BasicTypes.h" // Diligent::Uint32

namespace LucentCore
{
    struct Vertex
    {
        glm::vec3 Position;
        glm::vec3 Normal;
        glm::vec2 TexCoord;
    };

    class Mesh
    {
    public:
        struct MeshData
        {
            std::vector<Vertex> Vertices;
            std::vector<Diligent::Uint32> Indices;
        };

        MeshData m_meshData;

        Diligent::Uint32 GetIndexCount() const { return static_cast<Diligent::Uint32>(m_meshData.Indices.size()); }
        Diligent::Uint32 GetVertexCount() const { return static_cast<Diligent::Uint32>(m_meshData.Vertices.size()); }
    };

}