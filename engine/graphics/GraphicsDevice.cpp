//
// Created by ababeitudoralexandru on 10/8/26.
//

#if D3D12_SUPPORTED
#    include "Graphics/GraphicsEngineD3D12/interface/EngineFactoryD3D12.h"
#endif
#if METAL_SUPPORTED
#    include "Graphics/GraphicsEngineMetal/interface/EngineFactoryMtl.h"
#endif
#if VULKAN_SUPPORTED
#    include "Graphics/GraphicsEngineVulkan/interface/EngineFactoryVk.h"
#endif

#include "GraphicsDevice.h"

    LucentCore::GraphicsDevice::GraphicsDevice() = default;

    LucentCore::GraphicsDevice::~GraphicsDevice() {}

    bool LucentCore::GraphicsDevice::InitRenderDevice(
        Diligent::RENDER_DEVICE_TYPE DevType, Diligent::NativeWindow &Window,
        Diligent::SwapChainDesc &SCDesc) {
 
        switch (DevType)
        {
#if D3D12_SUPPORTED
            case Diligent::RENDER_DEVICE_TYPE_D3D12:
            {
                // Load the dll and get the factory
                Diligent::IEngineFactoryD3D12* pFactoryD3D12 = Diligent::LoadAndGetEngineFactoryD3D12();

                Diligent::EngineD3D12CreateInfo EngineCI;
                pFactoryD3D12->CreateDeviceAndContextsD3D12(EngineCI, &m_pDevice, &m_pImmediateContext);
                pFactoryD3D12->CreateSwapChainD3D12(m_pDevice, m_pImmediateContext, SCDesc, Diligent::FullScreenModeDesc{}, Window, &m_pSwapChain);
            }
            break;
#endif


#if VULKAN_SUPPORTED
            case Diligent::RENDER_DEVICE_TYPE_VULKAN:
            {
                Diligent::IEngineFactoryVk* pFactoryVK = Diligent::LoadAndGetEngineFactoryVk();

                Diligent::EngineVkCreateInfo EngineCI;
                pFactoryVK -> CreateDeviceAndContextsVk(EngineCI, &m_pDevice, &m_pImmediateContext);
                pFactoryVK -> CreateSwapChainVk(m_pDevice, m_pImmediateContext, SCDesc, Window, &m_pSwapChain);
                break;
            }

#endif

#if METAL_SUPPORTED
            case Diligent::RENDER_DEVICE_TYPE_METAL:
            {
                Diligent::IEngineFactoryMtl* pFactoryMTL = Diligent::GetEngineFactoryMtl();

                Diligent::EngineMtlCreateInfo EngineCI;
                pFactoryMTL->CreateDeviceAndContextsMtl(EngineCI, &m_pDevice, &m_pImmediateContext);
                pFactoryMTL->CreateSwapChainMtl(m_pDevice, m_pImmediateContext, SCDesc, Window, &m_pSwapChain);
                break;
            }
#endif

            default:
                std::cerr << "Unknown/unsupported device type";
                return false;
                break;
        }

        return true;
}

    void LucentCore::GraphicsDevice::Render() {

        Diligent::ITextureView* pRTV = m_pSwapChain->GetCurrentBackBufferRTV();
        m_pImmediateContext->SetRenderTargets(1, &pRTV, nullptr, Diligent::RESOURCE_STATE_TRANSITION_MODE_TRANSITION);

        constexpr float ClearColor[4] = { 0.1f, 0.4f, 0.8f, 1.0f };
        m_pImmediateContext->ClearRenderTarget(pRTV, ClearColor, Diligent::RESOURCE_STATE_TRANSITION_MODE_VERIFY);

        m_pImmediateContext->Flush();
        m_pSwapChain->Present();
    }
    void LucentCore::GraphicsDevice::OnResize(GLFWwindow *wnd, int w, int h) {
      if (m_pSwapChain != nullptr)
        m_pSwapChain->Resize(static_cast<Diligent::Uint32>(w), static_cast<Diligent::Uint32>(h));
    }
    void LucentCore::GraphicsDevice::Shutdown() {
        if (m_pImmediateContext){
            m_pImmediateContext->Flush();
        }
        m_pSwapChain.Release();
        m_pImmediateContext.Release();
        m_pDevice.Release();
    }
