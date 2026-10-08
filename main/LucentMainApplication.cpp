//
// Created by Ababei Tudor Alexandru on 28.08.2026.
//

#include "LucentMainApplication.h"

namespace LucentCore
{
    windowMaker* CreateGLFWindow() {
        return new LucentMainApplication{};
    }

    LucentMainApplication::~LucentMainApplication() {
    }

    void LucentMainApplication::KeyEvent(Input::Key key, Input::KeyState state){
    }
    void LucentMainApplication::MouseEvent(glm::vec2 pos) {
    }
    bool LucentMainApplication::Initialize() {
        try
        {
            return true;
        }
        catch (...) {
            return false;
        }
    }

    void LucentMainApplication::Update(float deltaTime)
    {
       // deltaTime = std::min(deltaTime, Constants.MaxDT);
    }
    void LucentMainApplication::Draw()
    {
        m_pImmediateContext   = GetContext();
        m_pSwapChain = GetSwapChain();

        Diligent::ITextureView* pRTV = m_pSwapChain->GetCurrentBackBufferRTV();
        m_pImmediateContext->SetRenderTargets(1, &pRTV, nullptr, Diligent::RESOURCE_STATE_TRANSITION_MODE_TRANSITION);

        constexpr float ClearColor[4] = { 0.1f, 0.4f, 0.8f, 1.0f };
        m_pImmediateContext->ClearRenderTarget(pRTV, ClearColor, Diligent::RESOURCE_STATE_TRANSITION_MODE_VERIFY);

        m_pImmediateContext->Flush();
        m_pSwapChain->Present();
    }

} // LucentCore