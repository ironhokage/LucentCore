#pragma once
#include "glm/glm.hpp"
#include <glm/gtc/constants.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "RefCntAutoPtr.hpp"
#include "DeviceContext.h"
#include "Shader.h"
#include "GraphicsDevice.h"
#include "Texture.h" 

namespace LucentCore 
{
    class SceneRenderer
    {  
public:
        SceneRenderer(GraphicsDevice& graphicsDevice) : m_GraphicsDevice(graphicsDevice), m_Texture(graphicsDevice) {};

        void UpdateWorldViewProjMatrix(
        Diligent::Uint32 width, Diligent::Uint32 height, glm::mat4 projMatrix, glm::mat4 viewMatrix, float rotationRadians);
        
        bool InitializeRenderPipeline();
        Shader& GetShader() { return m_Shader; }
        GraphicsDevice& GetGraphicsDevice() { return m_GraphicsDevice; }
        float GetAspectRatio() { return aspectRatio; }
        void Render();

private:

        Shader m_Shader;
        Texture m_Texture;
        GraphicsDevice& m_GraphicsDevice;

        void CreatePipelineState();
        void CreateVertexBuffer();
        void CreateIndexBuffer();

        Diligent::RefCntAutoPtr<Diligent::IPipelineState>         m_pPSO;
        Diligent::RefCntAutoPtr<Diligent::IShaderResourceBinding> m_pSRB;

        Diligent::RefCntAutoPtr<Diligent::IBuffer>                m_CubeVertexBuffer;
        Diligent::RefCntAutoPtr<Diligent::IBuffer>                m_CubeIndexBuffer;
        Diligent::RefCntAutoPtr<Diligent::IBuffer>                m_VSConstants;
        glm::mat4                                                 m_WorldViewProjMatrix{1.0f};

        bool m_ConvertPSOutputToGamma = false;
        float aspectRatio;
    };

}