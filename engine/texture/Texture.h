#pragma once
#include "RefCntAutoPtr.hpp"
#include "TextureView.h"
#include "GraphicsDevice.h"

#include <ShaderResourceBinding.h>

#include "string"

namespace LucentCore
{
    /** Loads a GPU texture and exposes its shader-resource view. */
    class Texture
    {
public:
        Texture(GraphicsDevice &device);
        virtual ~Texture() = default;

        /** Loads an image file as an sRGB GPU texture.
         * Errors are written to standard error; a failed load leaves no usable view.
         * @param texturePath Path to the image file.
         */
        void LoadTexture(const std::string &texturePath);
        /** @return The texture's shader-resource view, or null if loading failed. */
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