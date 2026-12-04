#include "BasicMeshPrimitives.h"

LucentCore::MeshData
LucentCore::BasicMeshPrimitives::CreateCube(glm::vec3 size)
{
  const float halfSizeX = size.x * 0.5f;
  const float halfSizeY = size.y * 0.5f;
  const float halfSizeZ = size.z * 0.5f;

  std::vector<LucentCore::Vertex> CubeVerts =
  {
    // Position                                     Normal                        TexCoord                  
    {glm::vec3{-halfSizeX, -halfSizeY, -halfSizeZ}, glm::vec3{0.0f, 0.0f, -1.0f}, glm::vec2{0.0f, 0.0f}},
    {glm::vec3{-halfSizeX, halfSizeY, -halfSizeZ}, glm::vec3{0.0f, 0.0f, -1.0f}, glm::vec2{0.0f, 1.0f}},
    {glm::vec3{halfSizeX, halfSizeY, -halfSizeZ}, glm::vec3{0.0f, 0.0f, -1.0f}, glm::vec2{1.0f, 1.0f}},
    {glm::vec3{halfSizeX, -halfSizeY, -halfSizeZ}, glm::vec3{0.0f, 0.0f, -1.0f}, glm::vec2{1.0f, 0.0f}},

    {glm::vec3{-halfSizeX, -halfSizeY, halfSizeZ}, glm::vec3{0.0f, 0.0f, 1.0f}, glm::vec2{0.0f, 0.0f}},
    {glm::vec3{-halfSizeX, halfSizeY, halfSizeZ}, glm::vec3{0.0f, 0.0f, 1.0f}, glm::vec2{0.0f, 1.0f}},
    {glm::vec3{halfSizeX, halfSizeY, halfSizeZ}, glm::vec3{0.0f, 0.0f, 1.0f}, glm::vec2{1.0f, 1.0f}},
    {glm::vec3{halfSizeX, -halfSizeY, halfSizeZ}, glm::vec3{0.0f, 0.0f, 1.0f}, glm::vec2{1.0f, 0.0f}},

    {glm::vec3{-halfSizeX, -halfSizeY, -halfSizeZ}, glm::vec3{0.0f, -1.0f, 0.0f}, glm::vec2{0.0f, 0.0f}},
    {glm::vec3{halfSizeX, -halfSizeY, -halfSizeZ}, glm::vec3{0.0f, -1.0f, 0.0f}, glm::vec2{1.0f, 0.0f}},
    {glm::vec3{-halfSizeX, -halfSizeY, halfSizeZ}, glm::vec3{0.0f, -1.0f, 0.0f}, glm::vec2{0.0f, 1.0f}},
    {glm::vec3{halfSizeX, -halfSizeY, halfSizeZ}, glm::vec3{0.0f, -1.0f, 0.0f}, glm::vec2{1.0f, 1.0f}},

    {glm::vec3{-halfSizeX, -halfSizeY, -halfSizeZ}, glm::vec3{-1.0f, 0.0f, 0.0f}, glm::vec2{0.0f, 0.0f}},
    {glm::vec3{-halfSizeX, halfSizeY, -halfSizeZ}, glm::vec3{-1.0f, 0.0f, 0.0f}, glm::vec2{0.0f, 1.0f}},
    {glm::vec3{-halfSizeX, -halfSizeY, halfSizeZ}, glm::vec3{-1.0f, 0.0f, 0.0f}, glm::vec2{1.0f, 0.0f}},
    {glm::vec3{-halfSizeX, halfSizeY, halfSizeZ}, glm::vec3{-1.0f, 0.0f, 0.0f}, glm::vec2{1.0f, 1.0f}},

    {glm::vec3{-halfSizeX, halfSizeY, -halfSizeZ}, glm::vec3{0.0f, 1.0f, 0.0f}, glm::vec2{0.0f, 0.0f}},
    {glm::vec3{halfSizeX, halfSizeY, -halfSizeZ}, glm::vec3{0.0f, 1.0f, 0.0f}, glm::vec2{1.0f, 0.0f}},
    {glm::vec3{-halfSizeX, halfSizeY, halfSizeZ}, glm::vec3{0.0f, 1.0f, 0.0f}, glm::vec2{0.0f, 1.0f}},
    {glm::vec3{halfSizeX, halfSizeY, halfSizeZ}, glm::vec3{0.0f, 1.0f, 0.0f}, glm::vec2{1.0f, 1.0f}},

    {glm::vec3{halfSizeX, halfSizeY, -halfSizeZ}, glm::vec3{1.0f, 0.0f, 0.0f}, glm::vec2{0.0f, 0.0f}},
    {glm::vec3{halfSizeX, -halfSizeY, -halfSizeZ}, glm::vec3{1.0f, 0.0f, 0.0f}, glm::vec2{0.0f, 1.0f}},
    {glm::vec3{halfSizeX, halfSizeY, halfSizeZ}, glm::vec3{1.0f, 0.0f, 0.0f}, glm::vec2{1.0f, 0.0f}},
    {glm::vec3{halfSizeX, -halfSizeY, halfSizeZ}, glm::vec3{1.0f, 0.0f, 0.0f}, glm::vec2{1.0f, 1.0f}},
  };

  std::vector<Diligent::Uint32> Indices =
  {
    2,0,1, 2,3,0,
    4,6,5, 4,7,6,
    8,11,10, 8,9,11,
    13,12,14, 13,14,15,
    16,18,17, 18,19,17,
    21,22,23, 21,20,22
  };

  return {CubeVerts, Indices};
}
LucentCore::MeshData
LucentCore::BasicMeshPrimitives::CreateSphere(float radius, Diligent::Uint32 sliceCount, Diligent::Uint32 stackCount) {
  return {};
}
LucentCore::MeshData
LucentCore::BasicMeshPrimitives::CreateCylinder(float bottomRadius, float topRadius, float height, Diligent::Uint32 sliceCount, Diligent::Uint32 stackCount) {
  return {};
}
LucentCore::MeshData
LucentCore::BasicMeshPrimitives::CreateCone(float radius, float height, Diligent::Uint32 sliceCount, Diligent::Uint32 stackCount) {
  return {};
}

