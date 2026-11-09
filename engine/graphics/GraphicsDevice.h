//
// Created by ababeitudoralexandru on 10/8/26.
//

#pragma once

#include "RefCntAutoPtr.hpp"
#include "RenderDevice.h"
#include "DeviceContext.h"
#include "EngineFactory.h"
#include "SwapChain.h"
#include "NativeWindow.h"

namespace LucentCore
{
    class GraphicsDevice
    {
public:

        GraphicsDevice();
        virtual ~GraphicsDevice();
        
        bool InitRenderDevice(Diligent::RENDER_DEVICE_TYPE DevType, Diligent::NativeWindow& Window, Diligent::SwapChainDesc& SCDesc);
        
        void OnResize(int w, int h);

        [[nodiscard]] Diligent::IEngineFactory* GetEngineFactory() const { return m_pEngineFactory; }
        Diligent::IRenderDevice*  GetDevice() { return m_pDevice; }
        Diligent::IDeviceContext* GetContext() { return m_pImmediateContext; }
        Diligent::ISwapChain*     GetSwapChain() { return m_pSwapChain; }

        void Shutdown();

private:
        Diligent::RefCntAutoPtr<Diligent::IRenderDevice>          m_pDevice;
        Diligent::RefCntAutoPtr<Diligent::IDeviceContext>         m_pImmediateContext;
        Diligent::RefCntAutoPtr<Diligent::ISwapChain>             m_pSwapChain;
        Diligent::IEngineFactory*                                 m_pEngineFactory = nullptr;
    };
}
