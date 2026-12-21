cmake_minimum_required(VERSION 4.2)
project(LucentCore)

set(LUCENT_CORE_VERSION "0.01")
set(PROJECT_VERSION "${LUCENT_CORE_VERSION}")

option(LUCENT_EDITOR "Enable editor-only features" ON)
option(LUCENT_DEBUG "Enable debug features" OFF)


set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(OpenGL_GL_PREFERENCE "GLVND")
cmake_policy(SET CMP0072 NEW)

# DiligentTools' Linux NativeApp target links OpenGL::GL and OpenGL::GLX.
# Request the GLVND components here so both imported targets exist before
# DiligentTools is added as a subdirectory.
if(UNIX AND NOT APPLE)
    find_package(OpenGL REQUIRED COMPONENTS OpenGL GLX)
endif()

set(DILIGENT_USE_HLSL ON CACHE BOOL "Enable HLSL support" FORCE)

set(ENABLE_HLSL ON CACHE BOOL "" FORCE)
set(DILIGENT_NO_RADIENT ON CACHE BOOL "Do not build Radient" FORCE)

# LucentCore does not currently use Jolt's optional GPU ComputeSystem backends.
# Keep Jolt's standard physics library and CPU ComputeSystem backend, but avoid
# requiring DXC/Vulkan SDK/Metal shader tooling for unused GPU backends.
set(JPH_USE_DX12 OFF CACHE BOOL "Disable Jolt DirectX 12 compute backend" FORCE)
set(JPH_USE_VK OFF CACHE BOOL "Disable Jolt Vulkan compute backend" FORCE)
set(JPH_USE_MTL OFF CACHE BOOL "Disable Jolt Metal compute backend" FORCE)
set(JPH_USE_CPU_COMPUTE ON CACHE BOOL "Enable Jolt CPU compute backend" FORCE)

# Use the dynamic MSVC runtime to match the application and vcpkg dependencies.
if(WIN32)
    set(USE_STATIC_MSVC_RUNTIME_LIBRARY OFF CACHE BOOL "Use the dynamic MSVC runtime" FORCE)
endif()

set(FETCHCONTENT_QUIET ON)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_WARN_DEPRECATED OFF CACHE BOOL "" FORCE)

configure_file(
    "${CMAKE_SOURCE_DIR}/engine/confs/Lucent_Config.h.in"
    "${CMAKE_BINARY_DIR}/generated/Lucent_Config.h"
)

add_subdirectory(thirdparty/DiligentCore)
add_subdirectory(thirdparty/DiligentTools)
add_subdirectory(thirdparty/DiligentFX)
add_subdirectory(thirdparty/JoltPhysics/Build)
add_subdirectory(thirdparty/glm)

# Use system/vcpkg GLFW if available; otherwise fetch and build GLFW 3.4 automatically
find_package(glfw3 CONFIG QUIET)
if(NOT glfw3_FOUND)
    include(FetchContent)
    set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(
        glfw
        GIT_REPOSITORY https://github.com/glfw/glfw.git
        GIT_TAG 3.4
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(glfw)
endif()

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
        engine/graphics/GraphicsDevice.h
        engine/shaders/Shader.cpp
        engine/shaders/Shader.h
        engine/scene/Camera.h
        engine/scene/Camera.cpp
        engine/mesh/MeshBuilder.h
        engine/mesh/MeshBuilder.cpp
        engine/scene/SceneRenderer.cpp
        engine/scene/SceneRenderer.h
        engine/texture/Texture.cpp
        engine/texture/Texture.h
        engine/geometry/BasicMeshPrimitives.h
        engine/geometry/BasicMeshPrimitives.cpp
        engine/mesh/MeshData.h
        engine/mesh/IMesh.h
        engine/material/material.h
        engine/material/material.cpp)

if(APPLE)
    enable_language(OBJCXX)
    target_sources(LucentCore PRIVATE engine/MacOSMetalHelper.mm)
endif()

target_link_libraries(LucentCore PRIVATE
        Jolt
        glfw
        glm::glm
        Diligent-Imgui
        DiligentFX
        Diligent-GraphicsTools
        Diligent-AssetLoader
)

