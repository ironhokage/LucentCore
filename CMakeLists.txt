cmake_minimum_required(VERSION 4.2)
project(LucentCore)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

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
        main/LucentMainApplication.cpp
        main/LucentMainApplication.h
        engine/commands/CommandLine.cpp
        engine/commands/CommandLine.h
        engine/input/Input.cpp
        engine/input/Input.h
        engine/window/Window.cpp
        engine/window/Window.h
        engine/graphics/GraphicsDevice.cpp
        engine/graphics/GraphicsDevice.h)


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

if(PLATFORM_MACOS)
    list(APPEND SOURCES engine/MacOSMetalHelper.mm)
endif()

target_include_directories(LucentCore PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/engine/graphics
        ${CMAKE_CURRENT_SOURCE_DIR}/engine/window
        ${CMAKE_CURRENT_SOURCE_DIR}/engine/input
        ${CMAKE_CURRENT_SOURCE_DIR}/engine/shaders
        ${CMAKE_CURRENT_SOURCE_DIR}/engine/commands
        ${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/entt/src
        ${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/DiligentCore
        ${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/DiligentTools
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

