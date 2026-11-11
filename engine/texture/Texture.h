#pragma once
#include "RefCntAutoPtr.hpp"
#include "TextureView.h"

#include <string>

namespace LucentCore
{
    class Texture
    {
public:
        Texture() = default;
        virtual ~Texture() = default;

        virtual void LoadFromFile(const std::string& filePath) = 0;
        virtual void Bind(unsigned int slot) = 0;
private:
        Diligent::RefCntAutoPtr<Diligent::ITextureView> m_TextureSRV;
    };
}