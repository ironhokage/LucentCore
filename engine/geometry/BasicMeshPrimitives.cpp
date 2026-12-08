#include "BasicMeshPrimitives.h"
#include "BasicTypes.h"
#include "BasicMath.hpp"
#include "MeshData.h"
#include "glm/ext/vector_float3.hpp"
#include <vector>

#pragma region CreatePlaneImplementation
    LucentCore::MeshData LucentCore::BasicMeshPrimitives::CreatePlane(Diligent::Uint32 NumSubdivisions) {
    const float half = NumSubdivisions * 0.5f;

    std::vector<LucentCore::Vertex> PlaneVerts;

    for (Diligent::Uint32 i = 0; i <= NumSubdivisions; i++)
    {
        for (Diligent::Uint32 j = 0; j <= NumSubdivisions; j++)
        {
            const float NormalU =
                static_cast<Diligent::Float64>(i) / NumSubdivisions;

            const float NormalV =
                static_cast<Diligent::Float64>(j) / NumSubdivisions;

            const float XPos = -half+ (NormalU * NumSubdivisions);
            const float YPos = -half + (NormalV * NumSubdivisions);

            PlaneVerts.push_back({
                glm::vec3{XPos, YPos, 0.0f},
                Diligent::float3{0.0f, 0.0f, -1.0f},
                glm::vec2{NormalU, NormalV}
            });
        }
    }

    std::vector<Diligent::Uint32> PlaneIndices;

    const Diligent::Uint32 stride = NumSubdivisions + 1;

    for (Diligent::Uint32 i = 0; i < NumSubdivisions; i++)
    {
        for (Diligent::Uint32 j = 0; j < NumSubdivisions; j++)
        {
            const Diligent::Uint32 index = i * stride + j;

            PlaneIndices.push_back(index);
            PlaneIndices.push_back(index + stride + 1);
            PlaneIndices.push_back(index + stride);

            PlaneIndices.push_back(index);
            PlaneIndices.push_back(index + 1);
            PlaneIndices.push_back(index + stride + 1);
        }
    }

    return {PlaneVerts, PlaneIndices};
}
#pragma endregion CreatePlaneImplementation

#pragma region CreateCubeImplementation
LucentCore::MeshData
LucentCore::BasicMeshPrimitives::CreateCube(Diligent::Uint32 NumSubdivisions) 
{
    const Diligent::Uint32 NumFaceVertices  = (NumSubdivisions + 1) * (NumSubdivisions + 1);
    const Diligent::Uint32 NumFaceTriangles = NumSubdivisions * NumSubdivisions * 2;
    const Diligent::Uint32 NumFaceIndices   = NumFaceTriangles * 3;
    const Diligent::Uint32 VertexSize       = sizeof(LucentCore::Vertex);
    const Diligent::Uint32 NumFaces         = 6;

    static constexpr std::array<Diligent::float3, NumFaces> FaceNormals{
        Diligent::float3{+1, 0, 0},
        Diligent::float3{-1, 0, 0},
        Diligent::float3{0, +1, 0},
        Diligent::float3{0, -1, 0},
        Diligent::float3{0, 0, +1},
        Diligent::float3{0, 0, -1},
    };

    std::vector<LucentCore::Vertex> CubeVertex;
    std::vector<Diligent::Uint32> CubeIndices;
    glm::vec3 Pos(0.0f);

    for (Diligent::Uint32 FaceIndex = 0; FaceIndex < NumFaces; ++FaceIndex)
    {
        for(int y = 0; y <= NumSubdivisions; ++y)
        {
            for(int x = 0; x <= NumSubdivisions; ++x)
            {
                const float NormalU = static_cast<float>(x) / NumSubdivisions;
                const float NormalV = static_cast<float>(y) / NumSubdivisions;

                const Diligent::Float32 XPos = -1.0f + NormalU * 2.0f; 
                const Diligent::Float32 YPos = -1.0f + NormalV * 2.0f;

                switch(FaceIndex)
                {
                    case 0: Pos = glm::vec3{+1.0f, YPos, +XPos}; break;
                    case 1: Pos = glm::vec3{-1.0f, YPos, -XPos}; break;
                    case 2: Pos = glm::vec3{XPos, +1.0f, +YPos}; break;
                    case 3: Pos = glm::vec3{XPos, -1.0f, -YPos}; break;
                    case 4: Pos = glm::vec3{-XPos, YPos, +1.0f}; break;
                    case 5: Pos = glm::vec3{+XPos, YPos, -1.0f}; break;
                }

                Diligent::float3 Normals = FaceNormals[FaceIndex];

                CubeVertex.push_back({
                    Pos,
                    Normals,
                    glm::vec2{NormalU, NormalV}
                });
            }
        }
        
        Diligent::Uint32 FaceBaseVertex = FaceIndex * NumFaceVertices;

        for (Diligent::Uint32 y = 0; y < NumSubdivisions; ++y)
        {
            for (Diligent::Uint32 x = 0; x < NumSubdivisions; ++x)
            {
                Diligent::Uint32 v00 = FaceBaseVertex + y * (NumSubdivisions + 1) + x;
                Diligent::Uint32 v10 = v00 + 1;
                Diligent::Uint32 v01 = v00 + NumSubdivisions + 1;
                Diligent::Uint32 v11 = v01 + 1;

                CubeIndices.push_back(v00);
                CubeIndices.push_back(v10);
                CubeIndices.push_back(v11);

                CubeIndices.push_back(v00);
                CubeIndices.push_back(v11);
                CubeIndices.push_back(v01);
            }
        }
    }

    return {CubeVertex, CubeIndices};
}
#pragma endregion CreateCubeImplementation

#pragma region CreateCylinderImplementation
LucentCore::MeshData LucentCore::BasicMeshPrimitives::CreateCylinder(
    float bottomRadius, float topRadius, float height,
    Diligent::Uint32 sliceCount, Diligent::Uint32 stackCount) {
  return {};
}
#pragma endregion CreateCylinderImplementation