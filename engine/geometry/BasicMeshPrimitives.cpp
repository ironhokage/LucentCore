#include "BasicMeshPrimitives.h"
#include "BasicTypes.h"

LucentCore::MeshData
LucentCore::BasicMeshPrimitives::CreateCube(Diligent::Uint32 widthSegments, Diligent::Uint32 depthSegments, Diligent::Uint32 heightSegments, Diligent::Uint32 numSubdivisions)
{
  const Diligent::Uint32 NumFaceVertices = (numSubdivisions + 1) * (numSubdivisions + 1);
  const Diligent::Uint32 NumFaceTriangles = numSubdivisions * numSubdivisions * 2;
  const Diligent::Uint32 NumFaceIndices   = NumFaceTriangles * 3;
  const std::size_t VertexSize = sizeof(LucentCore::Vertex);
  const Diligent::Uint32 NumFaces         = 6;
  const Diligent::Uint32 VertexDataSize   = NumFaceVertices * NumFaces * VertexSize;
  const Diligent::Uint32 IndexDataSize    = NumFaceIndices * NumFaces * sizeof(Diligent::Uint32);

  std::vector<LucentCore::Vertex> CubeVerts;



  std::vector<Diligent::Uint32> CubeIndices;

  return {CubeVerts, CubeIndices};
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