LucentCore::MeshData
LucentCore::BasicMeshPrimitives::CreatePlane(
    Diligent::Uint32 widthSegments,
    Diligent::Uint32 depthSegments)
{
    const float halfW = widthSegments * 0.5f;
    const float halfD = depthSegments * 0.5f;

    std::vector<LucentCore::Vertex> PlaneVerts;

    for (Diligent::Uint32 i = 0; i <= widthSegments; i++)
    {
        for (Diligent::Uint32 j = 0; j <= depthSegments; j++)
        {
            const float NormalU =
                static_cast<float>(i) / widthSegments;

            const float NormalV =
                static_cast<float>(j) / depthSegments;

            const float XPos = -halfW + (NormalU * widthSegments);
            const float YPos = -halfD + (NormalV * depthSegments);

            PlaneVerts.push_back({
                glm::vec3{XPos, YPos, 0.0f},
                glm::vec3{0.0f, 0.0f, -1.0f},
                glm::vec2{NormalU, NormalV}
            });
        }
    }

    std::vector<Diligent::Uint32> PlaneIndices;

    const Diligent::Uint32 stride = depthSegments + 1;

    for (Diligent::Uint32 i = 0; i < widthSegments; i++)
    {
        for (Diligent::Uint32 j = 0; j < depthSegments; j++)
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

LucentCore::MeshData
LucentCore::BasicMeshPrimitives::CreateTorus(float majorRadius, float minorRadius, Diligent::Uint32 majorSegments, Diligent::Uint32 minorSegments) {
  return {};
}
LucentCore::MeshData
LucentCore::BasicMeshPrimitives::CreateCapsule(float radius, float cylinderHeight, Diligent::Uint32 sliceCount, Diligent::Uint32 hemisphereRings) {
  return {};
}