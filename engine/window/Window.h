#pragma once

#include "NativeWindow.h"
#include "Input.h"
#include "GLFW/glfw3.h"

namespace LucentCore
{
    /** GLFW window wrapper that forwards platform events to an application subclass. */
    class Window
    {
    public:

        Window() ;
        virtual ~Window();

        /** Native window data used by Diligent to create a swap chain. */
        Diligent::NativeWindow  NativeWindow;

        /** Creates and configures a maximized window.
         * @param Title Window title.
         * @return True when GLFW creates the window successfully.
         */
        bool CreateWindow(const char* Title);
        /** Requests that the window close. */
        void QuitApplication() const;
        /** Sets platform-specific native handles and framebuffer dimensions.
         * @param useOpenGL Whether an OpenGL context should be made current where applicable.
         */
        void SetWindowPlatformSpecificHints(bool useOpenGL);
        /** @return The underlying GLFW window handle. */
        [[nodiscard]] GLFWwindow* GetNativeHandle() const { return m_Window; }

        /** GLFW callback adapter for keyboard events. */
        static void OnKey(GLFWwindow* wnd, int key, int, int state, int);
        /** GLFW callback adapter for mouse-button events. */
        static void OnMouseButton(GLFWwindow* wnd, int button, int state, int);
        /** GLFW callback adapter for cursor movement. */
        static void OnCursorPos(GLFWwindow* wnd, double xPos, double yPos);
        /** GLFW scroll-wheel callback; currently does not update input state. */
        static void OnMouseWheel(GLFWwindow* wnd, double dx, double dy);
        /** GLFW callback adapter for framebuffer resize events. */
        static void OnFramebufferSizeCallback(GLFWwindow* wnd, int w, int h);
        
        /** Processes pending GLFW events. */
        void PollEvents() const;
        /** @return True after the window has received a close request. */
        [[nodiscard]] bool ShouldClose() const;

        /** Current framebuffer/window width in pixels. */
        int windowWidth  = 1024;
        /** Current framebuffer/window height in pixels. */
        int windowHeight = 768;

    protected:
        /** Handles a keyboard or mouse-button event in the derived application. */
        virtual void KeyEvent(Input::Key key, Input::KeyState state) = 0;
        /** Handles cursor movement in the derived application. */
        virtual void MouseEvent(glm::vec2 pos) = 0;
        /** Handles framebuffer resize in the derived application. */
        virtual void FramebufferResized(int width, int height) = 0;

    private:

        GLFWwindow* m_Window = nullptr;
    };
}
