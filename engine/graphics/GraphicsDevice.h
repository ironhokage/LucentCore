//
// Created by ababeitudoralexandru on 10/8/26.
//

#pragma once

#include "GLFW/glfw3.h"
#include "RefCntAutoPtr.hpp"
#include "RenderDevice.h"
#include "DeviceContext.h"
#include "SwapChain.h"
#include "NativeWindow.h"
#include "Shader.h"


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
        void Render();

        void OnResize(GLFWwindow* wnd, int w, int h);

        [[nodiscard]] Diligent::IEngineFactory* GetEngineFactory() const { return m_pDevice->GetEngineFactory(); }
        Diligent::IRenderDevice*  GetDevice() { return m_pDevice; }
        Diligent::IDeviceContext* GetContext() { return m_pImmediateContext; }
        Diligent::ISwapChain*     GetSwapChain() { return m_pSwapChain; }

        void Shutdown();

private:

        Diligent::RefCntAutoPtr<Diligent::IRenderDevice>  m_pDevice;
        Diligent::RefCntAutoPtr<Diligent::IDeviceContext> m_pImmediateContext;
        Diligent::RefCntAutoPtr<Diligent::ISwapChain>     m_pSwapChain;
        Diligent::RefCntAutoPtr<Diligent::IPipelineState> m_pPSO;
    };
}

