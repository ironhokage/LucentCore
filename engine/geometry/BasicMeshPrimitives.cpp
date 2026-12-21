#include "BasicMeshPrimitives.h"
#include "BasicTypes.h"
#include "MeshData.h"
#include "glm/ext/vector_float3.hpp"
#include "glm/gtc/constants.hpp"
#include <array>
#include <cstddef>
#include <vector>

std::vector<Diligent::Uint32>
LucentCore::BasicMeshPrimitives::IndicesGenerator(Diligent::Uint32 NumSubdivisions, const Diligent::Uint32 NumFaceVertices, const Diligent::Uint32 NumFaces) {
    
        std::vector<Diligent::Uint32> MeshIndices;

        for (Diligent::Uint32 FaceIndex = 0; FaceIndex < NumFaces; ++FaceIndex)
        {
            Diligent::Uint32 FaceBaseVertex = FaceIndex * NumFaceVertices;
            for (Diligent::Uint32 y = 0; y < NumSubdivisions; ++y)
            {
                for (Diligent::Uint32 x = 0; x < NumSubdivisions; ++x)
                {
                    Diligent::Uint32 v00 = FaceBaseVertex + y * (NumSubdivisions + 1) + x;
                    Diligent::Uint32 v10 = v00 + 1;
                    Diligent::Uint32 v01 = v00 + NumSubdivisions + 1;
                    Diligent::Uint32 v11 = v01 + 1;

                    MeshIndices.push_back(v00);
                    MeshIndices.push_back(v11);
                    MeshIndices.push_back(v10);
                    
                    MeshIndices.push_back(v00);
                    MeshIndices.push_back(v01);
                    MeshIndices.push_back(v11);
                }
            }
        }

        return MeshIndices;
}

#pragma region CreatePlaneImplementation
    LucentCore::MeshData LucentCore::BasicMeshPrimitives::CreatePlane(Diligent::Int32 NumSubdivisions) {

    std::vector<LucentCore::Vertex> PlaneVerts;
    glm::vec3 Pos(0.0f);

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

            Pos = {XPos, YPos, 0.0f};
            
            LucentCore::Vertex vert{
                Pos, // Position
                glm::vec2{NormalU, NormalV}, // TexCoord
                {0.0f, 0.0f, -1.0f}   // Normal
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
    }

    CubeIndices = IndicesGenerator(NumSubdivisions, NumFaceVertices);

    return {CubeVertex, CubeIndices};
}
#pragma endregion CreateCubeImplementation

#pragma region CreateSphereImplementation
LucentCore::MeshData 
LucentCore::BasicMeshPrimitives::CreateSphere(Diligent::Uint32 NumSubdivisions) {

    const Diligent::Uint32 NumFaceVertices  = (NumSubdivisions + 1) * (NumSubdivisions + 1);
    const Diligent::Uint32 NumFaces         = 6;

    std::vector<LucentCore::Vertex> SphereVertex;
    std::vector<Diligent::Uint32> SphereIndices;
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

                Pos = glm::normalize(Pos);

                LucentCore::Vertex SphereVertexData{
                    Pos,
                    glm::vec2{NormalU, NormalV},
                    Pos,
                };

                SphereVertex.push_back(SphereVertexData);
            }
        }
    }

    SphereIndices = IndicesGenerator(NumSubdivisions, NumFaceVertices);

    return {SphereVertex, SphereIndices};
}
#pragma endregion CreateSphereImplementation

