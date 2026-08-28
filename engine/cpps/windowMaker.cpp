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

#ifdef GetObject
#    undef GetObject
#endif
#ifdef CreateWindow
#    undef CreateWindow
#endif

#if PLATFORM_MACOS
extern void* GetNSWindowView(GLFWwindow* wnd);
#endif

#include "../hpps/windowMaker.h"

#if PLATFORM_LINUX
#include <GLFW/glfw3native.h>
#endif

namespace LucentCore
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

        glfwShowWindow(m_Window);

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

    bool windowMaker::InitWindow(Diligent::RENDER_DEVICE_TYPE DevType)
    {
    #if PLATFORM_WIN32
        Win32NativeWindow Window{glfwGetWin32Window(m_Window)};
    #endif

    #if PLATFORM_MACOS
        MacOSNativeWindow Window;
        if (DevType == RENDER_DEVICE_TYPE_GL)
            glfwMakeContextCurrent(m_Window);
        else
            Window.pNSView = GetNSWindowView(m_Window);
    #endif

#if PLATFORM_LINUX
        Diligent::LinuxNativeWindow linuxWindow;

        int currentPLatform = glfwGetPlatform();

        if (currentPLatform == GLFW_PLATFORM_WAYLAND) {
            linuxWindow.pWaylandSurface = glfwGetWaylandWindow(m_Window);
            linuxWindow.pDisplay = glfwGetWaylandDisplay();
        }
        else {
            linuxWindow.WindowId = glfwGetX11Window(m_Window);
            linuxWindow.pDisplay = glfwGetX11Display();
        }
#endif

        Diligent::SwapChainDesc SCDesc;
        SCDesc.Width  = 1024;
        SCDesc.Height = 768;

        switch (DevType)
        {
#if D3D12_SUPPORTED
            case Diligent::RENDER_DEVICE_TYPE_D3D12:
            {
                // Load the dll and get the factory
                Diligent::IEngineFactoryD3D12* pFactoryD3D12 = Diligent::LoadAndGetEngineFactoryD3D12();

                EngineD3D12CreateInfo EngineCI;
                pFactoryD3D12->CreateDeviceAndContextsD3D12(EngineCI, &m_pDevice, &m_pImmediateContext);
                pFactoryD3D12->CreateSwapChainD3D12(m_pDevice, m_pImmediateContext, SCDesc, FullScreenModeDesc{}, win32Window, &m_pSwapChain);
            }
            break;
#endif


#if VULKAN_SUPPORTED
            case Diligent::RENDER_DEVICE_TYPE_VULKAN:
            {
                Diligent::IEngineFactoryVk* pFactoryVK = Diligent::LoadAndGetEngineFactoryVk();

                Diligent::EngineVkCreateInfo EngineCI;
                pFactoryVK -> CreateDeviceAndContextsVk(EngineCI, &m_pDevice, &m_pImmediateContext);
                pFactoryVK -> CreateSwapChainVk(m_pDevice, m_pImmediateContext, SCDesc, linuxWindow, &m_pSwapChain);
                break;
            }
#endif

#if METAL_SUPPORTED
            case Diligent::RENDER_DEVICE_TYPE_METAL:
            {
                auto* pFactoryMTL = Diligent::GetEngineFactoryMtl();

                Diligent::EngineMtlCreateInfo EngineCI;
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


    // Callbacks

    void windowMaker::GLFW_ResizeCallback(GLFWwindow *wnd, int w, int h) {
        auto* pSelf = static_cast<windowMaker*>(glfwGetWindowUserPointer(wnd));
        if (pSelf->m_pSwapChain != nullptr)
            pSelf->m_pSwapChain->Resize(static_cast<Diligent::Uint32>(w), static_cast<Diligent::Uint32>(h));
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
                    case KeyState::Release: KeyIter = m_ActiveKeys.erase(KeyIter); break;
                    case KeyState::Press:   KeyIter->state = KeyState::Repeat;        break;
                    case KeyState::Repeat:  ++KeyIter;                                break;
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

    void windowMaker::QuitApplication() {
        VERIFY_EXPR(m_Window != nullptr);
        glfwSetWindowShouldClose(m_Window, GLFW_TRUE);
    }

    bool windowMaker::ProcessCommandLine(int argc, const char * const *argv, Diligent::RENDER_DEVICE_TYPE &DevType)
    {
#if PLATFORM_LINUX || PLATFORM_MACOS
#define _stricmp strcasecmp
#endif

        int arg = 0;
        while (arg < argc && strcmp(argv[arg], "--mode") != 0 && strcmp(argv[arg], "-m") != 0)
        {
            if (arg + 1 < argc)
            {
                const char* mode = argv[arg + 1];
                if (_stricmp(mode, "D3D12") == 0)
                {
#if D3D12_SUPPORTED
                    DevType = Diligent::RENDER_DEVICE_TYPE_D3D12;
#else
                    std::cerr << "DirectX12 is not supported. Please select another device type";
                    return false;
#endif
                }
                else if (_stricmp(mode, "VK") == 0)
                {
#if VULKAN_SUPPORTED
                    DevType = Diligent::RENDER_DEVICE_TYPE_VULKAN;
#else
                    std::cerr << "Vulkan is not supported. Please select another device type";
                    return false;
#endif
                }
                else if (_stricmp(mode, "MTL") == 0)
                {
#if METAL_SUPPORTED
                    DevType = Diligent::RENDER_DEVICE_TYPE_METAL;
#else
                    std::cerr << "Metal is not supported. Please select another device type";
                    return false;
#endif
                }
                else
                {
                    std::cerr << "Unknown device type. Only the following types are supported: D3D12, VK, MTL";
                    return false;
                }
            }
            else
            {
#if METAL_SUPPORTED
                DevType = Diligent::RENDER_DEVICE_TYPE_METAL;
#elif VULKAN_SUPPORTED
                DevType = Diligent::RENDER_DEVICE_TYPE_VULKAN;
#elif D3D12_SUPPORTED
                DevType = Diligent::RENDER_DEVICE_TYPE_D3D12;
#endif
            }
        }
        return true;
    }

    int GLFWMainWindow(int argc, const char * const *argv)
    {
        // In here we use unique ptr so we have only one window open? like a singular unique reference to the windowmaker class
        std::unique_ptr<windowMaker> winMain{CreateGLFWindow()};

        // We first set it as "UNDEFINED" so its default type is api agnostic,
        // we then select the api we use and the platform supports,
        // and then set DevType as a specific render device type(Vulkan, DX12, etc)
        Diligent::RENDER_DEVICE_TYPE DevType = Diligent::RENDER_DEVICE_TYPE_VULKAN;

        //if (!winMain->ProcessCommandLine(argc, argv, DevType))
            //return -1;

        Diligent::String Title("Lucent Core");
        switch (DevType)
        {
            case Diligent::RENDER_DEVICE_TYPE_D3D12:  Title.append(" (D3D12");    break;
            case Diligent::RENDER_DEVICE_TYPE_VULKAN: Title.append(" (Vulkan)");  break;
            case Diligent::RENDER_DEVICE_TYPE_METAL:  Title.append(" (Metal)");   break;
            default:
                UNEXPECTED("Unexpected device type");
        }
        Title.append(", API ");
        Title.append(std::to_string(DILIGENT_API_VERSION));
        Title.push_back(')');

        int APIHint = GLFW_NO_API;
#if !PLATFORM_WIN32
        if (DevType == Diligent::RENDER_DEVICE_TYPE_GL)
        {
            // On platforms other than Windows Diligent Engine
            // attaches to existing OpenGL context
            APIHint = GLFW_OPENGL_API;
        }
#endif

        if (!winMain->CreateWindow(Title.c_str(), 1024, 768, APIHint))
            return -1;

        glfwPollEvents();

        if (!winMain->InitWindow(DevType))
            return -1;

        if (!winMain->Initialize())
            return -1;

        winMain->Loop();

        return 0;

    }
}

int main(int argc, const char** argv)
{
    return LucentCore::GLFWMainWindow(argc, argv);
}