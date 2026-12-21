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

    struct InstanceData
    {
        glm::mat4 Matrix;
        float    TextureInd = 0;
    };


    /** Renders the textured cube scene using a GraphicsDevice. */
    class SceneRenderer
    {  
public:
        /** Creates a renderer associated with the given graphics device.
         * @param graphicsDevice Device used to create resources and issue rendering commands.
         */
        SceneRenderer(GraphicsDevice& graphicsDevice) : m_GraphicsDevice(graphicsDevice), m_Texture(graphicsDevice){};
        
        /** Creates the pipeline, buffers, and texture required for rendering.
         * @return True when initialization succeeds; false when an exception is caught.
         */
        bool InitializeRenderPipeline();
        /** @return The graphics device associated with this renderer. */
        GraphicsDevice& GetGraphicsDevice() { return m_GraphicsDevice; }
        MeshBuilder& GetMeshBuilder() { return m_MeshBuilder ; }
        IMesh& GetMesh() { return m_MeshBuilder; }
        /** Clears the framebuffer, draws the scene, and presents the swap chain. */
        void Render(float deltaTime);
        /** @return The shader source loader used by this renderer. */
        Shader& GetShader() { return m_Shader; }

        void SetProjMatrix(const glm::mat4& projMatrix) { m_ProjMatrix = projMatrix; }
        void SetViewMatrix(const glm::mat4& viewMatrix) { m_ViewMatrix = viewMatrix; }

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
        glm::mat4                                                 m_ProjMatrix{1.0f};
        glm::mat4                                                 m_ViewMatrix{1.0f};
        glm::mat4                                                 m_RotationMatrix{1.0f};
        glm::mat4                                                 m_WorldViewProjMatrix{1.0f};


        int                  m_GridSize   = 18;
        static constexpr int MaxGridSize  = 256;
        static constexpr int MaxInstances = MaxGridSize * MaxGridSize * MaxGridSize;
    };

}