#pragma region CreateCylinderImplementation
LucentCore::MeshData
LucentCore::BasicMeshPrimitives::CreateCylinder(float radius, float height, Diligent::Uint32 sliceCount) {

    const Diligent::Uint32 NumFaces  = 2;
    
    glm::vec3 Pos(0.0f);
    glm::vec3 Normals(0.0f);

    std::vector<LucentCore::Vertex> CylinderVertex;
    std::vector<Diligent::Uint32> CylinderIndices;

   for(Diligent::Uint32 FaceIndex = 0; FaceIndex < NumFaces; ++FaceIndex)
   {
        float NormalU;
        float NormalV;

        for(int i = 0; i < sliceCount; ++i)
        {
            float ratio = static_cast<float>(i) / sliceCount;
            float r = glm::two_pi<float>() * ratio;

            float x = glm::cos(r) * radius;
            float y = glm::sin(r) * radius;

            NormalU = static_cast<float>(x) / sliceCount;
            NormalV = static_cast<float>(y) / sliceCount;

            switch (FaceIndex) 
            {
                case 0:
                    Pos = {x,y,0.0f};
                    Normals = {0.0f,0.0f,-1.0f};
                    break;
                case 1:
                    Pos = {x,y,height};
                    Normals = {0.0f,0.0f,+1.0f};
                    break;
            }

            CylinderVertex.push_back({ Pos, {NormalU,NormalV}, Normals});
            CylinderVertex.push_back({ Pos, {NormalU,NormalV}, {glm::cos(r), glm::sin(r),0.0f}});
        }

        if (FaceIndex == 0)
            CylinderVertex.push_back({{0, 0, 0}, {NormalU,NormalV}, {0, 0, -1}});
        else
            CylinderVertex.push_back({{0, 0, height}, {NormalU,NormalV}, {0, 0, 1}});

        for (size_t i = 0; i < sliceCount; i++) {

            const int offset = FaceIndex * ((2 * sliceCount) + 1);
            const Diligent::Uint32 index = offset + 2 * ((i + 1) % sliceCount);

            int center;
            switch(FaceIndex)
            {
                case 0:
                    center = offset + 2 * sliceCount;
                    CylinderIndices.push_back(index); 
                    CylinderIndices.push_back(offset + 2 * i);
                    CylinderIndices.push_back(center);
                    break;
                case 1:
                    center = offset + 2 * sliceCount;
                    CylinderIndices.push_back(center);
                    CylinderIndices.push_back(offset + 2 * i);
                    CylinderIndices.push_back(index); 
                    break;
            }
            
        }
    }

    for(int i = 0; i < sliceCount; i++)
    {
        const int next = (i + 1) % sliceCount;
        CylinderIndices.push_back(2 * i + 1);
        CylinderIndices.push_back(2 * next + 1);
        CylinderIndices.push_back(2 * sliceCount + 2 + 2 * next);

        CylinderIndices.push_back(2 * i + 1);
        CylinderIndices.push_back(2 * sliceCount + 2 + 2 * next);
        CylinderIndices.push_back((2 * sliceCount + 2) + 2 * i);
    }

    return {CylinderVertex, CylinderIndices};
}
#pragma endregion CreateCylinderImplementation

#pragma region CreateConeImplementation
LucentCore::MeshData
LucentCore::BasicMeshPrimitives::CreateCone(float radius, float height,
                                            Diligent::Uint32 sliceCount) {
    const Diligent::Uint32 NumFaces  = 2;

    glm::vec3 Pos(0.0f);
    glm::vec3 Normals(0.0f);

    std::vector<LucentCore::Vertex> CylinderVertex;
    std::vector<Diligent::Uint32> CylinderIndices;

   for(Diligent::Uint32 FaceIndex = 0; FaceIndex < NumFaces; ++FaceIndex)
   {
        float NormalU;
        float NormalV;

        for(int i = 0; i < sliceCount; ++i)
        {
            float ratio = static_cast<float>(i) / sliceCount;
            float r = glm::two_pi<float>() * ratio;

            float x = glm::cos(r) * radius;
            float y = glm::sin(r) * radius;

            NormalU = static_cast<float>(x) / sliceCount;
            NormalV = static_cast<float>(y) / sliceCount;

            switch(FaceIndex){
                case 0:
                    Pos = {0.0f, 0.0f, 0.0f};
                    Normals = {0.0f,0.0f,-1.0f};
                    break;
                case 1:
                    Pos = {x,y,height};
                    Normals = {0.0f,0.0f,+1.0f};
                    break;
            }

            const glm::vec3 sideNormal = glm::normalize(glm::vec3{
                height * glm::cos(r),
                height * glm::sin(r),
                -radius
            });

            CylinderVertex.push_back({Pos, {NormalU,NormalV}, Normals});
            CylinderVertex.push_back({Pos, {NormalU,NormalV}, sideNormal});
        }

        if(FaceIndex == 1)
        {
            CylinderVertex.push_back({{0,0,height}, {NormalU,NormalV},{0.0f,0.0f,1.0f}});
            for (size_t i = 0; i < sliceCount; i++) 
            {
                const int offset = (2 * sliceCount);
                const Diligent::Uint32 index = offset + 2 * ((i + 1) % sliceCount);

                CylinderIndices.push_back(offset + 2 * sliceCount);
                CylinderIndices.push_back(offset + 2 * i);
                CylinderIndices.push_back(index);  
            }
        }
    }

    for(int j = 0; j < sliceCount; j++)
    {
        const int nextSlice = 2 * ((j + 1) % sliceCount);

        CylinderIndices.push_back(2 * j + 1);
        CylinderIndices.push_back(2 * sliceCount + nextSlice + 1);
        CylinderIndices.push_back(2 * sliceCount + 2*j + 1);
    }

    return {CylinderVertex, CylinderIndices};
}
#pragma endregion CreateConeImplementation