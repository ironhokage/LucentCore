//
// Created by Ababei Tudor Alexandru on 28.08.2026.
//

#pragma once
#include "CommandLine.h"
#include "GraphicsDevice.h"
#include "Input.h"
#include "Window.h"
#include "SceneRenderer.h"
#include "Camera.h"

namespace LucentCore {

    /** Top-level application that owns the window, renderer, camera, and input. */
    class LucentMainApplication final : public Window
    {
public:
        LucentMainApplication() = default;
        ~LucentMainApplication() override;

        /** Initializes and runs the application event/render loop.
         * @param argc Argument count from main.
         * @param argv Argument values from main.
         * @return Process exit status.
         */
        int Run(int argc, const char** argv);

private:
        bool Initialize();
        void Update(float deltaTime);
        void KeyEvent(Input::Key key, Input::KeyState state) override;
        void MouseEvent(glm::vec2 pos) override;
        void FramebufferResized(int width, int height) override;

        Input m_Input;
        Camera m_Camera;

        GraphicsDevice m_Graphics;
        SceneRenderer m_SceneRenderer{m_Graphics};

        CommandLine commandLine;
        
        Diligent::SwapChainDesc SCDesc;
        Diligent::RENDER_DEVICE_TYPE DevType = Diligent::RENDER_DEVICE_TYPE_UNDEFINED;

        float m_CubeRotationRadians = 0.0f;
    };

} // LucentCore
