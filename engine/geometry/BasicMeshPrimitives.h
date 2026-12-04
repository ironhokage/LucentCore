#pragma once

#include "MeshData.h"
#include <glm/glm.hpp>
#include "BasicTypes.h" // Diligent::Uint32

namespace LucentCore
{

    class BasicMeshPrimitives
    {
    public:

        // Cube: size is the full length of each side.
        static MeshData CreateCube(
            Diligent::Uint32 widthSegments,
            Diligent::Uint32 depthSegments,
            Diligent::Uint32 heightSegments,
            Diligent::Uint32 numSubdivisions
        );

        // UV sphere: slices go around; stacks go from pole to pole.
        static MeshData CreateSphere(
            float radius = 0.5f,
            Diligent::Uint32 sliceCount = 24,
            Diligent::Uint32 stackCount = 16);

        // Cylinder: separate bottom and top radii allow tapered cylinders.
        static MeshData CreateCylinder(
            float bottomRadius = 0.5f,
            float topRadius = 0.5f,
            float height = 1.0f,
            Diligent::Uint32 sliceCount = 24,
            Diligent::Uint32 stackCount = 1);

        // Cone: circular base and a tip.
        static MeshData CreateCone(
            float radius = 0.5f,
            float height = 1.0f,
            Diligent::Uint32 sliceCount = 24,
            Diligent::Uint32 stackCount = 1);

        // Plane: lies in the XZ plane, centered at the origin.
        static MeshData CreatePlane(
            Diligent::Uint32 widthSegments = 1,
            Diligent::Uint32 depthSegments = 1);

        // Torus: majorRadius is the distance from the center to the tube center.
        // minorRadius is the radius of the tube itself.
        static MeshData CreateTorus(
            float majorRadius = 0.5f,
            float minorRadius = 0.15f,
            Diligent::Uint32 majorSegments = 24,
            Diligent::Uint32 minorSegments = 12);

        // Capsule: a cylinder with hemispherical ends.
        static MeshData CreateCapsule(
            float radius = 0.5f,
            float cylinderHeight = 1.0f,
            Diligent::Uint32 sliceCount = 24,
            Diligent::Uint32 hemisphereRings = 8);
    };
}