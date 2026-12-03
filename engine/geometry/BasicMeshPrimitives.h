#pragma once

#include "Mesh.h"
#include <glm/glm.hpp>
#include "BasicTypes.h" // Diligent::Uint32

namespace LucentCore
{

    class BasicMeshPrimitives
    {
    public:

        // Cube: size is the full length of each side.
        static Mesh::MeshData CreateCube(glm::vec3 size = {1.0f, 1.0f, 1.0f});

        // UV sphere: slices go around; stacks go from pole to pole.
        static Mesh::MeshData CreateSphere(
            float radius = 0.5f,
            Diligent::Uint32 sliceCount = 24,
            Diligent::Uint32 stackCount = 16);

        // Cylinder: separate bottom and top radii allow tapered cylinders.
        static Mesh::MeshData CreateCylinder(
            float bottomRadius = 0.5f,
            float topRadius = 0.5f,
            float height = 1.0f,
            Diligent::Uint32 sliceCount = 24,
            Diligent::Uint32 stackCount = 1);

        // Cone: circular base and a tip.
        static Mesh::MeshData CreateCone(
            float radius = 0.5f,
            float height = 1.0f,
            Diligent::Uint32 sliceCount = 24,
            Diligent::Uint32 stackCount = 1);

        // Plane: lies in the XZ plane, centered at the origin.
        static Mesh::MeshData CreatePlane(
            Diligent::Uint32 widthSegments = 1,
            Diligent::Uint32 depthSegments = 1);

        // Torus: majorRadius is the distance from the center to the tube center.
        // minorRadius is the radius of the tube itself.
        static Mesh::MeshData CreateTorus(
            float majorRadius = 0.5f,
            float minorRadius = 0.15f,
            Diligent::Uint32 majorSegments = 24,
            Diligent::Uint32 minorSegments = 12);

        // Capsule: a cylinder with hemispherical ends.
        static Mesh::MeshData CreateCapsule(
            float radius = 0.5f,
            float cylinderHeight = 1.0f,
            Diligent::Uint32 sliceCount = 24,
            Diligent::Uint32 hemisphereRings = 8);
    };
}