#pragma once

#include "GLFW/glfw3.h"
#include "GLFW/glfw3native.h"
#include "RefCntAutoPtr.hpp"
#include "RenderDevice.h"
#include "DeviceContext.h"
#include "SwapChain.h"
#include "glm/glm.hpp"

namespace Diligent
{
    class windowMaker
    {
    public:

        windowMaker();
        virtual ~windowMaker();

        [[nodiscard]] IEngineFactory* GetEngineFactory() const { return m_pDevice->GetEngineFactory(); }
        IRenderDevice*  GetDevice() { return m_pDevice; }
        IDeviceContext* GetContext() { return m_pImmediateContext; }
        ISwapChain*     GetSwapChain() { return m_pSwapChain; }

        enum class Key
        {
            Esc   = GLFW_KEY_ESCAPE,
            Space = GLFW_KEY_SPACE,
            Tab   = GLFW_KEY_TAB,

            // mouse buttons
            MB_Left   = GLFW_MOUSE_BUTTON_LEFT,
            MB_Right  = GLFW_MOUSE_BUTTON_RIGHT,
            MB_Middle = GLFW_MOUSE_BUTTON_MIDDLE,
        };
        enum class KeyState
        {
            Release = GLFW_RELEASE,
            Press   = GLFW_PRESS,
            Repeat  = GLFW_REPEAT,
        };
        virtual void KeyEvent(Key key, KeyState state) = 0;
        virtual void MouseEvent(glm::vec2 pos) = 0;

        void QuitApplication();
        virtual bool Initialize() = 0;
        virtual void Update(float deltaTime) = 0;
        virtual void Draw() = 0;
    private:

        bool CreateWindow(const char* Title, int Width, int Height, int GlfwApiHint);
        bool InitWindow(RENDER_DEVICE_TYPE DevType);
        bool ProcessCommandLine(int argc, const char* const* argv, RENDER_DEVICE_TYPE& DevType);
        void Loop();
        void OnKeyEvent(Key key, KeyState state);

        static void GLFW_ResizeCallback(GLFWwindow* wnd, int w, int h);
        static void GLFW_KeyCallback(GLFWwindow* wnd, int key, int, int state, int);
        static void GLFW_MouseButtonCallback(GLFWwindow* wnd, int button, int state, int);
        static void GLFW_CursorPosCallback(GLFWwindow* wnd, double xPos, double yPos);
        static void GLFW_MouseWheelCallback(GLFWwindow* wnd, double dx, double dy);

        friend int GLFWMainWindow(int argc, const char* const* argv);

        RefCntAutoPtr<IRenderDevice>  m_pDevice;
        RefCntAutoPtr<IDeviceContext> m_pImmediateContext;
        RefCntAutoPtr<ISwapChain>     m_pSwapChain;
        GLFWwindow*                   m_Window = nullptr;


        struct ActiveKey
        {
            Key      key;
            KeyState state;
        };
        std::vector<ActiveKey> m_ActiveKeys;

        using TClock   = std::chrono::high_resolution_clock;
        using TSeconds = std::chrono::duration<float>;

        TClock::time_point m_LastUpdate = {};
    };

    windowMaker* MainWindowApp();
}


