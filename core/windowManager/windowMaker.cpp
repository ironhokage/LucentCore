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

#if D3D12_SUPPORTED
#    include "Graphics/GraphicsEngineD3D12/interface/EngineFactoryD3D12.h"
#endif
#if METAL_SUPPORTED
#    include "Graphics/GraphicsEngineMetal/interface/EngineFactoryMtl.h"
#endif
#if VULKAN_SUPPORTED
#    include "Graphics/GraphicsEngineVulkan/interface/EngineFactoryVk.h"
#endif

#include "windowMaker.h"

#ifdef GetObject
#    undef GetObject
#endif
#ifdef CreateWindow
#    undef CreateWindow
#endif

#if PLATFORM_MACOS
extern void* GetNSWindowView(GLFWwindow* wnd);
#endif

namespace Diligent
{
    windowMaker::windowMaker() = default;

    windowMaker::~windowMaker()
    {
        // The device context for the used apis
        if (m_pImmediateContext)
            m_pImmediateContext->Flush();

        // Here we use nullptr to initialize these pointers even if they don't have a valid memory address
        m_pSwapChain = nullptr;
        m_pImmediateContext = nullptr;
        m_pDevice = nullptr;

        if (m_Window) {
            glfwDestroyWindow(m_Window);
            glfwTerminate();
        }
    }

    bool windowMaker::CreateWindow(const char *Title, int Width, int Height, int GlfwApiHint)
    {
        if (glfwInit() != GLFW_TRUE) return false;

        glfwWindowHint(GLFW_CLIENT_API, GlfwApiHint);
        m_Window = glfwCreateWindow(Width, Height, Title, nullptr, nullptr);

        if(m_Window == nullptr) {
            LOG_ERROR_MESSAGE("FAILED TO INITIALIZE WINDOW");
            return false;
        }

        // It is used to set the m_Window pointer to point to the user defined window?
        glfwSetWindowUserPointer(m_Window, this);

        // It sets the callback of the specified window, in this case m_Window, which is called when the window is resized
        // A callback is a function that gets passed as an argument to another function,
        // the main purpose of a callback is to call this method
        // for example when the window is resized we call glfwSetFramebufferSizeCallback.
        // There can be certain condition but it isn't required to have conditions for a callback to work
        glfwSetFramebufferSizeCallback(m_Window, &GLFW_ResizeCallback);
        glfwSetKeyCallback(m_Window, &GLFW_KeyCallback);
        glfwSetMouseButtonCallback(m_Window, &GLFW_MouseButtonCallback);
        glfwSetCursorPosCallback(m_Window, &GLFW_CursorPosCallback);
        glfwSetScrollCallback(m_Window, &GLFW_MouseWheelCallback);

        // In here we are setting the minimum width and height of the m_Window, we don't have a max to these dimensions
        glfwSetWindowSizeLimits(m_Window, 320, 240, GLFW_DONT_CARE, GLFW_DONT_CARE);

        return true;
    }

    void windowMaker::QuitApplication() {
        VERIFY_EXPR(m_Window != nullptr);
        glfwSetWindowShouldClose(m_Window, GLFW_TRUE);
    }

