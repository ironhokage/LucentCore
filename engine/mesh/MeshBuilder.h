#pragma once

#include "GraphicsDevice.h"
#include "IMesh.h"
#include "MeshData.h"

namespace LucentCore
{
    /**
     * @brief Represents reusable GPU vertex and index buffer data for a mesh.
     *
    * MeshBuilder stores immutable Diligent buffers uploaded from MeshData.
    * The data may come from a primitive generator, model importer, or other
    * source that provides the expected vertex layout.
     */
    class MeshBuilder : public IMesh
    {
public:
        /** @brief Creates an empty mesh object. */
        MeshBuilder() = default;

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
                            const MeshData& meshData);

        /** @return Pointer to the GPU vertex buffer, or null before initialization. */
        Diligent::IBuffer* GetVertexBuffer() const override { return m_MeshVertexBuffer; }

        /** @return Pointer to the GPU index buffer, or null before initialization. */
        Diligent::IBuffer* GetIndexBuffer() const override { return m_MeshIndexBuffer; }

        /** @return Number of indices in the mesh index buffer. */
        Diligent::Uint32 GetIndexCount() const override { return m_IndicesCount; }

private:
        /** @brief Creates and uploads the mesh vertex buffer. */
        void CreateVertexBuffer(GraphicsDevice& graphicsDevice,
                                const MeshData& meshData);

        /** @brief Creates and uploads the mesh index buffer. */
        void CreateIndexBuffer(GraphicsDevice& graphicsDevice,
                               const MeshData& meshData);

        Diligent::RefCntAutoPtr<Diligent::IBuffer> m_MeshVertexBuffer;
        Diligent::RefCntAutoPtr<Diligent::IBuffer> m_MeshIndexBuffer;
        Diligent::Uint32 m_IndicesCount = 0;
    };
}