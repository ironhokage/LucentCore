#include "BasicMeshPrimitives.h"
#include "BasicTypes.h"
#include "MeshData.h"
#include "glm/ext/vector_float3.hpp"
#include <array>
#include <vector>
#include <cmath>

#pragma region CreatePlaneImplementation
    LucentCore::MeshData LucentCore::BasicMeshPrimitives::CreatePlane(Diligent::Int32 NumSubdivisions) {

    std::vector<LucentCore::Vertex> PlaneVerts;

    for (int y = 0; y <= NumSubdivisions; y++)
    {
        for (int x = 0; x <= NumSubdivisions; x++)
        {
            const float NormalU =
                static_cast<float>(y) / NumSubdivisions;

            const float NormalV =
                static_cast<float>(x) / NumSubdivisions;

            const float XPos = -1.0f + NormalU * 2.0f; 
            const float YPos = -1.0f + NormalV * 2.0f; 

            LucentCore::Vertex vert{
                glm::vec3{XPos, YPos, 0.0f}, // Position
                glm::vec2{NormalU, NormalV}, // TexCoord
                glm::vec3{0.0f, 0.0f, 1.0f}   // Normal
            };

            PlaneVerts.push_back(vert);
        }
    }

    std::vector<Diligent::Uint32> PlaneIndices;

    const Diligent::Uint32 stride = NumSubdivisions + 1;

    for (int y = 0; y < NumSubdivisions; y++)
    {
        for (int x = 0; x < NumSubdivisions; x++)
        {
            const Diligent::Uint32 index = y * stride + x;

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
LucentCore::BasicMeshPrimitives::CreateCube(Diligent::Int32 NumSubdivisions) 
{
    const Diligent::Uint32 NumFaceVertices  = (NumSubdivisions + 1) * (NumSubdivisions + 1);
    const Diligent::Uint32 NumFaces         = 6;

    static constexpr std::array<glm::vec3, NumFaces> FaceNormals{
        glm::vec3{+1, 0, 0},
        glm::vec3{-1, 0, 0},
        glm::vec3{0, +1, 0},
        glm::vec3{0, -1, 0},
        glm::vec3{0, 0, +1},
        glm::vec3{0, 0, -1},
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

                const float XPos = -1.0f + NormalU * 2.0f; 
                const float YPos = -1.0f + NormalV * 2.0f;

                switch(FaceIndex)
                {
                    case 0: Pos = glm::vec3{+1.0f, YPos, +XPos}; break;
                    case 1: Pos = glm::vec3{-1.0f, YPos, -XPos}; break;
                    case 2: Pos = glm::vec3{XPos, +1.0f, +YPos}; break;
                    case 3: Pos = glm::vec3{XPos, -1.0f, -YPos}; break;
                    case 4: Pos = glm::vec3{-XPos, YPos, +1.0f}; break;
                    case 5: Pos = glm::vec3{+XPos, YPos, -1.0f}; break;
                }

                glm::vec3 Normals = FaceNormals[FaceIndex];

                LucentCore::Vertex CubeVertexData{
                    Pos,
                    glm::vec2{NormalU, NormalV},
                    Normals,
                };

                CubeVertex.push_back(CubeVertexData);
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

#pragma region CreateSphereImplementation
LucentCore::MeshData LucentCore::BasicMeshPrimitives::CreateSphere(Diligent::Uint32 NumSubdivisions) {

    static double t = (1.0f + std::sqrt(5.0f) / 2.0f);
  
    static std::array<glm::vec3, 12> FaceNormals{
        glm::vec3{-1,t,0},
        glm::vec3{1,t,0},

        glm::vec3{-1,-t,0},
        glm::vec3{1,-t,0},

        glm::vec3{0,-1,t},
        glm::vec3{0,1,t},

        glm::vec3{0,-1,-t},
        glm::vec3{0,1,-t},

        glm::vec3{t,0,-1},
        glm::vec3{t,0,1},

        glm::vec3{-t,0,-1},
        glm::vec3{-t,0,1},
    };

    std::vector<LucentCore::Vertex> SphereVertex;
    std::vector<Diligent::Uint32> SphereIndices;

    return {};
}
#pragma endregion CreateSphereImplementation

#pragma region CreateCylinderImplementation
LucentCore::MeshData LucentCore::BasicMeshPrimitives::CreateCylinder(
    float bottomRadius, float topRadius, float height,
    Diligent::Uint32 sliceCount, Diligent::Uint32 stackCount) {
  return {};
}
#pragma endregion CreateCylinderImplementation