#include "BasicMeshPrimitives.h"

LucentCore::Mesh::MeshData
LucentCore::BasicMeshPrimitives::CreateCube(glm::vec3 size)
{
  const float halfSizeX = size.x * 0.5f;
  const float halfSizeY = size.y * 0.5f;
  const float halfSizeZ = size.z * 0.5f;

  std::vector<LucentCore::Vertex> CubeVerts =
  {
    // Position                                                           Normal                                        TexCoord                  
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
LucentCore::Mesh::MeshData
LucentCore::BasicMeshPrimitives::CreateSphere(float radius, Diligent::Uint32 sliceCount, Diligent::Uint32 stackCount) {
  return {};
}
LucentCore::Mesh::MeshData
LucentCore::BasicMeshPrimitives::CreateCylinder(float bottomRadius, float topRadius, float height, Diligent::Uint32 sliceCount, Diligent::Uint32 stackCount) {
  return {};
}
LucentCore::Mesh::MeshData
LucentCore::BasicMeshPrimitives::CreateCone(float radius, float height, Diligent::Uint32 sliceCount, Diligent::Uint32 stackCount) {
  return {};
}
LucentCore::Mesh::MeshData
LucentCore::BasicMeshPrimitives::CreatePlane(Diligent::Uint32 widthSegments, Diligent::Uint32 depthSegments) {

  const float halfW = widthSegments * 0.5f;
  const float halfD = depthSegments * 0.5f;

  std::vector<LucentCore::Vertex> PlaneVerts =
  {
     // Position                                            Normal                                        TexCoord                  
    {glm::vec3{-halfW, -halfD, 0.0f}, glm::vec3{0.0f, 0.0f, -1.0f}, glm::vec2{0.0f, 0.0f}},
    {glm::vec3{-halfW, halfD, 0.0f}, glm::vec3{0.0f, 0.0f, -1.0f}, glm::vec2{0.0f, 1.0f}},
    {glm::vec3{halfW, halfD, 0.0f}, glm::vec3{0.0f, 0.0f, -1.0f}, glm::vec2{1.0f, 1.0f}},
    {glm::vec3{halfW, -halfD, 0.0f}, glm::vec3{0.0f, 0.0f, -1.0f}, glm::vec2{1.0f, 0.0f}},

    {glm::vec3{-halfW, -halfD, 0.0f}, glm::vec3{0.0f, 0.0f, 1.0f}, glm::vec2{0.0f, 0.0f}},
    {glm::vec3{-halfW, halfD, 0.0f}, glm::vec3{0.0f, 0.0f, 1.0f}, glm::vec2{0.0f, 1.0f}},
  };

  std::vector<Diligent::Uint32> Indices =
  {
    2,0,1, 2,3,0,
    8,10,9, 8,11,10
  };

  return {PlaneVerts, Indices};
}
LucentCore::Mesh::MeshData
LucentCore::BasicMeshPrimitives::CreateTorus(float majorRadius, float minorRadius, Diligent::Uint32 majorSegments, Diligent::Uint32 minorSegments) {
  return {};
}
LucentCore::Mesh::MeshData
LucentCore::BasicMeshPrimitives::CreateCapsule(float radius, float cylinderHeight, Diligent::Uint32 sliceCount, Diligent::Uint32 hemisphereRings) {
  return {};
}