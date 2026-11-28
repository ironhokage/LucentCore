#ifndef D3D12_SUPPORTED
#    define D3D12_SUPPORTED 0
#endif

#ifndef VULKAN_SUPPORTED
#    define VULKAN_SUPPORTED 0
#endif

#ifndef METAL_SUPPORTED
#    define METAL_SUPPORTED 0
#endif

#if PLATFORM_WIN32
#    define GLFW_EXPOSE_NATIVE_WIN32 1
#endif

#if PLATFORM_LINUX
#    define GLFW_EXPOSE_NATIVE_X11 1
#    define GLFW_EXPOSE_NATIVE_WAYLAND 1
#endif

#if PLATFORM_MACOS
#    define GLFW_EXPOSE_NATIVE_COCOA 1
#endif

#ifdef GetObject
#    undef GetObject
#endif

#if PLATFORM_MACOS
extern void* GetNSWindowView(GLFWwindow* wnd);
#endif

#include "Window.h"
#include "DebugUtilities.hpp"
#include "Errors.hpp"

#if PLATFORM_WIN32 || PLATFORM_LINUX
#include <GLFW/glfw3native.h>
#endif

// Windows headers can define CreateWindow as a macro.
// Undefine it after includes so it cannot collide with Window::CreateWindow.
#ifdef CreateWindow
#    undef CreateWindow
#endif

namespace LucentCore
{
    Window::Window() = default;

    Window::~Window()
    {
        if (m_Window) {
            glfwDestroyWindow(m_Window);
            glfwTerminate();
        }
    }
    
    void Window::QuitApplication() const
    {
        VERIFY_EXPR(m_Window != nullptr);
        glfwSetWindowShouldClose(m_Window, GLFW_TRUE);
    }

    bool Window::CreateWindow(const char *Title)
    {
        if (glfwInit() != GLFW_TRUE) return false;

        if (GLFWmonitor* primaryMonitor = glfwGetPrimaryMonitor(); primaryMonitor != nullptr)
        {
            // Fetch the active video settings (resolution, refresh rate) of that monitor
            if (const GLFWvidmode* mode = glfwGetVideoMode(primaryMonitor); mode != nullptr)
            {
                windowWidth  = mode->width;
                windowHeight = mode->height;
            }
        }

        glfwWindowHint(GLFW_MAXIMIZED, GLFW_TRUE);
        m_Window = glfwCreateWindow(windowWidth, windowHeight, Title, nullptr, nullptr);


        if(m_Window == nullptr) {
            LOG_ERROR_MESSAGE("FAILED TO INITIALIZE WINDOW");
            return false;
        }

        glfwShowWindow(m_Window);

        // It is used to set the m_Window pointer to point to the user defined window?
        glfwSetWindowUserPointer(m_Window, this);

        // It sets the callback of the specified window, in this case m_Window, which is called when the window is resized
        // A callback is a function that gets passed as an argument to another function,
        // the main purpose of a callback is to call this method
        // for example when the window is resized we call glfwSetFramebufferSizeCallback.
        // There can be certain condition but it isn't required to have conditions for a callback to work

        glfwSetFramebufferSizeCallback(m_Window, &Window::OnFramebufferSizeCallback);
        glfwSetKeyCallback(m_Window, &Window::OnKey);
        glfwSetMouseButtonCallback(m_Window, &Window::OnMouseButton);
        glfwSetCursorPosCallback(m_Window, &Window::OnCursorPos);
        glfwSetScrollCallback(m_Window, &Window::OnMouseWheel);

        // In here we are setting the minimum width and height of the m_Window, we don't have a max to these dimensions
        glfwSetWindowSizeLimits(m_Window, 320, 240, GLFW_DONT_CARE, GLFW_DONT_CARE);

        return true;
    }
    void Window::OnKey(GLFWwindow* wnd, int key, int, int state, int){
        auto* pSelf = static_cast<Window*>(glfwGetWindowUserPointer(wnd));
        if (pSelf)
            pSelf->KeyEvent(static_cast<Input::Key>(key), static_cast<Input::KeyState>(state));
    };

    void Window::OnMouseButton(GLFWwindow* wnd, int button, int state, int){
        auto* pSelf = static_cast<Window*>(glfwGetWindowUserPointer(wnd));
        if (pSelf)
            pSelf->KeyEvent(static_cast<Input::Key>(button), static_cast<Input::KeyState>(state));
    };

    void Window::OnCursorPos(GLFWwindow* wnd, double xPos, double yPos){
        float xScale = 1;
        float yScale = 1;

        glfwGetWindowContentScale(wnd, &xScale, &yScale);
        auto* pSelf = static_cast<Window*>(glfwGetWindowUserPointer(wnd));
        if (pSelf)
            pSelf->MouseEvent(glm::vec2(static_cast<float>(xPos * xScale), static_cast<float>(yPos * yScale)));
    };

    void Window::OnFramebufferSizeCallback(GLFWwindow *wnd, int w, int h) {
        auto* pSelf = static_cast<Window*>(glfwGetWindowUserPointer(wnd));
        if (!pSelf) return;

        pSelf->windowWidth = w;
        pSelf->windowHeight = h;
        
        pSelf->FramebufferResized(w, h);
    };

    void Window::OnMouseWheel(GLFWwindow *wnd, double dx, double dy) {}

    void Window::SetWindowPlatformSpecificHints(bool useOpenGL)
    {

#if PLATFORM_WIN32
        Diligent::Win32NativeWindow Window{glfwGetWin32Window(m_Window)};
        NativeWindow = Window;
#endif

#if PLATFORM_MACOS
        MacOSNativeWindow Window;
        if (useOpenGL)
            glfwMakeContextCurrent(m_Window);
        else
        {
            Window.pNSView = GetNSWindowView(m_Window);
        }
        NativeWindow = Window;
#endif

#if PLATFORM_LINUX
        Diligent::LinuxNativeWindow Window;  

        int currentPLatform = glfwGetPlatform();

        if (currentPLatform == GLFW_PLATFORM_WAYLAND) {
            Window.pWaylandSurface = glfwGetWaylandWindow(m_Window);
            Window.pDisplay = glfwGetWaylandDisplay();
        }
        else {
            Window.WindowId = glfwGetX11Window(m_Window);
            Window.pDisplay = glfwGetX11Display();
        }

        NativeWindow = Window;
#endif
        glfwGetFramebufferSize(m_Window, &windowWidth, &windowHeight);
    }


    void Window::PollEvents() const {
        glfwPollEvents();
    }

    bool Window::ShouldClose() const {
        return glfwWindowShouldClose(m_Window) == GLFW_TRUE;
    }
}
