//
// Created by ababeitudoralexandru on 10/8/26.
//

#pragma once

#include "GLFW/glfw3.h"
#include "glm/glm.hpp"
#include "RefCntAutoPtr.hpp"
#include "RenderDevice.h"
#include "DeviceContext.h"
#include "EngineFactory.h"
#include "SwapChain.h"
#include "NativeWindow.h"
#include "Shader.h"
#include "Camera.h"

namespace LucentCore
{
    class GraphicsDevice
    {
public:

        GraphicsDevice();
        virtual ~GraphicsDevice();

        Shader shader;
        
        bool InitRenderDevice(Diligent::RENDER_DEVICE_TYPE DevType, Diligent::NativeWindow& Window, Diligent::SwapChainDesc& SCDesc);
        void InitializeRenderPipeline();
        bool InitializeCamera();
        Camera& GetCamera() { return m_Camera; }
        void Render();

        void OnResize(GLFWwindow* wnd, int w, int h);

        [[nodiscard]] Diligent::IEngineFactory* GetEngineFactory() const { return m_pDevice->GetEngineFactory(); }
        Diligent::IRenderDevice*  GetDevice() { return m_pDevice; }
        Diligent::IDeviceContext* GetContext() { return m_pImmediateContext; }
        Diligent::ISwapChain*     GetSwapChain() { return m_pSwapChain; }
        const float& GetAspectRatio()  const { return m_AspectRatio;  }

        void Shutdown();
        void UpdateWorldViewProjMatrix(Diligent::Uint32 width, Diligent::Uint32 height, 
                float rotationRadians);

public:
        Diligent::RefCntAutoPtr<Diligent::IRenderDevice>          m_pDevice;
        Diligent::RefCntAutoPtr<Diligent::IDeviceContext>         m_pImmediateContext;
        Diligent::RefCntAutoPtr<Diligent::ISwapChain>             m_pSwapChain;

private:

        void CreatePipelineState();
        void CreateVertexBuffer();
        void CreateIndexBuffer();

        Diligent::RefCntAutoPtr<Diligent::IPipelineState>         m_pPSO;
        Diligent::RefCntAutoPtr<Diligent::IShaderResourceBinding> m_pSRB;

        Diligent::IEngineFactory* m_pEngineFactory = nullptr;
        bool m_ConvertPSOutputToGamma = false;

        Diligent::RefCntAutoPtr<Diligent::IBuffer>                m_CubeVertexBuffer;
        Diligent::RefCntAutoPtr<Diligent::IBuffer>                m_CubeIndexBuffer;
        Diligent::RefCntAutoPtr<Diligent::IBuffer>                m_VSConstants;
        glm::mat4                                                 m_WorldViewProjMatrix{1.0f};
        float                                                     m_AspectRatio = 0.0f;
        Camera m_Camera;
    };
}
