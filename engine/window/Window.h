#pragma once

#include "NativeWindow.h"
#include "Input.h"
#include "GLFW/glfw3.h"

namespace LucentCore
{
    class Window
    {
    public:

        Window() ;
        virtual ~Window();

        Diligent::NativeWindow  NativeWindow;

        bool CreateWindow(const char* Title);
        void QuitApplication() const;
        void SetWindowPlatformSpecificHints(bool useOpenGL);
        [[nodiscard]] GLFWwindow* GetNativeHandle() const { return m_Window; }

        static void OnKey(GLFWwindow* wnd, int key, int, int state, int);
        static void OnMouseButton(GLFWwindow* wnd, int button, int state, int);
        static void OnCursorPos(GLFWwindow* wnd, double xPos, double yPos);
        static void OnMouseWheel(GLFWwindow* wnd, double dx, double dy);
        static void OnFramebufferSizeCallback(GLFWwindow* wnd, int w, int h);
        
        void PollEvents() const;
        [[nodiscard]] bool ShouldClose() const;

        int windowWidth  = 1024;
        int windowHeight = 768;

    protected:
        virtual void KeyEvent(Input::Key key, Input::KeyState state) = 0;
        virtual void MouseEvent(glm::vec2 pos) = 0;
        virtual void FramebufferResized(int width, int height) = 0;

    private:

        GLFWwindow* m_Window = nullptr;
    };
}
