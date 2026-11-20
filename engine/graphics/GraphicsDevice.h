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
    /** Owns the Diligent render device, immediate context, and swap chain. */
    class GraphicsDevice
    {
public:

        GraphicsDevice();
        virtual ~GraphicsDevice();
        
        /** Creates the render device, context, and swap chain for a backend.
         * @param DevType Graphics backend to initialize.
         * @param Window Native window handle for the selected platform.
         * @param SCDesc Swap-chain configuration.
         * @return True when a supported backend is initialized.
         */
        bool InitRenderDevice(Diligent::RENDER_DEVICE_TYPE DevType, Diligent::NativeWindow& Window, Diligent::SwapChainDesc& SCDesc);
        
        /** Resizes the swap chain when both dimensions are positive. */
        void OnResize(int w, int h);

        /** @return The stored engine factory pointer, or null if none is set. */
        [[nodiscard]] Diligent::IEngineFactory* GetEngineFactory() const { return m_pEngineFactory; }
        /** @return The Diligent render device. */
        Diligent::IRenderDevice*  GetDevice() { return m_pDevice; }
        /** @return The immediate rendering context. */
        Diligent::IDeviceContext* GetContext() { return m_pImmediateContext; }
        /** @return The active swap chain. */
        Diligent::ISwapChain*     GetSwapChain() { return m_pSwapChain; }

        /** Flushes pending context work and releases graphics resources. */
        void Shutdown();

private:
        Diligent::RefCntAutoPtr<Diligent::IRenderDevice>          m_pDevice;
        Diligent::RefCntAutoPtr<Diligent::IDeviceContext>         m_pImmediateContext;
        Diligent::RefCntAutoPtr<Diligent::ISwapChain>             m_pSwapChain;
        Diligent::IEngineFactory*                                 m_pEngineFactory = nullptr;
    };
}