set(LUCENT_SHADER_OUTPUT_DIR "${CMAKE_CURRENT_BINARY_DIR}/engine/shaders")
file(MAKE_DIRECTORY "${LUCENT_SHADER_OUTPUT_DIR}")
configure_file(
        engine/shaders/coreVertexShader.vsh
        "${LUCENT_SHADER_OUTPUT_DIR}/coreVertexShader.vsh"
        COPYONLY)
configure_file(
        engine/shaders/corePixelShader.psh
        "${LUCENT_SHADER_OUTPUT_DIR}/corePixelShader.psh"
        COPYONLY)
file(TO_CMAKE_PATH "${LUCENT_SHADER_OUTPUT_DIR}" LUCENT_SHADER_OUTPUT_DIR)
target_compile_definitions(LucentCore PRIVATE
        LUCENT_SHADER_DIR="${LUCENT_SHADER_OUTPUT_DIR}")

set(LUCENT_TEXTURE_OUTPUT_DIR "${CMAKE_CURRENT_BINARY_DIR}/engine/texture")
file(MAKE_DIRECTORY "${LUCENT_TEXTURE_OUTPUT_DIR}")
configure_file(
        engine/texture/DGLogo0.png
        "${LUCENT_TEXTURE_OUTPUT_DIR}/DGLogo0.png"
        COPYONLY)
configure_file(
        engine/texture/DGLogo1.png
        "${LUCENT_TEXTURE_OUTPUT_DIR}/DGLogo1.png"
        COPYONLY)
configure_file(
        engine/texture/DGLogo2.png
        "${LUCENT_TEXTURE_OUTPUT_DIR}/DGLogo2.png"
        COPYONLY)
configure_file(
        engine/texture/DGLogo3.png
        "${LUCENT_TEXTURE_OUTPUT_DIR}/DGLogo3.png"
        COPYONLY)
file(TO_CMAKE_PATH "${LUCENT_TEXTURE_OUTPUT_DIR}" LUCENT_TEXTURE_OUTPUT_DIR)
target_compile_definitions(LucentCore PRIVATE
        LUCENT_TEXTURE_DIR="${LUCENT_TEXTURE_OUTPUT_DIR}")

target_include_directories(LucentCore PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/engine/graphics
        ${CMAKE_CURRENT_SOURCE_DIR}/engine/window
        ${CMAKE_CURRENT_SOURCE_DIR}/engine/input
        ${CMAKE_CURRENT_SOURCE_DIR}/engine/shaders
        ${CMAKE_CURRENT_SOURCE_DIR}/engine/commands
        ${CMAKE_CURRENT_SOURCE_DIR}/engine/scene
        ${CMAKE_CURRENT_SOURCE_DIR}/engine/geometry
        ${CMAKE_CURRENT_SOURCE_DIR}/engine/mesh
        ${CMAKE_CURRENT_SOURCE_DIR}/engine/texture
        ${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/entt/src
        ${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/DiligentCore
        ${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/DiligentTools
        ${CMAKE_BINARY_DIR}/generated
)

if(WIN32)
    target_compile_definitions(LucentCore PRIVATE
            NOMINMAX
            WIN32_LEAN_AND_MEAN
    )
    target_link_libraries(LucentCore PRIVATE
            Diligent-Win32Platform
            Diligent-GraphicsEngineD3D12-shared
    )
    # Copy GraphicsEngineD3D12 DLL next to LucentCore.exe on build
    add_custom_command(TARGET LucentCore POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:Diligent-GraphicsEngineD3D12-shared>
        $<TARGET_FILE_DIR:LucentCore>
    )

elseif(UNIX AND NOT APPLE)
    target_link_libraries(LucentCore PRIVATE
            Diligent-LinuxPlatform
            Diligent-GraphicsEngineVk-shared
    )
elseif(APPLE)
    target_link_libraries(LucentCore PRIVATE
            Diligent-OSXPlatform
            Diligent-GraphicsEngineMetal-shared
    )
endif()