    bool windowMaker::InitWindow(RENDER_DEVICE_TYPE DevType)
    {

    #if _WIN32
        #if GLFW_PLATFORM_WIN32
            Win32NativeWindow win32Window;
            win32Window{glfwGetWin32Window(m_Window)};
        #endif
    #endif

    #if METAL_SUPPORTED
        #if GLFW_PLATFORM_COCOA

        #endif
    #endif

    #if GLFW_PLATFORM_X11
        LinuxNativeWindow linuxWindow;
        linuxWindow.WindowId = glfwGetX11Window(m_Window);
        linuxWindow.pDisplay = glfwGetX11Display();
    #endif

    #if GLFW_PLATFORM_WAYLAND
        linuxWindow.pWaylandSurface = glfwGetWaylandWindow(m_Window);
    #endif


        SwapChainDesc SCDesc;

        switch (DevType)
        {
#if D3D12_SUPPORTED
            case RENDER_DEVICE_TYPE_D3D12:
            {
                // Load the dll and get the factory
                IEngineFactoryD3D12* pFactoryD3D12 = LoadAndGetEngineFactoryD3D12();

                EngineD3D12CreateInfo EngineCI;
                pFactoryD3D12->CreateDeviceAndContextsD3D12(EngineCI, &m_pDevice, &m_pImmediateContext);
                pFactoryD3D12->CreateSwapChainD3D12(m_pDevice, m_pImmediateContext, SCDesc, FullScreenModeDesc{}, win32Window, &m_pSwapChain);
            }
            break;
#endif


#if VULKAN_SUPPORTED
            case RENDER_DEVICE_TYPE_VULKAN:
            {
                IEngineFactoryVk* pFactoryVK = LoadAndGetEngineFactoryVk();

                EngineVkCreateInfo EngineCI;
                pFactoryVK -> CreateDeviceAndContextsVk(EngineCI, &m_pDevice, &m_pImmediateContext);
                pFactoryVK -> CreateSwapChainVk(m_pDevice, m_pImmediateContext, SCDesc, linuxWindow, &m_pSwapChain);
                break;
            }
#endif

#if METAL_SUPPORTED
            case RENDER_DEVICE_TYPE_METAL:
            {
                auto* pFactoryMTL = GetEngineFactoryMtl();

                EngineMtlCreateInfo EngineCI;
                pFactoryMtl->CreateDeviceAndContextsMtl(EngineCI, &m_pDevice, &m_pImmediateContext);
                pFactoryMtl->CreateSwapChainMtl(m_pDevice, m_pImmediateContext, SCDesc, Window, &m_pSwapChain);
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

    void windowMaker::Loop() {

        m_LastUpdate = TClock::now();
        // The syntax "for(;;)" is used to make a infinite for,
        // we need a infinite for statement to poll key events,
        // it works until we close the window
        for (;;)
        {
            if (glfwWindowShouldClose(m_Window))
                return;

            glfwPollEvents();

            for (auto KeyIter = m_ActiveKeys.begin(); KeyIter != m_ActiveKeys.end();)
            {
                KeyEvent(KeyIter->key, KeyIter->state);

                switch (KeyIter->state)
                {
                    // clang-format off
                    case KeyState::Release: KeyIter = m_ActiveKeys.erase(KeyIter); break;
                    case KeyState::Press:   KeyIter->state = KeyState::Repeat;     break;
                    case KeyState::Repeat:  ++KeyIter;                             break;
                        // clang-format on
                    default:
                        break;
                }
            }

            const auto  time = TClock::now();
            const float dt   = std::chrono::duration_cast<TSeconds>(time - m_LastUpdate).count();
            m_LastUpdate     = time;

            Update(dt);

            int w, h;
            glfwGetWindowSize(m_Window, &w, &h);

            // Skip rendering if window is minimized or too small
            if (w > 0 && h > 0)
                Draw();
        }
    }

    void windowMaker::OnKeyEvent(Key key, KeyState state) {
        for (ActiveKey& active : m_ActiveKeys)
        {
            if (active.key == key)
            {
                if (state == KeyState::Release)
                    active.state = state;

                return;
            }
        }

        m_ActiveKeys.push_back({key, state});
    }

    bool windowMaker::ProcessCommandLine(int argc, const char * const *argv, RENDER_DEVICE_TYPE &DevType) {
    }

    // Callbacks

    void windowMaker::GLFW_ResizeCallback(GLFWwindow *wnd, int w, int h) {
        auto* pSelf = static_cast<windowMaker*>(glfwGetWindowUserPointer(wnd));
        if (pSelf->m_pSwapChain != nullptr)
            pSelf->m_pSwapChain->Resize(static_cast<Uint32>(w), static_cast<Uint32>(h));
    }

    void windowMaker::GLFW_KeyCallback(GLFWwindow *wnd, int key, int, int state, int) {
        auto* pSelf = static_cast<windowMaker*>(glfwGetWindowUserPointer(wnd));
        pSelf->OnKeyEvent(static_cast<Key>(key), static_cast<KeyState>(state));
    }

    void windowMaker::GLFW_MouseButtonCallback(GLFWwindow *wnd, int button, int state, int) {
        auto* pSelf = static_cast<windowMaker*>(glfwGetWindowUserPointer(wnd));
        pSelf->OnKeyEvent(static_cast<Key>(button), static_cast<KeyState>(state));
    }

    void windowMaker::GLFW_CursorPosCallback(GLFWwindow *wnd, double xPos, double yPos) {

        float xScale = 1;
        float yScale = 1;

        glfwGetWindowContentScale(wnd, &xScale, &yScale);
        auto* pSelf = static_cast<windowMaker*>(glfwGetWindowUserPointer(wnd));
        pSelf->MouseEvent(glm::vec2(static_cast<float>(xPos * xScale), static_cast<float>(yPos * yScale)));
    }

    void windowMaker::GLFW_MouseWheelCallback(GLFWwindow *wnd, double dx, double dy) {
    }

}
