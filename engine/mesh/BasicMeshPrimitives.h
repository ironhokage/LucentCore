#pragma once

#include <vector>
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

    class BasicMeshPrimitives
    {
    public:
        struct PrimitivesData
        {
            std::vector<Vertex> Vertices;
            std::vector<Diligent::Uint32> Indices;
        };

        // Cube: size is the full length of each side.
        static PrimitivesData CreateCube(glm::vec3 size = {1.0f, 1.0f, 1.0f});

        // UV sphere: slices go around; stacks go from pole to pole.
        static PrimitivesData CreateSphere(
            float radius = 0.5f,
            Diligent::Uint32 sliceCount = 24,
            Diligent::Uint32 stackCount = 16);

        // Cylinder: separate bottom and top radii allow tapered cylinders.
        static PrimitivesData CreateCylinder(
            float bottomRadius = 0.5f,
            float topRadius = 0.5f,
            float height = 1.0f,
            Diligent::Uint32 sliceCount = 24,
            Diligent::Uint32 stackCount = 1);

        // Cone: circular base and a tip.
        static PrimitivesData CreateCone(
            float radius = 0.5f,
            float height = 1.0f,
            Diligent::Uint32 sliceCount = 24,
            Diligent::Uint32 stackCount = 1);

        // Plane: lies in the XZ plane, centered at the origin.
        static PrimitivesData CreatePlane(
            float width = 1.0f,
            float depth = 1.0f,
            Diligent::Uint32 widthSegments = 1,
            Diligent::Uint32 depthSegments = 1);

        // Torus: majorRadius is the distance from the center to the tube center.
        // minorRadius is the radius of the tube itself.
        static PrimitivesData CreateTorus(
            float majorRadius = 0.5f,
            float minorRadius = 0.15f,
            Diligent::Uint32 majorSegments = 24,
            Diligent::Uint32 minorSegments = 12);

        // Capsule: a cylinder with hemispherical ends.
        static PrimitivesData CreateCapsule(
            float radius = 0.5f,
            float cylinderHeight = 1.0f,
            Diligent::Uint32 sliceCount = 24,
            Diligent::Uint32 hemisphereRings = 8);
    };
}