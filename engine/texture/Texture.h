#pragma once
#include "RefCntAutoPtr.hpp"
#include "TextureView.h"
#include "GraphicsDevice.h"

#include <ShaderResourceBinding.h>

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
        void LoadTexture();
        /** @return The texture's shader-resource view, or null if loading failed. */
        Diligent::ITextureView* GetTextureView() { return m_TextureSRV; }
        static constexpr int GetNumTextures() { return NumTextures; }
private:

        GraphicsDevice& m_GraphicsDevice;   
        Diligent::RefCntAutoPtr<Diligent::ITextureView> m_TextureSRV;
        static constexpr int NumTextures = 4;
    };
}