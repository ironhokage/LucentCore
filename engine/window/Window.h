#pragma once

#include "CommandLine.h"
#include "NativeWindow.h"
#include "Input.h"
#include "GraphicsDevice.h"
#include "GLFW/glfw3.h"

namespace LucentCore
{
    class Window
    {
    public:

        Window();
        virtual ~Window();

        Input input;
        Diligent::SwapChainDesc SCDesc;
        Diligent::NativeWindow  NativeWindow;

        GraphicsDevice          graphics;
        CommandLine             commandLine;

        Diligent::RENDER_DEVICE_TYPE DevType =
        Diligent::RENDER_DEVICE_TYPE_UNDEFINED;   

        virtual bool Initialize() = 0;
        bool CreateWindow(const char* Title);
        void QuitApplication() const;
        void SetWindowPlatformSpecificHints();

        static void OnKey(GLFWwindow* wnd, int key, int, int state, int);
        static void OnMouseButton(GLFWwindow* wnd, int button, int state, int);
        static void OnCursorPos(GLFWwindow* wnd, double xPos, double yPos);
        static void OnMouseWheel(GLFWwindow* wnd, double dx, double dy);
        static void OnFramebufferSizeCallback(GLFWwindow* wnd, int w, int h);
        void Run();
        
        int windowWidth  = 1024;
        int windowHeight = 768;

    private:

        friend int GLFWMainWindow(int argc, const char** argv);
        GLFWwindow* m_Window = nullptr;
    };

    Window* CreateGLFWindow();
}


