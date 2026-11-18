#pragma once
#include "RefCntAutoPtr.hpp"
#include "TextureView.h"
#include "GraphicsDevice.h"

#include <ShaderResourceBinding.h>

#include "string"

namespace LucentCore
{
    class Texture
    {
public:
        Texture(GraphicsDevice &device);
        virtual ~Texture() = default;

        // Load a texture from a file path, we use a string to represent the path to
        // the texture file. The texture will be loaded into the GPU and a shader
        // resource view will be created for it. Its of type const std::string& to
        // avoid unnecessary copies of the string.
        void LoadTexture(const std::string &texturePath);
        Diligent::ITextureView* GetTextureView() { return m_TextureSRV; }

        //  void Bind(
        //      Diligent::IShaderResourceBinding* binding,
        //      const char* variableName = "g_Texture"
        //  );

        // void Unbind();
private:
        Diligent::RefCntAutoPtr<Diligent::ITextureView> m_TextureSRV;
        GraphicsDevice& m_GraphicsDevice;
    };
}