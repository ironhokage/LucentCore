#pragma once

#include "GraphicsDevice.h"
#include "BasicMeshPrimitives.h"

namespace LucentCore
{
    /**
     * @brief Represents reusable GPU vertex and index buffer data for a mesh.
     *
     * A Mesh stores immutable Diligent buffers uploaded from
     * BasicMeshPrimitives::PrimitivesData. The same class can represent a
     * cube, cylinder, sphere, or other generated primitive; only the supplied
     * vertex and index data changes.
     */
    class Mesh
    {
public:
        /** @brief Creates an empty mesh object. */
        Mesh() = default;

        /**
         * @brief Uploads primitive data to GPU vertex and index buffers.
         * @param graphicsDevice Device used to create the GPU buffers.
         * @param meshData CPU-side vertices and indices describing the mesh.
         * @return True when initialization succeeds; false on failure.
         *
         * @details This function creates the vertex buffer and index buffer,
         * and stores the number of indices for use by draw calls.
         */
        bool InitializeMesh(GraphicsDevice& graphicsDevice,
                            const BasicMeshPrimitives::PrimitivesData& meshData);

        /** @return Pointer to the GPU vertex buffer, or null before initialization. */
        Diligent::IBuffer* GetVertexBuffer() const { return m_MeshVertexBuffer; }

        /** @return Pointer to the GPU index buffer, or null before initialization. */
        Diligent::IBuffer* GetIndexBuffer() const { return m_MeshIndexBuffer; }

        /** @return Number of indices in the mesh index buffer. */
        Diligent::Uint32 GetIndexCount() const { return m_IndicesCount; }

private:
        /** @brief Creates and uploads the mesh vertex buffer. */
        void CreateVertexBuffer(GraphicsDevice& graphicsDevice,
                                const BasicMeshPrimitives::PrimitivesData& meshData);

        /** @brief Creates and uploads the mesh index buffer. */
        void CreateIndexBuffer(GraphicsDevice& graphicsDevice,
                               const BasicMeshPrimitives::PrimitivesData& meshData);

        Diligent::RefCntAutoPtr<Diligent::IBuffer> m_MeshVertexBuffer;
        Diligent::RefCntAutoPtr<Diligent::IBuffer> m_MeshIndexBuffer;
        Diligent::Uint32 m_IndicesCount = 0;
    };
}