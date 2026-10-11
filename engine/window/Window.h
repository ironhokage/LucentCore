#pragma once

#include "GLFW/glfw3.h"
#include "DebugUtilities.hpp"
#include <memory>
#include "CommandLine.h"
#include "Input.h"

namespace LucentCore
{
    class Window
    {
    public:

        Input input;

        Window();
        virtual ~Window();

        virtual bool Initialize() = 0;
        bool CreateWindow(const char* Title);
        void QuitApplication() const;
        void SetWindowPlatformSpecificHints();

        static void OnKey(GLFWwindow* wnd, int key, int, int state, int);
        static void OnMouseButton(GLFWwindow* wnd, int button, int state, int);
        static void OnCursorPos(GLFWwindow* wnd, double xPos, double yPos);
        static void OnMouseWheel(GLFWwindow* wnd, double dx, double dy);

        int windowWidth  = 1024;
        int windowHeight = 768;

    private:

        friend int GLFWMainWindow(int argc, const char** argv);
        GLFWwindow* m_Window = nullptr;
        void Run();
    };

    Window* CreateGLFWindow();
}


