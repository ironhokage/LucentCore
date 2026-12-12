#pragma once
#include <glm/mat4x4.hpp>
#include <glm/gtc/constants.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "RefCntAutoPtr.hpp"
#include "GraphicsDevice.h"
#include "Texture.h" 
#include "IMesh.h"
#include "MeshBuilder.h"
#include "Shader.h"

namespace LucentCore 
{
    struct VSConstants
    {
        glm::mat4 ViewProj;
        glm::mat4 Rotation;
    };

    /** Renders the textured cube scene using a GraphicsDevice. */
    class SceneRenderer
    {  
public:
        /** Creates a renderer associated with the given graphics device.
         * @param graphicsDevice Device used to create resources and issue rendering commands.
         */
        SceneRenderer(GraphicsDevice& graphicsDevice) : m_GraphicsDevice(graphicsDevice), m_Texture(graphicsDevice){};

        /** Recomputes the cube's world-view-projection matrix and current aspect ratio.
         * Does nothing when either framebuffer dimension is zero.
         * @param width Framebuffer width in pixels.
         * @param height Framebuffer height in pixels.
         * @param projMatrix Camera projection matrix.
         * @param viewMatrix Camera view matrix.
         * @param rotationRadians Rotation applied to the cube, in radians.
         */
        void UpdateWorldViewProjMatrix(
        Diligent::Uint32 width, Diligent::Uint32 height, glm::mat4 projMatrix, glm::mat4 viewMatrix, float rotationRadians);
        
        /** Creates the pipeline, buffers, and texture required for rendering.
         * @return True when initialization succeeds; false when an exception is caught.
         */
        bool InitializeRenderPipeline();
        /** @return The graphics device associated with this renderer. */
        GraphicsDevice& GetGraphicsDevice() { return m_GraphicsDevice; }
        MeshBuilder& GetMeshBuilder() { return m_MeshBuilder ; }
        IMesh& GetMesh() { return m_MeshBuilder; }
        /** @return The most recently computed framebuffer width-to-height ratio. */
        float GetAspectRatio() { return aspectRatio; }
        /** Clears the framebuffer, draws the scene, and presents the swap chain. */
        void Render();

        /** @return The shader source loader used by this renderer. */
        Shader& GetShader() { return m_Shader; }

        VSConstants Constants;

private:

        Texture m_Texture;
        MeshBuilder m_MeshBuilder;
        GraphicsDevice& m_GraphicsDevice;
        Shader m_Shader;

        void CreatePipelineState();
        void CreateInstanceBuffer();
        void PopulateInstanceBuffer();

        Diligent::RefCntAutoPtr<Diligent::IPipelineState>         m_pPSO;
        Diligent::RefCntAutoPtr<Diligent::IShaderResourceBinding> m_pSRB;

        Diligent::RefCntAutoPtr<Diligent::IBuffer>                m_VSConstants;
        Diligent::RefCntAutoPtr<Diligent::IBuffer>                m_InstanceBuffer;
        glm::mat4                                                 m_WorldViewProjMatrix{1.0f};

        float aspectRatio;

        int                  m_GridSize   = 16;
        static constexpr int MaxGridSize  = 256;
        static constexpr int MaxInstances = MaxGridSize * MaxGridSize * MaxGridSize;
    };

}