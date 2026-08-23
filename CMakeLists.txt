cmake_minimum_required(VERSION 4.3)
project(LucentCore)

set(OpenGL_GL_PREFERENCE "GLVND")
cmake_policy(SET CMP0072 NEW)

set(DILIGENT_USE_HLSL ON CACHE BOOL "Enable HLSL support" FORCE)

set(ENABLE_HLSL ON CACHE BOOL "" FORCE)

set(FETCHCONTENT_QUIET ON)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(thirdparty/DiligentCore)
add_subdirectory(thirdparty/DiligentTools)
add_subdirectory(thirdparty/DiligentFX)
add_subdirectory(thirdparty/JoltPhysics/Build)
add_subdirectory(thirdparty/glm)
add_subdirectory(thirdparty/glfw)

add_executable(LucentCore
        main/main.cpp
        main/main.h
        core/renderer/Renderer.cpp
        core/renderer/Renderer.h
        core/windowManager/windowMaker.cpp
        core/windowManager/windowMaker.h)

set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -lstdc++")

target_link_libraries(LucentCore PRIVATE
        Jolt
        glfw
        glm::glm
        Diligent-Imgui
        DiligentFX
        Diligent-GraphicsTools
        Diligent-AssetLoader
)


target_include_directories(LucentCore PRIVATE
        thirdparty/entt/src
        thirdparty/DiligentCore
)

if(WIN32)
    target_link_libraries(LucentCore PRIVATE
            Diligent-Win32Platform
            Diligent-GraphicsEngineD3D12-shared
    )
elseif(UNIX AND NOT APPLE)
    target_link_libraries(LucentCore PRIVATE
            Diligent-LinuxPlatform
            Diligent-GraphicsEngineVk-shared     # Vulkan
    )
elseif(APPLE)
    target_link_libraries(LucentCore PRIVATE
            Diligent-OSXPlatform
            Diligent-GraphicsEngineMetal-shared  # Metal
    )
endif()

