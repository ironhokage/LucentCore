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

        struct CreatePSOInfo
        {
            Diligent::IRenderDevice*                   pDevice                = nullptr;
            Diligent::TEXTURE_FORMAT                   RTVFormat              = Diligent::TEX_FORMAT_UNKNOWN;
            Diligent::TEXTURE_FORMAT                   DSVFormat              = Diligent::TEX_FORMAT_UNKNOWN;
            Diligent::IShaderSourceInputStreamFactory* pShaderSourceFactory   = nullptr;
            const char*                                VSFilePath             = nullptr;
            const char*                                PSFilePath             = nullptr;
            Diligent::LayoutElement*                   ExtraLayoutElements    = nullptr;
            Diligent::Uint32                           NumExtraLayoutElements = 0;
            Diligent::Uint8                            SampleCount            = 1;
        };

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

        CreatePSOInfo& GetCreatePSOInfo() { return m_CreatePSOInfo; }

        Diligent::RefCntAutoPtr<Diligent::IPipelineState> CreatePipelineState(GraphicsDevice& graphicsDevice, const CreatePSOInfo& CreateInfo);

private:
        /** @brief Creates and uploads the mesh vertex buffer. */
        void CreateVertexBuffer(GraphicsDevice& graphicsDevice,
                                const MeshData& meshData);

        /** @brief Creates and uploads the mesh index buffer. */
        void CreateIndexBuffer(GraphicsDevice& graphicsDevice,
                               const MeshData& meshData);
                               
        Diligent::RefCntAutoPtr<Diligent::IBuffer> m_MeshVertexBuffer;
        Diligent::RefCntAutoPtr<Diligent::IBuffer> m_MeshIndexBuffer;
        CreatePSOInfo m_CreatePSOInfo;
        Diligent::Uint32 m_IndicesCount = 0;
        bool m_ConvertPSOutputToGamma = false;
    };
}