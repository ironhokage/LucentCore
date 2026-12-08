//
// Created by Ababei Tudor Alexandru on 28.08.2026.
//

#include "LucentMainApplication.h"
#include <chrono>

namespace LucentCore
{
    LucentMainApplication::~LucentMainApplication() {}

    

    int LucentMainApplication::Run(int argc, const char** argv) {
        if (!commandLine.ProcessCommandLine(argc, argv, DevType ))
            return -1;

        Diligent::String title("Lucent Core");
        switch (DevType)
        {
            case Diligent::RENDER_DEVICE_TYPE_D3D12:  title.append(" (D3D12)"); break;
            case Diligent::RENDER_DEVICE_TYPE_VULKAN: title.append(" (Vulkan)"); break;
            case Diligent::RENDER_DEVICE_TYPE_METAL:  title.append(" (Metal)"); break;
            default:
                UNEXPECTED("Unexpected device type");
        }

        if (!CreateWindow(title.c_str()))
            return -1;

        PollEvents();
        SetWindowPlatformSpecificHints(DevType);

        SCDesc.Width = static_cast<Diligent::Uint32>(windowWidth);
        SCDesc.Height = static_cast<Diligent::Uint32>(windowHeight);

        if (!m_Graphics.InitRenderDevice(DevType, NativeWindow, SCDesc))
            return -1;

        if (!Initialize())
            return -1;

        using TClock = std::chrono::steady_clock;
        auto lastUpdate = TClock::now();

        while (!ShouldClose())
        {
            PollEvents();

            const auto time = TClock::now();
            const float deltaTime = std::chrono::duration<float>(time - lastUpdate).count();
            lastUpdate = time;

            m_Input.Update();
            Update(deltaTime);
            m_SceneRenderer.Render();
        }

        return 0;
    }

    bool LucentMainApplication::Initialize() {
        try
        {
            if (!m_Camera.Initialize())
                return false;
            if(!m_SceneRenderer.InitializeRenderPipeline())
                return false;
            return true;
        }
        catch (const std::exception& e) {
            std::cerr << "Failed to initialize render pipeline: "
                      << e.what() << std::endl;
            return false;
        }
    }

    void LucentMainApplication::Update(float deltaTime) {

        m_Camera.Update(m_Input, deltaTime);
        const Diligent::SwapChainDesc& swapChainDesc = m_Graphics.GetSwapChain()->GetDesc();

        m_CubeRotationRadians += glm::radians(90.0f) * deltaTime;

        m_Camera.SetProjAttribs(
                0.1f,
                100.0f,
                m_SceneRenderer.GetAspectRatio(),
                glm::radians(45.0f),
                m_Graphics.GetSwapChain()->GetDesc().PreTransform);


        m_SceneRenderer.UpdateWorldViewProjMatrix(
            swapChainDesc.Width, swapChainDesc.Height, m_Camera.GetProjMatrix(), m_Camera.GetViewMatrix(), m_CubeRotationRadians);
    }
    void LucentMainApplication::KeyEvent(Input::Key key, Input::KeyState state) {
        m_Input.OnKeyEvent(key, state);
    }

    void LucentMainApplication::MouseEvent(glm::vec2 pos) {
        m_Input.OnMouseEvent(pos);
    }

    void LucentMainApplication::FramebufferResized(int width, int height) {
        if (m_Graphics.GetSwapChain() != nullptr)
            m_Graphics.OnResize(width, height);
    }

} // LucentCore

int main(int argc, const char** argv)
{
    LucentCore::LucentMainApplication application;
    return application.Run(argc, argv);
}